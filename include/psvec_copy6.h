#ifndef PSVEC_COPY6_H
#define PSVEC_COPY6_H

#include "types.h"

/* The two six-float kernels of the Jul 2003 Dolphin SDK's GXTransform.c: the projection upload and the
 * matrix or viewport copy. Retail evidence (PAL): GXSetProjection 0x8003A4C4, GXSetProjectionv 0x8003A568,
 * GXGetProjectionv 0x8003A5F4 and GXGetViewportv 0x8003A89C each move six f32 as three psq_l/psq_st pairs with
 * GQR 0, displacement forms MWCC does not emit from C; the CC0 Twilight Princess GXTransform.c has both as asm.
 * A header of their own, so psvec_fifo.h's includers keep their literal numbering. */

#ifdef __MWERKS__

/* Copies the six projection parameters to the write-gather port. */
static inline void WriteProjPS(const register f32 *proj, register volatile void *dest) {
    register f32 p01, p23, p45;
    asm {
        psq_l p01, 0(proj), 0, 0
        psq_l p23, 8(proj), 0, 0
        psq_l p45, 16(proj), 0, 0
        psq_st p01, 0(dest), 0, 0
        psq_st p23, 0(dest), 0, 0
        psq_st p45, 0(dest), 0, 0
    }
}

/* Copies six f32 in memory. */
static inline void Copy6Floats(const register f32 *src, register f32 *dest) {
    register f32 ps01, ps23, ps45;
    asm {
        psq_l ps01, 0(src), 0, 0
        psq_l ps23, 8(src), 0, 0
        psq_l ps45, 16(src), 0, 0
        psq_st ps01, 0(dest), 0, 0
        psq_st ps23, 8(dest), 0, 0
        psq_st ps45, 16(dest), 0, 0
    }
}

#else

/* The same words, in order, through GX_WRITE_F32; dest is only the port's address. */
#include "dolphin/gx.h"

static inline void write_proj_(const f32 *proj) {
    int i;
    for (i = 0; i < 6; i++) GX_WRITE_F32(proj[i]);
}
#define WriteProjPS(proj, dest) write_proj_(proj)

static inline void Copy6Floats(const f32 *src, f32 *dest) {
    int i;
    for (i = 0; i < 6; i++) dest[i] = src[i];
}

#endif  /* __MWERKS__ */

#endif  // PSVEC_COPY6_H
