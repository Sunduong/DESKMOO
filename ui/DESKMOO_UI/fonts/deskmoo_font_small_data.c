/*******************************************************************************
 * Size: 8 px
 * Bpp: 1
 * Opts: --font /fonts/Tomorrow_Night_Uniform.ttf -o /fonts/deskmoo_font_small_data.c --size 8 --bpp 1 --format lvgl --no-compress --range 0x20-0x7E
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

#ifndef DESKMOO_FONT_SMALL_DATA
#define DESKMOO_FONT_SMALL_DATA 1
#endif

#if DESKMOO_FONT_SMALL_DATA



/*-----------------
 *    BITMAPS
 *----------------*/

/*Store the image of the glyphs*/
static LV_ATTRIBUTE_LARGE_CONST const uint8_t glyph_bitmap[] = {
    /* U+0020 " " */
    0x00,

    /* U+0021 "!" */
    0xff, 0xff, 0xde, 0x78, 0x03, 0x0c,

    /* U+0022 "\"" */
    0xcd, 0x9b, 0xbb, 0x30,

    /* U+0023 "#" */
    0x6d, 0xff, 0xfb, 0x66, 0xdf, 0xff, 0xb6,

    /* U+0024 "$" */
    0x7f, 0xff, 0x67, 0xe7, 0xe6, 0xff, 0xfe,

    /* U+0025 "%" */
    0xc7, 0x9c, 0x71, 0xc7, 0x1c, 0xf1, 0x80,

    /* U+0026 "&" */
    0x71, 0xf3, 0x67, 0xc7, 0xf9, 0xff, 0x3c,

    /* U+0027 "'" */
    0x6f, 0xe0,

    /* U+0028 "(" */
    0x3e, 0xff, 0x86, 0x0c, 0x1c, 0x1f, 0x9f,

    /* U+0029 ")" */
    0xf9, 0xf8, 0x38, 0x30, 0x61, 0xff, 0x7c,

    /* U+002A "*" */
    0xdf, 0xdd, 0xfd, 0x80,

    /* U+002B "+" */
    0x30, 0xcf, 0xff, 0x30, 0xc0,

    /* U+002C "," */
    0x6f, 0xe0,

    /* U+002D "-" */
    0xff, 0xf0,

    /* U+002E "." */
    0xf0,

    /* U+002F "/" */
    0x06, 0x1c, 0x71, 0xc7, 0x1c, 0x30, 0x00,

    /* U+0030 "0" */
    0x7d, 0xff, 0x1e, 0xbd, 0x78, 0xff, 0xbe,

    /* U+0031 "1" */
    0x19, 0xf3, 0xe0, 0xc1, 0x83, 0x3f, 0xff,

    /* U+0032 "2" */
    0xfd, 0xfc, 0x1b, 0xff, 0xd8, 0x3f, 0xff,

    /* U+0033 "3" */
    0xfd, 0xfc, 0x19, 0xf3, 0xc0, 0xff, 0xfe,

    /* U+0034 "4" */
    0x1e, 0x7d, 0xdf, 0x3f, 0xff, 0xc1, 0x83,

    /* U+0035 "5" */
    0xff, 0xff, 0x07, 0xef, 0xe0, 0xff, 0xfe,

    /* U+0036 "6" */
    0x7f, 0xff, 0x07, 0xef, 0xf8, 0xff, 0xbe,

    /* U+0037 "7" */
    0xff, 0xfc, 0x38, 0xe3, 0x8e, 0x38, 0x60,

    /* U+0038 "8" */
    0x7d, 0xff, 0x1b, 0xef, 0xf8, 0xff, 0xbe,

    /* U+0039 "9" */
    0x7d, 0xff, 0x1f, 0xf7, 0xe0, 0xff, 0xfe,

    /* U+003A ":" */
    0xf0, 0x0f,

    /* U+003B ";" */
    0x6c, 0x06, 0xfe,

    /* U+003C "<" */
    0x0e, 0x7f, 0xe7, 0xc3, 0xe1, 0xc0,

    /* U+003D "=" */
    0xff, 0xfc, 0x00, 0x0f, 0xff, 0xc0,

    /* U+003E ">" */
    0xe1, 0xf0, 0xf9, 0xff, 0x9c, 0x00,

    /* U+003F "?" */
    0xfd, 0xfc, 0x19, 0xf3, 0xc0, 0x0c, 0x18,

    /* U+0040 "@" */
    0x7d, 0xff, 0x5e, 0xfd, 0xf8, 0x3f, 0xbf,

    /* U+0041 "A" */
    0x7d, 0xff, 0x1f, 0xff, 0xf8, 0xf1, 0xe3,

    /* U+0042 "B" */
    0xfd, 0xff, 0x1f, 0xef, 0xf8, 0xff, 0xfe,

    /* U+0043 "C" */
    0x7d, 0xff, 0x1e, 0x0c, 0x18, 0xff, 0xbe,

    /* U+0044 "D" */
    0xfd, 0xff, 0x1e, 0x3c, 0x78, 0xff, 0xfe,

    /* U+0045 "E" */
    0xff, 0xff, 0x07, 0xef, 0xd8, 0x3f, 0xff,

    /* U+0046 "F" */
    0xff, 0xff, 0x07, 0xef, 0xd8, 0x30, 0x60,

    /* U+0047 "G" */
    0x7f, 0xff, 0x06, 0xfd, 0xf8, 0xff, 0xbe,

    /* U+0048 "H" */
    0xc7, 0x8f, 0x1f, 0xff, 0xf8, 0xf1, 0xe3,

    /* U+0049 "I" */
    0xff, 0xfc, 0xc1, 0x83, 0x06, 0x3f, 0xff,

    /* U+004A "J" */
    0x7e, 0xfc, 0x30, 0x60, 0xd9, 0xbf, 0x3c,

    /* U+004B "K" */
    0xc7, 0x9f, 0x77, 0xcf, 0x9b, 0xb3, 0xe3,

    /* U+004C "L" */
    0xc1, 0x83, 0x06, 0x0c, 0x18, 0x3f, 0xff,

    /* U+004D "M" */
    0x6c, 0xdb, 0xff, 0xfd, 0x78, 0xf1, 0xe3,

    /* U+004E "N" */
    0xc7, 0xcf, 0xdf, 0xfd, 0xf9, 0xf1, 0xe3,

    /* U+004F "O" */
    0x7d, 0xff, 0x1e, 0x3c, 0x78, 0xff, 0xbe,

    /* U+0050 "P" */
    0xfd, 0xff, 0x1e, 0x3f, 0xff, 0xb0, 0x60,

    /* U+0051 "Q" */
    0x7c, 0xfe, 0xc6, 0xc6, 0xc6, 0xce, 0xff, 0x7f,

    /* U+0052 "R" */
    0xfd, 0xff, 0x1e, 0x3f, 0xff, 0xb3, 0xe3,

    /* U+0053 "S" */
    0x7f, 0xff, 0x07, 0xe7, 0xe0, 0xff, 0xfe,

    /* U+0054 "T" */
    0xff, 0xfc, 0xc1, 0x83, 0x06, 0x0c, 0x18,

    /* U+0055 "U" */
    0xc7, 0x8f, 0x1e, 0x3c, 0x78, 0xff, 0xbe,

    /* U+0056 "V" */
    0xc7, 0x8f, 0xbb, 0x67, 0xc7, 0x0e, 0x08,

    /* U+0057 "W" */
    0xc7, 0x8f, 0x1e, 0xbf, 0xff, 0xdb, 0x36,

    /* U+0058 "X" */
    0xc7, 0x8f, 0xbb, 0xe7, 0xdd, 0xf1, 0xe3,

    /* U+0059 "Y" */
    0xc7, 0x8f, 0x1f, 0xf7, 0xe0, 0xff, 0xfe,

    /* U+005A "Z" */
    0xff, 0xfc, 0x38, 0xe3, 0x8e, 0x3f, 0xff,

    /* U+005B "[" */
    0xff, 0xff, 0x06, 0x0c, 0x18, 0x3f, 0xff,

    /* U+005C "\\" */
    0xc1, 0xc1, 0xc1, 0xc1, 0xc1, 0xc1, 0x80,

    /* U+005D "]" */
    0xff, 0xfc, 0x18, 0x30, 0x60, 0xff, 0xff,

    /* U+005E "^" */
    0x23, 0xbf, 0xb0,

    /* U+005F "_" */
    0xff, 0xfc,

    /* U+0060 "`" */
    0xdb, 0xb0,

    /* U+0061 "a" */
    0x7c, 0xfc, 0x1b, 0xff, 0xf8, 0xff, 0xbf,

    /* U+0062 "b" */
    0xc1, 0x83, 0x07, 0xef, 0xf8, 0xff, 0xfe,

    /* U+0063 "c" */
    0x7d, 0xff, 0x1e, 0x0c, 0x7f, 0xdf, 0x00,

    /* U+0064 "d" */
    0x06, 0x0c, 0x1b, 0xff, 0xf8, 0xff, 0xbf,

    /* U+0065 "e" */
    0x7d, 0xff, 0x1f, 0xff, 0xf8, 0x3f, 0xbf,

    /* U+0066 "f" */
    0x3c, 0xfd, 0x9f, 0xcf, 0x8c, 0x18, 0x30,

    /* U+0067 "g" */
    0x7f, 0xff, 0x37, 0xe7, 0x83, 0xbf, 0x7c,

    /* U+0068 "h" */
    0xc1, 0x83, 0x07, 0xef, 0xf8, 0xf1, 0xe3,

    /* U+0069 "i" */
    0xd8, 0x6d, 0xbb,

    /* U+006A "j" */
    0x06, 0x0c, 0x00, 0x30, 0x78, 0xff, 0xbe,

    /* U+006B "k" */
    0xc1, 0x83, 0x1e, 0x7f, 0xdf, 0xb3, 0xe3,

    /* U+006C "l" */
    0xdb, 0x6d, 0xbb,

    /* U+006D "m" */
    0x6d, 0xff, 0xfe, 0xbc, 0x78, 0xf1, 0x80,

    /* U+006E "n" */
    0xc1, 0xfb, 0xfe, 0x3c, 0x78, 0xf1, 0x80,

    /* U+006F "o" */
    0x7d, 0xff, 0x1e, 0x3c, 0x7f, 0xdf, 0x00,

    /* U+0070 "p" */
    0xfd, 0xff, 0x1f, 0xff, 0xd8, 0x30, 0x00,

    /* U+0071 "q" */
    0x7f, 0xff, 0x1f, 0xf7, 0xe0, 0xc1, 0x80,

    /* U+0072 "r" */
    0xc1, 0xfb, 0xfe, 0x3c, 0x18, 0x30, 0x00,

    /* U+0073 "s" */
    0x7f, 0xff, 0x83, 0xe0, 0xff, 0xff, 0x00,

    /* U+0074 "t" */
    0x60, 0xc3, 0xff, 0xf6, 0x0c, 0x1f, 0x9f,

    /* U+0075 "u" */
    0xc7, 0x8f, 0x1e, 0x3c, 0x7f, 0xdf, 0x00,

    /* U+0076 "v" */
    0xc7, 0x8f, 0xbb, 0xe7, 0xc7, 0x0e, 0x00,

    /* U+0077 "w" */
    0xc7, 0x8f, 0x1e, 0xbf, 0xff, 0xdb, 0x00,

    /* U+0078 "x" */
    0xc7, 0xdd, 0xf1, 0xc7, 0xdd, 0xf1, 0x80,

    /* U+0079 "y" */
    0xc7, 0x8f, 0xfb, 0xf0, 0x7f, 0xff, 0x00,

    /* U+007A "z" */
    0xff, 0xfc, 0x71, 0xc7, 0x1f, 0xff, 0x80,

    /* U+007B "{" */
    0x3e, 0xfd, 0x87, 0x0e, 0x0c, 0x1f, 0x9f,

    /* U+007C "|" */
    0x6d, 0xbd, 0xb6,

    /* U+007D "}" */
    0xf9, 0xf8, 0x30, 0x70, 0xe1, 0xbf, 0x7c,

    /* U+007E "~" */
    0x77, 0xff, 0xfe, 0xe0
};

