#pragma once
#include "speedo_input.h"
#include <stdbool.h>
/* ESP32-P4 XC expansion header, old SPEEDO mapping. Listen-only bench. */
#define SPEEDO_CAN_TX_GPIO 5
#define SPEEDO_CAN_RX_GPIO 4
bool speedo_can_init(void);
speedo_view_t speedo_can_poll(int64_t now);

#if SPEEDO_CAN_CONTROL_BENCH
unsigned speedo_can_page(void);
#endif
