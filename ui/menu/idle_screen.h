#ifndef IDLE_SCREEN_H
#define IDLE_SCREEN_H

#include "lvgl.h"

/*
 * Màn screensaver (LEVEL_NULL): nền tối + đồng hồ.
 * TODO(milestone sau): nguồn giờ thật — Settings → Set time hoặc SNTP.
 */
lv_obj_t *idle_screen_create(void);

/* Cập nhật đồng hồ trên screensaver (API dành cho nguồn giờ tương lai). */
void idle_screen_set_time(uint32_t hours, uint32_t minutes);

#endif /* IDLE_SCREEN_H */
