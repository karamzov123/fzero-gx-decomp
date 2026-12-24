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

extern f32 mathutil_sqrt(f32);
extern f32 mathutil_rsqrt(f32);
extern f32 mathutil_sin(s32);

static int vec_is_zero(f32 length_squared) { return length_squared < 1.1920929e-07f; }

void mathutil_mtxA_to_quat(f32 *quat) {
    f32 q[4];
    s32 order[3] = {1, 2, 0};
    f32 t;
    f32 s;
    s32 i;
    s32 j;
    s32 k;
    f32 f;

    t = av_system_mathutil_data->mtxA[0][0] + av_system_mathutil_data->mtxA[1][1] + av_system_mathutil_data->mtxA[2][2];

    if (t > 0.0f) {
        s = mathutil_sqrt(1.0f + t);
        f = 0.5f / s;
        quat[3] = 0.5f * s;
        quat[0] = f * (av_system_mathutil_data->mtxA[2][1] - av_system_mathutil_data->mtxA[1][2]);
        quat[1] = f * (av_system_mathutil_data->mtxA[0][2] - av_system_mathutil_data->mtxA[2][0]);
        quat[2] = f * (av_system_mathutil_data->mtxA[1][0] - av_system_mathutil_data->mtxA[0][1]);
    } else {
        i = 0;
        if (av_system_mathutil_data->mtxA[1][1] > av_system_mathutil_data->mtxA[0][0]) {
            i = 1;
        }
        if (av_system_mathutil_data->mtxA[2][2] > av_system_mathutil_data->mtxA[i][i]) {
            i = 2;
        }
        j = order[i];
        k = order[j];
        s = mathutil_sqrt(1.0f + (av_system_mathutil_data->mtxA[i][i] - (av_system_mathutil_data->mtxA[j][j] + av_system_mathutil_data->mtxA[k][k])));
        q[i] = 0.5f * s;
        if (0.0f != s) {
            s = 0.5f / s;
        }
        q[3] = s * (av_system_mathutil_data->mtxA[k][j] - av_system_mathutil_data->mtxA[j][k]);
        q[j] = s * (av_system_mathutil_data->mtxA[j][i] + av_system_mathutil_data->mtxA[i][j]);
        q[k] = s * (av_system_mathutil_data->mtxA[k][i] + av_system_mathutil_data->mtxA[i][k]);
        quat[0] = q[0];
        quat[1] = q[1];
        quat[2] = q[2];
        quat[3] = q[3];
    }
}

static inline f32 mathutil_cos(s16 angle) { return mathutil_sin((s16)(angle + 0x4000)); }

/* Rotation by angle about axis (SMB1: mathutil_quat_from_axis_angle). The squared length is the mathutil kernel. */
void mathutil_quat_from_axis_angle(Vec4 *quat, Vec3 *axis, s32 angle) {
    f32 scale = mathutil_vec_dot_prod(axis, axis);

    if (vec_is_zero(scale)) {
        quat->x = 0.0f;
        quat->y = 0.0f;
        quat->z = 0.0f;
        quat->w = 1.0f;
    } else {
        s32 half = (s16)angle;

        scale = mathutil_rsqrt(scale) * mathutil_sin((s16)(half >> 1));
        half >>= 1;
        quat->x = axis->x * scale;
        quat->y = axis->y * scale;
        quat->z = axis->z * scale;
        quat->w = mathutil_cos(half);
    }
}

void mathutil_quat_normalize(Vec4 *quat) {
    f32 scale = 0.0f;
    f32 length_squared = (quat->x * quat->x) + (quat->y * quat->y) + (quat->z * quat->z) + (quat->w * quat->w);

    if (length_squared > scale) {
        scale = mathutil_rsqrt(length_squared);
    } else {
        scale = 1.0f;
    }

    quat->x = quat->x * scale;
    quat->y = quat->y * scale;
    quat->z = quat->z * scale;
    quat->w = quat->w * scale;
}

void mathutil_quat_from_two_vecs(f32 *quat, Vec3 *from, Vec3 *to) {
    f32 cx;
    f32 cy;
    f32 cz;
    f32 dot;
    f32 ax;
    f32 ay;
    f32 az;
    f32 n;
    f32 s;

    dot = from->x * to->x + from->y * to->y + from->z * to->z;
    if (dot > 0.99999f) {
        quat[2] = 0.0f;
        quat[1] = 0.0f;
        quat[0] = 0.0f;
        quat[3] = 1.0f;
    } else if (dot < -0.99999f) {
        ay = from->x;
        az = -from->y;
        ax = 0.0f;
        if (mathutil_sqrt(from->x * from->x + az * az) < 1e-06) {
            ax = -from->z;
            ay = 0.0f;
            az = from->x;
        }
        n = mathutil_rsqrt(ax * ax + ay * ay + az * az);
        ax = ax * n;
        ay = ay * n;
        az = az * n;
        quat[0] = ax;
        quat[1] = ay;
        quat[2] = az;
        quat[3] = 0.0f;
    } else {
        cx = from->y * to->z - from->z * to->y;
        cy = from->z * to->x - from->x * to->z;
        cz = from->x * to->y - from->y * to->x;
        n = mathutil_rsqrt(cx * cx + cy * cy + cz * cz);
        cx = cx * n;
        cy = cy * n;
        cz = cz * n;
        s = mathutil_sqrt(0.5f * (1.0f - dot));
        cx = cx * s;
        cy = cy * s;
        cz = cz * s;
        quat[0] = cx;
        quat[1] = cy;
        quat[2] = cz;
        quat[3] = mathutil_sqrt(0.5f * (1.0f + dot));
    }
}

/* Quaternion slerp. The inputs are not const: SMB1's mathutil_quat_slerp (the AV library's earlier copy) takes
 * plain pointers, and callers pass the output as an input (motasglist_b.c: `mathutil_quat_slerp(&q1, &q0, &q1, t)`), so
 * each input component is reloaded after the previous output store. */
void mathutil_quat_slerp(Vec4 *dest, Vec4 *from, Vec4 *to, f32 t) {
    f32 bx;
    f32 by;
    f32 bz;
    f32 bw;
    f32 dot;
    f32 from_weight;
    f32 to_weight;
    f32 ang;
    f32 s;

    bx = to->x;
    dot = from->w * (bw = to->w) + (from->z * (bz = to->z) + (from->x * bx + from->y * (by = to->y)));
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
        from_weight = 1.0f - t;
        from_weight = sin(from_weight * ang) / s;
        to_weight = sin(t * ang) / s;
    } else {
        from_weight = 1.0f - t;
        to_weight = t;
    }
    dest->x = from_weight * from->x + to_weight * bx;
    dest->y = from_weight * from->y + to_weight * by;
    dest->z = from_weight * from->z + to_weight * bz;
    dest->w = from_weight * from->w + to_weight * bw;
}

