#pragma once
#include "dash_can.h"
#include "speedo_input.h"
typedef struct {
 speedo_input_t input;
 uint64_t accepted[DASH_KIND_COUNT], malformed, unrelated, duplicates, sequence_jumps, discarded_backlog;
 bool seen[DASH_KIND_COUNT];
 uint8_t last_seq[DASH_KIND_COUNT];
 int64_t last_us[DASH_KIND_COUNT];
} speedo_dash_t;
bool speedo_dash_feed(speedo_dash_t *d,uint32_t id,bool extended,bool remote,
 unsigned dlc,const uint8_t *data,int64_t now);
void speedo_dash_invalidate(speedo_dash_t *d);
