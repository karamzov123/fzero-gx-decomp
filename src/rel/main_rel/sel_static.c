#include "types.h"
#include "rel/main_rel/task.h"
#include "ppc_intrinsics.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/sel_static.h"
#include "dolphin/hw_regs.h"
#include "psvec.h"
#include "dolphin/os/OSTime.h"

typedef struct {
    u16 unk0;
    u32 unk4;
    u8 unk8;
    u8 pad9[3];
    u32 unkC;
    u32 unk10;
    u32 unk14;
    u32 unk18;
} fn_1_12C0EC_FnData;

typedef struct Sig_fn_1_41488_Fn41488Data {
    u32 count;
    char *strings;
} Sig_fn_1_41488_Fn41488Data;

typedef struct {
    u8 pad_0[0x24];
    Sig_fn_1_41488_Fn41488Data *strings;
} Fn12E0B8_Names;

typedef struct {
    u8 pad_0[0x18];
    u32 flags;
    u8 pad_1C[0x148 - 0x1C];
    u8 event[0x8];
    Fn12E0B8_Names *names;
    u8 pad_154[0x4E0 - 0x154];
} Fn12E0B8_Car;

typedef struct {
    u8 pad_0[0x9C0];
} fn_1_12BB18_Car2;

struct Table {
    s16 values[66];
};

typedef struct Fn1_12F30CState {
    s32 value;
} Fn1_12F30CState;

typedef struct {
    u8 data[0x4E0];
} fn_1_12DAEC_Object;

typedef struct {
    u8 pad_0[0x324];
    s32 unk_324;
    u8 pad_328[0x118];
} Car_12C110;

typedef struct {
    s16 unk_0;
    u8 pad_2[0x2];
    u32 unk_4;
    u8 unk_8;
    u8 pad_9[0x17];
} Slot_12C110;

struct Sig_fn_80071718_fn_80071718_Arg0 {
    u8 pad_0[0xC];
    u32 unk_C;
};

typedef struct { s32 values[41]; } MachineMapping;

typedef struct {
    u8 pad_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_c;
    s32 field_10;
    s32 field_14;
} Fn1_8F45C_Object;

typedef struct {
    u8 pad0[0x12]; u16 field_12; u8 pad14[0x12]; u8 field_26;
    void *field_28; u8 pad2c[8]; void *field_34; u8 pad38[0x14]; u8 field_4c;
} Sig_fn_1_933D8_Fn933D8Node;

typedef struct { u8 pad0[0x1c]; Sig_fn_1_933D8_Fn933D8Node *field_1c; } Sig_fn_1_933D8_Fn933D8Car;

typedef struct { u8 pad0[0x24]; void *field_24; } Sig_fn_1_933D8_Fn933D8Data;

typedef struct { u8 pad0[8]; Sig_fn_1_933D8_Fn933D8Data *field_8; void *field_c; } Sig_fn_1_933D8_Fn933D8Slot;

struct fn_1_12E468_Arg0 { u16 unk_0; };

typedef struct {
    s16 values[6];
} fn_1_12F028_Entry;

typedef struct {
    fn_1_12F028_Entry entries[11];
} EntryTable;
extern s32 lbl_1_bss_897A4;
extern void OSPanic(const char *file, int line, const char *format, ...);
extern s32 fn_1_45730(void *arg0, void *arg1);
extern void *lbl_801A6410;
extern s32 fn_1_458A0(void *arg0, void *arg1, u32 arg2, u32 arg3);
extern void *fn_1_45D0(u32 arg0, u32 arg1, void *arg2, u32 arg3);
extern void fn_1_46B4(u32 arg0, u32 arg1, const char *arg2, int arg3);
extern s32 fn_1_45850(void *arg0);
extern s32 fn_1_45B2C(void *arg0);
extern u32 fn_1_12A350(char *name, u32 arg1);
extern void *fn_1_12AC28(void *arg0, void **arg1, void **arg2);
extern s32 fn_1_12ADC8(void *arg0, void *arg1, void *arg2, void *arg3);
extern s32 fn_1_12BB18(Fn12E0B8_Car *cars, fn_1_12BB18_Car2 *cars2, MachineMenu *data, MachinePlayerState *states, s32 force);
extern void fn_1_8D168(void *arg);
extern void fn_1_14DB48(u32 *state, void *arg1, u32 arg2);
extern void fn_1_14DBCC(void *arg);
extern u32 fn_1_95120(void *arg);
extern const struct Table lbl_1_rodata_8230;
extern u32 lbl_801A66A0;
extern void fn_1_7B2E8(u32 course);
extern void fn_1_13C1A0(u8 *arg0);
extern void fn_1_426C(u32 arg0);
extern void fn_1_7B4C0(void);
extern void fn_1_C2454(void);
extern s32 fn_1_C24A4(void);
extern u8 fn_1_B7C00(void);
extern s32 lbl_1_bss_8CA44[10];
extern void *fn_1_435C(void *manager);
extern void fn_80006E10(const char *path);
extern void fn_1_12DAEC(fn_1_12DAEC_Object *objs, fn_1_12DAEC_Object *subObjs, u32 arg2, void *owner, s32 *handles, s32 *subHandles, s32 tracked);
extern void fn_1_12C524(void *arg);
extern void fn_1_12C000(void *arg, s16 count);
extern void fn_1_8CED0(void *arg, u16 a, u16 b);
extern void fn_1_8D0A4(void *arg);
extern s16 fn_1_12C930(s16 arg0);
extern u8 lbl_1_data_20D1C[180];
extern char lbl_1_bss_8B4EC[128];
extern char *strcpy(char *dst, const char *src);
extern char *strcat(char *dest, const char *src);
extern u32 fn_1_F89E4(u8 value);
extern u32 lbl_1_rodata_8160[4];
extern void *fn_1_36AD0(void);
extern f32 lbl_1_rodata_8170;
extern void fn_1_12C0EC(fn_1_12C0EC_FnData *arg);
extern u16 fn_1_A5D88(void);
extern void fn_1_12BF7C(void *, s16, u32, u32);
extern void fn_1_12C110(Car_12C110 *cars, s16 arg1, s16 arg2);
extern void * fn_1_12F118(void);
extern void fn_1_12C47C(void *, void *, s32);
extern void fn_1_12D404(u8 *, u8 *, u32, u32, s32 *, s32 (*)[2], u32, u32, s32, const char **, u32);
extern void fn_1_12F1E8(s32);
extern void fn_1_132488(void *);
extern u32 fn_1_151BE8(s16 row, s16 col);
extern void fn_1_A2D84(u32 arg0);
extern int fn_1_8623C(void);
extern u8 lbl_1_bss_A48[64];
extern int fn_1_4C10(void);
extern void fn_1_12E0B8(s16, s16, Fn12E0B8_Car *, Fn12E0B8_Car *, s32, const char **, u32);
extern void fn_1_12F150(s16, u32, u32);
extern s32 fn_1_467F4(void);
extern void fn_1_A5344(u8 value, s16 index);
extern void fn_1_12B664(s16 idx, MachineMenu *obj, MachinePlayerState *slots);
extern s32 fn_1_12F228(void);
extern void fn_1_12ECA8(s16, s16, void *, void *, void *);
extern u8 fn_1_D6698(void);
extern u8 fn_1_D6690(void);
extern void fn_1_12F17C(void);
extern void fn_1_80058(s8 arg0, u8 *arg1);
extern void fn_1_80270(void *arg0, void *arg1);
extern void fn_1_12A2D0(s32 value);
extern void fn_1_12A2B8(u32);
extern void fn_1_12AB38(void *arg0);
extern void *fn_1_12AC00(void *arg0);
extern void *lbl_1_bss_6D82C;
extern void fn_80071718(void *arg);
extern void fn_80008BEC(void *dest, int value, u32 size);
extern MachineMapping lbl_1_rodata_8180;
extern void fn_1_12D354(void *, void *, void *);
extern void fn_1_8F198(void *, s32, u32, u32);
extern void fn_1_8F45C(Fn1_8F45C_Object *obj, s32 idx, u32 mask, u32 mask2);
extern void fn_1_8F62C(void *context);
extern void fn_1_12CEA8(u32 arg0, u32 arg1, u32 arg2, u32 arg3, s32 arg4);
extern void fn_1_8F494(void *);
extern int fn_1_41488(Sig_fn_1_41488_Fn41488Data *, const char *);
extern void fn_1_933D8(Fn12E0B8_Car *, void *, u16);
extern void fn_1_934CC(void *arg0, void *arg1, void *arg2);
extern u8 lbl_1_bss_8B5CC[32];
extern u8 fn_1_12E424(void *arg0, u8 *arg1);
extern int fn_1_12E468(struct fn_1_12E468_Arg0 *, void *);
extern EntryTable lbl_1_rodata_8338;
extern u8 lbl_1_data_2B0D4[112];
extern u8 fn_1_F8CF0(s32 shift);

/* fzgx:begin fn_1_12AF7C */
typedef struct {
    u8 pad_0[0x81A8];
    u32 unk_81A8[3][2];
} Fn_1_12AF7CData;

#define LD (((Fn_1_12AF7CData *)fn_1_36AD0())[i].unk_81A8[k][l])

void fn_1_12AF7C(void) {
    u32 tbl[4];
    s16 g, r;
    u32 b;
    s16 a;
    s16 i, k, l, j;

    tbl[0] = lbl_1_rodata_8160[0];
    tbl[1] = lbl_1_rodata_8160[1];
    tbl[2] = lbl_1_rodata_8160[2];
    tbl[3] = lbl_1_rodata_8160[3];
    i = 0;
    for (; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            for (k = 0; k < 3; k++) {
                for (l = 0; l < 1; l++) {
                    a = LD & 0xFF;
                    r = (u8)((tbl[j] >> 24) + (LD >> 24));
                    g = (u8)(((tbl[j] >> 16) & 0xFF) + ((LD >> 16) & 0xFF));
                    b = ((tbl[j] >> 8) & 0xFF) + ((LD >> 8) & 0xFF);
                    *(&lbl_1_bss_8B2E0.colors[i][j][k] + l) =
                        a | ((r << 24) | (g << 16) | ((b << 8) & 0xFF00));
                }
            }
        }
    }
}
/* fzgx:end fn_1_12AF7C */

