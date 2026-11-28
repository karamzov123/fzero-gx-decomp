/* Previously matched Japan/PAL units of live_camera.c, retained until that TU matches those releases as one unit. */
#include "types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/live_camera.h"

extern void OSPanic(u8 *file, int line, u8 *message, ...);
extern u32 fn_80008E30(u32);
extern u8 lbl_1_bss_17B4[12];
extern void strcpy(Obj_1_bss_3B30 *, void *);
extern u32 *fn_1_1304C(Obj_1_bss_3B30 *, u32);
extern u8 lbl_1_bss_1810[8984];
extern void fn_8000659C(void);
extern u32 OSIsThreadTerminated(u8 *);

extern void fn_1_6DD0(void *);
extern u32 *fn_1_1289C(u32 *);
extern s32 fn_1_4C10(void);
extern s32 fn_1_40BB4(void);
extern s32 fn_1_F2F34(void);
extern u32 fn_1_F45A4(void);
extern u32 fn_1_F4594(void);
extern f32 lbl_1_rodata_4E0[5];
extern f32 lbl_1_bss_1160[403];
extern void fn_1_5370(s32, s16);
extern f32 lbl_1_rodata_4F4[19];
extern const f64 lbl_1_rodata_548[2];
extern u32 lbl_801A63C0;
extern void fn_1_8636C(s16, void *);
extern void fn_1_862A8(s16, void *);
extern void lbl_8006DC6C(void *);
extern void lbl_8006E1B0(void *, void *);
extern s32 lbl_8006D24C(f32, f32);
extern int sprintf(char *, const char *, ...);

/* fzgx:begin fn_1_1138C */
#include "mathutil_lc.h"
typedef struct { f32 x, y, z; } V3;
extern const f64 lbl_1_rodata_540;
extern void fn_1_862D4(int, V3 *);

typedef struct {
    u8 type;
    u8 pad_1[3];
    s16 unk_4;
    s16 unk_6;
    u8 pad_8[0xC];
    s16 unk_14;
    u8 pad_16[6];
    u8 unk_1C[0x30];
    V3 unk_4C;
    f32 unk_58;
    s16 unk_5C;
    u8 pad_5E[0x12];
    f32 unk_70;
    f32 unk_74;
    f32 unk_78;
    u8 unk_7C[0x40];
} Cam;

/* WARNING: compiler-diff device, not original code: opt_propagation off; removal changes 22 disassembly lines (live_camera/fn_1_1138C.c) */
#pragma opt_propagation off
static inline void fn_1_1138C_read_pointer(Cam *c, Obj_1_data_4754 *base, s32 index)
{
    extern const f32 lbl_1_rodata_608[13];
    Obj_1_data_4754 *entry = (Obj_1_data_4754 *)((u8 *)base + (index << 4));
    c->unk_5C = entry->unk_C;
    c->unk_58 = lbl_1_rodata_608[0];
}
void fn_1_1138C(Cam *c)
{
    V3 b;
    V3 a;
    u32 r;
    u32 state;
    /* WARNING: compiler-diff device, not original code: one-field f32 carrier; a plain f32 changes 20 disassembly lines */
    struct { f32 value; } t;
    extern const f32 lbl_1_rodata_604;

    if (c->type == 5 || c->type <= 1 || c->type == 2) {
        state = (lbl_801A63C0) * 0x676a4b6b + 0x33cb;
        lbl_801A63C0 = state;
        r = (state >> 16) & 0x7fff;
        c->unk_14 = r % 6;
        c->unk_4 = r % 6;
    }
    fn_1_8636C(c->unk_6, c->unk_7C);
    fn_1_862D4(c->unk_6, &a);
    lbl_8006DC6C(c->unk_7C);
    {
        f32 az;
        f32 ay;
        f32 ax;
        /* Read the translation column before updating locked cache. */
        ax = a.x;
        ay = a.y;
        az = a.z;
        mathutilData->mtxA[0][3] = ax;
        mathutilData->mtxA[1][3] = ay;
        mathutilData->mtxA[2][3] = az;
    }
    lbl_8006E1B0((u8 *)&lbl_1_data_4754 + c->unk_4 * 16, c->unk_1C);
    c->unk_4C = a;
    fn_1_862A8(c->unk_6, &b);
    t.value = lbl_1_data_4484.unk_0;
    c->unk_70 = c->unk_70 + (f32)(t.value * (lbl_1_rodata_604 * (b.x - c->unk_70)));
    c->unk_74 = c->unk_74 + (f32)(t.value * (lbl_1_rodata_604 * (b.y - c->unk_74)));
    c->unk_78 = c->unk_78 + (f32)(t.value * (lbl_1_rodata_604 * (b.z - c->unk_78)));
    {
        Obj_1_data_4754 *base = &lbl_1_data_4754;
        fn_1_1138C_read_pointer(c, base, c->unk_4);
    }
}
/* fzgx:end fn_1_1138C */

