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
