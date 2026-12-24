#ifndef MATHUTIL_MTXA_GET_TRANSLATE_VEC_H
#define MATHUTIL_MTXA_GET_TRANSLATE_VEC_H

#include "types.h"
#include "game/vec3.h"

/* Copy the translation column of the engine's locked-cache matrix A into a Vec3:
 * `lfs x, 0x0C(mtxA); lfs y, 0x1C(mtxA); lfs z, 0x2C(mtxA); ps_merge00 x, x, y;
 * psq_st x, 0(dst); stfs z, 8(dst)`. The base register is the caller's, as in
 * mathutil_mtxA_get_translate_cols.h.
 *
 * Evidence (sibling kernels with retail call-site evidence, owner 2026-12-12): this exact
 * six-instruction sequence appears at more than 30 retail main_rel sites (coli coli_enter_node
 * and coli_calc_mtxA_on_road, coli_b car_phys_reset/2A694/2BF8C, phys phys_move_obj_by_curves/DF2A4/E2DCC, effect
 * effect_draw_carstab_srip01/5AF28/5D718/5EB98, background, bg_common, rob, get_line, driver, shadowmap,
 * motasglist_b). At coli coli_enter_node the C spelling `psvec_set(dst, m[11], m[7], m[3])` cannot
 * match with propagation on: the constant base is forwarded into a late lowering temp and takes
 * r5 where retail's base is a low-numbered web in r6 (capture: v37 vs v88). Passing the base into
 * an asm operand keeps it one web, and the merge must write the loaded x register (one asm
 * block), which psvec_set fed from mathutil_mtxA_load_translate does not (4 rows left).
 * Own header: a landed header never grows (@N numbering). */

#ifdef __MWERKS__

static inline void mathutil_mtxA_get_translate_vec(register f32 *mtxA, register Vec3 *dst) {
    register f32 x, y, z;
    asm {
        lfs x, 0x0C(mtxA)
        lfs y, 0x1C(mtxA)
        lfs z, 0x2C(mtxA)
        ps_merge00 x, x, y
        psq_st x, 0(dst), 0, 0
        stfs z, 8(dst)
    }
}

#else

static inline void mathutil_mtxA_get_translate_vec(f32 *mtxA, Vec3 *dst) {
    dst->x = mtxA[3];
    dst->y = mtxA[7];
    dst->z = mtxA[11];
}

#endif /* __MWERKS__ */

#endif /* MATHUTIL_MTXA_GET_TRANSLATE_VEC_H */
