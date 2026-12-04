/*
 * Menu CORE — dispatcher + stack điều hướng + registry view.
 *
 * Kiến trúc OSD kiểu LCDM (Sec_App_Osd_Common_Action.c): mọi key event
 * đi qua MỘT dispatcher duy nhất, tra theo [level][event]. Khác LCDM ở
 * chỗ xoay encoder do LVGL lv_group xử lý nên bảng chỉ còn 2 cột
 * (ENTER/BACK), còn "mục nào → đi đâu" nằm trong bảng item của view.
 *
 * File này KHÔNG chứa logic của màn hình cụ thể. Mỗi nhánh menutree có
 * một file action riêng (home_action.c, stats_action.c, settings_action.c)
 * tự đăng ký view qua menu_register_view() — thêm màn mới không sửa core.
 */

#include "menu_frame.h"
#include "menu_internal.h"
#include "idle_screen.h"

#include "encoder_driver.h"
#include "esp_err.h"
#include "esp_log.h"
#include "lvgl.h"
#include <stdint.h>

static const char *TAG = "MENU";

#define MENU_STACK_DEPTH        8
#define MENU_LONG_PRESS_MS      800

/* Tài nguyên toàn cục của core */
static lv_obj_t *screens[MENU_SCREEN_NUM];
static lv_group_t *group;
static lv_indev_t *encoder;

/* Stack điều hướng: đỉnh = level hiện tại. BACK = pop. */
typedef struct {
    menu_level_t level;
    menu_ctx_t ctx;
} level_entry_t;

static level_entry_t level_stack[MENU_STACK_DEPTH];
static size_t level_depth;
static bool wake_click_pending;   /* nuốt input đầu tiên sau khi thức từ LEVEL_NULL */

/* Registry view: các module action đăng ký theo (level, ctx). */
static const level_view_t *views[LEVEL_STATE_NUM][MENU_CTX_NUM];

void menu_register_view(menu_level_t level, menu_ctx_t ctx, const level_view_t *view)
{
    if (level < LEVEL_STATE_NUM && ctx < MENU_CTX_NUM) {
        views[level][ctx] = view;
    }
}

menu_level_t menu_current_level(void)
{
    return level_depth ? level_stack[level_depth - 1].level : LEVEL_NULL;
}

menu_ctx_t menu_current_ctx(void)
{
    return level_depth ? level_stack[level_depth - 1].ctx : MENU_CTX_NONE;
}

lv_obj_t *menu_widget(const char *name)
{
    if (screens[MENU_SCREEN_HOME] == NULL) return NULL;
    return lv_obj_find_by_name(screens[MENU_SCREEN_HOME], name);
}

lv_obj_t *menu_get_focused(void)
{
    return group != NULL ? lv_group_get_focused(group) : NULL;
}

/* ═══════════════════════════════════════════════════════════════════
 *  LEVEL ENGINE
 * ═══════════════════════════════════════════════════════════════════ */
static void load_items_into_group(const level_view_t *view)
{
    lv_group_remove_all_objs(group);
    lv_group_set_editing(group, false);
    if (view->items == NULL) return;

    for (size_t i = 0; i < view->item_count; i++) {
        lv_obj_t *obj = lv_obj_find_by_name(screens[view->screen], view->items[i].name);
        if (obj == NULL) {
            ESP_LOGE(TAG, "Missing menu widget: %s", view->items[i].name);
            continue;
        }
        if (lv_obj_is_hidden(obj)) continue;
        lv_group_add_obj(group, obj);
    }
}