/* fzgx:begin fn_1_12B120 */
typedef struct {
    u16 unk0;
    u32 unk4;
    u8 unk8;
    u8 pad9[3];
    u32 unkC;
    u32 unk10;
    u32 unk14;
    u32 unk18;
} Sig_fn_1_12C0EC_FnData;

struct fn_1_12B120_lbl_1_bss_8B3A0 {
    u8 pad_0[0x94];
    u32 unk_94;
    u8 pad_98[0x91];
    u8 unk_129;
};

void fn_1_12B120(u8 *arg0, u32 arg1, u32 arg2, s32 *arg3, void *arg4, s32 *arg5, s32 arg_sp0) {
    s32 *var_r31;
    s16 var_r31_2;
    u32 temp_r24;
    void *var_r23;
    s32 var_r22;
    s16 var_r21;

    var_r31 = arg3;
    var_r23 = arg4;
    var_r21 = 0;
    var_r22 = 0;
    while (var_r21 < 4) {
        (*var_r31) = -1;
        (*(s32 *)(var_r23)) = -1;
        (*(s32 *)((u8 *)(var_r23) + 4)) = -1;
        fn_1_12C0EC( (fn_1_12C0EC_FnData *)((Sig_fn_1_12C0EC_FnData *)((*(s32 *)((u8 *)(arg0) + 28)) + var_r22)));
        var_r31 = (s32 *)((u8 *)(var_r31) + 4);
        var_r23 = ((u8 *)(var_r23) + 8);
        var_r22 += 0x1C;
        var_r21 += 1;
            }
    if (!((*((struct fn_1_12B120_lbl_1_bss_8B3A0 *)&lbl_1_bss_8B3A0)).unk_94 & 0x80000000)) {
        var_r31_2 = 4;
        if ((*((struct fn_1_12B120_lbl_1_bss_8B3A0 *)&lbl_1_bss_8B3A0)).unk_94 & 0x20000000) {
            var_r31_2 = 1;
        } else if ((*((struct fn_1_12B120_lbl_1_bss_8B3A0 *)&lbl_1_bss_8B3A0)).unk_94 & 0x40000) {
            var_r31_2 = 2;
        }
        if ((*((struct fn_1_12B120_lbl_1_bss_8B3A0 *)&lbl_1_bss_8B3A0)).unk_94 & 0x40000000) {
            temp_r24 = ((*(f32 *)(&lbl_1_rodata_8170)) / var_r31_2);
            fn_1_12BF7C((*(void **)((u8 *)(arg0) + 32)), var_r31_2, (fn_1_A5D88() / var_r31_2), temp_r24);
            fn_1_12BF7C(((u8 *)((*(void **)((u8 *)(arg0) + 32))) + 0x64), 3, (fn_1_A5D88() >> 2U) & 0x3FFF, 0x78U);
        } else if (var_r31_2 == 4) {
            fn_1_12BF7C((*(void **)((arg0) + 32)), var_r31_2, 0xA0U, 0x78U);
        } else if (var_r31_2 == 2) {
            fn_1_12BF7C((*(void **)((arg0) + 32)), var_r31_2, 0x1A0U, 0xC0U);
        } else {
            fn_1_12BF7C((*(void **)((arg0) + 32)), var_r31_2, 0x230U, 0x190U);
        }
        if (var_r31_2 == 4) {
            fn_1_12BF7C((*(void **)((arg0) + 36)), var_r31_2, 0xA0U, 0x8CU);
        } else if (var_r31_2 == 2) {
            fn_1_12BF7C((*(void **)((arg0) + 36)), var_r31_2, 0x1A0U, 0xC0U);
        } else {
            fn_1_12BF7C((*(void **)((arg0) + 36)), var_r31_2, 0x280U, 0x18CU);
        }
        fn_1_12C110( (Car_12C110 *)(u32)(*(u32 *)((arg0) + 12)), (*(s16 *)((arg0) + 22)), (*(s16 *)((u8 *)(arg0) + 20)));
        fn_1_12C47C((*(void **)((arg0) + 16)), (fn_1_12F118()), (*(s16 *)((u8 *)(arg0) + 20)));
        fn_1_12D404(*(u8 **)(arg0 + 4), *(u8 **)(arg0 + 8), *(u32 *)(arg0 + 24),
                    arg1, arg3, arg4, *(u32 *)(arg0 + 40), *(u32 *)(arg0 + 48),
                    *(s32 *)(arg0 + 52), lbl_1_data_407BC, 3);
    }
    fn_1_435C((void *)arg2);
    *arg5 = fn_1_3F8C(lbl_1_data_40A7C, fn_1_132488, arg0, *(u32 *)(arg0 + 44));
    fn_1_12F1E8(0x1E0);
    (*((struct fn_1_12B120_lbl_1_bss_8B3A0 *)&lbl_1_bss_8B3A0)).unk_129 = 1;
}
/* fzgx:end fn_1_12B120 */

/* fzgx:begin fn_1_12B3BC */
typedef struct {
    u8 pad_0[0x4];
    void *unk_4;
    void *unk_8;
    u8 pad_C[0x10];
    void *unk_1C;
} FnObj;

void fn_1_12B3BC(FnObj *arg0, void *arg1, void *arg2, void *arg3,
                 void *arg4, void *arg5, void *arg6) {
    fn_1_12BB18(arg0->unk_4, arg0->unk_8, (MachineMenu *)&lbl_1_bss_8B3A0,
                arg0->unk_1C, (s32)arg6);
}
/* fzgx:end fn_1_12B3BC */

/* fzgx:begin fn_1_12B3F8 */
struct fn_1_12B3F8_Arg5 {
    u32 unk_0;
};
struct fn_1_12B3F8_lbl_1_bss_8B3A0 {
    u8 pad_0[0x94];
    u32 unk_94;
};

void fn_1_12B3F8(void *arg0, void *arg1, void *arg2, u32 arg3, u32 arg4, s32 *arg5, s32 arg_sp0) {
    s16 var_r30;

    if ((*arg5) != -1) {
        fn_1_435C((void *)arg2);
        fn_1_426C((*arg5));
        (*arg5) = -1;
    }
    if (!(((struct fn_1_12B3F8_lbl_1_bss_8B3A0 *)&lbl_1_bss_8B3A0)->unk_94 & 0x80000000)) {
        var_r30 = 4;
        fn_1_12DAEC( (fn_1_12DAEC_Object *)(u32)(*(u32 *)((u8 *)(arg0) + 4)), (fn_1_12DAEC_Object *)(u32)(*(u32 *)((u8 *)(arg0) + 8)), *(u32 *)((u8 *)(arg0) + 24), arg1, (s32 *)(u32)(arg3), (s32 *)(u32)(arg4), *(u32 *)((u8 *)(arg0) + 52));
        fn_1_12C524( (void *)(u32)(*(u32 *)((u8 *)(arg0) + 12)));
        if (((struct fn_1_12B3F8_lbl_1_bss_8B3A0 *)&lbl_1_bss_8B3A0)->unk_94 & 0x20000000) {
            var_r30 = 1;
        } else if (((struct fn_1_12B3F8_lbl_1_bss_8B3A0 *)&lbl_1_bss_8B3A0)->unk_94 & 0x40000) {
            var_r30 = 2;
        }
        if (((struct fn_1_12B3F8_lbl_1_bss_8B3A0 *)&lbl_1_bss_8B3A0)->unk_94 & 0x40000000) {
            fn_1_12C000((*(void **)((u8 *)(arg0) + 36)), 4);
        } else {
            fn_1_12C000((*(void **)((u8 *)(arg0) + 36)), var_r30);
        }
        fn_1_12C000((*(void **)((u8 *)(arg0) + 32)), var_r30);
    }
}
/* fzgx:end fn_1_12B3F8 */

/* fzgx:begin fn_1_12B4EC */
struct fn_1_12B4EC_Ent {
u8 b;
u8 pad[3];
u32 v[1];
};
struct Blk {
u8 pad[0x81A4];
struct fn_1_12B4EC_Ent e[3];
u8 pad2[4];
};

void fn_1_12B4EC(s16 arg0, s16 arg1) {
struct Blk *p;
s16 i;
s16 j;
u8 k;
p = (struct Blk *)fn_1_36AD0() + arg0;
k = arg1 % 4;
for (i = 0; i < 3; i++) {
for (j = 0; j < 1; j++) {
p->e[i].v[j] = fn_1_151BE8(p->e[i].b, k + j);
}
}
}
/* fzgx:end fn_1_12B4EC */

/* fzgx:begin fn_1_12B5B4 */

typedef struct {
    u32 unk_0;
    u32 pad_4;
} Fn_1_12B5B4Entry;

typedef struct {
    u8 pad_0[0x81A8];
    Fn_1_12B5B4Entry unk_81A8[3];
} Fn_1_12B5B4Data;

#pragma opt_unroll_loops off
void fn_1_12B5B4(s16 arg0, s16 arg1)
{
    Fn_1_12B5B4Data* data = (Fn_1_12B5B4Data*)fn_1_36AD0() + arg0;
    s16 i = 0;
    while (i < 3) {
        data->unk_81A8[i].unk_0 =
            lbl_1_bss_8B2E0.colors[arg0][(s16)(arg1 % 4)][i];
        i++;
    }
}
#pragma opt_unroll_loops reset
/* fzgx:end fn_1_12B5B4 */

/* fzgx:begin fn_1_12B664 */
#include "game/pad.h"

typedef struct {
    u8 unk_0;
    u8 pad_1[3];
    u32 unk_4[1];
} Pair_12B664;

