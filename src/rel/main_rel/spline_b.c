#include "types.h"
#include "ppc_intrinsics.h"
extern void fn_1_F5D94(void *);
#include "rel/main_rel/globals.h"
#include "rel/main_rel/spline.h"

extern void mathutil_quat_mult(f32 *, f32 *, f32 *);
extern void fn_1_F56F8(f32 *out, f32 *in);
extern const f32 lbl_1_rodata_6D78;
extern void fn_1_F57A8(f32 *out, f32 *in);
extern const f32 lbl_1_rodata_6D70;
extern f64 fn_80088538(f32);
extern f64 fn_800883E8(f32);
extern f32 lbl_8006D0B4(f32);
extern f64 fn_80087E80(f32);
extern void fn_8006E8DC(void *);
extern void fn_1_9A508(Obj_1_data_2A7E0 *arg0);
extern void fn_1_F5B88(Obj_1_data_2A7E0_At3C *arg0);
extern void fn_1_9AD88(void);
struct fn_1_F65A0_Arg0;
extern void fn_1_F65A0(struct fn_1_F65A0_Arg0 *effect);
extern void fn_1_F7578(void);
extern void fn_8001D32C(u32 *);
extern void fn_80008BEC(void *dst, s32 value, u32 size);
extern void fn_1_F75D8(void *, int, int, int);
extern void fn_1_F8918(u8 *, u8 *);
extern s32 memcmp(u8 *, Obj_1_bss_7F0C0 *, u32);
extern void fn_1_F85A0(Obj_1_bss_7F0C0 *, u8 *);
extern u16 lbl_1_data_414[36];
extern int fn_1_8D5F0(s16 value);
extern void fn_1_F7CAC(s16);
extern s32 fn_1_F7BE4(s16);
extern void fn_1_F7F48(s16 value);
extern int fn_1_14D6D8(s16 value);
extern void fn_1_F83F0(s16 value);
extern void fn_1_F8214(s16 value);
extern void fn_1_F8A04(void);
extern void fn_1_F8A90(void);
extern void fn_1_F8A7C(void);
extern void fn_1_F8AFC(u32 value);
extern void fn_1_F8B64(void);
extern void fn_1_F8BA8(void);
extern void fn_1_F8B7C(void);
extern void fn_1_F8BD4(void);
extern void fn_1_F8C28(s32 value);
extern void fn_1_F8CCC(s32 value);
extern void fn_1_F8CA0(s32 value);
extern struct Table lbl_1_rodata_6FF0;
extern void strcpy(void *arg0, u32 arg1);
extern void fn_1_F9D04(u8 index);
extern void fn_1_F9D90(void);
extern void fn_1_F9E38(void);
extern void fn_1_F9EE4(s32 value);
extern u8 fn_1_FA69C(s32 index);
extern void fn_1_3EF14(void *);
extern s32 fn_1_58C4(void);
extern void fn_1_FA89C(Obj_1_data_2A7E0_At3C *obj);
extern void fn_1_76BF8(void);
extern void fn_1_72648(void);
extern void fn_1_FB0B4(Obj_1_bss_84428 *data);
extern void fn_1_FB180(int *value);
extern void fn_1_9AD54(void);
extern void fn_1_FB18C(void);

extern void fn_1_F8918(u8 *, u8 *);
extern u16 lbl_1_data_414[36];
extern void PADControlMotor(int index, int value);
extern u32 lbl_801A66A0;

/* fzgx:begin fn_1_F5B88 */
extern s32 fn_1_58C4(void);
extern u32 lbl_801A63C0;

typedef struct {
    f32 x, y, z;
} Vec3f;

typedef struct {
    Vec3f unk_0;
    Vec3f unk_C;
    f32 unk_18;
    f32 unk_1C;
    f32 unk_20;
    f32 unk_24;
    f32 unk_28;
    f32 unk_2C;
    s32 unk_30;
} SplineNode;

typedef struct {
    u8 pad[0x24];
    u32 unk_24;
} NodeTarget;

typedef struct {
    u8 pad[0xA0];
    NodeTarget *unk_A0;
} NodeContainer;

static inline int rand_next(void) {
    lbl_801A63C0 = lbl_801A63C0 * 0x676A4B6B + 0x33CB;
    return (lbl_801A63C0 >> 16) & 0x7FFF;
}

void fn_1_F5B88(Obj_1_data_2A7E0_At3C *arg0) {
    s32 i;
    SplineNode *node;
    NodeContainer *c;
    NodeTarget *target;

    if ((u32)fn_1_58C4() < 2) {
        arg0->unk_10 = 1;
    } else {
        arg0->unk_10 = 0;
        return;
    }

    *(f32 *)&arg0->unk_C = 0.0f;
    node = (SplineNode *)&arg0->unk_14;
    c = (NodeContainer *)lbl_1_bss_38458->unk_8;
    target = c->unk_A0;
    arg0->unk_0 = target->unk_24;
    arg0->unk_4 = target->unk_24;

    for (i = 0; i < 36; i++, node++) {
        node->unk_0.x = 6.0f * (rand_next() / 32767.0f);
        node->unk_0.y = 6.0f * (rand_next() / 32767.0f);
        node->unk_0.z = 6.0f * (rand_next() / 32767.0f);
        node->unk_C = node->unk_0;
        node->unk_18 = 0.0f;
        node->unk_1C = 0.0f;
        node->unk_20 = 0.0f;
        node->unk_24 = 0.0f;
        node->unk_2C = 0.019999999552965164f * ((rand_next() / 32767.0f) + 1.0f);
        node->unk_28 = node->unk_2C;
        node->unk_30 = (15.0f * (rand_next() / 32767.0f));
    }
}
/* fzgx:end fn_1_F5B88 */

