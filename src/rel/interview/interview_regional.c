/* Previously matched Japan/PAL units of interview.c, retained until that TU matches those releases as one unit. */
#include "types.h"
#include "ppc_intrinsics.h"
#include "rel/interview/globals.h"
#include "rel/interview/data/lbl_17_data_63E30.h"
#include "rel/interview/interview.h"
#include "rel/main_rel/heap.h"
#include "rel/main_rel/task.h"
#include "rel/main_rel/task_manager.h"
#include "font.h"
#include "game/vec3.h"
#include "dolphin/gx/GXStruct.h"
#include "rel/interview/pad_status.h"
#include "rel/interview/sound_state.h"
extern f32 lbl_17_rodata_0[];
extern const f32 lbl_17_rodata_1C;
/* the 0x5E-byte record at lbl_17_bss_60+0x18 that fn_17_750C and fn_17_74C0 hand to fn_17_7728 and fn_17_7A74 */
typedef struct IvChild {
    f32 unk_0;
    u8 pad_4[0x4];
    Vec3 unk_8;
    Vec3 unk_14;
    s16 unk_20;
    s16 unk_22;
    s16 unk_24;
    u8 pad_26[0x2];
    Vec3 unk_28;
    Vec3 unk_34;
    s16 unk_40;
    s16 unk_42;
    s16 unk_44;
    u8 pad_46[0xE];
    f32 unk_54;
    f32 unk_58;
} IvChild;
typedef struct {
    u8 pad0[0xE0];
    u8 unk_E0;
    u8 unk_E1;
    u8 unk_E2;
    u8 pad_E3[0x21];
} InterviewTimer;
extern InterviewTimer lbl_1_bss_5138;
extern u32 lbl_1_bss_6D82C;
extern u32 lbl_1_bss_6EAB4;
extern s16 lbl_1_bss_968;
extern s16 lbl_1_bss_96A;
typedef struct {
    u16 unk_0;
    u16 unk_2;
    u8 pad_4[0x4];
    u16 unk_8;
    u16 unk_A;
    u8 pad_C[0x4];
    u16 unk_10;
    u16 unk_12;
} InterviewPadInput;
extern InterviewPadInput lbl_1_bss_9F8[4];
extern char * lbl_1_data_20D1C[];
extern const struct FontDrawPacket lbl_1_rodata_26F8;
extern u32 lbl_801A6410;
extern s32 lbl_801A66B4;
extern void *lbl_801A6D00;
extern void *lbl_801A66CC;
extern void fn_1_407C(void);
extern void fn_1_3CC4(void);
extern void lbl_8006DD14(void *arg0, void *arg1);
extern void fn_1_B870(void);
extern void camera_update_state(void);
extern void lbl_8006DCA4(void);
extern void fn_8006F4E0(void *arg0);
extern f32 fn_1_A6FE8(void);
extern void fn_1_549F4(void *arg0, void *arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5);
extern void fn_1_A7024(f32 arg0, f32 arg1, f32 arg2, f32 arg3);
extern s16 lbl_1_bss_962;
extern u32 lbl_1_bss_71688;
extern u32 lbl_1_bss_7168C;
extern const f32 lbl_17_rodata_18;
extern char *strcpy(char *, const char *);
extern char lbl_1_bss_198[];
extern const char *lbl_1_data_370[];
extern void fn_17_48D0(void);
extern void fn_17_4E54(void);
extern void fn_80007AB4(void *);
extern u8 lbl_1_data_2A7E0[];
extern void fn_1_56000(int, int, int);
extern void fn_1_A71CC(void);
extern void lbl_8006E0A4(void *);
extern void lbl_8006E14C(f32);
extern void fn_1_55FC4(f32);
extern void mathutil_mtxA_rotate_z(s16);
extern void fn_1_55FF0(f32);
extern void fn_1_A722C(void);
extern u8 lbl_17_data_62A48[660];
extern void fn_1_8F62C(void *);
extern void fn_1_9818C(s16 value);
extern void fn_1_8F494(void *arg0);
extern void fn_1_8F45C(void *, s32, u32, u32);
extern void fn_1_789E8(void);
extern void fn_1_9A5CC(void);
extern void fn_1_7E9C4(void);
extern void fn_1_7EAE8(void);
extern void fn_1_78EBC(void);
extern void fn_1_9A7BC(void);
extern void fn_1_7ACDC(int);
extern void fn_1_79100(void);
extern void fn_80006E10(const char *);
extern void fn_1_14D728(void *, void *);
extern void DCFlushRange(void *, u32);
extern void fn_1_7F518(s16, char *, s32);
extern s32 fn_1_12A350(char *, s32);
extern void fn_1_12AB38(const char *);
extern u32 fn_1_12AC00(const char *);
extern void fn_1_12A2D0(s32);
extern u32 fn_1_12A734(u32);
extern void fn_1_FE004(void);
extern void fn_1_FDEC8(void);
extern void fn_1_FDC00(void);
extern void lbl_8006E0B4(f32, f32, f32);
extern void lbl_8006DB74(void *);
extern void fn_1_14E5E4(void *, f32, s16);
extern void OSPanic(void *, s32, void *, ...);
extern void lbl_8006DAEC(void);
extern void fn_1_87610(void *, void *);
extern void fn_1_875B4(void *, f32, void *, s8);
extern void lbl_8006DC20(void);
extern void lbl_8006DBAC(void *);
extern void fn_1_FCFA4(void *);
extern void fn_1_14DBCC(void *);
extern void fn_1_7F934(void *);
extern void fn_1_FDFF4(void);
extern void fn_80071718(void *);
extern void fn_17_65F4(void);
extern void fn_17_613C(void);
extern u16 fn_1_48690(u32);
extern u16 fn_1_486C4(s32);
extern u32 fn_1_56018(s32);
extern void fn_1_5616C(s32, f32, f32);
extern u8 lbl_17_bss_314[64];
extern u32 lbl_17_rodata_25C[50];
extern void fn_1_7BCCC(f32 *value);
extern void GXInitLightPos(u8 *value, f32 a, f32 b, f32 c);
extern void GXInitLightDir(u8 *value, f32 a, f32 b, f32 c);
extern void GXInitLightSpot(u8 *value, int index, f32 value2);
extern void GXInitLightColor(u8 *value, u32 *data);
extern void GXInitLightDistAttn(u8 *value, int index, f32 a, f32 b);
extern void fn_1_7BB80(u8 *value, int index);
extern void fn_1_7BD6C(int value);
extern void lbl_8006D7F4(f32, f32, f32);
extern void camera_save_parameters(f32, f32);
extern f32 lbl_17_bss_354[7];
extern void fn_1_520A0(void);
extern void fn_1_52070(u32);
extern void fn_1_520CC(void);
extern void fn_1_141360(u32, s32, s32, s32, f32, f32);
extern void fn_1_494DC(s32);
extern void fn_17_9314(const char *text);
extern char *lbl_1_data_21078[];
extern char *lbl_1_data_212A8[];
extern void fn_1_49778(s32, s32, s32, s32);
extern void fn_1_49768(s32);




