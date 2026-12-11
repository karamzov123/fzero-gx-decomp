/* Previously matched Japan/PAL units of profile.c, retained until that TU matches those releases as one unit. */
#include "types.h"
#include "rel/profile/data/lbl_16_bss_B0B8.h"
#include "font.h"
#include "rel/profile/data/lbl_16_data_82F28.h"
#include "rel/profile/profile_modes.h"
#include "rel/profile/data/lbl_16_bss_860C0.h"

struct Entry {
    u8 pad0[0x324]; s32 handle; u8 pad328[0x10]; void *objects[5][3]; u8 pad374[8]; u32 items[49];
};

typedef struct {
    u8 pad_00[0x0c];
    s16 unk_0c;
    u8 pad_0e[0x22];
    s16 unk_30;
    u8 pad_32[0x1a];
    u32 unk_4c;
    u8 pad_50[0x2];
    s16 unk_52;
    s16 unk_54;
    u8 pad_56[2];
    s16 unk_58;
} Struct_lbl_1_bss_8B614;

struct Sub {
    u8 *handle;
    s16 id;
    u8 pad6[0x4E8 - 6];
};

struct fn_16_1038_State {
    u8 pad0[0xA];
    s16 mode;
    s16 index;
    s16 e;
    f32 a, b, c, d, e2, f;
    s16 g, h;
    u32 i;
    s16 selection;
    u8 pad32[2];
    f32 m, n, o, p, q, r;
    u32 flags;
    s16 j, k, l;
    u8 pad56[2];
    s16 busy;
    s16 cursor;
    s32 slot;
    u8 pad60[4];
    u32 arg64;
    u32 arg68;
    struct Sub subs[3];
};

typedef struct {
    u32 count;
    char *strings;
} StringTable;

typedef struct Course {
    u8 pad0[0x24];
    StringTable *table;
} Course;

typedef struct {
    u8 pad0[0x8];
    struct Course *field_8;
    void *field_c;
} Slot;

typedef struct {
    u8 obj[0x148];
    Slot slot;
    u8 pad[0x4E8 - 0x148 - sizeof(Slot)];
} Car;

struct fn_16_14D4_State {
    u8 pad0[0x4];
    u32 status;
    u8 pad8[0x4];
    s16 index;
    u8 padE[0x3E];
    u32 flags;
    s16 j, k, l;
    u8 pad56[2];
    s16 mode;
    u8 pad5A[2];
    u32 arg5C;
    u32 arg60;
    u8 pad64[0x10];
    Car car0;
    Car cars[4];
};

struct fn_16_2560_State { u8 pad[10]; s16 mode; };

typedef struct fn_16_4E90_ProfileState {
    u8 pad_0[0xA];
    s16 unk_A;
    s16 unk_C;
    u8 pad_E[0x3E];
    u32 flags;
    u8 pad_50[0x2];
    s16 unk_52;
    s16 unk_54;
} fn_16_4E90_ProfileState;

typedef struct fn_16_6508_ProfileState {
    u8 pad_0[0xa];
    s16 unk_a;
    s16 unk_c;
} fn_16_6508_ProfileState;

struct _epilog_ProfileBss8B614 {
    u32 unk_0;
    u32 unk_4;
    s16 unk_8;
    u16 unk_A;
    s16 unk_C;
    u16 unk_E;
    f32 unk_10, unk_14, unk_18, unk_1C, unk_20, unk_24;
    s16 unk_28;
    s16 unk_2A;
    u32 unk_2C;
    u16 unk_30;
    u8 pad_32[0x1A];
    u32 unk_4C;
    s16 unk_50;
    s16 unk_52;
    s16 unk_54;
    u8 pad_56[2];
    s16 unk_58;
};

