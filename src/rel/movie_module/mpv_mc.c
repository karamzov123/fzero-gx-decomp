#include "types.h"
#include "byte_order.h"
#include "ppc_intrinsics.h"
#include "sofdec/mpvmc_ppc_h2.h"
#include "sofdec/mpvmc_ppc.h"

/* --- rel/movie_module/MPVMC08_OneRefHV2.c --- */
/* --- rel/movie_module/MPVMC08_OneRefHV2.c --- */
typedef struct MPVMCContext MPVMCContext;

typedef void (*MPVMCFunction)(MPVMCContext *context);

struct MPVMCContext {
    MPVMCFunction functions08[4];
    u8 gap_and_block_output[8];
    u8 *destination;
    u32 block_stride;
    s32 reference_stride;
    const u8 *reference0;
    const u8 *reference1;
    u8 unused_bytes[8];
    MPVMCFunction functions16[4];
};

void MPVMC08_OneRefHV2(MPVMCContext *context) {
    s32 row;
    s32 stride;
    const u8 *reference0;
    const u8 *reference1;
    u32 *destination;
    s32 top0, bottom0, top1, bottom1, top2, bottom2;
    u32 sum0, sum1, sum2, sum3, sum4, sum5, sum6, sum7;
    stride = context->reference_stride;
    reference0 = context->reference0;
    reference1 = context->reference1;
    destination = (u32 *)context->destination;
    for (row = 0; row < 8; row++) {
        top0 = reference0[0];
        bottom0 = reference1[0];
        PPC_DCBT((void *)reference1, stride);
        top1 = reference0[1];
        bottom1 = reference1[1];
        sum0 = (u32)top0 + (u32)top1 + (u32)bottom0 + (u32)bottom1 + 2;
        top2 = reference0[2];
        bottom2 = reference1[2];
        sum1 = (u32)top1 + (u32)top2 + (u32)bottom1 + (u32)bottom2 + 2;
        top0 = reference0[3];
        bottom0 = reference1[3];
        sum2 = (u32)top2 + (u32)top0 + (u32)bottom2 + (u32)bottom0 + 2;
        top1 = reference0[4];
        bottom1 = reference1[4];
        sum3 = (u32)top0 + (u32)top1 + (u32)bottom0 + (u32)bottom1 + 2;
        top2 = reference0[5];
        bottom2 = reference1[5];
        sum4 = (u32)top1 + (u32)top2 + (u32)bottom1 + (u32)bottom2 + 2;
        top0 = reference0[6];
        bottom0 = reference1[6];
        sum5 = (u32)top2 + (u32)top0 + (u32)bottom2 + (u32)bottom0 + 2;
        top1 = reference0[7];
        bottom1 = reference1[7];
        sum6 = (u32)top0 + (u32)top1 + (u32)bottom0 + (u32)bottom1 + 2;
        top2 = reference0[8];
        bottom2 = reference1[8];
        sum7 = (u32)top1 + (u32)top2 + (u32)bottom1 + (u32)bottom2 + 2;
        destination[0] = BE32((((sum0 << 22) & 0xFF000000) | ((sum1 << 14) & 0x00FF0000) |
                          ((sum2 << 6) & 0x0000FF00) | ((sum3 >> 2) & 0x000000FF)));
        destination[1] = BE32((((sum4 << 22) & 0xFF000000) | ((sum5 << 14) & 0x00FF0000) |
                          ((sum6 << 6) & 0x0000FF00) | ((sum7 >> 2) & 0x000000FF)));
        reference0 += stride;
        reference1 += stride;
        destination += 2;
    }
}

/* --- rel/movie_module/MPVMC08_OneRefH2.c --- */
/* MPVMC08_OneRefH2: 8x8 chroma block from one reference with horizontal half-pel interpolation.
 * The kernel is chosen by the source address modulo 4 (see sofdec/mpvmc_ppc_h2.h). The register
 * variables are declared in the order that gives retail's registers. */
