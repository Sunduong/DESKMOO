#include "menu_internal.h"

/* 0.png, 10.png, ... 100.png được đóng gói một lần cho mọi đồng hồ. */
extern const lv_image_dsc_t menu_progress_frames[11];

lv_obj_t *menu_progress_create(lv_obj_t *panel, const char *name, int32_t y)
{
    lv_obj_t *bar = lv_image_create(panel);
    if (!bar) return NULL;
    lv_obj_set_name_static(bar, name);
    lv_obj_align(bar, LV_ALIGN_TOP_MID, 0, y);
    return bar;
}

uint32_t menu_progress_update(lv_obj_t *bar, uint32_t remaining_ms, uint32_t duration_ms)
{
    const uint32_t segments = MENU_ARRAYLEN(menu_progress_frames) - 1;
    remaining_ms = LV_MIN(remaining_ms, duration_ms);

    /* Làm tròn lên để giữ vạch cuối cùng tới khi hết giờ. */
    uint32_t index = remaining_ms ? 1 + (uint64_t)(remaining_ms - 1) * segments / duration_ms : 0;
    const lv_image_dsc_t *frame = &menu_progress_frames[index];
    if (lv_image_get_src(bar) != frame) lv_image_set_src(bar, frame);

    if (index == 0) return 0;
    uint32_t next_segment = remaining_ms - (uint64_t)(index - 1) * duration_ms / segments;
    uint32_t next_second = (remaining_ms - 1) % 1000 + 1;
    return LV_MIN(next_segment, next_second);
}
