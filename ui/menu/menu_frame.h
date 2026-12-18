#ifndef MENU_FRAME_H
#define MENU_FRAME_H

#include <stdint.h>
#include "esp_err.h"
#include "lvgl.h"

/*
 * Độ sâu menu chung — theo kiến trúc OSD của LCDM (Sec_App_Osd_Common_Action.c):
 * level là tầng menu, không phải tên màn hình. Nội dung từng level được
 * chọn bằng menu_ctx_t (đang đi nhánh nào của menutree.xlsx).
 */
typedef enum {
    LEVEL_NULL = 0,     /* screensaver: nền + đồng hồ, nav bar ẩn */
    LEVEL_MAIN,         /* thanh điều hướng: HOME / STATS / SETTINGS */
    LEVEL_SUB,          /* danh sách cấp 2: HOME popup, STATS popup, SETTINGS popup */
    LEVEL_SUBINSUB,     /* cấp 3: FOCUS menu, phiên POMODORO/BREAK/ALARM */
    LEVEL_SUBINSUB1,    /* cấp 4: chọn giờ nghỉ hoặc chỉnh giá trị SETTINGS */
    LEVEL_STATE_NUM
} menu_level_t;

/* Marker trong bảng item: ENTER không đổi level, chỉ chạy action. */
#define MENU_LEVEL_NONE  LEVEL_STATE_NUM

/*
 * Sự kiện phím đưa vào dispatcher. Xoay encoder KHÔNG đi qua bảng:
 * LVGL lv_group tự di chuyển focus giữa các widget của level hiện tại.
 */
typedef enum {
    KEYEVENT_ENTER = 0, /* nhấn ngắn */
    KEYEVENT_BACK,      /* giữ dài: thoát 1 cấp (pop stack) */
    KEYEVENT_NUM
} menu_event_t;

/* Nhánh menutree đang hiển thị — cùng level nhưng nội dung khác nhau. */
typedef enum {
    MENU_CTX_NONE = 0,
    MENU_CTX_HOME,      /* HOME popup: FOCUS / ALARM / STREAK */
    MENU_CTX_FOCUS,     /* màn phiên focus (POMODORO) */
    MENU_CTX_STATS,     /* reserved: màn STATS */
    MENU_CTX_SETTINGS,  /* reserved: màn SETTINGS */
    MENU_CTX_BREAK_SELECTION, /* FOCUS hoàn tất: STRETCH / RELAX */
    MENU_CTX_NUM
} menu_ctx_t;

/*
 * Khởi động hệ menu từ màn home đã tạo. Tạo screensaver (LEVEL_NULL)
 * và bắt đầu từ đó; nhấn/xoay encoder mới hiện nav bar.
 */
esp_err_t menu_nav_start(lv_obj_t *home_screen);

/* Đưa một sự kiện phím vào dispatcher (gọi từ callback của LVGL). */
void menu_key_event(menu_event_t event);

#endif /* MENU_FRAME_H */
