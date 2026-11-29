#include "types.h"
#include "ppc_intrinsics.h"
#include "mathutil_lc.h"
#include "game/vec3.h"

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
    Vec3 dir;
    Vec3 up;
} DirUp;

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

extern f32 (*lbl_801A6D00)[4];
extern f32 lbl_801A6618;
extern f32 lbl_801A661C;

extern void fn_8006E2B0(void *, void *);
extern void fn_8006E5FC(f32 *arg0);
extern void fn_8006EB4C(Vec4 *arg0, const Vec4 *arg1, const Vec4 *arg2, f32 arg3);
extern f32 lbl_8006D0B4(f32 p0);
extern s32 lbl_8006D24C(f32 p0, f32 p1);
extern void lbl_8006D5A4(Vec3 *a, Vec3 *b, Vec3 *out, f32 t);
extern f32 lbl_8006D668(void *p0);
extern void lbl_8006D7DC(void *p0);
extern void lbl_8006D890(s16 angle);
extern void lbl_8006D8D8();
extern void lbl_8006D91C(s16 angle);
extern void lbl_8006DAEC();
extern void lbl_8006DB30(void);
extern void lbl_8006DBAC(void *p0);
extern u32 lbl_8006DC34(u32 p0);
extern void lbl_8006DF44(void);
extern void lbl_8006E0C8(Vec3 *value);
extern void lbl_8006E1B0(void *p0, void *p1);
extern void lbl_8006E1C0(void *, void *);
extern void mathutil_mtxA_from_quat(void *p0);
extern void mathutil_mtxA_rotate_x(s16 p0);
extern void mathutil_mtxA_rotate_y(s16 angle);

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

