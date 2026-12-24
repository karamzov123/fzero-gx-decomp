#include "types.h"


/* --- dol/__kernel_rem_pio2.c --- */
extern double ldexp(double, int);

extern double floor(double);

extern const int init_jk[];

extern const double PIo2[];

static const double zero = 0.0;

static const double one = 1.0;

static const double two24 = 1.67772160000000000000e+07;

static const double twon24 = 5.96046447753906250000e-08;

int __kernel_rem_pio2(double *x, double *y, int e0, int nx, int prec, const int *ipio2);

/* --- dol/__kernel_sin.c --- */

f64 __kernel_sin(f64 x, f64 y, u32 mode) {
    union {
        f64 d;
        struct {
            u32 hi;
            u32 lo;
        } words;
    } value;
    f64 z;
    f64 x_squared;
    f64 x_cubed;
    f64 t;
    f64 p;

    value.d = x;
    if ((s32)(value.words.hi & 0x7fffffff) < (s32)0x3e400000) {
        if ((s32)x == 0) {
            return x;
        }
    }

    z = value.d;
    x_squared = z * z;
    x_cubed = x_squared * z;
    p = x_squared * ((x_squared * ((1.58969099521155e-10 * x_squared) + (-2.5050760253406863e-08))) + 2.7557313707070068e-06) + (-0.0001984126982985795);
    p = x_squared * p + 0.00833333333332249;

    if ((s32)mode == 0) {
        p = x_cubed * (x_squared * p + (-0.16666666666666632)) + z;
        return p;
    } else {
        f64 t;
        t = x_cubed * p;
        return z - ((x_squared * (0.5 * y - t) - y) - (-0.16666666666666632) * x_cubed);
    }
}
