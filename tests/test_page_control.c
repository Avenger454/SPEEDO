#include <stdio.h>
#include <assert.h>
#define SPEEDO_CAN_CONTROL_BENCH 1
#include "../main/speedo_can.c"
static void push(unsigned id,const uint8_t *d,unsigned dlc,bool ext,bool rtr){
 twai_message_t m={.identifier=id,.data_length_code=dlc,.extd=ext,.rtr=rtr};
 memcpy(m.data,d,8);fake_msgs[fake_tail++]=m;
}
int main(void){
 assert(speedo_can_init()&&speedo_can_page()==0);
 speedo_can_poll(1000);
 uint8_t d[8];assert(dash_page_encode(DASH_PAGE_BOOST,0,d));
 push(0x510,d,8,false,false);speedo_can_poll(2000);assert(speedo_can_page()==1);
 /* Reject wrong ID, type, length, version, marker, target, value, reserves. */
 assert(dash_page_encode(DASH_PAGE_ROAD,1,d));
 push(0x511,d,8,false,false);push(0x510,d,8,true,false);
 push(0x510,d,8,false,true);push(0x510,d,7,false,false);
 for(unsigned i=0;i<8;i++){if(i==6)continue;uint8_t old=d[i];d[i]=0xff;push(0x510,d,8,false,false);d[i]=old;}
 speedo_can_poll(3000);assert(speedo_can_page()==1);
 push(0x510,d,8,false,false);speedo_can_poll(4000);assert(speedo_can_page()==0);
 /* Telemetry and control remain independent. */
 dash_values_t v={.kind=DASH_DYNAMICS,.flags=DASH_FLAG_BENCH|DASH_VALID_FIRST|DASH_VALID_SECOND,.speed=651,.pressure=-454};
 uint32_t id;assert(dash_encode(&v,&id,d));push(id,d,8,false,false);
 assert(dash_page_encode(1,2,d));push(0x510,d,8,false,false);
 speedo_view_t view=speedo_can_poll(5000);assert(speedo_can_page()==1&&view.speed_mph==65.1);
 /* Overflow/backlog discards command & returns to ROAD. */
 fake_status.rx_overrun_count++;push(0x510,d,8,false,false);
 speedo_can_poll(6000);assert(speedo_can_page()==0);
 push(0x510,d,8,false,false);speedo_can_poll(7000);assert(speedo_can_page()==1);
 fake_status.state=0;speedo_can_poll(8000);assert(speedo_can_page()==0);
 puts("PASS page receiver valid/invalid commands, independent telemetry, queue and fault reset (fake TWAI)");
}
