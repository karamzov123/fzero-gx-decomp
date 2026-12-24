#include "types.h"
#include "ppc_intrinsics.h"
#include "mathutil_lc.h"
#include "game/vec3.h"
#include "mathutil_mtxA_z_axis_scaled.h"
#include "mathutil_vec_cross_prod.h"
#include "mathutil_sum_of_sq_2.h"

/* Direction/angle, look-at and projection helpers of the engine math library. A separate retail file
 * from mathutil.c and the quaternion routines: its literal pool (the third of three in .sdata2)
 * starts 0.0f and 1.0f again. */

typedef struct Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Vec4;

typedef struct {
    Vec3 up;
    Vec3 dir;
} VecPair;

typedef struct {
    s16 angle_x;
    s16 angle_y;
    s16 angle_z;
} EulerAngles;

typedef struct {
    f32 m00;
    f32 m01;
    f32 m02;
    f32 m03;
    f32 m10;
    f32 m11;
    f32 m12;
    f32 m13;
    f32 m20;
    f32 m21;
    f32 m22;
    f32 m23;
} Mat34;

#include "mathutil_data.h"
f32 mathutil_screen_half_width = 320.0f;
f32 mathutil_screen_half_height = 224.0f;

extern void mathutil_mtxA_rigid_inv_tf_vec(void *, void *);
extern void mathutil_mtxA_to_quat(f32 *quat);
extern void mathutil_quat_slerp(Vec4 *dest, const Vec4 *from, const Vec4 *to, f32 t);
extern f32 mathutil_sqrt(f32 x);
extern s32 mathutil_atan2(f32 y, f32 x);
extern void mathutil_vec_lerp(Vec3 *a, Vec3 *b, Vec3 *out, f32 t);
extern f32 mathutil_vec_normalize_len(void *vec);
extern void mathutil_mtxA_from_translate(void *translation);
extern void mathutil_mtxA_from_rotate_x(s16 angle);
extern void mathutil_mtxA_from_rotate_y();
extern void mathutil_mtxA_from_rotate_z(s16 angle);
extern void mathutil_mtxA_push();
extern void mathutil_mtxA_pop(void);
extern void mathutil_mtxA_from_mtx(void *mtx);
extern void mathutil_mtxA_get_3x3(void *mtx);
extern void mathutil_mtxA_rigid_invert(void);
extern void mathutil_mtxA_translate_neg(Vec3 *value);
extern void mathutil_mtxA_tf_point(void *src, void *dst);
extern void mathutil_mtxA_tf_vec(void *, void *);
extern void mathutil_mtxA_from_quat(void *quat);
extern void mathutil_mtxA_rotate_x(s32 angle);
extern void mathutil_mtxA_rotate_y(s32 angle);

void mathutil_calc_look_at_euler(Vec3 *from, Vec3 *target, s16 *rot) {
    f32 dx;
    f32 dy;
    f32 dz;
    f32 sum;

    dx = from->x - target->x;
    dz = from->z - target->z;
    dy = target->y - from->y;
    sum = dx * dx;
    sum += dz * dz;
    rot[0] = mathutil_atan2(dy, mathutil_sqrt(sum));
    rot[1] = mathutil_atan2(dx, dz);
    rot[2] = 0;
}

void mathutil_calc_look_at_pitch_yaw(Vec3 *from, Vec3 *target, s16 *pitch, s16 *yaw) {
    f32 dx;
    f32 dy;
    f32 dz;
    f32 dist;

    dx = from->x - target->x;
    dy = target->y - from->y;
    dz = from->z - target->z;
    dist = dx * dx;
    dist += dz * dz;
    *pitch = mathutil_atan2(dy, mathutil_sqrt(dist));
    *yaw = mathutil_atan2(dx, dz);
}

void mathutil_vec_to_euler(const Vec3 *input, s16 *output) {
    s16 *dst;
    f32 x;
    f32 y;
    f32 z;
    f32 sum;

    dst = output;
    x = -input->x;
    y = input->y;
    z = -input->z;
    sum = x * x;
    sum += z * z;
    dst[0] = mathutil_atan2(y, mathutil_sqrt(sum));
    dst[1] = mathutil_atan2(x, z);
    dst[2] = 0;
}

