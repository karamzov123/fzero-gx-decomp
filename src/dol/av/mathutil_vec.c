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
    Vec3 pos;
    Vec3 dir;
} VecPair;

typedef struct {
    s16 angle_y;
    s16 angle_x;
    s16 angle_z;
} EulerAngles;

typedef struct {
    f32 unk_0;
    f32 unk_4;
    f32 unk_8;
    f32 unk_C;
    f32 unk_10;
    f32 unk_14;
    f32 unk_18;
    f32 unk_1C;
    f32 unk_20;
    f32 unk_24;
    f32 unk_28;
    f32 unk_2C;
} Mat34;

#include "mathutil_data.h"
f32 lbl_801A6618 = 320.0f;
f32 lbl_801A661C = 224.0f;

extern void fn_8006E2B0(void *, void *);
extern void fn_8006E5FC(f32 *arg0);
extern void fn_8006EB4C(Vec4 *arg0, const Vec4 *arg1, const Vec4 *arg2, f32 arg3);
extern f32 lbl_8006D0B4(f32 p0);
extern s32 lbl_8006D24C(f32 p0, f32 p1);
extern void lbl_8006D5A4(Vec3 *a, Vec3 *b, Vec3 *out, f32 t);
extern f32 lbl_8006D668(void *p0);
extern void lbl_8006D7DC(void *p0);
#ifdef __MWERKS__
extern void lbl_8006D890(s16 angle);
#else
extern void lbl_8006D890(s32 angle);
#endif
extern void lbl_8006D8D8();
#ifdef __MWERKS__
extern void lbl_8006D91C(s16 angle);
#else
extern void lbl_8006D91C(s32 angle);
#endif
extern void lbl_8006DAEC();
extern void lbl_8006DB30(void);
extern void lbl_8006DBAC(void *p0);
extern void lbl_8006DC34(void *p0);
extern void lbl_8006DF44(void);
extern void lbl_8006E0C8(Vec3 *value);
extern void lbl_8006E1B0(void *p0, void *p1);
extern void lbl_8006E1C0(void *, void *);
extern void mathutil_mtxA_from_quat(void *p0);
#ifdef __MWERKS__
extern void mathutil_mtxA_rotate_x(s16 p0);
extern void mathutil_mtxA_rotate_y(s16 angle);
#else
extern void mathutil_mtxA_rotate_x(s32 p0);
extern void mathutil_mtxA_rotate_y(s32 angle);
#endif

void fn_8006ED0C(Vec3 *arg0, Vec3 *arg1, s16 *arg2) {
    f32 dx;
    f32 dy;
    f32 dz;
    f32 sum;

    dx = arg0->x - arg1->x;
    dz = arg0->z - arg1->z;
    dy = arg1->y - arg0->y;
    sum = dx * dx;
    sum += dz * dz;
    arg2[0] = lbl_8006D24C(dy, lbl_8006D0B4(sum));
    arg2[1] = lbl_8006D24C(dx, dz);
    arg2[2] = 0;
}

void fn_8006EDBC(Vec3 *arg0, Vec3 *arg1, s16 *arg2, s16 *arg3) {
    f32 dx;
    f32 dy;
    f32 dz;
    f32 dist;

    dx = arg0->x - arg1->x;
    dy = arg1->y - arg0->y;
    dz = arg0->z - arg1->z;
    dist = dx * dx;
    dist += dz * dz;
    *arg2 = lbl_8006D24C(dy, lbl_8006D0B4(dist));
    *arg3 = lbl_8006D24C(dx, dz);
}

void fn_8006EE70(const Vec3 *input, s16 *output) {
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
    dst[0] = lbl_8006D24C(y, lbl_8006D0B4(sum));
    dst[1] = lbl_8006D24C(x, z);
    dst[2] = 0;
}

void fn_8006EF10(void *arg0, s16 *arg1, s16 *arg2) {
    f32 temp_f31;
    f32 temp_f30;
    f32 temp_f29;
    f32 temp_sum;

    temp_f31 = -(*(f32 *)((u8 *)(arg0)));
    temp_f30 = *(f32 *)((u8 *)(arg0) + 4);
    temp_f29 = -(*(f32 *)((u8 *)(arg0) + 8));
    temp_sum = temp_f31 * temp_f31;
    temp_sum += temp_f29 * temp_f29;
    (*arg1) = lbl_8006D24C(temp_f30, (lbl_8006D0B4(temp_sum)));
    (*arg2) = lbl_8006D24C(temp_f31, temp_f29);
}

