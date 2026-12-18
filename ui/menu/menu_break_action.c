/*
 * HOME > FOCUS > chọn giờ nghỉ. XML chạy hiệu ứng vào khi subject bật.
 * Một timer LVGL điều phối các bước tiếp theo và chỉ chạy khi overlay mở.
 */
#include "menu_internal.h"

#include "DESKMOO_UI.h"
#include "esp_log.h"

static const char *TAG = "BREAK";

enum {
    BANNER_HOLD_MS = 2000,
    BANNER_EXIT_MS = 260,
    CHOICE_ENTER_MS = 320,
    CHOICE_STAGGER_MS = 40,
    CHOICE_WAIT_MS = 10000,
    CHOICE_RISE_PX = 100,
    CHOICE_FRAME_MS = 100,
};

/* LVGL Pro gán các con trỏ ảnh khi DESKMOO_UI_init() chạy. */
static const void **const stretch_frames[] = {
    &stretch_box_animation1, &stretch_box_animation2, &stretch_box_animation3,
    &stretch_box_animation4, &stretch_box_animation5, &stretch_box_animation6,
    &stretch_box_animation7, &stretch_box_animation8, &stretch_box_animation9,
    &stretch_box_animation10, &stretch_box_animation11,
};

static const void **const relax_frames[] = {
    &relax_box_animation1, &relax_box_animation2, &relax_box_animation3,
    &relax_box_animation4, &relax_box_animation5, &relax_box_animation6,
    &relax_box_animation7, &relax_box_animation8, &relax_box_animation9,
    &relax_box_animation10, &relax_box_animation11,
};

enum { CHOICE_FRAME_COUNT = MENU_ARRAYLEN(stretch_frames) };
_Static_assert(MENU_ARRAYLEN(relax_frames) == CHOICE_FRAME_COUNT, "Break animations must have equal frame counts");

typedef enum {
    BREAK_CLOSED,
    BREAK_BANNER,
    BREAK_BANNER_EXIT,
    BREAK_CHOICES_ENTER,
    BREAK_WAITING,
} break_phase_t;


/* 
widgets.overlay
│
├── widgets.banner
│   ├── widgets.left
│   ├── widgets.right
│   ├── widgets.icon
│   ├── widgets.focus
│   ├── widgets.title
│   └── widgets.session
│
└── widgets.choices
    ├── widgets.stretch
    ├── widgets.relax
    └── widgets.countdown 
*/
static struct {
    lv_obj_t *overlay;
    lv_obj_t *banner;
    lv_obj_t *left;
    lv_obj_t *right;
    lv_obj_t *icon;
    lv_obj_t *focus;
    lv_obj_t *title;
    lv_obj_t *session;
    lv_obj_t *choices;
    lv_obj_t *stretch;
    lv_obj_t *relax;
    lv_obj_t *countdown;
    lv_anim_timeline_t *entrance;
    int32_t left_exit_x;
    int32_t right_exit_x;
} widgets;

static struct {
    lv_timer_t *timer;
    break_phase_t phase;
    uint32_t phase_started;
} flow;

/* ── Chỉ phát ảnh nền của nút đang được encoder focus ── */
static void show_choice_frame(void *obj, int32_t index)
{
    lv_obj_t *button = obj;
    const void **const *frames = button == widgets.stretch ? stretch_frames : relax_frames;
    /* LVGL phát cả giá trị cuối vòng. Hiển thị ngay frame đầu ở mốc này. */
    const void *src = *frames[index % CHOICE_FRAME_COUNT];
    if (lv_obj_get_style_bg_image_src(button, LV_PART_MAIN) != src) {
        lv_obj_set_style_bg_image_src(button, src, LV_PART_MAIN);
    }
}

static void start_choice_animation(lv_obj_t *button)
{
    if (lv_anim_get(button, show_choice_frame)) return;

    lv_anim_t anim;
    lv_anim_init(&anim);
    lv_anim_set_var(&anim, button);
    lv_anim_set_exec_cb(&anim, show_choice_frame);
    lv_anim_set_values(&anim, 0, CHOICE_FRAME_COUNT);
    lv_anim_set_duration(&anim, CHOICE_FRAME_COUNT * CHOICE_FRAME_MS);
    lv_anim_set_repeat_count(&anim, LV_ANIM_REPEAT_INFINITE);
    lv_anim_start(&anim);
}

static void stop_choice_animation(lv_obj_t *button)
{
    if (!lv_anim_delete(button, show_choice_frame)) return;

    const void *src = button == widgets.stretch ? stretch_box_transition : relax_box_transition;
    lv_obj_set_style_bg_image_src(button, src, LV_PART_MAIN);
}

