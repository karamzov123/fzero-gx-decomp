#include "types.h"


/* --- dol/powf.c --- */
/* --- dol/powf.c --- */
extern f64 pow(f64 x, f64 y);

f32 powf(f32 x, f32 y) {
    return pow(x, y);
}

/* --- dol/tanf.c --- */
extern f64 tan(f64 x);

f32 tanf(f32 x) {
    return (f32)(tan(x));
}

/* --- dol/sinf.c --- */
extern f64 sin(f64 x);

f32 sinf(f32 x) {
    return (f32)(sin(x));
}

/* --- dol/cosf.c --- */
extern f64 cos_double(f64 x);

f32 cosf(f32 x) {
    return (f32)(cos_double(x));
}