f32 fn_8006EFB4(s16 *arg0, f32 arg1, f32 *arg2) {
    f32 *pool;
    f32 z;
    f32 y;
    f32 x;
    f32 v;

    lbl_8006D8D8(arg0[1], arg2, arg1);
    mathutil_mtxA_rotate_x(arg0[0]);
    pool = mathutilData->mtxA[0];
    v = -arg1;
    x = pool[2];
    x *= v;
    y = pool[6];
    y *= v;
    z = pool[10];
    z *= v;
    arg2[0] = x;
    arg2[1] = y;
    arg2[2] = z;
    return y;
}

void fn_8006F038(Vec3 *arg0, Vec3 *arg1, s16 arg2) {
    f32 dz;
    f32 dy;
    f32 dx;
    f32 distance;
    s32 angle_x;
    s32 angle_y;

    dx = arg0->x - arg1->x;
    dy = arg1->y - arg0->y;
    dz = arg0->z - arg1->z;
    distance = dx * dx;
    distance += dz * dz;
    distance = lbl_8006D0B4(distance);
    angle_x = lbl_8006D24C(dy, distance);
    angle_y = lbl_8006D24C(dx, dz);
    lbl_8006D91C(-arg2);
    mathutil_mtxA_rotate_x(-angle_x);
    mathutil_mtxA_rotate_y(-angle_y);
    lbl_8006E0C8(arg0);
}

void fn_8006F120(Vec3 *arg0, Vec3 *arg1) {
    f32 dz;
    f32 dy;
    f32 dx;
    f32 distance;
    s32 angle_x;
    s32 angle_y;

    dx = arg0->x - arg1->x;
    dy = arg1->y - arg0->y;
    dz = arg0->z - arg1->z;
    distance = dx * dx;
    distance += dz * dz;
    distance = lbl_8006D0B4(distance);
    angle_x = lbl_8006D24C(dy, distance);
    angle_y = lbl_8006D24C(dx, dz);
    lbl_8006D890(-angle_x);
    mathutil_mtxA_rotate_y(-angle_y);
    lbl_8006E0C8(arg0);
}

void fn_8006F1F0(Vec3 *arg0, Vec3 *arg1, Vec3 *arg2) {
    Vec3 w;
    Vec3 u;
    Vec3 v;
    Mat34 *p;

    v.x = arg0->x - arg2->x;
    v.y = arg0->y - arg2->y;
    v.z = arg0->z - arg2->z;
    if (0.0f == lbl_8006D668(&v)) {
        lbl_8006D7DC(arg0);
        return;
    }
    mathutil_vec_cross_prod(arg1, &v, &w);
    if (0.0f == lbl_8006D668(&w)) {
        lbl_8006D7DC(arg0);
        return;
    }
    mathutil_vec_cross_prod(&v, &w, &u);
    if (0.0f == lbl_8006D668(&u)) {
        lbl_8006D7DC(arg0);
        return;
    }
    p = (Mat34 *)lbl_801A6D00->mtxA;
    p->unk_0 = w.x;
    p->unk_4 = u.x;
    p->unk_8 = v.x;
    p->unk_C = arg0->x;
    p->unk_10 = w.y;
    p->unk_14 = u.y;
    p->unk_18 = v.y;
    p->unk_1C = arg0->y;
    p->unk_20 = w.z;
    p->unk_24 = u.z;
    p->unk_28 = v.z;
    p->unk_2C = arg0->z;
    lbl_8006DF44();
}

u16 fn_8006F394(void) {
    Vec3 v;

    mathutil_mtxA_z_axis_scaled(&v, 1.0f);
    return lbl_8006D24C(v.x, v.z);
}

void fn_8006F3E4(s16 *arg0, s16 *arg1, s16 *arg2) {
    f32 sum;
    VecPair vec;
    f32 z;
    f32 x;

    lbl_8006DAEC(arg0, arg1, arg2);

    vec.pos.x = 0.0f;
    vec.pos.y = 1.0f;
    vec.pos.z = 0.0f;

    mathutil_mtxA_z_axis_scaled(&vec.dir, -1.0f);

    lbl_8006E1C0(&vec, &vec);

    x = vec.dir.x;
    z = vec.dir.z;
    sum = x * x;
    sum += z * z;
    *arg1 = lbl_8006D24C(vec.dir.y, lbl_8006D0B4(sum));
    *arg0 = lbl_8006D24C(vec.dir.x, (vec.dir.z)) + -32768;

    lbl_8006D8D8(*arg0);
    mathutil_mtxA_rotate_x(*arg1);

    fn_8006E2B0(&vec, &vec);
    *arg2 = -lbl_8006D24C(vec.pos.x, vec.pos.y);

    lbl_8006DB30();
}