typedef struct {
    u8 pad_0[0x81A4];
    Pair_12B664 pairs[3];
    u8 pad_81BC[0x4];
} Big_12B664;

#define WRAP(v) ((v) > 3 ? 0 : ((v) < 0 ? 3 : (v)))

void fn_1_12B664(s16 idx, MachineMenu *obj, MachinePlayerState *slots)
{
    u32 mask;
    s16 sel;
    s16 old;
    s16 i;
    s16 j;
    s16 k;
    s32 t;
    s32 n;
    Big_12B664 *big;
    u32 *src;
    u8 c;
    struct { s16 value; } m;
    u16 *buttons;

    if (obj->flags & 0x02000000) {
        return;
    }
    mask = 0;

    if (lbl_1_bss_8B3A0.unk_94 & 0x40000000) {
        for (i = 0; (t = i) <= 3; i++) {
            n = obj->slots[idx].selection;
            if (n & (1 << t)) {
                sel = i;
            }
        }
        buttons = &lbl_1_bss_9F8[0].held.buttons;
        buttons += (s32)idx * 10;
        if ((*(buttons += 5) >> 4) & 1) {
            t = sel + 1;
            sel = WRAP(t);
            fn_1_A2D84(0xA9010000);
        } else if ((*buttons >> 5) & 1) {
            t = sel - 1;
            sel = WRAP(t);
            fn_1_A2D84(0xA9010000);
        }
    } else {
        for (i = 0; (t = i) <= 3; i++) {
            n = obj->slots[idx].selection;
            if (n & (1 << t)) {
                sel = i;
            }
        }
        old = sel;
        buttons = &lbl_1_bss_9F8[0].held.buttons;
        buttons += (s32)idx * 10;
        if ((*(buttons += 9) >> 8) & 1) {
            t = sel + 1;
            sel = WRAP(t);
        }
        if ((*buttons >> 9) & 1) {
            t = sel - 1;
            sel = WRAP(t);
        }
        if (sel != old) {
            fn_1_A2D84(0xA9010000);
        }
    }

    if (lbl_1_bss_8B3A0.unk_94 & 0x00800000) {
        for (j = 0; (t = j) <= 3; j++) {
            for (k = 0; k < 4; k++) {
                if (k != idx) {
                    if (slots[k].state == 2 || slots[k].state == 1) {
                        if (obj->slots[k].id == obj->slots[idx].id) {
                            n = obj->slots[k].selection;
                            if (n == (1 << t)) {
                                mask |= (1 << t);
                            }
                        }
                    }
                }
            }
        }
        if (mask & (1 << sel)) {
            for (i = 0; (t = i) <= 3; i++) {
                if (!(mask & (1 << t))) {
                    sel = i;
                    break;
                }
            }
        }
    }

    if (obj->slots[idx].id == 0x31) {
        n = (s16)(fn_1_8623C());
        big = (Big_12B664 *)fn_1_36AD0();
        c = sel % 4;
        {
            struct { s16 value; } outer;
            for (outer.value = 0; outer.value < 3; outer.value++) {
                for (m.value = 0; m.value < 1; m.value++) {
                    big[n].pairs[outer.value].unk_4[m.value] = fn_1_151BE8(big[n].pairs[outer.value].unk_0, c + m.value);
                }
            }
        }
    } else if (obj->slots[idx].id > 0x28) {
        if (obj->flags & 0x40000000) {
            n = (s16)(fn_1_8623C());
            big = (Big_12B664 *)fn_1_36AD0();
            big += n;
            src = lbl_1_bss_8B2E0.colors[n][(s16)(sel % 4)];
            for (k = 0; k < 3; k++) {
                for (m.value = 0; m.value < 1; m.value++) {
                    big->pairs[k].unk_4[m.value] = src[k];
                }
            }
        } else {
            big = (Big_12B664 *)fn_1_36AD0();
            big += idx;
            src = lbl_1_bss_8B2E0.colors[idx][(s16)(sel % 4)];
            for (k = 0; k < 3; k++) {
                for (m.value = 0; m.value < 1; m.value++) {
                    big->pairs[k].unk_4[m.value] = src[k];
                }
            }
        }
    }
    obj->slots[idx].selection = 1 << sel;
}
/* fzgx:end fn_1_12B664 */

/* fzgx:begin fn_1_12BB18 */
char lbl_1_data_40798[] = "SEL_WAIT";
const char *lbl_1_data_407BC[] = { lbl_1_data_40798, "SEL_WAIT_01", "SEL_WAIT_02" };

const char *lbl_1_data_409C8[] = {
    "NON",
    "MASTER RECV",
    "MASTER SEND",
    "SLAVE SEND",
    "SLAVE RECV",
    "INIT",
    "TEST",
    "TESTEND",
    "SETUP",
    "SETUP_DONE",
    "SETUP_COUNTER",
    "SETUP_CNT_DONE",
    "UNLINK",
    "COIN",
    "ENTRY_WAIT",
    "CHALLENGER",
    "CHALLENGER_OK",
    "ENTRY",
    "ENTRY_OK",
    "SINGLECHECK",
    "SINGLECHECK_OK",
    "COURSE",
    "COURSE_OK",
    "COURSE_DATA",
    "COURSE_DATA_OK",
    "MACHINE",
    "MACHINE_OK",
    "CONFIG",
    "CONFIG_OK",
    "COUNTERADJUST",
    "LINKWAIT",
    "LINKWAITOK",
    "LINKSEL",
    "LINKDELIVERYSTART",
    "LINKDELIVERY",
    "LINKDELIVERYOK",
    "LINKSELOK",
    "COURSEVIEW",
    "COURSEVIEW_OK",
    "LINKREQ",
    "LINKSTANDBY",
    "LINKOK",
    "LINK",
    "PAUSE",
    "ERROR",
};

char lbl_1_data_40A7C[] = "SelS_MachineConfigDisp";
char vehicleDir[] = "vehicle/";
char commonTexture[] = "carcmntex.tpl";
char parentDir[] = "..";
char robExec[] = "RobExec";
char characterDir[] = "/chara/arc/";
char selectionSuffix[] = "_sel";
char suffix3000[] = "_3000";
char suffix1000[] = "_1000";
char suffix500[] = "_500";
char archiveSuffix[] = ".arc.lz";
char selectionFile[] = "sel_static.c";
char allocNull[] = "sels_rob_arc_alloc: Pointer is NULL.\n";
char allocFull[] = "sels_rob_arc_alloc: load_rob is full.\n";
char getIdNull[] = "sels_rob_arc_get_id: Pointer is NULL.\n";
char freeNull[] = "sels_rob_arc_free: Pointer is NULL.\n";
u32 lbl_1_data_40BA0[4] = { 0, 1, 2, 3 };
char lbl_1_data_40BB0[] = "SEL_END";
char lbl_1_data_40BB8[] = "SEL_DEC";
char lbl_1_data_40BC0[] = "SelS_MiniStageDisp";

#include "game/pad.h"

typedef struct {
    u8 pad_0[0x8];
    /* re-read at every test: the pad state is refreshed asynchronously */
    volatile u16 held;
    u8 pad_A[0x6];
    u16 repeat;
    u16 trigger;
} fn_1_12BB18_Input;

typedef struct {
    s8 x;
    u8 pad_1[0xF];
} fn_1_12BB18_Stick;

#define FN_1_12BB18_INPUT ((fn_1_12BB18_Input *)&lbl_1_bss_9F8)
#define FN_1_12BB18_STICK ((fn_1_12BB18_Stick *)lbl_1_bss_A48)
#define FN_1_12BB18_BIT(v, n) (((v) >> (n)) & 1)

