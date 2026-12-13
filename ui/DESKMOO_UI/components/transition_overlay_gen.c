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

    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&style_shade);

        lv_style_set_bg_color(&style_shade, lv_color_hex(0x000000));
        lv_style_set_bg_opa(&style_shade, 200);
        lv_style_set_border_width(&style_shade, 0);
        lv_style_set_radius(&style_shade, 0);
        lv_style_set_pad_all(&style_shade, 0);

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
        lv_obj_set_flex_flow(lv_obj_0, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_clickable(lv_obj_0, false);
        lv_obj_set_scrollable(lv_obj_0, false);
        lv_obj_set_style_bg_opa(lv_obj_0, 0, 0);
        lv_obj_set_style_border_width(lv_obj_0, 0, 0);
        lv_obj_set_style_radius(lv_obj_0, 0, 0);
        lv_obj_set_style_pad_all(lv_obj_0, 0, 0);
        lv_obj_set_style_pad_row(lv_obj_0, 0, 0);

        lv_obj_t * shade_top = lv_obj_create(lv_obj_0);
        lv_obj_set_name(shade_top, "shade_top");
        lv_obj_set_width(shade_top, lv_pct(100));
        lv_obj_set_height(shade_top, 0);
        lv_obj_set_flex_grow(shade_top, 1);
        lv_obj_set_clickable(shade_top, false);
        lv_obj_set_scrollable(shade_top, false);
        lv_obj_add_style(shade_top, &style_shade, 0);
        lv_obj_t * completion_icon = lv_image_create(shade_top);
        lv_obj_set_name(completion_icon, "completion_icon");
        lv_image_set_src(completion_icon, tomato_completed);
        lv_obj_set_align(completion_icon, LV_ALIGN_CENTER);
        lv_obj_set_style_opa(completion_icon, 0, 0);
        lv_obj_set_clickable(completion_icon, false);

        lv_obj_t * banner_content = lv_obj_create(lv_obj_0);
        lv_obj_set_name(banner_content, "banner_content");
        lv_obj_set_width(banner_content, lv_pct(100));
        lv_obj_set_height(banner_content, 150);
        lv_obj_set_align(banner_content, LV_ALIGN_CENTER);
        lv_obj_set_clickable(banner_content, false);
        lv_obj_set_scrollable(banner_content, false);
        lv_obj_set_style_bg_opa(banner_content, 0, 0);
        lv_obj_set_style_border_width(banner_content, 0, 0);
        lv_obj_set_style_radius(banner_content, 0, 0);
        lv_obj_set_style_pad_all(banner_content, 0, 0);
        lv_obj_t * banner_left = lv_image_create(banner_content);
        lv_obj_set_name(banner_left, "banner_left");
        lv_image_set_src(banner_left, focus_banner_left);
        lv_obj_set_align(banner_left, LV_ALIGN_LEFT_MID);
        lv_obj_set_style_translate_x(banner_left, -40, 0);
        lv_obj_set_clickable(banner_left, false);

        lv_obj_t * banner_right = lv_image_create(banner_content);
        lv_obj_set_name(banner_right, "banner_right");
        lv_image_set_src(banner_right, focus_banner_right);
        lv_obj_set_align(banner_right, LV_ALIGN_RIGHT_MID);
        lv_obj_set_style_translate_x(banner_right, 150, 0);
        lv_obj_set_clickable(banner_right, false);

        lv_obj_t * focus = lv_label_create(banner_content);
        lv_obj_set_name(focus, "focus");
        lv_label_set_text(focus, "FOCUS");
        lv_obj_set_align(focus, LV_ALIGN_CENTER);
        lv_obj_set_y(focus, -40);
        lv_obj_set_style_text_font(focus, latin_font_super_large_monospaced, 0);
        lv_obj_set_style_text_color(focus, lv_color_hex(0xffffff), 0);
        lv_obj_set_style_text_opa(focus, 0, 0);

        lv_obj_t * complete_title = lv_label_create(banner_content);
        lv_obj_set_name(complete_title, "complete_title");
        lv_label_set_text(complete_title, "COMPLETE");
        lv_obj_set_align(complete_title, LV_ALIGN_CENTER);
        lv_obj_set_y(complete_title, 5);
        lv_obj_set_style_text_font(complete_title, latin_font_super_super_large_monospaced, 0);
        lv_obj_set_style_text_color(complete_title, lv_color_hex(0xffc340), 0);
        lv_obj_set_style_text_opa(complete_title, 0, 0);
        lv_obj_set_style_transform_pivot_x(complete_title, lv_pct(50), 0);
        lv_obj_set_style_transform_pivot_y(complete_title, lv_pct(50), 0);

        lv_obj_t * session = lv_label_create(banner_content);
        lv_obj_set_name(session, "session");
        lv_label_set_text(session, "------  +1 SESSION ------");
        lv_obj_set_align(session, LV_ALIGN_CENTER);
        lv_obj_set_y(session, 50);
        lv_obj_set_style_text_font(session, latin_font_small_monospaced, 0);
        lv_obj_set_style_text_color(session, lv_color_hex(0xffffff), 0);
        lv_obj_set_style_text_opa(session, 0, 0);
        lv_obj_set_style_transform_pivot_x(session, lv_pct(50), 0);
        lv_obj_set_style_transform_pivot_y(session, lv_pct(50), 0);

        lv_obj_t * shade_bottom = lv_obj_create(lv_obj_0);
        lv_obj_set_name(shade_bottom, "shade_bottom");
        lv_obj_set_width(shade_bottom, lv_pct(100));
        lv_obj_set_height(shade_bottom, 0);
        lv_obj_set_flex_grow(shade_bottom, 1);
        lv_obj_set_clickable(shade_bottom, false);
        lv_obj_set_scrollable(shade_bottom, false);
        lv_obj_add_style(shade_bottom, &style_shade, 0);
        lv_obj_t * lv_label_0 = lv_label_create(shade_bottom);
        lv_label_set_text(lv_label_0, "------  +1 SESSION ------");
        lv_obj_set_align(lv_label_0, LV_ALIGN_CENTER);
        lv_obj_set_y(lv_label_0, 50);
        lv_obj_set_style_text_font(lv_label_0, latin_font_small_monospaced, 0);
        lv_obj_set_style_text_color(lv_label_0, lv_color_hex(0xffffff), 0);
        lv_obj_set_style_text_opa(lv_label_0, 0, 0);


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
    lv_anim_set_values(&a, -40, 0);
    lv_anim_set_duration(&a, 480);
    lv_anim_set_user_data(&a, (void *)((uintptr_t)selector_and_prop));
    lv_anim_set_path_cb(&a, lv_anim_path_ease_out);
    lv_anim_timeline_add(at, 0, &a);

    selector_and_prop = ((LV_STYLE_TRANSLATE_X & 0xff) << 24) | 0;
    lv_anim_init(&a);
    lv_anim_set_custom_exec_cb(&a, int_anim_exec_cb);
    lv_anim_set_var(&a, lv_obj_find_by_name(obj, "banner_right"));
    lv_anim_set_values(&a, 150, 0);
    lv_anim_set_duration(&a, 480);
    lv_anim_set_user_data(&a, (void *)((uintptr_t)selector_and_prop));
    lv_anim_set_path_cb(&a, lv_anim_path_ease_out);
    lv_anim_timeline_add(at, 0, &a);

    selector_and_prop = ((LV_STYLE_OPA & 0xff) << 24) | 0;
    lv_anim_init(&a);
    lv_anim_set_custom_exec_cb(&a, int_anim_exec_cb);
    lv_anim_set_var(&a, lv_obj_find_by_name(obj, "completion_icon"));
    lv_anim_set_values(&a, 0, 255);
    lv_anim_set_duration(&a, 1);
    lv_anim_set_user_data(&a, (void *)((uintptr_t)selector_and_prop));
    lv_anim_timeline_add(at, 400, &a);

    selector_and_prop = ((LV_STYLE_TRANSFORM_SCALE_X & 0xff) << 24) | 0;
    lv_anim_init(&a);
    lv_anim_set_custom_exec_cb(&a, int_anim_exec_cb);
    lv_anim_set_var(&a, lv_obj_find_by_name(obj, "complete_title"));
    lv_anim_set_values(&a, 320, 256);
    lv_anim_set_duration(&a, 240);
    lv_anim_set_user_data(&a, (void *)((uintptr_t)selector_and_prop));
    lv_anim_timeline_add(at, 180, &a);

    selector_and_prop = ((LV_STYLE_TRANSFORM_SCALE_Y & 0xff) << 24) | 0;
    lv_anim_init(&a);
    lv_anim_set_custom_exec_cb(&a, int_anim_exec_cb);
    lv_anim_set_var(&a, lv_obj_find_by_name(obj, "complete_title"));
    lv_anim_set_values(&a, 320, 256);
    lv_anim_set_duration(&a, 240);
    lv_anim_set_user_data(&a, (void *)((uintptr_t)selector_and_prop));
    lv_anim_timeline_add(at, 180, &a);

    selector_and_prop = ((LV_STYLE_TEXT_OPA & 0xff) << 24) | 0;
    lv_anim_init(&a);
    lv_anim_set_custom_exec_cb(&a, int_anim_exec_cb);
    lv_anim_set_var(&a, lv_obj_find_by_name(obj, "complete_title"));
    lv_anim_set_values(&a, 0, 255);
    lv_anim_set_duration(&a, 160);
    lv_anim_set_user_data(&a, (void *)((uintptr_t)selector_and_prop));
    lv_anim_timeline_add(at, 180, &a);

    selector_and_prop = ((LV_STYLE_TEXT_OPA & 0xff) << 24) | 0;
    lv_anim_init(&a);
    lv_anim_set_custom_exec_cb(&a, int_anim_exec_cb);
    lv_anim_set_var(&a, lv_obj_find_by_name(obj, "focus"));
    lv_anim_set_values(&a, 0, 255);
    lv_anim_set_duration(&a, 1);
    lv_anim_set_user_data(&a, (void *)((uintptr_t)selector_and_prop));
    lv_anim_timeline_add(at, 180, &a);

    selector_and_prop = ((LV_STYLE_TEXT_OPA & 0xff) << 24) | 0;
    lv_anim_init(&a);
    lv_anim_set_custom_exec_cb(&a, int_anim_exec_cb);
    lv_anim_set_var(&a, lv_obj_find_by_name(obj, "session"));
    lv_anim_set_values(&a, 0, 255);
    lv_anim_set_duration(&a, 1);
    lv_anim_set_user_data(&a, (void *)((uintptr_t)selector_and_prop));
    lv_anim_timeline_add(at, 480, &a);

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

