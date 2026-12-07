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
extern void fn_80035680(u8 *value, f32 a, f32 b, f32 c);
extern void fn_80035690(u8 *value, f32 a, f32 b, f32 c);
extern void fn_80035420(u8 *value, int index, f32 value2);
extern void fn_800356AC(u8 *value, u32 *data);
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

/* fzgx:begin fn_17_9F8 noprologue */
#include "rel/interview/sound_state.h"
#include "types.h"

struct fn_17_9F8_state {
    u8 pad_00[0x14];
    u32 unk_14;
    u32 unk_18;
    s32 unk_1c;
    u8 pad_20[4];
    u32 unk_24;
    u8 pad_28[8];
    u8 unk_30;
    u8 pad_31[0x27];
    u32 flags_58;
    u16 unk_5c;
    u8 pad_5e[0x9A];
    u8 unk_f8;
    u8 unk_f9;
    u8 unk_fa;
    u8 unk_fb;
};

struct fn_17_9F8_audio {
    u32 unk_0;
};

struct fn_17_9F8_sys {
    u8 pad_0[0xE2];
    u8 unk_E2;
};

extern struct fn_17_9F8_state lbl_17_bss_0;
extern struct fn_17_9F8_audio lbl_1_bss_6EAB4;
extern struct fn_17_9F8_sys lbl_1_bss_5138;

extern s32 fn_1_C24A4(void);
extern u8 fn_1_B7C00(void);
extern void fn_1_4A00(s32, u8, void *);
extern s32 fn_1_4C10(void);
extern void fn_1_A2A70(s32, s32);
extern void ADXT_Stop(void *);
extern void fn_1_3FDA8(void *, void *);

void fn_17_9F8(void) {
    struct fn_17_9F8_state *st = &lbl_17_bss_0;
    u8 flag;

    if (st->flags_58 & 0x200000) {
        if (fn_1_C24A4()) {
            st->unk_24 = 0x1e;
            return;
        }
        flag = fn_1_B7C00();
        if (flag != 0) {
            st->unk_24 = 0x1e;
            return;
        }
        st->flags_58 |= 0x10000000;
        fn_1_4A00(0, 0x1e, (void *)st->unk_18);
        return;
    }

    if (st->unk_5c >= 4 && st->unk_5c <= 5) {
        return;
    }
    if (fn_1_4C10() != 0) {
        return;
    }
    if ((st->unk_f9 != 0 || st->unk_fa != 0) && st->unk_fb != 0 && st->unk_5c >= 0xb) {
        return;
    }
    if (st->flags_58 & 0x10000000) {
        return;
    }
    if (st->flags_58 & 1 && st->unk_1c < 0x3c) {
        return;
    }

    if (st->flags_58 & 1 && st->unk_5c < 4) {
        st->flags_58 |= 0x10000000;
        ADXT_Stop((void *)lbl_1_bss_6EAD0->second);
        fn_1_4A00(0, 0x1e, (void *)st->unk_18);
        return;
    }
    if (st->flags_58 & 1 && st->unk_5c < 0xc) {
        st->flags_58 |= 0x10000000;
        lbl_1_bss_6EAB4.unk_0 |= 0xa4;
        fn_1_A2A70(4, 1);
        ADXT_Stop((void *)lbl_1_bss_6EAD0->second);
        fn_1_4A00(0, 0x1e, (void *)st->unk_18);
        return;
    }

    if (st->unk_f8 == 3 || (st->flags_58 & 0x20000000)) {
        st->flags_58 |= 0x10000000;
        lbl_1_bss_6EAB4.unk_0 |= 0xac;
        fn_1_A2A70(0xc, 0x1d);
        fn_1_4A00(0, 0x1e, (void *)st->unk_18);
        return;
    }

    if (st->unk_30 == 0) {
        fn_1_3FDA8((void *)st->unk_14, (void *)st->unk_18);
    }
    st->unk_30 = 1;
    if ((s32)lbl_1_bss_5138.unk_E2 != 0) {
        return;
    }
    if (fn_1_C24A4()) {
        st->unk_24 = 0x1e;
        return;
    }
    flag = fn_1_B7C00();
    if (flag != 0) {
        st->unk_24 = 0x1e;
        return;
    }
    st->flags_58 |= 0x10000000;
    lbl_1_bss_6EAB4.unk_0 |= 0x2c;
    fn_1_A2A70(0xc, 0x1d);
    fn_1_4A00(0, 0x1e, (void *)st->unk_18);
    st->unk_30 = 0;
}
/* fzgx:end fn_17_9F8 */

