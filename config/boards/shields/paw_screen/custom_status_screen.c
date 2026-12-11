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

static const uint8_t bt_runs[][3] = {
    {0, 4, 4}, {1, 2, 8}, {2, 1, 10}, {3, 1, 4}, {3, 6, 5}, {4, 0, 5}, {4, 7, 5}, {5, 0, 5},
    {5, 6, 1}, {5, 8, 4}, {6, 0, 3}, {6, 4, 1}, {6, 6, 2}, {6, 9, 3}, {7, 0, 4}, {7, 6, 1},
    {7, 8, 4}, {8, 0, 5}, {8, 7, 5}, {9, 0, 4}, {9, 6, 1}, {9, 8, 4}, {10, 0, 3}, {10, 4, 1},
    {10, 6, 2}, {10, 9, 3}, {11, 0, 5}, {11, 6, 1}, {11, 8, 4}, {12, 0, 5}, {12, 7, 5},
    {13, 1, 4}, {13, 6, 5}, {14, 1, 10}, {15, 2, 8}, {16, 4, 4},
};


/* Aurebesh 位图（LUNAR / DUST），来自 silvinor/font-aurebesh (OFL-1.1) */
#define LOGO_W 55
#define LOGO_H 19

static const uint8_t logo_runs[][3] = {
    {0, 5, 2}, {0, 8, 2}, {0, 13, 5}, {0, 20, 2}, {0, 25, 2}, {0, 32, 2}, {0, 41, 3}, {0, 46, 8},
    {1, 5, 2}, {1, 8, 2}, {1, 13, 5}, {1, 20, 2}, {1, 24, 3}, {1, 32, 2}, {1, 39, 4}, {1, 46, 8},
    {2, 5, 2}, {2, 8, 2}, {2, 12, 1}, {2, 16, 2}, {2, 20, 1}, {2, 24, 4}, {2, 32, 9}, {2, 51, 2},
    {3, 5, 2}, {3, 8, 2}, {3, 11, 1}, {3, 16, 2}, {3, 19, 2}, {3, 23, 2}, {3, 26, 2}, {3, 32, 7},
    {3, 50, 2}, {4, 5, 2}, {4, 8, 2}, {4, 16, 2}, {4, 19, 2}, {4, 23, 2}, {4, 27, 2}, {4, 49, 3},
    {5, 0, 3}, {5, 5, 2}, {5, 8, 2}, {5, 16, 2}, {5, 19, 2}, {5, 22, 2}, {5, 27, 2}, {5, 32, 7},
    {5, 49, 2}, {6, 1, 3}, {6, 5, 2}, {6, 8, 2}, {6, 16, 2}, {6, 20, 1}, {6, 22, 2}, {6, 28, 2},
    {6, 32, 9}, {6, 48, 2}, {7, 2, 5}, {7, 8, 10}, {7, 20, 3}, {7, 28, 2}, {7, 32, 2}, {7, 39, 4},
    {7, 47, 2}, {8, 4, 3}, {8, 8, 10}, {8, 21, 2}, {8, 29, 1}, {8, 32, 2}, {8, 41, 3}, {8, 46, 3},
    {10, 5, 8}, {10, 15, 2}, {10, 20, 5}, {10, 27, 3}, {10, 36, 2}, {10, 44, 2}, {11, 5, 8},
    {11, 15, 2}, {11, 20, 5}, {11, 28, 3}, {11, 36, 2}, {11, 44, 2}, {12, 10, 2}, {12, 15, 2},
    {12, 19, 1}, {12, 23, 2}, {12, 29, 3}, {12, 36, 2}, {12, 44, 2}, {13, 9, 2}, {13, 15, 2},
    {13, 18, 1}, {13, 23, 2}, {13, 30, 3}, {13, 36, 2}, {13, 44, 2}, {14, 6, 5}, {14, 15, 2},
    {14, 23, 2}, {14, 31, 3}, {14, 36, 2}, {14, 39, 2}, {14, 44, 2}, {14, 48, 2}, {15, 5, 5},
    {15, 15, 2}, {15, 23, 2}, {15, 27, 1}, {15, 32, 3}, {15, 36, 2}, {15, 40, 2}, {15, 44, 2},
    {15, 48, 2}, {16, 7, 2}, {16, 15, 2}, {16, 23, 2}, {16, 26, 4}, {16, 33, 5}, {16, 41, 2},
    {16, 44, 2}, {16, 47, 2}, {17, 6, 2}, {17, 15, 10}, {17, 28, 4}, {17, 34, 4}, {17, 41, 7},
    {18, 5, 3}, {18, 15, 10}, {18, 30, 2}, {18, 35, 3}, {18, 42, 5},
};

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

/* 顶部：电量条 + 蓝牙图标（位图取自 nice-view-elemental，12x17 1bpp） */
static void draw_top(lv_layer_t *layer) {
    const int bx = 4;
    const int by = 3;

    draw_rect(layer, bx, by, 29, 12, false, 1);          /* 电池外壳 */
    draw_rect(layer, bx + 29, by + 3, 3, 6, true, 0);    /* 电极 */

    if (have_battery) {
        int fill = (battery_level * 25) / 100;
        if (fill > 0) {
            draw_rect(layer, bx + 2, by + 2, fill, 8, true, 0);
        }
    }

    /* 蓝牙图标：按横向游程画矩形，逐个像素不会产生太多绘制对象 */
    const int ix = 52;
    const int iy = 1;
    for (int i = 0; i < (int)(sizeof(bt_runs) / sizeof(bt_runs[0])); i++) {
        draw_rect(layer, ix + bt_runs[i][1], iy + bt_runs[i][0], bt_runs[i][2], 1, true, 0);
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
    /* 底部 logo：Aurebesh 位图（LUNAR / DUST），贴着屏幕下边缘 */
    const int lx = (PORT_W - LOGO_W) / 2;
    const int ly = PORT_H - LOGO_H;
    for (int i = 0; i < (int)(sizeof(logo_runs) / sizeof(logo_runs[0])); i++) {
        draw_rect(&layer, lx + logo_runs[i][1], ly + logo_runs[i][0], logo_runs[i][2], 1, true,
                  0);
    }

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