s32 fn_1_12BB18(Fn12E0B8_Car *cars, fn_1_12BB18_Car2 *cars2, MachineMenu *data,
                MachinePlayerState *states, s32 force) {
    s16 i;
    s16 id;
    s8 delta;
    s32 level;
    s8 x;
    MachinePlayerState *st;
    Fn12E0B8_Car *car;
    fn_1_12BB18_Car2 *car2;
    s16 count;

    count = 0;
    if (fn_1_4C10() != 0) {
        return 0;
    }
    for (i = 0; i < 4; i++) {
        st = &states[i];
        car = &cars[i];
        car2 = &cars2[i];
        id = data->slots[i].id;
        if (id == -1) {
            continue;
        }
        if (st->state == 0) {
            if (PPC_RLWNM(data->mask, (i + 1) & 31, 31, 31) &&
                FN_1_12BB18_BIT(FN_1_12BB18_INPUT[i].held, 9) &&
                (!(lbl_1_bss_8B3A0.unk_94 & 0x40000000) || (lbl_1_bss_8B3A0.unk_94 & 0x4000))) {
                if (lbl_1_bss_960 == 1) {
                    fn_1_A2D84(0xA9010200);
                }
                return -1;
            }
            fn_1_12E0B8(i, id, car, (Fn12E0B8_Car *)car2, 1, lbl_1_data_407BC, 3);
        } else {
            lbl_1_bss_8B3A0.unk_129 = 0;
            if (FN_1_12BB18_BIT(FN_1_12BB18_INPUT[i].held, 9) &&
                (!(lbl_1_bss_8B3A0.unk_94 & 0x40000000) || (lbl_1_bss_8B3A0.unk_94 & 0x4000))) {
                fn_1_12E0B8(i, id, car, (Fn12E0B8_Car *)car2, 0, lbl_1_data_407BC, 3);
                fn_1_12C0EC((fn_1_12C0EC_FnData *)st);
                fn_1_A2D84(0xA9010200);
                fn_1_12F150(i, 8, 0);
            } else if (st->state == 2) {
                if (force != 0 || fn_1_467F4() == 0) {
                    count++;
                }
                continue;
            } else if (st->state == 1) {
                if (!(lbl_1_bss_8B3A0.unk_94 & 0x80000000)) {
                    if (FN_1_12BB18_BIT(FN_1_12BB18_INPUT[i].held, 8) &&
                        (force != 0 || fn_1_467F4() == 0)) {
                        st->state = 2;
                    }
                } else if (FN_1_12BB18_BIT(FN_1_12BB18_INPUT[i].held, 8)) {
                    st->state = 2;
                }
                if (st->state == 2) {
                    count++;
                }
                continue;
            }
        }

        x = FN_1_12BB18_STICK[i].x;
        if (PPC_ABS(x) == 72) {
            delta = (x < 0) ? -3 : 3;
        } else if (PPC_ABS(x) > 60) {
            delta = (x < 0) ? -2 : 2;
        } else if (PPC_ABS(x) > 40) {
            delta = (x < 0) ? -1 : 1;
        } else if (FN_1_12BB18_BIT(FN_1_12BB18_INPUT[i].trigger, 0)) {
            delta = -1;
        } else if (FN_1_12BB18_BIT(FN_1_12BB18_INPUT[i].trigger, 1)) {
            delta = 1;
        } else {
            delta = 0;
        }
        level = data->level[i] + delta;
        (&lbl_1_bss_8B3A0.unk_9F)[i] = (level < 0) ? 0 : ((level > 100) ? 100 : level);
        if (FN_1_12BB18_BIT(FN_1_12BB18_INPUT[i].repeat, 0)) {
            level = (&lbl_1_bss_8B3A0.unk_9F)[i] - 1;
            (&lbl_1_bss_8B3A0.unk_9F)[i] = (level < 0) ? 0 : ((level > 100) ? 100 : level);
        }
        if (FN_1_12BB18_BIT(FN_1_12BB18_INPUT[i].repeat, 1)) {
            level = (&lbl_1_bss_8B3A0.unk_9F)[i] + 1;
            (&lbl_1_bss_8B3A0.unk_9F)[i] = (level < 0) ? 0 : ((level > 100) ? 100 : level);
        }
        fn_1_A5344((&lbl_1_bss_8B3A0.unk_9F)[i], i);
        fn_1_12B664(i, data, st);
        if (FN_1_12BB18_BIT(FN_1_12BB18_INPUT[i].held, 8) || fn_1_12F228() != 0) {
            if (st->state == 0) {
                fn_1_12F1E8(0);
                st->state = 1;
                fn_1_12ECA8(i, id, car, car2, st);
                fn_1_12F150(i, 7, 1);
                if (fn_1_D6698() || !fn_1_D6690()) {
                    fn_1_A2D84(0xA9010100);
                }
            }
        }
    }
    if (count >= data->slots[0].needed) {
        fn_1_12F17C();
        return 1;
    }
    return 0;
}
/* fzgx:end fn_1_12BB18 */

/* fzgx:begin fn_1_12BF7C */
typedef struct {
    u8 pad[0x94];
    u32 unk94;
} GlobalState;

void fn_1_12BF7C(void *arg, s16 count, u32 a, u32 b) {
    u8 *p;
    s16 i;

    if ((((GlobalState *)&lbl_1_bss_8B3A0)->unk94 & 0x80000000) == 0) {
        p = arg;
        i = 0;
        while (i < count) {
            fn_1_8CED0(p, a, b);
            fn_1_8D0A4(p);
            p += 100;
            i++;
        }
    }
}
/* fzgx:end fn_1_12BF7C */

/* fzgx:begin fn_1_12C000 */
void fn_1_12C000(void *arg, s16 count) {
    u8 *p;
    s16 i;

    p = arg;
    i = 0;
    while (i < count) {
        fn_1_8D168(p);
        p += 100;
        i++;
    }
}
/* fzgx:end fn_1_12C000 */

/* fzgx:begin fn_1_12C060 */
typedef struct fn_1_12C060_FnData fn_1_12C060_FnData;

struct fn_1_12C060_FnData {
    u16 unk0;
    u32 unk4;
    u8 unk8;
    u8 pad9[3];
    u8 (*unkC)(fn_1_12C060_FnData *, u32);
    u32 unk10;
    s32 (*unk14)(fn_1_12C060_FnData *, u32);
    u32 unk18;
};

s32 fn_1_12C060(fn_1_12C060_FnData *arg) {
    if (arg->unk8 == 0) {
        return 0;
    }
    if (arg->unkC(arg, arg->unk10) == 1) {
        arg->unk8 = 0;
        arg->unk4 = 0;
        return arg->unk14(arg, arg->unk18);
    }
    arg->unk4++;
    return 0;
}
/* fzgx:end fn_1_12C060 */

/* fzgx:begin fn_1_12C0EC */

void fn_1_12C0EC(fn_1_12C0EC_FnData *arg) {
    arg->unk18 = 0;
    arg->unk14 = 0;
    arg->unk10 = 0;
    arg->unkC = 0;
    arg->unk8 = 0;
    arg->unk4 = 0;
    arg->unk0 = 0;
}
/* fzgx:end fn_1_12C0EC */

/* fzgx:begin fn_1_12C110 */
/* The active table holds four custom machines or nine alternate records. */
typedef struct {
    u32 flags;
    u8 pad_4;
    u8 id;
    u8 pad_6[0x81A0 - 6];
    u8 kind;
    u8 pad_81A1[0x1F];
} MachineRecord;

void fn_1_12C110(Car_12C110 *cars, s16 arg1, s16 arg2) {
    s16 found;
    s16 j;
    Slot_12C110 slot;
    Car_12C110 *car;
    MachineMenu *menu;
    s16 i;
    MachineRecord *recs;
    s16 k;
    s16 id;

    recs = fn_1_12F118();
    for (i = 0; i < 41; i++) {
        found = -1;
        for (j = 0; j < 4; j++) {
            id = ((MachineMenu *)&lbl_1_bss_8B3A0)->slots[j].id;
            if (id == i) {
                found = i;
                break;
            }
        }
        if (found != -1) {
            fn_1_80058(found, (u8 *)(Slot_12C110 *)(&slot));
            slot.unk_8 = 0;
            slot.unk_8 |= 1 << arg1;
            slot.unk_4 = 1 << arg2;
            car = &cars[found];
            if (car->unk_324 != -1) {
                fn_1_12A2D0(car->unk_324);
                fn_1_12A2B8(1);
            }
            fn_1_12AB38(vehicleDir);
            if (lbl_1_bss_6D82C == NULL) {
                lbl_1_bss_6D82C = fn_1_12AC00(commonTexture);
            }
            fn_1_80270(&slot, car);
            fn_1_12AB38(parentDir);
            fn_1_12A2B8(0);
        }
    }

    menu = (MachineMenu *)&lbl_1_bss_8B3A0;
    if (menu->flags & 0x02000000) {
        return;
    }
    for (i = 0; i < 41; i++) {
        found = -1;
        if (menu->flags & 0x40000000) {
            if (menu->slots[0].id == i) {
                found = i;
            }
            if (menu->slots[0].id > 40 && (recs[fn_1_8623C()].flags & 0x80000000) &&
                !(recs[fn_1_8623C()].flags & 0x40000000) && i == recs[fn_1_8623C()].kind) {
                found = i;
            }
            for (j = 1; j < 4; j++) {
                id = ((MachineMenu *)&lbl_1_bss_8B3A0)->slots[j].id;
                if (id == i || i == 4 || i == 5 || i == 6 || i == 2) {
                    found = i;
                    break;
                }
            }
        } else {
            for (j = 0; j < 4; j++) {
                id = ((MachineMenu *)&lbl_1_bss_8B3A0)->slots[j].id;
                if (id == i) {
                    found = i;
                    break;
                }
                if (id > 40 && (recs[j].flags & 0x80000000) &&
                    !(recs[j].flags & 0x40000000) && i == recs[j].kind) {
                    found = i;
                    break;
                }
            }
        }
        if (found != -1) {
            fn_1_80058(found, (u8 *)(Slot_12C110 *)(&slot));
            slot.unk_8 = 0;
            for (k = 0; k < 4; k++) {
                slot.unk_8 |= 1 << (arg1 + k);
            }
            slot.unk_4 = 0;
            fn_1_12AB38(vehicleDir);
            fn_1_80270(&slot, &cars[found]);
            fn_1_12AB38(parentDir);
        }
    }
}
/* fzgx:end fn_1_12C110 */

/* fzgx:begin fn_1_12C47C */
void fn_1_12C47C(void *arg0, void *arg1, s32 arg2) {
    void *entry;
    void *obj;
    u32 mask;
    s16 i;

    if ((lbl_1_bss_8B3A0.unk_94 & 0x02000000) != 0) {
        return;
    }
    entry = arg1;
    obj = arg0;
    i = 0;
    mask = 1 << arg2;
    while (i < 4) {
        if (((*(u32 *)entry & ((u32)1 << 31)) != 0) &&
            ((*(u32 *)entry & ((u32)1 << 30)) != 0)) {
            fn_1_14DB48( (u32 *)(void *)(entry), obj, mask);
        }
        entry = (u8 *)entry + 0x81c0;
        obj = (u8 *)obj + 0xa20;
        i++;
    }
}
/* fzgx:end fn_1_12C47C */

/* fzgx:begin fn_1_12C524 */

void fn_1_12C524(void *arg) {
    struct { s16 value; } j;
    u8 *q;
    u8 *p;
    s16 i;
    p = arg;
    i = 0;
    while (i < 41) {
        if (*(s8 *)(p + 0x328) >= 0 && *(s8 *)(p + 0x328) <= 40) {
            j.value = 0;
            q = p;
            while (j.value < 4) {
                if (*(s16 *)(p + 0x3b8) % 4 != j.value) {
                    if (*(struct Sig_fn_80071718_fn_80071718_Arg0 **)(q + 0x37c)) {
                        fn_80071718( (void *)(struct Sig_fn_80071718_fn_80071718_Arg0 *)(*(struct Sig_fn_80071718_fn_80071718_Arg0 **)(q + 0x37c)));
                        *(struct Sig_fn_80071718_fn_80071718_Arg0 **)(q + 0x37c) = 0;
                    }
                }
                q += 4;
                j.value++;
            }
        }
        p += 0x440;
        i++;
    }
}
/* fzgx:end fn_1_12C524 */