/* fzgx:begin fn_1_11C08 */
#include "dolphin/hw_regs.h"

typedef struct {
    f32 x, y, z;
} fn_1_11C08_Vec;

/* local view of the live camera record, fields as this function uses them */
typedef struct {
    u8 unk_0;
    u8 pad_1[3];
    s16 unk_4;
    s16 unk_6;
    u8 pad_8[0xC];
    s16 unk_14;
    u8 pad_16[6];
    fn_1_11C08_Vec unk_1C;
    u8 pad_28[0xC];
    fn_1_11C08_Vec unk_34;
    u8 pad_40[0xC];
    fn_1_11C08_Vec unk_4C;
    u8 pad_58[0x18];
    fn_1_11C08_Vec unk_70;
} fn_1_11C08_Camera;

extern void fn_1_862D4(s16, fn_1_11C08_Vec *);
extern u32 fn_1_20A5C(fn_1_11C08_Vec *, u32 *);
extern void fn_1_15578(fn_1_11C08_Vec *, fn_1_11C08_Vec *, u32 *, fn_1_11C08_Vec *, s32, u32 *, s32, s32, s32, s32);
extern void lbl_8006DAEC(void);
extern void lbl_8006DB30(void);

/* fp_contract off: retail keeps each product separate (fmuls; fadds). opt_propagation off, with the x/y/z
 * temporaries for the locked-cache stores, gives retail's register colouring (as in fn_1_11544) */
/* WARNING: compiler-diff device, not original code: fp_contract off; removal changes 200 disassembly lines (live_camera/fn_1_11C08.c) */
#pragma fp_contract off

/* moves dst toward src by rate * f of the difference, per component */
static inline void fn_1_11C08_follow(fn_1_11C08_Vec *dst, f32 *src, f32 rate, f32 f) {
    dst->x = dst->x + f * (rate * (src[0] - dst->x));
    dst->y = dst->y + f * (rate * (src[1] - dst->y));
    dst->z = dst->z + f * (rate * (src[2] - dst->z));
}
#include "mathutil_mtxA_set_translate.h"

void fn_1_11C08(fn_1_11C08_Camera *cam) {
    f32 mtx[3][4];
    fn_1_11C08_Vec pos;
    fn_1_11C08_Vec up;
    fn_1_11C08_Vec target;
    fn_1_11C08_Vec hit;
    u32 id;
    u32 buf;

    if (cam->unk_0 == 3 && fn_1_40BB4() == 0) {
        if ((lbl_1_bss_9F8.unk_A >> 1) & 1) {
            cam->unk_14++;
        }
        if (lbl_1_bss_9F8.unk_A & 1) {
            cam->unk_14--;
        }
        if (cam->unk_14 > 8) {
            cam->unk_14 = 0;
        }
        if (cam->unk_14 < 0) {
            cam->unk_14 = 8;
        }
    }

    fn_1_8636C(cam->unk_6, mtx);
    fn_1_11C08_follow(&cam->unk_34, &lbl_1_data_4AA0[cam->unk_4].unk_C, lbl_1_data_4AA0[cam->unk_4].unk_18,
                      lbl_1_data_4484.unk_0);
    fn_1_862D4(cam->unk_6, &pos);
    lbl_8006DC6C(mtx);
    mathutil_mtxA_set_translate((Vec3 *)&pos);
    lbl_8006E1B0(&cam->unk_34, &cam->unk_1C);
    cam->unk_4C = pos;
    fn_1_862A8(cam->unk_6, &up);
    fn_1_11C08_follow(&cam->unk_70, &up.x, 0.05f, lbl_1_data_4484.unk_0);
    lbl_8006DAEC();
    id = fn_1_20A5C(&cam->unk_1C, &buf);
    target = cam->unk_4C;
    fn_1_15578(&cam->unk_1C, &target, &buf, &hit, 0x40005, &id, 1, 0, 0, 0);
    lbl_8006DB30();
}
#pragma fp_contract reset
/* fzgx:end fn_1_11C08 */

/* fzgx:begin fn_1_11544 */
#include "mathutil_lc.h"
/* WARNING: compiler-diff device, not original code: fp_contract off; removal changes 89 disassembly lines (live_camera/fn_1_11544.c) */
#pragma fp_contract off


