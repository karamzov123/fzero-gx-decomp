#ifndef MATHUTIL_MTXA_Y_AXIS_SCALED_H
#define MATHUTIL_MTXA_Y_AXIS_SCALED_H

#include "types.h"
#include "game/vec3.h"

/* out = matrix A's y axis (column 1, mtxA[0..2][1] of the locked-cache block at 0xE0000000) times scale.
 *
 * The column 1 form of mathutil_mtxA_z_axis_scaled, used by get_line.c get_line_sample_point (two sites, scale -1.0f and 1.0f).
 * Evidence: F-Zero AX (disc GFZJ8P Rev C, main.dol) is built without scheduling, so its inlined kernels keep their
 * own order. It has this block (base, three loads, then a multiply and a store for each component, always in the same
 * registers) for the y axis at seven places, two of them in the counterpart of get_line_sample_point (address 8010a3dc), and in
 * the same form for the z axis at three places. In GX the C forms leave 12 to 21 differing rows there.
 * REVIEW NOTE: a sibling of the accepted z axis kernel. Its assembly body is inferred from retail and from that
 * sibling; the name is ours.
 *
 * One kernel family per header, and a landed header never grows. See include/mathutil.h. */

#ifdef __MWERKS__

static inline void mathutil_mtxA_y_axis_scaled(register Vec3 *out, register f32 scale) {
    register f32 *mtx;
    register f32 x, y, z;
    asm {
        lis mtx, 0xE000  /* fzgx-allow: A2 locked-cache matrix A */
        lfs x, 0x04(mtx)
        lfs y, 0x14(mtx)
        lfs z, 0x24(mtx)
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
static inline void mathutil_mtxA_y_axis_scaled(Vec3 *out, f32 scale) {
    out->x = mathutilData->mtxA[0][1] * scale;
    out->y = mathutilData->mtxA[1][1] * scale;
    out->z = mathutilData->mtxA[2][1] * scale;
}

#endif  /* __MWERKS__ */

#endif  // MATHUTIL_MTXA_Y_AXIS_SCALED_H
