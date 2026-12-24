#include "msl/math_functions.h"
#include "dol/runtime.h"
#include "types.h"


f64 log10(f64 x) {
    return __ieee754_log10(x);
}
