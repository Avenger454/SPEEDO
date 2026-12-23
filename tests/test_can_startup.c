#include <assert.h>
#include <stdio.h>
#define SPEEDO_CAN_BENCH 1
#include "../main/main.c"
static unsigned init_calls;
#if SPEEDO_CAN_CONTROL_BENCH
static unsigned current_page;
unsigned speedo_can_page(void){return current_page;}
#endif
static speedo_view_t bench_view;
bool speedo_can_init(void){init_calls++;return true;}
speedo_view_t speedo_can_poll(int64_t now){(void)now;return bench_view;}
int main(void){
 app_main();assert(init_calls==1&&test_preview_calls==1&&test_preview_mask==0);
 assert(test_cfg.double_buffer&&test_timer_ms==10&&test_brightness==50);
 bench_view=(speedo_view_t){.speed_mph=65.1,.pressure_psi=-4.54,.trip_mi=123.4,.odo_mi=4532,.valid_mask=SPEEDO_ALL_VALID};
 test_now=1000;gauge_timer(NULL);
 assert(test_speed==65&&test_page==UI_SPEEDO_PAGE_MAIN&&test_preview_mask==SPEEDO_ALL_VALID);
 assert(test_trip==123.4&&test_odo==4532);
 test_now=30000000;gauge_timer(NULL);
#if SPEEDO_CAN_CONTROL_BENCH
 assert(test_page==UI_SPEEDO_PAGE_MAIN);
 current_page=1;gauge_timer(NULL);
#endif
 assert(test_page==UI_SPEEDO_PAGE_BOOST&&test_pressure==(float)-4.54);
 bench_view.valid_mask=0;test_now+=10000;gauge_timer(NULL);
 assert(test_preview_mask==0);
 puts("PASS CAN bench app startup and page/validity dispatch (fake BSP/receiver)");
 return 0;
}
