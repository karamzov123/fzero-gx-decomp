#include "types.h"

extern f64 __ieee754_acos(f64 x);

f64 acos(f64 x) {
    return __ieee754_acos(x);
}
