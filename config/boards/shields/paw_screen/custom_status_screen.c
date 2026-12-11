/*
 * 右半（外周侧）状态屏：电量 + CAPS / NUM / SCRL。
 *
 * 不 include 任何 zmk/*.h：这个 shield 编进的是 zephyr 库，拿不到 ZMK 的
 * include 路径。所以这里只声明需要的两个符号，用 LVGL 定时器轮询
 * （5Hz，开销可忽略），避免依赖事件系统。
 *
 * 指示灯数据来自中央侧：CONFIG_ZMK_SPLIT_PERIPHERAL_HID_INDICATORS 会把
 * 主机的 LED 报告转发到外周侧，zmk_hid_indicators_get_current_profile()
 * 返回的位图里 bit0=NUM, bit1=CAPS, bit2=SCROLL。
 */
#include <zephyr/kernel.h>
#include <lvgl.h>

typedef unsigned char zmk_hid_indicators_t;

extern zmk_hid_indicators_t zmk_hid_indicators_get_current_profile(void);
extern unsigned char zmk_battery_state_of_charge(void);

lv_obj_t *zmk_display_status_screen(void);

#define IND_NUM    0x01
#define IND_CAPS   0x02
#define IND_SCROLL 0x04

static lv_obj_t *battery_label;
static lv_obj_t *chip_caps;
static lv_obj_t *chip_num;
static lv_obj_t *chip_scrl;

static void chip_set(lv_obj_t *chip, bool on) {
    if (!chip) {
        return;
    }
    lv_obj_set_style_bg_color(chip, on ? lv_color_black() : lv_color_white(), 0);
    lv_obj_set_style_bg_opa(chip, LV_OPA_COVER, 0);
    lv_obj_set_style_text_color(chip, on ? lv_color_white() : lv_color_black(), 0);
}

static void refresh_cb(lv_timer_t *timer) {
    ARG_UNUSED(timer);

    zmk_hid_indicators_t ind = zmk_hid_indicators_get_current_profile();
    chip_set(chip_caps, ind & IND_CAPS);
    chip_set(chip_num, ind & IND_NUM);
    chip_set(chip_scrl, ind & IND_SCROLL);

    if (battery_label) {
        lv_label_set_text_fmt(battery_label, "BAT %d%%", zmk_battery_state_of_charge());
    }
}

lv_obj_t *zmk_display_status_screen(void) {
    lv_obj_t *screen = lv_obj_create(NULL);
    lv_obj_set_style_bg_color(screen, lv_color_white(), 0);
    lv_obj_set_style_bg_opa(screen, LV_OPA_COVER, 0);
    lv_obj_set_style_pad_all(screen, 0, 0);

    battery_label = lv_label_create(screen);
    lv_obj_set_style_text_color(battery_label, lv_color_black(), 0);
    lv_obj_align(battery_label, LV_ALIGN_TOP_LEFT, 6, 2);
    lv_label_set_text(battery_label, "BAT --%");

    chip_caps = lv_label_create(screen);
    lv_label_set_text(chip_caps, "CAPS");
    lv_obj_set_style_pad_all(chip_caps, 3, 0);
    lv_obj_align(chip_caps, LV_ALIGN_BOTTOM_LEFT, 6, -2);

    chip_num = lv_label_create(screen);
    lv_label_set_text(chip_num, "NUM");
    lv_obj_set_style_pad_all(chip_num, 3, 0);
    lv_obj_align(chip_num, LV_ALIGN_BOTTOM_LEFT, 58, -2);

    chip_scrl = lv_label_create(screen);
    lv_label_set_text(chip_scrl, "SCRL");
    lv_obj_set_style_pad_all(chip_scrl, 3, 0);
    lv_obj_align(chip_scrl, LV_ALIGN_BOTTOM_LEFT, 104, -2);

    lv_timer_create(refresh_cb, 200, NULL);

    return screen;
}
