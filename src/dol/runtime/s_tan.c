#include "types.h"
#include "msl/double_words.h"


/* --- dol/tan.c --- */
extern double __kernel_tan(double x, double y, int iy);
extern u32 __ieee754_rem_pio2(f64, f64 *);

f64 tan(f64 value) {
    f64 reduced_angle[2];
    s32 bits;
    u32 sign;

    bits = DOUBLE_HI(s32, value);
    bits = bits & 0x7fffffff;
    if (bits <= 0x3fe921fb) {
        return __kernel_tan(value, 0.0, 1);
    }
    if (bits >= 0x7ff00000) {
        return value - value;
    }
    sign = __ieee754_rem_pio2(value, reduced_angle);
    sign = (sign & 1) << 1;
    return __kernel_tan(reduced_angle[0], reduced_angle[1], 1 - sign);
}
