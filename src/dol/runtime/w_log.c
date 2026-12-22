#include "types.h"

extern f64 __ieee754_log(f64 x);

f64 log(f64 x) {
    return __ieee754_log(x);
}
