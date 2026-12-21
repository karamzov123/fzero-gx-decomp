#ifndef MATHUTIL_MTXA_POINT_Z_H
#define MATHUTIL_MTXA_POINT_Z_H

#include "types.h"
#include "game/vec3.h"

/* Inline-asm "point along matrix A's z axis": v = column 2 of mtxA * scale + column 3 (the
 * translation), i.e. the point `scale` units along the local z axis. One kernel per header:
 * a landed header never grows, because each inline function it adds shifts MWCC's anonymous
 * literal numbering (@N) in every includer.
 *
 * Evidence (owner approved sibling kernels 2026-12-12): SMB1's src/mathutil.h has the
 * identical body as mathutil_unk_inline (same six loads in the same order, three fmadds
 * each followed by its store; its sibling mathutil_mtxA_get_col2_scaled is the same
 * without the translation). Retail shows the loads x, cx, y, cy, z, cz in that order with
 * MWCC's scheduler interleaving the fmadds between them, which it also does to this asm.
 * Retail sites validated (0 diff): main_rel camera_b.c GameCameraExec (two sites, scale read
 * from the camera distance literal) and camera_reset_view (two sites, the look point of a new
 * camera: scale -10.0f, stored into cam->look). */

#ifdef __MWERKS__

static inline void mathutil_mtxA_point_z(register f32 scale, register Vec3 *v) {
    register f32 *mtxA;
    register f32 x, cx, y, cy, z, cz;
    asm {
        lis mtxA, 0xE000  /* fzgx-allow: A2 locked matrix */
        lfs x, 0x08(mtxA)
        lfs cx, 0x0C(mtxA)
        lfs y, 0x18(mtxA)
        lfs cy, 0x1C(mtxA)
        lfs z, 0x28(mtxA)
        lfs cz, 0x2C(mtxA)
        fmadds x, x, scale, cx
        stfs x, v->x
        fmadds y, y, scale, cy
        stfs y, v->y
        fmadds z, z, scale, cz
        stfs z, v->z
    }
}

#else

#include "mathutil_lc.h"

/* Other compilers (ports): v = matrix A's z column * scale + its translation column. */
static inline void mathutil_mtxA_point_z(f32 scale, Vec3 *v) {
    v->x = mathutilData->mtxA[0][2] * scale + mathutilData->mtxA[0][3];
    v->y = mathutilData->mtxA[1][2] * scale + mathutilData->mtxA[1][3];
    v->z = mathutilData->mtxA[2][2] * scale + mathutilData->mtxA[2][3];
}

#endif  /* __MWERKS__ */

#endif  // MATHUTIL_MTXA_POINT_Z_H