/* fzgx:begin fn_17_5FA8 noprologue */
#include "types.h"

typedef struct fn_17_5FA8_InterviewState {
    u8 pad_00[0x84];
    s16 field_84;
    u8 pad_86[0x12];
    s16 field_98;
} fn_17_5FA8_InterviewState;

typedef struct InterviewGlobals {
    s32 field_00;
    u8 pad_04[0x10];
    fn_17_5FA8_InterviewState *field_14;
} InterviewGlobals;

extern InterviewGlobals lbl_17_bss_60;
extern u32 lbl_17_bss_58[2];
extern void fn_17_60B4(void);
extern void fn_1_154F1C(void);
extern void fn_17_8C7C(s16 arg0);

void fn_17_5FA8(void) {
    InterviewGlobals *globals = &lbl_17_bss_60;
    fn_17_5FA8_InterviewState *state = globals->field_14;

    fn_17_60B4();
    if (globals->field_00 >= state->field_84 + 0x14a &&
        (lbl_17_bss_58[0] & 0x00800000) != 0 &&
        globals->field_00 < state->field_98) {
        fn_1_154F1C();
        fn_17_8C7C(0x140);
    }
}
/* fzgx:end fn_17_5FA8 */


/* fzgx:begin fn_17_6848 noprologue */
#include "rel/interview/interview.h"


extern s16 fn_1_12C710(s32);
extern s16 fn_1_12CB04(s16);
extern void fn_1_935E4(void *, void *, const char *, f32);