void MPVMC08_OneRefH2(MPVMCContext *context) {
    register u32 y;
    register s32 stride;
    register u32 A;
    register u32 B;
    register u32 *d;
    register const u8 *s;
    register u32 C;
    register u32 D;
    register u32 x;
    register u32 high_bits_mask;
    register u32 low_bit_mask;
    s32 i;

    s = context->reference0;
    high_bits_mask = 0xFEFEFEFE;
    low_bit_mask = 0x01010101;
    d = (u32 *)context->destination;
    stride = context->reference_stride;
    switch ((uintptr_t)s & 3) {
    case 0:
        for (i = 0; i < 4; i++) {
            MPVMC08_H2_ROWS_AL0(s, stride, d, high_bits_mask, low_bit_mask, A, B, C, D, x, y);
        }
        break;
    case 1:
        s -= 1;
        for (i = 0; i < 4; i++) {
            MPVMC08_H2_ROWS_AL1(s, stride, d, high_bits_mask, low_bit_mask, A, B, C, D, x, y);
        }
        break;
    case 2:
        s -= 2;
        for (i = 0; i < 4; i++) {
            MPVMC08_H2_ROWS_AL2(s, stride, d, high_bits_mask, low_bit_mask, A, B, C, D, x, y);
        }
        break;
    case 3:
        s -= 3;
        for (i = 0; i < 4; i++) {
            MPVMC08_H2_ROWS_AL3(s, stride, d, high_bits_mask, low_bit_mask, A, B, C, D, x, y);
        }
        break;
    }
}

static inline u32 mpvmc_avg_masked(u32 w, u32 a, u32 high_bits_mask, u32 low_bit_mask) {
    u32 x = w ^ a;
    return (w & a) + ((x & high_bits_mask) >> 1) + (x & low_bit_mask);
}

