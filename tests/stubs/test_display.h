#pragma once
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
typedef struct {int unused;} lv_timer_t;
typedef struct {int unused;} lv_display_t;
typedef struct {int lvgl_port_cfg;unsigned buffer_size;bool double_buffer;struct {bool buff_dma,buff_spiram,sw_rotate;} flags;} bsp_display_cfg_t;
#define ESP_LVGL_PORT_INIT_CONFIG() 7
#define BSP_LCD_DRAW_BUFF_SIZE 36000
#define pdMS_TO_TICKS(x) (x)
typedef enum {UI_SPEEDO_PAGE_MAIN,UI_SPEEDO_PAGE_BOOST} ui_speedo_page_t;
static int64_t test_now;
static int test_speed,test_page,test_timer_ms,test_delay,test_brightness,test_ui_calls,test_off_calls;
static float test_pressure;
static double test_trip,test_odo;
static float test_mph_input;
static bsp_display_cfg_t test_cfg;
static unsigned test_preview_mask,test_preview_calls;
static inline int64_t esp_timer_get_time(void){return test_now;}
static inline void ui_speedo_set_page(ui_speedo_page_t p){test_page=p;}
static inline void ui_speedo_set_speed(float v){test_mph_input=v;test_speed=(int)(v+0.5f);}
static inline void ui_speedo_set_pressure(float v){test_pressure=v;}
static inline void ui_speedo_set_distances(double a,double b){test_trip=a;test_odo=b;}
static inline void ui_speedo_set_preview_state(unsigned v){test_preview_mask=v;test_preview_calls++;}
static inline void ui_init(void){test_ui_calls++;}
static inline lv_display_t *bsp_display_start_with_config(const bsp_display_cfg_t *c){test_cfg=*c;return NULL;}
static inline void lv_timer_create(void (*cb)(lv_timer_t *),unsigned ms,void *arg){(void)cb;(void)arg;test_timer_ms=(int)ms;}
static inline void bsp_display_backlight_off(void){test_off_calls++;}
static inline void vTaskDelay(int ms){test_delay=ms;}
static inline void bsp_display_brightness_set(int n){test_brightness=n;}
