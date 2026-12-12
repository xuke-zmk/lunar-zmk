/*******************************************************************************
 * Size: 18 px
 * Bpp: 1
 * Opts: --font C:\Users\75458\Documents\deepseek-harness\default-workspace\dya-lunar-zmk\fonts\VT323.ttf --range 0x20-0x7E --size 18 --bpp 1 --format lvgl -o C:\Users\75458\Documents\deepseek-harness\default-workspace\dya-lunar-zmk\fontgen\out\vt323_18.c --force-fast-kern-format
 ******************************************************************************/

#ifdef LV_LVGL_H_INCLUDE_SIMPLE
#include "lvgl.h"
#else
#include "lvgl/lvgl.h"
#endif

#ifndef VT323_18
#define VT323_18 1
#endif

#if VT323_18

/*-----------------
 *    BITMAPS
 *----------------*/

/*Store the image of the glyphs*/
static LV_ATTRIBUTE_LARGE_CONST const uint8_t glyph_bitmap[] = {
    /* U+0020 " " */
    0x0,

    /* U+0021 "!" */
    0xff, 0xfc, 0x30,

    /* U+0022 "\"" */
    0xde, 0xf6,

    /* U+0023 "#" */
    0x6d, 0xbf, 0xdb, 0x6d, 0xbf, 0xdb, 0x6c,

    /* U+0024 "$" */
    0x21, 0xe6, 0xbb, 0xe3, 0x87, 0xcb, 0xed, 0xa7,
    0x88, 0x20,

    /* U+0025 "%" */
    0x47, 0x2a, 0x94, 0x20, 0x82, 0x95, 0x9a, 0x20,

    /* U+0026 "&" */
    0x71, 0x45, 0x19, 0x65, 0xdd, 0xb6, 0xd9, 0xb0,

    /* U+0027 "'" */
    0xfc,

    /* U+0028 "(" */
    0x29, 0x2d, 0xb6, 0x49, 0x10,

    /* U+0029 ")" */
    0x89, 0x26, 0xdb, 0x49, 0x40,

    /* U+002A "*" */
    0x21, 0x3e, 0x62, 0x7c, 0x80,

    /* U+002B "+" */
    0x30, 0xc3, 0x3f, 0x30, 0xc3, 0x0,

    /* U+002C "," */
    0xfd, 0x60,

    /* U+002D "-" */
    0xe0,

    /* U+002E "." */
    0xfc,

    /* U+002F "/" */
    0xc, 0x30, 0xc6, 0x10, 0xc3, 0x8, 0x61, 0x8c,
    0x30,

    /* U+0030 "0" */
    0x60, 0x15, 0xbd, 0xef, 0x6a, 0x53, 0x0,

    /* U+0031 "1" */
    0x31, 0x9c, 0x63, 0x18, 0xc6, 0x37, 0xc0,

    /* U+0032 "2" */
    0x74, 0xa2, 0x10, 0x88, 0xcc, 0x67, 0xc0,

    /* U+0033 "3" */
    0x72, 0xb6, 0x31, 0x9c, 0x7b, 0x53, 0x80,

    /* U+0034 "4" */
    0x1c, 0x18, 0xb1, 0x64, 0xc9, 0xbf, 0x86, 0xc,
    0x18,

    /* U+0035 "5" */
    0xfb, 0xc, 0x3c, 0xd3, 0x60, 0xe6, 0x91, 0xc0,

    /* U+0036 "6" */
    0x38, 0xc, 0x30, 0xc3, 0xec, 0xf3, 0xcc, 0xe0,

    /* U+0037 "7" */
    0xf8, 0x42, 0x31, 0x8, 0xcc, 0x63, 0x0,

    /* U+0038 "8" */
    0x72, 0xb7, 0xbd, 0xbb, 0x7b, 0xdb, 0x80,

    /* U+0039 "9" */
    0x31, 0xd, 0xb7, 0xdd, 0xf0, 0xc6, 0x1, 0xc0,

    /* U+003A ":" */
    0xfc, 0x3f,

    /* U+003B ";" */
    0xfc, 0x3f, 0x58,

    /* U+003C "<" */
    0x11, 0x36, 0x4c, 0x63, 0x11,

    /* U+003D "=" */
    0xf8, 0x1, 0xf0,

    /* U+003E ">" */
    0xc4, 0x63, 0x11, 0x36, 0x4c,

    /* U+003F "?" */
    0x71, 0x4c, 0xc3, 0xc, 0xc3, 0x0, 0x0, 0xc0,

    /* U+0040 "@" */
    0x71, 0x69, 0xa7, 0xa6, 0x9a, 0x67, 0x41, 0x7,
    0x80,

    /* U+0041 "A" */
    0x30, 0xc7, 0x1e, 0x7b, 0x3f, 0xf3, 0xcf, 0x30,

    /* U+0042 "B" */
    0xfb, 0x2c, 0xf3, 0xcf, 0xec, 0xf3, 0xcf, 0xe0,

    /* U+0043 "C" */
    0x38, 0xa6, 0xf0, 0xc3, 0xc, 0x1b, 0x28, 0xe0,

    /* U+0044 "D" */
    0xf3, 0x4d, 0xb3, 0xcf, 0x3c, 0xf6, 0xdb, 0xc0,

    /* U+0045 "E" */
    0xfe, 0x31, 0x8c, 0x7f, 0x18, 0xc7, 0xc0,

    /* U+0046 "F" */
    0xfe, 0x31, 0x8c, 0x7f, 0x18, 0xc6, 0x0,

    /* U+0047 "G" */
    0x38, 0xa6, 0xf0, 0xc3, 0x7c, 0xdb, 0x6c, 0xe0,

    /* U+0048 "H" */
    0xcf, 0x3c, 0xf3, 0xcf, 0xfc, 0xf3, 0xcf, 0x30,

    /* U+0049 "I" */
    0xed, 0xb6, 0xdb, 0x7c,

    /* U+004A "J" */
    0x38, 0xc6, 0x31, 0x8c, 0x7b, 0x53, 0x80,

    /* U+004B "K" */
    0xcf, 0x3c, 0xfc, 0xe3, 0x8f, 0x33, 0xcf, 0x30,

    /* U+004C "L" */
    0xc6, 0x31, 0x8c, 0x63, 0x18, 0xc7, 0xc0,

    /* U+004D "M" */
    0xcf, 0x3f, 0xff, 0xff, 0xbe, 0xfb, 0xcf, 0x30,

    /* U+004E "N" */
    0xcf, 0x3e, 0xfb, 0xff, 0xfd, 0xf7, 0xdf, 0x30,

    /* U+004F "O" */
    0x71, 0x4c, 0xf3, 0xcf, 0x3c, 0xf3, 0xcd, 0xc0,

    /* U+0050 "P" */
    0xfb, 0x2c, 0xf3, 0xcf, 0xec, 0x30, 0xc3, 0x0,

    /* U+0051 "Q" */
    0x71, 0x4d, 0xb3, 0xcf, 0x3c, 0xf6, 0xd9, 0xc1,
    0x86, 0xc,

    /* U+0052 "R" */
    0xfb, 0x6d, 0xf6, 0xdb, 0xcd, 0xb6, 0xdb, 0x30,

    /* U+0053 "S" */
    0x79, 0x2c, 0xf0, 0xc1, 0xf0, 0xf3, 0x49, 0xe0,

    /* U+0054 "T" */
    0xfc, 0xc3, 0xc, 0x30, 0xc3, 0xc, 0x30, 0xc0,

    /* U+0055 "U" */
    0xcf, 0x3c, 0xf3, 0xcf, 0x3c, 0xf3, 0xcd, 0xe0,

    /* U+0056 "V" */
    0xcf, 0x3c, 0xf3, 0xcf, 0x37, 0x9c, 0x70, 0xc0,

    /* U+0057 "W" */
    0xef, 0xbe, 0xfb, 0xed, 0xa7, 0x9e, 0x79, 0x20,

    /* U+0058 "X" */
    0xcf, 0x3c, 0xd2, 0x48, 0xc4, 0xb3, 0xcf, 0x30,

    /* U+0059 "Y" */
    0xcf, 0x3c, 0xde, 0x79, 0xc3, 0xc, 0x30, 0xc0,

    /* U+005A "Z" */
    0xf8, 0x42, 0x31, 0x19, 0x98, 0xc7, 0xc0,

    /* U+005B "[" */
    0xfb, 0x6d, 0xb6, 0xdb, 0x70,

    /* U+005C "\\" */
    0xc3, 0xc, 0x18, 0x20, 0xc3, 0x4, 0x18, 0x60,
    0xc3,

    /* U+005D "]" */
    0xed, 0xb6, 0xdb, 0x6d, 0xf0,

    /* U+005E "^" */
    0x30, 0xc7, 0x1e, 0x7b, 0x30,

    /* U+005F "_" */
    0xfc,

    /* U+0060 "`" */
    0xfc,

    /* U+0061 "a" */
    0x70, 0x61, 0x9e, 0xd9, 0x27, 0xc0,

    /* U+0062 "b" */
    0xc3, 0xc, 0x3c, 0xd3, 0xec, 0xf6, 0x82, 0xc0,

    /* U+0063 "c" */
    0x38, 0xa6, 0xf0, 0x6c, 0xa3, 0x80,

    /* U+0064 "d" */
    0xc, 0x30, 0xcf, 0x4d, 0x38, 0xd3, 0x4c, 0xf0,

    /* U+0065 "e" */
    0x38, 0xcd, 0x9f, 0xf6, 0x4, 0xe, 0x0,

    /* U+0066 "f" */
    0x7c, 0xcf, 0xcc, 0xcc, 0xce,

    /* U+0067 "g" */
    0x3d, 0x3c, 0xf3, 0xcf, 0x73, 0xc6, 0x18, 0xe0,

    /* U+0068 "h" */
    0xc3, 0xc, 0x3e, 0xcb, 0x3c, 0xf3, 0xcf, 0x30,

    /* U+0069 "i" */
    0x30, 0x0, 0xe3, 0x18, 0xc6, 0x37, 0xc0,

    /* U+006A "j" */
    0x30, 0x7, 0x33, 0x33, 0x33, 0x66, 0xc0,

    /* U+006B "k" */
    0xc3, 0xc, 0x36, 0xf3, 0xce, 0x3c, 0xd3, 0x70,

    /* U+006C "l" */
    0x71, 0x8c, 0x63, 0x18, 0xc6, 0x37, 0xc0,

    /* U+006D "m" */
    0xfa, 0xae, 0xfb, 0xef, 0xbe, 0xc0,

    /* U+006E "n" */
    0xfb, 0x2c, 0xf3, 0xcf, 0x3c, 0xc0,

    /* U+006F "o" */
    0x73, 0x3c, 0xf3, 0xcd, 0x47, 0x0,

    /* U+0070 "p" */
    0xf3, 0x4f, 0xb3, 0xdb, 0x6f, 0x30, 0xc3, 0x0,

    /* U+0071 "q" */
    0x3c, 0xb6, 0xf3, 0x4d, 0xb3, 0xc3, 0xc, 0x30,

    /* U+0072 "r" */
    0xf9, 0xa6, 0xd8, 0x61, 0x8f, 0x0,

    /* U+0073 "s" */
    0x7a, 0x30, 0xe1, 0x8b, 0xc0,

    /* U+0074 "t" */
    0x30, 0xc3, 0x3f, 0x30, 0xc3, 0xc, 0x30, 0x70,

    /* U+0075 "u" */
    0xcf, 0x3c, 0xf3, 0xcd, 0x37, 0xc0,

    /* U+0076 "v" */
    0xcf, 0x3c, 0xde, 0x71, 0xc3, 0x0,

    /* U+0077 "w" */
    0xef, 0xbe, 0xde, 0x79, 0xe4, 0x80,

    /* U+0078 "x" */
    0xde, 0xf6, 0x6d, 0xef, 0x60,

    /* U+0079 "y" */
    0xcf, 0x3c, 0xde, 0x78, 0xe3, 0xc, 0x33, 0x80,

    /* U+007A "z" */
    0xf8, 0xc6, 0xcc, 0x63, 0xe0,

    /* U+007B "{" */
    0x36, 0x66, 0x66, 0xc6, 0x66, 0x63,

    /* U+007C "|" */
    0xff, 0xff, 0xff, 0xc0,

    /* U+007D "}" */
    0xc6, 0x66, 0x66, 0x36, 0x66, 0x6c,

    /* U+007E "~" */
    0x65, 0xf7, 0xfe, 0x9a, 0x60
};


