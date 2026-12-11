/*
 * 右半（外周侧）状态屏：电量 + CAPS / NUM / SCRL，整幅旋转 90°。
 *
 * 这块面板是转 90° 装的，和 fork 里 nice_view 控件一样用「竖版画布 + 旋转
 * 270°」来处理：先在 68x160 上画，再 lv_draw_sw_rotate 写进 160x68。
 *
 * LVGL 9 里 canvas 绘制要走 layer：lv_canvas_init_layer -> lv_draw_* ->
 * lv_canvas_finish_layer。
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

#define SCREEN_ROTATION LV_DISPLAY_ROTATION_270

static uint8_t src_buf[PORT_W * PORT_H];
static uint8_t dst_buf[PANEL_W * PANEL_H];

static lv_obj_t *src_canvas;
static lv_obj_t *dst_canvas;

static bool have_battery;
static uint8_t battery_level;
static uint8_t indicators;
static bool showing;

static void draw_rect(lv_layer_t *layer, int x, int y, int w, int h, bool white) {
    lv_draw_rect_dsc_t dsc;
    lv_draw_rect_dsc_init(&dsc);
    dsc.bg_color = white ? lv_color_white() : lv_color_black();
    dsc.bg_opa = LV_OPA_COVER;

    lv_area_t area = {.x1 = x, .y1 = y, .x2 = x + w - 1, .y2 = y + h - 1};
    lv_draw_rect(layer, &dsc, &area);
}

static void draw_text(lv_layer_t *layer, int x, int y, int w, const char *text, bool white) {
    lv_draw_label_dsc_t dsc;
    lv_draw_label_dsc_init(&dsc);
    dsc.color = white ? lv_color_white() : lv_color_black();
    dsc.font = &lv_font_montserrat_16;
    dsc.align = LV_TEXT_ALIGN_LEFT;
    dsc.text = text;

    lv_area_t area = {.x1 = x, .y1 = y, .x2 = x + w - 1, .y2 = y + 23};
    lv_draw_label(layer, &dsc, &area);
}

static void chip(lv_layer_t *layer, int y, const char *label, bool on) {
    draw_rect(layer, 2, y, 64, 22, !on);
    draw_text(layer, 5, y + 3, 60, label, on);
}

static void redraw(void) {
    if (!showing || !src_canvas || !dst_canvas) {
        return;
    }

    lv_layer_t layer;
    lv_canvas_init_layer(src_canvas, &layer);

    draw_rect(&layer, 0, 0, PORT_W, PORT_H, true);

    char line[24];
    if (have_battery) {
        lv_snprintf(line, sizeof(line), "BAT %d%%", battery_level);
    } else {
        lv_snprintf(line, sizeof(line), "BAT --%%");
    }
    draw_text(&layer, 3, 3, 62, line, false);

    chip(&layer, 96, "CAPS", indicators & 0x02);
    chip(&layer, 120, "NUM", indicators & 0x01);
    chip(&layer, 144, "SCRL", indicators & 0x04);

    lv_canvas_finish_layer(src_canvas, &layer);

    const uint8_t *src = lv_canvas_get_draw_buf(src_canvas)->data;
    uint8_t *dst = lv_canvas_get_draw_buf(dst_canvas)->data;
    lv_draw_sw_rotate(src, dst, PORT_W, PORT_H, PORT_W, PANEL_W, SCREEN_ROTATION,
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

    dst_canvas = lv_canvas_create(screen);
    lv_canvas_set_buffer(dst_canvas, dst_buf, PANEL_W, PANEL_H, LV_COLOR_FORMAT_L8);
    lv_obj_align(dst_canvas, LV_ALIGN_TOP_LEFT, 0, 0);

    src_canvas = lv_canvas_create(screen);
    lv_canvas_set_buffer(src_canvas, src_buf, PORT_W, PORT_H, LV_COLOR_FORMAT_L8);
    lv_obj_add_flag(src_canvas, LV_OBJ_FLAG_HIDDEN);

    have_battery = false;
    indicators = 0;
    showing = true;
    redraw();

    return screen;
}