/* fzgx:begin fn_17_2B9C */
#include "types.h"

#include "rel/interview/interview.h"

typedef struct InterviewControl {
    u8 pad0[0x28];
    u8 unk_28;
    u8 pad29[7];
    u8 unk_30;
    u8 pad31[0x27];
    u32 unk_58;
    u8 pad5C[0xCC];
    u8 unk_128;
} InterviewControl;
extern u8 lbl_1_bss_25E98;
extern void fn_17_1798(void);
extern void fn_17_9F8(void);
extern u8 fn_1_B7C00(void);
extern void fn_1_FA650(void);

void fn_17_2B9C(void) {
    InterviewControl *state = (InterviewControl *)&lbl_17_bss_0;
    if (state->unk_58 & 1) {
        fn_17_1798();
    }
    if (state->unk_58 & 1) {
        if (((((lbl_1_bss_9F8[lbl_1_bss_25E98].unk_8 >> 8) & 1) ||
              ((lbl_1_bss_9F8[lbl_1_bss_25E98].unk_8 >> 12) & 1)) &&
              !fn_1_B7C00() && state->unk_28 && !state->unk_128) || state->unk_30) {
            fn_17_9F8();
        }
        if ((lbl_1_bss_9F8[lbl_1_bss_25E98].unk_8 >> 4) & 1) {
            fn_1_FA650();
        }
    } else {
        if ((((lbl_1_bss_9F8[lbl_1_bss_25E98].unk_8 >> 12) & 1) &&
             !fn_1_B7C00() && state->unk_28 && !state->unk_128) || state->unk_30) {
            fn_17_9F8();
        }
    }
    if ((s32)lbl_1_bss_5138.unk_E2 != 0) {
        s32 pressed = (lbl_1_bss_9F8[lbl_1_bss_25E98].unk_8 >> 8) & 1;
        if (lbl_1_bss_5138.unk_E2 != 0 && pressed != 0 &&
            lbl_1_bss_5138.unk_E0 >= 15 && lbl_1_bss_5138.unk_E0 <= 120) {
            lbl_1_bss_5138.unk_E0 = 120;
        }
    }
}
/* fzgx:end fn_17_2B9C */

/* fzgx:begin fn_17_334C noprologue */
#include "types.h"

typedef struct {
    f32 x;
    f32 y;
    u32 z;
} Trio;

typedef struct {
    u8 pad_000[0x108];
    Trio trio;
    f32 f_114;
    f32 f_118;
    f32 f_11c;
    f32 f_120;
    f32 f_124;
} Pool;

typedef struct {
    u8 pad_00[8];
    Trio trio;
    f32 f_14;
    u8 pad_18[6];
    s16 s_1e;
} InterviewData;

extern f32 lbl_17_rodata_0[80];
extern u16 lbl_17_bss_170[20];
extern f32 lbl_8006D21C(s32);
extern void *memset(void *, int, u32);

void fn_17_334C(void) {
    Pool *pool = (Pool *)lbl_17_rodata_0;
    f32 scale;
    f32 value;
    Trio v;
    InterviewData *data;

    scale = pool->f_118 / lbl_8006D21C(0x71c);
    value = pool->f_114 / scale;

    memset(lbl_17_bss_170, 0, 0x28);

    v = pool->trio;
    v.x = pool->f_11c * value;
    v.y = pool->f_120 * value;

    data = (InterviewData *)lbl_17_bss_170;
    data->trio = v;
    data->f_14 = pool->f_124;
    data->s_1e = -0x8000;
}
/* fzgx:end fn_17_334C */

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

/* fzgx:begin fn_17_67C4 */
typedef struct fn_17_67C4_InterviewObject fn_17_67C4_InterviewObject;

typedef struct fn_17_67C4_InterviewRef {
    u8 padding[4];
    fn_17_67C4_InterviewObject *object;
} fn_17_67C4_InterviewRef;