void mathutil_vec_to_pitch_yaw(void *vec, s16 *pitch, s16 *yaw) {
    f32 x;
    f32 y;
    f32 z;
    f32 sum;

    x = -(*(f32 *)((u8 *)(vec)));
    y = *(f32 *)((u8 *)(vec) + 4);
    z = -(*(f32 *)((u8 *)(vec) + 8));
    sum = x * x;
    sum += z * z;
    (*pitch) = mathutil_atan2(y, (mathutil_sqrt(sum)));
    (*yaw) = mathutil_atan2(x, z);
}

f32 mathutil_euler_to_vec(s16 *rot, f32 length, f32 *vec) {
    f32 *pool;
    f32 z;
    f32 y;
    f32 x;
    f32 v;

    mathutil_mtxA_from_rotate_y(rot[1], vec, length);
    mathutil_mtxA_rotate_x(rot[0]);
    pool = mathutilData->mtxA[0];
    v = -length;
    x = pool[2];
    x *= v;
    y = pool[6];
    y *= v;
    z = pool[10];
    z *= v;
    vec[0] = x;
    vec[1] = y;
    vec[2] = z;
    return y;
}

void mathutil_mtxA_from_view_look_at_roll(Vec3 *eye, Vec3 *target, s16 roll) {
    f32 dz;
    f32 dy;
    f32 dx;
    f32 distance;
    s32 angle_x;
    s32 angle_y;

    dx = eye->x - target->x;
    dy = target->y - eye->y;
    dz = eye->z - target->z;
    distance = dx * dx;
    distance += dz * dz;
    distance = mathutil_sqrt(distance);
    angle_x = mathutil_atan2(dy, distance);
    angle_y = mathutil_atan2(dx, dz);
    mathutil_mtxA_from_rotate_z(-roll);
    mathutil_mtxA_rotate_x((s16)-angle_x);
    mathutil_mtxA_rotate_y((s16)-angle_y);
    mathutil_mtxA_translate_neg(eye);
}

void mathutil_mtxA_from_view_look_at(Vec3 *eye, Vec3 *target) {
    f32 dz;
    f32 dy;
    f32 dx;
    f32 distance;
    s32 angle_x;
    s32 angle_y;

    dx = eye->x - target->x;
    dy = target->y - eye->y;
    dz = eye->z - target->z;
    distance = dx * dx;
    distance += dz * dz;
    distance = mathutil_sqrt(distance);
    angle_x = mathutil_atan2(dy, distance);
    angle_y = mathutil_atan2(dx, dz);
    mathutil_mtxA_from_rotate_x(-angle_x);
    mathutil_mtxA_rotate_y((s16)-angle_y);
    mathutil_mtxA_translate_neg(eye);
}

void mathutil_mtxA_from_view_look_at_up(Vec3 *eye, Vec3 *up_vec, Vec3 *target) {
    Vec3 w;
    Vec3 u;
    Vec3 v;
    Mat34 *p;

    v.x = eye->x - target->x;
    v.y = eye->y - target->y;
    v.z = eye->z - target->z;
    if (0.0f == mathutil_vec_normalize_len(&v)) {
        mathutil_mtxA_from_translate(eye);
        return;
    }
    mathutil_vec_cross_prod(up_vec, &v, &w);
    if (0.0f == mathutil_vec_normalize_len(&w)) {
        mathutil_mtxA_from_translate(eye);
        return;
    }
    mathutil_vec_cross_prod(&v, &w, &u);
    if (0.0f == mathutil_vec_normalize_len(&u)) {
        mathutil_mtxA_from_translate(eye);
        return;
    }
    p = (Mat34 *)av_system_mathutil_data->mtxA;
    p->m00 = w.x;
    p->m01 = u.x;
    p->m02 = v.x;
    p->m03 = eye->x;
    p->m10 = w.y;
    p->m11 = u.y;
    p->m12 = v.y;
    p->m13 = eye->y;
    p->m20 = w.z;
    p->m21 = u.z;
    p->m22 = v.z;
    p->m23 = eye->z;
    mathutil_mtxA_rigid_invert();
}

