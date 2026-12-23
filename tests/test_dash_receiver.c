#include <assert.h>
#include <math.h>
#include <stdio.h>
#include "../main/speedo_can.c"
static void feed(dash_values_t v){
 twai_message_t m={.data_length_code=8};uint32_t id;assert(dash_encode(&v,&id,m.data));m.identifier=id;
 assert(fake_tail<64);fake_msgs[fake_tail++]=m;
}
int main(void){
 speedo_dash_t d={0};
 const uint8_t literal[]={1,0x83,0x02,0x8b,0xfe,0x3a,255,0};
 assert(speedo_dash_feed(&d,0x500,false,false,8,literal,100));
 speedo_view_t v=speedo_input_view(&d.input,100);
 assert(v.valid_mask==3&&v.speed_mph==65.1&&v.pressure_psi==-4.54);
 assert(!speedo_dash_feed(&d,0x500,false,false,8,literal,200));
 assert(d.duplicates==1&&d.last_us[0]==100);
 uint8_t m[8];memcpy(m,literal,8);m[6]=0;
 assert(speedo_dash_feed(&d,0x500,false,false,8,m,300)&&d.sequence_jumps==0);
 m[1]=3;assert(!speedo_dash_feed(&d,0x500,false,false,8,m,400));
 m[1]=0x83;m[7]=1;assert(!speedo_dash_feed(&d,0x500,false,false,8,m,400));m[7]=0;
 m[0]=2;assert(!speedo_dash_feed(&d,0x500,false,false,8,m,400));m[0]=1;
 assert(!speedo_dash_feed(&d,0x500,true,false,8,m,400));
 assert(!speedo_dash_feed(&d,0x500,false,true,8,m,400));
 assert(!speedo_dash_feed(&d,0x500,false,false,7,m,400));
 assert(!speedo_dash_feed(&d,0x600,false,false,8,m,400));
 assert(d.malformed==6&&d.unrelated==1&&d.accepted[0]==2);
 const uint8_t invalid_speed[]={1,0x82,0,0,0xff,0x9c,1,0};
 assert(speedo_dash_feed(&d,0x500,false,false,8,invalid_speed,500));
 v=speedo_input_view(&d.input,500);assert(v.valid_mask==2&&v.pressure_psi==-1);
 assert(speedo_input_view(&d.input,500501).valid_mask==0);
 fake_fail_init=true;assert(!speedo_can_init());assert(!speedo_can_poll(0).valid_mask);
 fake_fail_init=false;assert(speedo_can_init());speedo_can_poll(1000);
 dash_values_t dyn={.kind=DASH_DYNAMICS,.flags=0x83,.speed=651,.pressure=-454};
 dash_values_t trip={.kind=DASH_TRIP_A,.flags=0x81,.distance=1234};
 dash_values_t odo={.kind=DASH_ODOMETER,.flags=0x81,.distance=45320};
 feed(dyn);feed(trip);feed(odo);v=speedo_can_poll(11000);
 assert(v.valid_mask==SPEEDO_ALL_VALID&&v.trip_mi==123.4&&v.odo_mi==4532);
 dyn.seq++;feed(dyn);v=speedo_can_poll(300000);assert(v.valid_mask==0&&fake_flush==2);
 dyn.seq++;feed(dyn);v=speedo_can_poll(310000);assert(v.valid_mask==3);
 fake_status.rx_missed_count++;feed(dyn);v=speedo_can_poll(320000);assert(v.valid_mask==0&&fake_flush==3);
 dyn.seq++;feed(dyn);assert(speedo_can_poll(330000).valid_mask==3);
 fake_status.state=0;assert(speedo_can_poll(340000).valid_mask==0);
 fake_status.state=TWAI_STATE_RUNNING;feed(dyn);assert(speedo_can_poll(350000).valid_mask==0);
 dyn.seq++;feed(dyn);assert(speedo_can_poll(360000).valid_mask==3);
 puts("PASS dashboard adapter/receiver: literal frame decode, invalidity, duplicate/wrap, expiry, queue loss and listen-only pins (fake TWAI)");
 return 0;
}