/* fzgx:begin fn_1_F5D94 */
#include "rel/main_rel/burner.h"

#ifndef GAME_MAIN_REL_BURNER_TYPES_H
#define GAME_MAIN_REL_BURNER_TYPES_H

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} fn_1_9CCE8_Vec3;

extern void fn_8006E294(fn_1_9CCE8_Vec3 *);

#endif  // GAME_MAIN_REL_BURNER_TYPES_H

/* end game/main_rel/burner_types.h */
/* begin game/vec3.h (fork-deltawave784/windows-and-types@b1e6f2df) */
#ifndef GAME_VEC3_H
#define GAME_VEC3_H

// Three-float vector shared by the main_rel type headers (camera, car, font, ghost,
// live_camera each carried an identical private copy); Vec3f likewise (car, screen_effect,
// stcoli). Hand-owned (librarian).


typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

#endif  // GAME_VEC3_H

/* end game/vec3.h */

struct fn_1_F5D94_lbl_801A6D00 { u32 unk_0; };
extern u32 lbl_801A63C0;
extern struct fn_1_F5D94_lbl_801A6D00 lbl_801A6D00;
extern u32 lbl_801A66CC;
extern void lbl_8006DBAC(Vec3 *);
extern f32 lbl_8006D0B4(f32);

#pragma section code_type ".fzgxpool"
void fzgx_fn_1_F5D94_pool_primer(volatile f32 *p, volatile f64 *q) {  /* fzgx-allow: S2 volatile keeps the verified access order */
    *p = 0.0f; *p = 6.0f; *p = 32767.0f; *p = 0.02f;
    *p = 1.0f; *p = 15.0f; *q = 4503601774854144.0;
    *p = 0.1f; *p = 36.0f; *q = 0.5; *p = 1.5f; *p = 2.0f;
    *p = 0.4f; *p = 0.5f; *p = 0.2f; *p = 30.0f; *p = 180.0f;
    *p = 2.5f; *p = 0.025f; *p = 0.0005f; *p = 0.04f; *p = 0.05f;
}
#pragma section code_type ".text"

#define F(o) (*(f32 *)((u8 *)v13 + (o)))
#define I(o) (*(s32 *)((u8 *)v13 + (o)))
static inline s32 fn_1_F5D94_rnd(void) {
    lbl_801A63C0 = lbl_801A63C0 * 0x676A4B6B + 0x33CB;
    return (lbl_801A63C0 >> 16) & 0x7FFF;
}
#define RND() ((f32)fn_1_F5D94_rnd() / 32767.0f)

static inline f32 fn_1_F5D94_distance(fn_1_9CCE8_Vec3 *a, fn_1_9CCE8_Vec3 *b) {
    f32 dx = a->x;
    f32 dy = a->y;
    f32 dz = a->z;
    dx -= b->x;
    dy -= b->y;
    dz -= b->z;
    dx = (dx * dx);
    dx += dy * dy;
    dx += dz * dz;
    return lbl_8006D0B4(dx);
}

static inline f32 fn_1_F5D94_clamp(f32 value, f32 low, f32 high) {
    if (value < low) return low;
    if (value > high) return high;
    return value;
}

