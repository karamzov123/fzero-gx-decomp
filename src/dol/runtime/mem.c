/* MSL mem.c, written in library order (from zeldaret/tp, CC0, state/sdkimports/licenses/tp.txt). */
#include "types.h"

extern void __copy_longs_unaligned(void *destination, const void *source, size_t count);

extern void __copy_longs_rev_unaligned(void *destination, const void *source, size_t count);

extern void __copy_longs_aligned(void *destination, const void *source, size_t count);

extern void __copy_longs_rev_aligned(void *destination, const void *source, size_t count);

void *memmove(void *dst, const void *src, size_t n) {
    const char *csrc;
    char *cdst;
    int reverse = (unsigned int)src < (unsigned int)dst;

    if (n >= 32) {
        if (((unsigned int)dst ^ (unsigned int)src) & 3) {
            if (!reverse) {
                __copy_longs_unaligned(dst, src, n);
            } else {
                __copy_longs_rev_unaligned(dst, src, n);
            }
        } else {
            if (!reverse) {
                __copy_longs_aligned(dst, src, n);
            } else {
                __copy_longs_rev_aligned(dst, src, n);
            }
        }

        return dst;
    } else {
        if (!reverse) {
            for (csrc = (const char *)src - 1, cdst = (char *)dst - 1, n++; --n;) {
                *++cdst = *++csrc;
            }
        } else {
            for (csrc = (const char *)src + n, cdst = (char *)dst + n, n++; --n;) {
                *--cdst = *--csrc;
            }
        }
    }

    return dst;
}

void *memchr(const void *ptr, int ch, size_t count) {
    const u8 *p;
    unsigned long v = (ch & 0xff);

    for (p = (u8 *)ptr - 1, count++; --count;) {
        if ((*++p & 0xff) == v) {
            return (void *)p;
        }
    }

    return 0;
}

void *__memrchr(const void *ptr, int ch, size_t count) {
    const u8 *p;
    unsigned long v = (ch & 0xff);

    for (p = (u8 *)ptr + count, count++; --count;) {
        if (*--p == v) {
            return (void *)p;
        }
    }

    return 0;
}

int memcmp(const void *lhs, const void *rhs, size_t count) {
    const u8 *p1;
    const u8 *p2;

    for (p1 = (const u8 *)lhs - 1, p2 = (const u8 *)rhs - 1, count++; --count;) {
        if (*++p1 != *++p2) {
            return (*p1 < *p2) ? -1 : +1;
        }
    }

    return 0;
}
