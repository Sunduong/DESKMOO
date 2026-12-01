/*******************************************************************************
 * Size: 10 px
 * Bpp: 1
 * Opts: --font /fonts/Tomorrow_Night.ttf -o /fonts/deskmoo_font_medium_data.c --size 10 --bpp 1 --format lvgl --no-compress --range 0x20-0x7E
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

#ifndef DESKMOO_FONT_MEDIUM_DATA
#define DESKMOO_FONT_MEDIUM_DATA 1
#endif

#if DESKMOO_FONT_MEDIUM_DATA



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
    0xde, 0xf7, 0xb0,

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
    0x3c, 0x3f, 0x19, 0x8f, 0x83, 0x9b, 0xef, 0xbf,
    0x86, 0xff, 0x3f, 0x00,

    /* U+0027 "'" */
    0xff,

    /* U+0028 "(" */
    0x3b, 0xf9, 0x8c, 0x63, 0x1c, 0x79, 0xc0,

    /* U+0029 ")" */
    0xe7, 0x8e, 0x31, 0x8c, 0x67, 0xf7, 0x00,

    /* U+002A "*" */
    0x18, 0xdb, 0xff, 0x7e, 0xff, 0xdb, 0x18,

    /* U+002B "+" */
    0x18, 0x18, 0x18, 0xff, 0xff, 0x18, 0x18, 0x18,

    /* U+002C "," */
    0x6f, 0xe0,

    /* U+002D "-" */
    0xff, 0xff,

    /* U+002E "." */
    0xf0,

    /* U+002F "/" */
    0x33, 0x37, 0x66, 0xec, 0xcc,

    /* U+0030 "0" */
    0x7d, 0xff, 0x1e, 0x3d, 0xfb, 0xf1, 0xe3, 0xfe,
    0xf8,

    /* U+0031 "1" */
    0x19, 0xf3, 0xe0, 0xc1, 0x83, 0x06, 0x0c, 0xff,
    0xfc,

    /* U+0032 "2" */
    0x7d, 0xff, 0x18, 0x37, 0xff, 0xb0, 0x60, 0xff,
    0xfc,

    /* U+0033 "3" */
    0x7d, 0xff, 0x18, 0x33, 0xe7, 0x81, 0xe3, 0xfe,
    0xf8,

    /* U+0034 "4" */
    0x1e, 0x7d, 0xdf, 0x3c, 0x7f, 0xff, 0x83, 0x06,
    0x0c,

    /* U+0035 "5" */
    0xff, 0xff, 0x06, 0x0f, 0xdf, 0xc1, 0x83, 0xff,
    0xf8,

    /* U+0036 "6" */
    0x7d, 0xff, 0x1e, 0x0f, 0xdf, 0xf1, 0xe3, 0xfe,
    0xf8,

    /* U+0037 "7" */
    0xff, 0xfc, 0x18, 0x30, 0xe3, 0x8e, 0x38, 0xe1,
    0x80,

    /* U+0038 "8" */
    0x7d, 0xff, 0x1e, 0x37, 0xdf, 0xf1, 0xe3, 0xfe,
    0xf8,

    /* U+0039 "9" */
    0x7d, 0xff, 0x1e, 0x3f, 0xef, 0xc1, 0xe3, 0xfe,
    0xf8,

    /* U+003A ":" */
    0xf0, 0x03, 0xc0,

    /* U+003B ";" */
    0x6c, 0x00, 0x03, 0x7f, 0x00,

    /* U+003C "<" */
    0x03, 0x87, 0xcf, 0x9f, 0x0f, 0x81, 0xf0, 0x3e,
    0x07,

    /* U+003D "=" */
    0xff, 0xff, 0x00, 0x00, 0xff, 0xff,

    /* U+003E ">" */
    0xe0, 0x7c, 0x0f, 0x81, 0xf0, 0xf9, 0xf3, 0xe1,
    0xc0,

    /* U+003F "?" */
    0x7d, 0xff, 0x18, 0x30, 0x67, 0xcf, 0x00, 0x30,
    0x60,

    /* U+0040 "@" */
    0x7e, 0xff, 0xc3, 0xdb, 0xdf, 0xdf, 0xc0, 0xc3,
    0xff, 0x7e,

    /* U+0041 "A" */
    0x7d, 0xff, 0x1e, 0x3f, 0xff, 0xf1, 0xe3, 0xc7,
    0x8c,

    /* U+0042 "B" */
    0xfd, 0xff, 0x1e, 0x3f, 0xdf, 0xf1, 0xe3, 0xff,
    0xf8,

    /* U+0043 "C" */
    0x7d, 0xff, 0x1e, 0x0c, 0x18, 0x30, 0x63, 0xfe,
    0xf8,

    /* U+0044 "D" */
    0xfd, 0xff, 0x1e, 0x3c, 0x78, 0xf1, 0xe3, 0xff,
    0xf8,

    /* U+0045 "E" */
    0xff, 0xff, 0x06, 0x0f, 0xdf, 0xb0, 0x60, 0xff,
    0xfc,

    /* U+0046 "F" */
    0xff, 0xff, 0x06, 0x0f, 0xdf, 0xb0, 0x60, 0xc1,
    0x80,

    /* U+0047 "G" */
    0x7d, 0xff, 0x1e, 0x0d, 0xfb, 0xf1, 0xe3, 0xfe,
    0xf8,

    /* U+0048 "H" */
    0xc7, 0x8f, 0x1e, 0x3f, 0xff, 0xf1, 0xe3, 0xc7,
    0x8c,

    /* U+0049 "I" */
    0xff, 0xff, 0x18, 0x18, 0x18, 0x18, 0x18, 0x18,
    0xff, 0xff,

    /* U+004A "J" */
    0x3f, 0x9f, 0xc1, 0x80, 0xc0, 0x60, 0x30, 0x19,
    0x8c, 0xfe, 0x3e, 0x00,

    /* U+004B "K" */
    0xc7, 0x9f, 0x77, 0xcf, 0x1e, 0x3e, 0x6e, 0xcf,
    0x8c,

    /* U+004C "L" */
    0xc1, 0x83, 0x06, 0x0c, 0x18, 0x30, 0x60, 0xff,
    0xfc,

    /* U+004D "M" */
    0x66, 0x66, 0x66, 0xff, 0xff, 0xdb, 0xdb, 0xdb,
    0xc3, 0xc3,

    /* U+004E "N" */
    0xc3, 0xe3, 0xf3, 0xfb, 0xdf, 0xcf, 0xc7, 0xc3,
    0xc3, 0xc3,

    /* U+004F "O" */
    0x7d, 0xff, 0x1e, 0x3c, 0x78, 0xf1, 0xe3, 0xfe,
    0xf8,

    /* U+0050 "P" */
    0xfd, 0xff, 0x1e, 0x3c, 0x78, 0xff, 0xfe, 0xc1,
    0x83, 0x00,

    /* U+0051 "Q" */
    0x7c, 0xfe, 0xc6, 0xc6, 0xc6, 0xc6, 0xc6, 0xce,
    0xfe, 0x7f, 0x03,

    /* U+0052 "R" */
    0xfd, 0xff, 0x1e, 0x3f, 0xff, 0xbe, 0x6e, 0xcf,
    0x8c,

    /* U+0053 "S" */
    0x7d, 0xff, 0x1e, 0x0f, 0xcf, 0xc1, 0xe3, 0xfe,
    0xf8,

    /* U+0054 "T" */
    0xff, 0xff, 0x18, 0x18, 0x18, 0x18, 0x18, 0x18,
    0x18, 0x18,

    /* U+0055 "U" */
    0xc7, 0x8f, 0x1e, 0x3c, 0x78, 0xf1, 0xe3, 0xfe,
    0xf8,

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
    0xff, 0xfc, 0x18, 0x71, 0xc7, 0x1c, 0x70, 0xff,
    0xfc,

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
    0xdb, 0xb0,

    /* U+0061 "a" */
    0x7c, 0xfc, 0x1b, 0xff, 0xf8, 0xf1, 0xff, 0x7e,

    /* U+0062 "b" */
    0xc1, 0x83, 0x06, 0x0f, 0xdf, 0xf1, 0xe3, 0xc7,
    0xff, 0xf0,

    /* U+0063 "c" */
    0x7d, 0xff, 0x1e, 0x0c, 0x18, 0x31, 0xff, 0x7c,

    /* U+0064 "d" */
    0x06, 0x0c, 0x18, 0x37, 0xff, 0xf1, 0xe3, 0xc7,
    0xfd, 0xf8,

    /* U+0065 "e" */
    0x7d, 0xff, 0x1f, 0xff, 0xf8, 0x30, 0x7f, 0x7e,

    /* U+0066 "f" */
    0x3c, 0xfd, 0x9b, 0x0f, 0x9f, 0x18, 0x30, 0x60,
    0xc0,

    /* U+0067 "g" */
    0x07, 0x7f, 0xfe, 0xc6, 0xc6, 0xfe, 0x7e, 0x06,
    0xfe, 0xfc,

    /* U+0068 "h" */
    0xc1, 0x83, 0x06, 0x0f, 0xdf, 0xf1, 0xe3, 0xc7,
    0x8f, 0x18,

    /* U+0069 "i" */
    0xd8, 0x6d, 0xb6, 0xec,

    /* U+006A "j" */
    0x06, 0x0c, 0x00, 0x30, 0x60, 0xc1, 0xe3, 0xfe,
    0xf8,

    /* U+006B "k" */
    0xc1, 0x8f, 0x3e, 0xef, 0x9e, 0x3e, 0x6e, 0xcf,
    0x8c,

    /* U+006C "l" */
    0xdb, 0x6d, 0xb6, 0xdd, 0x80,

    /* U+006D "m" */
    0x66, 0xff, 0xff, 0xdb, 0xdb, 0xdb, 0xdb, 0xc3,
    0xc3,

    /* U+006E "n" */
    0xfd, 0xff, 0x1e, 0x3c, 0x78, 0xf1, 0xe3, 0xc6,

    /* U+006F "o" */
    0x7d, 0xff, 0x1e, 0x3c, 0x78, 0xf1, 0xff, 0x7c,

    /* U+0070 "p" */
    0xfd, 0xff, 0x1e, 0x3c, 0x7f, 0xff, 0x60, 0xc1,
    0x80,

    /* U+0071 "q" */
    0x7f, 0xff, 0x1e, 0x3c, 0x7f, 0xdf, 0x83, 0x06,
    0x0c,

    /* U+0072 "r" */
    0xfd, 0xff, 0x1e, 0x0c, 0x18, 0x30, 0x60, 0xc0,

    /* U+0073 "s" */
    0x7f, 0xff, 0x07, 0xe7, 0xe0, 0xf1, 0xff, 0x7c,

    /* U+0074 "t" */
    0x61, 0x86, 0x3e, 0xf9, 0x86, 0x18, 0x7c, 0xf0,

    /* U+0075 "u" */
    0xc7, 0x8f, 0x1e, 0x3c, 0x78, 0xf1, 0xff, 0x7c,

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
    0xff, 0xfc, 0x38, 0xe3, 0x8e, 0x38, 0x7f, 0xfe,

    /* U+007B "{" */
    0x3e, 0x7c, 0xc3, 0x8e, 0x1c, 0x1c, 0x18, 0x3e,
    0x7c,

    /* U+007C "|" */
    0xff, 0xff, 0xf0,

    /* U+007D "}" */
    0xf9, 0xf0, 0x60, 0xe0, 0xe1, 0xc7, 0x0c, 0xf9,
    0xf0,

    /* U+007E "~" */
    0x73, 0xfb, 0xdf, 0xce
};

