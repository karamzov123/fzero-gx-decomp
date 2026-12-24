#include "types.h"
#include "byte_order.h"
#include "ppc_intrinsics.h"

/* --- rel/movie_module/MPVMC16_OneRefHV2.c --- */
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

void MPVMC16_OneRefHV2(MPVMCContext *context) {
    s32 ref0_pixel_a, ref1_pixel_a, ref0_pixel_b, ref1_pixel_b, ref0_pixel_c, ref1_pixel_c;
    u32 pixel_sum_a, pixel_sum_b, pixel_sum_c, pixel_sum_d, pixel_sum_e, pixel_sum_f, pixel_sum_g, pixel_sum_h;
    s32 row;
    s32 stride;
    const u8 *reference0;
    const u8 *reference1;
    u32 *destination;
    stride = context->reference_stride;
    reference0 = context->reference0;
    reference1 = context->reference1;
    destination = (u32 *)context->destination;
    for (row = 0; row < 16; row++) {
        PPC_DCBT((void *)reference1, stride);
        ref0_pixel_a = reference0[0];
        ref1_pixel_a = reference1[0];
        ref0_pixel_b = reference0[1];
        ref1_pixel_b = reference1[1];
        ref0_pixel_c = reference0[2];
        ref1_pixel_c = reference1[2];
        pixel_sum_a = (u32)ref0_pixel_a + ref0_pixel_b + ref1_pixel_a + ref1_pixel_b + 2;
        pixel_sum_b = (u32)ref0_pixel_b + ref0_pixel_c + ref1_pixel_b + ref1_pixel_c + 2;
        ref0_pixel_a = reference0[3];
        ref1_pixel_a = reference1[3];
        pixel_sum_c = (u32)ref0_pixel_c + ref0_pixel_a + ref1_pixel_c + ref1_pixel_a + 2;
        ref0_pixel_b = reference0[4];
        ref1_pixel_b = reference1[4];
        pixel_sum_d = (u32)ref0_pixel_a + ref0_pixel_b + ref1_pixel_a + ref1_pixel_b + 2;
        ref0_pixel_c = reference0[5];
        ref1_pixel_c = reference1[5];
        pixel_sum_e = (u32)ref0_pixel_b + ref0_pixel_c + ref1_pixel_b + ref1_pixel_c + 2;
        ref0_pixel_a = reference0[6];
        ref1_pixel_a = reference1[6];
        pixel_sum_f = (u32)ref0_pixel_c + ref0_pixel_a + ref1_pixel_c + ref1_pixel_a + 2;
        ref0_pixel_b = reference0[7];
        ref1_pixel_b = reference1[7];
        pixel_sum_g = (u32)ref0_pixel_a + ref0_pixel_b + ref1_pixel_a + ref1_pixel_b + 2;
        ref0_pixel_c = reference0[8];
        ref1_pixel_c = reference1[8];
        pixel_sum_h = (u32)ref0_pixel_b + ref0_pixel_c + ref1_pixel_b + ref1_pixel_c + 2;
        ref0_pixel_a = reference0[9];
        ref1_pixel_a = reference1[9];
        destination[0] = BE32(((pixel_sum_a << 22) & 0xFF000000) | ((pixel_sum_b << 14) & 0x00FF0000) |
                         ((pixel_sum_c << 6) & 0x0000FF00) | ((pixel_sum_d >> 2) & 0x000000FF));
        destination[1] = BE32(((pixel_sum_e << 22) & 0xFF000000) | ((pixel_sum_f << 14) & 0x00FF0000) |
                         ((pixel_sum_g << 6) & 0x0000FF00) | ((pixel_sum_h >> 2) & 0x000000FF));
        pixel_sum_a = (u32)ref0_pixel_c + ref0_pixel_a + ref1_pixel_c + ref1_pixel_a + 2;
        ref0_pixel_b = reference0[10];
        ref1_pixel_b = reference1[10];
        pixel_sum_b = (u32)ref0_pixel_a + ref0_pixel_b + ref1_pixel_a + ref1_pixel_b + 2;
        ref0_pixel_c = reference0[11];
        ref1_pixel_c = reference1[11];
        pixel_sum_c = (u32)ref0_pixel_b + ref0_pixel_c + ref1_pixel_b + ref1_pixel_c + 2;
        ref0_pixel_a = reference0[12];
        ref1_pixel_a = reference1[12];
        pixel_sum_d = (u32)ref0_pixel_c + ref0_pixel_a + ref1_pixel_c + ref1_pixel_a + 2;
        ref0_pixel_b = reference0[13];
        ref1_pixel_b = reference1[13];
        pixel_sum_e = (u32)ref0_pixel_a + ref0_pixel_b + ref1_pixel_a + ref1_pixel_b + 2;
        ref0_pixel_c = reference0[14];
        ref1_pixel_c = reference1[14];
        pixel_sum_f = (u32)ref0_pixel_b + ref0_pixel_c + ref1_pixel_b + ref1_pixel_c + 2;
        ref0_pixel_a = reference0[15];
        ref1_pixel_a = reference1[15];
        pixel_sum_g = (u32)ref0_pixel_c + ref0_pixel_a + ref1_pixel_c + ref1_pixel_a + 2;
        ref0_pixel_b = reference0[16];
        ref1_pixel_b = reference1[16];
        pixel_sum_h = (u32)ref0_pixel_a + ref0_pixel_b + ref1_pixel_a + ref1_pixel_b + 2;
        destination[16] = BE32(((pixel_sum_a << 22) & 0xFF000000) | ((pixel_sum_b << 14) & 0x00FF0000) |
                          ((pixel_sum_c << 6) & 0x0000FF00) | ((pixel_sum_d >> 2) & 0x000000FF));
        destination[17] = BE32(((pixel_sum_e << 22) & 0xFF000000) | ((pixel_sum_f << 14) & 0x00FF0000) |
                          ((pixel_sum_g << 6) & 0x0000FF00) | ((pixel_sum_h >> 2) & 0x000000FF));
        reference0 += stride;
        reference1 += stride;
        destination += 2;
        if (row == 7) {
            destination += 16;
        }
    }
}

