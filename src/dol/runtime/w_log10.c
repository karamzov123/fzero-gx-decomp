#include "types.h"

extern f64 __ieee754_log10(f64 x);

f64 log10(f64 x) {
    return __ieee754_log10(x);
}
