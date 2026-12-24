#ifndef PSVEC_H
#define PSVEC_H

#include "types.h"

/* Paired-single vector kernels recovered from retail code (2026-09-15).
 *
 * Retail's x/y lanes are handled by psq_l/psq_st with a displacement and the
 * z lane by lfs/stfs. MWCC's __vec2x32float__ type only ever emits the indexed
 * psq_lx/psq_stx forms, so the displacement form can come only from inline
 * assembly inlined into the caller; the compiler then allocates the registers
 * and schedules these instructions together with the surrounding code, which
 * is what the retail streams show. Pointers are untyped so every per-block Vec
 * typedef can be passed without a cast. */

#ifdef __MWERKS__

/* ab = a - b */
static inline void psvec_sub(const register void *a, const register void *b, register void *ab) {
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

/* ab = a + b */
static inline void psvec_add(const register void *a, const register void *b, register void *ab) {
    register f32 axy, bxy, az, bz;
    asm {
        psq_l axy, 0(a), 0, 0
        psq_l bxy, 0(b), 0, 0
        lfs az, 8(a)
        lfs bz, 8(b)
        ps_add axy, axy, bxy
        fadds az, az, bz
        psq_st axy, 0(ab), 0, 0
        stfs az, 8(ab)
    }
}

/* dst = a * s */
static inline void psvec_scale(const register void *a, register f32 s, register void *dst) {
    register f32 axy, az;
    asm {
        psq_l axy, 0(a), 0, 0
        lfs az, 8(a)
        ps_muls0 axy, axy, s
        fmuls az, az, s
        psq_st axy, 0(dst), 0, 0
        stfs az, 8(dst)
    }
}

/* dst = acc + v * s (retail loads the accumulator first: car_phys_update) */
static inline void psvec_scale_add(const register void *acc, const register void *v, register f32 s, register void *dst) {
    register f32 axy, vxy, az, vz;
    asm {
        psq_l axy, 0(acc), 0, 0
        psq_l vxy, 0(v), 0, 0
        lfs az, 8(acc)
        lfs vz, 8(v)
        ps_madds0 axy, vxy, s, axy
        fmadds az, vz, s, az
        psq_st axy, 0(dst), 0, 0
        stfs az, 8(dst)
    }
}

/* d = a - b; out = b + d * s (the interpolation kernel: accessory_update_jody_hair, accessory_push_nodes_from_sphere) */
static inline void psvec_sub_scale_add(const register void *a, const register void *b, register f32 s, register void *d, register void *out) {
    register f32 axy, bxy, az, bz;
    asm {
        psq_l axy, 0(a), 0, 0
        psq_l bxy, 0(b), 0, 0
        lfs az, 8(a)
        lfs bz, 8(b)
        ps_sub axy, axy, bxy
        fsubs az, az, bz
        psq_st axy, 0(d), 0, 0
        stfs az, 8(d)
        ps_madds0 bxy, axy, s, bxy
        fmadds bz, az, s, bz
        psq_st bxy, 0(out), 0, 0
        stfs bz, 8(out)
    }
}

/* dst = (x, y, z). The parameters are declared z, y, x: an inlined asm block's
 * register parameters take f0, f1, f2 in declaration order, and retail merges
 * x from f2 with y from f1 while z sits in f0 (car_phys_sweep_center). */
static inline void psvec_set(register void *dst, register f32 z, register f32 y, register f32 x) {
    asm {
        ps_merge00 x, x, y
        psq_st x, 0(dst), 0, 0
        stfs z, 8(dst)
    }
}

#else

/* Other compilers (ports): the same kernels on three consecutive floats. */
static inline void psvec_sub(const void *a, const void *b, void *ab) {
    const f32 *pa = (const f32 *)a, *pb = (const f32 *)b;
    f32 *o = (f32 *)ab;
    f32 x = pa[0] - pb[0], y = pa[1] - pb[1], z = pa[2] - pb[2];
    o[0] = x; o[1] = y; o[2] = z;
}

static inline void psvec_add(const void *a, const void *b, void *ab) {
    const f32 *pa = (const f32 *)a, *pb = (const f32 *)b;
    f32 *o = (f32 *)ab;
    f32 x = pa[0] + pb[0], y = pa[1] + pb[1], z = pa[2] + pb[2];
    o[0] = x; o[1] = y; o[2] = z;
}

static inline void psvec_scale(const void *a, f32 s, void *dst) {
    const f32 *pa = (const f32 *)a;
    f32 *o = (f32 *)dst;
    f32 x = pa[0] * s, y = pa[1] * s, z = pa[2] * s;
    o[0] = x; o[1] = y; o[2] = z;
}

static inline void psvec_scale_add(const void *acc, const void *v, f32 s, void *dst) {
    const f32 *pa = (const f32 *)acc, *pv = (const f32 *)v;
    f32 *o = (f32 *)dst;
    f32 x = __builtin_fmaf(pv[0], s, pa[0]);
    f32 y = __builtin_fmaf(pv[1], s, pa[1]);
    f32 z = __builtin_fmaf(pv[2], s, pa[2]);
    o[0] = x; o[1] = y; o[2] = z;
}

static inline void psvec_sub_scale_add(const void *a, const void *b, f32 s, void *d, void *out) {
    const f32 *pa = (const f32 *)a, *pb = (const f32 *)b;
    f32 *pd = (f32 *)d, *o = (f32 *)out;
    f32 bx = pb[0], by = pb[1], bz = pb[2];
    f32 dx = pa[0] - bx, dy = pa[1] - by, dz = pa[2] - bz;
    pd[0] = dx; pd[1] = dy; pd[2] = dz;
    o[0] = __builtin_fmaf(dx, s, bx);
    o[1] = __builtin_fmaf(dy, s, by);
    o[2] = __builtin_fmaf(dz, s, bz);
}

static inline void psvec_set(void *dst, f32 z, f32 y, f32 x) {
    f32 *o = (f32 *)dst;
    o[0] = x; o[1] = y; o[2] = z;
}

#endif  /* __MWERKS__ */

#endif
