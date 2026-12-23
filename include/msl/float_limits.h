#ifndef MSL_FLOAT_LIMITS_H
#define MSL_FLOAT_LIMITS_H

/* The values behind NAN, HUGE_VAL and the <float.h> limits (src/dol/runtime/float.c). MSL stores their bit patterns as
 * words and reads them back as floating point, which only works on a big-endian target with 32-bit longs. */
#ifdef __MWERKS__
extern unsigned long __float_nan[];
extern unsigned long __float_huge[];
extern unsigned long __double_min[];
extern unsigned long __double_max[];
extern unsigned long __double_huge[];
extern unsigned long __extended_min[];
extern unsigned long __extended_max[];
#else
extern float __float_nan[];
extern float __float_huge[];
extern double __double_min[];
extern double __double_max[];
extern double __double_huge[];
extern double __extended_min[];
extern double __extended_max[];
#endif

#define MSL_FLOAT_NAN (*(float *)__float_nan)
#define MSL_FLOAT_HUGE (*(float *)__float_huge)
#define MSL_DOUBLE_MIN (*(double *)__double_min)
#define MSL_DOUBLE_MAX (*(double *)__double_max)
#define MSL_DOUBLE_HUGE (*(double *)__double_huge)
#define MSL_EXTENDED_MIN (*(double *)__extended_min)
#define MSL_EXTENDED_MAX (*(double *)__extended_max)

#endif
