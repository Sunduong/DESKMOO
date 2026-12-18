#ifndef LCD_DRIVER_H
#define LCD_DRIVER_H

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include "driver/spi_master.h"
#include "driver/gpio.h"
#include "esp_lcd_panel_io.h"
#include "board_config.h"

// ──────────────────────────── Display Dimensions ────────────────────────────
#define LCD_WIDTH               320
#define LCD_HEIGHT              480
#define LCD_BYTES_PER_PIXEL     2   // ST7796U RGB565 on SPI, high byte first

// ──────────────────────────── RGB Color hex codes - RGB888 input for draw helpers ────────────────────────────
#define COLOR_BLACK             0x000000
#define COLOR_WHITE             0xFFFFFF
#define COLOR_RED               0xFF0000
#define COLOR_GREEN             0x00FF00
#define COLOR_BLUE              0x0000FF
#define COLOR_YELLOW            0xFFFF00
#define COLOR_CYAN              0x00FFFF
#define COLOR_MAGENTA           0xFF00FF
#define COLOR_ORANGE            0xFF7F00

// ──────────────────────────── LCD Device Structure ────────────────────────────
typedef struct {
    esp_lcd_panel_io_handle_t io; // esp_lcd panel IO handle (SPI + DC/CS + DMA queue)
    int dc_pin;                   // Data/Command control pin (được esp_lcd quản lý)
    int rst_pin;                  // Reset pin (điều khiển tay)
    uint16_t width;               // Display width (theo rotation hiện tại)
    uint16_t height;              // Display height (theo rotation hiện tại)
    uint8_t rotation;             // Display rotation (0-3)
    bool column_range_valid;
    uint16_t column_start;
    uint16_t column_end;
} lcd_t;

/**
 * @brief  Initialize LCD over an already-initialized SPI bus (spi_bus_init()).
 *
 * Dùng esp_lcd panel IO: DC/CS tự quản lý, màu truyền bằng DMA bất đồng bộ
 * (spi_device_queue_trans), callback báo khi truyền xong chạy trong ISR context.
 *
 * @param lcd                   Con trỏ lcd_t cần khởi tạo
 * @param host                  SPI host (đã gọi spi_bus_init() trước đó)
 * @param color_done_cb         Callback gọi khi transfer màu hoàn tất (ISR context),
 *                              có thể là NULL nếu không cần
 * @param color_done_user_ctx   Con trỏ user data truyền thẳng vào callback
 * @return ESP_OK hoặc lỗi
 */
esp_err_t lcd_init(lcd_t *lcd, spi_host_device_t host,
                   esp_lcd_panel_io_color_trans_done_cb_t color_done_cb,
                   void *color_done_user_ctx);

void lcd_set_rotation(lcd_t *lcd, uint8_t rotation);

/**
 * @brief  Set vùng nhớ màn hình sẽ ghi (CASET 0x2A + RASET 0x2B).
 *
 * KHÔNG gửi RAMWR (0x2C) — lệnh này do esp_lcd_panel_io_tx_color() tự gửi
 * ngay trước khi DMA dữ liệu màu.
 */
void lcd_set_address_window(lcd_t *lcd, uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2);

/* Các hàm vẽ nhận màu 0xRRGGBB và gửi RGB565 qua SPI. */
void lcd_fill_rect(lcd_t *lcd, uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2, uint32_t color);
void lcd_fill_screen(lcd_t *lcd, uint32_t color);
void lcd_draw_pixel(lcd_t *lcd, uint16_t x, uint16_t y, uint32_t color);
void lcd_draw_hline(lcd_t *lcd, uint16_t x, uint16_t y, uint16_t width, uint32_t color);
void lcd_draw_vline(lcd_t *lcd, uint16_t x, uint16_t y, uint16_t height, uint32_t color);
void lcd_draw_rect(lcd_t *lcd, uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2, uint32_t color);

/**
 * @brief  Draw bitmap RGB666 3-byte/pixel [R8,G8,B8].
 *
 * @param data  Mỗi pixel 3 byte [R,G,B] (6 bit cao mỗi byte), mỗi hàng width*3
 *              byte liền kề. Driver chuyển từng hàng sang RGB565 khi gửi.
 */
void lcd_draw_bitmap(lcd_t *lcd, uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2, const uint8_t *data);

#endif // LCD_DRIVER_H
