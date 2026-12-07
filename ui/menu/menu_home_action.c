/*
 * HOME branch action — HOME popup + phiên focus (POMODORO).
 *
 * Toàn bộ widget/state của nhánh HOME của menutree gom về đây. Core
 * (menu_action.c) chỉ biết module này qua home_action_init/deinit và
 * các view đăng ký bằng menu_register_view().
 */

#include "menu_internal.h"

#include "esp_err.h"
#include "esp_log.h"
#include "lvgl.h"
#include <stdint.h>

static const char *TAG = "HOME_ACT";

enum 
{
    SESSION_MS = 1 * 5 * 1000
};

typedef struct {
    lv_timer_t *timer;
    lv_obj_t *play;
    lv_obj_t *pause;
    lv_obj_t *reset;
    lv_obj_t *labels[3];
    uint32_t remaining_ms;
    uint32_t started_at;
    uint32_t displayed_seconds;
} focus_session_t;

static focus_session_t session;

/* ── prototypes cho bảng item ── */
static void action_play(void);
static void action_pause(void);
static void action_reset(void);

extern lv_subject_t *subject_focus_complete;
static lv_timer_t *completion_timer;

/* ═══════════════════════════════════════════════════════════════════
 *  TRANSITION / VIEW of HOME branch
 * ═══════════════════════════════════════════════════════════════════ */
static void hide_completion(void)
{
    if (completion_timer != NULL) {
        lv_timer_delete(completion_timer);
        completion_timer = NULL;
    }

    lv_subject_set_int(subject_focus_complete, 0);
}

static void completion_timeout(lv_timer_t *timer)
{
    (void)timer;
    hide_completion();
}

static void show_completion(void)
{
    if (completion_timer != NULL) return;

    completion_timer = lv_timer_create(completion_timeout, 7000, NULL);
    if (completion_timer == NULL) return;

    lv_subject_set_int(subject_focus_complete, 1);
}
/* ═══════════════════════════════════════════════════════════════════
 *  ITEM TABLES + VIEW của nhánh HOME
 * ═══════════════════════════════════════════════════════════════════ */

/* LEVEL_SUB / MENU_CTX_HOME: popup menu trên màn home */
static const menu_item_t sub_home_items[] = {
    { "btn_focus",  LEVEL_SUBINSUB,    MENU_CTX_FOCUS, NULL },
    { "btn_break",  MENU_LEVEL_NONE,   MENU_CTX_NONE,  NULL },  /* TODO menutree: BREAK là con của FOCUS */
    { "btn_streak", MENU_LEVEL_NONE,   MENU_CTX_NONE,  NULL },  /* TODO menutree: màn STREAK */
};

/* LEVEL_SUBINSUB / MENU_CTX_FOCUS: màn phiên focus (picker + PLAY/PAUSE/RESET) */
static const menu_item_t subinsub_focus_items[] = {
    { "btn_focus_play",  MENU_LEVEL_NONE, MENU_CTX_NONE, action_play },
    { "btn_focus_pause", MENU_LEVEL_NONE, MENU_CTX_NONE, action_pause },
    { "btn_focus_reset", MENU_LEVEL_NONE, MENU_CTX_NONE, action_reset },
};

static const char *const w_panel_home[]  = { "panel_home" };
static const char *const w_panel_focus[] = { "panel_focus" };

static const level_view_t view_home_popup = {
    .screen = MENU_SCREEN_HOME,
    .items = sub_home_items, .item_count = MENU_ARRAYLEN(sub_home_items),
    .show = w_panel_home, .show_count = MENU_ARRAYLEN(w_panel_home),
    .hide = w_panel_focus, .hide_count = MENU_ARRAYLEN(w_panel_focus),
};
static const level_view_t view_focus = {
    .screen = MENU_SCREEN_HOME,
    .items = subinsub_focus_items, .item_count = MENU_ARRAYLEN(subinsub_focus_items),
    .show = w_panel_focus, .show_count = MENU_ARRAYLEN(w_panel_focus),
    .hide = w_panel_home, .hide_count = MENU_ARRAYLEN(w_panel_home),
};

/* ═══════════════════════════════════════════════════════════════════
 *  SESSION POMODORO (state + widget gom về một struct)
 * ═══════════════════════════════════════════════════════════════════ */
