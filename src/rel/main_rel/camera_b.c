/* Built with -fp_contract off (TU-wide build setting, MWCC's default; SMB1's game code from the same engine builds this way). */
#include "types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/camera.h"
#include "rel/main_rel/car_test.h"
#include "rel/main_rel/car.h"
#include "dolphin/hw_regs.h"
#include "psvec.h"
#include "game/vec3.h"
#include "version.h"





typedef signed short s16;

typedef unsigned char u8;

typedef struct camera_reset_transition_Camera {
u8 pad_00[0xA4];
s16 unk_A4;
} camera_reset_transition_Camera;



typedef float f32;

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

typedef struct camera_update_transition_Camera {
u8 pad_00[0x78];
s16 unk_78;
u8 pad_7A[0x2A];
s16 unk_A4;
} camera_update_transition_Camera;

typedef struct CameraTarget {
    u8 pad_000[0x394];
    void *data;
} CameraTarget;

typedef struct LiveCameraPool {
    u8 pad_0[0x1E8];
    f64 damping;
    f64 scale;
    f64 scale2;
} LiveCameraPool;

typedef struct {
    f32 x, y, z;
} CamVec;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Fn183D28Vec3;

typedef Vec3 fn_1_8D08_Vec;

typedef struct fn_1_90E0_Vec3 {
f32 x;
f32 y;
f32 z;
} fn_1_90E0_Vec3;

struct fn_1_A888_Vec3 {
    f32 x;
    f32 y;
    f32 z;
};

typedef struct camera_get_position_delta_Vec3 {
    f32 x;
    f32 y;
    f32 z;
} camera_get_position_delta_Vec3;

typedef struct fn_1_8B10_CameraObject {
    s16 pad_00;
    s16 kind;
    u8 pad_04[0xA0];
    s16 index;
} fn_1_8B10_CameraObject;

typedef struct CameraOutput {
    f32 x0;
    f32 y0;
    s16 flags0;
    u8 pad_0A[2];
    f32 x1;
    f32 y1;
    s16 flags1;
    u8 pad_16[2];
    f32 x2;
    f32 y2;
    s16 flags2;
} CameraOutput;

#include "game/vec3.h"

typedef struct {
    u8 pad_0[0x214];
    u16 unk_214;
} ABACState;

typedef struct Sig_camera_get_target_orientation_camera_get_target_orientation_CameraObject {
u8 pad_0[0xEC];
f32 unk_EC[3][4];
u8 pad_11C[0xAC];
f32 unk_1C8;
u8 pad_1CC[0x2D0];
Transform *unk_49C;
u8 pad_4A0[0x38];
f32 unk_4D8;
u8 pad_4DC[0xB0];
u32 unk_58C;
u8 pad_590[4];
f32 unk_594[3][4];
} Sig_camera_get_target_orientation_camera_get_target_orientation_CameraObject;

typedef fn_1_90E0_Vec3 V90;

struct C90 {
u8 pad_0[0x50];
V90 unk_50;
u8 pad_5C[0x20];
u32 unk_7C;
u8 pad_80[0x88];
f32 unk_108;
};

typedef struct {
    u8 pad_0[2];
    s16 unk_2;
    u8 pad_4[0xA2];
    s16 unk_A6;
    s16 unk_A8;
} ABACObject;

typedef struct camera_get_target_orientation_CameraObject {
    u8 pad_49c[0x49c];
    Transform *unk_49C;
} camera_get_target_orientation_CameraObject;

typedef struct LiveCameraVec {
    f32 values[3];
} LiveCameraVec;

typedef struct LiveCamera_fn_1_B4D4 {
    u8 pad_00[0x10];
    LiveCameraVec position;
    u8 pad_1C[0xC];
    LiveCameraVec position2;
    u8 pad_34[0x74];
    s16 unk_A8;
    u8 pad_AA[0x62];
    s32 unk_10C;
    s32 timer;
    LiveCameraVec saved;
    LiveCameraVec offset;
    LiveCameraVec velocity;
    LiveCameraVec saved2;
    LiveCameraVec offset2;
    LiveCameraVec velocity2;
} LiveCamera_fn_1_B4D4;

struct fn_1_AA54_lbl_1_rodata_388 {
    f64 unk_0;
};

typedef struct { f32 x, y, z; } Vec;

typedef struct {
u8 pad_0[0x8];
f32 unk_8;
u8 pad_C[0x6C];
s16 unk_78;
u8 pad_7A[0x12];
Vec unk_8C;
Vec unk_98;
s16 unk_A4;
u8 pad_A6[0x13E];
Vec unk_1E4;
f32 unk_1F0;
f32 unk_1F4;
u8 pad_1F8[2];
s16 unk_1FA;
} fn_1_AEB8_Camera;

typedef struct {
    u8 pad_0[0x2];
    s16 unk_2;
    u8 pad_4[0x4];
    f32 unk_8;
    u8 pad_C[0x4];
    CamVec unk_10;
    u8 pad_1C[0xC];
    CamVec unk_28;
    f32 unk_34[3][4];
    u8 pad_64[0x14];
    s16 unk_78;
    u8 pad_7A[0x12];
    CamVec unk_8C;
    CamVec unk_98;
    s16 unk_A4;
    u8 pad_A6[0x14A];
    f32 unk_1F0;
    f32 unk_1F4;
    u8 pad_1F8[0x2];
    s16 unk_1FA;
} fn_1_AFC8_Camera;

typedef struct CameraStateLocal {
    u8 pad_d4[0xd4];
    f32 unk_D4;
    f32 unk_D8;
    f32 unk_DC;
} CameraStateLocal;
extern void *fn_1_868C0(s8 index);
extern s8 fn_1_A5DC4(void);
extern const f32 lbl_1_rodata_200[1];
extern const f32 lbl_1_rodata_204;
extern void lbl_8006E1B0(void *,void *);
extern f32 fn_1_A888(void *arg0);
extern s32 fn_1_58C4(void);
extern u32 fn_1_5910(void);
extern s32 fn_1_F2F34(void);
extern void lbl_8006E1C0(void *,void *);
extern void mathutil_mtxA_rotate_x(s16);
extern u8 fn_1_FA4C0(void);
extern void lbl_8006DC6C(void *);
extern void fn_1_862D4(s32, void *);
extern void fn_1_8636C(int index, void *arg);
extern void fn_1_8A0C(s16 index);
extern void fn_1_8B10(fn_1_8B10_CameraObject *camera, CameraOutput *output);
extern void fn_8006F038(fn_1_90E0_Vec3 *arg0, fn_1_90E0_Vec3 *arg1, s16 arg2);
extern u32 fn_8006E250(void *, void *);
extern void lbl_8006DBAC(fn_1_90E0_Vec3 *a);
extern u16 fn_1_86678(int index);
extern u8 fn_1_3BB0(u32 arg0);
extern void *fn_1_86254(int index);
extern void *fn_1_8627C(s32 index);
extern f32 fn_1_8652C(int index);
extern u32 fn_1_864E8(int index);
extern void fn_1_AA54(void *);
extern void fn_1_ABAC(ABACObject *arg0);
extern s32 camera_get_state(void);
extern void camera_get_position_delta(u32 index, camera_get_position_delta_Vec3 *out);
extern u32 fn_1_8677C(u32 arg0);
extern f32 fn_1_8655C(int index);
extern f32 camera_get_target_orientation(camera_get_target_orientation_CameraObject *camera);
extern s16 fn_1_8683C(int index);
extern void fn_1_869E0(int index, u32 *out);
extern f32 fn_1_86574(int index);
extern s16 fn_1_7B054(void);
extern void fn_1_FA450(s32 value);
extern void fn_1_B4D4(LiveCamera_fn_1_B4D4 *camera);
extern void camera_reset_transition(camera_reset_transition_Camera *);
extern void camera_update_transition(camera_update_transition_Camera *);
extern u16 fn_1_8664C(int index);
extern void fn_1_A8EB0(int arg0, int arg1);
extern void fn_1_A8E78(const char *arg);
extern f32 fn_1_A6FE8(void);
extern void fn_1_862A8(int,void *);
extern void fn_1_549F4(void *,void *,f32,f32,f32,f32);
extern void fn_1_54DCC(u8 *data);
extern void lbl_8006DAEC();
extern void fn_80008C20(void *,void *,void *);
extern void lbl_8006DB74(void *);
extern void fn_8006E2B0(void *,void *);
extern void fn_8006EE70(void *,void *);
extern void fn_8006EFB4(void *,void *,f32);
extern void lbl_8006DB30(void);
extern void lbl_8006DD14(void *,void *);
extern void mathutil_mtxA_rotate_y(s32);
extern void fn_80008DB4(void *,void *,void *,f32);
extern void lbl_8006D5A4(void *,void *,void *,f32);
extern void lbl_8006E0B4(f32,f32,f32);
extern s32 fn_80007D58(f32 *arg0);
extern s32 fn_80007CDC(f32 *arg0);
extern void lbl_8006D784(void *);
extern void fn_8006EDBC(void *,void *,s16 *,s16 *);
extern void lbl_8006D1BC(s16,f32 *,f32 *);
extern void lbl_8006D8E4(f32,f32);
extern void mathutil_mtxA_rotate_x_s_c(f32,f32);
extern s16 lbl_8006D24C(f32,f32);
extern void fn_8006F1F0(void *,void *,void *);
extern void fn_8006F4E0(s16 *arg0);
extern int fn_1_20A5C(void *, void *);
extern u32 fn_1_15578(void *, void *, void *, void *, u32, void *, u32, u32, u32, u32);
extern const u32 lbl_1_rodata_360[2];
extern s16 camera_get_entry_field_0xa8(u32 index);
extern void camera_set_entry_field_0xa8(u8 index, s16 value);
extern s32 camera_get_entry_field_0xa4(u32 index);
extern void fn_1_715C(u8 index, s32 value);
extern s32 fn_1_40BB4(void);
extern u8 lbl_1_bss_CC0[152];
extern void fn_1_8658C(u8 index, camera_get_position_delta_Vec3 *out);
extern void fn_1_AEB8(void *camera);
extern void fn_1_AFC8(fn_1_AFC8_Camera *cam);
extern void fn_1_863E4(int index, void *arg);
extern Transform *lbl_801A6D00;
extern CameraStateLocal *lbl_801A66CC;
extern u32 lbl_1_bss_F5C;
extern void fn_1_8840(void);
extern s8 fn_1_86634(s32 index);
extern const u32 lbl_1_rodata_2E0[1];
extern f32 lbl_8006D6FC(f32 *value, void *target);
extern s32 fn_1_6514(s32 value);



typedef struct CameraData {
    u8 pad_000[0x118];
    f32 x;
    f32 y;
} CameraData;

typedef struct fn_1_8B10_CameraEntry {
    f32 x;
    f32 y;
    s16 flags0;
    u8 pad_0A[2];
    f32 x1;
    f32 y1;
    s16 flags1;
    u8 pad_16[2];
    f32 x2;
    f32 y2;
    s16 flags2;
    u8 pad_22[2];
} fn_1_8B10_CameraEntry;





void fn_1_8B10(fn_1_8B10_CameraObject *camera, CameraOutput *output) {
    CameraTarget *target;
    CameraData *data;

    target = ((CameraTarget *)fn_1_868C0(camera->kind));
    if (camera->index == 0 && target != 0 && (data = target->data) != 0) {
        output->x0 = *(const f32 *)lbl_1_rodata_200 + data->x;
        output->y0 = data->y;
        output->flags0 = 0;
        output->x1 = *(const f32 *)lbl_1_rodata_200 + data->x;
        output->y1 = data->y;
        output->flags1 = 0;
        output->x2 = *(const f32 *)lbl_1_rodata_200 + data->x;
        output->y2 = data->y;
        output->flags2 = 0x1AAA;
    } else {
        output->x0 = (*(fn_1_8B10_CameraEntry (*)[])&lbl_1_data_36EC)[camera->index].x;
        output->y0 = (*(fn_1_8B10_CameraEntry (*)[])&lbl_1_data_36EC)[camera->index].y;
        output->flags0 = (*(fn_1_8B10_CameraEntry (*)[])&lbl_1_data_36EC)[camera->index].flags0;
        output->x1 = (*(fn_1_8B10_CameraEntry (*)[])&lbl_1_data_36EC)[camera->index].x1;
        output->y1 = (*(fn_1_8B10_CameraEntry (*)[])&lbl_1_data_36EC)[camera->index].y1;
        output->flags1 = (*(fn_1_8B10_CameraEntry (*)[])&lbl_1_data_36EC)[camera->index].flags1;
        output->x2 = (*(fn_1_8B10_CameraEntry (*)[])&lbl_1_data_36EC)[camera->index].x2;
        output->y2 = (*(fn_1_8B10_CameraEntry (*)[])&lbl_1_data_36EC)[camera->index].y2;
        output->flags2 = (*(fn_1_8B10_CameraEntry (*)[])&lbl_1_data_36EC)[camera->index].flags2;

        if (fn_1_A5DC4() != 0) {
            f32 adjust;
            switch (camera->index) {
            case 1:
                adjust = *(const f32 *)lbl_1_rodata_200;
                break;
            case 2:
                adjust = lbl_1_rodata_204;
                break;
            case 3:
                adjust = lbl_1_rodata_204;
                break;
            default:
                adjust = *(const f32 *)lbl_1_rodata_200;
                break;
            }
            output->x0 -= adjust;
            output->x1 -= adjust;
            output->x2 -= adjust;
        }
    }
}

#include "mathutil_lc.h"
#include "mathutil_mtxA_set_translate.h"
#include "mathutil_mtxA_point_z.h"
/* begin game/main_rel/car_test_types.h (deltawave784/windows-and-types@cf9407c75) */
#ifndef GAME_MAIN_REL_CAR_TEST_TYPES_H
#define GAME_MAIN_REL_CAR_TEST_TYPES_H

// Types (and the externs that name them) of car_test.c, hoisted out of its prologue so that
// a block can compile standalone and under the prologue. Hand-owned (librarian).




#endif  // GAME_MAIN_REL_CAR_TEST_TYPES_H
#ifndef GAME_MAIN_REL_CAR_TYPES_H
#define GAME_MAIN_REL_CAR_TYPES_H

#ifndef GAME_VEC3_H
#define GAME_VEC3_H

