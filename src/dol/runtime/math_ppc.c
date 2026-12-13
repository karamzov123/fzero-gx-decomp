#include "types.h"


/* --- dol/powf.c --- */
/* --- dol/powf.c --- */
extern f64 pow(void);

f32 powf(f32 arg0) {
    return pow();
}

/* --- dol/tanf.c --- */
extern f64 tan(void);

f32 tanf(void) {
    return (f32)(tan());
}

/* --- dol/sinf.c --- */
extern f64 sin(f32);

f32 sinf(f32 arg0) {
    u32 t0;
    return (f32)(sin(arg0));
}

/* --- dol/cosf.c --- */
extern f64 fn_80087E80(f32);

f32 cosf(f32 arg0) {
    u32 t0;
    return (f32)(fn_80087E80(arg0));
}
