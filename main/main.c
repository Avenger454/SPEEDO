/* SPEEDO display/demo application. Vehicle acquisition belongs to Gateway. */
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "bsp/esp-bsp.h"
#include "bsp/display.h"
#include "bsp_board_extra.h"
#include "lvgl.h"
#include "ui.h"
#include "esp_timer.h"

/* Default is the validated demo. Local preview or CAN BENCH is explicitly
 * selected; neither performs vehicle acquisition or persistent mileage. */
#ifndef SPEEDO_TELEMETRY_PREVIEW
#define SPEEDO_TELEMETRY_PREVIEW 0
#endif
#ifndef SPEEDO_CAN_BENCH
#define SPEEDO_CAN_BENCH 0
#endif
#if SPEEDO_CAN_BENCH && SPEEDO_TELEMETRY_PREVIEW
#error "Choose one SPEEDO source"
#endif
#if SPEEDO_CAN_BENCH
#include "speedo_can.h"
#if !SPEEDO_CAN_CONTROL_BENCH
static int64_t can_bench_start;
#endif
#elif SPEEDO_TELEMETRY_PREVIEW
#include "speedo_preview.h"
static speedo_preview_t preview;
#endif
#define GAUGE_DEMO_MODE (!SPEEDO_TELEMETRY_PREVIEW && !SPEEDO_CAN_BENCH)

static void gauge_timer(lv_timer_t *timer)
{
    (void)timer;
#if SPEEDO_CAN_BENCH
    const int64_t now = esp_timer_get_time();
    speedo_view_t v = speedo_can_poll(now);
#if SPEEDO_CAN_CONTROL_BENCH
    ui_speedo_set_page(speedo_can_page() ? UI_SPEEDO_PAGE_BOOST : UI_SPEEDO_PAGE_MAIN);
#else
    /* Standalone CAN bench retains the previous automatic page rotation. */
    ui_speedo_set_page(((now-can_bench_start)/30000000)%2 ? UI_SPEEDO_PAGE_BOOST : UI_SPEEDO_PAGE_MAIN);
#endif
    if(v.valid_mask & SPEEDO_VALID(SPEEDO_SPEED_MPH)) ui_speedo_set_speed((float)v.speed_mph);
    if(v.valid_mask & SPEEDO_VALID(SPEEDO_PRESSURE_PSI)) ui_speedo_set_pressure((float)v.pressure_psi);
    ui_speedo_set_distances(v.trip_mi,v.odo_mi);
    ui_speedo_set_preview_state(v.valid_mask);
#elif SPEEDO_TELEMETRY_PREVIEW
    speedo_preview_view_t p = speedo_preview_step(&preview, esp_timer_get_time());
    ui_speedo_set_page(p.boost_page ? UI_SPEEDO_PAGE_BOOST : UI_SPEEDO_PAGE_MAIN);
    if(p.view.valid_mask & SPEEDO_VALID(SPEEDO_SPEED_MPH))
        ui_speedo_set_speed((float)p.view.speed_mph);
    if(p.view.valid_mask & SPEEDO_VALID(SPEEDO_PRESSURE_PSI))
        ui_speedo_set_pressure((float)p.view.pressure_psi);
    ui_speedo_set_distances(p.view.trip_mi, p.view.odo_mi);
    ui_speedo_set_preview_state(p.view.valid_mask);
#else
    // Demo alternates pages every 30 seconds; production always starts MAIN.
    const int64_t demo_ms = esp_timer_get_time() / 1000;
    ui_speedo_set_page((demo_ms / 30000) % 2 ? UI_SPEEDO_PAGE_BOOST : UI_SPEEDO_PAGE_MAIN);
    // Same slow 30-second sweep as the validated TACH, now 0..80 MPH.
    const uint32_t phase_ms = (uint32_t)((esp_timer_get_time() / 1000) % 30000);
    const uint32_t ramp_ms = phase_ms <= 15000 ? phase_ms : 30000 - phase_ms;
    ui_speedo_set_speed(ramp_ms * (80.0f / 15000.0f));
    // Sweep -20 inHg vacuum to +20 PSI boost and back, using gauge PSI input.
    float pressure_scale = -20.0f + ramp_ms * (40.0f / 15000.0f);
    ui_speedo_set_pressure(pressure_scale < 0 ? pressure_scale / 2.03602f : pressure_scale);
    // Display-only examples: never add demo distance to the saved odometer.
    ui_speedo_set_distances(123.4, 4532.0);
#endif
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
#if SPEEDO_CAN_BENCH
    (void)speedo_can_init();
#if !SPEEDO_CAN_CONTROL_BENCH
    can_bench_start=esp_timer_get_time();
#endif
#endif
#if SPEEDO_TELEMETRY_PREVIEW || SPEEDO_CAN_BENCH
    /* No brief valid-looking zero at bench startup. */
    ui_speedo_set_preview_state(0);
#endif
    lv_timer_create(gauge_timer, 10, NULL);

    bsp_display_backlight_off();
    vTaskDelay(pdMS_TO_TICKS(100));
    bsp_display_brightness_set(50);
}
