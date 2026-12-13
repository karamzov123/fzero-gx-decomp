/* MSL C qsort.c (Metrowerks runtime library): heap sort. */
#include "types.h"

#define table_ptr(i) ((char *)table_base + member_size * ((i) - 1))

#define swap(dst, src, sz)                                                                         \
    do {                                                                                           \
        char *p;                                                                                   \
        char *q;                                                                                   \
        size_t n = sz;                                                                             \
        long tmp;                                                                                  \
                                                                                                   \
        for (p = (char *)src - 1, q = (char *)dst - 1, n++; --n;) {                                \
            tmp = *++q;                                                                            \
            *q = *++p;                                                                             \
            *p = tmp;                                                                              \
        }                                                                                          \
    } while (0)

void qsort(void *table_base, size_t num_members, size_t member_size,
           int (*compare_members)(const void *, const void *)) {
    size_t l, r, j;
    char *lp, *rp, *ip, *jp, *kp;

    if (num_members < 2) {
        return;
    }

    r = num_members;
    l = (r / 2) + 1;
    lp = table_ptr(l);
    rp = table_ptr(r);

    for (;;) {
        if (l > 1) {
            l--;
            lp -= member_size;
        } else {
            swap(lp, rp, member_size);

            if (--r == 1) {
                return;
            }

            rp -= member_size;
        }

        j = l;
        jp = table_ptr(j);

        while (j * 2 <= r) {
            j *= 2;
            ip = jp;
            jp = table_ptr(j);

            if (j < r) {
                kp = jp + member_size;

                if ((*compare_members)(jp, kp) < 0) {
                    jp = kp;
                    j++;
                }
            }

            if ((*compare_members)(ip, jp) < 0) {
                swap(ip, jp, member_size);
            } else {
                break;
            }
        }
    }
}
