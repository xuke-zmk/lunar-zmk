/*
 * 右半（外周侧）状态屏。
 *
 * 竖版 68x160 画布 -> 旋转 270° -> 160x68 输出（这块面板转 90° 装）。
 * 顶部：电量 + 蓝牙图标；中间：4 个圆角按钮（Aurebesh 文字）；底部：Aurebesh logo。
 *
 * 所有文字/图标都是 1bpp 位图，layer 结束后直接写进 L8 画布缓冲，
 * 不产生 LVGL 绘制对象（HEAP_MEM_POOL_SIZE=0，绘制对象多了会分配失败）。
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

/* 蓝牙图标：nice-view-elemental，12x17 1bpp */
static const uint8_t bt_bits[] = {
    0x0f, 0x00, 0x3f, 0xc0, 0x7f, 0xe0, 0x7b, 0xe0, 0xf9, 0xf0, 0xfa, 0xf0,
    0xeb, 0x70, 0xf2, 0xf0, 0xf9, 0xf0, 0xf2, 0xf0, 0xeb, 0x70, 0xfa, 0xf0,
    0xf9, 0xf0, 0x7b, 0xe0, 0x7f, 0xe0, 0x3f, 0xc0, 0x0f, 0x00,
};

#define BT_W 12
#define BT_H 17
#define BT_STRIDE 2

static const uint8_t lbl_caps[] = {
    0xc0, 0x30, 0x07, 0x87, 0x31, 0xc0, 0x30, 0xc0, 0x30, 0x1e, 0x0f, 0x30,
    0xe0, 0x30, 0xc0, 0x3f, 0xfc, 0x0c, 0x30, 0x70, 0x30, 0xc0, 0x3f, 0xf0,
    0x0c, 0x30, 0x38, 0x30, 0xdb, 0x00, 0x00, 0x0c, 0x30, 0x1c, 0x30, 0xdb,
    0x00, 0x00, 0x0c, 0x30, 0x0e, 0x30, 0xdb, 0x00, 0x00, 0x0c, 0x30, 0x07,
    0x30, 0x03, 0x3f, 0xe0, 0x0c, 0x33, 0xc3, 0xb0, 0x03, 0x3f, 0xf8, 0x0c,
    0x33, 0xf1, 0xf0, 0x03, 0x30, 0x1e, 0x0f, 0xf0, 0x78, 0xf0, 0x03, 0x30,
    0x07, 0x87, 0xf0, 0x18, 0x70,
};

#define LBL_CAPS_W 53
#define LBL_CAPS_H 11
#define LBL_CAPS_STRIDE 7

static const uint8_t lbl_num[] = {
    0x38, 0x70, 0x07, 0x03, 0xf8, 0x07, 0xc0, 0x70, 0xf8, 0x07, 0x07, 0xf8,
    0x07, 0xc0, 0x60, 0xf8, 0x07, 0x0f, 0xf8, 0x0f, 0xc0, 0xe0, 0xfc, 0x07,
    0x1c, 0x38, 0x0e, 0x00, 0xe1, 0xdc, 0x07, 0x38, 0x38, 0x1e, 0x00, 0xe1,
    0xce, 0x07, 0x30, 0x38, 0x1c, 0x00, 0xe3, 0x8e, 0x07, 0x00, 0x38, 0x3c,
    0x00, 0xe3, 0x87, 0x07, 0x00, 0x38, 0x38, 0x00, 0xe7, 0x07, 0x07, 0x00,
    0x38, 0x78, 0x00, 0xe7, 0x03, 0x87, 0x00, 0x38, 0x70, 0x00, 0x7e, 0x03,
    0x87, 0x00, 0x38, 0xf0, 0x00, 0x7e, 0x01, 0xc7, 0xff, 0xf8, 0xff, 0xc0,
    0x7c, 0x01, 0xc7, 0xff, 0xf9, 0xff, 0xc0, 0x3c, 0x00, 0xe7, 0xff, 0xf9,
    0xff, 0x80,
};

#define LBL_NUM_W 50
#define LBL_NUM_H 14
#define LBL_NUM_STRIDE 7

static const uint8_t lbl_scrl[] = {
    0x38, 0x03, 0x30, 0x07, 0xff, 0x00, 0x60, 0x1c, 0x03, 0x30, 0x0f, 0xfe,
    0x00, 0x60, 0x0e, 0x03, 0x30, 0x00, 0x1e, 0x00, 0x60, 0x07, 0x03, 0x30,
    0x00, 0x1c, 0x00, 0x60, 0x03, 0x83, 0x36, 0xc0, 0x38, 0x00, 0x60, 0x01,
    0xc3, 0x36, 0xc0, 0x70, 0x00, 0x60, 0x00, 0xe3, 0x36, 0xc0, 0x70, 0x18,
    0x60, 0x60, 0x73, 0x36, 0xc0, 0xe0, 0x3c, 0x60, 0x78, 0x3b, 0x00, 0xc1,
    0xc0, 0x1f, 0x60, 0x7f, 0x1f, 0x00, 0xc3, 0x80, 0x07, 0xe0, 0x0f, 0x8f,
    0x00, 0xc3, 0x80, 0x03, 0xe0, 0x01, 0x07, 0x00, 0xc7, 0x00, 0x00, 0xe0,
};

#define LBL_SCRL_W 52
#define LBL_SCRL_H 12
#define LBL_SCRL_STRIDE 7