void fn_8006F4E0(s16 *arg0) {
    Vec3 up;
    Vec3 dir;
    lbl_8006DAEC();
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    mathutil_mtxA_z_axis_scaled(&dir, -1.0f);
    lbl_8006E1C0(&up, &up);
    arg0[0] = lbl_8006D24C(dir.y, lbl_8006D0B4(mathutil_sum_of_sq_2(dir.x, dir.z)));
    arg0[1] = lbl_8006D24C(dir.x, dir.z) - 0x8000;
    lbl_8006D8D8(arg0[1]);
    mathutil_mtxA_rotate_x(arg0[0]);
    fn_8006E2B0(&up, &up);
    arg0[2] = -lbl_8006D24C(up.x, up.y);
    lbl_8006DB30();
}

void fn_8006F5C4(s16 *arg0, s16 *arg1, s16 *arg2) {
    Vec3 vec0;
    Vec3 vec1;

    lbl_8006DAEC(arg0, arg1, arg2);

    vec0.x = 1.0f;
    vec0.y = 0.0f;
    vec0.z = 0.0f;
    vec1.x = 0.0f;
    vec1.y = 1.0f;
    vec1.z = 0.0f;

    lbl_8006E1C0(&vec0, &vec0);
    lbl_8006E1C0(&vec1, &vec1);

    *arg0 = lbl_8006D24C(vec0.y, vec0.x);
    *arg1 = -lbl_8006D24C(vec0.z, lbl_8006D0B4(mathutil_sum_of_sq_2(vec0.y, vec0.x)));

    lbl_8006D91C(*arg0);
    mathutil_mtxA_rotate_y(*arg1);

    fn_8006E2B0(&vec1, &vec1);
    *arg2 = lbl_8006D24C(vec1.z, vec1.y);

    lbl_8006DB30();
}

void fn_8006F6A8(EulerAngles *self) {
    Vec3 vec_b;
    Vec3 vec_a;

    lbl_8006DAEC();

    vec_a.x = 1.0f;
    vec_a.y = 0.0f;
    vec_a.z = 0.0f;
    vec_b.x = 0.0f;
    vec_b.y = 1.0f;
    vec_b.z = 0.0f;

    lbl_8006E1C0(&vec_a, &vec_a);
    lbl_8006E1C0(&vec_b, &vec_b);

    self->angle_z = lbl_8006D24C(vec_a.y, vec_a.x);
    self->angle_x = -lbl_8006D24C(vec_a.z, lbl_8006D0B4(mathutil_sum_of_sq_2(vec_a.y, vec_a.x)));

    lbl_8006D91C(self->angle_z);
    mathutil_mtxA_rotate_y(self->angle_x);
    fn_8006E2B0(&vec_b, &vec_b);
    self->angle_y = lbl_8006D24C(vec_b.z, vec_b.y);

    lbl_8006DB30();
}
f32 fn_8006F774(f32 arg0, f32 arg1) {
    lbl_801A6618 = arg0 / 2.0f;
    lbl_801A661C = arg1 / 2.0f;
    return lbl_801A6618;
}

void fn_8006F78C(void *arg0, Vec3 *arg1, f32 arg2) {
    f32 value0;
    f32 value1;
    f32 value2;
    f32 factor;

    lbl_8006E1B0(arg0, arg1);
    value2 = arg1->z;
    if (PPC_FABSF(value2) > 1.1920928955078125e-07) {
        factor = lbl_801A661C / (value2 * arg2);
        value0 = -arg1->x * factor;
        arg1->x = lbl_801A6618 + value0;
        value1 = arg1->y * factor;
        arg1->y = lbl_801A661C + value1;
    } else {
        arg1->x = 10000.0f;
        arg1->y = 10000.0f;
    }
}

void fn_8006F828(void *arg0, Vec3 *arg1, f32 arg2) {
    f32 value0;
    f32 value1;
    f32 value2;
    f32 factor;
    f32 cur0;
    f32 cur1;

    lbl_8006E1B0(arg0, arg1);
    value2 = arg1->z;
    if (PPC_FABSF(value2) > 1.1920928955078125e-07) {
        factor = lbl_801A661C / (value2 * arg2);
        value0 = -arg1->x * factor;
        arg1->x = lbl_801A6618 + value0;
        value1 = arg1->y * factor;
        arg1->y = lbl_801A661C + value1;
        cur0 = arg1->x;
        if (cur0 < 2.0f * lbl_801A6618 && cur0 > 0.0f) {
            cur1 = arg1->y;
            if (cur1 < 2.0f * lbl_801A661C && cur1 > 0.0f) {
                return;
            }
        }
    }
    arg1->x = 10000.0f;
    arg1->y = 10000.0f;
}

