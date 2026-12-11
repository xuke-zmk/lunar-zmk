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

/* 蓝牙图标：nice-view-elemental 12x17 */
static const uint8_t bt_bits[] = {
    0x0f, 0x00, 0x3f, 0xc0, 0x7f, 0xe0, 0x7b, 0xe0, 0xf9, 0xf0, 0xfa, 0xf0,
    0xeb, 0x70, 0xf2, 0xf0, 0xf9, 0xf0, 0xf2, 0xf0, 0xeb, 0x70, 0xfa, 0xf0,
    0xf9, 0xf0, 0x7b, 0xe0, 0x7f, 0xe0, 0x3f, 0xc0, 0x0f, 0x00,
};

#define BT_W 12
#define BT_H 17
#define BT_STRIDE 2

static const uint8_t lbl_caps[] = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xff, 0xc0, 0x40, 0x0e, 0x0f, 0xfc,
    0x80, 0x20, 0xe0, 0x11, 0x08, 0x00, 0x80, 0x01, 0x50, 0x0e, 0x04, 0x00,
    0x80, 0x01, 0x50, 0x04, 0x02, 0x00, 0xff, 0xc2, 0x48, 0x24, 0x81, 0x00,
    0x00, 0x42, 0x48, 0x15, 0x00, 0x80, 0x00, 0x47, 0xfe, 0x0e, 0x01, 0x00,
    0x00, 0x42, 0x08, 0x04, 0x02, 0x00, 0x00, 0x42, 0x08, 0x04, 0x04, 0x00,
    0xff, 0xc4, 0x04, 0x04, 0x08, 0x00, 0x80, 0x24, 0x04, 0x04, 0x0f, 0xfc,
    0x80, 0x0c, 0x06, 0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};

#define LBL_CAPS_W 46
#define LBL_CAPS_H 15
#define LBL_CAPS_STRIDE 6

static const uint8_t lbl_num[] = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0xc0, 0x6c, 0x06, 0xc0, 0x60, 0xe0, 0x6c,
    0x06, 0xe0, 0xe0, 0xa0, 0x66, 0x0c, 0xa0, 0xa0, 0x90, 0x66, 0x0c, 0x91,
    0x20, 0x88, 0x66, 0x0c, 0x91, 0x20, 0x84, 0x63, 0x18, 0x8a, 0x20, 0x82,
    0x63, 0x18, 0x84, 0x20, 0x81, 0x61, 0x50, 0x80, 0x20, 0x80, 0xe1, 0x50,
    0x80, 0x20, 0x80, 0x60, 0xa0, 0x80, 0x20, 0x80, 0x60, 0xe0, 0x80, 0x20,
    0x80, 0x60, 0x40, 0x80, 0x20, 0x80, 0x60, 0x40, 0x80, 0x20, 0x00, 0x00,
    0x00, 0x00, 0x00,
};

#define LBL_NUM_W 35
#define LBL_NUM_H 15
#define LBL_NUM_STRIDE 5

static const uint8_t lbl_scrl[] = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xff, 0xcf, 0xfc, 0xff, 0x80, 0x80,
    0x80, 0x08, 0x02, 0x80, 0x80, 0x80, 0x40, 0x08, 0x00, 0x80, 0x80, 0x80,
    0x20, 0x08, 0x00, 0x80, 0x80, 0x80, 0x10, 0x0f, 0xfc, 0xff, 0x87, 0xf0,
    0x08, 0x00, 0x04, 0x82, 0x00, 0x80, 0x10, 0x00, 0x04, 0x81, 0x00, 0x80,
    0x20, 0x00, 0x04, 0x80, 0x80, 0x80, 0x40, 0x00, 0x04, 0x80, 0x40, 0x80,
    0x80, 0x0f, 0xfc, 0x80, 0x27, 0xf0, 0xff, 0xc8, 0x02, 0x80, 0x20, 0x80,
    0x00, 0x08, 0x00, 0x80, 0x20, 0x80, 0x00, 0x00, 0x00, 0x80, 0x21, 0xfe,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};

#define LBL_SCRL_W 47
#define LBL_SCRL_H 15
#define LBL_SCRL_STRIDE 6

static const uint8_t lbl_comp[] = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xff, 0xc0, 0x40, 0xc0, 0x60, 0xe0,
    0x80, 0x20, 0xa0, 0xe0, 0xe1, 0x10, 0x80, 0x01, 0x10, 0xa0, 0xa0, 0xe0,
    0x80, 0x02, 0x08, 0x91, 0x20, 0x40, 0xff, 0xc4, 0x44, 0x91, 0x22, 0x48,
    0x00, 0x48, 0x21, 0x45, 0x10, 0xa8, 0x00, 0x44, 0x44, 0x84, 0x20, 0xe0,
    0x00, 0x42, 0x08, 0x80, 0x20, 0x40, 0x00, 0x41, 0x10, 0x80, 0x20, 0x40,
    0xff, 0xc0, 0xa0, 0x80, 0x20, 0x40, 0x80, 0x20, 0x40, 0x80, 0x20, 0x40,
    0x80, 0x00, 0x00, 0x80, 0x20, 0x40, 0x00, 0x00, 0x00, 0x80, 0x20, 0x40,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};

#define LBL_COMP_W 45
#define LBL_COMP_H 15
#define LBL_COMP_STRIDE 6

/* 底部 logo（Saira Condensed） */
static const uint8_t logo_bits[] = {
    0x82, 0x22, 0x21, 0x87, 0x81, 0xf1, 0x11, 0xef, 0xc0, 0x82, 0x22, 0x21,
    0x84, 0x41, 0x11, 0x12, 0x03, 0x00, 0x82, 0x23, 0x21, 0x84, 0x41, 0x09,
    0x12, 0x01, 0x00, 0x82, 0x27, 0x22, 0x44, 0x41, 0x09, 0x12, 0x01, 0x00,
    0x82, 0x24, 0x22, 0x44, 0x41, 0x09, 0x13, 0x01, 0x00, 0x82, 0x24, 0xa2,
    0x44, 0xc1, 0x09, 0x11, 0xe1, 0x00, 0x82, 0x24, 0xa2, 0x44, 0x81, 0x09,
    0x10, 0x21, 0x00, 0x82, 0x26, 0x63, 0xe4, 0xc1, 0x09, 0x10, 0x21, 0x00,
    0x82, 0x24, 0x64, 0x24, 0x41, 0x09, 0x10, 0x21, 0x00, 0x82, 0x24, 0x24,
    0x24, 0x41, 0x11, 0x10, 0x21, 0x00, 0xf1, 0xc0, 0x24, 0x24, 0x41, 0xf0,
    0xe3, 0xc1, 0x00,
};

#define LOGO_W 66
#define LOGO_H 11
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