extern s32 fn_1_40BB4(void);
extern void fn_1_862D4(s16, void *);
extern void fn_1_8636C(s16, void *);
extern void fn_1_862A8(s16, void *);
extern const f64 lbl_1_rodata_540;
extern const f32 lbl_1_rodata_604;
extern void *fn_1_20A5C(void *, void *);
extern void fn_1_15578(void *, void *, void *, void *, s32, void *, s32, s32, s32, s32);
extern void lbl_8006DC6C(void *);
extern void lbl_8006E1B0(void *, void *);
extern void lbl_8006DAEC(void);
extern void lbl_8006DB30(void);

#include "game/vec3.h"

typedef struct LiveCam {
    u8 unk_0;
    u8 pad_1[3];
    s16 unk_4;
    s16 unk_6;
    u8 pad_8[0xC];
    s16 unk_14;
    u8 pad_16[6];
    u8 unk_1c[0x30];
    Vec3f unk_4c;
    u8 pad_58[0x18];
    Vec3f unk_70;
} LiveCam;

/* WARNING: compiler-diff device, not original code: opt_propagation off; removal changes 50 disassembly lines (live_camera/fn_1_11544.c) */
#pragma opt_propagation off
void fn_1_11544(LiveCam *cam) {
    /* WARNING: compiler-diff device, not original code: x copy carriers; reading cam->unk_70.x directly changes 30 disassembly lines */
    f32 fzgx_live_;
    /* WARNING: compiler-diff device, not original code: x copy carriers; reading cam->unk_70.x directly changes 30 disassembly lines */
    f32 fzgx_live;
    Vec3f sp_3c;
    f32 sp_48[3][4];
    Vec3f sp_30;
    Vec3f sp_24;
    Vec3f sp_18;
    void *sp_14;
    u32 sp_10;
    f32 rate;
    f32 factor;
    /* WARNING: compiler-diff device, not original code: y/z copy carriers; reading cam->unk_70.y/z directly changes 30 disassembly lines */
    f32 fzgx_y_;
    /* WARNING: compiler-diff device, not original code: y/z copy carriers; reading cam->unk_70.y/z directly changes 30 disassembly lines */
    f32 fzgx_y;
    /* WARNING: compiler-diff device, not original code: y/z copy carriers; reading cam->unk_70.y/z directly changes 30 disassembly lines */
    f32 fzgx_z_;
    /* WARNING: compiler-diff device, not original code: y/z copy carriers; reading cam->unk_70.y/z directly changes 30 disassembly lines */
    f32 fzgx_z;
    f32 z;
    f32 y;
    f32 x;
    f32 *const lc = &mathutilData->mtxA[0][0];

    if (cam->unk_0 == 3 && fn_1_40BB4() == 0) {
        if ((lbl_1_bss_9F8.unk_A >> 1) & 1) {
            cam->unk_14++;
        }
        if (lbl_1_bss_9F8.unk_A & 1) {
            cam->unk_14--;
        }
        if (cam->unk_14 > 5) {
            cam->unk_14 = 0;
        }
        if (cam->unk_14 < 0) {
            cam->unk_14 = 5;
        }
    }

    fn_1_862D4(cam->unk_6, &sp_3c);
    fn_1_8636C(cam->unk_6, sp_48);
    fn_1_862A8(cam->unk_6, &sp_30);
    lbl_8006DC6C(sp_48);

    x = sp_3c.x;
    y = sp_3c.y;
    z = sp_3c.z;
    lc[3] = x;
    lc[7] = y;
    lc[11] = z;
    lbl_8006E1B0((u8 *)&lbl_1_data_4754 + cam->unk_4 * 16, cam->unk_1c);

    cam->unk_4c = sp_3c;


    factor = lbl_1_data_4484.unk_0;
    rate = (0.0500000007f);

    fzgx_live_ = cam->unk_70.x;
    fzgx_live = fzgx_live_;
    cam->unk_70.x += ((((sp_30.x - fzgx_live)) * ((0.0500000007f))) * factor);

    fzgx_y_ = cam->unk_70.y;
    fzgx_y = fzgx_y_;
    cam->unk_70.y += ((sp_30.y - fzgx_y) * (0.0500000007f)) * factor;

    fzgx_z_ = cam->unk_70.z;
    fzgx_z = fzgx_z_;
    cam->unk_70.z += ((sp_30.z - fzgx_z) * (0.0500000007f)) * factor;

    lbl_8006DAEC();
    sp_14 = fn_1_20A5C(cam->unk_1c, &sp_10);
    sp_24 = cam->unk_4c;
    fn_1_15578(cam->unk_1c, &sp_24, &sp_10, &sp_18, 0x40005, &sp_14, 1, 0, 0, 0);
    lbl_8006DB30();
}


#pragma opt_propagation reset
/* fzgx:end fn_1_11544 */

/* fzgx:begin fn_1_11E98 noprologue */
#include "types.h"
#include "types.h"
#include "types.h"
#include "dolphin/hw_regs.h"

