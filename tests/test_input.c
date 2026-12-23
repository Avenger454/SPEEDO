#include "speedo_input.h"
#include "speedo_preview.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
static bool has(speedo_view_t view, speedo_signal_t signal)
{
    return (view.valid_mask & SPEEDO_VALID(signal)) != 0;
}
int main(void)
{
    speedo_input_t in = {0};
    assert(speedo_input_view(&in, 0).valid_mask == 0);
    assert(speedo_input_update(&in, SPEEDO_SPEED_MPH, 0, true, 100));
    assert(speedo_input_update(&in, SPEEDO_PRESSURE_PSI, -8.0, true, 200));
    assert(speedo_input_update(&in, SPEEDO_TRIP_MI, 123.4, true, 300));
    assert(speedo_input_update(&in, SPEEDO_ODO_MI, 4532.0, true, 400));
    speedo_view_t v = speedo_input_view(&in, 400);
    assert(v.valid_mask == SPEEDO_ALL_VALID && v.speed_mph == 0 && v.pressure_psi == -8);
    assert(v.trip_mi == 123.4 && v.odo_mi == 4532);
    assert(!has(speedo_input_view(&in, 99), SPEEDO_SPEED_MPH));
    assert(has(speedo_input_view(&in, 500100), SPEEDO_SPEED_MPH));
    v = speedo_input_view(&in, 500101);
    assert(!has(v, SPEEDO_SPEED_MPH) && has(v, SPEEDO_PRESSURE_PSI));
    assert(has(v, SPEEDO_TRIP_MI) && has(v, SPEEDO_ODO_MI));
    assert(!has(speedo_input_view(&in, 2000301), SPEEDO_TRIP_MI));
    assert(has(speedo_input_view(&in, 2000301), SPEEDO_ODO_MI));
    assert(!speedo_input_update(&in, SPEEDO_SPEED_MPH, 90, true, 99));
    assert(!speedo_input_update(&in, SPEEDO_SPEED_MPH, 90, true, -1));
    assert(!speedo_input_update(&in, SPEEDO_SIGNAL_COUNT, 90, true, 1000));
    assert(speedo_input_update(&in, SPEEDO_SPEED_MPH, 65.125, true, 1000));
    assert(speedo_input_view(&in, 1000).speed_mph == 65.125);
    assert(speedo_input_update(&in, SPEEDO_SPEED_MPH, 0, false, 1001));
    assert(!has(speedo_input_view(&in, 1001), SPEEDO_SPEED_MPH));
    assert(!speedo_input_update(&in, SPEEDO_SPEED_MPH, NAN, true, 1002));
    assert(!speedo_input_update(&in, SPEEDO_SPEED_MPH, -1, true, 1003));
    assert(!speedo_input_update(&in, SPEEDO_PRESSURE_PSI, INFINITY, true, 1004));
    assert(!has(speedo_input_view(&in, 1004), SPEEDO_PRESSURE_PSI));
    assert(speedo_input_update(&in, SPEEDO_SPEED_MPH, 0, true, 1005));
    assert(has(speedo_input_view(&in, 1005), SPEEDO_SPEED_MPH));
    speedo_input_clear(&in);
    assert(speedo_input_view(&in, 1005).valid_mask == 0);

    speedo_preview_t p = {0};
    for(int64_t ms=0;ms<=81000;ms+=10) {
        speedo_preview_view_t pview = speedo_preview_step(&p, ms*1000);
        int64_t phase=ms%40000;
        v=pview.view;
        assert(pview.boost_page == (phase>=20000 && phase<35000));
        if(phase==0 || phase==39000) assert(v.valid_mask==0);
        if(phase==2000) assert(v.valid_mask==SPEEDO_ALL_VALID && v.speed_mph==0);
        if(phase==13500) assert(!has(v,SPEEDO_TRIP_MI)&&has(v,SPEEDO_ODO_MI)&&has(v,SPEEDO_SPEED_MPH));
        if(phase==15500) assert(!has(v,SPEEDO_SPEED_MPH)&&has(v,SPEEDO_PRESSURE_PSI));
        if(phase==19000) assert(v.valid_mask==SPEEDO_ALL_VALID && v.speed_mph==65.1);
        if(phase==26000) assert(!has(v,SPEEDO_PRESSURE_PSI)&&has(v,SPEEDO_SPEED_MPH));
        if(phase==29000) assert(v.valid_mask==SPEEDO_ALL_VALID && v.pressure_psi==12.0);
        if(phase==36000) assert(!has(v,SPEEDO_SPEED_MPH)&&!has(v,SPEEDO_PRESSURE_PSI)&&has(v,SPEEDO_ODO_MI));
    }
    /* Resetting a local time base never retains an old observation. */
    assert(speedo_preview_step(&p, 0).view.valid_mask==0);
    puts("PASS normalized inputs: expiry, zero, invalidity, ordering, independent recovery and preview phases");
    return 0;
}
