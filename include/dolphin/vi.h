#ifndef DOLPHIN_VI_H
#define DOLPHIN_VI_H

/* Dolphin SDK Video Interface (VI) public API. */
#include "types.h"
#include "dolphin/types.h"

/* VIGetTvFormat results */
#define VI_NTSC 0
#define VI_PAL 1
#define VI_MPAL 2
#define VI_DEBUG 3
#define VI_DEBUG_PAL 4
#define VI_EURGB60 5
#define VI_GCA 6

typedef void (*VIRetraceCallback)(u32 retraceCount);

void VIFlush(void);
void VIWaitForRetrace(void);
u32 VIGetRetraceCount(void);
u32 VIGetTvFormat(void);
u32 VIGetDTVStatus(void);
void VISetBlack(BOOL black);
/* dol/vi/vi.c */
void VIInit(void);
void VISetNextFrameBuffer(void *fb);
u32 VIGetNextField(void);
u32 VIGetCurrentLine(void);

/* dol/vi/vi.c */
VIRetraceCallback VISetPreRetraceCallback(VIRetraceCallback callback);
VIRetraceCallback VISetPostRetraceCallback(VIRetraceCallback callback);

#endif
