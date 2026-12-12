#include "types.h"

void __copy_longs_rev_unaligned(void *dst, const void *src, size_t n);
void __copy_longs_unaligned(void *dst, const void *src, size_t n);
void __copy_longs_rev_aligned(void *dst, const void *src, size_t n);
void __copy_longs_aligned(void *arg0, const void *arg1, size_t arg2);

/* WARNING: compiler-diff device, not original code: without opt_common_subs off / opt_lifetimes off __copy_longs_aligned differs (in-place byte pointers and counters split into separate webs). */
#pragma opt_common_subs off
#pragma opt_lifetimes off
void __copy_longs_aligned(void *dst, const void *src, size_t n) {
    unsigned long i, words, v2, v1;
    unsigned long *ld, *ls;
    unsigned char *cd, *cs;
    i = (-(unsigned long)dst) & 3;
    ((unsigned char *)src) = ((unsigned char *)src) - 1;
    ((unsigned char *)dst) = ((unsigned char *)dst) - 1;
    if (i) {
        n -= i;
        do
            *++(((unsigned char *)dst)) = *++(((unsigned char *)src));
        while (--i);
    }
    ls = ((unsigned long *)(((unsigned char *)src) + 1)) - 1;
    ld = ((unsigned long *)(((unsigned char *)dst) + 1)) - 1;
    i = n >> 5;
    if (i) {
        do {
            v1 = ls[1];
            v2 = ls[2];
            ld[1] = v1;
            v1 = ls[3];
            ld[2] = v2;
            v2 = ls[4];
            ld[3] = v1;
            v1 = ls[5];
            ld[4] = v2;
            v2 = ls[6];
            ld[5] = v1;
            v1 = ls[7];
            ld[6] = v2;
            v2 = ls[8];
            ld[7] = v1;
            ld[8] = v2;
            ls += 8;
            ld += 8;
        } while (--i);
    }
    words = (n >> 2) & 7;
    if (words) {
        do
            *++ld = *++ls;
        while (--words);
    }
    cs = ((unsigned char *)(ls + 1)) - 1;
    cd = ((unsigned char *)(ld + 1)) - 1;
    n &= 3;
    if (n) {
        do
            *++cd = *++cs;
        while (--n);
    }
}

#pragma opt_common_subs reset
#pragma opt_lifetimes reset

/* WARNING: compiler-diff device, not original code: without opt_common_subs off / opt_lifetimes off __copy_longs_rev_aligned differs (in-place byte pointers and counters split into separate webs). */
#pragma opt_common_subs off
#pragma opt_lifetimes off
void __copy_longs_rev_aligned(void *dst, const void *src, size_t n) {
    unsigned long i, v2, v1, blocks, words;
    ((unsigned char *)src) = ((unsigned char *)src) + n;
    ((unsigned char *)dst) = ((unsigned char *)dst) + n;
    i = ((unsigned long)((unsigned char *)dst)) & 3;
    if (i) {
        n -= i;
        do
            *--((unsigned char *)dst) = *--((unsigned char *)src);
        while (--i);
    }
    blocks = n >> 5;
    if (blocks) {
        do {
            v1 = ((unsigned long *)src)[-1];
            v2 = ((unsigned long *)src)[-2];
            ((unsigned long *)dst)[-1] = v1;
            v1 = ((unsigned long *)src)[-3];
            ((unsigned long *)dst)[-2] = v2;
            v2 = ((unsigned long *)src)[-4];
            ((unsigned long *)dst)[-3] = v1;
            v1 = ((unsigned long *)src)[-5];
            ((unsigned long *)dst)[-4] = v2;
            v2 = ((unsigned long *)src)[-6];
            ((unsigned long *)dst)[-5] = v1;
            v1 = ((unsigned long *)src)[-7];
            ((unsigned long *)dst)[-6] = v2;
            v2 = ((unsigned long *)src)[-8];
            ((unsigned long *)dst)[-7] = v1;
            ((unsigned long *)dst)[-8] = v2;
            ((unsigned long *)src) -= 8;
            ((unsigned long *)dst) -= 8;
        } while (--blocks);
    }
    words = (n >> 2) & 7;
    if (words) {
        do
            *--((unsigned long *)dst) = *--((unsigned long *)src);
        while (--words);
    }
    n &= 3;
    if (n) {
        do
            *--((unsigned char *)dst) = *--((unsigned char *)src);
        while (--n);
    }
}

