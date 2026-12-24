#ifndef PSVEC_MADD_H
#define PSVEC_MADD_H

#include "types.h"

/* acc += v * s, in place: the paired-single multiply-add of psvec_scale_add with the accumulator as its own
 * destination. One pointer parameter fewer than psvec_scale_add(acc, v, s, acc) means one argument copy fewer
 * in the inlined code; the emitted kernel is the same (rain_spawn_drop). */
#ifdef __MWERKS__
static inline void psvec_madd(register void *acc, const register void *v, register f32 s) {
    register f32 axy, vxy, az, vz;
    asm {
        psq_l axy, 0(acc), 0, 0
        psq_l vxy, 0(v), 0, 0
        lfs az, 8(acc)
        lfs vz, 8(v)
        ps_madds0 axy, vxy, s, axy
        fmadds az, vz, s, az
        psq_st axy, 0(acc), 0, 0
        stfs az, 8(acc)
    }
}
#else
static inline void psvec_madd(void *acc, const void *v, f32 s) {
    f32 *pa = (f32 *)acc;
    const f32 *pv = (const f32 *)v;
    pa[0] = __builtin_fmaf(pv[0], s, pa[0]);
    pa[1] = __builtin_fmaf(pv[1], s, pa[1]);
    pa[2] = __builtin_fmaf(pv[2], s, pa[2]);
}
#endif

#endif