#endif  // GAME_VEC3_H

#endif  // GAME_MAIN_REL_CAR_TYPES_H

/* end game/main_rel/car_types.h */

typedef struct Sig_fn_1_8B10_CameraOutput {
    f32 x0;
    f32 y0;
    s16 flags0;
    u8 pad_0A[2];
    f32 x1;
    f32 y1;
    s16 flags1;
    u8 pad_16[2];
    f32 x2;
    f32 y2;
    s16 flags2;
} Sig_fn_1_8B10_CameraOutput;
typedef struct Sig_fn_1_8B10_fn_1_8B10_CameraObject {
    s16 pad_00;
    s16 kind;
    u8 pad_04[0xA0];
    s16 index;
} Sig_fn_1_8B10_fn_1_8B10_CameraObject;


typedef struct fn_1_8D08_Camera {
    s16 unk_00;
    s16 index;            /* 0x02 */
    s16 unk_04;
    s16 angle;            /* 0x06 */
    f32 unk_08;
    f32 unk_0C;
    fn_1_8D08_Vec pos;    /* 0x10 */
    u8 pad_1C[0xC];
    fn_1_8D08_Vec look;   /* 0x28 */
    f32 mtx[3][4];        /* 0x34 */
    fn_1_8D08_Vec unk_64;
    f32 lerp;             /* 0x70 */
    u8 pad_74[4];
    s16 unk_78;
    u8 pad_7A[2];
    f32 unk_7C;
    f32 unk_80;
    f32 unk_84;
    s32 unk_88;
    fn_1_8D08_Vec target; /* 0x8C */
    fn_1_8D08_Vec unk_98;
    s16 mode;             /* 0xA4 */
    s16 prevMode;         /* 0xA6 */
    u16 unk_A8;
    u8 pad_AA[0x1E4 - 0xAA];
    fn_1_8D08_Vec unk_1E4;
    f32 unk_1F0;
    f32 unk_1F4;
    s16 unk_1F8;
    s16 unk_1FA;
} fn_1_8D08_Camera;


/* Native shared literal pool, including the preceding camera literals. */
__declspec(section ".rodata") const f32 lbl_1_rodata_200[1] = {0.3f};
#define fzgx_pool_fzgx_camera_literal_0 (lbl_1_rodata_200[0])
__declspec(section ".rodata") const f32 lbl_1_rodata_204 = 1.1f;
const u32 fzgx_pool_fzgx_camera_up_x[1] = {0};
const u32 fzgx_pool_fzgx_camera_up_y[1] = {0x3F800000};
const u32 fzgx_pool_fzgx_camera_up_z[1] = {0};
const fn_1_8D08_Vec fzgx_pool_fzgx_camera_target = {0.0f, 0.0f, 0.0f};
const u32 fzgx_pool_fzgx_camera_fwd_x[1] = {0};
const u32 fzgx_pool_fzgx_camera_fwd_y[1] = {0};
const u32 fzgx_pool_fzgx_camera_fwd_z[1] = {0xBF800000};
#pragma section code_type ".fzgxpool"
static void fzgx_pool_fzgx_camera_2C(void) {
    volatile f32 s;  /* fzgx-allow: S2 layout primer sink */
    s = 55.0f;
}
#pragma section code_type ".text"
const f32 lbl_1_rodata_230[1] = {0.0f};
#define fzgx_pool_fzgx_camera_zero lbl_1_rodata_230
const f32 fzgx_pool_fzgx_camera_distance[1] = {-10.0f};
#pragma section code_type ".fzgxpool"
static void fzgx_pool_fzgx_camera_38(void) {
    volatile f64 d;  /* fzgx-allow: S2 layout primer sink */
    d = 0.5;
}
#pragma section code_type ".text"

/* translate the locked-cache matrix A */

/* look point: matrix A applied to (0, 0, -10) */
#define camera_update_look(cam) { \
    /* Read the scale before the locked-cache matrix column. */ \
    dist = *(f32 *)fzgx_pool_fzgx_camera_distance; \
    mathutil_mtxA_point_z(dist, (Vec3 *)&cam->look); \
}

static inline f32 (* fn_1_8D08_read_pointer_(fn_1_8D08_Camera * owner))[4] { return owner->mtx; }
static inline f32 (* fn_1_8D08_read_pointer__(fn_1_8D08_Camera * owner))[4] { return owner->mtx; }
#pragma opt_lifetimes off
void fn_1_8D08(fn_1_8D08_Camera *cam, f32 arg1) {
    f32 dist;
    Sig_fn_1_8B10_CameraOutput out;
    f32 mtx[3][4];
    fn_1_8D08_Vec pos;

    cam->unk_A8 = 0;
    cam->mode = 1;
    if ((u32)fn_1_58C4() == 1 && (s32)fn_1_F2F34() == 0) {
        cam->mode = fn_1_FA4C0();
    }
    cam->prevMode = cam->mode;
    fn_1_8B10( (fn_1_8B10_CameraObject *)((Sig_fn_1_8B10_fn_1_8B10_CameraObject *)cam), (CameraOutput *)(Sig_fn_1_8B10_CameraOutput *)(&out));
    fn_1_862D4(cam->index, &pos);
    fn_1_8636C(cam->index, fn_1_8D08_read_pointer__(cam));
    lbl_8006DC6C(fn_1_8D08_read_pointer_(cam));
    {
        f32 fzgx_lc0_z;
        f32 fzgx_lc0_y;
        f32 fzgx_lc0_x;
        /* Capture the first coordinate before the remaining matrix-translation loads. */
        fzgx_lc0_x = *(volatile f32 *)&((&pos)->x);
        fzgx_lc0_y = (&pos)->y;
        fzgx_lc0_z = (&pos)->z;
        /* Locked-cache stores must complete before copying the pool vector. */
        /* Preserve locked-cache matrix access order. */
        mathutilDataV->mtxA[0][3] = fzgx_lc0_x;
        /* Preserve locked-cache matrix access order. */
        mathutilDataV->mtxA[1][3] = fzgx_lc0_y;
        /* Preserve locked-cache matrix access order. */
        mathutilDataV->mtxA[2][3] = fzgx_lc0_z;
    }
    {
        fn_1_8D08_Vec up;
        u32 c, b, a;
        /* Ordered word copy following the locked-cache stores. */
        /* Preserve ordered vector initialization around the locked-cache accesses. */
        a = *(volatile const u32 *)fzgx_pool_fzgx_camera_up_x;
        /* Preserve ordered vector initialization around the locked-cache accesses. */
        b = *(volatile const u32 *)fzgx_pool_fzgx_camera_up_y;
        /* Preserve ordered vector initialization around the locked-cache accesses. */
        c = *(volatile const u32 *)fzgx_pool_fzgx_camera_up_z;
        /* Preserve ordered vector initialization around the locked-cache accesses. */
        ((u32 *)&up)[0] = a;
        /* Preserve ordered vector initialization around the locked-cache accesses. */
        ((u32 *)&up)[1] = b;
        /* Preserve ordered vector initialization around the locked-cache accesses. */
        ((u32 *)&up)[2] = c;
        lbl_8006E1C0( (void *)(fn_1_8D08_Vec *)(&up), (void *)(fn_1_8D08_Vec *)(&cam->unk_64));
    }
    {
        fn_1_8D08_Vec target = fzgx_pool_fzgx_camera_target;
        target.y = out.x0;
        target.z = out.y0;
        cam->target = target;
    }
    cam->angle = out.flags0;
    cam->unk_08 = 55.0f;
    cam->unk_0C = arg1;
    cam->unk_84 = fzgx_pool_fzgx_camera_zero[0];
    cam->unk_78 = 0;
    cam->unk_7C = fzgx_pool_fzgx_camera_zero[0];
    cam->unk_80 = fzgx_pool_fzgx_camera_zero[0];
    cam->unk_88 = 0;
    lbl_8006DC6C(fn_1_8D08_read_pointer__(cam));
    mathutil_mtxA_set_translate(&pos);
    lbl_8006E1B0( (void *)((Fn183D28Vec3 *)&cam->target), (void *)((Fn183D28Vec3 *)&cam->pos));
    lbl_8006DC6C(fn_1_8D08_read_pointer__(cam));
    mathutil_mtxA_set_translate(&cam->pos);
    mathutil_mtxA_rotate_x(cam->angle);
    camera_update_look(cam);
    cam->unk_1E4 = cam->pos;
    cam->unk_1F0 = fzgx_pool_fzgx_camera_zero[0];
    cam->unk_1F4 = fzgx_pool_fzgx_camera_zero[0];
    cam->unk_1FA = 0;
    /* Complete initialization before the ordered forward-vector copy. */
    /* Preserve ordered vector initialization around the locked-cache accesses. */
    *(volatile s16 *)&cam->unk_1F8 = -1;
    {
        u32 b, a;
        /* Preserve ordered vector initialization around the locked-cache accesses. */
        a = *(volatile const u32 *)fzgx_pool_fzgx_camera_fwd_x;
        /* Preserve ordered vector initialization around the locked-cache accesses. */
        b = *(volatile const u32 *)fzgx_pool_fzgx_camera_fwd_y;
        /* Preserve ordered vector initialization around the locked-cache accesses. */
        ((u32 *)&cam->unk_98)[0] = a;
        /* Preserve ordered vector initialization around the locked-cache accesses. */
        ((u32 *)&cam->unk_98)[1] = b;
        /* Preserve ordered vector initialization around the locked-cache accesses. */
        b = *(volatile const u32 *)fzgx_pool_fzgx_camera_fwd_z;
        /* Preserve ordered vector initialization around the locked-cache accesses. */
        ((u32 *)&cam->unk_98)[2] = b;
    }
    {
        fn_1_8D08_Vec pos2;
        fn_1_862D4(cam->index, &pos2);
        fn_1_8636C(cam->index, mtx);
        lbl_8006DC6C(mtx);
        mathutil_mtxA_set_translate(&pos2);
    }
    cam->lerp = fn_1_A888( (void *)(fn_1_8D08_Camera *)(cam));
    cam->unk_78 = 0;
    if (cam->mode < 5) {
        cam->target.y = cam->target.y + (f32)(cam->lerp * (out.x2 - cam->target.y));
        cam->target.z = cam->target.z + (f32)(cam->lerp * (out.y2 - cam->target.y));
        {
            f64 angle = cam->angle;
            f32 delta;
            f32 weight = cam->lerp;
            f32 step;
            f64 half;
            delta = out.flags2 - cam->angle;
            step = weight * delta;
            half = step / 2.0;
            cam->angle = angle + half;
        }
        lbl_8006DC6C(fn_1_8D08_read_pointer__(cam));
        mathutil_mtxA_set_translate(&pos);
        lbl_8006E1B0( (void *)((Fn183D28Vec3 *)&cam->target), (void *)((Fn183D28Vec3 *)&cam->pos));
        lbl_8006DC6C(fn_1_8D08_read_pointer__(cam));
        mathutil_mtxA_set_translate(&cam->pos);
        mathutil_mtxA_rotate_x(cam->angle);
        camera_update_look(cam);
    }
    fn_1_8A0C(((s32)fn_1_5910()));
}
#pragma opt_lifetimes reset

typedef struct {
    u32 x;
    u32 y;
    u32 z;
} Triple;
typedef struct M90 { f32 m[3][4]; } M90;
struct fn_1_90E0_Arg0 {
u8 pad_0[2];
s16 unk_2;
s16 unk_4, unk_6;
f32 unk_8, unk_C;
V90 unk_10, unk_1C, unk_28;
M90 unk_34;
V90 unk_64;
f32 unk_70, unk_74;
s16 unk_78;
u8 pad_7A[2];
f32 unk_7C, unk_80, unk_84;
s32 unk_88;
V90 unk_8C;
u8 pad_98[0xC];
s16 unk_A4, unk_A6, unk_A8;
u8 pad_AA[2];
M90 unk_AC, unk_DC;
u8 pad_10C[0xD4];
s32 unk_1E0;
V90 unk_1E4;
f32 unk_1F0, unk_1F4;
s16 unk_1F8, unk_1FA;
};
typedef struct Output90 {
f32 x0, y0; s16 a0; u8 pad_A[2];
f32 x1, y1; s16 a1; u8 pad_16[2];
f32 x2, y2; s16 a2; u8 pad_22[2];
} Output90;

