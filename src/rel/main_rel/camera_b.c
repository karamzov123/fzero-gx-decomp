/* Built with -fp_contract off (TU-wide build setting, MWCC's default; SMB1's game code from the same engine builds this way). */
#include "game/main_rel/car_types.h"
#include "game/driver.h"
#include "types.h"
#include "game/pad_state.h"
#include "rel/main_rel/camera_view.h"
#include "dol/mathutil.h"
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



typedef struct {
u8 pad_0[0x8];
f32 unk_8;
u8 pad_C[0x6C];
s16 unk_78;
u8 pad_7A[0x12];
Vec3 unk_8C;
Vec3 unk_98;
s16 unk_A4;
u8 pad_A6[0x13E];
Vec3 unk_1E4;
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
    Vec3 unk_10;
    u8 pad_1C[0xC];
    Vec3 unk_28;
    f32 unk_34[3][4];
    u8 pad_64[0x14];
    s16 unk_78;
    u8 pad_7A[0x12];
    Vec3 unk_8C;
    Vec3 unk_98;
    s16 unk_A4;
    u8 pad_A6[0x14A];
    f32 unk_1F0;
    f32 unk_1F4;
    u8 pad_1F8[0x2];
    s16 unk_1FA;
} fn_1_AFC8_Camera;







extern void *fn_1_868C0(s8 index);
extern s8 fn_1_A5DC4(void);
extern f32 camera_update_clearance_lerp(void *arg0);
extern s32 fn_1_F2F34(void);
#ifdef __MWERKS__
extern void mathutil_mtxA_rotate_x(s16);
#else
extern void mathutil_mtxA_rotate_x(s32);
#endif
extern u8 fn_1_FA4C0(void);
extern void fn_1_862D4(s32, void *);
extern void fn_1_8636C(int index, void *arg);
extern void fn_1_8A0C(s16 index);
extern void camera_get_view_preset(fn_1_8B10_CameraObject *camera, CameraOutput *output);
extern void fn_8006F038(fn_1_90E0_Vec3 *arg0, fn_1_90E0_Vec3 *arg1, s16 arg2);
#ifdef __MWERKS__
extern u16 fn_1_86678(int index);
#else
extern u8 fn_1_86678(int index);
#endif
extern u8 pad_get_port_map(u32 arg0);
extern void *fn_1_86254(int index);
extern void *fn_1_8627C(s32 index);
extern f32 fn_1_8652C(int index);
extern u32 fn_1_864E8(int index);
extern void camera_update_mode_state(void *);
extern void camera_handle_view_input(ABACObject *arg0);
extern s32 camera_get_state(void);
extern void camera_get_position_delta(u32 index, camera_get_position_delta_Vec3 *out);
extern u32 fn_1_8677C(u32 arg0);
extern f32 fn_1_8655C(int index);
extern f32 camera_get_target_orientation(camera_get_target_orientation_CameraObject *camera);
extern s16 fn_1_8683C(int index);
extern void fn_1_869E0(int index, u32 *out);
extern f32 fn_1_86574(int index);
extern s16 fn_1_7B054(void);
#ifdef __MWERKS__
extern void fn_1_FA450(s32 value);
#else
extern void fn_1_FA450(u8 value);
#endif
extern void camera_update_spring_offset(LiveCamera_fn_1_B4D4 *camera);
extern void camera_reset_transition(camera_reset_transition_Camera *);
extern void camera_update_transition(camera_update_transition_Camera *);
extern u16 fn_1_8664C(int index);
extern void fn_1_A8EB0(int arg0, int arg1);
extern void fn_1_A8E78(const char *arg);
extern f32 get_aspect_ratio(void);
extern void fn_1_862A8(int,void *);
extern void frustum_set_camera(void *,void *,f32,f32,f32,f32);
extern void frustum_get(u8 *data);
extern void fn_80008C20(void *,void *,void *);
extern void fn_8006E2B0(void *,void *);
extern void fn_8006EE70(void *,void *);
extern f32 fn_8006EFB4(void *, f32, void *);
extern void mathutil_mtxA_rotate_y(s32);
extern void fn_80008DB4(void *first, f32 amount, void *second, void *out);
extern void lbl_8006D5A4(void *,void *,void *,f32);
extern s32 fn_80007D58(f32 *arg0);
extern s32 fn_80007CDC(f32 *arg0);
extern void fn_8006EDBC(void *,void *,s16 *,s16 *);
#ifdef __MWERKS__
extern void lbl_8006D1BC(s16,f32 *,f32 *);
#else
extern void lbl_8006D1BC(s32,f32 *,f32 *);
#endif
extern void lbl_8006D8E4(f32,f32);
extern void mathutil_mtxA_rotate_x_s_c(f32,f32);
extern s32 lbl_8006D24C(f32,f32);
extern void fn_8006F1F0(void *,void *,void *);
extern void fn_8006F4E0(s16 *arg0);
extern int fn_1_20A5C(void *, void *);
extern u32 fn_1_15578(void *, void *, void *, void *, u32, void *, u32, void *, void *, void *);
extern s16 camera_get_entry_field_0xa8(u32 index);
extern void camera_set_entry_field_0xa8(u8 index, s16 value);
extern s16 camera_get_entry_field_0xa4(u32 index);
extern void fn_1_715C(u8 index, s16 value);
#ifdef __MWERKS__
extern s32 fn_1_40BB4(void);
#else
extern u8 fn_1_40BB4(void);
#endif
#ifdef __MWERKS__
extern void fn_1_8658C(u8 index, camera_get_position_delta_Vec3 *out);
#else
extern void fn_1_8658C(s32 index, camera_get_position_delta_Vec3 *out);
#endif
extern void camera_load_transition_preset(void *camera);
extern void camera_blend_transition_preset(fn_1_AFC8_Camera *cam);
extern void fn_1_863E4(int index, void *arg);
#include "mathutil_data.h"
#include "game/scene_work.h"
extern u32 lbl_1_bss_F5C;
extern void fn_1_8840(void);
extern s8 fn_1_86634(s32 index);




