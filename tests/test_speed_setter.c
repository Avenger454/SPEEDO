/* Compile the actual renderer setter against fake label/needle calls. */
#include <assert.h>
#include <math.h>
#include <stdarg.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
typedef struct {int unused;} lv_obj_t;
typedef enum {UI_SPEEDO_PAGE_MAIN,UI_SPEEDO_PAGE_BOOST} ui_speedo_page_t;
static lv_obj_t label,needle;
static lv_obj_t *ui_label_mph_value=&label,*ui_rpm_arc=&needle;
static float current_mph,angle;
static int last_speed=-1,digits,label_updates,center_calls,needle_calls;
static ui_speedo_page_t active_page;
static void lv_label_set_text_fmt(lv_obj_t *obj,const char *fmt,...){
 assert(obj==&label);(void)fmt;va_list args;va_start(args,fmt);digits=va_arg(args,int);va_end(args);label_updates++;
}
static void lv_obj_center(lv_obj_t *obj){assert(obj==&label);center_calls++;}
static void set_needle_angle(float value){angle=value;needle_calls++;}
#include "speed_setter_under_test.h"
static void near(float actual,float expected){assert(fabsf(actual-expected)<0.0001f);}
int main(void){
 ui_speedo_set_speed(10);assert(digits==10&&label_updates==1&&center_calls==1);near(angle,180);
 ui_speedo_set_speed(10.1f);assert(digits==10&&label_updates==1&&needle_calls==2);near(angle,180.3f);
 ui_speedo_set_speed(10.4f);assert(digits==10&&label_updates==1);near(angle,181.2f);
 ui_speedo_set_speed(10.6f);assert(digits==11&&label_updates==2&&center_calls==2);near(angle,181.8f);
 ui_speedo_set_speed(80);near(angle,390);ui_speedo_set_speed(90.2f);assert(digits==90);near(angle,390);
 ui_speedo_set_speed(1200);assert(digits==999);near(angle,390);
 ui_speedo_set_speed(-1);assert(digits==0);near(angle,150);
 ui_speedo_set_speed(NAN);assert(digits==0);near(angle,150);
 ui_speedo_set_speed(INFINITY);assert(digits==0);near(angle,150);
 active_page=UI_SPEEDO_PAGE_BOOST;int count=needle_calls;
 ui_speedo_set_speed(42.25f);assert(digits==42&&needle_calls==count);near(current_mph,42.25f);
 active_page=UI_SPEEDO_PAGE_MAIN;last_speed=-1;ui_speedo_set_speed(current_mph);near(angle,276.75f);assert(digits==42);
 ui_label_mph_value=NULL;count=needle_calls;ui_speedo_set_speed(12.25f);near(current_mph,12.25f);assert(needle_calls==count);
 puts("PASS actual speed setter: fractional motion, integer digits, clamps and page restoration (fake LVGL)");return 0;
}
