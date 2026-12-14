#ifndef MATHUTIL_DISTANCE_2D_H
#define MATHUTIL_DISTANCE_2D_H

#include "types.h"

/* The distance between (a, b) and (c, d), an inline of the engine's math library (Amusement Vision's mathutil, shared
 * with Super Monkey Ball). The name is ours.
 *
 * Evidence (owner approved sibling kernels 2026-12-12, each noted with its evidence):
 *  - SMB1's src/mathutil.h has this inline with exactly this body, next to mathutil_sum_of_sq_2: two fsubs, fmuls,
 *    fmadds, then the square root call. Its effect.c uses it for a distance in the x-z plane, with the members passed
 *    in the same order.
 *  - Retail site: fn_1_C4ABC (enemy_ctrl.c) has the only fmadds of a unit that fuses nothing else (68 separate
 *    multiplies), directly before its square root call. C spellings either never fuse or fuse 20 more places.
 * Own header: a landed header never grows (it shifts @N literal numbering in every includer). */

f32 lbl_8006D0B4(f32 x);

#ifdef __MWERKS__

static inline f32 mathutil_distance_2d(register f32 a, register f32 b, register f32 c, register f32 d) {
    asm {
        fsubs a, a, c
        fsubs b, b, d
        fmuls a, a, a
        fmadds a, b, b, a
    }
    return lbl_8006D0B4(a);
}

#else

/* Other compilers (ports). */
static inline f32 mathutil_distance_2d(f32 a, f32 b, f32 c, f32 d) {
    a -= c;
    b -= d;
    return lbl_8006D0B4(a * a + b * b);
}

#endif /* __MWERKS__ */

#endif /* MATHUTIL_DISTANCE_2D_H */
