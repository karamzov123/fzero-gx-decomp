#ifndef PSVEC_SUB_VEC3_H
#define PSVEC_SUB_VEC3_H

#include "types.h"
#include "game/vec3.h"

/* psvec_sub (include/psvec.h) with the engine's typed signature: ab = a - b on Vec3s.
 * The instructions are psvec_sub's; only the parameter types differ, and MWCC's optimizer
 * sees that difference.
 *
 * Evidence (sibling kernels with retail call-site evidence, owner 2026-12-12): retail main_rel
 * coli.c coli_sweep_sphere_poly and coli_path_touches_poly keep the vertex walker passed as `b` in ONE callee-saved
 * register across two loops. MWCC (mweppc IROUseDef.c IRO_SplitLifetimes) never splits the
 * lifetime of a variable that an asm statement reads directly, and copy propagation
 * (IroPropagate.c IsPropagatable / CodeGen_PropagateIntoAsm) substitutes the caller's variable
 * into the asm only when the inline parameter has exactly the argument's type. With psvec.h's
 * `const void *` parameters the argument copy carries a conversion, the walker's lifetime is
 * split, and both functions needed `opt_lifetimes off`. With `Vec3 *` (not `const Vec3 *`,
 * which also converts) both match with lifetimes on, and every other Vec3 call site in coli.c
 * compiles to the same bytes. Own header: a landed header never grows (@N numbering). */

#ifdef __MWERKS__

static inline void psvec_sub_vec3(register Vec3 *a, register Vec3 *b, register Vec3 *ab) {
    register f32 axy, bxy, az, bz;
    asm {
        psq_l axy, 0(a), 0, 0
        psq_l bxy, 0(b), 0, 0
        lfs az, 8(a)
        lfs bz, 8(b)
        ps_sub axy, axy, bxy
        fsubs az, az, bz
        psq_st axy, 0(ab), 0, 0
        stfs az, 8(ab)
    }
}

#else

static inline void psvec_sub_vec3(Vec3 *a, Vec3 *b, Vec3 *ab) {
    f32 x = a->x - b->x, y = a->y - b->y, z = a->z - b->z;
    ab->x = x;
    ab->y = y;
    ab->z = z;
}

#endif /* __MWERKS__ */

#endif /* PSVEC_SUB_VEC3_H */
