/*
 * HOME > FOCUS > chọn giờ nghỉ. XML chạy hiệu ứng vào khi subject bật.
 * Một timer LVGL điều phối các bước tiếp theo và chỉ chạy khi overlay mở.
 */
#include "menu_internal.h"

#include "DESKMOO_UI.h"
#include "esp_log.h"
#include <string.h>

static const char *TAG = "BREAK";

LV_IMAGE_DECLARE(stretch_background);
LV_IMAGE_DECLARE(relax_background);

enum {
    BANNER_HOLD_MS = 2000,
    BANNER_EXIT_MS = 260,
    CHOICE_ENTER_MS = 320,
    CHOICE_STAGGER_MS = 40,
    CHOICE_WAIT_MS = 10000,
    AUTO_RELAX_BAR_GAP_PX = 8,
    CHOICE_RISE_PX = 100,
    CHOICE_FRAME_MS = 100,
    MASCOT_FRAME_MS = 300,
    STRETCH_GO_MS = 1000,
    STRETCH_MS = 30 * 1000,
    RELAX_MS = 5 * 60 * 1000,
    RELAX_IDLE_MS = 3000,
    RELAX_FOLD_MS = 200,
    RELAX_EDGE_PX = 9,
    RELAX_MIN_FULL_H = 82,   /* Tiêu đề, đồng hồ và viền dưới */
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

static const void **const mascot_frames[] = {
    &frame_00, &frame_01, &frame_02, &frame_03,
    &frame_04, &frame_05, &frame_06, &frame_07,
};

static const char *const stretch_count_in[] = { "3", "2", "1" };

enum { CHOICE_FRAME_COUNT = MENU_ARRAYLEN(stretch_frames) };
_Static_assert(MENU_ARRAYLEN(relax_frames) == CHOICE_FRAME_COUNT, "Break animations must have equal frame counts");

typedef enum {
    BREAK_CLOSED,
    BREAK_BANNER,
    BREAK_BANNER_EXIT,
    BREAK_CHOICES_ENTER,
    BREAK_WAITING,
    BREAK_STRETCH_READY,
    BREAK_STRETCH,
    BREAK_RELAX,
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
├── widgets.choices
│   ├── widgets.stretch
│   ├── widgets.relax
│   ├── widgets.countdown
│   └── widgets.auto_relax_progress
├── widgets.relax_scene
└── widgets.stretch_scene
    └── widgets.mascot

widgets.panel (cùng cấp với overlay trên Home)
├── widgets.cue / widgets.cue_shadow
├── widgets.time / widgets.time_shadow
├── widgets.stretch_progress
└── widgets.play / widgets.pause / widgets.reset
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
    lv_obj_t *auto_relax_progress;
    lv_obj_t *stretch_scene;
    lv_obj_t *relax_scene;
    lv_obj_t *mascot;
    lv_obj_t *panel;
    lv_obj_t *cue;
    lv_obj_t *cue_shadow;
    lv_obj_t *time;
    lv_obj_t *time_shadow;
    lv_obj_t *stretch_progress;
    lv_obj_t *play;
    lv_obj_t *pause;
    lv_obj_t *reset;
    lv_anim_timeline_t *entrance;
    int32_t top_nav_height;
    int32_t left_exit_x;
    int32_t right_exit_x;
} widgets;

static struct {
    lv_obj_t *full, *mini, *edge;
    lv_obj_t *time, *shadow, *mini_time, *mini_shadow;
    lv_obj_t *play, *pause, *reset, *paused, *progress;
    int32_t full_h, mini_h, height;
    uint32_t last_input;
    bool compact;
} relax;

static struct {
    lv_timer_t *timer;
    break_phase_t phase;
    uint32_t phase_started;
    uint32_t paused_elapsed;
    uint32_t displayed_seconds;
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
static void begin_phase(break_phase_t phase, uint32_t period)
{
    flow.phase = phase;
    flow.phase_started = lv_tick_get();
    lv_timer_set_period(flow.timer, period);
    lv_timer_reset(flow.timer);
}

static void show_break_scene(lv_obj_t *scene)
{
    /* Chừa thanh giờ của Home, giữ nguyên tọa độ nền và mascot trên LCD. */
    int32_t height = scene ? lv_obj_get_content_height(lv_obj_get_parent(widgets.overlay)) - widgets.top_nav_height
                           : lv_pct(100);
    lv_obj_set_height(widgets.overlay, height);
    lv_obj_set_hidden(widgets.relax_scene, scene != widgets.relax_scene);
    lv_obj_set_hidden(widgets.stretch_scene, scene != widgets.stretch_scene);
    lv_obj_set_hidden(widgets.panel, scene != widgets.stretch_scene);
}

static void set_relax_height(void *obj, int32_t height);
static void start_relax(void);

static void close_overlay(void)
{
    lv_timer_pause(flow.timer);
    lv_anim_delete(relax.full, set_relax_height);
    lv_obj_set_hidden(relax.full, true);
    lv_obj_set_hidden(relax.mini, true);
    flow.phase = BREAK_CLOSED;
    stop_choice_animation(widgets.stretch);
    stop_choice_animation(widgets.relax);
    show_break_scene(NULL);
    lv_subject_set_int(subject_focus_complete, 0);
}

static void finish_break(void)
{
    close_overlay();
    menu_pop_level();
}

/* Hai cặp nhãn dùng chung vị trí trong panel_stretch. */
static void show_stretch_cue(const char *text)
{
    bool show = text != NULL;
    if (show) {
        /* Giữ tọa độ XML của chữ số. GO! rộng thêm hai ký tự monospace. */
        int32_t offset = 0;
        if (text[1]) {
            const lv_font_t *font = lv_obj_get_style_text_font(widgets.cue, 0);
            offset = -lv_font_get_glyph_width(font, 'G', 'O') - lv_obj_get_style_text_letter_space(widgets.cue, 0);
        }
        lv_obj_set_style_translate_x(widgets.cue, offset, 0);
        lv_obj_set_style_translate_x(widgets.cue_shadow, offset, 0);
        lv_label_set_text_static(widgets.cue, text);
        lv_label_set_text_static(widgets.cue_shadow, text);
    }
    lv_obj_set_hidden(widgets.cue, !show);
    lv_obj_set_hidden(widgets.cue_shadow, !show);
    lv_obj_set_hidden(widgets.time, show);
    lv_obj_set_hidden(widgets.time_shadow, show);
    lv_obj_set_hidden(widgets.stretch_progress, show);
}

/* Đồng hồ và mascot dùng chung thời gian tập, kể cả sau khi tạm dừng. */
static void update_stretch(uint32_t elapsed)
{
    uint32_t remaining = elapsed < STRETCH_MS ? STRETCH_MS - elapsed : 0;
    uint32_t next_update = menu_progress_update(widgets.stretch_progress, remaining, STRETCH_MS);
    if (remaining == 0) {
        start_relax();
        return;
    }

    if (elapsed >= STRETCH_GO_MS && !lv_obj_is_hidden(widgets.cue)) {
        show_stretch_cue(NULL);
    }

    size_t frame = (elapsed / MASCOT_FRAME_MS) % MENU_ARRAYLEN(mascot_frames);
    const void *src = *mascot_frames[frame];
    if (lv_image_get_src(widgets.mascot) != src) lv_image_set_src(widgets.mascot, src);

    uint32_t seconds = (remaining + 999) / 1000;
    if (seconds != flow.displayed_seconds) {
        flow.displayed_seconds = seconds;
        char text[6];
        lv_snprintf(text, sizeof(text), "%02u:%02u",
                    (unsigned)(seconds / 60), (unsigned)(seconds % 60));
        lv_label_set_text(widgets.time, text);
        lv_label_set_text(widgets.time_shadow, text);
    }

    uint32_t next_frame = MASCOT_FRAME_MS - elapsed % MASCOT_FRAME_MS;
    lv_timer_set_period(flow.timer, LV_MIN(next_frame, next_update));
}

static void show_stretch_controls(bool running)
{
    bool preparing = flow.phase == BREAK_STRETCH_READY;
    lv_obj_set_disabled(widgets.pause, preparing);
    lv_obj_set_disabled(widgets.reset, preparing);
    lv_obj_set_hidden(widgets.play, running);
    lv_obj_set_hidden(widgets.pause, !running);
    menu_refresh_items();
}

static void pause_stretch(void)
{
    flow.paused_elapsed = lv_tick_elaps(flow.phase_started);
    lv_timer_pause(flow.timer);
    show_stretch_cue(NULL);
    update_stretch(flow.paused_elapsed);
    if (flow.phase == BREAK_STRETCH) show_stretch_controls(false);
}

static void resume_stretch(void)
{
    flow.phase_started = lv_tick_get() - flow.paused_elapsed;
    lv_timer_reset(flow.timer);
    lv_timer_resume(flow.timer);
    show_stretch_controls(true);
}

static void reset_stretch(void)
{
    show_stretch_cue(NULL);
    flow.paused_elapsed = 0;
    flow.displayed_seconds = 0;
    begin_phase(BREAK_STRETCH, MASCOT_FRAME_MS);
    update_stretch(0);
}

static void update_stretch_ready(uint32_t elapsed)
{
    uint32_t step = elapsed / 1000;
    if (step < MENU_ARRAYLEN(stretch_count_in)) {
        show_stretch_cue(stretch_count_in[step]);
        lv_timer_set_period(flow.timer, 1000 - elapsed % 1000);
        return;
    }

    /* Chỉ tính 30 giây từ GO! Chuyển focus sang Pause trước khi hiện chữ. */
    reset_stretch();
    show_stretch_controls(true);
    show_stretch_cue("GO!");
}

/* Thu phần thân từ dưới lên, giữ viền và chữ ở độ phân giải gốc.
 * Khi không còn đủ chỗ cho tiêu đề và giờ, chuyển sang ảnh mini. */
static void set_relax_height(void *obj, int32_t height)
{
    lv_obj_t *full = obj;
    relax.height = height;
    bool mini = height < RELAX_MIN_FULL_H;
    bool swap = mini != lv_obj_is_hidden(full);
    if (mini) {
        lv_obj_set_style_translate_y(relax.mini, height - relax.mini_h, 0);
    } else {
        lv_obj_set_height(full, height);
        lv_obj_set_hidden(relax.edge, height == relax.full_h);
        int32_t dy = lv_map(height, RELAX_MIN_FULL_H, relax.full_h, -20, 0);
        lv_obj_set_style_translate_y(relax.time, dy, 0);
        lv_obj_set_style_translate_y(relax.shadow, dy, 0);
        lv_obj_set_hidden(relax.paused, height != relax.full_h || !lv_timer_get_paused(flow.timer));
    }
    if (swap) {
        lv_obj_set_hidden(full, mini);
        lv_obj_set_hidden(relax.mini, !mini);
        menu_refresh_items();
    }
}

static void fold_relax(bool compact)
{
    if (compact == relax.compact) return;
    relax.compact = compact;
    /* Không để Reset nhận nhấn ngắn khi hai nút đã khuất. */
    if (compact && menu_get_focused() == relax.reset) lv_group_focus_obj(relax.pause);
    int32_t target = compact ? relax.mini_h : relax.full_h;
    lv_anim_delete(relax.full, set_relax_height);
    if (relax.height == target) return;
    lv_anim_t anim;
    lv_anim_init(&anim);
    lv_anim_set_var(&anim, relax.full);
    lv_anim_set_exec_cb(&anim, set_relax_height);
    lv_anim_set_values(&anim, relax.height, target);
    lv_anim_set_duration(&anim, RELAX_FOLD_MS);
    lv_anim_set_path_cb(&anim, lv_anim_path_ease_in_out);
    if (!lv_anim_start(&anim)) set_relax_height(relax.full, target);
}

static bool on_break_input(bool pressed)
{
    if (flow.phase != BREAK_RELAX) return false;
    relax.last_input = lv_tick_get();
    bool opening = relax.compact || relax.height != relax.full_h;
    /* Giữ nguyên panel nhận nhấn cho đến khi nhả: đổi group giữa chừng
     * sẽ làm menu_refresh_items() bỏ qua lần nhả này. */
    fold_relax(pressed && lv_obj_is_hidden(relax.full));
    return pressed || opening;
}

static void update_relax(uint32_t elapsed)
{
    uint32_t remaining = elapsed < RELAX_MS ? RELAX_MS - elapsed : 0;
    uint32_t next = menu_progress_update(relax.progress, remaining, RELAX_MS);
    if (!remaining) {
        finish_break();
        return;
    }
    uint32_t seconds = (remaining + 999) / 1000;
    if (flow.displayed_seconds != seconds) {
        flow.displayed_seconds = seconds;
        char text[6];
        lv_snprintf(text, sizeof(text), "%02u:%02u", (unsigned)(seconds / 60), (unsigned)(seconds % 60));
        lv_label_set_text(relax.time, text);
        lv_label_set_text(relax.shadow, text);
        lv_label_set_text(relax.mini_time, text);
        lv_label_set_text(relax.mini_shadow, text);
    }
    if (!relax.compact && !lv_timer_get_paused(flow.timer)) {
        uint32_t idle = lv_tick_elaps(relax.last_input);
        if (idle < RELAX_IDLE_MS) next = LV_MIN(next, RELAX_IDLE_MS - idle);
        else if (!lv_obj_has_state(relax.pause, LV_STATE_PRESSED) &&
                 !lv_obj_has_state(relax.reset, LV_STATE_PRESSED)) fold_relax(true);
    }
    lv_timer_set_period(flow.timer, next);
}

static void show_relax_controls(bool running)
{
    lv_obj_set_hidden(relax.play, running);
    lv_obj_set_hidden(relax.pause, !running);
    lv_obj_set_hidden(relax.paused, running || relax.height != relax.full_h);
    menu_refresh_items();
}

static void pause_relax(void)
{
    if (lv_timer_get_paused(flow.timer)) return;
    flow.paused_elapsed = lv_tick_elaps(flow.phase_started);
    lv_timer_pause(flow.timer);
    update_relax(flow.paused_elapsed);
    if (flow.phase != BREAK_RELAX) return;
    fold_relax(false);
    show_relax_controls(false);
}

static void resume_relax(void)
{
    relax.last_input = lv_tick_get();
    flow.phase_started = relax.last_input - flow.paused_elapsed;
    lv_timer_reset(flow.timer);
    lv_timer_resume(flow.timer);
    show_relax_controls(true);
}

static void reset_relax(void)
{
    flow.paused_elapsed = 0;
    flow.displayed_seconds = 0;
    begin_phase(BREAK_RELAX, 1000);
    relax.last_input = flow.phase_started;
    update_relax(0);
}

/* Dùng chung cho chọn Relax, tự chọn sau 10 giây và tập Stretch xong. */
static void start_relax(void)
{
    show_break_scene(widgets.relax_scene);
    relax.compact = false;
    lv_obj_set_hidden(relax.full, false);
    /* Pause có thể được xử lý đúng lúc hết giờ Stretch. */
    lv_timer_resume(flow.timer);
    set_relax_height(relax.full, relax.full_h);
    reset_relax();
    show_relax_controls(true);
}

static void select_break(lv_obj_t *choice)
{
    if (flow.phase != BREAK_WAITING) return;

    /* Encoder có thể được xử lý trước timer ở đúng thời điểm hết hạn. */
    if (lv_tick_elaps(flow.phase_started) >= CHOICE_WAIT_MS) choice = widgets.relax;
    /* Giữ overlay mở để các animation Home vẫn tạm dừng. */
    stop_choice_animation(widgets.stretch);
    stop_choice_animation(widgets.relax);
    lv_obj_set_hidden(widgets.choices, true);
    if (choice == widgets.stretch) {
        begin_phase(BREAK_STRETCH_READY, 1000);
        lv_image_set_src(widgets.mascot, *mascot_frames[0]);
        update_stretch_ready(0);
        show_break_scene(widgets.stretch_scene);
        show_stretch_controls(true);
    } else {
        start_relax();
    }
    /* Giữ giao ước LV_EVENT_READY của overlay: param là nút đã chọn. */
    lv_obj_send_event(widgets.overlay, LV_EVENT_READY, choice);
}

static void select_stretch(void) { select_break(widgets.stretch); }
static void select_relax(void) { select_break(widgets.relax); }

static void on_break_back(void)
{
    if (flow.phase == BREAK_STRETCH_READY || flow.phase == BREAK_STRETCH || flow.phase == BREAK_RELAX) finish_break();
    else select_relax();
}

static const menu_item_t break_items[] = {
    { "btn_transition_stretch", MENU_LEVEL_NONE, MENU_CTX_NONE, select_stretch },
    { "btn_transition_relax",   MENU_LEVEL_NONE, MENU_CTX_NONE, select_relax },
    { "panel_relax_mini",       MENU_LEVEL_NONE, MENU_CTX_NONE, pause_relax },
    { "btn_relax_play",         MENU_LEVEL_NONE, MENU_CTX_NONE, resume_relax },
    { "btn_relax_pause",        MENU_LEVEL_NONE, MENU_CTX_NONE, pause_relax },
    { "btn_relax_reset",        MENU_LEVEL_NONE, MENU_CTX_NONE, reset_relax },
    /* Khi đếm 3–2–1, encoder vẫn nhận Back nhưng nhấn ngắn không bỏ qua. */
    { "stretch_time_start",     MENU_LEVEL_NONE, MENU_CTX_NONE, NULL },
    { "btn_stretch_play",       MENU_LEVEL_NONE, MENU_CTX_NONE, resume_stretch },
    { "btn_stretch_pause",      MENU_LEVEL_NONE, MENU_CTX_NONE, pause_stretch },
    { "btn_stretch_reset",      MENU_LEVEL_NONE, MENU_CTX_NONE, reset_stretch },
};

static const level_view_t view_break = {
    .screen = MENU_SCREEN_HOME,
    .items = break_items,
    .item_count = MENU_ARRAYLEN(break_items),
    .on_back = on_break_back,
    .on_encoder_activity = on_break_input,
};

/* ── Hiệu ứng và đếm ngược ── */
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

static void show_auto_relax(bool visible)
{
    lv_obj_set_hidden(widgets.countdown, !visible);
    lv_obj_set_hidden(widgets.auto_relax_progress, !visible);
}

static void update_auto_relax(uint32_t elapsed)
{
    uint32_t remaining = elapsed < CHOICE_WAIT_MS ? CHOICE_WAIT_MS - elapsed : 0;
    uint32_t next_update = menu_progress_update(widgets.auto_relax_progress, remaining, CHOICE_WAIT_MS);
    if (remaining == 0) {
        select_relax();
        return;
    }
    uint32_t seconds = (remaining + 999) / 1000;
    lv_label_set_text_fmt(widgets.countdown, "Auto-relax in %us", (unsigned)seconds);
    lv_timer_set_period(flow.timer, next_update);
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
            update_auto_relax(0);
            show_auto_relax(true);
            menu_refresh_items();
            break;

        case BREAK_WAITING:
            update_auto_relax(elapsed);
            break;

        case BREAK_STRETCH_READY:
            update_stretch_ready(elapsed);
            break;

        case BREAK_STRETCH:
            update_stretch(elapsed);
            break;

        case BREAK_RELAX:
            update_relax(elapsed);
            break;
        case BREAK_CLOSED:
            break;
    }
}

void break_action_show(void)
{
    if (flow.timer == NULL || flow.phase != BREAK_CLOSED) return;

    lv_obj_set_hidden(widgets.choices, true);
    show_auto_relax(false);
    lv_obj_set_hidden(widgets.banner, false);
    if (!menu_push_level(LEVEL_SUBINSUB1, MENU_CTX_BREAK_SELECTION)) return;

    lv_subject_set_int(subject_focus_complete, 1);
    begin_phase(BREAK_BANNER, lv_anim_timeline_get_playtime(widgets.entrance) + BANNER_HOLD_MS);
    lv_timer_resume(flow.timer);
}

/* ── Liên kết với component transition_overlay của LVGL Pro ── */
static lv_obj_t *create_break_scene(const char *name, const lv_image_dsc_t *background)
{
    lv_obj_t *scene = lv_image_create(widgets.overlay);
    if (!scene) return NULL;
    lv_obj_set_name_static(scene, name);
    lv_obj_set_scrollable(scene, false);
    lv_obj_set_hidden(scene, true);
    lv_image_set_src(scene, background);
    lv_obj_set_align(scene, LV_ALIGN_BOTTOM_MID);
    return scene;
}

static esp_err_t init_relax_panel(void)
{
    lv_image_header_t header;
    if (lv_image_decoder_get_info(lv_image_get_src(relax.mini), &header) != LV_RESULT_OK)
        return ESP_ERR_NOT_FOUND;
    relax.mini_h = header.h;
    if (lv_image_decoder_get_info(lv_image_get_src(relax.full), &header) != LV_RESULT_OK)
        return ESP_ERR_NOT_FOUND;
    relax.full_h = header.h;
    lv_obj_move_to_index(relax.full, -1);
    lv_obj_move_to_index(relax.mini, -1);
    lv_image_set_inner_align(relax.full, LV_IMAGE_ALIGN_TOP_LEFT);
    lv_obj_set_scrollable(relax.full, false);
    lv_obj_set_scrollable(relax.mini, false);

    /* Hai lớp tiêu đề không có tên trong XML. Chừa khoảng trống sau quai tách. */
    uint32_t count = lv_obj_get_child_count_by_type(relax.full, &lv_label_class);
    for (uint32_t i = 0; i < count; i++) {
        lv_obj_t *label = lv_obj_get_child_by_type(relax.full, i, &lv_label_class);
        if (strcmp(lv_label_get_text(label), "RELAX") == 0)
            lv_obj_set_style_translate_x(label, 7, 0);
    }

    /* Bản xuất hiện tại dùng lại chiều cao và tọa độ chữ của panel lớn. */
    lv_obj_set_height(relax.mini, relax.mini_h);
    lv_obj_t *labels[] = { relax.mini_time, relax.mini_shadow };
    for (size_t i = 0; i < MENU_ARRAYLEN(labels); i++) {
        lv_obj_set_style_text_font(labels[i], latin_font_large_monospaced, 0);
        lv_obj_set_style_text_letter_space(labels[i], -1, 0);
        int32_t offset = i == 0 ? 0 : 2;
        lv_obj_align(labels[i], LV_ALIGN_LEFT_MID, 38 + offset, offset - 1);
    }

    relax.progress = menu_progress_create(relax.full, "relax_progress", 109);
    if (!relax.progress) return ESP_ERR_NO_MEM;
    relax.paused = lv_label_create(relax.full);
    if (!relax.paused) return ESP_ERR_NO_MEM;
    lv_label_set_text_static(relax.paused, "PAUSED");
    lv_obj_set_style_text_font(relax.paused, latin_font_large_monospaced, 0);
    lv_obj_set_style_text_letter_space(relax.paused, -1, 0);
    lv_obj_set_style_text_color(relax.paused, lv_color_white(), 0);
    lv_obj_align(relax.paused, LV_ALIGN_TOP_MID, 0, 42);

    /* Cắt viền dưới từ ảnh có sẵn để giữ nguyên góc pixel khi co khung. */
    relax.edge = lv_image_create(relax.full);
    if (!relax.edge) return ESP_ERR_NO_MEM;
    lv_image_set_src(relax.edge, lv_image_get_src(relax.mini));
    lv_image_set_inner_align(relax.edge, LV_IMAGE_ALIGN_BOTTOM_LEFT);
    lv_obj_set_height(relax.edge, RELAX_EDGE_PX);
    lv_obj_set_align(relax.edge, LV_ALIGN_BOTTOM_MID);
    return ESP_OK;
}

esp_err_t break_action_init(void)
{
    const struct 
    {
        const char *name;
        lv_obj_t **target;
    } bindings[] = {
        { "focus_complete_overlay", &widgets.overlay    },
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
        { "panel_stretch",          &widgets.panel      },
        { "stretch_time_start",     &widgets.cue        },
        { "stretch_time_start_shadow", &widgets.cue_shadow },
        { "stretch_time",           &widgets.time       },
        { "stretch_time_shadow",    &widgets.time_shadow },
        { "btn_stretch_play",       &widgets.play       },
        { "btn_stretch_pause",      &widgets.pause      },
        { "btn_stretch_reset",      &widgets.reset      },
        { "panel_relax",            &relax.full          },
        { "panel_relax_mini",       &relax.mini          },
        { "relax_time",             &relax.time          },
        { "relax_time_shadow",      &relax.shadow        },
        { "relax_time_mini",        &relax.mini_time     },
        { "relax_time_mini_shadow", &relax.mini_shadow   },
        { "btn_relax_play",         &relax.play          },
        { "btn_relax_pause",        &relax.pause         },
        { "btn_relax_reset",        &relax.reset         },
    };
    for (size_t i = 0; i < MENU_ARRAYLEN(bindings); ++i) 
    {
        *bindings[i].target = menu_widget(bindings[i].name);
        if (!*bindings[i].target) 
        {
            ESP_LOGE(TAG, "Missing break widget: %s", bindings[i].name);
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

    lv_image_header_t nav_header;
    if (lv_image_decoder_get_info(top_nav, &nav_header) != LV_RESULT_OK) {
        ESP_LOGE(TAG, "Missing top_nav image");
        return ESP_ERR_NOT_FOUND;
    }
    widgets.top_nav_height = nav_header.h;

    /* XML đặt panel trước overlay. Đưa lên trên nền Stretch, giữ nguyên parent. */
    lv_obj_set_hidden(widgets.panel, true);
    lv_obj_move_to_index(widgets.panel, -1);
    lv_obj_set_align(widgets.overlay, LV_ALIGN_BOTTOM_MID);
    widgets.relax_scene = create_break_scene("relax_scene", &relax_background);
    if (!widgets.relax_scene) return ESP_ERR_NO_MEM;
    widgets.stretch_scene = create_break_scene("stretch_scene", &stretch_background);
    if (!widgets.stretch_scene) return ESP_ERR_NO_MEM;
    widgets.mascot = lv_image_create(widgets.stretch_scene);
    if (!widgets.mascot) return ESP_ERR_NO_MEM;
    /* Khung 128×240, chân nhân vật nằm giữa thảm trên nền 480×320. */
    lv_obj_set_pos(widgets.mascot, 192, 48);

    lv_obj_set_scrollable(widgets.cue, false);

    const lv_font_t *font = lv_obj_get_style_text_font(widgets.countdown, LV_PART_MAIN);
    int32_t bar_y = lv_obj_get_style_y(widgets.countdown, LV_PART_MAIN)
                    + lv_font_get_line_height(font) + AUTO_RELAX_BAR_GAP_PX;
    widgets.auto_relax_progress = menu_progress_create(widgets.choices, "auto_relax_progress", bar_y);
    if (!widgets.auto_relax_progress) return ESP_ERR_NO_MEM;
    show_auto_relax(false);

    widgets.stretch_progress = menu_progress_create(widgets.panel, "stretch_progress", 122);
    if (!widgets.stretch_progress) return ESP_ERR_NO_MEM;
    lv_obj_set_hidden(widgets.stretch_progress, true);

    esp_err_t err = init_relax_panel();
    if (err != ESP_OK) return err;

    flow.timer = lv_timer_create(break_tick, LV_DEF_REFR_PERIOD, NULL);
    if (!flow.timer) return ESP_ERR_NO_MEM;
    lv_timer_pause(flow.timer);

    lv_obj_t *buttons[] = { widgets.stretch, widgets.relax };
    for (size_t i = 0; i < MENU_ARRAYLEN(buttons); ++i) {
        lv_obj_t *button = buttons[i];
        lv_obj_set_style_text_color(button, lv_color_hex(0x22e2f8), LV_STATE_FOCUSED);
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
    if (flow.timer) {
        if (flow.phase != BREAK_CLOSED) close_overlay();
        lv_obj_remove_event_cb(widgets.stretch, on_choice_focus_changed);
        lv_obj_remove_event_cb(widgets.relax, on_choice_focus_changed);
        lv_timer_delete(flow.timer);
        flow.timer = NULL;
    }
    /* Có thể khởi tạo lại menu trên cùng màn Home sau lỗi đăng ký. */
    if (relax.edge) lv_obj_delete(relax.edge);
    if (relax.paused) lv_obj_delete(relax.paused);
    if (relax.progress) lv_obj_delete(relax.progress);
    memset(&relax, 0, sizeof(relax));
    if (widgets.auto_relax_progress) {
        lv_obj_delete(widgets.auto_relax_progress);
        widgets.auto_relax_progress = NULL;
    }
    if (widgets.stretch_progress) {
        lv_obj_delete(widgets.stretch_progress);
        widgets.stretch_progress = NULL;
    }
    if (widgets.relax_scene) {
        lv_obj_delete(widgets.relax_scene);
        widgets.relax_scene = NULL;
    }
    if (widgets.stretch_scene) {
        lv_obj_delete(widgets.stretch_scene);
        widgets.stretch_scene = NULL;
        widgets.mascot = NULL;
    }
}
