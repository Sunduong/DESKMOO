/*
 * NAV BAR action — LEVEL_MAIN: thanh điều hướng chung của cả app
 * (btn_home / btn_stats / btn_settings).
 *
 * Nav bar KHÔNG thuộc nhánh HOME/STATS/SETTINGS — nó là điểm vào chung
 * cho cả 3 nhánh nên tách riêng, không nằm trong home_action.c.
 * Tab highlight (select_tab) cũng là hành vi của nav bar, nằm ở đây.
 */

#include "menu_internal.h"

#include "esp_err.h"

/* ── prototypes cho bảng item ── */
static void action_tab_home(void);
static void action_tab_stats(void);
static void action_tab_settings(void);
static void select_tab(lv_obj_t *selected);
static void view_main_on_enter(void);

/* LEVEL_MAIN: thanh điều hướng — điểm vào chung của cả 3 nhánh */
static const menu_item_t main_items[] = {
    { "btn_home",     LEVEL_SUB,       MENU_CTX_HOME,     action_tab_home },
    { "btn_stats",    MENU_LEVEL_NONE, MENU_CTX_NONE,     action_tab_stats },    /* TODO menutree: màn STATS */
    { "btn_settings", MENU_LEVEL_NONE, MENU_CTX_NONE,     action_tab_settings }, /* TODO menutree: màn SETTINGS */
};

static const char *const w_panel_home[] = { "panel_home" };

static const level_view_t view_main = {
    .screen = MENU_SCREEN_HOME,
    .items = main_items, .item_count = MENU_ARRAYLEN(main_items),
    .hide = w_panel_home, .hide_count = MENU_ARRAYLEN(w_panel_home),
    .on_enter = view_main_on_enter,
};

/* Highlight tab theo widget đang focus */
static void select_tab(lv_obj_t *selected)
{
    for (size_t i = 0; i < MENU_ARRAYLEN(main_items); i++) {
        lv_obj_t *obj = menu_widget(main_items[i].name);
        if (obj != NULL) lv_obj_set_checked(obj, obj == selected);
    }
}

static void view_main_on_enter(void)
{
    select_tab(menu_get_focused());
}

static void action_tab_home(void)     { select_tab(menu_widget("btn_home")); }
static void action_tab_stats(void)    { select_tab(menu_widget("btn_stats")); }
static void action_tab_settings(void) { select_tab(menu_widget("btn_settings")); }

esp_err_t navbar_action_init(void)
{
    menu_register_view(LEVEL_MAIN, MENU_CTX_NONE, &view_main);
    return ESP_OK;
}
