#ifndef MATHUTIL_MTXA_TRANSLATE_Y_H
#define MATHUTIL_MTXA_TRANSLATE_Y_H

#include "types.h"

/* Inline-asm translate of the locked-cache matrix along its column 1 (y axis), the third
 * member of the family in mathutil_mtxA_translate_col.h (translate_x / translate_z). It is
 * a separate header because a landed header never grows: each inline function a header
 * adds shifts MWCC's anonymous literal numbering (@N) in every includer.
 *
 * mtxA translation += column 1 of mtxA * d, in place.
 *
 * Evidence (owner approved sibling kernels 2026-12-12): no SMB1 counterpart (same as
 * translate_x / translate_z). Retail keeps each column value and its fmadds result in one
 * FPR for all three rows (load x, fmadds x, x, d, tx, store); with lifetime splitting on,
 * no C spelling reproduces that (13 spellings measured, EXP/dv4, L1b-L1d), and the C
 * translates needed opt_lifetimes off. Same asm body as translate_x / translate_z with the
 * column offsets 0x04 / 0x14 / 0x24. Retail sites validated (0 diff): main_rel coli.c
 * coli_test_modulated_road, coli_calc_mtxA_on_road, coli_test_modulated_road_tilted_walls, coli_test_capsule_road; coli_b.c car_phys_calc_draw_mtx; accessory_b.c
 * CheckDisp. */

#ifdef __MWERKS__

static inline void mathutil_mtxA_translate_y(register f32 d) {
    register f32 *mtxA;
    register f32 x, y, z;
    register f32 tx, ty, tz;
    asm {
        lis mtxA, 0xE000  /* fzgx-allow: A2 locked matrix */
        lfs x, 0x04(mtxA)
        lfs tx, 0x0C(mtxA)
        lfs y, 0x14(mtxA)
        lfs ty, 0x1C(mtxA)
        lfs z, 0x24(mtxA)
        lfs tz, 0x2C(mtxA)
        fmadds x, x, d, tx
        stfs x, 0x0C(mtxA)
        fmadds y, y, d, ty
        stfs y, 0x1C(mtxA)
        fmadds z, z, d, tz
        stfs z, 0x2C(mtxA)
    }
}

/* As mathutil_mtxA_translate_y, but the locked-cache base is a parameter: retail
 * accessory_b CheckDisp materializes `lis r3, 0xE000` once and the C reads of mtxA
 * that follow the translate (psvec_set of mtxA[2][3], [1][3], [0][3]) reuse r3, so the
 * base belongs to the caller there. Body is identical to the kernel above. */
static inline void mathutil_mtxA_translate_y_at(register f32 *mtxA, register f32 d) {
    register f32 x, y, z;
    register f32 tx, ty, tz;
    asm {
        lfs x, 0x04(mtxA)
        lfs tx, 0x0C(mtxA)
        lfs y, 0x14(mtxA)
        lfs ty, 0x1C(mtxA)
        lfs z, 0x24(mtxA)
        lfs tz, 0x2C(mtxA)
        fmadds x, x, d, tx
        stfs x, 0x0C(mtxA)
        fmadds y, y, d, ty
        stfs y, 0x1C(mtxA)
        fmadds z, z, d, tz
        stfs z, 0x2C(mtxA)
    }
}

#else

#include "mathutil_lc.h"

/* Other compilers (ports): matrix A's translation column += column 1 * d. */
static inline void mathutil_mtxA_translate_y(f32 d) {
    f32 (*m)[4] = mathutilData->mtxA;
    f32 x = m[0][1] * d + m[0][3], y = m[1][1] * d + m[1][3], z = m[2][1] * d + m[2][3];
    m[0][3] = x;
    m[1][3] = y;
    m[2][3] = z;
}

static inline void mathutil_mtxA_translate_y_at(f32 *mtxA, f32 d) {
    f32 (*m)[4] = (f32 (*)[4])mtxA;
    f32 x = m[0][1] * d + m[0][3], y = m[1][1] * d + m[1][3], z = m[2][1] * d + m[2][3];
    m[0][3] = x;
    m[1][3] = y;
    m[2][3] = z;
}

#endif  /* __MWERKS__ */

#endif  // MATHUTIL_MTXA_TRANSLATE_Y_H