/*---------------------
 *  GLYPH DESCRIPTION
 *--------------------*/

static const lv_font_fmt_txt_glyph_dsc_t glyph_dsc[] = {
    {.bitmap_index = 0, .adv_w = 0, .box_w = 0, .box_h = 0, .ofs_x = 0, .ofs_y = 0} /* id = 0 reserved */,
    {.bitmap_index = 0, .adv_w = 96, .box_w = 1, .box_h = 1, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 1, .adv_w = 112, .box_w = 6, .box_h = 10, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 9, .adv_w = 96, .box_w = 5, .box_h = 4, .ofs_x = 0, .ofs_y = 6},
    {.bitmap_index = 12, .adv_w = 144, .box_w = 8, .box_h = 10, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 22, .adv_w = 144, .box_w = 8, .box_h = 12, .ofs_x = 0, .ofs_y = -1},
    {.bitmap_index = 34, .adv_w = 144, .box_w = 8, .box_h = 10, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 44, .adv_w = 160, .box_w = 9, .box_h = 10, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 56, .adv_w = 48, .box_w = 2, .box_h = 4, .ofs_x = 0, .ofs_y = 6},
    {.bitmap_index = 57, .adv_w = 96, .box_w = 5, .box_h = 10, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 64, .adv_w = 96, .box_w = 5, .box_h = 10, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 71, .adv_w = 144, .box_w = 8, .box_h = 7, .ofs_x = 0, .ofs_y = 1},
    {.bitmap_index = 78, .adv_w = 144, .box_w = 8, .box_h = 8, .ofs_x = 0, .ofs_y = 1},
    {.bitmap_index = 86, .adv_w = 64, .box_w = 3, .box_h = 4, .ofs_x = 0, .ofs_y = -2},
    {.bitmap_index = 88, .adv_w = 144, .box_w = 8, .box_h = 2, .ofs_x = 0, .ofs_y = 4},
    {.bitmap_index = 90, .adv_w = 48, .box_w = 2, .box_h = 2, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 91, .adv_w = 80, .box_w = 4, .box_h = 10, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 96, .adv_w = 128, .box_w = 7, .box_h = 10, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 105, .adv_w = 128, .box_w = 7, .box_h = 10, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 114, .adv_w = 128, .box_w = 7, .box_h = 10, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 123, .adv_w = 128, .box_w = 7, .box_h = 10, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 132, .adv_w = 128, .box_w = 7, .box_h = 10, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 141, .adv_w = 128, .box_w = 7, .box_h = 10, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 150, .adv_w = 128, .box_w = 7, .box_h = 10, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 159, .adv_w = 128, .box_w = 7, .box_h = 10, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 168, .adv_w = 128, .box_w = 7, .box_h = 10, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 177, .adv_w = 128, .box_w = 7, .box_h = 10, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 186, .adv_w = 64, .box_w = 2, .box_h = 9, .ofs_x = 1, .ofs_y = 0},
    {.bitmap_index = 189, .adv_w = 64, .box_w = 3, .box_h = 11, .ofs_x = 0, .ofs_y = -2},
    {.bitmap_index = 194, .adv_w = 160, .box_w = 9, .box_h = 8, .ofs_x = 0, .ofs_y = 1},
    {.bitmap_index = 203, .adv_w = 144, .box_w = 8, .box_h = 6, .ofs_x = 0, .ofs_y = 2},
    {.bitmap_index = 209, .adv_w = 160, .box_w = 9, .box_h = 8, .ofs_x = 0, .ofs_y = 1},
    {.bitmap_index = 218, .adv_w = 128, .box_w = 7, .box_h = 10, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 227, .adv_w = 144, .box_w = 8, .box_h = 10, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 237, .adv_w = 128, .box_w = 7, .box_h = 10, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 246, .adv_w = 128, .box_w = 7, .box_h = 10, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 255, .adv_w = 128, .box_w = 7, .box_h = 10, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 264, .adv_w = 128, .box_w = 7, .box_h = 10, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 273, .adv_w = 128, .box_w = 7, .box_h = 10, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 282, .adv_w = 128, .box_w = 7, .box_h = 10, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 291, .adv_w = 128, .box_w = 7, .box_h = 10, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 300, .adv_w = 128, .box_w = 7, .box_h = 10, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 309, .adv_w = 144, .box_w = 8, .box_h = 10, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 319, .adv_w = 160, .box_w = 9, .box_h = 10, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 331, .adv_w = 128, .box_w = 7, .box_h = 10, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 340, .adv_w = 128, .box_w = 7, .box_h = 10, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 349, .adv_w = 144, .box_w = 8, .box_h = 10, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 359, .adv_w = 144, .box_w = 8, .box_h = 10, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 369, .adv_w = 128, .box_w = 7, .box_h = 10, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 378, .adv_w = 128, .box_w = 7, .box_h = 11, .ofs_x = 0, .ofs_y = -1},
    {.bitmap_index = 388, .adv_w = 144, .box_w = 8, .box_h = 11, .ofs_x = 0, .ofs_y = -1},
    {.bitmap_index = 399, .adv_w = 128, .box_w = 7, .box_h = 10, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 408, .adv_w = 128, .box_w = 7, .box_h = 10, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 417, .adv_w = 144, .box_w = 8, .box_h = 10, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 427, .adv_w = 128, .box_w = 7, .box_h = 10, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 436, .adv_w = 144, .box_w = 8, .box_h = 10, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 446, .adv_w = 144, .box_w = 8, .box_h = 10, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 456, .adv_w = 144, .box_w = 8, .box_h = 10, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 466, .adv_w = 144, .box_w = 8, .box_h = 10, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 476, .adv_w = 128, .box_w = 7, .box_h = 10, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 485, .adv_w = 112, .box_w = 6, .box_h = 10, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 493, .adv_w = 80, .box_w = 4, .box_h = 10, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 498, .adv_w = 112, .box_w = 6, .box_h = 10, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 506, .adv_w = 144, .box_w = 8, .box_h = 5, .ofs_x = 0, .ofs_y = 5},
    {.bitmap_index = 511, .adv_w = 144, .box_w = 8, .box_h = 2, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 513, .adv_w = 64, .box_w = 3, .box_h = 4, .ofs_x = 0, .ofs_y = 6},
    {.bitmap_index = 515, .adv_w = 128, .box_w = 7, .box_h = 9, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 523, .adv_w = 128, .box_w = 7, .box_h = 11, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 533, .adv_w = 128, .box_w = 7, .box_h = 9, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 541, .adv_w = 128, .box_w = 7, .box_h = 11, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 551, .adv_w = 128, .box_w = 7, .box_h = 9, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 559, .adv_w = 128, .box_w = 7, .box_h = 10, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 568, .adv_w = 144, .box_w = 8, .box_h = 10, .ofs_x = 0, .ofs_y = -1},
    {.bitmap_index = 578, .adv_w = 128, .box_w = 7, .box_h = 11, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 588, .adv_w = 64, .box_w = 3, .box_h = 10, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 592, .adv_w = 128, .box_w = 7, .box_h = 10, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 601, .adv_w = 128, .box_w = 7, .box_h = 10, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 610, .adv_w = 64, .box_w = 3, .box_h = 11, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 615, .adv_w = 144, .box_w = 8, .box_h = 9, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 624, .adv_w = 128, .box_w = 7, .box_h = 9, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 632, .adv_w = 128, .box_w = 7, .box_h = 9, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 640, .adv_w = 128, .box_w = 7, .box_h = 10, .ofs_x = 0, .ofs_y = -1},
    {.bitmap_index = 649, .adv_w = 128, .box_w = 7, .box_h = 10, .ofs_x = 0, .ofs_y = -1},
    {.bitmap_index = 658, .adv_w = 128, .box_w = 7, .box_h = 9, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 666, .adv_w = 128, .box_w = 7, .box_h = 9, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 674, .adv_w = 112, .box_w = 6, .box_h = 10, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 682, .adv_w = 128, .box_w = 7, .box_h = 9, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 690, .adv_w = 144, .box_w = 8, .box_h = 9, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 699, .adv_w = 144, .box_w = 8, .box_h = 9, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 708, .adv_w = 144, .box_w = 8, .box_h = 9, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 717, .adv_w = 144, .box_w = 8, .box_h = 10, .ofs_x = 0, .ofs_y = -1},
    {.bitmap_index = 727, .adv_w = 128, .box_w = 7, .box_h = 9, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 735, .adv_w = 128, .box_w = 7, .box_h = 10, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 744, .adv_w = 48, .box_w = 2, .box_h = 10, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 747, .adv_w = 128, .box_w = 7, .box_h = 10, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 756, .adv_w = 144, .box_w = 8, .box_h = 4, .ofs_x = 0, .ofs_y = 5}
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
const lv_font_t deskmoo_font_medium_data = {
#else
lv_font_t deskmoo_font_medium_data = {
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



#endif /*#if DESKMOO_FONT_MEDIUM_DATA*/
