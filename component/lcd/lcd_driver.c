#include "lcd_driver.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "esp_check.h"
#include <stddef.h>
#include "esp_err.h"
#include <string.h>

static const char *TAG = "LCD_DRIVER";

/* Số pixel tối đa trên 1 hàng (rộng nhất khi xoay ngang: LCD_WIDTH x LCD_HEIGHT).
   ILI9488 SPI: 3 byte/pixel (RGB666), buffer nằm ở internal RAM → DMA capable. */
#define LCD_MAX_ROW_PIXELS  (LCD_WIDTH > LCD_HEIGHT ? LCD_WIDTH : LCD_HEIGHT)
static uint8_t s_line_buf[LCD_MAX_ROW_PIXELS * 3] __attribute__((aligned(4)));

/* Gửi 1 lệnh (+ tham số tuỳ chọn) qua esp_lcd panel IO. Blocking (polling). */
static void lcd_tx(lcd_t *lcd, uint8_t cmd, const void *params, size_t len)
{
    ESP_ERROR_CHECK(esp_lcd_panel_io_tx_param(lcd->io, cmd, params, len));
}

/* RGB888 (0xRRGGBB) → 3 byte RGB666 trên wire ILI9488: byte1=R, byte2=G, byte3=B.
 * Panel lấy 6 bit cao của mỗi byte (2 bit thấp mỗi byte là don't-care). */
