#include "dol/runtime.h"
#include "types.h"


f64 log(f64 x) {
    return __ieee754_log(x);
}