#define fzgx_pool_rodata_lbl_1_rodata_200 (&fzgx_pool_fzgx_camera_literal_0)
#define fzgx_pool_rodata_lbl_1_rodata_230 fzgx_pool_fzgx_camera_zero
#pragma section code_type ".fzgxpool"
/* places MWCC's signed int-to-float constant (0x4330000080000000) at 0x40 */
static void fzgx_pool_conversion_lbl_1_rodata_200_40(void) {
    volatile s32 i;  /* fzgx-allow: S2 layout primer sink */
    volatile f32 s;  /* fzgx-allow: S2 layout primer sink */
    s = i;
}
#pragma section code_type ".text"
static const u32 fzgx_pool_rodata_lbl_1_rodata_200_48[3] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0x0, 0x3F800000, 0x0
};
static const u32 fzgx_pool_rodata_lbl_1_rodata_200_54[3] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0x0, 0x0, 0x0
};
static const u32 fzgx_pool_rodata_lbl_1_rodata_200_60[3] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0x0, 0x3F800000, 0x0
};
static const u32 fzgx_pool_rodata_lbl_1_rodata_200_6C[3] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0x0, 0x3F800000, 0x0
};
static const u32 fzgx_pool_rodata_lbl_1_rodata_200_78[3] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0x0, 0x0, 0x0
};
static const u32 fzgx_pool_rodata_lbl_1_rodata_200_84[3] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0x0, 0x40400000, 0x0
};
static const u32 fzgx_pool_rodata_lbl_1_rodata_200_90[1] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0x44BB8000
};
static const u32 fzgx_pool_rodata_lbl_1_rodata_200_94[1] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0x42540000
};
static const u32 fzgx_pool_rodata_lbl_1_rodata_200_98[1] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0x40400000
};
static const u32 fzgx_pool_rodata_lbl_1_rodata_200_9C[1] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0x3C23D70A
};
#pragma section code_type ".fzgxpool"
/* places the native literals 0.05 and 4e-5f at retail's pool offsets 0xA0, 0xA8 */
static void fzgx_pool_literals_lbl_1_rodata_200_A0(void) {
    volatile f32 s;  /* fzgx-allow: S2 layout primer sink */
    volatile f64 d;  /* fzgx-allow: S2 layout primer sink */
    d = 0.05;
    s = 4e-5f;
}
#pragma section code_type ".text"
static const u32 fzgx_pool_rodata_lbl_1_rodata_200_AC[1] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0x42A00000
};
static const u32 fzgx_pool_rodata_lbl_1_rodata_200_B0[1] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0x42D80000
};
static const u32 fzgx_pool_rodata_lbl_1_rodata_200_B4[1] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0x3FACCCCD
};
static const u32 fzgx_pool_rodata_lbl_1_rodata_200_B8[1] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0x42B40000
};
static const u32 fzgx_pool_rodata_lbl_1_rodata_200_BC[1] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0x3F99999A
};
static const u32 fzgx_pool_rodata_lbl_1_rodata_200_C0[2] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0x3E4CCCCD, 0x0
};
static const u32 fzgx_pool_rodata_lbl_1_rodata_200_C8[2] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0x3F847AE1, 0x47AE147B
};
static const u32 fzgx_pool_rodata_lbl_1_rodata_200_D0[1] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0x3D4CCCCD
};
#pragma section code_type ".fzgxpool"
static void fzgx_pool_literals_lbl_1_rodata_200_D4(void) {
    volatile f32 s;  /* fzgx-allow: S2 layout primer sink */
    s = 0.1f;
}
#pragma section code_type ".text"
static const u32 fzgx_pool_rodata_lbl_1_rodata_200_D8[2] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0x3FC33333, 0x33333333
};
const u32 lbl_1_rodata_2E0[1] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0x3F800000
};
#define fzgx_pool_rodata_lbl_1_rodata_2E0 lbl_1_rodata_2E0
static const u32 fzgx_pool_rodata_lbl_1_rodata_200_E4[1] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0x43360B61
};
static const u32 fzgx_pool_rodata_lbl_1_rodata_200_E8[2] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0x3ECCCCCD, 0x0
};
static const u32 fzgx_pool_rodata_lbl_1_rodata_200_F0[2] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0x3FBEB851, 0xEB851EB8
};
static const u32 fzgx_pool_rodata_lbl_1_rodata_200_F8[2] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0x459C4000, 0x0
};
static const u32 fzgx_pool_rodata_lbl_1_rodata_200_100[2] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0x3FF33333, 0x33333333
};
static const u32 fzgx_pool_rodata_lbl_1_rodata_200_108[2] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0x3FF66666, 0x66666666
};
static const u32 fzgx_pool_rodata_lbl_1_rodata_200_110[2] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0x3FFB3333, 0x33333333
};
#pragma section code_type ".fzgxpool"
/* places the native literals 0.08, 0.2 and 0.04 at retail's pool offsets 0x118, 0x120, 0x128 */
static void fzgx_pool_literals_lbl_1_rodata_200_118(void) {
    volatile f64 d;  /* fzgx-allow: S2 layout primer sink */
    d = 0.08;
    d = 0.2;
    d = 0.04;
}
#pragma section code_type ".text"
static const u32 fzgx_pool_rodata_lbl_1_rodata_200_130[2] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0x3F000000, 0x0
};
#pragma section code_type ".fzgxpool"
/* places the native literal 0.1 at retail's pool offset 0x138 */
static void fzgx_pool_literals_lbl_1_rodata_200_138(void) {
    volatile f64 d;  /* fzgx-allow: S2 layout primer sink */
    d = 0.1;
}
#pragma section code_type ".text"
static const u32 fzgx_pool_rodata_lbl_1_rodata_200_140[1] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0x3FC00000
};
static const u32 fzgx_pool_rodata_lbl_1_rodata_200_144[1] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0x40133333
};
static const u32 fzgx_pool_rodata_lbl_1_rodata_200_148[2] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0x3F333333, 0x0
};
static const u32 fzgx_pool_rodata_lbl_1_rodata_200_150[2] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0x3FD33333, 0x33333333
};
static const u32 fzgx_pool_rodata_lbl_1_rodata_200_158[2] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0x404B8000, 0x0
};
const u32 lbl_1_rodata_360[2] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0x4062C000, 0x0
};
#define fzgx_pool_rodata_lbl_1_rodata_360 lbl_1_rodata_360
static const u32 fzgx_pool_rodata_lbl_1_rodata_200_168[1] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0x42820000
};
static const u32 fzgx_pool_rodata_lbl_1_rodata_200_16C[1] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0x39782F05
};
static const u32 fzgx_pool_rodata_lbl_1_rodata_200_170[1] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0x42700000
};
static const u32 fzgx_pool_rodata_lbl_1_rodata_200_174[1] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0x3991A2B4
};
static const u32 fzgx_pool_rodata_lbl_1_rodata_200_178[2] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0x401CC28F, 0x5C28F5C3
};
static const u32 fzgx_pool_rodata_lbl_1_rodata_200_180[1] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0x40A00000
};
static const u32 fzgx_pool_rodata_lbl_1_rodata_200_184[1] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0x403C28F6
};

/* camera.c .data before fn_1_90E0's jump table, in retail order */
static u8 lbl_1_data_3678[0xC] = {
    0x00, 0x01, 0x05, 0x07, 0x08, 0x0C, 0x0D, 0x10, 0x12, 0x17, 0x00, 0x00
};
static char lbl_1_data_3684[9] = "OVERTAKE";
static char lbl_1_data_3690[5] = "JUMP";
static char lbl_1_data_3698[9] = "ENEMYHIT";
static char lbl_1_data_36A4[8] = "WALLHIT";
static char lbl_1_data_36AC[11] = "SIDEBYSIDE";
static char lbl_1_data_36B8[6] = "START";
static char lbl_1_data_36C0[5] = "GOAL";
static char lbl_1_data_36C8[4] = "LAP";
static char *lbl_1_data_36CC[8] = {
    lbl_1_data_3684, lbl_1_data_3690, lbl_1_data_3698, lbl_1_data_36A4,
    lbl_1_data_36AC, lbl_1_data_36B8, lbl_1_data_36C0, lbl_1_data_36C8
};
/* the table of fn_1_8B10 */
u32 lbl_1_data_36EC[0x36] = {
    0x3FC00000, 0x0, 0xFF2C0000, 0x3FC00000, 0x0, 0xFF2C0000, 0x3FC00000, 0x0,
    0x1AAA0000, 0x403C28F6, 0x40E6147B, 0xF7EF0000, 0x40800000, 0x40A00000, 0xFA000000, 0x404F5C29,
    0x410EB852, 0x9000000, 0x40F33333, 0x4144CCCD, 0xF2000000, 0x410CCCCD, 0x40BCCCCD, 0xEF000000,
    0x40833333, 0x41100000, 0x10000000, VERSION_SELECT(0x41480000, 0x41480000, 0x415028F6), 0x416B0A3D, 0xEE080000, VERSION_SELECT(0x41480000, 0x41480000, 0x415028F6), 0x416B0A3D,
    0xEE080000, 0x41080000, 0x41A80000, 0x13000000, 0x3FC00000, 0x40C00000, 0xFCDE0000, 0x3FE66666,
    0x4089999A, 0x660000, 0x40133333, 0x40E00000, 0x11050000, 0x40C00000, 0x41200000, 0xF4F90000,
    0x40C00000, 0x4124CCCD, 0xFD080000, 0x40923D71, 0x41711EB8, 0x11050000
};
/* the table of fn_1_90E0 */
static u32 lbl_1_data_37C4[0x60] = {
    0x3F000000, 0x3FC00000, 0x40A00000, 0x3F000000, 0x3FC00000, 0x0, 0x20000000, 0x0,
    0xBF000000, 0x3FC00000, 0x40A00000, 0xBF000000, 0x3FC00000, 0x0, LC_BASE, 0x0,
    0x40800000, 0x41200000, 0xC1500000, 0x0, 0x3E4CCCCD, 0x41500000, 0x15550000, 0x0,  /* fzgx-allow: A1 retail data bytes */
    0xC0800000, 0x41200000, 0xC1500000, 0x0, 0x3E4CCCCD, 0x41500000, 0xEAAB0000, 0x0,  /* fzgx-allow: A1 retail data bytes */
    0x40800000, 0x3F000000, 0x40A00000, 0x0, 0x3F666666, 0x0, 0xE380000, 0x0,
    0xC0800000, 0x3F000000, 0x40A00000, 0x80000000, 0x3F666666, 0x0, 0xF1C80000, 0x0,  /* fzgx-allow: A1 retail data bytes */
    0x41000000, 0x40400000, 0xC0A00000, 0x0, 0x40000000, 0x0, 0x0, 0x0,  /* fzgx-allow: A1 retail data bytes */
    0xC1000000, 0x40400000, 0xC0A00000, 0x0, 0x40000000, 0x0, 0x0, 0x0,  /* fzgx-allow: A1 retail data bytes */
    0xC0200000, 0x40000000, 0x41000000, 0xBF800000, 0x3FE66666, 0xBF800000, 0x0, 0x0,  /* fzgx-allow: A1 retail data bytes */
    0x40200000, 0x40000000, 0x41000000, 0x3F800000, 0x3FE66666, 0xBF800000, 0x0, 0x0,
    0xBFC00000, 0x40000000, 0xC0733333, 0x3E4CCCCD, 0x3FCCCCCD, 0x0, 0x0, 0x0,  /* fzgx-allow: A1 retail data bytes */
    0x3FC00000, 0x40000000, 0xC0733333, 0xBE4CCCCD, 0x3FCCCCCD, 0x0, 0x0, 0x0  /* fzgx-allow: A1 retail data bytes */
};

/* pool reads */
#define P32(s) (*(f32 *)((u8 *)s))
#define P64(s) (*(f64 *)((u8 *)s))
#define PV(s) (*(V90 *)((u8 *)s))
#define PVV(s) (*(volatile V90 *)((u8 *)s))  /* fzgx-allow: S2 volatile view keeps the verified load order */

/* case 3's camera object */
#define OBJ90 ((camera_get_target_orientation_CameraObject *)v3)
static inline int bad90(f32 x) {
return (*(u32 *)&x & 0x7F800000) == 0x7F800000;
}
static inline void set90(V90 *v, f32 x, f32 y, f32 z) {
v->x = x;
v->y = y;
v->z = z;
}
/* Remaining volatile-store spelling of mathutil_mtxA_set_translate: at these three sites the kernel changes
 * the lis/stfs scheduling (lis r7 instead of r5), measured 2026-12-12. The other six sites use the kernel. */
