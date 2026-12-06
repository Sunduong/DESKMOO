#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "lcd_driver.h"
#include "spi_bus_manager.h"
#include "esp_log.h"
#include "esp_err.h"
#include "esp_timer.h"
#include "lvgl.h"
#include "encoder_driver.h"
#include "deskmoo_ui_app.h"

static const char *TAG = "APP_MAIN";
lcd_t lcd;

#define NAV_BAR_WIDTH                               480
#define NAV_BAR_HEIGHT                              32
#define DRAW_LINES                                  16
#define LCD_TRANSFER_LINES                          8

static uint8_t draw_buffer[NAV_BAR_WIDTH * DRAW_LINES * 2]          __attribute__((aligned(4)));
DMA_ATTR static uint8_t lcd_strip_rgb666[NAV_BAR_WIDTH * LCD_TRANSFER_LINES * 3];
_Static_assert(sizeof(lcd_strip_rgb666) <= SPI_BUS_MAX_TRANSFER_SIZE,
               "RGB666 strip exceeds SPI bus transfer size");

static uint32_t deskmoo_tick(void)
{
    return (uint32_t)(esp_timer_get_time() / 1000);
}

static void deskmoo_flush_cb(lv_display_t *display, const lv_area_t *area, uint8_t *px_map)
{
    /* Con trỏ LCD được gắn vào display lúc khởi tạo. */
    lcd_t *lcd = lv_display_get_user_data(display);

    const int32_t width = area->x2 - area->x1 + 1;
    const int32_t height = area->y2 - area->y1 + 1;
    // const int32_t nav_y = lcd->height - NAV_BAR_HEIGHT;
    // ESP_LOGI(TAG, "width %ld, height %ld, nav_y %ld", width, height, nav_y);
    /*
     * Dành cho RGB565 + PARTIAL, với stride mặc định của LVGL.
     *
     * Stride là số byte giữa hai hàng, có thể chứa padding (byte đệm để chia hết
     * cho một số cố định).
     *
     * Ví dụ:
     * LV_COLOR_FORMAT_RGB565
     *
     * | Hàng ảnh | Pixel trái | Pixel giữa | Pixel phải |
     * |----------|------------|------------|------------|
     * | Hàng 0   | A          | B          | C          |
     * | Hàng 1   | D          | E          | F          |
     *
     * Stride is 6 bytes.
     */
    const uint32_t stride = lv_draw_buf_width_to_stride(width, LV_COLOR_FORMAT_RGB565);
    ESP_LOGD(TAG, "stride %ld", stride);

    ESP_LOGD("LVGL_FLUSH", "START");
    ESP_ERROR_CHECK(lcd_streaming_begin_write(lcd, area->x1, area->y1, area->x2, area->y2));
    ESP_LOGD("LVGL_FLUSH", "SPI ACQUIRED");

    esp_err_t err = ESP_OK;
    int32_t buffered_rows = 0;
    for (int32_t y = 0; y < height; y++)
    {
        const uint8_t *src = px_map + y * stride;
        uint8_t *row = lcd_strip_rgb666 + buffered_rows * width * 3;
        for (int32_t x = 0; x < width; x++)
        {
            /* RGB565 is native little-endian on ESP32-S3. */
            uint16_t pixel = (uint16_t)src[x * 2] | ((uint16_t)src[x * 2 + 1] << 8);
            uint8_t r5 = (pixel >> 11) & 0x1F;
            uint8_t g6 = (pixel >> 5) & 0x3F;
            uint8_t b5 = pixel & 0x1F;

            /* Convert from RGB565 on RAM to RGB666 on RAM. */
            uint8_t r6 = (r5 << 1) | (r5 >> 4);
            uint8_t b6 = (b5 << 1) | (b5 >> 4);

            /* LCD receives 6-bit color. */
            row[x * 3] = r6 << 2;
            row[x * 3 + 1] = g6 << 2;
            row[x * 3 + 2] = b6 << 2;
        }

        buffered_rows++;
        if (buffered_rows < LCD_TRANSFER_LINES && y + 1 < height) continue;

        err = lcd_streaming_write(lcd, lcd_strip_rgb666, buffered_rows * width * 3);
        if (err != ESP_OK)
        {
            break;
        }
        buffered_rows = 0;
    }

    lcd_streaming_end_write(lcd);
    ESP_LOGD("LVGL_FLUSH", "DONE");
    ESP_ERROR_CHECK(err);
    lv_display_flush_ready(display);
}

lv_display_t *deskmoo_lvgl_display_init(lcd_t *lcd)
{
    lv_display_t *display = lv_display_create(lcd->width, lcd->height);
    configASSERT(display != NULL);
    lv_display_set_color_format(display, LV_COLOR_FORMAT_RGB565);
    lv_display_set_buffers(display, draw_buffer, NULL, sizeof(draw_buffer), LV_DISPLAY_RENDER_MODE_PARTIAL);

    /* Callback dùng dòng này để lấy lại con trỏ LCD. */
    lv_display_set_user_data(display, lcd);
    /* Đăng ký callback, chưa gọi callback tại đây. */
    lv_display_set_flush_cb(display, deskmoo_flush_cb);

    return display;
}

static void deskmoo_lvgl_task(void *pvParameters)
{
    lv_init();
    lv_tick_set_cb(deskmoo_tick);

    lv_display_t *display = deskmoo_lvgl_display_init(&lcd);
    if (display == NULL)
    {
        ESP_LOGE("LVGL", "Display port initialization failed");
        vTaskDelete(NULL);
        return;
    }

    lv_display_set_default(display);
    ESP_ERROR_CHECK_WITHOUT_ABORT(deskmoo_ui_start());
    while (true)
    {
        lv_timer_handler();
        vTaskDelay(1); // Một FreeRTOS tick, không phải mặc định 1 ms.
    }
}

void app_main(void)
{
    spi_bus_init(SPI2_HOST); // Initialize the shared SPI bus for both LCD and SD card.
    ESP_LOGI(TAG, "SPI Shared Bus initialized!");

    lcd_init(&lcd, SPI2_HOST);
    ESP_LOGI(TAG, "LCD initialized!");
    lcd_set_rotation(&lcd, 1);
    ESP_LOGI(TAG, "Drawing RGB666 background...");

    ESP_ERROR_CHECK(encoder_driver_init());
    ESP_LOGI(TAG, "KY-040 Encoder initialized!");

    // xTaskCreate(deskmoo_lvgl_task, "Deskmoo LVGL Task", 8192, NULL, 4, NULL);
    xTaskCreate(deskmoo_lvgl_task, "Deskmoo LVGL Task", 8192, NULL, 4, NULL);
}