void fn_17_6848(u8 *arg0, u8 arg1, f32 arg2) {
    f32 value = arg2;
    Obj_17_bss_D8_Slot *object = lbl_17_bss_D8.unk_0[0];
    s16 mode;
    s16 state;

    state = fn_1_12C710(object->unk_88);
    lbl_17_bss_1 = arg1;
    mode = fn_1_12CB04(state);

    switch (mode) {
    case 2:
        fn_1_935E4((void *)object, (u8 *)object + 0x148, (const char *)arg0, value);
        fn_1_935E4((void *)lbl_17_bss_D8.unk_0[2], (u8 *)lbl_17_bss_D8.unk_0[2] + 0x148, (const char *)arg0, value);
        fn_1_935E4((void *)lbl_17_bss_D8.unk_0[3], (u8 *)lbl_17_bss_D8.unk_0[3] + 0x148, (const char *)arg0, value);
        object->unk_A8 = 0.0f;
        object->unk_AC = 0.0f;
        object->unk_B0 = 0.0f;
        {
            Obj_17_bss_D8_Slot *o8 = lbl_17_bss_D8.unk_0[2];
            o8->unk_A8 = 0.0f;
            o8->unk_AC = 0.0f;
            o8->unk_B0 = 0.0f;
        }
        {
            Obj_17_bss_D8_Slot *oC = lbl_17_bss_D8.unk_0[3];
            oC->unk_A8 = 0.0f;
            oC->unk_AC = 0.0f;
            oC->unk_B0 = 0.0f;
        }
        break;
    case 1:
        fn_1_935E4((void *)object, (u8 *)object + 0x148, (const char *)arg0, value);
        fn_1_935E4((void *)lbl_17_bss_D8.unk_0[2], (u8 *)lbl_17_bss_D8.unk_0[2] + 0x148, (const char *)arg0, value);
        object->unk_A8 = 0.0f;
        object->unk_AC = 0.0f;
        object->unk_B0 = 0.0f;
        {
            Obj_17_bss_D8_Slot *o8b = lbl_17_bss_D8.unk_0[2];
            o8b->unk_A8 = 0.0f;
            o8b->unk_AC = 0.0f;
            o8b->unk_B0 = 0.0f;
        }
        break;
    case 0:
        fn_1_935E4((void *)object, (u8 *)object + 0x148, (const char *)arg0, value);
        object->unk_A8 = 0.0f;
        object->unk_AC = 0.0f;
        object->unk_B0 = 0.0f;
        break;
    default:
        break;
    }
}
/* fzgx:end fn_17_6848 */

/* fzgx:begin fn_17_69EC noprologue */
#include "rel/interview/interview.h"
#include "types.h"

extern s16 fn_1_12C710(s32);
extern s16 fn_1_12CB04(s16);
extern void fn_1_935E4(void *, void *, const char *, f32);

void fn_17_69EC(void *arg0, f32 farg0) {
    Obj_17_bss_D8_Slot *object = lbl_17_bss_D8.unk_0[0];
    u8 *data = *(u8 **)((u8 *)object + 0x150);

    if (*(f32 *)(data + 0x4C) == *(f32 *)(data + 0x50)) {
        switch (fn_1_12CB04(fn_1_12C710(object->unk_88))) {
        case 2:
            fn_1_935E4(object, (u8 *)object + 0x148, (const char *)arg0, 30.0f);
            fn_1_935E4(lbl_17_bss_D8.unk_0[2], (u8 *)lbl_17_bss_D8.unk_0[2] + 0x148, (const char *)arg0, farg0);
            fn_1_935E4(lbl_17_bss_D8.unk_0[3], (u8 *)lbl_17_bss_D8.unk_0[3] + 0x148, (const char *)arg0, farg0);
            break;
        case 1:
            fn_1_935E4(object, (u8 *)object + 0x148, (const char *)arg0, 30.0f);
            fn_1_935E4(lbl_17_bss_D8.unk_0[2], (u8 *)lbl_17_bss_D8.unk_0[2] + 0x148, (const char *)arg0, farg0);
            break;
        case 0:
            fn_1_935E4(object, (u8 *)object + 0x148, (const char *)arg0, farg0);
            break;
        }
        lbl_17_bss_1 = 0;
    }
}
/* fzgx:end fn_17_69EC */



