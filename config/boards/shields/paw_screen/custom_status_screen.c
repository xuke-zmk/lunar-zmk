/*
 * 右半（外周侧）状态屏。
 *
 * 竖版 68x160 画布 -> 旋转 270° -> 160x68 输出（这块面板转 90° 装）。
 * 布局照左半：顶部电量 + 连接状态；中间 4 个长方形按钮显示锁定键。
 */
#include <zephyr/kernel.h>
#include <lvgl.h>

#include <zmk/display.h>
#include <zmk/battery.h>
#include <zmk/event_manager.h>
#include <zmk/events/battery_state_changed.h>
#include <zmk/events/hid_indicators_changed.h>
#include <zmk/hid_indicators.h>
#include <zmk/split/bluetooth/peripheral.h>

#define PANEL_W 160
#define PANEL_H 68
#define PORT_W  68
#define PORT_H  160

#define SCREEN_ROTATION LV_DISPLAY_ROTATION_270

/* HID LED 报告位 */
#define IND_NUM    0x01
#define IND_CAPS   0x02
#define IND_SCROLL 0x04
#define IND_COMPOSE 0x08

static uint8_t src_buf[PORT_W * PORT_H];
static uint8_t dst_buf[PANEL_W * PANEL_H];

static lv_obj_t *src_canvas;
static lv_obj_t *dst_canvas;

static bool have_battery;
static uint8_t battery_level;
static uint8_t indicators;
static bool ready;

static void draw_rect(lv_layer_t *layer, int x, int y, int w, int h, bool filled) {
    lv_draw_rect_dsc_t dsc;
    lv_draw_rect_dsc_init(&dsc);
    dsc.bg_color = lv_color_black();
    dsc.bg_opa = filled ? LV_OPA_COVER : LV_OPA_TRANSP;
    dsc.border_color = lv_color_black();
    dsc.border_width = 1;
    dsc.border_opa = LV_OPA_COVER;
    dsc.radius = 0;

    lv_area_t area = {.x1 = x, .y1 = y, .x2 = x + w - 1, .y2 = y + h - 1};
    lv_draw_rect(layer, &dsc, &area);
}

static void draw_text(lv_layer_t *layer, int x, int y, int w, const char *text, bool white,
                      const lv_font_t *font) {
    lv_draw_label_dsc_t dsc;
    lv_draw_label_dsc_init(&dsc);
    dsc.color = white ? lv_color_white() : lv_color_black();
    dsc.font = font;
    dsc.align = LV_TEXT_ALIGN_LEFT;
    dsc.text = text;

    lv_area_t area = {.x1 = x, .y1 = y, .x2 = x + w - 1, .y2 = y + 15};
    lv_draw_label(layer, &dsc, &area);
}

/* 顶部：电量图标 + 百分比 + 连接状态 */
static void draw_top(lv_layer_t *layer) {
    /* 电池外形 */
    draw_rect(layer, 3, 3, 30, 12, false);
    draw_rect(layer, 33, 6, 2, 6, true);
    if (have_battery) {
        int fill = (battery_level * 26) / 100;
        if (fill > 0) {
            draw_rect(layer, 5, 5, fill, 8, true);
        }
    }

    char pct[8];
    lv_snprintf(pct, sizeof(pct), "%d%%", have_battery ? battery_level : 0);
    draw_text(layer, 38, 2, 26, pct, false, &lv_font_montserrat_12);

    /* 连接状态：已连接画实心方块，未连接画空心 */
    draw_rect(layer, 58, 4, 7, 7, zmk_split_bt_peripheral_is_connected());
}

/* 中间：4 个长方形按钮 */
static void draw_buttons(lv_layer_t *layer) {
    static const char *labels[4] = {"CAPS", "NUM", "SCRL", "COMP"};
    const uint8_t bits[4] = {IND_CAPS, IND_NUM, IND_SCROLL, IND_COMPOSE};

    const int x = 3;
    const int w = 62;
    const int h = 26;
    const int gap = 5;

    for (int i = 0; i < 4; i++) {
        int y = 22 + i * (h + gap);
        bool on = indicators & bits[i];

        if (on) {
            draw_rect(layer, x, y, w, h, true);
        } else {
            draw_rect(layer, x, y, w, h, false);
        }
        draw_text(layer, x + 5, y + 5, w - 10, labels[i], on, &lv_font_montserrat_16);
    }
}

static void redraw(void) {
    if (!ready || !src_canvas || !dst_canvas) {
        return;
    }

    lv_layer_t layer;
    lv_canvas_init_layer(src_canvas, &layer);
    draw_rect(&layer, 0, 0, PORT_W, PORT_H, false); /* 清成全白底 */
    lv_canvas_finish_layer(src_canvas, &layer);

    /* 背景刷白 */
    {
        lv_draw_rect_dsc_t bg;
        lv_draw_rect_dsc_init(&bg);
        bg.bg_color = lv_color_white();
        bg.bg_opa = LV_OPA_COVER;
        lv_layer_t l2;
        lv_canvas_init_layer(src_canvas, &l2);
        lv_area_t all = {.x1 = 0, .y1 = 0, .x2 = PORT_W - 1, .y2 = PORT_H - 1};
        lv_draw_rect(&l2, &bg, &all);
        draw_top(&l2);
        draw_buttons(&l2);
        lv_canvas_finish_layer(src_canvas, &l2);
    }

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
    ready = true;
    redraw();

    return screen;
}