static void on_choice_focus_changed(lv_event_t *event)
{
    lv_obj_t *button = lv_event_get_current_target_obj(event);
    if (lv_event_get_code(event) == LV_EVENT_DEFOCUSED) {
        stop_choice_animation(button);
    } else if (flow.phase == BREAK_WAITING) {
        start_choice_animation(button);
    }
}

/* ── Lựa chọn và điều hướng ── */
static void close_overlay(void)
{
    lv_timer_pause(flow.timer);
    flow.phase = BREAK_CLOSED;
    stop_choice_animation(widgets.stretch);
    stop_choice_animation(widgets.relax);
    lv_subject_set_int(subject_focus_complete, 0);
}

static void select_break(lv_obj_t *choice)
{
    if (flow.phase != BREAK_WAITING) return;

    /* Encoder có thể được xử lý trước timer ở đúng thời điểm hết hạn. */
    if (lv_tick_elaps(flow.phase_started) >= CHOICE_WAIT_MS) choice = widgets.relax;
    close_overlay();
    menu_pop_level();
    /* Giữ giao ước LV_EVENT_READY của overlay: param là nút đã chọn. */
    lv_obj_send_event(widgets.overlay, LV_EVENT_READY, choice);
}

static void select_stretch(void) { select_break(widgets.stretch); }
static void select_relax(void) { select_break(widgets.relax); }

static const menu_item_t break_items[] = {
    { "btn_transition_stretch", MENU_LEVEL_NONE, MENU_CTX_NONE, select_stretch },
    { "btn_transition_relax",   MENU_LEVEL_NONE, MENU_CTX_NONE, select_relax },
};

static const level_view_t view_break = {
    .screen = MENU_SCREEN_HOME,
    .items = break_items,
    .item_count = MENU_ARRAYLEN(break_items),
    .on_back = select_relax,
};

/* ── Hiệu ứng và đếm ngược ── */
static void begin_phase(break_phase_t phase, uint32_t period)
{
    flow.phase = phase;
    flow.phase_started = lv_tick_get();
    lv_timer_set_period(flow.timer, period);
    lv_timer_reset(flow.timer);
}

static void animate_banner_exit(int32_t elapsed)
{
    /* Trượt về vị trí ban đầu của XML, tăng tốc theo bình phương thời gian. */
    const int32_t duration_sq = BANNER_EXIT_MS * BANNER_EXIT_MS;
    const int32_t elapsed_sq = elapsed * elapsed;
    lv_obj_set_style_translate_x(widgets.left, widgets.left_exit_x * elapsed_sq / duration_sq, 0);
    lv_obj_set_style_translate_x(widgets.right, widgets.right_exit_x * elapsed_sq / duration_sq, 0);
    lv_obj_set_style_opa(widgets.icon, LV_OPA_COVER - LV_OPA_COVER * elapsed / BANNER_EXIT_MS, 0);
}

static void position_choice(lv_obj_t *button, int32_t elapsed)
{
    const int32_t duration = CHOICE_ENTER_MS - CHOICE_STAGGER_MS;
    /* lv_map giới hạn tiến độ về 0 trong khoảng chờ của nút Relax. */
    int32_t opacity = lv_map(elapsed, 0, duration, 0, LV_OPA_COVER);
    int32_t offset = CHOICE_RISE_PX - opacity * CHOICE_RISE_PX / LV_OPA_COVER;
    lv_obj_set_style_translate_y(button, offset, 0);
    lv_obj_set_style_opa(button, opacity, 0);
}

static void update_countdown(uint32_t elapsed)
{
    if (elapsed >= CHOICE_WAIT_MS) {
        select_relax();
        return;
    }
    uint32_t remaining = CHOICE_WAIT_MS - elapsed;
    uint32_t seconds = (remaining + 999) / 1000;
    lv_label_set_text_fmt(widgets.countdown, "Auto-relax in %us", (unsigned)seconds);
    /* Đánh thức đúng lúc đổi số, kể cả khi lần vẽ trước bị trễ. */
    lv_timer_set_period(flow.timer, remaining - (seconds - 1) * 1000);
}

static void break_tick(lv_timer_t *timer)
{
    (void)timer;
    uint32_t elapsed = lv_tick_elaps(flow.phase_started);
    switch (flow.phase) {
        case BREAK_BANNER:
            lv_obj_set_style_text_opa(widgets.focus, LV_OPA_TRANSP, 0);
            lv_obj_set_style_text_opa(widgets.title, LV_OPA_TRANSP, 0);
            lv_obj_set_style_text_opa(widgets.session, LV_OPA_TRANSP, 0);
            begin_phase(BREAK_BANNER_EXIT, LV_DEF_REFR_PERIOD);
            break;

        case BREAK_BANNER_EXIT:
            if (elapsed < BANNER_EXIT_MS) {
                animate_banner_exit(elapsed);
                break;
            }
            lv_obj_set_hidden(widgets.banner, true);
            position_choice(widgets.stretch, 0);
            position_choice(widgets.relax, 0);
            lv_obj_set_hidden(widgets.choices, false);
            begin_phase(BREAK_CHOICES_ENTER, LV_DEF_REFR_PERIOD);
            break;

        case BREAK_CHOICES_ENTER:
            position_choice(widgets.stretch, (int32_t)elapsed);
            position_choice(widgets.relax, (int32_t)elapsed - CHOICE_STAGGER_MS);
            if (elapsed < CHOICE_ENTER_MS) break;

            begin_phase(BREAK_WAITING, 1000);
            update_countdown(0);
            lv_obj_set_hidden(widgets.countdown, false);
            menu_refresh_items();
            break;

        case BREAK_WAITING:
            update_countdown(elapsed);
            break;

        case BREAK_CLOSED:
            break;
    }
}

