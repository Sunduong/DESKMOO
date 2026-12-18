/**
 * @file transition_overlay_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "transition_overlay_gen.h"
#include "../DESKMOO_UI.h"

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

typedef struct {
    /* Index is the <COMP>_TIMELINE_* enum. Kept here rather than the root's
     * user_data, which stays free for the user. */
    lv_anim_timeline_t ** timelines;
} transition_overlay_t;

/***********************
 *  STATIC VARIABLES
 **********************/

/***********************
 *  STATIC PROTOTYPES
 **********************/

static lv_anim_timeline_t * timeline_timeline_dim_create(lv_obj_t * obj);

static uint32_t transition_overlay_get_instance_event;
static void transition_overlay_get_instance_cb(lv_event_t * e);
static transition_overlay_t * transition_overlay_get_instance(lv_obj_t * obj);
static void transition_overlay_destroy_instance(transition_overlay_t * inst);
static void transition_overlay_delete_cb(lv_event_t * e);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * transition_overlay_create(lv_obj_t * parent, const void * banner_src)
{
    LV_TRACE_OBJ_CREATE("begin");

    static lv_style_t style_shade;
    static lv_style_t style_content;
    static lv_style_t style_choice;

    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&style_shade);
        lv_style_init(&style_content);
        lv_style_init(&style_choice);

        lv_style_set_bg_color(&style_shade, lv_color_hex(0x000000));
        lv_style_set_bg_opa(&style_shade, 200);
        lv_style_set_border_width(&style_shade, 0);
        lv_style_set_radius(&style_shade, 0);
        lv_style_set_pad_all(&style_shade, 0);
        lv_style_set_bg_opa(&style_content, 0);
        lv_style_set_border_width(&style_content, 0);
        lv_style_set_radius(&style_content, 0);
        lv_style_set_pad_all(&style_content, 0);
        lv_style_set_width(&style_choice, 150);
        lv_style_set_height(&style_choice, 150);
        lv_style_set_bg_opa(&style_choice, 0);
        lv_style_set_border_width(&style_choice, 0);
        lv_style_set_shadow_width(&style_choice, 0);
        lv_style_set_outline_width(&style_choice, 0);
        lv_style_set_radius(&style_choice, 0);
        lv_style_set_pad_all(&style_choice, 0);
        lv_style_set_text_font(&style_choice, deskmoo_font_pico8_large);
        lv_style_set_text_color(&style_choice, lv_color_hex(0xffffff));

        style_inited = true;
    }


    lv_obj_t * the_root = NULL;

    if(transition_overlay_get_instance_event == 0) transition_overlay_get_instance_event = lv_event_register_id();
    transition_overlay_t * inst = lv_malloc(sizeof(transition_overlay_t));
    lv_memzero(inst, sizeof(transition_overlay_t));

    #if DESKMOO_UI_CHECK_COMPILE_TARGET(DESKMOO_UI_TARGET_ALL)
    if (DESKMOO_UI_check_target(DESKMOO_UI_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(parent);
        lv_obj_set_name_static(lv_obj_0, "transition_overlay_#");
        lv_obj_add_event_cb(lv_obj_0, transition_overlay_get_instance_cb, transition_overlay_get_instance_event, inst);
        lv_obj_set_width(lv_obj_0, lv_pct(100));
        lv_obj_set_height(lv_obj_0, lv_pct(100));
        lv_obj_set_align(lv_obj_0, LV_ALIGN_CENTER);
        lv_obj_set_clickable(lv_obj_0, false);
        lv_obj_set_scrollable(lv_obj_0, false);

        lv_obj_add_style(lv_obj_0, &style_shade, 0);
        lv_obj_t * completion_content = lv_obj_create(lv_obj_0);
        lv_obj_set_name(completion_content, "completion_content");
        lv_obj_set_width(completion_content, lv_pct(100));
        lv_obj_set_height(completion_content, lv_pct(100));
        lv_obj_set_align(completion_content, LV_ALIGN_CENTER);
        lv_obj_set_clickable(completion_content, false);
        lv_obj_set_scrollable(completion_content, false);
        lv_obj_add_style(completion_content, &style_content, 0);
        lv_obj_t * completion_icon = lv_image_create(completion_content);
        lv_obj_set_name(completion_icon, "completion_icon");
        lv_image_set_src(completion_icon, tomato_completed);
        lv_obj_set_align(completion_icon, LV_ALIGN_CENTER);
        lv_obj_set_y(completion_icon, -118);
        lv_obj_set_style_opa(completion_icon, 0, 0);
        lv_obj_set_clickable(completion_icon, false);

        lv_obj_t * banner_left = lv_image_create(completion_content);
        lv_obj_set_name(banner_left, "banner_left");
        lv_image_set_src(banner_left, focus_banner_left);
        lv_obj_set_align(banner_left, LV_ALIGN_LEFT_MID);
        lv_obj_set_style_translate_x(banner_left, -320, 0);
        lv_obj_set_clickable(banner_left, false);

        lv_obj_t * banner_right = lv_image_create(completion_content);
        lv_obj_set_name(banner_right, "banner_right");
        lv_image_set_src(banner_right, focus_banner_right);
        lv_obj_set_align(banner_right, LV_ALIGN_RIGHT_MID);
        lv_obj_set_style_translate_x(banner_right, 320, 0);
        lv_obj_set_clickable(banner_right, false);

        lv_obj_t * focus = lv_label_create(completion_content);
        lv_obj_set_name(focus, "focus");
        lv_label_set_text(focus, "FOCUS");
        lv_obj_set_align(focus, LV_ALIGN_CENTER);
        lv_obj_set_y(focus, -40);
        lv_obj_set_style_text_font(focus, latin_font_super_large_monospaced, 0);
        lv_obj_set_style_text_color(focus, lv_color_hex(0xffffff), 0);
        lv_obj_set_style_text_opa(focus, 0, 0);

        lv_obj_t * complete_title = lv_label_create(completion_content);
        lv_obj_set_name(complete_title, "complete_title");
        lv_label_set_text(complete_title, "COMPLETE");
        lv_obj_set_align(complete_title, LV_ALIGN_CENTER);
        lv_obj_set_y(complete_title, 5);
        lv_obj_set_style_text_font(complete_title, latin_font_super_super_large_monospaced, 0);
        lv_obj_set_style_text_color(complete_title, lv_color_hex(0xffc340), 0);
        lv_obj_set_style_text_opa(complete_title, 0, 0);
        lv_obj_set_style_transform_pivot_x(complete_title, lv_pct(50), 0);
        lv_obj_set_style_transform_pivot_y(complete_title, lv_pct(50), 0);

        lv_obj_t * session = lv_label_create(completion_content);
        lv_obj_set_name(session, "session");
        lv_label_set_text(session, "------  +1 SESSION ------");
        lv_obj_set_align(session, LV_ALIGN_CENTER);
        lv_obj_set_y(session, 50);
        lv_obj_set_style_text_font(session, latin_font_small_monospaced, 0);
        lv_obj_set_style_text_color(session, lv_color_hex(0xffffff), 0);
        lv_obj_set_style_text_opa(session, 0, 0);
        lv_obj_set_style_transform_pivot_x(session, lv_pct(50), 0);
        lv_obj_set_style_transform_pivot_y(session, lv_pct(50), 0);

        lv_obj_t * selection_content = lv_obj_create(lv_obj_0);
        lv_obj_set_name(selection_content, "selection_content");
        lv_obj_set_width(selection_content, lv_pct(100));
        lv_obj_set_height(selection_content, lv_pct(100));
        lv_obj_set_align(selection_content, LV_ALIGN_CENTER);
        lv_obj_set_hidden(selection_content, true);
        lv_obj_set_clickable(selection_content, false);
        lv_obj_set_scrollable(selection_content, false);
        lv_obj_add_style(selection_content, &style_content, 0);
        lv_obj_t * btn_transition_stretch = lv_button_create(selection_content);
        lv_obj_set_name(btn_transition_stretch, "btn_transition_stretch");
        lv_obj_set_align(btn_transition_stretch, LV_ALIGN_CENTER);
        lv_obj_set_x(btn_transition_stretch, -83);
        lv_obj_set_style_bg_image_src(btn_transition_stretch, stretch_box_transition, 0);
        lv_obj_add_style(btn_transition_stretch, &style_choice, 0);
        lv_obj_t * lv_label_0 = lv_label_create(btn_transition_stretch);
        lv_label_set_text(lv_label_0, "STRETCH");
        lv_obj_set_align(lv_label_0, LV_ALIGN_CENTER);
        lv_obj_set_y(lv_label_0, 50);

        lv_obj_t * btn_transition_relax = lv_button_create(selection_content);
        lv_obj_set_name(btn_transition_relax, "btn_transition_relax");
        lv_obj_set_align(btn_transition_relax, LV_ALIGN_CENTER);
        lv_obj_set_x(btn_transition_relax, 83);
        lv_obj_set_style_bg_image_src(btn_transition_relax, relax_box_transition, 0);
        lv_obj_add_style(btn_transition_relax, &style_choice, 0);
        lv_obj_t * lv_label_1 = lv_label_create(btn_transition_relax);
        lv_label_set_text(lv_label_1, "RELAX");
        lv_obj_set_align(lv_label_1, LV_ALIGN_CENTER);
        lv_obj_set_y(lv_label_1, 50);

        lv_obj_t * label_auto_relax = lv_label_create(selection_content);
        lv_obj_set_name(label_auto_relax, "label_auto_relax");
        lv_label_set_text(label_auto_relax, "Auto-relax in 7s");
        lv_obj_set_align(label_auto_relax, LV_ALIGN_TOP_MID);
        lv_obj_set_y(label_auto_relax, 251);
        lv_obj_set_style_text_font(label_auto_relax, latin_font_small_monospaced, 0);
        lv_obj_set_style_text_color(label_auto_relax, lv_color_hex(0xffffff), 0);


        /* create animation timeline(s) */
        lv_anim_timeline_t ** at_array = lv_malloc(sizeof(lv_anim_timeline_t *) * _TRANSITION_OVERLAY_TIMELINE_CNT);
        at_array[TRANSITION_OVERLAY_TIMELINE_TIMELINE_DIM] = timeline_timeline_dim_create(lv_obj_0);
        inst->timelines = at_array;

        the_root = lv_obj_0;
    }
    #endif

    if(the_root) lv_obj_add_event_cb(the_root, transition_overlay_delete_cb, LV_EVENT_DELETE, inst);
    else transition_overlay_destroy_instance(inst); /* no target matched, so nothing owns it */

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

lv_anim_timeline_t * transition_overlay_get_timeline(lv_obj_t * obj, transition_overlay_timeline_t timeline_id)
{
    if ((uint32_t)timeline_id >= _TRANSITION_OVERLAY_TIMELINE_CNT) {
        LV_LOG_WARN("transition_overlay has no timeline with %d ID", timeline_id);
        return NULL;
    }

    transition_overlay_t * inst = transition_overlay_get_instance(obj);
    return inst ? inst->timelines[timeline_id] : NULL;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

/* Helper function to execute animations */
static void int_anim_exec_cb(lv_anim_t * a, int32_t v)
{
    uint32_t data = (lv_uintptr_t)lv_anim_get_user_data(a);
    lv_style_prop_t prop = data >> 24;
    lv_style_selector_t selector = data & 0x00ffffff;

    lv_style_value_t style_value;
    style_value.num = v;
    lv_obj_set_local_style_prop(a->var, prop, style_value, selector);
}

static lv_anim_timeline_t * timeline_timeline_dim_create(lv_obj_t * obj)
{
    lv_anim_timeline_t * at = lv_anim_timeline_create();
    lv_anim_timeline_t * at_to_merge = NULL;

    lv_anim_t a;
    uint32_t selector_and_prop;

    selector_and_prop = ((LV_STYLE_TRANSLATE_X & 0xff) << 24) | 0;
    lv_anim_init(&a);
    lv_anim_set_custom_exec_cb(&a, int_anim_exec_cb);
    lv_anim_set_var(&a, lv_obj_find_by_name(obj, "banner_left"));
    lv_anim_set_values(&a, -320, 0);
    lv_anim_set_duration(&a, 800);
    lv_anim_set_user_data(&a, (void *)((uintptr_t)selector_and_prop));
    lv_anim_set_path_cb(&a, lv_anim_path_ease_out);
    lv_anim_timeline_add(at, 500, &a);

    selector_and_prop = ((LV_STYLE_TRANSLATE_X & 0xff) << 24) | 0;
    lv_anim_init(&a);
    lv_anim_set_custom_exec_cb(&a, int_anim_exec_cb);
    lv_anim_set_var(&a, lv_obj_find_by_name(obj, "banner_right"));
    lv_anim_set_values(&a, 320, 0);
    lv_anim_set_duration(&a, 800);
    lv_anim_set_user_data(&a, (void *)((uintptr_t)selector_and_prop));
    lv_anim_set_path_cb(&a, lv_anim_path_ease_out);
    lv_anim_timeline_add(at, 500, &a);

    selector_and_prop = ((LV_STYLE_OPA & 0xff) << 24) | 0;
    lv_anim_init(&a);
    lv_anim_set_custom_exec_cb(&a, int_anim_exec_cb);
    lv_anim_set_var(&a, lv_obj_find_by_name(obj, "completion_icon"));
    lv_anim_set_values(&a, 0, 255);
    lv_anim_set_duration(&a, 1);
    lv_anim_set_user_data(&a, (void *)((uintptr_t)selector_and_prop));
    lv_anim_timeline_add(at, 1500, &a);

    selector_and_prop = ((LV_STYLE_TRANSFORM_SCALE_X & 0xff) << 24) | 0;
    lv_anim_init(&a);
    lv_anim_set_custom_exec_cb(&a, int_anim_exec_cb);
    lv_anim_set_var(&a, lv_obj_find_by_name(obj, "complete_title"));
    lv_anim_set_values(&a, 640, 256);
    lv_anim_set_duration(&a, 500);
    lv_anim_set_user_data(&a, (void *)((uintptr_t)selector_and_prop));
    lv_anim_timeline_add(at, 1500, &a);

    selector_and_prop = ((LV_STYLE_TRANSFORM_SCALE_Y & 0xff) << 24) | 0;
    lv_anim_init(&a);
    lv_anim_set_custom_exec_cb(&a, int_anim_exec_cb);
    lv_anim_set_var(&a, lv_obj_find_by_name(obj, "complete_title"));
    lv_anim_set_values(&a, 640, 256);
    lv_anim_set_duration(&a, 500);
    lv_anim_set_user_data(&a, (void *)((uintptr_t)selector_and_prop));
    lv_anim_timeline_add(at, 1500, &a);

    selector_and_prop = ((LV_STYLE_TEXT_OPA & 0xff) << 24) | 0;
    lv_anim_init(&a);
    lv_anim_set_custom_exec_cb(&a, int_anim_exec_cb);
    lv_anim_set_var(&a, lv_obj_find_by_name(obj, "complete_title"));
    lv_anim_set_values(&a, 0, 255);
    lv_anim_set_duration(&a, 300);
    lv_anim_set_user_data(&a, (void *)((uintptr_t)selector_and_prop));
    lv_anim_timeline_add(at, 1500, &a);

    selector_and_prop = ((LV_STYLE_TEXT_OPA & 0xff) << 24) | 0;
    lv_anim_init(&a);
    lv_anim_set_custom_exec_cb(&a, int_anim_exec_cb);
    lv_anim_set_var(&a, lv_obj_find_by_name(obj, "focus"));
    lv_anim_set_values(&a, 0, 255);
    lv_anim_set_duration(&a, 1);
    lv_anim_set_user_data(&a, (void *)((uintptr_t)selector_and_prop));
    lv_anim_timeline_add(at, 1500, &a);

    selector_and_prop = ((LV_STYLE_TEXT_OPA & 0xff) << 24) | 0;
    lv_anim_init(&a);
    lv_anim_set_custom_exec_cb(&a, int_anim_exec_cb);
    lv_anim_set_var(&a, lv_obj_find_by_name(obj, "session"));
    lv_anim_set_values(&a, 0, 255);
    lv_anim_set_duration(&a, 1);
    lv_anim_set_user_data(&a, (void *)((uintptr_t)selector_and_prop));
    lv_anim_timeline_add(at, 1500, &a);

    return at;
}

static void transition_overlay_get_instance_cb(lv_event_t * e)
{
    void ** out = lv_event_get_param(e);
    *out = lv_event_get_user_data(e);
}

static transition_overlay_t * transition_overlay_get_instance(lv_obj_t * obj)
{
    transition_overlay_t * inst = NULL;
    for(lv_obj_t * o = obj; o && !inst; o = lv_obj_get_parent(o)) {
        lv_obj_send_event(o, transition_overlay_get_instance_event, &inst);
    }
    return inst;
}

static void transition_overlay_destroy_instance(transition_overlay_t * inst)
{
    if(inst->timelines) {
        for(uint32_t i = 0; i < 1; i++) lv_anim_timeline_delete(inst->timelines[i]);
        lv_free(inst->timelines);
    }
    lv_free(inst);
}

static void transition_overlay_delete_cb(lv_event_t * e)
{
    transition_overlay_destroy_instance(lv_event_get_user_data(e));
}

