#include "msl/math_functions.h"
#include "dol/runtime.h"
#include "types.h"


f64 acos(f64 x) {
    return __ieee754_acos(x);
}