struct fn_16_18CC_ProfileBss8B614 {
    s16 unk_0;
    u8 pad_2[2];
    u32 unk_4;
    s16 unk_8;
    u16 unk_A;
    s16 unk_C;
    s16 unk_E;
    f32 unk_10, unk_14, unk_18, unk_1C, unk_20, unk_24;
    s16 unk_28;
    s16 unk_2A;
    u32 unk_2C;
    s16 unk_30;
    u8 pad_32[0x1A];
    u32 unk_4C;
    u16 unk_50;
    u16 unk_52;
    u16 unk_54;
    u8 pad_56[2];
    s16 unk_58;
    s16 unk_5A;
    s32 unk_5C;
};

struct fn_16_2B68_lbl_1_bss_8B614 {
    u8 pad_0[0xA];
    s16 unk_A;
    u8 pad_C[0x40];
    u32 unk_4C;
    u8 pad_50[0x2];
    s16 unk_52;
    s16 unk_54;
};

struct fn_16_2EEC_lbl_1_bss_8B614 {
    u8 pad_0[0xA];
    s16 unk_A;
    u8 pad_C[0x40];
    u32 unk_4C;
    u8 pad_50[0x2];
    s16 unk_52;
    s16 unk_54;
};

struct fn_16_4490_lbl_1_bss_8B614 {
    u8 pad_0[0x30];
    s16 unk_30;
};

struct fn_16_5F18_lbl_1_bss_8B614 {
    u8 pad_0[0x30];
    s16 unk_30;
};

struct fn_16_607C_lbl_1_bss_8B614 {
    u8 pad_0[0x30];
    s16 unk_30;
};

struct fn_16_69B8_lbl_1_bss_8B614 {
    u8 pad_0[0x30];
    s16 unk_30;
};

struct fn_16_6B24_lbl_1_bss_8B614 {
    u8 pad_0[0xA];
    s16 unk_A;
    s16 unk_C;
    u8 pad_E[0x1E];
    s32 unk_2C;
};

struct fn_16_3340_ProfileMenuState {
    u8 pad0[0xA];
    s16 language;
    u8 padC[2];
    s16 scroll;
    u8 pad10[0x3C];
    u32 flags;
    u8 pad50[2];
    s16 timer;
    s16 duration;
};

struct fn_16_3BCC_ProfileMenuState {
    u8 pad0[0xA];
    s16 language;
    u8 padC[0x40];
    u32 flags;
    u8 pad50[2];
    s16 timer;
    s16 duration;
};

struct Unk8B3A0 {
    u8 pad_0[0x9E];
    u8 unk_9E;
};

struct _epilog_lbl_801A6410 {
    u32 unk_0;
};

struct _epilog_lbl_16_bss_0 {
    u8 pad_0[0x14C];
    struct fn_1_3CF0_Mgr *unk_14C;
    struct fn_1_3CF0_Mgr *unk_150;
};

typedef struct Sig_fn_1_8D168_Fn1_8D168State {
    u8 pad[0x60];
    u32 field_60;
} Sig_fn_1_8D168_Fn1_8D168State;

struct fn_16_9EC_lbl_16_bss_14C {
    u32 unk_0;
};

struct fn_16_B24_lbl_1_bss_6EAD0 {
    u32 unk_0;
};

struct ProfilePad9F8 {
    u16 unk_0;
    u16 unk_2;
    u8 pad_4[4];
    u16 unk_8;
    u16 unk_A;
    u8 pad_C[4];
    u16 unk_10;
    u16 unk_12;
};

struct fn_16_E20_entry {
    u16 unk_0;
    u16 unk_2;
    u8 pad_4[4];
    u16 unk_8;
    u16 unk_A;
    u8 pad_C[4];
    u16 unk_10;
    u16 unk_12;
};

struct ProfileBss220Elem {
    u8 pad_0[0x324];
    u32 unk_324;
    u8 pad_328[0x118];
};

struct Screen {
    u8 a, b, c, d;
    s16 w, h;
    s16 x, y;
    f32 sx, sy;
    u8 e;
    u8 pad15;
    u8 f;
    s8 g;
    s16 i;
    u8 pad1A[2];
    u32 j;
};

typedef struct Sig_fn_1_41488_Fn41488Data { u32 count; char *strings; } Sig_fn_1_41488_Fn41488Data;

