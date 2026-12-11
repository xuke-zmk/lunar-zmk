/*
 * 右半（外周侧）状态屏：电量 + 蓝牙图标 + 4 个锁定键按钮 + 底部 logo。
 *
 * 竖版 68x160 画布 -> 旋转 270° -> 160x68 输出。
 * 所有文字/图标都是 1bpp 位图，直接写进 L8 画布缓冲（HEAP_MEM_POOL_SIZE=0）。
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

/* 蓝牙图标：nice-view-elemental 12x17 1bpp */
static const uint8_t bt_bits[] = {
    0x0f, 0x00, 0x3f, 0xc0, 0x7f, 0xe0, 0x7b, 0xe0, 0xf9, 0xf0, 0xfa, 0xf0,
    0xeb, 0x70, 0xf2, 0xf0, 0xf9, 0xf0, 0xf2, 0xf0, 0xeb, 0x70, 0xfa, 0xf0,
    0xf9, 0xf0, 0x7b, 0xe0, 0x7f, 0xe0, 0x3f, 0xc0, 0x0f, 0x00,
};

#define BT_W 12
#define BT_H 17
#define BT_STRIDE 2

static const uint8_t lbl_caps[] = {
    0x18, 0x06, 0x07, 0x07, 0x70, 0xc1, 0xc0, 0x38, 0x06, 0x07, 0x1f, 0x70,
    0xe1, 0xc0, 0x78, 0x06, 0x0e, 0x3f, 0x70, 0xe1, 0xc0, 0xf0, 0x06, 0x7e,
    0x3f, 0x70, 0x71, 0xc0, 0xe0, 0x06, 0x7c, 0x7f, 0x70, 0x71, 0xc0, 0xee,
    0xe6, 0x7c, 0x77, 0x70, 0x71, 0xc0, 0xee, 0xe6, 0x00, 0x70, 0x70, 0x39,
    0xc0, 0xee, 0xe6, 0x7c, 0x70, 0x73, 0xb9, 0xc0, 0x00, 0xe6, 0x7c, 0x78,
    0x73, 0x9d, 0xc0, 0x01, 0xe6, 0x7e, 0x3f, 0xf1, 0xdf, 0xc0, 0x03, 0xc6,
    0x0e, 0x3f, 0xf1, 0xdf, 0x80, 0x03, 0xc6, 0x07, 0x1f, 0xf1, 0xcf, 0x80,
    0x03, 0x06, 0x07, 0x07, 0xf0, 0xe6, 0x00,
};

#define LBL_CAPS_W 50
#define LBL_CAPS_H 13
#define LBL_CAPS_STRIDE 7

static const uint8_t lbl_num[] = {
    0x07, 0x1e, 0x01, 0xc1, 0xf8, 0x1f, 0x00, 0x1f, 0x1f, 0x01, 0xc3, 0xf8,
    0x3f, 0x00, 0x3f, 0x3f, 0x01, 0xc3, 0xf8, 0x3f, 0x00, 0x7e, 0x3f, 0x81,
    0xc7, 0xf8, 0x7f, 0x00, 0x78, 0x7f, 0x81, 0xc7, 0xf8, 0x78, 0x00, 0xf0,
    0x73, 0xc1, 0xcf, 0x78, 0xf0, 0x00, 0xf0, 0xf3, 0xc1, 0xc0, 0x78, 0xf0,
    0x00, 0xf0, 0xf1, 0xc1, 0xc0, 0x79, 0xe0, 0x00, 0x71, 0xe1, 0xe1, 0xe0,
    0x79, 0xe0, 0x00, 0x7f, 0xe0, 0xe1, 0xf0, 0xf9, 0xe0, 0x00, 0x3f, 0xc0,
    0xf0, 0xff, 0xf1, 0xff, 0xc0, 0x1f, 0xc0, 0x70, 0x7f, 0xe1, 0xff, 0xc0,
    0x0f, 0x80, 0x78, 0x3f, 0xc0, 0xff, 0xc0,
};

#define LBL_NUM_W 50
#define LBL_NUM_H 13
#define LBL_NUM_STRIDE 7

