#include <assert.h>
#include <math.h>
#include <stdio.h>
#include "../main/main.c"
#include "baseline_demo.c"
int main(void){
 app_main();
 assert(test_cfg.lvgl_port_cfg==7&&test_cfg.buffer_size==36000&&test_cfg.double_buffer);
 assert(test_cfg.flags.buff_dma&&!test_cfg.flags.buff_spiram&&!test_cfg.flags.sw_rotate);
 assert(test_ui_calls==1&&test_timer_ms==10&&test_off_calls==1&&test_delay==100&&test_brightness==50);
 /* Compare every millisecond through both page cycles and rollover. */
 for(unsigned ms=0;ms<=120000;ms++){
 test_now=(int64_t)ms*1000;gauge_timer(NULL);
 int mph=test_speed,page=test_page;float fractional_mph=test_mph_input;float pressure=test_pressure;double trip=test_trip,odo=test_odo;
 /* New input preserves fractional MPH; old digits/pages/pressure remain identical. */
 unsigned phase=ms%30000u;unsigned ramp=phase<=15000u?phase:30000u-phase;
 assert(fabsf(fractional_mph-ramp*(80.0f/15000.0f))<0.00001f);
 baseline_timer(NULL);
 assert(mph==test_speed&&page==test_page&&pressure==test_pressure&&trip==test_trip&&odo==test_odo);
 }
 test_now=0;gauge_timer(NULL);assert(test_speed==0&&test_page==UI_SPEEDO_PAGE_MAIN);
 assert(fabs(test_pressure-(-20.0f/2.03602f))<0.00001&&test_trip==123.4&&test_odo==4532.0);
 test_now=15000000;gauge_timer(NULL);assert(test_speed==80&&test_pressure==20);
 test_now=30000000;gauge_timer(NULL);assert(test_speed==0&&test_page==UI_SPEEDO_PAGE_BOOST);
 test_now=60000000;gauge_timer(NULL);assert(test_page==UI_SPEEDO_PAGE_MAIN);
 puts("PASS demo baseline comparison (120001 timestamps) and display startup contract; fake BSP/LVGL only");
 return 0;
}
