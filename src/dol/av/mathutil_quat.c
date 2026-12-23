/* Built with -fp_contract off (TU-wide build setting, MWCC's default; SMB1's game code from the same engine builds this way). */
#include "types.h"
#include "game/vec3.h"
#include "mathutil_vec_dot_prod.h"

/* Quaternion routines of the engine math library. A separate retail file from mathutil.c: its literal
 * pool (the second of three in .sdata2) repeats mathutil.c's FLT_EPSILON and 1.0f. */

typedef struct Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Vec4;

#include "mathutil_data.h"
extern f64 sin(f64);
extern f64 acos(f64);

extern f32 lbl_8006D0B4(f32);
extern f32 lbl_8006D0E8(f32);
#ifdef __MWERKS__
extern f32 lbl_8006D188(s16);
#else
extern f32 lbl_8006D188(s32);
#endif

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

    t = lbl_801A6D00->mtxA[0][0] + lbl_801A6D00->mtxA[1][1] + lbl_801A6D00->mtxA[2][2];

    if (t > 0.0f) {
        s = lbl_8006D0B4(1.0f + t);
        f = 0.5f / s;
        arg0[3] = 0.5f * s;
        arg0[0] = f * (lbl_801A6D00->mtxA[2][1] - lbl_801A6D00->mtxA[1][2]);
        arg0[1] = f * (lbl_801A6D00->mtxA[0][2] - lbl_801A6D00->mtxA[2][0]);
        arg0[2] = f * (lbl_801A6D00->mtxA[1][0] - lbl_801A6D00->mtxA[0][1]);
    } else {
        i = 0;
        if (lbl_801A6D00->mtxA[1][1] > lbl_801A6D00->mtxA[0][0]) {
            i = 1;
        }
        if (lbl_801A6D00->mtxA[2][2] > lbl_801A6D00->mtxA[i][i]) {
            i = 2;
        }
        j = order[i];
        k = order[j];
        s = lbl_8006D0B4(1.0f + (lbl_801A6D00->mtxA[i][i] - (lbl_801A6D00->mtxA[j][j] + lbl_801A6D00->mtxA[k][k])));
        q[i] = 0.5f * s;
        if (0.0f != s) {
            s = 0.5f / s;
        }
        q[3] = s * (lbl_801A6D00->mtxA[k][j] - lbl_801A6D00->mtxA[j][k]);
        q[j] = s * (lbl_801A6D00->mtxA[j][i] + lbl_801A6D00->mtxA[i][j]);
        q[k] = s * (lbl_801A6D00->mtxA[k][i] + lbl_801A6D00->mtxA[i][k]);
        arg0[0] = q[0];
        arg0[1] = q[1];
        arg0[2] = q[2];
        arg0[3] = q[3];
    }
}

static inline f32 mathutil_cos(s16 angle) { return lbl_8006D188(angle + 0x4000); }

/* Rotation by angle about axis (SMB1: mathutil_quat_from_axis_angle). The squared length is the mathutil kernel. */
void fn_8006E7E4(Vec4 *quat, Vec3 *axis, s32 angle) {
    f32 scale = mathutil_vec_dot_prod(axis, axis);

    if (vec_is_zero(scale)) {
        quat->x = 0.0f;
        quat->y = 0.0f;
        quat->z = 0.0f;
        quat->w = 1.0f;
    } else {
        s32 half = (s16)angle;

        scale = lbl_8006D0E8(scale) * lbl_8006D188(half >> 1);
        half >>= 1;
        quat->x = axis->x * scale;
        quat->y = axis->y * scale;
        quat->z = axis->z * scale;
        quat->w = mathutil_cos(half);
    }
}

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

/* Quaternion slerp. The inputs are not const: SMB1's mathutil_quat_slerp (the AV library's earlier copy) takes
 * plain pointers, and callers pass the output as an input (motasglist_b.c: `fn_8006EB4C(&q1, &q0, &q1, t)`), so
 * each input component is reloaded after the previous output store. */
void fn_8006EB4C(Vec4 *arg0, Vec4 *arg1, Vec4 *arg2, f32 arg3) {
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
        ang = acos(dot);
        s = sin(ang);
        w0 = 1.0f - arg3;
        w0 = sin(w0 * ang) / s;
        w1 = sin(arg3 * ang) / s;
    } else {
        w0 = 1.0f - arg3;
        w1 = arg3;
    }
    arg0->x = w0 * arg1->x + w1 * bx;
    arg0->y = w0 * arg1->y + w1 * by;
    arg0->z = w0 * arg1->z + w1 * bz;
    arg0->w = w0 * arg1->w + w1 * bw;
}

