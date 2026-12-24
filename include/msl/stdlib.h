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
void exit(int status);
void *malloc(size_t size);
void free(void *ptr);
int rand(void);
int atoi(const char *str);
double atof(const char *str);
unsigned long strtoul(const char *str, char **end, int base);

#endif
