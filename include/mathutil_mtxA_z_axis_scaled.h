#ifndef MATHUTIL_MTXA_Z_AXIS_SCALED_H
#define MATHUTIL_MTXA_Z_AXIS_SCALED_H

#include "types.h"
#include "game/vec3.h"

/* out = matrix A's z axis (column 2, mtxA[0..2][2] of the locked-cache block at 0xE0000000) times scale.
 *
 * Original inline assembly, recovered from retail DOL mathutil_vec.c: lis of the locked-cache base, three
 * lfs at +0x08/+0x18/+0x28, three fmuls by scale, three stfs to out (MWCC schedules the block with its
 * caller, so the order below is the grouped one; mathutil_mtxA_get_z_axis_yaw interleaves it):
 *   0x8006F39C-0x8006F3C8  mathutil_mtxA_get_z_axis_yaw, scale 1.0f, out a stack Vec3
 *   0x8006F418-0x8006F450  mathutil_mtxA_to_yaw_pitch_roll, scale -1.0f
 *   0x8006F504-0x8006F53C  mathutil_mtxA_to_euler_yxz, scale -1.0f
 * Evidence (measured 2026-12-05, GC/1.2.5n, 1.3.2, 1.3.2r, 2.6): in mathutil_mtxA_get_z_axis_yaw the three stores go to a
 * stack Vec3 that is never read back; the call takes x and z from the product registers. MWCC deletes
 * those stores from every C spelling (inline helper, direct member stores, with opt_dead_assignments,
 * opt_propagation, opt_common_subs or opt_lifetimes off: 15 instructions against retail's 20). Only an
 * opaque asm write keeps them (the replaced device needed a volatile Vec3, volatile matrix reads and
 * separate locals for the call).
 *
 * One kernel family per header, and a landed header never grows: each inline function a header adds
 * shifts MWCC's anonymous literal numbering (@N) in every includer, which breaks their recorded pool
 * maps. Add new kernels in a new header. See include/mathutil.h.
 */

#ifdef __MWERKS__

static inline void mathutil_mtxA_z_axis_scaled(register Vec3 *out, register f32 scale) {
    register f32 *mtx;
    register f32 x, y, z;
    asm {
        lis mtx, 0xE000  /* fzgx-allow: A2 locked-cache matrix A */
        lfs x, 0x08(mtx)
        lfs y, 0x18(mtx)
        lfs z, 0x28(mtx)
        fmuls x, x, scale
        fmuls y, y, scale
        fmuls z, z, scale
        stfs x, out->x
        stfs y, out->y
        stfs z, out->z
    }
}

#else

#include "mathutil_lc.h"

/* Other compilers (ports). */
static inline void mathutil_mtxA_z_axis_scaled(Vec3 *out, f32 scale) {
    out->x = mathutilData->mtxA[0][2] * scale;
    out->y = mathutilData->mtxA[1][2] * scale;
    out->z = mathutilData->mtxA[2][2] * scale;
}

#endif  /* __MWERKS__ */

#endif  // MATHUTIL_MTXA_Z_AXIS_SCALED_H
