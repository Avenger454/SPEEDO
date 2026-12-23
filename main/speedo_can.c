#include "speedo_can.h"
#include "speedo_dash.h"
#include "driver/twai.h"
#include "esp_log.h"
#if SPEEDO_CAN_CONTROL_BENCH
#include "dash_page_can.h"
static unsigned remote_page;
unsigned speedo_can_page(void){return remote_page;}
#endif
static const char *TAG="speedo_can";
static speedo_dash_t rx;
static bool ready,need_flush;
static uint32_t missed,overrun;
static int64_t last_poll,last_log;
bool speedo_can_init(void){
 twai_general_config_t g=TWAI_GENERAL_CONFIG_DEFAULT(SPEEDO_CAN_TX_GPIO,SPEEDO_CAN_RX_GPIO,TWAI_MODE_LISTEN_ONLY);
 g.tx_queue_len=0;g.rx_queue_len=64;
 twai_timing_config_t t=TWAI_TIMING_CONFIG_500KBITS();
 twai_filter_config_t f=TWAI_FILTER_CONFIG_ACCEPT_ALL();
 esp_err_t e=twai_driver_install(&g,&t,&f);
 if(e==ESP_OK){
  e=twai_start();
  if(e!=ESP_OK)twai_driver_uninstall();
 }
 ready=e==ESP_OK;need_flush=ready;
 ESP_LOGI(TAG,"BENCH CAN listen-only 500 kbps TXD GPIO%d RXD GPIO%d: %s",SPEEDO_CAN_TX_GPIO,SPEEDO_CAN_RX_GPIO,esp_err_to_name(e));
 return ready;
}
speedo_view_t speedo_can_poll(int64_t now){
 if(!ready)return (speedo_view_t){0};
 twai_status_info_t s;
 if(twai_get_status_info(&s)!=ESP_OK||s.state!=TWAI_STATE_RUNNING){
  speedo_dash_invalidate(&rx);need_flush=true;
#if SPEEDO_CAN_CONTROL_BENCH
  remote_page=DASH_PAGE_ROAD;
#endif
  return (speedo_view_t){0};
 }
 if(need_flush||(last_poll&&now-last_poll>250000)||s.rx_missed_count!=missed||
    s.rx_overrun_count!=overrun||s.msgs_to_rx>32){
  /* No arrival timestamp in legacy driver: discard old queue rather than
   * making delayed records appear fresh after a scheduler stall/overflow. */
  need_flush=twai_clear_receive_queue()!=ESP_OK;
  speedo_dash_invalidate(&rx);
#if SPEEDO_CAN_CONTROL_BENCH
  remote_page=DASH_PAGE_ROAD;
#endif
  missed=s.rx_missed_count;overrun=s.rx_overrun_count;last_poll=now;
  return (speedo_view_t){0};
 }
 last_poll=now;
 twai_message_t m;
 for(unsigned i=0;i<32&&twai_receive(&m,0)==ESP_OK;i++){
#if SPEEDO_CAN_CONTROL_BENCH
  if(m.identifier==DASH_PAGE_CMD_ID){
   unsigned page;
   if(dash_page_decode(m.identifier,m.extd,m.rtr,m.data_length_code,m.data,&page)){
    if(remote_page!=page) ESP_LOGI(TAG,"BENCH page applied=%u seq=%u",page,(unsigned)m.data[6]);
    remote_page=page;
   }
   continue;
  }
#endif
  speedo_dash_feed(&rx,m.identifier,m.extd,m.rtr,m.data_length_code,m.data,now);
 }
 speedo_view_t v=speedo_input_view(&rx.input,now);
 if(now-last_log>=5000000){
  last_log=now;
  ESP_LOGI(TAG,"BENCH valid=0x%X dyn=%llu trip=%llu odo=%llu bad=%llu ignored=%llu dup=%llu jumps=%llu flush=%llu",
   v.valid_mask,(unsigned long long)rx.accepted[0],(unsigned long long)rx.accepted[1],(unsigned long long)rx.accepted[2],
   (unsigned long long)rx.malformed,(unsigned long long)rx.unrelated,(unsigned long long)rx.duplicates,
   (unsigned long long)rx.sequence_jumps,(unsigned long long)rx.discarded_backlog);
 }
 return v;
}
