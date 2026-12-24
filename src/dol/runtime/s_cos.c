#include "dol/runtime.h"
#include "types.h"
#include "ppc_intrinsics.h"
#include "msl/double_words.h"


/* --- dol/__kernel_tan.c --- */
static const double one = 1.00000000000000000000e+00;

static const double pio4 = 7.85398163397448278999e-01;

static const double pio4lo = 3.06161699786838301793e-17;


static inline double fabs(double x) {
    return PPC_FABS(x);
}


/* --- dol/copysign.c --- */
/* --- dol/copysign.c --- */


/* --- dol/cos_double.c --- */

f64 cos_double(f64 value) {
    f64 parts[2];
    s32 bits;
    u32 quadrant;

    bits = DOUBLE_HI(s32, value);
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
        return -__kernel_sin(parts[0], parts[1], 1);
    case 2:
        return -__kernel_cos(parts[0], parts[1]);
    default:
        return __kernel_sin(parts[0], parts[1], 1);
    }
}
