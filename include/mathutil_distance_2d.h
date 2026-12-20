#ifndef MATHUTIL_DISTANCE_2D_H
#define MATHUTIL_DISTANCE_2D_H

#include "types.h"

/* The distance between the points (x1, y1) and (x2, y2).
 *
 * Retail site: enemy_ctrl_update_ai (enemy_ctrl.c). The body is what retail has there: the two differences, the square of the
 * first, a fused add of the square of the second, then the square root call. It is the only fused multiply-add of a
 * file that fuses nothing else (68 separate multiplies), so it does not come from a C expression: C spellings either
 * never fuse here or fuse 20 more places.
 * REVIEW NOTE: the assembly is written from those instructions and the name is ours. Super Monkey Ball 1, which shares
 * the engine's math library, shows only that the library has an inline for this.
 * Own header: a landed header never grows (it shifts @N literal numbering in every includer). */

f32 lbl_8006D0B4(f32 x); /* square root */

static inline f32 mathutil_distance_2d(register f32 x1, register f32 y1, register f32 x2, register f32 y2) {
#ifdef __MWERKS__
    register f32 dy;

    asm { /* retail accumulates in the register of the first coordinate; a register of its own for it does not match */
        fsubs x1, x1, x2
        fsubs dy, y1, y2
        fmuls x1, x1, x1
        fmadds x1, dy, dy, x1
    }
    return lbl_8006D0B4(x1);
#else /* other compilers (ports) */
    f32 dx = x2 - x1;
    f32 dy = y2 - y1;

    return lbl_8006D0B4(dx * dx + dy * dy);
#endif
}

#endif /* MATHUTIL_DISTANCE_2D_H */
