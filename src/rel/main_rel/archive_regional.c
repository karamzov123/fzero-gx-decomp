/* Previously matched Japan/PAL units of archive.c, retained until that TU matches those releases as one unit. */
#include "types.h"
#include "ppc_intrinsics.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/archive.h"
#include "rel/main_rel/sel_static.h"
#include "dolphin/hw_regs.h"
#include "psvec.h"
#include "dolphin/os/OSTime.h"






typedef unsigned char u8;



typedef signed short s16;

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

typedef struct {
    u8 pad_0[0x4];
    s16 needed;
    u8 pad_6[0x8];
    s16 id;
    u8 pad_10[0x10];
} fn_1_12BB18_Slot;

typedef struct {
    fn_1_12BB18_Slot slots[4];
    u8 pad_80[0x18];
    u32 mask;
    u8 pad_9C[0x3];
    u8 level[4];
} fn_1_12BB18_Data;

typedef struct {
    s16 state;
    u8 pad_2[0x1A];
} fn_1_12BB18_State;

struct Table {
    s16 values[66];
};

typedef struct Fn1_12F30CState {
    s32 value;
} Fn1_12F30CState;

typedef struct {
    u8 data[0x4E0];
} fn_1_12DAEC_Object;

struct fn_1_12B120_lbl_1_rodata_8178 {
    f64 unk_0;
};

typedef struct {
    u8 pad_0[0x324];
    s32 unk_324;
    u8 pad_328[0x118];
} Car_12C110;

typedef struct {
    u8 pad_0[0xE];
    s16 unk_E;
    u8 pad_10[0x4];
    u8 unk_14;
    u8 pad_15[0xB];
} Entry_12B664;

typedef struct {
    Entry_12B664 ents[4];
    u8 pad_80[0x14];
    u32 unk_94;
} Menu_12B664;

typedef struct {
    s16 unk_0;
    u8 pad_2[0x1A];
} Slot_12B664;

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

typedef struct { s32 v[41]; } Tbl;

typedef struct MappingTable {
    s32 values[41];
} MappingTable;

typedef struct {
    u8 pad_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_c;
    s32 field_10;
    s32 field_14;
} Fn1_8F45C_Object;

typedef struct {
    u8 pad_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_c;
    s32 field_10;
    s32 field_14;
} Sig_fn_1_8F45C_Fn1_8F45C_Object;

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

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec;

typedef struct {
    u8 pad_0[0x50];
    Vec front;
    Vec up;
    f32 unk_68;
    u8 pad_6C[0x8C];
    f32 unk_F8;
    u8 pad_FC[8];
    u16 unk_104;
    u8 pad_106[2];
    f32 unk_108;
} Progress;

typedef struct {
    u32 flags;
} Pad;

struct fn_1_130B8C_p0 {
    u32 unk_0;
    f32 unk_4;
    u32 unk_8;
    u32 unk_C;
    f32 unk_10;
    f32 unk_14;
    u32 unk_18;
    f32 unk_1C;
};

struct fn_1_130B8C_p1 {
    u8 unk_0[0x68];
    f32 unk_68;
    u8 unk_6C[0x98];
    u16 unk_104;
    u8 unk_106[2];
    f32 unk_108;
};

typedef struct {
    u32 flags;
    f32 steer;
    f32 unk_8;
    f32 throttle;
    f32 unk_10;
    f32 unk_14;
    f32 target;
    f32 lateral;
    f32 prev_lateral;
    f32 unk_24;
    u8 pad_28[0xA];
    u8 mode;
} CpuBlock;

