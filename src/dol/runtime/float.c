/* MSL float.c: the bit patterns behind NAN, HUGE_VAL and the <float.h> limits. */

#include "msl/float_limits.h"

#ifdef __MWERKS__
unsigned long __float_nan[] = {0x7FFFFFFF};
unsigned long __float_huge[] = {0x7F800000};
unsigned long __double_min[] = {0x00100000, 0};
unsigned long __double_max[] = {0x7FEFFFFF, 0xFFFFFFFF};
unsigned long __double_huge[] = {0x7FF00000, 0};
unsigned long __extended_min[] = {0x00100000, 0};
unsigned long __extended_max[] = {0x7FEFFFFF, 0xFFFFFFFF};
#else
float __float_nan[] = {0.0f / 0.0f};
float __float_huge[] = {1.0f / 0.0f};
double __double_min[] = {0x1p-1022};
double __double_max[] = {0x1.fffffffffffffp1023};
double __double_huge[] = {1.0 / 0.0};
double __extended_min[] = {0x1p-1022};
double __extended_max[] = {0x1.fffffffffffffp1023};
#endif