static inline f32 fn_1_F5D94_reciprocal(f32 value) {
    return 1.0f / (1.0f + (f32)(2.5f * value));
}
void fn_1_F5D94(void *arg0) {
    f32 v5;
    f32 v0, v1, v2, v6, v9, v10, v11;
    s32 v12;
    void *v13 = arg0;
    s32 v8;
    f32 v21;
    f32 v36;
    fn_1_9CCE8_Vec3 loc_14;
    fn_1_9CCE8_Vec3 loc_8;

    lbl_8006DBAC((Vec3 *)lbl_801A66CC);
    fn_8006E294(&loc_8);
    lbl_8006DBAC((Vec3 *)(lbl_801A6D00.unk_0 + 48));
    fn_8006E294(&loc_14);
    F(8) = fn_1_F5D94_distance(&loc_14, &loc_8);
    v2 = F(12);
    F(12) = v2 + (f32)(0.1f * (1.0f - v2));
    v5 = F(8);
    v8 = (36.0f * F(12));
    if (v5 > 0.5) {
        v9 = 2.0f;
        v6 = 1.5f;
        v10 = v5 - v9;
        v6 = fn_1_F5D94_clamp(v10, v6, v9);
        v11 = 1.0f / v6;
        v8 = (v8 * v11);
    }
    v13 = (u8 *)v13 + 20;
    for (v12 = 36; v12 > 0; v12--) {
        if (v8 > v12 && I(48) == 0) {
            v21 = 0.0f;
            F(0) = 6.0f * RND();
            F(4) = 6.0f * RND();
            F(8) = 6.0f * RND();
            *(fn_1_9CCE8_Vec3 *)((u8 *)v13 + 12) = *(fn_1_9CCE8_Vec3 *)v13;
            F(24) = v21 + (f32)(0.4f * (RND() - 0.5f));
            F(28) = 0.1f + (f32)(0.2f * RND());
            F(32) = v21 + (f32)(0.4f * (RND() - 0.5f));
            F(36) = v21;
            F(40) = 0.02f * (1.0f + RND());
            F(44) = 0.02f * (1.0f + RND());
            F(40) = F(44);
            I(48) = (30.0f + (f32)(180.0f * RND()));
        }
        if (I(48) > 0) {
            v0 = F(24);
            v1 = F(28);
            v2 = F(32);
            v0 = (f32)(v0 * v0);
            v0 += v1 * v1;
            v0 += v2 * v2;
            v5 = fn_1_F5D94_reciprocal(v36 = lbl_8006D0B4(v0));
            F(40) = (1.0f - (f32)(v5 * RND())) * F(44);
            v0 = RND();
            F(24) = F(24) + (f32)(0.025f * (v36 * (v0 - 0.5f)));
            v0 = RND();
            F(28) = F(28) + (f32)(0.025f * (v36 * (v0 - 0.5f)));
            v0 = RND();
            F(32) += (f32)(0.025f * (v36 * (v0 - 0.5f)));
            v21 = 0.0f;
            F(28) += 0.0005f;
            F(24) += (f32)(0.04f * (v21 - F(24)));
            F(28) += (f32)(0.04f * (0.2f - F(28)));
            F(32) += (f32)(0.04f * (v21 - F(32)));
            *(fn_1_9CCE8_Vec3 *)((u8 *)v13 + 12) = *(fn_1_9CCE8_Vec3 *)v13;
            v0 = RND();
            F(0) = F(0) + (F(24) + (f32)(0.05f * (v0 - 0.5f)));
            v0 = RND();
            F(4) = F(4) + (F(28) + (f32)(0.05f * (v0 - 0.5f)));
            v0 = RND();
            F(8) = F(8) + (F(32) + (f32)(0.05f * (v0 - 0.5f)));
            while (F(0) < 0.0f) F(0) += 6.0f;
            while (F(0) > 6.0f) F(0) -= 6.0f;
            while (F(4) < 0.0f) F(4) += 6.0f;
            while (F(4) > 6.0f) F(4) -= 6.0f;
            while (F(8) < 0.0f) F(8) += 6.0f;
            while (F(8) > 6.0f) F(8) -= 6.0f;
            I(48)--;
            if (I(48) < 15.0f) {
                F(36) = F(36) * ((f32)I(48) / (I(48) + 1));
            } else {
                F(36) = F(36) + (f32)(0.2f * (1.0f - F(36)));
            }
            if (I(48) <= 0) {
                F(36) = 0.0f;
                I(48) = 0;
            }
        }
        v13 = (u8 *)v13 + 52;
    }
}
/* fzgx:end fn_1_F5D94 */

/* fzgx:begin fn_1_F65A0 */
#include "rel/main_rel/burner.h"
#include "rel/main_rel/camera.h"
#include "game/vec3.h"
#include "rel/main_rel/car_test.h"
#include "dolphin/gx.h"

#ifndef GAME_MAIN_REL_BURNER_TYPES_H
#define GAME_MAIN_REL_BURNER_TYPES_H

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} fn_1_9CCE8_Vec3;

extern void fn_8006E294(fn_1_9CCE8_Vec3 *);

#endif  // GAME_MAIN_REL_BURNER_TYPES_H
#ifndef GAME_MAIN_REL_CAMERA_TYPES_H
#define GAME_MAIN_REL_CAMERA_TYPES_H


typedef struct Transform {
    u8 pad_08[0x8];
    f32 unk_08;
    u8 pad_0c[0xc];
    f32 unk_18;
    u8 pad_1c[0xc];
    f32 unk_28;
    u8 pad_2c[0x24];
    u8 unk_50[0x2c];
    u32 unk_7C;
} Transform;

typedef struct CameraStateLocal {
    u8 pad_d4[0xd4];
    f32 unk_D4;
    f32 unk_D8;
    f32 unk_DC;
} CameraStateLocal;

extern Transform *lbl_801A6D00;
extern CameraStateLocal *lbl_801A66CC;

#endif  // GAME_MAIN_REL_CAMERA_TYPES_H

/* end game/main_rel/camera_types.h */
/* begin game/main_rel/car_test_types.h (fork-deltawave784/windows-and-types@f88123fa) */
#ifndef GAME_MAIN_REL_CAR_TEST_TYPES_H
#define GAME_MAIN_REL_CAR_TEST_TYPES_H

