#include "msl/math_functions.h"
#include "types.h"


/* --- dol/C_MTXFrustum.c --- */
/* --- dol/C_MTXFrustum.c --- */

struct FrustumMtx {
    f32 m[16];
};

void C_MTXFrustum(struct FrustumMtx *out, f32 a, f32 b, f32 c, f32 d, f32 e, f32 f) {
    f32 inv_extent;
    f32 double_near;

    double_near = 2.0f * e;
    inv_extent = 1.0f / (d - c);
    out->m[0] = double_near * inv_extent;
    out->m[1] = 0.0f;
    out->m[2] = (d + c) * inv_extent;
    out->m[3] = 0.0f;
    out->m[4] = 0.0f;
    inv_extent = 1.0f / (a - b);
    {
        f32 vertical_scale = 2.0f * e;
        vertical_scale *= inv_extent;
        out->m[5] = vertical_scale;
    }
    out->m[6] = (a + b) * inv_extent;
    out->m[7] = 0.0f;
    out->m[8] = 0.0f;
    out->m[9] = 0.0f;
    inv_extent = 1.0f / (f - e);
    out->m[10] = -e * inv_extent;
    out->m[11] = -(f * e) * inv_extent;
    out->m[12] = 0.0f;
    out->m[13] = 0.0f;
    out->m[14] = -1.0f;
    (*((15) + (out->m))) = 0.0f;
}

/* --- dol/C_MTXPerspective.c --- */

void C_MTXPerspective(f32 *out, f32 fovY, f32 aspect, f32 n, f32 f) {
    f32 angle;
    f32 cot;
    f32 inv_depth;

    fovY = 0.5f * fovY;
    angle = 0.0174532924f * fovY;
    cot = 1.0f / tanf(angle);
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
    inv_depth = 1.0f / (f - n);
    out[10] = -n * inv_depth;
    out[11] = -(f * n) * inv_depth;
    out[12] = 0.0f;
    out[13] = 0.0f;
    out[14] = -1.0f;
    out[15] = 0.0f;
}

/* --- dol/C_MTXOrtho.c --- */
typedef struct Mtx44 {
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
} Mtx44;

void C_MTXOrtho(Mtx44 *out, f32 top, f32 bottom, f32 left, f32 right, f32 near, f32 far) {
    f32 inv_extent;

    inv_extent = 1.0f / (right - left);
    out->f0 = 2.0f * inv_extent;
    out->f1 = 0.0f;
    out->f2 = 0.0f;
    out->f3 = -(right + left) * inv_extent;
    out->f4 = 0.0f;

    inv_extent = 1.0f / (top - bottom);
    out->f5 = 2.0f * inv_extent;
    out->f6 = 0.0f;
    out->f7 = -(top + bottom) * inv_extent;
    out->f8 = 0.0f;
    out->f9 = 0.0f;

    inv_extent = 1.0f / (far - near);
    out->f10 = -1.0f * inv_extent;
    out->f11 = -far * inv_extent;
    out->f12 = 0.0f;
    out->f13 = 0.0f;
    out->f14 = 0.0f;
    out->f15 = 1.0f;
}