void MPVMC16_OneRefH2(MPVMCContext *context) {
    s32 i;
    const u8 *s = context->reference0;
    s32 stride = context->reference_stride;
    u32 *d = (u32 *)context->destination;
    u32 neighbor_word_d, src_word_a, neighbor_word_a, src_word_b, neighbor_word_b, src_word_c, neighbor_word_c, src_word_d, aligned_word_a, aligned_word_b, aligned_word_c, aligned_word_d, aligned_word_e;
    u32 high_bits_mask = 0xFEFEFEFE;
    u32 low_bit_mask = 0x01010101;
    switch ((uintptr_t)s & 3) {
    case 0:
        for (i = 0; i < 16; i++) {
            PPC_DCBT((void *)s, stride);
            src_word_a = BE32(((const u32 *)s)[0]);
            src_word_b = BE32(((const u32 *)s)[1]);
            src_word_c = BE32(((const u32 *)s)[2]);
            src_word_d = BE32(((const u32 *)s)[3]);
            neighbor_word_a = (src_word_a << 8) | (src_word_b >> 24);
            neighbor_word_b = (src_word_b << 8) | (src_word_c >> 24);
            neighbor_word_c = (src_word_c << 8) | (src_word_d >> 24);
            neighbor_word_d = s[16];
            neighbor_word_d = (src_word_d << 8) | neighbor_word_d;
            d[0] = BE32(((src_word_a & neighbor_word_a) + (((src_word_a ^ neighbor_word_a) & high_bits_mask) >> 1) + ((src_word_a ^ neighbor_word_a) & low_bit_mask)));
            d[1] = BE32(((src_word_b & neighbor_word_b) + (((src_word_b ^ neighbor_word_b) & high_bits_mask) >> 1) + ((src_word_b ^ neighbor_word_b) & low_bit_mask)));
            d[16] = BE32(((src_word_c & neighbor_word_c) + (((src_word_c ^ neighbor_word_c) & high_bits_mask) >> 1) + ((src_word_c ^ neighbor_word_c) & low_bit_mask)));
            d[17] = BE32(((src_word_d & neighbor_word_d) + (((src_word_d ^ neighbor_word_d) & high_bits_mask) >> 1) + ((src_word_d ^ neighbor_word_d) & low_bit_mask)));
            s += stride;
            d += 2;
            if (i == 7) {
                d += 16;
            }
        }
        break;
    case 1:
        s -= 1;
        for (i = 0; i < 16; i++) {
            PPC_DCBT((void *)s, stride);
            aligned_word_a = BE32(((const u32 *)s)[0]);
            aligned_word_b = BE32(((const u32 *)s)[1]);
            aligned_word_d = BE32(((const u32 *)s)[3]);
            aligned_word_c = BE32(((const u32 *)s)[2]);
            aligned_word_e = BE32(((const u32 *)s)[4]);
            src_word_c = (aligned_word_a << 8) | (aligned_word_b >> 24);
            neighbor_word_c = (aligned_word_a << 16) | (aligned_word_b >> 16);
            d[0] = BE32(((src_word_c & neighbor_word_c) + (((src_word_c ^ neighbor_word_c) & high_bits_mask) >> 1) + ((src_word_c ^ neighbor_word_c) & low_bit_mask)));
            src_word_d = (aligned_word_b << 8) | (aligned_word_c >> 24);
            neighbor_word_b = (aligned_word_b << 16) | (aligned_word_c >> 16);
            d[1] = BE32(((src_word_d & neighbor_word_b) + (((src_word_d ^ neighbor_word_b) & high_bits_mask) >> 1) + ((src_word_d ^ neighbor_word_b) & low_bit_mask)));
            src_word_a = (aligned_word_c << 8) | (aligned_word_d >> 24);
            neighbor_word_a = (aligned_word_c << 16) | (aligned_word_d >> 16);
            d[16] = BE32(((src_word_a & neighbor_word_a) + (((src_word_a ^ neighbor_word_a) & high_bits_mask) >> 1) + ((src_word_a ^ neighbor_word_a) & low_bit_mask)));
            src_word_b = (aligned_word_d << 8) | (aligned_word_e >> 24);
            neighbor_word_b = (aligned_word_d << 16) | (aligned_word_e >> 16);
            d[17] = BE32(((src_word_b & neighbor_word_b) + (((src_word_b ^ neighbor_word_b) & high_bits_mask) >> 1) + ((src_word_b ^ neighbor_word_b) & low_bit_mask)));
            s += stride;
            d += 2;
            if (i == 7) {
                d += 16;
            }
        }
        break;
    case 2:
        s -= 2;
        for (i = 0; i < 16; i++) {
            PPC_DCBT((void *)s, stride);
            aligned_word_a = BE32(((const u32 *)s)[0]);
            aligned_word_b = BE32(((const u32 *)s)[1]);
            aligned_word_c = BE32(((const u32 *)s)[2]);
            aligned_word_d = BE32(((const u32 *)s)[3]);
            aligned_word_e = BE32(((const u32 *)s)[4]);
            src_word_c = (aligned_word_a << 16) | (aligned_word_b >> 16);
            neighbor_word_c = (aligned_word_a << 24) | (aligned_word_b >> 8);
            d[0] = BE32(((src_word_c & neighbor_word_c) + (((src_word_c ^ neighbor_word_c) & high_bits_mask) >> 1) + ((src_word_c ^ neighbor_word_c) & low_bit_mask)));
            src_word_d = (aligned_word_b << 16) | (aligned_word_c >> 16);
            neighbor_word_b = (aligned_word_b << 24) | (aligned_word_c >> 8);
            d[1] = BE32(((src_word_d & neighbor_word_b) + (((src_word_d ^ neighbor_word_b) & high_bits_mask) >> 1) + ((src_word_d ^ neighbor_word_b) & low_bit_mask)));
            src_word_a = (aligned_word_c << 16) | (aligned_word_d >> 16);
            neighbor_word_a = (aligned_word_c << 24) | (aligned_word_d >> 8);
            d[16] = BE32(((src_word_a & neighbor_word_a) + (((src_word_a ^ neighbor_word_a) & high_bits_mask) >> 1) + ((src_word_a ^ neighbor_word_a) & low_bit_mask)));
            src_word_b = (aligned_word_d << 16) | (aligned_word_e >> 16);
            neighbor_word_b = (aligned_word_d << 24) | (aligned_word_e >> 8);
            d[17] = BE32(((src_word_b & neighbor_word_b) + (((src_word_b ^ neighbor_word_b) & high_bits_mask) >> 1) + ((src_word_b ^ neighbor_word_b) & low_bit_mask)));
            s += stride;
            d += 2;
            if (i == 7) {
                d += 16;
            }
        }
        break;
    case 3:
        s -= 3;
        for (i = 0; i < 16; i++) {
            PPC_DCBT((void *)s, stride);
            src_word_a = BE32(((const u32 *)s)[0]);
            neighbor_word_a = BE32(((const u32 *)s)[1]);
            neighbor_word_b = BE32(((const u32 *)s)[2]);
            neighbor_word_c = BE32(((const u32 *)s)[3]);
            neighbor_word_d = BE32(((const u32 *)s)[4]);
            src_word_a = (src_word_a << 24) | (neighbor_word_a >> 8);
            src_word_b = (neighbor_word_a << 24) | (neighbor_word_b >> 8);
            src_word_c = (neighbor_word_b << 24) | (neighbor_word_c >> 8);
            src_word_d = (neighbor_word_c << 24) | (neighbor_word_d >> 8);
            d[0] = BE32(((src_word_a & neighbor_word_a) + (((src_word_a ^ neighbor_word_a) & high_bits_mask) >> 1) + ((src_word_a ^ neighbor_word_a) & low_bit_mask)));
            d[1] = BE32(((src_word_b & neighbor_word_b) + (((src_word_b ^ neighbor_word_b) & high_bits_mask) >> 1) + ((src_word_b ^ neighbor_word_b) & low_bit_mask)));
            d[16] = BE32(((src_word_c & neighbor_word_c) + (((src_word_c ^ neighbor_word_c) & high_bits_mask) >> 1) + ((src_word_c ^ neighbor_word_c) & low_bit_mask)));
            d[17] = BE32(((src_word_d & neighbor_word_d) + (((src_word_d ^ neighbor_word_d) & high_bits_mask) >> 1) + ((src_word_d ^ neighbor_word_d) & low_bit_mask)));
            s += stride;
            d += 2;
            if (i == 7) {
                d += 16;
            }
        }
        break;
    }
}

