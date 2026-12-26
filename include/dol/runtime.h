#ifndef DOL_RUNTIME_H
#define DOL_RUNTIME_H

#include "msl/decimal.h"
#include "types.h"

typedef void (*ExitFunction)(void);
typedef int (*BsearchCompareFunc)(const void *, const void *);
void *bsearch(const void *key, const void *table_base, u32 num_members, u32 member_size, BsearchCompareFunc compare_members);

/* dol/runtime/GCN_Mem_Alloc.c */
void *__sys_alloc(u32 size);
void __sys_free(void *block);
/* dol/runtime/__ppc_eabi_init.c */
void __init_hardware(void);
void __flush_cache(void *addr, u32 size);
void __init_user(void);
u32 _ExitProcess(void);
/* dol/runtime/ansi_fp.c */
f64 __dec2num(const decimal *d);
/* dol/runtime/critical_regions.gamecube.c */
void __kill_critical_regions(void);
void __begin_critical_region(int region);
void __end_critical_region(int region);
/* dol/runtime/e_acos.c */
double __ieee754_acos(double x);
/* dol/runtime/e_log.c */
double __ieee754_log(double x);
/* dol/runtime/e_log10.c */
double __ieee754_log10(double x);
/* dol/runtime/e_pow.c */
double __ieee754_pow(double x, double y);
/* dol/runtime/e_rem_pio2.c */
int __ieee754_rem_pio2(double x, double *y);
/* dol/runtime/e_sqrt.c */
double __ieee754_sqrt(double x);
/* dol/runtime/global_destructor_chain.c */
void __destroy_global_chain(void);
/* dol/runtime/k_cos.c */
double __kernel_cos(double x, double y);
/* dol/runtime/k_rem_pio2.c */
int __kernel_rem_pio2(double *x, double *y, int x_exponent, int nx, int prec, const int *ipio2);
/* dol/runtime/k_sin.c */
f64 __kernel_sin(f64 x, f64 y, u32 mode);
/* dol/runtime/k_tan.c */
double __kernel_tan(double x, double y, int iy);
/* dol/runtime/math_api.c */
int __fpclassifyd(double x);
/* dol/runtime/mem.c */
void *__memrchr(const void *ptr, int ch, size_t count);
/* dol/runtime/mem_funcs.c */
void __copy_longs_aligned(void *dst, const void *src, size_t n);
void __copy_longs_rev_aligned(void *dst, const void *src, size_t n);
void __copy_longs_unaligned(void *dst, const void *src, size_t n);
void __copy_longs_rev_unaligned(void *dst, const void *src, size_t n);
/* dol/runtime/s_cos.c */
f64 cos_double(f64 value);
/* dol/runtime/scanf.c */
int __StringRead(void *context, int character, int action);
/* dol/runtime/strtoul.c */
unsigned long __strtoul(int base, int max_width, int (*read_proc)(void *, int, int), void *read_context, int *chars_scanned,
    int *negative, int *overflow);
unsigned long long __strtoull(int base, int max_width, int (*read_proc)(void *, int, int), void *read_context, int *chars_scanned,
    int *negative, int *overflow);

/* dol/runtime/k_rem_pio2.c */
extern const int init_jk[4];
extern const double PIo2[8];

/* dol/runtime/abort_exit.c */
extern ExitFunction __stdio_exit;

#endif