/* fzgx:begin fn_1_12C5E4 */
typedef struct {
    u8 pad0[0x328];
    s8 flag;
    u8 pad329[0x37c - 0x329];
    void *items[4];
    u8 pad38c[0x3b8 - 0x38c];
    s16 values[4];
    u8 pad3c0[0x440 - 0x3c0];
} fn_1_12C5E4_FnData;

void fn_1_12C5E4(fn_1_12C5E4_FnData *arg) {
    fn_1_12C5E4_FnData *base;
    struct { s16 value; } outer;
    fn_1_12C5E4_FnData *p;
    struct { s16 value; } inner;
    fn_1_12C5E4_FnData *q;
    void *zero;
    s8 tmp_ra2;

    base = arg;
    outer.value = 0;
    p = base;
    zero = 0;
    while (outer.value < 0x29) {
        tmp_ra2 = p->flag;
        if (tmp_ra2 >= 0 && tmp_ra2 <= 0x28) {
            inner.value = 0;
            q = p;
            while (inner.value < 4) {
                if ((p->values[0] % 4) != inner.value && q->items[inner.value] != 0) {
                    fn_80071718(q->items[inner.value]);
                    q->items[inner.value] = zero;
                }
                inner.value++;
            }
        }
        p++;
        outer.value++;
    }
    fn_80008BEC(base, 0, (u32)((void *)((u32)0x10000 - 0x51C0)));
}
/* fzgx:end fn_1_12C5E4 */

/* fzgx:begin fn_1_12C6BC */
void fn_1_12C6BC(void *arg) {
    u8 *p;
    s16 i;

    p = arg;
    i = 0;
    while (i < 9) {
        fn_1_14DBCC(p);
        p += 0xa20;
        i++;
    }
}
/* fzgx:end fn_1_12C6BC */

/* fzgx:begin fn_1_12C710 */
s16 fn_1_12C710(int arg) {
    s16 i;

    switch (arg) {
    case 0x15:
    case 0x29:
        return 0x15;
    case 0x21:
    case 0x2a:
    case 0x2b:
        return 0x21;
    }

    i = 0;
    while (i < 0x29) {
        if (arg == fn_1_12C930(i)) {
            return i;
        }
        i++;
    }
    return -1;
}
/* fzgx:end fn_1_12C710 */

/* fzgx:begin fn_1_12C7B8 */
s16 fn_1_12C7B8(s16 arg) {
    MachineRecord *table;
    s16 i;

    if (arg < 0x29) {
        return arg;
    }

    table = fn_1_12F118();
    if (table == 0) {
        return 6;
    }

    if (table != fn_1_36AD0()) {
        for (i = 0; i < 9; i++) {
            if (table[i].id == arg) {
                return table[i].kind;
            }
        }
    } else if (arg >= 0x32 && arg <= 0x35) {
        return table[arg - 0x32].kind;
    } else if (arg >= 0x36 && arg <= 0x39) {
        return table[arg - 0x36].kind;
    } else {
        for (i = 0; i < 4; i++) {
            if (table[i].id == arg) {
                return table[i].kind;
            }
        }
    }

    return 6;
}
/* fzgx:end fn_1_12C7B8 */

/* fzgx:begin fn_1_12C930 */
s16 fn_1_12C930(s16 arg0) {
    MachineMapping table = lbl_1_rodata_8180;
    if (arg0 < 0) {
        return 1;
    }
    return table.values[fn_1_12C7B8(arg0)];
}
/* fzgx:end fn_1_12C930 */

/* fzgx:begin fn_1_12CB04 */
s16 fn_1_12CB04(s16 arg) {
    switch (fn_1_12C7B8(arg)) {
    case 0x15:
        return 1;
    case 0x21:
        return 2;
    }

    return 0;
}
/* fzgx:end fn_1_12CB04 */

/* fzgx:begin fn_1_12CCB0 */
s16 fn_1_12CCB0(s16 arg0, s16 arg1) {
    switch (fn_1_12C7B8(arg0)) {
    case 0x15:
        switch (arg1) {
        case 0:
            return 0x29;
        default:
            return -1;
        }
    case 0x21:
        switch (arg1) {
        case 0:
            return 0x2a;
        case 1:
            return 0x2b;
        }
        return -1;
    }
    return -1;
}
/* fzgx:end fn_1_12CCB0 */

/* fzgx:begin fn_1_12CEA8 */
static inline u32 get_kind(u32 arg0) {
    MachineRecord *base;
    s16 i;
    if ((s16)arg0 < 41)
        return arg0;
    base = fn_1_12F118();
    if (!base)
        return 6;
    if ((u8 *)base != fn_1_36AD0()) {
        for (i = 0; i < 9; i++) {
            if ((s16)arg0 == base[i].id)
                return base[i].kind;
        }
    } else {
        if ((s16)arg0 >= 50 && (s16)arg0 <= 53)
            return base[(s16)arg0 - 50].kind;
        if ((s16)arg0 >= 54 && (s16)arg0 <= 57)
            return base[(s16)arg0 - 54].kind;
        for (i = 0; i < 4; i++) {
            if ((s16)arg0 == base[i].id)
                return base[i].kind;
        }
    }
    return 6;
}

static inline s16 get_item(u32 arg0, s16 i) {
    switch ((s16)get_kind(arg0)) {
    case 21:
        switch (i) {
        case 0: return 41;
        default: return -1;
        }
    case 33:
        switch (i) {
        case 0: return 42;
        case 1: return 43;
        default: return -1;
        }
    default: return -1;
    }
}

static inline s16 get_count(u32 arg0) {
    switch ((s16)get_kind(arg0)) {
    case 21: return 1;
    case 33: return 2;
    default: return 0;
    }
}

#pragma opt_dead_assignments off
void fn_1_12CEA8(u32 arg0, u32 arg1, u32 arg2, u32 arg3, s32 arg4) {
    u32 v9;
    u32 v1;
    u32 v2;
    s32 v3;
    s32 v4;
    s32 v5;
    u32 v6;
    u32 v7;
    u32 v8;
    s16 v0;
    s32 item;
    v0 = arg0;
    v1 = v0 - 50;
    v2 = 0x81c0;
    v3 = v1 * v2;
{
    s32 fzgx_loop_v5_2101;
    v4 = (v0 - 54) * v2;
    fzgx_loop_v5_2101 = 0;
    v6 = v2;
    v7 = arg1;
    v8 = 0;
    v9 = arg1;
    while ((s16)fzgx_loop_v5_2101 < get_count(arg0)) {
        item = get_item(arg0, fzgx_loop_v5_2101);
        if (item != -1) {
            if (arg4) {
                fn_1_12D354((void *)item, (void *)arg2, (void *)v9);
                fn_1_8F198((void *)v9, item, arg2, arg3);
            } else {
                fn_1_8F45C((Fn1_8F45C_Object *)v9, item, arg2, arg3);
            }
        }
        v9 += 0x4e0;
        fzgx_loop_v5_2101++;
    }
    v5 = fzgx_loop_v5_2101;
}
}
#pragma opt_dead_assignments reset
/* fzgx:end fn_1_12CEA8 */

/* fzgx:begin fn_1_12D254 */
char *fn_1_12D254(s32 machine, s32 mode) {
    const char *value;

    value = ((const char **)lbl_1_data_20D1C)[machine];
    strcpy(lbl_1_bss_8B4EC, characterDir);
    strcat(lbl_1_bss_8B4EC, value);
    strcat(lbl_1_bss_8B4EC, selectionSuffix);

    switch (mode) {
    case 0x40000000:
        strcat(lbl_1_bss_8B4EC, suffix3000);
        break;
    case 0x20000000:
        strcat(lbl_1_bss_8B4EC, suffix1000);
        break;
    case 0x10000000:
        strcat(lbl_1_bss_8B4EC, suffix500);
        break;
    }

    strcat(lbl_1_bss_8B4EC, archiveSuffix);
    return lbl_1_bss_8B4EC;
}
/* fzgx:end fn_1_12D254 */

/* fzgx:begin fn_1_12D354 */
// Registers an object in the first available archive slot and reports overflow.
void fn_1_12D354(void *arg0, void *arg1, void *arg2) {
    u32 slot;

    if (arg2 == 0) {
        OSPanic(selectionFile, 0x388, allocNull);
    }

    for (slot = 0; slot < 12; slot++) {
        if (lbl_1_bss_8B56C.entries[slot].key == 0) {
            lbl_1_bss_8B56C.entries[slot].key = arg2;
            lbl_1_bss_8B56C.entries[slot].handle = 0;
            return;
        }
    }

    OSPanic(selectionFile, 0x394, allocFull);
}
/* fzgx:end fn_1_12D354 */

/* fzgx:begin fn_1_12D404 */
static inline void startChildTasks(s16 id, u8 *objects, s32 *handles, u32 priority, u32 manager) {
    s16 j;

    for (j = 0; j < fn_1_12CB04(id); j++) {
        if (fn_1_12CCB0(id, j) != -1) {
            fn_1_435C((void *)manager);
            handles[j] = fn_1_3F8C(robExec, fn_1_8F62C, objects + j * 0x4E0, priority);
        }
    }
}

