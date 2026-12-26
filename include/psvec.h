#ifndef PSVEC_H
#define PSVEC_H

#include "types.h"
#include "dolphin/gx.h"
#include "game/vec3.h"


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
static inline void psvec_sub_scale_add(
    const register void *a, const register void *b, register f32 s, register void *d, register void *out) {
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

/* The two six-float kernels of the Jul 2003 Dolphin SDK's GXTransform.c: the projection upload and the
 * matrix or viewport copy. Retail evidence (PAL): GXSetProjection 0x8003A4C4, GXSetProjectionv 0x8003A568,
 * GXGetProjectionv 0x8003A5F4 and GXGetViewportv 0x8003A89C each move six f32 as three psq_l/psq_st pairs with
 * GQR 0, displacement forms MWCC does not emit from C; the CC0 Twilight Princess GXTransform.c has both as asm. */

#ifdef __MWERKS__

/* Copies the six projection parameters to the write-gather port. */
static inline void WriteProjPS(const register f32 *proj, register volatile void *dest) {
    register f32 p01, p23, p45;
    asm {
        psq_l p01, 0(proj), 0, 0
        psq_l p23, 8(proj), 0, 0
        psq_l p45, 16(proj), 0, 0
        psq_st p01, 0(dest), 0, 0
        psq_st p23, 0(dest), 0, 0
        psq_st p45, 0(dest), 0, 0
    }
}

/* Copies six f32 in memory. */
static inline void Copy6Floats(const register f32 *src, register f32 *dest) {
    register f32 ps01, ps23, ps45;
    asm {
        psq_l ps01, 0(src), 0, 0
        psq_l ps23, 8(src), 0, 0
        psq_l ps45, 16(src), 0, 0
        psq_st ps01, 0(dest), 0, 0
        psq_st ps23, 8(dest), 0, 0
        psq_st ps45, 16(dest), 0, 0
    }
}

#else

/* The same words, in order, through GX_WRITE_F32; dest is only the port's address. */

static inline void write_proj_(const f32 *proj) {
    int i;
    for (i = 0; i < 6; i++) GX_WRITE_F32(proj[i]);
}
#define WriteProjPS(proj, dest) write_proj_(proj)

static inline void Copy6Floats(const f32 *src, f32 *dest) {
    int i;
    for (i = 0; i < 6; i++) dest[i] = src[i];
}

#endif  /* __MWERKS__ */

#ifdef __MWERKS__

/* Paired-single fill kernel.
 *
 * dst[0..11] = v: four 12-byte vectors (0x30 bytes) from one scalar FPR, six paired
 * displacement stores, no merge and no stfs (an lfs fills both lanes). v stays live and
 * usable afterwards: retail sprite_draw_quad (main_rel font.c) does `lfs f31, 0x58(r30)`, the six
 * `psq_st f31, 0x0..0x28(r29), 0, qr0`, then passes f31 on as `ps_mr f1/f3/f5, f31`.
 * Validated 2026-10-27: sprite_draw_quad's saved body (96.97%) with its four psvec_set calls replaced
 * by one psvec_fill4 scores 99.49%, the fill and ps_mr rows exact. */
static inline void psvec_fill4(register void *dst, register f32 v) {
    asm {
        psq_st v, 0(dst), 0, 0
        psq_st v, 8(dst), 0, 0
        psq_st v, 16(dst), 0, 0
        psq_st v, 24(dst), 0, 0
        psq_st v, 32(dst), 0, 0
        psq_st v, 40(dst), 0, 0
    }
}

#else

/* Other compilers (ports): twelve consecutive floats = v. */
static inline void psvec_fill4(void *dst, f32 v) {
    f32 *o = (f32 *)dst;
    int i;
    for (i = 0; i < 12; i++) o[i] = v;
}

#endif  /* __MWERKS__ */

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
 * show gets a REVIEW NOTE. */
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

/* psvec_sub with the engine's typed signature: ab = a - b on Vec3s.
 * The instructions are psvec_sub's; only the parameter types differ, and MWCC's optimizer
 * sees that difference.
 *
 * Evidence (sibling kernels with retail call-site evidence, owner 2026-12-12): retail main_rel
 * coli.c coli_sweep_sphere_poly and coli_path_touches_poly keep the vertex walker passed as `b` in ONE callee-saved
 * register across two loops. MWCC (mweppc IROUseDef.c IRO_SplitLifetimes) never splits the
 * lifetime of a variable that an asm statement reads directly, and copy propagation
 * (IroPropagate.c IsPropagatable / CodeGen_PropagateIntoAsm) substitutes the caller's variable
 * into the asm only when the inline parameter has exactly the argument's type. With psvec_sub's
 * `const void *` parameters the argument copy carries a conversion, the walker's lifetime is
 * split, and both functions needed `opt_lifetimes off`. With `Vec3 *` (not `const Vec3 *`,
 * which also converts) both match with lifetimes on, and every other Vec3 call site in coli.c
 * compiles to the same bytes. */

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

#endif /* PSVEC_H */