static const uint8_t lbl_comp[] = {
    0xe0, 0x00, 0xff, 0x00, 0x0f, 0x0f, 0x38, 0xe0, 0x00, 0xff, 0x80, 0x1f,
    0x1f, 0x38, 0xe0, 0x01, 0xc3, 0x80, 0x1c, 0x38, 0x38, 0xe0, 0x01, 0xc1,
    0xc0, 0x38, 0x38, 0x38, 0xfd, 0x83, 0x81, 0xc0, 0x38, 0x38, 0x38, 0xfd,
    0x83, 0x80, 0xc0, 0x70, 0x30, 0x38, 0xfd, 0x87, 0x00, 0xe0, 0x70, 0x30,
    0x38, 0xfd, 0x87, 0x00, 0xe0, 0xe0, 0x38, 0x38, 0xfd, 0x87, 0x00, 0x70,
    0xe0, 0x38, 0x38, 0x01, 0x8e, 0x00, 0x71, 0xe0, 0x38, 0x38, 0x01, 0x8e,
    0x00, 0x71, 0xe0, 0x1f, 0xf8, 0x01, 0x8f, 0xff, 0xf3, 0xff, 0x1f, 0xf8,
    0x01, 0x87, 0xff, 0xe3, 0xfe, 0x0f, 0xf8,
};

#define LBL_COMP_W 53
#define LBL_COMP_H 13
#define LBL_COMP_STRIDE 7

/* 底部 logo：Aurebesh 单行 LUNAR DUST */
static const uint8_t logo_bits[] = {
    0x14, 0xcb, 0x10, 0xcf, 0x81, 0xf0, 0xc8, 0x42, 0x00, 0x14, 0xcb, 0x10,
    0xcf, 0x03, 0xe0, 0xc8, 0x42, 0x00, 0x15, 0x1b, 0x13, 0x81, 0x00, 0x21,
    0x4c, 0x42, 0x00, 0x15, 0x13, 0x9f, 0x01, 0x00, 0x21, 0x44, 0x42, 0x00,
    0x14, 0x12, 0x9e, 0x02, 0x00, 0x42, 0x46, 0x42, 0x00, 0x14, 0x12, 0x80,
    0x02, 0x01, 0xc0, 0x42, 0x42, 0x00, 0x94, 0x10, 0x80, 0x02, 0x01, 0xc0,
    0x43, 0x52, 0xc0, 0xd4, 0x14, 0x9e, 0x06, 0x00, 0xc0, 0x51, 0x52, 0x80,
    0xf4, 0x1c, 0x9f, 0x04, 0x00, 0x80, 0x59, 0x5b, 0x80, 0x74, 0x0c, 0x11,
    0x8c, 0x01, 0x84, 0x5c, 0xcb, 0x00, 0x37, 0xcc, 0x50, 0xcc, 0x01, 0x87,
    0xce, 0xcf, 0x00, 0x17, 0xcc, 0x50, 0xc8, 0x01, 0x07, 0xc0, 0xc7, 0x00,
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

/* 把 1bpp 位图直接写进 L8 画布缓冲：0 = 黑，255 = 白。零绘制对象、零内存分配。 */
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


#define TOP_H 20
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
        bool on = indicators & bits[i];
        draw_rect(layer, BTN_X, y, BTN_W, BTN_H, on, BUTTON_RADIUS);
    }
}

/* 文字/图标都是位图，在 layer 结束后统一 blit */
static void compose(uint8_t *buf) {
    /* 顶部：电量 */
    int bx = 5, by = 4;
    for (int x = 0; x < 24; x++) {
        buf[(by) * PORT_W + bx + x] = 0;
        buf[(by + 10) * PORT_W + bx + x] = 0;
    }
    for (int y = 0; y < 11; y++) {
        buf[(by + y) * PORT_W + bx] = 0;
        buf[(by + y) * PORT_W + bx + 23] = 0;
    }
    /* 电极 */
    for (int y = 0; y < 5; y++) {
        for (int x = 0; x < 2; x++) {
            buf[(by + 3 + y) * PORT_W + bx + 24 + x] = 0;
        }
    }
    /* 电量填充 */
    if (have_battery) {
        int fill = (battery_level * 20) / 100;
        for (int y = 0; y < 7; y++) {
            for (int x = 0; x < fill; x++) {
                buf[(by + 2 + y) * PORT_W + bx + 2 + x] = 0;
            }
        }
    }

    /* 蓝牙图标 */
    blit(buf, PORT_W, PORT_H, 52, 1, bt_bits, BT_W, BT_H, BT_STRIDE, 0);

    /* 按钮文字（按下时反白） */
    const uint8_t bits[4] = {IND_CAPS, IND_NUM, IND_SCROLL, IND_COMPOSE};
    const struct {
        const uint8_t *bits;
        int w, h, stride;
    } labels[4] = {
        {lbl_caps, LBL_CAPS_W, LBL_CAPS_H, LBL_CAPS_STRIDE},
        {lbl_num, LBL_NUM_W, LBL_NUM_H, LBL_NUM_STRIDE},
        {lbl_scrl, LBL_SCRL_W, LBL_SCRL_H, LBL_SCRL_STRIDE},
        {lbl_comp, LBL_COMP_W, LBL_COMP_H, LBL_COMP_STRIDE},
    };

    for (int i = 0; i < 4; i++) {
        int y = BTN_TOP + i * (BTN_H + BTN_GAP);
        bool on = indicators & bits[i];
        int tx = BTN_X + (BTN_W - labels[i].w) / 2;
        int ty = y + (BTN_H - labels[i].h) / 2;
        blit(buf, PORT_W, PORT_H, tx, ty, labels[i].bits, labels[i].w, labels[i].h,
             labels[i].stride, on ? 255 : 0);
    }

    /* 底部 logo，贴下边缘 */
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

    uint8_t *buf = lv_canvas_get_draw_buf(src_canvas)->data;
    compose(buf);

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
