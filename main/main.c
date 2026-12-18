/* SPEEDO display/demo application. Vehicle acquisition belongs to Gateway. */
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "bsp/esp-bsp.h"
#include "bsp/display.h"
#include "bsp_board_extra.h"
#include "lvgl.h"
#include "ui.h"
#include "esp_timer.h"

/* Demo remains the only implemented source. No peripheral acquisition or
 * persistent mileage is initialized. Add a reviewed Gateway receiver separately. */
#define GAUGE_DEMO_MODE 1
#if GAUGE_DEMO_MODE != 1
#error "Live Gateway input is not implemented in this cleanup branch"
#endif

static void gauge_timer(lv_timer_t *timer)
{
    (void)timer;
    // Demo alternates pages every 30 seconds; production always starts MAIN.
    const int64_t demo_ms = esp_timer_get_time() / 1000;
    ui_speedo_set_page((demo_ms / 30000) % 2 ? UI_SPEEDO_PAGE_BOOST : UI_SPEEDO_PAGE_MAIN);
    // Same slow 30-second sweep as the validated TACH, now 0..80 MPH.
    const uint32_t phase_ms = (uint32_t)((esp_timer_get_time() / 1000) % 30000);
    const uint32_t ramp_ms = phase_ms <= 15000 ? phase_ms : 30000 - phase_ms;
    ui_speedo_set_speed((int)(ramp_ms * (80.0f / 15000.0f) + 0.5f));
    // Sweep -20 inHg vacuum to +20 PSI boost and back, using gauge PSI input.
    float pressure_scale = -20.0f + ramp_ms * (40.0f / 15000.0f);
    ui_speedo_set_pressure(pressure_scale < 0 ? pressure_scale / 2.03602f : pressure_scale);
    // Display-only examples: never add demo distance to the saved odometer.
    ui_speedo_set_distances(123.4, 4532.0);
}

void app_main(void)
{
    bsp_display_cfg_t cfg = {
        .lvgl_port_cfg = ESP_LVGL_PORT_INIT_CONFIG(),
        .buffer_size = BSP_LCD_DRAW_BUFF_SIZE,
        .double_buffer = true,
        .flags = {
            .buff_dma = true,
            .buff_spiram = false,
            .sw_rotate = false,
        }
    };
    (void)bsp_display_start_with_config(&cfg);

    ui_init();
    lv_timer_create(gauge_timer, 10, NULL);

    bsp_display_backlight_off();
    vTaskDelay(pdMS_TO_TICKS(100));
    bsp_display_brightness_set(50);
}