static inline void trans90(V90 *v) {
struct { u32 value; } fzgx_lc;
f32 x = v->x;
f32 y = v->y;
f32 z = v->z;
fzgx_lc.value = LC_BASE;
((f32 *)fzgx_lc.value)[3] = x;
((volatile f32 *)fzgx_lc.value)[7] = y;  /* fzgx-allow: S2 volatile view keeps the verified load order */
((volatile f32 *)fzgx_lc.value)[11] = z;  /* fzgx-allow: S2 volatile view keeps the verified load order */
}
/* eased approach rate: shrinks as `cur` nears 3.0, clamped to [0.08, hi] */
#define RATE90(cur) (0.2 - 0.04 * (f32)(P32(fzgx_pool_rodata_lbl_1_rodata_200_98) - (cur)))
#define CLAMP90(cur, hi) ((RATE90(cur) < 0.08) ? 0.08 : (RATE90(cur) > (hi)) ? (hi) : RATE90(cur))
/* speed-dependent fov blend rate, clamped to [0.01, 0.05] */
#define FOVRATE90(speed) (0.05 - 4e-5f * (speed))
static inline void fn_1_90E0_call_lbl_8006E0B4(f32 a0, f32 a1, f32 a2) { lbl_8006E0B4(a0, a1, a2); }
#pragma opt_propagation off
#pragma opt_lifetimes off
void fn_1_90E0(struct fn_1_90E0_Arg0 *arg0) {
Sig_camera_get_target_orientation_camera_get_target_orientation_CameraObject * obj3;
Sig_camera_get_target_orientation_camera_get_target_orientation_CameraObject *t3;
s8 v0;
s32 v1;
u32 v2;
signed int v3;
Sig_camera_get_target_orientation_camera_get_target_orientation_CameraObject * target_state90;
s16 v4;
M90 loc_134;
Output90 loc_110;
M90 loc_E0;
Triple loc_D4;
V90 loc_C8;
V90 loc_BC;
V90 loc_B0;
V90 loc_A4;
V90 loc_98;
V90 loc_8C;
V90 loc_80;
V90 loc_74;
V90 loc_68;
V90 loc_5C;
V90 loc_50;
s16 loc_30[4];
s16 loc_28[4];
f32 loc_24, loc_20, loc_1C, loc_18;
s16 loc_A, loc_8;
struct C90 *t4;
f32 t7;
u32 t8;
f32 x, y, fov, k;
f32 fovt;
f32 rate;
s16 angle;
u8 *entry;
union {
s32 invalid;
Sig_camera_get_target_orientation_camera_get_target_orientation_CameraObject *object;
} transition_state90;
#define bad transition_state90.invalid

v0 = fn_1_86678(arg0->unk_2);
if (v0 == 0xFFFFFFFF) {
v1 = 0;
} else {
switch (fn_1_3BB0(v0) & 0xFF) {
case 2: case 3: case 4: v1 = 1; break;
default: v1 = 0; break;
}
}
lbl_8006DAEC();
arg0->unk_1C = arg0->unk_10;
t3 = fn_1_86254(arg0->unk_2);
t4 = fn_1_8627C(arg0->unk_2);
fn_1_862D4(arg0->unk_2, (Vec3 *)&loc_D4);
fn_1_8636C(arg0->unk_2, &loc_134);
t7 = fn_1_8652C(arg0->unk_2);
t8 = fn_1_864E8(arg0->unk_2);
if (t4) {
if (t4->unk_7C & 0x1000000) v3 = 1;
else v3 = 0;
} else v3 = 0;
fn_1_AA54(arg0);
switch (arg0->unk_A8) {
case 0: {
arg0->unk_1E0 = 0;
fn_1_ABAC((ABACObject *)arg0);
fn_1_8B10((fn_1_8B10_CameraObject *)arg0, (CameraOutput *)&loc_110);
fovt = ((t7) < (P32(fzgx_pool_rodata_lbl_1_rodata_230))) ? (P32(fzgx_pool_rodata_lbl_1_rodata_230)) : (t7) > (P32(fzgx_pool_rodata_lbl_1_rodata_200_90)) ? (P32(fzgx_pool_rodata_lbl_1_rodata_200_90)) : (t7) ;
if (bad90(fovt)) fovt = P32(fzgx_pool_rodata_lbl_1_rodata_230) ;
fovt /= P32(fzgx_pool_rodata_lbl_1_rodata_200_90) ;
fov = P32(fzgx_pool_rodata_lbl_1_rodata_200_94) * (f32)(fovt * fovt);
x = loc_110.x0 + (fovt * (loc_110.x1 - loc_110.x0));
y = loc_110.y0 + (fovt * (loc_110.y1 - loc_110.y0));
angle = loc_110.a0 + (fovt * (loc_110.a1 - loc_110.a0));
if ((s8)camera_get_state() == 1) fov /= P32(fzgx_pool_rodata_lbl_1_rodata_200_98) ;
fov = 55.0f + fov;
if (arg0->unk_A4 == 3) {
fov = 55.0f;
x = loc_110.x0;
y = loc_110.y0;
angle = loc_110.a0;
}
if (arg0->unk_A4 < 5) {
fn_1_A888(arg0);
x += (arg0->unk_70 * (loc_110.x2 - x));
y += (arg0->unk_70 * (loc_110.y2 - y));
angle = angle + (arg0->unk_70 * (loc_110.a2 - angle)) / 2.0;
}
rate = (FOVRATE90(t7) < P32(fzgx_pool_rodata_lbl_1_rodata_200_9C)) ? P32(fzgx_pool_rodata_lbl_1_rodata_200_9C) : (FOVRATE90(t7) > 0.05) ? 0.05 : FOVRATE90(t7);
if (t8 & 0x400040) {
arg0->unk_74 = (((f32)(arg0->unk_8 * P32(fzgx_pool_rodata_lbl_1_rodata_200_B4))) < (P32(fzgx_pool_rodata_lbl_1_rodata_200_AC)) ? (P32(fzgx_pool_rodata_lbl_1_rodata_200_AC)) : ((f32)(arg0->unk_8 * P32(fzgx_pool_rodata_lbl_1_rodata_200_B4))) > (P32(fzgx_pool_rodata_lbl_1_rodata_200_B0)) ? (P32(fzgx_pool_rodata_lbl_1_rodata_200_B0)) : ((f32)(arg0->unk_8 * P32(fzgx_pool_rodata_lbl_1_rodata_200_B4)))) ;
if ((s8)camera_get_state() == 1)
arg0->unk_74 = (((f32)(arg0->unk_8 * P32(fzgx_pool_rodata_lbl_1_rodata_200_BC))) < (arg0->unk_8) ? (arg0->unk_8) : ((f32)(arg0->unk_8 * P32(fzgx_pool_rodata_lbl_1_rodata_200_BC))) > (P32(fzgx_pool_rodata_lbl_1_rodata_200_B8)) ? (P32(fzgx_pool_rodata_lbl_1_rodata_200_B8)) : ((f32)(arg0->unk_8 * P32(fzgx_pool_rodata_lbl_1_rodata_200_BC)))) ;
} else if ((t8 & 0x20) && arg0->unk_A4 != 3) {
if (arg0->unk_88 < 20) arg0->unk_88++;
if (arg0->unk_88 > 10) {
if (arg0->unk_84 < t7)
arg0->unk_8 = ((arg0->unk_8) + (f32)((P32(fzgx_pool_rodata_lbl_1_rodata_200_C0)) * ((arg0->unk_74) - (arg0->unk_8)))) ;
else
arg0->unk_8 = ((f32)((arg0->unk_8) + ((fov) - (arg0->unk_8)) * (P64(fzgx_pool_rodata_lbl_1_rodata_200_C8)))) ;
arg0->unk_84 = t7;
} else {
if (arg0->unk_A4 == 2)
arg0->unk_8 = ((arg0->unk_8) + (f32)((P32(fzgx_pool_rodata_lbl_1_rodata_200_D0)) * ((P32(fzgx_pool_rodata_lbl_1_rodata_200_AC)) - (arg0->unk_8)))) ;
else
arg0->unk_8 = ((arg0->unk_8) + (f32)((0.1f) * ((P32(fzgx_pool_rodata_lbl_1_rodata_200_AC)) - (arg0->unk_8)))) ;
if ((s8)camera_get_state() == 1)
arg0->unk_8 = ((arg0->unk_8) + (f32)((0.1f) * ((fov) - (arg0->unk_8)))) ;
}
} else {
if (arg0->unk_88 > 0) arg0->unk_88--;
if (arg0->unk_88 > 10) {
if (arg0->unk_84 < t7)
arg0->unk_8 = ((arg0->unk_8) + (f32)((P32(fzgx_pool_rodata_lbl_1_rodata_200_C0)) * ((arg0->unk_74) - (arg0->unk_8)))) ;
else
arg0->unk_8 = ((f32)((arg0->unk_8) + ((fov) - (arg0->unk_8)) * (P64(fzgx_pool_rodata_lbl_1_rodata_200_C8)))) ;
arg0->unk_84 = t7;
} else
arg0->unk_8 = ((arg0->unk_8) + ((rate) * ((fov) - arg0->unk_8))) ;
}
arg0->unk_8C.y = ((f32)((arg0->unk_8C.y) + ((x) - (arg0->unk_8C.y)) * (P64(fzgx_pool_rodata_lbl_1_rodata_200_D8)))) ;
arg0->unk_8C.z = ((f32)((arg0->unk_8C.z) + ((y) - (arg0->unk_8C.z)) * (P64(fzgx_pool_rodata_lbl_1_rodata_200_D8)))) ;
arg0->unk_6 = arg0->unk_6 + P64(fzgx_pool_rodata_lbl_1_rodata_200_D8) * (angle - arg0->unk_6);
camera_get_position_delta((u8)arg0->unk_2, (camera_get_position_delta_Vec3 *)&loc_B0);
if (!v1 && (s32)fn_1_8677C(arg0->unk_2) == 1 && arg0->unk_A4 != 0 && !(t8 & 0x100)) {
fn_80008C20(&arg0->unk_10, &arg0->unk_64, &loc_B0);
lbl_8006DB74(&loc_E0);
} else if ((t8 & 2) && arg0->unk_A4 != 0 && P32(fzgx_pool_rodata_lbl_1_rodata_230) == t3->unk_1C8) {
lbl_8006DC6C(&loc_134);
fn_8006E2B0(&loc_B0, &loc_B0);
fn_8006EE70(&loc_B0, &loc_28);
if (loc_28[0] > -0x100) loc_28[0] = -0x100;
if (loc_28[0] < -0x500) loc_28[0] = -0x500;
if (loc_28[1] > 100) loc_28[1] = 100;
if (loc_28[1] < -100) loc_28[1] = -100;
lbl_8006DAEC();
fn_8006EFB4(&loc_28, &loc_B0, P32(fzgx_pool_rodata_lbl_1_rodata_2E0) );
lbl_8006DB30();
lbl_8006E1C0(&loc_B0, &loc_B0);
fn_80008C20(&arg0->unk_10, &arg0->unk_64, &loc_B0);
lbl_8006DB74(&loc_E0);
} else {
lbl_8006DD14(&loc_134, &loc_E0);
}
lbl_8006DBAC((V90 *)&loc_E0);
mathutil_mtxA_rotate_y((s32)(P32(fzgx_pool_rodata_lbl_1_rodata_200_E4) * (s16)(s32)(P32(fzgx_pool_rodata_lbl_1_rodata_200_E8) * t3->unk_4D8)));
lbl_8006DB74(&loc_E0);
k = (((f32)(t7 / P32(fzgx_pool_rodata_lbl_1_rodata_200_F8))) < 0.05) ? 0.05 : ((f32)(t7 / P32(fzgx_pool_rodata_lbl_1_rodata_200_F8))) > (P64(fzgx_pool_rodata_lbl_1_rodata_200_F0)) ? (P64(fzgx_pool_rodata_lbl_1_rodata_200_F0)) : ((f32)(t7 / P32(fzgx_pool_rodata_lbl_1_rodata_200_F8))) ;
k *= fn_1_8655C(arg0->unk_2);
if (arg0->unk_A4 == 2) k *= P64(fzgx_pool_rodata_lbl_1_rodata_200_100) ;
if (arg0->unk_A4 == 3) k *= P64(fzgx_pool_rodata_lbl_1_rodata_200_108) ;
if (arg0->unk_A4 == 0) k = P32(fzgx_pool_rodata_lbl_1_rodata_200_C0) ;
if (v3) {
camera_get_target_orientation((camera_get_target_orientation_CameraObject *)t3);
k = P32(fzgx_pool_rodata_lbl_1_rodata_200_C0) ;
}
if (fn_1_8683C(arg0->unk_2) == 0)
fn_80008DB4(&arg0->unk_34, &loc_E0, &arg0->unk_34, k);
lbl_8006DC6C(&arg0->unk_34);
mathutil_mtxA_set_translate((Vec3 *)&loc_D4);
lbl_8006E1B0(&arg0->unk_8C, &arg0->unk_10);
mathutil_mtxA_set_translate((Vec3 *)&arg0->unk_10);
mathutil_mtxA_rotate_x(arg0->unk_6);
mathutil_mtxA_point_z(*(f32 *)fzgx_pool_fzgx_camera_distance, (Vec3 *)&arg0->unk_28);
if (fn_1_8683C(arg0->unk_2) != 0)
fn_1_869E0(arg0->unk_2, (u32 *)&loc_C8);
else {
lbl_8006DC6C(&loc_134);
trans90((V90 *)&loc_D4);
loc_C8 = PVV(fzgx_pool_rodata_lbl_1_rodata_200_48) ;
lbl_8006E1C0(&loc_C8, &loc_C8);
}
v2 = t8 & 2;
k = 0.1f ;
if (v2) k = P32(fzgx_pool_rodata_lbl_1_rodata_200) ;
k *= fn_1_86574(arg0->unk_2);
if (arg0->unk_A4 == 2) k *= P64(fzgx_pool_rodata_lbl_1_rodata_200_100) ;
if (arg0->unk_A4 == 3) k *= P64(fzgx_pool_rodata_lbl_1_rodata_200_110) ;
if (arg0->unk_A4 == 0) k = P32(fzgx_pool_rodata_lbl_1_rodata_200_C0) ;
lbl_8006D5A4(&arg0->unk_64, &loc_C8, &arg0->unk_64, k);
if (arg0->unk_A4 == 1 || arg0->unk_A4 == 2 || arg0->unk_A4 == 4) {
s32 active = 0;
if (v2) {
if (arg0->unk_78 < 5) arg0->unk_78++;
} else arg0->unk_78 = 0;
if (arg0->unk_78 > 1) active = 1;
if (active) {
s32 special;
if (v3) goto special_camera90; /* Keep the verified branch to special_camera90. */
{
s16 c = fn_1_7B054();
special = 0;
if (c == 0x21 || c == 0x57) special = 1;
}
if (special) {
special_camera90:
switch (arg0->unk_A4) {
case 4:
arg0->unk_7C += (-P32(fzgx_pool_rodata_lbl_1_rodata_200_130) - arg0->unk_7C) * CLAMP90(arg0->unk_7C, 0.2);
arg0->unk_80 += (P32(fzgx_pool_rodata_lbl_1_rodata_200_130) - arg0->unk_80) * CLAMP90(arg0->unk_80, 0.2);
break;
case 1:
arg0->unk_7C += (-P32(fzgx_pool_rodata_lbl_1_rodata_200_140) - arg0->unk_7C) * CLAMP90(arg0->unk_7C, 0.1);
arg0->unk_80 += (P32(fzgx_pool_rodata_lbl_1_rodata_200_140) - arg0->unk_80) * CLAMP90(arg0->unk_80, 0.1);
break;
case 2:
arg0->unk_7C += (f32)(P32(fzgx_pool_rodata_lbl_1_rodata_200_C0) * (-P32(fzgx_pool_rodata_lbl_1_rodata_200_144) - arg0->unk_7C));
arg0->unk_80 += (f32)(P32(fzgx_pool_rodata_lbl_1_rodata_200_C0) * (P32(fzgx_pool_rodata_lbl_1_rodata_200_144) - arg0->unk_80));
break;
default:
arg0->unk_7C += (f32)(P32(fzgx_pool_rodata_lbl_1_rodata_200_C0) * (-P32(fzgx_pool_rodata_lbl_1_rodata_200_144) - arg0->unk_7C));
arg0->unk_80 += (f32)(P32(fzgx_pool_rodata_lbl_1_rodata_200_C0) * (P32(fzgx_pool_rodata_lbl_1_rodata_200_144) - arg0->unk_80));
break;
}
} else {
switch (arg0->unk_A4) {
case 4:
arg0->unk_7C += (P32(fzgx_pool_rodata_lbl_1_rodata_200_130) - arg0->unk_7C) * CLAMP90(arg0->unk_7C, 0.2);
arg0->unk_80 += (P32(fzgx_pool_rodata_lbl_1_rodata_200_130) - arg0->unk_80) * CLAMP90(arg0->unk_80, 0.2);
break;
case 1:
arg0->unk_7C += (P32(fzgx_pool_rodata_lbl_1_rodata_200_140) - arg0->unk_7C) * CLAMP90(arg0->unk_7C, 0.2);
arg0->unk_80 += (P32(fzgx_pool_rodata_lbl_1_rodata_200_140) - arg0->unk_80) * CLAMP90(arg0->unk_80, 0.2);
break;
case 2:
arg0->unk_7C += (f32)(P32(fzgx_pool_rodata_lbl_1_rodata_200_C0) * (P32(fzgx_pool_rodata_lbl_1_rodata_200_144) - arg0->unk_7C));
arg0->unk_80 += (f32)(P32(fzgx_pool_rodata_lbl_1_rodata_200_C0) * (P32(fzgx_pool_rodata_lbl_1_rodata_200_144) - arg0->unk_80));
break;
default:
arg0->unk_7C += (f32)(P32(fzgx_pool_rodata_lbl_1_rodata_200_C0) * (P32(fzgx_pool_rodata_lbl_1_rodata_200_144) - arg0->unk_7C));
arg0->unk_80 += (f32)(P32(fzgx_pool_rodata_lbl_1_rodata_200_C0) * (P32(fzgx_pool_rodata_lbl_1_rodata_200_144) - arg0->unk_80));
break;
}
}
} else {
arg0->unk_7C += (f32)(P32(fzgx_pool_rodata_lbl_1_rodata_200_D0) * -arg0->unk_7C);
arg0->unk_80 += (f32)(P32(fzgx_pool_rodata_lbl_1_rodata_200_D0) * -arg0->unk_80);
}
lbl_8006DC6C(&arg0->unk_34);
mathutil_mtxA_set_translate((Vec3 *)&loc_D4);
loc_A4 = arg0->unk_8C;
loc_A4.y -= arg0->unk_7C;
lbl_8006E1B0(&loc_A4, &arg0->unk_10);
fn_8006E250((Vec3f *)&arg0->unk_28, (Vec3f *)&loc_A4);
loc_A4.y -= (f32)(arg0->unk_80 * P32(fzgx_pool_rodata_lbl_1_rodata_200_148) );
lbl_8006E1B0(&loc_A4, &arg0->unk_28);
}
if ((u32)fn_1_58C4() == 1 && fn_1_F2F34() == 0) fn_1_FA450(arg0->unk_A6);
fn_1_B4D4((LiveCamera_fn_1_B4D4 *)arg0);
break;
}
case 1: {
u8 *entry;
fn_1_ABAC((ABACObject *)arg0);
entry = ((u8 *)lbl_1_data_37C4);
entry += arg0->unk_A4 * 0x20;
lbl_8006DC6C(&loc_134);
mathutil_mtxA_set_translate((Vec3 *)&loc_D4);
lbl_8006E1B0(entry, &arg0->unk_10);
lbl_8006E1B0(entry + 0xC, &arg0->unk_28);
arg0->unk_8 = ((f32)((arg0->unk_8) + ((P64(fzgx_pool_rodata_lbl_1_rodata_200_158)) - (arg0->unk_8)) * (P64(fzgx_pool_rodata_lbl_1_rodata_200_150)))) ;
break;
case 2:
if (!arg0->unk_1E0) camera_reset_transition((camera_reset_transition_Camera *)arg0);
camera_update_transition((camera_update_transition_Camera *)arg0);
arg0->unk_1E0++;
break;
case 3: {
#define obj3 target_state90
if (P64(fzgx_pool_rodata_lbl_1_rodata_360) == fn_1_8664C(arg0->unk_2)) {
arg0->unk_1E4 = arg0->unk_10;
arg0->unk_1F0 = P32(fzgx_pool_rodata_lbl_1_rodata_230) ;
arg0->unk_1F4 = P32(fzgx_pool_rodata_lbl_1_rodata_230) ;
}
entry = (u8 *)fn_1_86254(arg0->unk_2);
fn_1_8B10((fn_1_8B10_CameraObject *)arg0, (CameraOutput *)&loc_110);
{
#undef OBJ90
#define OBJ90 ((Sig_camera_get_target_orientation_camera_get_target_orientation_CameraObject *)entry)
{
V90 v = PV(fzgx_pool_rodata_lbl_1_rodata_200_54) ;
v.y = loc_110.x0;
v.z = loc_110.y0;
loc_80 = v;
}
lbl_8006DBAC((V90 *)(entry + (size_t)&((Sig_camera_get_target_orientation_camera_get_target_orientation_CameraObject *)0)->unk_594));
lbl_8006E1B0(&loc_80, &loc_BC);
loc_C8 = PV(fzgx_pool_rodata_lbl_1_rodata_200_60) ;
lbl_8006E1C0(&loc_C8, &loc_C8);
lbl_8006DC6C(&loc_134);
mathutil_mtxA_set_translate((Vec3 *)&loc_D4);
lbl_8006E1B0(&loc_80, &loc_8C);
mathutil_mtxA_set_translate((Vec3 *)&loc_8C);
mathutil_mtxA_rotate_x(loc_110.a0);
mathutil_mtxA_point_z(*(f32 *)fzgx_pool_fzgx_camera_distance, (Vec3 *)&loc_98);
if ((f32)(u32)(fn_1_8664C(arg0->unk_2) - 20) < P32(fzgx_pool_rodata_lbl_1_rodata_200_168) ) arg0->unk_1F4 -= P32(fzgx_pool_rodata_lbl_1_rodata_200_16C) ;
else arg0->unk_1F4 += P32(fzgx_pool_rodata_lbl_1_rodata_200_16C) ;
arg0->unk_1F0 += arg0->unk_1F4;
arg0->unk_1F0 = ((arg0->unk_1F0) < (P32(fzgx_pool_rodata_lbl_1_rodata_230)) ? (P32(fzgx_pool_rodata_lbl_1_rodata_230)) : (arg0->unk_1F0) > (P32(fzgx_pool_rodata_lbl_1_rodata_2E0)) ? (P32(fzgx_pool_rodata_lbl_1_rodata_2E0)) : (arg0->unk_1F0)) ;
lbl_8006D5A4(&arg0->unk_1E4, &loc_BC, &arg0->unk_10, arg0->unk_1F0);
lbl_8006D5A4(&arg0->unk_28, &loc_98, &arg0->unk_28, P32(fzgx_pool_rodata_lbl_1_rodata_200_C0) );
lbl_8006D5A4(&arg0->unk_64, &loc_C8, &arg0->unk_64, P32(fzgx_pool_rodata_lbl_1_rodata_200_C0) );
lbl_8006DD14((entry + (size_t)&((Sig_camera_get_target_orientation_camera_get_target_orientation_CameraObject *)0)->unk_EC), &arg0->unk_34);
arg0->unk_8 = ((f32)((arg0->unk_8) + ((P64(fzgx_pool_rodata_lbl_1_rodata_200_158)) - (arg0->unk_8)) * (P64(fzgx_pool_rodata_lbl_1_rodata_200_150)))) ;
break;
}
}
}
case 5:
if (!(t3->unk_58C & 0x10))
lbl_8006D5A4(&arg0->unk_28, &loc_D4, &arg0->unk_28, P32(fzgx_pool_rodata_lbl_1_rodata_200_C0) );
fn_1_B4D4((LiveCamera_fn_1_B4D4 *)arg0);
break;
case 6: {
if (arg0->unk_1F8 < 0) {
arg0->unk_1E4 = arg0->unk_10;
arg0->unk_1F0 = P32(fzgx_pool_rodata_lbl_1_rodata_230) ;
arg0->unk_1F4 = P32(fzgx_pool_rodata_lbl_1_rodata_230) ;
arg0->unk_1F8 = 120;
}
if (arg0->unk_1F8) arg0->unk_1F8--;
t3 = fn_1_86254(arg0->unk_2);
lbl_8006DC6C(&loc_134);
trans90((V90 *)&loc_D4);
loc_C8 = PVV(fzgx_pool_rodata_lbl_1_rodata_200_6C) ;
lbl_8006E1C0(&loc_C8, &loc_C8);
arg0->unk_A4 = 5;
fn_1_8B10((fn_1_8B10_CameraObject *)arg0, (CameraOutput *)&loc_110);
{
V90 v = PV(fzgx_pool_rodata_lbl_1_rodata_200_78) ;
v.y = loc_110.x0;
v.z = loc_110.y0;
loc_68 = v;
}
fn_80008C20(&loc_D4, &loc_C8, &t4->unk_50);
if (!(t4->unk_7C & 0x1000000))
fn_1_90E0_call_lbl_8006E0B4(-t4->unk_108, P32(fzgx_pool_rodata_lbl_1_rodata_230) , P32(fzgx_pool_rodata_lbl_1_rodata_230) );
lbl_8006E1B0(&loc_68, &loc_BC);
lbl_8006DC6C(&loc_134);
trans90((V90 *)&loc_D4);
loc_68 = PVV(fzgx_pool_rodata_lbl_1_rodata_200_84) ;
lbl_8006E1B0(&loc_68, &loc_74);
if ((f32)(u32)arg0->unk_1F8 < P32(fzgx_pool_rodata_lbl_1_rodata_200_170) ) arg0->unk_1F4 -= P32(fzgx_pool_rodata_lbl_1_rodata_200_174) ;
else arg0->unk_1F4 += P32(fzgx_pool_rodata_lbl_1_rodata_200_174) ;
arg0->unk_1F0 += arg0->unk_1F4;
arg0->unk_1F0 = ((arg0->unk_1F0) < (P32(fzgx_pool_rodata_lbl_1_rodata_230)) ? (P32(fzgx_pool_rodata_lbl_1_rodata_230)) : (arg0->unk_1F0) > (P32(fzgx_pool_rodata_lbl_1_rodata_2E0)) ? (P32(fzgx_pool_rodata_lbl_1_rodata_2E0)) : (arg0->unk_1F0)) ;
if (arg0->unk_1F8 == 0) arg0->unk_1F0 = P32(fzgx_pool_rodata_lbl_1_rodata_2E0) ;
lbl_8006D5A4(&arg0->unk_1E4, &loc_BC, &arg0->unk_10, arg0->unk_1F0);
lbl_8006D5A4(&arg0->unk_28, &loc_74, &arg0->unk_28, P32(fzgx_pool_rodata_lbl_1_rodata_200_C0) );
lbl_8006D5A4(&arg0->unk_64, &loc_C8, &arg0->unk_64, P32(fzgx_pool_rodata_lbl_1_rodata_200_C0) );
lbl_8006DD14(&t3->unk_EC, &arg0->unk_34);
arg0->unk_8 = ((f32)((arg0->unk_8) + ((P64(fzgx_pool_rodata_lbl_1_rodata_200_158)) - (arg0->unk_8)) * (P64(fzgx_pool_rodata_lbl_1_rodata_200_150)))) ;
fn_1_B4D4((LiveCamera_fn_1_B4D4 *)arg0);
break;
}
}
bad = 0;
fn_1_A8EB0(20,5);
if (fn_80007D58((f32 *)&arg0->unk_DC)) { fn_1_A8E78("NaN cam_mtx\n"); bad = 1; }
if (fn_80007D58((f32 *)&arg0->unk_AC)) { fn_1_A8E78("NaN cam_old_mtx\n"); bad = 1; }
if (fn_80007CDC((f32 *)&arg0->unk_10)) { fn_1_A8E78("NaN cam_pos\n"); bad = 1; }
if (fn_80007CDC((f32 *)&arg0->unk_64)) { fn_1_A8E78("NaN cam_up_vec\n"); bad = 1; }
if (fn_80007CDC((f32 *)&arg0->unk_28)) { fn_1_A8E78("NaN cam_intr\n"); bad = 1; }
if (bad90(arg0->unk_8)) { fn_1_A8E78("NaN cam_pers\n"); bad = 1; }
if (bad90(arg0->unk_C)) { fn_1_A8E78("NaN cam_asp\n"); bad = 1; }
if (bad) {
lbl_8006D784(&arg0->unk_DC);
lbl_8006D784(&arg0->unk_AC);
lbl_8006D784(&arg0->unk_34);
set90(&arg0->unk_10, P32(fzgx_pool_rodata_lbl_1_rodata_230) , P32(fzgx_pool_rodata_lbl_1_rodata_200_184) , P64(fzgx_pool_rodata_lbl_1_rodata_200_178) + (f32)(P32(fzgx_pool_rodata_lbl_1_rodata_200_180) *arg0->unk_2));
set90(&arg0->unk_1C, P32(fzgx_pool_rodata_lbl_1_rodata_230) , P32(fzgx_pool_rodata_lbl_1_rodata_200_184) , P64(fzgx_pool_rodata_lbl_1_rodata_200_178) + (f32)(P32(fzgx_pool_rodata_lbl_1_rodata_200_180) *arg0->unk_2));
set90(&arg0->unk_28, P32(fzgx_pool_rodata_lbl_1_rodata_230) , P32(fzgx_pool_rodata_lbl_1_rodata_2E0) , P32(fzgx_pool_rodata_lbl_1_rodata_200_180) *arg0->unk_2);
arg0->unk_64.x = P32(fzgx_pool_rodata_lbl_1_rodata_230) ;
arg0->unk_64.y = P32(fzgx_pool_rodata_lbl_1_rodata_2E0) ;
arg0->unk_64.z = P32(fzgx_pool_rodata_lbl_1_rodata_230) ;
arg0->unk_8 = 55.0f;
arg0->unk_C = fn_1_A6FE8();
}
lbl_8006DD14(&arg0->unk_DC, &arg0->unk_AC);
if (arg0->unk_A8 == 2) {
fn_1_862A8(arg0->unk_2, &loc_50);
fn_8006EDBC(&arg0->unk_10, &arg0->unk_28, &loc_A, &loc_8);
lbl_8006D1BC(loc_A, &loc_24, &loc_20);
lbl_8006D1BC(loc_8, &loc_1C, &loc_18);
lbl_8006D8E4(loc_1C, loc_18);
mathutil_mtxA_rotate_x_s_c(loc_24, loc_20);
fn_8006E2B0(&loc_50, &loc_5C);
{
s16 yaw = -lbl_8006D24C(loc_5C.x, loc_5C.y);
fn_8006F038(&arg0->unk_10, &arg0->unk_28, (arg0->unk_1FA + yaw));
}
} else {
fn_8006F1F0(&arg0->unk_10, &arg0->unk_64, &arg0->unk_28);
}
lbl_8006DB74(&arg0->unk_DC);
fn_8006F4E0(loc_30);
fn_1_549F4(&arg0->unk_10, &loc_30, arg0->unk_8, arg0->unk_C, P32(fzgx_pool_rodata_lbl_1_rodata_230) , P32(fzgx_pool_rodata_lbl_1_rodata_230) );
fn_1_54DCC((u8 *)arg0 + 0x15C);
lbl_8006DB30();
}
#pragma opt_propagation reset
#pragma opt_lifetimes reset