typedef struct { u8 pad0[0x1c]; void *field_1c; } Sig_fn_1_933D8_CarObject;

typedef struct { u8 pad0[0x24]; void *field_24; } Sig_fn_1_933D8_EventData;

typedef struct { u8 pad0[8]; Sig_fn_1_933D8_EventData *field_8; void *field_c; } Sig_fn_1_933D8_EventObject;

typedef struct {
    s32 active;
    s32 entries[5];
} Sig_fn_1_8F494_Fn1_8F494_Object;

typedef struct Sig_fn_1_95120_Fn195120Data Sig_fn_1_95120_Fn195120Data;

struct Sig_fn_1_95120_Fn195120Data { u8 unk_00[0x4C]; f32 value_50; f32 value_4C; };

typedef struct Sig_fn_1_95120_Fn195120Owner Sig_fn_1_95120_Fn195120Owner;

struct Sig_fn_1_95120_Fn195120Owner { u8 unk_00[8]; Sig_fn_1_95120_Fn195120Data *data; };

struct fn_16_1A24_lbl_16_data_82B34 { u32 unk_0[8]; };


struct fn_16_20F4_A48 {
    s8 unk_0;
    s8 unk_1;
    u8 pad_2[0xE];
};

struct fn_16_20F4_BF0 {
    u8 pad_0[0xC];
    f32 unk_C;
    u8 pad_10[0x10];
};





typedef struct Packet { u32 id; f32 x,y,z,s; u8 pad[24]; f32 v; u8 tail[40]; } Packet;

typedef struct {
    u32 unk_00;
    f32 unk_04;
    f32 unk_08;
    f32 unk_0c;
    f32 unk_10;
    f32 unk_14;
    u8 pad_18[0x14];
    f32 unk_2c;
    s32 unk_30;
    u8 pad_34[0x24];
} ProfilePacket;

struct fn_16_6B24_loc {
    u8 pad_0[0x4];
    f32 unk_4;
    f32 unk_8;
    f32 unk_C;
    f32 unk_10;
    f32 unk_14;
    u8 pad_18[0x18];
    s32 unk_30;
    u8 pad_34[0x24];
};

struct fn_16_607C_lbl_16_rodata_AC {
    f32 unk_0;
};

typedef struct {
    const char *name;
    f32 unk_4;
    u8 fields_8[0xAC];
} MachineParameterRecord;

typedef struct {
    char unk_0[6][0x40];
    char unk_180[6][0x40];
} fn_16_3BCC_lbl_16_bss_A8_entry;

struct fn_16_607C_lbl_801A6D00 {
    u32 unk_0;
};

struct fn_16_69B8_lbl_801A6D00 {
    u32 unk_0;
};

struct fn_16_607C_lbl_16_rodata_1DC {
    u32 unk_0;
    u32 unk_4;
    u32 unk_8;
};

typedef struct ProfileCar {
    u8 pad_0[0x64];
} ProfileCar;

struct fn_16_6834_lbl_16_rodata_58 {
    u8 pad_0[0x8];
    f32 unk_8;
    u8 pad_C[0x28];
    f32 unk_34;
    u8 pad_38[0x1C];
    f32 unk_54;
    u8 pad_58[0x18];
    f32 unk_70;
    u8 pad_74[0x44];
    f32 unk_B8;
    u8 pad_BC[0xC4];
    f32 unk_180;
    u8 pad_184[0x2C];
    f32 unk_1B0;
    f32 unk_1B4;
    f32 unk_1B8;
    f32 unk_1BC;
    f32 unk_1C0;
    f32 unk_1C4;
    f32 unk_1C8;
    f32 unk_1CC;
};

struct fn_16_6B24_lbl_16_rodata_58 {
    u8 pad_0[0x10];
    f32 unk_10;
    u8 pad_14[0x18];
    f32 unk_2C;
    u8 pad_30[0x3C];
    f32 unk_6C;
    u8 pad_70[0xD0];
    f32 unk_140;
    u8 pad_144[0x5C];
    f32 unk_1A0;
    f32 unk_1A4;
    u8 pad_1A8[0x34];
    f32 unk_1DC;
    f32 unk_1E0;
};