// Types (and the externs that name them) of car_test.c, hoisted out of its prologue so that
// a block can compile standalone and under the prologue. Hand-owned (librarian).


typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Fn183D28Vec3;

extern void lbl_8006E1B0(Fn183D28Vec3 *, Fn183D28Vec3 *);

#endif  // GAME_MAIN_REL_CAR_TEST_TYPES_H

/* end game/main_rel/car_test_types.h */

typedef struct F65Vec { f32 x, y, z; } F65Vec;

typedef struct F65Node {
    F65Vec pos;     /* 0x00 */
    F65Vec unk_C;   /* 0x0C */
    F65Vec prev;    /* 0x18 */
    f32 alpha;      /* 0x24 */
    f32 size;       /* 0x28 */
    f32 unk_2C;
    s32 unk_30;
} F65Node; /* 0x34 */

struct fn_1_F65A0_Arg0 {
    void *unk_0;
    u8 pad_4[4];
    f32 unk_8;
    u8 pad_C[8];
    F65Node nodes[36]; /* 0x14 */
};

typedef struct F65Color { u8 r, g, b, a; } F65Color;
typedef struct F65Mtx { f32 m[3][4]; } F65Mtx;

extern f32 lbl_8006D668(void *);
extern s32 fn_1_54E34(void *, f32);
extern u32 GXLoadPosMtxImm(u32, u32);
extern u32 fn_800720B0(u32);
extern void fn_800736C0(u32, F65Color);
extern s16 lbl_8006D24C(f32, f32);
extern u32 lbl_8006D7DC(void *);
extern u32 lbl_8006DB74(void *);
extern u32 lbl_8006E0C8(void *);
extern u32 mathutil_mtxA_rotate_z(s16);
extern void fn_8003462C(u32, u32, u32);
extern void fn_8007245C(u32);
extern void fn_800724C8(void);
extern void fn_80072864(u32);
extern void fn_800728A8(s32, s32, s32, s32);
extern void fn_80072C24(s32, s32, s32, s32, s32);
extern void fn_80072CC4(s32, s32, s32, s32, s32);
extern void fn_80072D64(s32, s32, s32, s32, u8, s32);
extern void fn_80072E20(s32, s32, s32, s32, u8, s32);
extern void fn_800734A8(u32, s32, s32, s32);
extern void fn_800735C8(s32, s32);
extern void fn_80073620(s32, s32);
extern void fn_80073678(u32);
extern void fn_80073778(void *, s32);
extern void fn_80073898(u32);
extern void fn_80073C6C(s32);
extern void fn_800745A4(u32, s32, s32, u32, u32, u32);
extern void fn_80074660(u32);
extern void fn_80074788(u32);
extern void fn_80074918(u8, s32, u8);
extern void lbl_8006D758(void);
extern void lbl_8006DBAC(Vec3 *);
extern void lbl_8006E0A4(void *);
extern void lbl_8006E15C(f32, f32, f32);

static inline F65Color F65AssignColor(F65Color *dst, F65Color src) {
    *dst = src;
    return src;
}

#pragma section code_type ".fzgxpool"
static void fzgx_pool_primer(f32 *f, f64 *g) {
 *f++ = 0.0000000000000000f;
 *f++ = 6.0000000000000000f;
 *f++ = 32767.000000000000f;
 *f++ = 0.019999999552965164f;
 *f++ = 1.0000000000000000f;
 *f++ = 15.000000000000000f;
 *g++ = 4503601774854144.0;
 *f++ = 0.10000000149011612f;
 *f++ = 36.000000000000000f;
 *g++ = 0.50000000000000000;
 *f++ = 1.5000000000000000f;
 *f++ = 2.0000000000000000f;
 *f++ = 0.40000000596046448f;
 *f++ = 0.50000000000000000f;
 *f++ = 0.20000000298023224f;
 *f++ = 30.000000000000000f;
 *f++ = 180.00000000000000f;
 *f++ = 2.5000000000000000f;
 *f++ = 0.025000000372529030f;
 *f++ = 0.00050000002374872565f;
 *f++ = 0.039999999105930328f;
 *f++ = 0.050000000745058060f;
 *f++ = 0.80000001192092896f;
 *f++ = 0.049999997019767761f;
 *f++ = -10.000000000000000f;
 *f++ = 0.16666667163372040f;
 *f++ = 20.000000000000000f;
 *f++ = 3.7999999523162842f;
 *g++ = -0.10000000000000001;
 *f++ = 10.000000000000000f;
 *f++ = 9.0000000000000000f;
 *f++ = 255.00000000000000f;
 *f++ = 127.50000000000000f;
 *f++ = 25.500000000000000f;
}
#pragma section code_type ".text"

/* Eight dummy vertices that flush the previous draw state. */
#define F65_DUMMY_QUADS()                                                   \
    do {                                                                    \
        F65_DUMMY_VTX(); F65_DUMMY_VTX(); F65_DUMMY_VTX(); F65_DUMMY_VTX(); \
        F65_DUMMY_VTX(); F65_DUMMY_VTX(); F65_DUMMY_VTX(); F65_DUMMY_VTX(); \
    } while (0)