static u8 lbl_1_data_39D4[0x58] = {
    0x50U, 0x45U, 0x52U, 0x53U, 0x3AU, 0x25U, 0x33U, 0x2EU, 0x31U, 0x66U, 0x0AU, 0x00U, 0x79U, 0x3AU, 0x25U, 0x36U,
    0x2EU, 0x32U, 0x66U, 0x20U, 0x79U, 0x5FU, 0x6FU, 0x66U, 0x73U, 0x3AU, 0x25U, 0x36U, 0x2EU, 0x32U, 0x66U, 0x0AU,
    0x7AU, 0x3AU, 0x25U, 0x36U, 0x2EU, 0x32U, 0x66U, 0x20U, 0x7AU, 0x5FU, 0x6FU, 0x66U, 0x73U, 0x3AU, 0x25U, 0x36U,
    0x2EU, 0x32U, 0x66U, 0x0AU, 0x00U, 0x00U, 0x00U, 0x00U, 0x70U, 0x69U, 0x74U, 0x63U, 0x68U, 0x3AU, 0x25U, 0x30U,
    0x34U, 0x68U, 0x78U, 0x20U, 0x70U, 0x69U, 0x74U, 0x63U, 0x68U, 0x5FU, 0x6FU, 0x66U, 0x73U, 0x3AU, 0x25U, 0x30U,
    0x34U, 0x68U, 0x78U, 0x0AU, 0x00U, 0x00U, 0x00U, 0x00U
};

