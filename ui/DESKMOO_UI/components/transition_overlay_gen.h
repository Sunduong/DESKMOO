/**
 * @file transition_overlay_gen.h
 */

#ifndef LVGL_PRO_TRANSITION_OVERLAY_GEN_H
#define LVGL_PRO_TRANSITION_OVERLAY_GEN_H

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

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

typedef enum {
    TRANSITION_OVERLAY_TIMELINE_TIMELINE_DIM = 0,
    _TRANSITION_OVERLAY_TIMELINE_CNT = 1
}transition_overlay_timeline_t;

/**********************
 * GLOBAL PROTOTYPES
 **********************/

lv_obj_t * transition_overlay_create(lv_obj_t * parent, const void * banner_src);

/**
 * Get a timeline of a transition_overlay
 * @param obj          pointer to a transition_overlay component
 * @param timeline_id  ID of the timeline
 * @return             pointer to the timeline or NULL if not found
 */
lv_anim_timeline_t * transition_overlay_get_timeline(lv_obj_t * obj, transition_overlay_timeline_t timeline_id);

/**********************
 *      MACROS
 **********************/

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*LVGL_PRO_TRANSITION_OVERLAY_GEN_H*/