typedef struct {
    u32 flags;
    s16 id;
    s16 unk_6;
    u8 pad_8[0x74];
    Vec pos;
    u8 pad_88[0xF4];
    f32 unk_17C;
    u8 pad_180[4];
    f32 speed;
    u8 pad_188[0x2FC];
    CpuBlock *ai;
} Machine;
extern s32 lbl_1_bss_897A4;
extern s32 lbl_1_bss_897A8;
extern void OSPanic(char *arg0, s32 arg1, ...);
extern s32 fn_1_45730(void *arg0, void *arg1);
extern u32 fn_1_12A4B0(void *arg0, s32 arg1, s32 arg2);
extern size_t strlen(const char *str);
extern s32 strncmp(const char *s1, const char *s2, size_t n);
extern void *lbl_801A6410;
extern void fn_1_458A0(void *arg0, void *arg1, u32 arg2, u32 arg3);
extern void *fn_1_45D0(u32 arg0, u32 arg1, void *arg2, u32 arg3);
extern void fn_1_46B4(u32 arg0, u32 arg1, const char *arg2, int arg3);
extern void fn_1_45850(void *arg0);
extern s32 fn_1_45B2C(void *arg0);
extern u32 fn_1_12FD4();
extern void DCFlushRange(void *arg0, u32 arg1);
extern void fn_80008BA8(void *dst, void *src, u32 size);
extern u32 fn_1_4630();
extern void *fn_1_D38A4(void *data, void *base);
extern void *fn_1_D3884(void *name);
extern s32 fn_1_D35B0(void *arg0, u32 arg1, void *arg2);
extern s32 fn_1_D358C(void *arg0, void *arg1);
extern u32 fn_1_12A350(char *name, u32 arg1);
extern void *fn_1_12AC28(void *arg0, void **arg1, void **arg2);
extern s32 fn_1_12ADC8(void *arg0, void *arg1, void *arg2, void *arg3);
extern s32 fn_1_12BB18(Fn12E0B8_Car *cars, fn_1_12BB18_Car2 *cars2, fn_1_12BB18_Data *data, fn_1_12BB18_State *states, s32 force);
extern void fn_1_8D168(void *arg);
extern void fn_1_14DB48(u32 *state, void *arg1, u32 arg2);
extern void fn_1_14DBCC(void *arg);
extern u32 fn_1_95120(void *arg);
extern const struct Table lbl_1_rodata_8230;
extern u32 lbl_801A66A0;
extern void fn_1_7B2E8(u32 course);
extern void fn_1_13C1A0(u8 *arg0);
extern s32 fn_1_3F8C(char *name, void *func, void *arg, u32 priority);
extern void fn_1_426C(u32 arg0);
extern void fn_1_7B4C0(void);
extern void fn_1_C2454(void);
extern s32 fn_1_C24A4(void);
extern u8 fn_1_B7C00(void);
extern s32 lbl_1_bss_8CA44[10];
extern u32 fn_1_435C();
extern void fn_80006E10(const char *path);
extern void fn_1_12DAEC(fn_1_12DAEC_Object *objs, fn_1_12DAEC_Object *subObjs, u32 arg2, void *owner, s32 *handles, s32 *subHandles, s32 tracked);
extern void fn_1_12C524(void *arg);
extern void fn_1_12C000(void *arg, s16 count);
extern void fn_1_8CED0(void *arg, u16 a, u16 b);
extern void fn_1_8D0A4(void *arg);
extern s16 fn_1_12C930(s16 arg0);
extern u8 lbl_1_data_20D1C[180];
extern u8 lbl_1_bss_8B4EC[128];
extern char *strcpy(char *dst, const char *src);
extern char *strcat(char *dest, const char *src);
extern u32 fn_1_F89E4(u8 value);
extern u32 lbl_1_rodata_8160[4];
extern void *fn_1_36AD0(void);
extern f32 lbl_1_rodata_8170;
extern struct fn_1_12B120_lbl_1_rodata_8178 lbl_1_rodata_8178;
extern void fn_1_12C0EC(fn_1_12C0EC_FnData *arg);
extern u32 __cvt_fp2unsigned(f64);
extern u16 fn_1_A5D88(void);
extern void fn_1_12BF7C(void *, s16, u32, u32);
extern void fn_1_12C110(Car_12C110 *cars, s16 arg1, s16 arg2);
extern void * fn_1_12F118(void);
extern void fn_1_12C47C(void *, void *, s32);
extern u32 fn_1_12D404(u32, u32, u32, u32, u32, u32, u32, u32, u32, u32 *, u32);
extern void fn_1_12F1E8(s32);
extern s32 fn_1_132488;
extern u32 fn_1_151BE8(s16 row, s16 col);
extern void fn_1_A2D84(u32 arg0);
extern int fn_1_8623C(void);
extern u8 lbl_1_bss_A48[64];
extern int fn_1_4C10(void);
extern void fn_1_12E0B8(s16, s16, Fn12E0B8_Car *, Fn12E0B8_Car *, s32, const char **, u32);
extern void fn_1_12F150(s16, u32, u32);
extern u32 fn_1_467F4(void);
extern void fn_1_A5344(u8 value, s16 index);
extern void fn_1_12B664(s16 idx, Menu_12B664 *obj, Slot_12B664 *slots);
extern u32 fn_1_12F228(void);
extern void fn_1_12ECA8(s16, s16, void *, void *, void *);
extern int fn_1_D6698(void);
extern int fn_1_D6690(void);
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
extern Tbl lbl_1_rodata_8180;
extern void fn_1_12D354(void *, void *, void *);
extern u32 fn_1_8F198(u32, u32, void *, u32);
extern void fn_1_8F45C(Fn1_8F45C_Object *obj, s32 idx, u32 mask, u32 mask2);
extern void fn_1_8F62C(void *context);
extern void fn_1_12CEA8(u32 arg0, u32 arg1, void *arg2, u32 arg3, s32 arg4);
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
extern s8 lbl_1_bss_9C[8];
extern u32 lbl_801A63C0;
extern u32 fn_1_8627C(s32 index);
extern void *fn_1_86254(int index);
extern void fn_1_130B8C(struct fn_1_130B8C_p0 *p0, struct fn_1_130B8C_p1 *p1);
extern void fn_1_C4ABC(Machine *car);
extern void * fn_1_E54A8(s16 type, s16 index);
extern u8 *fn_1_E5750(u8 *self);
extern u8 *fn_1_E5748(u8 *self);
extern f32 *fn_1_E5768(void *);
extern f32 fn_1_E57E4(void *base);
extern s16 fn_1_E5430(s16 index);
extern u32 fn_1_864E8(int index);
extern f32 fn_1_8652C(int index);
extern f32 lbl_8006D534(Vec *, Vec *);
extern f32 lbl_8006D0B4(f32);
extern void fn_1_130F98(void);
extern void fn_1_131000(void);
extern void fn_1_AA6D8(s32 arg0, u8 arg1, void *arg2);
extern int sprintf(char *s, const char *format, ...);