void MPVMC16_OneRefV2(MPVMCContext *context) {
    u32 *output;
    const u8 *reference0;
    const u8 *reference1;
    s32 stride;
    s32 row;
    u32 top0, bottom0, top1, bottom1, top2, bottom2, top3, bottom3;
    u32 tail0, tail1;
    u32 high_bits = 0xFEFEFEFE;
    u32 low_bits = 0x01010101;
    reference1 = context->reference1;
    reference0 = context->reference0;
    output = (u32 *)context->destination;
    stride = context->reference_stride;
    PPC_DCBT((void *)reference1, 0);
    switch ((unsigned long)reference0 & 3) {
    case 0:
        for (row = 0; row < 16; row++) {
            PPC_DCBT((void *)reference1, stride);
            top0 = BE32(((const u32 *)reference0)[0]);
            bottom0 = BE32(((const u32 *)reference1)[0]);
            top1 = BE32(((const u32 *)reference0)[1]);
            bottom1 = BE32(((const u32 *)reference1)[1]);
            top2 = BE32(((const u32 *)reference0)[2]);
            bottom2 = BE32(((const u32 *)reference1)[2]);
            top3 = BE32(((const u32 *)reference0)[3]);
            bottom3 = BE32(((const u32 *)reference1)[3]);
            output[0] = BE32((((top0) & (bottom0)) + ((((top0) ^ (bottom0)) & (high_bits)) >> 1) +
                         (((top0) ^ (bottom0)) & (low_bits))));
            output[1] = BE32((((top1) & (bottom1)) + ((((top1) ^ (bottom1)) & (high_bits)) >> 1) +
                         (((top1) ^ (bottom1)) & (low_bits))));
            output[16] = BE32((((top2) & (bottom2)) + ((((top2) ^ (bottom2)) & (high_bits)) >> 1) +
                          (((top2) ^ (bottom2)) & (low_bits))));
            output[17] = BE32((((top3) & (bottom3)) + ((((top3) ^ (bottom3)) & (high_bits)) >> 1) +
                          (((top3) ^ (bottom3)) & (low_bits))));
            reference0 += stride;
            reference1 += stride;
            output += 2;
            if (row == 7) {
                output += 16;
            }
        }
        break;
    case 1:
        reference0 -= 1;
        reference1 -= 1;
        for (row = 0; row < 16; row++) {
            PPC_DCBT((void *)reference1, stride);
            top1 = BE32(((const u32 *)reference0)[1]);
            bottom1 = BE32(((const u32 *)reference1)[1]);
            top2 = BE32(((const u32 *)reference0)[2]);
            bottom2 = BE32(((const u32 *)reference1)[2]);
            top3 = BE32(((const u32 *)reference0)[3]);
            bottom3 = BE32(((const u32 *)reference1)[3]);
            tail0 = reference0[16];
            tail1 = reference1[16];
            top0 = BE32(((const u32 *)reference0)[0]);
            reference0 += stride;
            bottom0 = BE32(((const u32 *)reference1)[0]);
            reference1 += stride;
            top0 = (top0 << 8) | (top1 >> 24);
            bottom0 = (bottom0 << 8) | (bottom1 >> 24);
            top1 = (top1 << 8) | (top2 >> 24);
            bottom1 = (bottom1 << 8) | (bottom2 >> 24);
            top2 = (top2 << 8) | (top3 >> 24);
            bottom2 = (bottom2 << 8) | (bottom3 >> 24);
            tail0 = (top3 << 8) | tail0;
            tail1 = (bottom3 << 8) | tail1;
            output[0] = BE32((((top0) & (bottom0)) + ((((top0) ^ (bottom0)) & (high_bits)) >> 1) +
                         (((top0) ^ (bottom0)) & (low_bits))));
            output[1] = BE32((((top1) & (bottom1)) + ((((top1) ^ (bottom1)) & (high_bits)) >> 1) +
                         (((top1) ^ (bottom1)) & (low_bits))));
            output[16] = BE32((((top2) & (bottom2)) + ((((top2) ^ (bottom2)) & (high_bits)) >> 1) +
                          (((top2) ^ (bottom2)) & (low_bits))));
            output[17] = BE32((((tail0) & (tail1)) + ((((tail0) ^ (tail1)) & (high_bits)) >> 1) +
                          (((tail0) ^ (tail1)) & (low_bits))));
            output += 2;
            if (row == 7) {
                output += 16;
            }
        }
        break;
    case 2:
        reference0 -= 2;
        reference1 -= 2;
        for (row = 0; row < 16; row++) {
            PPC_DCBT((void *)reference1, stride);
            top1 = BE32(((const u32 *)reference0)[1]);
            bottom1 = BE32(((const u32 *)reference1)[1]);
            top2 = BE32(((const u32 *)reference0)[2]);
            bottom2 = BE32(((const u32 *)reference1)[2]);
            top3 = BE32(((const u32 *)reference0)[3]);
            bottom3 = BE32(((const u32 *)reference1)[3]);
            tail0 = BE16(((const u16 *)reference0)[8]);
            tail1 = BE16(((const u16 *)reference1)[8]);
            top0 = BE32(((const u32 *)reference0)[0]);
            reference0 += stride;
            bottom0 = BE32(((const u32 *)reference1)[0]);
            reference1 += stride;
            top0 = (top0 << 16) | (top1 >> 16);
            bottom0 = (bottom0 << 16) | (bottom1 >> 16);
            top1 = (top1 << 16) | (top2 >> 16);
            bottom1 = (bottom1 << 16) | (bottom2 >> 16);
            top2 = (top2 << 16) | (top3 >> 16);
            bottom2 = (bottom2 << 16) | (bottom3 >> 16);
            tail0 = (top3 << 16) | tail0;
            tail1 = (bottom3 << 16) | tail1;
            output[0] = BE32((((top0) & (bottom0)) + ((((top0) ^ (bottom0)) & (high_bits)) >> 1) +
                         (((top0) ^ (bottom0)) & (low_bits))));
            output[1] = BE32((((top1) & (bottom1)) + ((((top1) ^ (bottom1)) & (high_bits)) >> 1) +
                         (((top1) ^ (bottom1)) & (low_bits))));
            output[16] = BE32((((top2) & (bottom2)) + ((((top2) ^ (bottom2)) & (high_bits)) >> 1) +
                          (((top2) ^ (bottom2)) & (low_bits))));
            output[17] = BE32((((tail0) & (tail1)) + ((((tail0) ^ (tail1)) & (high_bits)) >> 1) +
                          (((tail0) ^ (tail1)) & (low_bits))));
            output += 2;
            if (row == 7) {
                output += 16;
            }
        }
        break;
    case 3:
        reference0 -= 3;
        reference1 -= 3;
        for (row = 0; row < 16; row++) {
            PPC_DCBT((void *)reference1, stride);
            top1 = BE32(((const u32 *)reference0)[1]);
            bottom1 = BE32(((const u32 *)reference1)[1]);
            top2 = BE32(((const u32 *)reference0)[2]);
            bottom2 = BE32(((const u32 *)reference1)[2]);
            top3 = BE32(((const u32 *)reference0)[3]);
            bottom3 = BE32(((const u32 *)reference1)[3]);
            tail0 = BE32(((const u32 *)reference0)[4]);
            tail1 = BE32(((const u32 *)reference1)[4]);
            top0 = BE32(((const u32 *)reference0)[0]);
            reference0 += stride;
            bottom0 = BE32(((const u32 *)reference1)[0]);
            reference1 += stride;
            top0 = (top0 << 24) | (top1 >> 8);
            bottom0 = (bottom0 << 24) | (bottom1 >> 8);
            top1 = (top1 << 24) | (top2 >> 8);
            bottom1 = (bottom1 << 24) | (bottom2 >> 8);
            top2 = (top2 << 24) | (top3 >> 8);
            bottom2 = (bottom2 << 24) | (bottom3 >> 8);
            tail0 = (top3 << 24) | (tail0 >> 8);
            tail1 = (bottom3 << 24) | (tail1 >> 8);
            output[0] = BE32((((top0) & (bottom0)) + ((((top0) ^ (bottom0)) & (high_bits)) >> 1) +
                         (((top0) ^ (bottom0)) & (low_bits))));
            output[1] = BE32((((top1) & (bottom1)) + ((((top1) ^ (bottom1)) & (high_bits)) >> 1) +
                         (((top1) ^ (bottom1)) & (low_bits))));
            output[16] = BE32((((top2) & (bottom2)) + ((((top2) ^ (bottom2)) & (high_bits)) >> 1) +
                          (((top2) ^ (bottom2)) & (low_bits))));
            output[17] = BE32((((tail0) & (tail1)) + ((((tail0) ^ (tail1)) & (high_bits)) >> 1) +
                          (((tail0) ^ (tail1)) & (low_bits))));
            output += 2;
            if (row == 7) {
                output += 16;
            }
        }
        break;
    }
}