#define F65_DUMMY_VTX()                                                     \
    GXWGFifo.f32 = 0.0f;                                                    \
    GXWGFifo.f32 = 0.0f;                                                    \
    GXWGFifo.f32 = -10.0f;                                                  \
    GXWGFifo.f32 = 0.0f;                                                    \
    GXWGFifo.f32 = 0.0f

/* Byte view of the current colour: indexed access keeps &cur.g/&cur.b live. */
#define CUR(i) (((u8 *)&cur)[i])

static inline f32 F65Scale(f32 factor, f32 age) {
    return 1.0f - (f32)((age - 1.0f) * factor);
}


static inline f32 F65SquareAdd(f32 value, f32 sum) {
    return sum + value * value;
}



void fn_1_F65A0(struct fn_1_F65A0_Arg0 *obj) {
#define arg0 effect
    F65Vec quad[4];
    F65Mtx mtxA;
    F65Mtx mtxB;
    F65Mtx mtxC;
    F65Mtx mtxD;
    F65Vec pos;
    F65Vec dir;
    f32 snap[3];
    f32 offset[3];
    F65Color cur;
    F65Color newColor;
    s32 n;
    F65Node *node;
    s32 k;
    f32 scale;
    f32 alpha;
    f32 size;
    f32 grow;
    f32 dist;
    f32 ratio;
    f32 width;
    f32 len;
    struct fn_1_F65A0_Arg0 *effect;
    s32 i;
    s32 j;
    s16 angle;

    effect = obj;
    scale = F65Scale(0.049999997f, arg0->unk_8);
    scale = scale < 0.8f ? 0.8f : scale > 1.0f ? 1.0f : scale;

    fn_80073778(arg0->unk_0, 0);
    fn_800728A8(1, 1, 1, 0);
    fn_80074918(1, 3, 0);
    fn_800720B0(0);
    fn_80072864(0);
    fn_80073C6C(0);
    fn_800745A4(0, 1, 4, 60, 0, 125);
    fn_800734A8(0, 0, 0, 255);
    fn_800735C8(0, 12);
    fn_80073620(0, 28);
    fn_80072C24(0, 15, 8, 14, 15);
    fn_80072D64(0, 0, 0, 0, 1, 0);
    fn_80072CC4(0, 7, 4, 6, 7);
    fn_80072E20(0, 0, 0, 0, 1, 0);
    fn_80073678(1);
    fn_80074660(1);
    fn_80073898(0);
    fn_80074788(0);
    fn_800724C8();
    fn_8007245C(0x2200);
    lbl_8006D758();
    GXLoadPosMtxImm((u32)lbl_801A6D00, 0);

    CUR(0) = 216;
    CUR(1) = 122;
    CUR(2) = 76;
    CUR(3) = 255;
    fn_800736C0(0, cur);
    fn_8003462C(0x90, 0, 8);
    F65_DUMMY_QUADS();

    lbl_8006DBAC((Vec3 *)((u8 *)lbl_801A6D00 + 0x30));
    fn_8006E294((fn_1_9CCE8_Vec3 *)snap);
    if (snap[0] < 0.0f) {
        snap[0] -= 6.0f;
    }
    if (snap[1] < 0.0f) {
        snap[1] -= 6.0f;
    }
    if (snap[2] < 0.0f) {
        snap[2] -= 6.0f;
    }
    snap[0] = 6.0f * (s32)(0.16666667f * snap[0]);
    snap[1] = 6.0f * (s32)(0.16666667f * snap[1]);
    snap[2] = 6.0f * (s32)(0.16666667f * snap[2]);
    lbl_8006E0A4(snap);
    lbl_8006DB74(&mtxA);
    lbl_8006DBAC((Vec3 *)lbl_801A66CC);
    lbl_8006E0A4(snap);
    lbl_8006DB74(&mtxB);

    for (i = -1; i <= 1; i++) {
        offset[2] = 6.0f * i;
        for (j = -1; j <= 1; j++) {
            offset[1] = 6.0f * j;
            for (k = -1; k <= 1; k++) {
                offset[0] = 6.0f * k;
                lbl_8006DBAC((Vec3 *)&mtxA);
                lbl_8006E0A4(offset);
                lbl_8006DB74(&mtxC);
                lbl_8006DBAC((Vec3 *)&mtxB);
                lbl_8006E0A4(offset);
                lbl_8006DB74(&mtxD);

                node = arg0->nodes;
                n = 36;
                do {
                    alpha = node->alpha * scale;
                    /* goto: shared loop-step exit for every rejected node */
                    if (alpha <= 0.0f) {
                        goto next; /* Keep the verified branch to next. */
                    }
                    size = 2.0f * node->size;
                    ratio = (f32)(3.8f * arg0->unk_8) + 1.0f;
                    grow = ratio < 1.0f ? 1.0f : ratio > 20.0f ? 20.0f : ratio;
                    lbl_8006DBAC((Vec3 *)&mtxC);
                    if (fn_1_54E34(node, size * grow) == 0) {
                        goto next; /* goto: loop step */
                    }
                    lbl_8006E1B0((Fn183D28Vec3 *)node, (Fn183D28Vec3 *)&pos);
                    if (pos.z >= -0.1) {
                        goto next; /* goto: loop step */
                    }
                    dist = pos.x * pos.x;
                    dist = F65SquareAdd(pos.y, dist);
                    dist += pos.z * pos.z;
                    dist = lbl_8006D0B4(dist);
                    if (dist > 10.0f) {
                        goto next; /* goto: loop step */
                    }
                    if (dist > 9.0f) {
                        alpha *= 10.0f - dist;
                    } else if (dist < 1.0f) {
                        alpha *= dist;
                    }
                    lbl_8006DBAC((Vec3 *)&mtxD);
                    dir.x = node->pos.x - node->prev.x;
                    dir.y = node->pos.y - node->prev.y;
                    dir.z = node->pos.z - node->prev.z;
                    lbl_8006E1B0((Fn183D28Vec3 *)&dir, (Fn183D28Vec3 *)&dir);
                    if (dir.z >= -0.1) {
                        goto next; /* goto: loop step */
                    }
                    if (dir.z >= -0.1) {
                        goto next; /* goto: loop step */
                    }
                    {
                        f32 left = pos.x - size;
                        f32 bottom = pos.y - size;
                        f32 right = pos.x + size;
                        f32 top = pos.y + size;
                        quad[0].z = pos.z;
                        quad[1].z = pos.z;
                        quad[2].z = pos.z;
                        quad[3].z = pos.z;
                        quad[0].x = left;
                        quad[0].y = bottom;
                        quad[1].x = right;
                        quad[1].y = bottom;
                        quad[2].x = right;
                        quad[2].y = top;
                        quad[3].x = left;
                        quad[3].y = top;
                        dir.x = dir.x * (pos.z / dir.z);
                        dir.y = dir.y * (pos.z / dir.z);
                        dir.z = pos.z;
                        snap[0] = dir.x - pos.x;
                        snap[1] = dir.y - pos.y;
                    }
                    if (0.0f != snap[0] || 0.0f != snap[1]) {
                        snap[2] = 0.0f;
                        len = lbl_8006D668(snap);
                        width = 2.0f * size;
                        pos.x -= (f32)(size * snap[0]);
                        pos.y -= (f32)(size * snap[1]);
                        dir.x += (f32)(size * snap[0]);
                        dir.y += (f32)(size * snap[1]);
                        len += width;
                        angle = lbl_8006D24C(snap[1], snap[0]);
                        lbl_8006D7DC(&pos);
                        mathutil_mtxA_rotate_z(angle);
                        lbl_8006E15C(len / width, 1.0f, 1.0f);
                        mathutil_mtxA_rotate_z((s16)-angle);
                        lbl_8006E0C8(&pos);
                        lbl_8006E1B0((Fn183D28Vec3 *)&quad[0], (Fn183D28Vec3 *)&quad[0]);
                        lbl_8006E1B0((Fn183D28Vec3 *)&quad[1], (Fn183D28Vec3 *)&quad[1]);
                        lbl_8006E1B0((Fn183D28Vec3 *)&quad[2], (Fn183D28Vec3 *)&quad[2]);
                        lbl_8006E1B0((Fn183D28Vec3 *)&quad[3], (Fn183D28Vec3 *)&quad[3]);
                    }
                    newColor.r = 255.0f * alpha;
                    newColor.g = 127.5f * alpha;
                    newColor.b = 25.5f * alpha;
                    if (CUR(0) != newColor.r || CUR(1) != newColor.g || CUR(2) != newColor.b) {
                        newColor.a = 255;
                        fn_800736C0(0, F65AssignColor(&cur, newColor));
                        fn_8003462C(0x90, 0, 8);
                        F65_DUMMY_QUADS();
                    }
                    fn_8003462C(0x80, 0, 4);
                    GXWGFifo.f32 = quad[0].x;
                    GXWGFifo.f32 = quad[0].y;
                    GXWGFifo.f32 = quad[0].z;
                    GXWGFifo.f32 = 0.0f;
                    GXWGFifo.f32 = 0.0f;
                    GXWGFifo.f32 = quad[1].x;
                    GXWGFifo.f32 = quad[1].y;
                    GXWGFifo.f32 = quad[1].z;
                    GXWGFifo.f32 = 1.0f;
                    GXWGFifo.f32 = 0.0f;
                    GXWGFifo.f32 = quad[2].x;
                    GXWGFifo.f32 = quad[2].y;
                    GXWGFifo.f32 = quad[2].z;
                    GXWGFifo.f32 = 1.0f;
                    GXWGFifo.f32 = 1.0f;
                    GXWGFifo.f32 = quad[3].x;
                    GXWGFifo.f32 = quad[3].y;
                    GXWGFifo.f32 = quad[3].z;
                    GXWGFifo.f32 = 0.0f;
                    GXWGFifo.f32 = 1.0f;
                next:
                    node++;
                } while (--n > 0);
            }
        }
    }
}
/* fzgx:end fn_1_F65A0 */

