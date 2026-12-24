#ifndef FPSCR_FLOORF_H
#define FPSCR_FLOORF_H

#include "types.h"

#ifdef __MWERKS__

/* fpscr_floor returning f32, converting in place (`fctiw x, x`): retail's stcoli
 * grid lookup (coli_find_nearest_sect) converts in the input register and turns the result back
 * into a float before the caller's integer conversion. Kept out of fpscr.h because
 * every inline a header defines shifts MWCC's anonymous literal numbering (@N) in
 * the units that include it, which breaks their recorded pool mappings. */
static inline f32 fpscr_floorf(register f32 x) {
    register f64 fpscr;
    s32 w[2];
    asm {
        mffs fpscr
        mtfsb1 30
        mtfsb1 31
        fctiw x, x
        stfd x, w
        mtfsf 255, fpscr
    }
    return w[1];
}

#else

/* Other compilers (ports): fctiw rounding toward -infinity, saturating, back to f32. */
static inline f32 fpscr_floorf(f32 x) {
    s32 i;
    if (x != x || x <= -2147483648.0f) return (f32)(s32)0x80000000;
    if (x >= 2147483648.0f) return (f32)0x7FFFFFFF;
    i = (s32)x;
    return (f32)((f32)i > x ? i - 1 : i);
}

#endif  /* __MWERKS__ */

#endif
