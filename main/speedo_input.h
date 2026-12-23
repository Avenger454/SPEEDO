#pragma once
#include <stdbool.h>
#include <stdint.h>

/* Transport-independent normalized display data only. No ECU decoding,
 * mileage accumulation, persistence, CAN IDs or sender authorization. */
typedef enum {
    SPEEDO_SPEED_MPH, SPEEDO_PRESSURE_PSI, SPEEDO_TRIP_MI, SPEEDO_ODO_MI,
    SPEEDO_SIGNAL_COUNT
} speedo_signal_t;
#define SPEEDO_VALID(signal) (1u << (signal))
#define SPEEDO_ALL_VALID ((1u << SPEEDO_SIGNAL_COUNT) - 1u)
typedef struct {
    double value;
    int64_t received_us;
    bool received, valid;
} speedo_sample_t;
typedef struct { speedo_sample_t samples[SPEEDO_SIGNAL_COUNT]; } speedo_input_t;
typedef struct {
    double speed_mph, pressure_psi, trip_mi, odo_mi;
    unsigned valid_mask;
} speedo_view_t;
void speedo_input_clear(speedo_input_t *input);
/* Local monotonic arrival time, not sender uptime. Explicit invalidation
 * supersedes older samples; rejected out-of-order input does not refresh. */
bool speedo_input_update(speedo_input_t *input, speedo_signal_t signal,
                         double value, bool valid, int64_t received_us);
speedo_view_t speedo_input_view(const speedo_input_t *input, int64_t now_us);
