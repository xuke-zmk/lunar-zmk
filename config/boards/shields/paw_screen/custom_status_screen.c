/*
 * 右半（外周侧）状态屏。
 *
 * 竖版 68x160 画布 -> 旋转 270° -> 160x68 输出（这块面板转 90° 装）。
 * 顶部：电量条 + WiFi 连接图标；中间：4 个圆角按钮（锁定键）；底部：LUNAR DUST。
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

#define BUTTON_RADIUS 8

#define IND_NUM     0x01
#define IND_CAPS    0x02
#define IND_SCROLL  0x04
#define IND_COMPOSE 0x08

static uint8_t src_buf[PORT_W * PORT_H];
static uint8_t dst_buf[PANEL_W * PANEL_H];

static lv_obj_t *src_canvas;
static lv_obj_t *dst_canvas;

static bool have_battery;
static uint8_t battery_level;
static uint8_t indicators;
static bool ready;

static void draw_rect(lv_layer_t *layer, int x, int y, int w, int h, bool filled, int radius) {
    lv_draw_rect_dsc_t dsc;
    lv_draw_rect_dsc_init(&dsc);
    dsc.bg_color = lv_color_black();
    dsc.bg_opa = filled ? LV_OPA_COVER : LV_OPA_TRANSP;
    dsc.border_color = lv_color_black();
    dsc.border_width = 1;
    dsc.border_opa = LV_OPA_COVER;
    dsc.radius = radius;

    lv_area_t area = {.x1 = x, .y1 = y, .x2 = x + w - 1, .y2 = y + h - 1};
    lv_draw_rect(layer, &dsc, &area);
}

static void draw_dot(lv_layer_t *layer, int x, int y) { draw_rect(layer, x, y, 2, 2, true, 0); }

static const int8_t wifi_pts[][2] = {
    {-4, -1}, {4, -1}, {-6, -2}, {-3, -2}, {3, -2}, {6, -2}, {-8, -3}, {-5, -3},
    {-3, -3}, {-2, -3}, {2, -3}, {3, -3}, {5, -3}, {8, -3}, {-5, -4}, {-1, -4}, {0, -4},
    {1, -4}, {5, -4}, {-8, -5}, {-4, -5}, {-3, -5}, {3, -5}, {4, -5}, {8, -5}, {-7, -6},
    {-2, -6}, {-1, -6}, {0, -6}, {1, -6}, {2, -6}, {7, -6}, {-6, -7}, {6, -7}, {-5, -8},
    {-3, -8}, {3, -8}, {5, -8}, {-2, -9}, {0, -9}, {2, -9},
};

static void draw_arc(lv_layer_t *layer, int cx, int cy, int r, int start, int end, int width) {
    lv_draw_arc_dsc_t dsc;
    lv_draw_arc_dsc_init(&dsc);
    dsc.color = lv_color_black();
    dsc.opa = LV_OPA_COVER;
    dsc.width = width;
    dsc.radius = r;
    dsc.center.x = cx;
    dsc.center.y = cy;
    dsc.start_angle = start;
    dsc.end_angle = end;
    lv_draw_arc(layer, &dsc);
}

static void draw_text(lv_layer_t *layer, int x, int y, int w, const char *text, bool white,
                      const lv_font_t *font, lv_text_align_t align) {
    lv_draw_label_dsc_t dsc;
    lv_draw_label_dsc_init(&dsc);
    dsc.color = white ? lv_color_white() : lv_color_black();
    dsc.font = font;
    dsc.align = align;
    dsc.text = text;

    lv_area_t area = {.x1 = x, .y1 = y, .x2 = x + w - 1, .y2 = y + font->line_height};
    lv_draw_label(layer, &dsc, &area);
}

/* 顶部：电量条（按左半的比例：29x12 外壳 + 3x6 电极）+ WiFi 图标 */
static void draw_top(lv_layer_t *layer) {
    const int bx = 4;  /* 电量条左边界 */
    const int by = 3;  /* 电量条上边界 */

    draw_rect(layer, bx, by, 29, 12, false, 1);          /* 外壳 */
    draw_rect(layer, bx + 29, by + 3, 3, 6, true, 0);    /* 电极 */

    if (have_battery) {
        int fill = (battery_level * 25) / 100;
        if (fill > 0) {
            draw_rect(layer, bx + 2, by + 2, fill, 8, true, 0);
        }
    }

    /* WiFi 图标：底部圆点 + 三道向上张开的弧（静态点阵，1bpp 下稳定显示） */
    const int cx = 57;
    const int cy = 16;
    draw_rect(layer, cx - 2, cy - 2, 4, 4, true, 2);

    for (int i = 0; i < (int)(sizeof(wifi_pts) / sizeof(wifi_pts[0])); i++) {
        draw_dot(layer, cx + wifi_pts[i][0], cy + wifi_pts[i][1]);
    }
}

/* 中间：4 个圆角长方形按钮 */
static void draw_buttons(lv_layer_t *layer) {
    static const char *labels[4] = {"CAPS", "NUM", "SCRL", "COMP"};
    const uint8_t bits[4] = {IND_CAPS, IND_NUM, IND_SCROLL, IND_COMPOSE};

    const int x = 3;
    const int w = 62;
    const int h = 24;
    const int gap = 4;

    for (int i = 0; i < 4; i++) {
        int y = 22 + i * (h + gap);
        bool on = indicators & bits[i];

        draw_rect(layer, x, y, w, h, on, BUTTON_RADIUS);
        draw_text(layer, x, y + 4, w, labels[i], on, &lv_font_montserrat_16,
                  LV_TEXT_ALIGN_CENTER);
    }
}

static void redraw(void) {
    if (!ready || !src_canvas || !dst_canvas) {
        return;
    }

    lv_layer_t layer;
    lv_canvas_init_layer(src_canvas, &layer);

    lv_draw_rect_dsc_t bg;
    lv_draw_rect_dsc_init(&bg);
    bg.bg_color = lv_color_white();
    bg.bg_opa = LV_OPA_COVER;
    lv_area_t all = {.x1 = 0, .y1 = 0, .x2 = PORT_W - 1, .y2 = PORT_H - 1};
    lv_draw_rect(&layer, &bg, &all);

    draw_top(&layer);
    draw_buttons(&layer);

    /* 底部：键盘名，常显，最小字号单排 */
    draw_text(&layer, 0, 140, PORT_W, "LUNAR DUST", false, &lv_font_montserrat_8,
              LV_TEXT_ALIGN_CENTER);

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
    ready = true;
    redraw();

    return screen;
}
