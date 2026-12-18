#include "deskmoo_ui_app.h"

#include "DESKMOO_UI.h"
#include "menu_frame.h"
#include "scene/scene_animation.h"

esp_err_t deskmoo_ui_start(void)
{
    DESKMOO_UI_init("");
    lv_obj_t *home = screen_home_create();
    if (home == NULL) return ESP_FAIL;

    esp_err_t err = menu_nav_start(home);
    if (err != ESP_OK) {
        lv_obj_delete(home);
        return err;
    }

    scene_animation_play_home(home);
    return ESP_OK;
}
