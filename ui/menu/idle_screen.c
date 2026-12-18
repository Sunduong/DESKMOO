#include "idle_screen.h"

static lv_obj_t *clock_label;

lv_obj_t *idle_screen_create(void)
{
    lv_obj_t *scr = lv_obj_create(NULL);
    if (scr == NULL) return NULL;

    lv_obj_set_style_bg_color(scr, lv_color_hex(0x000000), 0);
    lv_obj_set_style_bg_opa(scr, LV_OPA_COVER, 0);

    /* Đặt giờ tạm: nguồn giờ thật sẽ nạp qua idle_screen_set_time(). */
    clock_label = lv_label_create(scr);
    if (clock_label == NULL) {
        lv_obj_delete(scr);
        return NULL;
    }
    lv_obj_null_on_delete(&clock_label);
    lv_label_set_text(clock_label, "00:00");
    lv_obj_center(clock_label); 

    return scr;
}

void idle_screen_set_time(uint32_t hours, uint32_t minutes)
{
    if (clock_label == NULL) return;

    char text[6];
    lv_snprintf(text, sizeof(text), "%02u:%02u", (unsigned)hours, (unsigned)minutes);
    lv_label_set_text(clock_label, text);
}