static const uint8_t lbl_scrl[] = {
    0x3c, 0x1c, 0x18, 0x03, 0xfe, 0x01, 0xc0, 0x1c, 0x1c, 0x78, 0x03, 0xff,
    0x03, 0xc0, 0x1e, 0x1c, 0x78, 0x03, 0xff, 0x01, 0xc0, 0x0e, 0x1c, 0xf8,
    0x00, 0x0f, 0x81, 0xc0, 0x0f, 0x1c, 0xe0, 0x00, 0x07, 0x01, 0xc0, 0x07,
    0x1c, 0xe6, 0x70, 0x0f, 0x01, 0xc0, 0x07, 0x9c, 0xe6, 0x70, 0x0e, 0x01,
    0xc0, 0xf3, 0x9c, 0xe6, 0x70, 0x1e, 0x39, 0xc0, 0x73, 0x9c, 0x00, 0x70,
    0x1e, 0x3f, 0xc0, 0x7b, 0xfc, 0x01, 0xf0, 0x1c, 0x1f, 0xc0, 0x39, 0xf8,
    0x01, 0xe0, 0x3c, 0x1f, 0xc0, 0x3c, 0xf8, 0x01, 0xe0, 0x38, 0x0f, 0xc0,
    0x1c, 0x60, 0x01, 0x80, 0x78, 0x0f, 0xc0,
};

#define LBL_SCRL_W 50
#define LBL_SCRL_H 13
#define LBL_SCRL_STRIDE 7

static const uint8_t lbl_comp[] = {
    0x18, 0x00, 0xfe, 0x01, 0xe0, 0x39, 0xc0, 0x38, 0x00, 0xfe, 0x03, 0xe0,
    0x79, 0xc0, 0x78, 0x01, 0xff, 0x03, 0xe0, 0xf9, 0xc0, 0xf8, 0x01, 0xef,
    0x03, 0xa1, 0xf9, 0xc0, 0xe0, 0x03, 0xc3, 0x87, 0x01, 0xf9, 0xc0, 0xe6,
    0x73, 0x83, 0x87, 0x01, 0xb9, 0xc0, 0xe6, 0x73, 0x83, 0xcf, 0x03, 0x81,
    0xc0, 0xe6, 0x77, 0x01, 0xce, 0x01, 0x81, 0xc0, 0x00, 0xe7, 0x01, 0xce,
    0x01, 0xc1, 0xc0, 0x01, 0xe7, 0xbf, 0xdf, 0xf9, 0xff, 0xc0, 0x03, 0xe7,
    0xff, 0xcf, 0xf8, 0xff, 0xc0, 0x01, 0xc3, 0xff, 0xcf, 0xf8, 0x7f, 0xc0,
    0x01, 0x81, 0xff, 0x07, 0xf8, 0x3f, 0xc0,
};

#define LBL_COMP_W 50
#define LBL_COMP_H 13
#define LBL_COMP_STRIDE 7

/* 底部 logo：Equinox（Aurebesh 细体）单行 */
static const uint8_t logo_bits[] = {
    0x16, 0x62, 0x61, 0x13, 0xc0, 0xe4, 0x66, 0x22, 0x00, 0x16, 0x66, 0x63,
    0x13, 0xc1, 0xf6, 0xe2, 0x62, 0x00, 0x16, 0xe6, 0x63, 0x73, 0xc1, 0xf6,
    0xe2, 0x62, 0x00, 0x16, 0xe4, 0xe3, 0x70, 0x40, 0x34, 0xe3, 0x62, 0x00,
    0x16, 0xac, 0xf3, 0x70, 0x40, 0x34, 0xa3, 0x62, 0x00, 0x16, 0x2c, 0x93,
    0x00, 0xc0, 0xf4, 0x21, 0x62, 0x00, 0x16, 0x2c, 0x93, 0x00, 0xc0, 0xf4,
    0x21, 0x62, 0x00, 0xf6, 0x2d, 0x93, 0x70, 0x80, 0x66, 0x25, 0x6f, 0xc0,
    0x76, 0x65, 0x9b, 0x70, 0x80, 0x26, 0x65, 0xef, 0x80, 0x73, 0xe7, 0x19,
    0x70, 0x80, 0x63, 0xe4, 0xef, 0x80, 0x73, 0xe7, 0x09, 0x11, 0x80, 0x63,
    0xc6, 0xc7, 0x80, 0x31, 0xc3, 0x09, 0x11, 0x00, 0x41, 0xc2, 0x07, 0x00,
};

