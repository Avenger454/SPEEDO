#include "speedo_dash.h"
void speedo_dash_invalidate(speedo_dash_t *d){
 speedo_input_clear(&d->input);
 memset(d->seen,0,sizeof(d->seen));
 d->discarded_backlog++;
}
bool speedo_dash_feed(speedo_dash_t *d,uint32_t id,bool extended,bool remote,
 unsigned dlc,const uint8_t *data,int64_t now){
 dash_kind_t k;
 if(!dash_kind_for_id(id,&k)){d->unrelated++;return false;}
 dash_values_t v;
 if(now<0||!dash_decode(id,extended,remote,dlc,data,&v)){d->malformed++;return false;}
 if(d->seen[k]){
  if(now<d->last_us[k]){d->malformed++;return false;}
  int64_t ttl=k==DASH_DYNAMICS?500000:2000000;
  if(now-d->last_us[k]<=ttl){
   if(v.seq==d->last_seq[k]){d->duplicates++;return false;}
   if(v.seq!=(uint8_t)(d->last_seq[k]+1u))d->sequence_jumps++;
  }
 }
 d->seen[k]=true;d->last_seq[k]=v.seq;d->last_us[k]=now;d->accepted[k]++;
 if(k==DASH_DYNAMICS){
  speedo_input_update(&d->input,SPEEDO_SPEED_MPH,v.speed/10.0,(v.flags&DASH_VALID_FIRST)!=0,now);
  speedo_input_update(&d->input,SPEEDO_PRESSURE_PSI,v.pressure/100.0,(v.flags&DASH_VALID_SECOND)!=0,now);
 }else speedo_input_update(&d->input,k==DASH_TRIP_A?SPEEDO_TRIP_MI:SPEEDO_ODO_MI,
  v.distance/10.0,(v.flags&DASH_VALID_FIRST)!=0,now);
 return true;
}
