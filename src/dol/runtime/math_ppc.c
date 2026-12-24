#include "types.h"

extern f64 cos_double(f64 x);

f32 cosf(f32 x) {
    return (f32)(cos_double(x));
}

extern f64 sin(f64 x);

f32 sinf(f32 x) {
    return (f32)(sin(x));
}

extern f64 tan(f64 x);

f32 tanf(f32 x) {
    return (f32)(tan(x));
}

extern f64 pow(f64 x, f64 y);

f32 powf(f32 x, f32 y) {
    return pow(x, y);
}
