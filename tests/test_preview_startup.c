/* Real app entry point and LVGL callback with fake BSP/UI. */
#include <assert.h>
#include <stdio.h>
#define SPEEDO_TELEMETRY_PREVIEW 1
#include "../main/main.c"
int main(void)
{
    app_main();
    assert(test_preview_calls == 1 && test_preview_mask == 0);
    assert(test_cfg.double_buffer && test_cfg.flags.buff_dma && test_timer_ms == 10);
    assert(test_brightness==50);
    for(int64_t ms=0;ms<=40000;ms+=10) {
        test_now=ms*1000;gauge_timer(NULL);
        if(ms==2000) assert(test_preview_mask==SPEEDO_ALL_VALID && test_speed==0);
        if(ms==15500) assert(!(test_preview_mask&SPEEDO_VALID(SPEEDO_SPEED_MPH)));
        if(ms==19000) assert(test_preview_mask==SPEEDO_ALL_VALID && test_speed==65);
        if(ms==26000) assert(test_page==UI_SPEEDO_PAGE_BOOST && test_speed==65 && !(test_preview_mask&SPEEDO_VALID(SPEEDO_PRESSURE_PSI)));
        if(ms==29000) assert(test_page==UI_SPEEDO_PAGE_BOOST && test_pressure==12);
        if(ms==39000) assert(test_preview_mask==0);
    }
    puts("PASS opt-in preview startup and callback integration (fake display)");
    return 0;
}
