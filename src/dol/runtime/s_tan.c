#include "types.h"


/* --- dol/tan.c --- */
extern f64 __kernel_tan(u32, f64, f64);
extern u32 __ieee754_rem_pio2(f64, f64 *);

f64 tan(f64 value) {
    f64 temp[2];
    s32 bits;
    u32 sign;

    bits = *(s32 *)&value;
    bits = bits & 0x7fffffff;
    if (bits <= 0x3fe921fb) {
        return __kernel_tan(1, value, 0.0);
    }
    if (bits >= 0x7ff00000) {
        return value - value;
    }
    sign = __ieee754_rem_pio2(value, temp);
    sign = (sign & 1) << 1;
    return __kernel_tan(1 - sign, temp[0], temp[1]);
}
