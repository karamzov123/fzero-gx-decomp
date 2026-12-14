#ifndef DOLPHIN_GXVERT_H
#define DOLPHIN_GXVERT_H

#include "dolphin/gx.h"

/* SDK-style immediate-mode vertex writes. Each attribute goes to the write-gather pipe in order.
   They are inlines taking `const` arguments on purpose: MWCC then reloads constants and literal
   pool values before every FIFO write, which is how retail's vertex code looks. */
static inline void GXPosition3f32(const f32 x, const f32 y, const f32 z) {
    GXWGFifo.f32 = x;
    GXWGFifo.f32 = y;
    GXWGFifo.f32 = z;
}

static inline void GXTexCoord2f32(const f32 s, const f32 t) {
    GXWGFifo.f32 = s;
    GXWGFifo.f32 = t;
}

static inline void GXTexCoord2u16(const u16 s, const u16 t) {
    GXWGFifo.u16 = s;
    GXWGFifo.u16 = t;
}

static inline void GXColor4u8(const u8 r, const u8 g, const u8 b, const u8 a) {
    GXWGFifo.u8 = r;
    GXWGFifo.u8 = g;
    GXWGFifo.u8 = b;
    GXWGFifo.u8 = a;
}

#endif
