#ifndef DOLPHIN_GXVERT_H
#define DOLPHIN_GXVERT_H

#include "dolphin/gx.h"

/* SDK-style immediate-mode vertex writes. Each attribute goes to the write-gather pipe in order.
   They are inlines taking `const` arguments on purpose: MWCC then reloads constants and literal
   pool values before every FIFO write, which is how retail's vertex code looks. */
static inline void GXPosition3f32(const f32 x, const f32 y, const f32 z) {
    GX_WRITE_F32(x);
    GX_WRITE_F32(y);
    GX_WRITE_F32(z);
}

static inline void GXTexCoord2f32(const f32 s, const f32 t) {
    GX_WRITE_F32(s);
    GX_WRITE_F32(t);
}

static inline void GXTexCoord2u16(const u16 s, const u16 t) {
    GX_WRITE_U16(s);
    GX_WRITE_U16(t);
}

static inline void GXColor4u8(const u8 r, const u8 g, const u8 b, const u8 a) {
    GX_WRITE_U8(r);
    GX_WRITE_U8(g);
    GX_WRITE_U8(b);
    GX_WRITE_U8(a);
}

#endif
