/* Previously matched Japan/PAL units of motasglist_b.c, retained until that TU matches those releases as one unit. */
#include "types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/motasglist.h"

extern void fn_1_41328(void *arg0);
extern void fn_1_43264(void *arg0, f32 arg1);
extern void lbl_8006DAEC(void);
extern void lbl_8006DB30(void);
extern void lbl_8006D668(void *vector);
extern void lbl_8006DBAC(void *value);
extern void fn_1_449A8(void *vector);
extern void lbl_8006DB74(void *value);
extern u32 lbl_1_bss_384CC;
extern struct fn_1_41850_lbl_801A6410 lbl_801A6410;
extern void fn_1_46B4(u32, void *, const char *, int);
extern const f64 lbl_1_rodata_F40;
extern const f32 lbl_1_rodata_F34;
extern const f32 lbl_1_rodata_F30;
extern const f64 lbl_1_rodata_F48;
extern const f32 lbl_1_rodata_F38;
extern void fn_8006E5FC(void *);
extern const f32 lbl_1_rodata_F50;
extern const f32 lbl_1_rodata_F54;

/* fzgx:begin fn_1_442D8 */
typedef struct fn_1_442D8_Key {
    u16 flags;
    u16 frame;
    f32 value;
    f32 tanIn;
    f32 tanOut;
} fn_1_442D8_Key;
struct fn_1_442D8_Arg0 { f32 unk_0, unk_4, unk_8; };
struct fn_1_442D8_Arg1 { u8 pad_0[0xD4]; u16 unk_D4[36]; fn_1_442D8_Key *unk_11C[1]; };
extern const f32 lbl_1_rodata_F50, lbl_1_rodata_F70, lbl_1_rodata_F74, lbl_1_rodata_F78, lbl_1_rodata_F7C;
extern const f64 lbl_1_rodata_F58, lbl_1_rodata_F60;

/* Evaluate a keyframe track: linear (mode 1) or Hermite (mode 0) between the bracketing keys. */
#define EVAL_TRACK(idx, dst)                                                                        \
    {                                                                                               \
        s32 i;                                                                                      \
        u32 count = arg1->unk_D4[idx];                                                              \
        if (count != 0) {                                                                           \
            fn_1_442D8_Key *keys = arg1->unk_11C[idx];                                              \
            fn_1_442D8_Key *key;                                                                    \
            u32 start;                                                                              \
            f32 c, b, a, value, duration, t, t3, t2, three, negprod;                                \
            if (arg3 < keys[0].frame) {                                                        \
                value = keys[0].value;                                                              \
            } else if (arg3 >= keys[count - 1].frame) {                                        \
                value = keys[count - 1].value;                                                      \
            } else {                                                                                \
                key = keys;                                                                         \
                i = 0;                                                                              \
                while (arg3 >= key[1].frame) {                                                 \
                    key++;                                                                          \
                    i++;                                                                            \
                }                                                                                   \
                keys += i;                                                                          \
                key = keys;                                                                         \
                start = key[0].frame;                                                               \
                duration = (key[1].frame - (s32)start);                                   \
                t = (arg3 - start) / duration;                                                 \
                value = key[0].value;                                                               \
                a = key[1].value;                                                                   \
                b = key[0].tanOut;                                                                  \
                c = key[1].tanIn;                                                                   \
                switch (key[0].flags & 3) {                                                         \
                case 1:                                                                             \
                    value = value + (f32)(t * (a - value));                                         \
                    break;                                                                          \
                case 0:                                                                             \
                    t2 = t * t;                                                                     \
                    t3 = t2 * t;                                                                    \
                    three = lbl_1_rodata_F70 * t2;                                                  \
                    negprod = lbl_1_rodata_F78 * t3;                                                \
                    value = (f32)(value * (lbl_1_rodata_F50 + ((f32)(2.0f * t3) - three))) +        \
                            (f32)(a * (negprod + three));                                           \
                    value = value + (f32)((lbl_1_rodata_F7C * duration) *                      \
                                          ((f32)(b * (t + (t3 - (f32)(2.0f * t2)))) +               \
                                           (f32)(c * (t3 - t2))));                                  \
                    break;                                                                          \
                }                                                                                   \
            }                                                                                       \
            dst = value;                                                                            \
            result = 1;                                                                             \
        }                                                                                           \
    }

s32 fn_1_442D8(struct fn_1_442D8_Arg0 *arg0, struct fn_1_442D8_Arg1 *arg1, u32 arg2, f32 arg3) {
    s32 result = 0;

    EVAL_TRACK((u16)arg2, arg0->unk_0)
    EVAL_TRACK((u16)((u16)arg2 + 1), arg0->unk_4)
    EVAL_TRACK((u16)((u16)arg2 + 2), arg0->unk_8)
    return result;
}
/* fzgx:end fn_1_442D8 */

/* fzgx:begin fn_1_44884 */
extern void lbl_8006D668(void *vector);
extern f32 *lbl_801A6D00;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

static inline Vec3 *fn_1_44884_cross(Vec3 *a, Vec3 *b, Vec3 *out) {
    f32 ax;
    f32 ay;
    f32 az;
    f32 bx;
    f32 by;
    f32 bz;
    f32 x;
    f32 y;
    f32 z;

    ay = a->y;
    bz = b->z;
    az = a->z;
    by = b->y;
    bx = b->x;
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
    return out;
}

#pragma opt_propagation off
void fn_1_44884(Vec3 *dir) {
    Vec3 side;
    Vec3 up;
    Vec3 *pu = &up;

    pu->x = lbl_801A6D00[2];
    pu->y = lbl_801A6D00[6];
    pu->z = lbl_801A6D00[10];
    lbl_8006D668(fn_1_44884_cross(pu, dir, &side));
    fn_1_44884_cross(dir, &side, pu);
    lbl_801A6D00[0] = dir->x;
    lbl_801A6D00[4] = dir->y;
    lbl_801A6D00[8] = dir->z;
    lbl_801A6D00[1] = side.x;
    lbl_801A6D00[5] = side.y;
    lbl_801A6D00[9] = side.z;
    lbl_801A6D00[2] = pu->x;
    lbl_801A6D00[6] = pu->y;
    lbl_801A6D00[10] = pu->z;
}
#pragma opt_propagation reset
/* fzgx:end fn_1_44884 */

/* fzgx:begin fn_1_449A8 */
#include "mathutil_lc.h"
#include "psvec.h"

extern void fn_8006E978(void *out, void *a, void *b);
extern void mathutil_mtxA_from_quat(void *q);
extern void lbl_8006DFC4(void *mtx);
extern f32 *lbl_801A6D00;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Vec4;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Quat;

typedef struct {
    u8 data[56];
} TmpMtx;

void fn_1_449A8(void *vector) {
    Vec3 src;
    Vec3 v;
    Quat q;
    TmpMtx m;
    Vec4 *p;

    p = (Vec4 *)lbl_801A6D00;
    src.x = p[0].x;
    src.y = p[1].x;
    src.z = p[2].x;

    lbl_8006DB74(&m);

    psvec_set(&v, mathutilData->mtxA[2][3], mathutilData->mtxA[1][3],
        mathutilData->mtxA[0][3]);

    fn_8006E978(&q, &src, vector);
    mathutil_mtxA_from_quat(&q);
    lbl_8006DFC4(&m);

    mathutilData->mtxA[0][3] = v.x;
    mathutilData->mtxA[1][3] = v.y;
    mathutilData->mtxA[2][3] = v.z;
}
/* fzgx:end fn_1_449A8 */