/*---------------------
 *  GLYPH DESCRIPTION
 *--------------------*/

static const lv_font_fmt_txt_glyph_dsc_t glyph_dsc[] = {
    {.bitmap_index = 0, .adv_w = 0, .box_w = 0, .box_h = 0, .ofs_x = 0, .ofs_y = 0} /* id = 0 reserved */,
    {.bitmap_index = 0, .adv_w = 115, .box_w = 1, .box_h = 1, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 1, .adv_w = 115, .box_w = 2, .box_h = 10, .ofs_x = 3, .ofs_y = 0},
    {.bitmap_index = 4, .adv_w = 115, .box_w = 5, .box_h = 3, .ofs_x = 1, .ofs_y = 8},
    {.bitmap_index = 6, .adv_w = 115, .box_w = 6, .box_h = 9, .ofs_x = 1, .ofs_y = 1},
    {.bitmap_index = 13, .adv_w = 115, .box_w = 6, .box_h = 13, .ofs_x = 1, .ofs_y = -2},
    {.bitmap_index = 23, .adv_w = 115, .box_w = 6, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 31, .adv_w = 115, .box_w = 6, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 39, .adv_w = 115, .box_w = 2, .box_h = 3, .ofs_x = 3, .ofs_y = 8},
    {.bitmap_index = 40, .adv_w = 115, .box_w = 3, .box_h = 12, .ofs_x = 2, .ofs_y = -1},
    {.bitmap_index = 45, .adv_w = 115, .box_w = 3, .box_h = 12, .ofs_x = 2, .ofs_y = -1},
    {.bitmap_index = 50, .adv_w = 115, .box_w = 5, .box_h = 7, .ofs_x = 1, .ofs_y = 2},
    {.bitmap_index = 55, .adv_w = 115, .box_w = 6, .box_h = 7, .ofs_x = 1, .ofs_y = 1},
    {.bitmap_index = 61, .adv_w = 115, .box_w = 2, .box_h = 6, .ofs_x = 3, .ofs_y = -3},
    {.bitmap_index = 63, .adv_w = 115, .box_w = 3, .box_h = 1, .ofs_x = 2, .ofs_y = 4},
    {.bitmap_index = 64, .adv_w = 115, .box_w = 2, .box_h = 3, .ofs_x = 3, .ofs_y = 0},
    {.bitmap_index = 65, .adv_w = 115, .box_w = 6, .box_h = 12, .ofs_x = 1, .ofs_y = -1},
    {.bitmap_index = 74, .adv_w = 115, .box_w = 5, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 81, .adv_w = 115, .box_w = 5, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 88, .adv_w = 115, .box_w = 5, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 95, .adv_w = 115, .box_w = 5, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 102, .adv_w = 115, .box_w = 7, .box_h = 10, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 111, .adv_w = 115, .box_w = 6, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 119, .adv_w = 115, .box_w = 6, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 127, .adv_w = 115, .box_w = 5, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 134, .adv_w = 115, .box_w = 5, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 141, .adv_w = 115, .box_w = 6, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 149, .adv_w = 115, .box_w = 2, .box_h = 8, .ofs_x = 3, .ofs_y = 0},
    {.bitmap_index = 151, .adv_w = 115, .box_w = 2, .box_h = 11, .ofs_x = 3, .ofs_y = -3},
    {.bitmap_index = 154, .adv_w = 115, .box_w = 4, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 159, .adv_w = 115, .box_w = 5, .box_h = 4, .ofs_x = 1, .ofs_y = 3},
    {.bitmap_index = 162, .adv_w = 115, .box_w = 4, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 167, .adv_w = 115, .box_w = 6, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 175, .adv_w = 115, .box_w = 6, .box_h = 11, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 184, .adv_w = 115, .box_w = 6, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 192, .adv_w = 115, .box_w = 6, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 200, .adv_w = 115, .box_w = 6, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 208, .adv_w = 115, .box_w = 6, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 216, .adv_w = 115, .box_w = 5, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 223, .adv_w = 115, .box_w = 5, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 230, .adv_w = 115, .box_w = 6, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 238, .adv_w = 115, .box_w = 6, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 246, .adv_w = 115, .box_w = 3, .box_h = 10, .ofs_x = 2, .ofs_y = 0},
    {.bitmap_index = 250, .adv_w = 115, .box_w = 5, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 257, .adv_w = 115, .box_w = 6, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 265, .adv_w = 115, .box_w = 5, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 272, .adv_w = 115, .box_w = 6, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 280, .adv_w = 115, .box_w = 6, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 288, .adv_w = 115, .box_w = 6, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 296, .adv_w = 115, .box_w = 6, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 304, .adv_w = 115, .box_w = 6, .box_h = 13, .ofs_x = 1, .ofs_y = -3},
    {.bitmap_index = 314, .adv_w = 115, .box_w = 6, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 322, .adv_w = 115, .box_w = 6, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 330, .adv_w = 115, .box_w = 6, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 338, .adv_w = 115, .box_w = 6, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 346, .adv_w = 115, .box_w = 6, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 354, .adv_w = 115, .box_w = 6, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 362, .adv_w = 115, .box_w = 6, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 370, .adv_w = 115, .box_w = 6, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 378, .adv_w = 115, .box_w = 5, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 385, .adv_w = 115, .box_w = 3, .box_h = 12, .ofs_x = 2, .ofs_y = -1},
    {.bitmap_index = 390, .adv_w = 115, .box_w = 6, .box_h = 12, .ofs_x = 1, .ofs_y = -1},
    {.bitmap_index = 399, .adv_w = 115, .box_w = 3, .box_h = 12, .ofs_x = 2, .ofs_y = -1},
    {.bitmap_index = 404, .adv_w = 115, .box_w = 6, .box_h = 6, .ofs_x = 1, .ofs_y = 4},
    {.bitmap_index = 409, .adv_w = 115, .box_w = 6, .box_h = 1, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 410, .adv_w = 115, .box_w = 2, .box_h = 3, .ofs_x = 2, .ofs_y = 9},
    {.bitmap_index = 411, .adv_w = 115, .box_w = 6, .box_h = 7, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 417, .adv_w = 115, .box_w = 6, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 425, .adv_w = 115, .box_w = 6, .box_h = 7, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 431, .adv_w = 115, .box_w = 6, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 439, .adv_w = 115, .box_w = 7, .box_h = 7, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 446, .adv_w = 115, .box_w = 4, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 451, .adv_w = 115, .box_w = 6, .box_h = 10, .ofs_x = 1, .ofs_y = -3},
    {.bitmap_index = 459, .adv_w = 115, .box_w = 6, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 467, .adv_w = 115, .box_w = 5, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 474, .adv_w = 115, .box_w = 4, .box_h = 13, .ofs_x = 1, .ofs_y = -3},
    {.bitmap_index = 481, .adv_w = 115, .box_w = 6, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 489, .adv_w = 115, .box_w = 5, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 496, .adv_w = 115, .box_w = 6, .box_h = 7, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 502, .adv_w = 115, .box_w = 6, .box_h = 7, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 508, .adv_w = 115, .box_w = 6, .box_h = 7, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 514, .adv_w = 115, .box_w = 6, .box_h = 10, .ofs_x = 1, .ofs_y = -3},
    {.bitmap_index = 522, .adv_w = 115, .box_w = 6, .box_h = 10, .ofs_x = 1, .ofs_y = -3},
    {.bitmap_index = 530, .adv_w = 115, .box_w = 6, .box_h = 7, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 536, .adv_w = 115, .box_w = 5, .box_h = 7, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 541, .adv_w = 115, .box_w = 6, .box_h = 10, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 549, .adv_w = 115, .box_w = 6, .box_h = 7, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 555, .adv_w = 115, .box_w = 6, .box_h = 7, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 561, .adv_w = 115, .box_w = 6, .box_h = 7, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 567, .adv_w = 115, .box_w = 5, .box_h = 7, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 572, .adv_w = 115, .box_w = 6, .box_h = 10, .ofs_x = 1, .ofs_y = -3},
    {.bitmap_index = 580, .adv_w = 115, .box_w = 5, .box_h = 7, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 585, .adv_w = 115, .box_w = 4, .box_h = 12, .ofs_x = 1, .ofs_y = -1},
    {.bitmap_index = 591, .adv_w = 115, .box_w = 2, .box_h = 13, .ofs_x = 3, .ofs_y = -1},
    {.bitmap_index = 595, .adv_w = 115, .box_w = 4, .box_h = 12, .ofs_x = 1, .ofs_y = -1},
    {.bitmap_index = 601, .adv_w = 115, .box_w = 6, .box_h = 6, .ofs_x = 1, .ofs_y = 3}
};