u16 mathutil_mtxA_get_z_axis_yaw(void) {
    Vec3 v;

    mathutil_mtxA_z_axis_scaled(&v, 1.0f);
    return mathutil_atan2(v.x, v.z);
}

void mathutil_mtxA_to_yaw_pitch_roll(s16 *yaw, s16 *pitch, s16 *roll) {
    f32 sum;
    VecPair vec;
    f32 z;
    f32 x;

    mathutil_mtxA_push(yaw, pitch, roll);

    vec.up.x = 0.0f;
    vec.up.y = 1.0f;
    vec.up.z = 0.0f;

    mathutil_mtxA_z_axis_scaled(&vec.dir, -1.0f);

    mathutil_mtxA_tf_vec(&vec, &vec);

    x = vec.dir.x;
    z = vec.dir.z;
    sum = x * x;
    sum += z * z;
    *pitch = mathutil_atan2(vec.dir.y, mathutil_sqrt(sum));
    *yaw = mathutil_atan2(vec.dir.x, (vec.dir.z)) + -32768;

    mathutil_mtxA_from_rotate_y(*yaw);
    mathutil_mtxA_rotate_x(*pitch);

    mathutil_mtxA_rigid_inv_tf_vec(&vec, &vec);
    *roll = -mathutil_atan2(vec.up.x, vec.up.y);

    mathutil_mtxA_pop();
}

void mathutil_mtxA_to_euler_yxz(s16 *rot) {
    Vec3 up;
    Vec3 dir;
    mathutil_mtxA_push();
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    mathutil_mtxA_z_axis_scaled(&dir, -1.0f);
    mathutil_mtxA_tf_vec(&up, &up);
    rot[0] = mathutil_atan2(dir.y, mathutil_sqrt(mathutil_sum_of_sq_2(dir.x, dir.z)));
    rot[1] = mathutil_atan2(dir.x, dir.z) - 0x8000;
    mathutil_mtxA_from_rotate_y(rot[1]);
    mathutil_mtxA_rotate_x(rot[0]);
    mathutil_mtxA_rigid_inv_tf_vec(&up, &up);
    rot[2] = -mathutil_atan2(up.x, up.y);
    mathutil_mtxA_pop();
}

void mathutil_mtxA_to_roll_yaw_pitch(s16 *roll, s16 *yaw, s16 *pitch) {
    Vec3 x_axis;
    Vec3 y_axis;

    mathutil_mtxA_push(roll, yaw, pitch);

    x_axis.x = 1.0f;
    x_axis.y = 0.0f;
    x_axis.z = 0.0f;
    y_axis.x = 0.0f;
    y_axis.y = 1.0f;
    y_axis.z = 0.0f;

    mathutil_mtxA_tf_vec(&x_axis, &x_axis);
    mathutil_mtxA_tf_vec(&y_axis, &y_axis);

    *roll = mathutil_atan2(x_axis.y, x_axis.x);
    *yaw = -mathutil_atan2(x_axis.z, mathutil_sqrt(mathutil_sum_of_sq_2(x_axis.y, x_axis.x)));

    mathutil_mtxA_from_rotate_z(*roll);
    mathutil_mtxA_rotate_y(*yaw);

    mathutil_mtxA_rigid_inv_tf_vec(&y_axis, &y_axis);
    *pitch = mathutil_atan2(y_axis.z, y_axis.y);

    mathutil_mtxA_pop();
}

