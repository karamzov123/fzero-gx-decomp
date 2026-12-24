#ifndef DOLPHIN_GX_GXLIGHTOBJ_H
#define DOLPHIN_GX_GXLIGHTOBJ_H

#include "types.h"

/* A light as callers see it; GXLight.c gives the words their meaning. */
typedef struct _GXLightObj {
    u32 dummy[16];
} GXLightObj;

#endif
