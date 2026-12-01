/**
 * @file home_worker_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "home_worker_gen.h"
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

lv_obj_t * home_worker_create(lv_obj_t * parent)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if DESKMOO_UI_CHECK_COMPILE_TARGET(DESKMOO_UI_TARGET_ALL)
    if (DESKMOO_UI_check_target(DESKMOO_UI_TARGET_ALL)) {
        lv_obj_t * lv_image_0 = lv_image_create(parent);
        lv_obj_set_name_static(lv_image_0, "home_worker_#");
        lv_image_set_src(lv_image_0, worker_base);
        lv_obj_set_width(lv_image_0, 352);
        lv_obj_set_height(lv_image_0, 210);

        lv_obj_t * worker_motion = lv_image_create(lv_image_0);
        lv_obj_set_name(worker_motion, "worker_motion");
        lv_image_set_src(worker_motion, worker_move1);
        lv_obj_set_x(worker_motion, 120);
        lv_obj_set_y(worker_motion, 66);

        the_root = lv_image_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

