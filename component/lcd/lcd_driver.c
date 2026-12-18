#include "lcd_driver.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "esp_check.h"
#include "esp_lcd_panel_commands.h"
#include <stddef.h>
#include "esp_err.h"
#include <string.h>

static const char *TAG = "LCD_DRIVER";

/* One RGB565 row in SPI byte order, sized for all four rotations. */
#define LCD_MAX_ROW_PIXELS  (LCD_WIDTH > LCD_HEIGHT ? LCD_WIDTH : LCD_HEIGHT)
static uint8_t s_line_buf[LCD_MAX_ROW_PIXELS][LCD_BYTES_PER_PIXEL] __attribute__((aligned(4)));

/* Gửi 1 lệnh (+ tham số tuỳ chọn) qua esp_lcd panel IO. Blocking (polling). */
static void lcd_tx(lcd_t *lcd, uint8_t cmd, const void *params, size_t len)
{
    ESP_ERROR_CHECK(esp_lcd_panel_io_tx_param(lcd->io, cmd, params, len));
}

static inline void lcd_pack_rgb565(uint8_t red, uint8_t green, uint8_t blue, uint8_t *out)
{
    uint16_t pixel = ((red >> 3) << 11) | ((green >> 2) << 5) | (blue >> 3);
    out[0] = pixel >> 8;
    out[1] = pixel & 0xFF;
}

// ═══════════════════════════════════════════════════════
// PUBLIC: Initialization
// ═══════════════════════════════════════════════════════
/*
┌─────────────────────────────────────────────────────────────────┐
│ INITIALIZATION FLOW │
├─────────────────────────────────────────────────────────────────┤
│ 1. HARDWARE RESET (RST pin) → 2. SWRESET (0x01) → 3. SLPOUT (0x11)
│ → 4. COLMOD 0x55 (RGB565) → 5. MADCTL (0x36) → 6. NORON (0x13)
│ → 7. INVON (0x21) → 8. DISPON (0x29)
└─────────────────────────────────────────────────────────────────┘
*/
esp_err_t lcd_init(lcd_t *lcd, spi_host_device_t host,
                   esp_lcd_panel_io_color_trans_done_cb_t color_done_cb,
                   void *color_done_user_ctx)
{
    if (lcd == NULL) return ESP_ERR_INVALID_ARG;

    lcd->dc_pin = SPI_LCD_DC_PIN;
    lcd->rst_pin = LCD_RESET_PIN;
    ESP_LOGI(TAG, "Initializing ST7796U...");

    /* Chỉ RST được điều khiển thủ công; D/C và CS do esp_lcd panel IO quản lý. */
    gpio_set_direction(lcd->rst_pin, GPIO_MODE_OUTPUT);

    // Hardware reset
    gpio_set_level(lcd->rst_pin, 0);
    vTaskDelay(pdMS_TO_TICKS(10) + 1); // Hold reset low for at least 10 ms
    gpio_set_level(lcd->rst_pin, 1);
    vTaskDelay(pdMS_TO_TICKS(120) + 1); // Also allow reset from sleep-out mode
    ESP_LOGI(TAG, "LCD hardware reset complete...");

    /* Tạo esp_lcd panel IO trên SPI bus đã init từ trước (spi_bus_init()).
       - trans_queue_depth   : số transaction DMA có thể queue trước khi block
                               → truyền màu bất đồng bộ, CPU tự do render
       - on_color_trans_done : callback báo khi DMA hoàn tất (chạy trong ISR) */
    esp_lcd_panel_io_spi_config_t io_config = {
        .dc_gpio_num = SPI_LCD_DC_PIN,
        .cs_gpio_num = SPI_LCD_CS_PIN,
        .spi_mode = 0, // SPI mode 0
        .pclk_hz = LCD_SPI_CLOCK_HZ,
        .trans_queue_depth = LCD_QUEUE_SIZE,
        .on_color_trans_done = color_done_cb,
        .user_ctx = color_done_user_ctx,
        .lcd_cmd_bits = 8,
        .lcd_param_bits = 8,
    };
    ESP_RETURN_ON_ERROR(esp_lcd_new_panel_io_spi((esp_lcd_spi_bus_handle_t)host, &io_config, &lcd->io),
                        TAG, "Failed to create esp_lcd panel IO");
    ESP_LOGI(TAG, "LCD panel IO (esp_lcd) created on SPI bus...");

    // Software reset
    lcd_tx(lcd, 0x01, NULL, 0); // SWRESET
    vTaskDelay(pdMS_TO_TICKS(120) + 1);
    ESP_LOGI(TAG, "LCD software reset complete...");

    // Sleep out
    lcd_tx(lcd, 0x11, NULL, 0); // SLPOUT
    vTaskDelay(pdMS_TO_TICKS(120));
    ESP_LOGI(TAG, "LCD sleep out complete...");

    const uint8_t pixel_format = 0x55; // ST7796U COLMOD: 16-bit RGB and MCU interfaces
    lcd_tx(lcd, LCD_CMD_COLMOD, &pixel_format, sizeof(pixel_format));

    // Rotation mặc định (portrait)
    lcd_set_rotation(lcd, 0);
    ESP_LOGI(TAG, "LCD rotation set to portrait...");

    // Normal display mode
    lcd_tx(lcd, 0x13, NULL, 0); // NORON
    ESP_LOGI(TAG, "LCD normal display mode set...");

    // This module needs inversion enabled for black (0x0000) to appear black.
    lcd_tx(lcd, LCD_CMD_INVON, NULL, 0);

    // Display on
    lcd_tx(lcd, 0x29, NULL, 0); // DISPON
    vTaskDelay(pdMS_TO_TICKS(100));
    ESP_LOGI(TAG, "LCD display turned on...");

    ESP_LOGI(TAG, "LCD initialization complete!");
    return ESP_OK;
}

