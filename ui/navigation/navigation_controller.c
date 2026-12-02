#include "navigation_controller.h"

#include "encoder_driver.h"
#include "esp_log.h"

typedef enum {
    NAV_BAR,
    NAV_HOME_POPUP,
    NAV_HOME_FOCUS_POPUP,
} nav_scope_t;

typedef struct {
    const char *name;
    nav_scope_t scope;
    nav_scope_t destination;
    lv_obj_t *object;
} nav_item_t;

/* Within a scope, table order is rotary order. The first item receives focus
 * on entry. A destination equal to the current scope keeps focus in place. */
static nav_item_t items[] = {
    {"btn_home",            NAV_BAR,                    NAV_HOME_POPUP,                         NULL},
    {"btn_stats",           NAV_BAR,                    NAV_BAR,                                NULL},
    {"btn_settings",        NAV_BAR,                    NAV_BAR,                                NULL},
    {"btn_focus",           NAV_HOME_POPUP,             NAV_HOME_FOCUS_POPUP,                   NULL},
    {"btn_break",           NAV_HOME_POPUP,             NAV_HOME_POPUP,                         NULL},
    {"btn_streak",          NAV_HOME_POPUP,             NAV_HOME_POPUP,                         NULL},
    {"btn_exit",            NAV_HOME_POPUP,             NAV_BAR,                                NULL},
    {"btn_focus_play",      NAV_HOME_FOCUS_POPUP,       NAV_HOME_FOCUS_POPUP,                   NULL},
    {"btn_focus_pause",     NAV_HOME_FOCUS_POPUP,       NAV_HOME_FOCUS_POPUP,                   NULL},
    {"btn_focus_reset",     NAV_HOME_FOCUS_POPUP,       NAV_HOME_FOCUS_POPUP,                   NULL},
    {"btn_focus_exit",      NAV_HOME_FOCUS_POPUP,       NAV_HOME_POPUP,                         NULL},
};

static lv_obj_t *owner_screen;
static lv_obj_t *panel_home;
static lv_obj_t *panel_focus;
static lv_obj_t *focus_play;
static lv_obj_t *focus_pause;
static lv_group_t *group; 
static lv_indev_t *encoder;
static nav_scope_t active_scope;

static void read_encoder(lv_indev_t *indev, lv_indev_data_t *data)
{
    (void)indev;
    data->enc_diff = encoder_driver_get_diff();
    data->key = LV_KEY_ENTER;
    data->state = encoder_driver_is_pressed() ? LV_INDEV_STATE_PRESSED : LV_INDEV_STATE_RELEASED;
}

static void enter_scope(nav_scope_t scope)
{
    lv_group_remove_all_objs(group);
    active_scope = scope;
    lv_group_set_editing(group, false);
    for (size_t i = 0; i < LV_ARRAYLEN(items); i++) {
        if (items[i].scope == scope && !lv_obj_is_hidden(items[i].object)) {
            lv_group_add_obj(group, items[i].object);
        }
    }
}

static void select_tab(lv_obj_t *selected)
{
    for (size_t i = 0; i < LV_ARRAYLEN(items); i++) {
        if (items[i].scope == NAV_BAR) {
            lv_obj_set_checked(items[i].object, items[i].object == selected);
        }
    }
}

static void on_short_click(lv_event_t *event)
{
    const nav_item_t *item = lv_event_get_user_data(event);
    if (item->scope != active_scope) return;
    if (item->object == focus_play || item->object == focus_pause) {
        bool show_pause = item->object == focus_play;
        lv_obj_set_hidden(focus_play, show_pause);
        lv_obj_set_hidden(focus_pause, !show_pause);
        enter_scope(active_scope);
        return;
    }
    if (active_scope == NAV_BAR) select_tab(item->object);
    if (item->destination != active_scope) {
        bool show_focus_panel = item->destination == NAV_HOME_FOCUS_POPUP;
        lv_obj_set_hidden(panel_home, show_focus_panel);
        lv_obj_set_hidden(panel_focus, !show_focus_panel);
        enter_scope(item->destination);
    }
}

static void on_screen_delete(lv_event_t *event)
{
    if (lv_event_get_target_obj(event) != owner_screen) return;
    lv_indev_delete(encoder);
    lv_group_delete(group);
    encoder = NULL;
    group = NULL;
    owner_screen = NULL;
    panel_home = NULL;
    panel_focus = NULL;
    focus_play = NULL;
    focus_pause = NULL;
    for (size_t i = 0; i < LV_ARRAYLEN(items); i++) {
        items[i].object = NULL;
    }
}

esp_err_t navigation_controller_init(lv_obj_t *screen)
{
    if (!screen) return ESP_ERR_INVALID_ARG;
    if (screen == owner_screen) return ESP_OK;
    if (owner_screen) return ESP_ERR_INVALID_STATE;

    panel_home = lv_obj_find_by_name(screen, "panel_home");
    panel_focus = lv_obj_find_by_name(screen, "panel_focus");
    if (!panel_home || !panel_focus) {
        ESP_LOGE("NAV", "Missing navigation panel: %s", !panel_home ? "panel_home" : "panel_focus");
        return ESP_ERR_NOT_FOUND;
    }

    for (size_t i = 0; i < LV_ARRAYLEN(items); i++) {
        items[i].object = lv_obj_find_by_name(screen, items[i].name);
        if (!items[i].object) {
            ESP_LOGE("NAV", "Missing navigation button: %s", items[i].name);
            return ESP_ERR_NOT_FOUND;
        }
    }

    group = lv_group_create();
    if (!group) return ESP_ERR_NO_MEM;
    encoder = lv_indev_create();
    if (!encoder) {
        lv_group_delete(group);
        group = NULL;
        return ESP_ERR_NO_MEM;
    }

    lv_indev_set_type(encoder, LV_INDEV_TYPE_ENCODER);
    lv_indev_set_group(encoder, group);
    lv_indev_set_read_cb(encoder, read_encoder);
    lv_timer_set_period(lv_indev_get_read_timer(encoder), 30);

    owner_screen = screen;
    focus_play = lv_obj_find_by_name(screen, "btn_focus_play");
    focus_pause = lv_obj_find_by_name(screen, "btn_focus_pause");
    lv_obj_set_hidden(focus_play, false);
    lv_obj_set_hidden(focus_pause, true);
    lv_obj_add_event_cb(screen, on_screen_delete, LV_EVENT_DELETE, NULL);
    for (size_t i = 0; i < LV_ARRAYLEN(items); i++) {
        lv_obj_add_event_cb(items[i].object, on_short_click, LV_EVENT_SHORT_CLICKED, &items[i]);
    }
    enter_scope(NAV_BAR);
    select_tab(lv_group_get_focused(group));
    return ESP_OK;
}
