#ifndef MATHUTIL_MTXA_TRANSLATE_COL_H
#define MATHUTIL_MTXA_TRANSLATE_COL_H

#include "types.h"
#include "game/vec3.h"

/* Inline-asm translate of the locked-cache matrix along one of its columns
 * (engine math library).
 *
 * One kernel family per header, and a landed header never grows: each inline function
 * a header adds shifts MWCC's anonymous literal numbering (@N) in every includer, which
 * breaks their recorded pool maps (measured: +3 per kernel in bg_san_init_flag). Add new
 * kernels in a new header. See include/mathutil.h.
 */

#ifdef __MWERKS__

/* mtxA translation += column 2 of mtxA * d, in place (mtxA is the locked-cache matrix).
 * No exact SMB1 counterpart: SMB1's mathutil_unk_inline computes the same
 * col2 * a + translate with the same load/fmadds order, but stores the result to a Vec;
 * this one stores it back into mtxA[0..2][3]. Validated 2026-11-07 (GC/1.3.2 -O4,p) on
 * main_rel accessory_update_gordon_eri_o (scales 0.025f and 0.057f). With d a register parameter of an
 * opaque kernel, the constant scale is not propagated into the multiply, which is what
 * retail does; no C spelling keeps it (the C form needs opt_lifetimes off and still
 * misses). The same kernel also reproduces the translates of coli_calc_mtxA_on_road, car_phys_calc_draw_mtx,
 * skl_solve_ik and emb_projection_draw_preview_quad without their opt_lifetimes off pragmas. */
static inline void mathutil_mtxA_translate_z(register f32 d) {
    register f32 *mtxA;
    register f32 x, y, z;
    register f32 tx, ty, tz;
    asm {
        lis mtxA, 0xE000  /* fzgx-allow: A2 locked matrix */
        lfs x, 0x08(mtxA)
        lfs tx, 0x0C(mtxA)
        lfs y, 0x18(mtxA)
        lfs ty, 0x1C(mtxA)
        lfs z, 0x28(mtxA)
        lfs tz, 0x2C(mtxA)
        fmadds x, x, d, tx
        stfs x, 0x0C(mtxA)
        fmadds y, y, d, ty
        stfs y, 0x1C(mtxA)
        fmadds z, z, d, tz
        stfs z, 0x2C(mtxA)
    }
}

/* As mathutil_mtxA_translate_z, along column 0 (no SMB1 counterpart). Validated
 * 2026-11-07 on main_rel accessory_update_gordon_eri_o (scale -0.019f). */
static inline void mathutil_mtxA_translate_x(register f32 d) {
    register f32 *mtxA;
    register f32 x, y, z;
    register f32 tx, ty, tz;
    asm {
        lis mtxA, 0xE000  /* fzgx-allow: A2 locked matrix */
        lfs x, 0x00(mtxA)
        lfs tx, 0x0C(mtxA)
        lfs y, 0x10(mtxA)
        lfs ty, 0x1C(mtxA)
        lfs z, 0x20(mtxA)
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

/* Other compilers (ports): matrix A's translation column += column c * d. */
static inline void mathutil_mtxA_translate_col_(int c, f32 d) {
    f32 (*m)[4] = mathutilData->mtxA;
    f32 x = m[0][c] * d + m[0][3], y = m[1][c] * d + m[1][3], z = m[2][c] * d + m[2][3];
    m[0][3] = x;
    m[1][3] = y;
    m[2][3] = z;
}
static inline void mathutil_mtxA_translate_z(f32 d) { mathutil_mtxA_translate_col_(2, d); }
static inline void mathutil_mtxA_translate_x(f32 d) { mathutil_mtxA_translate_col_(0, d); }

#endif  /* __MWERKS__ */

#endif  // MATHUTIL_MTXA_TRANSLATE_COL_H