void fn_8006F900(void *arg0, Vec3 *arg1, f32 arg2) {
    f32 value8;
    f32 factor;

    lbl_8006E1B0(arg0, arg1);
    value8 = arg1->z;
    if (PPC_FABSF(value8) > 1.1920928955078125e-07) {
        factor = -1.0f / (value8 * arg2);
        arg1->x = factor * (arg1->x * (2.0f * lbl_801A661C / (2.0f * lbl_801A6618)));
        arg1->y = arg1->y * factor;
    } else {
        arg1->x = 10000.0f;
        arg1->y = 10000.0f;
    }
}

void fn_8006F9A4(f32 arg0, f32 (*arg1)[4], f32 (*arg2)[4], f32 (*arg3)[4]) {
    Vec4 loc_28;
    Vec4 loc_18;
    Vec4 loc_8;

    lbl_8006DBAC(arg1);
    fn_8006E5FC((f32 *)&loc_28);
    lbl_8006DBAC(arg2);
    fn_8006E5FC((f32 *)&loc_18);
    fn_8006EB4C(&loc_8, &loc_28, &loc_18, arg0);
    mathutil_mtxA_from_quat(&loc_8);
    lbl_8006DC34(arg3);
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

void fn_8006FA24(f32 arg0, Vec4 *arg1, Vec4 *arg2, Vec4 *arg3) {
    lbl_8006D5A4((Vec3 *)&arg1[0], (Vec3 *)&arg2[0], (Vec3 *)&arg3[0], arg0);
    lbl_8006D5A4((Vec3 *)&arg1[1], (Vec3 *)&arg2[1], (Vec3 *)&arg3[1], arg0);
    mathutil_cross4(&arg3[0], &arg3[1], &arg3[2]);
    mathutil_cross4(&arg3[2], &arg3[0], &arg3[1]);
    lbl_8006D668(&arg3[0]);
    lbl_8006D668(&arg3[1]);
    lbl_8006D668(&arg3[2]);
}

void fn_8006FB20(f32 arg0, Vec4 *arg1) {
    Vec4 *const p = (Vec4 *)lbl_801A6D00->mtxA;

    lbl_8006D5A4((Vec3 *)&p[0], (Vec3 *)&arg1[0], (Vec3 *)&p[0], arg0);
    lbl_8006D5A4((Vec3 *)&p[1], (Vec3 *)&arg1[1], (Vec3 *)&p[1], arg0);
    mathutil_cross4(&p[0], &p[1], &p[2]);
    mathutil_cross4(&p[2], &p[0], &p[1]);
    lbl_8006D668(&p[0]);
    lbl_8006D668(&p[1]);
    lbl_8006D668(&p[2]);
}

#ifdef __MWERKS__
asm void fn_8006FC1C(void) {
    nofralloc
    lbz r6, 0x0(r3)
    lbz r7, 0x0(r4)
    mr r5, r3
    cmpw r6, r7
    li r3, 0x0
    bnelr
L_8006FC34:
    lbzu r6, 0x1(r5)
    lbzu r7, 0x1(r4)
    cmpw r6, r7
    cmpwi cr1, r6, 0x0
    cmpwi cr5, r7, 0x0
    bnelr
    bne cr1, L_8006FC34
    bne cr5, L_8006FC34
    li r3, 0x1
    blr
}
#else
/* 1 when two strings are equal. Like retail, the first characters are not checked for the end. */
s32 fn_8006FC1C(const char *a, const char *b) {
    if (*a != *b) return 0;
    do {
        if (*++a != *++b) return 0;
    } while (*a != 0);
    return 1;
}
#endif

#ifdef __MWERKS__
asm void fn_8006FC5C(void) {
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
    beq L_8006FCAC
L_8006FC84:
    lbzu r7, 0x1(r6)
    lbzu r8, 0x1(r4)
    subic. r5, r5, 0x1
    cmpw cr1, r7, r8
    cmpwi cr5, r7, 0x0
    cmpwi cr6, r8, 0x0
    bnelr cr1
    beq L_8006FCAC
    bne cr5, L_8006FC84
    bne cr6, L_8006FC84
L_8006FCAC:
    li r3, 0x1
    blr
}
#else
/* The same for at most n characters; 0 when n is 0. */
s32 fn_8006FC5C(const char *a, const char *b, s32 n) {
    if (n == 0 || *a != *b) return 0;
    while (--n != 0) {
        if (*++a != *++b) return 0;
        if (*a == 0) break;
    }
    return 1;
}
#endif