void menu_enter_level(menu_level_t level, menu_ctx_t ctx)
{
    const level_view_t *view = (level < LEVEL_STATE_NUM && ctx < MENU_CTX_NUM) ? views[level][ctx] : NULL;
    if (view == NULL) 
    {
        ESP_LOGE(TAG, "No view for level=%d ctx=%d", (int)level, (int)ctx);
        return;
    }
    ESP_LOGD(TAG, "enter level=%d ctx=%d", (int)level, (int)ctx);

    if (view->screen < MENU_SCREEN_NUM) 
    {
        lv_obj_t *scr = screens[view->screen];
        if (scr != NULL && scr != lv_screen_active()) lv_screen_load(scr);
    }

    /* Hiện/ẩn panel theo khai báo của view. */
    for (size_t i = 0; i < view->hide_count; i++) 
    {
        lv_obj_t *obj = lv_obj_find_by_name(screens[view->screen], view->hide[i]);
        if (obj != NULL) lv_obj_set_hidden(obj, true);
    }
    for (size_t i = 0; i < view->show_count; i++) 
    {
        lv_obj_t *obj = lv_obj_find_by_name(screens[view->screen], view->show[i]);
        if (obj != NULL) lv_obj_set_hidden(obj, false);
    }

    load_items_into_group(view);

    if (view->on_enter != NULL) view->on_enter();
}

static void push_level(menu_level_t level, menu_ctx_t ctx)
{
    if (level_depth >= MENU_STACK_DEPTH) return;
    level_stack[level_depth].level = level;
    level_stack[level_depth].ctx = ctx;
    level_depth++;
    menu_enter_level(level, ctx);
}

static void back_one_level(void)
{
    if (level_depth <= 1) return;   /* LEVEL_NULL là đáy stack */
    level_depth--;
    menu_enter_level(level_stack[level_depth - 1].level, level_stack[level_depth - 1].ctx);
}

/* ═══════════════════════════════════════════════════════════════════
 *  DISPATCHER — dùng chung mọi level, kiểu SecAppOsd_MenuHandler
 * ═══════════════════════════════════════════════════════════════════ */
void menu_key_event(menu_event_t event)
{
    if (wake_click_pending) {
        wake_click_pending = false;   /* input dùng để thức dậy, không phải chọn */
        return;
    }

    switch (event) 
    {
        case KEYEVENT_ENTER: 
        {
            lv_obj_t *focused = menu_get_focused();
            if (focused == NULL) return;

            menu_level_t level = menu_current_level();
            menu_ctx_t ctx = menu_current_ctx();
            const level_view_t *view = (level < LEVEL_STATE_NUM && ctx < MENU_CTX_NUM) ? views[level][ctx] : NULL;
            if (view == NULL || view->items == NULL) return;

            const menu_item_t *hit = NULL;
            for (size_t i = 0; i < view->item_count; i++) 
            {
                if (lv_obj_find_by_name(screens[view->screen], view->items[i].name) == focused) 
                {
                    hit = &view->items[i];
                    break;
                }
            }
            if (hit == NULL) return;

            if (hit->action != NULL) hit->action();
            if (hit->child != MENU_LEVEL_NONE) push_level(hit->child, hit->ctx);
            break;
        }

        case KEYEVENT_BACK:
            back_one_level();
            break;

        default:
            break;
    }
}

/* ═══════════════════════════════════════════════════════════════════
 *  ENCODER INPUT
 * ═══════════════════════════════════════════════════════════════════ */
static void read_encoder(lv_indev_t *indev, lv_indev_data_t *data)
{
    (void)indev;
    int16_t diff = encoder_driver_get_diff();
    bool pressed = encoder_driver_is_pressed();

    /* LEVEL_NULL: mọi input đều thức dậy lên nav bar, input đầu bị nuốt. */
    if (menu_current_level() == LEVEL_NULL && (diff != 0 || pressed)) {
        push_level(LEVEL_MAIN, MENU_CTX_NONE);
        wake_click_pending = pressed;
        diff = 0;
        pressed = false;
    }

    data->enc_diff = diff;
    data->key = LV_KEY_ENTER;
    data->state = pressed ? LV_INDEV_STATE_PRESSED : LV_INDEV_STATE_RELEASED;
}

static void on_enter_click(lv_event_t *event)
{
    (void)event;
    menu_key_event(KEYEVENT_ENTER);
}

static void on_back_long_press(lv_event_t *event)
{
    (void)event;
    menu_key_event(KEYEVENT_BACK);
}

