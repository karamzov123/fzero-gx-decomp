#ifndef MATHUTIL_MTXA_GET_TRANSLATE_COLS_H
#define MATHUTIL_MTXA_GET_TRANSLATE_COLS_H

#include "types.h"

/* Load half of the engine math library's mathutil_mtxA_get_translate (SMB1 src/mathutil.h:
 * `lfs x, 0x0C(mtxA); lfs y, 0x1C(mtxA); lfs z, 0x2C(mtxA)`): the three translation entries
 * of the locked-cache matrix are read back to back, x then y then z, before any store.
 * The base register is the caller's (retail materializes `lis r4,0xE000` ahead of the
 * argument setup, which an asm-owned lis cannot reproduce).
 *
 * Evidence (owner approved sibling kernels 2026-12-12): retail main_rel phys phys_draw_obj_vecs
 * (two sites, loads f2/f1/f0 from 0xC/0x1C/0x2C, then three stfs into a local Mtx). Plain C
 * schedules the loads y, z, x. Own header: a landed header never grows (@N numbering). */

#ifdef __MWERKS__

static inline void mathutil_mtxA_get_translate_cols(register f32 *mtxA, f32 *ox, f32 *oy, f32 *oz) {
    register f32 x, y, z;
    asm {
        lfs x, 0x0C(mtxA)
        lfs y, 0x1C(mtxA)
        lfs z, 0x2C(mtxA)
    }
    *ox = x;
    *oy = y;
    *oz = z;
}

#else

static inline void mathutil_mtxA_get_translate_cols(f32 *mtxA, f32 *ox, f32 *oy, f32 *oz) {
    *ox = mtxA[3];
    *oy = mtxA[7];
    *oz = mtxA[11];
}

#endif /* __MWERKS__ */

#endif /* MATHUTIL_MTXA_GET_TRANSLATE_COLS_H */
