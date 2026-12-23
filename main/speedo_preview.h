#pragma once
#include "speedo_input.h"
/* Explicit local bench fixture, no physical bus. All distances supplied as
 * fixed display examples; never integrate or save them. */
typedef struct {
    speedo_input_t input;
    int64_t start_us, last_step_us, cycle;
    bool started;
} speedo_preview_t;
typedef struct { speedo_view_t view; bool boost_page; } speedo_preview_view_t;
speedo_preview_view_t speedo_preview_step(speedo_preview_t *p, int64_t now_us);