void mathutil_mtxA_to_euler_zyx(EulerAngles *self) {
    Vec3 vec_b;
    Vec3 vec_a;

    mathutil_mtxA_push();

    vec_a.x = 1.0f;
    vec_a.y = 0.0f;
    vec_a.z = 0.0f;
    vec_b.x = 0.0f;
    vec_b.y = 1.0f;
    vec_b.z = 0.0f;

    mathutil_mtxA_tf_vec(&vec_a, &vec_a);
    mathutil_mtxA_tf_vec(&vec_b, &vec_b);

    self->angle_z = mathutil_atan2(vec_a.y, vec_a.x);
    self->angle_y = -mathutil_atan2(vec_a.z, mathutil_sqrt(mathutil_sum_of_sq_2(vec_a.y, vec_a.x)));

    mathutil_mtxA_from_rotate_z(self->angle_z);
    mathutil_mtxA_rotate_y(self->angle_y);
    mathutil_mtxA_rigid_inv_tf_vec(&vec_b, &vec_b);
    self->angle_x = mathutil_atan2(vec_b.z, vec_b.y);

    mathutil_mtxA_pop();
}
f32 mathutil_set_screen_size(f32 width, f32 height) {
    mathutil_screen_half_width = width / 2.0f;
    mathutil_screen_half_height = height / 2.0f;
    return mathutil_screen_half_width;
}

void mathutil_mtxA_project_to_screen(void *point, Vec3 *screen_pos, f32 perspective_tan) {
    f32 offset_x;
    f32 offset_y;
    f32 view_z;
    f32 factor;

    mathutil_mtxA_tf_point(point, screen_pos);
    view_z = screen_pos->z;
    if (PPC_FABSF(view_z) > 1.1920928955078125e-07) {
        factor = mathutil_screen_half_height / (view_z * perspective_tan);
        offset_x = -screen_pos->x * factor;
        screen_pos->x = mathutil_screen_half_width + offset_x;
        offset_y = screen_pos->y * factor;
        screen_pos->y = mathutil_screen_half_height + offset_y;
    } else {
        screen_pos->x = 10000.0f;
        screen_pos->y = 10000.0f;
    }
}

void mathutil_mtxA_project_to_screen_culled(void *point, Vec3 *screen_pos, f32 perspective_tan) {
    f32 offset_x;
    f32 offset_y;
    f32 view_z;
    f32 factor;
    f32 cur_screen_x;
    f32 cur_screen_y;

    mathutil_mtxA_tf_point(point, screen_pos);
    view_z = screen_pos->z;
    if (PPC_FABSF(view_z) > 1.1920928955078125e-07) {
        factor = mathutil_screen_half_height / (view_z * perspective_tan);
        offset_x = -screen_pos->x * factor;
        screen_pos->x = mathutil_screen_half_width + offset_x;
        offset_y = screen_pos->y * factor;
        screen_pos->y = mathutil_screen_half_height + offset_y;
        cur_screen_x = screen_pos->x;
        if (cur_screen_x < 2.0f * mathutil_screen_half_width && cur_screen_x > 0.0f) {
            cur_screen_y = screen_pos->y;
            if (cur_screen_y < 2.0f * mathutil_screen_half_height && cur_screen_y > 0.0f) {
                return;
            }
        }
    }
    screen_pos->x = 10000.0f;
    screen_pos->y = 10000.0f;
}

void mathutil_mtxA_project_to_ndc(void *point, Vec3 *ndc_pos, f32 perspective_tan) {
    f32 view_z;
    f32 factor;

    mathutil_mtxA_tf_point(point, ndc_pos);
    view_z = ndc_pos->z;
    if (PPC_FABSF(view_z) > 1.1920928955078125e-07) {
        factor = -1.0f / (view_z * perspective_tan);
        ndc_pos->x = factor * (ndc_pos->x * (2.0f * mathutil_screen_half_height / (2.0f * mathutil_screen_half_width)));
        ndc_pos->y = ndc_pos->y * factor;
    } else {
        ndc_pos->x = 10000.0f;
        ndc_pos->y = 10000.0f;
    }
}

void mathutil_mtx_slerp_rotation(f32 t, f32 (*from_mtx)[4], f32 (*to_mtx)[4], f32 (*out)[4]) {
    Vec4 quat0;
    Vec4 quat1;
    Vec4 quat;

    mathutil_mtxA_from_mtx(from_mtx);
    mathutil_mtxA_to_quat((f32 *)&quat0);
    mathutil_mtxA_from_mtx(to_mtx);
    mathutil_mtxA_to_quat((f32 *)&quat1);
    mathutil_quat_slerp(&quat, &quat0, &quat1, t);
    mathutil_mtxA_from_quat(&quat);
    mathutil_mtxA_get_3x3(out);
}