/* fzgx:begin fn_1_12AF50 */
u32 fn_1_12AF50(u32 value) {
    u32 old_value = lbl_1_data_40600;
    lbl_1_data_40600 = value;
    return old_value;
}
/* fzgx:end fn_1_12AF50 */

/* fzgx:begin fn_1_12AF64 */
u32 fn_1_12AF64(void) {
    u32 value;

    value = lbl_1_data_40600;
    lbl_1_data_40600 = -1;
    return value;
}
/* fzgx:end fn_1_12AF64 */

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
        fn_1_12D404(*(u32 *)((arg0) + 4), *(u32 *)((arg0) + 8), *(u32 *)((arg0) + 24), arg1, (u32)(arg3), (u32)(arg4), *(u32 *)((arg0) + 40), *(u32 *)((arg0) + 48), *(u32 *)((arg0) + 52), &(*((u32 *)&lbl_1_data_407BC)), 3U);
    }
    fn_1_435C(arg2);
    (*arg5) = fn_1_3F8C( (char *)((u32)(&(*((u32 *)&lbl_1_data_40A7C)))), (void *)((u32)(&fn_1_132488)), (void *)(u8 *)(arg0), (u32)(void *)((*(void **)((arg0) + 44))));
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

void fn_1_12B3BC(FnObj *arg0, void *arg1, void *arg2, void *arg3, void *arg4, void *arg5, void *arg6) { fn_1_12BB18( (Fn12E0B8_Car *)(void *)(arg0->unk_4), (fn_1_12BB18_Car2 *)(void *)(arg0->unk_8), (fn_1_12BB18_Data *)(void *)(&lbl_1_bss_8B3A0), (fn_1_12BB18_State *)(void *)(arg0->unk_1C), (s32)(void *)(arg6));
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
        fn_1_435C(arg2);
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
