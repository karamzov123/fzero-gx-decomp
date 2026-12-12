/* Built with -fp_contract off (TU-wide build setting, MWCC's default; SMB1's game code from the same engine builds this way). */
#include "types.h"
#include "version.h"
#include "dolphin/types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/screen_effect.h"
#include "rel/main_rel/data/lbl_1_data_1DEF0.h"
#include "rel/main_rel/car.h"
#include "dolphin/hw_regs.h"
#include "psvec.h"
#include "font.h"
#include "fpscr.h"






typedef struct {
u32 flags;
s32 count;
void *entries;
} Sig_fn_1_7A67C_EffectTable;

typedef float f32;

typedef unsigned char u8;

struct fn_1_7A240_lbl_1_rodata_3278 {
u8 pad_0[0x54];
f32 unk_54;
u8 pad_58[0x18];
f32 unk_70;
u8 pad_74[0xC];
f32 unk_80;
u8 pad_84[0x28];
f32 unk_AC;
f32 unk_B0;
};

typedef struct {
u8 pad_0[0x8];
u8 unk_8[0xC];
f32 unk_14;
} EffectObj;

typedef struct {
u8 pad_0[0x8];
EffectObj *obj;
} EffectHolder;

typedef struct {
u8 pad_0[0x2C];
f32 unk_2C;
} CameraLike;

typedef struct {
f32 x;
f32 y;
f32 z;
} Fn183D28Vec3;

typedef struct { u8 r, g, b, a; } fzgx_pool_Color;

typedef struct fn_1_8D210_car {
    f32 position[6];
    f32 scale_z;
    f32 scale_y;
    f32 scale_x;
    f32 field_24;
    u16 field_28;
    u16 field_2a;
    u16 field_2c;
    u16 field_2e;
    u16 field_30;
    u16 field_32;
    u32 field_34;
    u8 field_38;
    u8 field_39;
    u8 field_3a;
    u8 pad_3b;
    u32 field_3c;
    u8 field_40;
    u8 pad_41[3];
    f32 field_44;
    f32 field_48;
    f32 field_4c;
    f32 field_50;
    s16 field_54;
    u8 pad_56[2];
    s32 field_58;
    u8 field_5c[4];
    u32 field_60;
} fn_1_8D210_car;

typedef s32 (*fn_1_8D210_callback)(u32);

typedef struct Fn195158Object Fn195158Object;

struct Fn195158Object {
    u8 unk_00[0x0C];
    f32 unk_0C;
    u8 unk_10[0x1C];
    f32 unk_2C;
    u8 unk_30[0x58];
    u8 unk_88[0x04];
};

typedef struct Fn195158Data Fn195158Data;

struct Fn195158Data {
    u8 unk_00[0x08];
    Fn195158Object *unk_08;
};

typedef struct Fn195158Car Fn195158Car;

struct Fn195158Car {
    u8 unk_00[0xA0];
    s16 unk_A0;
    s16 unk_A2;
    s16 unk_A4;
    u8 unk_A6[0x02];
    f32 unk_A8;
    f32 unk_AC;
    f32 unk_B0;
    f32 unk_B4;
    f32 unk_B8;
    u8 unk_BC[0x94];
    Fn195158Data *unk_150;
};

typedef struct {
    u8 pad0[0x12];
    u16 field_12;
    u8 pad14[0x12];
    u8 field_26;
    void *field_28;
    u8 pad2c[0x8];
    void *field_34;
    u8 pad38[0x14];
    u8 field_4c;
} EventNode;

typedef struct {
    u8 pad0[0x1c];
    void *field_1c;
} CarObject;

typedef struct Fn1967A8Resource Fn1967A8Resource;

struct Fn1967A8Resource {
    u8 unk_00;
    u8 unk_01[0x07];
    u32 unk_08;
    u8 unk_0C[0x10];
    u32 unk_1C;
};

typedef struct Fn196968Object Fn196968Object;

struct Fn196968Object {
    u8 unk_00[0x28];
    u32 unk_28;
    u8 unk_2C[0x144];
    void *unk_170;
    void *unk_174;
};

typedef struct Fn1969E8Owner Fn1969E8Owner;

struct Fn1969E8Owner {
    u8 unk_00[0x2C];
    u32 unk_2c;
    u8 unk_30[0x180];
    u32 unk_1b0;
    void *unk_1b4;
};

typedef struct Fn196BC0Object Fn196BC0Object;

struct Fn196BC0Object {
    u8 unk_00[0x30];
    void *value_30;
    u8 unk_34[0x19C];
    void *resource_1D0;
    void *resource_1D4;
};

typedef struct Fn196A68Object Fn196A68Object;

struct Fn196A68Object {
    u8 unk_00[0x34];
    u32 unk_34;
    u8 unk_38[0x1B8];
    void *unk_1F0;
    void *unk_1F4;
};

typedef struct CarR29 {
    u8 unk_00[0x14];
    f32 unk_14;
} CarR29;

typedef struct Vec3f {
    f32 x, y, z;
} Vec3f;

typedef struct {
    u8 pad[0x15];
    u8 code;
} State;

typedef struct {
    u8 pad[4];
    State *state;
} fn_1_8E3A4_Object;

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct {
    u32 x;
    u32 y;
    u32 z;
} Triple;

struct ModelItem {
    u32 flags;
    char pad[0x1c];
};

struct Model {
    char pad[0x18];
    u16 count;
    char pad2[0x26];
    struct ModelItem items[1];
};

typedef struct {
    s32 active;
    s32 entries[5];
} Fn1_8F494_Object;

typedef struct {
    u8 pad_0[0x148];
    u8 pad_148[0x20];
    u8 pad_168[0x40];
    u8 pad_1a8[0x20];
    u8 pad_1c8[0x20];
    u8 pad_1e8[0x20];
    u8 entries[0x14][0x20];
} Fn1_8F5A4_Object;

typedef struct Fn935E4Slot {
    u8 pad0[0xa];
    u16 field_a;
} Fn935E4Slot;

typedef struct Fn935E4Node {
    u8 pad0[0xa];
    u16 field_a;
    u8 pad_c[6];
    u16 field_12;
    u8 pad14[0x12];
    u8 field_26;
    u8 pad27[1];
    Fn935E4Slot *field_28;
    u8 pad2c[8];
    Fn935E4Slot *field_34;
    u8 pad38[0x14];
    u8 field_4c;
} Fn935E4Node;

typedef struct Fn935E4Car {
    u8 pad0[0x1c];
    Fn935E4Node *field_1c;
} Fn935E4Car;

typedef struct {
    u32 flags;
    s32 count;
    void *nodes;
} EffectManager;

typedef struct { u8 unk_00[8]; u32 unk_08,unk_0C,unk_10; f32 unk_14; } Sig_fn_1_556F8_Fn1_556F8Object;

typedef Sig_fn_1_556F8_Fn1_556F8Object Sig_fn_1_5575C_Fn1_5575CObject;

typedef struct Sig_fn_80036070_Fn80036070Data {
    u32 flags;
    u8 pad_04[4];
    u32 dimensions;
    u32 scaled_value;
    u8 pad_10[4];
    u32 value_14;
    u8 pad_18[7];
    u8 enabled;
} Sig_fn_80036070_Fn80036070Data;

typedef struct fn_1_7B558_Vec3 {
    f32 x;
    f32 y;
    f32 z;
} fn_1_7B558_Vec3;

typedef struct {
    u8 unk00[0x2c];
    f32 value;
} GlobalData;

typedef struct {
    u8 pad[0x30];
    f32 mtx[3][4];
} Cam_801A6D00;

typedef struct {
    u32 flags;
    s32 count;
    void *entries;
} EffectTable;

typedef struct fn_1_7AA50_Key {
    u32 unk_0;
    f32 time;
    u8 pad_8[0xC];
} fn_1_7AA50_Key;

typedef struct fn_1_7AA50_Fx {
    u32 unk_0;
    f32 unk_4;
    f32 unk_8;
    u8 unk_C;
    u8 unk_D;
    u8 unk_E;
} fn_1_7AA50_Fx;

typedef struct {
    void *a;
    void *b;
    void *c;
    u32 d;
} LoadArgs;

typedef struct MapEntry {
    s32 data;
    const u8 *name;
} MapEntry;

typedef struct {
    s32 count;
    u32 pad4;
    struct MapEntry *entries;
} MapList;

typedef struct {
    u8 pad_0[0x8];
    f32 unk_8[3];
    f32 unk_14;
} fn_1_7B2E8_Model;

typedef struct {
    s32 unk_0;
    u32 unk_4;
    struct {
        fn_1_7B2E8_Model *unk_0;
        char *unk_4;
    } *unk_8;
} fn_1_7B2E8_List;

typedef s32 (*fn_1_8D210_callback)(u32);