struct fn_16_6CD8_lbl_16_rodata_58 {
    u8 pad_0[0x20];
    f32 unk_20;
    u8 pad_24[0x11C];
    f32 unk_140;
    u8 pad_144[0x5C];
    f32 unk_1A0;
};
extern Struct_lbl_1_bss_8B614 lbl_1_bss_8B614;
extern struct Unk8B3A0 lbl_1_bss_8B3A0;
extern u32 lbl_801A66B4;
extern u32 lbl_801A6410;
extern s16 lbl_1_bss_96A;
extern void fn_16_96C(void);
extern void fn_16_9EC(void);
extern void fn_16_910(void);
extern void * fn_16_B10(void);
extern void fn_16_A34(void);
extern void fn_80008BEC(void *dest, int value, u32 size);
extern void fn_1_4BB0(void);
extern void fn_8006CE1C(f32 alpha);
#include "rel/main_rel/task_manager.h"


extern u32 fn_1_7BA08(u16 maxLights, u16 maxSpecs, u16 maxSets);
extern void fn_1_7BA48(u8 *buf);
extern void fn_1_A0680(void);
extern void fn_1_47F74(s32 index);
extern void fn_1_411A4(u32 index);
extern u16 fn_1_A5D88(void);
extern void fn_1_8CED0(void *, u16, u16);
extern void fn_1_8D0A4(void *);
extern void fn_1_545B8(void);
extern void fn_1_7BAF8(u8 *buf);
#include "rel/profile/data/task_managers.h"
extern s32 lbl_16_bss_21C;
extern s16 lbl_16_bss_B060[41];
extern s16 lbl_16_bss_B0B2;
#include "rel/profile/profile_modes.h"
extern void _epilog(void);
extern u32 fn_16_A38(void);
extern void fn_16_AA8(void);
extern void fn_16_B24(void);
extern void fn_16_CAC(void);
extern void fn_16_DC8(void);
extern s16 fn_16_E20(void);
extern void fn_1_4A00(s32 enabled, u8 mode, void *value);
extern int fn_1_4C10(void);
extern s32 fn_1_F7BE4(s16 arg0);
extern void fn_1_412A0(u32 index);
extern u32 fn_1_467F4(void);
extern void fn_1_A0AA4(void);
extern u32 lbl_16_data_82BF8;
extern void fn_1_3308(void);
extern void fn_1_41A8(void);
extern void fn_1_451E4(void);
extern void fn_1_469BC(void);
#include "rel/main_rel/heap.h"
extern void fn_1_48140(int index);
extern void fn_1_8D168(Sig_fn_1_8D168_Fn1_8D168State *);
extern void fn_1_D3214(void);
extern void VIWaitForRetrace(void);
extern s16 lbl_1_bss_962;
extern ProfileModeCallback lbl_1_bss_71688;
extern ProfileModeCallback lbl_1_bss_7168C;
extern s16 lbl_1_bss_968;
#include "rel/profile/data/task_managers.h"
extern void fn_1_3CC4();
extern void fn_1_407C(void);
extern struct fn_16_B24_lbl_1_bss_6EAD0 lbl_1_bss_6EAD0;
extern void fn_16_4E90(void *context);
extern void fn_1_A1588(void *h, u8 track);
extern u32 lbl_16_bss_B0B4;
extern char lbl_16_data_82D3C[92];
extern void fn_1_426C(u32 arg0);
extern struct ProfilePad9F8 lbl_1_bss_9F8[];
extern void fn_1_A2D84(u32 arg0);
extern u8 fn_16_1038__fzgx_offset_0[];
extern u8 fn_16_14D4__fzgx_offset_0[];
extern u8 fn_16_18CC__fzgx_offset_0[];
extern u8 fn_16_1D18__fzgx_offset_0[];
extern u8 fn_16_1F1C__fzgx_offset_0[];
extern u8 fn_16_2054__fzgx_offset_0[];
extern u8 fn_16_2328__fzgx_offset_0[];
extern u8 fn_16_23A8__fzgx_offset_0[];
extern u8 fn_16_24A4__fzgx_offset_0[];
extern u8 fn_16_B24__fzgx_offset_0[];
extern u8 fn_16_CAC__fzgx_offset_0[];
extern u8 fn_16_DC8__fzgx_offset_0[];
extern u8 fn_1_12B4__fzgx_offset_0[];
extern u8 fn_1_12FC__fzgx_offset_0[];
extern u8 fn_1_1300__fzgx_offset_0[];
extern u8 lbl_16_data_82B10__fzgx_offset_0[];
extern u8 lbl_16_data_82B1C__fzgx_offset_0[];
extern u8 lbl_16_data_82B28__fzgx_offset_0[];
extern s16 lbl_1_bss_966;
extern s16 lbl_16_bss_860B8;
extern u8 lbl_16_bss_220[];
extern void fn_16_6508(void *context);
extern void fn_1_49410(void);
extern void fn_1_495B0(u32 value);
extern void fn_1_4965C(u8 value);
extern void fn_1_4955C(f32 value1, f32 value2);
extern void fn_1_49590(f32 value);
extern u8 *fn_1_4D784(s32 wordWrap, s32 hyphenate, s32 kinsoku, s32 width, u8 *out, const char *fmt, ...);
extern char *strcpy(char *dst, const char *src);
extern s32 fn_1_4B16C(const char *text);
extern s32 fn_1_12CB04(s16 arg);
extern s32 fn_1_46838(u32 arg0);
extern s16 fn_1_12C930(s16 arg0);
extern u8 *fn_1_12D254(s32 arg0, s32 arg1);
extern s32 fn_1_465D0(char *path, s32 arg1);
extern s16 fn_1_12CCB0(s16 arg0, s16 arg1);
extern u32 fn_1_46B44(u32 arg0, u32 arg1);
extern s32 fn_1_80CC4(s32 id, s32 mode, s32 suffix, void *arg3);
extern void fn_1_12AB38(void *arg0);
extern void fn_1_80270(void *arg0, void *arg1);
extern void fn_800713E0(void *,u32);
extern void fn_1_8019C(void *arg0);
extern void fn_1_A1964(u8 arg);
extern u32 lbl_801A66C0;
extern char lbl_1_bss_198[];
extern char *lbl_1_data_370[];
extern struct Screen lbl_1_bss_58;
extern s32 fn_16_1A24(void);
extern void fn_1_8F198(void *, s32, u32, u32);
extern int fn_1_41488(StringTable *table, const char *value);
extern void fn_1_933D8(void *, Slot *, u16);
extern void fn_1_8F62C(void *context);
extern int sprintf(char *s, const char *format, ...);
extern const f32 lbl_16_rodata_0[22];
extern void fn_16_18CC(void);
extern void fn_16_1D18(void);
extern void fn_16_1F1C(void);
extern void fn_16_2054(void);
extern s32 fn_16_20F4(void);
extern void fn_16_2328(void);
extern void fn_16_23A8(void);
extern void fn_16_24A4(void);
extern s32 fn_16_24FC(void);
extern void fn_16_2528(void);
extern void fn_1_8F494(Sig_fn_1_8F494_Fn1_8F494_Object *);
extern void fn_1_80F1C(s32 arg0, void *arg1);
extern s32 fn_1_95120(Sig_fn_1_95120_Fn195120Owner *);
extern struct fn_16_1A24_lbl_16_data_82B34 lbl_16_data_82B34;
extern u32 fn_1_FA1A8(u32 arg0);
extern void fn_16_6B24(void *context);
extern struct fn_16_20F4_A48 lbl_1_bss_A48[];
extern struct fn_16_20F4_BF0 lbl_1_bss_BF0[];
extern char lbl_16_data_82D98[17];
extern void fn_16_6CD8(void *context);
extern void fn_80074188(u32 left, u32 top, u32 width, u32 height);
extern void fn_1_517EC(FontDrawPacket *p, s16 x, s16 y, s16 width, s16 height, s16 texture_width, s16 texture_height);
extern s8 fn_1_A5DC4(void);
extern u16 fn_1_486C4();
extern void fn_1_494DC(s16 index);
extern void fn_1_49738(u32 value);
extern void fn_1_52250(void);
extern void fn_1_49748(f32 value);
extern void fn_1_4962C(void);
extern void fn_1_495A0(f32 value);
extern void fn_1_496FC(f32 value1, f32 value2);
extern void fn_1_49644(void);
extern void fn_1_4954C(f32 value);
extern void fn_1_49514(u32 *);
extern void fn_1_495C8(u8 value);
extern void fn_1_495FC(void);
extern f32 fn_1_4B068(const char *text);
extern char *lbl_1_data_212A8[];
extern char *lbl_1_data_21078[];
extern u8 lbl_16_data_82DB0__fzgx_offset_0[];
extern u8 lbl_16_data_82DB4__fzgx_offset_0[];
extern u8 lbl_16_data_82DB8__fzgx_offset_0[];
extern u8 lbl_16_data_82DC0__fzgx_offset_0[];
extern u8 lbl_16_data_82DD0__fzgx_offset_0[];
extern u8 lbl_16_data_82DEC__fzgx_offset_0[];
extern u8 lbl_16_data_82E10__fzgx_offset_0[];
extern u8 lbl_16_data_82E1C__fzgx_offset_0[];
extern u8 lbl_16_data_82E24__fzgx_offset_0[];
extern u8 lbl_16_data_82E3C__fzgx_offset_0[];
extern u8 lbl_16_data_82E48__fzgx_offset_0[];
extern u8 lbl_16_data_82E54__fzgx_offset_0[];
extern u8 lbl_16_data_82E64__fzgx_offset_0[];
extern u8 lbl_16_data_82E70__fzgx_offset_0[];
extern u8 lbl_16_data_82E78__fzgx_offset_0[];
extern u8 lbl_16_data_82E80__fzgx_offset_0[];
extern u8 lbl_16_data_82E88__fzgx_offset_0[];
extern u8 lbl_16_data_82E90__fzgx_offset_0[];
extern u8 lbl_16_data_82E98__fzgx_offset_0[];
extern u8 lbl_16_data_82EA0__fzgx_offset_0[];
extern u8 lbl_16_data_82EA8__fzgx_offset_0[];
extern u8 lbl_16_data_82EB0__fzgx_offset_0[];
extern u8 lbl_16_data_82EBC__fzgx_offset_0[];
extern u8 lbl_16_data_82EC4__fzgx_offset_0[];
extern u8 lbl_16_data_82ECC__fzgx_offset_0[];
extern u8 lbl_16_data_82EDC__fzgx_offset_0[];
extern u8 lbl_16_data_82EE8__fzgx_offset_0[];
extern u8 lbl_16_data_82EF8__fzgx_offset_0[];
extern u8 lbl_16_data_82F08__fzgx_offset_0[];
extern u8 lbl_16_data_82F18__fzgx_offset_0[];
extern const FontDrawPacket lbl_1_rodata_26F8;
extern char lbl_16_data_83430[];
extern void fn_1_50190(void *arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5);
extern u32 lbl_16_data_83380[44];
extern const u32 lbl_16_rodata_AC[];
extern u16 fn_1_A5DB0(void);
extern void fn_1_4966C(f32 value1, f32 value2);
extern f32 lbl_8006D188(s32);
extern MachineParameterRecord lbl_1_data_28060[];
extern s32 lbl_1_data_416B8[][3];
extern fn_16_3BCC_lbl_16_bss_A8_entry *lbl_16_bss_A8[];
extern void fn_1_50164(f32 a, f32 b, f32 c, f32 d);
extern u8 lbl_16_data_830C0[704];
extern u8 lbl_16_data_83440[];
extern void fn_1_51564(u16 first, u16 second, u16 third, u16 fourth, u16 fifth, u16 sixth);
extern void fn_1_5158C(FontDrawPacket *packet, u32 color, s16 x, s16 y);
extern size_t strlen(const char *str);
extern f32 fn_1_4B040(const char *text);
extern s16 fn_1_F7B80(void);
extern void fn_16_4490(s16 arg0, u32 arg1, u32 arg2, u32 arg3, f32 arg4, f32 arg5, f32 arg6);
extern void fn_16_2B68(s16);
extern void fn_1_138120(void* arg0);
extern u16 fn_1_48690(u32 unused);
extern void fn_1_133DBC(void* arg0);
extern void fn_1_134AD4(void);
extern void fn_1_13ABA8(u32 arg0);
extern u32 lbl_801A66A0[];
extern u32 lbl_801A6D00[];
extern void fn_1_870BC(Car *car, s8 a, s32 b, s16 c, u8 d, f32 x);
extern u32 lbl_1_data_1E5C0;
extern u32 mathutil_mtxA_rotate_x(u32);
extern u32 mathutil_mtxA_rotate_y(u32);
extern void fn_1_F7870(void *);
extern void fn_8006F038(void *, void *, s16);
extern void fn_80072558(void);
extern void lbl_8006D758(void);
extern void lbl_8006DB74(void *);
extern void lbl_8006DCDC(void);
extern void lbl_8006DFE8(void *);
extern void lbl_8006E14C(f32);
extern struct fn_16_607C_lbl_16_rodata_1DC lbl_16_rodata_1DC;
extern u32 fn_1_8E728(void *, u32);
extern void fn_1_9250C(void *arg0);
extern void lbl_8006D7DC(void *);
extern f32 lbl_16_bss_154[50];
extern s32 fn_16_607C(u32);
extern void fn_1_8D3F8(void *, void *, void *, void *);
extern s16 lbl_1_rodata_8558[];
extern s32 fn_16_5F18(u32);
extern void fn_16_61D4(void);
extern void fn_16_2560(s16 input);
extern void fn_16_2EEC(s16, s16, s16);
extern void fn_16_3340(s16);
extern struct fn_16_6834_lbl_16_rodata_58 lbl_16_rodata_58;
extern f32 fn_16_6834();
extern void lbl_8006E0A4(void *);
extern char lbl_16_data_83500[33];
extern void fn_16_3BCC(s16 arg0, s16 x, s16 y);
extern s32 fn_16_69B8(u32 arg0);
extern u32 lbl_16_data_83524;