/*---------------------
 *  GLYPH DESCRIPTION
 *--------------------*/

static const lv_font_fmt_txt_glyph_dsc_t glyph_dsc[] = {
    {.bitmap_index = 0, .adv_w = 0, .box_w = 0, .box_h = 0, .ofs_x = 0, .ofs_y = 0} /* id = 0 reserved */,
    {.bitmap_index = 0, .adv_w = 128, .box_w = 1, .box_h = 1, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 1, .adv_w = 128, .box_w = 6, .box_h = 8, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 7, .adv_w = 128, .box_w = 7, .box_h = 4, .ofs_x = 0, .ofs_y = 4},
    {.bitmap_index = 11, .adv_w = 128, .box_w = 7, .box_h = 8, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 18, .adv_w = 128, .box_w = 7, .box_h = 8, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 25, .adv_w = 128, .box_w = 7, .box_h = 7, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 32, .adv_w = 128, .box_w = 7, .box_h = 8, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 39, .adv_w = 128, .box_w = 3, .box_h = 4, .ofs_x = 0, .ofs_y = 4},
    {.bitmap_index = 41, .adv_w = 128, .box_w = 7, .box_h = 8, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 48, .adv_w = 128, .box_w = 7, .box_h = 8, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 55, .adv_w = 128, .box_w = 5, .box_h = 5, .ofs_x = 0, .ofs_y = 2},
    {.bitmap_index = 59, .adv_w = 128, .box_w = 6, .box_h = 6, .ofs_x = 0, .ofs_y = 1},
    {.bitmap_index = 64, .adv_w = 128, .box_w = 3, .box_h = 4, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 66, .adv_w = 128, .box_w = 6, .box_h = 2, .ofs_x = 0, .ofs_y = 3},
    {.bitmap_index = 68, .adv_w = 128, .box_w = 2, .box_h = 2, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 69, .adv_w = 128, .box_w = 7, .box_h = 7, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 76, .adv_w = 128, .box_w = 7, .box_h = 8, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 83, .adv_w = 128, .box_w = 7, .box_h = 8, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 90, .adv_w = 128, .box_w = 7, .box_h = 8, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 97, .adv_w = 128, .box_w = 7, .box_h = 8, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 104, .adv_w = 128, .box_w = 7, .box_h = 8, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 111, .adv_w = 128, .box_w = 7, .box_h = 8, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 118, .adv_w = 128, .box_w = 7, .box_h = 8, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 125, .adv_w = 128, .box_w = 7, .box_h = 8, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 132, .adv_w = 128, .box_w = 7, .box_h = 8, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 139, .adv_w = 128, .box_w = 7, .box_h = 8, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 146, .adv_w = 128, .box_w = 2, .box_h = 8, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 148, .adv_w = 128, .box_w = 3, .box_h = 8, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 151, .adv_w = 128, .box_w = 7, .box_h = 6, .ofs_x = 0, .ofs_y = 1},
    {.bitmap_index = 157, .adv_w = 128, .box_w = 7, .box_h = 6, .ofs_x = 0, .ofs_y = 1},
    {.bitmap_index = 163, .adv_w = 128, .box_w = 7, .box_h = 6, .ofs_x = 0, .ofs_y = 1},
    {.bitmap_index = 169, .adv_w = 128, .box_w = 7, .box_h = 8, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 176, .adv_w = 128, .box_w = 7, .box_h = 8, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 183, .adv_w = 128, .box_w = 7, .box_h = 8, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 190, .adv_w = 128, .box_w = 7, .box_h = 8, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 197, .adv_w = 128, .box_w = 7, .box_h = 8, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 204, .adv_w = 128, .box_w = 7, .box_h = 8, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 211, .adv_w = 128, .box_w = 7, .box_h = 8, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 218, .adv_w = 128, .box_w = 7, .box_h = 8, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 225, .adv_w = 128, .box_w = 7, .box_h = 8, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 232, .adv_w = 128, .box_w = 7, .box_h = 8, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 239, .adv_w = 128, .box_w = 7, .box_h = 8, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 246, .adv_w = 128, .box_w = 7, .box_h = 8, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 253, .adv_w = 128, .box_w = 7, .box_h = 8, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 260, .adv_w = 128, .box_w = 7, .box_h = 8, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 267, .adv_w = 128, .box_w = 7, .box_h = 8, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 274, .adv_w = 128, .box_w = 7, .box_h = 8, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 281, .adv_w = 128, .box_w = 7, .box_h = 8, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 288, .adv_w = 128, .box_w = 7, .box_h = 8, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 295, .adv_w = 128, .box_w = 8, .box_h = 8, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 303, .adv_w = 128, .box_w = 7, .box_h = 8, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 310, .adv_w = 128, .box_w = 7, .box_h = 8, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 317, .adv_w = 128, .box_w = 7, .box_h = 8, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 324, .adv_w = 128, .box_w = 7, .box_h = 8, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 331, .adv_w = 128, .box_w = 7, .box_h = 8, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 338, .adv_w = 128, .box_w = 7, .box_h = 8, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 345, .adv_w = 128, .box_w = 7, .box_h = 8, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 352, .adv_w = 128, .box_w = 7, .box_h = 8, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 359, .adv_w = 128, .box_w = 7, .box_h = 8, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 366, .adv_w = 128, .box_w = 7, .box_h = 8, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 373, .adv_w = 128, .box_w = 7, .box_h = 7, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 380, .adv_w = 128, .box_w = 7, .box_h = 8, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 387, .adv_w = 128, .box_w = 5, .box_h = 4, .ofs_x = 0, .ofs_y = 4},
    {.bitmap_index = 390, .adv_w = 128, .box_w = 7, .box_h = 2, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 392, .adv_w = 128, .box_w = 3, .box_h = 4, .ofs_x = 0, .ofs_y = 4},
    {.bitmap_index = 394, .adv_w = 128, .box_w = 7, .box_h = 8, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 401, .adv_w = 128, .box_w = 7, .box_h = 8, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 408, .adv_w = 128, .box_w = 7, .box_h = 7, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 415, .adv_w = 128, .box_w = 7, .box_h = 8, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 422, .adv_w = 128, .box_w = 7, .box_h = 8, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 429, .adv_w = 128, .box_w = 7, .box_h = 8, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 436, .adv_w = 128, .box_w = 7, .box_h = 8, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 443, .adv_w = 128, .box_w = 7, .box_h = 8, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 450, .adv_w = 128, .box_w = 3, .box_h = 8, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 453, .adv_w = 128, .box_w = 7, .box_h = 8, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 460, .adv_w = 128, .box_w = 7, .box_h = 8, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 467, .adv_w = 128, .box_w = 3, .box_h = 8, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 470, .adv_w = 128, .box_w = 7, .box_h = 7, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 477, .adv_w = 128, .box_w = 7, .box_h = 7, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 484, .adv_w = 128, .box_w = 7, .box_h = 7, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 491, .adv_w = 128, .box_w = 7, .box_h = 7, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 498, .adv_w = 128, .box_w = 7, .box_h = 7, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 505, .adv_w = 128, .box_w = 7, .box_h = 7, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 512, .adv_w = 128, .box_w = 7, .box_h = 7, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 519, .adv_w = 128, .box_w = 7, .box_h = 8, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 526, .adv_w = 128, .box_w = 7, .box_h = 7, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 533, .adv_w = 128, .box_w = 7, .box_h = 7, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 540, .adv_w = 128, .box_w = 7, .box_h = 7, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 547, .adv_w = 128, .box_w = 7, .box_h = 7, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 554, .adv_w = 128, .box_w = 7, .box_h = 7, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 561, .adv_w = 128, .box_w = 7, .box_h = 7, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 568, .adv_w = 128, .box_w = 7, .box_h = 8, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 575, .adv_w = 128, .box_w = 3, .box_h = 8, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 578, .adv_w = 128, .box_w = 7, .box_h = 8, .ofs_x = 0, .ofs_y = 0},
    {.bitmap_index = 585, .adv_w = 128, .box_w = 7, .box_h = 4, .ofs_x = 0, .ofs_y = 4}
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
const lv_font_t deskmoo_font_small_data = {
#else
lv_font_t deskmoo_font_small_data = {
#endif
    .get_glyph_dsc = lv_font_get_glyph_dsc_fmt_txt,    /*Function pointer to get glyph's data*/
    .get_glyph_bitmap = lv_font_get_bitmap_fmt_txt,    /*Function pointer to get glyph's bitmap*/
    .line_height = 8,          /*The maximum line height required by the font*/
    .base_line = 0,             /*Baseline measured from the bottom of the line*/
#if LV_VERSION_CHECK(9, 6, 0) || LVGL_VERSION_MAJOR >= 10
    .cap_height = 0,           /*Cap height of the font*/
    .x_height = 0,               /*x-height of the font*/
#endif
#if !(LVGL_VERSION_MAJOR == 6 && LVGL_VERSION_MINOR == 0)
    .subpx = LV_FONT_SUBPX_NONE,
#endif
#if LV_VERSION_CHECK(7, 4, 0) || LVGL_VERSION_MAJOR >= 8
    .underline_position = 0,
    .underline_thickness = 0,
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



#endif /*#if DESKMOO_FONT_SMALL_DATA*/
