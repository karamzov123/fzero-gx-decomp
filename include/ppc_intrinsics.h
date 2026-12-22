#ifndef PPC_INTRINSICS_H
#define PPC_INTRINSICS_H

#include "types.h"

/* Portable wrappers for CodeWarrior PowerPC compiler intrinsics (R4 platform boundary).
 *
 * Under __MWERKS__, every wrapper is a pure macro expanding directly to the CodeWarrior
 * intrinsic so retail codegen and MWCC's anonymous literal numbering are unchanged.
 * Under other compilers (ports), each wrapper maps to a plain-C implementation with
 * identical semantics. */

#ifdef __MWERKS__

#define PPC_FABS(x) __fabs(x)
#define PPC_FABSF(x) __fabsf(x)
#define PPC_FMADDS(a, b, c) __fmadds((a), (b), (c))
#define PPC_FRSQRTE(x) __frsqrte(x)
#define PPC_ABS(x) __abs(x)
#define PPC_CNTLZW(x) __cntlzw(x)
#define PPC_RLWINM(x, sh, mb, me) __rlwinm((x), (sh), (mb), (me))
#define PPC_RLWNM(x, sh, mb, me) __rlwnm((x), (sh), (mb), (me))
#define PPC_RLWIMI(dst, src, sh, mb, me) __rlwimi((dst), (src), (sh), (mb), (me))
#define PPC_LWBRX(base, off) __lwbrx((base), (off))
#define PPC_LHBRX(base, off) __lhbrx((base), (off))
#define PPC_STWBRX(val, base, off) __stwbrx((val), (base), (off))
#define PPC_DCBZ(base, off) __dcbz((base), (off))
#define PPC_DCBT(base, off) __dcbt((base), (off))
#define PPC_DCBF(base, off) __dcbf((base), (off))
#define PPC_SYNC() __sync()

#else

/* No host <math.h> / <string.h>: the game declares its own libc (MSL), and the host headers'
   prototypes conflict with those declarations. Compiler builtins need no header. */
#include <stddef.h>
#include <stdint.h>

static inline f64 ppc_fabs(f64 x) {
    return __builtin_fabs(x);
}

static inline f32 ppc_fabsf(f32 x) {
    return (f32)__builtin_fabs((f64)x);
}

static inline f64 ppc_frsqrte(f64 x) {
    return 1.0 / __builtin_sqrt(x);
}

static inline s32 ppc_abs(s32 x) {
    return x < 0 ? -x : x;
}

static inline u32 ppc_cntlzw(u32 x) {
    u32 n = 0;
    if (x == 0) {
        return 32;
    }
    while ((x & 0x80000000U) == 0) {
        x <<= 1;
        n++;
    }
    return n;
}

static inline u32 ppc_rlwnm(u32 x, u32 sh, u32 mb, u32 me) {
    u32 s = sh & 31U;
    u32 rot = s ? ((x << s) | (x >> (32U - s))) : x;
    u32 m_begin = 0xFFFFFFFFU >> (mb & 31U);
    u32 m_end = 0xFFFFFFFFU << (31U - (me & 31U));
    u32 mask = ((mb & 31U) <= (me & 31U)) ? (m_begin & m_end) : (m_begin | m_end);
    return rot & mask;
}

static inline u32 ppc_rlwimi(u32 dst, u32 src, u32 sh, u32 mb, u32 me) {
    u32 mask = ppc_rlwnm(0xFFFFFFFFU, 0, mb, me);
    return (dst & ~mask) | ppc_rlwnm(src, sh, mb, me);
}

static inline u32 ppc_lwbrx(const void *base, s32 off) {
    const u8 *p = (const u8 *)base + off;
    return ((u32)p[0]) | ((u32)p[1] << 8) | ((u32)p[2] << 16) | ((u32)p[3] << 24);
}

static inline u16 ppc_lhbrx(const void *base, s32 off) {
    const u8 *p = (const u8 *)base + off;
    return (u16)(((u32)p[0]) | ((u32)p[1] << 8));
}

static inline void ppc_stwbrx(u32 val, void *base, s32 off) {
    u8 *p = (u8 *)base + off;
    p[0] = (u8)(val & 0xFFU);
    p[1] = (u8)((val >> 8) & 0xFFU);
    p[2] = (u8)((val >> 16) & 0xFFU);
    p[3] = (u8)((val >> 24) & 0xFFU);
}

static inline void ppc_dcbz(void *base, s32 off) {
    uintptr_t addr = ((uintptr_t)((u8 *)base + off)) & ~(uintptr_t)31;
    __builtin_memset((void *)addr, 0, 32);
}

static inline void ppc_dcbt(const void *base, s32 off) {
    (void)base;
    (void)off;
}

#define PPC_FABS(x) ppc_fabs((f64)(x))
#define PPC_FABSF(x) ppc_fabsf((f32)(x))
#define PPC_FMADDS(a, b, c) __builtin_fmaf((f32)(a), (f32)(b), (f32)(c))
#define PPC_FRSQRTE(x) ppc_frsqrte((f64)(x))
#define PPC_ABS(x) ppc_abs((s32)(x))
#define PPC_CNTLZW(x) ppc_cntlzw((u32)(x))
#define PPC_RLWINM(x, sh, mb, me) ppc_rlwnm((u32)(x), (u32)(sh), (u32)(mb), (u32)(me))
#define PPC_RLWNM(x, sh, mb, me) ppc_rlwnm((u32)(x), (u32)(sh), (u32)(mb), (u32)(me))
#define PPC_RLWIMI(dst, src, sh, mb, me) ppc_rlwimi((dst), (src), (sh), (mb), (me))
#define PPC_LWBRX(base, off) ppc_lwbrx((base), (off))
#define PPC_LHBRX(base, off) ppc_lhbrx((base), (off))
#define PPC_STWBRX(val, base, off) ppc_stwbrx((u32)(val), (base), (off))
#define PPC_DCBZ(base, off) ppc_dcbz((base), (off))
#define PPC_DCBT(base, off) ppc_dcbt((base), (off))
#define PPC_DCBF(base, off) ((void)(base), (void)(off)) /* host caches are coherent */
#define PPC_SYNC() __sync_synchronize()

#endif

#endif