/* fzgx:begin fn_1_F70C0 */
// fn_1_F70C0: returns a constant.
int fn_1_F70C0(void) {
    return 1;
}
/* fzgx:end fn_1_F70C0 */

/* fzgx:begin fn_1_F70C8 */
// fn_1_F70C8: returns a constant.
int fn_1_F70C8(void) {
    return 1;
}
/* fzgx:end fn_1_F70C8 */

/* fzgx:begin fn_1_F70D0 */
// Clear the spline state buffers and mark the state as initialized.
void fn_1_F70D0(void) {
    u32 *state = (u32 *)&lbl_1_bss_7F028;

    fn_80008BEC((u8 *)state + 4, 0, 0x10);
    fn_80008BEC((u8 *)state + 0x14, 0, 0x10);
    *(u8 *)state |= 1;
}
/* fzgx:end fn_1_F70D0 */

/* fzgx:begin fn_1_F7128 */
void fn_1_F7128(void) {
    int i;
    Obj_1_bss_7F03C *dst;
    Obj_1_bss_7F02C *src;

    dst = &lbl_1_bss_7F03C;
    src = &lbl_1_bss_7F02C;
    for (i = 0; i < 4; i++) {
        if (src->unk_0 != 0) {
            dst->unk_0 = src->unk_0;
            if (src->unk_0 == 6 || src->unk_0 == 5) {
                dst->unk_2 = 0;
            } else if ((u8)(src->unk_0 - 1) <= 2 || src->unk_0 == 4) {
                PADControlMotor(i, 1);
                dst->unk_2 = src->unk_2;
            }
            src->unk_0 = 0;
        }
        dst = (Obj_1_bss_7F03C *)((u8 *)dst + 4);
        src = (Obj_1_bss_7F02C *)((u8 *)src + 4);
    }

    dst = &lbl_1_bss_7F03C;
    for (i = 0; i < 4; i++) {
        if (dst->unk_0 == 6) {
            PADControlMotor(i, 0);
            dst->unk_0 = 0;
        } else if (dst->unk_0 == 5) {
            PADControlMotor(i, 2);
            dst->unk_0 = 0;
        } else {
            if (dst->unk_0 == 3) {
                if (lbl_801A66A0 & 1) {
                    PADControlMotor(i, 0);
                } else {
                    PADControlMotor(i, 1);
                }
            }
            if (dst->unk_0 == 4) {
                if (lbl_801A66A0 & 1) {
                    PADControlMotor(i, 2);
                } else {
                    PADControlMotor(i, 1);
                }
            }
            if (dst->unk_2 != 0) {
                dst->unk_2--;
            }
            if (dst->unk_2 == 1) {
                PADControlMotor(i, dst->unk_0 == 1 ? 2 : 0);
                dst->unk_0 = 0;
                dst->unk_2 = 0;
            }
        }
        dst = (Obj_1_bss_7F03C *)((u8 *)dst + 4);
    }
}
/* fzgx:end fn_1_F7128 */