u8 lbl_1_data_3A2C[0x1A4] = {
    0x00U, 0x00U, 0x00U, 0x39U, 0x3CU, 0x23U, 0xD7U, 0x0AU, 0x00U, 0x00U, 0x00U, 0x00U, 0xC0U, 0x15U, 0xD2U, 0xF2U,
    0x3FU, 0x31U, 0xA9U, 0xFCU, 0xC0U, 0x8AU, 0xB8U, 0x52U, 0x41U, 0x08U, 0x87U, 0x2BU, 0x3FU, 0x83U, 0x12U, 0x6FU,
    0x41U, 0x68U, 0x5EU, 0x35U, 0x42U, 0x0CU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U,
    0xC0U, 0x60U, 0xD4U, 0xFEU, 0x40U, 0x17U, 0xBEU, 0x77U, 0xC0U, 0x68U, 0x00U, 0x00U, 0x41U, 0x32U, 0x41U, 0x89U,
    0xC0U, 0x9BU, 0x0AU, 0x3DU, 0x41U, 0x31U, 0x85U, 0x1FU, 0x42U, 0x24U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U,
    0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x52U, 0x3DU, 0x30U, 0x20U, 0xC5U, 0x00U, 0x00U, 0x00U, 0x00U,
    0x3FU, 0xE5U, 0x1EU, 0xB8U, 0x3FU, 0x3BU, 0x22U, 0xD1U, 0xC0U, 0x4FU, 0x1AU, 0xA0U, 0xBCU, 0xE5U, 0x60U, 0x42U,
    0x3FU, 0x81U, 0x68U, 0x73U, 0x3DU, 0xF5U, 0xC2U, 0x8FU, 0x42U, 0x96U, 0x00U, 0x00U, 0xE8U, 0x00U, 0x00U, 0x00U,
    0x00U, 0x00U, 0x00U, 0x00U, 0x3FU, 0xFCU, 0x49U, 0xBAU, 0x40U, 0x82U, 0x66U, 0x66U, 0x40U, 0x11U, 0x89U, 0x37U,
    0xBFU, 0x8BU, 0x22U, 0xD1U, 0xBFU, 0xE2U, 0x8FU, 0x5CU, 0xBDU, 0xEFU, 0x9DU, 0xB2U, 0x42U, 0x3CU, 0x00U, 0x00U,
    0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x2FU, 0x3CU, 0x23U, 0xD7U, 0x0AU,
    0x00U, 0x00U, 0x00U, 0x00U, 0xC0U, 0xFCU, 0x72U, 0xB0U, 0x3FU, 0xFFU, 0xBEU, 0x77U, 0xC0U, 0xDCU, 0xF5U, 0xC3U,
    0x40U, 0x46U, 0x24U, 0xDDU, 0x3FU, 0x98U, 0xF5U, 0xC3U, 0x40U, 0x0BU, 0x43U, 0x96U, 0x42U, 0xC0U, 0x00U, 0x00U,
    0xE0U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0xC0U, 0x48U, 0x62U, 0x4EU, 0x3FU, 0x3FU, 0x3BU, 0x64U,
    0xC0U, 0x0EU, 0xD9U, 0x17U, 0x40U, 0x46U, 0x24U, 0xDDU, 0x3FU, 0x98U, 0xF5U, 0xC3U, 0x40U, 0x0BU, 0x43U, 0x96U,
    0x42U, 0x74U, 0x00U, 0x00U, 0x10U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x30U,
    0x3DU, 0xA1U, 0xCAU, 0xC1U, 0x00U, 0x00U, 0x00U, 0x00U, 0x40U, 0xD9U, 0xDBU, 0x23U, 0x41U, 0x2DU, 0x64U, 0x5AU,
    0xC1U, 0x4BU, 0xBEU, 0x77U, 0xBFU, 0xE2U, 0xB0U, 0x21U, 0x3FU, 0x52U, 0x6EU, 0x98U, 0xBCU, 0x34U, 0x39U, 0x58U,
    0x42U, 0x44U, 0x00U, 0x00U, 0xD8U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x40U, 0x06U, 0x45U, 0xA2U,
    0x3EU, 0x96U, 0x87U, 0x2BU, 0x40U, 0x6DU, 0x3FU, 0x7DU, 0x3EU, 0x9CU, 0x28U, 0xF6U, 0x3FU, 0x5AU, 0x1CU, 0xACU,
    0x3EU, 0xC4U, 0x9BU, 0xA6U, 0x42U, 0x8AU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x02U, 0x00U, 0x00U,
    0x00U, 0x00U, 0x01U, 0xF4U, 0x3CU, 0x54U, 0xFDU, 0xF4U, 0x00U, 0x00U, 0x00U, 0x00U, 0xC0U, 0x0FU, 0x8DU, 0x50U,
    0x40U, 0x2BU, 0xA5U, 0xE3U, 0x42U, 0x57U, 0xDEU, 0x35U, 0x3FU, 0xF3U, 0xB6U, 0x46U, 0xC0U, 0xA1U, 0xF3U, 0xB6U,
    0xC0U, 0x78U, 0xA3U, 0xD7U, 0x42U, 0x5CU, 0x00U, 0x00U, 0xF8U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U,
    0xC0U, 0x13U, 0xA5U, 0xE3U, 0x40U, 0xACU, 0x93U, 0x75U, 0xC2U, 0x23U, 0x59U, 0x17U, 0x3DU, 0xFBU, 0xE7U, 0x6DU,
    0x3EU, 0xCFU, 0xDFU, 0x3BU, 0x3FU, 0xBEU, 0x14U, 0x7BU, 0x42U, 0xA0U, 0x00U, 0x00U, 0x08U, 0x00U, 0x00U, 0x00U,
    0x00U, 0x02U, 0x00U, 0x00U
};

