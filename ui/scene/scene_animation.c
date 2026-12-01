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

void scene_animation_play_home(lv_obj_t *home)
{
    lv_obj_t *motion = lv_obj_find_by_name(home, "worker_motion");
    if (motion == NULL) {
        ESP_LOGE("HOME", "Home screen is missing worker_motion");
        return;
    }
    if (lv_anim_get(motion, show_home_frame) != NULL) return;

    lv_anim_t animation;
    lv_anim_init(&animation);
    lv_anim_set_var(&animation, motion);
    lv_anim_set_exec_cb(&animation, show_home_frame);
    lv_anim_set_values(&animation, 0, LV_ARRAYLEN(home_frames));
    lv_anim_set_duration(&animation, LV_ARRAYLEN(home_frames) * HOME_FRAME_MS);
    lv_anim_set_repeat_count(&animation, LV_ANIM_REPEAT_INFINITE);
    lv_anim_start(&animation);
}