static inline void lcd_rgb888_to_rgb666_be(uint32_t color, uint8_t *out)
{
    out[0] = (color >> 16) & 0xFC; // R (6 bit cao)
    out[1] = (color >> 8) & 0xFC;  // G (6 bit cao)
    out[2] = color & 0xFC;         // B (6 bit cao)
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
│ → 7. DISPON (0x29)
└─────────────────────────────────────────────────────────────────┘
*/
esp_err_t lcd_init(lcd_t *lcd, spi_host_device_t host,
                   esp_lcd_panel_io_color_trans_done_cb_t color_done_cb,
                   void *color_done_user_ctx)
{
    if (lcd == NULL) return ESP_ERR_INVALID_ARG;

    lcd->dc_pin = SPI_LCD_DC_PIN;
    lcd->rst_pin = LCD_RESET_PIN;
    lcd->width = LCD_WIDTH;
    lcd->height = LCD_HEIGHT;
    lcd->rotation = 0;

    ESP_LOGI(TAG, "Initializing LCD...");

    /* Chỉ RST được điều khiển thủ công; D/C và CS do esp_lcd panel IO quản lý. */
    gpio_set_direction(lcd->rst_pin, GPIO_MODE_OUTPUT);

    // Hardware reset
    gpio_set_level(lcd->rst_pin, 0);
    vTaskDelay(pdMS_TO_TICKS(10)); // Hold reset low for 10ms
    gpio_set_level(lcd->rst_pin, 1);
    vTaskDelay(pdMS_TO_TICKS(100)); // Wait for LCD to reset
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
    vTaskDelay(pdMS_TO_TICKS(120));
    ESP_LOGI(TAG, "LCD software reset complete...");

    // Sleep out
    lcd_tx(lcd, 0x11, NULL, 0); // SLPOUT
    vTaskDelay(pdMS_TO_TICKS(120));
    ESP_LOGI(TAG, "LCD sleep out complete...");

    // Set color mode to RGB666 (COLMOD 0x66).
    // LƯU Ý ILI9488: interface serial (SPI) KHÔNG hỗ trợ 16-bit RGB565 —
    // datasheet chỉ cho phép 18-bit (0x66) / 24-bit (0x77) qua SPI
    // (0x55 chỉ dùng cho interface parallel). Dùng 0x55 qua SPI sẽ ra màu sai.
    uint8_t pixel_format = 0x66; // 18-bit RGB666
    lcd_tx(lcd, 0x3A, &pixel_format, 1); // COLMOD
    ESP_LOGI(TAG, "LCD color mode set to RGB666 (ILI9488 SPI)...");

    // Rotation mặc định (portrait)
    uint8_t madctl = 0x48;
    lcd_tx(lcd, 0x36, &madctl, 1); // MADCTL
    ESP_LOGI(TAG, "LCD rotation set to portrait...");

    // Normal display mode
    lcd_tx(lcd, 0x13, NULL, 0); // NORON
    ESP_LOGI(TAG, "LCD normal display mode set...");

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

    uint8_t madctl = 0;
    switch (lcd->rotation) {
        /* Bit BGR (0x08) luôn set: wire gửi [R8,G8,B8] (đã kiểm chứng qua
           TFT_eSPI + config cũ của project). KHÔNG set bit này → red/blue bị đảo. */
        case 0: // Portrait
            madctl = 0x08;
            lcd->width = LCD_WIDTH;
            lcd->height = LCD_HEIGHT;
            break;
        case 1: // Landscape (Rotate 90° CW-clockwise)
            madctl = 0xE8; // MY | MX | MV | BGR
            lcd->width = LCD_HEIGHT;
            lcd->height = LCD_WIDTH;
            break;
        case 2: // Portrait (Rotate 180° CW-clockwise)
            madctl = 0xC8; // MY | MX | BGR
            lcd->width = LCD_WIDTH;
            lcd->height = LCD_HEIGHT;
            break;
        case 3: // Landscape (Rotate 270° CW-clockwise)
            madctl = 0xA8; // MY | MV | BGR
            lcd->width = LCD_HEIGHT;
            lcd->height = LCD_WIDTH;
            break;
        default:
            madctl = 0x08;
            lcd->width = LCD_WIDTH;
            lcd->height = LCD_HEIGHT;
    }
    lcd_tx(lcd, 0x36, &madctl, 1); // MADCTL
}

// ═══════════════════════════════════════════════════════
// PUBLIC: Address Window
// ═══════════════════════════════════════════════════════
void lcd_set_address_window(lcd_t *lcd, uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2)
{
    if (lcd == NULL) return;

    // CASET: Set column range (X coordinates)
    uint8_t col[4] = {
        (x1 >> 8) & 0xFF,   // Start column - High byte
        x1 & 0xFF,          // Start column - Low byte
        (x2 >> 8) & 0xFF,   // End column - High byte
        x2 & 0xFF,          // End column - Low byte
    };
    lcd_tx(lcd, 0x2A, col, 4); // CASET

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
    if (lcd == NULL) return;

    uint16_t width = x2 - x1 + 1;
    if (width == 0) return;

    /* RGB888 → 3 byte RGB666 [R,G,B], fill sẵn cả hàng vào line buffer */
    uint8_t px[3];
    lcd_rgb888_to_rgb666_be(color, px);
    for (uint16_t i = 0; i < width; i++) {
        s_line_buf[i * 3 + 0] = px[0];
        s_line_buf[i * 3 + 1] = px[1];
        s_line_buf[i * 3 + 2] = px[2];
    }

    /* Ghi từng hàng: window 1 hàng + RAMWR + data (polling, dùng cho debug/preview).
       Đường truyền chính của LVGL đi qua esp_lcd_panel_io_tx_color() trong flush_cb. */
    for (uint16_t y = y1; y <= y2; y++) {
        lcd_set_address_window(lcd, x1, y, x2, y);
        lcd_tx(lcd, 0x2C, s_line_buf, width * 3); // RAMWR + data hàng hiện tại
    }
}

void lcd_fill_screen(lcd_t *lcd, uint32_t color)
{
    lcd_fill_rect(lcd, 0, 0, lcd->width - 1, lcd->height - 1, color);
}

void lcd_draw_pixel(lcd_t *lcd, uint16_t x, uint16_t y, uint32_t color)
{
    if (lcd == NULL) return;

    uint8_t px[3];
    lcd_rgb888_to_rgb666_be(color, px);
    lcd_set_address_window(lcd, x, y, x, y);
    lcd_tx(lcd, 0x2C, px, 3); // RAMWR + 3 bytes RGB666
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
    if (lcd == NULL || data == NULL) return;

    uint16_t width = x2 - x1 + 1;
    uint16_t height = y2 - y1 + 1;

    /* Ghi theo hàng: window 1 hàng + RAMWR + data (polling, hàm tiện ích) */
    for (uint16_t y = 0; y < height; y++) {
        lcd_set_address_window(lcd, x1, y1 + y, x2, y1 + y);
        lcd_tx(lcd, 0x2C, data + (uint32_t)y * width * 3, width * 3);
    }
}