#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") static void fzgx_pool_prime_tail(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = -13.0f;
    s = -20.0f;
    s = 13.0f;
}
static const u32 fzgx_pool_table16[1] = {0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep16(void) { const u32 *volatile cp; cp = fzgx_pool_table16; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime17(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 0.0;
    d = 3.0;
    s = 1.159999966621399f;
    s = 89128.9609375f;
    s = 64.0f;
}
static const u32 fzgx_pool_table18[1] = {0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep18(void) { const u32 *volatile cp; cp = fzgx_pool_table18; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime19(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 3.513671875f;
}
static const u32 fzgx_pool_table20[6] = {0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep20(void) { const u32 *volatile cp; cp = fzgx_pool_table20; }  /* fzgx-allow: S2 pool primer sink */
#pragma section code_type ".text"
#include "mathutil_mtxA_set_translate.h"

struct Self {
    u8 pad_0[0x2];
    s16 id;
    u8 pad_4[0x6C];
    f32 fov;
};

struct Ent {
    u8 pad_0[0x7C];
    u32 flags;
};

struct Big {
    u8 pad_0[0x30];
};

typedef struct {
    f32 c_0; /* 0x000: 0.30000001192092896 */
    u8 pad_4[0x2c];
    f32 c_30; /* 0x030: 0.0 */
    u8 pad_34[0xcc];
    f64 c_100; /* 0x100: 1.2 */
    u8 pad_108[0x10];
    f64 c_118; /* 0x118: 0.08 */
    u8 pad_120[0x70];
    f32 c_190; /* 0x190: -13.0 */
    f32 c_194; /* 0x194: -20.0 */
    f32 c_198; /* 0x198: 13.0 */
    u8 pad_19c[0x4];
    f64 c_1a0; /* 0x1a0: 0.0 */
    f64 c_1a8; /* 0x1a8: 3.0 */
} CameraPoolA888;

f32 fn_1_A888(void *arg0) {
    f32 *fzgx_value;
    struct Self *self = (struct Self *)arg0;
    struct Ent *ent;
    s32 flag;
    u32 w3;
    u32 w2;
    struct Vec3 pos;
    struct Vec3 v3c;
    struct Vec3 v30;
    struct Vec3 v24;
    struct Vec3 v18;
    struct Big big;
    f32 res;
    f64 t;
    struct { f64 value; } val;
    f32 cur;
    f64 scaled;

    lbl_8006DAEC(self);
    ent = fn_1_8627C(self->id);
    if (ent == 0) {
        return lbl_1_rodata_230[0];
    }
    flag = (((*(u32 *)((u8 *)ent + 0x7C)) >> 24) & 1);
    fn_1_862D4(self->id, &pos);
    fn_1_8636C(self->id, &big);
    lbl_8006DC6C(&big);

    mathutil_mtxA_set_translate(&pos);

    fzgx_value = &v3c.x;
    *fzgx_value = lbl_1_rodata_230[0];
    v3c.y = -13.0f;
    v3c.z = -20.0f;
    lbl_8006E1B0(&v3c, &v30);

    v3c.y = 13.0f;
    lbl_8006E1B0(&v3c, &v24);

    w3 = fn_1_20A5C(&v24, &w2);
    fn_1_15578(&v30, &v24, &w2, &v18, 0x80000 + 1, &w3, 1, 0, 0, 0);
    lbl_8006DC6C(&big);

    mathutil_mtxA_set_translate(&pos);
    fn_8006E250(&v30, &v30);

    t = P64(fzgx_pool_rodata_lbl_1_rodata_200_100) + v30.y;
    if (t < 0.0) {
        val.value = 0.0;
    } else if (t > 3.0) {
        val.value = 3.0;
    } else {
        val.value = t;
    }
    res = (f32)val.value / 3.0;
    if (flag) {
        res = lbl_1_rodata_200[0];
    }
    cur = self->fov;
    scaled = 0.08 * (res - cur);
    self->fov = (cur + scaled);
    lbl_8006DB30();
    return res;
}

struct fn_1_AA54_Arg0 {
    u8 pad_0[0x2];
    s16 unk_2;
};
extern const u32 lbl_1_rodata_360[2];
extern s16 camera_get_entry_field_0xa8(u32);
extern u32 fn_1_864E8(int);
extern void camera_set_entry_field_0xa8(u8, s16);
extern u16 fn_1_8664C(int);


void fn_1_AA54(void *arg0) {
    s16 temp_r28;
    u16 temp_r31;
    u8 temp_r3;

    temp_r31 = fn_1_86678((*(s16 *)((u8 *)(arg0) + 2)));
    temp_r3 = fn_1_86634((*(s16 *)((u8 *)(arg0) + 2)));
    temp_r28 = camera_get_entry_field_0xa8(temp_r3);
    if ((lbl_1_bss_960 != 9) && (fn_1_864E8((*(s16 *)((u8 *)(arg0) + 2))) & 0x10000)) {
        camera_set_entry_field_0xa8(temp_r3, 2);
        return;
    }
    if (!(fn_1_864E8((*(s16 *)((u8 *)(arg0) + 2))) & 1)) {
        if (fn_1_864E8((*(s16 *)((u8 *)(arg0) + 2))) & 0x800) {
            camera_set_entry_field_0xa8(temp_r3, 5);
            return;
        }
        if (!(fn_1_864E8((*(s16 *)((u8 *)(arg0) + 2))) & 0x80)) {
            goto block_7; /* Preserves the retail branch. */
        }
    } else {
block_7:
        if ((*(f64 *)(&lbl_1_rodata_360)) == fn_1_8664C((*(s16 *)((u8 *)(arg0) + 2)))) {
            camera_set_entry_field_0xa8(temp_r3, 3);
            return;
        }
        if (fn_1_8664C((*(s16 *)((u8 *)(arg0) + 2))) == 0x14) {
            camera_set_entry_field_0xa8(temp_r3, 0);
            return;
        }
        if ((s8) temp_r31 >= 0) {
            camera_set_entry_field_0xa8(temp_r3, temp_r28);
        }
    }
}

#include "game/pad.h"
extern GamePad lbl_1_bss_9F8[4];

extern s8 fn_1_86634(s32 index);

extern s8 fn_1_86634(s32 index);

extern const u32 lbl_1_rodata_2E0[1];
extern f32 lbl_8006D6FC(f32 *value, void *target);

typedef union {
    u16 raw;
    struct {
        u16 pad:12;
        u16 decrease:1;
        u16 increase:1;
        u16 rest:2;
    } bits;
} ABACFlags;
static inline u32 abac_increase(u16 raw) {
    return (raw >> 2) & 1;
}
static inline u32 abac_decrease(u16 raw) {
    return (raw >> 3) & 1;
}
typedef struct {
    u8 pad:6;
    u8 increase:1;
    u8 decrease:1;
} ABACByteFlags;

void fn_1_ABAC(ABACObject *arg0) {
    u16 controller;
    ABACState *state;
    s8 camera;
    struct { s32 value; } value;

    state = fn_1_86254(arg0->unk_2);
    if (fn_1_F2F34()) {
        controller = 0;
        camera = 0;
        value.value = camera_get_entry_field_0xa4(0);
    } else {
        controller = fn_1_86678(arg0->unk_2);
        camera = fn_1_86634(arg0->unk_2);
        value.value = camera_get_entry_field_0xa4((u8)camera);
    }
    if (state->unk_214 > 1) {
        fn_1_715C(camera, 5);
    } else if (1 == state->unk_214) {
        fn_1_715C(camera, arg0->unk_A6);
    } else if (fn_1_864E8(arg0->unk_2) & 0x80) {
        fn_1_715C(camera, 5);
    } else {
        arg0->unk_A6 = value.value;
        if ((s8)controller != -1 && lbl_1_bss_960 != 10 && !fn_1_40BB4()) {
            if (fn_1_F2F34()) {
                /* Volatile input flags are sampled separately for each direction. */
                if (abac_increase(*(volatile u16 *)((u8 *)&lbl_1_bss_9F8[0].repeat.buttons + (s8)controller * 0x14)) ||
                    abac_increase(((GamePad *)((u8 *)&lbl_1_bss_9F8 + (s8)controller * 0x14))->repeat.analog)) {
                    value.value = value.value + 1;
                }
                /* Volatile input flags are sampled separately for each direction. */
                if (abac_decrease(*(u16 *)((u8 *)&lbl_1_bss_9F8[0].repeat.buttons + (s8)controller * 0x14)) ||
                    abac_decrease(((GamePad *)((u8 *)&lbl_1_bss_9F8 + (s8)controller * 0x14))->repeat.analog)) {
                    value.value = value.value - 1;
                }
            } else {
                if (((ABACByteFlags *)&lbl_1_bss_CC0[(s8)controller])->increase) {
                    value.value = (s16)(((1) + value.value));
                }
                if (((ABACByteFlags *)&lbl_1_bss_CC0[(s8)controller])->decrease) {
                    value.value = value.value - 1;
                }
            }
            if ((s16)value.value <= 0) value.value = 0;
            if (arg0->unk_A8 == 1) {
                if ((u32)(s16)value.value >= 12) value.value = 11;
            } else {
                if ((u32)(s16)value.value >= 4) value.value = 3;
            }
            fn_1_715C(camera, value.value);
        }
    }
}

// Computes the displacement between two camera positions.
void camera_get_position_delta(u32 index, camera_get_position_delta_Vec3 *out) {
    u8 idx = index;
    camera_get_position_delta_Vec3 first;
    camera_get_position_delta_Vec3 second;

    fn_1_862D4(idx, &first);
    fn_1_8658C(idx, &second);
    out->x = first.x - second.x;
    out->y = first.y - second.y;
    out->z = first.z - second.z;
}

// Resets the camera transition state before refreshing the camera.
void camera_reset_transition(camera_reset_transition_Camera *camera) {
    camera->unk_A4 = 0;
    fn_1_AEB8(camera);
}



// Advances the camera's transition state and updates its active view.
void camera_update_transition(camera_update_transition_Camera *camera) {
    if (camera->unk_78 == 0) {
        camera->unk_A4++;
        if (camera->unk_A4 >= camera_transition_count) {
            camera->unk_A4 = 0;
        }
        fn_1_AEB8( (fn_1_AEB8_Camera *)(camera_update_transition_Camera *)(camera));
    }

    fn_1_AFC8( (fn_1_AFC8_Camera *)(camera_update_transition_Camera *)(camera));

    if (camera->unk_78 != 0) {
        camera->unk_78--;
    }
}

extern s32 fn_80008E30(u32);
#if VERSION == VERSION_PAL
#define CAMERA_B_UNPACK(x) fn_80008E30(x)
#else
#define CAMERA_B_UNPACK(x) (x)
#endif


typedef struct {
u32 unk_0;
f32 unk_4;
u32 unk_8;
u32 unk_C;
u32 unk_10;
u32 unk_14;
u32 unk_18;
u32 unk_1C;
u32 unk_20;
u32 unk_24;
u32 unk_28;
u32 unk_2C;
u32 unk_30;
u32 unk_34;
u32 unk_38;
u32 unk_3C;
u32 unk_40;
u32 unk_44;
u32 unk_48;
u32 unk_4C;
s16 unk_50;
u8 pad_52[0x152];
} Obj_1_data_3A2C_fn_1_AEB8;


typedef struct {
u32 unk_0;
Vec position;
Vec target;
f32 value;
s16 count;
s16 pad;
} TransitionConfig;
typedef struct {
s32 mode;
f32 unk_4;
TransitionConfig config;
u8 pad_2C[0x28];
} TransitionPreset;
void fn_1_AEB8(void *raw_camera) {
    fn_1_AEB8_Camera *camera = (fn_1_AEB8_Camera *)raw_camera;
TransitionPreset *preset;
TransitionConfig config;
Vec position;
s32 index = camera->unk_A4;
if (lbl_1_bss_960 == 14) {
camera_transition_count = 14;
preset = &((TransitionPreset *)lbl_1_data_3BD0)[index];
} else {
camera_transition_count = 5;
preset = &((TransitionPreset *)&lbl_1_data_3A2C)[index];
}
config = preset->config;
position = config.position;
camera->unk_1E4 = position;
camera->unk_1F0 = lbl_1_rodata_230[0];
camera->unk_1F4 = lbl_1_rodata_230[0];
camera->unk_78 = CAMERA_B_UNPACK(preset->mode);
camera->unk_8C = config.position;
camera->unk_98 = config.target;
camera->unk_1FA = config.count;
camera->unk_8 = config.value;
camera->unk_1FA = config.count;
}

extern s32 fn_80008E30(u32);
#if VERSION == VERSION_PAL
#define CAMERA_B_UNPACK(x) fn_80008E30(x)
#else
#define CAMERA_B_UNPACK(x) (x)
#endif

extern s8 fn_1_86634(s32 index);

extern s8 fn_1_86634(s32 index);

extern const u32 lbl_1_rodata_2E0[1];
extern f32 lbl_8006D6FC(f32 *value, void *target);


#include "dolphin/hw_regs.h"

/* the TU's .rodata pool from lbl_1_rodata_200 in retail bytes, with this function's literals primed at their
 * retail offsets, so MWCC addresses them off one pool base */

/* While cam->unk_78 (counted down by camera_update_transition) is positive, blends the camera toward the current
 * transition preset (lbl_1_data_3BD0 entry cam->unk_A4 in game mode 14, else lbl_1_data_3A2C): mode 0 from unk_8
 * to unk_2C by the elapsed fraction, mode 3 by the eased value unk_1F0 (step unk_1F4), mode 2 by the fixed
 * fraction unk_4 from where the camera is. Then it passes unk_34, car cam->unk_2's orientation (fn_1_863E4) and
 * 0.1 to fn_80008DB4, loads unk_34 into mtxA with the car's position (fn_1_862D4) as translation, and passes
 * unk_8C/unk_10 and unk_98/unk_28 to lbl_8006E1B0. */
typedef struct {
    u32 unk_0;
    CamVec pos;
    CamVec at;
    f32 unk_1C;
    s16 unk_20;
} CamKey;

typedef struct {
    s32 unk_0;
    f32 unk_4;
    CamKey unk_8;
    CamKey unk_2C;
    s16 unk_50;
} CamPreset;

void fn_1_AFC8(fn_1_AFC8_Camera *cam) {
    CamPreset *preset;
    CamKey from;
    CamKey to;
    CamVec pos;
    f32 mtx[3][4];
    f32 t;
    u32 n;
    s32 index;
    f32 step;
    u32 elapsed;

    index = cam->unk_A4;
    if (lbl_1_bss_960 == 14) {
        camera_transition_count = 14;
        preset = &((CamPreset *)lbl_1_data_3BD0)[index];
    } else {
        camera_transition_count = 5;
        preset = &((CamPreset *)&lbl_1_data_3A2C)[index];
    }
    from = preset->unk_8;
    to = preset->unk_2C;
    if (cam->unk_78 > 0) {
        switch (preset->unk_50) {
        case 0:
            t = 1.0 - (f32)cam->unk_78 / CAMERA_B_UNPACK(preset->unk_0);
            lbl_8006D5A4(&from.pos, &to.pos, &cam->unk_8C, t);
            lbl_8006D5A4(&from.at, &to.at, &cam->unk_98, t);
            cam->unk_8 = from.unk_1C + (f32)(t * (to.unk_1C - from.unk_1C));
            cam->unk_1FA = from.unk_20 + (s16)(t * (to.unk_20 - from.unk_20));
            break;
        case 3:
            elapsed = cam->unk_78;
            n = CAMERA_B_UNPACK(preset->unk_0);
            step = P32(fzgx_pool_rodata_lbl_1_rodata_2E0) / (n * n / 4);
            if (elapsed < n * P32(fzgx_pool_rodata_lbl_1_rodata_200_130)) {
                cam->unk_1F4 -= step;
            } else {
                cam->unk_1F4 += step;
            }
            cam->unk_1F0 += cam->unk_1F4;
            cam->unk_1F0 = ((cam->unk_1F0 < (fzgx_pool_fzgx_camera_zero[0])) ? (fzgx_pool_fzgx_camera_zero[0]) : ((cam->unk_1F0 > (P32(fzgx_pool_rodata_lbl_1_rodata_2E0))) ? (P32(fzgx_pool_rodata_lbl_1_rodata_2E0)) : cam->unk_1F0));
            t = cam->unk_1F0;
            lbl_8006D5A4(&from.pos, &to.pos, &cam->unk_8C, t);
            lbl_8006D5A4(&from.at, &to.at, &cam->unk_98, t);
            cam->unk_8 = from.unk_1C + (f32)(t * (to.unk_1C - from.unk_1C));
            cam->unk_1FA = from.unk_20 + (s16)(t * (to.unk_20 - from.unk_20));
            break;
        case 2:
            lbl_8006D5A4(&cam->unk_8C, &to.pos, &cam->unk_8C, preset->unk_4);
            lbl_8006D5A4(&cam->unk_98, &to.at, &cam->unk_98, preset->unk_4);
            cam->unk_8 += (f32)(preset->unk_4 * (to.unk_1C - cam->unk_8));
            cam->unk_1FA += (s32)(preset->unk_4 * (to.unk_20 - cam->unk_1FA));
            break;
        }
        fn_1_862D4(cam->unk_2, &pos);
        fn_1_863E4(cam->unk_2, mtx);
        fn_80008DB4(cam->unk_34, mtx, cam->unk_34, 0.1f);
        lbl_8006DC6C(cam->unk_34);
        mathutil_mtxA_set_translate((Vec3 *)&pos);
        lbl_8006E1B0(&cam->unk_8C, &cam->unk_10);
        lbl_8006E1B0(&cam->unk_98, &cam->unk_28);
    }
}

// Updates the camera orientation from the active target transform.
f32 camera_get_target_orientation(camera_get_target_orientation_CameraObject *camera) {
    Transform *target = camera->unk_49C;

    if (target == 0) {
        return *(const f32 *)lbl_1_rodata_2E0;
    }
    if ((target->unk_7C & 0x01800000) == 0) {
        return *(const f32 *)lbl_1_rodata_2E0;
    }

    lbl_801A66CC->unk_D4 = -lbl_801A6D00->unk_08;
    lbl_801A66CC->unk_D8 = -lbl_801A6D00->unk_18;
    lbl_801A66CC->unk_DC = -lbl_801A6D00->unk_28;
    return lbl_8006D6FC(&lbl_801A66CC->unk_D4, &target->unk_50);
}

void fn_1_B4D4(LiveCamera_fn_1_B4D4 *camera) {
    const LiveCameraPool *pool = (const LiveCameraPool *)&lbl_1_rodata_200;
    f64 damping;
    f64 scale;
    f64 scale2;
    f64 product;
    u32 i;
    f64 product_2;
    u32 tmp_ra3;

    if (!camera->unk_10C) {
        camera->saved = camera->position;
        camera->saved2 = camera->position2;
    } else {
        if ((lbl_1_bss_F5C & 0x50000000) == 0) {
            damping = (0.75);
            scale = (0.80000000000000004);
            scale2 = (0.71999999999999997);
            for (i = 0; i < 3; i++) {
                product = damping * (*((camera->offset.values) + i));
                camera->velocity.values[i] =
                    ((*((camera->velocity.values) + i)) - product);
            }
            for (i = 0; i < 3; i++) {
                camera->velocity.values[i] =
                    ((*((camera->velocity.values) + i)) * scale);
            }
            for (i = 0; i < 3; i++) {
                camera->offset.values[i] =
                    (*((camera->offset.values) + i)) + (*((camera->velocity.values) + i));
            }
            {
    u32 fzgx_loop_i_7616;
for (fzgx_loop_i_7616 = 0; fzgx_loop_i_7616 < 3; fzgx_loop_i_7616++) {
                product_2 = scale2 * (*((camera->offset2.values) + fzgx_loop_i_7616));
                camera->velocity2.values[fzgx_loop_i_7616] =
                    ((*((camera->velocity2.values) + fzgx_loop_i_7616)) - product_2);
            }
    i = fzgx_loop_i_7616;
}
            for (i = 0; i < 3; i++) {
                camera->velocity2.values[i] =
                    ((*((camera->velocity2.values) + i)) * damping);
            }
            for (i = 0; i < 3; i++) {
                camera->offset2.values[i] =
                    (*((camera->offset2.values) + i)) + (*((camera->velocity2.values) + i));
            }
        }
        psvec_add(&camera->saved.values[0], &camera->offset.values[0],
                  &camera->position.values[0]);
        if (!camera->unk_A8) {
            psvec_add(&camera->saved2.values[0], &camera->offset2.values[0],
                      &camera->position2.values[0]);
        }
        if ((lbl_1_bss_F5C & 0x50000000) == 0 && camera->timer > 0) {
            camera->timer--;
            tmp_ra3 = camera->timer;
            if ((s32)tmp_ra3 == 0) {
                fn_1_8840();
            }
        }
    }
}

u8 lbl_1_data_3BD0[0x498] __attribute__((aligned(8))) = {
    0x00U, 0x00U, 0x02U, 0x0BU, 0x3CU, 0x23U, 0xD7U, 0x0AU, 0x00U, 0x00U, 0x00U, 0x00U, 0x3EU, 0x5CU, 0x28U, 0xF6U, 0x40U, 0x6CU, 0xEDU, 0x91U, 0xC2U, 0xD6U, 0x2FU, 0x1BU, 0x3DU, 0x69U, 0x78U, 0xD5U, 0x3FU, 0xE0U, 0xA3U, 0xD7U, 0x3EU, 0xF5U, 0xC2U, 0x8FU, 0x42U, 0x5CU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x3DU, 0x8FU, 0x5CU, 0x29U, 0x40U, 0xDBU, 0xBEU, 0x77U, 0xC1U, 0x15U, 0x1EU, 0xB8U, 0x3DU, 0x4CU, 0xCCU, 0xCDU, 0xBEU, 0xA0U, 0xC4U, 0x9CU, 0x40U, 0x14U, 0x18U, 0x93U, 0x42U, 0x1CU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0xB1U, 0x3CU, 0x23U, 0xD7U, 0x0AU, 0x00U, 0x00U, 0x00U, 0x00U, 0x3FU, 0x81U, 0xA9U, 0xFCU, 0x40U, 0xA7U, 0xB6U, 0x46U, 0xC1U, 0x98U, 0x5EU, 0x35U, 0x3EU, 0x7CU, 0xEDU, 0x91U, 0x3FU, 0x6CU, 0x49U, 0xBAU, 0x40U, 0x3AU, 0xE1U, 0x48U, 0x42U, 0x8EU, 0x00U, 0x00U, 0x60U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0xC0U, 0x3AU, 0x9FU, 0xBEU, 0x3FU, 0x98U, 0xB4U, 0x39U, 0xC0U, 0x46U, 0x56U, 0x04U, 0x40U, 0x45U, 0xB2U, 0x2DU, 0x3FU, 0x89U, 0x58U, 0x10U, 0x3FU, 0xF9U, 0x99U, 0x9AU, 0x42U, 0x96U, 0x00U, 0x00U, 0x10U, 0x00U, 0x00U, 0x00U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x01U, 0x59U, 0x3CU, 0xEDU, 0x91U, 0x68U, 0x00U, 0x00U, 0x00U, 0x00U, 0xC1U, 0x35U, 0x06U, 0x25U, 0x40U, 0x81U, 0x68U, 0x73U, 0x41U, 0x0AU, 0xFDU, 0xF4U, 0x40U, 0x64U, 0x08U, 0x31U, 0x3FU, 0x82U, 0x4DU, 0xD3U, 0xC0U, 0x28U, 0x10U, 0x62U, 0x42U, 0xA0U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0xC0U, 0x76U, 0x76U, 0xC9U, 0x40U, 0xFFU, 0xBEU, 0x77U, 0xBFU, 0xB5U, 0x60U, 0x42U, 0x3FU, 0x35U, 0xC2U, 0x8FU, 0xBFU, 0xDDU, 0x70U, 0xA4U, 0x40U, 0x6DU, 0x3FU, 0x7DU, 0x42U, 0x5CU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0xAEU, 0x3CU, 0x44U, 0x9BU, 0xA6U, 0x00U, 0x00U, 0x00U, 0x00U, 0x40U, 0xA3U, 0x7CU, 0xEEU, 0x40U, 0xA8U, 0x62U, 0x4EU, 0xC0U, 0xAEU, 0xA7U, 0xF0U, 0x3FU, 0x58U, 0x51U, 0xECU, 0x3EU, 0xDFU, 0xBEU, 0x77U, 0x40U, 0x15U, 0x81U, 0x06U, 0x42U, 0x28U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0xC0U, 0x90U, 0x18U, 0x93U, 0x3FU, 0xFCU, 0x28U, 0xF6U, 0xC0U, 0x84U, 0xD4U, 0xFEU, 0x3FU, 0xD2U, 0x6EU, 0x98U, 0x3DU, 0x79U, 0xDBU, 0x23U, 0x3FU, 0xBFU, 0x1AU, 0xA0U, 0x42U, 0x18U, 0x00U, 0x00U, 0xF8U, 0x00U, 0x00U, 0x00U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0xAEU, 0x3CU, 0x23U, 0xD7U, 0x0AU, 0x00U, 0x00U, 0x00U, 0x00U, 0xBFU, 0xB3U, 0x12U, 0x6FU, 0x40U, 0x0AU, 0x0CU, 0x4AU, 0xC0U, 0xA4U, 0x31U, 0x27U, 0xBEU, 0x91U, 0xEBU, 0x85U, 0x3FU, 0xFDU, 0x0EU, 0x56U, 0x3FU, 0x87U, 0x8DU, 0x50U, 0x42U, 0x44U, 0x00U, 0x00U, 0x10U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0xBFU, 0xB3U, 0x12U, 0x6FU, 0x40U, 0x0AU, 0x0CU, 0x4AU, 0xC0U, 0xA4U, 0x31U, 0x27U, 0xBEU, 0x91U, 0xEBU, 0x85U, 0x3FU, 0xFDU, 0x0EU, 0x56U, 0x3FU, 0x87U, 0x8DU, 0x50U, 0x42U, 0x44U, 0x00U, 0x00U, 0x10U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0xADU, 0x3CU, 0x9BU, 0xA5U, 0xE3U, 0x00U, 0x00U, 0x00U, 0x00U, 0x40U, 0x42U, 0xB0U, 0x21U, 0x40U, 0xD3U, 0xDFU, 0x3BU, 0x41U, 0x4FU, 0xD7U, 0x0AU, 0x3EU, 0x8CU, 0x49U, 0xBAU, 0x3EU, 0x29U, 0xFBU, 0xE7U, 0x40U, 0x71U, 0xFBU, 0xE7U, 0x42U, 0x5BU, 0x99U, 0x9AU, 0xE8U, 0x31U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0xC0U, 0x8CU, 0x20U, 0xC5U, 0x3EU, 0xB9U, 0xDBU, 0x23U, 0x41U, 0x50U, 0x6EU, 0x98U, 0xBEU, 0xE6U, 0x66U, 0x66U, 0x40U, 0x00U, 0x00U, 0x00U, 0x40U, 0x4BU, 0xF7U, 0xCFU, 0x42U, 0x3BU, 0x99U, 0x9AU, 0xE8U, 0x31U, 0x00U, 0x00U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0xAEU, 0x3CU, 0x93U, 0x74U, 0xBCU, 0x00U, 0x00U, 0x00U, 0x00U, 0xC0U, 0x9BU, 0x85U, 0x1FU, 0x40U, 0xAFU, 0x22U, 0xD1U, 0xC1U, 0x45U, 0x43U, 0x96U, 0x41U, 0x17U, 0x3FU, 0x7DU, 0xC1U, 0x01U, 0xE7U, 0x6DU, 0x41U, 0xDFU, 0xEBU, 0x85U, 0x42U, 0x5CU, 0x00U, 0x00U, 0xD0U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x3FU, 0x23U, 0x53U, 0xF8U, 0x40U, 0x23U, 0x33U, 0x33U, 0xC1U, 0x0DU, 0x2BU, 0x02U, 0xC0U, 0x98U, 0xA3U, 0xD7U, 0x40U, 0xD3U, 0x0AU, 0x3DU, 0x41U, 0xFCU, 0xD2U, 0xF2U, 0x42U, 0x5CU, 0x00U, 0x00U, 0x08U, 0x00U, 0x00U, 0x00U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0xB1U, 0x3CU, 0x9BU, 0xA5U, 0xE3U, 0x00U, 0x00U, 0x00U, 0x00U, 0xC1U, 0x26U, 0x35U, 0x3FU, 0x40U, 0xCDU, 0xEBU, 0x85U, 0x41U, 0x08U, 0x14U, 0x7BU, 0x3FU, 0xA6U, 0x04U, 0x19U, 0xBFU, 0x73U, 0xB6U, 0x46U, 0x40U, 0x12U, 0x9FU, 0xBEU, 0x42U, 0x14U, 0x00U, 0x00U, 0x08U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0xC0U, 0x1EU, 0x14U, 0x7BU, 0x40U, 0x2CU, 0x39U, 0x58U, 0xC0U, 0x2FU, 0x0AU, 0x3DU, 0x40U, 0x01U, 0x37U, 0x4CU, 0xBEU, 0xFCU, 0x6AU, 0x7FU, 0x3FU, 0xDBU, 0x22U, 0xD1U, 0x42U, 0x78U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0xD0U, 0x3CU, 0xCCU, 0xCCU, 0xCDU, 0x00U, 0x00U, 0x00U, 0x00U, 0xC1U, 0x1BU, 0x43U, 0x96U, 0x41U, 0x05U, 0x33U, 0x33U, 0x41U, 0xECU, 0x43U, 0x96U, 0x3FU, 0x7FU, 0x3BU, 0x64U, 0x3FU, 0xECU, 0x6AU, 0x7FU, 0xBFU, 0x4AU, 0x3DU, 0x71U, 0x42U, 0x5CU, 0x00U, 0x00U, 0x20U, 0xC0U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x40U, 0x56U, 0xF9U, 0xDBU, 0x3FU, 0xC5U, 0xE3U, 0x54U, 0x41U, 0x71U, 0x37U, 0x4CU, 0xBFU, 0xB4U, 0x18U, 0x93U, 0x40U, 0x9FU, 0x12U, 0x6FU, 0xBFU, 0xDFU, 0x1AU, 0xA0U, 0x42U, 0x5CU, 0x00U, 0x00U, 0xF0U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x00U, 0x00U, 0x00U, 0x01U, 0x2CU, 0x3CU, 0xF5U, 0xC2U, 0x8FU, 0x00U, 0x00U, 0x00U, 0x00U, 0x40U, 0xF3U, 0xAEU, 0x14U, 0x40U, 0x9AU, 0xA7U, 0xF0U, 0x41U, 0x85U, 0x49U, 0xBAU, 0x3FU, 0xB4U, 0x9BU, 0xA6U, 0x40U, 0x01U, 0x78U, 0xD5U, 0xBEU, 0xE5U, 0x60U, 0x42U, 0x42U, 0x5CU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0xC0U, 0x6BU, 0xE7U, 0x6DU, 0x41U, 0x32U, 0x49U, 0xBAU, 0xC2U, 0x8BU, 0xBEU, 0xFAU, 0xC0U, 0x0AU, 0x3DU, 0x71U, 0x41U, 0x05U, 0xF3U, 0xB6U, 0x41U, 0x2CU, 0x66U, 0x66U, 0x42U, 0x28U, 0x00U, 0x00U, 0x08U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0xC8U, 0x3CU, 0x8BU, 0x43U, 0x96U, 0x00U, 0x00U, 0x00U, 0x00U, 0xBFU, 0xB0U, 0xC4U, 0x9CU, 0x40U, 0xE9U, 0x68U, 0x73U, 0x41U, 0xB0U, 0xCCU, 0xCDU, 0xBEU, 0x8AU, 0xC0U, 0x83U, 0x40U, 0x18U, 0x83U, 0x12U, 0x40U, 0x9BU, 0x22U, 0xD1U, 0x42U, 0x5CU, 0x00U, 0x00U, 0x10U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x40U, 0x34U, 0xFDU, 0xF4U, 0x3FU, 0x89U, 0xBAU, 0x5EU, 0x41U, 0x3FU, 0xD2U, 0xF2U, 0xBEU, 0x28U, 0xF5U, 0xC3U, 0x40U, 0x63U, 0x43U, 0x96U, 0x40U, 0x9FU, 0xAEU, 0x14U, 0x42U, 0x96U, 0x00U, 0x00U, 0xE8U, 0x00U, 0x00U, 0x00U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0xADU, 0x3CU, 0x54U, 0xFDU, 0xF4U, 0x00U, 0x00U, 0x00U, 0x00U, 0x40U, 0x08U, 0x83U, 0x12U, 0x3FU, 0x9CU, 0xACU, 0x08U, 0xC0U, 0x95U, 0x16U, 0x87U, 0xBFU, 0x41U, 0x89U, 0x37U, 0x40U, 0x23U, 0x64U, 0x5AU, 0x40U, 0x74U, 0xBCU, 0x6AU, 0x42U, 0x64U, 0x00U, 0x00U, 0xF8U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x40U, 0x35U, 0x4FU, 0xDFU, 0x3FU, 0x9CU, 0xACU, 0x08U, 0xC0U, 0x95U, 0x16U, 0x87U, 0xBFU, 0x41U, 0x89U, 0x37U, 0x40U, 0x23U, 0x64U, 0x5AU, 0x40U, 0x74U, 0xBCU, 0x6AU, 0x42U, 0x64U, 0x00U, 0x00U, 0xF8U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0xC2U, 0x3CU, 0x44U, 0x9BU, 0xA6U, 0x00U, 0x00U, 0x00U, 0x00U, 0x40U, 0xA3U, 0x7CU, 0xEEU, 0x40U, 0xA8U, 0x62U, 0x4EU, 0xC0U, 0xAEU, 0xA7U, 0xF0U, 0x3FU, 0x58U, 0x51U, 0xECU, 0x3EU, 0xDFU, 0xBEU, 0x77U, 0x40U, 0x15U, 0x81U, 0x06U, 0x42U, 0x28U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0xC0U, 0x90U, 0x18U, 0x93U, 0x3FU, 0xFCU, 0x28U, 0xF6U, 0xC0U, 0x84U, 0xD4U, 0xFEU, 0x3FU, 0xD2U, 0x6EU, 0x98U, 0x3DU, 0x79U, 0xDBU, 0x23U, 0x3FU, 0xBFU, 0x1AU, 0xA0U, 0x42U, 0x18U, 0x00U, 0x00U, 0xF8U, 0x00U, 0x00U, 0x00U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x01U, 0x3EU, 0x3BU, 0xC4U, 0x9BU, 0xA6U, 0x00U, 0x00U, 0x00U, 0x00U, 0x40U, 0x6DU, 0x3FU, 0x7DU, 0x3FU, 0xCDU, 0x0EU, 0x56U, 0x40U, 0x3CU, 0xBCU, 0x6AU, 0xC0U, 0xA8U, 0x00U, 0x00U, 0x3FU, 0x74U, 0x7AU, 0xE1U, 0xC0U, 0x45U, 0x4FU, 0xDFU, 0x42U, 0x84U, 0x00U, 0x00U, 0xE0U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x40U, 0x28U, 0x41U, 0x89U, 0x3FU, 0xE8U, 0x31U, 0x27U, 0xC0U, 0x51U, 0x89U, 0x37U, 0xC0U, 0x82U, 0x2DU, 0x0EU, 0xBEU, 0x83U, 0x12U, 0x6FU, 0x40U, 0x96U, 0x1CU, 0xACU, 0x42U, 0x5CU, 0x00U, 0x00U, 0x08U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x00U
};
