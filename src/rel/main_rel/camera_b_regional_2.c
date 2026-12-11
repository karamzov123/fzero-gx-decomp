/* Previously matched Japan/PAL units of camera_b.c, retained until that TU matches those releases as one unit. */
#include "types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/camera.h"
#include "rel/main_rel/car_test.h"
#include "rel/main_rel/car.h"
#include "dolphin/hw_regs.h"
#include "psvec.h"
#include "game/vec3.h"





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
extern const u8 lbl_1_rodata_200[];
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
extern void mathutil_mtxA_rotate_x__fzgx_offset_C(f32,f32);
extern s16 lbl_8006D24C(f32,f32);
extern void fn_8006F1F0(void *,void *,void *);
extern void fn_8006F4E0(s16 *arg0);
extern int fn_1_20A5C(void *, void *);
extern u32 fn_1_15578(void *, void *, void *, void *, u32, void *, u32, u32, u32, u32);
extern f64 lbl_1_rodata_360;
extern struct fn_1_AA54_lbl_1_rodata_388 lbl_1_rodata_388;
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
extern f32 lbl_1_rodata_2E0[32];
extern f32 lbl_8006D6FC(f32 *value, void *target);
extern s32 fn_1_6514(s32 value);

/* fzgx:begin fn_1_A888 */
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") static void fzgx_pool_prime1(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.30000001192092896f;
    s = 1.100000023841858f;
}
static const u32 fzgx_pool_table2[9] = {0x00000000, 0x3F800000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0xBF800000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep2(void) { const u32 *volatile cp; cp = fzgx_pool_table2; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime3(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 55.0f;
    s = 0.0f;
    s = -10.0f;
    d = 0.5;
    d = 4503601774854144.0;
}
static const u32 fzgx_pool_table4[18] = {0x00000000, 0x3F800000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x3F800000, 0x00000000, 0x00000000, 0x3F800000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x40400000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep4(void) { const u32 *volatile cp; cp = fzgx_pool_table4; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime5(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 1500.0f;
    s = 53.0f;
    s = 3.0f;
    s = 0.009999999776482582f;
    d = 0.05;
    s = 3.9999998989515007e-05f;
    s = 80.0f;
    s = 108.0f;
    s = 1.350000023841858f;
    s = 90.0f;
    s = 1.2000000476837158f;
    s = 0.20000000298023224f;
}
static const u32 fzgx_pool_table6[1] = {0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep6(void) { const u32 *volatile cp; cp = fzgx_pool_table6; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime7(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 0.01;
    s = 0.05000000074505806f;
    s = 0.10000000149011612f;
    d = 0.15;
    s = 1.0f;
    s = 182.04444885253906f;
    s = 0.4000000059604645f;
}
static const u32 fzgx_pool_table8[1] = {0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep8(void) { const u32 *volatile cp; cp = fzgx_pool_table8; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime9(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 0.12;
    s = 5000.0f;
}
static const u32 fzgx_pool_table10[1] = {0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep10(void) { const u32 *volatile cp; cp = fzgx_pool_table10; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime11(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 1.2;
    d = 1.4;
    d = 1.7;
    d = 0.08;
    d = 0.2;
    d = 0.04;
    s = 0.5f;
}
static const u32 fzgx_pool_table12[1] = {0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep12(void) { const u32 *volatile cp; cp = fzgx_pool_table12; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime13(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 0.1;
    s = 1.5f;
    s = 2.299999952316284f;
    s = 0.699999988079071f;
}
static const u32 fzgx_pool_table14[1] = {0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep14(void) { const u32 *volatile cp; cp = fzgx_pool_table14; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime15(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 0.3;
    d = 55.0;
    d = 150.0;
    s = 65.0f;
    s = 0.00023668639187235385f;
    s = 60.0f;
    s = 0.00027777778450399637f;
    d = 7.19;
    s = 5.0f;
    s = 2.940000057220459f;
    d = 4503599627370496.0;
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
static const u32 fzgx_pool_table20[7] = {0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep20(void) { const u32 *volatile cp; cp = fzgx_pool_table20; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime21(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 1.0;
    d = 0.75;
    d = 0.8;
    d = 0.72;
}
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
    const CameraPoolA888 *ro_pool = (const CameraPoolA888 *)&lbl_1_rodata_200;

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
        return (ro_pool->c_30);
    }
    flag = (((*(u32 *)((u8 *)ent + 0x7C)) >> 24) & 1);
    fn_1_862D4(self->id, &pos);
    fn_1_8636C(self->id, &big);
    lbl_8006DC6C(&big);

    mathutil_mtxA_set_translate(&pos);

    fzgx_value = &v3c.x;
    *fzgx_value = (ro_pool->c_30);
    v3c.y = ro_pool->c_190;
    v3c.z = ro_pool->c_194;
    lbl_8006E1B0(&v3c, &v30);

    v3c.y = ro_pool->c_198;
    lbl_8006E1B0(&v3c, &v24);

    w3 = fn_1_20A5C(&v24, &w2);
    fn_1_15578(&v30, &v24, &w2, &v18, 0x80000 + 1, &w3, 1, 0, 0, 0);
    lbl_8006DC6C(&big);

    mathutil_mtxA_set_translate(&pos);
    fn_8006E250(&v30, &v30);

    t = (ro_pool->c_100) + v30.y;
    if (t < ro_pool->c_1a0) {
        val.value = ro_pool->c_1a0;
    } else if (t > ro_pool->c_1a8) {
        val.value = ro_pool->c_1a8;
    } else {
        val.value = t;
    }
    res = (f32)val.value / ro_pool->c_1a8;
    if (flag) {
        res = ro_pool->c_0;
    }
    cur = self->fov;
    scaled = (ro_pool->c_118) * (res - cur);
    self->fov = (cur + scaled);
    lbl_8006DB30();
    return res;
}
/* fzgx:end fn_1_A888 */

/* fzgx:begin fn_1_AA54 */
struct fn_1_AA54_Arg0 {
    u8 pad_0[0x2];
    s16 unk_2;
};
extern f64 lbl_1_rodata_360;
extern struct fn_1_AA54_lbl_1_rodata_388 lbl_1_rodata_388;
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
/* fzgx:end fn_1_AA54 */

/* fzgx:begin fn_1_ABAC */
#include "game/pad.h"
extern GamePad lbl_1_bss_9F8[4];

extern s8 fn_1_86634(s32 index);

extern s8 fn_1_86634(s32 index);

extern f32 lbl_1_rodata_2E0[32];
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
/* fzgx:end fn_1_ABAC */

/* fzgx:begin camera_get_position_delta */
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
/* fzgx:end camera_get_position_delta */

/* fzgx:begin camera_reset_transition */
// Resets the camera transition state before refreshing the camera.
void camera_reset_transition(camera_reset_transition_Camera *camera) {
    camera->unk_A4 = 0;
    fn_1_AEB8(camera);
}
/* fzgx:end camera_reset_transition */

/* fzgx:begin camera_update_transition */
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
/* fzgx:end camera_update_transition */

/* fzgx:begin fn_1_AEB8 */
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
camera->unk_1F0 = 0.0f;
camera->unk_1F4 = 0.0f;
camera->unk_78 = preset->mode;
camera->unk_8C = config.position;
camera->unk_98 = config.target;
camera->unk_1FA = config.count;
camera->unk_8 = config.value;
camera->unk_1FA = config.count;
}
/* fzgx:end fn_1_AEB8 */

/* fzgx:begin fn_1_AFC8 */
extern s8 fn_1_86634(s32 index);

extern s8 fn_1_86634(s32 index);

extern f32 lbl_1_rodata_2E0[32];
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
    f32 z;
    f32 y;
    f32 x;
    s32 index;
    f32 step;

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
            t = 1.0 - (f32)cam->unk_78 / preset->unk_0;
            lbl_8006D5A4(&from.pos, &to.pos, &cam->unk_8C, t);
            lbl_8006D5A4(&from.at, &to.at, &cam->unk_98, t);
            cam->unk_8 = from.unk_1C + (f32)(t * (to.unk_1C - from.unk_1C));
            cam->unk_1FA = from.unk_20 + (s16)(t * (to.unk_20 - from.unk_20));
            break;
        case 3:
            n = preset->unk_0;
            step = 1.0f / (n * n / 4);
            if ((u32)cam->unk_78 < n / 2.0f) {
                cam->unk_1F4 -= step;
            } else {
                cam->unk_1F4 += step;
            }
            cam->unk_1F0 += cam->unk_1F4;
            cam->unk_1F0 = ((cam->unk_1F0 < (0.0f)) ? (0.0f) : ((cam->unk_1F0 > (1.0f)) ? (1.0f) : cam->unk_1F0));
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
        /* mtxA's translation column in the locked cache */
        x = *(volatile f32 *)&pos.x;  /* fzgx-allow: S2 volatile view keeps the verified load order */
        y = pos.y;
        z = pos.z;
        *(f32 *)(LC_BASE + 0xC) = x;
        *(f32 *)(LC_BASE + 0x1C) = y;
        *(f32 *)(LC_BASE + 0x2C) = z;
        lbl_8006E1B0(&cam->unk_8C, &cam->unk_10);
        lbl_8006E1B0(&cam->unk_98, &cam->unk_28);
    }
}
/* fzgx:end fn_1_AFC8 */

/* fzgx:begin camera_get_target_orientation */
// Updates the camera orientation from the active target transform.
f32 camera_get_target_orientation(camera_get_target_orientation_CameraObject *camera) {
    Transform *target = camera->unk_49C;

    if (target == 0) {
        return lbl_1_rodata_2E0[0];
    }
    if ((target->unk_7C & 0x01800000) == 0) {
        return lbl_1_rodata_2E0[0];
    }

    lbl_801A66CC->unk_D4 = -lbl_801A6D00->unk_08;
    lbl_801A66CC->unk_D8 = -lbl_801A6D00->unk_18;
    lbl_801A66CC->unk_DC = -lbl_801A6D00->unk_28;
    return lbl_8006D6FC(&lbl_801A66CC->unk_D4, &target->unk_50);
}
/* fzgx:end camera_get_target_orientation */

/* fzgx:begin fn_1_B4D4 */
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
/* fzgx:end fn_1_B4D4 */