void MPVMC08_OneRefV2(MPVMCContext *context) {
    s32 row;
    u32 *destination;
    const u8 *reference0;
    const u8 *reference1;
    s32 stride;
    u32 src_word_a, ref1_word_a, src_word_b, ref1_word_b, src_word_c, ref1_word_c;
    u32 high_bits_mask = 0xFEFEFEFE;
    u32 low_bit_mask = 0x01010101;
    reference0 = context->reference0;
    reference1 = context->reference1;
    destination = (u32 *)context->destination;
    stride = context->reference_stride;
    switch ((uintptr_t)reference0 & 3) {
    case 0:
        for (row = 0; row < 8; row++) {
            src_word_a = BE32(((const u32 *)reference0)[0]);
            ref1_word_a = BE32(((const u32 *)reference1)[0]);
            src_word_b = BE32(((const u32 *)reference0)[1]);
            ref1_word_b = BE32(((const u32 *)reference1)[1]);
            destination[0] = BE32(mpvmc_avg_masked(src_word_a, ref1_word_a, high_bits_mask, low_bit_mask));
            destination[1] = BE32(mpvmc_avg_masked(src_word_b, ref1_word_b, high_bits_mask, low_bit_mask));
            reference0 += stride;
            reference1 += stride;
            destination += 2;
        }
        break;
    case 1:
        reference0 -= 1;
        reference1 -= 1;
        for (row = 0; row < 8; row++) {
            src_word_b = BE32(((const u32 *)reference0)[1]);
            ref1_word_b = BE32(((const u32 *)reference1)[1]);
            src_word_a = BE32(((const u32 *)reference0)[0]);
            src_word_c = reference0[8];
            reference0 += stride;
            ref1_word_a = BE32(((const u32 *)reference1)[0]);
            ref1_word_c = reference1[8];
            reference1 += stride;
            src_word_a = (src_word_a << 8) | (src_word_b >> 24);
            ref1_word_a = (ref1_word_a << 8) | (ref1_word_b >> 24);
            src_word_c = (src_word_b << 8) | src_word_c;
            ref1_word_c = (ref1_word_b << 8) | ref1_word_c;
            destination[0] = BE32(mpvmc_avg_masked(src_word_a, ref1_word_a, high_bits_mask, low_bit_mask));
            destination[1] = BE32(mpvmc_avg_masked(src_word_c, ref1_word_c, high_bits_mask, low_bit_mask));
            destination += 2;
        }
        break;
    case 2:
        reference0 -= 2;
        reference1 -= 2;
        for (row = 0; row < 8; row++) {
            src_word_b = BE32(((const u32 *)reference0)[1]);
            ref1_word_b = BE32(((const u32 *)reference1)[1]);
            src_word_a = BE32(((const u32 *)reference0)[0]);
            src_word_c = BE16(((const u16 *)reference0)[4]);
            reference0 += stride;
            ref1_word_a = BE32(((const u32 *)reference1)[0]);
            ref1_word_c = BE16(((const u16 *)reference1)[4]);
            reference1 += stride;
            src_word_a = (src_word_a << 16) | (src_word_b >> 16);
            ref1_word_a = (ref1_word_a << 16) | (ref1_word_b >> 16);
            src_word_c = (src_word_b << 16) | src_word_c;
            ref1_word_c = (ref1_word_b << 16) | ref1_word_c;
            destination[0] = BE32(mpvmc_avg_masked(src_word_a, ref1_word_a, high_bits_mask, low_bit_mask));
            destination[1] = BE32(mpvmc_avg_masked(src_word_c, ref1_word_c, high_bits_mask, low_bit_mask));
            destination += 2;
        }
        break;
    case 3:
        reference0 -= 3;
        reference1 -= 3;
        for (row = 0; row < 8; row++) {
            src_word_b = BE32(((const u32 *)reference0)[1]);
            ref1_word_b = BE32(((const u32 *)reference1)[1]);
            src_word_a = BE32(((const u32 *)reference0)[0]);
            src_word_c = BE32(((const u32 *)reference0)[2]);
            reference0 += stride;
            ref1_word_a = BE32(((const u32 *)reference1)[0]);
            ref1_word_c = BE32(((const u32 *)reference1)[2]);
            reference1 += stride;
            src_word_a = (src_word_a << 24) | (src_word_b >> 8);
            ref1_word_a = (ref1_word_a << 24) | (ref1_word_b >> 8);
            src_word_c = (src_word_b << 24) | (src_word_c >> 8);
            ref1_word_c = (ref1_word_b << 24) | (ref1_word_c >> 8);
            destination[0] = BE32(mpvmc_avg_masked(src_word_a, ref1_word_a, high_bits_mask, low_bit_mask));
            destination[1] = BE32(mpvmc_avg_masked(src_word_c, ref1_word_c, high_bits_mask, low_bit_mask));
            destination += 2;
        }
        break;
    }
}

/* --- rel/movie_module/MPVMC08_OneRef1p.c --- */
/* MPVMC08_OneRef1p: copies an 8x8 chroma block from one reference with no interpolation. The kernel
 * is chosen by the source address modulo 8 (see sofdec/mpvmc_ppc.h). */
void MPVMC08_OneRef1p(MPVMCContext *context) {
    register const u8 *s = context->reference0;
    PPC_DCBT((void *)s, 0);
    switch ((uintptr_t)s & 7) {
    case 0: {
        MPVMC08_COPY_AL0(context, s);
        break;
    }
    case 4: {
        MPVMC08_COPY_AL4(context, s);
        break;
    }
    case 2:
    case 6: {
        MPVMC08_COPY_AL2(context, s);
        break;
    }
    case 1:
    case 5: {
        MPVMC08_COPY_AL1(context, s);
        break;
    }
    case 3:
    case 7: {
        MPVMC08_COPY_AL3(context, s);
        break;
    }
    }
}

/* --- rel/movie_module/MPVMC08_ClearFuncTbl.c --- */
typedef struct {
    unsigned int function0;
    unsigned int function1;
    unsigned int function2;
    unsigned int function3;
} MpvMc08FuncTbl;

const MpvMc08FuncTbl mpv_mc08_empty_funcs __attribute__((aligned(8))) = { 0 };

void MPVMC08_ClearFuncTbl(MpvMc08FuncTbl *param) {
    *param = mpv_mc08_empty_funcs;
}