#ifndef REL_MAIN_REL_LIVE_CAMERA_H
#define REL_MAIN_REL_LIVE_CAMERA_H
#ifndef REL_MAIN_REL_GLOBALS_H
#define REL_MAIN_REL_GLOBALS_H

#endif  // REL_MAIN_REL_GLOBALS_H

// lbl_1_bss_17F8: .bss size 0x8, 2 refs from live_camera.c
extern u32 lbl_1_bss_17F8;

// lbl_1_data_4440: .data size 0x44, 2 refs from live_camera.c (own data block)
extern u8 lbl_1_data_4440[0x44];

#endif  // REL_MAIN_REL_LIVE_CAMERA_H

/* end rel/main_rel/live_camera.h */

typedef struct {
    f32 x, y, z;
} Cam11E98Vec;

typedef struct {
    u8 state;          /* 0x00 */
    u8 pad_1[3];
    s16 unk_4;         /* 0x04 */
    s16 unk_6;         /* 0x06 */
    u8 pad_8[0xA];
    s16 unk_12;        /* 0x12 */
    s16 unk_14;        /* 0x14 */
    u8 pad_16[2];
    u32 unk_18;        /* 0x18 */
    Cam11E98Vec pos;   /* 0x1C */
    u8 pad_28[0x24];
    Cam11E98Vec unk_4C; /* 0x4C */
    u8 pad_58[0x24];
    u8 unk_7C[4];      /* 0x7C */
} Cam11E98;

typedef void (*Cam11E98Handler)(Cam11E98 *, void *);

extern u8 fn_1_86624(void);
extern void fn_1_FCB0(Cam11E98 *);
extern void fn_1_862D4(int, void *);
extern void fn_1_8636C(int, void *);
extern void lbl_8006DD14(void *, void *);
extern void lbl_8006DC6C(void *);
extern void lbl_8006E1B0(Cam11E98Vec *, Cam11E98Vec *);
extern u32 lbl_801A63C0;
extern Cam11E98Vec lbl_1_rodata_63C;

static inline f32 fn_1_11E98_dist2(Cam11E98Vec *a, Cam11E98Vec *b) {
    f32 x = a->x;
    f32 y = a->y;
    f32 z = a->z;
    x -= b->x;
    y -= b->y;
    z -= b->z;
    x *= x;
    x += y * y;
    x += z * z;
    return x;
}

// Write a translation into the current (locked-cache) matrix.

// Pick the camera point nearest to the current target point and aim the camera from it.
#include "mathutil_mtxA_set_translate.h"
void fn_1_11E98(Cam11E98 *cam) {
    u8 mtx[0x30];
    Cam11E98Vec target;
    Cam11E98Vec point;
    Cam11E98Vec up;
    f32 best;
    f32 dist;
    f32 dx, dy, dz;
    u32 i;

    if ((s8)fn_1_86624() == 1) {
        fn_1_FCB0(cam);
    }
    if (cam->state == 5 || cam->state <= 1 || cam->state == 2) {
        lbl_801A63C0 = lbl_801A63C0 * 0x676A4B6B + 0x33CB;
        cam->unk_4 = cam->unk_14 = (s32)((lbl_801A63C0 >> 16) & 0x7FFF) % 2;
    }
    fn_1_862D4(cam->unk_6, &target);
    if (cam->unk_6 == (s32)lbl_1_bss_17F8) {
        lbl_1_bss_17F8 = (s32)(lbl_1_bss_17F8 + 1) % (s8)fn_1_86624();
    }
    fn_1_862D4(lbl_1_bss_17F8, &point);
    best = fn_1_11E98_dist2(&point, &target);
    for (i = 0; i < (s8)fn_1_86624(); i++) {
        if (i != cam->unk_6) {
            fn_1_862D4(i, &point);
            dist = fn_1_11E98_dist2(&point, &target);
            if (!(best < dist)) {
                best = dist;
                lbl_1_bss_17F8 = i;
            }
        }
    }
    if (best > 5000.0f) {
        cam->unk_12 = 0;
        cam->unk_18 = 1;
        ((Cam11E98Handler *)lbl_1_data_4440)[cam->unk_12](cam, lbl_1_data_4440);
        return;
    }
    fn_1_8636C(lbl_1_bss_17F8, mtx);
    lbl_8006DD14(mtx, cam->unk_7C);
    fn_1_862D4(lbl_1_bss_17F8, &point);
    lbl_8006DC6C(mtx);
    mathutil_mtxA_set_translate((Vec3 *)&point);
    up = lbl_1_rodata_63C;
    lbl_8006E1B0(&up, &cam->pos);
    cam->unk_4C = target;
}
/* fzgx:end fn_1_11E98 */