void fn_1_12D404(u8 *machines, u8 *children, u32 mask, u32 heap,
                 s32 *handles, s32 (*childHandles)[2], u32 priority, u32 mask2,
                 s32 tracked, const char **names, u32 count) {
    s32 slotOffset;
    u8 *machine;
    s32 *handle;
    u8 *child;
    s32 (*childHandle)[2];
    u32 taskPriority;
    u32 playerMask;
    s16 player;
    s16 id;
    s32 value;
    slotOffset = 0;
    machine = machines;
    handle = handles;
    child = children;
    childHandle = childHandles;
    taskPriority = priority;
    priority = heap;

    player = 0;

    while (player < 4) {
        id = ((MachineMenuSlot *)((u8 *)&lbl_1_bss_8B3A0 + slotOffset))->id;
        playerMask = mask;
        if (id != -1) {
            if (id == 33 && mask > 0x10000000) {
                if (lbl_1_bss_960 == 2 || mask != 0x80000000) playerMask >>= 1;
            }
            if (id == 21 && playerMask > 0x10000000) {
                if (lbl_1_bss_960 == 2 || playerMask != 0x80000000) playerMask >>= 1;
            }
            value = fn_1_12C930(id);
            if (tracked) {
                fn_1_12D354((void *)value, (void *)playerMask, machine);
                fn_1_8F198(machine, value, playerMask, mask2);
            } else {
                fn_1_8F45C((Fn1_8F45C_Object *)(machine), value, playerMask, mask2);
            }
            fn_1_435C((void *)priority);
            *handle = fn_1_3F8C(robExec, fn_1_8F62C, machine, taskPriority);
            fn_1_12CEA8(id, (u32)child, playerMask, mask2, tracked);
            startChildTasks(id, child, *childHandle, taskPriority, priority);
            fn_1_12E0B8(player, id, (Fn12E0B8_Car *)(machine), (Fn12E0B8_Car *)(child), 0, names, 1);
        }

        slotOffset += sizeof(MachineMenuSlot);
        machine += 0x4E0;
        handle++;
        child += 0x9C0;
        childHandle++;
        player++;
    }
}
/* fzgx:end fn_1_12D404 */

/* fzgx:begin fn_1_12DAEC */
static inline s32 findHandle(void *key) {
    int i;

    if (key == NULL) {
        OSPanic(selectionFile, 0x39D, getIdNull);
    }
    for (i = 0; i < 12; i++) {
        if (lbl_1_bss_8B56C.entries[i].key == key) {
            return lbl_1_bss_8B56C.entries[i].handle;
        }
    }
    return -1;
}

static inline void clearHandle(void *key) {
    int i;

    if (key == NULL) {
        OSPanic(selectionFile, 0x3B2, freeNull);
    }
    for (i = 0; i < 12; i++) {
        if (lbl_1_bss_8B56C.entries[i].key == key) {
            lbl_1_bss_8B56C.entries[i].key = NULL;
            lbl_1_bss_8B56C.entries[i].handle = -1;
            return;
        }
    }
}

static inline void releaseObject(fn_1_12DAEC_Object *obj, s32 tracked) {
    if (tracked) {
        if (findHandle(obj) != -1) {
            fn_1_8F494(obj);
            clearHandle(obj);
        }
    } else {
        fn_1_8F494(obj);
    }
}

static inline void releaseHandle(void *owner, s32 *handle) {
    if (*handle != -1) {
        fn_1_435C(owner);
        fn_1_426C(*handle);
        *handle = -1;
    }
}

static inline void releaseObjects(fn_1_12DAEC_Object *objs, s16 n, s32 tracked) {
    s16 j;

    for (j = 0; j < n; j++) {
        releaseObject(&objs[j], tracked);
    }
}

void fn_1_12DAEC(fn_1_12DAEC_Object *objs, fn_1_12DAEC_Object *subObjs, u32 arg2, void *owner, s32 *handles, s32 *subHandles, s32 tracked) {
    struct { MachineMenuSlot *value; } slot;
    s32 *handle;
    fn_1_12DAEC_Object *obj0;
    s32 *subHandle;
    fn_1_12DAEC_Object *subObj;
    s16 i;
    s16 n_2;
    s16 j;
    s16 id;
    s16 n;
    s32 *h;

    slot.value = (MachineMenuSlot *)&lbl_1_bss_8B3A0;
    handle = handles;
    obj0 = objs;
    subHandle = subHandles;
    subObj = subObjs;
    for (i = 0; i < 4; i++) {
        id = slot.value->id;
        if (id != -1) {
            releaseHandle(owner, handle);
            releaseObject(obj0, tracked);

            n = fn_1_12CB04(id);
            h = subHandle;
            for (j = 0; j < n; j++) {
                releaseHandle(owner, h);
                h++;
            }

            n_2 = fn_1_12CB04(id);
            releaseObjects(subObj, n_2, tracked);
        }
        slot.value++;
        handle++;
        obj0++;
        subHandle += 2;
        subObj += 2;
    }
}

/* fzgx:end fn_1_12DAEC */

/* fzgx:begin fn_1_12E0B8 */
typedef unsigned short u16;
typedef struct {
u8 pad_0[0x19];
u8 unk_19;
} fn_1_12E0B8_Obj_1_bss_8B3A0_AtA4;
typedef struct {
s16 unk_0;
u8 pad_2[0x2];
s16 unk_4;
u8 pad_6[0x2];
s16 unk_8;
u8 pad_A[0x4];
s16 unk_E;
u8 pad_10[0x4];
u8 unk_14;
u8 pad_15[0x19];
s16 unk_2E;
u8 pad_30[0x5C];
s16 unk_8C;
u8 pad_8E[0x2];
s16 unk_90;
s16 unk_92;
u32 unk_94;
u8 pad_98[0x6];
u8 unk_9E;
u8 unk_9F;
u8 pad_A0[0x4];
fn_1_12E0B8_Obj_1_bss_8B3A0_AtA4 *unk_A4;
u8 pad_A8[0x8];
s16 unk_B0;
s16 unk_B2;
u8 pad_B4[0xC];
s16 unk_C0;
s16 unk_C2;
u8 pad_C4[0xC];
s16 unk_D0;
s16 unk_D2;
u8 pad_D4[0xC];
u32 unk_E0;
u32 unk_E4;
u32 unk_E8;
u32 unk_EC;
u32 unk_F0;
u32 unk_F4;
u32 unk_F8;
u32 unk_FC;
u32 unk_100;
u32 unk_104;
u32 unk_108;
u32 unk_10C;
u32 unk_110;
u32 unk_114;
u32 unk_118;
u32 unk_11C;
u32 unk_120;
u32 unk_124;
u8 unk_128;
u8 unk_129;
u8 pad_12A[0x2];
s16 unk_12C;
s16 unk_12E;
s16 unk_130;
s16 unk_132;
s16 unk_134;
s16 unk_136;
s16 unk_138;
s16 unk_13A;
s16 unk_13C;
u8 pad_13E[0x2];
u32 unk_140;
u8 pad_144[0x2];
s16 unk_146;
s16 unk_148;
u8 pad_14A[0x2];
} fn_1_12E0B8_Obj_1_bss_8B3A0;

static inline u32 fn_1_12E0B8_pick(s16 slot, Fn12E0B8_Car *car, const char **names, u32 index, fn_1_12E0B8_Obj_1_bss_8B3A0 *mgr) {
u8 table8[8] = { 0, 0, 0, 1, 0, 0, 0, 2 };
u8 table3[3] = { 1, 0, 2 };
u32 cnt;
if ((u8)index == 1) {
index = fn_1_41488(car->names->strings, names[0]);
} else {
do {
if (mgr->unk_94 & 0x40000000) {
index = fn_1_41488(car->names->strings, names[table3[lbl_1_data_40BA0[slot] % 3]]);
cnt = lbl_1_data_40BA0[slot] + 1;
lbl_1_data_40BA0[slot] = (cnt > 3) ? 0 : cnt;
} else {
index = fn_1_41488(car->names->strings, names[table8[lbl_1_data_40BA0[slot] % 8]]);
cnt = lbl_1_data_40BA0[slot] + 1;
lbl_1_data_40BA0[slot] = (cnt > 8) ? 0 : cnt;
}
} while (index == 0xFFFFFFFF);
}
return index;
}
void fn_1_12E0B8(s16 slot, s16 id, Fn12E0B8_Car *car, Fn12E0B8_Car *others, s32 check, const char **names, u32 index) {
fn_1_12E0B8_Obj_1_bss_8B3A0 *mgr;
s16 i;
if (id == -1 || car == ((void *)0) ) {
return;
}
mgr = &(*((fn_1_12E0B8_Obj_1_bss_8B3A0 *)&lbl_1_bss_8B3A0));
if (mgr->unk_94 & 0x80000000) {
return;
}
if (check == 1) {
if ((s32)fn_1_95120(car->event) == 0) {
return;
}
}
index = fn_1_12E0B8_pick(slot, car, names, index, mgr);
fn_1_933D8(car, car->event, index);
car->flags &= 0x7FFFFFFF;
for (i = 0; i < fn_1_12CB04(id); i++) {
fn_1_933D8(&others[i], others[i].event, index);
others[i].flags &= 0x7FFFFFFF;
}
}
/* fzgx:end fn_1_12E0B8 */

/* fzgx:begin fn_1_12E424 */
// Reports whether the archive state is active, otherwise querying the supplied entry.
u8 fn_1_12E424(void *arg0, u8 *arg1) {
    if (lbl_1_bss_8B3A0.unk_94 & (1u << 31)) {
        return 1;
    }
    return fn_1_95120(arg1 + 0x148);
}
/* fzgx:end fn_1_12E424 */

/* fzgx:begin fn_1_12E468 */

struct fn_1_12E468_Copy160 { u32 a[40]; };
struct fn_1_12E468_Table { s32 a[41]; };
typedef struct CarData { u8 pad0[0x24]; void *unk_24; } CarData;
typedef struct Car {
    u8 pad0[0x18]; u32 unk_18;
    u8 pad1c[0x6c]; s32 unk_88;
    u8 pad8c[0xbc]; u8 unk_148[8];
    CarData *unk_150; u8 pad154[0x38c];
} Car;
typedef struct Cars { Car *first; Car *extra; } Cars;

