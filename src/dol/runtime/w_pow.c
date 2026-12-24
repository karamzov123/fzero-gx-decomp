#include "msl/math_functions.h"
#include "dol/runtime.h"
#include "types.h"


f64 pow(f64 x, f64 y) {
    return __ieee754_pow(x, y);
}