/* fzgx:begin fn_1_F7308 */
void fn_1_F7308(void) {
    fn_1_F7578();
    lbl_1_bss_7F028 &= 0xFE;
}
/* fzgx:end fn_1_F7308 */

/* fzgx:begin fn_1_F7338 */
extern int fn_1_866B4(s8);
extern int fn_1_864FC(s8);
extern void fn_1_F73A8(int, void *, void *);

void fn_1_F7338(int arg0, void *arg1, void *arg2) {
    s8 value;

    value = fn_1_866B4(arg0);
    if (value >= 0) {
        switch (fn_1_864FC(value) & 0x10) {
        case 0:
            fn_1_F73A8(arg0, arg1, arg2);
            break;
        default:
            break;
        }
    }
}
/* fzgx:end fn_1_F7338 */

/* fzgx:begin fn_1_F73A8 */
extern void mathutil_quat_mult(f32 *, f32 *, f32 *);
extern void fn_1_F56F8(f32 *out, f32 *in);
extern const f32 lbl_1_rodata_6D78;
extern void fn_1_F57A8(f32 *out, f32 *in);
extern const f32 lbl_1_rodata_6D70;
extern f64 fn_80088538(f32);
extern f64 fn_800883E8(f32);
extern f32 lbl_8006D0B4(f32);
extern f64 fn_80087E80(f32);
extern void fn_8006E8DC(void *);
extern void fn_1_9A508(Obj_1_data_2A7E0 *arg0);
extern void fn_1_F5B88(Obj_1_data_2A7E0_At3C *arg0);
extern void fn_1_9AD88(void);
extern void fn_1_F65A0(struct fn_1_F65A0_Arg0 *effect);
extern void fn_1_F7578(void);
extern void fn_8001D32C(u32 *);
extern void fn_80008BEC(void *dst, s32 value, u32 size);
extern void fn_1_F75D8(void *, int, int, int);
extern void fn_1_F8918(u8 *, u8 *);
extern s32 memcmp(u8 *, Obj_1_bss_7F0C0 *, u32);
extern void fn_1_F85A0(Obj_1_bss_7F0C0 *, u8 *);
extern u16 lbl_1_data_414[36];
extern int fn_1_8D5F0(s16 value);
extern void fn_1_F7CAC(s16);
extern s32 fn_1_F7BE4(s16);
extern void fn_1_F7F48(s16 value);
extern int fn_1_14D6D8(s16 value);
extern void fn_1_F83F0(s16 value);
extern void fn_1_F8214(s16 value);
extern void fn_1_F8A04(void);
extern void fn_1_F8A90(void);
extern void fn_1_F8A7C(void);
extern void fn_1_F8AFC(u32 value);
extern void fn_1_F8B64(void);
extern void fn_1_F8BA8(void);
extern void fn_1_F8B7C(void);
extern void fn_1_F8BD4(void);
extern void fn_1_F8C28(s32 value);
extern void fn_1_F8CCC(s32 value);
extern void fn_1_F8CA0(s32 value);
extern struct Table lbl_1_rodata_6FF0;
extern void strcpy(void *arg0, u32 arg1);
extern void fn_1_F9D04(u8 index);
extern void fn_1_F9D90(void);
extern void fn_1_F9E38(void);
extern void fn_1_F9EE4(s32 value);
extern u8 fn_1_FA69C(s32 index);
extern void fn_1_3EF14(void *);
extern s32 fn_1_58C4(void);
extern void fn_1_FA89C(Obj_1_data_2A7E0_At3C *obj);
extern void fn_1_76BF8(void);
extern void fn_1_72648(void);
extern void fn_1_FB0B4(Obj_1_bss_84428 *data);
extern void fn_1_FB180(int *value);
extern void fn_1_9AD54(void);
extern void fn_1_FB18C(void);

