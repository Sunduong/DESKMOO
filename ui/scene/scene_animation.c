#include "scene_animation.h"

#include "DESKMOO_UI.h"
#include "esp_log.h"

enum { HOME_FRAME_MS = 300 };
/* The exported image pointers are populated by DESKMOO_UI_init(). */
static const void **const home_frames[] = {
    &worker_move1, &worker_move2, &worker_move3, &worker_move4,
    &worker_move5, &worker_move4, &worker_move3, &worker_move2,
};

static void show_home_frame(void *motion, int32_t index)
{
    if ((uint32_t)index >= LV_ARRAYLEN(home_frames)) return;
    lv_image_set_src(motion, *home_frames[index]);
}

enum { COFFEE_FRAME_MS = 200 };

static const void **const coffee_frames[] = {
    &coffee_frame1, &coffee_frame2, &coffee_frame3,
    &coffee_frame4, &coffee_frame5, &coffee_frame6,
};

static void show_coffee_frame(void *image, int32_t index)
{
    if ((uint32_t)index >= LV_ARRAYLEN(coffee_frames)) return;
    lv_image_set_src(image, *coffee_frames[index]);
}

enum { PLANT_FRAME_MS = 500 };

static const void **const plant_frames[] = {
    &plant_frame1, &plant_frame2, &plant_frame3,
    &plant_frame4, &plant_frame5, &plant_frame1,
};

static void show_plant_frame(void *image, int32_t index)
{
    if ((uint32_t)index >= LV_ARRAYLEN(plant_frames)) return;
    lv_image_set_src(image, *plant_frames[index]);
}

static void play_image_loop(lv_obj_t *home, const char *widget_name, lv_anim_exec_xcb_t show_frame, int32_t frame_count, uint32_t frame_ms)
{
    lv_obj_t *image = lv_obj_find_by_name(home, widget_name);
    if (image == NULL) 
    {
        ESP_LOGE("HOME", "Missing animation widget: %s", widget_name);
        return;
    }

    if (lv_anim_get(image, show_frame) != NULL) return;

    lv_anim_t animation;
    lv_anim_init(&animation);
    lv_anim_set_var(&animation, image);
    lv_anim_set_exec_cb(&animation, show_frame);
    lv_anim_set_values(&animation, 0, frame_count);
    lv_anim_set_duration(&animation, frame_count * frame_ms);
    lv_anim_set_repeat_count(&animation, LV_ANIM_REPEAT_INFINITE);
    lv_anim_start(&animation);
}

void scene_animation_play_home(lv_obj_t *home)
{
    play_image_loop(home, "worker_motion", show_home_frame, LV_ARRAYLEN(home_frames), HOME_FRAME_MS);

    play_image_loop(home, "coffee_motion", show_coffee_frame, LV_ARRAYLEN(coffee_frames), COFFEE_FRAME_MS);

    play_image_loop(home, "plant_motion", show_plant_frame, LV_ARRAYLEN(plant_frames), PLANT_FRAME_MS);
}
