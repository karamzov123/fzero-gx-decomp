#ifndef FPSCR_H
#define FPSCR_H

#include "types.h"

#ifdef __MWERKS__

/* Floor to integer through a temporary FPSCR rounding mode (recovered 2026-11-06).
 *
 * Retail's wrap-around code (main_rel cloth/stcoli/screen_effect/burner) saves the
 * FPSCR, sets RN to round toward minus infinity (mtfsb1 30; mtfsb1 31), converts
 * with fctiw, stores the result to a stack word and restores the FPSCR. MWCC only
 * has an intrinsic for mffs, so the sequence can come only from inline assembly
 * inlined into the caller; the compiler then allocates the registers and schedules
 * it with the surrounding code (spot_light_update_rot).
 *
 * The stack word pair is an s32 array, not a double: retail homes it at 4-byte
 * alignment (get_line_update stores to 0xc(r1)). Each inline site gets its own home. */
static inline s32 fpscr_floor(register f32 x) {
    register f64 t;
    register f64 fpscr;
    s32 w[2];
    asm {
        mffs fpscr
        mtfsb1 30
        mtfsb1 31
        fctiw t, x
        stfd t, w
        mtfsf 255, fpscr
    }
    return w[1];
}

#else

/* Other compilers (ports): fctiw with the rounding mode set to -infinity, saturating. */
static inline s32 fpscr_floor(f32 x) {
    s32 i;
    if (x != x || x <= -2147483648.0f) return (s32)0x80000000;
    if (x >= 2147483648.0f) return 0x7FFFFFFF;
    i = (s32)x;
    return (f32)i > x ? i - 1 : i;
}

#endif  /* __MWERKS__ */

#endif