void MPVMC16_OneRef1p(MPVMCContext *context) {
    const u8 *s = context->reference0;
    PPC_DCBT((void *)s, 0);
    switch ((uintptr_t)s & 7) {
    case 0: {
        s32 stride = context->reference_stride;
        double *d = (double *)context->destination;
        u32 pitch = (u32)stride & ~7;
        const u8 *p;
        double even_left, even_right, odd_left, odd_right;
        even_left = ((const double *)s)[0];
        even_right = ((const double *)s)[1];
        p = s + pitch;
        odd_left = ((const double *)p)[0];
        odd_right = ((const double *)p)[1];
        p += pitch;
        d[0] = even_left;
        d[8] = even_right;
        even_left = ((const double *)p)[0];
        even_right = ((const double *)p)[1];
        p += pitch;
        d[1] = odd_left;
        d[9] = odd_right;
        odd_left = ((const double *)p)[0];
        odd_right = ((const double *)p)[1];
        p += pitch;
        d[2] = even_left;
        d[10] = even_right;
        even_left = ((const double *)p)[0];
        even_right = ((const double *)p)[1];
        p += pitch;
        d[3] = odd_left;
        d[11] = odd_right;
        odd_left = ((const double *)p)[0];
        odd_right = ((const double *)p)[1];
        p += pitch;
        d[4] = even_left;
        d[12] = even_right;
        even_left = ((const double *)p)[0];
        even_right = ((const double *)p)[1];
        p += pitch;
        d[5] = odd_left;
        d[13] = odd_right;
        odd_left = ((const double *)p)[0];
        odd_right = ((const double *)p)[1];
        p += pitch;
        d[6] = even_left;
        d[14] = even_right;
        even_left = ((const double *)p)[0];
        even_right = ((const double *)p)[1];
        p += pitch;
        d[7] = odd_left;
        d[15] = odd_right;
        odd_left = ((const double *)p)[0];
        odd_right = ((const double *)p)[1];
        p += pitch;
        d[16] = even_left;
        d[24] = even_right;
        even_left = ((const double *)p)[0];
        even_right = ((const double *)p)[1];
        p += pitch;
        d[17] = odd_left;
        d[25] = odd_right;
        odd_left = ((const double *)p)[0];
        odd_right = ((const double *)p)[1];
        p += pitch;
        d[18] = even_left;
        d[26] = even_right;
        even_left = ((const double *)p)[0];
        even_right = ((const double *)p)[1];
        p += pitch;
        d[19] = odd_left;
        d[27] = odd_right;
        odd_left = ((const double *)p)[0];
        odd_right = ((const double *)p)[1];
        p += pitch;
        d[20] = even_left;
        d[28] = even_right;
        even_left = ((const double *)p)[0];
        even_right = ((const double *)p)[1];
        p += pitch;
        d[21] = odd_left;
        d[29] = odd_right;
        odd_left = ((const double *)p)[0];
        odd_right = ((const double *)p)[1];
        d[22] = even_left;
        d[30] = even_right;
        d[23] = odd_left;
        d[31] = odd_right;
        break;
    }
    case 4: {
        s32 stride = context->reference_stride;
        s32 i;
        u32 *d = (u32 *)context->destination;
        u32 pitch = (u32)stride & ~3;
        const u8 *p = s;
        u32 src_word_a, src_word_b, src_word_c, src_word_d;
        for (i = 0; i < 8; i++) {
            src_word_a = BE32(((const u32 *)p)[0]);
            src_word_b = BE32(((const u32 *)p)[1]);
            src_word_c = BE32(((const u32 *)p)[2]);
            src_word_d = BE32(((const u32 *)p)[3]);
            p += pitch;
            d[0] = BE32(src_word_a);
            d[1] = BE32(src_word_b);
            d[16] = BE32(src_word_c);
            d[17] = BE32(src_word_d);
            d += 2;
        }
        d += 16;
        for (i = 0; i < 8; i++) {
            src_word_a = BE32(((const u32 *)p)[0]);
            src_word_b = BE32(((const u32 *)p)[1]);
            src_word_c = BE32(((const u32 *)p)[2]);
            src_word_d = BE32(((const u32 *)p)[3]);
            p += pitch;
            d[0] = BE32(src_word_a);
            d[1] = BE32(src_word_b);
            d[16] = BE32(src_word_c);
            d[17] = BE32(src_word_d);
            d += 2;
        }
        break;
    }
    case 2:
    case 6: {
        s32 stride = context->reference_stride;
        s32 i;
        u32 *d = (u32 *)context->destination;
        const u8 *p = s;
        u32 left_half, src_word_a, src_word_b, src_word_c, right_half;
        for (i = 0; i < 16; i++) {
            left_half = BE16(*(const u16 *)p);
            src_word_a = BE32(*(const u32 *)(p + 2));
            src_word_b = BE32(*(const u32 *)(p + 6));
            src_word_c = BE32(*(const u32 *)(p + 10));
            right_half = BE16(*(const u16 *)(p + 14));
            p += (u32)stride & ~1;
            left_half = (left_half << 16) | (src_word_a >> 16);
            src_word_a = (src_word_a << 16) | (src_word_b >> 16);
            src_word_b = (src_word_b << 16) | (src_word_c >> 16);
            src_word_c = (src_word_c << 16) | right_half;
            d[0] = BE32(left_half);
            d[1] = BE32(src_word_a);
            d[16] = BE32(src_word_b);
            d[17] = BE32(src_word_c);
            d += 2;
            if (i == 7) {
                d += 16;
            }
        }
        break;
    }
    case 1:
    case 5: {
        s32 stride;
        s32 i;
        u32 *d;
        const u8 *p = s;
        u32 src_word_a, src_word_b, src_word_c, src_word_d, b;
        d = (u32 *)context->destination;
        stride = context->reference_stride;
        for (i = 0; i < 16; i++) {
            PPC_DCBT((void *)p, stride);
            src_word_a = BE32(*(const u32 *)(p - 1));
            src_word_b = BE32(*(const u32 *)(p + 3));
            src_word_c = BE32(*(const u32 *)(p + 7));
            src_word_d = BE32(*(const u32 *)(p + 11));
            b = p[15];
            p += stride;
            src_word_a = (src_word_a << 8) | (src_word_b >> 24);
            src_word_b = (src_word_b << 8) | (src_word_c >> 24);
            src_word_c = (src_word_c << 8) | (src_word_d >> 24);
            src_word_d = (src_word_d << 8) | b;
            d[0] = BE32(src_word_a);
            d[1] = BE32(src_word_b);
            d[16] = BE32(src_word_c);
            d[17] = BE32(src_word_d);
            d += 2;
            if (i == 7) {
                d += 16;
            }
        }
        break;
    }
    case 3:
    case 7: {
        s32 stride;
        s32 i;
        u32 *d;
        const u8 *p = s;
        u32 src_word_a, src_word_b, src_word_c, src_word_d, tail_word;
        d = (u32 *)context->destination;
        stride = context->reference_stride;
        for (i = 0; i < 16; i++) {
            PPC_DCBT((void *)p, stride);
            src_word_a = BE32(*(const u32 *)(p - 3));
            src_word_b = BE32(*(const u32 *)(p + 1));
            src_word_c = BE32(*(const u32 *)(p + 5));
            src_word_d = BE32(*(const u32 *)(p + 9));
            tail_word = BE32(*(const u32 *)(p + 13));
            p += stride;
            src_word_a = (src_word_a << 24) | (src_word_b >> 8);
            src_word_b = (src_word_b << 24) | (src_word_c >> 8);
            src_word_c = (src_word_c << 24) | (src_word_d >> 8);
            src_word_d = (src_word_d << 24) | (tail_word >> 8);
            d[0] = BE32(src_word_a);
            d[1] = BE32(src_word_b);
            d[16] = BE32(src_word_c);
            d[17] = BE32(src_word_d);
            d += 2;
            if (i == 7) {
                d += 16;
            }
        }
        break;
    }
    }
}

/* --- rel/movie_module/MPVMC16_ClearFuncTbl.c --- */
typedef struct {
    u32 a;
    u32 b;
    u32 c;
    u32 d;
} Quad;

const Quad mpv_mc16_empty_funcs = {0, 0, 0, 0};

typedef struct {
    u8 pad[0x34];
    Quad q;
} MpvMc16FuncTblView;

void MPVMC16_ClearFuncTbl(MpvMc16FuncTblView *p) {
    p->q = mpv_mc16_empty_funcs;
}
