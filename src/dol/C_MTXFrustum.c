#include "types.h"


/* --- dol/C_MTXFrustum.c --- */
/* --- dol/C_MTXFrustum.c --- */

struct fn_80015D7C_Matrix {
    f32 m[16];
};

void C_MTXFrustum(struct fn_80015D7C_Matrix *out, f32 a, f32 b, f32 c, f32 d, f32 e, f32 f) {
    f32 tmp;
    f32 t2;

    t2 = 2.0f * e;
    tmp = 1.0f / (d - c);
    out->m[0] = t2 * tmp;
    out->m[1] = 0.0f;
    out->m[2] = (d + c) * tmp;
    out->m[3] = 0.0f;
    out->m[4] = 0.0f;
    tmp = 1.0f / (a - b);
    {
        f32 vertical_scale = 2.0f * e;
        vertical_scale *= tmp;
        out->m[5] = vertical_scale;
    }
    out->m[6] = (a + b) * tmp;
    out->m[7] = 0.0f;
    out->m[8] = 0.0f;
    out->m[9] = 0.0f;
    tmp = 1.0f / (f - e);
    out->m[10] = -e * tmp;
    out->m[11] = -(f * e) * tmp;
    out->m[12] = 0.0f;
    out->m[13] = 0.0f;
    out->m[14] = -1.0f;
    (*((15) + (out->m))) = 0.0f;
}

/* --- dol/C_MTXPerspective.c --- */
extern f32 fn_800885DC(f32);

void C_MTXPerspective(f32 *out, f32 fovY, f32 aspect, f32 n, f32 f) {
    f32 angle;
    f32 cot;
    f32 tmp;

    fovY = 0.5f * fovY;
    angle = 0.0174532924f * fovY;
    cot = 1.0f / fn_800885DC(angle);
    out[0] = cot / aspect;
    out[1] = 0.0f;
    out[2] = 0.0f;
    out[3] = 0.0f;
    out[4] = 0.0f;
    out[5] = cot;
    out[6] = 0.0f;
    out[7] = 0.0f;
    out[8] = 0.0f;
    out[9] = 0.0f;
    tmp = 1.0f / (f - n);
    out[10] = -n * tmp;
    out[11] = -(f * n) * tmp;
    out[12] = 0.0f;
    out[13] = 0.0f;
    out[14] = -1.0f;
    out[15] = 0.0f;
}

/* --- dol/C_MTXOrtho.c --- */
typedef struct Fn80015EE8Out {
    f32 f0;
    f32 f1;
    f32 f2;
    f32 f3;
    f32 f4;
    f32 f5;
    f32 f6;
    f32 f7;
    f32 f8;
    f32 f9;
    f32 f10;
    f32 f11;
    f32 f12;
    f32 f13;
    f32 f14;
    f32 f15;
} Fn80015EE8Out;

void C_MTXOrtho(Fn80015EE8Out *out, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6) {
    f32 tmp;

    tmp = 1.0f / (arg4 - arg3);
    out->f0 = 2.0f * tmp;
    out->f1 = 0.0f;
    out->f2 = 0.0f;
    out->f3 = -(arg4 + arg3) * tmp;
    out->f4 = 0.0f;

    tmp = 1.0f / (arg1 - arg2);
    out->f5 = 2.0f * tmp;
    out->f6 = 0.0f;
    out->f7 = -(arg1 + arg2) * tmp;
    out->f8 = 0.0f;
    out->f9 = 0.0f;

    tmp = 1.0f / (arg6 - arg5);
    out->f10 = -1.0f * tmp;
    out->f11 = -arg6 * tmp;
    out->f12 = 0.0f;
    out->f13 = 0.0f;
    out->f14 = 0.0f;
    out->f15 = 1.0f;
}
