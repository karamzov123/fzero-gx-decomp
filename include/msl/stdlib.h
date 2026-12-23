#ifndef MSL_STDLIB_H
#define MSL_STDLIB_H

#include "types.h"

/* MSL arith.c */
typedef struct div_t {
    s32 quot;
    s32 rem;
} div_t;

div_t div(s32 numer, s32 denom);

void qsort(void *base, size_t count, size_t size, int (*compare)(const void *, const void *)); /* qsort.c */

#endif
