#include "msl/math_functions.h"
#include "dol/runtime.h"
#include "types.h"


f32 cosf(f32 x) {
    return (f32)(cos_double(x));
}


f32 sinf(f32 x) {
    return (f32)(sin(x));
}


f32 tanf(f32 x) {
    return (f32)(tan(x));
}


f32 powf(f32 x, f32 y) {
    return pow(x, y);
}
