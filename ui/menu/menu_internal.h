#ifndef MENU_INTERNAL_H
#define MENU_INTERNAL_H

/*
 * Kiểu dữ liệu và API dùng chung giữa menu_frame.c và các module action.
 *
 * Nguyên tắc: mỗi nhánh menutree = một file action, tự đăng ký view của
 * mình qua menu_register_view(). Thêm màn mới KHÔNG sửa core.
 */

#include "menu_frame.h"
#include "lvgl.h"
#include <stdbool.h>

#define MENU_ARRAYLEN(a) (sizeof(a) / sizeof((a)[0]))

/* Một mục menu = một widget trên màn của level. */
typedef struct {
    const char *name;       /* widget name (lv_obj_name) */
    menu_level_t child;     /* MENU_LEVEL_NONE: ENTER không đổi level */
    menu_ctx_t ctx;         /* ctx của level con */
    void (*action)(void);   /* chạy khi ENTER, trước khi đi xuống */
} menu_item_t;

typedef enum {
    MENU_SCREEN_IDLE,
    MENU_SCREEN_HOME,
    MENU_SCREEN_NUM
} menu_screen_t;

/*
 * View của một (level, ctx): nằm trên screen nào, hiện/ẩn widget nào,
 * dùng bảng item nào. Widget khai báo bằng NAME — resolve lúc vào level.
 */
typedef struct {
    menu_screen_t screen;
    const menu_item_t *items;    /* NULL = level không có mục menu */
    size_t item_count;
    const char *const *show;     /* widget name cần hiện khi vào level */
    size_t show_count;
    const char *const *hide;     /* widget name cần ẩn khi vào level */
    size_t hide_count;
    void (*on_enter)(void);      /* hook sau khi vào level (vd highlight tab) */
    void (*on_back)(void);       /* NULL: quay lại view trước trên stack */
    bool (*on_encoder_activity)(bool pressed); /* true: giữ focus, bỏ qua phần xoay */
} level_view_t;

/* ── CORE API cho module action ── */
void menu_register_view(menu_level_t level, menu_ctx_t ctx, const level_view_t *view);
lv_obj_t *menu_widget(const char *name);   /* find_by_name trên screen home */
lv_obj_t *menu_get_focused(void);          /* widget đang focus trong lv_group */
menu_level_t menu_current_level(void);
menu_ctx_t menu_current_ctx(void);
void menu_refresh_items(void);  /* cập nhật group sau khi đổi nút ẩn/hiện */
bool menu_push_level(menu_level_t level, menu_ctx_t ctx);
void menu_pop_level(void);

/* Thanh thời gian còn lại dùng chung cho Focus và các chế độ nghỉ. */
lv_obj_t *menu_progress_create(lv_obj_t *panel, const char *name, int32_t y);
/* Trả về số ms đến khi đổi vạch hoặc đổi giây, hoặc 0 nếu đã hết giờ. */
uint32_t menu_progress_update(lv_obj_t *bar, uint32_t remaining_ms, uint32_t duration_ms);

/* ── Các module action (mỗi nhánh/tầng menutree một file) ── */
esp_err_t navbar_action_init(void);    /* LEVEL_MAIN: nav bar — điểm vào chung */
esp_err_t home_action_init(void);      /* nhánh HOME: popup + phiên focus */
void home_action_deinit(void);
/* HOME khởi tạo và dọn nhánh này cùng vòng đời của màn Focus. */
esp_err_t break_action_init(void);
void break_action_show(void);
void break_action_deinit(void);
esp_err_t stats_action_init(void);     /* TODO: gọi khi XML có panel_stats */
esp_err_t settings_action_init(void);  /* TODO: gọi khi XML có panel_settings */

#endif /* MENU_INTERNAL_H */