// ═══════════════════════════════════════════════════════
// PUBLIC: Rotation
// ═══════════════════════════════════════════════════════
void lcd_set_rotation(lcd_t *lcd, uint8_t rotation)
{
    if (lcd == NULL) return;
    lcd->rotation = rotation % 4;

    static const uint8_t orientation[] = {
        LCD_CMD_MX_BIT,
        LCD_CMD_MY_BIT | LCD_CMD_MX_BIT | LCD_CMD_MV_BIT,
        LCD_CMD_MY_BIT,
        LCD_CMD_MV_BIT,
    };
    uint8_t madctl = orientation[lcd->rotation] | (LCD_PANEL_BGR ? LCD_CMD_BGR_BIT : 0);
    bool landscape = lcd->rotation & 1;
    lcd->width = landscape ? LCD_HEIGHT : LCD_WIDTH;
    lcd->height = landscape ? LCD_WIDTH : LCD_HEIGHT;
    lcd->column_range_valid = false;
    lcd_tx(lcd, LCD_CMD_MADCTL, &madctl, sizeof(madctl));
}

// ═══════════════════════════════════════════════════════
// PUBLIC: Address Window
// ═══════════════════════════════════════════════════════
void lcd_set_address_window(lcd_t *lcd, uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2)
{
    if (lcd == NULL) return;

    if (!lcd->column_range_valid || lcd->column_start != x1 || lcd->column_end != x2) {
        uint8_t col[4] = {x1 >> 8, x1 & 0xFF, x2 >> 8, x2 & 0xFF};
        lcd_tx(lcd, 0x2A, col, sizeof(col));
        lcd->column_start = x1;
        lcd->column_end = x2;
        lcd->column_range_valid = true;
    }

    // RASET: Set row range (Y coordinates)
    uint8_t row[4] = {
        (y1 >> 8) & 0xFF,   // Start row - High byte
        y1 & 0xFF,          // Start row - Low byte
        (y2 >> 8) & 0xFF,   // End row - High byte
        y2 & 0xFF,          // End row - Low byte
    };
    lcd_tx(lcd, 0x2B, row, 4); // RASET

    /* Lưu ý: KHÔNG gửi RAMWR (0x2C) tại đây — esp_lcd_panel_io_tx_color()
       tự gửi RAMWR ngay trước khi queue DMA dữ liệu màu. */
}