static uint32_t time_left(void)
{
    if (lv_timer_get_paused(session.timer)) return session.remaining_ms;

    uint32_t elapsed = lv_tick_elaps(session.started_at);
    return elapsed < session.remaining_ms ? session.remaining_ms - elapsed : 0;
}

static void display_time(uint32_t ms)
{
    uint32_t seconds = (ms + 999) / 1000;
    if (seconds == session.displayed_seconds) return;

    session.displayed_seconds = seconds;
    char text[6];
    lv_snprintf(text, sizeof(text), "%02u:%02u",
                (unsigned)(seconds / 60), (unsigned)(seconds % 60));
    for (size_t i = 0; i < MENU_ARRAYLEN(session.labels); i++) {
        lv_label_set_text(session.labels[i], text);
    }
}

static void set_running(bool running)
{
    lv_obj_t *focused = menu_get_focused();

    if (running) {
        session.started_at = lv_tick_get();
        lv_timer_resume(session.timer);
    } else {
        lv_timer_pause(session.timer);
    }

    lv_obj_set_hidden(session.play, running);
    lv_obj_set_hidden(session.pause, !running);

    /* play/pause đổi ẩn/hiện — nạp lại group nếu đang ở màn focus. */
    if (menu_current_level() == LEVEL_SUBINSUB && menu_current_ctx() == MENU_CTX_FOCUS) {
        menu_enter_level(LEVEL_SUBINSUB, MENU_CTX_FOCUS);
        if (focused != NULL && focused != session.play && focused != session.pause) {
            lv_group_focus_obj(focused);
        }
    }
}

static void countdown_tick(lv_timer_t *timer)
{
    (void)timer;
    uint32_t ms = time_left();
    if (ms == 0) {
        session.remaining_ms = 0;
        set_running(false);

        if (menu_current_level() == LEVEL_SUBINSUB && menu_current_ctx() == MENU_CTX_FOCUS) 
        {
            show_completion();
        }
    }
    display_time(ms);
}

static void action_play(void)
{
    if (session.remaining_ms == 0) session.remaining_ms = SESSION_MS;
    set_running(true);
    display_time(session.remaining_ms);
}

static void action_pause(void)
{
    session.remaining_ms = time_left();
    set_running(false);
    display_time(session.remaining_ms);
}

static void action_reset(void)
{
    if (!lv_timer_get_paused(session.timer) && time_left() == 0) {
        set_running(false);
    }
    session.remaining_ms = SESSION_MS;
    session.started_at = lv_tick_get();
    display_time(session.remaining_ms);
}

/* ═══════════════════════════════════════════════════════════════════
 *  REGISTRATION
 * ═══════════════════════════════════════════════════════════════════ */
esp_err_t home_action_init(void)
{
    menu_register_view(LEVEL_SUB,      MENU_CTX_HOME,  &view_home_popup);
    menu_register_view(LEVEL_SUBINSUB, MENU_CTX_FOCUS, &view_focus);

    /* Widget của session: resolve một lần vào struct. */
    session.play = menu_widget("btn_focus_play");
    session.pause = menu_widget("btn_focus_pause");
    session.reset = menu_widget("btn_focus_reset");
    if (session.play == NULL || session.pause == NULL || session.reset == NULL) 
    {
        ESP_LOGE(TAG, "Missing focus control button");
        return ESP_ERR_NOT_FOUND;
    }

    static const char *const label_names[] = { "focus_value", "focus_time", "focus_time_shadow" };
    for (size_t i = 0; i < MENU_ARRAYLEN(label_names); i++) 
    {
        session.labels[i] = menu_widget(label_names[i]);
        if (session.labels[i] == NULL) {
            ESP_LOGE(TAG, "Missing countdown label: %s", label_names[i]);
            return ESP_ERR_NOT_FOUND;
        }
    }

    session.timer = lv_timer_create(countdown_tick, 200, NULL);
    if (session.timer == NULL) return ESP_ERR_NO_MEM;
    lv_timer_pause(session.timer);
    session.remaining_ms = SESSION_MS;
    session.displayed_seconds = UINT32_MAX;
    display_time(session.remaining_ms);
    lv_obj_set_hidden(session.play, false);
    lv_obj_set_hidden(session.pause, true);

    return ESP_OK;
}

void home_action_deinit(void)
{
    if (session.timer != NULL) {
        lv_timer_delete(session.timer);
        session.timer = NULL;
    }
    session.play = NULL;
    session.pause = NULL;
    session.reset = NULL;
}