typedef struct TypeRecord {
    u8 pad0[5]; u8 id;
    u8 pad6[0x819a]; u8 type; u8 pad81a1[0x1f];
} TypeRecord;
static inline s16 resolve(s16 id) {
    TypeRecord *data;
    s16 i;
    if (id < 41) return id;
    data = fn_1_12F118();
    if (!data) return 6;
    if (data != (TypeRecord *)fn_1_36AD0()) {
        for (i=0; i<9; i++) {
            if (id == data[i].id) return data[i].type;
        }
    } else {
        if (id >= 50 && id <= 53) return data[id-50].type;
        if (id >= 54 && id <= 57) return data[id-54].type;
        for (i=0; i<4; i++) {
            if (id == data[i].id) return data[i].type;
        }
    }
    return 6;
}
static inline s16 map_type(s16 id) {
    struct fn_1_12E468_Table table = *(struct fn_1_12E468_Table *)(((u8 *)&lbl_1_rodata_8180));
    if (id < 0) return 1;
    return table.a[resolve(id)];
}
static inline s16 reverse_type(s32 type) {
    s16 i;
    switch (type) {
    case 21: case 41: return 21;
    case 33: case 42: case 43: return 33;
    default:
        for (i=0; i<41; i++) {
            if (type == map_type(i)) return i;
        }
        return -1;
    }
}
static inline s16 count_extra(s32 type) {
    switch (resolve(reverse_type(type))) {
    case 21: return 1;
    case 33: return 2;
    default: return 0;
    }
}
int fn_1_12E468(struct fn_1_12E468_Arg0 *arg0, void *arg1) {
    u32 v0;
    s32 v1;
    s32 v2;
    u32 v3;
    u32 v4;
    u32 v5;
    u32 v6;
    u32 v7;
    Cars *cars = arg1;
    s16 i;
    int name;
    if ((lbl_1_bss_8B3A0.unk_94 & ~0x7FFFFFFF) == 0) {
        arg0->unk_0 = 2;
        if (lbl_1_bss_960 == 2) {
            v0 = (u32)cars->first;
            *(u32 *)((u8 *)v0 + 24) = (*(u32 *)((u8 *)v0 + 24) | 0x80000000);
            v1 = 0;
            v2 = 0;
            v3 = 0;
            v4 = 0;
            v5 = 0;
            v6 = v0;
            v7 = 0;
            for (i=0; i<count_extra(cars->first->unk_88); i++) {
                cars->extra[i].unk_18 |= 0x80000000;
            }
        } else {
            name = fn_1_41488(cars->first->unk_150->unk_24, lbl_1_data_40BB0);
            fn_1_933D8( (Fn12E0B8_Car *)((Sig_fn_1_933D8_Fn933D8Car *)cars->first), (void *)((Sig_fn_1_933D8_Fn933D8Slot *)&cars->first->unk_148), name);
            for (i=0; i<count_extra(cars->first->unk_88); i++) {
                fn_1_933D8( (Fn12E0B8_Car *)((Sig_fn_1_933D8_Fn933D8Car *)&cars->extra[i]), (void *)((Sig_fn_1_933D8_Fn933D8Slot *)&cars->extra[i].unk_148), name);
            }
        }
    } else arg0->unk_0 = 2;
    return 0;
}
/* fzgx:end fn_1_12E468 */

/* fzgx:begin fn_1_12ECA8 */
struct fn_1_12E468_Arg0;

typedef struct {
    u8 pad0[5];
    u8 id;
    u8 pad6[0x819a];
    u8 value;
    u8 pad_a1[0x1f];
} fn_1_12ECA8_FnEntry;

static inline s16 fn_1_12ECA8_lookup(s16 arg) {
    fn_1_12ECA8_FnEntry *table;
    s16 i;

    if (arg < 0x29) {
        return arg;
    }

    table = fn_1_12F118();
    if (table == 0) {
        return 6;
    }

    if (table != fn_1_36AD0()) {
        for (i = 0; i < 9; i++) {
            if (table[i].id == arg) {
                return table[i].value;
            }
        }
    } else if (arg >= 0x32 && arg <= 0x35) {
        return table[arg - 0x32].value;
    } else if (arg >= 0x36 && arg <= 0x39) {
        return table[arg - 0x36].value;
    } else {
        for (i = 0; i < 4; i++) {
            if (table[i].id == arg) {
                return table[i].value;
            }
        }
    }

    return 6;
}

static inline s16 fn_1_12ECA8_map(s16 arg) {
    switch (fn_1_12ECA8_lookup(arg)) {
    case 0x15:
        return 1;
    case 0x21:
        return 2;
    }

    return 0;
}

void fn_1_12ECA8(s16 arg0, s16 arg1, void *arg2, void *arg3, void *arg4) {
    struct { void * value; } scan;
    s16 index;
    void *table;
    s16 count;
    void *p;
    s32 tmp_ra1;

    table = lbl_1_data_40BB8;

    tmp_ra1 = lbl_1_bss_8B3A0.unk_94;

    if ((tmp_ra1 & 0x80000000) == 0) {
        fn_1_934CC(arg2, (u8 *)arg2 + 0x148, table);
        index = arg1;
        p = *(void **)((u8 *)arg2 + 0x150);
        *(u16 *)((u8 *)p + 0x40) |= 1;
        count = 0;
        scan.value = arg3;
        while (count < fn_1_12ECA8_map(index)) {
            fn_1_934CC(scan.value, (u8 *)scan.value + 0x148, table);
            p = *(void **)((u8 *)scan.value + 0x150);
            scan.value = (((0x4e0) + ((u8 *)scan.value)));
            count++;
            *(u16 *)((u8 *)p + 0x40) |= 1;
        }
    }

    p = lbl_1_bss_8B5CC + (arg0 << 3);
    *(void **)p = arg2;
    *(void **)((u8 *)p + 4) = arg3;
    *(void **)((u8 *)arg4 + 0xc) = (void *)fn_1_12E424;
    *(void **)((u8 *)arg4 + 0x10) = arg2;
    *(void **)((u8 *)arg4 + 0x14) = (void *)fn_1_12E468;
    *(void **)((u8 *)arg4 + 0x18) = p;
    *(u8 *)((u8 *)arg4 + 8) = 1;
    *(u32 *)((u8 *)arg4 + 4) = 0;
}
/* fzgx:end fn_1_12ECA8 */

/* fzgx:begin fn_1_12EF24 */

s16 fn_1_12EF24(s16 row, s16 column) {
    struct Table table = lbl_1_rodata_8230;
    return *(s16 *)((u8 *)table.values + row * 12 + column * 2);
}
/* fzgx:end fn_1_12EF24 */

/* fzgx:begin fn_1_12EF80 */
void fn_1_12EF80(s16 value, s16 *row, s16 *column)
{
    s16 table[11][6] = {
        { -1, -1, -1, -1, -1, -1 },
        { 1, 16, 26, 8, 5, -1 },
        { 14, 7, 11, 13, 3, -1 },
        { 15, 10, 29, 9, 27, -1 },
        { 24, 25, 17, 21, 28, -1 },
        { 31, 32, 33, 34, 35, 36 },
        { 36, 31, 32, 33, 34, 35 },
        { 82, 54, 55, 56, 57, 58 },
        { 81, 85, 86, 87, 88, 89 },
        { 1, 8, 7, 5, -1, -1 },
        { 16, -1, -1, -1, -1, -1 },
    };
    s16 i;
    s16 j;

    *row = -1;
    *column = -1;
    for (i = 0; i < 11; i++) {
        for (j = 0; j < 6; j++) {
            if (value == table[i][j]) {
                *row = i;
                *column = j;
                return;
            }
        }
    }
}
/* fzgx:end fn_1_12EF80 */

/* fzgx:begin fn_1_12F028 noprologue */
#include "types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/sel_static.h"

extern void OSPanic(u8 *arg0, s32 arg1, u8 *arg2, ...);
extern void fn_1_12A350(void *arg0, s32 arg1);
extern void *fn_1_12AC28(void *arg0, void **arg1, void **arg2);
extern s32 fn_1_12ADC8(void *arg0, void *arg1, void *arg2, void *arg3);
extern void fn_1_12BB18(void *arg0, void *arg1, void *arg2, void *arg3, void *arg4);
extern void fn_1_8D168(void *arg);
extern void fn_1_14DB48(void *arg0, void *arg1, u32 arg2);
extern void fn_1_14DBCC(void *arg);
extern u32 fn_1_95120(void *arg);
extern const struct Table lbl_1_rodata_8230;
extern u32 lbl_801A66A0;
extern void fn_1_7B2E8(u8 value);
extern void fn_1_13C1A0(void);
extern void *fn_1_3F8C(void *table, void (*callback)(void), void *arg1, void *arg2);
extern void fn_1_426C(s32 value);
extern void fn_1_7B4C0(void);
extern void fn_1_C2454(void);
extern s32 fn_1_C24A4(void);
extern u8 fn_1_B7C00(void);

extern s32 lbl_1_bss_897A4;
extern void *lbl_801A6410;
extern void fn_1_46B4(void *arg0, void *arg1, unsigned char *arg2, s32 arg3);
extern void OSPanic(u8 *arg0, s32 arg1, u8 *arg2, ...);

extern void OSPanic(u8 *arg0, s32 arg1, u8 *arg2, ...);
extern s32 lbl_1_bss_8CA44[10];

extern void OSPanic(u8 *arg0, s32 arg1, u8 *arg2, ...);
extern void fn_1_435C();
extern s32 fn_1_45730(void *arg0, void *arg1);
extern s32 fn_1_45B2C(void *arg0);
extern void *fn_1_45D0(u32 arg0, u32 arg1, void *arg2, u32 arg3);
extern void fn_1_458A0(void *arg0, void *arg1, u32 arg2, u32 arg3);
extern void fn_1_45850(void *arg0);
extern void fn_80006E10(void *arg0);
extern u32 fn_1_12DAEC(u32, u32, u32, void *, u32, u32, u32);
extern u32 fn_1_12C524(u32);
extern void fn_1_12C000(void *arg, s16 count);
extern void fn_1_8CED0(void *arg, u16 a, u16 b);
extern void fn_1_8D0A4(void *arg);
extern s16 fn_1_12C930(s16 arg);
extern u8 lbl_1_data_20D1C[180];
extern u8 lbl_1_bss_8B4EC[128];
extern void strcpy(void *arg0, char *arg1);
extern void strcat(void *arg0, void *arg1);
extern s32 fn_1_F89E4(u8 value);

