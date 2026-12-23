#include "speedo_preview.h"

speedo_preview_view_t speedo_preview_step(speedo_preview_t *p, int64_t now_us)
{
    if(now_us < 0) return (speedo_preview_view_t){0};
    if(!p->started || now_us < p->last_step_us) {
        *p = (speedo_preview_t){.start_us = now_us, .last_step_us = now_us,
                                .cycle = -1, .started = true};
    }
    const int64_t elapsed = (now_us - p->start_us) / 1000;
    const int64_t cycle = elapsed / 40000;
    const int64_t phase = elapsed % 40000;
    if(p->cycle != cycle) {
        p->cycle = cycle;
        speedo_input_clear(&p->input);
        /* Allow the first eligible tick to feed data. */
        p->last_step_us = now_us >= 50000 ? now_us - 50000 : 0;
    }
    if(phase >= 1000 && phase < 35000 && now_us - p->last_step_us >= 50000) {
        p->last_step_us = now_us;
        double speed = phase < 6000 ? 0.0 :
            phase < 14000 ? (phase - 6000) * (65.1 / 8000.0) : 65.1;
        double pressure = phase < 6000 ? -8.0 :
            phase < 14000 ? -8.0 + (phase - 6000) * (20.0 / 8000.0) : 12.0;
        if(phase < 14000 || phase >= 17000)
            speedo_input_update(&p->input, SPEEDO_SPEED_MPH, speed, true, now_us);
        if(phase < 25000 || phase >= 28000)
            speedo_input_update(&p->input, SPEEDO_PRESSURE_PSI, pressure, true, now_us);
        if(phase < 11000 || phase >= 14000)
            speedo_input_update(&p->input, SPEEDO_TRIP_MI, 123.4, true, now_us);
        speedo_input_update(&p->input, SPEEDO_ODO_MI, 4532.0, true, now_us);
    }
    return (speedo_preview_view_t){
        .view = speedo_input_view(&p->input, now_us),
        .boost_page = phase >= 20000 && phase < 35000
    };
}