// ═══════════════════════════════════════════════════════
// PUBLIC: Drawing Functions
// ═══════════════════════════════════════════════════════
void lcd_fill_rect(lcd_t *lcd, uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2, uint32_t color)
{
    if (lcd == NULL || x1 > x2 || y1 > y2 || x2 >= lcd->width || y2 >= lcd->height) return;

    uint16_t width = x2 - x1 + 1;

    /* Fill one row in panel byte order. */
    uint8_t px[LCD_BYTES_PER_PIXEL];
    lcd_pack_rgb565(color >> 16, color >> 8, color, px);
    for (uint16_t i = 0; i < width; i++) {
        memcpy(s_line_buf[i], px, sizeof(px));
    }

    /* Ghi từng hàng: window 1 hàng + RAMWR + data (polling, dùng cho debug/preview).
       Đường truyền chính của LVGL đi qua esp_lcd_panel_io_tx_color() trong flush_cb. */
    for (uint16_t y = y1; y <= y2; y++) {
        lcd_set_address_window(lcd, x1, y, x2, y);
        lcd_tx(lcd, LCD_CMD_RAMWR, s_line_buf, width * LCD_BYTES_PER_PIXEL);
    }
}

void lcd_fill_screen(lcd_t *lcd, uint32_t color)
{
    lcd_fill_rect(lcd, 0, 0, lcd->width - 1, lcd->height - 1, color);
}

void lcd_draw_pixel(lcd_t *lcd, uint16_t x, uint16_t y, uint32_t color)
{
    if (lcd == NULL || x >= lcd->width || y >= lcd->height) return;

    uint8_t px[LCD_BYTES_PER_PIXEL];
    lcd_pack_rgb565(color >> 16, color >> 8, color, px);
    lcd_set_address_window(lcd, x, y, x, y);
    lcd_tx(lcd, LCD_CMD_RAMWR, px, sizeof(px));
}

void lcd_draw_hline(lcd_t *lcd, uint16_t x, uint16_t y, uint16_t width, uint32_t color)
{
    lcd_fill_rect(lcd, x, y, x + width - 1, y, color);
}

void lcd_draw_vline(lcd_t *lcd, uint16_t x, uint16_t y, uint16_t height, uint32_t color)
{
    lcd_fill_rect(lcd, x, y, x, y + height - 1, color);
}

void lcd_draw_rect(lcd_t *lcd, uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2, uint32_t color)
{
    lcd_draw_hline(lcd, x1, y1, x2 - x1 + 1, color); //Top line
    lcd_draw_vline(lcd, x2, y1, y2 - y1 + 1, color); //Right line
    lcd_draw_hline(lcd, x1, y2, x2 - x1 + 1, color); //Bottom line
    lcd_draw_vline(lcd, x1, y1, y2 - y1 + 1, color); //Left line
}

/**
 * @brief  draw bitmap RGB666 3-byte/pixel [R,G,B]
 *
 * Draw full tile if tile is completely inside the lcd range
 *
 * @param lcd       LCD handle
 * @param x1        start x
 * @param y1        start y
 * @param x2        finish x
 * @param y2        finish y
 * @param data      Pixel RGB666 (mỗi byte = 6 bit cao của R/G/B),
 *                  mỗi hàng width*3 byte liền kề
 */
void lcd_draw_bitmap(lcd_t *lcd, uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2, const uint8_t *data)
{
    if (lcd == NULL || data == NULL || x1 > x2 || y1 > y2 ||
        x2 >= lcd->width || y2 >= lcd->height) return;

    uint16_t width = x2 - x1 + 1;
    uint16_t height = y2 - y1 + 1;

    /* Ghi theo hàng: window 1 hàng + RAMWR + data (polling, hàm tiện ích) */
    for (uint16_t y = 0; y < height; y++) {
        const uint8_t *row = data + (size_t)y * width * 3;
        for (uint16_t x = 0; x < width; x++) {
            const uint8_t *rgb = row + x * 3;
            lcd_pack_rgb565(rgb[0], rgb[1], rgb[2], s_line_buf[x]);
        }
        lcd_set_address_window(lcd, x1, y1 + y, x2, y1 + y);
        lcd_tx(lcd, LCD_CMD_RAMWR, s_line_buf, width * LCD_BYTES_PER_PIXEL);
    }
}
