/**
 * @file DESKMOO_UI_gen.h
 */

#ifndef LVGL_PRO_DESKMOO_UI_GEN_H
#define LVGL_PRO_DESKMOO_UI_GEN_H

#ifndef UI_SUBJECT_STRING_LENGTH
#define UI_SUBJECT_STRING_LENGTH 256
#endif

#ifdef __cplusplus
extern "C" {
#endif

/*********************
 *      INCLUDES
 *********************/

#ifdef LV_LVGL_H_INCLUDE_SIMPLE
    #include "lvgl.h"
#else
    #include "lvgl/lvgl.h"
#endif

#if defined(LV_USE_XML) && LV_USE_XML
    #include "lv_xml/lv_xml.h"
#endif



/* Prototypes for target functions, needed by responsive const definitions */

void DESKMOO_UI_set_target(uint32_t target);
uint32_t DESKMOO_UI_get_target(void);
bool DESKMOO_UI_check_target(uint32_t target);

/*********************
 *      DEFINES
 *********************/

#define DESKMOO_UI_TARGET_UNDEFINED  (0 << 1)
#define DESKMOO_UI_TARGET_TARGET1    (1 << 1)
#define DESKMOO_UI_TARGET_ALL        0x0FFFFFFF

/* By default compile for all targets, allowing to switch to any targets at runtime */
#ifndef DESKMOO_UI_COMPILE_TARGET
#define DESKMOO_UI_COMPILE_TARGET DESKMOO_UI_TARGET_ALL
#endif

#define DESKMOO_UI_CHECK_COMPILE_TARGET(target) (DESKMOO_UI_COMPILE_TARGET & (target) ? 1 : 0)

#ifndef LV_XML_EVAL_STRING_BUF_SIZE
    #define LV_XML_EVAL_STRING_BUF_SIZE 256
#endif

/**
 * Animation path of a style transition with a `bezier(…)` easing. The control
 * points come from the transition descriptor's `user_data`, as a transition
 * descriptor cannot store animation parameters itself.
 */
static inline int32_t DESKMOO_UI_style_transition_bezier_path_helper(const lv_anim_t * a)
{
    const lv_anim_bezier3_para_t * para = (const lv_anim_bezier3_para_t *)lv_anim_get_user_data(a);
    if(para == NULL) return lv_anim_path_linear(a);

    lv_anim_t a_tmp = *a;
    lv_anim_set_bezier3_param(&a_tmp, para->x1, para->y1, para->x2, para->y2);
    return lv_anim_path_custom_bezier3(&a_tmp);
}

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 * GLOBAL VARIABLES
 **********************/

/*-------------------
 * Permanent screens
 *------------------*/

/*----------------
 * Global styles
 *----------------*/

/*----------------
 * Fonts
 *----------------*/

/* Targets: any */
extern lv_font_t * latin_font_large_monospaced;
extern lv_font_t * latin_font_super_large_monospaced;
extern lv_font_t * latin_font_super_super_large_monospaced;
extern lv_font_t * latin_font_small_monospaced;
extern lv_font_t * deskmoo_font_pico8_large;
extern lv_font_t * deskmoo_font_small;
extern lv_font_t * deskmoo_font_medium;


/*----------------
 * Images
 *----------------*/

/* Targets: any */
extern const void * home_background;
extern const void * frame_00;
extern const void * frame_01;
extern const void * frame_02;
extern const void * frame_03;
extern const void * frame_04;
extern const void * frame_05;
extern const void * frame_06;
extern const void * frame_07;
extern const void * top_nav;
extern const void * nav_default;
extern const void * home_focused;
extern const void * home_selected;
extern const void * home_focused_selected;
extern const void * stats_focused;
extern const void * stats_selected;
extern const void * stats_focused_selected;
extern const void * settings_focused;
extern const void * settings_selected;
extern const void * settings_focused_selected;
extern const void * home_parent;
extern const void * focus;
extern const void * focus_highlight;
extern const void * break_time;
extern const void * break_time_highlight;
extern const void * streak;
extern const void * streak_highlight;
extern const void * home_exit;
extern const void * home_exit_highlight;
extern const void * worker_base;
extern const void * worker_move1;
extern const void * worker_move2;
extern const void * worker_move3;
extern const void * worker_move4;
extern const void * worker_move5;
extern const void * coffee_frame1;
extern const void * coffee_frame2;
extern const void * coffee_frame3;
extern const void * coffee_frame4;
extern const void * coffee_frame5;
extern const void * coffee_frame6;
extern const void * plant_frame1;
extern const void * plant_frame2;
extern const void * plant_frame3;
extern const void * plant_frame4;
extern const void * plant_frame5;
extern const void * focus_parent;
extern const void * play;
extern const void * play_highlight;
extern const void * pause;
extern const void * pause_highlight;
extern const void * reset;
extern const void * reset_highlight;
extern const void * transition_focus_complete_banner;
extern const void * focus_banner_left;
extern const void * focus_banner_right;
extern const void * tomato_completed;
extern const void * relax_box_transition;
extern const void * stretch_box_transition;
extern const void * stretch_box_animation1;
extern const void * stretch_box_animation2;
extern const void * stretch_box_animation3;
extern const void * stretch_box_animation4;
extern const void * stretch_box_animation5;
extern const void * stretch_box_animation6;
extern const void * stretch_box_animation7;
extern const void * stretch_box_animation8;
extern const void * stretch_box_animation9;
extern const void * stretch_box_animation10;
extern const void * stretch_box_animation11;
extern const void * relax_box_animation1;
extern const void * relax_box_animation2;
extern const void * relax_box_animation3;
extern const void * relax_box_animation4;
extern const void * relax_box_animation5;
extern const void * relax_box_animation6;
extern const void * relax_box_animation7;
extern const void * relax_box_animation8;
extern const void * relax_box_animation9;
extern const void * relax_box_animation10;
extern const void * relax_box_animation11;
extern const void * stretch_parent;
extern const void * skip;
extern const void * skip_highlight;
extern const void * relax_parent;
extern const void * relax_parent_mini;

/*----------------
 * Subjects
 *----------------*/

extern lv_subject_t * subject_focus_complete;

/**********************
 * GLOBAL PROTOTYPES
 **********************/

/*----------------
 * Event Callbacks
 *----------------*/

/*----------------
 * Easing Callbacks
 *----------------*/

/**
 * Initialize the component library
 */

void DESKMOO_UI_init_gen(const char * asset_path);

/**********************
 *      MACROS
 **********************/

/**********************
 *   POST INCLUDES
 **********************/

/*Include all the widgets, components and screens of this library*/
#include "components/home_worker_gen.h"
#include "components/transition_overlay_gen.h"
#include "screens/screen_home_gen.h"

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*LVGL_PRO_DESKMOO_UI_GEN_H*/