/*
 * 右半（外周侧）状态屏：电量 + CAPS / NUM / SCRL。
 *
 * 这块面板是转 90° 装的，fork 里的 nice_view 控件用 rotate_canvas(270°) 处理，
 * 这里用同样的方法：先在 68x160 的竖版画布上绘制，再 lv_draw_sw_rotate
 * 转 270° 写进 160x68 的显示画布。
 *
 * 指示灯来自中央侧：split 服务收到 LED 报告后 raise_zmk_hid_indicators_changed()。
 */
#include <zephyr/kernel.h>
#include <lvgl.h>

#include <zmk/display.h>
#include <zmk/battery.h>
#include <zmk/event_manager.h>
#include <zmk/events/battery_state_changed.h>
#include <zmk/events/hid_indicators_changed.h>
#include <zmk/hid_indicators.h>

#define PANEL_W 160
#define PANEL_H 68
#define PORT_W  68
#define PORT_H  160

/* 旋转方向：270 = 和 fork 里 nice_view 控件一致 */
#define SCREEN_ROTATION LV_DISPLAY_ROTATION_270

static uint8_t src_buf[PORT_W * PORT_H];
static uint8_t dst_buf[PANEL_W * PANEL_H];

static lv_obj_t *src_canvas;
static lv_obj_t *dst_canvas;

static bool have_battery;
static uint8_t battery_level;
static uint8_t indicators;

static void fill_rect(lv_obj_t *canvas, int x, int y, int w, int h, bool white) {
    lv_draw_rect_dsc_t dsc;
    lv_draw_rect_dsc_init(&dsc);
    dsc.bg_color = white ? lv_color_white() : lv_color_black();
    dsc.bg_opa = LV_OPA_COVER;
    lv_canvas_draw_rect(canvas, x, y, w, h, &dsc);
}

static void draw_text(lv_obj_t *canvas, int x, int y, int w, const char *text, bool white,
                      const lv_font_t *font) {
    lv_draw_label_dsc_t dsc;
    lv_draw_label_dsc_init(&dsc);
    dsc.color = white ? lv_color_white() : lv_color_black();
    dsc.font = font;
    dsc.align = LV_TEXT_ALIGN_LEFT;
    lv_canvas_draw_text(canvas, x, y, w, &dsc, text);
}

static void chip(lv_obj_t *canvas, int y, const char *label, bool on) {
    fill_rect(canvas, 2, y, 64, 22, !on);
    draw_text(canvas, 5, y + 3, 60, label, on, &lv_font_montserrat_16);
}

static void redraw(void) {
    lv_canvas_fill_bg(src_canvas, lv_color_white(), LV_OPA_COVER);

    char line[24];
    if (have_battery) {
        lv_snprintf(line, sizeof(line), "BAT %d%%", battery_level);
    } else {
        lv_snprintf(line, sizeof(line), "BAT --%%");
    }
    draw_text(src_canvas, 3, 3, 62, line, false, &lv_font_montserrat_16);

    chip(src_canvas, 96, "CAPS", indicators & 0x02);
    chip(src_canvas, 120, "NUM", indicators & 0x01);
    chip(src_canvas, 144, "SCRL", indicators & 0x04);

    lv_draw_sw_rotate(src_buf, dst_buf, PORT_W, PORT_H, PORT_W, PANEL_W, SCREEN_ROTATION,
                      LV_COLOR_FORMAT_L8);
    lv_obj_invalidate(dst_canvas);
}

static void paw_battery_cb(const zmk_event_t *eh) {
    struct zmk_battery_state_changed *ev = as_zmk_battery_state_changed(eh);
    if (ev) {
        battery_level = ev->state_of_charge;
        have_battery = true;
        redraw();
    }
}

ZMK_LISTENER(paw_screen_battery, paw_battery_cb);
ZMK_SUBSCRIPTION(paw_screen_battery, zmk_battery_state_changed);

static void paw_indicators_cb(const zmk_event_t *eh) {
    struct zmk_hid_indicators_changed *ev = as_zmk_hid_indicators_changed(eh);
    if (ev) {
        indicators = ev->indicators;
        redraw();
    }
}

ZMK_LISTENER(paw_screen_indicators, paw_indicators_cb);
ZMK_SUBSCRIPTION(paw_screen_indicators, zmk_hid_indicators_changed);

lv_obj_t *zmk_display_status_screen(void) {
    lv_obj_t *screen = lv_obj_create(NULL);
    lv_obj_set_style_bg_color(screen, lv_color_white(), 0);
    lv_obj_set_style_bg_opa(screen, LV_OPA_COVER, 0);
    lv_obj_set_style_pad_all(screen, 0, 0);

    /* 显示画布：横向 160x68 */
    dst_canvas = lv_canvas_create(screen);
    lv_canvas_set_buffer(dst_canvas, dst_buf, PANEL_W, PANEL_H, LV_COLOR_FORMAT_L8);
    lv_obj_align(dst_canvas, LV_ALIGN_TOP_LEFT, 0, 0);

    /* 绘制画布：竖向 68x160，不显示 */
    src_canvas = lv_canvas_create(screen);
    lv_canvas_set_buffer(src_canvas, src_buf, PORT_W, PORT_H, LV_COLOR_FORMAT_L8);
    lv_obj_add_flag(src_canvas, LV_OBJ_FLAG_HIDDEN);

    have_battery = false;
    indicators = 0;
    redraw();

    return screen;
}
