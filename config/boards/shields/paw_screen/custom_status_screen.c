/*
 * 右半（外周侧）状态屏：电量 + CAPS / NUM / SCRL。
 *
 * 外周侧没有 keymap，也不编译 zmk_hid_indicators_get_current_profile()；
 * 但 split 服务在收到中央侧写来的 LED 报告后会 raise_zmk_hid_indicators_changed()，
 * 所以这里订阅事件即可（CONFIG_ZMK_SPLIT_PERIPHERAL_HID_INDICATORS）。
 */
#include <zephyr/kernel.h>
#include <lvgl.h>

#include <zmk/display.h>
#include <zmk/battery.h>
#include <zmk/endpoints.h>
#include <zmk/event_manager.h>
#include <zmk/events/battery_state_changed.h>
#include <zmk/events/hid_indicators_changed.h>
#include <zmk/hid_indicators.h>

/* HID LED 报告位：bit0 NUM, bit1 CAPS, bit2 SCROLL */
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

static void chips_apply(zmk_hid_indicators_t ind) {
    chip_set(chip_caps, ind & IND_CAPS);
    chip_set(chip_num, ind & IND_NUM);
    chip_set(chip_scrl, ind & IND_SCROLL);
}

static void battery_apply(uint8_t level) {
    if (battery_label) {
        lv_label_set_text_fmt(battery_label, "BAT %d%%", level);
    }
}

static void paw_battery_cb(const zmk_event_t *eh) {
    struct zmk_battery_state_changed *ev = as_zmk_battery_state_changed(eh);
    if (ev) {
        battery_apply(ev->state_of_charge);
    }
}

ZMK_LISTENER(paw_screen_battery, paw_battery_cb);
ZMK_SUBSCRIPTION(paw_screen_battery, zmk_battery_state_changed);

static void paw_indicators_cb(const zmk_event_t *eh) {
    struct zmk_hid_indicators_changed *ev = as_zmk_hid_indicators_changed(eh);
    if (ev) {
        chips_apply(ev->indicators);
    }
}

ZMK_LISTENER(paw_screen_indicators, paw_indicators_cb);
ZMK_SUBSCRIPTION(paw_screen_indicators, zmk_hid_indicators_changed);

lv_obj_t *zmk_display_status_screen(void) {
    lv_obj_t *screen = lv_obj_create(NULL);
    lv_obj_set_style_bg_color(screen, lv_color_white(), 0);
    lv_obj_set_style_bg_opa(screen, LV_OPA_COVER, 0);
    lv_obj_set_style_pad_all(screen, 0, 0);

    battery_label = lv_label_create(screen);
    lv_obj_set_style_text_color(battery_label, lv_color_black(), 0);
    lv_obj_align(battery_label, LV_ALIGN_TOP_LEFT, 6, 2);
    battery_apply(zmk_battery_state_of_charge());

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

    chips_apply(0);

    return screen;
}
