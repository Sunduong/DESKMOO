#include <stdio.h>
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"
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

#define DRAW_LINES 20

/* In landscape the panel's native height is the length of one full row. */
static uint8_t draw_buffer_a[LCD_HEIGHT * DRAW_LINES * LCD_BYTES_PER_PIXEL] __attribute__((aligned(4)));
static uint8_t draw_buffer_b[sizeof(draw_buffer_a)] __attribute__((aligned(4)));

/* Display handle cho callback DMA (chỉ set trước khi flush đầu tiên). */
static lv_display_t *s_lvgl_display = NULL;

/* LVGL waits for the previous transfer before submitting the next flush. */
static QueueHandle_t dma_end_times;
static int64_t refresh_start_us;
static int32_t next_fullscreen_y;
static bool first_strip;
static struct {
    int64_t refresh_start_us;
    int64_t first_flush_us;
    int64_t flush_start_us;
    int64_t flush_total_us;
    uint32_t pixels;
    unsigned strips;
    bool last_strip;
    bool completes_fullscreen;
} bench;

static void benchmark_refresh_start(lv_event_t *event)
{
    (void)event;
    refresh_start_us = esp_timer_get_time();
    next_fullscreen_y = 0;
    first_strip = true;
}

static void benchmark_collect(void)
{
    int64_t end_us;
    if (xQueueReceive(dma_end_times, &end_us, 0) != pdTRUE) return;

    bench.flush_total_us += end_us - bench.flush_start_us;
    if (!bench.last_strip) return;

    /* Include skipped log lines and idle time between completed refreshes. */
    static int64_t previous_end_us;
    const int64_t interval_us = previous_end_us ? end_us - previous_end_us : 0;
    previous_end_us = end_us;

#if !CONFIG_DESKMOO_LOG_ALL_PARTIAL_REDRAWS
    /* Limit UART traffic while animations are running. Always report full redraws. */
    static int64_t last_partial_log_us;
    if (!bench.completes_fullscreen) {
        if (end_us - last_partial_log_us < 1000000) return;
        last_partial_log_us = end_us;
    }
#endif

    const int64_t elapsed_us = end_us - bench.refresh_start_us;
    const int64_t gap_us = end_us - bench.first_flush_us - bench.flush_total_us;
    ESP_LOGI("LCD_BENCH", "%dx%d %s redraw: %.2f ms, flush %.2f ms, %u px, %u strips, gap %.2f ms, interval %.2f ms (%.2f FPS)",
             (int)lcd.width, (int)lcd.height, bench.completes_fullscreen ? "full" : "partial",
             elapsed_us / 1000.0, bench.flush_total_us / 1000.0,
             (unsigned)bench.pixels, bench.strips, gap_us / 1000.0,
             interval_us / 1000.0, interval_us > 0 ? 1000000.0 / interval_us : 0.0);
}

/**
 * @brief Callback hoàn tất transfer màu của esp_lcd — chạy trong ISR context.
 *
 * lv_display_flush_ready() trong LVGL 9.6 chỉ set disp->flushing = 0 nên an toàn
 * khi gọi từ ISR. LVGL sẽ dùng lại draw buffer sau khi flag này được xóa.
 */
