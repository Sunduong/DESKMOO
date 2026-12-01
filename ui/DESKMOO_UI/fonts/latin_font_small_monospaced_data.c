/*******************************************************************************
 * Size: 10 px
 * Bpp: 1
 * Opts: --font /fonts/Tomorrow_Night_Monospaced.ttf -o /fonts/latin_font_small_monospaced_data.c --size 10 --bpp 1 --format lvgl --no-compress --range 0x20-0x7E
 ******************************************************************************/

#ifdef __has_include
    #if __has_include("lvgl.h")
        #ifndef LV_LVGL_H_INCLUDE_SIMPLE
            #define LV_LVGL_H_INCLUDE_SIMPLE
        #endif
    #endif
#endif

#ifdef LV_LVGL_H_INCLUDE_SIMPLE
    #include "lvgl.h"
#else
    #include "lvgl/lvgl.h"
#endif

#ifndef LATIN_FONT_SMALL_MONOSPACED_DATA
#define LATIN_FONT_SMALL_MONOSPACED_DATA 1
#endif

#if LATIN_FONT_SMALL_MONOSPACED_DATA



/*-----------------
 *    BITMAPS
 *----------------*/

/*Store the image of the glyphs*/
static LV_ATTRIBUTE_LARGE_CONST const uint8_t glyph_bitmap[] = {
    /* U+0020 " " */
    0x00,

    /* U+0021 "!" */
    0xff, 0xff, 0xde, 0x78, 0xc3, 0x00, 0x30, 0xc0,

    /* U+0022 "\"" */
    0xcf, 0x3c, 0xf3,

    /* U+0023 "#" */
    0x66, 0x66, 0xff, 0xff, 0x66, 0x66, 0xff, 0xff,
    0x66, 0x66,

    /* U+0024 "$" */
    0x18, 0x7e, 0xff, 0xdb, 0xd8, 0xfe, 0x7f, 0x1b,
    0xdb, 0xff, 0x7e, 0x18,

    /* U+0025 "%" */
    0xe0, 0xe3, 0xe7, 0x0e, 0x1c, 0x38, 0x70, 0xe7,
    0xc7, 0x07,

    /* U+0026 "&" */
    0x38, 0x7c, 0x6c, 0x7c, 0x3b, 0x7f, 0xef, 0xc3,
    0xff, 0x7e,

    /* U+0027 "'" */
    0xff,

    /* U+0028 "(" */
    0x3d, 0xfe, 0x30, 0xc3, 0x0c, 0x38, 0x7c, 0xf0,

    /* U+0029 ")" */
    0xf3, 0xe1, 0xc3, 0x0c, 0x30, 0xc7, 0xfb, 0xc0,

    /* U+002A "*" */
    0x18, 0xdb, 0xff, 0x7e, 0xff, 0xdb, 0x18,

    /* U+002B "+" */
    0x18, 0x18, 0x18, 0xff, 0xff, 0x18, 0x18, 0x18,

    /* U+002C "," */
    0x37, 0xec,

    /* U+002D "-" */
    0xff, 0xff,

    /* U+002E "." */
    0xf0,

    /* U+002F "/" */
    0x33, 0x37, 0x66, 0xec, 0xcc,

    /* U+0030 "0" */
    0x7e, 0xff, 0xc3, 0xc3, 0xdb, 0xdb, 0xc3, 0xc3,
    0xff, 0x7e,

    /* U+0031 "1" */
    0x18, 0xf8, 0xf8, 0x18, 0x18, 0x18, 0x18, 0x18,
    0xff, 0xff,

    /* U+0032 "2" */
    0x7e, 0xff, 0xc3, 0x03, 0x7f, 0xfe, 0xc0, 0xc0,
    0xff, 0xff,

    /* U+0033 "3" */
    0x7e, 0xff, 0xc3, 0x03, 0x3f, 0x3e, 0x03, 0xc3,
    0xff, 0x7e,

    /* U+0034 "4" */
    0x1f, 0x3f, 0x73, 0xe3, 0xc3, 0xff, 0xff, 0x03,
    0x03, 0x03,

    /* U+0035 "5" */
    0xff, 0xff, 0xc0, 0xc0, 0xfe, 0xff, 0x03, 0x03,
    0xff, 0xfe,

    /* U+0036 "6" */
    0x7e, 0xff, 0xc3, 0xc0, 0xfe, 0xff, 0xc3, 0xc3,
    0xff, 0x7e,

    /* U+0037 "7" */
    0xff, 0xff, 0x03, 0x07, 0x0e, 0x1c, 0x38, 0x70,
    0xe0, 0xc0,

    /* U+0038 "8" */
    0x7e, 0xff, 0xc3, 0xc3, 0x7e, 0xff, 0xc3, 0xc3,
    0xff, 0x7e,

    /* U+0039 "9" */
    0x7e, 0xff, 0xc3, 0xc3, 0xff, 0x7f, 0x03, 0xc3,
    0xff, 0x7e,

    /* U+003A ":" */
    0xf0, 0x03, 0xc0,

    /* U+003B ";" */
    0x33, 0x00, 0x00, 0x03, 0x7e, 0xc0,

    /* U+003C "<" */
    0x03, 0xc3, 0xf3, 0xe3, 0xe0, 0xf8, 0x0f, 0x80,
    0xfc, 0x0f,

    /* U+003D "=" */
    0xff, 0xff, 0x00, 0x00, 0xff, 0xff,

    /* U+003E ">" */
    0xf0, 0x3f, 0x01, 0xf0, 0x1f, 0x07, 0xc7, 0xcf,
    0xc3, 0xc0,

    /* U+003F "?" */
    0x7e, 0xff, 0xc3, 0x03, 0x03, 0x1f, 0x1e, 0x00,
    0x18, 0x18,

    /* U+0040 "@" */
    0x7e, 0xff, 0xc3, 0xdb, 0xdf, 0xdf, 0xc0, 0xc3,
    0xff, 0x7e,

    /* U+0041 "A" */
    0x7e, 0xff, 0xc3, 0xc3, 0xff, 0xff, 0xc3, 0xc3,
    0xc3, 0xc3,

    /* U+0042 "B" */
    0xfe, 0xff, 0xc3, 0xc3, 0xfe, 0xff, 0xc3, 0xc3,
    0xff, 0xfe,

    /* U+0043 "C" */
    0x7e, 0xff, 0xc3, 0xc0, 0xc0, 0xc0, 0xc0, 0xc3,
    0xff, 0x7e,

    /* U+0044 "D" */
    0xfe, 0xff, 0xc3, 0xc3, 0xc3, 0xc3, 0xc3, 0xc3,
    0xff, 0xfe,

    /* U+0045 "E" */
    0xff, 0xff, 0xc0, 0xc0, 0xfe, 0xfe, 0xc0, 0xc0,
    0xff, 0xff,

    /* U+0046 "F" */
    0xff, 0xff, 0xc0, 0xc0, 0xfe, 0xfe, 0xc0, 0xc0,
    0xc0, 0xc0,

    /* U+0047 "G" */
    0x7e, 0xff, 0xc3, 0xc0, 0xcf, 0xcf, 0xc3, 0xc3,
    0xff, 0x7e,

    /* U+0048 "H" */
    0xc3, 0xc3, 0xc3, 0xc3, 0xff, 0xff, 0xc3, 0xc3,
    0xc3, 0xc3,

    /* U+0049 "I" */
    0xff, 0xff, 0x18, 0x18, 0x18, 0x18, 0x18, 0x18,
    0xff, 0xff,

    /* U+004A "J" */
    0x7f, 0x7f, 0x06, 0x06, 0x06, 0x06, 0x06, 0xc6,
    0xfe, 0x7c,

    /* U+004B "K" */
    0xc3, 0xc7, 0xce, 0xdc, 0xf8, 0xf8, 0xdc, 0xce,
    0xc7, 0xc3,

    /* U+004C "L" */
    0xc0, 0xc0, 0xc0, 0xc0, 0xc0, 0xc0, 0xc0, 0xc0,
    0xff, 0xff,

    /* U+004D "M" */
    0x66, 0x66, 0x66, 0xff, 0xff, 0xdb, 0xdb, 0xdb,
    0xc3, 0xc3,

    /* U+004E "N" */
    0xc3, 0xe3, 0xf3, 0xfb, 0xdf, 0xcf, 0xc7, 0xc3,
    0xc3, 0xc3,

    /* U+004F "O" */
    0x7e, 0xff, 0xc3, 0xc3, 0xc3, 0xc3, 0xc3, 0xc3,
    0xff, 0x7e,

    /* U+0050 "P" */
    0xfe, 0xff, 0xc3, 0xc3, 0xc3, 0xc3, 0xff, 0xfe,
    0xc0, 0xc0, 0xc0,

    /* U+0051 "Q" */
    0x7e, 0xff, 0xc3, 0xc3, 0xc3, 0xc3, 0xc3, 0xc3,
    0xfe, 0x7f, 0x03,

    /* U+0052 "R" */
    0xfe, 0xff, 0xc3, 0xc3, 0xff, 0xfe, 0xdc, 0xce,
    0xc7, 0xc3,

    /* U+0053 "S" */
    0x7e, 0xff, 0xc3, 0xc0, 0xfe, 0x7f, 0x03, 0xc3,
    0xff, 0x7e,

    /* U+0054 "T" */
    0xff, 0xff, 0x18, 0x18, 0x18, 0x18, 0x18, 0x18,
    0x18, 0x18,

    /* U+0055 "U" */
    0xc3, 0xc3, 0xc3, 0xc3, 0xc3, 0xc3, 0xc3, 0xc3,
    0xff, 0x7e,

    /* U+0056 "V" */
    0xc3, 0xc3, 0xc3, 0xe7, 0x66, 0x7e, 0x3c, 0x3c,
    0x18, 0x18,

    /* U+0057 "W" */
    0xc3, 0xc3, 0xdb, 0xdb, 0xdb, 0xff, 0xff, 0x66,
    0x66, 0x66,

    /* U+0058 "X" */
    0xc3, 0xc3, 0xe7, 0x7e, 0x3c, 0x3c, 0x7e, 0xe7,
    0xc3, 0xc3,

    /* U+0059 "Y" */
    0xc3, 0xc3, 0xc3, 0xe7, 0x7e, 0x3c, 0x18, 0x18,
    0x18, 0x18,

    /* U+005A "Z" */
    0xff, 0xff, 0x07, 0x0e, 0x1c, 0x38, 0x70, 0xe0,
    0xff, 0xff,

    /* U+005B "[" */
    0xff, 0xfc, 0x30, 0xc3, 0x0c, 0x30, 0xff, 0xf0,

    /* U+005C "\\" */
    0xcc, 0xce, 0x66, 0x73, 0x33,

    /* U+005D "]" */
    0xff, 0xf0, 0xc3, 0x0c, 0x30, 0xc3, 0xff, 0xf0,

    /* U+005E "^" */
    0x18, 0x3c, 0x7e, 0xe7, 0xc3,

    /* U+005F "_" */
    0xff, 0xff,

    /* U+0060 "`" */
    0xce, 0x73,

    /* U+0061 "a" */
    0x7e, 0x7f, 0x03, 0x7f, 0xff, 0xc3, 0xc3, 0xff,
    0x7f,

    /* U+0062 "b" */
    0xc0, 0xc0, 0xc0, 0xc0, 0xfe, 0xff, 0xc3, 0xc3,
    0xc3, 0xff, 0xfe,

    /* U+0063 "c" */
    0x7e, 0xff, 0xc3, 0xc0, 0xc0, 0xc0, 0xc3, 0xff,
    0x7e,

    /* U+0064 "d" */
    0x03, 0x03, 0x03, 0x03, 0x7f, 0xff, 0xc3, 0xc3,
    0xc3, 0xff, 0x7f,

    /* U+0065 "e" */
    0x7e, 0xff, 0xc3, 0xff, 0xff, 0xc0, 0xc0, 0xff,
    0x7f,

    /* U+0066 "f" */
    0x3e, 0x7f, 0x63, 0x60, 0xfc, 0xfc, 0x60, 0x60,
    0x60, 0x60,

    /* U+0067 "g" */
    0x07, 0x7f, 0xfe, 0xc6, 0xc6, 0xfe, 0x7e, 0x06,
    0xfe, 0xfc,

    /* U+0068 "h" */
    0xc0, 0xc0, 0xc0, 0xc0, 0xfe, 0xff, 0xc3, 0xc3,
    0xc3, 0xc3, 0xc3,

    /* U+0069 "i" */
    0x66, 0x0e, 0xe6, 0x66, 0x73,

    /* U+006A "j" */
    0x03, 0x03, 0x00, 0x03, 0x03, 0x03, 0x03, 0xc3,
    0xff, 0x7e,

    /* U+006B "k" */
    0xc0, 0xc3, 0xc7, 0xce, 0xdc, 0xf8, 0xfc, 0xce,
    0xc7, 0xc3,

    /* U+006C "l" */
    0xee, 0x66, 0x66, 0x66, 0x67, 0x30,

    /* U+006D "m" */
    0x66, 0xff, 0xff, 0xdb, 0xdb, 0xdb, 0xdb, 0xc3,
    0xc3,

    /* U+006E "n" */
    0xfe, 0xff, 0xc3, 0xc3, 0xc3, 0xc3, 0xc3, 0xc3,
    0xc3,

    /* U+006F "o" */
    0x7e, 0xff, 0xc3, 0xc3, 0xc3, 0xc3, 0xc3, 0xff,
    0x7e,

    /* U+0070 "p" */
    0xfe, 0xff, 0xc3, 0xc3, 0xc3, 0xff, 0xfe, 0xc0,
    0xc0, 0xc0,

    /* U+0071 "q" */
    0x7f, 0xff, 0xc3, 0xc3, 0xc3, 0xff, 0x7f, 0x03,
    0x03, 0x03,

    /* U+0072 "r" */
    0xfe, 0xff, 0xc3, 0xc0, 0xc0, 0xc0, 0xc0, 0xc0,
    0xc0,

    /* U+0073 "s" */
    0x7f, 0xff, 0xc0, 0xfe, 0x7f, 0x03, 0xc3, 0xff,
    0x7e,

    /* U+0074 "t" */
    0x60, 0x60, 0x60, 0xfc, 0xfc, 0x60, 0x60, 0x60,
    0x7f, 0x3f,

    /* U+0075 "u" */
    0xc3, 0xc3, 0xc3, 0xc3, 0xc3, 0xc3, 0xc3, 0xff,
    0x7e,

    /* U+0076 "v" */
    0xc3, 0xc3, 0xe7, 0x66, 0x7e, 0x3c, 0x3c, 0x18,
    0x18,

    /* U+0077 "w" */
    0xc3, 0xc3, 0xdb, 0xdb, 0xdb, 0xdb, 0xff, 0xff,
    0x66,

    /* U+0078 "x" */
    0xc3, 0xc3, 0xe7, 0x7e, 0x3c, 0x7e, 0xe7, 0xc3,
    0xc3,

    /* U+0079 "y" */
    0xc3, 0xc3, 0xe7, 0x7e, 0x3c, 0x18, 0x18, 0x18,
    0x18, 0x18,

    /* U+007A "z" */
    0xff, 0xff, 0x0e, 0x1c, 0x38, 0x70, 0xe0, 0xff,
    0xff,

    /* U+007B "{" */
    0x3c, 0xf3, 0x1c, 0xe3, 0x87, 0x0c, 0x3c, 0xf0,

    /* U+007C "|" */
    0xff, 0xff, 0xf0,

    /* U+007D "}" */
    0xf3, 0xc3, 0x0e, 0x1c, 0x73, 0x8c, 0xf3, 0xc0,

    /* U+007E "~" */
    0x73, 0xfb, 0xdf, 0xce
};

