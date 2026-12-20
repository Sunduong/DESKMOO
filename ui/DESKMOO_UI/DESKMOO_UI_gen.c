/**
 * @file DESKMOO_UI_gen.c
 */

/*********************
 *      INCLUDES
 *********************/

#include "DESKMOO_UI.h"

#if defined(LV_USE_XML) && LV_USE_XML
#endif /* LV_USE_XML */

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 *  STATIC PROTOTYPES
 **********************/

static void check_font(lv_font_t ** font, const char * name);

/**********************
 *  STATIC VARIABLES
 **********************/

static uint32_t DESKMOO_UI_target = DESKMOO_UI_COMPILE_TARGET;

/*----------------
 * Translations
 *----------------*/

#ifndef LV_EDITOR_PREVIEW
    static const char * translation_languages[] = {"en", "de", NULL};
    static const char * translation_tags[] = {"dog", "cat", "house", NULL};
    static const char * translation_texts[] = {
        "This is a dog", "Das ist ein Hund", /* dog */
        "A curious little cat", "Eine neugierige kleine Katze", /* cat */
        "The house is cozy and warm", "Das Haus ist gemütlich und warm", /* house */
    };
#endif

/**********************
 *  GLOBAL VARIABLES
 **********************/

/*--------------------
 *  Permanent screens
 *-------------------*/

/*----------------
 * Fonts
 *----------------*/

lv_font_t * latin_font_large_monospaced;
extern lv_font_t latin_font_large_monospaced_data;
lv_font_t * latin_font_super_large_monospaced;
extern lv_font_t latin_font_super_large_monospaced_data;
lv_font_t * latin_font_super_super_large_monospaced;
extern lv_font_t latin_font_super_super_large_monospaced_data;
lv_font_t * latin_font_small_monospaced;
extern lv_font_t latin_font_small_monospaced_data;
lv_font_t * deskmoo_font_pico8_large;
extern lv_font_t deskmoo_font_pico8_large_data;
lv_font_t * deskmoo_font_small;
extern lv_font_t deskmoo_font_small_data;
lv_font_t * deskmoo_font_medium;
extern lv_font_t deskmoo_font_medium_data;

/*----------------
 * Images
 *----------------*/