void camera_get_view_preset(fn_1_8B10_CameraObject *camera, CameraOutput *output) {
    Car *target;
    Driver *driver;

    target = ((Car *)fn_1_868C0(camera->kind));
    if (camera->index == 0 && target != 0 && (driver = target->drivers[0]) != 0) {
        output->x0 = 0.3f + driver->seat.y;
        output->y0 = driver->seat.z;
        output->flags0 = 0;
        output->x1 = 0.3f + driver->seat.y;
        output->y1 = driver->seat.z;
        output->flags1 = 0;
        output->x2 = 0.3f + driver->seat.y;
        output->y2 = driver->seat.z;
        output->flags2 = 0x1AAA;
    } else {
        output->x0 = lbl_1_data_36EC[camera->index].view[0].x;
        output->y0 = lbl_1_data_36EC[camera->index].view[0].y;
        output->flags0 = lbl_1_data_36EC[camera->index].view[0].pitch;
        output->x1 = lbl_1_data_36EC[camera->index].view[1].x;
        output->y1 = lbl_1_data_36EC[camera->index].view[1].y;
        output->flags1 = lbl_1_data_36EC[camera->index].view[1].pitch;
        output->x2 = lbl_1_data_36EC[camera->index].view[2].x;
        output->y2 = lbl_1_data_36EC[camera->index].view[2].y;
        output->flags2 = lbl_1_data_36EC[camera->index].view[2].pitch;

        if (fn_1_A5DC4() != 0) {
            f32 adjust;
            switch (camera->index) {
            case 1:
                adjust = 0.3f;
                break;
            case 2:
                adjust = 1.1f;
                break;
            case 3:
                adjust = 1.1f;
                break;
            default:
                adjust = 0.3f;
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
#include "psvec_set_xyz.h"
#ifndef GAME_MAIN_REL_CAR_TYPES_H
#define GAME_MAIN_REL_CAR_TYPES_H

#ifndef GAME_VEC3_H
#define GAME_VEC3_H

#endif  // GAME_VEC3_H

#endif  // GAME_MAIN_REL_CAR_TYPES_H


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


/* translate the locked-cache matrix A */

/* look point: matrix A applied to (0, 0, -10) */
#define camera_update_look(cam) { \
    mathutil_mtxA_point_z(-10.0f, (Vec3 *)&cam->look); \
}

void camera_reset_view(fn_1_8D08_Camera *cam, f32 arg1) {
    Sig_fn_1_8B10_CameraOutput out;
    f32 mtx[3][4];
    fn_1_8D08_Vec pos;

    cam->unk_A8 = 0;
    cam->mode = 1;
    if ((u32)fn_1_58C4() == 1 && (s32)fn_1_F2F34() == 0) {
        cam->mode = fn_1_FA4C0();
    }
    cam->prevMode = cam->mode;
    camera_get_view_preset( (fn_1_8B10_CameraObject *)((Sig_fn_1_8B10_fn_1_8B10_CameraObject *)cam), (CameraOutput *)(Sig_fn_1_8B10_CameraOutput *)(&out));
    fn_1_862D4(cam->index, &pos);
    fn_1_8636C(cam->index, cam->mtx);
    lbl_8006DC6C(cam->mtx);
    mathutil_mtxA_set_translate((Vec3 *)&pos);
    {
        fn_1_8D08_Vec up = {0.0f, 1.0f, 0.0f};
        lbl_8006E1C0((void *)&up, (void *)&cam->unk_64);
    }
    {
        fn_1_8D08_Vec target = {0.0f, 0.0f, 0.0f};
        target.y = out.x0;
        target.z = out.y0;
        cam->target = target;
    }
    cam->angle = out.flags0;
    cam->unk_08 = 55.0f;
    cam->unk_0C = arg1;
    cam->unk_84 = 0.0f;
    cam->unk_78 = 0;
    cam->unk_7C = 0.0f;
    cam->unk_80 = 0.0f;
    cam->unk_88 = 0;
    lbl_8006DC6C(cam->mtx);
    mathutil_mtxA_set_translate(&pos);
    lbl_8006E1B0( (void *)((Fn183D28Vec3 *)&cam->target), (void *)((Fn183D28Vec3 *)&cam->pos));
    lbl_8006DC6C(cam->mtx);
    mathutil_mtxA_set_translate(&cam->pos);
    mathutil_mtxA_rotate_x(cam->angle);
    camera_update_look(cam);
    cam->unk_1E4 = cam->pos;
    cam->unk_1F0 = 0.0f;
    cam->unk_1F4 = 0.0f;
    cam->unk_1FA = 0;
    cam->unk_1F8 = -1;
    {
        fn_1_8D08_Vec forward = {0.0f, 0.0f, -1.0f};
        cam->unk_98 = forward;
    }
    {
        fn_1_8D08_Vec pos2;
        fn_1_862D4(cam->index, &pos2);
        fn_1_8636C(cam->index, mtx);
        lbl_8006DC6C(mtx);
        mathutil_mtxA_set_translate(&pos2);
    }
    cam->lerp = camera_update_clearance_lerp( (void *)(fn_1_8D08_Camera *)(cam));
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
        lbl_8006DC6C(cam->mtx);
        mathutil_mtxA_set_translate(&pos);
        lbl_8006E1B0( (void *)((Fn183D28Vec3 *)&cam->target), (void *)((Fn183D28Vec3 *)&cam->pos));
        lbl_8006DC6C(cam->mtx);
        mathutil_mtxA_set_translate(&cam->pos);
        mathutil_mtxA_rotate_x(cam->angle);
        camera_update_look(cam);
    }
    fn_1_8A0C(((s32)fn_1_5910()));
}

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

/* camera.c .data before GameCameraExec's jump table, in retail order */
u8 lbl_1_data_3678[0xC] = {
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
/* the table of camera_get_view_preset */
CameraViewSet lbl_1_data_36EC[6] = {
    {{{1.5f, 0.0f, -212}, {1.5f, 0.0f, -212}, {1.5f, 0.0f, 6826}}},
    {{{2.94f, 7.19f, -2065}, {4.0f, 5.0f, -1536}, {3.24f, 8.92f, 2304}}},
    {{{7.6f, 12.3f, -3584}, {8.8f, 5.9f, -4352}, {4.1f, 9.0f, 4096}}},
#if VERSION == VERSION_JPN
    {{{13.01f, 14.69f, -4600}, {13.01f, 14.69f, -4600}, {8.5f, 21.0f, 4864}}},
#else
    {{{12.5f, 14.69f, -4600}, {12.5f, 14.69f, -4600}, {8.5f, 21.0f, 4864}}},
#endif
    {{{1.5f, 6.0f, -802}, {1.8f, 4.3f, 102}, {2.3f, 7.0f, 4357}}},
    {{{6.0f, 10.0f, -2823}, {6.0f, 10.3f, -760}, {4.57f, 15.07f, 4357}}},
};
/* the table of GameCameraExec */
static u32 lbl_1_data_37C4[0x60] = {
    0x3F000000, 0x3FC00000, 0x40A00000, 0x3F000000, 0x3FC00000, 0x0, 0x20000000, 0x0,
    0xBF000000, 0x3FC00000, 0x40A00000, 0xBF000000, 0x3FC00000, 0x0, 0xE0000000, 0x0,  /* fzgx-allow: A1 retail data: the s16 angle pair -0x2000, 0 */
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

/* case 3's camera object */
#define OBJ90 ((camera_get_target_orientation_CameraObject *)v3)
static inline int bad90(f32 x) {
return (*(u32 *)&x & 0x7F800000) == 0x7F800000;
}
#define CLAMPV90(v, lo, hi) ((v) < (lo) ? (lo) : ((v) > (hi) ? (hi) : (v)))
static inline f32 scale_clamp90(f32 v, f32 k, f32 lo, f32 hi) { return CLAMPV90(v * k, lo, hi); }
/* Courses 0x21 and 0x57 use the special side offsets. */
static inline s32 special_course90(void) {
s16 c = fn_1_7B054();
return c == 0x21 || c == 0x57;
}
static inline f64 rate_clamp90(f64 v) { f32 lo = 0.01f; return CLAMPV90(v, lo, 0.05); }
/* eased approach rate: shrinks as `cur` nears 3.0, clamped to [0.08, hi] */
#define RATE90(cur) (0.2 - 0.04 * (f32)(3.0f - (cur)))
#define CLAMP90(cur, hi) ((RATE90(cur) < 0.08) ? 0.08 : (RATE90(cur) > (hi)) ? (hi) : RATE90(cur))
/* speed-dependent fov blend rate, clamped to [0.01, 0.05] */
#define FOVRATE90(speed) (0.05 - 4e-5f * (speed))
/* The four vec_set_xyz calls in the NaN reset block at the end: F-Zero AX (disc GFZJ8P Rev C, main.dol, 80069720) has all its values in
 * registers before the first store of each vector, as the setter does; where it stores members one by one, earlier in
 * the function, each store follows its own load. With plain stores 30 rows differ here, all register numbers of the
 * constants. */
void GameCameraExec(struct fn_1_90E0_Arg0 *arg0) {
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
f32 x;
f32 y;
f32 fovAdd;
f32 fov;
f32 k;
f32 fovt;
f32 side;
u32 t8;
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
switch (pad_get_port_map(v0) & 0xFF) {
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
camera_update_mode_state(arg0);
switch (arg0->unk_A8) {
case 0: {
arg0->unk_1E0 = 0;
camera_handle_view_input((ABACObject *)arg0);
camera_get_view_preset((fn_1_8B10_CameraObject *)arg0, (CameraOutput *)&loc_110);
fovt = CLAMPV90(t7, 0.0f, 1500.0f);
if (bad90(fovt)) fovt = 0.0f;
fovt /= 1500.0f;
fovAdd = 53.0f * (f32)(fovt * fovt);
x = loc_110.x0 + (fovt * (loc_110.x1 - loc_110.x0));
y = loc_110.y0 + (fovt * (loc_110.y1 - loc_110.y0));
angle = loc_110.a0 + (fovt * (loc_110.a1 - loc_110.a0));
if ((s8)camera_get_state() == 1) fovAdd /= 3.0f;
fov = 55.0f + fovAdd;
if (arg0->unk_A4 == 3) {
fov = 55.0f;
x = loc_110.x0;
y = loc_110.y0;
angle = loc_110.a0;
}
if (arg0->unk_A4 < 5) {
camera_update_clearance_lerp(arg0);
x += (arg0->unk_70 * (loc_110.x2 - x));
y += (arg0->unk_70 * (loc_110.y2 - y));
angle = angle + (arg0->unk_70 * (loc_110.a2 - angle)) / 2.0;
}
k = rate_clamp90(FOVRATE90(t7));
if (t8 & 0x400040) {
arg0->unk_74 = scale_clamp90(arg0->unk_8, 1.35f, 80.0f, 108.0f);
if ((s8)camera_get_state() == 1)
arg0->unk_74 = scale_clamp90(arg0->unk_8, 1.2f, arg0->unk_8, 90.0f);
} else if ((t8 & 0x20) && arg0->unk_A4 != 3) {
if (arg0->unk_88 < 20) arg0->unk_88++;
if (arg0->unk_88 > 10) {
if (arg0->unk_84 < t7)
arg0->unk_8 = ((arg0->unk_8) + (f32)((0.2f) * ((arg0->unk_74) - (arg0->unk_8))));
else
arg0->unk_8 = ((f32)((arg0->unk_8) + ((fov) - (arg0->unk_8)) * (0.01)));
arg0->unk_84 = t7;
} else {
if (arg0->unk_A4 == 2)
arg0->unk_8 = ((arg0->unk_8) + (f32)((0.05f) * ((80.0f) - (arg0->unk_8))));
else
arg0->unk_8 = ((arg0->unk_8) + (f32)((0.1f) * ((80.0f) - (arg0->unk_8))));
if ((s8)camera_get_state() == 1)
arg0->unk_8 = ((arg0->unk_8) + (f32)((0.1f) * ((fov) - (arg0->unk_8))));
}
} else {
if (arg0->unk_88 > 0) arg0->unk_88--;
if (arg0->unk_88 > 10) {
if (arg0->unk_84 < t7)
arg0->unk_8 = ((arg0->unk_8) + (f32)((0.2f) * ((arg0->unk_74) - (arg0->unk_8))));
else
arg0->unk_8 = ((f32)((arg0->unk_8) + ((fov) - (arg0->unk_8)) * (0.01)));
arg0->unk_84 = t7;
} else
arg0->unk_8 = ((arg0->unk_8) + ((k) * ((fov) - arg0->unk_8)));
}
arg0->unk_8C.y = ((f32)((arg0->unk_8C.y) + ((x) - (arg0->unk_8C.y)) * (0.15)));
arg0->unk_8C.z = ((f32)((arg0->unk_8C.z) + ((y) - (arg0->unk_8C.z)) * (0.15)));
arg0->unk_6 = arg0->unk_6 + 0.15 * (angle - arg0->unk_6);
camera_get_position_delta((u8)arg0->unk_2, (camera_get_position_delta_Vec3 *)&loc_B0);
if (!v1 && (s32)fn_1_8677C(arg0->unk_2) == 1 && arg0->unk_A4 != 0 && !(t8 & 0x100)) {
fn_80008C20(&arg0->unk_10, &arg0->unk_64, &loc_B0);
lbl_8006DB74(&loc_E0);
} else if ((t8 & 2) && arg0->unk_A4 != 0 && 0.0f == t3->unk_1C8) {
lbl_8006DC6C(&loc_134);
fn_8006E2B0(&loc_B0, &loc_B0);
fn_8006EE70(&loc_B0, &loc_28);
if (loc_28[0] > -0x100) loc_28[0] = -0x100;
if (loc_28[0] < -0x500) loc_28[0] = -0x500;
if (loc_28[1] > 100) loc_28[1] = 100;
if (loc_28[1] < -100) loc_28[1] = -100;
lbl_8006DAEC();
fn_8006EFB4(&loc_28, 1.0f, &loc_B0);
lbl_8006DB30();
lbl_8006E1C0(&loc_B0, &loc_B0);
fn_80008C20(&arg0->unk_10, &arg0->unk_64, &loc_B0);
lbl_8006DB74(&loc_E0);
} else {
lbl_8006DD14(&loc_134, &loc_E0);
}
lbl_8006DBAC((V90 *)&loc_E0);
mathutil_mtxA_rotate_y((s32)(182.04445f * (s16)(s32)(0.4f * t3->unk_4D8)));
lbl_8006DB74(&loc_E0);
k = (((f32)(t7 / 5000.0f)) < 0.05) ? 0.05 : ((f32)(t7 / 5000.0f)) > (0.12) ? (0.12) : ((f32)(t7 / 5000.0f));
k *= fn_1_8655C(arg0->unk_2);
if (arg0->unk_A4 == 2) k *= 1.2;
if (arg0->unk_A4 == 3) k *= 1.4;
if (arg0->unk_A4 == 0) k = 0.2f;
if (v3) {
camera_get_target_orientation((camera_get_target_orientation_CameraObject *)t3);
k = 0.2f;
}
if (fn_1_8683C(arg0->unk_2) == 0)
fn_80008DB4(&arg0->unk_34, k, &loc_E0, &arg0->unk_34);
lbl_8006DC6C(&arg0->unk_34);
mathutil_mtxA_set_translate((Vec3 *)&loc_D4);
lbl_8006E1B0(&arg0->unk_8C, &arg0->unk_10);
mathutil_mtxA_set_translate((Vec3 *)&arg0->unk_10);
mathutil_mtxA_rotate_x(arg0->unk_6);
mathutil_mtxA_point_z(-10.0f, (Vec3 *)&arg0->unk_28);
if (fn_1_8683C(arg0->unk_2) != 0)
fn_1_869E0(arg0->unk_2, (u32 *)&loc_C8);
else {
lbl_8006DC6C(&loc_134);
mathutil_mtxA_set_translate((Vec3 *)&loc_D4);
{ V90 up = {0.0f, 1.0f, 0.0f}; loc_C8 = up; }
lbl_8006E1C0(&loc_C8, &loc_C8);
}
v2 = t8 & 2;
k = 0.1f;
if (v2) k = 0.3f;
k *= fn_1_86574(arg0->unk_2);
if (arg0->unk_A4 == 2) k *= 1.2;
if (arg0->unk_A4 == 3) k *= 1.7;
if (arg0->unk_A4 == 0) k = 0.2f;
lbl_8006D5A4(&arg0->unk_64, &loc_C8, &arg0->unk_64, k);
if (arg0->unk_A4 == 1 || arg0->unk_A4 == 2 || arg0->unk_A4 == 4) {
s32 active = 0;
if (v2) {
if (arg0->unk_78 < 5) arg0->unk_78++;
} else arg0->unk_78 = 0;
if (arg0->unk_78 > 1) active = 1;
if (active) {
if (v3 || special_course90()) {
switch (arg0->unk_A4) {
case 4:
side = 0.5f;
arg0->unk_7C += (-side - arg0->unk_7C) * CLAMP90(arg0->unk_7C, 0.2);
arg0->unk_80 += (side - arg0->unk_80) * CLAMP90(arg0->unk_80, 0.2);
break;
case 1:
side = 1.5f;
arg0->unk_7C += (-side - arg0->unk_7C) * CLAMP90(arg0->unk_7C, 0.1);
arg0->unk_80 += (side - arg0->unk_80) * CLAMP90(arg0->unk_80, 0.1);
break;
case 2:
side = 2.3f;
arg0->unk_7C += (f32)(0.2f * (-side - arg0->unk_7C));
arg0->unk_80 += (f32)(0.2f * (side - arg0->unk_80));
break;
default:
side = 2.3f;
arg0->unk_7C += (f32)(0.2f * (-side - arg0->unk_7C));
arg0->unk_80 += (f32)(0.2f * (side - arg0->unk_80));
break;
}
} else {
switch (arg0->unk_A4) {
case 4:
side = 0.5f;
arg0->unk_7C += (side - arg0->unk_7C) * CLAMP90(arg0->unk_7C, 0.2);
arg0->unk_80 += (side - arg0->unk_80) * CLAMP90(arg0->unk_80, 0.2);
break;
case 1:
side = 1.5f;
arg0->unk_7C += (side - arg0->unk_7C) * CLAMP90(arg0->unk_7C, 0.2);
arg0->unk_80 += (side - arg0->unk_80) * CLAMP90(arg0->unk_80, 0.2);
break;
case 2:
side = 2.3f;
arg0->unk_7C += (f32)(0.2f * (side - arg0->unk_7C));
arg0->unk_80 += (f32)(0.2f * (side - arg0->unk_80));
break;
default:
side = 2.3f;
arg0->unk_7C += (f32)(0.2f * (side - arg0->unk_7C));
arg0->unk_80 += (f32)(0.2f * (side - arg0->unk_80));
break;
}
}
} else {
arg0->unk_7C += (f32)(0.05f * -arg0->unk_7C);
arg0->unk_80 += (f32)(0.05f * -arg0->unk_80);
}
lbl_8006DC6C(&arg0->unk_34);
mathutil_mtxA_set_translate((Vec3 *)&loc_D4);
loc_A4 = arg0->unk_8C;
loc_A4.y -= arg0->unk_7C;
lbl_8006E1B0(&loc_A4, &arg0->unk_10);
fn_8006E250((Vec3f *)&arg0->unk_28, (Vec3f *)&loc_A4);
{ f32 k = 0.7f; loc_A4.y -= (f32)(arg0->unk_80 * k); }
lbl_8006E1B0(&loc_A4, &arg0->unk_28);
}
if ((u32)fn_1_58C4() == 1 && fn_1_F2F34() == 0) fn_1_FA450(arg0->unk_A6);
camera_update_spring_offset((LiveCamera_fn_1_B4D4 *)arg0);
break;
}
case 1: {
u8 *entry;
camera_handle_view_input((ABACObject *)arg0);
entry = ((u8 *)lbl_1_data_37C4);
entry += arg0->unk_A4 * 0x20;
lbl_8006DC6C(&loc_134);
mathutil_mtxA_set_translate((Vec3 *)&loc_D4);
lbl_8006E1B0(entry, &arg0->unk_10);
lbl_8006E1B0(entry + 0xC, &arg0->unk_28);
arg0->unk_8 = ((f32)((arg0->unk_8) + ((55.0) - (arg0->unk_8)) * (0.3)));
break;
case 2:
if (!arg0->unk_1E0) camera_reset_transition((camera_reset_transition_Camera *)arg0);
camera_update_transition((camera_update_transition_Camera *)arg0);
arg0->unk_1E0++;
break;
case 3: {
#define obj3 target_state90
if (150.0 == fn_1_8664C(arg0->unk_2)) {
arg0->unk_1E4 = arg0->unk_10;
arg0->unk_1F0 = 0.0f;
arg0->unk_1F4 = 0.0f;
}
entry = (u8 *)fn_1_86254(arg0->unk_2);
camera_get_view_preset((fn_1_8B10_CameraObject *)arg0, (CameraOutput *)&loc_110);
{
#undef OBJ90
#define OBJ90 ((Sig_camera_get_target_orientation_camera_get_target_orientation_CameraObject *)entry)
{
V90 v = {0.0f, 0.0f, 0.0f};
v.y = loc_110.x0;
v.z = loc_110.y0;
loc_80 = v;
}
lbl_8006DBAC((V90 *)(entry + (size_t)&((Sig_camera_get_target_orientation_camera_get_target_orientation_CameraObject *)0)->unk_594));
lbl_8006E1B0(&loc_80, &loc_BC);
{ V90 up = {0.0f, 1.0f, 0.0f}; loc_C8 = up; }
lbl_8006E1C0(&loc_C8, &loc_C8);
lbl_8006DC6C(&loc_134);
mathutil_mtxA_set_translate((Vec3 *)&loc_D4);
lbl_8006E1B0(&loc_80, &loc_8C);
mathutil_mtxA_set_translate((Vec3 *)&loc_8C);
mathutil_mtxA_rotate_x(loc_110.a0);
mathutil_mtxA_point_z(-10.0f, (Vec3 *)&loc_98);
if ((f32)(u32)(fn_1_8664C(arg0->unk_2) - 20) < 65.0f ) arg0->unk_1F4 -= 0.00023668639f;
else arg0->unk_1F4 += 0.00023668639f;
arg0->unk_1F0 += arg0->unk_1F4;
arg0->unk_1F0 = ((arg0->unk_1F0) < (0.0f) ? (0.0f) : (arg0->unk_1F0) > (1.0f) ? (1.0f) : (arg0->unk_1F0));
lbl_8006D5A4(&arg0->unk_1E4, &loc_BC, &arg0->unk_10, arg0->unk_1F0);
lbl_8006D5A4(&arg0->unk_28, &loc_98, &arg0->unk_28, 0.2f );
lbl_8006D5A4(&arg0->unk_64, &loc_C8, &arg0->unk_64, 0.2f );
lbl_8006DD14((entry + (size_t)&((Sig_camera_get_target_orientation_camera_get_target_orientation_CameraObject *)0)->unk_EC), &arg0->unk_34);
arg0->unk_8 = ((f32)((arg0->unk_8) + ((55.0) - (arg0->unk_8)) * (0.3)));
break;
}
}
}
case 5:
if (!(t3->unk_58C & 0x10))
lbl_8006D5A4(&arg0->unk_28, &loc_D4, &arg0->unk_28, 0.2f );
camera_update_spring_offset((LiveCamera_fn_1_B4D4 *)arg0);
break;
case 6: {
if (arg0->unk_1F8 < 0) {
arg0->unk_1E4 = arg0->unk_10;
arg0->unk_1F0 = 0.0f;
arg0->unk_1F4 = 0.0f;
arg0->unk_1F8 = 120;
}
if (arg0->unk_1F8) arg0->unk_1F8--;
t3 = fn_1_86254(arg0->unk_2);
lbl_8006DC6C(&loc_134);
mathutil_mtxA_set_translate((Vec3 *)&loc_D4);
{ V90 up = {0.0f, 1.0f, 0.0f}; loc_C8 = up; }
lbl_8006E1C0(&loc_C8, &loc_C8);
arg0->unk_A4 = 5;
camera_get_view_preset((fn_1_8B10_CameraObject *)arg0, (CameraOutput *)&loc_110);
{
V90 v = {0.0f, 0.0f, 0.0f};
v.y = loc_110.x0;
v.z = loc_110.y0;
loc_68 = v;
}
fn_80008C20(&loc_D4, &loc_C8, &t4->unk_50);
if (!(t4->unk_7C & 0x1000000))
lbl_8006E0B4(-t4->unk_108, 0.0f , 0.0f );
lbl_8006E1B0(&loc_68, &loc_BC);
lbl_8006DC6C(&loc_134);
mathutil_mtxA_set_translate((Vec3 *)&loc_D4);
{ V90 up = {0.0f, 3.0f, 0.0f}; loc_68 = up; }
lbl_8006E1B0(&loc_68, &loc_74);
if ((f32)(u32)arg0->unk_1F8 < 60.0f ) arg0->unk_1F4 -= 0.00027777778f;
else arg0->unk_1F4 += 0.00027777778f;
arg0->unk_1F0 += arg0->unk_1F4;
arg0->unk_1F0 = ((arg0->unk_1F0) < (0.0f) ? (0.0f) : (arg0->unk_1F0) > (1.0f) ? (1.0f) : (arg0->unk_1F0));
if (arg0->unk_1F8 == 0) arg0->unk_1F0 = 1.0f;
lbl_8006D5A4(&arg0->unk_1E4, &loc_BC, &arg0->unk_10, arg0->unk_1F0);
lbl_8006D5A4(&arg0->unk_28, &loc_74, &arg0->unk_28, 0.2f );
lbl_8006D5A4(&arg0->unk_64, &loc_C8, &arg0->unk_64, 0.2f );
lbl_8006DD14(&t3->unk_EC, &arg0->unk_34);
arg0->unk_8 = ((f32)((arg0->unk_8) + ((55.0) - (arg0->unk_8)) * (0.3)));
camera_update_spring_offset((LiveCamera_fn_1_B4D4 *)arg0);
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
vec_set_xyz(&arg0->unk_10, 0.0f , 2.94f , 7.19 + (f32)(5.0f *arg0->unk_2));
vec_set_xyz(&arg0->unk_1C, 0.0f , 2.94f , 7.19 + (f32)(5.0f *arg0->unk_2));
vec_set_xyz(&arg0->unk_28, 0.0f , 1.0f , 5.0f *arg0->unk_2);
vec_set_xyz(&arg0->unk_64, 0.0f, 1.0f, 0.0f);
arg0->unk_8 = 55.0f;
arg0->unk_C = get_aspect_ratio();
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
frustum_set_camera(&arg0->unk_10, &loc_30, arg0->unk_8, arg0->unk_C, 0.0f , 0.0f );
frustum_get((u8 *)arg0 + 0x15C);
lbl_8006DB30();
}

static u8 lbl_1_data_39D4[0x58] = {
    0x50U, 0x45U, 0x52U, 0x53U, 0x3AU, 0x25U, 0x33U, 0x2EU, 0x31U, 0x66U, 0x0AU, 0x00U, 0x79U, 0x3AU, 0x25U, 0x36U,
    0x2EU, 0x32U, 0x66U, 0x20U, 0x79U, 0x5FU, 0x6FU, 0x66U, 0x73U, 0x3AU, 0x25U, 0x36U, 0x2EU, 0x32U, 0x66U, 0x0AU,
    0x7AU, 0x3AU, 0x25U, 0x36U, 0x2EU, 0x32U, 0x66U, 0x20U, 0x7AU, 0x5FU, 0x6FU, 0x66U, 0x73U, 0x3AU, 0x25U, 0x36U,
    0x2EU, 0x32U, 0x66U, 0x0AU, 0x00U, 0x00U, 0x00U, 0x00U, 0x70U, 0x69U, 0x74U, 0x63U, 0x68U, 0x3AU, 0x25U, 0x30U,
    0x34U, 0x68U, 0x78U, 0x20U, 0x70U, 0x69U, 0x74U, 0x63U, 0x68U, 0x5FU, 0x6FU, 0x66U, 0x73U, 0x3AU, 0x25U, 0x30U,
    0x34U, 0x68U, 0x78U, 0x0AU, 0x00U, 0x00U, 0x00U, 0x00U
};

TransitionPreset lbl_1_data_3A2C[5] = {
    {57, 0.01f, {0, {-2.341f, 0.694f, -4.335f}, {8.533f, 1.024f, 14.523f}, 35.0f, 0}, {0, {-3.513f, 2.371f, -3.625f}, {11.141f, -4.845f, 11.095f}, 41.0f, 0}, 2},
    {82, 0.043f, {0, {1.79f, 0.731f, -3.236f}, {-0.028f, 1.011f, 0.12f}, 75.0f, -6144}, {0, {1.971f, 4.075f, 2.274f}, {-1.087f, -1.77f, -0.117f}, 47.0f, 0}, 3},
    {47, 0.01f, {0, {-7.889f, 1.998f, -6.905f}, {3.096f, 1.195f, 2.176f}, 96.0f, -8192}, {0, {-3.131f, 0.747f, -2.232f}, {3.096f, 1.195f, 2.176f}, 61.0f, 4096}, 3},
    {48, 0.079f, {0, {6.808f, 10.837f, -12.734f}, {-1.771f, 0.822f, -0.011f}, 49.0f, -10240}, {0, {2.098f, 0.294f, 3.707f}, {0.305f, 0.852f, 0.384f}, 69.0f, 0}, 2},
    {500, 0.013f, {0, {-2.243f, 2.682f, 53.967f}, {1.904f, -5.061f, -3.885f}, 55.0f, -2048}, {0, {-2.307f, 5.393f, -40.837f}, {0.123f, 0.406f, 1.485f}, 80.0f, 2048}, 2},
};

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


f32 camera_update_clearance_lerp(void *arg0) {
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
    f32 cur;
    f64 scaled;

    lbl_8006DAEC();
    ent = fn_1_8627C(self->id);
    if (ent == 0) {
        return 0.0f;
    }
    flag = ((ent->flags >> 24) & 1);
    fn_1_862D4(self->id, &pos);
    fn_1_8636C(self->id, &big);
    lbl_8006DC6C(&big);

    mathutil_mtxA_set_translate(&pos);

    v3c.x = 0.0f;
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

    res = CLAMPV90(1.2 + v30.y, 0.0, 3.0);
    res = res / 3.0;
    if (flag) {
        res = 0.3f;
    }
    cur = self->fov;
    scaled = 0.08 * (res - cur);
    self->fov = (cur + scaled);
    lbl_8006DB30();
    return res;
}

extern s16 camera_get_entry_field_0xa8(u32);
extern u32 fn_1_864E8(int);
extern void camera_set_entry_field_0xa8(u8, s16);
extern u16 fn_1_8664C(int);


typedef struct fn_1_AA54_Obj {
    u8 pad_00[2];
    s16 unk_02;
} fn_1_AA54_Obj;

void camera_update_mode_state(void *arg0) {
    fn_1_AA54_Obj *obj = (fn_1_AA54_Obj *)arg0;
    s16 temp_r28;
    u16 temp_r31;
    u8 temp_r3;

    temp_r31 = fn_1_86678(obj->unk_02);
    temp_r3 = fn_1_86634(obj->unk_02);
    temp_r28 = camera_get_entry_field_0xa8(temp_r3);
    if ((lbl_1_bss_960 != 9) && (fn_1_864E8(obj->unk_02) & 0x10000)) {
        camera_set_entry_field_0xa8(temp_r3, 2);
        return;
    }
    if (!(fn_1_864E8(obj->unk_02) & 1)) {
        if (fn_1_864E8(obj->unk_02) & 0x800) {
            camera_set_entry_field_0xa8(temp_r3, 5);
            return;
        }
        if (fn_1_864E8(obj->unk_02) & 0x80) {
            return;
        }
    }
    if (150.0 == fn_1_8664C(obj->unk_02)) {
        camera_set_entry_field_0xa8(temp_r3, 3);
        return;
    }
    if (fn_1_8664C(obj->unk_02) == 0x14) {
        camera_set_entry_field_0xa8(temp_r3, 0);
        return;
    }
    if ((s8) temp_r31 >= 0) {
        camera_set_entry_field_0xa8(temp_r3, temp_r28);
    }
}

#include "game/pad.h"
extern GamePad lbl_1_bss_9F8[4];

extern s8 fn_1_86634(s32 index);

extern s8 fn_1_86634(s32 index);

void camera_handle_view_input(ABACObject *arg0) {
    u16 controller;
    ABACState *state;
    s16 value;
    s8 camera;

    state = fn_1_86254(arg0->unk_2);
    if (fn_1_F2F34()) {
        controller = 0;
        camera = 0;
        value = camera_get_entry_field_0xa4(0);
    } else {
        controller = fn_1_86678(arg0->unk_2);
        camera = fn_1_86634(arg0->unk_2);
        value = camera_get_entry_field_0xa4((u8)camera);
    }
    if (state->unk_214 > 1) {
        fn_1_715C(camera, 5);
    } else if (1 == state->unk_214) {
        fn_1_715C(camera, arg0->unk_A6);
    } else if (fn_1_864E8(arg0->unk_2) & 0x80) {
        fn_1_715C(camera, 5);
    } else {
        arg0->unk_A6 = value;
        if ((s8)controller != -1 && lbl_1_bss_960 != 10 && !fn_1_40BB4()) {
            if (fn_1_F2F34()) {
                if (PAD_BIT(lbl_1_bss_9F8[(s8)controller].repeat.buttons, 2) ||
                    PAD_BIT(lbl_1_bss_9F8[(s8)controller].repeat.analog, 2)) {
                    value++;
                }
                if (PAD_BIT(lbl_1_bss_9F8[(s8)controller].repeat.buttons, 3) ||
                    PAD_BIT(lbl_1_bss_9F8[(s8)controller].repeat.analog, 3)) {
                    value--;
                }
            } else {
                if (FLAG_BIT(lbl_1_bss_CC0[(s8)controller], 1)) {
                    value++;
                }
                if (FLAG_BIT(lbl_1_bss_CC0[(s8)controller], 0)) {
                    value--;
                }
            }
            if (value <= 0) value = 0;
            if (arg0->unk_A8 == 1) {
                if ((u32)value >= 12) value = 11;
            } else {
                if ((u32)value >= 4) value = 3;
            }
            fn_1_715C(camera, value);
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
    camera_load_transition_preset(camera);
}



// Advances the camera's transition state and updates its active view.
void camera_update_transition(camera_update_transition_Camera *camera) {
    if (camera->unk_78 == 0) {
        camera->unk_A4++;
        if (camera->unk_A4 >= camera_transition_count) {
            camera->unk_A4 = 0;
        }
        camera_load_transition_preset( (fn_1_AEB8_Camera *)(camera_update_transition_Camera *)(camera));
    }

    camera_blend_transition_preset( (fn_1_AFC8_Camera *)(camera_update_transition_Camera *)(camera));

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




void camera_load_transition_preset(void *raw_camera) {
    fn_1_AEB8_Camera *camera = (fn_1_AEB8_Camera *)raw_camera;
TransitionPreset *preset;
TransitionKey config;
Vec3 position;
s32 index = camera->unk_A4;
if (lbl_1_bss_960 == 14) {
camera_transition_count = 14;
preset = &lbl_1_data_3BD0[index];
} else {
camera_transition_count = 5;
preset = &lbl_1_data_3A2C[index];
}
config = preset->from;
position = config.position;
camera->unk_1E4 = position;
camera->unk_1F0 = 0.0f;
camera->unk_1F4 = 0.0f;
camera->unk_78 = CAMERA_B_UNPACK(preset->frames);
camera->unk_8C = config.position;
camera->unk_98 = config.target;
camera->unk_1FA = config.roll;
camera->unk_8 = config.value;
camera->unk_1FA = config.roll;
}

extern s32 fn_80008E30(u32);
#if VERSION == VERSION_PAL
#define CAMERA_B_UNPACK(x) fn_80008E30(x)
#else
#define CAMERA_B_UNPACK(x) (x)
#endif

extern s8 fn_1_86634(s32 index);

extern s8 fn_1_86634(s32 index);

#include "dolphin/hw_regs.h"

/* While cam->unk_78 (counted down by camera_update_transition) is positive, blends the camera toward the current
 * transition preset (lbl_1_data_3BD0 entry cam->unk_A4 in game mode 14, else lbl_1_data_3A2C): mode 0 from `from`
 * to `to` by the elapsed fraction, mode 3 by the eased value unk_1F0 (step unk_1F4), mode 2 by the fixed
 * `fraction` from where the camera is. Then it passes unk_34, car cam->unk_2's orientation (fn_1_863E4) and
 * 0.1 to fn_80008DB4, loads unk_34 into mtxA with the car's position (fn_1_862D4) as translation, and passes
 * unk_8C/unk_10 and unk_98/unk_28 to lbl_8006E1B0. */
/* LOST CODE (docs/LOST_CODE.md): the code that used these numbers and zero vectors is gone. Nothing shows what it
 * did.
 * STRIPPED-FUNCTION STAND-IN, not original code. Retail .rodata holds 0.02, 64.0f, 135.0 and then 24 zero
 * bytes (two vector templates) between camera_update_clearance_lerp's literals and camera_blend_transition_preset's 1.0, and no function of this file
 * reads them. The functions that used them were dead-stripped from the retail link (strip_allow.txt). These two
 * stubs only put the values back; what the originals did is unknown.
 * Measured: two unused initialised vectors in camera_blend_transition_preset leave the same image as camera_b_stripped_vectors. camera_c_update_free_cam has
 * such a pair but uses it, so nothing shows that camera_blend_transition_preset had one. */
static f32 camera_b_stripped_literals(f32 value) {
    value = 0.02 * value;
    value += 64.0f;
    return value < 135.0 ? value : 64.0f;
}

static void camera_b_stripped_vectors(Vec3 *out) {
    Vec3 a = {0.0f, 0.0f, 0.0f};
    Vec3 b = {0.0f, 0.0f, 0.0f};

    out[0] = a;
    out[1] = b;
}

void camera_blend_transition_preset(fn_1_AFC8_Camera *cam) {
    TransitionPreset *preset;
    TransitionKey from;
    TransitionKey to;
    Vec3 pos;
    f32 mtx[3][4];
    f32 t;
    u32 n;
    s32 index;
    f32 step;
    u32 elapsed;

    index = cam->unk_A4;
    if (lbl_1_bss_960 == 14) {
        camera_transition_count = 14;
        preset = &lbl_1_data_3BD0[index];
    } else {
        camera_transition_count = 5;
        preset = &lbl_1_data_3A2C[index];
    }
    from = preset->from;
    to = preset->to;
    if (cam->unk_78 > 0) {
        switch (preset->mode) {
        case 0:
            t = 1.0 - (f32)cam->unk_78 / CAMERA_B_UNPACK(preset->frames);
            lbl_8006D5A4(&from.position, &to.position, &cam->unk_8C, t);
            lbl_8006D5A4(&from.target, &to.target, &cam->unk_98, t);
            cam->unk_8 = from.value + (f32)(t * (to.value - from.value));
            cam->unk_1FA = from.roll + (s16)(t * (to.roll - from.roll));
            break;
        case 3:
            elapsed = cam->unk_78;
            n = CAMERA_B_UNPACK(preset->frames);
            step = 1.0f / (n * n / 4);
            if (elapsed < n / 2.0f) {
                cam->unk_1F4 -= step;
            } else {
                cam->unk_1F4 += step;
            }
            cam->unk_1F0 += cam->unk_1F4;
            cam->unk_1F0 = ((cam->unk_1F0 < (0.0f)) ? (0.0f) : ((cam->unk_1F0 > (1.0f)) ? (1.0f) : cam->unk_1F0));
            t = cam->unk_1F0;
            lbl_8006D5A4(&from.position, &to.position, &cam->unk_8C, t);
            lbl_8006D5A4(&from.target, &to.target, &cam->unk_98, t);
            cam->unk_8 = from.value + (f32)(t * (to.value - from.value));
            cam->unk_1FA = from.roll + (s16)(t * (to.roll - from.roll));
            break;
        case 2:
            lbl_8006D5A4(&cam->unk_8C, &to.position, &cam->unk_8C, preset->fraction);
            lbl_8006D5A4(&cam->unk_98, &to.target, &cam->unk_98, preset->fraction);
            cam->unk_8 += (f32)(preset->fraction * (to.value - cam->unk_8));
            cam->unk_1FA += (s32)(preset->fraction * (to.roll - cam->unk_1FA));
            break;
        }
        fn_1_862D4(cam->unk_2, &pos);
        fn_1_863E4(cam->unk_2, mtx);
        fn_80008DB4(cam->unk_34, 0.1f, mtx, cam->unk_34);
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
        return 1.0f;
    }
    if ((target->unk_7C & 0x01800000) == 0) {
        return 1.0f;
    }

    lbl_801A66CC->scratchVec.x = -lbl_801A6D00->mtxA[0][2];
    lbl_801A66CC->scratchVec.y = -lbl_801A6D00->mtxA[1][2];
    lbl_801A66CC->scratchVec.z = -lbl_801A6D00->mtxA[2][2];
    return lbl_8006D6FC(&lbl_801A66CC->scratchVec, &target->unk_50);
}

void camera_update_spring_offset(LiveCamera_fn_1_B4D4 *camera) {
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
            for (i = 0; i < 3; i++) {
                product_2 = scale2 * (*((camera->offset2.values) + i));
                camera->velocity2.values[i] =
                    ((*((camera->velocity2.values) + i)) - product_2);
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

TransitionPreset lbl_1_data_3BD0[14] __attribute__((aligned(8))) = {
    {523, 0.01f, {0, {0.215f, 3.702f, -107.092f}, {0.057f, 1.755f, 0.48f}, 55.0f, 0}, {0, {0.07f, 6.867f, -9.32f}, {0.05f, -0.314f, 2.314f}, 39.0f, 0}, 3},
    {177, 0.01f, {0, {1.013f, 5.241f, -19.046f}, {0.247f, 0.923f, 2.92f}, 71.0f, 24576}, {0, {-2.916f, 1.193f, -3.099f}, {3.089f, 1.073f, 1.95f}, 75.0f, 4096}, 2},
    {345, 0.029f, {0, {-11.314f, 4.044f, 8.687f}, {3.563f, 1.018f, -2.626f}, 80.0f, 0}, {0, {-3.851f, 7.992f, -1.417f}, {0.71f, -1.73f, 3.707f}, 55.0f, 0}, 3},
    {174, 0.012f, {0, {5.109f, 5.262f, -5.458f}, {0.845f, 0.437f, 2.336f}, 42.0f, 0}, {0, {-4.503f, 1.97f, -4.151f}, {1.644f, 0.061f, 1.493f}, 38.0f, -2048}, 2},
    {174, 0.01f, {0, {-1.399f, 2.157f, -5.131f}, {-0.285f, 1.977f, 1.059f}, 49.0f, 4096}, {0, {-1.399f, 2.157f, -5.131f}, {-0.285f, 1.977f, 1.059f}, 49.0f, 4096}, 0},
    {173, 0.019f, {0, {3.042f, 6.621f, 12.99f}, {0.274f, 0.166f, 3.781f}, 54.9f, -6095}, {0, {-4.379f, 0.363f, 13.027f}, {-0.45f, 2.0f, 3.187f}, 46.9f, -6095}, 2},
    {174, 0.018f, {0, {-4.86f, 5.473f, -12.329f}, {9.453f, -8.119f, 27.99f}, 55.0f, -12288}, {0, {0.638f, 2.55f, -8.823f}, {-4.77f, 6.595f, 31.603f}, 55.0f, 2048}, 2},
    {177, 0.019f, {0, {-10.388f, 6.435f, 8.505f}, {1.297f, -0.952f, 2.291f}, 37.0f, 2048}, {0, {-2.47f, 2.691f, -2.735f}, {2.019f, -0.493f, 1.712f}, 62.0f, 0}, 3},
    {208, 0.025f, {0, {-9.704f, 8.325f, 29.533f}, {0.997f, 1.847f, -0.79f}, 55.0f, 8384}, {0, {3.359f, 1.546f, 15.076f}, {-1.407f, 4.971f, -1.743f}, 55.0f, -4096}, 3},
    {300, 0.03f, {0, {7.615f, 4.833f, 16.661f}, {1.411f, 2.023f, -0.448f}, 55.0f, 0}, {0, {-3.686f, 11.143f, -69.873f}, {-2.16f, 8.372f, 10.775f}, 42.0f, 2048}, 3},
    {200, 0.017f, {0, {-1.381f, 7.294f, 22.1f}, {-0.271f, 2.383f, 4.848f}, 55.0f, 4096}, {0, {2.828f, 1.076f, 11.989f}, {-0.165f, 3.551f, 4.99f}, 75.0f, -6144}, 2},
    {173, 0.013f, {0, {2.133f, 1.224f, -4.659f}, {-0.756f, 2.553f, 3.824f}, 57.0f, -2048}, {0, {2.833f, 1.224f, -4.659f}, {-0.756f, 2.553f, 3.824f}, 57.0f, -2048}, 0},
    {194, 0.012f, {0, {5.109f, 5.262f, -5.458f}, {0.845f, 0.437f, 2.336f}, 42.0f, 0}, {0, {-4.503f, 1.97f, -4.151f}, {1.644f, 0.061f, 1.493f}, 38.0f, -2048}, 2},
    {318, 0.006f, {0, {3.707f, 1.602f, 2.949f}, {-5.25f, 0.955f, -3.083f}, 66.0f, -8192}, {0, {2.629f, 1.814f, -3.274f}, {-4.068f, -0.256f, 4.691f}, 55.0f, 2048}, 3},
};
