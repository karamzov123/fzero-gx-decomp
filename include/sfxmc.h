#ifndef SFXMC_H
#define SFXMC_H

#include "types.h"

/* Sofdec motion-compensation row kernel recovered from retail movie_module code.
 *
 * One 8-pixel row: four s16 coefficient pairs (GQR3) plus four u8 prediction
 * pairs (GQR4), stored back as u8 pixels (GQR4). Only inline assembly can
 * produce the displacement psq_l/psq_st forms with a non-zero GQR, so the row
 * is a helper the compiler inlines and schedules with the surrounding code
 * (same approach as psvec.h). The second row of a pair reads its coefficients
 * and prediction at larger displacements, hence the two variants. */

#ifdef __MWERKS__
static inline void sfxmc_add_row0(const register void *coef, const register void *pred, register void *dst) {
    asm {
        psq_l f0, 0x0(coef), 0, 3
        psq_l f4, 0x0(pred), 0, 4
        psq_l f1, 0x4(coef), 0, 3
        psq_l f5, 0x2(pred), 0, 4
        psq_l f2, 0x8(coef), 0, 3
        psq_l f6, 0x4(pred), 0, 4
        psq_l f3, 0xc(coef), 0, 3
        psq_l f7, 0x6(pred), 0, 4
        ps_add f0, f0, f4
        ps_add f1, f1, f5
        ps_add f2, f2, f6
        ps_add f3, f3, f7
        psq_st f0, 0x0(dst), 0, 4
        psq_st f1, 0x2(dst), 0, 4
        psq_st f2, 0x4(dst), 0, 4
        psq_st f3, 0x6(dst), 0, 4
    }
}

static inline void sfxmc_add_row1(const register void *coef, const register void *pred, register void *dst) {
    asm {
        psq_l f0, 0x10(coef), 0, 3
        psq_l f4, 0x8(pred), 0, 4
        psq_l f1, 0x14(coef), 0, 3
        psq_l f5, 0xa(pred), 0, 4
        psq_l f2, 0x18(coef), 0, 3
        psq_l f6, 0xc(pred), 0, 4
        psq_l f3, 0x1c(coef), 0, 3
        psq_l f7, 0xe(pred), 0, 4
        ps_add f0, f0, f4
        ps_add f1, f1, f5
        ps_add f2, f2, f6
        ps_add f3, f3, f7
        psq_st f0, 0x0(dst), 0, 4
        psq_st f1, 0x2(dst), 0, 4
        psq_st f2, 0x4(dst), 0, 4
        psq_st f3, 0x6(dst), 0, 4
    }
}

static inline void sfxmc_load_bias(const register void *bias) {
    asm {
        psq_l f8, 0x0(bias), 1, 0
        ps_merge11 f8, f8, f8
    }
}

static inline void sfxmc_avg_row0(const register void *pred0, const register void *pred1, register void *dst) {
    asm {
        psq_l f0, 0x0(pred0), 0, 4
        psq_l f4, 0x0(pred1), 0, 4
        psq_l f1, 0x2(pred0), 0, 4
        psq_l f5, 0x2(pred1), 0, 4
        psq_l f2, 0x4(pred0), 0, 4
        psq_l f6, 0x4(pred1), 0, 4
        psq_l f3, 0x6(pred0), 0, 4
        psq_l f7, 0x6(pred1), 0, 4
        ps_add f0, f0, f4
        ps_add f1, f1, f5
        ps_add f2, f2, f6
        ps_add f3, f3, f7
        ps_add f0, f0, f8
        ps_add f1, f1, f8
        ps_add f2, f2, f8
        ps_add f3, f3, f8
        psq_st f0, 0x0(dst), 0, 5
        psq_st f1, 0x2(dst), 0, 5
        psq_st f2, 0x4(dst), 0, 5
        psq_st f3, 0x6(dst), 0, 5
    }
}

static inline void sfxmc_avg_row1(const register void *pred0, const register void *pred1, register void *dst) {
    asm {
        psq_l f0, 0x8(pred0), 0, 4
        psq_l f4, 0x8(pred1), 0, 4
        psq_l f1, 0xa(pred0), 0, 4
        psq_l f5, 0xa(pred1), 0, 4
        psq_l f2, 0xc(pred0), 0, 4
        psq_l f6, 0xc(pred1), 0, 4
        psq_l f3, 0xe(pred0), 0, 4
        psq_l f7, 0xe(pred1), 0, 4
        ps_add f0, f0, f4
        ps_add f1, f1, f5
        ps_add f2, f2, f6
        ps_add f3, f3, f7
        ps_add f0, f0, f8
        ps_add f1, f1, f8
        ps_add f2, f2, f8
        ps_add f3, f3, f8
        psq_st f0, 0x0(dst), 0, 5
        psq_st f1, 0x2(dst), 0, 5
        psq_st f2, 0x4(dst), 0, 5
        psq_st f3, 0x6(dst), 0, 5
    }
}