/*---------------------
 *  CHARACTER MAPPING
 *--------------------*/



/*Collect the unicode lists and glyph_id offsets*/
static const lv_font_fmt_txt_cmap_t cmaps[] =
{
    {
        .range_start = 32, .range_length = 95, .glyph_id_start = 1,
        .unicode_list = NULL, .glyph_id_ofs_list = NULL, .list_length = 0, .type = LV_FONT_FMT_TXT_CMAP_FORMAT0_TINY
    }
};



/*--------------------
 *  ALL CUSTOM DATA
 *--------------------*/

#if LVGL_VERSION_MAJOR == 8
/*Store all the custom data of the font*/
static  lv_font_fmt_txt_glyph_cache_t cache;
#endif

#if LVGL_VERSION_MAJOR >= 8
static const lv_font_fmt_txt_dsc_t font_dsc = {
#else
static lv_font_fmt_txt_dsc_t font_dsc = {
#endif
    .glyph_bitmap = glyph_bitmap,
    .glyph_dsc = glyph_dsc,
    .cmaps = cmaps,
    .kern_dsc = NULL,
    .kern_scale = 0,
    .cmap_num = 1,
    .bpp = 1,
    .kern_classes = 0,
    .bitmap_format = 0,
#if LVGL_VERSION_MAJOR == 8
    .cache = &cache
#endif
};



/*-----------------
 *  PUBLIC FONT
 *----------------*/

/*Initialize a public general font descriptor*/
#if LVGL_VERSION_MAJOR >= 8
const lv_font_t vt323_18 = {
#else
lv_font_t vt323_18 = {
#endif
    .get_glyph_dsc = lv_font_get_glyph_dsc_fmt_txt,    /*Function pointer to get glyph's data*/
    .get_glyph_bitmap = lv_font_get_bitmap_fmt_txt,    /*Function pointer to get glyph's bitmap*/
    .line_height = 15,          /*The maximum line height required by the font*/
    .base_line = 3,             /*Baseline measured from the bottom of the line*/
#if !(LVGL_VERSION_MAJOR == 6 && LVGL_VERSION_MINOR == 0)
    .subpx = LV_FONT_SUBPX_NONE,
#endif
#if LV_VERSION_CHECK(7, 4, 0) || LVGL_VERSION_MAJOR >= 8
    .underline_position = -2,
    .underline_thickness = 1,
#endif
    .dsc = &font_dsc,          /*The custom font data. Will be accessed by `get_glyph_bitmap/dsc` */
#if LV_VERSION_CHECK(8, 2, 0) || LVGL_VERSION_MAJOR >= 9
    .fallback = NULL,
#endif
    .user_data = NULL,
};



#endif /*#if VT323_18*/

