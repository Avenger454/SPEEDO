#pragma once
#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
typedef int esp_err_t;
#define ESP_OK 0
#define ESP_FAIL 1
#define TWAI_MODE_LISTEN_ONLY 0
#define TWAI_STATE_RUNNING 1
typedef struct {int tx_io,rx_io,mode,tx_queue_len,rx_queue_len;} twai_general_config_t;
typedef struct {int unused;} twai_timing_config_t;
typedef struct {int unused;} twai_filter_config_t;
typedef struct {uint32_t identifier;unsigned extd,rtr;uint8_t data_length_code,data[8];} twai_message_t;
typedef struct {int state;uint32_t msgs_to_rx,rx_missed_count,rx_overrun_count;} twai_status_info_t;
#define TWAI_GENERAL_CONFIG_DEFAULT(a,b,c) ((twai_general_config_t){.tx_io=(a),.rx_io=(b),.mode=(c)})
#define TWAI_TIMING_CONFIG_500KBITS() {0}
#define TWAI_FILTER_CONFIG_ACCEPT_ALL() {0}
static bool fake_started,fake_fail_clear,fake_fail_init;
static twai_status_info_t fake_status={.state=TWAI_STATE_RUNNING};
static twai_message_t fake_msgs[64];
static unsigned fake_head,fake_tail,fake_flush;
static inline const char *esp_err_to_name(esp_err_t e){return e?"ERR":"OK";}
static inline esp_err_t twai_driver_install(const twai_general_config_t*g,const twai_timing_config_t*t,const twai_filter_config_t*f){
 (void)t;(void)f;assert(g->mode==TWAI_MODE_LISTEN_ONLY&&g->tx_queue_len==0&&g->rx_queue_len==64&&g->tx_io==5&&g->rx_io==4);
 return fake_fail_init?ESP_FAIL:ESP_OK;
}
static inline esp_err_t twai_start(void){fake_started=true;return ESP_OK;}
static inline esp_err_t twai_driver_uninstall(void){fake_started=false;return ESP_OK;}
static inline esp_err_t twai_get_status_info(twai_status_info_t*s){*s=fake_status;s->msgs_to_rx=fake_tail-fake_head;return fake_started?ESP_OK:ESP_FAIL;}
static inline esp_err_t twai_clear_receive_queue(void){fake_flush++;if(fake_fail_clear)return ESP_FAIL;fake_tail=fake_head=0;return ESP_OK;}
static inline esp_err_t twai_receive(twai_message_t*m,int ticks){(void)ticks;if(fake_head==fake_tail)return ESP_FAIL;*m=fake_msgs[fake_head++];return ESP_OK;}
