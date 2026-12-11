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


/* Aurebesh logo（silvinor/font-aurebesh, OFL-1.1），直接写画布缓冲区 */
#define LOGO_W 55
#define LOGO_H 19
#define LOGO_STRIDE 7

static const uint8_t logo_bits[] = {
    0x06, 0xc7, 0xcc, 0x60, 0xc0, 0x73, 0xfc, 0x06, 0xc7, 0xcc, 0xe0, 0xc1,
    0xe3, 0xfc, 0x06, 0xc8, 0xc8, 0xf0, 0xff, 0x80, 0x18, 0x06, 0xd0, 0xd9,
    0xb0, 0xfe, 0x00, 0x30, 0x06, 0xc0, 0xd9, 0x98, 0x00, 0x00, 0x70, 0xe6,
    0xc0, 0xdb, 0x18, 0xfe, 0x00, 0x60, 0x76, 0xc0, 0xcb, 0x0c, 0xff, 0x80,
    0xc0, 0x3e, 0xff, 0xce, 0x0c, 0xc1, 0xe1, 0x80, 0x0e, 0xff, 0xc6, 0x04,
    0xc0, 0x73, 0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x07, 0xf9,
    0x8f, 0x9c, 0x0c, 0x0c, 0x00, 0x07, 0xf9, 0x8f, 0x8e, 0x0c, 0x0c, 0x00,
    0x00, 0x31, 0x91, 0x87, 0x0c, 0x0c, 0x00, 0x00, 0x61, 0xa1, 0x83, 0x8c,
    0x0c, 0x00, 0x03, 0xe1, 0x81, 0x81, 0xcd, 0x8c, 0xc0, 0x07, 0xc1, 0x81,
    0x90, 0xec, 0xcc, 0xc0, 0x01, 0x81, 0x81, 0xbc, 0x7c, 0x6d, 0x80, 0x03,
    0x01, 0xff, 0x8f, 0x3c, 0x7f, 0x00, 0x07, 0x01, 0xff, 0x83, 0x1c, 0x3e,
    0x00,
};

/* 把 logo 直接写进画布缓冲区（L8：0=黑 255=白），不产生绘制对象 */
static void blit_logo(uint8_t *buf, int stride_px, int buf_h) {
    const int lx = (stride_px - LOGO_W) / 2;
    const int ly = buf_h - LOGO_H;

    for (int y = 0; y < LOGO_H; y++) {
        for (int x = 0; x < LOGO_W; x++) {
            uint8_t bit = (logo_bits[y * LOGO_STRIDE + (x >> 3)] >> (7 - (x & 7))) & 1;
            if (bit) {
                buf[(ly + y) * stride_px + (lx + x)] = 0;
            }
        }
    }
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

    lv_canvas_finish_layer(src_canvas, &layer);

    uint8_t *canvas_buf = lv_canvas_get_draw_buf(src_canvas)->data;
    blit_logo(canvas_buf, PORT_W, PORT_H);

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
