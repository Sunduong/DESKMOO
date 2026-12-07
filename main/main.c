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

#define NAV_BAR_WIDTH                               480
#define NAV_BAR_HEIGHT                              32
#define DRAW_LINES                                  16

static uint8_t draw_buffer[NAV_BAR_WIDTH * DRAW_LINES * 3]          __attribute__((aligned(4)));
/* Buffer gói dữ liệu liền kề (dùng khi LVGL thêm padding stride cho vùng có width lẻ). */
static uint8_t flush_pack_buf[NAV_BAR_WIDTH * DRAW_LINES * 3]       __attribute__((aligned(4)));

/* Display handle cho callback DMA (chỉ set trước khi flush đầu tiên). */
static lv_display_t *s_lvgl_display = NULL;

/* Single draw buffer: LVGL waits for the previous DMA before the next flush. */
static QueueHandle_t dma_end_times;
static int64_t refresh_start_us;
static int32_t next_fullscreen_y;
static bool first_strip;
static struct {
    int64_t refresh_start_us;
    int64_t flush_start_us;
    int64_t flush_total_us;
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
    if (bench.completes_fullscreen) {
        const int64_t elapsed_us = end_us - bench.refresh_start_us;
        ESP_LOGI("LCD_BENCH", "%dx%d full redraw: %.2f ms, %.2f equivalent FPS, flush %.2f ms",
                 (int)lcd.width, (int)lcd.height, elapsed_us / 1000.0,
                 1000000.0 / elapsed_us, bench.flush_total_us / 1000.0);
    }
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
    if (first_strip) {
        bench.refresh_start_us = refresh_start_us;
        bench.flush_total_us = 0;
        first_strip = false;
    }
    if (area->x1 == 0 && width == lcd->width && area->y1 == next_fullscreen_y) {
        next_fullscreen_y = area->y2 + 1;
    } else {
        next_fullscreen_y = -1;
    }
    bench.completes_fullscreen = next_fullscreen_y == lcd->height && lv_display_flush_is_last(display);
    bench.flush_start_us = esp_timer_get_time();
    /*
     * ILI9488 qua SPI chỉ hỗ trợ RGB666 3 byte/pixel (KHÔNG có RGB565).
     * LVGL render ra RGB888 3 byte/pixel với thứ tự byte trong RAM là [B, G, R],
     * trong khi wire ILI9488 cần [R, G, B] (MADCTL BGR bit = 1, như config cũ
     * đã chạy đúng của project) → chỉ hoán vị byte B↔R, KHÔNG cần vòng convert
     * 565→666 như trước.
     *
     * Stride: LVGL có thể chèn padding giữa các hàng. Khi stride != width*3,
     * gói dữ liệu vào buffer liền kề trước khi gửi DMA.
     */
    const uint32_t stride = lv_draw_buf_width_to_stride(width, LV_COLOR_FORMAT_RGB888);
    uint8_t *src = px_map;

    if (stride != (uint32_t)width * 3) {
        for (int32_t y = 0; y < height; y++) {
            memcpy(flush_pack_buf + y * width * 3, px_map + y * stride, width * 3);
        }
        src = flush_pack_buf;
    }

    /* [B,G,R] (LVGL RGB888) → [R,G,B] (wire ILI9488): đổi chỗ byte 0 và byte 2 */
    const uint32_t n = (uint32_t)width * height * 3;
    for (uint32_t i = 0; i < n; i += 3) {
        uint8_t tmp = src[i];
        src[i] = src[i + 2];
        src[i + 2] = tmp;
    }

    /* CASET + RASET. RAMWR (0x2C) do esp_lcd_panel_io_tx_color() tự gửi. */
    lcd_set_address_window(lcd, area->x1, area->y1, area->x2, area->y2);

    /* Queue DMA bất đồng bộ — trả về ngay, CPU tự do render vùng kế tiếp.
       KHÔNG gọi lv_display_flush_ready() ở đây: callback DMA
       (s_color_trans_done_cb) sẽ gọi khi SPI truyền xong. */
    ESP_ERROR_CHECK(esp_lcd_panel_io_tx_color(lcd->io, 0x2C, src, n));
}

lv_display_t *deskmoo_lvgl_display_init(lcd_t *lcd)
{
    lv_display_t *display = lv_display_create(lcd->width, lcd->height);
    configASSERT(display != NULL);
    /* LVGL render RGB888 (3 byte/pixel) — đổi chỗ byte B↔R trong flush rồi gửi
       thẳng qua DMA cho ILI9488 RGB666, không cần vòng convert 565→666. */
    lv_display_set_color_format(display, LV_COLOR_FORMAT_RGB888);
    lv_display_set_buffers(display, draw_buffer, NULL, sizeof(draw_buffer), LV_DISPLAY_RENDER_MODE_PARTIAL);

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
    ESP_LOGI(TAG, "LCD ready for LVGL (ILI9488 RGB666 via esp_lcd DMA)...");

    ESP_ERROR_CHECK(encoder_driver_init());
    ESP_LOGI(TAG, "KY-040 Encoder initialized!");

    // xTaskCreate(deskmoo_lvgl_task, "Deskmoo LVGL Task", 8192, NULL, 4, NULL);
    xTaskCreate(deskmoo_lvgl_task, "Deskmoo LVGL Task", 8192, NULL, 4, NULL);
}
