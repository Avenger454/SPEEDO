/* Extract the actual visibility routine; fake LVGL records flags and labels.
 * This does NOT assert physical pixel layout or real font rendering. */
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "speedo_input.h"
typedef struct {bool hidden;char text[96];} lv_obj_t;
typedef enum {UI_SPEEDO_PAGE_MAIN,UI_SPEEDO_PAGE_BOOST} ui_speedo_page_t;
static lv_obj_t screen, main_speed, main_needle, boost_speed, boost_needle, trip, odo, status_label;
static lv_obj_t *ui_Screen1=&screen, *ui_label_mph_value=&main_speed, *ui_rpm_arc=&main_needle, *trip_label=&trip,*ui_label_odometer_value=&odo;
static lv_obj_t *preview_status;
static unsigned preview_last_mask, flag_calls, labels;
static ui_speedo_page_t active_page,preview_last_page;
static int lv_font_montserrat_20;
enum {LV_OPA_COVER,LV_OBJ_FLAG_CLICKABLE,LV_OBJ_FLAG_HIDDEN,LV_ALIGN_TOP_MID};
static lv_obj_t *lv_label_create(lv_obj_t *p){assert(p==&screen);return &status_label;}
static void lv_obj_set_style_text_font(lv_obj_t *p,int *font,int s){(void)p;(void)font;(void)s;}
static void lv_obj_set_style_text_color(lv_obj_t *p,int c,int s){(void)p;(void)c;(void)s;}
static void lv_obj_set_style_bg_color(lv_obj_t *p,int c,int s){(void)p;(void)c;(void)s;}
static void lv_obj_set_style_bg_opa(lv_obj_t *p,int c,int s){(void)p;(void)c;(void)s;}
static int lv_color_black(void){return 0;}
static int lv_color_hex(int v){return v;}
static void lv_obj_clear_flag(lv_obj_t *p,int f){if(f==LV_OBJ_FLAG_HIDDEN){p->hidden=false;flag_calls++;}}
static void lv_obj_add_flag(lv_obj_t *p,int f){assert(f==LV_OBJ_FLAG_HIDDEN);p->hidden=true;flag_calls++;}
static void lv_label_set_text(lv_obj_t *p,const char *v){snprintf(p->text,sizeof(p->text),"%s",v);labels++;}
static void lv_obj_align(lv_obj_t *p,int a,int x,int y){(void)p;(void)a;(void)x;(void)y;}
#include "preview_visibility_under_test.h"
int main(void)
{
    ui_speedo_set_preview_state(0);
    assert(main_speed.hidden && main_needle.hidden && trip.hidden && odo.hidden);
    assert(strstr(status_label.text,"NO SPEED")&&strstr(status_label.text,"NO TRIP")&&strstr(status_label.text,"NO ODO"));
    unsigned old=flag_calls;
    ui_speedo_set_preview_state(0);assert(flag_calls==old && labels==1);
    ui_speedo_set_preview_state(SPEEDO_ALL_VALID);
    assert(!main_speed.hidden&&!main_needle.hidden&&!trip.hidden&&!odo.hidden && !strcmp(status_label.text,"BENCH"));
    ui_speedo_set_preview_state(SPEEDO_ALL_VALID&~SPEEDO_VALID(SPEEDO_TRIP_MI));
    assert(trip.hidden&&!odo.hidden&&!main_needle.hidden);
    active_page=UI_SPEEDO_PAGE_BOOST;ui_label_mph_value=&boost_speed;ui_rpm_arc=&boost_needle;trip_label=ui_label_odometer_value=NULL;
    ui_speedo_set_preview_state(SPEEDO_VALID(SPEEDO_PRESSURE_PSI));
    assert(boost_speed.hidden&&!boost_needle.hidden&&strstr(status_label.text,"NO SPEED"));
    ui_speedo_set_preview_state(SPEEDO_VALID(SPEEDO_SPEED_MPH));
    assert(!boost_speed.hidden&&boost_needle.hidden&&strstr(status_label.text,"NO BOOST"));
    ui_speedo_set_preview_state(SPEEDO_ALL_VALID);assert(!boost_speed.hidden&&!boost_needle.hidden);
    active_page=UI_SPEEDO_PAGE_MAIN;ui_label_mph_value=&main_speed;ui_rpm_arc=&main_needle;trip_label=&trip;ui_label_odometer_value=&odo;
    ui_speedo_set_preview_state(SPEEDO_ALL_VALID);
    assert(!trip.hidden&&!odo.hidden&&!main_needle.hidden&&!main_speed.hidden);
    puts("PASS actual preview visibility: independent stale masks, page restoration, cached flags (fake LVGL)");
    return 0;
}
