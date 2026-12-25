#ifndef DOL_AV_DISPLAY_H
#define DOL_AV_DISPLAY_H

#include "types.h"

/* Locked-cache state shared by AV startup, frame swaps and the progressive scan prompt. */
typedef struct AvDisplay {
    void *currentBuffer;
    void *frameBuffers[2];
    u32 frameCount;
    u32 nextBuffer;
    GXFifoObj *fifos[2];
} AvDisplay;

extern AvDisplay *av_system_display;

#endif
