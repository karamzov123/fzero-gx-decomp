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

extern PerfEvent *perf_events;

#endif