#define LOGO_W 66
#define LOGO_H 12
#define LOGO_STRIDE 9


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

static void blit(uint8_t *buf, int stride_px, int buf_h, int x0, int y0, const uint8_t *bits,
                 int w, int h, int stride, uint8_t color) {
    for (int y = 0; y < h; y++) {
        int py = y0 + y;
        if (py < 0 || py >= buf_h) {
            continue;
        }
        for (int x = 0; x < w; x++) {
            int px = x0 + x;
            if (px < 0 || px >= stride_px) {
                continue;
            }
            if ((bits[y * stride + (x >> 3)] >> (7 - (x & 7))) & 1) {
                buf[py * stride_px + px] = color;
            }
        }
    }
}

#define BTN_X 3
#define BTN_W 62
#define BTN_H 22
#define BTN_GAP 4
#define BTN_TOP 26

static bool have_battery;
static uint8_t battery_level;
static uint8_t indicators;
static bool ready;

static lv_obj_t *src_canvas;
static lv_obj_t *dst_canvas;
static uint8_t src_buf[PORT_W * PORT_H];
static uint8_t dst_buf[PANEL_W * PANEL_H];

static void draw_buttons(lv_layer_t *layer) {
    const uint8_t bits[4] = {IND_CAPS, IND_NUM, IND_SCROLL, IND_COMPOSE};
    for (int i = 0; i < 4; i++) {
        int y = BTN_TOP + i * (BTN_H + BTN_GAP);
        draw_rect(layer, BTN_X, y, BTN_W, BTN_H, indicators & bits[i], BUTTON_RADIUS);
    }
}

static void compose(uint8_t *buf) {
    const int bx = 5, by = 4;

    for (int x = 0; x < 24; x++) {
        buf[by * PORT_W + bx + x] = 0;
        buf[(by + 10) * PORT_W + bx + x] = 0;
    }
    for (int y = 0; y < 11; y++) {
        buf[(by + y) * PORT_W + bx] = 0;
        buf[(by + y) * PORT_W + bx + 23] = 0;
    }
    for (int y = 0; y < 5; y++) {
        for (int x = 0; x < 2; x++) {
            buf[(by + 3 + y) * PORT_W + bx + 24 + x] = 0;
        }
    }
    if (have_battery) {
        int fill = (battery_level * 20) / 100;
        for (int y = 0; y < 7; y++) {
            for (int x = 0; x < fill; x++) {
                buf[(by + 2 + y) * PORT_W + bx + 2 + x] = 0;
            }
        }
    }

    blit(buf, PORT_W, PORT_H, 52, 1, bt_bits, BT_W, BT_H, BT_STRIDE, 0);

    const uint8_t bits[4] = {IND_CAPS, IND_NUM, IND_SCROLL, IND_COMPOSE};
    static const uint8_t *const label_bits[4] = {lbl_caps, lbl_num, lbl_scrl, lbl_comp};
    static const int label_w[4] = {LBL_CAPS_W, LBL_NUM_W, LBL_SCRL_W, LBL_COMP_W};
    static const int label_h[4] = {LBL_CAPS_H, LBL_NUM_H, LBL_SCRL_H, LBL_COMP_H};
    static const int label_s[4] = {LBL_CAPS_STRIDE, LBL_NUM_STRIDE, LBL_SCRL_STRIDE,
                                   LBL_COMP_STRIDE};

    for (int i = 0; i < 4; i++) {
        int y = BTN_TOP + i * (BTN_H + BTN_GAP);
        bool on = indicators & bits[i];
        blit(buf, PORT_W, PORT_H, BTN_X + (BTN_W - label_w[i]) / 2,
             y + (BTN_H - label_h[i]) / 2, label_bits[i], label_w[i], label_h[i], label_s[i],
             on ? 255 : 0);
    }

    blit(buf, PORT_W, PORT_H, (PORT_W - LOGO_W) / 2, PORT_H - LOGO_H, logo_bits, LOGO_W, LOGO_H,
         LOGO_STRIDE, 0);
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

    draw_buttons(&layer);
    lv_canvas_finish_layer(src_canvas, &layer);

    compose(lv_canvas_get_draw_buf(src_canvas)->data);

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