/* Gắn event cho mọi widget của mọi view đã đăng ký. */
static esp_err_t attach_registered_views(void)
{
    for (int level = 0; level < LEVEL_STATE_NUM; level++) {
        for (int ctx = 0; ctx < MENU_CTX_NUM; ctx++) {
            const level_view_t *view = views[level][ctx];
            if (view == NULL || view->items == NULL) continue;

            for (size_t i = 0; i < view->item_count; i++) {
                lv_obj_t *obj = lv_obj_find_by_name(screens[view->screen], view->items[i].name);
                if (obj == NULL) {
                    ESP_LOGE(TAG, "Missing menu widget: %s", view->items[i].name);
                    return ESP_ERR_NOT_FOUND;
                }
                lv_obj_add_event_cb(obj, on_enter_click, LV_EVENT_SHORT_CLICKED, NULL);
                lv_obj_add_event_cb(obj, on_back_long_press, LV_EVENT_LONG_PRESSED, NULL);
            }
        }
    }
    return ESP_OK;
}

/* ═══════════════════════════════════════════════════════════════════
 *  PUBLIC INIT
 * ═══════════════════════════════════════════════════════════════════ */
static void on_home_delete(lv_event_t *event)
{
    if (lv_event_get_target_obj(event) != screens[MENU_SCREEN_HOME]) return;

    home_action_deinit();   /* module action tự dọn state của mình */

    if (encoder != NULL) {
        lv_indev_delete(encoder);
        encoder = NULL;
    }
    if (group != NULL) {
        lv_group_delete(group);
        group = NULL;
    }
    screens[MENU_SCREEN_HOME] = NULL;
    screens[MENU_SCREEN_IDLE] = NULL;
    level_depth = 0;
}

esp_err_t menu_nav_start(lv_obj_t *home)
{
    if (home == NULL) return ESP_ERR_INVALID_ARG;
    if (screens[MENU_SCREEN_HOME] != NULL) return ESP_ERR_INVALID_STATE;

    screens[MENU_SCREEN_HOME] = home;

    screens[MENU_SCREEN_IDLE] = idle_screen_create();
    if (screens[MENU_SCREEN_IDLE] == NULL) return ESP_ERR_NO_MEM;
    static const level_view_t idle_view = { .screen = MENU_SCREEN_IDLE };
    menu_register_view(LEVEL_NULL, MENU_CTX_NONE, &idle_view);

    /* Các tầng/nhánh menutree tự đăng ký view.
     * TODO menutree: bật 2 dòng dưới khi screen_home XML có panel_stats /
     * panel_settings tương ứng — trước đó nhấn btn_stats/btn_settings
     * chỉ highlight tab. */
    esp_err_t err = navbar_action_init();
    if (err != ESP_OK) return err;
    err = home_action_init();
    if (err != ESP_OK) return err;
    /* err = stats_action_init();    if (err != ESP_OK) return err; */
    /* err = settings_action_init(); if (err != ESP_OK) return err; */

    err = attach_registered_views();
    if (err != ESP_OK) return err;

    group = lv_group_create();
    if (group == NULL) return ESP_ERR_NO_MEM;
    encoder = lv_indev_create();
    if (encoder == NULL) 
    {
        lv_group_delete(group);
        group = NULL;
        return ESP_ERR_NO_MEM;
    }

    lv_indev_set_type(encoder, LV_INDEV_TYPE_ENCODER);
    lv_indev_set_group(encoder, group);
    lv_indev_set_read_cb(encoder, read_encoder);
    lv_indev_set_long_press_time(encoder, MENU_LONG_PRESS_MS);
    lv_timer_set_period(lv_indev_get_read_timer(encoder), 30);

    lv_obj_add_event_cb(home, on_home_delete, LV_EVENT_DELETE, NULL);

    /* Khởi động ở screensaver (LEVEL_NULL): nhấn/xoay mới hiện nav bar. */
    push_level(LEVEL_NULL, MENU_CTX_NONE);
    return ESP_OK;
}
