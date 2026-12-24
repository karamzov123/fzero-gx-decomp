#ifndef MSL_MATH_FUNCTIONS_H
#define MSL_MATH_FUNCTIONS_H

#include "types.h"

/* The functions of <math.h>. Apart from msl/math.h, which changes how a file that includes it loads its literals. */
f32 cosf(f32 x);
f32 sinf(f32 x);
f32 tanf(f32 x);
f32 powf(f32 x, f32 y);
f64 copysign(f64 a, f64 b);
double floor(double x);
double frexp(double x, int *eptr);
double ldexp(double x, int exponent);
double modf(double x, double *iptr);
f64 sin(f64 angle);
f64 tan(f64 value);
f64 acos(f64 x);
f64 log10(f64 x);
f64 pow(f64 x, f64 y);
double sqrt(double x);

#endif
