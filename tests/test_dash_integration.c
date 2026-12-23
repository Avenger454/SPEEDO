#include "speedo_dash.h"
#include "dash_profile.h"
#include "dash_source.h"
#include <assert.h>
#include <stdio.h>
static void send_value(speedo_dash_t*d,dash_values_t v,int64_t now){
 uint32_t id;uint8_t data[8];
 assert(dash_encode(&v,&id,data));
 assert(speedo_dash_feed(d,id,false,false,8,data,now));
}
int main(void){
 speedo_dash_t speedo={0};
 uint8_t data[8];uint32_t id;
 uint8_t seq[3]={0};
 for(unsigned ms=0;ms<=10000;ms+=100){
  for(unsigned slot=0;slot<DASH_PROFILE_SLOTS;slot++){
   unsigned k=slot<4?0:slot==4?1:2;
   if(dashboard_fixture(DRIVE_DROPOUT,slot,ms,seq[k],&id,data)){
    assert(speedo_dash_feed(&speedo,id,false,false,8,data,(int64_t)ms*1000));
    seq[k]++;
   }
  }
  speedo_view_t v=speedo_input_view(&speedo.input,(int64_t)ms*1000);
  if(ms==1000||ms==10000)assert(v.valid_mask==15&&v.speed_mph==65.1&&v.trip_mi==123.4);
  if(ms==4000)assert(v.valid_mask==14&&v.pressure_psi==-4.54);
  if(ms==7000)assert(v.valid_mask==12);
 }
 speedo_dash_invalidate(&speedo);
 drive_sample_t s=drive_sample(DRIVE_CRUISE,0);
 for(unsigned slot=0;slot<TUNE_DRIVE_SLOTS;slot++)if(drive_frame(DRIVE_CRUISE,slot,0,&s,&id,data))
  telemetry_feed(2,id,false,false,8,data,100);
 send_value(&speedo,dash_source_dynamics(telemetry_get(2),100),100);
 send_value(&speedo,dash_source_distance(DASH_TRIP_A,true,198593050),100);
 send_value(&speedo,dash_source_distance(DASH_ODOMETER,true,7293547008ull),100);
 speedo_view_t v=speedo_input_view(&speedo.input,100);
 assert(v.valid_mask==15&&v.speed_mph==65.1&&v.pressure_psi==-4.54&&v.trip_mi==123.4);
 dash_values_t stale=dash_source_dynamics(telemetry_get(2),500101);stale.seq=1;
 send_value(&speedo,stale,500101);
 v=speedo_input_view(&speedo.input,500101);assert(v.valid_mask==12);
 puts("PASS end-to-end host integration: simulator DASH -> SPEEDO; simulator MS3 -> Gateway CAN2 decoder -> DASH -> SPEEDO");
 return 0;
}
