#ifndef DOLPHIN_VI_H
#define DOLPHIN_VI_H

/* Dolphin SDK Video Interface (VI) public API. */
#include "dolphin/types.h"

void VIFlush(void);
void VIWaitForRetrace(void);
u32 VIGetRetraceCount(void);
u32 VIGetTvFormat(void);
u32 VIGetDTVStatus(void);
void VISetBlack(BOOL black);

#endif