static inline void mathutil_cross3(Vec3 *a, Vec3 *b, Vec3 *out) {
    f32 ax;
    f32 ay = a->y;
    f32 az = a->z;
    f32 bx = b->x;
    f32 bz = b->z;
    f32 by = b->y;
    f32 x;
    f32 y;
    f32 z;

    ax = a->x;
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

/* WARNING: compiler-diff device, not original code: without opt_propagation off fn_8006F1F0 differs by 20 instructions */
#pragma opt_propagation off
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
    mathutil_cross3(arg1, &v, &w);
    if (0.0f == lbl_8006D668(&w)) {
        lbl_8006D7DC(arg0);
        return;
    }
    mathutil_cross3(&v, &w, &u);
    if (0.0f == lbl_8006D668(&u)) {
        lbl_8006D7DC(arg0);
        return;
    }
    p = (Mat34 *)lbl_801A6D00;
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
#pragma opt_propagation reset

u16 fn_8006F394(void) {
    /* WARNING: compiler-diff device, not original code: volatile keeps the three stack stores of v that retail performs (v is never read); plain Vec3 drops them (13 instructions differ), also when the call reads v.x / v.z (13, 14) */
    volatile Vec3 v;
    f32 a;
    f32 b;
    f32 c;
    f32 scale;

    scale = 1.0f;
    a = mathutilDataV->mtxA[0][2] * scale;
    c = mathutilDataV->mtxA[2][2] * scale;
    b = mathutilDataV->mtxA[1][2] * scale;
    v.x = a;
    v.y = b;
    v.z = c;
    return lbl_8006D24C(a, c);
}

/* WARNING: compiler-diff device, not original code: without opt_propagation off fn_8006F3E4 differs by 3 instructions (one stfs of vec scheduled later); reordering the pos/dir stores, folding the loads or a scale local give 16 / 8 / 6 */
#pragma opt_propagation off
void fn_8006F3E4(s16 *arg0, s16 *arg1, s16 *arg2) {
    f32 neg;
    f32 sum;
    f32 mz;
    f32 my;
    f32 mx;
    VecPair vec;
    f32 z;
    f32 x;

    lbl_8006DAEC(arg0, arg1, arg2);

    vec.pos.x = 0.0f;
    vec.pos.y = 1.0f;
    vec.pos.z = 0.0f;

    neg = -1.0f;
    mx = mathutilData->mtxA[0][2];
    my = mathutilData->mtxA[1][2];
    mz = mathutilData->mtxA[2][2];

    vec.dir.x = mx * neg;
    vec.dir.y = my * neg;
    vec.dir.z = mz * neg;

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
#pragma opt_propagation reset

/* WARNING: compiler-diff device, not original code: without opt_common_subs off fn_8006F4E0 differs by 27 instructions */
#pragma opt_common_subs off
/* WARNING: compiler-diff device, not original code: without opt_dead_assignments off fn_8006F4E0 differs by 10 instructions (the 0.0f/1.0f literal family, see MWCC_IDIOMS dead ends) */
#pragma opt_dead_assignments off
void fn_8006F4E0(s16 *arg0) {
    DirUp v;
    lbl_8006DAEC();
    v.up.x = 0.0f;
    v.up.y = 1.0f;
    v.up.z = 0.0f;
    {
        f32 a, b, c;
        f32 scale = -1.0f;
        a = mathutilData->mtxA[0][2] * scale;
        b = mathutilData->mtxA[1][2] * scale;
        c = mathutilData->mtxA[2][2] * scale;
        v.dir.x = a;
        v.dir.y = b;
        v.dir.z = c;
    }
    lbl_8006E1C0(&v.up, &v.up);
    {
        f32 z;
        f32 x;
        f32 magnitude;
        x = v.dir.x;
        z = v.dir.z;
        magnitude = x * x;
        magnitude += z * z;
        arg0[0] = lbl_8006D24C(v.dir.y, lbl_8006D0B4(magnitude));
    }
    arg0[1] = lbl_8006D24C(v.dir.x, v.dir.z) - 0x8000;
    lbl_8006D8D8(arg0[1]);
    mathutil_mtxA_rotate_x(arg0[0]);
    fn_8006E2B0(&v.up, &v.up);
    arg0[2] = -lbl_8006D24C(v.up.x, v.up.y);
    lbl_8006DB30();
}
#pragma opt_dead_assignments reset
#pragma opt_common_subs reset

/* WARNING: compiler-diff device, not original code: without opt_dead_assignments off fn_8006F5C4 differs by 9 instructions (0.0f/1.0f literal family) */
#pragma opt_dead_assignments off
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
    {
        f32 y;
        f32 x;
        f32 magnitude;

        y = vec0.y;
        x = vec0.x;
        magnitude = y * y;
        magnitude += x * x;
        *arg1 = -lbl_8006D24C(vec0.z, lbl_8006D0B4(magnitude));
    }

    lbl_8006D91C(*arg0);
    mathutil_mtxA_rotate_y(*arg1);

    fn_8006E2B0(&vec1, &vec1);
    *arg2 = lbl_8006D24C(vec1.z, vec1.y);

    lbl_8006DB30();
}
#pragma opt_dead_assignments reset

/* WARNING: compiler-diff device, not original code: without opt_common_subs off fn_8006F6A8 differs by 12 instructions; the x/y magnitude block of fn_8006F5C4 is codegen-neutral but does not remove it (9) */
#pragma opt_common_subs off
void fn_8006F6A8(EulerAngles *self) {
    Vec3 vec_b;
    Vec3 vec_a;
    f32 sum;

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
    sum = vec_a.y;
    sum = sum * vec_a.y;
    self->angle_x = -lbl_8006D24C(vec_a.z, lbl_8006D0B4(sum + vec_a.x * vec_a.x));

    lbl_8006D91C(self->angle_z);
    mathutil_mtxA_rotate_y(self->angle_x);
    fn_8006E2B0(&vec_b, &vec_b);
    self->angle_y = lbl_8006D24C(vec_b.z, vec_b.y);

    lbl_8006DB30();
}
#pragma opt_common_subs reset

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

void fn_8006F9A4(f32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    Vec4 loc_28;
    Vec4 loc_18;
    Vec4 loc_8;

    lbl_8006DBAC((void *)arg1);
    fn_8006E5FC((f32 *)&loc_28);
    lbl_8006DBAC((void *)arg2);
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

void fn_8006FB20(f32 arg0, u32 arg1) {
    Vec4 *const p = (Vec4 *)lbl_801A6D00;

    lbl_8006D5A4((Vec3 *)&p[0], (Vec3 *)arg1, (Vec3 *)&p[0], arg0);
    lbl_8006D5A4((Vec3 *)&p[1], (Vec3 *)(arg1 + 16), (Vec3 *)&p[1], arg0);
    mathutil_cross4(&p[0], &p[1], &p[2]);
    mathutil_cross4(&p[2], &p[0], &p[1]);
    lbl_8006D668(&p[0]);
    lbl_8006D668(&p[1]);
    lbl_8006D668(&p[2]);
}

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