#pragma opt_common_subs reset
#pragma opt_lifetimes reset

void __copy_longs_unaligned(void *dst, const void *src, size_t n) {
    unsigned long i, v1, v2;
    unsigned int src_offset, left_shift, right_shift;
    i = (-(unsigned long)dst) & 3;
    ((unsigned char *)src) = ((unsigned char *)src) - 1;
    ((unsigned char *)dst) = ((unsigned char *)dst) - 1;
    if (i) {
        n -= i;
        do
            *++(((unsigned char *)dst)) = *++(((unsigned char *)src));
        while (--i);
    }
    src_offset = ((unsigned int)(((unsigned char *)src) + 1)) & 3;
    left_shift = src_offset << 3;
    right_shift = 32 - left_shift;
    ((unsigned char *)src) -= src_offset;
    ((unsigned long *)src) = ((unsigned long *)(((unsigned char *)src) + 1)) - 1;
    ((unsigned long *)dst) = ((unsigned long *)(((unsigned char *)dst) + 1)) - 1;
    i = n >> 3;
    v1 = *++(((unsigned long *)src));
    do {
        v2 = *++(((unsigned long *)src));
        *++(((unsigned long *)dst)) = (v1 << left_shift) | (v2 >> right_shift);
        v1 = *++(((unsigned long *)src));
        *++(((unsigned long *)dst)) = (v2 << left_shift) | (v1 >> right_shift);
    } while (--i);
    if (n & 4) {
        v2 = *++(((unsigned long *)src));
        *++(((unsigned long *)dst)) = (v1 << left_shift) | (v2 >> right_shift);
    }
    ((unsigned char *)src) = ((unsigned char *)(((unsigned long *)src) + 1)) - 1;
    ((unsigned char *)dst) = ((unsigned char *)(((unsigned long *)dst) + 1)) - 1;
    n &= 3;
    if (n) {
        ((unsigned char *)src) -= 4 - src_offset;
        do
            *++(((unsigned char *)dst)) = *++(((unsigned char *)src));
        while (--n);
    }
    return;
}

void __copy_longs_rev_unaligned(void *dst, const void *src, size_t n) {
    unsigned long i, v1, v2;
    unsigned int src_offset, left_shift, right_shift;
    ((unsigned char *)src) = ((unsigned char *)src) + n;
    ((unsigned char *)dst) = ((unsigned char *)dst) + n;
    i = ((unsigned long)((unsigned char *)dst)) & 3;
    if (i) {
        n -= i;
        do
            *--((unsigned char *)dst) = *--((unsigned char *)src);
        while (--i);
    }
    src_offset = ((unsigned int)((unsigned char *)src)) & 3;
    left_shift = src_offset << 3;
    right_shift = 32 - left_shift;
    ((unsigned char *)src) += 4 - src_offset;
    i = n >> 3;
    v1 = *--((unsigned long *)src);
    do {
        v2 = *--((unsigned long *)src);
        *--((unsigned long *)dst) = (v2 << left_shift) | (v1 >> right_shift);
        v1 = *--((unsigned long *)src);
        *--((unsigned long *)dst) = (v1 << left_shift) | (v2 >> right_shift);
    } while (--i);
    if (n & 4) {
        v2 = *--((unsigned long *)src);
        *--((unsigned long *)dst) = (v2 << left_shift) | (v1 >> right_shift);
    }
    n &= 3;
    if (n) {
        ((unsigned char *)src) += src_offset;
        do
            *--((unsigned char *)dst) = *--((unsigned char *)src);
        while (--n);
    }
    return;
}