extern void fn_1_F8918(u8 *, u8 *);
extern u16 lbl_1_data_414[36];
extern void PADControlMotor(int index, int value);
extern u32 lbl_801A66A0;

u8 lbl_1_data_3E8F0 = 0x0F;

void fn_1_F73A8(s32 idx, s32 kind, s32 val) {
    Obj_1_bss_7F02C *p;
    if ((lbl_1_bss_7F028 & 1) == 0) return;
    if (kind == 0) return;
    if (idx < 0 || idx >= 4) return;
    {
        if (val > 180) return;
        if ((lbl_1_data_3E8F0 & (1 << idx)) == 0) return;
        if (kind == 6 || kind == 5) val = 0;
        p = (Obj_1_bss_7F02C *)((u8 *)&lbl_1_bss_7F02C + (idx << 2));
        switch (p->unk_0) {
        case 6:
            if (kind == 5) p->unk_0 = kind;
            break;
        case 1:
            switch (kind) {
            case 5:
            case 6:
                p->unk_0 = kind;
                break;
            case 1:
                if (p->unk_2 < val) {
                    p->unk_0 = kind;
                    p->unk_2 = val;
                }
                break;
            }
            break;
        case 2:
            switch (kind) {
            case 5:
            case 6:
                p->unk_0 = kind;
                break;
            case 2:
            case 3:
            case 4:
                if (p->unk_2 < val) break;
            case 1:
                p->unk_0 = kind;
                p->unk_2 = val;
                break;
            }
            break;
        case 3:
            switch (kind) {
            case 5:
            case 6:
                p->unk_0 = kind;
                break;
            case 3:
            case 4:
                if (p->unk_2 < val) break;
            case 1:
            case 2:
                p->unk_0 = kind;
                p->unk_2 = val;
                break;
            }
            break;
        case 4:
            switch (kind) {
            case 5:
            case 6:
                p->unk_0 = kind;
                break;
            case 4:
                if (p->unk_2 < val) break;
            case 1:
            case 2:
            case 3:
                p->unk_0 = kind;
                p->unk_2 = val;
                break;
            }
            break;
        case 0:
            p->unk_0 = kind;
            p->unk_2 = val;
            break;
        }
    }
}
/* fzgx:end fn_1_F73A8 */

/* fzgx:begin fn_1_F755C */
void fn_1_F755C(u8 value) {
    lbl_1_data_3E8F0 = value;
}
/* fzgx:end fn_1_F755C */

/* fzgx:begin fn_1_F7568 */
u8 fn_1_F7568(void) {
    return lbl_1_data_3E8F0;
}
/* fzgx:end fn_1_F7568 */

/* fzgx:begin fn_1_F7578 */
// Initialize the spline work buffers to their default values.

void fn_1_F7578(void) {
    u32 values[4];

    values[0] = 2;
    values[1] = 2;
    values[2] = 2;
    values[3] = 2;
    fn_8001D32C(values);
    fn_80008BEC(&lbl_1_bss_7F02C, 0, 0x10);
    fn_80008BEC(&lbl_1_bss_7F03C, 0, 0x10);
}
/* fzgx:end fn_1_F7578 */