static inline void sfxmc_avg_add_row0(
    const register void *coef, const register void *pred0, const register void *pred1, register void *dst) {
    asm {
        psq_l f0, 0x0(pred0), 0, 4
        psq_l f4, 0x0(pred1), 0, 4
        psq_l f1, 0x2(pred0), 0, 4
        psq_l f5, 0x2(pred1), 0, 4
        psq_l f2, 0x4(pred0), 0, 4
        psq_l f6, 0x4(pred1), 0, 4
        psq_l f3, 0x6(pred0), 0, 4
        psq_l f7, 0x6(pred1), 0, 4
        ps_add f0, f0, f4
        ps_add f1, f1, f5
        ps_add f2, f2, f6
        ps_add f3, f3, f7
        psq_l f4, 0x0(coef), 0, 5
        psq_l f5, 0x4(coef), 0, 5
        psq_l f6, 0x8(coef), 0, 5
        psq_l f7, 0xc(coef), 0, 5
        ps_add f0, f0, f8
        ps_add f1, f1, f8
        ps_add f2, f2, f8
        ps_add f3, f3, f8
        ps_add f0, f0, f4
        ps_add f1, f1, f5
        ps_add f2, f2, f6
        ps_add f3, f3, f7
        psq_st f0, 0x0(dst), 0, 5
        psq_st f1, 0x2(dst), 0, 5
        psq_st f2, 0x4(dst), 0, 5
        psq_st f3, 0x6(dst), 0, 5
    }
}

static inline void sfxmc_avg_add_row1(
    const register void *coef, const register void *pred0, const register void *pred1, register void *dst) {
    asm {
        psq_l f0, 0x8(pred0), 0, 4
        psq_l f4, 0x8(pred1), 0, 4
        psq_l f1, 0xa(pred0), 0, 4
        psq_l f5, 0xa(pred1), 0, 4
        psq_l f2, 0xc(pred0), 0, 4
        psq_l f6, 0xc(pred1), 0, 4
        psq_l f3, 0xe(pred0), 0, 4
        psq_l f7, 0xe(pred1), 0, 4
        ps_add f0, f0, f4
        ps_add f1, f1, f5
        ps_add f2, f2, f6
        ps_add f3, f3, f7
        psq_l f4, 0x10(coef), 0, 5
        psq_l f5, 0x14(coef), 0, 5
        psq_l f6, 0x18(coef), 0, 5
        psq_l f7, 0x1c(coef), 0, 5
        ps_add f0, f0, f8
        ps_add f1, f1, f8
        ps_add f2, f2, f8
        ps_add f3, f3, f8
        ps_add f0, f0, f4
        ps_add f1, f1, f5
        ps_add f2, f2, f6
        ps_add f3, f3, f7
        psq_st f0, 0x0(dst), 0, 5
        psq_st f1, 0x2(dst), 0, 5
        psq_st f2, 0x4(dst), 0, 5
        psq_st f3, 0x6(dst), 0, 5
    }
}

#else
static f32 sfxmc_bias_val;

static inline u8 sfxmc_clamp_u8(s32 v) {
    if (v < 0) {
        return 0;
    }
    if (v > 255) {
        return 255;
    }
    return (u8)v;
}

static inline void sfxmc_load_bias(const void *bias) {
    sfxmc_bias_val = *(const f32 *)bias;
}

static inline void sfxmc_add_row0(const void *coef, const void *pred, void *dst) {
    const s16 *c = (const s16 *)coef;
    const u8 *p = (const u8 *)pred;
    u8 *d = (u8 *)dst;
    s32 i;
    for (i = 0; i < 8; i++) {
        d[i] = sfxmc_clamp_u8((s32)p[i] + (s32)c[i]);
    }
}

static inline void sfxmc_add_row1(const void *coef, const void *pred, void *dst) {
    sfxmc_add_row0((const s16 *)coef + 8, (const u8 *)pred + 8, dst);
}

static inline void sfxmc_avg_row0(const void *pred0, const void *pred1, void *dst) {
    const u8 *pred_bytes_a = (const u8 *)pred0;
    const u8 *pred_bytes_b = (const u8 *)pred1;
    u8 *d = (u8 *)dst;
    s32 bias = (s32)sfxmc_bias_val;
    s32 i;
    for (i = 0; i < 8; i++) {
        d[i] = sfxmc_clamp_u8(((s32)pred_bytes_a[i] + (s32)pred_bytes_b[i] + bias) >> 1);
    }
}

static inline void sfxmc_avg_row1(const void *pred0, const void *pred1, void *dst) {
    sfxmc_avg_row0((const u8 *)pred0 + 8, (const u8 *)pred1 + 8, dst);
}

static inline void sfxmc_avg_add_row0(const void *coef, const void *pred0, const void *pred1, void *dst) {
    const s16 *c = (const s16 *)coef;
    const u8 *pred_bytes_a = (const u8 *)pred0;
    const u8 *pred_bytes_b = (const u8 *)pred1;
    u8 *d = (u8 *)dst;
    s32 bias = (s32)sfxmc_bias_val;
    s32 i;
    for (i = 0; i < 8; i++) {
        d[i] = sfxmc_clamp_u8((((s32)pred_bytes_a[i] + (s32)pred_bytes_b[i] + bias) >> 1) + (s32)c[i]);
    }
}

static inline void sfxmc_avg_add_row1(const void *coef, const void *pred0, const void *pred1, void *dst) {
    sfxmc_avg_add_row0((const s16 *)coef + 8, (const u8 *)pred0 + 8, (const u8 *)pred1 + 8, dst);
}
#endif

#endif
