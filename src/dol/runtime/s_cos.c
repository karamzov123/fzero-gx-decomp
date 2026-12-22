#include "types.h"
#include "ppc_intrinsics.h"


/* --- dol/__kernel_tan.c --- */
static const double one = 1.00000000000000000000e+00;

static const double pio4 = 7.85398163397448278999e-01;

static const double pio4lo = 3.06161699786838301793e-17;


static inline double fabs(double x) {
    return PPC_FABS(x);
}

double __kernel_tan(double x, double y, int iy);

/* --- dol/copysign.c --- */
/* --- dol/copysign.c --- */
typedef union {
    f64 value;
    struct {
        u32 hi;
        u32 lo;
    } words;
} DoubleBits;

f64 copysign(f64 a, f64 b);

/* --- dol/fn_80087E80.c --- */
extern f64 __kernel_cos(f64, f64);
extern s32 __ieee754_rem_pio2(f64 x, f64 *y);
extern f64 __kernel_sin(u32, f64, f64);

f64 fn_80087E80(f64 value) {
    f64 parts[2];
    s32 bits;
    u32 quadrant;

    bits = *(s32 *)&value;
    bits &= 0x7fffffff;
    if (bits <= 0x3fe921fb) {
        return __kernel_cos(value, 0.0);
    }
    if (bits >= 0x7ff00000) {
        return value - value;
    }

    quadrant = __ieee754_rem_pio2(value, parts) & 3;
    switch (quadrant) {
    case 0:
        return __kernel_cos(parts[0], parts[1]);
    case 1:
        return -__kernel_sin(1, parts[0], parts[1]);
    case 2:
        return -__kernel_cos(parts[0], parts[1]);
    default:
        return __kernel_sin(1, parts[0], parts[1]);
    }
}