typedef struct fn_17_67C4_InterviewState {
    u8 flags0[2];
    u8 flag2;
    u8 flag3;
    u8 padding[0xd4];
    fn_17_67C4_InterviewRef ref;
} fn_17_67C4_InterviewState;

struct fn_17_67C4_InterviewObject {
    u8 padding[0x150];
    void *data;
};

typedef struct fn_17_67C4_InterviewData {
    u8 padding[0x4c];
    f32 value_a;
    f32 value_b;
} fn_17_67C4_InterviewData;

extern void fn_1_935E4(void *, void *, const char *, f32);

/* WARNING: compiler-diff device, not original code: without it 51 diff lines (58 with the slot read from the header field) */
#pragma opt_propagation off
void fn_17_67C4(void *arg) {
    fn_17_67C4_InterviewState *state = (fn_17_67C4_InterviewState *)&lbl_17_bss_0;
    fn_17_67C4_InterviewObject *object;
    fn_17_67C4_InterviewData *data;
    u32 ref;

    ref = (u32)state + 0xd8;
    object = *(fn_17_67C4_InterviewObject **)(ref + 4);
    data = (fn_17_67C4_InterviewData *)object->data;
    if (data->value_a == data->value_b) {
        fn_1_935E4((void *)object, (u8 *)object + 0x148, (const char *)arg, 30.0f);
        if (state->flag2 != 0)
            state->flag2 = 0;
        if (state->flag3 != 0)
            state->flag3 = 0;
    }
}
#pragma opt_propagation reset
/* fzgx:end fn_17_67C4 */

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

/* fzgx:begin fn_17_7F94 */
typedef struct {
    f32 x, y, z;
} fn_17_7F94_Vec;

/* local view of the camera_get_state_object() record (main_rel's CameraState), fields as this function stores them */
typedef struct {
    u32 unk_0;
    fn_17_7F94_Vec unk_4;
    fn_17_7F94_Vec unk_10;
    f32 unk_1C;
    s16 unk_20;
} fn_17_7F94_Camera;

extern void *camera_get_state_object(void);

/* retail .rodata 0x0-0x25F ahead of this function's constants, so they land at their retail offsets; the
 * function reuses the literals 30.0f (0x1C) and 0.5f (0x3C) */
