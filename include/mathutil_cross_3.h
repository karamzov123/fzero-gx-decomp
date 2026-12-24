#ifndef MATHUTIL_CROSS_3_H
#define MATHUTIL_CROSS_3_H

#include "types.h"
#include "game/vec3.h"

/* Cross product of the engine's math library with the second operand already in
 * registers: out = a x b, `fmuls x, ay, bz; fmuls y, az, bx; fmuls z, ax, by;
 * fnmsubs x, az, by, x; fnmsubs y, ax, bz, y; fnmsubs z, ay, bx, z`, each result
 * accumulating in the register of its first product.
 *
 * Evidence (owner approved sibling kernels 2026-12-12): SMB1 src/mathutil.h and our
 * mathutil_vec_cross_prod.h have this fmuls/fnmsubs body and the a.y, b.z, a.z, b.x, a.x,
 * b.y operand order, but load both vectors from memory; retail effect_car effect_car_spawn_thunder02 and
 * effect_car_spawn_ufo_thunder02 load both vectors in this operand order, the b loads scheduled apart from the a loads
 * (a C kernel, not one contiguous asm block); the results stay in place. An `__fnmsubs` chain in C allocates the results to
 * freed operand registers instead of in place.
 * The result registers are declared after the operands: MWCC numbers the last-declared
 * local of an inline highest, so the results are coloured first, as in retail.
 * Own header: a landed header never grows. */

#ifdef __MWERKS__

static inline void mathutil_cross_3(const Vec3 *a, const Vec3 *b, f32 *out) {
    register f32 ax, ay, az;
    register f32 bx, by, bz;
    register f32 x, y, z;
    ay = a->y;
    bz = b->z;
    az = a->z;
    bx = b->x;
    ax = a->x;
    by = b->y;
    asm {
        fmuls x, ay, bz
        fmuls y, az, bx
        fmuls z, ax, by
        fnmsubs x, az, by, x
        fnmsubs y, ax, bz, y
        fnmsubs z, ay, bx, z
    }
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

#else

static inline void mathutil_cross_3(const Vec3 *a, const Vec3 *b, f32 *out) {
    out[0] = a->y * b->z - a->z * b->y;
    out[1] = a->z * b->x - a->x * b->z;
    out[2] = a->x * b->y - a->y * b->x;
}

#endif /* __MWERKS__ */

#endif /* MATHUTIL_CROSS_3_H */
