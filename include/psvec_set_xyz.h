#ifndef PSVEC_SET_XYZ_H
#define PSVEC_SET_XYZ_H

#include "types.h"

/* v = (x, y, z). An original helper (owner, 2026-12-13).
 *
 * It existed: three debug modules of F-Zero AX (disc GFZJ8P Rev C) have it as a function of its own, emitted after
 * the file that uses it, as an inline that is not expanded is: fzD.interview.rel 90007c44, fzD.winning.rel 900044d4
 * and fzD.pilotpoint.rel 90018948. It takes the vector, then x, y and z. The name is ours.
 *
 * REVIEW NOTE: the assembly body is inferred. AX's four instructions fit C stores as well, but in GX only this body
 * matches: three C stores let MWCC propagate constant arguments to the stores, which changes their registers and
 * their order in the literal pool. Retail keeps them as they are, for example in set_other_rob_pos (78 rows with C stores),
 * interview_exec_robs (132) and the sphere family of accessory.c. Super Monkey Ball, from the same studio and engine, stores
 * register floats with inline-assembly stfs in the same way (mathutil_mtxA_set_translate_xyz).
 *
 * Use it where retail sets x, y and z of a vector and the code around the call is plain C. A call that AX does not
 * show gets a REVIEW NOTE.
 *
 * It has its own header, not psvec.h: a new inline in psvec.h renumbers the @N literals of the units that include
 * psvec.h and breaks their literal-pool maps (7 units failed). */
#ifdef __MWERKS__
static inline void vec_set_xyz(register void *dst, register f32 x, register f32 y, register f32 z) {
    asm {
        stfs x, 0(dst)
        stfs y, 4(dst)
        stfs z, 8(dst)
    }
}
#else
static inline void vec_set_xyz(void *dst, f32 x, f32 y, f32 z) {
    f32 *o = (f32 *)dst;
    o[0] = x; o[1] = y; o[2] = z;
}
#endif

#endif
