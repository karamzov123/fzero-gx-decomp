#ifndef DOLPHIN_GX_GXLIGHTOBJ_H
#define DOLPHIN_GX_GXLIGHTOBJ_H

#include "types.h"

/* A light as callers see it; GXLight.c gives the words their meaning. */
typedef struct _GXLightObj {
    u32 dummy[16];
} GXLightObj;

typedef enum _GXDistAttnFn {
    GX_DA_OFF,
    GX_DA_GENTLE,
    GX_DA_MEDIUM,
    GX_DA_STEEP,
} GXDistAttnFn;

typedef enum _GXSpotFn {
    GX_SP_OFF,
    GX_SP_FLAT,
    GX_SP_COS,
    GX_SP_COS2,
    GX_SP_SHARP,
    GX_SP_RING1,
    GX_SP_RING2,
} GXSpotFn;

#endif
