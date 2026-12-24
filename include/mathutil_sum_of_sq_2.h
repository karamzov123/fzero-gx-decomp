#ifndef MATHUTIL_SUM_OF_SQ_2_H
#define MATHUTIL_SUM_OF_SQ_2_H

#include "types.h"

/* Inline-asm a*a + b*b of the engine's math library (Amusement Vision's mathutil,
 * shared with Super Monkey Ball), the two-term sibling of mathutil_sum_of_sq_3 in
 * mathutil.h: one accumulator, `fmuls a, a, a; fmadds a, b, b, a`.
 *
 * Evidence (owner approved sibling kernels 2026-12-12, each noted with its evidence):
 *  - SMB1's src/mathutil.h has mathutil_sum_of_sq_2 with exactly this body.
 *  - Retail sites with this shape: GFZE01 mathutil_mtxA_to_euler_yxz, mathutil_mtxA_to_roll_yaw_pitch, mathutil_mtxA_to_euler_zyx (squared
 *    length of two lanes feeding the sqrt/atan2 helper). They square one lane into the
 *    accumulator and fuse the other lane into it;
 *    C spellings measured fmuls, fmuls, fadds (never fused).
 * Own header: a landed header never grows (it shifts @N literal numbering in every
 * includer). */

#ifdef __MWERKS__

static inline f32 mathutil_sum_of_sq_2(register f32 a, register f32 b) {
    asm {
        fmuls a, a, a
        fmadds a, b, b, a
    }
    return a;
}

#else

/* Other compilers (ports). */
static inline f32 mathutil_sum_of_sq_2(f32 a, f32 b) { return a * a + b * b; }

#endif /* __MWERKS__ */

#endif /* MATHUTIL_SUM_OF_SQ_2_H */