typedef struct {
    s16 values[6];
} Entry;

typedef struct {
    Entry entries[11];
} EntryTable;

extern EntryTable lbl_1_rodata_8338;

s16 fn_1_12F028(s16 value) {
    EntryTable table;
    s16 count;
    s16 i;

    table = lbl_1_rodata_8338;
    count = 0;
    if (value == 5) {
        i = 0;
        while (i < 6) {
            if (fn_1_F89E4(i) != 0) {
                count++;
            }
            i++;
        }
    } else {
        i = 0;
        while (i < 6) {
            if (table.entries[value].values[i] != -1) {
                count++;
            }
            i++;
        }
    }
    return count;
}
/* fzgx:end fn_1_12F028 */

/* fzgx:begin fn_1_12F10C noprologue */
void fn_1_12F10C(u32 value) {
    lbl_1_bss_8B5EC = value;
}
/* fzgx:end fn_1_12F10C */

/* fzgx:begin fn_1_12F118 noprologue */
u32 fn_1_12F118(void) {
    return lbl_1_bss_8B5EC;
}
/* fzgx:end fn_1_12F118 */

/* fzgx:begin fn_1_12F128 noprologue */
// Stores the current global value in the indexed archive slot.
void fn_1_12F128(s16 index) {
    lbl_1_bss_8B3A0.unk_E0[index] = lbl_801A66A0;
}
/* fzgx:end fn_1_12F128 */

/* fzgx:begin fn_1_12F150 noprologue */
// Store the timestamp and two values for one archive entry.
void fn_1_12F150(s16 index, u32 value_100, u32 value_110) {
    lbl_1_bss_8B3A0.unk_F0[index] = lbl_801A66A0;
    lbl_1_bss_8B3A0.unk_100[index] = value_100;
    lbl_1_bss_8B3A0.unk_110[index] = value_110;
}
/* fzgx:end fn_1_12F150 */

/* fzgx:begin fn_1_12F17C noprologue */
void fn_1_12F17C(void) {
    lbl_1_bss_8B3A0.unk_120 = lbl_801A66A0;
}
/* fzgx:end fn_1_12F17C */

/* fzgx:begin fn_1_12F194 noprologue */
// Reset the archived state counters and values.
void fn_1_12F194(void) {
    lbl_1_bss_8B3A0.unk_120 = 0;
    lbl_1_bss_8B3A0.unk_F0[0] = 0;
    lbl_1_bss_8B3A0.unk_100[0] = 0;
    lbl_1_bss_8B3A0.unk_110[0] = 0;
    lbl_1_bss_8B3A0.unk_E0[0] = 0;
    lbl_1_bss_8B3A0.unk_F0[1] = 0;
    lbl_1_bss_8B3A0.unk_100[1] = 0;
    lbl_1_bss_8B3A0.unk_110[1] = 0;
    lbl_1_bss_8B3A0.unk_E0[1] = 0;
    lbl_1_bss_8B3A0.unk_F0[2] = 0;
    lbl_1_bss_8B3A0.unk_100[2] = 0;
    lbl_1_bss_8B3A0.unk_110[2] = 0;
    lbl_1_bss_8B3A0.unk_E0[2] = 0;
    lbl_1_bss_8B3A0.unk_F0[3] = 0;
    lbl_1_bss_8B3A0.unk_100[3] = 0;
    lbl_1_bss_8B3A0.unk_110[3] = 0;
    lbl_1_bss_8B3A0.unk_E0[3] = 0;
}
/* fzgx:end fn_1_12F194 */

/* fzgx:begin fn_1_12F1E8 noprologue */
typedef struct {
    u8 pad_0[0x94];
    u32 unk_94;
    u8 pad_98[0x8C];
    s32 unk_124;
    u8 unk_128;
} FnState;

void fn_1_12F1E8(s32 value) {
    if ((lbl_1_bss_8B3A0.unk_94 & 0x40000000) == 0) {
        return;
    }

    if (value == 0) {
        lbl_1_bss_8B3A0.unk_124 = -1;
    } else {
        lbl_1_bss_8B3A0.unk_124 = value;
    }
    lbl_1_bss_8B3A0.unk_128 = 0;
}
/* fzgx:end fn_1_12F1E8 */

/* fzgx:begin fn_1_12F228 noprologue */
s32 fn_1_12F228(void) {
    if ((lbl_1_bss_8B3A0.unk_94 & 0x40000000) == 0) {
        return 0;
    }
    return lbl_1_bss_8B3A0.unk_124 == -1;
}
/* fzgx:end fn_1_12F228 */

/* fzgx:begin fn_1_12F258 noprologue */
s32 fn_1_12F258(void) {
    s32 value = lbl_1_bss_8B3A0.unk_124;

    if ((lbl_1_bss_8B3A0.unk_94 & 0x40000000) == 0) {
        return -1;
    }
    if (value < 0) {
        return -1;
    }
    return value;
}
/* fzgx:end fn_1_12F258 */

/* fzgx:begin fn_1_12F28C noprologue */
void fn_1_12F28C(void *arg0, void **result, void *arg2, u8 *arg3) {
    fn_1_7B2E8(*arg3);
    fn_1_435C(arg0);
    *result = fn_1_3F8C(lbl_1_data_40BC0, fn_1_13C1A0, arg3, arg2);
}
/* fzgx:end fn_1_12F28C */

/* fzgx:begin fn_1_12F308 noprologue */
// fn_1_12F308: empty in retail (single blr).
void fn_1_12F308(void) {
}
/* fzgx:end fn_1_12F308 */

/* fzgx:begin fn_1_12F30C noprologue */
typedef struct Fn1_12F30CState {
    s32 value;
} Fn1_12F30CState;

extern void fn_1_435C(void *arg0, Fn1_12F30CState *state);

// Resets the active archive entry before advancing archive processing.
void fn_1_12F30C(void *arg0, Fn1_12F30CState *state) {
    if (state->value != -1) {
        fn_1_435C(arg0, state);
        fn_1_426C(state->value);
        state->value = -1;
    }
    fn_1_7B4C0();
}
/* fzgx:end fn_1_12F30C */

/* fzgx:begin fn_1_12F358 noprologue */
#include "game/pad.h"
extern GamePad lbl_1_bss_9F8[4];
extern u8 lbl_1_data_2B0D4[112];
extern u8 fn_1_F8CF0(s32);
extern void fn_1_A2D84(u32);

struct fn_1_12F358_state {
    u8 pad_0[0x9E];
    u8 unk_9E;
    u8 tail_9F[0xAD];
};

u32 fzgx_obj_lbl_1_bss_8B2E0[48];
struct fn_1_12F358_state fzgx_obj_lbl_1_bss_8B3A0;
u32 fzgx_obj_lbl_1_bss_8B4EC[32];
u32 fzgx_obj_lbl_1_bss_8B56C[24];
u32 fzgx_obj_lbl_1_bss_8B5CC[8];
u32 fzgx_obj_lbl_1_bss_8B5EC;
u8 fzgx_obj_lbl_1_bss_8B5F0;
u8 fzgx_obj_lbl_1_bss_8B5F1;
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") static void prime_native_selection_bss(void) {
    void *volatile sink; /* Native BSS object order for the measured shared section base. */
    sink = &fzgx_obj_lbl_1_bss_8B2E0;
    sink = &fzgx_obj_lbl_1_bss_8B3A0;
    sink = &fzgx_obj_lbl_1_bss_8B4EC;
    sink = &fzgx_obj_lbl_1_bss_8B56C;
    sink = &fzgx_obj_lbl_1_bss_8B5CC;
    sink = &fzgx_obj_lbl_1_bss_8B5EC;
    sink = &fzgx_obj_lbl_1_bss_8B5F0;
    sink = &fzgx_obj_lbl_1_bss_8B5F1;
}
#pragma section code_type ".text"
static inline u32 fn_1_12F358_flags(struct fn_1_12F358_state *state) {
    GamePad *inputs = lbl_1_bss_9F8;
    u32 index = state->unk_9E;
    return (inputs[index].pressed.buttons >> 4) & 1;
}

void fn_1_12F358(u16 arg0) {
    u8 *selection_types;
    s32 v0;
    s32 lab_t0;
    v0 = (s16)arg0;
    selection_types = lbl_1_data_2B0D4;
    if ((selection_types[v0] == 1 || selection_types[v0] == 17) && fn_1_F8CF0(0)) {
        if (fn_1_12F358_flags(&fzgx_obj_lbl_1_bss_8B3A0)) {
            if ((fzgx_obj_lbl_1_bss_8B5F0 = (fzgx_obj_lbl_1_bss_8B5F0 != 1))) {
                lab_t0 = 0xA9010100;
                fn_1_A2D84(lab_t0);
            } else {
                lab_t0 = 0xA9010000;
                fn_1_A2D84(lab_t0);
            }
        }
    } else {
        fzgx_obj_lbl_1_bss_8B5F0 = 0;
    }
    if (selection_types[v0] == 4 && fn_1_F8CF0(1)) {
        if (fn_1_12F358_flags(&fzgx_obj_lbl_1_bss_8B3A0)) {
            if ((fzgx_obj_lbl_1_bss_8B5F1 = (fzgx_obj_lbl_1_bss_8B5F1 != 1))) {
                lab_t0 = 0xA9010100;
                fn_1_A2D84(lab_t0);
            } else {
                lab_t0 = 0xA9010000;
                fn_1_A2D84(lab_t0);
            }
        }
    } else {
        fzgx_obj_lbl_1_bss_8B5F1 = 0;
    }
    return;
}
/* fzgx:end fn_1_12F358 */
