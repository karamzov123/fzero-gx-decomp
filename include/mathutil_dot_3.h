#ifndef MATHUTIL_DOT_3_H
#define MATHUTIL_DOT_3_H

#include "types.h"

/* Register-operand dot product of the engine's math library:
 * `fmuls r, ax, bx; fmadds r, ay, by, r; fmadds r, az, bz, r`, accumulating in place in the
 * caller's own result register. Every argument must be a `register f32` local of the caller.
 *
 * Evidence (owner approved sibling kernels 2026-12-12): SMB1 src/mathutil.h has the same
 * accumulation as mathutil_vec_dot_prod, but with memory operands (it loads the six values
 * itself); retail effect_car effect_car_spawn_drift_ptcl (2 sites), effect_car_spawn_water_jump_ptcl (4) and effect_car_spawn_jump_ptcl (4) feed
 * values that already sit in registers, and the result web is the caller's own named local,
 * numbered below the operands, which `x = __fmadds(c, d, x)` does not reproduce (it makes a
 * new, high-numbered web) and an inline function cannot (its result register is a callee
 * local). A squared length is MATHUTIL_DOT_3(r, x, y, z, x, y, z).
 * Own header: a landed header never grows. */

#ifdef __MWERKS__

#define MATHUTIL_DOT_3(r, ax, ay, az, bx, by, bz) \
    asm { \
        fmuls r, ax, bx; \
        fmadds r, ay, by, r; \
        fmadds r, az, bz, r; \
    }

#else

#define MATHUTIL_DOT_3(r, ax, ay, az, bx, by, bz) ((r) = (ax) * (bx) + (ay) * (by) + (az) * (bz))

#endif /* __MWERKS__ */

#endif /* MATHUTIL_DOT_3_H */
