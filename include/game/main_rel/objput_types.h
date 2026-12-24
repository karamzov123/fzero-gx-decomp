#ifndef GAME_MAIN_REL_OBJPUT_TYPES_H
#define GAME_MAIN_REL_OBJPUT_TYPES_H

#include "dol/av_callback.h"
#include "types.h"
#include "dolphin/gx/GXStruct.h"

typedef struct {
    u32 texMtxMask;
    u8 unused_tail[0xC];
} ObjPutTexMtxState;

/* Render state applied to every queued draw (0x28 bytes). */
typedef struct {
    GXColor mulColor;
    GXColor addColor;
    f32 alpha;
    s8 zCompareEnable; /* z mode (gx_cache_set_z_mode, called with 1, 3, 1 = enable, LEQUAL, update) */
    u8 zCompareFunc;
    s8 zUpdateEnable;
    u8 cullFlip;
    u8 dstAlphaEnable;
    u8 dstAlpha;
    u8 fogEnable;
    u8 fogType;
    GXColor fogColor;
    f32 fogStart;
    f32 fogEnd;
    AvMaterialCallback materialCallback;
    AvDrawCallback drawCallback;
} ObjPutState;

#endif
