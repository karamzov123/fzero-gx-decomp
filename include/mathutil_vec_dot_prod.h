#ifndef MATHUTIL_VEC_DOT_PROD_H
#define MATHUTIL_VEC_DOT_PROD_H

#include "types.h"
#include "game/vec3.h"

/* Inline-asm vector dot product of the engine's math library (Amusement Vision's
 * mathutil, shared with Super Monkey Ball).
 *
 * One kernel family per header, and a landed header never grows: each inline function
 * a header adds shifts MWCC's anonymous literal numbering (@N) in every includer, which
 * breaks their recorded pool maps (measured: +3 per kernel in bg_san_init_flag). Add new
 * kernels in a new header. See include/mathutil.h.
 */

#ifdef __MWERKS__

static inline f32 mathutil_dot_prod(register f32 x1, register f32 y1, register f32 z1, register f32 x2, register f32 y2,
                                    register f32 z2) {
    asm {
        fmuls x1, x1, x2
        fmadds x1, y1, y2, x1
        fmadds x1, z1, z2, x1
    }
    return x1;
}

/* a . b accumulated in one register (SMB1 counterpart: mathutil_vec_dot_prod): loads
 * x1, x2, y1, y2, z1, z2, then fmuls/fmadds/fmadds. Validated 2026-11-08 (GC/1.3.2
 * -O4,p) on main_rel phys_calc_cylinder_end_hit, four calls: with a C dot product the best body
 * differs by 47 rows, because retail's dot products keep the kernel's register order. The sum is a
 * nested kernel, as in mathutil_vec_distance_sq.h: car_update_progress numbers it below all loads. */
static inline f32 mathutil_vec_dot_prod(register Vec3 *a, register Vec3 *b) {
    register f32 x1, y1, z1, x2, y2, z2;
    asm {
        lfs x1, a->x
        lfs x2, b->x
        lfs y1, a->y
        lfs y2, b->y
        lfs z1, a->z
        lfs z2, b->z
    }
    return mathutil_dot_prod(x1, y1, z1, x2, y2, z2);
}

#else

/* Other compilers (ports). */
static inline f32 mathutil_vec_dot_prod(Vec3 *a, Vec3 *b) { return a->x * b->x + a->y * b->y + a->z * b->z; }

#endif  /* __MWERKS__ */

#endif  // MATHUTIL_VEC_DOT_PROD_H
