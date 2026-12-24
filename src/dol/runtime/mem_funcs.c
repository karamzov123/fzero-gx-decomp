/* MSL block copies, shared by memcpy and memmove (from zeldaret/tp, CC0). */
#include "types.h"

void __copy_longs_aligned(void *dst, const void *src, size_t n);
void __copy_longs_rev_aligned(void *dst, const void *src, size_t n);
void __copy_longs_unaligned(void *dst, const void *src, size_t n);
void __copy_longs_rev_unaligned(void *dst, const void *src, size_t n);

#ifdef __MWERKS__
#define cps ((unsigned char *)src)
#define cpd ((unsigned char *)dst)
#define lps ((unsigned long *)src)
#define lpd ((unsigned long *)dst)
#define deref_auto_inc(p) *++(p)

void __copy_longs_aligned(void *dst, const void *src, size_t n) {
    unsigned long i;

    i = (-(unsigned long)dst) & 3;

    cps = ((unsigned char *)src) - 1;
    cpd = ((unsigned char *)dst) - 1;

    if (i) {
        n -= i;

        do
            deref_auto_inc(cpd) = deref_auto_inc(cps);
        while (--i);
    }

    lps = ((unsigned long *)(cps + 1)) - 1;
    lpd = ((unsigned long *)(cpd + 1)) - 1;

    i = n >> 5;

    if (i)
        do {
            deref_auto_inc(lpd) = deref_auto_inc(lps);
            deref_auto_inc(lpd) = deref_auto_inc(lps);
            deref_auto_inc(lpd) = deref_auto_inc(lps);
            deref_auto_inc(lpd) = deref_auto_inc(lps);
            deref_auto_inc(lpd) = deref_auto_inc(lps);
            deref_auto_inc(lpd) = deref_auto_inc(lps);
            deref_auto_inc(lpd) = deref_auto_inc(lps);
            deref_auto_inc(lpd) = deref_auto_inc(lps);
        } while (--i);

    i = (n & 31) >> 2;

    if (i)
        do
            deref_auto_inc(lpd) = deref_auto_inc(lps);
        while (--i);

    cps = ((unsigned char *)(lps + 1)) - 1;
    cpd = ((unsigned char *)(lpd + 1)) - 1;

    n &= 3;

    if (n)
        do
            deref_auto_inc(cpd) = deref_auto_inc(cps);
        while (--n);
}

void __copy_longs_rev_aligned(void *dst, const void *src, size_t n) {
    unsigned long i;

    cps = ((unsigned char *)src) + n;
    cpd = ((unsigned char *)dst) + n;

    i = ((unsigned long)cpd) & 3;

    if (i) {
        n -= i;

        do
            *--cpd = *--cps;
        while (--i);
    }

    i = n >> 5;

    if (i)
        do {
            *--lpd = *--lps;
            *--lpd = *--lps;
            *--lpd = *--lps;
            *--lpd = *--lps;
            *--lpd = *--lps;
            *--lpd = *--lps;
            *--lpd = *--lps;
            *--lpd = *--lps;
        } while (--i);

    i = (n & 31) >> 2;

    if (i)
        do
            *--lpd = *--lps;
        while (--i);

    n &= 3;

    if (n)
        do
            *--cpd = *--cps;
        while (--n);
}

void __copy_longs_unaligned(void *dst, const void *src, size_t n) {
    unsigned long i, first_word, second_word;
    unsigned int src_offset, left_shift, right_shift;

    i = (-(unsigned long)dst) & 3;

    cps = ((unsigned char *)src) - 1;
    cpd = ((unsigned char *)dst) - 1;

    if (i) {
        n -= i;

        do
            deref_auto_inc(cpd) = deref_auto_inc(cps);
        while (--i);
    }

    src_offset = ((unsigned int)(cps + 1)) & 3;

    left_shift = src_offset << 3;
    right_shift = 32 - left_shift;

    cps -= src_offset;

    lps = ((unsigned long *)(cps + 1)) - 1;
    lpd = ((unsigned long *)(cpd + 1)) - 1;

    i = n >> 3;

    first_word = deref_auto_inc(lps);

    do {
        second_word = deref_auto_inc(lps);
        deref_auto_inc(lpd) = (first_word << left_shift) | (second_word >> right_shift);
        first_word = deref_auto_inc(lps);
        deref_auto_inc(lpd) = (second_word << left_shift) | (first_word >> right_shift);
    } while (--i);

    if (n & 4) {
        second_word = deref_auto_inc(lps);
        deref_auto_inc(lpd) = (first_word << left_shift) | (second_word >> right_shift);
    }

    cps = ((unsigned char *)(lps + 1)) - 1;
    cpd = ((unsigned char *)(lpd + 1)) - 1;

    n &= 3;

    if (n) {
        cps -= 4 - src_offset;
        do
            deref_auto_inc(cpd) = deref_auto_inc(cps);
        while (--n);
    }
}

void __copy_longs_rev_unaligned(void *dst, const void *src, size_t n) {
    unsigned long i, first_word, second_word;
    unsigned int src_offset, left_shift, right_shift;

    cps = ((unsigned char *)src) + n;
    cpd = ((unsigned char *)dst) + n;

    i = ((unsigned long)cpd) & 3;

    if (i) {
        n -= i;

        do
            *--cpd = *--cps;
        while (--i);
    }

    src_offset = ((unsigned int)cps) & 3;

    left_shift = src_offset << 3;
    right_shift = 32 - left_shift;

    cps += 4 - src_offset;

    i = n >> 3;

    first_word = *--lps;

    do {
        second_word = *--lps;
        *--lpd = (second_word << left_shift) | (first_word >> right_shift);
        first_word = *--lps;
        *--lpd = (first_word << left_shift) | (second_word >> right_shift);
    } while (--i);

    if (n & 4) {
        second_word = *--lps;
        *--lpd = (second_word << left_shift) | (first_word >> right_shift);
    }

    n &= 3;

    if (n) {
        cps += src_offset;
        do
            *--cpd = *--cps;
        while (--n);
    }
}
#else
void __copy_longs_aligned(void *dst, const void *src, size_t n) {
    unsigned char *d = (unsigned char *)dst;
    const unsigned char *s = (const unsigned char *)src;
    while (n-- > 0) {
        *d++ = *s++;
    }
}

void __copy_longs_rev_aligned(void *dst, const void *src, size_t n) {
    unsigned char *d = (unsigned char *)dst + n;
    const unsigned char *s = (const unsigned char *)src + n;
    while (n-- > 0) {
        *--d = *--s;
    }
}

void __copy_longs_unaligned(void *dst, const void *src, size_t n) {
    __copy_longs_aligned(dst, src, n);
}

void __copy_longs_rev_unaligned(void *dst, const void *src, size_t n) {
    __copy_longs_rev_aligned(dst, src, n);
}
#endif