/* Targets: any */
const void * home_background = NULL;
extern const void * home_background_data;
const void * frame_00 = NULL;
extern const void * frame_00_data;
const void * frame_01 = NULL;
extern const void * frame_01_data;
const void * frame_02 = NULL;
extern const void * frame_02_data;
const void * frame_03 = NULL;
extern const void * frame_03_data;
const void * frame_04 = NULL;
extern const void * frame_04_data;
const void * frame_05 = NULL;
extern const void * frame_05_data;
const void * frame_06 = NULL;
extern const void * frame_06_data;
const void * frame_07 = NULL;
extern const void * frame_07_data;
const void * top_nav = NULL;
extern const void * top_nav_data;
const void * nav_default = NULL;
extern const void * nav_default_data;
const void * home_focused = NULL;
extern const void * home_focused_data;
const void * home_selected = NULL;
extern const void * home_selected_data;
const void * home_focused_selected = NULL;
extern const void * home_focused_selected_data;
const void * stats_focused = NULL;
extern const void * stats_focused_data;
const void * stats_selected = NULL;
extern const void * stats_selected_data;
const void * stats_focused_selected = NULL;
extern const void * stats_focused_selected_data;
const void * settings_focused = NULL;
extern const void * settings_focused_data;
const void * settings_selected = NULL;
extern const void * settings_selected_data;
const void * settings_focused_selected = NULL;
extern const void * settings_focused_selected_data;
const void * home_parent = NULL;
extern const void * home_parent_data;
const void * focus = NULL;
extern const void * focus_data;
const void * focus_highlight = NULL;
extern const void * focus_highlight_data;
const void * break_time = NULL;
extern const void * break_time_data;
const void * break_time_highlight = NULL;
extern const void * break_time_highlight_data;
const void * streak = NULL;
extern const void * streak_data;
const void * streak_highlight = NULL;
extern const void * streak_highlight_data;
const void * home_exit = NULL;
extern const void * home_exit_data;
const void * home_exit_highlight = NULL;
extern const void * home_exit_highlight_data;
const void * worker_base = NULL;
extern const void * worker_base_data;
const void * worker_move1 = NULL;
extern const void * worker_move1_data;
const void * worker_move2 = NULL;
extern const void * worker_move2_data;
const void * worker_move3 = NULL;
extern const void * worker_move3_data;
const void * worker_move4 = NULL;
extern const void * worker_move4_data;
const void * worker_move5 = NULL;
extern const void * worker_move5_data;
const void * coffee_frame1 = NULL;
extern const void * coffee_frame1_data;
const void * coffee_frame2 = NULL;
extern const void * coffee_frame2_data;
const void * coffee_frame3 = NULL;
extern const void * coffee_frame3_data;
const void * coffee_frame4 = NULL;
extern const void * coffee_frame4_data;
const void * coffee_frame5 = NULL;
extern const void * coffee_frame5_data;
const void * coffee_frame6 = NULL;
extern const void * coffee_frame6_data;
const void * plant_frame1 = NULL;
extern const void * plant_frame1_data;
const void * plant_frame2 = NULL;
extern const void * plant_frame2_data;
const void * plant_frame3 = NULL;
extern const void * plant_frame3_data;
const void * plant_frame4 = NULL;
extern const void * plant_frame4_data;
const void * plant_frame5 = NULL;
extern const void * plant_frame5_data;
const void * focus_parent = NULL;
extern const void * focus_parent_data;
const void * play = NULL;
extern const void * play_data;
const void * play_highlight = NULL;
extern const void * play_highlight_data;
const void * pause = NULL;
extern const void * pause_data;
const void * pause_highlight = NULL;
extern const void * pause_highlight_data;
const void * reset = NULL;
extern const void * reset_data;
const void * reset_highlight = NULL;
extern const void * reset_highlight_data;
const void * transition_focus_complete_banner = NULL;
extern const void * transition_focus_complete_banner_data;
const void * focus_banner_left = NULL;
extern const void * focus_banner_left_data;
const void * focus_banner_right = NULL;
extern const void * focus_banner_right_data;
const void * tomato_completed = NULL;
extern const void * tomato_completed_data;
const void * relax_box_transition = NULL;
extern const void * relax_box_transition_data;
const void * stretch_box_transition = NULL;
extern const void * stretch_box_transition_data;
const void * stretch_box_animation1 = NULL;
extern const void * stretch_box_animation1_data;
const void * stretch_box_animation2 = NULL;
extern const void * stretch_box_animation2_data;
const void * stretch_box_animation3 = NULL;
extern const void * stretch_box_animation3_data;
const void * stretch_box_animation4 = NULL;
extern const void * stretch_box_animation4_data;
const void * stretch_box_animation5 = NULL;
extern const void * stretch_box_animation5_data;
const void * stretch_box_animation6 = NULL;
extern const void * stretch_box_animation6_data;
const void * stretch_box_animation7 = NULL;
extern const void * stretch_box_animation7_data;
const void * stretch_box_animation8 = NULL;
extern const void * stretch_box_animation8_data;
const void * stretch_box_animation9 = NULL;
extern const void * stretch_box_animation9_data;
const void * stretch_box_animation10 = NULL;
extern const void * stretch_box_animation10_data;
const void * stretch_box_animation11 = NULL;
extern const void * stretch_box_animation11_data;
const void * relax_box_animation1 = NULL;
extern const void * relax_box_animation1_data;
const void * relax_box_animation2 = NULL;
extern const void * relax_box_animation2_data;
const void * relax_box_animation3 = NULL;
extern const void * relax_box_animation3_data;
const void * relax_box_animation4 = NULL;
extern const void * relax_box_animation4_data;
const void * relax_box_animation5 = NULL;
extern const void * relax_box_animation5_data;
const void * relax_box_animation6 = NULL;
extern const void * relax_box_animation6_data;
const void * relax_box_animation7 = NULL;
extern const void * relax_box_animation7_data;
const void * relax_box_animation8 = NULL;
extern const void * relax_box_animation8_data;
const void * relax_box_animation9 = NULL;
extern const void * relax_box_animation9_data;
const void * relax_box_animation10 = NULL;
extern const void * relax_box_animation10_data;
const void * relax_box_animation11 = NULL;
extern const void * relax_box_animation11_data;
const void * stretch_parent = NULL;
extern const void * stretch_parent_data;
const void * skip = NULL;
extern const void * skip_data;
const void * skip_highlight = NULL;
extern const void * skip_highlight_data;
const void * relax_parent = NULL;
extern const void * relax_parent_data;
const void * relax_parent_mini = NULL;
extern const void * relax_parent_mini_data;

