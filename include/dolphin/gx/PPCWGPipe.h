#ifndef DOLPHIN_GX_PPCWGPIPE_H
#define DOLPHIN_GX_PPCWGPIPE_H

#include "types.h"

/* The write-gather pipe: one port, written through the member whose width a command needs. */
typedef union PPCWGPipe {
    u8 u8;
    u16 u16;
    u32 u32;
    u64 u64;
    s8 s8;
    s16 s16;
    s32 s32;
    s64 s64;
    f32 f32;
    f64 f64;
} PPCWGPipe;

#endif
