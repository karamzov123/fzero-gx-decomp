#ifndef DOLPHIN_PERF_EVENT_H
#define DOLPHIN_PERF_EVENT_H

#include "types.h"
#include "dolphin/gx/GXStruct.h"

/* A measured event of the PERF library: its name, bar type, last sample and bar colour. */
typedef struct PerfEvent {
    u32 unk00;
    s32 unk04;
    s32 unk08;
    GXColor unk0C;
} PerfEvent;

extern PerfEvent *lbl_801A6C48;

#endif
