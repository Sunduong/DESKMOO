/**
 * @file screen_home_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "screen_home_gen.h"
#include "../DESKMOO_UI.h"

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

/***********************
 *  STATIC VARIABLES
 **********************/

/***********************
 *  STATIC PROTOTYPES
 **********************/

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * screen_home_create(void)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if DESKMOO_UI_CHECK_COMPILE_TARGET(DESKMOO_UI_TARGET_ALL)
    if (DESKMOO_UI_check_target(DESKMOO_UI_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(NULL);
        lv_obj_set_name_static(lv_obj_0, "screen_home_#");
        lv_obj_set_style_bg_color(lv_obj_0, lv_color_hex(0x173c19), 0);
        lv_obj_set_style_bg_image_src(lv_obj_0, home_background, 0);

        lv_obj_t * home_worker_0 = home_worker_create(lv_obj_0);
        lv_obj_set_align(home_worker_0, LV_ALIGN_BOTTOM_LEFT);
        lv_obj_set_x(home_worker_0, 0);
        lv_obj_set_y(home_worker_0, 0);

        lv_obj_t * lv_image_0 = lv_image_create(lv_obj_0);
        lv_image_set_src(lv_image_0, top_nav);
        lv_obj_set_align(lv_image_0, LV_ALIGN_TOP_MID);

        lv_obj_t * lv_image_1 = lv_image_create(lv_obj_0);
        lv_image_set_src(lv_image_1, nav_default);
        lv_obj_set_align(lv_image_1, LV_ALIGN_BOTTOM_MID);

        lv_obj_t * btn_home = lv_button_create(lv_obj_0);
        lv_obj_set_name(btn_home, "btn_home");
        lv_obj_set_align(btn_home, LV_ALIGN_BOTTOM_LEFT);
        lv_obj_set_x(btn_home, 0);
        lv_obj_set_y(btn_home, 0);
        lv_obj_set_width(btn_home, 159);
        lv_obj_set_height(btn_home, 34);
        lv_obj_set_style_bg_opa(btn_home, 0, 0);
        lv_obj_set_style_border_width(btn_home, 0, 0);
        lv_obj_set_style_shadow_width(btn_home, 0, 0);
        lv_obj_set_style_outline_width(btn_home, 0, 0);
        lv_obj_set_style_radius(btn_home, 0, 0);
        lv_obj_set_style_pad_all(btn_home, 0, 0);
        lv_obj_set_style_bg_image_src(btn_home, home_focused, LV_STATE_FOCUSED);
        lv_obj_set_style_bg_image_src(btn_home, home_selected, LV_STATE_CHECKED);
        lv_obj_set_style_bg_image_src(btn_home, home_focused_selected, LV_STATE_CHECKED | LV_STATE_FOCUSED);

        lv_obj_t * btn_stats = lv_button_create(lv_obj_0);
        lv_obj_set_name(btn_stats, "btn_stats");
        lv_obj_set_align(btn_stats, LV_ALIGN_BOTTOM_LEFT);
        lv_obj_set_x(btn_stats, 159);
        lv_obj_set_y(btn_stats, 0);
        lv_obj_set_width(btn_stats, 164);
        lv_obj_set_height(btn_stats, 34);
        lv_obj_set_style_bg_opa(btn_stats, 0, 0);
        lv_obj_set_style_border_width(btn_stats, 0, 0);
        lv_obj_set_style_shadow_width(btn_stats, 0, 0);
        lv_obj_set_style_outline_width(btn_stats, 0, 0);
        lv_obj_set_style_radius(btn_stats, 0, 0);
        lv_obj_set_style_pad_all(btn_stats, 0, 0);
        lv_obj_set_style_bg_image_src(btn_stats, stats_focused, LV_STATE_FOCUSED);
        lv_obj_set_style_bg_image_src(btn_stats, stats_selected, LV_STATE_CHECKED);
        lv_obj_set_style_bg_image_src(btn_stats, stats_focused_selected, LV_STATE_CHECKED | LV_STATE_FOCUSED);

        lv_obj_t * btn_settings = lv_button_create(lv_obj_0);
        lv_obj_set_name(btn_settings, "btn_settings");
        lv_obj_set_align(btn_settings, LV_ALIGN_BOTTOM_LEFT);
        lv_obj_set_x(btn_settings, 323);
        lv_obj_set_y(btn_settings, 0);
        lv_obj_set_width(btn_settings, 157);
        lv_obj_set_height(btn_settings, 34);
        lv_obj_set_style_bg_opa(btn_settings, 0, 0);
        lv_obj_set_style_border_width(btn_settings, 0, 0);
        lv_obj_set_style_shadow_width(btn_settings, 0, 0);
        lv_obj_set_style_outline_width(btn_settings, 0, 0);
        lv_obj_set_style_radius(btn_settings, 0, 0);
        lv_obj_set_style_pad_all(btn_settings, 0, 0);
        lv_obj_set_style_bg_image_src(btn_settings, settings_focused, LV_STATE_FOCUSED);
        lv_obj_set_style_bg_image_src(btn_settings, settings_selected, LV_STATE_CHECKED);
        lv_obj_set_style_bg_image_src(btn_settings, settings_focused_selected, LV_STATE_CHECKED | LV_STATE_FOCUSED);

        lv_obj_t * panel_home = lv_image_create(lv_obj_0);
        lv_obj_set_name(panel_home, "panel_home");
        lv_image_set_src(panel_home, home_parent);
        lv_obj_set_x(panel_home, 255);
        lv_obj_set_y(panel_home, 25);
        lv_obj_set_width(panel_home, 214);
        lv_obj_set_height(panel_home, 193);
        lv_obj_set_hidden(panel_home, false);
        lv_obj_t * lv_label_0 = lv_label_create(panel_home);
        lv_label_set_text(lv_label_0, "TODAY");
        lv_obj_set_x(lv_label_0, 46);
        lv_obj_set_y(lv_label_0, 15);
        lv_obj_set_style_text_font(lv_label_0, deskmoo_font_medium, 0);
        lv_obj_set_style_text_color(lv_label_0, lv_color_hex(0x5b5692), 0);
        lv_obj_set_style_text_letter_space(lv_label_0, 2, 0);

        lv_obj_t * lv_label_1 = lv_label_create(panel_home);
        lv_label_set_text(lv_label_1, "TODAY");
        lv_obj_set_x(lv_label_1, 45);
        lv_obj_set_y(lv_label_1, 13);
        lv_obj_set_style_text_font(lv_label_1, deskmoo_font_medium, 0);
        lv_obj_set_style_text_color(lv_label_1, lv_color_hex(0xA5B4D8), 0);
        lv_obj_set_style_text_letter_space(lv_label_1, 2, 0);

        lv_obj_t * btn_focus = lv_button_create(panel_home);
        lv_obj_set_name(btn_focus, "btn_focus");
        lv_obj_set_x(btn_focus, 12);
        lv_obj_set_y(btn_focus, 31);
        lv_obj_set_width(btn_focus, 193);
        lv_obj_set_height(btn_focus, 49);
        lv_obj_set_style_bg_opa(btn_focus, 0, 0);
        lv_obj_set_style_border_width(btn_focus, 0, 0);
        lv_obj_set_style_shadow_width(btn_focus, 0, 0);
        lv_obj_set_style_outline_width(btn_focus, 0, 0);
        lv_obj_set_style_radius(btn_focus, 0, 0);
        lv_obj_set_style_pad_all(btn_focus, 0, 0);
        lv_obj_set_style_bg_image_src(btn_focus, focus, 0);
        lv_obj_set_style_bg_image_src(btn_focus, focus_highlight, LV_STATE_FOCUSED);
        lv_obj_set_style_text_color(btn_focus, lv_color_hex(0xA5B4D8), 0);
        lv_obj_set_style_text_color(btn_focus, lv_color_hex(0x42E8FF), LV_STATE_FOCUSED);
        lv_obj_t * lv_label_2 = lv_label_create(btn_focus);
        lv_label_set_text(lv_label_2, "FOCUS");
        lv_obj_set_x(lv_label_2, 50);
        lv_obj_set_y(lv_label_2, 10);
        lv_obj_set_style_text_font(lv_label_2, deskmoo_font_small, 0);

        lv_obj_t * focus_value = lv_label_create(btn_focus);
        lv_obj_set_name(focus_value, "focus_value");
        lv_label_set_text(focus_value, "25:00");
        lv_obj_set_x(focus_value, 48);
        lv_obj_set_y(focus_value, 20);
        lv_obj_set_style_text_font(focus_value, latin_font_large_monospaced, 0);

        lv_obj_t * btn_break = lv_button_create(panel_home);
        lv_obj_set_name(btn_break, "btn_break");
        lv_obj_set_x(btn_break, 12);
        lv_obj_set_y(btn_break, 83);
        lv_obj_set_width(btn_break, 193);
        lv_obj_set_height(btn_break, 49);
        lv_obj_set_style_bg_opa(btn_break, 0, 0);
        lv_obj_set_style_border_width(btn_break, 0, 0);
        lv_obj_set_style_shadow_width(btn_break, 0, 0);
        lv_obj_set_style_outline_width(btn_break, 0, 0);
        lv_obj_set_style_radius(btn_break, 0, 0);
        lv_obj_set_style_pad_all(btn_break, 0, 0);
        lv_obj_set_style_bg_image_src(btn_break, break_time, 0);
        lv_obj_set_style_bg_image_src(btn_break, break_time_highlight, LV_STATE_FOCUSED);
        lv_obj_set_style_text_color(btn_break, lv_color_hex(0xA5B4D8), 0);
        lv_obj_set_style_text_color(btn_break, lv_color_hex(0x42E8FF), LV_STATE_FOCUSED);
        lv_obj_t * lv_label_3 = lv_label_create(btn_break);
        lv_label_set_text(lv_label_3, "AWAY");
        lv_obj_set_x(lv_label_3, 50);
        lv_obj_set_y(lv_label_3, 10);
        lv_obj_set_style_text_font(lv_label_3, deskmoo_font_small, 0);

        lv_obj_t * lv_label_4 = lv_label_create(btn_break);
        lv_label_set_text(lv_label_4, "60 MIN");
        lv_obj_set_x(lv_label_4, 50);
        lv_obj_set_y(lv_label_4, 23);
        lv_obj_set_style_text_font(lv_label_4, deskmoo_font_pico8_large, 0);

        lv_obj_t * btn_streak = lv_button_create(panel_home);
        lv_obj_set_name(btn_streak, "btn_streak");
        lv_obj_set_x(btn_streak, 12);
        lv_obj_set_y(btn_streak, 135);
        lv_obj_set_width(btn_streak, 193);
        lv_obj_set_height(btn_streak, 49);
        lv_obj_set_style_bg_opa(btn_streak, 0, 0);
        lv_obj_set_style_border_width(btn_streak, 0, 0);
        lv_obj_set_style_shadow_width(btn_streak, 0, 0);
        lv_obj_set_style_outline_width(btn_streak, 0, 0);
        lv_obj_set_style_radius(btn_streak, 0, 0);
        lv_obj_set_style_pad_all(btn_streak, 0, 0);
        lv_obj_set_style_bg_image_src(btn_streak, streak, 0);
        lv_obj_set_style_bg_image_src(btn_streak, streak_highlight, LV_STATE_FOCUSED);
        lv_obj_set_style_text_color(btn_streak, lv_color_hex(0xA5B4D8), 0);
        lv_obj_set_style_text_color(btn_streak, lv_color_hex(0x42E8FF), LV_STATE_FOCUSED);
        lv_obj_t * lv_label_5 = lv_label_create(btn_streak);
        lv_label_set_text(lv_label_5, "STREAK");
        lv_obj_set_x(lv_label_5, 50);
        lv_obj_set_y(lv_label_5, 10);
        lv_obj_set_style_text_font(lv_label_5, deskmoo_font_small, 0);

        lv_obj_t * lv_label_6 = lv_label_create(btn_streak);
        lv_label_set_text(lv_label_6, "7 DAYS");
        lv_obj_set_x(lv_label_6, 50);
        lv_obj_set_y(lv_label_6, 23);
        lv_obj_set_style_text_font(lv_label_6, deskmoo_font_pico8_large, 0);

        lv_obj_t * btn_exit = lv_button_create(panel_home);
        lv_obj_set_name(btn_exit, "btn_exit");
        lv_obj_set_x(btn_exit, 20);
        lv_obj_set_y(btn_exit, 13);
        lv_obj_set_width(btn_exit, 14);
        lv_obj_set_height(btn_exit, 13);
        lv_obj_set_style_bg_opa(btn_exit, 0, 0);
        lv_obj_set_style_border_width(btn_exit, 0, 0);
        lv_obj_set_style_shadow_width(btn_exit, 0, 0);
        lv_obj_set_style_outline_width(btn_exit, 0, 0);
        lv_obj_set_style_radius(btn_exit, 0, 0);
        lv_obj_set_style_pad_all(btn_exit, 0, 0);
        lv_obj_set_style_bg_image_src(btn_exit, home_exit, 0);
        lv_obj_set_style_bg_image_src(btn_exit, home_exit_highlight, LV_STATE_FOCUSED);

        lv_obj_t * panel_focus = lv_image_create(lv_obj_0);
        lv_obj_set_name(panel_focus, "panel_focus");
        lv_image_set_src(panel_focus, focus_parent);
        lv_obj_set_x(panel_focus, 335);
        lv_obj_set_y(panel_focus, 25);
        lv_obj_set_width(panel_focus, 141);
        lv_obj_set_height(panel_focus, 193);
        lv_obj_set_hidden(panel_focus, true);
        lv_obj_t * lv_label_7 = lv_label_create(panel_focus);
        lv_label_set_text(lv_label_7, "POMODORO");
        lv_obj_set_x(lv_label_7, 31);
        lv_obj_set_y(lv_label_7, 17);
        lv_obj_set_style_text_font(lv_label_7, deskmoo_font_medium, 0);
        lv_obj_set_style_text_color(lv_label_7, lv_color_hex(0x5b5692), 0);
        lv_obj_set_style_text_letter_space(lv_label_7, 2, 0);

        lv_obj_t * lv_label_8 = lv_label_create(panel_focus);
        lv_label_set_text(lv_label_8, "POMODORO");
        lv_obj_set_x(lv_label_8, 30);
        lv_obj_set_y(lv_label_8, 15);
        lv_obj_set_style_text_font(lv_label_8, deskmoo_font_medium, 0);
        lv_obj_set_style_text_color(lv_label_8, lv_color_hex(0xA5B4D8), 0);
        lv_obj_set_style_text_letter_space(lv_label_8, 2, 0);

        lv_obj_t * focus_time_shadow = lv_label_create(panel_focus);
        lv_obj_set_name(focus_time_shadow, "focus_time_shadow");
        lv_label_set_text(focus_time_shadow, "25:00");
        lv_obj_set_x(focus_time_shadow, 15);
        lv_obj_set_y(focus_time_shadow, 62);
        lv_obj_set_style_text_font(focus_time_shadow, latin_font_super_large_monospaced, 0);
        lv_obj_set_style_text_color(focus_time_shadow, lv_color_hex(0x9f9d87), 0);
        lv_obj_set_style_text_letter_space(focus_time_shadow, 2, 0);

        lv_obj_t * focus_time = lv_label_create(panel_focus);
        lv_obj_set_name(focus_time, "focus_time");
        lv_label_set_text(focus_time, "25:00");
        lv_obj_set_x(focus_time, 13);
        lv_obj_set_y(focus_time, 60);
        lv_obj_set_style_text_font(focus_time, latin_font_super_large_monospaced, 0);
        lv_obj_set_style_text_color(focus_time, lv_color_hex(0xfff100), 0);
        lv_obj_set_style_text_letter_space(focus_time, 2, 0);

        lv_obj_t * btn_focus_play = lv_button_create(panel_focus);
        lv_obj_set_name(btn_focus_play, "btn_focus_play");
        lv_obj_set_x(btn_focus_play, 38);
        lv_obj_set_y(btn_focus_play, 160);
        lv_obj_set_width(btn_focus_play, 26);
        lv_obj_set_height(btn_focus_play, 26);
        lv_obj_set_style_bg_opa(btn_focus_play, 0, 0);
        lv_obj_set_style_border_width(btn_focus_play, 0, 0);
        lv_obj_set_style_shadow_width(btn_focus_play, 0, 0);
        lv_obj_set_style_outline_width(btn_focus_play, 0, 0);
        lv_obj_set_style_radius(btn_focus_play, 0, 0);
        lv_obj_set_style_pad_all(btn_focus_play, 0, 0);
        lv_obj_set_style_bg_image_src(btn_focus_play, play, 0);
        lv_obj_set_style_bg_image_src(btn_focus_play, play_highlight, LV_STATE_FOCUSED);

        lv_obj_t * btn_focus_pause = lv_button_create(panel_focus);
        lv_obj_set_name(btn_focus_pause, "btn_focus_pause");
        lv_obj_set_x(btn_focus_pause, 38);
        lv_obj_set_y(btn_focus_pause, 160);
        lv_obj_set_width(btn_focus_pause, 26);
        lv_obj_set_height(btn_focus_pause, 26);
        lv_obj_set_style_bg_opa(btn_focus_pause, 0, 0);
        lv_obj_set_style_border_width(btn_focus_pause, 0, 0);
        lv_obj_set_style_shadow_width(btn_focus_pause, 0, 0);
        lv_obj_set_style_outline_width(btn_focus_pause, 0, 0);
        lv_obj_set_style_radius(btn_focus_pause, 0, 0);
        lv_obj_set_style_pad_all(btn_focus_pause, 0, 0);
        lv_obj_set_style_bg_image_src(btn_focus_pause, pause, 0);
        lv_obj_set_style_bg_image_src(btn_focus_pause, pause_highlight, LV_STATE_FOCUSED);

        lv_obj_t * btn_focus_reset = lv_button_create(panel_focus);
        lv_obj_set_name(btn_focus_reset, "btn_focus_reset");
        lv_obj_set_x(btn_focus_reset, 70);
        lv_obj_set_y(btn_focus_reset, 160);
        lv_obj_set_width(btn_focus_reset, 26);
        lv_obj_set_height(btn_focus_reset, 26);
        lv_obj_set_style_bg_opa(btn_focus_reset, 0, 0);
        lv_obj_set_style_border_width(btn_focus_reset, 0, 0);
        lv_obj_set_style_shadow_width(btn_focus_reset, 0, 0);
        lv_obj_set_style_outline_width(btn_focus_reset, 0, 0);
        lv_obj_set_style_radius(btn_focus_reset, 0, 0);
        lv_obj_set_style_pad_all(btn_focus_reset, 0, 0);
        lv_obj_set_style_bg_image_src(btn_focus_reset, reset, 0);
        lv_obj_set_style_bg_image_src(btn_focus_reset, reset_highlight, LV_STATE_FOCUSED);

        lv_obj_t * btn_focus_exit = lv_button_create(panel_focus);
        lv_obj_set_name(btn_focus_exit, "btn_focus_exit");
        lv_obj_set_x(btn_focus_exit, 10);
        lv_obj_set_y(btn_focus_exit, 15);
        lv_obj_set_width(btn_focus_exit, 14);
        lv_obj_set_height(btn_focus_exit, 13);
        lv_obj_set_style_bg_opa(btn_focus_exit, 0, 0);
        lv_obj_set_style_border_width(btn_focus_exit, 0, 0);
        lv_obj_set_style_shadow_width(btn_focus_exit, 0, 0);
        lv_obj_set_style_outline_width(btn_focus_exit, 0, 0);
        lv_obj_set_style_radius(btn_focus_exit, 0, 0);
        lv_obj_set_style_pad_all(btn_focus_exit, 0, 0);
        lv_obj_set_style_bg_image_src(btn_focus_exit, home_exit, 0);
        lv_obj_set_style_bg_image_src(btn_focus_exit, home_exit_highlight, LV_STATE_FOCUSED);

        lv_obj_t * coffee_motion = lv_image_create(lv_obj_0);
        lv_obj_set_name(coffee_motion, "coffee_motion");
        lv_image_set_src(coffee_motion, coffee_frame1);
        lv_obj_set_x(coffee_motion, 240);
        lv_obj_set_y(coffee_motion, 177);

        lv_obj_t * plant_motion = lv_image_create(lv_obj_0);
        lv_obj_set_name(plant_motion, "plant_motion");
        lv_image_set_src(plant_motion, plant_frame1);
        lv_obj_set_x(plant_motion, 421);
        lv_obj_set_y(plant_motion, 169);

        lv_obj_t * lv_label_9 = lv_label_create(lv_obj_0);
        lv_label_set_text(lv_label_9, "10:30");
        lv_obj_set_x(lv_label_9, 213);
        lv_obj_set_y(lv_label_9, 5);
        lv_obj_set_style_text_font(lv_label_9, latin_font_small_monospaced, 0);
        lv_obj_set_style_text_color(lv_label_9, lv_color_hex(0xffffff), 0);
        lv_obj_set_style_text_letter_space(lv_label_9, 0, 0);

        the_root = lv_obj_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

