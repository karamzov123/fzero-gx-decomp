#include "types.h"
#include "game/vec3.h"

/* Quaternion routines of the engine math library. A separate retail file from mathutil.c: its literal
 * pool (the second of three in .sdata2) repeats mathutil.c's FLT_EPSILON and 1.0f. */

typedef struct Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Vec4;

extern f32 (*lbl_801A6D00)[4];
extern f64 fn_800883E8(f64);
extern f64 fn_80088538(f64);

extern f32 lbl_8006D0B4(f32);
extern f32 lbl_8006D0E8(f32);
extern f32 lbl_8006D188(s16);

static int vec_is_zero(f32 length_squared) { return length_squared < 1.1920929e-07f; }

void fn_8006E5FC(f32 *arg0) {
    f32 q[4];
    s32 order[3] = {1, 2, 0};
    f32 t;
    f32 s;
    s32 i;
    s32 j;
    s32 k;
    f32 f;

    t = lbl_801A6D00[0][0] + lbl_801A6D00[1][1] + lbl_801A6D00[2][2];

    if (t > 0.0f) {
        s = lbl_8006D0B4(1.0f + t);
        f = 0.5f / s;
        arg0[3] = 0.5f * s;
        arg0[0] = f * (lbl_801A6D00[2][1] - lbl_801A6D00[1][2]);
        arg0[1] = f * (lbl_801A6D00[0][2] - lbl_801A6D00[2][0]);
        arg0[2] = f * (lbl_801A6D00[1][0] - lbl_801A6D00[0][1]);
    } else {
        i = 0;
        if (lbl_801A6D00[1][1] > lbl_801A6D00[0][0]) {
            i = 1;
        }
        if (lbl_801A6D00[2][2] > lbl_801A6D00[i][i]) {
            i = 2;
        }
        j = order[i];
        k = order[j];
        s = lbl_8006D0B4(1.0f + (lbl_801A6D00[i][i] - (lbl_801A6D00[j][j] + lbl_801A6D00[k][k])));
        q[i] = 0.5f * s;
        if (0.0f != s) {
            s = 0.5f / s;
        }
        q[3] = s * (lbl_801A6D00[k][j] - lbl_801A6D00[j][k]);
        q[j] = s * (lbl_801A6D00[j][i] + lbl_801A6D00[i][j]);
        q[k] = s * (lbl_801A6D00[k][i] + lbl_801A6D00[i][k]);
        arg0[0] = q[0];
        arg0[1] = q[1];
        arg0[2] = q[2];
        arg0[3] = q[3];
    }
}

/* WARNING: compiler-diff device, not original code: without opt_common_subs off fn_8006E7E4 differs by 14 instructions; x/y/z locals for the squared length give 8 */
#pragma opt_common_subs off
void fn_8006E7E4(Vec4 *arg0, Vec3 *arg1, s32 arg2) {
    f32 length_squared = arg1->x * arg1->x;
    f32 scale;

    length_squared += arg1->y * arg1->y;
    length_squared += arg1->z * arg1->z;

    if (vec_is_zero(length_squared)) {
        arg0->x = 0.0f;
        arg0->y = 0.0f;
        arg0->z = 0.0f;
        arg0->w = 1.0f;
    } else {
        s16 a = arg2;
        f32 s = lbl_8006D188(a >> 1);
        scale = lbl_8006D0E8(length_squared);
        scale *= s;
        arg0->x = arg1->x * scale;
        arg0->y = arg1->y * scale;
        arg0->z = arg1->z * scale;
        arg0->w = lbl_8006D188((s16)(a >> 1) + 0x4000);
    }
}
#pragma opt_common_subs reset

/* WARNING: compiler-diff device, not original code: without fp_contract off fn_8006E978 / fn_8006EB4C differ by 48 / 39 instructions (products fuse to fmadds) */
#pragma fp_contract off
void fn_8006E8DC(Vec4 *arg0) {
    f32 scale = 0.0f;
    f32 length_squared = (arg0->x * arg0->x) + (arg0->y * arg0->y) + (arg0->z * arg0->z) + (arg0->w * arg0->w);

    if (length_squared > scale) {
        scale = lbl_8006D0E8(length_squared);
    } else {
        scale = 1.0f;
    }

    arg0->x = arg0->x * scale;
    arg0->y = arg0->y * scale;
    arg0->z = arg0->z * scale;
    arg0->w = arg0->w * scale;
}

void fn_8006E978(f32 *arg0, Vec3 *arg1, Vec3 *arg2) {
    f32 cx;
    f32 cy;
    f32 cz;
    f32 dot;
    f32 ax;
    f32 ay;
    f32 az;
    f32 n;
    f32 s;

    dot = arg1->x * arg2->x + arg1->y * arg2->y + arg1->z * arg2->z;
    if (dot > 0.99999f) {
        arg0[2] = 0.0f;
        arg0[1] = 0.0f;
        arg0[0] = 0.0f;
        arg0[3] = 1.0f;
    } else if (dot < -0.99999f) {
        ay = arg1->x;
        az = -arg1->y;
        ax = 0.0f;
        if (lbl_8006D0B4(arg1->x * arg1->x + az * az) < 1e-06) {
            ax = -arg1->z;
            ay = 0.0f;
            az = arg1->x;
        }
        n = lbl_8006D0E8(ax * ax + ay * ay + az * az);
        ax = ax * n;
        ay = ay * n;
        az = az * n;
        arg0[0] = ax;
        arg0[1] = ay;
        arg0[2] = az;
        arg0[3] = 0.0f;
    } else {
        cx = arg1->y * arg2->z - arg1->z * arg2->y;
        cy = arg1->z * arg2->x - arg1->x * arg2->z;
        cz = arg1->x * arg2->y - arg1->y * arg2->x;
        n = lbl_8006D0E8(cx * cx + cy * cy + cz * cz);
        cx = cx * n;
        cy = cy * n;
        cz = cz * n;
        s = lbl_8006D0B4(0.5f * (1.0f - dot));
        cx = cx * s;
        cy = cy * s;
        cz = cz * s;
        arg0[0] = cx;
        arg0[1] = cy;
        arg0[2] = cz;
        arg0[3] = lbl_8006D0B4(0.5f * (1.0f + dot));
    }
}

void fn_8006EB4C(Vec4 *arg0, const Vec4 *arg1, const Vec4 *arg2, f32 arg3) {
    f32 bx;
    f32 by;
    f32 bz;
    f32 bw;
    f32 dot;
    f32 w0;
    f32 w1;
    f32 ang;
    f32 s;

    bx = arg2->x;
    dot = arg1->w * (bw = arg2->w) + (arg1->z * (bz = arg2->z) + (arg1->x * bx + arg1->y * (by = arg2->y)));
    if (dot < 0.0f) {
        dot = -dot;
        bx = -bx;
        by = -by;
        bz = -bz;
        bw = -bw;
    }
    if (1.0f - dot > 1e-06) {
        ang = fn_80088538(dot);
        s = fn_800883E8(ang);
        w0 = 1.0f - arg3;
        w0 = fn_800883E8(w0 * ang) / s;
        w1 = fn_800883E8(arg3 * ang) / s;
    } else {
        w0 = 1.0f - arg3;
        w1 = arg3;
    }
    arg0->x = w0 * arg1->x + w1 * bx;
    arg0->y = w0 * arg1->y + w1 * by;
    arg0->z = w0 * arg1->z + w1 * bz;
    arg0->w = w0 * arg1->w + w1 * bw;
}
#pragma fp_contract reset