typedef Sig_fn_1_556F8_Fn1_556F8Object Sig_fn_1_5575C_Fn1_5575CObject;
extern u32 lbl_1_bss_6C8DC[2];
extern u32 lbl_801A6410;
extern void fn_1_46B4(u32 arg0, u32 arg1, const char *arg2, int arg3);
extern void fn_1_727BC(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4);
extern void fn_1_76A94(void *arg0, u32 arg1);
extern void fn_1_76DBC(void);
extern void fn_1_4E500(void);
extern void fn_1_4E638(s32 arg);
extern void fn_1_4E6F4(void);
extern void fn_80073778(void *obj, s32 index);
extern u16 fn_1_A5D9C(void);
extern const f32 lbl_1_rodata_31AC;
extern int fn_80008E84(int heap);
extern void fn_1_77238(void);
extern void fn_1_772E0(void);
extern void fn_1_77384(void *arg);
extern void fn_80072864(u32 arg0);
extern void fn_800745A4(u32 arg0, s32 arg1, s32 arg2, u32 arg3, u32 arg4, u32 arg5);
extern void fn_80074660(u32 arg0);
extern void fn_80073678(u32 arg0);
extern void fn_80073898(u32 arg0);
extern void fn_80074788(u32 arg0);
extern void fn_800738E0(s32 arg0, s32 arg1, s32 arg2);
extern void fn_80073D60(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern void fn_800734A8(u32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern void fn_80072EDC(s32 arg0, s32 arg1);
extern f32 lbl_1_rodata_31B0[10];
extern const f64 lbl_1_rodata_31A0;
extern void lbl_8006D784(f32 *arg);
extern void fn_80073A58(int index, void *arg, s8 value);
extern void fn_800739E0(s32 index, s32 arg1, s32 arg2);
extern void GXLoadTexMtxImm(f32 *arg0, int arg1, int arg2);
extern s32 fn_8006FDEC(void);
extern void fn_8006FEFC(void);
extern void fn_8006FD1C(void);
extern void fn_1_79810(void);
extern void fn_1_79948(void);
extern void fn_1_791B0(void);
extern void fn_1_9A1E8(void);
extern void fn_1_9A864(void);
extern u8 fn_1_7B074(void);
extern void fn_80071718(void *);
extern void fn_800711A8(void *);
extern void fn_1_14CB4(void);
extern void fn_1_FA84(void);
extern s32 fn_1_79C88(EffectManager *manager, u32 *out, s32 reverse, f32 value);
extern void lbl_8006DBAC(void *arg0);
extern void lbl_8006E1B0(void *arg0, void *arg1);
extern int sprintf(char *s, const char *format, ...);
extern s32 fn_1_465D0(char *path, s32 arg1);
extern void fn_1_14D5C(char *arg0, int arg1);
extern void fn_1_46EA8(u32 value);
extern void fn_1_12620(s32 arg0);
extern s32 fn_1_46DC4(s32 value);
extern u32 fn_8003526C(u32, u32);
extern void fn_80074300(u16 arg0, u16 arg1, u16 arg2, u16 arg3, u32 lab_unused0);
extern void fn_80074438(u32 arg0, u32 arg1, u32 arg2, u32 arg3);
extern s32 fn_1_8D210(fn_1_8D210_car *car, fn_1_8D210_callback callback, u32 arg, s32 enable);
extern void fn_1_95158(Fn195158Car *car);
extern s32 fn_1_97174(EventNode *arg0, s32 arg1, void *arg2);
extern void fn_1_93734(CarObject *arg0, void *arg1);
extern Fn1967A8Resource *fn_1_41518(void *arg0);
extern void fn_1_41C18(Fn1967A8Resource *arg0, void *arg1);
extern u16 fn_1_96968(void *arg, void *arg1);
extern u16 fn_1_969E8(void *arg, void *arg1);
extern u16 fn_1_96BC0(void *arg, void *arg1);
extern u16 fn_1_96A68(void *arg, void *arg1);
extern CarR29 *fn_80071268(void *, void *);
extern void lbl_8006E1F0(Vec3f *, f32, f32, f32);
extern void lbl_8006E2C0(Vec3f *, f32, f32, f32);
extern void fn_8006E250(Vec3f *, Vec3f *);
extern void fn_1_B81C(Vec3f *, Vec3f *, s32);
extern void fn_1_8E3A4(fn_1_8E3A4_Object *obj);
extern f32 lbl_8006D534(Vec3 *a, Vec3 *b);
extern Triple lbl_1_rodata_3BE8;
extern void fn_1_55210(void *value);
extern void fn_1_8E7D0();
extern void fn_1_966A0(Fn1_8F494_Object *obj);
extern void fn_1_8F5A4(Fn1_8F5A4_Object *obj);
extern void fn_1_968FC(Fn1_8F5A4_Object *obj);
extern void fn_1_943F8(Fn935E4Car *, f32, void *);
extern s16 fn_1_6B48(s32 index);
extern s32 fn_1_58C4(void);
extern s32 fn_1_6F84(void);
extern u32 fn_1_1FB80(void *pos, u32 mask);
extern void fn_1_7A6B4(void);
extern void fn_1_7AA50(f32 time);
extern void fn_1_681C(u32 index, u32 *output);
extern void fn_1_7A9B8(void);
extern void fn_1_862D4(int index, Vec3 *out);
extern u32 fn_1_56018(s32 enable);
extern s32 fn_1_7A648(void *arg0);
extern u32 lbl_8006DAEC(void);
extern u32 lbl_8006DBE4(void);
extern u32 lbl_8006DCA4(void);
extern void mathutil_mtxA_rotate_x(s16);
extern void mathutil_mtxA_rotate_y(s16);
extern void fn_1_556F8(Sig_fn_1_556F8_Fn1_556F8Object *);
extern void fn_1_5575C(Sig_fn_1_5575C_Fn1_5575CObject *);
extern void fn_1_55FC4(f32 scale);
extern void fn_1_5616C(s32 index, f32 x, f32 y);
extern void fn_80072558(void);
extern void lbl_8006DC20(void);
extern void lbl_8006DFE8(u32);
extern void lbl_8006E0A4(u32);
extern void lbl_8006E13C(void *);
extern void mathutil_mtxA_rotate_z(s16);
extern FontDrawPacket lbl_1_rodata_26F8;
extern void fn_1_51914(const FontDrawPacket *src);
extern void fn_1_51990(void *obj);
extern void fn_1_D07E0(f32 arg0, f32 arg1, f32 arg2);
extern void fn_80038EEC(f32 left, f32 top, f32 width, f32 height, f32 near_z, f32 far_z);
extern u32 fn_80074188(u32 arg0, u32 arg1, u32 arg2, u32 arg3);
extern void fn_80036070(const Sig_fn_80036070_Fn80036070Data *, u32 *, u16 *, u16 *, u32 *, u32 *, u32 *, u8 *);
extern void fn_8006F120(Vec3 *arg0, Vec3 *arg1);
extern f32 fn_8006F774(f32 arg0, f32 arg1);
extern CameraLike *lbl_801A6D00;
extern s8 camera_get_state(void);
extern u8 fn_1_5348(void);
extern void fn_1_550A8(void);
extern void fn_1_7926C(s32 arg0);
extern void fn_1_550E0(void);
extern void lbl_8006DD14(void *, void *);
extern void fn_80038F10(f32* out);
extern void GXGetScissor(u32 *left, u32 *top, u32 *width, u32 *height);
extern void GXGetProjectionv(f32* out);
extern void fn_80072270(f32 *);
extern void fn_80008BEC(void *dest, int value, u32 size);
extern void lbl_8006D758(void);
extern void lbl_8006DB74(void *);
extern void lbl_8006E0C8(void *);
extern void fn_1_7E8F4(void);
extern f32 fn_1_9E14C(void *, u32, f32);
extern void lbl_8006D7DC(void *);
extern u32 lbl_1_bss_38460[21];
extern u8 lbl_1_bss_384B4;
extern void *fn_1_D3A4C(void *name);
extern void *fn_1_D3768(void *name, void *user);
extern u32 fn_80077D40(void);
extern u32 fn_80077BD4();
extern void fn_1_13B98(s32 course, s32 initModels);
extern void fn_1_F6A8(void);
extern void fn_1_9AABC(int mode);
extern void fn_1_1384C(void *);
extern u16 fn_1_12EF24(s16 value, s16 index);
extern void fzgx_touch(const void *);
extern void fn_1_7B4C0(void);
extern void *fn_1_D38C4(void *name);
extern void *fn_1_D35D4(void *name, void *user);
extern char *strstr(const char *, const char *);
extern u32 lbl_801A66A0;
extern s8 fn_1_A5DC4(void);
extern u32 __cvt_fp2unsigned(f32);
extern void fn_1_A71CC(void);
extern f32 lbl_8006D188(s16);
extern void fn_1_A7024(f32 fovy, f32 aspect, f32 near, f32 far);
extern f32 lbl_8006D21C(s32);
extern f32 lbl_8006D668(void *);
extern void lbl_8006DCDC(void);
extern void fn_1_F7870(void *value);
extern void lbl_8006E0B4(f32, f32, f32);
extern void fn_1_55FF0(f32 scale);
extern void fn_1_5621C(f32 r, f32 g, f32 b, f32 a);
extern void fn_1_556B8(void *value);
extern void fn_1_A722C(void);
extern f32 fn_1_A71AC(void);
extern void *fn_1_7A67C(EffectTable *table);


typedef struct ScreenFx {
    u8 type;
    u8 pad_1[3];
    f32 unk_4;
    f32 unk_8;
    u8 unk_C;
    u8 unk_D;
    u8 unk_E;
    u8 active;
    u32 unk_10;
    void *unk_14;
} ScreenFx;

typedef struct ScreenFxEntry {
    s8 key;
    s8 type;
    u8 pad_2[2];
    f32 unk_4;
    f32 unk_8;
    u8 unk_C;
    u8 unk_D;
    u8 unk_E;
    u8 pad_F;
} ScreenFxEntry;

const ScreenFxEntry lbl_1_rodata_3278[5] = {
    { 4, 5, { 0, 0 }, -200.0f, 1000.0f, 0x00, 0x6E, 0x96, 0 },
    { 8, 5, { 0, 0 }, -200.0f, 2000.0f, 0x0A, 0x0A, 0x28, 0 },
    { 7, 4, { 0, 0 }, 0.0f, 3000.0f, 0x17, 0x1A, 0x1D, 0 },
    { 12, 2, { 0, 0 }, 0.0f, 820.0f, 0x6E, 0x78, 0x79, 0 },
    { -1, 4, { 0, 0 }, 0.0f, 100.0f, 0, 0, 0, 0 },
};

/* Owned .data and .bss for screen_effect_b.c */
#pragma explicit_zero_data on
Data_lbl_1_data_1DEF0 lbl_1_data_1DEF0 __attribute__((aligned(8))) = {
    (u8 *)"NON",
    (u8 *)"MASTER RECV",
    (u8 *)"MASTER SEND",
    (u8 *)"SLAVE SEND",
    (u8 *)"SLAVE RECV",
    (u8 *)"INIT",
    (u8 *)"TEST",
    (u8 *)"TESTEND",
    (u8 *)"SETUP",
    (u8 *)"SETUP_DONE",
    (u8 *)"SETUP_COUNTER",
    (u8 *)"SETUP_CNT_DONE",
    (u8 *)"UNLINK",
    (u8 *)"COIN",
    (u8 *)"ENTRY_WAIT",
    (u8 *)"CHALLENGER",
    (u8 *)"CHALLENGER_OK",
    (u8 *)"ENTRY",
    (u8 *)"ENTRY_OK",
    (u8 *)"SINGLECHECK",
    (u8 *)"SINGLECHECK_OK",
    (u8 *)"COURSE",
    (u8 *)"COURSE_OK",
    (u8 *)"COURSE_DATA",
    (u8 *)"COURSE_DATA_OK",
    (u8 *)"MACHINE",
    (u8 *)"MACHINE_OK",
    (u8 *)"CONFIG",
    (u8 *)"CONFIG_OK",
    (u8 *)"COUNTERADJUST",
    (u8 *)"LINKWAIT",
    (u8 *)"LINKWAITOK",
    (u8 *)"LINKSEL",
    (u8 *)"LINKDELIVERYSTART",
    (u8 *)"LINKDELIVERY",
    (u8 *)"LINKDELIVERYOK",
    (u8 *)"LINKSELOK",
    (u8 *)"COURSEVIEW",
    (u8 *)"COURSEVIEW_OK",
    (u8 *)"LINKREQ",
    (u8 *)"LINKSTANDBY",
    (u8 *)"LINKOK",
    (u8 *)"LINK",
    (u8 *)"PAUSE",
    (u8 *)"ERROR"
};
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
Obj_1_data_1DFA4 lbl_1_data_1DFA4 __attribute__((aligned(4))) = {
    0.0f,
    0x00000000U,
    -1,
    {0x00U, 0x00U}
};
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
Obj_1_data_1DFB0 lbl_1_data_1DFB0 __attribute__((aligned(8))) = {
    30.0f,
    {0xC4U, 0xAEU, 0xB0U, 0x00U, 0x45U, 0x3FU, 0x9CU, 0xCDU, 0x45U, 0x26U, 0x47U, 0xD7U, 0xBEU, 0x2DU, 0x0EU, 0x56U, 0x42U, 0x03U, 0xA1U, 0xCBU, 0x44U, 0x56U, 0x2BU, 0x12U, 0x41U, 0xF0U, 0x00U, 0x00U, 0xC4U, 0xB5U, 0xA3U, 0x33U, 0x45U, 0x3FU, 0x9CU, 0xCDU, 0x45U, 0x23U, 0x96U, 0x3DU, 0xC2U, 0x5FU, 0x37U, 0x4CU, 0x42U, 0x03U, 0xA1U, 0xCBU, 0x44U, 0x4BU, 0x64U, 0xCDU, 0x41U, 0xF0U, 0x00U, 0x00U, 0xC4U, 0xAEU, 0xB0U, 0x00U, 0x45U, 0x3FU, 0x9CU, 0xCDU, 0x45U, 0x26U, 0x47U, 0xD7U, 0xBEU, 0x2DU, 0x0EU, 0x56U, 0x42U, 0x03U, 0xA1U, 0xCBU, 0x44U, 0x56U, 0x2BU, 0x12U, 0x41U, 0xF0U, 0x00U, 0x00U, 0xC4U, 0xE7U, 0x49U, 0x9AU, 0x45U, 0x26U, 0x55U, 0x9AU, 0x45U, 0x4EU, 0xD9U, 0x71U, 0x42U, 0xC9U, 0x6BU, 0x02U, 0xC3U, 0xD3U, 0xE6U, 0x66U, 0x43U, 0xADU, 0x55U, 0x81U, 0x41U, 0xF0U, 0x00U, 0x00U, 0xC4U, 0xAEU, 0xB0U, 0x00U, 0x45U, 0x3FU, 0x9CU, 0xCDU, 0x45U, 0x26U, 0x47U, 0xD7U, 0xBEU, 0x2DU, 0x0EU, 0x56U, 0x42U, 0x03U, 0xA1U, 0xCBU, 0x44U, 0x56U, 0x2BU, 0x12U, 0x41U, 0xF0U, 0x00U, 0x00U, 0x45U, 0x1BU, 0xF2U, 0x8FU, 0x45U, 0x48U, 0x12U, 0x3DU, 0x45U, 0x16U, 0xFAU, 0xE1U, 0xC3U, 0x45U, 0x70U, 0xA4U, 0x43U, 0x3CU, 0xAFU, 0xDFU, 0x42U, 0x76U, 0xA8U, 0xF6U, 0x41U, 0xF0U, 0x00U, 0x00U, 0xC4U, 0xAEU, 0xB0U, 0x00U, 0x45U, 0x3FU, 0x9CU, 0xCDU, 0x45U, 0x26U, 0x47U, 0xD7U, 0xBEU, 0x2DU, 0x0EU, 0x56U, 0x42U, 0x03U, 0xA1U, 0xCBU, 0x44U, 0x56U, 0x2BU, 0x12U, 0x42U, 0x24U, 0x00U, 0x00U, 0xC4U, 0x6CU, 0x6AU, 0xE1U, 0x45U, 0xAAU, 0x83U, 0x5CU, 0x45U, 0x32U, 0x15U, 0x9AU, 0x44U, 0x1EU, 0x65U, 0xF4U, 0xC3U, 0x08U, 0x3AU, 0xE1U, 0x44U, 0x39U, 0xAEU, 0x25U, 0x41U, 0xF0U, 0x00U, 0x00U, 0xC4U, 0xDFU, 0xC0U, 0x00U, 0x44U, 0xFCU, 0xBBU, 0x85U, 0xC5U, 0x25U, 0xFCU, 0xCDU, 0x44U, 0x10U, 0xC5U, 0xD3U, 0xC1U, 0xC5U, 0x26U, 0xE9U, 0xC3U, 0xEBU, 0xACU, 0xCDU, 0x41U, 0xF0U, 0x00U, 0x00U, 0x44U, 0x84U, 0x67U, 0x5CU, 0x46U, 0x0FU, 0xD2U, 0x85U, 0x44U, 0x80U, 0x94U, 0xCDU, 0x44U, 0x4FU, 0xA3U, 0xC7U, 0x41U, 0xBBU, 0x62U, 0x4EU, 0x44U, 0x5AU, 0xBDU, 0xB2U, 0x41U, 0xF0U, 0x00U, 0x00U, 0x44U, 0x09U, 0xDDU, 0x71U, 0x45U, 0x83U, 0x6DU, 0x85U, 0x45U, 0x2FU, 0xAFU, 0x0AU, 0x44U, 0x7CU, 0xAEU, 0xB8U, 0xC3U, 0x41U, 0x3AU, 0xE1U, 0x43U, 0x74U, 0xB4U, 0x7BU, 0x41U, 0xF0U, 0x00U, 0x00U, 0xC4U, 0x78U, 0x6BU, 0x85U, 0x45U, 0x4AU, 0xEDU, 0x48U, 0x44U, 0xF9U, 0x78U, 0xF6U, 0x43U, 0xAEU, 0x25U, 0xC3U, 0xC2U, 0xF9U, 0xA3U, 0xD7U, 0x43U, 0xFCU, 0xC3U, 0x75U, 0x41U, 0xF0U, 0x00U, 0x00U, 0xC4U, 0xAEU, 0xB0U, 0x00U, 0x45U, 0x3FU, 0x9CU, 0xCDU, 0x45U, 0x26U, 0x47U, 0xD7U, 0xBEU, 0x2DU, 0x0EU, 0x56U, 0x42U, 0x03U, 0xA1U, 0xCBU, 0x44U, 0x56U, 0x2BU, 0x12U, 0x41U, 0xF0U, 0x00U, 0x00U, 0x41U, 0xCDU, 0xCCU, 0xCDU, 0x45U, 0x7CU, 0x0CU, 0x00U, 0x45U, 0xB0U, 0xECU, 0x7BU, 0x44U, 0x78U, 0xF7U, 0x4CU, 0xC3U, 0x55U, 0x26U, 0x66U, 0x44U, 0x63U, 0xADU, 0x3FU, 0x41U, 0xF0U, 0x00U, 0x00U, 0x44U, 0x77U, 0x2CU, 0x9CU, 0x45U, 0x63U, 0xBFU, 0xAEU, 0x44U, 0xE4U, 0x96U, 0x66U, 0x44U, 0x14U, 0x9FU, 0x7DU, 0x42U, 0x9AU, 0x67U, 0xF0U, 0x44U, 0x30U, 0xECU, 0x29U, 0x41U, 0xF0U, 0x00U, 0x00U, 0x44U, 0xEEU, 0x28U, 0x52U, 0x45U, 0x8FU, 0x66U, 0x14U, 0x45U, 0xAEU, 0xB7U, 0x1FU, 0x44U, 0x51U, 0x31U, 0x06U, 0xC3U, 0x0EU, 0x38U, 0x52U, 0x44U, 0x93U, 0x10U, 0x00U, 0x41U, 0xF0U, 0x00U, 0x00U, 0x45U, 0x28U, 0x4BU, 0x5CU, 0x45U, 0x47U, 0x9BU, 0x5CU, 0x45U, 0x30U, 0x01U, 0x1FU, 0xC3U, 0xE5U, 0x55U, 0xC3U, 0x43U, 0xCEU, 0xFEU, 0x35U, 0x43U, 0x41U, 0x61U, 0x89U, 0x41U, 0xF0U, 0x00U, 0x00U, 0xC5U, 0x4EU, 0x16U, 0x66U, 0x45U, 0xF9U, 0x62U, 0xCDU, 0x45U, 0x28U, 0x26U, 0xB8U, 0xC4U, 0xDBU, 0x33U, 0x33U, 0x43U, 0x26U, 0xE1U, 0x06U, 0x43U, 0x6FU, 0xABU, 0x02U, 0x41U, 0xF0U, 0x00U, 0x00U, 0xC4U, 0xAEU, 0xB0U, 0x00U, 0x45U, 0x3FU, 0x9CU, 0xCDU, 0x45U, 0x26U, 0x47U, 0xD7U, 0xBEU, 0x2DU, 0x0EU, 0x56U, 0x42U, 0x03U, 0xA1U, 0xCBU, 0x44U, 0x56U, 0x2BU, 0x12U, 0x41U, 0xF0U, 0x00U, 0x00U, 0xC4U, 0xAEU, 0xB0U, 0x00U, 0x45U, 0x3FU, 0x9CU, 0xCDU, 0x45U, 0x26U, 0x47U, 0xD7U, 0xBEU, 0x2DU, 0x0EU, 0x56U, 0x42U, 0x03U, 0xA1U, 0xCBU, 0x44U, 0x56U, 0x2BU, 0x12U, 0x41U, 0xF0U, 0x00U, 0x00U, 0xC4U, 0xAEU, 0xB0U, 0x00U, 0x45U, 0x3FU, 0x9CU, 0xCDU, 0x45U, 0x26U, 0x47U, 0xD7U, 0xBEU, 0x2DU, 0x0EU, 0x56U, 0x42U, 0x03U, 0xA1U, 0xCBU, 0x44U, 0x56U, 0x2BU, 0x12U, 0x41U, 0xF0U, 0x00U, 0x00U, 0x45U, 0xDCU, 0x87U, 0x85U, 0x44U, 0xE0U, 0x0DU, 0x71U, 0xC5U, 0xE9U, 0xF1U, 0x9AU, 0x45U, 0x12U, 0x8BU, 0x85U, 0xC4U, 0xBFU, 0x93U, 0x33U, 0x43U, 0x2CU, 0x1EU, 0x77U, 0x41U, 0xF0U, 0x00U, 0x00U, 0xC4U, 0xAEU, 0xB0U, 0x00U, 0x45U, 0x3FU, 0x9CU, 0xCDU, 0x45U, 0x26U, 0x47U, 0xD7U, 0xBEU, 0x2DU, 0x0EU, 0x56U, 0x42U, 0x03U, 0xA1U, 0xCBU, 0x44U, 0x56U, 0x2BU, 0x12U, 0x41U, 0xF0U, 0x00U, 0x00U, 0xC4U, 0xAEU, 0xB0U, 0x00U, 0x45U, 0x3FU, 0x9CU, 0xCDU, 0x45U, 0x26U, 0x47U, 0xD7U, 0xBEU, 0x2DU, 0x0EU, 0x56U, 0x42U, 0x03U, 0xA1U, 0xCBU, 0x44U, 0x56U, 0x2BU, 0x12U, 0x41U, 0xF0U, 0x00U, 0x00U, 0x45U, 0x50U, 0xA2U, 0x8FU, 0x46U, 0x5CU, 0xADU, 0x9AU, 0x44U, 0x7EU, 0x03U, 0xD7U, 0x44U, 0x81U, 0x43U, 0xD7U, 0x43U, 0x9FU, 0xE2U, 0x2DU, 0xC5U, 0x05U, 0xABU, 0x33U, 0x41U, 0xF0U, 0x00U, 0x00U, 0x44U, 0xAEU, 0x7EU, 0xB8U, 0x45U, 0xD5U, 0x59U, 0x85U, 0xC2U, 0xCDU, 0x1EU, 0xB8U, 0x44U, 0xAEU, 0x7EU, 0xB8U, 0xC2U, 0x31U, 0x46U, 0xA8U, 0xC2U, 0xCDU, 0x1EU, 0xB8U, 0x41U, 0xF0U, 0x00U, 0x00U, 0xC3U, 0x66U, 0x68U, 0xF6U, 0x45U, 0xA9U, 0xE4U, 0xA4U, 0x44U, 0xC8U, 0x25U, 0x1FU, 0xC4U, 0x08U, 0x6AU, 0x3DU, 0xC2U, 0xACU, 0xAEU, 0x98U, 0x44U, 0x3FU, 0xE0U, 0xA4U, 0x41U, 0xF0U, 0x00U, 0x00U, 0x45U, 0x48U, 0x9DU, 0xECU, 0x45U, 0xE7U, 0xB5U, 0xD7U, 0x45U, 0x7EU, 0xA3U, 0x5CU, 0x42U, 0x4BU, 0x61U, 0x48U, 0xC4U, 0x20U, 0x83U, 0x33U, 0x44U, 0xA1U, 0x35U, 0x1FU, 0x41U, 0xF0U, 0x00U, 0x00U, 0xC3U, 0x23U, 0xB5U, 0xC3U, 0x45U, 0x56U, 0xCBU, 0x85U, 0xC4U, 0x46U, 0x5EU, 0xB8U, 0x43U, 0xF2U, 0x4DU, 0xD3U, 0x42U, 0xC6U, 0xE8U, 0xF6U, 0x43U, 0x82U, 0x16U, 0xC9U, 0x41U, 0xF0U, 0x00U, 0x00U, 0x45U, 0x10U, 0x1DU, 0xC3U, 0x45U, 0x53U, 0x9FU, 0x33U, 0xC5U, 0x14U, 0x98U, 0x00U, 0xC4U, 0x7EU, 0x20U, 0x00U, 0xC4U, 0x04U, 0x05U, 0x1FU, 0xC3U, 0x1CU, 0xD7U, 0x0AU, 0x41U, 0xF0U, 0x00U, 0x00U, 0xC4U, 0xAEU, 0xB0U, 0x00U, 0x45U, 0x3FU, 0x9CU, 0xCDU, 0x45U, 0x26U, 0x47U, 0xD7U, 0xBEU, 0x2DU, 0x0EU, 0x56U, 0x42U, 0x03U, 0xA1U, 0xCBU, 0x44U, 0x56U, 0x2BU, 0x12U, 0x41U, 0xF0U, 0x00U, 0x00U, 0x44U, 0x46U, 0xD1U, 0x89U, 0x45U, 0x82U, 0xE0U, 0x14U, 0x44U, 0x4EU, 0xAFU, 0x6DU, 0x43U, 0x00U, 0x77U, 0x8DU, 0xC1U, 0xD5U, 0x56U, 0x04U, 0x42U, 0xC6U, 0x94U, 0x7BU, 0x41U, 0xF0U, 0x00U, 0x00U, 0xC4U, 0x8CU, 0x56U, 0x66U, 0x45U, 0x11U, 0x82U, 0x3DU, 0x45U, 0x8DU, 0xCDU, 0xAEU, 0x42U, 0xDCU, 0xCBU, 0xC7U, 0x42U, 0xD1U, 0x29U, 0xFCU, 0x43U, 0xFFU, 0x7FU, 0x7DU, 0x41U, 0xF0U, 0x00U, 0x00U, 0xC4U, 0xB2U, 0x20U, 0x00U, 0x45U, 0xBEU, 0xE8U, 0xA4U, 0x45U, 0x31U, 0xF5U, 0x71U, 0x43U, 0x5AU, 0x49U, 0x37U, 0xC0U, 0xFBU, 0x33U, 0x33U, 0x44U, 0x19U, 0x0AU, 0x1DU, 0x41U, 0xF0U, 0x00U, 0x00U, 0xC4U, 0xECU, 0xC6U, 0x66U, 0x45U, 0xCAU, 0xABU, 0xAEU, 0x45U, 0xA9U, 0xA9U, 0x48U, 0x43U, 0x4BU, 0xD6U, 0x46U, 0x42U, 0xE9U, 0x99U, 0x9AU, 0x44U, 0x52U, 0x28U, 0x00U, 0x42U, 0x48U, 0x00U, 0x00U, 0xC3U, 0x24U, 0x0FU, 0x5CU, 0x45U, 0x5FU, 0xB9U, 0x9AU, 0x44U, 0xDFU, 0x8FU, 0x0AU, 0x44U, 0x3DU, 0xDDU, 0x2FU, 0xC2U, 0xAEU, 0xCCU, 0x4AU, 0x43U, 0x6BU, 0xABU, 0x44U, 0x41U, 0xF0U, 0x00U, 0x00U, 0x43U, 0xD6U, 0xE0U, 0x00U, 0x45U, 0x92U, 0x4DU, 0x9AU, 0x44U, 0x2BU, 0x53U, 0x33U, 0xC3U, 0xBDU, 0x4CU, 0xCDU, 0x43U, 0x65U, 0xADU, 0xD3U, 0xC2U, 0x5CU, 0x06U, 0x25U, 0x41U, 0xF0U, 0x00U, 0x00U, 0x43U, 0xD6U, 0xE0U, 0x00U, 0x45U, 0x92U, 0x4DU, 0x9AU, 0x44U, 0x2BU, 0x53U, 0x33U, 0xC3U, 0xBDU, 0x4CU, 0xCDU, 0x43U, 0x65U, 0xADU, 0xD3U, 0xC2U, 0x5CU, 0x06U, 0x25U, 0x41U, 0xF0U, 0x00U, 0x00U, 0xC4U, 0x85U, 0x59U, 0x9AU, 0x46U, 0x5FU, 0x59U, 0x33U, 0xC5U, 0x7DU, 0xF3U, 0x33U, 0xC4U, 0x94U, 0x76U, 0x66U, 0xC2U, 0x8AU, 0xE5U, 0x60U, 0xC5U, 0x81U, 0x67U, 0x33U, 0x41U, 0xF0U, 0x00U, 0x00U, 0x44U, 0x07U, 0xD0U, 0xA4U, 0x45U, 0xCAU, 0x09U, 0x1FU, 0x44U, 0x12U, 0xD7U, 0xCFU, 0x43U, 0xFBU, 0xC6U, 0x25U, 0xC2U, 0xC1U, 0x56U, 0x87U, 0x44U, 0x05U, 0xC8U, 0x83U, 0x41U, 0xF0U, 0x00U, 0x00U, 0x45U, 0x81U, 0x71U, 0x1FU, 0x46U, 0x83U, 0x0DU, 0x9AU, 0xC5U, 0x3AU, 0x13U, 0x33U, 0x45U, 0x81U, 0x71U, 0x1FU, 0x43U, 0x0CU, 0xD4U, 0x7BU, 0xC5U, 0x3AU, 0x13U, 0x33U, 0x42U, 0x70U, 0x00U, 0x00U, 0x43U, 0xA3U, 0x48U, 0x31U, 0x46U, 0x87U, 0x89U, 0x9AU, 0xC5U, 0xBBU, 0x43U, 0x33U, 0x43U, 0xA3U, 0x48U, 0x31U, 0xC1U, 0x20U, 0x00U, 0x00U, 0xC5U, 0xBBU, 0x43U, 0x33U, 0x41U, 0xF0U, 0x00U, 0x00U, 0x44U, 0x91U, 0x02U, 0x3DU, 0x46U, 0x60U, 0xA1U, 0x33U, 0xC5U, 0x4CU, 0xE9U, 0x9AU, 0x44U, 0x91U, 0x02U, 0x3DU, 0x43U, 0xF1U, 0x72U, 0xF2U, 0xC5U, 0x4CU, 0xE9U, 0x9AU, 0x41U, 0xF0U, 0x00U, 0x00U, 0x43U, 0x19U, 0x3BU, 0xA6U, 0x45U, 0x71U, 0xB4U, 0x00U, 0x45U, 0x63U, 0x73U, 0x85U, 0x44U, 0x15U, 0xF2U, 0x7FU, 0xC3U, 0x16U, 0x70U, 0xA4U, 0x44U, 0x67U, 0xC4U, 0xDDU, 0x41U, 0xF0U, 0x00U, 0x00U, 0x45U, 0x2EU, 0x5AU, 0xE1U, 0x45U, 0x6CU, 0xEDU, 0x9AU, 0x44U, 0xB3U, 0xF0U, 0x52U, 0x44U, 0x93U, 0xC5U, 0x71U, 0xC3U, 0x65U, 0x02U, 0x8FU, 0xC3U, 0x4FU, 0xBAU, 0xE1U, 0x41U, 0xF0U, 0x00U, 0x00U, 0x45U, 0x27U, 0xDEU, 0x8FU, 0x45U, 0x5FU, 0xCCU, 0x00U, 0xC5U, 0x1AU, 0x91U, 0x9AU, 0x44U, 0x58U, 0x16U, 0x14U, 0xC1U, 0xC2U, 0x39U, 0x58U, 0xC4U, 0x40U, 0xD0U, 0xA4U}
};
#pragma explicit_zero_data reset

static char str_grid[8] = "GRID";

static u8 s_bss_6D600 __attribute__((aligned(32)));
static u8 s_bss_6D601;
ScreenFx lbl_1_bss_6D620[4] __attribute__((aligned(32)));
static ScreenFx lbl_1_bss_6D680[4];
static ScreenFx lbl_1_bss_6D6E0[4];
static ScreenFx lbl_1_bss_6D740;
ScreenFx lbl_1_bss_6D758 __attribute__((aligned(8)));
u32 lbl_1_bss_6D770 __attribute__((aligned(16)));
u32 lbl_1_bss_6D774 __attribute__((aligned(4)));
static Obj_1_bss_6D778_At0 *s_bss_6D778 __attribute__((aligned(8)));
static f32 lbl_1_bss_6D77C[4];
static f32 lbl_1_bss_6D78C[3];
static s32 lbl_1_bss_6D798;
static u32 lbl_1_bss_6D79C;
static u32 lbl_1_bss_6D7A0;
static u32 lbl_1_bss_6D7A4;

#pragma section code_type ".fzgxpool"
static void screen_effect_b_bss_order(void) {
    volatile u8 s; /* fzgx-allow: S2 layout primer sink */
    s = s_bss_6D600;
    s = s_bss_6D601;
    s = *(u8 *)&lbl_1_bss_6D620;
    s = *(u8 *)&lbl_1_bss_6D680;
    s = *(u8 *)&lbl_1_bss_6D6E0;
    s = *(u8 *)&lbl_1_bss_6D740;
    s = *(u8 *)&lbl_1_bss_6D758;
    s = *(u8 *)&lbl_1_bss_6D770;
    s = *(u8 *)&lbl_1_bss_6D774;
    s = *(u8 *)&s_bss_6D778;
    s = *(u8 *)&lbl_1_bss_6D77C;
    s = *(u8 *)&lbl_1_bss_6D78C;
    s = *(u8 *)&lbl_1_bss_6D798;
    s = *(u8 *)&lbl_1_bss_6D79C;
    s = *(u8 *)&lbl_1_bss_6D7A0;
    s = *(u8 *)&lbl_1_bss_6D7A4;
}
#pragma section code_type ".text"





/* begin game/main_rel/car_types.h (deltawave784/fzgx, CC0) */
#ifndef GAME_MAIN_REL_CAR_TYPES_H
#define GAME_MAIN_REL_CAR_TYPES_H

// Types (and the externs that name them) of car.c, hoisted out of its prologue so that
// a block can compile standalone and under the prologue. Hand-owned (librarian).




typedef struct {
    u8 pad0[0x24];
    void *field_24;
} EventData;

typedef struct {
    u8 pad0[0x8];
    EventData *field_8;
    void *field_c;
} EventObject;

struct fn_1_7F954_lbl_801A6410 {
    u32 unk_0;
};

struct fn_1_7FA04_lbl_801A6410 {
    u32 unk_0;
};

typedef struct {
    u8 pad0[0x40];
    void *value;
} ResourceHolder;

typedef struct {
    u32 x;
    u32 y;
    u32 z;
} RawVec3;

/* begin game/vec3.h (deltawave784/fzgx, CC0) */
#ifndef GAME_VEC3_H
#define GAME_VEC3_H

// Three-float vector shared by the main_rel type headers (camera, car, font, ghost,
// live_camera each carried an identical private copy); Vec3f likewise (car, screen_effect,
// stcoli). Hand-owned (librarian).




#endif  // GAME_VEC3_H

/* end game/vec3.h */

typedef struct {
    u8 _pad_000[0x7c];
    Vec3 field_07c;
    u8 _pad_088[0xc4];
    Vec3 field_14c;
} Fn184644Object;


typedef struct Fn195158Object Fn195158Object;


struct TargetObj {
    char pad[0x60];
    char field_0x60[0xc];
    f32 field_0x6c;
    char pad2[0xc];
    f32 field_0x7c;
};



typedef struct {
    u32 entries[41];
} FnTable;

typedef struct {
    u8 pad_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_c;
    s32 field_10;
    s32 field_14;
} Fn1_8F45C_Object;



typedef struct Fn195158Data Fn195158Data;


typedef struct Fn195158Car Fn195158Car;




typedef struct {
    u8 pad0[0x12];
    u16 field_12;
    u8 pad14[0x12];
    u8 field_26;
    void *field_28;
    u8 pad2c[8];
    void *field_34;
    u8 pad38[0x14];
    u8 field_4c;
} Node;


typedef struct {
    u8 pad0[0x24];
    void *field_24;
    f32 field_28;
    f32 field_2c;
} OutData;

typedef struct {
    u8 pad0[0x1c];
    Node *field_1c;
    u8 pad20[0x128];
    u16 field_148;
    u8 pad14a[6];
    OutData *field_150;
    void *field_154;
} Owner;

typedef struct Fn1967A8Resource Fn1967A8Resource;


typedef struct Fn196968Object Fn196968Object;


typedef struct Fn1969E8Owner Fn1969E8Owner;


typedef struct Fn196BC0Object Fn196BC0Object;


typedef struct Fn196A68Object Fn196A68Object;



/* game/vec3.h: inlined above */


typedef struct {
    u8 pad_0[0x400];
    u8 mtx[0x70];
    u8 mtx2[0x30];
} CamObj;

typedef struct {
    u8 pad_0[0x118];
    u32 unk_118;
    u32 unk_11C;
    u8 pad_120[0x20];
    s32 unk_140;
    f32 unk_144;
    f32 unk_148;
    f32 unk_14C;
    f32 unk_150;
} CarSound;

typedef struct {
    u32 flags;
    u8 pad_4[0x498];
    CarSound *sound;
} fn_1_85F90_Car;

/* retail takes (obj, idx, mask, mask2) (fn_1_8F198 passes all four); non-prototype until fn_1_8F45C passes its own four through */

#endif  // GAME_MAIN_REL_CAR_TYPES_H

/* end game/main_rel/car_types.h */
/* game/vec3.h: inlined above */

/* Colour/intensity key of one fade channel. */
typedef struct {
    s8 unk_0;
    f32 unk_4;
    f32 unk_8;
    u8 unk_C;
    u8 unk_D;
    u8 unk_E;
    s8 unk_F;
    s32 unk_10;
} ScreenFadeKey;

/* A key plus the preset it is heading to, interpolated over 32 frames. */
typedef struct ScreenFadeChannel {
    ScreenFadeKey key;
    struct ScreenFadeChannel *src;
} ScreenFadeChannel;

/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */



#pragma push
static inline int fade_more(u32 channel, s32 *arg) {
    u32 count = fn_1_58C4();
    *arg = channel;
    return channel < count;
}
#pragma pop

void fn_1_789E8(void) {
    ScreenFadeChannel *cur;
    ScreenFadeChannel *prev;
    ScreenFadeChannel *next;
    u32 i;
    s32 idx;
    ScreenFadeChannel *src;
    f32 t;
    f32 s;
    Vec3f pos;

    if (lbl_1_data_1DFA4.unk_8 != -1) {
        lbl_1_data_1DFA4.unk_0 = (s32)lbl_1_data_1DFA4.unk_4;
        fn_1_7A6B4();
        fn_1_7A9B8();
        if (lbl_1_bss_3BE0 != NULL) {
            if (lbl_1_bss_3BE0->unk_80 != 0) {
                fn_1_7AA50(lbl_1_data_1DFA4.unk_0);
            }
            cur = (ScreenFadeChannel *)lbl_1_bss_6D620;
            prev = (ScreenFadeChannel *)lbl_1_bss_6D680;
            next = (ScreenFadeChannel *)lbl_1_bss_6D6E0;
            for (i = 0; fade_more(i, &idx); cur++, prev++, next++, i++) {
                idx = fn_1_6B48(idx);
                if (idx >= 0) {
                    if (fn_1_6F84() != 0) {
                        fn_1_681C((u8)i, (u32 *)&pos);
                    } else {
                        fn_1_862D4(idx, (Vec3 *)((Triple *)&pos));
                    }
                    if (fn_1_1FB80( (void *)(Vec3f *)(&pos), 0x4000) & 0x4000) {
                        src = (ScreenFadeChannel *)&lbl_1_bss_6D740;
                    } else {
                        src = (ScreenFadeChannel *)&lbl_1_bss_6D758;
                    }
                } else {
                    src = (ScreenFadeChannel *)&lbl_1_bss_6D758;
                }
                if (src != cur->src) {
                    prev->key = cur->key;
                    prev->src = cur->src;
                    *cur = *src;
                    *next = *src;
                    if (prev->key.unk_F == 0) {
                        prev->key.unk_0 = next->key.unk_0;
                        prev->key.unk_4 = next->key.unk_8;
                        prev->key.unk_8 = next->key.unk_8 + (next->key.unk_8 - next->key.unk_4);
                        prev->key.unk_C = next->key.unk_C;
                        prev->key.unk_D = next->key.unk_D;
                        prev->key.unk_E = next->key.unk_E;
                    }
                    if (next->key.unk_F == 0) {
                        next->key.unk_0 = prev->key.unk_0;
                        cur->key.unk_F = prev->key.unk_F;
                        next->key.unk_4 = prev->key.unk_8;
                        next->key.unk_8 = prev->key.unk_8 + (prev->key.unk_8 - prev->key.unk_4);
                        next->key.unk_C = prev->key.unk_C;
                        next->key.unk_D = prev->key.unk_D;
                        next->key.unk_E = prev->key.unk_E;
                    }
                    cur->src = src;
                    cur->key.unk_10 = (next->key.unk_0 == prev->key.unk_0) ? 0 : 32;
                }
                if (next->key.unk_F != 0) {
                    *next = *src;
                }
                src = cur->src;
                if (cur->key.unk_10 < 32) {
                    cur->key.unk_10++;
                } else {
                    cur->key.unk_F = src->key.unk_F;
                }
                t = cur->key.unk_10 / 32.0f;
                s = 1.0f - t;
                if (prev->key.unk_4 != next->key.unk_4) {
                    cur->key.unk_4 = (s * prev->key.unk_4) + (t * next->key.unk_4);
                } else {
                    cur->key.unk_4 = next->key.unk_4;
                }
                if (prev->key.unk_8 != next->key.unk_8) {
                    cur->key.unk_8 = (s * prev->key.unk_8) + (t * next->key.unk_8);
                } else {
                    cur->key.unk_8 = next->key.unk_8;
                }
                if (prev->key.unk_C != next->key.unk_C) {
                    cur->key.unk_C = (s * prev->key.unk_C) + (t * next->key.unk_C);
                } else {
                    cur->key.unk_C = next->key.unk_C;
                }
                if (prev->key.unk_D != next->key.unk_D) {
                    cur->key.unk_D = (s * prev->key.unk_D) + (t * next->key.unk_D);
                } else {
                    cur->key.unk_D = next->key.unk_D;
                }
                if (prev->key.unk_E != next->key.unk_E) {
                    cur->key.unk_E = (s * prev->key.unk_E) + (t * next->key.unk_E);
                } else {
                    cur->key.unk_E = next->key.unk_E;
                }
            }
        }
        lbl_1_data_1DFA4.unk_4++;
    }
}


typedef struct { u32 flags; s32 count; void *nodes; } Sig_fn_1_79C88_EffectManager;
typedef struct { u8 pad[0xD4]; u32 count; u8 pad2[0x4b0-0xD8]; } Rec_D4;
void fn_1_78EBC(void) {
    Obj_1_bss_3BE0_Target **v0;
    u8 *v13;
    u32 v4;
    u32 v3;
    u8 *v1;
    u32 v11;
    u32 *v10;
    u8 *v18;
    Obj_1_data_2A7E0 *v2;
    u32 v14;
    struct { u32 value; } v19;
    f32 v6,v16,v20;
    if(lbl_1_data_1DFA4.unk_8 != -1) {
        v0=&lbl_1_bss_3BE0;
        if(*v0) {
            v1=(u8 *)(*v0)->unk_1C;
            v3=*(u32 *)&lbl_1_bss_3BE4;
            v2=&lbl_1_data_2A7E0;
            v4=0;
            while(v4 < (*v0)->unk_18) {
                if(v4==0) lbl_8006DCA4();
                else lbl_8006DFE8(v3+44);
                fn_80072558();
                v10=*(u32 **)(v1+224);
                v11=0;
                while(v11 < *(u32 *)(v1+220)) {
                    v14=fn_1_7A648((Sig_fn_1_79C88_EffectManager *)*v10);
                    if(v14) {
                        if(*(u32 *)(v1+272) || *(u32 *)(v1+276) || *(u32 *)(v1+280) || *(u32 *)(v1+284)) {
                            v20 = 0.0166666675f;
{
    s32 v12;
                            v13=v1; v12=0;
                            do {
                                f32 *v15=*(f32 **)(v13+272);
                                if(v15) {
                                    v16=v20*v2->unk_1C[0];
                                    fn_1_5616C(v12,v15[0]*v16,v15[1]*v16);
                                }
                                v12++; v13+=4;
                            }while(v12<4);
}
                            fn_1_556F8((Sig_fn_1_556F8_Fn1_556F8Object *)v14);
                            fn_1_56018(0);
                        } else fn_1_556F8((Sig_fn_1_556F8_Fn1_556F8Object *)v14);
                    }
                    v11++; v10++;
                }
                v18=*(u8 **)(((u8 *)(*v0)->unk_1C + 216) + v4*1200);
                lbl_8006DAEC();
                v19.value=0;
                while(v19.value < ((Rec_D4 *)(*v0)->unk_1C)[v4].count) {
                    lbl_8006DBE4();
                    lbl_8006E0A4((u32)(v18+4));
                    mathutil_mtxA_rotate_z(*(s16 *)(v18+20));
                    mathutil_mtxA_rotate_y(*(s16 *)(v18+18));
                    mathutil_mtxA_rotate_x(*(s16 *)(v18+16));
                    lbl_8006E13C(v18+24);
                    v6=*(f32 *)(v18+24)>*(f32 *)(v18+28)?*(f32 *)(v18+24):*(f32 *)(v18+28);
                    v20=*(f32 *)(v18+32)>v6?*(f32 *)(v18+32):v6;
                    fn_1_55FC4(v20);
                    {u32 v8=fn_1_79C88(*(EffectManager **)v18, 0, 0, v20);
                    if(v8) fn_1_5575C((Sig_fn_1_5575C_Fn1_5575CObject *)v8);}
                    v19.value++; v18+=36;
                }
                lbl_8006DC20();
                v4++; v3+=160; v1+=1200;
            }
        }
    }
}




// Release the active screen-effect resources and reset the effect state.
void fn_1_79100(void) {
    fn_1_9A864();

    if (!fn_1_7B074()) {
        if (lbl_1_bss_6D770 != 0 || lbl_1_bss_6D774 != 0) {
            fn_8006FDEC();
        }

        if (lbl_1_bss_6D770 != 0) {
            fn_80071718((void *)lbl_1_bss_6D770);
            lbl_1_bss_6D770 = 0;
        }

        if (lbl_1_bss_6D774 != 0) {
            fn_800711A8((void *)lbl_1_bss_6D774);
            lbl_1_bss_6D774 = 0;
        }
    }

    fn_1_14CB4();
    fn_1_FA84();
    lbl_1_data_1DFA4.unk_8 = -1;
}

typedef struct {
    Obj_1_bss_6D778_At0 *unk_0;
    const u8 *unk_4;
} ScreenEffectEntry;

typedef struct {
    s32 count;
    u8 pad_4[0x4];
    ScreenEffectEntry *entries;
} ScreenEffectTable;

#pragma opt_common_subs off
void fn_1_791B0(void) {
    struct { s32 value; } i;
    ScreenEffectTable *table;

    s_bss_6D778 = 0;
    if (lbl_1_data_1DFA4.unk_8 < 0) {
        return;
    }

    table = (ScreenEffectTable *)lbl_1_bss_6D774;
    if (table == 0) {
        return;
    }

    for (i.value = 0; i.value < table->count; i.value++) {
        if (((ScreenEffectEntry *)(table->entries))[i.value].unk_4[0] == 'C' &&
            ((ScreenEffectEntry *)(table->entries))[i.value].unk_4[3] == '_' &&
            ((ScreenEffectEntry *)(table->entries))[i.value].unk_4[4] == 'M' &&
            ((ScreenEffectEntry *)(table->entries))[i.value].unk_4[5] == 'A' &&
            ((ScreenEffectEntry *)(table->entries))[i.value].unk_4[6] == 'P' &&
            ((ScreenEffectEntry *)(table->entries))[i.value].unk_4[7] == '\0') {
            s_bss_6D778 = ((ScreenEffectEntry *)(table->entries))[i.value].unk_0;
            return;
        }
    }
}
#pragma opt_common_subs reset




typedef struct fn_1_7926C_Entry {
    f32 unk_0;
    f32 unk_4[3];
    f32 unk_10[3];
} fn_1_7926C_Entry;



void fn_1_7926C(s32 arg0) {
    f32 fzgx_live;
    FontDrawPacket packet;
    FontDrawPacket packet2;
    u32 texture;
    u32 texture2;
    u32 format;
    u32 unused14;
    u32 unused10;
    u16 width;
    u16 height;
    u8 flag;
    fn_1_7926C_Entry *entry;
    f32 x;
    f32 y;
    f32 w;
    f32 h;
    f32 dx;
    f32 dy;
    s32 idx;

    fn_80038EEC(0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    fn_80074188(0, 0, 640, 480);
    fn_1_4E638(0);

    if (arg0 != 0) {
        packet = lbl_1_rodata_26F8;
        packet.image = VERSION_SELECT(0x9458, 0x9458, 0x9457);
        packet.x = 320.0f;
        packet.y = 240.0f;
        packet.z += 0.03f;
        packet.alpha = 0.75f;
        fn_1_4F734(&packet);
    }

    if (s_bss_6D778->unk_18 > 1) {
        fn_80036070((const Sig_fn_80036070_Fn80036070Data *)(s_bss_6D778->unk_24 + 0x20),
                    &texture2, &width, &height, &format, &unused14, &unused10, &flag);
        texture2 += 0x80000000;
        packet2 = lbl_1_rodata_26F8;
        packet2.x = 0.0f;
        packet2.y = 0.0f;
        packet2.z += 0.02f;
        packet2.flags |= 0x800000;
        packet2.format = format;
        packet2.width = width;
        packet2.height = height;
        packet2.pixels = (void *)texture2;
    }

    fn_80036070((const Sig_fn_80036070_Fn80036070Data *)s_bss_6D778->unk_24,
                &texture, &width, &height, &format, &unused14, &unused10, &flag);
    texture += 0x80000000;
    packet = lbl_1_rodata_26F8;

    if (arg0 != 0) {
        packet.scale_x = 1.5f;
        packet.scale_y = 1.5f;
        x = 480.0f;
        y = 360.0f + (128.0f * (0.5f * packet.scale_x));
    } else {
        packet.scale_x = 1.0f;
        packet.scale_y = 1.0f;
        x = (640.0f - (128.0f * (0.5f * packet.scale_x))) - 8.0f;
        y = 408.0f;
    }

    w = width;
    h = height;
    dx = (0.5f * w) * packet.scale_x;
    dy = h * packet.scale_y;
    x -= dx;
    y -= dy;
    packet.x = x;
    packet.y = y;
    packet.z += 0.02f;
    packet.flags |= 0x800000;
    packet.format = format;
    packet.width = width;
    packet.height = height;
    packet.pixels = (void *)texture;
    { GXColor white = {0xFF, 0xFF, 0xFF, 0xFF}; packet.color = white; }

    if (s_bss_6D778->unk_18 > 1) {
        fn_1_51914(&packet2);
        fn_1_51990(&packet);
    }
    fn_1_4F734(&packet);

    idx = lbl_1_data_1DFA4.unk_8;
    idx = ((u32)idx < 46) ? idx : 0;
    entry = &((fn_1_7926C_Entry *)&lbl_1_data_1DFB0)[idx];
    fn_8006F120((Vec3 *)entry->unk_4, (Vec3 *)entry->unk_10);
    fn_8006F774(width * packet.scale_x, height * packet.scale_y);
    fzgx_live = entry->unk_0;
    fn_1_D07E0(fzgx_live, x, y);
    fn_8006F774(640.0f, 480.0f);
}






void fn_1_79654(void) {
    f32 mtx[3][4];
    f32 proj[6];
    f32 vp[7];
    u32 a;
    u32 b;
    u32 c;
    u32 d;
    u8 mode;
    u32 i;
    s8 state;
    struct { s32 value; } flag;

    if ((lbl_1_bss_960 == 2 || lbl_1_bss_960 == 9) && s_bss_6D778 != 0) {
        mode = 0;
        state = camera_get_state();
        if (state == 0) {
            if ((((u32 *)&lbl_1_data_3D544)[0] >> 23) & 1) {
                mode = 1;
            }
        } else if (state == 7 || (state == 6 && fn_1_5348() == 4)) {
            for (i = 0; i < fn_1_58C4(); i++) {
                if ((((u32 *)&lbl_1_data_3D544)[i] >> 23) & 1) {
                    mode = fn_1_58C4();
                }
            }
        }
        if (mode == 1 || (u8)(mode - 3) <= 1) {
            lbl_8006DD14(((Cam_801A6D00 **)&lbl_801A6D00)[0]->mtx, mtx);
            fn_80038F10(proj);
            GXGetScissor(&a, &b, &c, &d);
            GXGetProjectionv(vp);
            fn_1_550A8();
            flag.value = 1;
            if (!((u8)(mode - 3) <= 1)) {
                flag.value = 0;
            }
            fn_1_7926C(flag.value);
            fn_1_550E0();
            fn_80072270(vp);
            fn_80074188(a, b, c, d);
            fn_80038EEC(proj[0], proj[1], proj[2], proj[3], proj[4], proj[5]);
            lbl_8006DD14(mtx, ((Cam_801A6D00 **)&lbl_801A6D00)[0]->mtx);
        }
    }
}

typedef struct {
    f32 unk_0;
    f32 unk_4;
    f32 unk_8;
    s16 unk_C;
    s16 unk_E;
    s16 unk_10;
    u8 pad_12[0x6];
    f32 unk_18;
    f32 unk_1C;
    f32 unk_20;
    u8 pad_24[0xd0];
    void *unk_F4;
    u8 pad_F8[0xc];
    u32 unk_104;
} ScreenEffectSource;


void fn_1_79810(void) {
    u32 source_flags;
    Obj_1_bss_3BE4 *dst;
    ScreenEffectSource *src;
    s32 i;

    i = 0;
    dst = *(Obj_1_bss_3BE4 **)&lbl_1_bss_3BE4;
    src = (ScreenEffectSource *)lbl_1_bss_3BE0->unk_1C;
    while (i < (s32)lbl_1_bss_3BE0->unk_18) {
        source_flags = dst->unk_9C;
        fn_80008BEC(dst, 0, 0xa0);
        dst->unk_9C = source_flags;
        dst->unk_8 = src->unk_0;
        dst->unk_C = src->unk_4;
        dst->unk_10 = src->unk_8;
        dst->unk_14 = src->unk_0 - src->unk_18;
        dst->unk_18 = src->unk_4 - src->unk_1C;
        dst->unk_1C = src->unk_8 - src->unk_20;
        dst->unk_20 = src->unk_C;
        dst->unk_22 = src->unk_E;
        dst->unk_24 = src->unk_10;
        dst->unk_26 = src->unk_C;
        dst->unk_28 = src->unk_E;
        dst->unk_2A = src->unk_10;
        lbl_8006D758();
        lbl_8006DB74((u8 *)dst + 0x2c);
        lbl_8006E0C8((u8 *)src + 0x18);
        lbl_8006DB74((u8 *)dst + 0x5c);
        if (src->unk_F4 != 0) {
            dst->unk_98 = *(f32 *)((u8 *)src->unk_F4 + 0xc);
        }
        source_flags = src->unk_104;
        dst->unk_0 |= source_flags;
        i++;
        src = (ScreenEffectSource *)((u8 *)src + 0x4b0);
        dst = (Obj_1_bss_3BE4 *)((u8 *)dst + 0xa0);
    }
}









/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */



static inline void fx_reset(ScreenFx *e) {
    e->active = 0;
    e->type = 5;
    e->unk_4 = 0.0f;
    e->unk_8 = 100.0f;
    e->unk_C = 0;
    e->unk_D = 0;
    e->unk_E = 0;
}

static inline void fx_lookup(ScreenFx *e, s32 key) {
    const ScreenFxEntry *ent;

    fx_reset(e);
    for (ent = lbl_1_rodata_3278; ent->key != -1; ent++) {
        if (ent->key == lbl_1_data_2A7E0.unk_0) {
            e->active = 1;
            e->type = ent->type;
            e->unk_4 = ent->unk_4;
            e->unk_8 = ent->unk_8;
            e->unk_C = ent->unk_C;
            e->unk_D = ent->unk_D;
            e->unk_E = ent->unk_E;
        }
    }
}


void fn_1_79948(void) {
    ScreenFx *e;
    const ScreenFxEntry *ent;
    s32 i;

    if (lbl_1_bss_3BE0 != NULL && lbl_1_bss_3BE0->unk_80 != 0) {
        lbl_1_bss_6D758.active = 1;
        lbl_1_bss_6D758.type = lbl_1_bss_3BE0->unk_84 != 0 ? *(s8 *)lbl_1_bss_3BE0->unk_84 : 4;
        fn_1_7AA50(0.0f);
    } else {
        fx_reset(&lbl_1_bss_6D758);
    }

    e = &lbl_1_bss_6D740;
    fx_reset(e);
    for (ent = lbl_1_rodata_3278; ent->key != -1; ent++) {
        if (ent->key == lbl_1_data_2A7E0.unk_0) {
            e->active = 1;
            lbl_1_bss_6D740.type = ent->type;
            e->unk_4 = ent->unk_4;
            e->unk_8 = ent->unk_8;
            e->unk_C = ent->unk_C;
            e->unk_D = ent->unk_D;
            e->unk_E = ent->unk_E;
        }
    }

    for (i = 0; i < 4; i++) {
        lbl_1_bss_6D620[i] = lbl_1_bss_6D758;
        lbl_1_bss_6D620[i].unk_14 = &lbl_1_bss_6D758;
        lbl_1_bss_6D620[i].unk_10 = 0x20;
        lbl_1_bss_6D680[i] = lbl_1_bss_6D620[i];
        lbl_1_bss_6D6E0[i] = lbl_1_bss_6D620[i];
    }
    fn_1_7E8F4();
}

typedef struct {
    u32 type;
    u32 unk04;
    void *resource;
    f32 threshold;
} EffectNode;

typedef struct {
    u8 unk00[0x14];
    f32 scale;
} EffectData;

typedef struct {
    u8 unk00[0x8];
    f32 angle;
} EffectResult;



static inline f32 fn_1_79C88_operand(f32 left, f32 right) { return left * right; }
s32 fn_1_79C88(EffectManager *manager, u32 *out, s32 reverse, f32 value) {
    void * fzgx_live;
    EffectData *data;
    f32 *rodata = (((f32 *)&lbl_1_rodata_3278));
    EffectNode *node;
    EffectResult result;
    f32 phase;
    f32 limit;
    f32 inv;
    f32 factor;
    f32 tmp;
    s32 index;
    s32 i;

    node = (EffectNode *)manager->nodes;
    data = (EffectData *)node->resource;
    if (((0) == data)) {
        return 0;
    }

    lbl_8006E1B0((u8 *)data + 8, &result);
    phase = -result.angle;
    limit = -((GlobalData *)lbl_801A6D00)->value;
    if ((manager->flags & 2) != 0) {
        if (limit < 1.1920929e-07f) {
            index = 0;
        } else {
            index = 0;
            while (index < manager->count) {
                if (limit < node->threshold) {
                    break;
                }
                index++;
                node++;
            }
        }
    } else {
        if (phase < 1.1920929e-07f) {
            index = 0;
        } else {
            tmp = 2.0f * data->scale;
            value = tmp * value;
            factor = phase * fn_1_A71AC();
            inv = 240.0f;
            index = 0;
            while (index < manager->count) {
                if (value > fn_1_79C88_operand((node->threshold / inv), factor)) {
                    break;
                }
                index++;
                node++;
            }
        }
    }

    if (node->resource != 0 && index < manager->count) {
        if (reverse != 0) {
            for (i = index; i < manager->count; i++) {
                if (node->resource == 0) {
                    break;
                }
                node++;
            }
            node--;
        }
        if (out != 0) {
            *out = node->type;
        }
        fzgx_live = node->resource;
        return (s32)fzgx_live;
    }
    if (out != 0) {
        *out = 0;
    }
    return 0;
}

typedef struct {
u32 id;
u32 unk_4;
void *unk_8;
f32 time;
} fn_1_79E54_EffectEntry;
static inline f32 fn_1_79E54_effect_clamp_final(f32 low, f32 high, f32 value)
{
if (value < low) {
return low;
} else {
return value > high ? high : value;
}
}
void *fn_1_79E54(Sig_fn_1_7A67C_EffectTable *arg0, u32 *outId, f32 *outF, s32 advance, f32 scale) { s32 n31;
s32 n30;
const struct fn_1_7A240_lbl_1_rodata_3278 *c;
Sig_fn_1_7A67C_EffectTable *tbl;
EffectObj *obj;
fn_1_79E54_EffectEntry *e;
s32 i;
s32 has1;
s32 has40;
s32 count;
f32 result;
f32 depth;
f32 dist;
f32 blend;
f32 factor;
f32 t;
f32 k;
f32 prevTime;
fn_1_79E54_EffectEntry *p;
Fn183D28Vec3 pos;
blend = scale;
c = (const struct fn_1_7A240_lbl_1_rodata_3278 *)&lbl_1_rodata_3278;
*outF = c->unk_54;
e = (fn_1_79E54_EffectEntry *)arg0->entries;
obj = (EffectObj *)e->unk_8;
if (obj == ((void *)0) ) {
return ((void *)0) ;
}
tbl = arg0;
count = tbl->count;
has40 = tbl->flags & 0x40;
has1 = tbl->flags & 1;
n30 = has40 ? count - 2 : count;
n31 = has1 ? n30 - 1 : n30;
if (tbl->flags & 0x80) {
result = c->unk_70;
} else {
result = lbl_1_data_4;
}
lbl_8006E1B0((Fn183D28Vec3 *)obj->unk_8, &pos);
depth = -pos.z;
dist = -lbl_801A6D00->unk_2C;
if (tbl->flags & 2) {
if (dist < c->unk_AC) {
i = 0;
} else {
for (i = 0; i < tbl->count; i++, e++) {
if (dist < e->time) {
if (has1) {
result = dist;
p = (fn_1_79E54_EffectEntry *)tbl->entries + n30 - 1;
prevTime = p[-1].time;
t = (dist - prevTime) / (p->time - prevTime);
*outF = ((t) < c->unk_70 ? c->unk_70 : ((t) > c->unk_54 ? c->unk_54 : (t))) ;
}
if (has40) {
if (!(tbl->flags & 0x80)) {
factor = c->unk_B0 * obj->unk_14;
blend = factor * blend;
result = c->unk_80 * blend / (depth * fn_1_A71AC());
} else if (!has1) {
result = dist;
}
}
break;
}
}
}
} else {
if (depth < c->unk_AC) {
i = 0;
} else {
f32 factorB = c->unk_B0 * obj->unk_14;
f32 inv;
blend = factorB * blend;
k = depth * fn_1_A71AC();
inv = c->unk_80;
for (i = 0; i < n31; i++, e++) {
t = e->time / inv;
if (blend > t * k) {
if (has1) {
result = c->unk_80 * blend / k;
p = (fn_1_79E54_EffectEntry *)tbl->entries + n30 - 1;
prevTime = p[-1].time;
t = (result - prevTime) / (p->time - prevTime);
*outF = ((t) < c->unk_70 ? c->unk_70 : ((t) > c->unk_54 ? c->unk_54 : (t))) ;
}
if (has40) {
if (tbl->flags & 0x80) {
result = dist;
} else if (!has1) {
result = c->unk_80 * blend / k;
}
}
break;
}
}
}
}
if (e->unk_8 != ((void *)0) && i < n31) {
if (advance && i != n31 - 1) {
    s32 j;
    for (j = i; j < n31 - 1; j++) {
        e++;
        if (!e->unk_8) {
            e--;
            break;
        }
    }
}
if (has40) {
struct { f32 low; f32 high; } bounds;
f32 endTime;
if (*outF >= (bounds.high = c->unk_54)) {
p = (fn_1_79E54_EffectEntry *)tbl->entries + count - 1;
endTime = p->time;
t = (endTime - result) / (endTime - p[-1].time);
bounds.low = c->unk_70;
*outF = fn_1_79E54_effect_clamp_final(bounds.low, bounds.high, t);
}
}
if (*outF > c->unk_70) {
if (outId != ((void *)0) ) {
*outId = e->id;
}
return e->unk_8;
}
}
if (outId != ((void *)0) ) {
*outId = 0;
}
return ((void *)0) ;
}

typedef struct {
u32 id;
u32 unk_4;
void *unk_8;
f32 time;
} fn_1_7A240_EffectEntry;
static inline f32 fn_1_7A240_effect_clamp_final(f32 low, f32 high, f32 value)
{
if (value < low) {
return low;
} else {
return value > high ? high : value;
}
}
void *fn_1_7A240(Sig_fn_1_7A67C_EffectTable *arg0, u32 *outId, f32 *outF, Sig_fn_1_7A67C_EffectTable *arg3, f32 scale) { s32 n31;
s32 n30;
const struct fn_1_7A240_lbl_1_rodata_3278 *c;
Sig_fn_1_7A67C_EffectTable *tbl;
EffectObj *obj;
fn_1_7A240_EffectEntry *e;
s32 i;
s32 has1;
s32 has40;
s32 count;
f32 result;
f32 depth;
f32 dist;
f32 factor;
f32 t;
f32 k;
f32 prevTime;
fn_1_7A240_EffectEntry *p;
Fn183D28Vec3 pos;
c = (const struct fn_1_7A240_lbl_1_rodata_3278 *)&lbl_1_rodata_3278;
*outF = c->unk_54;
obj = ((EffectHolder *)arg0->entries)->obj;
if (obj == ((void *)0) ) {
return ((void *)0) ;
}
if (arg3 != ((void *)0) ) {
tbl = arg3;
} else {
tbl = arg0;
}
count = tbl->count;
has40 = tbl->flags & 0x40;
e = (fn_1_7A240_EffectEntry *)tbl->entries;
has1 = tbl->flags & 1;
n30 = has40 ? count - 2 : count;
n31 = has1 ? n30 - 1 : n30;
if (tbl->flags & 0x80) {
result = c->unk_70;
} else {
result = lbl_1_data_4;
}
lbl_8006E1B0((Fn183D28Vec3 *)obj->unk_8, &pos);
depth = -pos.z;
if (arg0->flags & 2) {
dist = -lbl_801A6D00->unk_2C;
} else {
dist = depth;
}
if (arg3 != ((void *)0) ) {
dist -= obj->unk_14;
}
if (tbl->flags & 2) {
if (dist < c->unk_AC) {
i = 0;
} else {
for (i = 0; i < tbl->count; i++, e++) {
if (dist < e->time) {
if (has1) {
result = dist;
p = (fn_1_7A240_EffectEntry *)tbl->entries + n30 - 1;
prevTime = p[-1].time;
t = (dist - prevTime) / (p->time - prevTime);
*outF = ((t) < c->unk_70 ? c->unk_70 : ((t) > c->unk_54 ? c->unk_54 : (t))) ;
}
if (has40) {
if (!(tbl->flags & 0x80)) {
factor = c->unk_B0 * obj->unk_14;
scale = factor * scale;
result = c->unk_80 * scale / (depth * fn_1_A71AC());
} else if (!has1) {
result = dist;
}
}
break;
}
}
}
} else {
if (depth < c->unk_AC) {
i = 0;
} else {
f32 factorB = c->unk_B0 * obj->unk_14;
f32 scaled = factorB * scale;
f32 inv;
k = depth * fn_1_A71AC();
inv = c->unk_80;
for (i = 0; i < n31; i++, e++) {
t = e->time / inv;
if (scaled > t * k) {
if (has1) {
result = c->unk_80 * scaled / k;
p = (fn_1_7A240_EffectEntry *)tbl->entries + n30 - 1;
prevTime = p[-1].time;
t = (result - prevTime) / (p->time - prevTime);
*outF = ((t) < c->unk_70 ? c->unk_70 : ((t) > c->unk_54 ? c->unk_54 : (t))) ;
}
if (has40) {
if (tbl->flags & 0x80) {
result = dist;
} else if (!has1) {
result = c->unk_80 * scaled / k;
}
}
break;
}
}
}
}
if (e->unk_8 != ((void *)0) && i < n31) {
if (arg3 != ((void *)0) ) {
obj = fn_1_7A67C( (EffectTable *)(Sig_fn_1_7A67C_EffectTable *)(arg0));
}
if (has40) {
struct { f32 low; f32 high; } bounds;
f32 endTime;
if (*outF >= (bounds.high = c->unk_54)) {
p = (fn_1_7A240_EffectEntry *)tbl->entries + count - 1;
endTime = p->time;
t = (endTime - result) / (endTime - p[-1].time);
bounds.low = c->unk_70;
*outF = fn_1_7A240_effect_clamp_final(bounds.low, bounds.high, t);
}
}
if (*outF > c->unk_70 && obj != ((void *)0) ) {
if (outId != ((void *)0) ) {
*outId = e->id;
}
return obj;
}
}
if (outId != ((void *)0) ) {
*outId = 0;
}
return ((void *)0) ;
}




s32 fn_1_7A648(void *arg0) {
    return fn_1_79C88((EffectManager *)arg0, 0, 0, 1.0f);
}


typedef struct {
    u8 unk00[0x8];
    void *value;
    u32 unk0c;
} EffectEntry;

void *fn_1_7A67C(EffectTable *table) {
    s32 index;
    EffectEntry *entry;

    index = table->count - 1;
    if ((table->flags & 1) != 0) {
        index--;
    }
    if ((table->flags & 0x40) != 0) {
        index -= 2;
    }
    entry = (EffectEntry *)table->entries;
    entry += index;
    return entry->value;
}


typedef struct fn_1_7A6B4_Curve {
    void *keys;
    u32 count;
} fn_1_7A6B4_Curve;

typedef struct fn_1_7A6B4_Anim {
    fn_1_7A6B4_Curve rot[3];
    fn_1_7A6B4_Curve pos[3];
} fn_1_7A6B4_Anim;

typedef struct fn_1_7A6B4_Source {
    f32 unk_0;
    f32 unk_4;
    f32 unk_8;
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
    u16 flags;
    fn_1_7A6B4_Anim *anim;
    f32 base_x;
    f32 base_y;
    f32 base_z;
    u8 pad_24[0xE4];
    f32 start;
    f32 end;
    u8 pad_110[0x3A0];
} fn_1_7A6B4_Source;


void fn_1_7A6B4(void) {
    Obj_1_bss_3BE0_Target **manager;
    Obj_1_bss_3BE4 *dst;
    fn_1_7A6B4_Source *src;
    s32 i;
    fn_1_7A6B4_Anim *anim;
    f32 t;
    f32 len;


    manager = &lbl_1_bss_3BE0;
    dst = (Obj_1_bss_3BE4 *)lbl_1_bss_3BE4.unk_0;
    i = 0;
    src = (fn_1_7A6B4_Source *)(*manager)->unk_1C;
    while (i < (s32)(*manager)->unk_18) {
        anim = src->anim;
        if (anim != 0) {
            t = lbl_1_data_1DFA4.unk_0;
            if (!(src->flags & 1)) {
                len = src->end - src->start;
                t -= (len * fpscr_floor(t / len));
                t += src->start;
            }
            t /= 60.0f;
            if (anim->rot[0].count != 0) {
                dst->unk_26 = dst->unk_20;
                dst->unk_20 = 182.044449f * fn_1_9E14C(anim->rot[0].keys, anim->rot[0].count, t);
            }
            if (anim->rot[1].count != 0) {
                dst->unk_28 = dst->unk_22;
                dst->unk_22 = 182.044449f * fn_1_9E14C(anim->rot[1].keys, anim->rot[1].count, t);
            }
            if (anim->rot[2].count != 0) {
                dst->unk_2A = dst->unk_24;
                dst->unk_24 = 182.044449f * fn_1_9E14C(anim->rot[2].keys, anim->rot[2].count, t);
            }
            if (anim->pos[0].count != 0) {
                dst->unk_14 = dst->unk_8 - src->base_x;
                dst->unk_8 = fn_1_9E14C(anim->pos[0].keys, anim->pos[0].count, t);
            }
            if (anim->pos[1].count != 0) {
                dst->unk_18 = dst->unk_C - src->base_y;
                dst->unk_C = fn_1_9E14C(anim->pos[1].keys, anim->pos[1].count, t);
            }
            if (anim->pos[2].count != 0) {
                dst->unk_1C = dst->unk_10 - src->base_z;
                dst->unk_10 = fn_1_9E14C(anim->pos[2].keys, anim->pos[2].count, t);
            }
            lbl_8006D7DC(&dst->unk_8);
            mathutil_mtxA_rotate_z(dst->unk_24);
            mathutil_mtxA_rotate_y(dst->unk_22);
            mathutil_mtxA_rotate_x(dst->unk_20 - src->rot_x);
            mathutil_mtxA_rotate_y(-src->rot_y);
            mathutil_mtxA_rotate_z(-src->rot_z);
            lbl_8006E0C8(src);
            lbl_8006DB74((u8 *)dst + 0x2c);
            lbl_8006D7DC(&dst->unk_14);
            mathutil_mtxA_rotate_z(dst->unk_2A);
            mathutil_mtxA_rotate_y(dst->unk_28);
            mathutil_mtxA_rotate_x(dst->unk_26 - src->rot_x);
            mathutil_mtxA_rotate_y(-src->rot_y);
            mathutil_mtxA_rotate_z(-src->rot_z);
            lbl_8006E0C8(src);
            lbl_8006DB74((u8 *)dst + 0x5c);
        }
        i++;
        dst++;
        src++;
    }
}

typedef struct {
    u8 pad_0[0xf4];
    void *resource;
    u8 pad_f8[0x4b0 - 0xf8];
} fn_1_7A9B8_ScreenEffect;

typedef struct {
    u8 pad_0[0x2c];
    u8 reset_data[0x60];
    u8 load_data[0x14];
} fn_1_7A9B8_ScreenEffectEntry;

// Resets the active screen-effect entries and releases each attached resource.
void fn_1_7A9B8(void) {
    fn_1_7A9B8_ScreenEffectEntry *entry;
    fn_1_7A9B8_ScreenEffect *effect;
    s32 i;

    i = 0;
    entry = (fn_1_7A9B8_ScreenEffectEntry *)lbl_1_bss_3BE4.unk_0;
    effect = (fn_1_7A9B8_ScreenEffect *)lbl_1_bss_3BE0->unk_1C;
    while (i < (s32)lbl_1_bss_3BE0->unk_18) {
        if (effect->resource != 0) {
            lbl_8006DBAC(&entry->reset_data);
            lbl_8006E1B0(effect->resource, &entry->load_data);
        }
        i++;
        entry++;
        effect++;
    }
}







typedef struct fn_1_7AA50_Curve {
    u32 count;
    fn_1_7AA50_Key *keys;
} fn_1_7AA50_Curve;



void fn_1_7AA50(f32 time) {
    fn_1_7AA50_Curve *c;
    f32 hi;
    f32 lo;
    f32 t;
    f32 len;

    c = (fn_1_7AA50_Curve *)lbl_1_bss_3BE0->unk_80;
    lo = lbl_1_data_4;
    hi = 0.0f;
    if (lo > c[0].keys[0].time) {
        lo = c[0].keys[0].time;
    }
    if (hi < c[0].keys[c[0].count - 1].time) {
        hi = c[0].keys[c[0].count - 1].time;
    }
    if (lo > c[1].keys[0].time) {
        lo = c[1].keys[0].time;
    }
    if (hi < c[1].keys[c[1].count - 1].time) {
        hi = c[1].keys[c[1].count - 1].time;
    }
    if (lo > c[2].keys[0].time) {
        lo = c[2].keys[0].time;
    }
    if (hi < c[2].keys[c[2].count - 1].time) {
        hi = c[2].keys[c[2].count - 1].time;
    }
    if (lo > c[3].keys[0].time) {
        lo = c[3].keys[0].time;
    }
    if (hi < c[3].keys[c[3].count - 1].time) {
        hi = c[3].keys[c[3].count - 1].time;
    }
    if (lo > c[4].keys[0].time) {
        lo = c[4].keys[0].time;
    }
    if (hi < c[4].keys[c[4].count - 1].time) {
        hi = c[4].keys[c[4].count - 1].time;
    }
    lo *= 60.0f;
    hi *= 60.0f;
    t = time - lo;
    len = hi - lo;
    t -= (len * fpscr_floor(t / len));
    t += lo;
    t /= 60.0f;
    lbl_1_bss_6D758.unk_4 = fn_1_9E14C((void *)c[0].count, (s32)c[0].keys, t);
    lbl_1_bss_6D758.unk_8 = fn_1_9E14C((void *)c[1].count, (s32)c[1].keys, t);
    lbl_1_bss_6D758.unk_C = 255.0f * fn_1_9E14C((void *)c[2].count, (s32)c[2].keys, t);
    lbl_1_bss_6D758.unk_D = 255.0f * fn_1_9E14C((void *)c[3].count, (s32)c[3].keys, t);
    lbl_1_bss_6D758.unk_E = 255.0f * fn_1_9E14C((void *)c[4].count, (s32)c[4].keys, t);
}


#ifndef REL_MAIN_REL_SCREEN_EFFECT_H
#define REL_MAIN_REL_SCREEN_EFFECT_H


// Generated by `fzgx headers --module main_rel --tu screen_effect.c`: globals of screen_effect.c (referenced by its
// functions or living in its .data block), layouts recovered from every access in the module.

// lbl_1_bss_6C8EC: .bss size 0x860, 10 refs from screen_effect.c
typedef struct {
    u8 pad_0[0xA0];
    u32 unk_A0;  // 1 loads, 0 stores
    u8 pad_A4[0x10];
    u32 unk_B4;  // 1 loads, 0 stores
    u8 pad_B8[0x24];
    u32 unk_DC;  // 9 loads, 1 stores
    u32 unk_E0;  // 3 loads, 1 stores
    u8 pad_E4[0x20];
    u32 unk_104;  // 1 loads, 1 stores
    u8 unk_108;  // 1 loads, 1 stores
    u8 pad_109[0x757];
} Obj_1_bss_6C8EC;

// lbl_1_data_1DFA4: .data size 0xC, 10 refs from screen_effect.c (own data block)
typedef struct {
    f32 unk_0;  // 2 loads, 1 stores
    u32 unk_4;  // 2 loads, 2 stores
    s16 unk_8;  // 6 loads, 2 stores
    u8 pad_A[0x2];
} Obj_1_data_1DFA4;

// lbl_1_data_1D960: .data size 0x58, 9 refs from screen_effect.c
typedef struct {
    u8 pad_0[0x4];
    u32 unk_4;  // 1 loads, 0 stores
    u8 pad_8[0x50];
} Obj_1_data_1D960;

// lbl_1_bss_6D600: .bss size 0x20, 6 refs from screen_effect.c
typedef struct {
    u8 unk_0;  // 1 loads, 0 stores
    u8 unk_1;  // 2 loads, 1 stores
    u8 pad_2[0x1E];
} Obj_1_bss_6D600;
/* Non-owning section view; the original member objects keep their definitions. */

// lbl_1_data_1DAC0: .data size 0x44, 6 refs from screen_effect.c (own data block)

// lbl_1_data_1DCF0: .data size 0x4, 5 refs from screen_effect.c (own data block)

// lbl_1_bss_3BE4: .bss size 0x1C, 5 refs from screen_effect.c
typedef struct {
    u32 unk_0;  // 12 loads, 4 stores
    u8 pad_4[0x4];
    f32 unk_8;  // 1 loads, 3 stores
    f32 unk_C;  // 1 loads, 3 stores
    f32 unk_10;  // 1 loads, 3 stores
    f32 unk_14;  // 0 loads, 3 stores
    f32 unk_18;  // 0 loads, 3 stores
    f32 unk_1C;  // 0 loads, 3 stores
    s16 unk_20;  // 2 loads, 3 stores
    s16 unk_22;  // 2 loads, 3 stores
    s16 unk_24;  // 2 loads, 3 stores
    s16 unk_26;  // 1 loads, 3 stores
    s16 unk_28;  // 1 loads, 3 stores
    s16 unk_2A;  // 1 loads, 3 stores
    u8 pad_2C[0x6C];
    f32 unk_98;  // 0 loads, 2 stores
    u32 unk_9C;  // 2 loads, 2 stores
} Obj_1_bss_3BE4;

// lbl_1_bss_6D7A8: .bss size 0x18, 5 refs from screen_effect.c
typedef struct {
    u16 unk_0;  // 1 loads, 1 stores
    u16 unk_2;  // 1 loads, 1 stores
    u16 unk_4;  // 1 loads, 1 stores
    u8 pad_6[0x2];
    u32 unk_8;  // 3 loads, 1 stores
    u32 unk_C;  // 3 loads, 1 stores
    u32 unk_10;  // 2 loads, 1 stores
    u16 unk_14;  // 4 loads, 3 stores
    u16 unk_16;  // 5 loads, 4 stores
} Obj_1_bss_6D7A8;

// lbl_1_data_1D9B8: .data size 0x108, 5 refs from screen_effect.c
typedef struct {
    u8 pad_0[0x5];
    u8 unk_5;  // 3 loads, 0 stores
    u8 pad_6[0x102];
} Obj_1_data_1D9B8;

// lbl_1_bss_6D14C: .bss size 0x5C, 5 refs from screen_effect.c
typedef struct {
    u8 unk_0;  // 2 loads, 3 stores
    u8 pad_1[0x5B];
} Obj_1_bss_6D14C;

// lbl_1_bss_6D774: .bss size 0x4, 4 refs from screen_effect.c

// lbl_1_data_4: .data size 0x4, 3 refs from screen_effect.c

// lbl_1_bss_6D778: .bss size 0x30, 3 refs from screen_effect.c
typedef struct {
    u8 pad_0[0x18];
    u16 unk_18;  // 2 loads, 0 stores
    u8 pad_1A[0xA];
    u32 unk_24;  // 2 loads, 0 stores
} Obj_1_bss_6D778_At0;
typedef struct {
    Obj_1_bss_6D778_At0 *unk_0;  // 4 loads, 2 stores
    u8 pad_4[0x2C];
} Obj_1_bss_6D778;

// lbl_1_bss_6C8D8: .bss size 0x4, 3 refs from screen_effect.c

// lbl_1_bss_6C8E4: .bss size 0x4, 2 refs from screen_effect.c

// lbl_1_bss_6C8E8: .bss size 0x4, 2 refs from screen_effect.c

// lbl_1_data_1E558: .data size 0x34, 2 refs from screen_effect.c (own data block)

// lbl_1_data_1DB9C: .data size 0x24, 2 refs from screen_effect.c (own data block)

// lbl_1_bss_6D770: .bss size 0x4, 2 refs from screen_effect.c

// jumptable_1_data_1DBC0: .data size 0x94, 1 refs from screen_effect.c (own data block)

// lbl_1_data_1DFB0: .data size 0x508, 1 refs from screen_effect.c (own data block)
typedef struct {
    f32 unk_0;  // 1 loads, 0 stores
    u8 pad_4[0x504];
} Obj_1_data_1DFB0;

// lbl_1_data_1E5C0: .data size 0x34, 1 refs from screen_effect.c (own data block)
typedef struct {
    u32 unk_0;  // 1 loads, 0 stores
    u32 unk_4;  // 1 loads, 0 stores
    u32 unk_8;  // 1 loads, 0 stores
    u32 unk_C;  // 1 loads, 0 stores
    u32 unk_10;  // 1 loads, 0 stores
    u32 unk_14;  // 1 loads, 0 stores
    u32 unk_18;  // 1 loads, 0 stores
    u32 unk_1C;  // 1 loads, 0 stores
    u32 unk_20;  // 1 loads, 0 stores
    u32 unk_24;  // 1 loads, 0 stores
    u32 unk_28;  // 1 loads, 0 stores
    u32 unk_2C;  // 1 loads, 0 stores
    u32 unk_30;  // 1 loads, 0 stores
} Obj_1_data_1E5C0;

// str_grid: .data size 0xA0, 1 refs from screen_effect.c (own data block)

// jumptable_1_data_1DB04: .data size 0x98, 1 refs from screen_effect.c (own data block)

// lbl_1_data_1DC80: .data size 0x48, 1 refs from screen_effect.c (own data block)

// jumptable_1_data_1DCC8: .data size 0x28, 1 refs from screen_effect.c (own data block)

#endif  // REL_MAIN_REL_SCREEN_EFFECT_H


typedef struct {
    u32 unk_0;
    u32 busy;
    s16 course;
    u8 pad_A[2];
} CourseState;
typedef struct D1DCF0 {
    u8 pad_0[0x2B4];
    CourseState control;
    u8 pad_2C0[0x7D0 - 0x2C0];
    char str_7D0[0x7E0 - 0x7D0];
    char str_7E0[0x7E8 - 0x7E0];
    char str_7E8[0x7F0 - 0x7E8];
} D1DCF0;
typedef struct {
    Obj_1_bss_6D600 header;
    u8 pad20[0x150];
    void *textures;
    u32 map;
    u8 pad17C[0x1C];
    s32 texture_size;
    u32 map_size;
} LoadState;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    s16 rx;
    s16 ry;
    s16 rz;
    u8 pad12[6];
    f32 ox;
    f32 oy;
    f32 oz;
    u8 pad24[0xD0];
    struct { u8 pad0[12]; f32 value; } *extra;
    u8 padF8[12];
    u32 flags;
    u8 pad108[0x3A8];
} CourseItem;


static inline void fn_1_7ACDC_find_map(MapList *maps) {
    s32 off;
    s32 i;
    const u8 *name;
    struct MapEntry *entries;
    for (i = 0, off = 0; i < maps->count; off += 8, i++) {
        entries = maps->entries;
        name = ((struct MapEntry *)((u8 *)entries + off))->name;
        if (name[0] == 'C' && name[3] == '_' && name[4] == 'M' &&
            name[5] == 'A' && name[6] == 'P' && name[7] == 0) {
            s_bss_6D778 = (Obj_1_bss_6D778_At0 *)entries[i].data;
            return;
        }
    }
}
static inline void fn_1_7B2E8_bounds(void) {
    f32 sum[3] = {0.0f, 0.0f, 0.0f};
    s32 off;
    s32 i;
    s32 count;
    f32 scale;
    f32 radius;
    fn_1_7B2E8_Model *model;

    count = 0;
    for (i = 0, off = 0; i < (*(fn_1_7B2E8_List **)&lbl_1_bss_6D774)->unk_0; off += 8, i++) {
        model = *(fn_1_7B2E8_Model **)((u8 *)(*(fn_1_7B2E8_List **)&lbl_1_bss_6D774)->unk_8 + off);
        if (strstr(*(char **)((u8 *)(*(fn_1_7B2E8_List **)&lbl_1_bss_6D774)->unk_8 + off + 4), str_grid) == 0) {
            radius = model->unk_14 > radius ? model->unk_14 : radius;
            count++;
            psvec_add(sum, model->unk_8, sum);
        }
    }
    scale = 1.0f / count;
    psvec_scale(sum, scale, lbl_1_bss_6D77C);
    lbl_1_bss_6D77C[3] = radius;
    lbl_1_bss_6D78C[0] = radius;
    lbl_1_bss_6D78C[1] = 0.0f;
    lbl_1_bss_6D78C[2] = radius;
}

#pragma opt_propagation off
void fn_1_7ACDC(u32 course)
{
    s32 i;
    Obj_1_bss_3BE4 *dest;
    Obj_1_data_1DFA4 *control = &lbl_1_data_1DFA4;
    MapList *maps;
    u32 saved;
    LoadArgs args = {0};
    char texture_file[32];
    char file[32];

    {
    u32 course_local = course;
    if (control->unk_8 != course_local) {
        fn_1_9A864();
        if (!fn_1_7B074()) {
            if (lbl_1_bss_6D770 || lbl_1_bss_6D774) {
                fn_8006FDEC();
            }
            if (lbl_1_bss_6D770) {
                fn_80071718((void *)lbl_1_bss_6D770);
                lbl_1_bss_6D770 = 0;
            }
            if (lbl_1_bss_6D774) {
                fn_800711A8((void *)lbl_1_bss_6D774);
                lbl_1_bss_6D774 = 0;
            }
        }
        fn_1_14CB4();
        fn_1_FA84();
        control->unk_8 = -1;
        if (!fn_1_7B074()) {
            sprintf(texture_file, "%sst%02d.tpl.lz", "stage/", course_local);
            sprintf(file, "%sst%02d.gma.lz", "stage/", course_local);
            lbl_1_bss_6D770 = (u32)fn_1_D3A4C(texture_file);
            lbl_1_bss_6D798 = fn_80077D40();
            lbl_1_bss_6D774 = (u32)fn_1_D3768(file, (void *)lbl_1_bss_6D770);
            lbl_1_bss_6D79C = fn_80077BD4();
        }
        fn_1_13B98(course_local, 1);
        fn_1_F6A8();
    }
    if (!s_bss_6D601) {
        fn_1_9AABC(course_local);
    }
    args.a = &lbl_1_bss_6D774;
    args.b = &lbl_1_bss_38460[2];
    if (!s_bss_6D601) {
        args.c = &lbl_1_bss_384B4;
    }
    fn_1_1384C(&args);
    i = 0;
    control->unk_8 = course_local;
    }
    {
    Obj_1_bss_3BE4 **dest_base = (Obj_1_bss_3BE4 **)&lbl_1_bss_3BE4;
    CourseItem *source;
    s_bss_6D601 = i;
    source = (CourseItem *)lbl_1_bss_3BE0->unk_1C;
    dest = *dest_base;
    for (; i < (s32)lbl_1_bss_3BE0->unk_18; i++, source++, dest++) {
        saved = dest->unk_9C;
        fn_80008BEC(dest, 0, 0xA0);
        dest->unk_9C = saved;
        dest->unk_8 = source->x;
        dest->unk_C = source->y;
        dest->unk_10 = source->z;
        dest->unk_14 = source->x - source->ox;
        dest->unk_18 = source->y - source->oy;
        dest->unk_1C = source->z - source->oz;
        dest->unk_20 = source->rx;
        dest->unk_22 = source->ry;
        dest->unk_24 = source->rz;
        dest->unk_26 = source->rx;
        dest->unk_28 = source->ry;
        dest->unk_2A = source->rz;
        lbl_8006D758();
        lbl_8006DB74(dest->pad_2C);
        lbl_8006E0C8(&source->ox);
        lbl_8006DB74(dest->pad_2C + 0x30);
        if (source->extra) {
            dest->unk_98 = source->extra->value;
        }
        dest->unk_0 |= source->flags;
    }
    }
    fn_1_79948();
    s_bss_6D778 = 0;
    if (control->unk_8 >= 0 && (maps = (MapList *)lbl_1_bss_6D774) != 0) {
        fn_1_7ACDC_find_map(maps);
    }
    fn_1_9A1E8();
    lbl_1_data_1DFA4.unk_4 = 0;
}
#pragma opt_propagation reset




// Return the current screen effect value.
s16 fn_1_7B054(void) {
    return lbl_1_data_1DFA4.unk_8;
}

u32 fn_1_7B064(void) {
    return lbl_1_bss_6D774;
}

u8 fn_1_7B074(void) {
    return s_bss_6D600;
}

void fn_1_7B084(void *object, int value) {
    char text_a[32];
    char text_b[32];
    sprintf(text_a, "%sst%02d.tpl.lz", "stage/", object);
    sprintf(text_b, "%sst%02d.gma.lz", "stage/", object);
    if (value == 0) {
        fn_1_465D0(text_a, 1);
        fn_1_465D0(text_b, 1);
        fn_1_14D5C(object, 0);
    } else {
        fn_1_465D0(text_a, 2);
        fn_1_465D0(text_b, 2);
        fn_1_14D5C(object, 1);
    }
    fn_1_46EA8(value);
    fn_1_12620((s32)object);
    sprintf(text_a, "enemy_line/line%02d.bin", object);
    fn_1_465D0(text_a, 1);
    fn_1_46EA8(0);
}

void fn_1_7B184(void *arg) {
    char buf_48[0x20];
    char buf_28[0x20];
    char buf_08[0x20];
    sprintf(buf_48, "%sst%02d.tpl.lz", "stage/", arg);
    sprintf(buf_28, "%sst%02d.gma.lz", "stage/", arg);
    sprintf(buf_08, "stage/COLI_COURSE%02d.lz", arg);

    fn_1_46DC4((u32)buf_48);
    fn_1_46DC4((u32)buf_28);
    fn_1_46DC4((u32)buf_08);
}

typedef struct {
    u8 pad_0[0x7e0];
    char unk_7e0[0x4c];
    char unk_82c[0x14];
    char unk_840[0x20];
} ScreenEffectData;


void fn_1_7B218(s32 enabled) {
    char text_a[0x20];
    char text_b[0x20];
    s32 i;
    s16 index;

    i = 0;
    do {
        index = fn_1_12EF24(lbl_1_bss_8B3A0.unk_8C, i);
        if (index >= 0) {
            sprintf(text_a, "%sselst%02d.tpl.lz", "stage/", index);
            sprintf(text_b, "%sselst%02d.gma.lz", "stage/", index);
            if (enabled == 0) {
                fn_1_465D0(text_a, 1);
                fn_1_465D0(text_b, 1);
            } else {
                fn_1_465D0(text_a, 2);
                fn_1_465D0(text_b, 2);
            }
        }
        i++;
    } while (i < 6);
}


typedef struct {
    f32 unk_0;
    u32 unk_4;
    s16 unk_8;
} fn_1_7B2E8_State;



/* the retail TU's .bss objects this function uses, at their retail offsets, so MWCC addresses them off one
 * section base; the fzgx_pool_gap_ object spans the retail objects in between, which this function does not touch.
 * The .bss, .rodata and .data primers below must come in that order: it sets which section base MWCC keeps in
 * which saved register. */



/* Shared literal pool primer: screen_effect.unk_8 pools its literals behind one
   base (lbl_1_rodata_3278 here). These dummy functions, in a section the link
   ignores, reference the pooled literals in retail address order. */

/* the retail TU's .data objects this function uses, at their retail offsets, so MWCC addresses them and the
 * string literals after them off one section base; the gaps span retail objects this function does not touch */




/* averages the bounding-sphere centres of every model whose name does not contain "GRID" and keeps the largest
 * radius; as its own inline function its locals take the register order retail has */

void fn_1_7B2E8(u32 course) {
    char text_a[0x20];
    char text_b[0x20];

    if (lbl_1_data_1DFA4.unk_8 != course) {
        fn_1_7B4C0();
        sprintf(text_a, "%sselst%02d.tpl.lz", "stage/", course);
        sprintf(text_b, "%sselst%02d.gma.lz", "stage/", course);
        (*(void **)&lbl_1_bss_6D770) = fn_1_D38C4(text_a);
        (*(fn_1_7B2E8_List **)&lbl_1_bss_6D774) = fn_1_D35D4(text_b, (*(void **)&lbl_1_bss_6D770));
    }
    if ((*(void **)&lbl_1_bss_6D770) != NULL && (*(fn_1_7B2E8_List **)&lbl_1_bss_6D774) != NULL) {
        fn_1_7B2E8_bounds();
    }
    lbl_1_data_1DFA4.unk_8 = course;
}

// Releases active screen effects and resets the effect state.
void fn_1_7B4C0(void) {
    if (lbl_1_bss_6D770 != 0 || lbl_1_bss_6D774 != 0) {
        fn_8006FDEC();
    }

    if (lbl_1_bss_6D770 != 0) {
        fn_80071718((void *)lbl_1_bss_6D770);
        lbl_1_bss_6D770 = 0;
    }

    if (lbl_1_bss_6D774 != 0) {
        fn_800711A8((void *)lbl_1_bss_6D774);
        lbl_1_bss_6D774 = 0;
    }

    lbl_1_data_1DFA4.unk_8 = -1;
}



typedef struct fn_1_7B558_List {
    u32 count;
    u32 pad_4;
    struct {
        void *model;
        char *name;
    } *entries;
} fn_1_7B558_List;

/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */


extern u32 lbl_801A66CC;
typedef struct fn_1_7B558_Camera {
    u8 pad_0[0xD4];
    fn_1_7B558_Vec3 dir;
} fn_1_7B558_Camera;




/* Shared literal pool primer: screen_effect.c pools its literals behind one
   base (lbl_1_rodata_3278 here). These dummy functions, in a section the link
   ignores, reference the pooled literals in retail address order. */

#pragma section code_type ".fzgxpool"
static const u32 screen_effect_b_zero4[4] = {0, 0, 0, 0};
static void screen_effect_b_rodata_ec(void) {
    const u32 *volatile p; /* fzgx-allow: S2 layout primer sink */
    volatile f32 s; /* fzgx-allow: S2 layout primer sink */
    GXColor col = {0x00, 0x40, 0x3A, 0xFF};
    p = screen_effect_b_zero4;
    s = (f32)col.r;
    s = 63.0f;
    s = 0.99607843f;
    s = 0.8f;
    s = 0.9411765f;
    s = 0.9f;
}
#pragma section code_type ".text"

void fn_1_7B558(s32 arg0, s32 arg1, u32 x, u32 y, u32 w, u32 h, f32 scale) {
    f32 mtx[3][4];
    f32 viewport[6];
    fn_1_7B558_Vec3 at;
    fn_1_7B558_Vec3 eye;
    u32 sx;
    u32 sy;
    u32 sw;
    u32 sh;
    s32 angle;
    f32 alpha;
    f32 radius;
    f32 fov;
    f32 dist;
    struct { s32 value; s32 offset; } i;
    void *model;

#if VERSION != VERSION_JPN
    if (fn_1_A5DC4() != 0) {
        x = __cvt_fp2unsigned(320.0f - (320.0f * (320.0f - x)) / 427.0f);
        w = __cvt_fp2unsigned((640.0f * w) / 854.0f);
    }
#endif
    if (lbl_1_bss_6D770 == 0 || lbl_1_bss_6D774 == 0) {
        return;
    }
    if (arg1 != 0) {
        lbl_1_bss_6D7A0 = (lbl_801A66A0 & 0x1FF) << 7;
    } else if ((lbl_1_bss_6D7A0 & 0x3F) == 0) {
        lbl_1_bss_6D7A0 = 1;
    } else if ((lbl_1_bss_6D7A0 & 0x3F) < 63) {
        lbl_1_bss_6D7A0 = lbl_1_bss_6D7A0 + 1;
    }
    lbl_8006DD14((*(f32 (**)[4])&lbl_801A6D00) + 3, mtx);
    fn_80038F10(viewport);
    GXGetScissor(&sx, &sy, &sw, &sh);
    fn_1_A71CC();
    fn_1_550A8();
    angle = (s16)lbl_1_bss_6D7A0 + 0x4000;
    eye.x = 0.0f;
    eye.y = lbl_8006D188((8192.0f + (4096.0f * lbl_8006D188(angle))));
    eye.z = lbl_8006D188((16384.0f + (8192.0f + (4096.0f * lbl_8006D188(angle)))));
    radius = lbl_1_bss_6D77C[3];
    at.x = 0.0f;
    at.y = 0.0f;
    at.z = 0.0f;
    fn_1_A7024(55.0f, 1.2f, 0.1f, 90000.0f);
    fn_80038EEC(x, y, w, h, 0.0f, 1.0f);
    fn_80074188(x, y, w, h);
    fov = 5006.22216796875f;
    dist = (scale * radius) / lbl_8006D21C(fov);
    psvec_sub(&eye, &at, &(*(fn_1_7B558_Camera **)&lbl_801A66CC)->dir);
    lbl_8006D668(&(*(fn_1_7B558_Camera **)&lbl_801A66CC)->dir);
    psvec_scale_add(&at, &(*(fn_1_7B558_Camera **)&lbl_801A66CC)->dir, dist, &eye);
    fn_8006F120((Vec3 *)&eye, (Vec3 *)&at);
    lbl_8006DCDC();
    if (arg0 != 0) {
        fn_1_F7870(&lbl_1_data_1E5C0);
    }
    alpha = 1.0f;
    if (lbl_1_data_1DFA4.unk_8 != -1) {
        if (arg1 == 0) {
            alpha = (lbl_1_bss_6D7A0 & 0x3F) / 63.0f;
        }
        mathutil_mtxA_rotate_y((s16)(lbl_1_bss_6D7A0 + 0x4000));
        lbl_8006E0B4(-lbl_1_bss_6D77C[0], -lbl_1_bss_6D77C[1], -lbl_1_bss_6D77C[2]);
        fn_1_55FF0(alpha);
        fn_80072558();
        for (i.value = 0, i.offset = 0; i.value < ((fn_1_7B558_List *)lbl_1_bss_6D774)->count; i.offset += 8, i.value++) {
            arg1 = (s32)*(void **)((u8 *)((fn_1_7B558_List *)lbl_1_bss_6D774)->entries + i.offset);
            if (lbl_1_bss_960 == 5) {
                if (strstr(*(char **)((u8 *)((fn_1_7B558_List *)lbl_1_bss_6D774)->entries + i.offset + 4), str_grid) == 0) {
                    fn_1_5621C(0.9960784316062927f, 0.800000011920929f, 0.9411764740943909f, 0.8999999761581421f);
                    fn_1_556B8((void *)arg1);
                    fn_1_5621C(1.0f, 1.0f, 1.0f, 1.0f);
                }
            } else {
                fn_1_556B8((void *)arg1);
            }
        }
    }
    fn_1_550E0();
    fn_1_A722C();
    fn_80074188(sx, sy, sw, sh);
    fn_80038EEC(viewport[0], viewport[1], viewport[2], viewport[3], viewport[4], viewport[5]);
    lbl_8006DD14(mtx, (*(f32 (**)[4])&lbl_801A6D00) + 3);
}


#pragma section code_type ".fzgxpool"
static void screen_effect_b_data_tail(void) {
    const char *volatile s; /* fzgx-allow: S2 layout primer sink */
    s = "FC";
    s = "ROAD_MDL_NOCOLI";
}
#pragma section code_type ".text"
