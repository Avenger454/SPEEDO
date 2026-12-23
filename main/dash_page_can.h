#pragma once
/* Dedicated 500 kbps dashboard bus; isolated BENCH page selection only.
 * Shared byte-for-byte between DashControl_S3 and SPEEDO. */
#include <stdbool.h>
#include <stdint.h>
#define DASH_PAGE_CMD_ID 0x510u
#define DASH_PAGE_CMD_VERSION 1u
#define DASH_PAGE_CMD_BENCH 0x80u
#define DASH_PAGE_TARGET_SPEEDO 1u
#define DASH_PAGE_ROAD 0u
#define DASH_PAGE_BOOST 1u
static inline bool dash_page_encode(unsigned page, uint8_t seq, uint8_t d[8])
{
    if (!d || page > DASH_PAGE_BOOST) return false;
    d[0]=DASH_PAGE_CMD_VERSION; d[1]=DASH_PAGE_CMD_BENCH;
    d[2]=DASH_PAGE_TARGET_SPEEDO; d[3]=(uint8_t)page;
    d[4]=0; d[5]=0; d[6]=seq; d[7]=0;
    return true;
}
static inline bool dash_page_decode(uint32_t id, bool ext, bool rtr,
                                   unsigned dlc, const uint8_t *d,
                                   unsigned *page)
{
    if (!d || !page || id!=DASH_PAGE_CMD_ID || ext || rtr || dlc!=8 ||
        d[0]!=DASH_PAGE_CMD_VERSION || d[1]!=DASH_PAGE_CMD_BENCH ||
        d[2]!=DASH_PAGE_TARGET_SPEEDO || d[3]>DASH_PAGE_BOOST ||
        d[4] || d[5] || d[7]) return false;
    *page=d[3];
    return true;
}
