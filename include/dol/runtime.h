#ifndef DOL_RUNTIME_H
#define DOL_RUNTIME_H

#include "msl/decimal.h"
#include "types.h"
#include "msl/file.h"

/* dol/runtime/FILE_POS.c */
long ftell(FILE *file);
int fseek(FILE *file, long offset, int file_mode);
/* dol/runtime/GCN_Mem_Alloc.c */
void *__sys_alloc(u32 size);
void __sys_free(void *block);
/* dol/runtime/__ppc_eabi_init.c */
void __init_hardware(void);
void __flush_cache(void *addr, u32 size);
void __init_user(void);
u32 _ExitProcess(void);
/* dol/runtime/abort_exit.c */
void exit(int status);
/* dol/runtime/alloc.c */
void *malloc(size_t size);
void free(void *ptr);
/* dol/runtime/ansi_files.c */
FILE *__find_unopened_file(void);
void __init_file(FILE *file, FileMode mode, char *buf, size_t size);
void __close_all(void);
s32 __flush_all(void);
s32 __flush_line_buffered_output_files(void);
/* dol/runtime/ansi_fp.c */
f64 __dec2num(const decimal *d);
/* dol/runtime/buffer_io.c */
void __prep_buffer(FILE *file);
int __load_buffer(FILE *file, size_t *bytes_loaded, int alignment);
int __flush_buffer(FILE *file, size_t *bytes_flushed);
int setvbuf(FILE *file, char *buffer, int mode, size_t size);
/* dol/runtime/critical_regions.gamecube.c */
void __kill_critical_regions(void);
void __begin_critical_region(int region);
void __end_critical_region(int region);
/* dol/runtime/direct_io.c */
size_t fread(void *dst, size_t size, size_t count, FILE *file);
size_t fwrite(const void *ptr, size_t size, size_t count, FILE *file);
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
/* dol/runtime/file_io.c */
int fclose(FILE *file);
int fflush(FILE *file);
FILE *fopen(const char *name, const char *mode);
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
/* dol/runtime/math_ppc.c */
f32 cosf(f32 x);
f32 sinf(f32 x);
f32 tanf(f32 x);
f32 powf(f32 x, f32 y);
/* dol/runtime/mem.c */
void *memchr(const void *ptr, int ch, size_t count);
void *__memrchr(const void *ptr, int ch, size_t count);
/* dol/runtime/mem_funcs.c */
void __copy_longs_aligned(void *dst, const void *src, size_t n);
void __copy_longs_rev_aligned(void *dst, const void *src, size_t n);
void __copy_longs_unaligned(void *dst, const void *src, size_t n);
void __copy_longs_rev_unaligned(void *dst, const void *src, size_t n);
/* dol/runtime/rand.c */
int rand(void);
/* dol/runtime/s_copysign.c */
f64 copysign(f64 a, f64 b);
/* dol/runtime/s_cos.c */
f64 cos_double(f64 value);
/* dol/runtime/s_floor.c */
double floor(double x);
/* dol/runtime/s_frexp.c */
double frexp(double x, int *eptr);
/* dol/runtime/s_ldexp.c */
double ldexp(double x, int exponent);
/* dol/runtime/s_modf.c */
double modf(double x, double *iptr);
/* dol/runtime/s_sin.c */
f64 sin(f64 angle);
/* dol/runtime/s_tan.c */
f64 tan(f64 value);
/* dol/runtime/scanf.c */
int __StringRead(void *context, int character, int action);
int sscanf(const char *s, const char *format, ...);
/* dol/runtime/string.c */
char *strncat(char *dst, const char *src, size_t n);
char *strchr(const char *str, int c);
char *strrchr(const char *str, int c);
char *strtok(char *string, const char *delimiters);
/* dol/runtime/strtold.c */
double atof(const char *str);
/* dol/runtime/strtoul.c */
unsigned long __strtoul(int base, int max_width, int (*read_proc)(void *, int, int), void *read_context, int *chars_scanned, int *negative, int *overflow);
unsigned long long __strtoull(int base, int max_width, int (*read_proc)(void *, int, int), void *read_context, int *chars_scanned, int *negative, int *overflow);
unsigned long strtoul(const char *str, char **end, int base);
int atoi(const char *str);
/* dol/runtime/w_acos.c */
f64 acos(f64 x);
/* dol/runtime/w_log10.c */
f64 log10(f64 x);
/* dol/runtime/w_pow.c */
f64 pow(f64 x, f64 y);
/* dol/runtime/w_sqrt.c */
double sqrt(double x);
/* dol/runtime/wchar_io.c */
int fwide(FILE *file, int mode);

#endif
