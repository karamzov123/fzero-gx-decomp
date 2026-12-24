#ifndef DOLPHIN_PERF_EVENT_H
#define DOLPHIN_PERF_EVENT_H

#include "types.h"
#include "dolphin/gx/GXStruct.h"

/* A measured event of the PERF library: its name, bar type, last sample and bar colour. */
typedef struct PerfEvent {
    u32 unread_event_word;
    s32 type;
    s32 sample;
    GXColor color;
} PerfEvent;

/* One measured interval of a frame: start and end times, and the counters read at both. */
typedef struct PerfEntry {
    u8 id;
    u8 pad01[3];
    u32 start;
    u32 end;
    u32 gpStart;
    u32 gpEnd;
    s32 split;
    u32 firstStart;
    u32 firstGpStart;
    u32 gpStartCacheMissCycles;
    u32 gpEndCacheMissCycles;
    u32 startCacheMissCycles;
    u32 endCacheMissCycles;
    u32 gpStartInstructions;
    u32 gpEndInstructions;
    u32 startInstructions;
    u32 endInstructions;
    u32 cpReq[2];
    u32 tcReq[2];
    u32 cpuRdReq[2];
    u32 cpuWrReq[2];
    u32 dspReq[2];
    u32 ioReq[2];
    u32 viReq[2];
    u32 peReq[2];
    u32 rfReq[2];
    u32 fiReq[2];
    u32 xfWaitIn[2];
    u32 xfWaitOut[2];
    u32 rasBusy[2];
    u32 rasClocks[2];
} PerfEntry;

typedef struct PerfFrame {
    PerfEntry *entries;
    u32 count;
    u32 ticks;
    u32 cacheMissCycles;
} PerfFrame;

extern PerfEvent *perf_events;

#endif
