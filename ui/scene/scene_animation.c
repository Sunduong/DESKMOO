#include "scene_animation.h"

#include "DESKMOO_UI.h"
#include "esp_log.h"

/* The exported image pointers are populated by DESKMOO_UI_init(). */
static const void **const home_frames[] = {
    &worker_move1, &worker_move2, &worker_move3, &worker_move4,
    &worker_move5, &worker_move4, &worker_move3, &worker_move2,
};

static const void **const coffee_frames[] = {
    &coffee_frame1, &coffee_frame2, &coffee_frame3,
    &coffee_frame4, &coffee_frame5, &coffee_frame6,
};

static const void **const plant_frames[] = {
    &plant_frame1, &plant_frame2, &plant_frame3,
    &plant_frame4, &plant_frame5, &plant_frame1,
};

typedef struct {
    const char *widget_name;
    const void **const *frames;
    uint32_t frame_count;
    uint32_t frame_ms;
} anim_desc_t;

static const anim_desc_t home_anims[] = {
    { "worker_motion",  home_frames,    LV_ARRAYLEN(home_frames),   300 },
    { "coffee_motion",  coffee_frames,  LV_ARRAYLEN(coffee_frames), 300 },
    { "plant_motion",   plant_frames,   LV_ARRAYLEN(plant_frames),  400 },
};

static void show_frame(void *widget, int32_t index)
{
    lv_obj_t *image = widget;
    const anim_desc_t *desc = lv_obj_get_user_data(image);  

    /* LVGL emits frame_count at the end of each cycle. */
    if ((uint32_t)index >= desc->frame_count) return;   

    const void *src = *desc->frames[index];
    if (lv_image_get_src(image) != src) 
    {
        lv_image_set_src(image, src);
    }
}

static void on_focus_overlay_changed(lv_observer_t *observer, lv_subject_t *subject)
{
    lv_obj_t *image = lv_observer_get_target_obj(observer);
    lv_anim_t *loop = lv_anim_get(image, show_frame);
    if (loop == NULL) return;

    if (lv_subject_get_int(subject)) {
        lv_anim_pause(loop);
    } else {
        lv_anim_resume(loop);
    }
}

static void play_image_loop(lv_obj_t *home, const anim_desc_t *desc)
{
    lv_obj_t *image = lv_obj_find_by_name(home, desc->widget_name);
    if (image == NULL) 
    {
        ESP_LOGE("HOME", "Missing animation widget: %s", desc->widget_name);
        return;
    }
    if (lv_anim_get(image, show_frame) != NULL) return;

    /* The motion image widgets reserve their user data for this descriptor. */
    lv_obj_set_user_data(image, (void *)desc);

    lv_anim_t animation;
    lv_anim_init(&animation);
    lv_anim_set_var(&animation, image);
    lv_anim_set_exec_cb(&animation, show_frame);
    lv_anim_set_values(&animation, 0, desc->frame_count);
    lv_anim_set_duration(&animation, desc->frame_count * desc->frame_ms);
    lv_anim_set_repeat_count(&animation, LV_ANIM_REPEAT_INFINITE);
    if (lv_anim_start(&animation) != NULL) {
        lv_subject_add_observer_obj(subject_focus_complete, on_focus_overlay_changed, image, NULL);
    }
}

void scene_animation_play_home(lv_obj_t *home)
{
    for (size_t i = 0; i < LV_ARRAYLEN(home_anims); ++i) 
    {
        play_image_loop(home, &home_anims[i]);
    }
}