/* fzgx:begin fn_16_6CD8 noprologue */
#include "types.h"

extern struct fn_16_6CD8_lbl_16_rodata_58 lbl_16_rodata_58;
extern u32 fn_1_133DBC(u32);
extern u32 fn_1_49410(void);
extern u32 fn_1_4955C(f32, f32);
extern u32 fn_1_495B0(u32);
extern u32 fn_1_4965C(u32);
extern u32 fn_1_496FC(f32, f32);
extern u32 fn_1_4AE0C(const void *, ...);
extern u32 lbl_16_data_83524;

struct fn_16_6CD8_lbl_16_rodata_58 {
    u8 pad_0[0x20];
    f32 unk_20;
    u8 pad_24[0x11C];
    f32 unk_140;
    u8 pad_144[0x5C];
    f32 unk_1A0;
};

void fn_16_6CD8(void *context) {
    struct fn_16_6CD8_lbl_16_rodata_58 *p_lbl_16_rodata_58;
    f32 v0;
    p_lbl_16_rodata_58 = (struct fn_16_6CD8_lbl_16_rodata_58 *)&lbl_16_rodata_58;
    fn_1_49410();
    fn_1_495B0(0x80000000);
    fn_1_4965C(2);
    v0 = p_lbl_16_rodata_58->unk_20;
    fn_1_4955C(v0, v0);
    fn_1_496FC(p_lbl_16_rodata_58->unk_140, p_lbl_16_rodata_58->unk_1A0);
    fn_1_4AE0C(&lbl_16_data_83524);
    fn_1_133DBC(0);
}
/* fzgx:end fn_16_6CD8 */
