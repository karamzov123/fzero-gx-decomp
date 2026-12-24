#include "dol/mtx.h"
#include "msl/math_functions.h"
#include "types.h"


void C_MTXFrustum(Mtx44 out, f32 a, f32 b, f32 c, f32 d, f32 e, f32 f) {
    f32 inv_extent;
    f32 double_near;

    double_near = 2.0f * e;
    inv_extent = 1.0f / (d - c);
    out[0][0] = double_near * inv_extent;
    out[0][1] = 0.0f;
    out[0][2] = (d + c) * inv_extent;
    out[0][3] = 0.0f;
    out[1][0] = 0.0f;
    inv_extent = 1.0f / (a - b);
    {
        f32 vertical_scale = 2.0f * e;
        vertical_scale *= inv_extent;
        out[1][1] = vertical_scale;
    }
    out[1][2] = (a + b) * inv_extent;
    out[1][3] = 0.0f;
    out[2][0] = 0.0f;
    out[2][1] = 0.0f;
    inv_extent = 1.0f / (f - e);
    out[2][2] = -e * inv_extent;
    out[2][3] = -(f * e) * inv_extent;
    out[3][0] = 0.0f;
    out[3][1] = 0.0f;
    out[3][2] = -1.0f;
    out[3][3] = 0.0f;
}

void C_MTXPerspective(Mtx44 out, f32 fovY, f32 aspect, f32 n, f32 f) {
    f32 angle;
    f32 cot;
    f32 inv_depth;

    fovY = 0.5f * fovY;
    angle = 0.0174532924f * fovY;
    cot = 1.0f / tanf(angle);
    out[0][0] = cot / aspect;
    out[0][1] = 0.0f;
    out[0][2] = 0.0f;
    out[0][3] = 0.0f;
    out[1][0] = 0.0f;
    out[1][1] = cot;
    out[1][2] = 0.0f;
    out[1][3] = 0.0f;
    out[2][0] = 0.0f;
    out[2][1] = 0.0f;
    inv_depth = 1.0f / (f - n);
    out[2][2] = -n * inv_depth;
    out[2][3] = -(f * n) * inv_depth;
    out[3][0] = 0.0f;
    out[3][1] = 0.0f;
    out[3][2] = -1.0f;
    out[3][3] = 0.0f;
}

void C_MTXOrtho(Mtx44 out, f32 top, f32 bottom, f32 left, f32 right, f32 near, f32 far) {
    f32 inv_extent;

    inv_extent = 1.0f / (right - left);
    out[0][0] = 2.0f * inv_extent;
    out[0][1] = 0.0f;
    out[0][2] = 0.0f;
    out[0][3] = -(right + left) * inv_extent;
    out[1][0] = 0.0f;

    inv_extent = 1.0f / (top - bottom);
    out[1][1] = 2.0f * inv_extent;
    out[1][2] = 0.0f;
    out[1][3] = -(top + bottom) * inv_extent;
    out[2][0] = 0.0f;
    out[2][1] = 0.0f;

    inv_extent = 1.0f / (far - near);
    out[2][2] = -1.0f * inv_extent;
    out[2][3] = -far * inv_extent;
    out[3][0] = 0.0f;
    out[3][1] = 0.0f;
    out[3][2] = 0.0f;
    out[3][3] = 1.0f;
}