#pragma section code_type ".fzgxpool"
static const u32 fn_17_7F94_fzgx_pool_rodata_0[7] = {0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0xC1200000, 0x3F800000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_17_7F94_fzgx_pool_keep_0(void) { const u32 *volatile cp; cp = fn_17_7F94_fzgx_pool_rodata_0; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime_1C(void) { volatile f32 s; s = 30.0f; }  /* fzgx-allow: S2 pool primer sink */
static const u32 fzgx_pool_rodata_20[7] = {0x00000000, 0x3DCCCCCD, 0x47AFC800, 0x00FF00FF, 0x808080FF, 0xFFFFFFFF, 0x80808000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep_20(void) { const u32 *volatile cp; cp = fzgx_pool_rodata_20; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_17_7F94_fzgx_pool_prime_3C(void) { volatile f32 s; s = 0.5f; }  /* fzgx-allow: S2 pool primer sink */
static const u32 fn_17_7F94_fzgx_pool_rodata_40[136] = {0x3E4CCCCD, 0x82FF0000, 0xFF780000, 0x00000000, 0x3F947AE1, 0x47AE147B, 0x3FB99999, 0x9999999A, 0x43300000, 0x00000000, 0x43300000, 0x80000000, 0xFFFFFF00, 0x00000000, 0x00000000, 0x00000000, 0x3FF00000, 0x00000000, 0x40240000, 0x00000000, 0x3FECCCCC, 0xCCCCCCCD, 0x3A1D4952, 0x40000000, 0x43A00000, 0x434D0000, 0x40A00000, 0x00000000, 0x3FE99999, 0x9999999A, 0x437A0000, 0x43340000, 0x41200000, 0x43480000, 0x42400000, 0x42480000, 0x42960000, 0x00000000, 0x00000000, 0x43480000, 0x3F19999A, 0x000000FF, 0x404040FF, 0x404088FF, 0xAAAAAAFF, 0xFF0000FF, 0xBF000000, 0x00000000, 0xBFE1EB85, 0x1EB851EC, 0x00000000, 0x00000000, 0xBC23D70A, 0x3C23D70A, 0x43700000, 0x44228000, 0xC3480000, 0x395C3372, 0x00000000, 0x00000000, 0xBC23D70A, 0x00000000, 0x00000000, 0xBC23D70A, 0x3F889374, 0xBC6A7EFA, 0x3F8EB851, 0xEB851EB8, 0xBC23D70A, 0x00000000, 0x3F8A9FBE, 0x76C8B439, 0x3F10E885, 0x9C8C9321, 0x47000000, 0x47800000, 0x44CA8000, 0x45800000, 0x44610000, 0x44160000, 0x432E0000, 0x42B40000, 0x42FA0000, 0x3749539C, 0x3A83126F, 0x42C80000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x40400000, 0x46FFFE00, 0x3F666666, 0x00000000, 0x00000000, 0x00000000, 0x3E23D70A, 0x00000000, 0x00000000, 0xBFE66666, 0x00000000, 0x00000000, 0xBEA3D70A, 0xC1C00000, 0x3FC00000, 0x3E99999A, 0xBE19999A, 0x40E66667, 0x3F4CCCCD, 0xC1A80000, 0x41100000, 0x3D23D70A, 0x3F851EB8, 0xBFD9999A, 0xC1C00000, 0x425C0000, 0x00FF00FF, 0x808080FF, 0xFFFFFFFF, 0x000000FF, 0x00000000, 0x00000000, 0xBC23D70A, 0x42D40000, 0x432F0000, 0x3F333333, 0x42140000, 0xC2C80000, 0x3B449BA6, 0x40133333, 0xC1A90A3D, 0xBFE66666, 0xC0800000, 0xFFFFFFFF};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_17_7F94_fzgx_pool_keep_40(void) { const u32 *volatile cp; cp = fn_17_7F94_fzgx_pool_rodata_40; }  /* fzgx-allow: S2 pool primer sink */
#pragma section code_type ".text"

void fn_17_7F94(void) {
    /* a local, so the negation stays a retail fneg of the pooled 1.2f */
    f32 z = 1.2f;
    fn_17_7F94_Camera *camera = camera_get_state_object();
    fn_17_7F94_Vec eye = {0.0f, 0.85f, 0.0f};

    eye.z = -z;
    camera->unk_4 = eye;
    {
        /* block-scoped: retail copies this initializer straight into the record, not through the stack */
        fn_17_7F94_Vec target = {0.0f, 0.85f, 0.0f};
        camera->unk_10 = target;
    }
    camera->unk_20 = 0;
    camera->unk_1C = 30.0f;
    camera_save_parameters(0.5f, 0.02f);
}
/* fzgx:end fn_17_7F94 */

/* fzgx:begin fn_17_86C4 */
#include "types.h"


extern int fn_1_FA638(void);
extern void fn_1_50190(void*, f32, f32, f32, f32, f32, f32);


void fn_17_86C4(f32 a, f32 b, f32 c, f32 d) {
    f32* rodata = lbl_17_rodata_0;
    FontDrawPacket params;

    if (fn_1_FA638()) {
        params = lbl_1_rodata_26F8;
        params.image = 0x00008c08;
        params.x = a;
        params.y = b;
        params.z = rodata[108];
        params.flags = 10;
        params.alpha = rodata[6];
        fn_1_50190(&params, c, d, rodata[8], rodata[8], rodata[108], rodata[108]);
    }
}
/* fzgx:end fn_17_86C4 */

/* fzgx:begin fn_17_87C0 */
#include "font.h"
#include "types.h"


extern u8 fn_1_B7C00(void);


void fn_17_87C0(f32 value) {
    f32* rodata = lbl_17_rodata_0;
    FontDrawPacket params;

    if (!fn_1_B7C00()) {
        params = lbl_1_rodata_26F8;
        params.image = 0x00008c03;
        params.x = rodata[168];
        params.y = rodata[169];
        params.z = rodata[108];
        params.alpha = value;
        params.flags = 5;
        fn_1_4F734(&params);
    }
}
/* fzgx:end fn_17_87C0 */
