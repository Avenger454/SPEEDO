#include "speedo_input.h"
#include <math.h>
#include <string.h>

void speedo_input_clear(speedo_input_t *input)
{
    memset(input, 0, sizeof(*input));
}
static bool in_range(speedo_signal_t signal, double value)
{
    /* Representability/bench sanity guards, not vehicle calibrations. */
    static const double min[] = {0, -20, 0, 0};
    static const double max[] = {999, 100, 9999.9, 999999};
    return isfinite(value) && value >= min[signal] && value <= max[signal];
}
bool speedo_input_update(speedo_input_t *input, speedo_signal_t signal,
                         double value, bool valid, int64_t received_us)
{
    if((unsigned)signal >= SPEEDO_SIGNAL_COUNT || received_us < 0) return false;
    speedo_sample_t *s = &input->samples[signal];
    if(s->received && received_us < s->received_us) return false;
    s->received = true;
    s->received_us = received_us;
    s->valid = valid && in_range(signal, value);
    if(s->valid) s->value = value;
    return !valid || s->valid;
}
speedo_view_t speedo_input_view(const speedo_input_t *input, int64_t now_us)
{
    speedo_view_t view = {0};
    double *values[] = {&view.speed_mph, &view.pressure_psi, &view.trip_mi, &view.odo_mi};
    for(unsigned i = 0; i < SPEEDO_SIGNAL_COUNT; ++i) {
        const speedo_sample_t *s = &input->samples[i];
        const int64_t ttl = i < SPEEDO_TRIP_MI ? 500000 : 2000000;
        if(!s->received || !s->valid || now_us < s->received_us ||
           now_us - s->received_us > ttl) continue;
        *values[i] = s->value;
        view.valid_mask |= SPEEDO_VALID(i);
    }
    return view;
}
