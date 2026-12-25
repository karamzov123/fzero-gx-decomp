#ifndef DOL_GX_PIPE_H
#define DOL_GX_PIPE_H

#include "dolphin/gx.h"

/* Writes to the graphics pipe by inline assembly, for gxutil.c.
 *
 * REVIEW NOTE: inferred (2026-12-25). Both stores are in retail; that they were assembly is concluded from this:
 * - With C stores, gxutil_set_fog_color is two register copies short under every compiler from GC/1.3 to 2.7. MWCC gives each
 *   assignment of a local its own register, except for a local that an assembly statement reads (IRO_SplitLifetimes
 *   in doldecomp/mweppc). Retail keeps the register word in one piece, so something exempted it.
 * - With these helpers the whole of gxutil.c matches in the three regions with the library's normal flags, the two other
 *   functions that write a register this way included.
 * - The same library has the same two stores as an assembly function, av_disp_write_bp_reg in avdisp.c, and Super
 *   Monkey Ball, from the same studio, has that function too. vec_set_xyz (psvec_set_xyz.h) is another such store helper.
 * - F-Zero AX has the function with the same two copies in a build with another schedule, and C stores miss them there too.
 * The names are ours. */
#ifdef __MWERKS__
static inline void gx_pipe_write_u8(register u8 value) {
    register u32 *pipe = (u32 *)GX_FIFO_BASE;
    asm { stb value, 0(pipe) }
}

static inline void gx_pipe_write_u32(register u32 value) {
    register u32 *pipe = (u32 *)GX_FIFO_BASE;
    asm { stw value, 0(pipe) }
}
#else
static inline void gx_pipe_write_u8(u8 value) {
    GX_WRITE_U8(value);
}

static inline void gx_pipe_write_u32(u32 value) {
    GX_WRITE_U32(value);
}
#endif

#endif
