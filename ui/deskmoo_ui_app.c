#include "deskmoo_ui_app.h"

#include "DESKMOO_UI.h"
#include "navigation_controller.h"
#include "scene/scene_animation.h"

esp_err_t deskmoo_ui_start(void)
{
    DESKMOO_UI_init("");
    lv_obj_t *home = screen_home_create();
    if (home == NULL) return ESP_FAIL;

    scene_animation_play_home(home);
    lv_screen_load(home);
    return navigation_controller_init(home);
}