/*---------------------
 *  GLYPH DESCRIPTION
 *--------------------*/

static const lv_font_fmt_txt_glyph_dsc_t glyph_dsc[] = {
    {.bitmap_index = 0, .adv_w = 0, .box_w = 0, .box_h = 0, .ofs_x = 0, .ofs_y = 0} /* id = 0 reserved */,
    {.bitmap_index = 0, .adv_w = 176, .box_w = 1, .box_h = 1, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 1, .adv_w = 176, .box_w = 6, .box_h = 10, .ofs_x = 2, .ofs_y = 0},
    {.bitmap_index = 9, .adv_w = 176, .box_w = 6, .box_h = 4, .ofs_x = 2, .ofs_y = 6},
    {.bitmap_index = 12, .adv_w = 176, .box_w = 8, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 22, .adv_w = 176, .box_w = 8, .box_h = 12, .ofs_x = 1, .ofs_y = -1},
    {.bitmap_index = 34, .adv_w = 176, .box_w = 8, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 44, .adv_w = 176, .box_w = 8, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 54, .adv_w = 176, .box_w = 2, .box_h = 4, .ofs_x = 4, .ofs_y = 6},
    {.bitmap_index = 55, .adv_w = 176, .box_w = 6, .box_h = 10, .ofs_x = 2, .ofs_y = 0},
    {.bitmap_index = 63, .adv_w = 176, .box_w = 6, .box_h = 10, .ofs_x = 2, .ofs_y = 0},
    {.bitmap_index = 71, .adv_w = 176, .box_w = 8, .box_h = 7, .ofs_x = 1, .ofs_y = 1},
    {.bitmap_index = 78, .adv_w = 176, .box_w = 8, .box_h = 8, .ofs_x = 1, .ofs_y = 1},
    {.bitmap_index = 86, .adv_w = 176, .box_w = 4, .box_h = 4, .ofs_x = 3, .ofs_y = -2},
    {.bitmap_index = 88, .adv_w = 176, .box_w = 8, .box_h = 2, .ofs_x = 1, .ofs_y = 4},
    {.bitmap_index = 90, .adv_w = 176, .box_w = 2, .box_h = 2, .ofs_x = 4, .ofs_y = 0},
    {.bitmap_index = 91, .adv_w = 176, .box_w = 4, .box_h = 10, .ofs_x = 3, .ofs_y = 0},
    {.bitmap_index = 96, .adv_w = 176, .box_w = 8, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 106, .adv_w = 176, .box_w = 8, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 116, .adv_w = 176, .box_w = 8, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 126, .adv_w = 176, .box_w = 8, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 136, .adv_w = 176, .box_w = 8, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 146, .adv_w = 176, .box_w = 8, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 156, .adv_w = 176, .box_w = 8, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 166, .adv_w = 176, .box_w = 8, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 176, .adv_w = 176, .box_w = 8, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 186, .adv_w = 176, .box_w = 8, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 196, .adv_w = 176, .box_w = 2, .box_h = 9, .ofs_x = 4, .ofs_y = 0},
    {.bitmap_index = 199, .adv_w = 176, .box_w = 4, .box_h = 11, .ofs_x = 3, .ofs_y = -2},
    {.bitmap_index = 205, .adv_w = 176, .box_w = 10, .box_h = 8, .ofs_x = 0, .ofs_y = 1},
    {.bitmap_index = 215, .adv_w = 176, .box_w = 8, .box_h = 6, .ofs_x = 1, .ofs_y = 2},
    {.bitmap_index = 221, .adv_w = 176, .box_w = 10, .box_h = 8, .ofs_x = 0, .ofs_y = 1},
    {.bitmap_index = 231, .adv_w = 176, .box_w = 8, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 241, .adv_w = 176, .box_w = 8, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 251, .adv_w = 176, .box_w = 8, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 261, .adv_w = 176, .box_w = 8, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 271, .adv_w = 176, .box_w = 8, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 281, .adv_w = 176, .box_w = 8, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 291, .adv_w = 176, .box_w = 8, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 301, .adv_w = 176, .box_w = 8, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 311, .adv_w = 176, .box_w = 8, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 321, .adv_w = 176, .box_w = 8, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 331, .adv_w = 176, .box_w = 8, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 341, .adv_w = 176, .box_w = 8, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 351, .adv_w = 176, .box_w = 8, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 361, .adv_w = 176, .box_w = 8, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 371, .adv_w = 176, .box_w = 8, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 381, .adv_w = 176, .box_w = 8, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 391, .adv_w = 176, .box_w = 8, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 401, .adv_w = 176, .box_w = 8, .box_h = 11, .ofs_x = 1, .ofs_y = -1},
    {.bitmap_index = 412, .adv_w = 176, .box_w = 8, .box_h = 11, .ofs_x = 1, .ofs_y = -1},
    {.bitmap_index = 423, .adv_w = 176, .box_w = 8, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 433, .adv_w = 176, .box_w = 8, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 443, .adv_w = 176, .box_w = 8, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 453, .adv_w = 176, .box_w = 8, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 463, .adv_w = 176, .box_w = 8, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 473, .adv_w = 176, .box_w = 8, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 483, .adv_w = 176, .box_w = 8, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 493, .adv_w = 176, .box_w = 8, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 503, .adv_w = 176, .box_w = 8, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 513, .adv_w = 176, .box_w = 6, .box_h = 10, .ofs_x = 2, .ofs_y = 0},
    {.bitmap_index = 521, .adv_w = 176, .box_w = 4, .box_h = 10, .ofs_x = 3, .ofs_y = 0},
    {.bitmap_index = 526, .adv_w = 176, .box_w = 6, .box_h = 10, .ofs_x = 2, .ofs_y = 0},
    {.bitmap_index = 534, .adv_w = 176, .box_w = 8, .box_h = 5, .ofs_x = 1, .ofs_y = 5},
    {.bitmap_index = 539, .adv_w = 176, .box_w = 8, .box_h = 2, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 541, .adv_w = 176, .box_w = 4, .box_h = 4, .ofs_x = 3, .ofs_y = 6},
    {.bitmap_index = 543, .adv_w = 176, .box_w = 8, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 552, .adv_w = 176, .box_w = 8, .box_h = 11, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 563, .adv_w = 176, .box_w = 8, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 572, .adv_w = 176, .box_w = 8, .box_h = 11, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 583, .adv_w = 176, .box_w = 8, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 592, .adv_w = 176, .box_w = 8, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 602, .adv_w = 176, .box_w = 8, .box_h = 10, .ofs_x = 1, .ofs_y = -1},
    {.bitmap_index = 612, .adv_w = 176, .box_w = 8, .box_h = 11, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 623, .adv_w = 176, .box_w = 4, .box_h = 10, .ofs_x = 3, .ofs_y = 0},
    {.bitmap_index = 628, .adv_w = 176, .box_w = 8, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 638, .adv_w = 176, .box_w = 8, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 648, .adv_w = 176, .box_w = 4, .box_h = 11, .ofs_x = 3, .ofs_y = 0},
    {.bitmap_index = 654, .adv_w = 176, .box_w = 8, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 663, .adv_w = 176, .box_w = 8, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 672, .adv_w = 176, .box_w = 8, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 681, .adv_w = 176, .box_w = 8, .box_h = 10, .ofs_x = 1, .ofs_y = -1},
    {.bitmap_index = 691, .adv_w = 176, .box_w = 8, .box_h = 10, .ofs_x = 1, .ofs_y = -1},
    {.bitmap_index = 701, .adv_w = 176, .box_w = 8, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 710, .adv_w = 176, .box_w = 8, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 719, .adv_w = 176, .box_w = 8, .box_h = 10, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 729, .adv_w = 176, .box_w = 8, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 738, .adv_w = 176, .box_w = 8, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 747, .adv_w = 176, .box_w = 8, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 756, .adv_w = 176, .box_w = 8, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 765, .adv_w = 176, .box_w = 8, .box_h = 10, .ofs_x = 1, .ofs_y = -1},
    {.bitmap_index = 775, .adv_w = 176, .box_w = 8, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 784, .adv_w = 176, .box_w = 6, .box_h = 10, .ofs_x = 2, .ofs_y = 0},
    {.bitmap_index = 792, .adv_w = 176, .box_w = 2, .box_h = 10, .ofs_x = 4, .ofs_y = 0},
    {.bitmap_index = 795, .adv_w = 176, .box_w = 6, .box_h = 10, .ofs_x = 2, .ofs_y = 0},
    {.bitmap_index = 803, .adv_w = 176, .box_w = 8, .box_h = 4, .ofs_x = 1, .ofs_y = 5}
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
const lv_font_t latin_font_small_monospaced_data = {
#else
lv_font_t latin_font_small_monospaced_data = {
#endif
    .get_glyph_dsc = lv_font_get_glyph_dsc_fmt_txt,    /*Function pointer to get glyph's data*/
    .get_glyph_bitmap = lv_font_get_bitmap_fmt_txt,    /*Function pointer to get glyph's bitmap*/
    .line_height = 13,          /*The maximum line height required by the font*/
    .base_line = 2,             /*Baseline measured from the bottom of the line*/
#if LV_VERSION_CHECK(9, 6, 0) || LVGL_VERSION_MAJOR >= 10
    .cap_height = 10,           /*Cap height of the font*/
    .x_height = 9,               /*x-height of the font*/
#endif
#if !(LVGL_VERSION_MAJOR == 6 && LVGL_VERSION_MINOR == 0)
    .subpx = LV_FONT_SUBPX_NONE,
#endif
#if LV_VERSION_CHECK(7, 4, 0) || LVGL_VERSION_MAJOR >= 8
    .underline_position = 1,
    .underline_thickness = 1,
#endif

#if LV_VERSION_CHECK(9, 3, 0) || LVGL_VERSION_MAJOR >= 10
    .static_bitmap = 1,    /*Bitmaps are stored as const so they are always static if not compressed */
#endif

    .dsc = &font_dsc,          /*The custom font data. Will be accessed by `get_glyph_bitmap/dsc` */
#if LV_VERSION_CHECK(8, 2, 0) || LVGL_VERSION_MAJOR >= 9
    .fallback = NULL,
#endif
    .user_data = NULL,
};



#endif /*#if LATIN_FONT_SMALL_MONOSPACED_DATA*/