static inline void mathutil_cross4(Vec4 *a, Vec4 *b, Vec4 *out) {
    f32 ax = a->x;
    f32 ay = a->y;
    f32 az = a->z;
    f32 bx = b->x;
    f32 bz = b->z;
    f32 by = b->y;
    f32 x;
    f32 y;
    f32 z;
    x = ay * bz;
    x -= az * by;
    y = az * bx;
    y -= ax * bz;
    z = ax * by;
    z -= ay * bx;
    out->x = x;
    out->y = y;
    out->z = z;
}

void mathutil_mtx_nlerp_rotation(f32 t, Vec4 *from_rows, Vec4 *to_rows, Vec4 *out) {
    mathutil_vec_lerp((Vec3 *)&from_rows[0], (Vec3 *)&to_rows[0], (Vec3 *)&out[0], t);
    mathutil_vec_lerp((Vec3 *)&from_rows[1], (Vec3 *)&to_rows[1], (Vec3 *)&out[1], t);
    mathutil_cross4(&out[0], &out[1], &out[2]);
    mathutil_cross4(&out[2], &out[0], &out[1]);
    mathutil_vec_normalize_len(&out[0]);
    mathutil_vec_normalize_len(&out[1]);
    mathutil_vec_normalize_len(&out[2]);
}

void mathutil_mtxA_nlerp_rotation(f32 t, Vec4 *mtx) {
    Vec4 *const p = (Vec4 *)av_system_mathutil_data->mtxA;

    mathutil_vec_lerp((Vec3 *)&p[0], (Vec3 *)&mtx[0], (Vec3 *)&p[0], t);
    mathutil_vec_lerp((Vec3 *)&p[1], (Vec3 *)&mtx[1], (Vec3 *)&p[1], t);
    mathutil_cross4(&p[0], &p[1], &p[2]);
    mathutil_cross4(&p[2], &p[0], &p[1]);
    mathutil_vec_normalize_len(&p[0]);
    mathutil_vec_normalize_len(&p[1]);
    mathutil_vec_normalize_len(&p[2]);
}

#ifdef __MWERKS__
asm void mathutil_str_equal(void) {
    nofralloc
    lbz r6, 0x0(r3)
    lbz r7, 0x0(r4)
    mr r5, r3
    cmpw r6, r7
    li r3, 0x0
    bnelr
compare_loop:
    lbzu r6, 0x1(r5)
    lbzu r7, 0x1(r4)
    cmpw r6, r7
    cmpwi cr1, r6, 0x0
    cmpwi cr5, r7, 0x0
    bnelr
    bne cr1, compare_loop
    bne cr5, compare_loop
    li r3, 0x1
    blr
}
#else
/* 1 when two strings are equal. Like retail, the first characters are not checked for the end. */
s32 mathutil_str_equal(const char *a, const char *b) {
    if (*a != *b) return 0;
    do {
        if (*++a != *++b) return 0;
    } while (*a != 0);
    return 1;
}
#endif

#ifdef __MWERKS__
asm void mathutil_strn_equal(void) {
    nofralloc
    cmpwi r5, 0x0
    mr r6, r3
    li r3, 0x0
    beqlr
    lbz r7, 0x0(r6)
    lbz r8, 0x0(r4)
    cmpw cr1, r7, r8
    subic. r5, r5, 0x1
    bnelr cr1
    beq return_equal
compare_loop:
    lbzu r7, 0x1(r6)
    lbzu r8, 0x1(r4)
    subic. r5, r5, 0x1
    cmpw cr1, r7, r8
    cmpwi cr5, r7, 0x0
    cmpwi cr6, r8, 0x0
    bnelr cr1
    beq return_equal
    bne cr5, compare_loop
    bne cr6, compare_loop
return_equal:
    li r3, 0x1
    blr
}
#else
/* The same for at most n characters; 0 when n is 0. */
s32 mathutil_strn_equal(const char *a, const char *b, s32 n) {
    if (n == 0 || *a != *b) return 0;
    while (--n != 0) {
        if (*++a != *++b) return 0;
        if (*a == 0) break;
    }
    return 1;
}
#endif