static bool s_color_trans_done_cb(esp_lcd_panel_io_handle_t panel_io,
                                  esp_lcd_panel_io_event_data_t *edata,
                                  void *user_ctx)
{
    (void)panel_io;
    (void)edata;
    (void)user_ctx;
    if (s_lvgl_display != NULL) {
        const int64_t end_us = esp_timer_get_time();
        xQueueSendFromISR(dma_end_times, &end_us, NULL);
        lv_display_flush_ready(s_lvgl_display);
    }
    return false;
}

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
    benchmark_collect();
    const int64_t flush_start_us = esp_timer_get_time();
    if (first_strip) {
        memset(&bench, 0, sizeof(bench));
        bench.refresh_start_us = refresh_start_us;
        bench.first_flush_us = flush_start_us;
        first_strip = false;
    }
    if (area->x1 == 0 && width == lcd->width && area->y1 == next_fullscreen_y) {
        next_fullscreen_y = area->y2 + 1;
    } else {
        next_fullscreen_y = -1;
    }
    bench.last_strip = lv_display_flush_is_last(display);
    bench.completes_fullscreen = next_fullscreen_y == lcd->height;
    bench.pixels += width * height;
    bench.strips++;
    bench.flush_start_us = flush_start_us;
    /* SPI consumes packed rows. Partial LVGL buffers can have padding. */
    const uint32_t stride = lv_display_get_buf_active(display)->header.stride;
    const uint32_t row_bytes = (uint32_t)width * LCD_BYTES_PER_PIXEL;

    if (stride != row_bytes) {
        for (int32_t y = 1; y < height; y++) {
            memmove(px_map + y * row_bytes, px_map + y * stride, row_bytes);
        }
    }

    const uint32_t n = row_bytes * height;

    /* CASET + RASET. RAMWR (0x2C) do esp_lcd_panel_io_tx_color() tự gửi. */
    lcd_set_address_window(lcd, area->x1, area->y1, area->x2, area->y2);

    /* Queue DMA bất đồng bộ — trả về ngay, CPU tự do render vùng kế tiếp.
       KHÔNG gọi lv_display_flush_ready() ở đây: callback DMA
       (s_color_trans_done_cb) sẽ gọi khi SPI truyền xong. */
    ESP_ERROR_CHECK(esp_lcd_panel_io_tx_color(lcd->io, 0x2C, px_map, n));
}

lv_display_t *deskmoo_lvgl_display_init(lcd_t *lcd)
{
    lv_display_t *display = lv_display_create(lcd->width, lcd->height);
    configASSERT(display != NULL);
    /* Render RGB565 high byte first so the DMA buffer is already in SPI order. */
    lv_display_set_color_format(display, LV_COLOR_FORMAT_RGB565_SWAPPED);
    lv_display_set_buffers(display, draw_buffer_a, draw_buffer_b, sizeof(draw_buffer_a),
                           LV_DISPLAY_RENDER_MODE_PARTIAL);

    /* Callback dùng dòng này để lấy lại con trỏ LCD. */
    lv_display_set_user_data(display, lcd);
    /* Đăng ký callback, chưa gọi callback tại đây. */
    lv_display_set_flush_cb(display, deskmoo_flush_cb);
    dma_end_times = xQueueCreate(1, sizeof(int64_t));
    if (dma_end_times == NULL) {
        lv_display_delete(display);
        return NULL;
    }
    lv_display_add_event_cb(display, benchmark_refresh_start, LV_EVENT_REFR_START, NULL);

    /* Cho callback DMA biết display cần flush_ready. */
    s_lvgl_display = display;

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
        benchmark_collect();
        vTaskDelay(1); // Một FreeRTOS tick, không phải mặc định 1 ms.
    }
}

void app_main(void)
{
    spi_bus_init(SPI2_HOST); // Initialize the shared SPI bus for both LCD and SD card.
    ESP_LOGI(TAG, "SPI Shared Bus initialized!");

    ESP_ERROR_CHECK(lcd_init(&lcd, SPI2_HOST, s_color_trans_done_cb, NULL));
    ESP_LOGI(TAG, "LCD initialized!");
    lcd_set_rotation(&lcd, 1);
    ESP_LOGI(TAG, "LCD ready for LVGL (ST7796U RGB565 via SPI DMA)");

    ESP_ERROR_CHECK(encoder_driver_init());
    ESP_LOGI(TAG, "KY-040 Encoder initialized!");

    // xTaskCreate(deskmoo_lvgl_task, "Deskmoo LVGL Task", 8192, NULL, 4, NULL);
    xTaskCreate(deskmoo_lvgl_task, "Deskmoo LVGL Task", 8192, NULL, 4, NULL);
}