/*----------------
 * Global styles
 *----------------*/

/*----------------
 * Subjects
 *----------------*/

lv_subject_t * subject_focus_complete;

/**********************
 *      MACROS
 **********************/

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

void DESKMOO_UI_init_gen(const char * asset_path)
{
    /* When running from the editor the theme set from the XML should overwrite this */
#if !defined(LV_EDITOR_PREVIEW)
#if LV_USE_THEME_SIMPLE
    lv_display_t * disp = lv_display_get_default();
    lv_theme_t * th = lv_theme_simple_init(disp);
    lv_display_set_theme(disp, th);
#else
    LV_LOG_WARN("Simple theme is selected in project.xml but LV_USE_THEME_SIMPLE is disabled");
#endif
#endif /*LV_EDITOR_PREVIEW*/


    /*----------------
     * Fonts
     *----------------*/

    /* Targets: any */

    #if DESKMOO_UI_CHECK_COMPILE_TARGET(DESKMOO_UI_TARGET_ALL)
    if (DESKMOO_UI_check_target(DESKMOO_UI_TARGET_ALL)) {
        if (!latin_font_large_monospaced) {
            /* latin_font_large_monospaced */
            /* get font 'latin_font_large_monospaced' from a C array */
            latin_font_large_monospaced = &latin_font_large_monospaced_data;

        }
        if (!latin_font_super_large_monospaced) {
            /* latin_font_super_large_monospaced */
            /* get font 'latin_font_super_large_monospaced' from a C array */
            latin_font_super_large_monospaced = &latin_font_super_large_monospaced_data;

        }
        if (!latin_font_super_super_large_monospaced) {
            /* latin_font_super_super_large_monospaced */
            /* get font 'latin_font_super_super_large_monospaced' from a C array */
            latin_font_super_super_large_monospaced = &latin_font_super_super_large_monospaced_data;

        }
        if (!latin_font_small_monospaced) {
            /* latin_font_small_monospaced */
            /* get font 'latin_font_small_monospaced' from a C array */
            latin_font_small_monospaced = &latin_font_small_monospaced_data;

        }
        if (!deskmoo_font_pico8_large) {
            /* deskmoo_font_pico8_large */
            /* get font 'deskmoo_font_pico8_large' from a C array */
            deskmoo_font_pico8_large = &deskmoo_font_pico8_large_data;

        }
        if (!deskmoo_font_small) {
            /* deskmoo_font_small */
            /* get font 'deskmoo_font_small' from a C array */
            deskmoo_font_small = &deskmoo_font_small_data;

        }
        if (!deskmoo_font_medium) {
            /* deskmoo_font_medium */
            /* get font 'deskmoo_font_medium' from a C array */
            deskmoo_font_medium = &deskmoo_font_medium_data;

        }
    }
    #endif

    /*----------------
     * Images
     *----------------*/

    /* Targets: any */
    #if DESKMOO_UI_CHECK_COMPILE_TARGET(DESKMOO_UI_TARGET_ALL)
    if (DESKMOO_UI_check_target(DESKMOO_UI_TARGET_ALL)) {
        /* home_background */
        if (!home_background) {
            home_background = &home_background_data;
        }
        /* frame_00 */
        if (!frame_00) {
            frame_00 = &frame_00_data;
        }
        /* frame_01 */
        if (!frame_01) {
            frame_01 = &frame_01_data;
        }
        /* frame_02 */
        if (!frame_02) {
            frame_02 = &frame_02_data;
        }
        /* frame_03 */
        if (!frame_03) {
            frame_03 = &frame_03_data;
        }
        /* frame_04 */
        if (!frame_04) {
            frame_04 = &frame_04_data;
        }
        /* frame_05 */
        if (!frame_05) {
            frame_05 = &frame_05_data;
        }
        /* frame_06 */
        if (!frame_06) {
            frame_06 = &frame_06_data;
        }
        /* frame_07 */
        if (!frame_07) {
            frame_07 = &frame_07_data;
        }
        /* top_nav */
        if (!top_nav) {
            top_nav = &top_nav_data;
        }
        /* nav_default */
        if (!nav_default) {
            nav_default = &nav_default_data;
        }
        /* home_focused */
        if (!home_focused) {
            home_focused = &home_focused_data;
        }
        /* home_selected */
        if (!home_selected) {
            home_selected = &home_selected_data;
        }
        /* home_focused_selected */
        if (!home_focused_selected) {
            home_focused_selected = &home_focused_selected_data;
        }
        /* stats_focused */
        if (!stats_focused) {
            stats_focused = &stats_focused_data;
        }
        /* stats_selected */
        if (!stats_selected) {
            stats_selected = &stats_selected_data;
        }
        /* stats_focused_selected */
        if (!stats_focused_selected) {
            stats_focused_selected = &stats_focused_selected_data;
        }
        /* settings_focused */
        if (!settings_focused) {
            settings_focused = &settings_focused_data;
        }
        /* settings_selected */
        if (!settings_selected) {
            settings_selected = &settings_selected_data;
        }
        /* settings_focused_selected */
        if (!settings_focused_selected) {
            settings_focused_selected = &settings_focused_selected_data;
        }
        /* home_parent */
        if (!home_parent) {
            home_parent = &home_parent_data;
        }
        /* focus */
        if (!focus) {
            focus = &focus_data;
        }
        /* focus_highlight */
        if (!focus_highlight) {
            focus_highlight = &focus_highlight_data;
        }
        /* break_time */
        if (!break_time) {
            break_time = &break_time_data;
        }
        /* break_time_highlight */
        if (!break_time_highlight) {
            break_time_highlight = &break_time_highlight_data;
        }
        /* streak */
        if (!streak) {
            streak = &streak_data;
        }
        /* streak_highlight */
        if (!streak_highlight) {
            streak_highlight = &streak_highlight_data;
        }
        /* home_exit */
        if (!home_exit) {
            home_exit = &home_exit_data;
        }
        /* home_exit_highlight */
        if (!home_exit_highlight) {
            home_exit_highlight = &home_exit_highlight_data;
        }
        /* worker_base */
        if (!worker_base) {
            worker_base = &worker_base_data;
        }
        /* worker_move1 */
        if (!worker_move1) {
            worker_move1 = &worker_move1_data;
        }
        /* worker_move2 */
        if (!worker_move2) {
            worker_move2 = &worker_move2_data;
        }
        /* worker_move3 */
        if (!worker_move3) {
            worker_move3 = &worker_move3_data;
        }
        /* worker_move4 */
        if (!worker_move4) {
            worker_move4 = &worker_move4_data;
        }
        /* worker_move5 */
        if (!worker_move5) {
            worker_move5 = &worker_move5_data;
        }
        /* coffee_frame1 */
        if (!coffee_frame1) {
            coffee_frame1 = &coffee_frame1_data;
        }
        /* coffee_frame2 */
        if (!coffee_frame2) {
            coffee_frame2 = &coffee_frame2_data;
        }
        /* coffee_frame3 */
        if (!coffee_frame3) {
            coffee_frame3 = &coffee_frame3_data;
        }
        /* coffee_frame4 */
        if (!coffee_frame4) {
            coffee_frame4 = &coffee_frame4_data;
        }
        /* coffee_frame5 */
        if (!coffee_frame5) {
            coffee_frame5 = &coffee_frame5_data;
        }
        /* coffee_frame6 */
        if (!coffee_frame6) {
            coffee_frame6 = &coffee_frame6_data;
        }
        /* plant_frame1 */
        if (!plant_frame1) {
            plant_frame1 = &plant_frame1_data;
        }
        /* plant_frame2 */
        if (!plant_frame2) {
            plant_frame2 = &plant_frame2_data;
        }
        /* plant_frame3 */
        if (!plant_frame3) {
            plant_frame3 = &plant_frame3_data;
        }
        /* plant_frame4 */
        if (!plant_frame4) {
            plant_frame4 = &plant_frame4_data;
        }
        /* plant_frame5 */
        if (!plant_frame5) {
            plant_frame5 = &plant_frame5_data;
        }
        /* focus_parent */
        if (!focus_parent) {
            focus_parent = &focus_parent_data;
        }
        /* play */
        if (!play) {
            play = &play_data;
        }
        /* play_highlight */
        if (!play_highlight) {
            play_highlight = &play_highlight_data;
        }
        /* pause */
        if (!pause) {
            pause = &pause_data;
        }
        /* pause_highlight */
        if (!pause_highlight) {
            pause_highlight = &pause_highlight_data;
        }
        /* reset */
        if (!reset) {
            reset = &reset_data;
        }
        /* reset_highlight */
        if (!reset_highlight) {
            reset_highlight = &reset_highlight_data;
        }
        /* transition_focus_complete_banner */
        if (!transition_focus_complete_banner) {
            transition_focus_complete_banner = &transition_focus_complete_banner_data;
        }
        /* focus_banner_left */
        if (!focus_banner_left) {
            focus_banner_left = &focus_banner_left_data;
        }
        /* focus_banner_right */
        if (!focus_banner_right) {
            focus_banner_right = &focus_banner_right_data;
        }
        /* tomato_completed */
        if (!tomato_completed) {
            tomato_completed = &tomato_completed_data;
        }
        /* relax_box_transition */
        if (!relax_box_transition) {
            relax_box_transition = &relax_box_transition_data;
        }
        /* stretch_box_transition */
        if (!stretch_box_transition) {
            stretch_box_transition = &stretch_box_transition_data;
        }
        /* stretch_box_animation1 */
        if (!stretch_box_animation1) {
            stretch_box_animation1 = &stretch_box_animation1_data;
        }
        /* stretch_box_animation2 */
        if (!stretch_box_animation2) {
            stretch_box_animation2 = &stretch_box_animation2_data;
        }
        /* stretch_box_animation3 */
        if (!stretch_box_animation3) {
            stretch_box_animation3 = &stretch_box_animation3_data;
        }
        /* stretch_box_animation4 */
        if (!stretch_box_animation4) {
            stretch_box_animation4 = &stretch_box_animation4_data;
        }
        /* stretch_box_animation5 */
        if (!stretch_box_animation5) {
            stretch_box_animation5 = &stretch_box_animation5_data;
        }
        /* stretch_box_animation6 */
        if (!stretch_box_animation6) {
            stretch_box_animation6 = &stretch_box_animation6_data;
        }
        /* stretch_box_animation7 */
        if (!stretch_box_animation7) {
            stretch_box_animation7 = &stretch_box_animation7_data;
        }
        /* stretch_box_animation8 */
        if (!stretch_box_animation8) {
            stretch_box_animation8 = &stretch_box_animation8_data;
        }
        /* stretch_box_animation9 */
        if (!stretch_box_animation9) {
            stretch_box_animation9 = &stretch_box_animation9_data;
        }
        /* stretch_box_animation10 */
        if (!stretch_box_animation10) {
            stretch_box_animation10 = &stretch_box_animation10_data;
        }
        /* stretch_box_animation11 */
        if (!stretch_box_animation11) {
            stretch_box_animation11 = &stretch_box_animation11_data;
        }
        /* relax_box_animation1 */
        if (!relax_box_animation1) {
            relax_box_animation1 = &relax_box_animation1_data;
        }
        /* relax_box_animation2 */
        if (!relax_box_animation2) {
            relax_box_animation2 = &relax_box_animation2_data;
        }
        /* relax_box_animation3 */
        if (!relax_box_animation3) {
            relax_box_animation3 = &relax_box_animation3_data;
        }
        /* relax_box_animation4 */
        if (!relax_box_animation4) {
            relax_box_animation4 = &relax_box_animation4_data;
        }
        /* relax_box_animation5 */
        if (!relax_box_animation5) {
            relax_box_animation5 = &relax_box_animation5_data;
        }
        /* relax_box_animation6 */
        if (!relax_box_animation6) {
            relax_box_animation6 = &relax_box_animation6_data;
        }
        /* relax_box_animation7 */
        if (!relax_box_animation7) {
            relax_box_animation7 = &relax_box_animation7_data;
        }
        /* relax_box_animation8 */
        if (!relax_box_animation8) {
            relax_box_animation8 = &relax_box_animation8_data;
        }
        /* relax_box_animation9 */
        if (!relax_box_animation9) {
            relax_box_animation9 = &relax_box_animation9_data;
        }
        /* relax_box_animation10 */
        if (!relax_box_animation10) {
            relax_box_animation10 = &relax_box_animation10_data;
        }
        /* relax_box_animation11 */
        if (!relax_box_animation11) {
            relax_box_animation11 = &relax_box_animation11_data;
        }
        /* stretch_parent */
        if (!stretch_parent) {
            stretch_parent = &stretch_parent_data;
        }
        /* skip */
        if (!skip) {
            skip = &skip_data;
        }
        /* skip_highlight */
        if (!skip_highlight) {
            skip_highlight = &skip_highlight_data;
        }
        /* relax_parent */
        if (!relax_parent) {
            relax_parent = &relax_parent_data;
        }
        /* relax_parent_mini */
        if (!relax_parent_mini) {
            relax_parent_mini = &relax_parent_mini_data;
        }
    }
    #endif

    /*----------------
     * Global styles
     *----------------*/

    /*----------------
     * Subjects
     *----------------*/
    subject_focus_complete = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(subject_focus_complete, 0);
    lv_subject_set_max_value_int(subject_focus_complete, 1);
    lv_subject_set_int(subject_focus_complete, 0);

    /*----------------
     * Translations
     *----------------*/

    #ifndef LV_EDITOR_PREVIEW
        lv_translation_add_static(translation_languages, translation_tags, translation_texts);
        lv_translation_set_language(translation_languages[0]);
    #endif

#if defined(LV_USE_XML) && LV_USE_XML
    /* Register widgets */

    /* Check all fonts / default if needed. This prevents fonts that are used in one target but
       defined in another from causing assertion failures during rendering of the Preview. */
    check_font(&latin_font_large_monospaced, "latin_font_large_monospaced");
    check_font(&latin_font_super_large_monospaced, "latin_font_super_large_monospaced");
    check_font(&latin_font_super_super_large_monospaced, "latin_font_super_super_large_monospaced");
    check_font(&latin_font_small_monospaced, "latin_font_small_monospaced");
    check_font(&deskmoo_font_pico8_large, "deskmoo_font_pico8_large");
    check_font(&deskmoo_font_small, "deskmoo_font_small");
    check_font(&deskmoo_font_medium, "deskmoo_font_medium");

    /* Register fonts */
    lv_xml_register_font(NULL, "latin_font_large_monospaced", latin_font_large_monospaced);
    lv_xml_register_font(NULL, "latin_font_super_large_monospaced", latin_font_super_large_monospaced);
    lv_xml_register_font(NULL, "latin_font_super_super_large_monospaced", latin_font_super_super_large_monospaced);
    lv_xml_register_font(NULL, "latin_font_small_monospaced", latin_font_small_monospaced);
    lv_xml_register_font(NULL, "deskmoo_font_pico8_large", deskmoo_font_pico8_large);
    lv_xml_register_font(NULL, "deskmoo_font_small", deskmoo_font_small);
    lv_xml_register_font(NULL, "deskmoo_font_medium", deskmoo_font_medium);

    /* Register subjects */
    lv_xml_register_subject(NULL, "subject_focus_complete", subject_focus_complete);

    /* Register callbacks */

    /* Register easing callbacks */
#endif

    /* Register all the global assets so that they won't be created again when globals.xml is parsed.
     * While running in the editor skip this step to update the preview when the XML changes */
#if defined(LV_USE_XML) && LV_USE_XML && !defined(LV_EDITOR_PREVIEW)
    /* Register images */
    lv_xml_register_image(NULL, "home_background", home_background);
    lv_xml_register_image(NULL, "frame_00", frame_00);
    lv_xml_register_image(NULL, "frame_01", frame_01);
    lv_xml_register_image(NULL, "frame_02", frame_02);
    lv_xml_register_image(NULL, "frame_03", frame_03);
    lv_xml_register_image(NULL, "frame_04", frame_04);
    lv_xml_register_image(NULL, "frame_05", frame_05);
    lv_xml_register_image(NULL, "frame_06", frame_06);
    lv_xml_register_image(NULL, "frame_07", frame_07);
    lv_xml_register_image(NULL, "top_nav", top_nav);
    lv_xml_register_image(NULL, "nav_default", nav_default);
    lv_xml_register_image(NULL, "home_focused", home_focused);
    lv_xml_register_image(NULL, "home_selected", home_selected);
    lv_xml_register_image(NULL, "home_focused_selected", home_focused_selected);
    lv_xml_register_image(NULL, "stats_focused", stats_focused);
    lv_xml_register_image(NULL, "stats_selected", stats_selected);
    lv_xml_register_image(NULL, "stats_focused_selected", stats_focused_selected);
    lv_xml_register_image(NULL, "settings_focused", settings_focused);
    lv_xml_register_image(NULL, "settings_selected", settings_selected);
    lv_xml_register_image(NULL, "settings_focused_selected", settings_focused_selected);
    lv_xml_register_image(NULL, "home_parent", home_parent);
    lv_xml_register_image(NULL, "focus", focus);
    lv_xml_register_image(NULL, "focus_highlight", focus_highlight);
    lv_xml_register_image(NULL, "break_time", break_time);
    lv_xml_register_image(NULL, "break_time_highlight", break_time_highlight);
    lv_xml_register_image(NULL, "streak", streak);
    lv_xml_register_image(NULL, "streak_highlight", streak_highlight);
    lv_xml_register_image(NULL, "home_exit", home_exit);
    lv_xml_register_image(NULL, "home_exit_highlight", home_exit_highlight);
    lv_xml_register_image(NULL, "worker_base", worker_base);
    lv_xml_register_image(NULL, "worker_move1", worker_move1);
    lv_xml_register_image(NULL, "worker_move2", worker_move2);
    lv_xml_register_image(NULL, "worker_move3", worker_move3);
    lv_xml_register_image(NULL, "worker_move4", worker_move4);
    lv_xml_register_image(NULL, "worker_move5", worker_move5);
    lv_xml_register_image(NULL, "coffee_frame1", coffee_frame1);
    lv_xml_register_image(NULL, "coffee_frame2", coffee_frame2);
    lv_xml_register_image(NULL, "coffee_frame3", coffee_frame3);
    lv_xml_register_image(NULL, "coffee_frame4", coffee_frame4);
    lv_xml_register_image(NULL, "coffee_frame5", coffee_frame5);
    lv_xml_register_image(NULL, "coffee_frame6", coffee_frame6);
    lv_xml_register_image(NULL, "plant_frame1", plant_frame1);
    lv_xml_register_image(NULL, "plant_frame2", plant_frame2);
    lv_xml_register_image(NULL, "plant_frame3", plant_frame3);
    lv_xml_register_image(NULL, "plant_frame4", plant_frame4);
    lv_xml_register_image(NULL, "plant_frame5", plant_frame5);
    lv_xml_register_image(NULL, "focus_parent", focus_parent);
    lv_xml_register_image(NULL, "play", play);
    lv_xml_register_image(NULL, "play_highlight", play_highlight);
    lv_xml_register_image(NULL, "pause", pause);
    lv_xml_register_image(NULL, "pause_highlight", pause_highlight);
    lv_xml_register_image(NULL, "reset", reset);
    lv_xml_register_image(NULL, "reset_highlight", reset_highlight);
    lv_xml_register_image(NULL, "transition_focus_complete_banner", transition_focus_complete_banner);
    lv_xml_register_image(NULL, "focus_banner_left", focus_banner_left);
    lv_xml_register_image(NULL, "focus_banner_right", focus_banner_right);
    lv_xml_register_image(NULL, "tomato_completed", tomato_completed);
    lv_xml_register_image(NULL, "relax_box_transition", relax_box_transition);
    lv_xml_register_image(NULL, "stretch_box_transition", stretch_box_transition);
    lv_xml_register_image(NULL, "stretch_box_animation1", stretch_box_animation1);
    lv_xml_register_image(NULL, "stretch_box_animation2", stretch_box_animation2);
    lv_xml_register_image(NULL, "stretch_box_animation3", stretch_box_animation3);
    lv_xml_register_image(NULL, "stretch_box_animation4", stretch_box_animation4);
    lv_xml_register_image(NULL, "stretch_box_animation5", stretch_box_animation5);
    lv_xml_register_image(NULL, "stretch_box_animation6", stretch_box_animation6);
    lv_xml_register_image(NULL, "stretch_box_animation7", stretch_box_animation7);
    lv_xml_register_image(NULL, "stretch_box_animation8", stretch_box_animation8);
    lv_xml_register_image(NULL, "stretch_box_animation9", stretch_box_animation9);
    lv_xml_register_image(NULL, "stretch_box_animation10", stretch_box_animation10);
    lv_xml_register_image(NULL, "stretch_box_animation11", stretch_box_animation11);
    lv_xml_register_image(NULL, "relax_box_animation1", relax_box_animation1);
    lv_xml_register_image(NULL, "relax_box_animation2", relax_box_animation2);
    lv_xml_register_image(NULL, "relax_box_animation3", relax_box_animation3);
    lv_xml_register_image(NULL, "relax_box_animation4", relax_box_animation4);
    lv_xml_register_image(NULL, "relax_box_animation5", relax_box_animation5);
    lv_xml_register_image(NULL, "relax_box_animation6", relax_box_animation6);
    lv_xml_register_image(NULL, "relax_box_animation7", relax_box_animation7);
    lv_xml_register_image(NULL, "relax_box_animation8", relax_box_animation8);
    lv_xml_register_image(NULL, "relax_box_animation9", relax_box_animation9);
    lv_xml_register_image(NULL, "relax_box_animation10", relax_box_animation10);
    lv_xml_register_image(NULL, "relax_box_animation11", relax_box_animation11);
    lv_xml_register_image(NULL, "stretch_parent", stretch_parent);
    lv_xml_register_image(NULL, "skip", skip);
    lv_xml_register_image(NULL, "skip_highlight", skip_highlight);
    lv_xml_register_image(NULL, "relax_parent", relax_parent);
    lv_xml_register_image(NULL, "relax_parent_mini", relax_parent_mini);
#endif

#if !defined(LV_USE_XML) || LV_USE_XML == 0
    /*--------------------
     *  Permanent screens
     *-------------------*/
    /* If XML is enabled it's assumed that the permanent screens are created
     * manually from XML using lv_xml_create() */
#endif
}

void DESKMOO_UI_set_target(uint32_t target)
{
    DESKMOO_UI_target = target;
}

uint32_t DESKMOO_UI_get_target(void)
{
    return DESKMOO_UI_target;
}

bool DESKMOO_UI_check_target(uint32_t target)
{
    return (DESKMOO_UI_target & target) ? true : false;
}

/* Callbacks */

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void check_font(lv_font_t ** font, const char * name)
{
    if (!(*font)) {
        *font = (lv_font_t *)LV_FONT_DEFAULT;
        LV_LOG_WARN("font `%s` was not set. Using `LV_FONT_DEFAULT` instead", name);
    }
}