void break_action_show(void)
{
    if (flow.timer == NULL || flow.phase != BREAK_CLOSED) return;

    lv_obj_set_hidden(widgets.choices, true);
    lv_obj_set_hidden(widgets.countdown, true);
    lv_obj_set_hidden(widgets.banner, false);
    if (!menu_push_level(LEVEL_SUBINSUB1, MENU_CTX_BREAK_SELECTION)) return;

    lv_subject_set_int(subject_focus_complete, 1);
    begin_phase(BREAK_BANNER, lv_anim_timeline_get_playtime(widgets.entrance) + BANNER_HOLD_MS);
    lv_timer_resume(flow.timer);
}

/* ── Liên kết với component transition_overlay của LVGL Pro ── */
esp_err_t break_action_init(void)
{
    widgets.overlay = menu_widget("focus_complete_overlay");
    if (widgets.overlay == NULL) 
    {
        ESP_LOGE(TAG, "Missing focus_complete_overlay");
        return ESP_ERR_NOT_FOUND;
    }

    const struct 
    {
        const char *name;
        lv_obj_t **target;
    } bindings[] = {
        { "completion_content",     &widgets.banner     },
        { "banner_left",            &widgets.left       },
        { "banner_right",           &widgets.right      },
        { "completion_icon",        &widgets.icon       },
        { "focus",                  &widgets.focus      },
        { "complete_title",         &widgets.title      },
        { "session",                &widgets.session    },
        { "selection_content",      &widgets.choices    },
        { "btn_transition_stretch", &widgets.stretch    },
        { "btn_transition_relax",   &widgets.relax      },
        { "label_auto_relax",       &widgets.countdown  },
    };
    for (size_t i = 0; i < MENU_ARRAYLEN(bindings); ++i) 
    {
        *bindings[i].target = lv_obj_find_by_name(widgets.overlay, bindings[i].name);
        if (!*bindings[i].target) 
        {
            ESP_LOGE(TAG, "Missing overlay widget: %s", bindings[i].name);
            return ESP_ERR_NOT_FOUND;
        }
    }

    widgets.entrance = transition_overlay_get_timeline(widgets.overlay, TRANSITION_OVERLAY_TIMELINE_TIMELINE_DIM);
    if (widgets.entrance == NULL) 
    {
        ESP_LOGE(TAG, "Missing timeline_dim");
        return ESP_ERR_NOT_FOUND;
    }
    widgets.left_exit_x = lv_obj_get_style_translate_x(widgets.left, LV_PART_MAIN);
    widgets.right_exit_x = lv_obj_get_style_translate_x(widgets.right, LV_PART_MAIN);

    flow.timer = lv_timer_create(break_tick, LV_DEF_REFR_PERIOD, NULL);
    if (!flow.timer) return ESP_ERR_NO_MEM;
    lv_timer_pause(flow.timer);

    lv_obj_t *buttons[] = { widgets.stretch, widgets.relax };
    for (size_t i = 0; i < MENU_ARRAYLEN(buttons); ++i) {
        lv_obj_t *button = buttons[i];
        lv_obj_set_style_text_color(button, lv_color_hex(0x62ffbd), LV_STATE_FOCUSED);
        if (!lv_obj_add_event_cb(button, on_choice_focus_changed, LV_EVENT_FOCUSED, NULL) ||
            !lv_obj_add_event_cb(button, on_choice_focus_changed, LV_EVENT_DEFOCUSED, NULL)) {
            break_action_deinit();
            return ESP_ERR_NO_MEM;
        }
    }
    menu_register_view(LEVEL_SUBINSUB1, MENU_CTX_BREAK_SELECTION, &view_break);
    return ESP_OK;
}

void break_action_deinit(void)
{
    if (!flow.timer) return;
    if (flow.phase != BREAK_CLOSED) close_overlay();
    lv_obj_remove_event_cb(widgets.stretch, on_choice_focus_changed);
    lv_obj_remove_event_cb(widgets.relax, on_choice_focus_changed);
    lv_timer_delete(flow.timer);
    flow.timer = NULL;
}
