#ifndef PSVEC_QUANT_H
#define PSVEC_QUANT_H

#include "types.h"

/* Quantized paired-single kernels (non-zero GQR). Not in psvec.h for the same reason as
 * psvec_fill.h: a new inline function there renumbers @N literals in every includer.
 *
 * These are C loops around asm statements, not hand-written functions. Update-form kernels are
 * macros, because an inline function's register parameters are copies and `psq_lu` must advance
 * the caller's pointer. The optimizer still treats the block as loop body: it hoists the constant
 * loads, adds the loop guard and unrolls (`srwi. r0, n, 2; mtctr r0; beq`, then a remainder
 * loop), so `blelr`/`beqlr` and the 4x/8x copies in retail are compiler output. A kernel's
 * physical registers are fixed; its `register` locals are colored by the allocator.
 *
 * Validated byte-exact 2026-11-07: MPVUMC_StoreIntraBlocks (psq3_row), JpegDecConvRow422ToYUY2 (psq2_merge4),
 * JpegDecConvRow444ToYUY2 (psq27_merge2). */

#ifdef __MWERKS__
/* Four qr3 pairs from src+0,4,8,12 to dst+0,2,4,6. Declaring the locals d, c, b, a gives retail's
 * ascending f0..f3. Constant offsets on src fold into the displacement. */
static inline void psq3_row(const register void *src, register void *dst) {
    register f32 d, c, b, a;
    asm {
        psq_l a, 0(src), 0, 3
        psq_l b, 4(src), 0, 3
        psq_l c, 8(src), 0, 3
        psq_l d, 12(src), 0, 3
        psq_st a, 0(dst), 0, 3
        psq_st b, 2(dst), 0, 3
        psq_st c, 4(dst), 0, 3
        psq_st d, 6(dst), 0, 3
    }
}

/* Two pairs from a and one each from b and c, scaled (ps_madd x, x, k, k0), merged, then four
 * pairs stored; every access pre-increments by 2 and uses qr2. Use with `i += 4`. */
#define psq2_merge4(d, a, b, c, k0, k1, k2, k3) \
    asm { \
        psq_lu f4, 2(a), 0, 2; \
        psq_lu f6, 2(b), 0, 2; \
        ps_madd f4, f4, k1, k0; \
        ps_madd f6, f6, k2, k0; \
        psq_lu f5, 2(a), 0, 2; \
        psq_lu f7, 2(c), 0, 2; \
        ps_madd f5, f5, k1, k0; \
        ps_madd f7, f7, k3, k0; \
        ps_merge00 f8, f4, f6; \
        ps_merge10 f4, f4, f7; \
        psq_stu f8, 2(d), 0, 2; \
        psq_stu f4, 2(d), 0, 2; \
        ps_merge01 f4, f5, f6; \
        ps_merge11 f5, f5, f7; \
        psq_stu f4, 2(d), 0, 2; \
        psq_stu f5, 2(d), 0, 2; \
    }

/* The scale pairs psq27_merge2 reads from f4 and f5, set up before the loop. */
#define psq27_merge2_setup(k1, k2, k3) \
    asm { \
        ps_merge00 f4, k1, k2; \
        ps_merge00 f5, k1, k3; \
    }

/* One pair from a (qr2) and one each from b and c (qr7), summed, scaled by f4/f5, two pairs
 * stored; every access pre-increments by 2. Use with `i += 2`. Declare the temporaries
 * t1, t2, t3 after the constants: they reuse the constants' registers once those are dead. */
#define psq27_merge2(d, a, b, c, k0, t1, t2, t3) \
    asm { \
        psq_lu t1, 2(a), 0, 2; \
        psq_lu t3, 2(c), 0, 7; \
        psq_lu t2, 2(b), 0, 7; \
        ps_sum0 t3, t3, t1, t3; \
        ps_sum1 t1, t2, t1, t2; \
        ps_merge10 t3, t3, t3; \
        ps_madd t1, t1, f4, k0; \
        ps_madd t3, t3, f5, k0; \
        psq_stu t1, 2(d), 0, 2; \
        psq_stu t3, 2(d), 0, 2; \
    }
#else
static inline void psq3_row(const void *src, void *dst) {
    const s16 *s = (const s16 *)src;
    u8 *d = (u8 *)dst;
    s32 i;
    for (i = 0; i < 8; i++) {
        s32 v = s[i];
        d[i] = (u8)(v < 0 ? 0 : (v > 255 ? 255 : v));
    }
}

static inline u8 psq_clamp_u8(f32 v) {
    s32 iv = (s32)v;
    return (u8)(iv < 0 ? 0 : (iv > 255 ? 255 : iv));
}

#define psq2_merge4(d, a, b, c, k0, k1, k2, k3) \
    do { \
        const u8 *pa_ = (const u8 *)(a) + 2; \
        const u8 *pb_ = (const u8 *)(b) + 2; \
        const u8 *pc_ = (const u8 *)(c) + 2; \
        u8 *pd_ = (u8 *)(d) + 2; \
        f32 a0 = (f32)pa_[0] * (k1) + (k0), a1 = (f32)pa_[1] * (k1) + (k0); \
        f32 a2 = (f32)pa_[2] * (k1) + (k0), a3 = (f32)pa_[3] * (k1) + (k0); \
        f32 b0 = (f32)pb_[0] * (k2) + (k0), b1 = (f32)pb_[1] * (k2) + (k0); \
        f32 c0 = (f32)pc_[0] * (k3) + (k0), c1 = (f32)pc_[1] * (k3) + (k0); \
        pd_[0] = psq_clamp_u8(a0); pd_[1] = psq_clamp_u8(b0); \
        pd_[2] = psq_clamp_u8(a1); pd_[3] = psq_clamp_u8(c0); \
        pd_[4] = psq_clamp_u8(a2); pd_[5] = psq_clamp_u8(b1); \
        pd_[6] = psq_clamp_u8(a3); pd_[7] = psq_clamp_u8(c1); \
        (a) = (void *)(pa_ + 2); \
        (b) = (void *)pb_; \
        (c) = (void *)pc_; \
        (d) = (void *)(pd_ + 6); \
    } while (0);

#define psq27_merge2_setup(k1, k2, k3) \
    f32 psq27_k1_ = (k1), psq27_k2_ = (k2), psq27_k3_ = (k3);

#define psq27_merge2(d, a, b, c, k0, t1, t2, t3) \
    do { \
        const u8 *pa_ = (const u8 *)(a) + 2; \
        const u8 *pb_ = (const u8 *)(b) + 2; \
        const u8 *pc_ = (const u8 *)(c) + 2; \
        u8 *pd_ = (u8 *)(d) + 2; \
        f32 y0 = (f32)pa_[0], y1 = (f32)pa_[1]; \
        f32 u0 = 0.5f * (f32)(pb_[0] + pb_[1]); \
        f32 v0 = 0.5f * (f32)(pc_[0] + pc_[1]); \
        (void)(t1); (void)(t2); (void)(t3); \
        pd_[0] = psq_clamp_u8(y0 * psq27_k1_ + (k0)); \
        pd_[1] = psq_clamp_u8(u0 * psq27_k2_ + (k0)); \
        pd_[2] = psq_clamp_u8(y1 * psq27_k1_ + (k0)); \
        pd_[3] = psq_clamp_u8(v0 * psq27_k3_ + (k0)); \
        (a) = (void *)pa_; \
        (b) = (void *)pb_; \
        (c) = (void *)pc_; \
        (d) = (void *)(pd_ + 2); \
    } while (0);
#endif

#endif  // PSVEC_QUANT_H
