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

/* fzgx:begin _prolog noprologue */
#include "rel/profile/profile_modes.h"
#include "types.h"
#include "rel/profile/profile_state.h"
#include "rel/profile/profile_modes.h"
#include "rel/profile/data/lbl_16_bss_B0B8.h"
#include "rel/profile/data/lbl_16_bss_860C0.h"

/* one 0x64-byte record per player panel, set up by fn_1_8CED0 */
typedef struct {
    u8 pad_0[0x64];
} ProfileSlot;

struct Unk8B3A0 {
    u8 pad_0[0x9E];
    u8 unk_9E;
};

extern struct Unk8B3A0 lbl_1_bss_8B3A0;
extern u32 lbl_801A66B4;
extern int lbl_801A6410;
extern s16 lbl_1_bss_96A;
extern void (*lbl_1_bss_7167C)(void);
extern void (*lbl_1_bss_71680)(void);
extern void (*lbl_1_bss_71684)(void);

extern void fn_1_12B4(void);
extern void fn_1_12FC(void);
extern void fn_1_1300(void);
extern void fn_16_B24(void);
extern void fn_16_CAC(void);
extern void fn_16_DC8(void);
extern void fn_16_1038(void);
extern void fn_16_14D4(void);
extern void fn_16_18CC(void);
extern void fn_16_1D18(void);
extern void fn_16_1F1C(void);
extern void fn_16_2054(void);
extern void fn_16_2328(void);
extern void fn_16_23A8(void);
extern void fn_16_24A4(void);
extern void fn_16_9EC(void);
extern void fn_16_910(void);
extern void *fn_16_B10(void);
extern void fn_16_A34(void);
extern void fn_80008BEC(void *, int, u32);
extern void fn_1_4BB0(void);
extern void fn_8006CE1C(f32);
#include "rel/main_rel/heap.h"
#include "rel/main_rel/task_manager.h"
/* Startup still registers DrawOrdSys, also called directly without a context. */
extern s32 fn_1_3F8C(const char *, void (*)(), void *, u32);
extern u32 fn_1_7BA08(u16, u16, u16);
extern void fn_1_7BA48(u8 *buf);
extern void fn_1_A0680(void);
extern void fn_1_47F74(s32);
extern void fn_1_411A4(u32);
extern u16 fn_1_A5D88(void);
extern void fn_1_8CED0(void *, u16, u16);
extern void fn_1_8D0A4(void *);
extern void fn_1_545B8(void);
extern void fn_1_7BAF8(u8 *buf);

static char bio00[6][2048] = {
"Sex:Male Age:37\nFour years ago, Mighty Gazelle was the pilot who took the worst damage in the h"
    "uge accident that led to the temporary suspension of the F-ZERO Grand Prix races. He just barely"
    " escaped death and was resurrected as a cyborg primarily made up of mechanical body parts. Livin"
    "g only for F-ZERO, he ignores the complaints of those who oppose his race participation-no prote"
    "st would make him skip a race. Because he is a cyborg, he has been able to polish his racing ski"
    "lls without fear of death. Through analysis of his past races, he has fine-tuned all of his refl"
    "ex-related components. ",
"",
"",
"",
"",
"\220\253\225\312:\222j \224N\227\356:37\215\316\n\202S\224N\221O\202\311\201uF-ZERO\203O\203\211"
    "\203\223\203v\203\212\201v\212J\215\303\202\360\210\352\216\236\222\206\216~\202\311\222\307\202"
    "\242\215\236\202\361\202\276\221\345\216\226\214\314\202\305\210\352\224\324\224\355\212Q\202"
    "\360\216\363\202\257\202\275\203p\203C\203\215\203b\203g\202\305\202\240\202\351\201B\212\357"
    "\220\325\223I\202\311\226\275\202\360\216\346\202\350\227\257\202\337\201A\223\367\221\314\202"
    "\314\202\331\202\306\202\361\202\307\202\360\213@\212B\211\273\202\265\202\304\201A\203T\203C"
    "\203{\201[\203O\202\306\202\265\202\304\221h\202\301\202\275\201B\201uF-ZERO\201v\202\305\221"
    "\226\202\350\221\261\202\257\202\351\202\261\202\306\202\252\220\266\202\253\215b\224\343\202"
    "\305\202\240\202\351\224\336\202\315\201A\216\374\210\315\202\314\224\275\221\316\202\360\211"
    "\237\202\265\220\330\202\301\202\304\201A\221O\211\361\202\311\210\370\202\253\221\261\202\253"
    "\201A\215\241\211\361\202\340\203G\203\223\203g\203\212\201[\202\265\202\275\201B\203T\203C\203{"
    "\201[\203O\202\311\202\310\202\301\202\275\202\261\202\306\202\305\201A\216\200\202\360\202\340"
    "\213\260\202\352\202\312\221\226\202\350\202\311\226\201\202\253\202\252\202\251\202\251\202\301"
    "\202\304\202\242\202\351\201B\202\334\202\275\221O\211\361\202\314\203\214\201[\203X\223W\212J"
    "\202\314\224\275\217\310\223_\202\360\223\245\202\334\202\246\202\304\201A\224\275\216\313\220_"
    "\214o\202\311\212\326\230A\202\267\202\351\203\206\203j\203b\203g\202\360\221S\202\304\203O\203"
    "\214\201[\203h\203A\203b\203v\202\265\202\304\202\242\202\351\201B"
};
static char bio01[6][2048] = {
"Sex:Female Age:25\nJody Summer is a combat-machine pilot affiliated with the Galactic Space Fede"
    "ration. Her ability is highly regarded, and she is recognized as a hero by both her peers and su"
    "periors. For these reasons she was chosen as the spokesperson for the Federation. She wasn't abl"
    "e to win the last Grand Prix championship but was praised for her bravery and subsequently chose"
    "n to be Miss Galactic Space Federation. She still doesn't have a great deal of experience as an "
    "F-ZERO pilot, but she has an incredible ability to control speed-that skill alone makes her the "
    "target of a great many rivals. ",
"",
"",
"",
"",
"\220\253\225\312:\217\227 \224N\227\356:25\215\316\n\213\342\211\315\211F\222\210\230A\226M\214R"
    "\202\311\217\212\221\256\202\267\202\351\217\227\220\253\220\355\223\254\213@\203p\203C\203\215"
    "\203b\203g\201B\216\300\220\355\202\305\202\314\224\\\227\315\202\360\225]\211\277\202\263\202"
    "\352\201A\213\342\211\315\211F\222\210\230A\226M\202\314\221\343\225\\\221I\216\350\202\306\202"
    "\265\202\304\221I\202\316\202\352\202\275\201B\221O\211\361\202\314\203O\203\211\203\223\203v"
    "\203\212\202\305\202\315\227D\217\237\202\360\223\246\202\265\202\275\202\252\201A\202\273\202"
    "\314\214\222\223\254\202\324\202\350\202\252\216]\202\246\202\347\202\352\202\304\201A\203~\203X"
    "\213\342\211\315\211F\222\210\230A\226M\202\311\221I\202\316\202\352\202\275\201B\201uF-ZERO\201"
    "v\203p\203C\203\215\203b\203g\202\306\202\265\202\304\202\314\216\300\220\321\202\315\220\363"
    "\202\242\202\252\201A\203X\203s\201[\203h\202\360\203R\203\223\203g\203\215\201[\203\213\202\267"
    "\202\351\203Z\203\223\203X\202\315\224\262\214Q\202\305\201A\202\273\202\314\216\300\227\315\202"
    "\311\202\315\210\352\226\332\222u\202\255\203\211\203C\203o\203\213\202\340\221\275\202\242\201B"
};
static char bio02[6][2048] = {
"Sex:Male Age:42\nHis real name is Robert Stewart. A long time ago, he was a charismatic surgeon "
    "with legendary surgical skills. However, the death of his father, professor Kevin Stewart, provi"
    "ded him with the opportunity to become a pilot. A regular racer with already over ten years of e"
    "xperience, he is still considered a top-class pilot. As a racer, he\201fs known for his refined "
    "technical prowess and friendly demeanor. In the big accident four years ago, Dr. Stewart put his"
    " skills as a paramedic to use and treated many of the injured. Miraculously, due to his heroic e"
    "fforts, no fatalities occurred. ",
"",
"",
"",
"",
"\220\253\225\312:\222j \224N\227\356:42\215\316\n\220\314\202\315\201A\202\273\202\314\220_\213"
    "\306\202\306\202\340\214\276\202\246\202\351\216\350\217p\203e\203N\203j\203b\203N\202\305\203J"
    "\203\212\203X\203}\223I\221\266\215\335\202\314\212O\211\310\210\343\202\276\202\301\202\275\201"
    "B\202\265\202\251\202\265\201A\211\310\212w\216\322\202\305\202\240\202\351\225\203\203P\203r"
    "\203\223 \203X\203`\203\205\203\217\201[\203g\224\216\216m\202\314\216\200\202\360\214_\213@\202"
    "\311\201uF-ZERO\201v\203p\203C\203\215\203b\203g\202\314\223\271\202\311\220i\202\336\201B\202"
    "\267\202\305\202\31110\224N\210\310\217\343\212\210\226\364\202\265\202\304\202\242\202\351\217"
    "\355\230A\202\306\202\310\202\301\202\275\202\252\201A\214\273\215\335\202\340\203g\203b\203v"
    "\203N\203\211\203X\202\314\221I\216\350\202\306\202\265\202\304\212\210\226\364\202\265\202\304"
    "\202\242\202\351\201B\202\242\202\324\202\265\213\342\202\314\203e\203N\203j\203b\203N\201A\222"
    "\312\215D\202\335\202\314\203p\203C\203\215\203b\203g\202\306\202\265\202\304\220l\213C\202\360"
    "\217W\202\337\202\304\202\242\202\351\201B\202\334\202\275\201A\202S\224N\221O\202\314\221\345"
    "\216\226\214\314\202\305\202\315\225q\230r\202\310\213\331\213}\210\343\202\306\202\265\202\304"
    "\221\345\220\250\202\314\225\211\217\235\216\322\202\314\216\241\227\303\202\311\202\240\202\275"
    "\202\350\201A\224\336\202\314\202\250\202\251\202\260\202\305\212\357\220\325\223I\202\311\202"
    "\340\216\200\216\322\202\315\217o\202\310\202\251\202\301\202\275\202\306\214\276\202\355\202"
    "\352\202\304\202\242\202\351\201B"
};
static char bio03[6][2048] = {
"Sex:Male Age:19\nThis \201gwild child\201h was born and raised amid the natural beauty of Giant,"
    " a planet with expansive tracts of green land. He has preternatural animal instincts and a resil"
    "ient, well-toned physique, both of which factored into his recruitment by the F-ZERO Pilot Selec"
    "tion Committee. He left his home and underwent a great deal of training in order to make his F-Z"
    "ERO Grand Prix debut last year. He didn't win, unfortunately, and knowing he still had much to l"
    "earn, he set out on a spiritual journey. As a result, his physical strength has increased twofol"
    "d. However, he is also a bit overconfident now and is considered somewhat of a big mouth. ",
"",
"",
"",
"",
"\220\253\225\312:\222j \224N\227\356:19\215\316\n\227\316\202\314\221\345\222n\202\360\216\235"
    "\202\302\230f\220\257\201u\203W\203\203\203C\203A\203\223\201v\202\314\221\345\216\251\221R\202"
    "\314\222\206\202\305\220\266\202\334\202\352\210\347\202\301\202\275\226\354\220\266\216\231\201"
    "B\220l\225\300\202\335\202\315\202\270\202\352\202\275\226\354\220\266\202\314\203J\203\223\202"
    "\306\217_\223\356\202\310\223\367\221\314\202\360\216\235\202\301\202\304\202\242\202\351\201B"
    "\220\266\226\275\221\314\202\314\202\242\202\351\230f\220\257\202\360\217\204\215\270\202\265"
    "\202\304\202\242\202\351\201uF-ZERO\201v\203p\203C\203\215\203b\203g\221I\215l\210\317\210\365"
    "\202\311\202\273\202\314\216\221\216\277\202\360\224F\202\337\202\347\202\352\203X\203J\203E\203"
    "g\202\263\202\352\202\275\201B\214\314\213\275\202\360\227\243\202\352\202\304\220\224\201X\202"
    "\314\203g\203\214\201[\203j\203\223\203O\202\360\202\302\202\335\201A\221O\211\361\202\314\201uF"
    "-ZERO X \203O\203\211\203\223\203v\203\212\201v\202\305\203f\203r\203\205\201[\202\360\217\374"
    "\202\301\202\275\202\252\201A\216\251\225\252\202\315\202\334\202\276\202\334\202\276\226\242"
    "\217n\202\276\202\306\222m\202\350\201A\217C\215s\202\314\227\267\202\326\202\306\227\267\227"
    "\247\202\302\201B\202\273\202\314\217C\215s\202\314\220\254\211\312\202\305\220g\221\314\224\\"
    "\227\315\202\252\215X\202\311\203p\203\217\201[\203A\203b\203v\202\265\202\275\202\252\217\255"
    "\202\265\216\251\220M\211\337\217\350\202\306\202\310\202\350\201A\203r\203b\203O\203}\203E\203X"
    "\202\324\202\350\202\340\203p\203\217\201[\203A\203b\203v\202\265\202\275\201B"
};
static char bio04[6][2048] = {
"Sex:Male Age:45\nIn outward appearance, Goroh is a bounty hunter just like Falcon, but in actual"
    "ity, he is the boss of an intergalactic group of bandits with a terrible reputation. This group "
    "of cutthroats is said to use the Red Canyon for a hideout. Exactly what Goroh has plundered and "
    "extorted over the years is unknown. As a bounty hunter, he travels from planet to planet evaluat"
    "ing the value of possible spoils. He actually dreams of performing notorious deeds as a bounty h"
    "unter, but Falcon always seems to beat him to the punch in the newest and most profitable projec"
    "ts-Goroh is very bitter about this. He enters every Grand Prix without fail and is known as a ri"
    "val of Falcon who will never stop trying to defeat him. ",
"",
"",
"",
"",
"\220\253\225\312:\222j \224N\227\356:45\215\316\n\225\\\214\374\202\253\202\315\203L\203\203\203"
    "v\203e\203\223 \203t\203@\203\213\203R\203\223\202\306\223\257\202\266\203o\203E\203\223\203e"
    "\203B\201[\203n\203\223\203^\201[\201i\217\334\213\340\211\322\202\254\201j\202\276\202\252\201A"
    "\202\273\202\314\220\263\221\314\202\315\203\214\203b\203h\203L\203\203\203j\203I\203\223\202"
    "\360\203A\203W\203g\202\306\202\267\202\351\210\253\226\274\215\202\202\242\211F\222\210\223\220"
    "\221\257\222c\202\314\203{\203X\201B\202\261\202\352\202\334\202\305\213\255\222D\202\265\202"
    "\275\213\340\225i\202\315\220\224\222m\202\352\202\310\202\242\201B\203o\203E\203\223\203e\203B"
    "\201[\203n\203\223\203^\201[\202\306\202\265\202\304\230f\220\257\212\324\202\360\227\267\202"
    "\265\202\304\201A\215\202\212z\202\273\202\244\202\310\212l\225\250\202\360\214\251\222\350\202"
    "\337\202\304\202\242\202\351\201B\217\334\213\340\211\322\202\254\202\305\202\340\216\350\225"
    "\277\202\360\227\247\202\304\202\346\202\244\202\306\216v\202\301\202\304\202\242\202\351\202"
    "\314\202\276\202\252\201A\215\305\214\343\202\314\202\250\202\242\202\265\202\242\202\306\202"
    "\261\202\353\202\360\202\242\202\302\202\340\203L\203\203\203v\203e\203\223 \203t\203@\203\213"
    "\203R\203\223\202\311\202\263\202\347\202\355\202\352\202\304\211\367\202\265\202\252\202\301"
    "\202\304\202\242\202\351\201B\202\242\202\302\202\251\203L\203\203\203v\203e\203\223 \203t\203@"
    "\203\213\203R\203\223\202\360\223|\202\265\202\304\202\342\202\351\202\306\202\242\202\244\203"
    "\211\203C\203o\203\213\210\323\216\257\202\251\202\347\201A\226\210\211\361\203O\203\211\203\223"
    "\203v\203\212\202\311\203G\203\223\203g\203\212\201[\202\265\202\304\202\242\202\351\217\355\230"
    "A\202\305\202\240\202\351\201B"
};
static char bio05[6][2048] = {
"Sex:Male Age:124\nPico was a member of a special unit of the Poripoto army and carried out a num"
    "ber of dangerous missions. He is very aggressive, yet cool-headed enough to do what needs to be "
    "done to the bitter end. Individuals who mess with him often don't live to do anything else. Afte"
    "r retirement, Pico opened a small shop near the military base, but he still operates as a notori"
    "ous assassin. The accident four years ago is said to have been caused by his dangerous driving, "
    "and for this reason he is disliked by many of the F-ZERO fans. This doesn't stop him from runnin"
    "g the circuit as recklessly as always. ",
"",
"",
"",
"",
"\220\253\225\312:\222j \224N\227\356:\216\251\217\314124\215\316\n\203|\203\212\203|\203g\214R"
    "\202\314\223\301\216\352\225\224\221\340\202\311\217\212\221\256\202\265\202\304\202\242\202\275"
    "\214\263\214R\220l\202\305\201A\220\224\201X\202\314\203~\203b\203V\203\207\203\223\202\360\220"
    "\213\215s\202\265\202\304\202\253\202\275\201B\224\361\217\355\202\311\215U\214\202\223I\202\310"
    "\220\253\212i\202\314\216\235\202\277\216\345\202\276\202\252\201A\202\273\202\352\202\360\227}"
    "\220\247\202\267\202\351\227\342\220\303\202\263\202\340\224\365\202\246\202\304\202\242\202\351"
    "\201B\201i\202\302\202\334\202\350\201A\203L\203\214\202\263\202\271\202\275\202\347\216\350\202"
    "\311\225\211\202\246\202\310\202\242\202\306\202\242\202\244\202\261\202\306\201B\201j\221\336"
    "\226\360\214\343\202\314\214\273\215\335\202\315\203|\203\212\203|\203g\214R\212\356\222n\213"
    "\337\202\255\202\311\217\254\202\263\202\310\223X\202\360\217o\202\265\202\304\223\255\202\242"
    "\202\304\202\242\202\351\202\252\201A\227\240\202\314\220\242\212E\202\305\202\315\227L\224\\"
    "\202\310\203q\203b\203g\203}\203\223\201i\216E\202\265\211\256\201j\202\306\202\242\202\244\211"
    "\\\202\340\202\240\202\351\201B\224\361\217\355\202\311\215D\220\355\223I\202\310\220\253\212i"
    "\202\315\201A\203\214\201[\203X\202\305\202\340\214\260\222\230\202\311\225\\\202\355\202\352"
    "\202\304\202\242\202\351\201B\202S\224N\221O\202\314\221\345\216\226\214\314\202\340\224\336\202"
    "\314\212\353\214\257\202\310\203h\203\211\203C\203r\203\223\203O\202\252\214\263\201X\202\314"
    "\214\264\210\366\202\305\202\315\202\310\202\242\202\251\202\306\214\276\202\355\202\352\202\304"
    "\202\250\202\350\201A\201uF-ZERO\201v\203t\203@\203\223\221S\210\365\202\251\202\347\214\231\202"
    "\355\202\352\202\304\202\242\202\351\201B\202\276\202\252\224\336\202\315\202\273\202\361\202"
    "\310\202\261\202\306\202\311\210\352\220\330\215\\\202\355\202\270\201A\202\320\202\275\202\267"
    "\202\347\215U\214\202\223I\202\310\221\226\202\350\202\360\213\311\202\337\202\351\202\275\202"
    "\337\201A\203\214\201[\203X\202\311\216Q\220\355\202\265\221\261\202\257\202\351\201B"
};
static char bio06[6][2048] = {
"Sex:Male Age:37\nCaptain Falcon was the winner of the previous F-ZERO Grand Prix, an achievement"
    " that boosted his already high popularity even higher. Beyond racing, he is quite well-known as "
    "an extremely capable bounty hunter-just how many criminals he's brought in is unknown, but the n"
    "umber is said to be astronomic. Aside from the fact that he hails from Port Town, his past is a "
    "complete mystery. His mind and body are honed from the many battles he has survived, and there i"
    "s no challenge he can't overcome. ",
"",
"",
"",
"",
"\220\253\225\312:\222j \224N\227\356:37\215\316\n\221O\211\361\202\314\201uF-ZERO X \203O\203"
    "\211\203\223\203v\203\212\201v\202\305\203`\203\203\203\223\203s\203I\203\223\202\311\202\310"
    "\202\350\201A\202\263\202\347\202\311\220l\213C\202\252\217\343\217\270\202\265\202\275\201B\202"
    "\334\202\275\203X\203S\230r\202\314\203o\203E\203\223\203e\203B\201[\203n\203\223\203^\201[\201i"
    "\217\334\213\340\211\322\202\254\201j\202\306\202\265\202\304\202\340\227L\226\274\202\305\201A"
    "\225\337\202\334\202\246\202\275\210\253\220l\202\307\202\340\202\315\220\224\222m\202\352\202"
    "\310\202\242\201B\203|\201[\203g\203^\203E\203\223\217o\220g\202\306\202\242\202\244\202\261\202"
    "\306\210\310\212O\202\314\211\337\213\216\202\315\223\344\202\311\225\357\202\334\202\352\202"
    "\304\202\242\202\351\201B\223\372\201X\202\314\220\355\202\242\202\314\222\206\202\305\222b\202"
    "\246\202\312\202\251\202\352\202\275\223\367\221\314\202\306\220\270\220_\202\315\201A\202\307"
    "\202\361\202\310\215\242\223\357\202\360\202\340\217\346\202\350\211z\202\246\202\351\201B"
};
static char bio07[6][2048] = {
"Sex:Male Age:88\nOctoman is a representative of Takora, a planet currently at odds with the Milk"
    "y Way Space Federation. The confrontation between the Federation and Takora grows more long and "
    "drawn out by the day. The Takoraians are surrounded by enemies and are in a very unstable econom"
    "ic state. Due to this, Octoman wants to win the Grand Prix so that he can pay the education cost"
    "s of his children. He plans to contribute the rest of his earnings to the government of Takora t"
    "o give it hope for the future. ",
"",
"",
"",
"",
"\220\253\225\312:\222j \224N\227\356:\225s\226\276\n\213\342\211\315\211F\222\210\230A\226M\202"
    "\306\221\316\227\247\202\265\202\304\202\242\202\351\230f\220\257\201u\203^\203R\203\211\201v"
    "\202\314\201u\203^\203R\203\211\220\257\220l\201v\221\343\225\\\201B\214\273\215\335\201A\230f"
    "\220\257\201u\203^\203R\203\211\201v\202\315\213\342\211\315\211F\222\210\230A\226M\202\306\202"
    "\314\215R\221\210\202\252\222\267\212\372\211\273\202\265\202\304\201A\216l\226\312\221^\211\314"
    "\202\314\217\363\221\324\202\311\202\240\202\350\201A\214o\215\317\223I\212\353\213@\202\311\222"
    "\307\202\242\215\236\202\334\202\352\202\304\202\242\202\351\201B\202\273\202\261\202\305\216"
    "\251\225\252\202\252\203O\203\211\203\223\203v\203\212\227D\217\237\202\360\202\265\202\304\201A"
    "\211\306\214v\202\360\210\263\224\227\202\265\202\304\202\242\202\351\216q\213\237\202\275\202"
    "\277\202\314\227{\210\347\224\357\202\306\201A\230f\220\257\201u\203^\203R\203\211\201v\202\314"
    "\226\276\202\351\202\242\226\242\227\210\202\314\202\275\202\337\220\255\225{\202\326\202\314"
    "\212\361\225t\213\340\202\360\211\322\202\254\217o\202\273\202\244\202\306\215l\202\246\202\304"
    "\202\242\202\351\201B\212\361\225t\213\340\202\305\201A\230f\220\257\201u\203^\203R\203\211\201v"
    "\202\311\201uF-ZERO\201v\203T\201[\203L\203b\203g\217\352\202\360\214\232\220\335\202\265\202"
    "\304\202\340\202\347\202\242\201A\212\317\214\365\213q\202\360\217W\202\337\201A\214o\215\317"
    "\225\234\213\273\202\263\202\271\202\346\202\244\202\306\214v\211\346\202\265\202\304\202\242"
    "\202\351\202\314\202\276\201B"
};
static char bio08[6][2048] = {
"Sex:Male Age:Unknown\nMr. EAD is an android created by the mysterious development group EAD. His"
    " objective in this Grand Prix is to complete the final testing phase for his IQ and AI programmi"
    "ng. After his run on the last F-ZERO Grand Prix, he endured many trials-combat training, spy act"
    "ivities, college exams, and many others. If all of his capabilities function as calculated, ther"
    "e should be nothing that can keep him from winning the Grand Prix. His victory will signify the "
    "birth of a flawless android. ",
"",
"",
"",
"",
"\220\253\225\312:\225s\226\276 \224N\227\356:\225s\226\276\n\223\344\202\314\221g\220D\201uEAD"
    "\201v\202\311\202\346\202\301\202\304\212J\224\255\202\263\202\352\202\275\203A\203\223\203h\203"
    "\215\203C\203h\201B\215\241\211\361\202\314\203O\203\211\203\223\203v\203\212\216Q\220\355\202"
    "\314\226\332\223I\202\315\201A\224\336\202\314\224\\\227\315\203e\203X\203g\202\306\220l\215H"
    "\222m\224\\\202\314\203v\203\215\203O\203\211\203\200\202\360\215\305\217I\203`\203F\203b\203N"
    "\202\267\202\351\202\275\202\337\202\305\202\240\202\351\201B\221O\211\361\202\314\201uF-ZERO X "
    "\203O\203\211\203\223\203v\203\212\201v\210\310\214\343\202\340\201A\216\300\220\355\214P\227"
    "\373\201A\203X\203p\203C\212\210\223\256\201A\221\345\212w\216\363\214\261\202\310\202\307\227l"
    "\201X\202\310\216\216\227\373\202\311\222\247\202\334\202\271\202\304\202\253\202\275\201B\202"
    "\273\202\265\202\304\201A\202\273\202\314\227\315\202\252\223\226\217\211\202\314\227\\\222\350"
    "\222\312\202\350\224\255\212\366\202\263\202\352\202\352\202\316\201A\203\211\203C\203o\203\213"
    "\202\315\202\242\202\310\202\242\202\315\202\270\202\305\202\240\202\350\201A\203O\203\211\203"
    "\223\203v\203\212\202\305\227D\217\237\202\267\202\351\202\261\202\306\202\315\212\256\221S\226"
    "\263\214\207\202\310\203A\203\223\203h\203\215\203C\203h\202\252\222a\220\266\202\267\202\351"
    "\202\261\202\306\202\360\210\323\226\241\202\267\202\351\202\314\202\276\201B"
};
static char bio09[6][2048] = {
"Sex:Male Age:32\nMcCloud is the leader of the flight squad Galaxy Dog. He had his combat plane c"
    "onverted into an F-ZERO machine in order to compete in the Grand Prix. During peacetime there is"
    " very little work available, so McCloud has entered his second race in an attempt to take home t"
    "he big prize money. He is motivated to become the new champion by thoughts of his wife and young"
    " son, both of whom need his support. ",
"",
"",
"",
"",
"\220\253\225\312:\222j \224N\227\356:32\215\316\n\202\342\202\306\202\355\202\352\227V\214\202"
    "\221\340\201u\203M\203\203\203\211\203N\203V\201[\203h\203b\203O\201v\202\314\203\212\201[\203_"
    "\201[\201B\220\355\223\254\213@\202\360\201uF-ZERO\201v\203}\203V\203\223\202\311\211\374\221"
    "\242\202\265\202\304\216Q\220\355\202\265\202\304\202\242\202\351\201B\215\305\213\337\202\315"
    "\225\275\230a\202\311\202\310\202\301\202\304\202\337\202\301\202\253\202\350\216d\216\226\202"
    "\252\214\270\202\301\202\275\202\275\202\337\201A\201uF-ZERO\201v\203\214\201[\203X\202\314\215"
    "\202\212z\202\310\217\334\213\340\226\332\223\226\202\304\202\305\201A\215\241\211\361\202\340"
    "\221O\211\361\202\311\210\370\202\253\221\261\202\253\201A\203G\203\223\203g\203\212\201[\202"
    "\265\202\304\202\242\202\351\201B\211\234\202\263\202\361\202\306\227c\202\242\221\247\216q\202"
    "\252\202\250\202\350\201A\211\306\221\260\202\360\227{\202\244\202\275\202\337\202\311\202\340"
    "\201A\201u\215\241\211\361\202\261\202\273\202\315\201I\201v\202\306\203O\203\211\203\223\203v"
    "\203\212\227D\217\237\202\360\221_\202\301\202\304\202\242\202\351\201B"
};
static char bio10[6][2048] = {
"Sex:Male Age:7\nOne of Billy's ancestors was a trained rocket pilot and the first monkey in spac"
    "e. Whether by genetic predisposition or not, Billy's ability as a pilot is truly exceptional, an"
    "d he's the first monkey to enter the F-ZERO Grand Prix. He was raised in a special lab where he "
    "was educated in human literacy and communication skills. The lab concurrently developed an F-ZER"
    "O racer suitable for a monkey and bestowed upon him the honor of piloting it in the Grand Prix. ",
"",
"",
"",
"",
"\220\253\225\312:\227Y \224N\227\356:7\215\316\n\220\266\225\250\212w\217\343\202\352\202\301"
    "\202\253\202\306\202\265\202\275\203T\203\213\211\310\202\311\221\256\202\267\202\351\201B\224"
    "\336\202\314\221c\220\346\202\360\202\263\202\251\202\314\202\332\202\351\202\306\201A\203\215"
    "\203P\203b\203g\203p\203C\203\215\203b\203g\202\306\202\265\202\304\202\314\214P\227\373\202\360"
    "\216\363\202\257\202\304\217\211\202\337\202\304\211F\222\210\202\311\224\362\202\321\217o\202"
    "\265\202\275\203T\203\213\202\311\202\275\202\307\202\350\222\205\202\255\201B\202\273\202\314"
    "\221c\220\346\202\314\224\\\227\315\202\252\216\363\202\257\214p\202\252\202\352\202\304\202\242"
    "\202\351\202\314\202\251\201A\227D\202\352\202\275\221\200\217c\224\\\227\315\202\360\216\235"
    "\202\301\202\304\202\242\202\351\201B\201uF-MAX\203O\203\211\203\223\203v\203\212\201v\202\334"
    "\202\305\202\263\202\251\202\314\202\332\202\301\202\304\202\340\203T\203\213\202\314\216Q\220"
    "\355\202\315\216j\217\343\217\211\202\314\211\365\213\223\202\310\202\314\202\305\202\240\202"
    "\351\201B\220\266\202\334\202\352\202\275\202\306\202\253\202\251\202\347\201A\203}\203b\203h"
    "\203q\203q\211\310\212w\214\244\213\206\217\212\202\305\227l\201X\202\310\214P\227\373\202\360"
    "\216\363\202\257\202\304\202\253\202\275\224\336\202\315\201A\220l\212\324\202\314\214\276\227t"
    "\202\252\230b\202\271\202\351\202\346\202\244\202\311\202\310\202\350\201A\212\256\340\370\202"
    "\310\203R\203~\203\205\203j\203P\201[\203V\203\207\203\223\202\252\216\346\202\352\202\351\202"
    "\334\202\305\202\311\220\254\222\267\202\265\202\275\201B\202\273\202\265\202\304\201A\203}\203b"
    "\203h\203q\203q\211\310\212w\214\244\213\206\217\212\202\252\212J\224\255\202\265\202\275\203T"
    "\203\213\202\305\202\340\217\346\202\352\202\351\201uF-ZERO\201v\203}\203V\203\223\221\346\202P"
    "\215\206\202\314\220\352\221\256\203p\203C\203\215\203b\203g\202\306\202\265\202\304\201A\203"
    "\214\201[\203X\202\311\216Q\220\355\202\265\202\304\202\242\202\351\201B"
};
static char bio11[6][2048] = {
"Sex:Female Age:30\nKate is the megastar singer who was chosen to sing at the opening ceremonies "
    "of the past several F-ZERO Grand Prix races. Her fans are wild about her powerful dance moves an"
    "d soulful vocals. Completely allured by the extreme speed of the race, Kate chose to pursue F-ZE"
    "RO racing rather than continue furthering her musical career. Taking full advantage of her sense"
    " of rhythm and athleticism, she plans to run a rambunctious race. ",
"",
"",
"",
"",
"\220\253\225\312:\217\227 \224N\227\356:30\215\316\n\211\337\213\216\220\224\211\361\201A\201uF-"
    "ZERO\201v\212J\211\357\216\256\202\305\203I\201[\203v\203j\203\223\203O\203\\\203\223\203O\202"
    "\360\211\314\202\301\202\275\202\261\202\306\202\340\202\240\202\351\222\264\220l\213C\211\314"
    "\216\350\201B\214\203\202\265\202\242\203_\203\223\203X\202\306\224\227\227\315\202\240\202\351"
    "\211\314\220\272\202\305\201A\221\275\202\255\202\314\220l\201X\202\360\226\243\227\271\202\265"
    "\202\304\202\242\202\351\201B\201uF-ZERO\201v\202\360\212\317\220\355\202\265\221\261\202\257"
    "\201A\202\273\202\314\213\311\214\300\202\314\203X\203s\201[\203h\202\311\212\256\221S\202\311"
    "\226\243\202\271\202\347\202\352\202\304\202\265\202\334\202\301\202\275\224\336\217\227\202\315"
    "\211\314\202\244\202\261\202\306\202\346\202\350\202\340\201A\201uF-ZERO\201v\203p\203C\203\215"
    "\203b\203g\202\306\202\265\202\304\221\226\202\351\202\261\202\306\202\360\221I\202\361\202\276"
    "\201B\202\273\202\314\227\336\202\334\202\352\202\310\203\212\203Y\203\200\212\264\202\306\211^"
    "\223\256\220_\214o\202\360\220\266\202\251\202\265\202\304\201A\211\337\215\223\202\310\203\214"
    "\201[\203X\202\311\222\247\202\336\201B"
};
static char bio12[6][2048] = {
"Sex:Male Age:Unknown\nZoda is in a long dispute with the hero of justice, Super Arrow. He has al"
    "so been marked by Captain Falcon, and once was almost captured for his bounty. Zoda's crazed ten"
    "dencies come from a special device that pumps adrenaline and dopamine into his body. He enters t"
    "he Grand Prix races to raise funding for his sinister plots, and during this latest race, he pla"
    "ns to take out anyone who dares interfere with his master plan. ",
"",
"",
"",
"",
"\220\253\225\312:\222j \224N\227\356:\225s\226\276\n\222n\213\205\220\252\225\236\202\360\202"
    "\340\202\255\202\353\202\336\210\253\202\314\211\366\220l\201B\220\263\213`\202\314\226\241\225"
    "\373\203X\201[\203p\201[ \203A\203\215\201[\202\306\215R\221\210\202\360\214J\202\350\215L\202"
    "\260\202\304\202\242\202\351\201B\202\334\202\275\217\334\213\340\216\361\202\311\202\310\202"
    "\301\202\304\202\242\202\351\202\314\202\305\201A\203L\203\203\203v\203e\203\223 \203t\203@\203"
    "\213\203R\203\223\202\311\202\340\226\332\202\360\202\302\202\257\202\347\202\352\201A\212\353"
    "\202\244\202\255\225\337\202\334\202\350\202\273\202\244\202\311\202\310\202\301\202\275\211\337"
    "\213\216\202\340\202\240\202\351\201B\203A\203h\203\214\203i\203\212\203\223\202\342\203h\201["
    "\203p\203~\203\223\202\310\202\307\202\314\223\340\225\252\224\345\225\250\216\277\202\360\210"
    "\323\202\314\202\334\202\334\202\311\221\235\225\235\202\305\202\253\202\351\221\225\222u\202"
    "\360\202\302\202\257\202\304\201A\203N\203\214\203C\203W\201[\203p\203\217\201[\202\360\224\255"
    "\212\366\202\267\202\351\201B\201uF-ZERO\201v\202\311\202\315\201A\222n\213\205\220\252\225\236"
    "\214v\211\346\202\314\216\221\213\340\217W\202\337\202\314\202\275\202\337\216Q\220\355\202\265"
    "\202\304\202\242\202\351\201B\202\302\202\242\202\305\202\311\216\251\225\252\202\314\222n\213"
    "\205\220\252\225\236\202\360\226W\212Q\202\267\202\351\216\327\226\202\216\322\202\275\202\277"
    "\202\360\203T\201[\203L\203b\203g\217\343\202\305\216\226\214\314\202\347\202\271\202\304\226"
    "\225\216E\202\265\202\346\202\244\202\306\215l\202\246\202\304\202\242\202\351\201B"
};
static char bio13[6][2048] = {
"Sex:Male Age:19\nJack is a former pop-group member who set the entertainment industry on fire by"
    " pursuing his dream to become an F-ZERO pilot, and he now wins the hearts of many female fans on"
    " the F-ZERO scene. Any merchandise bearing Jack's face is an instant sellout. While most people "
    "speak only of his good looks and popularity, his racing skills are also worthy of comment. ",
"",
"",
"",
"",
"\220\253\225\312:\222j \224N\227\356:19\215\316\n\214\263\220l\213C\203A\203C\203h\203\213\203O"
    "\203\213\201[\203v\202\314\203\201\203\223\203o\201[\202\276\202\301\202\275\202\252\201A\221"
    "\345\202\314\201uF-ZERO\201v\203t\203@\203\223\202\276\202\301\202\275\202\275\202\337\201A\214|"
    "\224\\\212E\202\360\202\267\202\256\202\311\210\370\221\336\202\265\202\304\201A\201uF-ZERO\201v"
    "\203p\203C\203\215\203b\203g\202\314\223\271\202\360\226\332\216w\202\265\202\275\201B\202\273"
    "\202\265\202\304\214\273\215\335\201A\217\227\220\253\203t\203@\203\223\202\311\224M\213\266\223"
    "I\202\311\216x\216\235\202\263\202\352\202\304\202\242\202\351\201uF-ZERO\201v\212E\202\314\203A"
    "\203C\203h\203\213\202\306\202\310\202\301\202\304\202\242\202\351\201B\212e\211\357\217\352\202"
    "\305\224\204\202\347\202\352\202\351\224\336\202\314\212\347\216\312\220^\223\374\202\350\203O"
    "\203b\203Y\202\315\224\204\202\350\220\330\202\352\221\261\217o\202\305\201A\223\374\216\350\202"
    "\315\224\361\217\355\202\311\215\242\223\357\202\347\202\265\202\242\201B\202\273\202\314\202"
    "\275\202\337\230b\221\350\202\315\201A\202\273\202\314\203A\203C\203h\203\213\223I\220l\213C\202"
    "\276\202\257\202\311\217W\222\206\202\265\202\252\202\277\202\276\202\252\201A\201uF-ZERO\201v"
    "\203p\203C\203\215\203b\203g\202\306\202\265\202\304\202\314\216\300\227\315\202\311\202\315\212"
    "m\202\251\202\310\202\340\202\314\202\252\202\240\202\350\201A\227D\217\237\214\363\225\342\202"
    "\311\213\223\202\260\202\347\202\352\202\351\202\306\202\253\202\340\202\240\202\351\201B"
};
static char bio14[6][2048] = {
"Sex:Male Age:9\nUtilizing advanced biotechnologies, Bio Rex was created from a fossilized dinosa"
    "ur egg. Genetic design allowed for the development of higher brain functions equivalent to that "
    "of a human, but as a carnivorous predator, he is still as aggressive as Pico. He first entered t"
    "he Grand Prix to prove his superiority over humans, but this time around he has entered to satis"
    "fy his ravenous appetite for mammoth ribs. ",
"",
"",
"",
"",
"\220\253\225\312:\225s\226\276 \224N\227\356:9\215\316\n\203o\203C\203I\203e\203N\203m\203\215"
    "\203W\201[\202\311\202\346\202\301\202\304\227\221\202\314\211\273\220\316\202\251\202\347\221h"
    "\202\301\202\275\213\260\227\263\201B\202\275\202\276\202\265\214\244\213\206\216\322\202\252"
    "\213\260\227\263\202\252\226\305\202\321\202\270\202\311\220i\211\273\202\265\221\261\202\257"
    "\202\275\217\352\215\207\202\360\221z\222\350\202\265\202\304\201A\215\304\220\266\202\267\202"
    "\351\215\333\202\311DNA\221\200\215\354\202\360\211\301\202\246\202\351\202\261\202\306\202\311"
    "\202\346\202\350\201A\220l\212\324\225\300\202\335\202\314\223\252\224]\202\360\216\235\202\302"
    "\202\311\216\212\202\301\202\275\201B\202\273\202\265\202\304\223\367\220H\213\260\227\263\202"
    "\252\216\235\202\301\202\304\202\242\202\351\226{\224\\\202\310\202\314\202\251\201A\203s\203R"
    "\202\311\225C\223G\202\267\202\351\202\331\202\307\224\361\217\355\202\311\215U\214\202\223I\202"
    "\310\220\253\212i\202\305\202\240\202\351\201B\221O\211\361\202\315\216\251\202\347\202\360\220"
    "\266\202\335\217o\202\265\202\275\220l\212\324\202\311\222\247\220\355\202\267\202\351\202\275"
    "\202\337\202\276\202\301\202\275\202\252\201A\215\241\211\361\202\315\221\345\215D\225\250\202"
    "\305\202\240\202\351\223\367\202\360\216v\202\244\221\266\225\252\220H\202\327\202\351\202\306"
    "\202\242\202\244\227~\226]\202\360\226\236\202\275\202\267\202\275\202\337\202\311\201A\201uF-ZE"
    "RO GX \203O\203\211\203\223\203v\203\212\201v\202\311\216Q\220\355\202\265\202\275\201B\227D\217"
    "\237\202\265\202\275\202\347\201A\202\273\202\314\217\334\213\340\202\305\211F\222\210\202\314"
    "\202\240\202\347\202\344\202\351\223\367\202\360\224\203\202\242\220\350\202\337\202\351\202\302"
    "\202\340\202\350\202\347\202\265\202\242\201B\202\334\202\275\220\342\226\305\202\265\202\275"
    "\203}\203\223\203\202\203X\202\360\225\234\212\210\202\263\202\271\202\351\214\244\213\206\202"
    "\360\215s\202\301\202\304\201A\215\234\225t\202\253\202\314\203}\203\223\203\202\203X\223\367"
    "\202\360\220H\202\327\202\351\226\262\202\340\216\235\202\301\202\304\202\242\202\351\202\346"
    "\202\244\202\276\201B"
};
static char bio15[6][2048] = {
"Sex:Male Age:241\nThe Skull was once the greatest driver in the F-MAX Grand Prix, a competition "
    "that predates the coming of F-ZERO by some 200 years. Thanks to the inexplicable powers of scien"
    "ce and black magic, he has returned to this world to compete once again. With his remarkable tec"
    "hnique and decision-making powers, he now has a chance to extend his legacy into a new generatio"
    "n. ",
"",
"",
"",
"",
"\220\253\225\312:\222j \224N\227\356:241\215\316\n\201uF-ZERO\201v\202\314\221O\220g\202\305\202"
    "\240\202\351\201uF-MAX\203O\203\211\203\223\203v\203\212\201v\202\311\202\250\202\242\202\304"
    "\220\224\201X\202\314\213L\230^\202\360\216c\202\265\202\275200\224N\210\310\217\343\221O\202"
    "\311\212\210\226\364\202\265\202\275\223`\220\340\202\314\203p\203C\203\215\203b\203g\201B\211"
    "\310\212w\202\306\215\225\226\202\217p\202\314\227\315\202\311\202\346\202\350\214\273\220\242"
    "\202\311\225\234\212\210\202\265\201A\201uF-ZERO\201v\203p\203C\203\215\203b\203g\202\306\202"
    "\265\202\304\201A\221O\211\361\202\314\201uF-ZERO X \203O\203\211\203\223\203v\203\212\201v\202"
    "\346\202\350\203Q\203X\203g\216Q\220\355\202\265\202\304\202\242\202\351\201B\202\273\202\314"
    "\221\354\211z\202\265\202\275\203e\203N\203j\203b\203N\202\306\213\354\202\257\210\370\202\253"
    "\202\315\201A\201uF-ZERO\201v\203\214\201[\203X\202\311\202\250\202\242\202\304\202\340\217\\"
    "\225\252\222\312\202\266\202\351\202\340\202\314\202\305\202\240\202\350\201A\201uF-ZERO\201v"
    "\202\314\203X\203s\201[\203h\202\311\202\340\202\267\202\301\202\251\202\350\212\265\202\352\202"
    "\275\215\241\211\361\202\315\201A\220V\202\275\202\310\202\351\223`\220\340\202\360\215\217\202"
    "\335\202\273\202\244\202\310\220\250\202\242\202\305\202\240\202\351\201B"
};
static char bio16[6][2048] = {
"Sex:Male Age:36\nAntonio was the right-hand man of Samurai Goroh, but Goroh betrayed and abandon"
    "ed him into the hands of the Galactic Space Allies. After his release, he became a solo bandit, "
    "and now his only purpose in life is to have his revenge on Goroh, ideally in front of millions o"
    "f fans on the F-ZERO circuit. ",
"",
"",
"",
"",
"\220\253\225\312:\222j \224N\227\356:36\215\316\n\202\251\202\302\202\304\203T\203\200\203\211"
    "\203C \203S\203\215\201[\202\314\211E\230r\202\306\202\265\202\304\211F\222\210\223\220\221\257"
    "\222c\202\305\223\255\202\242\202\304\202\242\202\275\201B\202\265\202\251\202\265\203S\203\215"
    "\201[\202\314\227\240\220\330\202\350\202\311\202\346\202\301\202\304\201A\202P\220l\202\276\202"
    "\257\213\342\211\315\211F\222\210\230A\226M\202\311\221\337\225\337\202\263\202\352\202\304\202"
    "\265\202\334\202\244\201B\222\246\226\360\202\360\216\363\202\257\202\275\202\252\201A\211\374"
    "\220S\202\267\202\351\202\261\202\306\202\310\202\255\217o\217\212\202\265\202\275\224\336\202"
    "\315\210\352\225C\230T\202\314\223\220\221\257\202\306\202\310\202\350\201A\203S\203\215\201["
    "\202\326\202\314\225\234\217Q\202\276\202\257\202\360\215l\202\246\202\304\220\266\202\253\202"
    "\304\202\250\202\350\201A\221\345\220\250\202\314\201uF-ZERO\201v\203t\203@\203\223\202\252\214"
    "\251\202\302\202\337\202\304\202\242\202\351\203\214\201[\203X\202\305\222@\202\253\202\314\202"
    "\337\202\265\201A\220\324\202\301\222p\202\360\202\251\202\251\202\271\202\346\202\244\202\306"
    "\215l\202\246\202\304\202\242\202\351\201B"
};
static char bio17[6][2048] = {
"Sex:Male Age:30\nBeastman became a beast hunter after a nasty encounter with a gigantic crocodil"
    "e on the planet White. After surviving the ordeal, he decided that he wanted to protect people f"
    "rom such dangerous creatures. He is actually quite shy and in order to keep his bashful nature f"
    "rom being discovered, he adorned himself in the imposing outfit of a dinosaur. Before long, due "
    "to his heroic deeds and growing popularity, he became known as the Beastman. Having dealt with a"
    "ll the beasts on his own planet, he entered the F-ZERO X Grand Prix for promotional reasons. The"
    "re, he met Bio Rex for the first time, and knowing the creature was competing, he made a vow to "
    "protect the other pilots and crowd from such a dangerous beast. ",
"",
"",
"",
"",
"\220\253\225\312:\222j \224N\227\356:30\215\316\n\220\314\201A\213\220\221\345\202\310\224\222"
    "\202\242\211F\222\210\203\217\203j\202\311\220H\202\327\202\347\202\352\202\273\202\244\202\311"
    "\202\310\202\301\202\275\202\261\202\306\202\251\202\347\201A\212\353\214\257\202\310\226\322"
    "\217b\202\251\202\347\220l\201X\202\360\216\347\202\351\203n\203\223\203^\201[\202\311\202\310"
    "\202\301\202\275\201B\222p\202\270\202\251\202\265\202\252\202\350\211\256\202\314\224\336\202"
    "\315\201A\216\251\225\252\202\314\220\263\221\314\202\252\203o\203\214\202\310\202\242\202\346"
    "\202\244\202\311\213\255\202\273\202\244\202\310\213\260\227\263\202\314\203w\203\213\203\201"
    "\203b\203g\202\360\224\355\202\301\202\304\213~\217\225\212\210\223\256\202\360\215s\202\301\202"
    "\304\202\242\202\275\202\275\202\337\201A\202\242\202\302\202\314\215\240\202\251\202\347\202"
    "\251\201A\220l\201X\202\251\202\347\201u\203r\201[\203X\203g\203}\203\223\201v\202\314\210\244"
    "\217\314\202\305\214\304\202\316\202\352\202\351\202\346\202\244\202\311\202\310\202\301\202\275"
    "\201B\202\265\202\251\202\265\216\251\225\252\202\314\230f\220\257\202\314\226\322\217b\202\360"
    "\221\336\216\241\202\265\220s\202\255\202\265\202\304\202\265\202\334\202\301\202\275\224\336"
    "\202\315\201A\216\251\225\252\202\360\220\351\223`\202\265\202\304\220V\202\275\202\310\216d\216"
    "\226\202\314\217\352\202\360\222T\202\273\202\244\202\306\216v\202\301\202\304\201A\221O\211\361"
    "\202\314\201uF-ZERO X \203O\203\211\203\223\203v\203\212\201v\202\311\216Q\220\355\202\265\202"
    "\275\201B\202\273\202\261\202\305\213\260\227\263\202\305\202\240\202\351\203o\203C\203I \203"
    "\214\203b\203N\203X\202\306\211^\226\275\223I\202\310\217o\211\357\202\242\202\360\202\265\201A"
    "\215\241\211\361\202\315\212\353\214\257\202\310\213\260\227\263\202\251\202\347\220l\201X\201i"
    "\203p\203C\203\215\203b\203g\202\342\212\317\213q\202\310\202\307\201j\202\360\216\347\202\353"
    "\202\244\202\306\216Q\220\355\202\360\214\210\210\323\202\265\202\275\201B"
};
static char bio18[6][2048] = {
"Sex:Male Age:16\nLeon is from the war-torn planet of Zou, where he lost both of his parents duri"
    "ng the big war 12 years ago. As the planet suffered through the aftereffects of the war, it was "
    "decided that one F-ZERO machine should be sent to the Grand Prix with Leon as its pilot; a symbo"
    "l of hope for the ailing planet. Leon has a great track record in the F-ZERO races as a result o"
    "f his well-balanced abilities, and he desperately wishes to become champion in order to save the"
    " children of Zou from poverty. ",
"",
"",
"",
"",
"\220\253\225\312:\222j \224N\227\356:16\215\316\n\230f\220\257\201u\203Y\201[\201v\217o\220g\202"
    "\314\201uF-ZERO\201v\203p\203C\203\215\203b\203g\201B\230f\220\257\201u\203Y\201[\201v\202\31512"
    "\224N\202\331\202\307\221O\202\311\221\345\202\253\202\310\220\355\221\210\202\252\202\240\202"
    "\350\201A\202\273\202\352\202\252\214\264\210\366\202\305\221\345\220\250\202\314\220l\202\275"
    "\202\277\202\252\216\200\202\361\202\276\201B\203\214\203I\203\223\202\340\202\273\202\314\220"
    "\355\221\210\202\305\227\274\220e\202\360\226S\202\255\202\265\202\304\202\265\202\334\202\301"
    "\202\275\202\314\202\276\201B\202\273\202\361\202\310\220\355\221\210\202\314\217\235\220\325"
    "\202\252\202\242\202\334\202\340\202\310\202\250\220[\202\255\216c\202\351\230f\220\257\201u\203"
    "Y\201[\201v\202\314\202\275\202\301\202\275\202P\202\302\202\314\212\363\226]\202\314\214\365"
    "\202\306\202\265\202\304\201A\202P\221\344\202\314\201uF-ZERO\201v\203}\203V\203\223\202\252\220"
    "\273\215\354\202\263\202\352\201A\202\273\202\314\203p\203C\203\215\203b\203g\202\306\202\265"
    "\202\304\221I\202\316\202\352\202\275\202\314\202\252\201A\203\214\203I\203\223\202\276\202\301"
    "\202\275\201B\224\336\202\311\202\315\202\275\202\256\202\242\202\334\202\352\202\310\224\275"
    "\216\313\220_\214o\202\306\211^\223\256\224\\\227\315\202\252\224\365\202\355\202\301\202\304"
    "\202\250\202\350\201A\201uF-ZERO\201v\203\214\201[\203X\202\305\202\251\202\310\202\350\202\314"
    "\215D\220\254\220\321\202\360\203}\201[\203N\202\265\202\304\202\242\202\351\201B\202\273\202"
    "\265\202\304\225n\215\242\202\311\213\352\202\265\202\336\230f\220\257\201u\203Y\201[\201v\202"
    "\314\216q\213\237\202\275\202\277\202\360\217\225\202\257\202\351\202\275\202\337\201A\202\242"
    "\202\302\202\251\225K\202\270\203O\203\211\203\223\203v\203\212\227D\217\237\202\360\211\312\202"
    "\275\202\265\201A\215\202\212z\202\314\217\334\213\340\202\360\216\350\202\311\223\374\202\352"
    "\202\346\202\244\202\306\216v\202\301\202\304\202\242\202\351\201B"
};
static char bio19[6][2048] = {
"Sex:Male Age:35\nSuper Arrow is a superhero who defends peace on Earth. He entered the last F-ZE"
    "RO race to chase his old enemy, Zoda. At the time, Super Arrow had never even driven before, so "
    "he had to hurriedly register for an F-ZERO license just so that he could enter the race. Even so"
    ", he managed to race competitively by utilizing his superpowers. Zoda has entered the race again"
    ", and Super Arrow must do all he can to stop him and end his reign of terror. He is known for hi"
    "s relentlessly unforgiving attitude toward criminals, but when it comes to his wife, Mrs. Arrow,"
    " he's as docile as a puppy. ",
"",
"",
"",
"",
"\220\253\225\312:\222j \224N\227\356:35\215\316\n\222n\213\205\202\314\225\275\230a\202\360\216"
    "\347\202\351\220\263\213`\202\314\203X\201[\203p\201[\203q\201[\203\215\201[\201B\221O\211\361"
    "\201A\217h\223G\202\314\203]\201[\203_\202\252\201uF-ZERO\201v\202\311\217o\217\352\202\265\202"
    "\275\202\275\202\337\201A\202\273\202\352\202\334\202\305\203y\201[\203p\201[\203h\203\211\203C"
    "\203o\201[\202\276\202\301\202\275\224\336\202\340\202\273\202\352\202\360\222\307\202\301\202"
    "\304\213}\202\253\202\345\201uF-ZERO\201v\203p\203C\203\215\203b\203g\203\211\203C\203Z\203\223"
    "\203X\202\360\216\346\223\276\202\265\202\304\216Q\220\355\202\265\202\275\201B\202\273\202\265"
    "\202\304\217\211\216Q\211\301\202\310\202\252\202\347\202\340\201A\220l\212\324\227\243\202\352"
    "\202\265\202\275\203X\201[\203p\201[\203p\203\217\201[\202\360\216g\202\301\202\304\215D\220\254"
    "\220\321\202\360\216c\202\265\202\275\201B\215\241\211\361\202\340\203]\201[\203_\202\252\216Q"
    "\220\355\202\265\202\304\202\242\202\351\202\314\202\305\201A\202\273\202\314\226\354\226]\202"
    "\360\202\244\202\277\215\323\202\255\202\275\202\337\201A\210\370\202\253\221\261\202\253\216Q"
    "\220\355\202\265\202\304\202\242\202\351\201B\210\253\220l\202\311\221\316\202\265\202\304\202"
    "\315\202\337\202\301\202\333\202\244\213\255\202\242\202\252\201A\215\310\202\314\203~\203Z\203X"
    " \203A\203\215\201[\202\311\202\315\220\342\221\316\223\252\202\252\217\343\202\252\202\347\202"
    "\310\202\242\213\260\215\310\211\306\202\305\202\240\202\351\201B"
};
static char bio20[6][2048] = {
"Sex:Female Age:27\nMrs. Arrow strives to defend her husband, Super Arrow, in and out of the home"
    ". She entered the last F-ZERO race to assist her husband, who had no previous experience as a pi"
    "lot. An F-ZERO circuit model before marriage, she was the first former circuit model to compete "
    "as a pilot. ",
"",
"",
"",
"",
"\220\253\225\312:\217\227 \224N\227\356:27\215\316\n\220\263\213`\202\314\226\241\225\373\203X"
    "\201[\203p\201[ \203A\203\215\201[\202\314\215\310\202\305\201A\225\201\222i\202\251\202\347\225"
    "v\202\314\203s\203\223\203`\202\360\213~\202\244\227\307\215\310\202\324\202\350\202\360\224\255"
    "\212\366\202\265\202\304\202\242\202\351\201B\221O\211\361\201A\202\273\202\352\202\334\202\305"
    "\203y\201[\203p\201[\203p\203C\203\215\203b\203g\202\276\202\301\202\275\225v\202\314\227\373"
    "\217K\216p\202\360\214\251\202\251\202\313\202\304\201A\224\336\202\360\217\225\202\257\202\351"
    "\202\275\202\337\216\251\225\252\202\340\216Q\220\355\202\265\202\275\201B\216\300\202\315\224"
    "\336\217\227\202\315\201A\214\213\215\245\221O\202\311\201uF-ZERO\201v\202\314\203\214\201[\203X"
    "\203N\203C\201[\203\223\202\360\214o\202\304\201A\201uF-ZERO\201v\203p\203C\203\215\203b\203g"
    "\202\311\223]\220g\202\265\203O\203\211\203\223\203v\203\212\217o\217\352\202\360\211\312\202"
    "\275\202\265\202\275\202\306\202\242\202\244\224h\216\350\202\310\211\337\213\216\202\360\216"
    "\235\202\301\202\304\202\242\202\351\202\314\202\276\202\301\202\275\201B"
};
static char bio21[6][2048] = {
"Sex:Male & Male\nAge:102\nOn the planet Huckmine, the Furikake people have an odd custom-they pa"
    "ir up with a partner as soon as they're born and do everything together. The intelligent Gomar i"
    "s very short and envies the stature of Shioh, while Shioh is a tall creature who admires Gomar g"
    "reatly and depends entirely on his decision-making. This peculiar pair work together, deftly man"
    "ipulating their F-ZERO machine built for two. However, these two partners-who have been together"
    " as long as they can remember-will both marry next year, thereby undergoing a partner change. Th"
    "is event has given rise to many rumors about this F-ZERO Grand Prix being their last together. ",
"",
"",
"",
"",
"\220\253\225\312:\222j \224N\227\356:\225s\226\276\n\230f\220\257\201u\203n\203b\203N\203}\203C"
    "\203\223\201v\202\311\217Z\202\336\201u\203t\203\212\203J\203P\203\213\220l\201v\202\315\201A"
    "\220\266\202\334\202\352\202\275\202\306\202\253\202\251\202\347\202Q\220l\202P\221g\202\305\215"
    "s\223\256\202\267\202\351\202\306\202\242\202\244\225\317\202\355\202\301\202\275\217K\212\265"
    "\202\360\216\235\202\302\216\355\221\260\202\305\202\240\202\351\201B\203S\203}\201[\202\315\223"
    "\252\202\315\214\253\202\242\202\252\202\251\202\310\202\350\224w\202\252\222\341\202\242\202"
    "\314\202\305\201A\220g\222\267\202\314\215\202\202\242\203V\203I\201[\202\360\224\361\217\355"
    "\202\311\202\244\202\347\202\342\202\334\202\265\202\255\216v\202\301\202\304\202\242\202\351"
    "\201B\202\340\202\244\225\320\225\373\202\314\203V\203I\201[\202\315\201A\223\252\202\252\214"
    "\253\202\255\202\304\202\242\202\353\202\242\202\353\202\310\202\261\202\306\202\360\222m\202"
    "\301\202\304\202\242\202\351\203S\203}\201[\202\360\221\270\214h\202\265\202\304\202\250\202\350"
    "\201A\224\336\202\314\214\276\202\244\202\261\202\306\202\310\202\347\211\275\202\305\202\340"
    "\220M\202\266\202\304\202\265\202\334\202\244\202\306\202\261\202\353\202\252\202\240\202\351"
    "\201B\220\342\226\255\202\310\203R\203\223\203r\203l\201[\203V\203\207\203\223\202\305\201A\202Q"
    "\220l\217\346\202\350\202\314\201uF-ZERO\201v\203}\203V\203\223\202\360\211\330\227\355\202\311"
    "\221\200\217c\202\267\202\351\201B\222\267\224N\203R\203\223\203r\202\360\221g\202\361\202\305"
    "\202\253\202\275\202\252\201A\227\210\224N\202\250\214\335\202\242\202\311\214\213\215\245\202"
    "\265\202\304\221\212\226_\202\252\225\317\202\355\202\351\202\275\202\337\201A\215\241\211\361"
    "\202\252\202\261\202\314\203R\203\223\203r\202\305\217o\217\352\202\267\202\351\215\305\214\343"
    "\202\306\202\310\202\351\202\306\202\314\211\\\202\252\202\240\202\351\202\252\201A\226{\223\226"
    "\202\314\202\306\202\261\202\353\202\315\222\350\202\251\202\305\202\315\202\310\202\242\201B"
    "\202\277\202\310\202\335\202\311\203S\203}\201[\202\314\211\234\202\263\202\361\202\315\203X\203"
    "\212\201[\201A\203V\203I\201[\202\314\211\234\202\263\202\361\202\315\203T\203g\201[\202\306\202"
    "\242\202\244\202\347\202\265\202\242\201B"
};
static char bio22[6][2048] = {
"Sex:Male Age:98\nPeople call Neelsen \"Ironman Silver.\" Despite holding the record for the most"
    " F-ZERO races entered by a single pilot, he has yet to win a Grand Prix. He turns 99 next year a"
    "nd is debating retirement, but he also considers it a good possibility that he'll continue his r"
    "ace career even after he turns 100. Silver still loves the old-school machines, and he's become "
    "quite crotchety in his old age. He often criticizes the newfangled machines that other pilots ar"
    "e racing. ",
"",
"",
"",
"",
"\220\253\225\312:\222j \224N\227\356:98\215\316\n\201uF-ZERO\201v\203\214\201[\203X\215\305\221"
    "\275\217o\217\352\213L\230^\202\360\216\235\202\277\201A\201u\223S\220l\203V\203\213\203o\201["
    "\201v\202\306\214\304\202\316\202\352\202\304\202\242\202\351\202\252\201A\227D\217\237\214o\214"
    "\261\202\315\210\352\223x\202\340\202\310\202\242\201B\226{\220l\202\242\202\355\202\255\201u"
    "\216Q\211\301\202\267\202\351\202\261\202\306\202\311\210\323\213`\202\252\202\240\202\351\201v"
    "\202\306\202\314\202\261\202\306\201B\202\265\202\251\202\265\227\210\224N\224\222\216\365\201i9"
    "9\215\313\201j\202\310\202\314\202\305\201A\202\340\202\244\202\273\202\353\202\273\202\353\210"
    "\370\221\336\202\265\202\346\202\244\202\251\201A\202\273\202\352\202\306\202\340100\215\313\202"
    "\360\211z\202\246\202\304\202\340\221\261\202\257\202\346\202\244\202\251\224Y\202\361\202\305"
    "\202\242\202\351\202\347\202\265\202\242\201B\202\251\202\310\202\350\213\214\216\256\202\314"
    "\203}\203V\203\223\202\360\226\242\202\276\202\311\210\244\227p\202\265\202\304\202\250\202\350"
    "\201A\202\334\202\275\215\316\202\314\202\271\202\242\202\251\214\373\202\244\202\351\202\263"
    "\202\255\202\310\202\350\201A\221\274\220l\202\314\215\305\220V\203}\203V\203\223\202\311\203P"
    "\203`\202\360\202\302\202\257\202\351\202\261\202\306\202\252\221\275\202\242\201B"
};
static char bio23[6][2048] = {
"Sex:Male Age:39\nMichael is the head of the racing clan known as Bloody Chain, whose membership "
    "up until a few years ago exceeded ten thousand racers. He enters the F-ZERO to showcase his skil"
    "ls and to represent the entire crew, but his efforts are falling short and members have begun to"
    " leave the organization. The Bloody Chain member numbers have now fallen well below ten thousand"
    ", and it's rumored that the crew could be totally dissolved in the next several years. ",
"",
"",
"",
"",
"\220\253\225\312:\222j \224N\227\356:39\215\316\n\211F\222\210\202\360\213\354\202\257\202\351"
    "\226\\\221\226\221\260\201u\203u\203\211\203f\203B\201[\203`\203F\201[\203\223\201v\202\314\203w"
    "\203b\203h\202\305\201A\220\224\224N\221O\202\334\202\305\202\315\211\275\226\234\220l\202\306"
    "\202\242\202\244\224z\211\272\202\360\216\235\202\301\202\304\202\242\202\275\201B\216\350\211"
    "\272\202\275\202\277\202\311\216\251\225\252\202\314\221\226\202\350\202\360\214\251\202\271\202"
    "\351\202\275\202\337\202\311\201uF-ZERO\201v\202\311\216Q\220\355\202\265\221\261\202\257\202"
    "\304\202\242\202\351\202\314\202\276\202\252\201A\202\273\202\314\214\370\211\312\202\340\202"
    "\310\202\255\222E\221\336\202\267\202\351\203\201\203\223\203o\201[\202\252\214\343\202\360\220"
    "\342\202\275\202\310\202\242\201B\214\273\215\335\202\314\203\201\203\223\203o\201[\202\314\221"
    "\215\220l\220\224\202\315\202P\226\234\220l\202\311\202\340\226\236\202\275\202\310\202\242\202"
    "\306\214\276\202\355\202\352\202\304\202\250\202\350\201A\202Q\201A\202R\224N\214\343\202\311"
    "\202\315\220\342\226\305\202\306\202\314\211\\\202\340\217o\202\304\202\253\202\304\202\242\202"
    "\351\201B\203\201\203\223\203o\201[\202\360\221\235\202\342\202\267\202\275\202\337\202\311\202"
    "\340\201A\203O\203\211\203\223\203v\203\212\227D\217\237\202\360\221_\202\301\202\304\202\242"
    "\202\351\201B"
};
static char bio24[6][2048] = {
"Sex:Male Age:37\nAlthough listed in the race literature as 37 years old, Blood Falcon is actuall"
    "y a clone created from Captain Falcon's DNA, which was stolen while he was hospitalized after th"
    "e huge accident four years ago. With that in mind, Blood Falcon is technically only four years o"
    "ld. He is capable of everything Captain Falcon can do, but he has been strictly taught to obey a"
    "ll the commands of his evil master, Black Shadow. ",
"",
"",
"",
"",
"\220\253\225\312:\222j \224N\227\356:37\215\316\n\203\214\201[\203X\202\314\223o\230^\213L\230^"
    "\202\305\202\31537\215\313\202\311\202\310\202\301\202\304\202\242\202\351\202\252\201A\216\300"
    "\202\315\210\253\202\314\222\351\211\244\203u\203\211\203b\203N \203V\203\203\203h\201[\202\252"
    "\202S\224N\221O\202\314\221\345\216\226\214\314\202\305\225a\211@\202\311\222S\202\254\215\236"
    "\202\334\202\352\202\275\203L\203\203\203v\203e\203\223 \203t\203@\203\213\203R\203\223\202\251"
    "\202\347\223\220\202\335\216\346\202\301\202\275DNA\202\251\202\347\222a\220\266\202\265\202\275"
    "\203N\203\215\201[\203\223\220l\212\324\202\305\202\240\202\350\201A\216\300\224N\227\356\202"
    "\315\202S\215\313\202\305\202\240\202\351\201B\202\240\202\347\202\344\202\351\226\312\202\311"
    "\202\250\202\242\202\304\203L\203\203\203v\203e\203\223 \203t\203@\203\213\203R\203\223\202\306"
    "\223\257\223\231\202\314\224\\\227\315\202\360\216\235\202\301\202\304\202\242\202\351\202\252"
    "\201A\210\253\202\314\211\273\220g\202\306\202\265\202\304\220\364\224]\202\263\202\352\202\304"
    "\202\250\202\350\201A\203u\203\211\203b\203N \203V\203\203\203h\201[\202\314\226\275\227\337\202"
    "\311\220\342\221\316\225\236\217]\202\265\201A\202\273\202\314\224\306\215\337\202\311\211\327"
    "\222S\202\265\202\304\202\242\202\351\201B"
};
static char bio25[6][2048] = {
"Sex:Male Age:31\nJohn, the mechanic of the Galactic Space Federation, is in the same unit as Jod"
    "y Summers. Secretly harboring feelings for her, he entered the race to protect her from danger. "
    "If, by a stroke of luck, he wins the Grand Prix, he's even considering proposing. ",
"",
"",
"",
"",
"\220\253\225\312:\222j \224N\227\356:31\215\316\n\213\342\211\315\211F\222\210\230A\226M\202\314"
    "\203\201\203J\203j\203b\203N\203}\203\223\202\306\202\265\202\304\201A\203W\203\207\203f\203B "
    "\203T\203}\201[\202\252\217\212\221\256\202\265\202\304\202\242\202\351\225\224\221\340\202\314"
    "\220\355\223\254\213@\202\360\203\201\203\223\203e\203i\203\223\203X\202\265\202\304\202\242\202"
    "\351\201B\203W\203\207\203f\203B\202\311\226\247\202\251\202\310\227\366\220S\202\360\225\370"
    "\202\242\202\304\202\242\202\351\224\336\202\315\203W\203\207\203f\203B\202\314\203\214\201[\203"
    "X\216Q\220\355\202\314\230b\202\360\225\267\202\253\201A\212\353\214\257\202\310\203\214\201["
    "\203X\202\251\202\347\203W\203\207\203f\203B\202\314\220g\202\360\216\347\202\353\202\244\202"
    "\306\216\251\225\252\202\340\210\352\217\217\202\311\216Q\220\355\202\267\202\351\202\261\202"
    "\360\216u\212\350\202\265\202\275\201B\202\273\202\265\202\304\201A\211^\227\307\202\255\203O"
    "\203\211\203\223\203v\203\212\202\305\227D\217\237\202\265\202\275\202\306\202\253\202\311\202"
    "\315\201A\203W\203\207\203f\203B\202\311\203v\203\215\203|\201[\203Y\202\265\202\346\202\244\202"
    "\306\215l\202\246\202\304\202\242\202\351\201B"
};
static char bio26[6][2048] = {
"Sex:Male Age:137\nDraq works with Roger Buster, managing a portion of their cargo-shipping busin"
    "ess. He is an absolutely gigantic fan of F-ZERO and has dreamed of entering the circuit himself "
    "since he was small. Roughly one year ago, Draq and Roger came across two F-ZERO machines tagged "
    "with an unknown recipient and no return address. Draq quickly convinced Roger to let them enter "
    "the machines in the last Grand Prix, telling him that they would surely be recognized and the ri"
    "ghtful owners would come forward to claim them. No one claimed the machines, however, and the tw"
    "o partners have decided to try again. Draq hopes to win a Grand Prix himself before the owners c"
    "ome to claim the machines-then he could use the prize money to buy a craft of his own. ",
"",
"",
"",
"",
"\220\253\225\312:\222j \224N\227\356:137\215\316\n\203\215\203W\203\203\201[ \203o\203X\203^\201"
    "[\202\314\216d\216\226\222\207\212\324\202\305\201A\202\242\202\302\202\340\202\315\227A\221\227"
    "\221D\202\314\221\200\217c\202\360\222S\223\226\202\265\202\304\202\242\202\351\201B\201uF-ZERO"
    "\201v\202\314\224M\213\266\223I\203t\203@\203\223\202\305\201A\203T\201[\203L\203b\203g\202\305"
    "\221\226\202\351\202\261\202\306\202\360\222\267\224N\226\262\214\251\202\304\202\242\202\275"
    "\201B\202\273\202\265\202\304\202P\224N\224\274\221O\201A\220\317\202\335\211\327\202\314\222"
    "\206\202\311\216\363\216\346\220l\225s\226\276\202\314\201uF-ZERO\201v\203}\203V\203\223\202Q"
    "\221\344\202\252\202\240\202\301\202\275\201B\202\273\202\261\202\305\201uF-ZERO\201v\203\214"
    "\201[\203X\202\311\216Q\220\355\202\265\202\304\201A\201u\220\317\202\335\211\327\202\314\203}"
    "\203V\203\223\202\252\221\226\202\301\202\304\202\242\202\351\216p\202\360\214\251\202\271\202"
    "\302\202\257\202\352\202\316\201A\216\363\216\346\220l\202\252\226\274\217\346\202\350\217o\202"
    "\304\202\255\202\351\202\311\210\341\202\242\202\310\202\242\201v\202\306\221\212\226_\202\314"
    "\203\215\203W\203\203\201[\202\360\220\340\223\276\202\265\202\304\201A\221O\211\361\224O\212"
    "\350\202\314\203\214\201[\203X\217o\217\352\202\360\211\312\202\275\202\267\201B\202\265\202\251"
    "\202\265\216\363\216\346\220l\202\252\202\334\202\276\214\273\202\352\202\304\202\261\202\310"
    "\202\242\202\314\202\305\201A\215\241\211\361\202\340\203\215\203W\203\203\201[\202\306\213\244"
    "\202\311\201uF-ZERO GX \203O\203\211\203\223\203v\203\212\201v\202\311\216Q\220\355\202\265\202"
    "\275\201B\216\363\216\346\220l\202\252\214\273\202\352\202\351\221O\202\311\203O\203\211\203\223"
    "\203v\203\212\202\305\227D\217\237\202\265\202\304\201A\221\274\220l\202\314\202\340\202\314\202"
    "\305\202\315\202\310\202\255\216\251\225\252\216\251\220g\202\314\201uF-ZERO\201v\203}\203V\203"
    "\223\202\360\216\350\202\311\223\374\202\352\202\346\202\244\202\306\212\346\222\243\202\301\202"
    "\304\202\242\202\351\201B"
};
static char bio27[6][2048] = {
"Sex:Male Age:41\nRoger is a galactic deliveryman famous for his policy of \"No consignment too d"
    "angerous!\" He's set to enter the race again with Draq in machines of unknown ownership. While D"
    "raq is a huge F-ZERO fan, Roger himself isn't too interested in it. For Roger, finding the prope"
    "r owner of the machines so that he can complete his deliveries is the overall goal of the compet"
    "ition. ",
"",
"",
"",
"",
"\220\253\225\312:\222j \224N\227\356:41\215\316\n\226{\220E\202\315\230f\220\257\212\324\211^"
    "\221\227\213\306\216\322\202\305\201A\201u\227\212\202\334\202\352\202\352\202\316\202\307\202"
    "\361\202\310\212\353\214\257\202\310\202\340\202\314\202\340\211^\202\324\201v\202\306\202\242"
    "\202\244\203|\203\212\203V\201[\202\360\216\235\202\301\202\304\202\242\202\351\201B\221O\211"
    "\361\202\311\210\370\202\253\221\261\202\253\201A\221\212\226_\202\314\203h\203\211\203N\202\311"
    "\202\302\202\253\202\240\202\301\202\304\201A\216\363\216\346\220l\225s\226\276\202\314\211\327"
    "\225\250\201uF-ZERO\201v\203}\203V\203\223\202\360\213\354\202\350\201A\203\214\201[\203X\202"
    "\311\216Q\220\355\202\265\202\304\202\242\202\351\201B\221\212\226_\202\314\203h\203\211\203N"
    "\202\315\224M\227\363\202\310\201uF-ZERO\201v\203t\203@\203\223\202\276\202\252\201A\203\215\203"
    "W\203\203\201[\216\251\220g\202\315\201uF-ZERO\201v\202\311\221\316\202\265\202\304\201A\202\240"
    "\202\334\202\350\213\273\226\241\202\252\202\310\202\242\201B\216\251\225\252\202\275\202\277"
    "\202\252\217\346\202\301\202\304\202\242\202\351\201uF-ZERO\201v\203}\203V\203\223\202\314\216"
    "\363\216\346\220l\202\360\221\201\202\255\214\251\202\302\202\257\202\276\202\265\202\304\201A"
    "\221\227\202\350\223\315\202\257\202\351\202\261\202\306\202\360\221\346\210\352\202\311\216v"
    "\202\301\202\304\202\242\202\351\215\252\202\301\202\251\202\347\202\314\211^\202\321\211\256"
    "\202\305\202\240\202\351\201B"
};
static char bio28[6][2048] = {
"Sex:Male Age:55\nDr. Clash is an F-ZERO engineer unable to give up his dream of becoming an F-ZE"
    "RO pilot. He created a special gadget to compensate for his limited athletic abilities and, afte"
    "r spending years of research to customize his F-ZERO machine, finally got to race. ",
"",
"",
"",
"",
"\220\253\225\312:\222j \224N\227\356:55\215\316\n\202\340\202\306\202\340\202\306\202\315\201uF-"
    "ZERO\201v\203}\203V\203\223\202\314\203G\203\223\203W\203j\203A\202\276\202\301\202\275\202\252"
    "\201A\202\342\202\315\202\350\225\\\225\221\221\344\202\311\227\247\202\304\202\351\203p\203C"
    "\203\215\203b\203g\202\326\202\314\226\262\202\360\216\314\202\304\202\347\202\352\202\270\216Q"
    "\220\355\202\265\202\275\201B\216\251\202\347\212J\224\255\202\265\202\275\221\200\217c\225\342"
    "\217\225\213\357\202\305\201A\211^\223\256\225s\221\253\202\314\223\367\221\314\202\360\203t\203"
    "H\203\215\201[\202\265\202\304\202\242\202\351\201B\202\273\202\265\202\304\222\267\224N\201A"
    "\203G\203\223\203W\203j\203A\202\360\202\265\202\304\224|\202\301\202\275\213Z\217p\202\360\221S"
    "\202\304\220\267\202\350\215\236\202\361\202\276\212\256\221S\203I\203\212\203W\203i\203\213\202"
    "\314\216\251\216\345\220\335\214v\203}\203V\203\223\202\311\217\346\202\350\215\236\202\335\201A"
    "\227D\217\237\202\360\221_\202\244\201B"
};
static char bio29[6][2048] = {
"Sex:Male Age:Unknown\nBlack Shadow is a cold-blooded king of evil feared by all. However, Captai"
    "n Falcon has seen much success capturing his foot soldiers, and Black Shadow wants nothing more "
    "than to see the end of this meddling bounty hunter, preferably in front of millions of fans. ",
"",
"",
"",
"",
"\220\253\225\312:\222j \224N\227\356:\225s\226\276\n\225\300\212O\202\352\202\275\227\342\215"
    "\223\202\263\202\306\216c\224E\202\263\202\360\216\235\202\277\201A\221S\211F\222\210\202\305"
    "\215\305\202\340\213\260\202\352\202\347\202\352\202\304\202\242\202\351\210\253\202\314\222\351"
    "\211\244\201B\216\251\225\252\202\314\227L\224\\\202\310\216\350\211\272\202\360\217\334\213\340"
    "\211\322\202\254\202\305\202\240\202\351\203L\203\203\203v\203e\203\223 \203t\203@\203\213\203R"
    "\203\223\202\311\211\275\220l\202\340\225\337\202\334\202\246\202\347\202\352\202\304\201A\210"
    "\253\202\314\214v\211\346\202\360\202\261\202\306\202\262\202\306\202\255\216\327\226\202\202"
    "\263\202\352\202\304\202\242\202\351\201B\202\273\202\314\202\275\202\337\201A\203L\203\203\203v"
    "\203e\203\223 \203t\203@\203\213\203R\203\223\202\360\226\225\216E\202\265\202\346\202\244\202"
    "\306\215l\202\246\202\304\202\242\202\351\201B\211\275\220\347\211\255\202\340\202\314\220l\201X"
    "\202\314\226\332\202\314\221O\202\305\203L\203\203\203v\203e\203\223 \203t\203@\203\213\203R\203"
    "\223\202\360\214\214\215\325\202\350\202\311\217\343\202\260\202\351\202\275\202\337\202\311\201"
    "uF-ZERO X \203O\203\211\203\223\203v\203\212\201v\202\311\216Q\220\355\202\265\202\304\202\253"
    "\202\275\202\314\202\276\202\252\201A\221O\211\361\202\314\203O\203\211\203\223\203v\203\212\202"
    "\305\202\315\213t\202\311\203R\203e\203\223\203p\203\223\202\311\202\342\202\347\202\352\202\304"
    "\202\265\202\334\202\242\201A\202\265\202\251\202\340\227D\217\237\202\334\202\305\202\263\202"
    "\352\202\304\202\265\202\334\202\244\202\306\202\242\202\244\216\270\221\324\202\360\211\211\202"
    "\266\202\304\202\265\202\334\202\301\202\275\201B\215\241\211\361\202\315\225\234\217Q\202\314"
    "\211\212\202\311\224R\202\246\201A\202\307\202\361\202\310\202\261\202\306\202\360\202\265\202"
    "\304\202\305\202\340\203L\203\203\203v\203e\203\223 \203t\203@\203\213\203R\203\223\202\360\223|"
    "\202\265\201A\227D\217\237\202\265\202\346\202\244\202\306\215l\202\246\202\304\202\242\202\351"
    "\201B"
};
static char bio30[6][2048] = {
"Sex:Male Age:Unknown\nThis mysterious pilot makes even Black Shadow, the evil emperor, shudder w"
    "ith fear. Since the huge accident four years ago, several F-ZERO pilots have turned up missing: "
    "in all of the missing-persons investigations conducted by the Space Police, Deathborn was the pr"
    "imary suspect. Deathborn has died three times, but each time was brought back to life by exchang"
    "ing his real body parts for mechanical ones. Through these procedures, he has become essentially"
    " immortal. A device installed within his body allows him to travel freely through space, making "
    "it possible for him to mysteriously appear anywhere at any time. He banishes those he dislikes t"
    "o the outer limits of space where they become drifting vagabonds for all eternity. Deathborn is "
    "plotting to take over the universe. His plan is to obtain the ultimate power that would allow hi"
    "m to determine life and death on every star as he sees fit. ",
"",
"",
"",
"",
"\220\253\225\312:\222j \224N\227\356:\225s\226\276\n\210\253\202\314\222\351\211\244\203u\203"
    "\211\203b\203N \203V\203\203\203h\201[\202\340\213\260\202\352\202\250\202\314\202\314\202\255"
    "\223\344\202\314\203p\203C\203\215\203b\203g\201B\202S\224N\221O\202\314\221\345\216\226\214\314"
    "\210\310\215~\201A\201uF-ZERO\201v\203p\203C\203\215\203b\203g\220\224\226\274\202\252\215s\225"
    "\373\225s\226\276\202\311\202\310\202\351\202\306\202\242\202\244\216\226\214\217\202\252\224"
    "\255\220\266\202\265\202\304\202\250\202\350\201A\202\273\202\314\227e\213^\216\322\202\306\202"
    "\265\202\304\216\236\213\363\214x\216@\202\314\221{\215\270\220\374\217\343\202\311\225\202\202"
    "\251\202\321\217\343\202\252\202\301\202\275\201B\211\337\213\216\202\311\202R\223x\216\200\202"
    "\361\202\276\214o\214\261\202\252\202\240\202\351\202\252\201A\202\273\202\314\223x\202\311\223"
    "\367\221\314\202\360\213@\212B\202\314\203p\201[\203c\202\306\214\360\212\267\202\265\202\304"
    "\202\242\202\253\201A\202\302\202\242\202\311\225s\216\200\220g\202\314\221\314\202\360\216\350"
    "\202\311\223\374\202\352\202\275\202\306\202\242\202\244\201B\216\236\213\363\202\360\216\251"
    "\227R\202\311\210\332\223\256\202\305\202\253\202\351\221\225\222u\202\360\223\340\221\240\202"
    "\265\202\304\202\250\202\350\201A\202\307\202\261\202\311\202\305\202\340\220_\217o\213S\226v"
    "\202\305\214\273\202\352\202\351\201B\202\334\202\275\201A\213C\202\311\223\374\202\347\202\310"
    "\202\242\223z\202\315\216\236\213\363\202\314\211\312\202\304\202\311\221\227\202\350\215\236"
    "\202\335\201A\211i\211\223\202\311\234f\234r\202\246\202\351\225\372\230Q\216\322\202\311\202"
    "\265\202\304\202\265\202\334\202\244\201B\211F\222\210\220\252\225\236\202\360\202\340\202\255"
    "\202\353\202\335\201A\220\257\201X\202\314\220\266\216\200\202\360\202\340\216\251\225\252\202"
    "\314\216v\202\244\202\252\202\334\202\334\202\311\202\305\202\253\202\351\213\206\213\311\202"
    "\314\227\315\202\360\216\350\202\311\223\374\202\352\202\346\202\244\202\306\202\265\202\304\202"
    "\242\202\351\201B"
};
static char bio31[6][2048] = {
"Sex:Male Age:65\nDon Genie is the famous mogul head of the universal traders. He has been arrest"
    "ed countless times for secretly trading in energy resources and weapons. Each time he's arrested"
    ", he's forced to pay a small fortune in bail to get himself free. At this time, it's unknown whe"
    "ther Don is participating in the F-ZERO races because he wants to publicize his trading company "
    "or whether it's just for fun. One thing is for sure, though: it must be related to some sinister"
    " gambling ploy he's put together. It's also rumored that Don Genie has some connection with Blac"
    "k Shadow, the emperor of evil. ",
"",
"",
"",
"",
"\220\253\225\312:\222j \224N\227\356:65\215\316\n\211F\222\210\217\244\220l\202\314\216\361\227"
    "\314\202\306\202\265\202\304\227L\226\274\202\310\220l\225\250\201B\203G\203l\203\213\203M\201["
    "\216\221\214\271\202\342\225\272\212\355\202\310\202\307\202\314\221\345\227\312\226\247\224\204"
    "\202\311\202\346\202\350\201A\211\275\223x\202\340\221\337\225\337\202\263\202\352\202\304\202"
    "\253\202\275\202\252\201A\202\273\202\314\223s\223x\201A\215\202\212z\202\314\225\333\216\337"
    "\213\340\202\360\216x\225\245\202\244\202\261\202\306\202\305\221\246\216\337\225\372\202\306"
    "\202\310\202\301\202\304\202\242\202\351\201B\210\253\202\314\222\351\211\244\203u\203\211\203b"
    "\203N \203V\203\203\203h\201[\202\306\202\340\212\326\202\355\202\350\202\252\202\240\202\351"
    "\202\347\202\265\202\242\201B\202\242\202\334\202\314\202\306\202\261\202\353\203\214\201[\203X"
    "\216Q\211\301\202\314\227\235\227R\202\315\201A\214o\211c\202\267\202\351\226f\210\325\217\244"
    "\216\320\202\314\220\351\223`\202\314\202\275\202\337\202\251\201A\222P\202\310\202\351\223\271"
    "\212y\202\310\202\314\202\251\221S\202\255\225s\226\276\202\311\202\310\202\301\202\304\202\242"
    "\202\351\202\252\201A\224\336\202\314\215s\202\255\202\306\202\261\202\353\225K\202\270\201u\202"
    "\250\213\340\226\327\202\257\201v\202\311\227\215\202\336\210\253\215I\202\335\202\252\215s\202"
    "\355\202\352\202\351\202\261\202\306\202\315\212\324\210\341\202\242\202\310\202\242\201B"
};
static char bio32[6][2048] = {
"Sex:Male Age:8\nDigi-boy's real name is Terry Getter, and he's a young genius currently attendin"
    "g Einstein Academy. While he's still just a kid, he's been dubbed Digi-boy because there's no di"
    "gital device he can't deftly use-he's even invented many of his own. He's also analyzed every pa"
    "st F-ZERO race and has subsequently devised a perfect equation to work with his self-built machi"
    "ne so that he can win the next race. In his dictionary, there is no such word as luck. ",
"",
"",
"",
"",
"\220\253\225\312:\222j \224N\227\356:8\215\316\n\226{\226\274\203e\203\212\201[ \203Q\203b\203^"
    "\201[\201B\203A\203C\203\223\203V\203\205\203^\203C\203\223\201E\203A\203J\203f\203~\201[\215"
    "\335\212w\222\206\202\314\222\264\223V\215\313\217\255\224N\202\305\202\240\202\350\201A\222n"
    "\213\205\220l\202\314\222\206\202\305\215\305\202\340\215\202\202\242\222m\224\\\216w\220\224"
    "\202\314\216\235\202\277\216\345\202\306\203E\203\217\203T\202\263\202\352\202\304\202\242\202"
    "\351\201B\202\334\202\276\216q\213\237\202\305\202\315\202\240\202\351\202\252\201A\202\240\202"
    "\347\202\344\202\351\203f\203W\203^\203\213\213@\212\355\202\360\216g\202\242\202\261\202\310"
    "\202\265\201A\202\242\202\353\202\242\202\353\202\310\224\255\226\276\202\360\202\265\202\304"
    "\202\242\202\351\202\261\202\306\202\251\202\347\201A\201u\203f\203W \203{\201[\203C\201v\202"
    "\306\214\304\202\316\202\352\202\351\202\346\202\244\202\311\202\310\202\301\202\275\201B\211"
    "\337\213\216\202\314\203\214\201[\203X\223W\212J\202\360\221S\202\304\225\252\220\315\202\265"
    "\202\304\201A\216\251\225\252\202\252\227D\217\237\202\267\202\351\202\346\202\244\202\311\212"
    "\256\340\370\202\311\203V\203~\203\205\203\214\201[\203g\202\263\202\352\202\275\217\237\227\230"
    "\202\314\225\373\222\366\216\256\202\305\201A\216\251\225\252\202\305\220\335\214v\220\247\215"
    "\354\202\265\202\275\201uF-ZERO\201v\203}\203V\203\223\202\305\201A\203O\203\211\203\223\203v"
    "\203\212\202\311\222\247\202\361\202\305\202\242\202\351\201B\224\336\202\314\216\253\217\221"
    "\202\311\202\315\201u\217\237\225\211\202\315\216\236\202\314\211^\201v\202\306\202\242\202\244"
    "\214\276\227t\202\315\202\310\202\242\201B"
};
static char bio33[6][2048] = {
"Sex:Male/Female/Male Age:64\nThese triplets come from the planet Shinar. The average lifespan of"
    " the beings on Shinar is 200 years, extremely long compared to that of earthlings. However, even"
    " after reaching adulthood, they remain quite small. Using telepathy, they don't need to speak to"
    " communicate. Dai, San, and Gen have incredible teamwork skills and an amazing ability to operat"
    "e their machine as one. Dai takes care of handling, San handles navigation, and Gen handles acce"
    "leration and braking. ",
"",
"",
"",
"",
"\220\253\225\312:\222j\201E\217\227\201E\222j \224N\227\356:64\215\316\n\203`\203\203\203C\203i"
    "\203\213\220\257\202\314\216O\202\302\216q\201B\224\336\202\347\201u\203`\203\203\203C\203i\203"
    "\213\220\257\220l\201v\202\315\201A\225\275\213\317\216\365\226\275\202\315200\215\313\202\306"
    "\222n\213\205\220l\202\306\224\344\202\327\202\351\202\306\222\267\220\266\202\253\202\276\202"
    "\252\201A\221\345\220l\202\311\202\310\202\301\202\304\202\340\224\361\217\355\202\311\217\254"
    "\225\277\202\310\221\314\214^\202\305\202\251\202\355\202\242\202\347\202\265\202\242\201B\203e"
    "\203\214\203p\203V\201[\202\360\216g\202\242\201A\202\250\214\335\202\242\202\311\230b\202\263"
    "\202\310\202\255\202\304\202\340\210\323\216u\202\314\221a\222\312\202\252\202\305\202\253\201A"
    "\203`\201[\203\200\203\217\201[\203N\202\315\224\262\214Q\202\305\202\240\202\350\201A\202\306"
    "\202\304\202\340\202R\220l\202\252\225\252\222S\215\354\213\306\202\305\221\200\215\354\202\265"
    "\202\304\202\242\202\351\202\306\202\315\216v\202\246\202\310\202\242\203h\203\211\203C\203r\203"
    "\223\203O\203e\203N\203j\203b\203N\202\360\214\251\202\271\202\351\201B\203_\203C\202\315\203n"
    "\203\223\203h\203\212\203\223\203O\201A\203T\203\223\202\315\203i\203r\203Q\201[\203V\203\207"
    "\203\223\202\306\203u\201[\203X\203g\201A\203Q\203\223\202\315\203A\203N\203Z\203\213\202\306"
    "\203u\203\214\201[\203L\202\360\202\273\202\352\202\274\202\352\222S\223\226\202\265\202\304\202"
    "\242\202\351\201B"
};
static char bio34[6][2048] = {
"Sex:Male Age:Unknown\nSpade is a circus performer and an accomplished magician. He has decided t"
    "o take up racing in order to win enough money to rescue the circus from its financial difficulti"
    "es. His racing techniques are risky and sometimes amazing, but he's quite fickle and will someti"
    "mes drop out of a race suddenly or not run it seriously. As a result, his overall record isn't t"
    "hat great. Nobody, not even his friends at the circus, have seen the face behind Spade's mask. ",
"",
"",
"",
"",
"\220\253\225\312:\222j \224N\227\356:\225s\226\276\n\203T\201[\203J\203X\222c\202\305\216\350"
    "\225i\202\360\224\342\230I\202\265\202\304\202\242\202\351\212\357\217p\216t\201B\214o\211c\215"
    "\242\223\357\202\311\202\240\202\351\203T\201[\203J\203X\222c\202\360\227\247\202\304\222\274"
    "\202\267\216\221\213\340\217W\202\337\202\314\202\275\202\337\202\311\216Q\220\355\202\265\202"
    "\275\202\347\202\265\202\242\201B\221\226\215s\203e\203N\203j\203b\203N\202\315\203g\203\212\203"
    "b\203L\201[\202\305\220\246\202\334\202\266\202\242\202\340\202\314\202\360\212\264\202\266\202"
    "\351\202\252\201A\226{\220l\202\252\213C\202\334\202\256\202\352\202\310\220\253\212i\202\314"
    "\202\275\202\337\201A\223r\222\206\202\305\216\216\215\207\202\360\225\372\212\374\202\265\202"
    "\304\226{\213C\202\305\221\226\202\347\202\310\202\242\202\306\202\253\202\252\202\240\202\351"
    "\202\275\202\337\201A\222\312\216Z\220\254\220\321\202\315\210\253\202\242\201B\202\334\202\275"
    "\201A\203}\203X\203N\202\311\225\357\202\334\202\352\202\275\202\273\202\314\221f\212\347\202"
    "\311\202\302\202\242\202\304\202\315\201A\203T\201[\203J\203X\222c\202\314\222\207\212\324\202"
    "\275\202\277\202\340\212\334\202\337\202\304\222N\202\340\222m\202\347\202\310\202\242\201B"
};
static char bio35[6][2048] = {
"Sex:Male Age:10\nDaigoroh is the only son of Samurai Goroh. He's so bad that even his father can"
    "'t keep him under control. Daigoroh is a master swordsman and loves to run riot with his sword w"
    "hipping through the air. He has immense respect for his father and will boast about him regardin"
    "g any subject. He hopes to earn the praise of his father by defeating Captain Falcon, his father"
    "'s biggest enemy. As a pilot, he has more aptitude and potential than his father, and many are e"
    "agerly waiting to see what kind of pilot he grows up to be. ",
"",
"",
"",
"",
"\220\253\225\312:\222j \224N\227\356:10\215\316\n\203T\203\200\203\211\203C \203S\203\215\201["
    "\202\314\202\320\202\306\202\350\221\247\216q\202\276\202\252\201A\225\203\220e\202\305\202\240"
    "\202\351\203S\203\215\201[\202\311\202\340\216\350\202\252\225\211\202\246\202\310\202\242\202"
    "\331\202\307\202\314\210\253\203K\203L\202\305\202\240\202\351\201B\214\225\217p\202\252\223\276"
    "\210\323\202\305\201A\223\201\202\360\220U\202\301\202\304\226\\\202\352\211\361\202\351\201B"
    "\225\203\220e\202\360\202\306\202\304\202\340\221\270\214h\202\265\202\304\202\250\202\350\201A"
    "\211\275\202\251\202\311\202\302\202\257\202\304\225\203\220e\202\314\216\251\226\235\230b\202"
    "\360\202\267\202\351\201B\225\203\220e\202\314\217h\223G\202\305\202\240\202\351\203L\203\203"
    "\203v\203e\203\223 \203t\203@\203\213\203R\203\223\202\360\202\242\202\302\202\251\216\251\225"
    "\252\202\305\223|\202\265\202\304\201A\225\203\220e\202\311\202\331\202\337\202\304\202\340\202"
    "\347\202\250\202\244\202\306\216v\202\301\202\304\202\242\202\351\201B\201uF-ZERO\201v\203p\203C"
    "\203\215\203b\203g\202\306\202\265\202\304\202\314\221f\216\277\202\315\225\203\220e\202\346\202"
    "\350\202\340\215\202\202\273\202\244\202\305\201A\215\241\214\343\202\252\212y\202\265\202\335"
    "\202\310\221\266\215\335\202\305\202\240\202\351\201B"
};
static char bio36[6][2048] = {
"Sex:Female Age:16\nPrincia Ramode is the princess of the Desert Kingdom on the Planet Magica, a "
    "society with highly advanced scientific knowledge. Her characteristic curiosity often leads her "
    "into mischief and often gets her into dangerous predicaments. In order to increase her wisdom an"
    "d life experience before becoming queen, she secretly ran off with her servants on an adventure "
    "to a host of other planets. When she arrived on Earth, she happened to catch a glimpse of an F-Z"
    "ERO Grand Prix and whimsically decided that she, too, wanted to race. Knowing that no amount of "
    "persuasion will budge her once she sets her mind on something, her servants were left with no ch"
    "oice but to prepare a machine that fully utilized the scientific technology of Magica. ",
"",
"",
"",
"",
"\220\253\225\312:\217\227 \224N\227\356:16\215\316\n\211\310\212w\202\252\224\361\217\355\202"
    "\311\224\255\223W\202\265\202\304\202\242\202\351\203}\203W\203J\201[\203\213\220\257\202\314"
    "\203f\203U\201[\203g\211\244\215\221\202\314\202\250\225P\202\263\202\334\202\276\202\252\201A"
    "\216\235\202\277\221O\202\314\215D\212\357\220S\202\252\215\320\202\242\202\265\202\304\201A\202"
    "\242\202\302\202\340\212\353\214\257\202\310\226\332\202\311\221\230\213\366\202\267\202\351\201"
    "B\214\273\215\335\201A\211\244\217\227\202\306\202\310\202\351\221O\202\311\202\242\202\353\202"
    "\242\202\353\202\310\222m\216\257\202\342\221\314\214\261\202\360\223\276\202\351\202\275\202"
    "\337\202\311\201A\211\306\227\210\202\306\213\244\202\311\202\250\224E\202\321\202\305\217\224"
    "\215\221\201i\220\257\201j\226\237\227V\202\314\227\267\202\311\217o\202\304\202\242\202\351\201"
    "B\202\265\202\251\202\265\222n\213\205\202\311\227\247\202\277\212\361\202\301\202\275\215\333"
    "\201A\201uF-ZERO\203O\203\211\203\223\203v\203\212\201v\202\360\202\262\212\317\227\227\202\311"
    "\202\310\202\350\201A\216\251\202\347\203\214\201[\203X\202\311\217o\217\352\202\265\202\275\202"
    "\242\202\306\202\355\202\252\202\334\202\334\202\360\214\276\202\242\217o\202\265\202\275\201B"
    "\202\355\202\252\202\334\202\334\202\360\214\276\202\242\217o\202\265\202\275\202\347\203e\203R"
    "\202\305\202\340\223\256\202\251\202\310\202\242\220\253\212i\202\305\202\240\202\351\202\261"
    "\202\306\202\360\217n\222m\202\265\202\304\202\242\202\351\211\306\227\210\202\275\202\277\202"
    "\315\201A\216d\225\373\202\310\202\255\203}\203W\203J\201[\203\213\220\257\202\314\211\310\212w"
    "\213Z\217p\202\314\220\210\202\360\214\213\217W\202\265\202\275\201uF-ZERO\201v\203}\203V\203"
    "\223\202\360\227p\210\323\202\265\202\275\202\314\202\276\202\301\202\275\201B"
};
static char bio37[6][2048] = {
"Sex:Female Age:14\nLily is affiliated with the reserves of the Galactic Space Forces and has rec"
    "eived extensive warfare training since shortly after she was born. She has always received excel"
    "lent marks in her training classes and has even participated in recent skirmishes as emergency s"
    "upport. While she sometimes displays the air of a naive little girl, she strictly obeys every co"
    "mmand of her superior officers and aims to execute all of her responsibilities perfectly, regard"
    "less of their nature. Lily has entered the F-ZERO competition simply as part of her training. Sh"
    "e hopes to polish her snap decision-making skills under pressure. ",
"",
"",
"",
"",
"\220\253\225\312:\217\227 \224N\227\356:14\215\316\n\213\342\211\315\211F\222\210\230A\226M\214R"
    "\202\314\227\\\224\365\225\224\221\340\202\311\217\212\221\256\202\265\202\304\202\250\202\350"
    "\201A\220\266\202\334\202\352\202\275\202\306\202\253\202\251\202\347\211\337\215\223\202\310"
    "\220\355\223\254\214P\227\373\202\360\216\363\202\257\202\304\202\242\202\351\201B\214P\227\373"
    "\216\236\202\314\220\254\220\321\202\315\224\361\217\355\202\311\227D\217G\202\305\201A\215\305"
    "\213\337\202\315\213\331\213}\216\236\202\314\203T\203|\201[\203g\202\306\202\265\202\304\216"
    "\300\220\355\202\311\202\340\216Q\211\301\202\265\202\304\202\242\202\351\201B\216\236\220\334"
    "\201A\223V\220^\340\243\226\237\202\310\217\255\217\227\202\347\202\265\202\242\210\352\226\312"
    "\202\360\214\251\202\271\202\351\202\306\202\253\202\340\202\240\202\351\202\252\201A\216i\227"
    "\337\212\257\202\251\202\347\202\314\226\275\227\337\202\311\202\315\220\342\221\316\225\236\217"
    "]\202\265\201A\221P\210\253\202\314\213\346\225\312\202\310\202\255\224C\226\261\202\314\220\213"
    "\215s\202\314\202\335\202\360\226\332\225W\202\311\202\265\202\304\202\242\202\351\201B\201uF-ZE"
    "RO\201v\216Q\220\355\202\315\217u\216\236\202\314\224\273\222f\224\\\227\315\202\360\226\201\202"
    "\253\217\343\202\260\202\351\202\275\202\337\202\314\214\265\202\265\202\242\214P\227\373\202"
    "\314\210\352\212\302\202\306\202\265\202\304\215s\202\355\202\352\202\304\202\242\202\351\201B"
};
static char bio38[6][2048] = {
"Sex:Male Age:35\nPJ works as a cabbie for Galaxy Cab, a company whose taxis travel from planet t"
    "o planet all over the universe. As the biggest earner at Galaxy Cab, he demanded an increase in "
    "wages, which resulted in a fight with the owner of the company and wound up earning him a tempor"
    "ary suspension. PJ then saw an article about the F-ZERO races, and it changed his life. He took "
    "all of his savings and transformed his taxi into an F-ZERO machine. Can he really take the drivi"
    "ng skills that he forged as a taxi driver and use them to win the Grand Prix\077 ",
"",
"",
"",
"",
"\220\253\225\312:\222j \224N\227\356:35\215\316\n\221S\211F\222\210\202\360\202\334\202\275\202"
    "\311\202\251\202\257\202\304\211^\211c\202\265\202\304\202\242\202\351\230f\220\257\212\324\203^"
    "\203N\203V\201[\211\357\216\320\201u\203M\203\203\203\211\203N\203V\201[\201E\203L\203\203\203u"
    "\201v\217\212\221\256\202\314\203^\203N\203V\201[\203h\203\211\203C\203o\201[\201B\201u\203M\203"
    "\203\203\211\203N\203V\201[\201E\203L\203\203\203u\201v\202\311\202\250\202\242\202\304\210\352"
    "\224\324\202\314\211\322\202\254\223\252\202\276\202\301\202\275\224\336\202\315\213\213\227^"
    "\203A\203b\203v\202\360\227v\213\201\202\265\202\304\201A\216\320\222\267\202\306\203P\203\223"
    "\203J\202\360\202\265\202\304\202\265\202\334\202\242\201A\202\265\202\316\202\347\202\255\202"
    "\314\212\324\202\276\202\252\213\336\220T\217\210\225\252\202\360\213\362\202\347\202\301\202"
    "\304\202\265\202\334\202\301\202\275\201B\202\273\202\361\202\310\222\206\201A\202\323\202\306"
    "\226\332\202\311\202\265\202\275\201uF-ZERO\201v\203\214\201[\203X\202\314\213L\216\226\202\311"
    "\202\346\202\301\202\304\201A\224\336\202\314\220l\220\266\202\315\221\345\202\253\202\255\225"
    "\317\202\355\202\351\201B\221S\215\340\216Y\202\360\202\302\202\254\215\236\202\361\202\305\201A"
    "\203^\203N\203V\201[\202\360\201uF-ZERO\201v\203}\203V\203\223\202\311\211\374\221\242\202\265"
    "\202\275\201B\211\312\202\275\202\265\202\304\216d\216\226\202\305\222b\202\246\202\275\203n\203"
    "\223\203h\203\213\202\263\202\316\202\253\202\315\201A\203\214\201[\203X\202\305\202\340\222\312"
    "\227p\202\267\202\351\202\314\202\305\202\240\202\353\202\244\202\251!\077"
};
static char bio39[6][2048] = {
"Sex:Unknown Age:Unknown\nQQQ is a junk robot that was found buried in a scrap pile in a galactic"
    " waste-management facility. It's still unclear why it was discarded there, but it was coincident"
    "ally picked from the heap and repaired by a very able space-police detective named Phoenix and q"
    "uickly became his partner. For a robot, QQQ\201fs construction is quite obsolete, but its artifi"
    "cial intelligence is still considered cutting-edge for any age. QQQ is tortured by the knowledge"
    " that some very important data lies somewhere in its AI programming. Since the robot was damaged"
    " when it was thrown away, its memory cannot currently access it. The truth of the mystery data i"
    "s this: QQQ was brought from the future by Phoenix and has the necessary navigation hardware nee"
    "ded to traverse time. However, if its AI is not repaired (thereby restoring its memory), it will"
    " never be able to return to the future. ",
"",
"",
"",
"",
"\220\253\225\312:\225s\226\276 \224N\227\356:\225s\226\276\n\211F\222\210\203S\203~\217\210\227"
    "\235\217\352\202\311\220\317\202\334\202\352\202\275\203X\203N\203\211\203b\203v\202\314\222\206"
    "\202\311\226\204\202\340\202\352\202\304\202\242\202\275\203|\203\223\203R\203c\203\215\203{\203"
    "b\203g\201B\202\310\202\272\202\273\202\361\202\310\217\352\217\212\202\311\216\314\202\304\202"
    "\347\202\352\202\304\202\242\202\275\202\314\202\251\202\315\225s\226\276\202\276\202\252\201A"
    "\213\364\221R\202\311\202\340\216\236\213\363\214x\216@\202\314\225q\230r\214Y\216\226\203t\203F"
    "\203j\203b\203N\203X\202\311\217E\202\355\202\352\217C\227\235\202\263\202\352\202\304\201A\224"
    "\336\202\314\221\212\226_\202\311\202\310\202\301\202\275\202\306\202\242\202\244\201B\203\215"
    "\203{\203b\203g\202\306\202\265\202\304\202\314\215\\\221\242\202\315\202\251\202\310\202\350"
    "\202\314\213\214\216\256\202\276\202\252\201A\223\213\215\332\202\263\202\352\202\304\202\242"
    "\202\351\220l\215H\223\252\224]\202\276\202\257\202\315\211\275\220\242\221\343\202\340\220\346"
    "\202\314\203e\203N\203m\203\215\203W\201[\202\360\216g\202\301\202\275\215\202\220\253\224\\\202"
    "\310\202\340\202\314\202\347\202\265\202\242\201B\202\273\202\314\220l\215H\223\252\224]\202\311"
    "\202\315\211\275\202\251\217d\227v\202\310\203f\201[\203^\202\252\213L\230^\202\263\202\352\202"
    "\304\202\242\202\351\202\347\202\265\202\242\202\314\202\276\202\252\201A\216\314\202\304\202"
    "\347\202\352\202\275\202\306\202\253\202\314\217\325\214\202\202\305\214\314\217\341\202\265\202"
    "\304\202\265\202\334\202\242\201A\213L\211\257\221r\216\270\217\363\221\324\202\311\212\327\202"
    "\301\202\304\202\242\202\351\201B\201i\216\300\202\315\203L\203\205\201[\203X\203\212\201[\202"
    "\315\203t\203F\203j\203b\203N\203X\202\252\226\242\227\210\202\251\202\347\230A\202\352\202\304"
    "\202\253\202\275\203\215\203{\203b\203g\202\305\201A\202\263\202\347\202\311\203^\203C\203\200"
    "\203g\203\211\203x\203\213\202\267\202\351\202\275\202\337\202\311\225K\227v\202\310\203i\203r"
    "\203Q\201[\203^\201[\203\201\203J\202\305\202\340\202\240\202\351\202\314\202\276\202\252\201A"
    "\220l\215H\223\252\224]\202\252\216\241\202\301\202\304\213L\211\257\202\252\221h\202\347\202"
    "\310\202\242\202\306\201A\226\242\227\210\202\311\202\340\202\307\202\351\202\261\202\306\202"
    "\252\202\305\202\253\202\310\202\242\202\314\202\276\201B\201j"
};
static char bio40[6][2048] = {
"Sex:Male Age:26\nPhoenix is a time traveler who has come back in time from the future. His role "
    "is that of a space detective dispatched to protect the natural progression of time and history. "
    "He came to this era after receiving information that an event would occur in this next F-ZERO Gr"
    "and Prix that would change the history of the entire universe. He's now busy running around in h"
    "is beloved time machine, the Rainbow Phoenix, trying to stop this event before it occurs. ",
"",
"",
"",
"",
"\220\253\225\312:\222j \224N\227\356:26\215\316\n\203t\203F\203j\203b\203N\203X\202\315\226\242"
    "\227\210\202\314\220\242\212E\202\251\202\347\211\337\213\216\202\311\202\342\202\301\202\304"
    "\202\253\202\275\203^\203C\203\200\203g\203\211\203x\203\211\201[\202\305\202\240\202\350\201A"
    "\220\263\202\265\202\242\227\360\216j\202\314\227\254\202\352\202\360\216\347\202\351\202\275"
    "\202\337\202\311\224h\214\255\202\263\202\352\202\275\216\236\213\363\214x\216@\202\314\225q\230"
    "r\214Y\216\226\202\310\202\314\202\305\202\240\202\351\201B\215\241\211\361\215s\202\355\202\352"
    "\202\351\201uF-ZERO GX \203O\203\211\203\223\203v\203\212\201v\202\305\201A\211F\222\210\221S"
    "\221\314\202\314\227\360\216j\202\252\225\317\202\355\202\301\202\304\202\265\202\334\202\244"
    "\221\345\216\226\214\217\202\252\213N\202\261\202\351\202\306\202\242\202\244\217\356\225\361"
    "\202\360\223\374\216\350\202\265\202\304\201A\202\261\202\314\216\236\221\343\202\311\202\342"
    "\202\301\202\304\202\253\202\275\202\314\202\276\201B\203^\203C\203\200\203}\203V\203\223\202"
    "\305\202\340\202\240\202\351\210\244\213@\201u\203\214\203C\203\223\203{\201[\203t\203F\203j\203"
    "b\203N\203X\201v\202\360\213\354\202\350\201A\221\345\216\226\214\217\202\360\226\242\221R\202"
    "\311\226h\202\262\202\244\202\306\226z\221\226\202\267\202\351\201B"
};
static char machine00[2][6][64] = {
{
"CY96-Z1\201~1",
"",
"",
"",
"",
"CY96-Z1\201~1"
},
{
"Cyber Stick, Inc.",
"",
"",
"",
"",
"\203T\203C\203o\203X\203e\203B\203b\203N\216\320"
}
};
static char machine01[2][6][64] = {
{
"FGS-E055S\201~4",
"",
"",
"",
"",
"FGS-E055S\201~4"
},
{
"Galactic Space Federation / Warplane Research Department",
"",
"",
"",
"",
"\213\342\211\315\211F\222\210\230A\226M\201@\214R\227p\213@\214\244\213\206\212J\224\255\225\224"
    "\221\340"
}
};
static char machine02[2][6][64] = {
{
"GF-2614\201~4",
"",
"",
"",
"",
"GF-2614\201~4"
},
{
"Kevin Stewart",
"",
"",
"",
"",
"\203P\203r\203\223\201@\203X\203`\203\205\203\217\201[\203g"
}
};
static char machine03[2][6][64] = {
{
"RF-2E-SD\201~2",
"",
"",
"",
"",
"RF-2E-SD\201~2"
},
{
"F-ZERO Pilot Training School - Machine Design Committee",
"",
"",
"",
"",
"F-ZERO\203p\203C\203\215\203b\203g\227{\220\254\217\212\201@\203}\203V\203\223\220\247\215\354"
    "\216\272"
}
};
static char machine04[2][6][64] = {
{
"RS-5060\201~2",
"",
"",
"",
"",
"RS-5060\201~2"
},
{
"Toraemon Echigoya",
"",
"",
"",
"",
"\203g\203\211\203G\203\202\203\223\201@\203G\203`\203S\203\204"
}
};
static char machine05[2][6][64] = {
{
"ES8302\201~3",
"",
"",
"",
"",
"ES8302\201~3"
},
{
"General Repeat",
"",
"",
"",
"",
"\203T\201[\203W\203F\203\223\203g\201@\203\212\203s\203g"
}
};
static char machine06[2][6][64] = {
{
"BF2003\201~4",
"",
"",
"",
"",
"BF2003\201~4"
},
{
"Unknown",
"",
"",
"",
"",
"\225s\226\276"
}
};
static char machine07[2][6][64] = {
{
"OCT-108\201~2\201{ASHI-24\201~2",
"",
"",
"",
"",
"OCT-108\201~2\201{ASHI-24\201~2"
},
{
"Kurosuminov Universal Shipbuilders",
"",
"",
"",
"",
"\203N\203\215\203X\203~\203m\203t\211F\222\210\221\242\221D"
}
};
static char machine08[2][6][64] = {
{
"EAD152\201~2",
"",
"",
"",
"",
"EAD152\201~2"
},
{
"Shiggs Mapone",
"",
"",
"",
"",
"\203V\201[\203Q\203\213\201@\203L\203\205\201[\203|\203\223"
}
};
static char machine09[2][6][64] = {
{
"FGS-C024M\201~2",
"",
"",
"",
"",
"FGS-C024M\201~2"
},
{
"Space Dynamics, Inc.",
"",
"",
"",
"",
"\203X\203y\201[\203X\203_\203C\203i\203~\203N\203X\216\320"
}
};
static char machine10[2][6][64] = {
{
"CY95-F5\201~1",
"",
"",
"",
"",
"CY95-F5\201~1"
},
{
"Mad Baboon Science Laboratories",
"",
"",
"",
"",
"\203}\203b\203h\203q\203q\211\310\212w\214\244\213\206\217\212"
}
};
static char machine11[2][6][64] = {
{
"OZ-P1\201~2",
"",
"",
"",
"",
"OZ-P1\201~2"
},
{
"Team Power Boys",
"",
"",
"",
"",
"\203`\201[\203\200\201@\203p\203\217\201[\203{\203C\203X"
}
};
static char machine12[2][6][64] = {
{
"ZZ-2236\201~1",
"",
"",
"",
"",
"ZZ-2236\201~1"
},
{
"The Secret Society Deathriddle",
"",
"",
"",
"",
"\224\351\226\247\214\213\216\320\203i\203]\203f\203X"
}
};
static char machine13[2][6][64] = {
{
"SS-C503-LV\201~2",
"",
"",
"",
"",
"SS-C503-LV\201~2"
},
{
"Team Lightning Bolt",
"",
"",
"",
"",
"\203`\201[\203\200\201@\203\211\203C\203g\203j\203\223\203O\203{\203\213\203g"
}
};
static char machine14[2][6][64] = {
{
"TYRANNO-28\201~3",
"",
"",
"",
"",
"TYRANNO-28\201~3"
},
{
"Dinosaur Racing Team",
"",
"",
"",
"",
"\203_\203C\203i\203\\\201[\201@\203\214\201[\203V\203\223\203O\201@\203`\201[\203\200"
}
};
static char machine15[2][6][64] = {
{
"CY97-X4\201~1",
"",
"",
"",
"",
"CY97-X4\201~1"
},
{
"Abinus Company",
"",
"",
"",
"",
"\203A\203r\203k\203X\216\320"
}
};
static char machine16[2][6][64] = {
{
"RS-5026SP\201~2",
"",
"",
"",
"",
"RS-5026SP\201~2"
},
{
"Toraemon Echigoya",
"",
"",
"",
"",
"\203g\203\211\203G\203\202\203\223\201@\203G\203`\203S\203\204"
}
};
static char machine17[2][6][64] = {
{
"FGS-G105S\201~3",
"",
"",
"",
"",
"FGS-G105S\201~3"
},
{
"Doctor Clash",
"",
"",
"",
"",
"\203h\203N\203^\201[\201@\203N\203\211\203b\203V\203\205"
}
};
static char machine18[2][6][64] = {
{
"ANIM-01-7\201~2",
"",
"",
"",
"",
"ANIM-01-7\201~2"
},
{
"Fable Animal",
"",
"",
"",
"",
"\203t\203@\201[\203u\203\213\201@\203A\203j\203}\201[\203\213"
}
};
static char machine19[2][6][64] = {
{
"HW304-J9\201~3",
"",
"",
"",
"",
"HW304-J9\201~3"
},
{
"Professor Hollow",
"",
"",
"",
"",
"\203v\203\215\203t\203F\203b\203T\201[\201@\203z\203\215\203E"
}
};
static char machine20[2][6][64] = {
{
"HW305-U2\201~2",
"",
"",
"",
"",
"HW305-U2\201~2"
},
{
"Professor Hollow",
"",
"",
"",
"",
"\203v\203\215\203t\203F\203b\203T\201[\201@\203z\203\215\203E"
}
};
static char machine21[2][6][64] = {
{
"KOM-E246\201~2",
"",
"",
"",
"",
"KOM-E246\201~2"
},
{
"Onigiri Drive Yard Co.",
"",
"",
"",
"",
"\203I\203j\203M\203\212\201[\201@\203h\203\211\203C\203u\201@\203\204\201[\203h\216\320"
}
};
static char machine22[2][6][64] = {
{
"NT4098\201~2",
"",
"",
"",
"",
"NT4098\201~2"
},
{
"Gold Hand",
"",
"",
"",
"",
"\203S\203\213\203h\201@\203t\203B\203\223\203K"
}
};
static char machine23[2][6][64] = {
{
"AM9021-R\201~2",
"",
"",
"",
"",
"AM9021-R\201~2"
},
{
"Asteroid Motors",
"",
"",
"",
"",
"\203A\203X\203e\203\215\203C\203h\201@\203\202\201[\203^\201[\203X"
}
};
static char machine24[2][6][64] = {
{
"DS019G\201~2\201{BF2001\201~2",
"",
"",
"",
"",
"DS019G\201~2\201{BF2001\201~2"
},
{
"BS Group Secret Laboratories",
"",
"",
"",
"",
"\202a\202r\222c\201@\224\351\226\247\214\244\213\206\217\212"
}
};
static char machine25[2][6][64] = {
{
"FGS-E049M\201~2",
"",
"",
"",
"",
"FGS-E049M\201~2"
},
{
"John Tanaka",
"",
"",
"",
"",
"\203W\203\207\203\223 \203^\203i\203J"
}
};
static char machine26[2][6][64] = {
{
"SS-C504\201~2",
"",
"",
"",
"",
"SS-C504\201~2"
},
{
"Team Shooting Star",
"",
"",
"",
"",
"\203`\201[\203\200\201@\203V\203\205\201[\203e\203B\203\223\203O\203X\203^\201["
}
};
static char machine27[2][6][64] = {
{
"SS-D701\201~1",
"",
"",
"",
"",
"SS-D701\201~1"
},
{
"Team Shooting Star",
"",
"",
"",
"",
"\203`\201[\203\200\201@\203V\203\205\201[\203e\203B\203\223\203O\203X\203^\201["
}
};
static char machine28[2][6][64] = {
{
"CL05-S16\201~3",
"",
"",
"",
"",
"CL05-S16\201~3"
},
{
"Dr. Clash",
"",
"",
"",
"",
"\203h\203N\203^\201[\201@\203N\203\211\203b\203V\203\205"
}
};
static char machine29[2][6][64] = {
{
"DS020H\201~4",
"",
"",
"",
"",
"DS020H\201~4"
},
{
"BS Group Secret Laboratory",
"",
"",
"",
"",
"\202a\202r\222c\201@\224\351\226\247\214\244\213\206\217\212"
}
};
static char machine30[2][6][64] = {
{
"DS021P\201~3",
"",
"",
"",
"",
"DS021P\201~3"
},
{
"Unknown",
"",
"",
"",
"",
"\225s\226\276"
}
};
static char machine31[2][6][64] = {
{
"NG-S05-GOLD\201~5",
"",
"",
"",
"",
"NG-S05-GOLD\201~5"
},
{
"Genie Universal Amusement Facilities Operations Group",
"",
"",
"",
"",
"\203W\201[\203j\201[\215\340\224\264\211F\222\210\214\342\212y\216{\220\335\220\204\220i\216\226"
    "\213\306\222c"
}
};
static char machine32[2][6][64] = {
{
"TG3014\201~2",
"",
"",
"",
"",
"TG3014\201~2"
},
{
"Digi-boy",
"",
"",
"",
"",
"\203f\203W \203{\201[\203C"
}
};
static char machine33[2][6][64] = {
{
"MJ-1192\201~3",
"",
"",
"",
"",
"MJ-1192\201~3"
},
{
"Tsumo Reach",
"",
"",
"",
"",
"\203c\203\202\201@\203\212\201[\203`"
}
};
static char machine34[2][6][64] = {
{
"NG-B35-HOT\201~3",
"",
"",
"",
"",
"NG-B35-HOT\201~3"
},
{
"Milk Do Samshu",
"",
"",
"",
"",
"\203~\203\213\203N \203h \203T\203}\203V\203\206"
}
};
static char machine35[2][6][64] = {
{
"RM-0634\201~1",
"",
"",
"",
"",
"RM-0634\201~1"
},
{
"Toraemon Echigoya",
"",
"",
"",
"",
"\203g\203\211\203G\203\202\203\223\201@\203G\203`\203S\203\204"
}
};
static char machine36[2][6][64] = {
{
"KD-E072-PS\201~2",
"",
"",
"",
"",
"KD-E072-PS\201~2"
},
{
"Desert Kingdom Science Technology Development Department",
"",
"",
"",
"",
"\203f\203U\201[\203g\211\244\215\221\211\310\212w\213Z\217p\222\241\212J\224\255\213\307"
}
};
static char machine37[2][6][64] = {
{
"FGS-A007M\201~2",
"",
"",
"",
"",
"FGS-A007M\201~2"
},
{
"Manticore Engineering Firm",
"",
"",
"",
"",
"\203}\203\223\203e\203B\203R\203A\201@\203G\203\223\203W\203j\203A\203\212\203\223\203O\216\320"
}
};
static char machine38[2][6][64] = {
{
"CY94-H2\201~2\201{NG-C32\201~2",
"",
"",
"",
"",
"CY94-H2\201~2\201{NG-C32\201~2"
},
{
"PJ",
"",
"",
"",
"",
"\203s\201[\203W\203F\201["
}
};
static char machine39[2][6][64] = {
{
"SS-A310-CT\201~4",
"",
"",
"",
"",
"SS-A310-CT\201~4"
},
{
"Phoenix",
"",
"",
"",
"",
"\203t\203F\203j\203b\203N\203X"
}
};
static char machine40[2][6][64] = {
{
"RP2001\201~2",
"",
"",
"",
"",
"RP2001\201~2"
},
{
"Unknown",
"",
"",
"",
"",
"\225s\226\276"
}
};
/* the TU's other .data objects (0x82B00..0x82BF8) ahead of this function's strings */
s32 lbl_16_data_82B00 = -1;
s32 lbl_16_data_82B04 = -1;
s32 lbl_16_data_82B08[2] = { -1, -1 };

char *lbl_16_data_82B34[8] = {
    "SEL_WAIT",
    "SEL_WAIT",
    "SEL_WAIT",
    "SEL_WAIT_01",
    "SEL_WAIT",
    "SEL_WAIT",
    "SEL_WAIT",
    "SEL_WAIT_02"
};

u32 lbl_16_data_82B54[41] = {
    0x0000004AU, 0x00000054U, 0x00000038U, 0x0000003EU, 0x00000037U, 0x00000055U, 0x00000030U, 0x00000035U, 0x0000003AU, 0x00000040U, 0x00000044U, 0x00000050U, 0x00000033U, 0x0000002EU, 0x00000031U, 0x0000004FU, 0x00000039U, 0x0000003DU, 0x0000004CU, 0x0000003FU, 0x00000048U, 0x00000052U, 0x00000045U, 0x00000053U, 0x0000003CU, 0x00000056U, 0x00000043U, 0x00000042U, 0x00000032U, 0x0000002FU, 0x00000034U, 0x00000036U, 0x0000004DU, 0x00000046U, 0x00000041U, 0x00000051U, 0x0000004EU, 0x00000047U, 0x0000003BU, 0x0000004BU, 0x00000049U
};

/* The TU's own .bss, in address order (retail 0x0..0x860C8). */
/* Retail zero-initialises the light buffer pointer, which puts it first in .bss. */
u8 *lbl_16_bss_0 = 0;
char *lbl_16_bss_4[41];
char *lbl_16_bss_A8[41];
struct fn_1_3CF0_Mgr *lbl_16_bss_14C;
struct fn_1_3CF0_Mgr *lbl_16_bss_150;
ProfileSlot lbl_16_bss_154[2];
s32 lbl_16_bss_21C;
extern u8 lbl_16_bss_220[44608];
extern s16 lbl_16_bss_B060[41];
extern s16 lbl_16_bss_B0B2;
extern u32 lbl_16_bss_B0B4;
extern s16 lbl_16_bss_860B8[4];


void _prolog(void) {
    s16 i;

    lbl_1_bss_7167C = fn_16_96C;
    lbl_1_bss_71680 = fn_16_9EC;
    lbl_1_bss_71684 = fn_16_910;
    lbl_1_bss_96A = 0xBF;
    if (!(lbl_1_bss_8B614.unk_4 & 0x20000000)) {
        fn_80008BEC(&lbl_1_bss_8B614, 0, sizeof(lbl_1_bss_8B614));
        lbl_1_bss_8B614.unk_8 = lbl_1_bss_8B3A0.unk_9E;
        lbl_1_bss_8B614.unk_A = lbl_801A66B4;
        lbl_1_bss_8B614.unk_C = -1;
    } else {
        lbl_1_bss_8B614.unk_4 &= ~0x20000000;
        lbl_1_bss_96A = 0xC0;
    }
    lbl_1_bss_8B614.busy = 0;
    lbl_1_bss_8B614.unk_5C = 0x80000000;
    lbl_1_bss_8B614.unk_60 = 0xF0000000;
    lbl_1_bss_8B614.cursor = -1;
    lbl_1_bss_8B614.unk_64 = fn_16_B10;
    lbl_1_bss_8B614.unk_68 = 0;
    lbl_1_bss_8B614.subs[0].id = -1;
    lbl_1_bss_8B614.subs[1].id = -1;
    lbl_1_bss_8B614.subs[2].id = -1;
    lbl_16_bss_4[0] = bio00[0];
    lbl_16_bss_4[1] = bio01[0];
    lbl_16_bss_4[2] = bio02[0];
    lbl_16_bss_4[3] = bio03[0];
    lbl_16_bss_4[4] = bio04[0];
    lbl_16_bss_4[5] = bio05[0];
    lbl_16_bss_4[6] = bio06[0];
    lbl_16_bss_4[7] = bio07[0];
    lbl_16_bss_4[8] = bio08[0];
    lbl_16_bss_4[9] = bio09[0];
    lbl_16_bss_4[10] = bio10[0];
    lbl_16_bss_4[11] = bio11[0];
    lbl_16_bss_4[12] = bio12[0];
    lbl_16_bss_4[13] = bio13[0];
    lbl_16_bss_4[14] = bio14[0];
    lbl_16_bss_4[15] = bio15[0];
    lbl_16_bss_4[16] = bio16[0];
    lbl_16_bss_4[17] = bio17[0];
    lbl_16_bss_4[18] = bio18[0];
    lbl_16_bss_4[19] = bio19[0];
    lbl_16_bss_4[20] = bio20[0];
    lbl_16_bss_4[21] = bio21[0];
    lbl_16_bss_4[22] = bio22[0];
    lbl_16_bss_4[23] = bio23[0];
    lbl_16_bss_4[24] = bio24[0];
    lbl_16_bss_4[25] = bio25[0];
    lbl_16_bss_4[26] = bio26[0];
    lbl_16_bss_4[27] = bio27[0];
    lbl_16_bss_4[28] = bio28[0];
    lbl_16_bss_4[29] = bio29[0];
    lbl_16_bss_4[30] = bio30[0];
    lbl_16_bss_4[31] = bio31[0];
    lbl_16_bss_4[32] = bio32[0];
    lbl_16_bss_4[33] = bio33[0];
    lbl_16_bss_4[34] = bio34[0];
    lbl_16_bss_4[35] = bio35[0];
    lbl_16_bss_4[36] = bio36[0];
    lbl_16_bss_4[37] = bio37[0];
    lbl_16_bss_4[38] = bio38[0];
    lbl_16_bss_4[39] = bio39[0];
    lbl_16_bss_4[40] = bio40[0];
    lbl_16_bss_A8[0] = machine00[0][0];
    lbl_16_bss_A8[1] = machine01[0][0];
    lbl_16_bss_A8[2] = machine02[0][0];
    lbl_16_bss_A8[3] = machine03[0][0];
    lbl_16_bss_A8[4] = machine04[0][0];
    lbl_16_bss_A8[5] = machine05[0][0];
    lbl_16_bss_A8[6] = machine06[0][0];
    lbl_16_bss_A8[7] = machine07[0][0];
    lbl_16_bss_A8[8] = machine08[0][0];
    lbl_16_bss_A8[9] = machine09[0][0];
    lbl_16_bss_A8[10] = machine10[0][0];
    lbl_16_bss_A8[11] = machine11[0][0];
    lbl_16_bss_A8[12] = machine12[0][0];
    lbl_16_bss_A8[13] = machine13[0][0];
    lbl_16_bss_A8[14] = machine14[0][0];
    lbl_16_bss_A8[15] = machine15[0][0];
    lbl_16_bss_A8[16] = machine16[0][0];
    lbl_16_bss_A8[17] = machine17[0][0];
    lbl_16_bss_A8[18] = machine18[0][0];
    lbl_16_bss_A8[19] = machine19[0][0];
    lbl_16_bss_A8[20] = machine20[0][0];
    lbl_16_bss_A8[21] = machine21[0][0];
    lbl_16_bss_A8[22] = machine22[0][0];
    lbl_16_bss_A8[23] = machine23[0][0];
    lbl_16_bss_A8[24] = machine24[0][0];
    lbl_16_bss_A8[25] = machine25[0][0];
    lbl_16_bss_A8[26] = machine26[0][0];
    lbl_16_bss_A8[27] = machine27[0][0];
    lbl_16_bss_A8[28] = machine28[0][0];
    lbl_16_bss_A8[29] = machine29[0][0];
    lbl_16_bss_A8[30] = machine30[0][0];
    lbl_16_bss_A8[31] = machine31[0][0];
    lbl_16_bss_A8[32] = machine32[0][0];
    lbl_16_bss_A8[33] = machine33[0][0];
    lbl_16_bss_A8[34] = machine34[0][0];
    lbl_16_bss_A8[35] = machine35[0][0];
    lbl_16_bss_A8[36] = machine36[0][0];
    lbl_16_bss_A8[37] = machine37[0][0];
    lbl_16_bss_A8[38] = machine38[0][0];
    lbl_16_bss_A8[39] = machine39[0][0];
    lbl_16_bss_A8[40] = machine40[0][0];
    fn_1_4BB0();
    fn_8006CE1C(0.0f);
    lbl_16_bss_14C = fn_1_45D0(lbl_801A6410, 0x9BC, "profile.c", 162);
    lbl_16_bss_150 = fn_1_45D0(lbl_801A6410, 0x9BC, "profile.c", 163);
    fn_1_3CF0(lbl_16_bss_14C, 0x20);
    fn_1_3CF0(lbl_16_bss_150, 0x20);
    fn_1_435C(lbl_16_bss_14C);
    fn_1_435C(lbl_16_bss_150);
    fn_1_3F8C("DrawOrdSys", fn_1_545B8, 0, 14);
    lbl_16_bss_0 = fn_1_45D0(lbl_801A6410, fn_1_7BA08(0x20, 0x20, 0x40), "profile.c", 171);
    fn_1_7BA48(lbl_16_bss_0);
    fn_1_435C(lbl_16_bss_150);
    fn_1_3F8C("LightMain", fn_1_7BAF8, lbl_16_bss_0, 2);
    fn_1_A0680();
    fn_1_47F74(0x65);
    fn_1_47F74(0x6D);
    fn_1_47F74(0x80);
    fn_1_47F74(0x58);
    fn_1_47F74(0x69);
    fn_1_47F74(0x75);
    fn_1_47F74(0x64);
    fn_1_47F74(0x74);
    fn_1_47F74(0x63);
    fn_1_47F74(0x6C);
    fn_1_47F74(0x5A);
    fn_1_47F74(0x6E);
    fn_1_47F74(0x82);
    fn_1_47F74(0x6B);
    fn_1_47F74(0x79);
    fn_1_47F74(0x68);
    fn_1_47F74(0x6A);
    fn_1_47F74(0x59);
    fn_1_47F74(0x6F);
    fn_1_47F74(0x57);
    fn_1_47F74(0x72);
    fn_1_47F74(0x7E);
    fn_1_47F74(0x73);
    fn_1_47F74(0x71);
    fn_1_47F74(0x5B);
    fn_1_47F74(0x81);
    fn_1_47F74(0x62);
    fn_1_47F74(0x7A);
    fn_1_47F74(0x5D);
    fn_1_47F74(0x7C);
    fn_1_47F74(0x5C);
    fn_1_47F74(0x61);
    fn_1_47F74(0x60);
    fn_1_47F74(0x5E);
    fn_1_47F74(0x7F);
    fn_1_47F74(0x5F);
    fn_1_47F74(0x77);
    fn_1_47F74(0x70);
    fn_1_47F74(0x76);
    fn_1_47F74(0x78);
    fn_1_47F74(0x7D);
    fn_1_47F74(0x9A);
    fn_1_47F74(0x89);
    fn_1_47F74(0x93);
    fn_1_411A4(1);
    for (i = 0; i < sizeof(lbl_16_bss_154) / sizeof(lbl_16_bss_154[0]); i++) {
        fn_1_8CED0(&lbl_16_bss_154[i], fn_1_A5D88(), 0x1E0);
        fn_1_8D0A4(&lbl_16_bss_154[i]);
    }
    fn_16_A34();
}

ProfileMode lbl_16_data_82C1C[6] = {
        { "SMD_PROFILE_TOP", fn_1_12B4, fn_1_12FC, fn_1_1300 },
        { "SMD_PROFILE_MENU", fn_16_B24, fn_16_CAC, fn_16_DC8 },
        { "SMD_DRIVER_PROFILE", fn_16_1038, fn_16_14D4, fn_16_18CC },
        { "SMD_MACHINE_PROFILE", fn_16_1D18, fn_16_1F1C, fn_16_2054 },
        { "SMD_MOVIE_PROFILE", fn_16_2328, fn_16_23A8, fn_16_24A4 },
        { "SMD_PROFILE_BOTTOM", fn_1_12B4, fn_1_12FC, fn_1_1300 },
};
char lbl_16_data_82D24[12] = "vehicle/";
char lbl_16_data_82D30[4] = "..";
char lbl_16_data_82D34[8] = "RobExec";
/* fzgx:end _prolog */

/* fzgx:begin _epilog noprologue */
#include "types.h"
#include "rel/profile/profile_state.h"
#include "rel/profile/data/task_managers.h"
extern s32 lbl_16_bss_21C;
extern s16 lbl_16_bss_B060[41];
extern s16 lbl_16_bss_B0B2;
#include "rel/profile/profile_modes.h"
void _epilog(void);
void fn_16_910(void);
void fn_16_9EC(void);
void fn_16_A34(void);
u32 fn_16_A38(void);
void fn_16_AA8(void);
void * fn_16_B10(void);
void fn_16_B24(void);
void fn_16_CAC(void);
void fn_16_DC8(void);
s16 fn_16_E20(void);
extern void fn_1_4A00(s32 enabled, u8 mode, void *value);
extern s32 fn_1_4C10(void);
extern s32 fn_1_F7BE4();

/* --- rel/profile/_epilog.c --- */
typedef struct Sig_fn_1_8D168_Fn1_8D168State {
    u8 pad[0x60];
    u32 field_60;
} Sig_fn_1_8D168_Fn1_8D168State;

extern int lbl_801A6410;
extern u32 fn_1_412A0(u32);
#include "rel/main_rel/task_manager.h"
extern s32 fn_1_467F4(void);
extern u32 fn_1_A0AA4(void);
extern void fn_1_3308(void);
extern void fn_1_41A8(void);
extern void fn_1_451E4(void);
extern void fn_1_469BC(void);
#include "rel/main_rel/heap.h"
extern void fn_1_48140(int);
extern void fn_1_8D168(Sig_fn_1_8D168_Fn1_8D168State *);
extern void fn_1_D3214(void);
extern void VIWaitForRetrace(void);

void _epilog(void) {
    Sig_fn_1_8D168_Fn1_8D168State * v2;
    s16 v1;
    v1 = 0;
    v2 = (Sig_fn_1_8D168_Fn1_8D168State *)(&lbl_16_bss_154[0]);
    while ((u32)v1 < 2) {
        fn_1_8D168(v2);
        v2 = (Sig_fn_1_8D168_Fn1_8D168State *)(((u8 *)v2 + 0x64));
        v1++;
    }
    fn_1_412A0(1);
    fn_1_48140(0x93);
    fn_1_48140(0x89);
    fn_1_48140(0x9a);
    fn_1_48140(0x65);
    fn_1_48140(0x6d);
    fn_1_48140(0x80);
    fn_1_48140(0x58);
    fn_1_48140(0x69);
    fn_1_48140(0x75);
    fn_1_48140(0x64);
    fn_1_48140(0x74);
    fn_1_48140(0x63);
    fn_1_48140(0x6c);
    fn_1_48140(0x5a);
    fn_1_48140(0x6e);
    fn_1_48140(0x82);
    fn_1_48140(0x6b);
    fn_1_48140(0x79);
    fn_1_48140(0x68);
    fn_1_48140(0x6a);
    fn_1_48140(0x59);
    fn_1_48140(0x6f);
    fn_1_48140(0x57);
    fn_1_48140(0x72);
    fn_1_48140(0x7e);
    fn_1_48140(0x73);
    fn_1_48140(0x71);
    fn_1_48140(0x5b);
    fn_1_48140(0x81);
    fn_1_48140(0x62);
    fn_1_48140(0x7a);
    fn_1_48140(0x5d);
    fn_1_48140(0x7c);
    fn_1_48140(0x5c);
    fn_1_48140(0x61);
    fn_1_48140(0x60);
    fn_1_48140(0x5e);
    fn_1_48140(0x7f);
    fn_1_48140(0x5f);
    fn_1_48140(0x77);
    fn_1_48140(0x70);
    fn_1_48140(0x76);
    fn_1_48140(0x78);
    fn_1_48140(0x7d);
    fn_1_A0AA4();
    fn_1_435C(lbl_16_bss_14C);
    fn_1_41A8();
    fn_1_435C(lbl_16_bss_150);
    fn_1_41A8();
    fn_1_46B4(lbl_801A6410, lbl_16_bss_0,
              "profile.c", 0xda);
    fn_1_469BC();
    while (fn_1_467F4() != 0) {
        fn_1_451E4();
        fn_1_3308();
        fn_1_D3214();
        VIWaitForRetrace();
    }
}
/* fzgx:end _epilog */

/* fzgx:begin fn_16_910 noprologue */
#include "rel/profile/profile_modes.h"
/* --- rel/profile/fn_16_910.c --- */


extern s16 lbl_1_bss_962;
extern ProfileModeCallback lbl_1_bss_71688;
extern ProfileModeCallback lbl_1_bss_7168C;

void fn_16_910(void) {
    ProfileMode *modes = lbl_16_data_82C1C;
    s32 index = lbl_1_bss_962 - 190;
    lbl_1_bss_71688 = modes[index].update;
    lbl_1_bss_7168C = modes[index].leave;
    modes[index].enter();
}
/* fzgx:end fn_16_910 */

/* fzgx:begin fn_16_96C noprologue */
/* --- rel/profile/fn_16_96C.c --- */

extern s16 lbl_1_bss_968;

void fn_16_96C(void) {
    u32 v1;
    u32 v2;
    fn_16_AA8();
    if ((s32)fn_16_A38() == 0 && (s32)fn_1_4C10() == 0) {
        v1 = lbl_1_bss_8B614.unk_4;
        v2 = v1;
        if ((v1 & ~0x7FFFFFFF) != 0) {
            v2 = (v2 & 0x7FFFFFFF);
            lbl_1_bss_8B614.unk_4 = v2;
            lbl_1_bss_968 = 1;
        } else if ((v2 & 0x40000000) != 0) {
            v2 = (v2 & 0xBFFFFFFF);
            lbl_1_bss_8B614.unk_4 = v2;
            lbl_1_bss_968 = 8;
        }
    }
}
/* fzgx:end fn_16_96C */

/* fzgx:begin fn_16_9EC noprologue */
/* --- rel/profile/fn_16_9EC.c --- */

#include "rel/profile/data/task_managers.h"
extern void fn_1_3CC4(void);
extern void fn_1_407C(void);

struct fn_16_9EC_lbl_16_bss_14C {
    u32 unk_0;
};
struct fn_16_9EC_lbl_16_bss_150 {
    u32 unk_0;
};

void fn_16_9EC(void) {
    fn_1_435C(lbl_16_bss_14C);
    fn_1_407C();
    fn_1_3CC4();
    fn_1_435C(lbl_16_bss_150);
    fn_1_407C();
}
/* fzgx:end fn_16_9EC */

/* fzgx:begin fn_16_A34 noprologue */
/* --- rel/profile/fn_16_A34.c --- */

// fn_16_A34: empty in retail (single blr).
void fn_16_A34(void) {
}
/* fzgx:end fn_16_A34 */

/* fzgx:begin fn_16_A38 noprologue */
/* --- rel/profile/fn_16_A38.c --- */

struct fn_16_A38_lbl_1_bss_8B614 {
    u8 pad_0[0x4];
    u32 unk_4;
    u8 pad_8[0x44];
    u32 unk_4C;
};


u32 fn_16_A38(void) {
    u32 flags;
    if ((s32)lbl_16_bss_21C == -1) {
        fn_1_4C10();
    }
    flags = lbl_1_bss_8B614.unk_4C;
    if ((flags & 0x80000000) != 0 &&
        (flags & 0x1) == 0 &&
        (lbl_1_bss_8B614.unk_4 & 0x10000000) == 0) {
        return 1;
    }
    return fn_1_4C10() != 0;
}
/* fzgx:end fn_16_A38 */

/* fzgx:begin fn_16_AA8 noprologue */
/* --- rel/profile/fn_16_AA8.c --- */

struct fn_16_AA8_lbl_1_bss_8B614 {
    u8 pad_0[0x4C];
    u32 unk_4C;
    s16 unk_50;
    s16 unk_52;
    s16 unk_54;
};


void fn_16_AA8(void) {
    s16 delta;
    s16 value;
    struct ProfileState *p = &lbl_1_bss_8B614;

    if (!(p->unk_4C & 0x80000000)) {
        return;
    }
    delta = p->unk_50;
    value = p->unk_52;
    value += delta;
    p->unk_52 = value;
    if (delta <= 0 || value < p->unk_54) {
        if (delta >= 0) {
            return;
        }
        if (p->unk_52 > lbl_1_bss_8B614.unk_54) {
            return;
        }
    }
    p->unk_4C = 0;
}
/* fzgx:end fn_16_AA8 */

/* fzgx:begin fn_16_B10 noprologue */
/* --- rel/profile/fn_16_B10.c --- */


struct fn_16_B10_lbl_1_bss_8B614 {
    u8 pad_0[0x58];
    u16 unk_58;
};

void * fn_16_B10(void) {
    lbl_1_bss_8B614.busy = 2;
    return &lbl_1_bss_8B614;
}
/* fzgx:end fn_16_B10 */

/* fzgx:begin fn_16_B24 noprologue */
/* --- rel/profile/fn_16_B24.c --- */

struct fn_16_B24_lbl_16_bss_150 {
    u32 unk_0;
};
struct fn_16_B24_lbl_16_bss_B060 {
    u16 unk_0[41];
};
struct fn_16_B24_lbl_1_bss_8B614 {
    u8 pad_0[0xC];
    s16 unk_C;
    u8 pad_E[0x22];
    u16 unk_30;
    u8 pad_32[0x1A];
    u32 unk_4C;
    s16 unk_50;
    s16 unk_52;
    s16 unk_54;
    u8 pad_56[2];
    s16 unk_58;
};
struct fn_16_B24_lbl_1_bss_6EAD0 {
    u32 unk_0;
};

#include "rel/main_rel/task.h"
extern struct fn_16_B24_lbl_1_bss_6EAD0 lbl_1_bss_6EAD0;
extern void fn_16_4E90(void *context);
extern u32 fn_1_A1588(u32, u32);
extern u32 lbl_16_bss_B0B4;

void fn_16_B24(void) {
    struct fn_16_B24_lbl_16_bss_B060 *p_lbl_16_bss_B060;
    s32 v1;
    s32 v2;
    s16 v4;
    u32 v6;
    s32 t2;
    u32 t3;

    fn_1_435C(lbl_16_bss_150);
    fn_1_4A00(1, 15, lbl_16_bss_150);
    lbl_16_bss_B0B4 = 0;
    t2 = fn_1_3F8C("ProfileMenuDisp", fn_16_4E90, NULL, 8);
    lbl_16_data_82B00 = t2;
    lbl_16_bss_21C = -1;
    v1 = 0;
    t3 = fn_1_F7BE4(30);
    if ((s32)t3 != 0) {
        lbl_16_bss_B060[(s16)v1++] = 30;
    }
    p_lbl_16_bss_B060 = (struct fn_16_B24_lbl_16_bss_B060 *)lbl_16_bss_B060;
    v2 = 0;
    while ((u32)(s16)v2 < 41) {
        if ((s16)v2 != 30 && (s32)fn_1_F7BE4(v2) != 0) {
            v4 = v1;
            v1++;
            p_lbl_16_bss_B060->unk_0[v4] = v2;
        }
        v2++;
    }
    lbl_16_bss_B0B2 = v1;
    if (lbl_1_bss_8B614.unk_C == -1) {
        lbl_1_bss_8B614.unk_C = 6;
    }
    lbl_1_bss_8B614.unk_4C = 0;
    lbl_1_bss_8B614.unk_4C |= 0x80000000;
    v6 = lbl_1_bss_6EAD0.unk_0;
    lbl_1_bss_8B614.unk_4C |= 0x10000000;
    lbl_1_bss_8B614.unk_50 = 1;
    lbl_1_bss_8B614.unk_52 = 0;
    lbl_1_bss_8B614.unk_54 = 15;
    lbl_1_bss_8B614.unk_30 = 0;
    fn_1_A1588(*(u32 *)(v6), 32);
}
/* fzgx:end fn_16_B24 */

/* fzgx:begin fn_16_CAC noprologue */
/* --- rel/profile/fn_16_CAC.c --- */
struct fn_16_CAC_lbl_16_bss_21C {
    s32 unk_0;
};
struct fn_16_CAC_lbl_1_bss_8B614 {
    u8 pad_0[0x4];
    u32 unk_4;
    u8 pad_8[0x44];
    u32 unk_4C;
};
struct fn_16_CAC_lbl_16_bss_150 {
    u32 unk_0;
};
extern s16 lbl_1_bss_96A;


void fn_16_CAC(void) {
    s16 temp_r3;
    s32 var_r0;
    u32 temp_r4;

    if (lbl_16_bss_21C == -1) {
        fn_1_4C10();
    }
    if ((lbl_1_bss_8B614.unk_4C & 0x80000000) && !(lbl_1_bss_8B614.unk_4C & 1) && !(lbl_1_bss_8B614.unk_4 & 0x10000000)) {
        var_r0 = 1;
    } else if (fn_1_4C10() != 0) {
        var_r0 = 1;
    } else {
        var_r0 = 0;
    }
    if (var_r0 == 0) {
        if (lbl_16_bss_21C != -1) {
            temp_r4 = lbl_16_bss_21C;
            lbl_16_bss_21C = -1U;
            lbl_1_bss_96A = temp_r4;
            return;
        }
        temp_r3 = fn_16_E20();
        if (temp_r3 != 0) {
            fn_1_4A00(0, 0xF, lbl_16_bss_150);
            lbl_16_bss_B0B4 = 0;
        }
        if (temp_r3 == -1) {
            lbl_1_bss_8B614.unk_4 |= 0x80000000;
        }
        if (temp_r3 == 1) {
            lbl_16_bss_21C = 0xC0;
        }
    }
}
/* fzgx:end fn_16_CAC */

/* fzgx:begin fn_16_DC8 noprologue */
/* --- rel/profile/fn_16_DC8.c --- */



extern void fn_1_426C(u32);

void fn_16_DC8(void) {
    if (lbl_16_data_82B00 != -1) {
        fn_1_435C(lbl_16_bss_150);
        fn_1_426C(lbl_16_data_82B00);
        lbl_16_data_82B00 = -1;
    }
}
/* fzgx:end fn_16_DC8 */

/* fzgx:begin fn_16_E20 noprologue */
/* --- rel/profile/fn_16_E20.c --- */
#include "game/pad.h"

struct fn_16_E20_state {
    u8 pad_0[8];
    s16 unk_8;
    u16 unk_A;
    s16 unk_C;
    u8 pad_E[0x3E];
    u32 unk_4C;
    s16 unk_50;
    s16 unk_52;
    s16 unk_54;
    u8 pad_56[2];
    s16 unk_58;
};
extern GamePad lbl_1_bss_9F8[4];
extern void fn_1_A2D84(u32);

s16 fn_16_E20(void) {
    s16 idx;
    s16 v;
    s16 i;
    s16 found;
    s32 t;
    s32 max;

    idx = lbl_1_bss_8B614.unk_8;
    v = 0;
    if (PAD_BIT(lbl_1_bss_9F8[idx].repeat.buttons, 0) || PAD_BIT(lbl_1_bss_9F8[idx].repeat.analog, 0)) {
        v = -1;
    }
    if (PAD_BIT(lbl_1_bss_9F8[idx].repeat.buttons, 1) || PAD_BIT(lbl_1_bss_9F8[idx].repeat.analog, 1)) {
        v++;
    }
    if (v != 0) {
        fn_1_A2D84(0xA9010000);
        if (v < 0) {
            lbl_1_bss_8B614.unk_4C = 0;
            lbl_1_bss_8B614.unk_4C |= 0x80000000;
            lbl_1_bss_8B614.unk_50 = v;
            lbl_1_bss_8B614.unk_4C |= 0x20000001;
            lbl_1_bss_8B614.unk_52 = 0;
            lbl_1_bss_8B614.unk_54 = v * 5;
        } else {
            lbl_1_bss_8B614.unk_4C = 0;
            lbl_1_bss_8B614.unk_4C |= 0x80000000;
            lbl_1_bss_8B614.unk_50 = v;
            lbl_1_bss_8B614.unk_4C |= 0x40000001;
            lbl_1_bss_8B614.unk_52 = 0;
            lbl_1_bss_8B614.unk_54 = v * 5;
        }
        for (i = 0; i < 41; i++) {
            if (lbl_16_bss_B060[i] == lbl_1_bss_8B614.unk_C) {
                found = i;
                break;
            }
        }
        do {
            max = lbl_16_bss_B0B2 - 1;
            t = found + v;
            found = (t > max) ? 0 : ((t < 0) ? max : t);
        } while (fn_1_F7BE4(lbl_16_bss_B060[found]) == 0);
        lbl_1_bss_8B614.unk_C = lbl_16_bss_B060[found];
    }
    if (PAD_BIT(lbl_1_bss_9F8[idx].pressed.buttons, 9)) {
        fn_1_A2D84(0xA9010200);
        return -1;
    }
    if (PAD_BIT(lbl_1_bss_9F8[idx].pressed.buttons, 8)) {
        fn_1_A2D84(0xA9010100);
        return 1;
    }
    return 0;
}
/* fzgx:end fn_16_E20 */

/* fzgx:begin fn_16_1038 noprologue */
#include "rel/profile/profile_modes.h"
#include "types.h"
#include "rel/profile/data/lbl_16_bss_B0B8.h"
#include "rel/profile/profile_state.h"

/* held view of the state block (keeps the address a variable, not a constant) */
/* WARNING: compiler-diff device, not original code: one-field carrier type; plain struct ProfileState * locals give 521 diff lines */
struct ProfileStateRef { struct ProfileState *p; };
struct fn_16_1038_Entry {
    u8 pad0[0x324]; s32 handle; u8 pad328[0x10]; void *objects[5][3]; u8 pad374[8]; u32 items[49];
};
struct fn_16_1038_Params { s16 a, b; u32 c; u8 d; u8 pad[23]; };
struct Panel { u8 pad0[0xA8]; f32 depth; };


extern s16 lbl_1_bss_966;
extern s16 lbl_16_bss_860B8[4];
extern u8 lbl_16_bss_220[44608];
extern void fn_16_6508(void *context);
extern void fn_1_49410(void);
extern void fn_1_495B0(u32);
extern void fn_1_4965C(u8);
extern void fn_1_4955C(f32, f32);
extern void fn_1_49590(f32);
extern void fn_1_4D784(s32, s32, s32, s32, char *, ...);
extern char *strcpy(char *, const char *);
extern s32 fn_1_4B16C(s32);
extern s32 fn_1_12CB04(s16);
extern void fn_1_46838(s16);
extern s16 fn_1_12C930(s16);
extern u8 *fn_1_12D254(s32, s32);
extern s32 fn_1_465D0(u8 *, s32);
extern s16 fn_1_12CCB0(s16, s16);
extern s16 fn_1_46B44(u32, u32);
#include "rel/main_rel/task_manager.h"
extern void fn_1_4A00(s32 enabled, u8 mode, void *value);
#include "rel/main_rel/task.h"
extern s32 fn_1_80CC4(s32, s32, s32, void *);
extern void fn_80008BEC(void *, int, u32);
extern void fn_1_12AB38(void *);
extern void fn_1_80270(void *, void *);
extern void fn_800713E0(void *, u32);
extern void fn_1_8019C(void *);
extern void fn_1_47F74(s32);
extern u32 fn_1_A1964(u32);


/* Literal-pool primer: reproduces the TU pool's first-use order. */
static const u32 fzgx_pool_table_4[1] = { 0 };
#pragma section RX ".fzgxpool"
__declspec(section ".fzgxpool") void fzgx_pool_primer(volatile f32 *o, volatile f64 *d, volatile u32 *w) { /* volatile keeps every reference */
    fn_1_49590(0.0f);
    w[0] = fzgx_pool_table_4[0];
    o[0] = 320.0f;
    o[0] = 240.0f;
    o[0] = 0.001f;
    o[0] = 0.01f;
    o[0] = 0.5f;
    o[0] = 480.0f;
    o[0] = 2.0f;
    d[0] = 4503599627370496.0;
    o[0] = -4.5f;
    o[0] = -17.5f;
    o[0] = -2.9f;
    o[0] = 30.0f;
    o[0] = 0.87843137f;
    o[0] = -11.0f;
    o[0] = 1.0f;
    o[0] = 0.625f;
}

/* WARNING: compiler-diff device, not original code: 570 diff lines without it */
#pragma opt_common_subs off
/* WARNING: compiler-diff device, not original code: 245 diff lines without it */
#pragma opt_propagation off
/* Ending-movie path setup. Defined ahead of fn_16_1038 in the original: its three string
 * literals precede "DriverProfileDisp" in retail .data, and fn_16_14D4 inlines it. */
extern char lbl_1_bss_198[];
extern char *lbl_1_data_370[];
extern int sprintf(char *, const char *, ...);
extern char *strcpy(char *, const char *);
#define NEXT_INDEX(n) ((n) == 30 ? 0 : ((n) > 30 ? (n) : (n) + 1))
static void profile_ending_movie(struct ProfileState *state) {
    sprintf(lbl_1_bss_198, "BMP%02d_0300", NEXT_INDEX(state->unk_C));
    sprintf(lbl_1_bss_198 + 0x40, "movie/ending/%s", lbl_1_data_370[NEXT_INDEX(state->unk_C)]);
    strcpy(lbl_1_bss_198 + 0x80, "end");
}

void fn_16_1038(void) {
    s16 index2;
    struct ProfileStateRef state7;
    struct ProfileStateRef state6;
    s16 i;
    struct ProfileStateRef state5;
    struct ProfileStateRef p;
    struct ProfileStateRef state3;
    s16 j;
    s32 offset;
    s32 count;
    struct fn_16_1038_Entry *entry;
    struct ProfileStateRef state2;
    struct ProfileStateRef state4;
    struct ProfileStateRef state;
    /* WARNING: compiler-diff device, not original code: one-field carrier; plain s16 index gives 20 diff lines */
    struct { s16 value; } index;
    s16 key;
    struct fn_16_1038_Params params;
    char buf[2048];

    
    fn_1_49410();
    fn_1_495B0(0x80000000);
    fn_1_4965C(2);
    fn_1_4955C(0.625f, 0.625f);
    state.p = &lbl_1_bss_8B614;
    switch (state.p->unk_A) {
    case 0:
        fn_1_49590(0.5f);
        break;
    case 5:
        break;
    }
    if (state.p->unk_A == 5) {
        fn_1_4D784(0, 0, 1, 0xE4, buf, lbl_16_bss_4[lbl_1_bss_8B614.unk_C] + (state.p->unk_A << 11));
    } else {
        fn_1_4D784(1, 0, 1, 0xE4, buf, lbl_16_bss_4[lbl_1_bss_8B614.unk_C] + (state.p->unk_A << 11));
    }
    state2.p = &lbl_1_bss_8B614;
    strcpy(lbl_16_bss_B0B8.biographies[state2.p->unk_C][state.p->unk_A], buf);
    lbl_1_bss_8B614.unk_E = 0;
    lbl_16_bss_860B8[0] = fn_1_4B16C((s32)lbl_16_bss_B0B8.biographies[state2.p->unk_C][state.p->unk_A]);
    index.value = state2.p->unk_C;
    count = fn_1_12CB04(index.value);
    state3.p = &lbl_1_bss_8B614;
    if (state3.p->subs[0].id != -1) {
        fn_1_46838(state3.p->subs[0].id);
    }
    /* walk the per-slot records, sizeof(struct ProfileSub) apart */
    state4.p = &lbl_1_bss_8B614;
    {
        struct ProfileState *walk = state4.p;
        for (i = 0; i < 2; i++) {
            if (walk->subs[1].id != -1) {
                fn_1_46838(walk->subs[1].id);
            }
            walk = (struct ProfileState *)((u8 *)walk + sizeof(struct ProfileSub));
        }
    }
    state5.p = &lbl_1_bss_8B614;
    if (state5.p->cursor != -1) {
        fn_1_46838(state5.p->cursor);
    }
    state6.p = &lbl_1_bss_8B614;
    state6.p->busy = 0;
    key = fn_1_12C930(index.value);
    state7.p = &lbl_1_bss_8B614;
    state3.p->subs[0].id = fn_1_465D0(lbl_1_bss_8B614.subs[0].handle = fn_1_12D254(key, state7.p->unk_5Cs), 1);
    for (j = 0; j < (s16)count; j++) {
        state4.p->subs[1].handle = fn_1_12D254(fn_1_12CCB0(index.value, j), state7.p->unk_5Cs);
        state4.p->subs[1].id = fn_1_465D0(state4.p->subs[1].handle, 1);
        state4.p = (struct ProfileState *)((u8 *)state4.p + sizeof(struct ProfileSub));
    }
    state6.p->busy = 1;
    state5.p->cursor = fn_1_46B44(lbl_1_bss_8B614.unk_64u, lbl_1_bss_8B614.unk_68);

    fn_1_435C(lbl_16_bss_150);
    fn_1_4A00(1, 15, lbl_16_bss_150);
    lbl_16_bss_B0B4 = 0;
    lbl_16_data_82B00 = fn_1_3F8C("DriverProfileDisp", fn_16_6508, NULL, 8);
    index2 = state2.p->unk_C;
    lbl_16_bss_21C = -1;
    offset = index2 * 0x440;
    entry = (struct fn_16_1038_Entry *)(lbl_16_bss_220 + offset);
    ((struct fn_16_1038_Entry *)(lbl_16_bss_220 + offset))->handle = (s16)fn_1_80CC4(index2, 0, 0, entry);
    fn_80008BEC(&params, 0, 32);
    params.b = index2;
    params.c = 0;
    params.d = 15;
    params.a = index2;
    fn_1_12AB38(lbl_16_data_82D24);
    fn_1_80270(&params, entry);
    fn_1_12AB38(lbl_16_data_82D30);
    {
        struct ProfileState *second = (struct ProfileState *)&lbl_1_bss_8B614;
        s32 off = state2.p->unk_C * 0x440;
        u8 *objects = lbl_16_bss_220 + 0x338;
        s32 slot = state7.p->unk_5Cs;
        void *model = *(void **)(objects + off + slot * 12);
        u32 item = ((struct fn_16_1038_Entry *)(lbl_16_bss_220 + off))->items[second->unk_30];
        fn_800713E0(model, item);
        fn_1_8019C(*(void **)(objects + state2.p->unk_C * 0x440 + state7.p->unk_5Cs * 12));
    }
    {
        s32 *handles = (s32 *)lbl_16_data_82B54;
        fn_1_47F74(handles[state2.p->unk_C]);
    }
    lbl_1_bss_8B614.unk_10 = 0.5f;
    lbl_1_bss_8B614.unk_14 = -4.5f;
    lbl_1_bss_8B614.unk_18 = -17.5f;
    lbl_1_bss_8B614.unk_1C = 0.5f;
    lbl_1_bss_8B614.unk_20 = 0.0f;
    lbl_1_bss_8B614.unk_24 = 0.0f;
    lbl_1_bss_8B614.unk_28 = 330;
    lbl_1_bss_8B614.unk_2A = 330;
    lbl_1_bss_8B614.unk_34 = 0.0f;
    lbl_1_bss_8B614.unk_38 = 0.5f;
    lbl_1_bss_8B614.unk_3C = -2.9f;
    lbl_1_bss_8B614.unk_40 = 0.0f;
    lbl_1_bss_8B614.unk_44 = 0.5f;
    lbl_1_bss_8B614.unk_48 = 0.0f;
    ((struct Panel *)lbl_16_bss_154)->depth = 30.0f;
    lbl_1_bss_8B614.unk_4C = 0;
    lbl_1_bss_8B614.unk_4C |= 0x80000000;
    lbl_1_bss_8B614.unk_4C |= 0x10000000;
    lbl_1_bss_8B614.unk_50 = 1;
    lbl_1_bss_8B614.unk_52 = 0;
    lbl_1_bss_8B614.unk_54 = 15;
    if (lbl_1_bss_966 != 0xC1) {
        fn_1_A1964((u8)state2.p->unk_C);
    }
}
/* fzgx:end fn_16_1038 */

/* fzgx:begin fn_16_14D4 noprologue */
#include "rel/profile/profile_modes.h"
#pragma opt_common_subs reset
#pragma opt_propagation reset
#include "types.h"
#include "rel/profile/profile_modes.h"
#include "rel/profile/profile_state.h"


struct Bss0 {
    u8 pad0[0x14C];
    u32 handle14C;
    u32 handle150;
    u8 pad154[0x21C - 0x154];
    s32 next21C;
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


extern u32 lbl_801A66C0;
extern u32 lbl_801A66B4;
extern s16 lbl_1_bss_96A;
extern char lbl_1_bss_198[];
extern char *lbl_1_data_370[];
extern struct Screen lbl_1_bss_58;

extern s32 fn_16_1A24(void);
extern s16 fn_1_12C930(s16);
extern void fn_1_8F198(void *, s32, u32, u32);
extern int fn_1_41488(StringTable *, const char *);
extern void fn_1_933D8(void *, Slot *, u16);
#include "rel/main_rel/task_manager.h"
#include "rel/main_rel/task.h"
extern void fn_1_8F62C(void *context);
extern s16 fn_1_12CCB0(s16, s16);
extern s32 fn_1_12CB04(s16);
extern s32 fn_1_4C10(void);
extern void fn_1_4A00(s32 enabled, u8 mode, void *value);
extern int sprintf(char *, const char *, ...);
extern char *strcpy(char *, const char *);

#define NEXT_INDEX(n) ((n) == 30 ? 0 : ((n) > 30 ? (n) : (n) + 1))


static inline void profile_start_cars(s16 index, struct ProfileState *s2, int name) {
    s16 i;

    for (i = 0; i < (s16)fn_1_12CB04(index); i++) {
        fn_1_8F198(&(&lbl_1_bss_8B614.subs[1])[i].car, fn_1_12CCB0(index, i), s2->unk_5C, s2->unk_60);
        fn_1_933D8(&(&lbl_1_bss_8B614.subs[1])[i].car, &(&lbl_1_bss_8B614.subs[1])[i].car.slot, name);
        fn_1_435C(lbl_16_bss_14C);
        lbl_16_data_82B08[i] = fn_1_3F8C(lbl_16_data_82D34, fn_1_8F62C, &(&lbl_1_bss_8B614.subs[1])[i].car, 8);
    }
}

void fn_16_14D4(void) {
    struct ProfileState *state;
    s16 index;
    struct ProfileState *s2;
    s32 busy;
    int name;
    s32 res;

    
    
    state = (struct ProfileState *)&lbl_1_bss_8B614;
    index = state->unk_C;
    if (state->busy == 2 && lbl_801A66C0 >= 120) {
        s32 t = fn_1_12C930(index);
        Car *car;
        s2 = (struct ProfileState *)&lbl_1_bss_8B614;
        car = &s2->subs[0].car;
        fn_1_8F198(car, t, s2->unk_5C, s2->unk_60);
        name = fn_1_41488(lbl_1_bss_8B614.subs[0].car.slot.field_8->table, (char *)lbl_16_data_82B34[0]);
        fn_1_933D8(car, &lbl_1_bss_8B614.subs[0].car.slot, name);
        fn_1_435C(lbl_16_bss_14C);
        lbl_16_data_82B04 = fn_1_3F8C(lbl_16_data_82D34, fn_1_8F62C, car, 8);
        profile_start_cars(index, s2, name);
        state->busy = 4;
        lbl_1_bss_8B614.unk_4C = 0;
        lbl_1_bss_8B614.unk_4C |= 0x80000000;
        lbl_1_bss_8B614.unk_4C |= 0x04000001;
        lbl_1_bss_8B614.unk_50 = 1;
        lbl_1_bss_8B614.unk_52 = 0;
        lbl_1_bss_8B614.unk_54 = 120;
    }
    if (lbl_16_bss_21C == -1) {
        fn_1_4C10();
    }
    s2 = (struct ProfileState *)&lbl_1_bss_8B614;
    if ((s2->unk_4C & 0x80000000) && !(s2->unk_4C & 1) && !(s2->unk_4 & 0x10000000)) {
        busy = 1;
    } else if (fn_1_4C10()) {
        busy = 1;
    } else {
        busy = 0;
    }
    if (busy) {
        return;
    }
    if (lbl_16_bss_21C != -1) {
        s32 next = lbl_16_bss_21C;
        lbl_16_bss_21C = -1;
        lbl_1_bss_96A = next;
        return;
    }
    res = fn_16_1A24();
    if ((s16)res != 0) {
        fn_1_4A00(0, 15, lbl_16_bss_150);
        s2->unk_4C = 0;
        s2->unk_4C |= 0x80000000;
        lbl_16_bss_B0B4 = 0;
        s2->unk_4C |= 0x08000000;
        lbl_1_bss_8B614.unk_50 = 1;
        lbl_1_bss_8B614.unk_52 = 0;
        lbl_1_bss_8B614.unk_54 = 15;
    }
    if ((s16)res == -1) {
        lbl_16_bss_21C = 0xBF;
    }
    if ((s16)res == 1) {
        lbl_16_bss_21C = 0xC1;
    } else if ((s16)res == 2) {
        profile_ending_movie(state);
        lbl_1_bss_58.a = lbl_801A66B4;
        lbl_1_bss_58.b = 1;
        lbl_1_bss_58.c = 0;
        lbl_1_bss_58.w = 640;
        lbl_1_bss_58.h = 336;
        lbl_1_bss_58.e = 7;
        lbl_1_bss_58.d = 0;
        lbl_1_bss_58.x = 0;
        lbl_1_bss_58.y = 0;
        lbl_1_bss_58.sx = 1.0f;
        lbl_1_bss_58.sy = 1.0f;
        lbl_1_bss_58.f = 0;
        lbl_1_bss_58.g = 0xFF;
        lbl_1_bss_58.i = -1;
        lbl_1_bss_58.j = 0;
        lbl_1_bss_58.w = 320;
        lbl_1_bss_58.h = 240;
        lbl_1_bss_58.e = 2;
        lbl_1_bss_58.c = 1;
        lbl_1_bss_8B614.unk_4 |= 0x40000000;
    }
}
/* fzgx:end fn_16_14D4 */

/* fzgx:begin fn_16_18CC noprologue */
#include "types.h"
#include "game/pad.h"
#include "rel/profile/profile_state.h"

struct ProfileBss220Elem {
    u8 pad_0[0x324];
    u32 unk_324;
    u8 pad_328[0x118];
};
extern GamePad lbl_1_bss_9F8[4];
extern u8 lbl_16_bss_220[44608];
#include "rel/profile/data/task_managers.h"
#include "rel/profile/profile_modes.h"
extern const f32 lbl_16_rodata_0[22];
void fn_16_18CC(void);
s32 fn_16_1A24(void);
void fn_16_1D18(void);
void fn_16_1F1C(void);
void fn_16_2054(void);
s32 fn_16_20F4(void);
void fn_16_2328(void);
void fn_16_23A8(void);
void fn_16_24A4(void);
s32 fn_16_24FC(void);
void fn_16_2528(void);
#include "rel/main_rel/task.h"
extern void fn_1_426C(u32);
extern void fn_1_4A00(s32 enabled, u8 mode, void *value);

/* --- rel/profile/fn_16_18CC.c --- */

typedef struct {
    s32 active;
    s32 entries[5];
} Sig_fn_1_8F494_Fn1_8F494_Object;

struct fn_16_18CC_Tbl {
    u32 unk_0[1];
};

/* save handles after the profile text data; retail addresses them off one base (data_0 + 0x80000) */
struct fn_16_18CC_ProfileHandles {
    u8 pad_0[0x2B00];
    s32 bioHandle;      /* 0x2B00 */
    s32 machineHandle;  /* 0x2B04 */
    s32 entryHandle[19];/* 0x2B08 */
    struct fn_16_18CC_Tbl tbl; /* 0x2B54 */
};

/* one 0x4E8-byte entry; the first one starts at the head of lbl_1_bss_8B614 */
struct fn_16_18CC_Entry {
    u8 pad_0[0xC];
    s16 unk_C;
    u8 pad_E[0x4A];
    s16 unk_58;
    u8 pad_5A[0x1A];
    Sig_fn_1_8F494_Fn1_8F494_Object obj; /* 0x74 */
    u8 pad_8C[0x4E8 - 0x8C];
};

struct fn_16_18CC_lbl_16_bss_220_elem {
    u8 pad_0[0x324];
    u32 unk_324;
    u8 pad_328[0x118];
};

#include "rel/profile/data/task_managers.h"

#include "rel/main_rel/task_manager.h"
extern void fn_1_8F494(Sig_fn_1_8F494_Fn1_8F494_Object *);
extern s32 fn_1_12CB04(s16);
extern void fn_1_48140(int);
extern void fn_1_80F1C(s32, void *);

/* WARNING: compiler-diff device, not original code: 6 diff lines without it: retail keeps d + 0x2B54 in a register (addi + lwzx), propagation folds it into the load */
#pragma opt_propagation off
void fn_16_18CC(void) {
    struct fn_16_18CC_Entry *p;
    /* WARNING: compiler-diff device, not original code: one-field carrier; plain s32 i gives 16 diff lines (callee-saved order), no declaration order of i/idx matches (72 tried) */
    struct { s32 value; } i;
    /* WARNING: compiler-diff device, not original code: one-field carrier; plain s16 idx gives 18 diff lines (callee-saved order) */
    struct { s16 value; } idx;
    struct fn_16_18CC_lbl_16_bss_220_elem *e;
    /* one-member carriers: a constant address in a plain pointer is rematerialised */
    /* WARNING: compiler-diff device, not original code: one-field carrier; a plain pointer rematerialises the constant address (1995 diff lines) */
    struct { struct fn_16_18CC_Entry *value; } ent;
    s32 *handles;
    /* WARNING: compiler-diff device, not original code: carrier; passing &p->obj directly gives 40 diff lines (callee-saved order) */
    Sig_fn_1_8F494_Fn1_8F494_Object * lab_t0;

    if (lbl_16_data_82B00 != -1) {
        fn_1_435C(lbl_16_bss_150);
        fn_1_426C(lbl_16_data_82B00);
        lbl_16_data_82B00 = -1;
    }
    i.value = 0;
    p = (struct fn_16_18CC_Entry *)&lbl_1_bss_8B614;
    idx.value = p->unk_C;
    if (p->unk_58 == 4) {
        lab_t0 = &p->obj;
        fn_1_8F494(lab_t0);
        if (lbl_16_data_82B04 != -1) {
            fn_1_435C(lbl_16_bss_14C);
            fn_1_426C(lbl_16_data_82B04);
            lbl_16_data_82B04 = -1;
        }
        ent.value = (struct fn_16_18CC_Entry *)&lbl_1_bss_8B614;
        handles = lbl_16_data_82B08;
        for (i.value = 0; (s16)i.value < (s16)fn_1_12CB04(idx.value); i.value++) {
            fn_1_8F494(&ent.value[1].obj);
            if (*handles != -1) {
                fn_1_435C(lbl_16_bss_14C);
                fn_1_426C(*handles);
                *handles = -1;
            }
            ent.value++;
            handles++;
        }
        p->unk_58 = 0;
    }
    fn_1_48140(lbl_16_data_82B54[p->unk_C]);
    e = &((struct fn_16_18CC_lbl_16_bss_220_elem *)lbl_16_bss_220)[p->unk_C];
    fn_1_80F1C((s16)e->unk_324, e);
}
/* fzgx:end fn_16_18CC */

/* fzgx:begin fn_16_1A24 noprologue */
#include "rel/profile/profile_state.h"
/* --- rel/profile/fn_16_1A24.c --- */
typedef struct Sig_fn_1_95120_Fn195120Data Sig_fn_1_95120_Fn195120Data;
typedef struct Sig_fn_1_95120_Fn195120Owner Sig_fn_1_95120_Fn195120Owner;
struct Sig_fn_1_95120_Fn195120Data { u8 unk_00[0x4C]; f32 value_50; f32 value_4C; };
struct Sig_fn_1_95120_Fn195120Owner { u8 unk_00[8]; Sig_fn_1_95120_Fn195120Data *data; };
extern int fn_1_41488(StringTable *, const char *);
extern s16 lbl_16_bss_860B8[4];
extern s32 fn_1_95120(Sig_fn_1_95120_Fn195120Owner *);
extern s32 fn_1_FA1A8(u32);
extern void fn_1_933D8(void *, Slot *, u16);
extern void fn_1_A2D84(u32);
/* WARNING: compiler-diff device, not original code: 224 diff lines without it (fn_16_1A24 also compiles under fn_16_18CC's opt_propagation off: 16 diff lines without) */
#pragma opt_common_subs off
/* WARNING: compiler-diff device, not original code: 1509 diff lines without it */
#pragma opt_loop_invariants off
s32 fn_16_1A24(void) {
    struct ProfileState *p_lbl_1_bss_8B614;
    s32 v0;
    u16 *v1;
    u16 *v8;
    s32 v3;
    s32 v4;
    s16 v5;
    s16 v6;
    u8 *v14;
    int v12;
    s32 v13;
    u8 *v10;
    v3 = 0;
    v1 = (u16 *)&lbl_1_bss_9F8;
    v0 = lbl_1_bss_8B614.unk_8 * 20;
    v1 = (u16 *)((u8 *)v1 + v0);
    if (((*(v1 += 4) >> 9) & 1) != 0) {
        fn_1_A2D84(0xA9010200);
        return -1;
    }
    if (((*v1 >> 10) & 1) != 0) {
        fn_1_A2D84(0xA9010100);
        return 1;
    }
    if (((*v1 >> 11) & 1) != 0 && fn_1_FA1A8(lbl_1_bss_8B614.unk_C) == 1) {
        fn_1_A2D84(0xA9010100);
        return 2;
    }
    v8 = (u16 *)((u8 *)&lbl_1_bss_9F8 + v0);
    if (((*(v8 += 9) >> 8) & 1) != 0) v3 = 1;
    if (((*v8 >> 9) & 1) != 0) v3--;
    p_lbl_1_bss_8B614 = &lbl_1_bss_8B614;
    v4 = p_lbl_1_bss_8B614->unk_30 + (s16)v3;
    { s32 result;
      if (v4 > 3) result = 0;
      else { result = 3; if (v4 >= 0) result = v4; }
      p_lbl_1_bss_8B614->unk_30 = result;
    }
    if ((s16)v3 != 0) fn_1_A2D84(0xA9010000);
    v6 = lbl_16_bss_860B8[0] - 10;
    p_lbl_1_bss_8B614 = &lbl_1_bss_8B614;
    v5 = p_lbl_1_bss_8B614->unk_E;
    if (v6 > 0) {
        v3 = 0;
        v1 = (u16 *)((u8 *)&lbl_1_bss_9F8 + v0);
        if (((*(v1 += 8) >> 2) & 1) != 0 || ((*v8 >> 2) & 1) != 0) v3 = 1;
        if (((*v1 >> 3) & 1) != 0 || ((*v8 >> 3) & 1) != 0) v3--;
        v4 = p_lbl_1_bss_8B614->unk_E + (s16)v3;
        if (v4 < 0) v4 = 0;
        else if (v4 > v6) v4 = v6;
        p_lbl_1_bss_8B614->unk_E = v4;
    } else p_lbl_1_bss_8B614->unk_E = 0;
    if (v5 != p_lbl_1_bss_8B614->unk_E) {
        if ((lbl_1_bss_8B614.unk_4C & 0x80000000) == 0) {
            lbl_1_bss_8B614.unk_50u = v3;
            lbl_1_bss_8B614.unk_4C = 0;
            lbl_1_bss_8B614.unk_4C |= 0x80000000;
            lbl_1_bss_8B614.unk_4C |= 0x02000001;
            lbl_1_bss_8B614.unk_52u = 0;
            lbl_1_bss_8B614.unk_54u = v3 * 5;
        }
        fn_1_A2D84(0xA9010000);
    }
    if (*(s16 *)((u8 *)&lbl_1_bss_8B614 + 0x58) == 4) {
        v10 = (u8 *)&lbl_1_bss_8B614 + 0x74;
        if (fn_1_95120((Sig_fn_1_95120_Fn195120Owner *)(v10 + 0x148)) != 0) {
            v12 = fn_1_41488((*(Course **)(v10 + 0x150))->table,
                (const char *)lbl_16_data_82B34[lbl_1_bss_8B614.unk_0]);
            fn_1_933D8((void *)v10, (Slot *)(v10 + 0x148), v12);
            p_lbl_1_bss_8B614 = &lbl_1_bss_8B614;
            v14 = (u8 *)p_lbl_1_bss_8B614;
            for (v13 = 0; (s16)v13 < (s16)fn_1_12CB04(p_lbl_1_bss_8B614->unk_C); v13++) {
                fn_1_933D8((void *)(v14 + 0x55c), (Slot *)(v14 + 0x6a4), v12);
                v14 += 0x4e8;
            }
            lbl_1_bss_8B614.unk_0++;
            lbl_1_bss_8B614.unk_0 &= 7;
        }
    }
    return 0;
}
/* fzgx:end fn_16_1A24 */

/* fzgx:begin fn_16_1D18 noprologue */
#include "rel/profile/profile_modes.h"
#pragma opt_common_subs reset
#pragma opt_loop_invariants reset

/* --- rel/profile/fn_16_1D18.c --- */
struct Entry {
u8 pad0[0x324]; s32 handle; u8 pad328[0x10]; void *objects[5][3]; u8 pad374[8]; u32 items[49];
};
struct Params { s16 a,b; u32 c; u8 d; u8 pad[23]; };
extern u32 lbl_16_bss_B0B4;
extern s32 lbl_16_bss_21C;
extern void fn_16_6B24(void *context);
extern s32 fn_1_80CC4(s32,s32,s32,void *);
extern void fn_80008BEC(void *,int,u32);
extern void fn_1_12AB38(void *);
extern void fn_1_80270(void *,void *);
extern void fn_800713E0(void *,u32);
extern void fn_1_8019C(void *);
extern void fn_1_47F74(s32);
/* WARNING: compiler-diff device, not original code: 1407 diff lines without it (fn_16_1D18 also compiles under fn_16_18CC's opt_propagation off: 1353 diff lines without) */
#pragma opt_common_subs off
void fn_16_1D18(void) {
struct ProfileState *state;
struct Entry *entry;
s16 index;
s32 offset;
struct Params params;
fn_1_435C(lbl_16_bss_150);
fn_1_4A00(1,15,lbl_16_bss_150);
lbl_16_bss_B0B4=0;
lbl_16_data_82B00=fn_1_3F8C("MachineProfileDisp",fn_16_6B24,NULL,8);
state=&lbl_1_bss_8B614;
index=state->unk_C;
lbl_16_bss_21C=-1;
state->unk_10=0.0f;
state->unk_14=0.87843137f;
state->unk_18=-11.0f;
state->unk_1C=0.0f;
state->unk_20=0.87843137f;
state->unk_24=0.0f;
state->unk_28=330;
state->unk_2A=330;
offset=index*0x440;
entry=(struct Entry *)((u8 *)lbl_16_bss_220+offset);
((struct Entry *)((u8 *)lbl_16_bss_220+offset))->handle=(s16)fn_1_80CC4(index,0,0,entry);
fn_80008BEC(&params,0,32);
params.b=index;
params.c=0;
params.d=15;
params.a=index;
fn_1_12AB38(lbl_16_data_82D24);
fn_1_80270(&params,entry);
fn_1_12AB38(lbl_16_data_82D30);
{
struct ProfileState *second = &lbl_1_bss_8B614;
s32 off = state->unk_C*0x440;
u8 *objects = (u8 *)lbl_16_bss_220+0x338;
fn_800713E0(*(void **)(objects+off+second->unk_5Cs*12),((struct Entry *)((u8 *)lbl_16_bss_220+off))->items[second->unk_30]);
fn_1_8019C(*(void **)(objects+state->unk_C*0x440+second->unk_5Cs*12));
}
{
fn_1_47F74(lbl_16_data_82B54[state->unk_C]);
}
lbl_1_bss_8B614.unk_4C=0;
lbl_1_bss_8B614.unk_4C|=0x80000000;
lbl_1_bss_8B614.unk_4C|=0x10000000;
lbl_1_bss_8B614.unk_50u=1;
lbl_1_bss_8B614.unk_52u=0;
lbl_1_bss_8B614.unk_54u=15;
lbl_1_bss_8B614.unk_2C=0;
}
/* fzgx:end fn_16_1D18 */

/* fzgx:begin fn_16_1F1C noprologue */
#pragma opt_propagation reset
#pragma opt_common_subs reset
/* --- rel/profile/fn_16_1F1C.c --- */

extern s16 lbl_1_bss_96A;
extern s32 fn_1_4C10(void);

void fn_16_1F1C(void) {
    struct ProfileState *p;
    s32 v;
    u32 v0;
    s32 b;
    u32 v2;

    if ((s32)lbl_16_bss_21C == -1) {
        fn_1_4C10();
    }
    p = (struct ProfileState *)&lbl_1_bss_8B614;
    v0 = p->unk_4C;
    if ((v0 & 0x80000000) != 0 && (v0 & 0x1) == 0 && (p->unk_4 & 0x10000000) == 0) {
        b = 1;
    } else if (fn_1_4C10() != 0) {
        b = 1;
    } else {
        b = 0;
    }
    if (b == 0) {
        s32 *slot = &lbl_16_bss_21C;
        if ((s32)*slot != -1) {
            v2 = *slot;
            *slot = -1;
            lbl_1_bss_96A = v2;
        } else {
            v = fn_16_20F4();
            if ((s16)v != 0) {
                fn_1_4A00(0, 15, lbl_16_bss_150);
                p->unk_4C = 0;
                p->unk_4C |= 0x80000000;
                lbl_16_bss_B0B4 = 0;
                p->unk_4C |= 0x08000000;
                lbl_1_bss_8B614.unk_50u = 1;
                lbl_1_bss_8B614.unk_52u = 0;
                lbl_1_bss_8B614.unk_54u = 15;
            }
            if ((s16)v == -1) {
                lbl_16_bss_21C = 192;
            }
        }
    }
}
/* fzgx:end fn_16_1F1C */

/* fzgx:begin fn_16_2054 noprologue */
/* --- rel/profile/fn_16_2054.c --- */
struct fn_16_2054_lbl_16_bss_220_0_E1088 {
    u8 pad_0[0x324];
    u32 unk_324;
    u8 pad_328[0x118];
};

struct fn_16_2054_lbl_16_bss_150 {
    u32 unk_0;
};
struct fn_16_2054_lbl_16_bss_220 {
    struct fn_16_2054_lbl_16_bss_220_0_E1088 unk_0[1];
};




void fn_16_2054(void) {
    struct ProfileBss220Elem *temp_r4;

    if (lbl_16_data_82B00 != -1) {
        fn_1_435C(lbl_16_bss_150);
        fn_1_426C(lbl_16_data_82B00);
        lbl_16_data_82B00 = -1;
    }
    fn_1_48140(lbl_16_data_82B54[lbl_1_bss_8B614.unk_C]);
    temp_r4 = &((struct ProfileBss220Elem *)lbl_16_bss_220)[lbl_1_bss_8B614.unk_C];
    fn_1_80F1C(((s16) temp_r4->unk_324), temp_r4);
}
/* fzgx:end fn_16_2054 */

/* fzgx:begin fn_16_20F4 noprologue */
/* --- rel/profile/fn_16_20F4.c --- */
#include "game/pad.h"
struct fn_16_20F4_9F8 {
    u16 unk_0;
    u8 pad_2[0x6];
    u16 unk_8;
    u16 unk_A;
    u8 pad_C[0x6];
    u16 unk_12;
};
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
extern struct fn_16_20F4_A48 lbl_1_bss_A48[];
extern struct fn_16_20F4_BF0 lbl_1_bss_BF0[];
/* WARNING: compiler-diff device, not original code: 14 diff lines without it */
#pragma opt_propagation off
/* WARNING: compiler-diff device, not original code: identity helper; plain pool[n] swaps f0/f1 (4 diff lines), operand-swapped and split spellings also differ */
static inline const f32 *fn_16_20F4_array_read(const f32 *array) { return array; }
s32 fn_16_20F4(void) {
    s32 idx = lbl_1_bss_8B614.unk_8;
    s16 flag = 0;
    s32 a;
    s32 b;
    s32 t;
    f32 v;
    const f32 *pool = lbl_16_rodata_0;
    a = lbl_1_bss_8B614.unk_2A + lbl_1_bss_A48[idx].unk_0 / 20;
    a = (a > 0x168) ? 0 : (a < 0 ? 0x168 : a);
    lbl_1_bss_8B614.unk_2A = a;
    b = lbl_1_bss_8B614.unk_28 + lbl_1_bss_A48[idx].unk_1 / 20;
    b = (b > 0x168) ? 0 : (b < 0 ? 0x168 : b);
    lbl_1_bss_8B614.unk_28 = b;
    v = lbl_1_bss_8B614.unk_18 + (f32)(lbl_1_bss_BF0[idx].unk_C * fn_16_20F4_array_read(pool)[6]);
    v = (v < fn_16_20F4_array_read(pool)[20]) ? fn_16_20F4_array_read(pool)[20]
      : (v > fn_16_20F4_array_read(pool)[21] ? fn_16_20F4_array_read(pool)[21] : v);
    lbl_1_bss_8B614.unk_18 = v;
    if (PAD_BIT(lbl_1_bss_9F8[idx].pressed.buttons, 4)) {
        fn_1_A2D84(0xA9010000);
        lbl_1_bss_8B614.unk_2C = lbl_1_bss_8B614.unk_2C != 1;
    }
    if (PAD_BIT(lbl_1_bss_9F8[idx].repeat.analog, 8)) {
        flag = 1;
    }
    if (PAD_BIT(lbl_1_bss_9F8[idx].repeat.analog, 9)) {
        flag--;
    }
    if (flag != 0) {
        t = lbl_1_bss_8B614.unk_30 + flag;
        t = (t > 3) ? 0 : (t < 0 ? 3 : t);
        lbl_1_bss_8B614.unk_30 = t;
        fn_1_A2D84(0xA9010000);
    }
    if (PAD_BIT(lbl_1_bss_9F8[idx].pressed.buttons, 9)) {
        fn_1_A2D84(0xA9010000 + 0x200);
        return -1;
    }
    return 0;
}
/* fzgx:end fn_16_20F4 */

/* fzgx:begin fn_16_2328 noprologue */
#pragma opt_propagation reset


/* --- rel/profile/fn_16_2328.c --- */

extern void fn_16_6CD8(void *context);

struct fn_16_2328_lbl_16_bss_150 {
    u32 unk_0;
};

void fn_16_2328(void) {
    s32 t2;
    fn_1_435C(lbl_16_bss_150);
    fn_1_4A00(1, 15, lbl_16_bss_150);
    lbl_16_bss_B0B4 = 0;
    t2 = fn_1_3F8C("MovieProfileDisp", fn_16_6CD8, NULL, 8);
    lbl_16_data_82B00 = t2;
    lbl_16_bss_21C = -1;
}
/* fzgx:end fn_16_2328 */

/* fzgx:begin fn_16_23A8 noprologue */
/* --- rel/profile/fn_16_23A8.c --- */


void fn_16_23A8(void) {
    u32 v0;
    s32 r;

    if ((s32)lbl_16_bss_21C == -1) {
        fn_1_4C10();
    }
    v0 = lbl_1_bss_8B614.unk_4C;
    if ((v0 & 0x80000000) != 0 && (v0 & 0x1) == 0
        && (lbl_1_bss_8B614.unk_4 & 0x10000000) == 0) {
        r = 1;
    } else {
        if (fn_1_4C10()) {
            r = 1;
        } else {
            r = 0;
        }
    }
    if (!r) {
        s32 *p = &lbl_16_bss_21C;
        if ((s32)*p != -1) {
            u32 t = *p;
            *p = -1;
            lbl_1_bss_96A = t;
        } else {
            r = fn_16_24FC();
            if ((s16)r != 0) {
                fn_1_4A00(0, 15, lbl_16_bss_150);
                lbl_16_bss_B0B4 = 0;
            }
            if ((s16)r == -1) {
                lbl_16_bss_21C = 192;
            }
        }
    }
}
/* fzgx:end fn_16_23A8 */

/* fzgx:begin fn_16_24A4 noprologue */
#pragma opt_common_subs reset


/* --- rel/profile/fn_16_24A4.c --- */




void fn_16_24A4(void) {
    if (lbl_16_data_82B00 != -1) {
        fn_1_435C(lbl_16_bss_150);
        fn_1_426C(lbl_16_data_82B00);
        lbl_16_data_82B00 = -1;
    }
}
/* fzgx:end fn_16_24A4 */

/* fzgx:begin fn_16_24FC noprologue */
/* --- rel/profile/fn_16_24FC.c --- */


struct fn_16_24FC_lbl_1_bss_9F8_0_E20 {
    u8 pad_0[0x8];
    u16 unk_8;
    u8 pad_A[0xA];
};
struct fn_16_24FC_lbl_1_bss_9F8 {
    struct fn_16_24FC_lbl_1_bss_9F8_0_E20 unk_0[1];
};

s32 fn_16_24FC(void) {
    return (-((lbl_1_bss_9F8[lbl_1_bss_8B614.unk_8].pressed.buttons >> 9) & 0x1));
}
/* fzgx:end fn_16_24FC */

/* fzgx:begin fn_16_2528 noprologue */
/* --- rel/profile/fn_16_2528.c --- */

#include "rel/profile/data/lbl_16_bss_860C0.h"
extern void fn_80074188(u32 left, u32 top, u32 width, u32 height);

void fn_16_2528(void) {
    fn_80074188(lbl_16_bss_860C0.x, lbl_16_bss_860C0.y, lbl_16_bss_860C0.width, lbl_16_bss_860C0.height);
}
/* fzgx:end fn_16_2528 */

/* fzgx:begin fn_16_2560 noprologue */
typedef signed char s8;
typedef signed short s16;
#include "types.h"
#include "font.h"

typedef unsigned char u8;
typedef unsigned short u16;

typedef float f32;
#pragma section code_type ".fzgxpool"
static const u32 fzgx_pool_color_data[1] = {0xffff0000};
__declspec(section ".fzgxpool") static void fzgx_pool_keep1(void) { const u32 *volatile cp; cp = fzgx_pool_color_data; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime2(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 20.0f;
    s = 10.0f;
    s = 0.6000000238418579f;
    s = 456.0f;
    s = 0.125f;
    s = 5.0f;
    s = 1.4444444179534912f;
    s = 1.0f;
    s = 46.0f;
    s = 52.0f;
    s = 0.5f;
    s = 71.0f;
    s = 22.0f;
    s = 98.0f;
    s = 93.38823699951172f;
    s = 0.7686274647712708f;
    s = 0.0f;
    d = 4503601774854144.0;
}
#pragma section code_type ".text"



extern s32 fn_1_A5DC4(void);
extern u16 fn_1_486C4();
extern void fn_1_51678(FontDrawPacket *, u32, s16, s16, s16, s16);
extern int fn_1_4F734(FontDrawPacket *);
extern void fn_1_49410(void);
extern void fn_1_494DC(s16);
extern void fn_1_495B0(u32);
extern void fn_1_49738(void (*)(void));
extern void fn_1_52250(void);
extern void fn_1_49748(f32);
extern void fn_1_4955C(f32,f32);
extern void fn_1_4962C(void);
extern void fn_1_495A0(f32);
extern void fn_1_496FC(f32,f32);
extern void fn_1_49644(void);
extern s16 fn_1_12C930(s16);
extern void fn_1_4AE0C(const char *,...);
extern void fn_1_4965C(u8);
extern void fn_1_4954C(f32);
extern void fn_1_49514(u32 *);
extern void fn_1_495C8(u8);
extern void fn_1_495FC(void);
extern f32 fn_1_4B068(const char *);
extern void fn_1_4A0D8(const char *);
extern char *lbl_1_data_212A8[];
extern char *lbl_1_data_21078[];
struct State { u8 pad[10]; s16 mode; };
extern struct State lbl_1_bss_8B614;
typedef struct Packet { u32 id; f32 x,y,z,s; u8 pad[24]; f32 v; u8 tail[40]; } Packet;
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
static u32 fzgx_pool_data_lbl_16_data_82DB0[94] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0x4E4F2E00, 0x0, 0x4E414D45, 0x0, 0x43484152, 0x41435445, 0x52204C49, 0x53540000,
    0x53656C65, 0x63742061, 0x2050696C, 0x6F742074, 0x6F205669, 0x65772E20, 0x0, 0x8CA982BD,
    0x82A28370, 0x8343838D, 0x83628367, 0x82F09149, 0x82F182C5, 0x82AD82BE, 0x82B382A2, 0x81420000,  /* fzgx-allow: A1 retail data bytes */
    0x50494C4F, 0x54204441, 0x54410000, 0x4D414348, 0x494E4500, 0x4D616368, 0x696E6520, 0x496E7472,
    0x6F647563, 0x74696F6E, 0x73000000, 0x837D8356, 0x83938FD0, 0x89EE0000, 0x56696577, 0x204D6F76,
    0x69650000, 0x8380815B, 0x8372815B, 0x82F08CA9, 0x82E90000, 0x526F7461, 0x74696F6E, 0x0,
    0x89F1935D, 0x0, 0x5A6F6F6D, 0x0, 0x8359815B, 0x83800000, 0x4261636B, 0x0,
    0x96DF82E9, 0x0, 0x4D616465, 0x20427900, 0x90BB8DEC, 0x0, 0x456E6769, 0x6E650000,
    0x83478393, 0x83578393, 0x0, 0x57656967, 0x68740000, 0x918D8F64, 0x97CA0000, 0x426F6479,
    0x20537472, 0x656E6774, 0x68000000, 0x837B8366, 0x834290AB, 0x945C0000, 0x426F6F73, 0x74205374,
    0x72656E67, 0x74680000, 0x8375815B, 0x83588367, 0x90AB945C, 0x0, 0x47726970, 0x20537472,
    0x656E6774, 0x68000000, 0x834F838A, 0x83628376, 0x90AB945C, 0x0
};
static u32 fzgx_pool_data_lbl_16_data_82F28[102] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    (u32)lbl_16_data_82DB0__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82DB0__fzgx_offset_0, (u32)lbl_16_data_82DB8__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0,
    (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82DB8__fzgx_offset_0, (u32)lbl_16_data_82DC0__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0,
    (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82DC0__fzgx_offset_0, (u32)lbl_16_data_82DD0__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82DEC__fzgx_offset_0,
    (u32)lbl_16_data_82E10__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82E10__fzgx_offset_0, (u32)lbl_16_data_82E1C__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0,
    (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82E1C__fzgx_offset_0, (u32)lbl_16_data_82E24__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0,
    (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82E3C__fzgx_offset_0, (u32)lbl_16_data_82E48__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82E54__fzgx_offset_0,
    (u32)lbl_16_data_82E64__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82E70__fzgx_offset_0, (u32)lbl_16_data_82E78__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0,
    (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82E80__fzgx_offset_0, (u32)lbl_16_data_82E88__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0,
    (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82E90__fzgx_offset_0, (u32)lbl_16_data_82E98__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82EA0__fzgx_offset_0,
    (u32)lbl_16_data_82EA8__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82EB0__fzgx_offset_0, (u32)lbl_16_data_82EBC__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0,
    (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82EC4__fzgx_offset_0, (u32)lbl_16_data_82ECC__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0,
    (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82EDC__fzgx_offset_0, (u32)lbl_16_data_82EE8__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82EF8__fzgx_offset_0,
    (u32)lbl_16_data_82F08__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82F18__fzgx_offset_0
};
static u32 fzgx_pool_data_lbl_16_data_830C0[217] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0x6500, 0x6501, 0x6502, 0x6503, 0x6D00, 0x6D01, 0x6D02, 0x6D03,
    0x8000, 0x8001, 0x8002, 0x8003, 0x5800, 0x5801, 0x5802, 0x5803,
    0x6900, 0x6901, 0x6902, 0x6903, 0x7500, 0x7501, 0x7502, 0x7503,
    0x6400, 0x6401, 0x6402, 0x6403, 0x7400, 0x7401, 0x7402, 0x7403,
    0x6300, 0x6301, 0x6302, 0x6303, 0x6C00, 0x6C01, 0x6C02, 0x6C03,
    0x5A00, 0x5A01, 0x5A02, 0x5A03, 0x6E00, 0x6E01, 0x6E02, 0x6E03,
    0x8200, 0x8201, 0x8202, 0x8203, 0x6B00, 0x6B01, 0x6B02, 0x6B03,
    0x7900, 0x7901, 0x7902, 0x7903, 0x6800, 0x6801, 0x6802, 0x6803,
    0x6A00, 0x6A01, 0x6A02, 0x6A03, 0x5900, 0x5901, 0x5902, 0x5903,
    0x6F00, 0x6F01, 0x6F02, 0x6F03, 0x5700, 0x5701, 0x5702, 0x5703,
    0x7200, 0x7201, 0x7202, 0x7203, 0x7E00, 0x7E01, 0x7E02, 0x7E03,
    0x7300, 0x7301, 0x7302, 0x7303, 0x7100, 0x7101, 0x7102, 0x7103,
    0x5B00, 0x5B01, 0x5B02, 0x5B03, 0x8100, 0x8101, 0x8102, 0x8103,
    0x6200, 0x6201, 0x6202, 0x6203, 0x7A00, 0x7A01, 0x7A02, 0x7A03,
    0x5D00, 0x5D01, 0x5D02, 0x5D03, 0x7C00, 0x7C01, 0x7C02, 0x7C03,
    0x5C00, 0x5C01, 0x5C02, 0x5C03, 0x6100, 0x6101, 0x6102, 0x6103,
    0x6000, 0x6001, 0x6002, 0x6003, 0x5E00, 0x5E01, 0x5E02, 0x5E03,
    0x7F00, 0x7F01, 0x7F02, 0x7F03, 0x5F00, 0x5F01, 0x5F02, 0x5F03,
    0x7700, 0x7701, 0x7702, 0x7703, 0x7000, 0x7001, 0x7002, 0x7003,
    0x7600, 0x7601, 0x7602, 0x7603, 0x7800, 0x7801, 0x7802, 0x7803,
    0x7D00, 0x7D01, 0x7D02, 0x7D03, 0x6700, 0x6701, 0x6702, 0x6703,
    0x7B00, 0x7B01, 0x7B02, 0x7B03, 0x6600, 0x6601, 0x6602, 0x6603,
    0x4A00, 0x5400, 0x3800, 0x3E00, 0x3700, 0x5500, 0x3000, 0x3500,
    0x3A00, 0x4000, 0x4400, 0x5000, 0x3300, 0x2E00, 0x3100, 0x4F00,
    0x3900, 0x3D00, 0x4C00, 0x3F00, 0x4800, 0x5200, 0x4500, 0x5300,
    0x3C00, 0x5600, 0x4300, 0x4200, 0x3200, 0x2F00, 0x3400, 0x3600,
    0x4D00, 0x4600, 0x4100, 0x5100, 0x4E00, 0x4700, 0x3B00, 0x4B00,
    0x4900
};
static u32 fzgx_pool_data_lbl_16_data_82DB0_674[2] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0x25732530, 0x32640000
};
static u32 fzgx_pool_data_lbl_16_data_82DB0_67C[1] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0x81F40000
};

extern const Packet lbl_1_rodata_26F8;

static const f32 prime1=20.0f, prime2=10.0f, prime3=0.6f, prime4=456.0f, prime5=0.125f, prime6=5.0f, prime7=1.4444444f, prime8=1.0f, prime9=46.0f, prime10=52.0f, prime11=0.5f, prime12=71.0f, prime13=22.0f, prime14=98.0f, prime15=93.388237f, prime16=0.76862746f;
/* The name of the car with the given id in a per-car name table. */
static inline char *profile_car_name(char **table, s16 car) { return table[fn_1_12C930(car)]; }
void fn_16_2560(s16 input) {
s16 a=0;
s16 b=0;

Packet p;
u32 color;
s32 x;
struct State *state;
s16 arg=input;
if ((s8)fn_1_A5DC4()) { a=94; b=110; }
p=lbl_1_rodata_26F8;
p.id=0x9305; p.x=-b; p.y=((1)==1?20.0f:(1)==2?10.0f:(1)==3?0.6f:(1)==4?456.0f:(1)==5?0.125f:(1)==6?5.0f:(1)==7?1.4444444f:(1)==8?1.0f:(1)==9?46.0f:(1)==10?52.0f:(1)==11?0.5f:(1)==12?71.0f:(1)==13?22.0f:(1)==14?98.0f:(1)==15?93.388237f:0.76862746f) ; p.z=((2)==1?20.0f:(2)==2?10.0f:(2)==3?0.6f:(2)==4?456.0f:(2)==5?0.125f:(2)==6?5.0f:(2)==7?1.4444444f:(2)==8?1.0f:(2)==9?46.0f:(2)==10?52.0f:(2)==11?0.5f:(2)==12?71.0f:(2)==13?22.0f:(2)==14?98.0f:(2)==15?93.388237f:0.76862746f) ; p.v=((3)==1?20.0f:(3)==2?10.0f:(3)==3?0.6f:(3)==4?456.0f:(3)==5?0.125f:(3)==6?5.0f:(3)==7?1.4444444f:(3)==8?1.0f:(3)==9?46.0f:(3)==10?52.0f:(3)==11?0.5f:(3)==12?71.0f:(3)==13?22.0f:(3)==14?98.0f:(3)==15?93.388237f:0.76862746f) ;
fn_1_51678((FontDrawPacket *)&p,p.id,0,0,8,fn_1_486C4());
p.s *= (((4)==1?20.0f:(4)==2?10.0f:(4)==3?0.6f:(4)==4?456.0f:(4)==5?0.125f:(4)==6?5.0f:(4)==7?1.4444444f:(4)==8?1.0f:(4)==9?46.0f:(4)==10?52.0f:(4)==11?0.5f:(4)==12?71.0f:(4)==13?22.0f:(4)==14?98.0f:(4)==15?93.388237f:0.76862746f) +b*2)/8.0f;
fn_1_4F734((FontDrawPacket *)&p);
p=lbl_1_rodata_26F8;
p.id=0x9305; p.x=b+456; p.y=((1)==1?20.0f:(1)==2?10.0f:(1)==3?0.6f:(1)==4?456.0f:(1)==5?0.125f:(1)==6?5.0f:(1)==7?1.4444444f:(1)==8?1.0f:(1)==9?46.0f:(1)==10?52.0f:(1)==11?0.5f:(1)==12?71.0f:(1)==13?22.0f:(1)==14?98.0f:(1)==15?93.388237f:0.76862746f) ; p.z=((2)==1?20.0f:(2)==2?10.0f:(2)==3?0.6f:(2)==4?456.0f:(2)==5?0.125f:(2)==6?5.0f:(2)==7?1.4444444f:(2)==8?1.0f:(2)==9?46.0f:(2)==10?52.0f:(2)==11?0.5f:(2)==12?71.0f:(2)==13?22.0f:(2)==14?98.0f:(2)==15?93.388237f:0.76862746f) ; p.v=((3)==1?20.0f:(3)==2?10.0f:(3)==3?0.6f:(3)==4?456.0f:(3)==5?0.125f:(3)==6?5.0f:(3)==7?1.4444444f:(3)==8?1.0f:(3)==9?46.0f:(3)==10?52.0f:(3)==11?0.5f:(3)==12?71.0f:(3)==13?22.0f:(3)==14?98.0f:(3)==15?93.388237f:0.76862746f) ;
fn_1_51678((FontDrawPacket *)&p,p.id,8,0,24,fn_1_486C4());
fn_1_4F734((FontDrawPacket *)&p);
p=lbl_1_rodata_26F8;
p.id=0x9305; p.x=b+480; p.y=((1)==1?20.0f:(1)==2?10.0f:(1)==3?0.6f:(1)==4?456.0f:(1)==5?0.125f:(1)==6?5.0f:(1)==7?1.4444444f:(1)==8?1.0f:(1)==9?46.0f:(1)==10?52.0f:(1)==11?0.5f:(1)==12?71.0f:(1)==13?22.0f:(1)==14?98.0f:(1)==15?93.388237f:0.76862746f) ; p.z=((2)==1?20.0f:(2)==2?10.0f:(2)==3?0.6f:(2)==4?456.0f:(2)==5?0.125f:(2)==6?5.0f:(2)==7?1.4444444f:(2)==8?1.0f:(2)==9?46.0f:(2)==10?52.0f:(2)==11?0.5f:(2)==12?71.0f:(2)==13?22.0f:(2)==14?98.0f:(2)==15?93.388237f:0.76862746f) ; p.v=((3)==1?20.0f:(3)==2?10.0f:(3)==3?0.6f:(3)==4?456.0f:(3)==5?0.125f:(3)==6?5.0f:(3)==7?1.4444444f:(3)==8?1.0f:(3)==9?46.0f:(3)==10?52.0f:(3)==11?0.5f:(3)==12?71.0f:(3)==13?22.0f:(3)==14?98.0f:(3)==15?93.388237f:0.76862746f) ;
fn_1_51678((FontDrawPacket *)&p,p.id,32,0,8,fn_1_486C4());
p.s *= ((1)==1?20.0f:(1)==2?10.0f:(1)==3?0.6f:(1)==4?456.0f:(1)==5?0.125f:(1)==6?5.0f:(1)==7?1.4444444f:(1)==8?1.0f:(1)==9?46.0f:(1)==10?52.0f:(1)==11?0.5f:(1)==12?71.0f:(1)==13?22.0f:(1)==14?98.0f:(1)==15?93.388237f:0.76862746f) ;
fn_1_4F734((FontDrawPacket *)&p);
fn_1_49410(); fn_1_494DC(5); fn_1_495B0(0x80000000);
fn_1_49738(fn_1_52250); fn_1_49748(((6)==1?20.0f:(6)==2?10.0f:(6)==3?0.6f:(6)==4?456.0f:(6)==5?0.125f:(6)==6?5.0f:(6)==7?1.4444444f:(6)==8?1.0f:(6)==9?46.0f:(6)==10?52.0f:(6)==11?0.5f:(6)==12?71.0f:(6)==13?22.0f:(6)==14?98.0f:(6)==15?93.388237f:0.76862746f) ); fn_1_4955C(((7)==1?20.0f:(7)==2?10.0f:(7)==3?0.6f:(7)==4?456.0f:(7)==5?0.125f:(7)==6?5.0f:(7)==7?1.4444444f:(7)==8?1.0f:(7)==9?46.0f:(7)==10?52.0f:(7)==11?0.5f:(7)==12?71.0f:(7)==13?22.0f:(7)==14?98.0f:(7)==15?93.388237f:0.76862746f) ,((7)==1?20.0f:(7)==2?10.0f:(7)==3?0.6f:(7)==4?456.0f:(7)==5?0.125f:(7)==6?5.0f:(7)==7?1.4444444f:(7)==8?1.0f:(7)==9?46.0f:(7)==10?52.0f:(7)==11?0.5f:(7)==12?71.0f:(7)==13?22.0f:(7)==14?98.0f:(7)==15?93.388237f:0.76862746f) );
fn_1_4962C(); fn_1_495A0(((8)==1?20.0f:(8)==2?10.0f:(8)==3?0.6f:(8)==4?456.0f:(8)==5?0.125f:(8)==6?5.0f:(8)==7?1.4444444f:(8)==8?1.0f:(8)==9?46.0f:(8)==10?52.0f:(8)==11?0.5f:(8)==12?71.0f:(8)==13?22.0f:(8)==14?98.0f:(8)==15?93.388237f:0.76862746f) );
fn_1_496FC((24-a),((9)==1?20.0f:(9)==2?10.0f:(9)==3?0.6f:(9)==4?456.0f:(9)==5?0.125f:(9)==6?5.0f:(9)==7?1.4444444f:(9)==8?1.0f:(9)==9?46.0f:(9)==10?52.0f:(9)==11?0.5f:(9)==12?71.0f:(9)==13?22.0f:(9)==14?98.0f:(9)==15?93.388237f:0.76862746f) );
state=&lbl_1_bss_8B614;
if(state->mode!=5) fn_1_496FC((24-a),((10)==1?20.0f:(10)==2?10.0f:(10)==3?0.6f:(10)==4?456.0f:(10)==5?0.125f:(10)==6?5.0f:(10)==7?1.4444444f:(10)==8?1.0f:(10)==9?46.0f:(10)==10?52.0f:(10)==11?0.5f:(10)==12?71.0f:(10)==13?22.0f:(10)==14?98.0f:(10)==15?93.388237f:0.76862746f) );
if(arg==9) fn_1_49644();
fn_1_4AE0C(profile_car_name(lbl_1_data_212A8, arg));
if(state->mode==5) {
fn_1_49410(); fn_1_495B0(0x80000000); fn_1_4965C(2);
fn_1_4955C(((11)==1?20.0f:(11)==2?10.0f:(11)==3?0.6f:(11)==4?456.0f:(11)==5?0.125f:(11)==6?5.0f:(11)==7?1.4444444f:(11)==8?1.0f:(11)==9?46.0f:(11)==10?52.0f:(11)==11?0.5f:(11)==12?71.0f:(11)==13?22.0f:(11)==14?98.0f:(11)==15?93.388237f:0.76862746f) ,((11)==1?20.0f:(11)==2?10.0f:(11)==3?0.6f:(11)==4?456.0f:(11)==5?0.125f:(11)==6?5.0f:(11)==7?1.4444444f:(11)==8?1.0f:(11)==9?46.0f:(11)==10?52.0f:(11)==11?0.5f:(11)==12?71.0f:(11)==13?22.0f:(11)==14?98.0f:(11)==15?93.388237f:0.76862746f) ); fn_1_495A0(((8)==1?20.0f:(8)==2?10.0f:(8)==3?0.6f:(8)==4?456.0f:(8)==5?0.125f:(8)==6?5.0f:(8)==7?1.4444444f:(8)==8?1.0f:(8)==9?46.0f:(8)==10?52.0f:(8)==11?0.5f:(8)==12?71.0f:(8)==13?22.0f:(8)==14?98.0f:(8)==15?93.388237f:0.76862746f) ); fn_1_496FC((24-a),((12)==1?20.0f:(12)==2?10.0f:(12)==3?0.6f:(12)==4?456.0f:(12)==5?0.125f:(12)==6?5.0f:(12)==7?1.4444444f:(12)==8?1.0f:(12)==9?46.0f:(12)==10?52.0f:(12)==11?0.5f:(12)==12?71.0f:(12)==13?22.0f:(12)==14?98.0f:(12)==15?93.388237f:0.76862746f) );
fn_1_4AE0C(profile_car_name(lbl_1_data_21078, arg));
}
fn_1_49410(); fn_1_494DC(5); fn_1_495B0(0x80000000);
fn_1_49738(fn_1_52250); fn_1_49748(((6)==1?20.0f:(6)==2?10.0f:(6)==3?0.6f:(6)==4?456.0f:(6)==5?0.125f:(6)==6?5.0f:(6)==7?1.4444444f:(6)==8?1.0f:(6)==9?46.0f:(6)==10?52.0f:(6)==11?0.5f:(6)==12?71.0f:(6)==13?22.0f:(6)==14?98.0f:(6)==15?93.388237f:0.76862746f) ); fn_1_4955C(((8)==1?20.0f:(8)==2?10.0f:(8)==3?0.6f:(8)==4?456.0f:(8)==5?0.125f:(8)==6?5.0f:(8)==7?1.4444444f:(8)==8?1.0f:(8)==9?46.0f:(8)==10?52.0f:(8)==11?0.5f:(8)==12?71.0f:(8)==13?22.0f:(8)==14?98.0f:(8)==15?93.388237f:0.76862746f) ,((8)==1?20.0f:(8)==2?10.0f:(8)==3?0.6f:(8)==4?456.0f:(8)==5?0.125f:(8)==6?5.0f:(8)==7?1.4444444f:(8)==8?1.0f:(8)==9?46.0f:(8)==10?52.0f:(8)==11?0.5f:(8)==12?71.0f:(8)==13?22.0f:(8)==14?98.0f:(8)==15?93.388237f:0.76862746f) );
fn_1_4962C(); fn_1_495A0(((8)==1?20.0f:(8)==2?10.0f:(8)==3?0.6f:(8)==4?456.0f:(8)==5?0.125f:(8)==6?5.0f:(8)==7?1.4444444f:(8)==8?1.0f:(8)==9?46.0f:(8)==10?52.0f:(8)==11?0.5f:(8)==12?71.0f:(8)==13?22.0f:(8)==14?98.0f:(8)==15?93.388237f:0.76862746f) ); fn_1_4954C(((6)==1?20.0f:(6)==2?10.0f:(6)==3?0.6f:(6)==4?456.0f:(6)==5?0.125f:(6)==6?5.0f:(6)==7?1.4444444f:(6)==8?1.0f:(6)==9?46.0f:(6)==10?52.0f:(6)==11?0.5f:(6)==12?71.0f:(6)==13?22.0f:(6)==14?98.0f:(6)==15?93.388237f:0.76862746f) );
fn_1_496FC(a+616,((13)==1?20.0f:(13)==2?10.0f:(13)==3?0.6f:(13)==4?456.0f:(13)==5?0.125f:(13)==6?5.0f:(13)==7?1.4444444f:(13)==8?1.0f:(13)==9?46.0f:(13)==10?52.0f:(13)==11?0.5f:(13)==12?71.0f:(13)==13?22.0f:(13)==14?98.0f:(13)==15?93.388237f:0.76862746f) );
color=fzgx_pool_color_data[0]; fn_1_49514(&color); fn_1_495C8(2);
fn_1_4AE0C(((char *)fzgx_pool_data_lbl_16_data_82DB0_674),((char **)(((char *)fzgx_pool_data_lbl_16_data_82F28)))[state->mode],arg==30?0:arg>30?arg:arg+1);
fn_1_49410(); fn_1_495B0(0x80000000); fn_1_4965C(2); fn_1_4955C(((11)==1?20.0f:(11)==2?10.0f:(11)==3?0.6f:(11)==4?456.0f:(11)==5?0.125f:(11)==6?5.0f:(11)==7?1.4444444f:(11)==8?1.0f:(11)==9?46.0f:(11)==10?52.0f:(11)==11?0.5f:(11)==12?71.0f:(11)==13?22.0f:(11)==14?98.0f:(11)==15?93.388237f:0.76862746f) ,((11)==1?20.0f:(11)==2?10.0f:(11)==3?0.6f:(11)==4?456.0f:(11)==5?0.125f:(11)==6?5.0f:(11)==7?1.4444444f:(11)==8?1.0f:(11)==9?46.0f:(11)==10?52.0f:(11)==11?0.5f:(11)==12?71.0f:(11)==13?22.0f:(11)==14?98.0f:(11)==15?93.388237f:0.76862746f) );
fn_1_495FC(); fn_1_495A0(((8)==1?20.0f:(8)==2?10.0f:(8)==3?0.6f:(8)==4?456.0f:(8)==5?0.125f:(8)==6?5.0f:(8)==7?1.4444444f:(8)==8?1.0f:(8)==9?46.0f:(8)==10?52.0f:(8)==11?0.5f:(8)==12?71.0f:(8)==13?22.0f:(8)==14?98.0f:(8)==15?93.388237f:0.76862746f) ); fn_1_4954C(((6)==1?20.0f:(6)==2?10.0f:(6)==3?0.6f:(6)==4?456.0f:(6)==5?0.125f:(6)==6?5.0f:(6)==7?1.4444444f:(6)==8?1.0f:(6)==9?46.0f:(6)==10?52.0f:(6)==11?0.5f:(6)==12?71.0f:(6)==13?22.0f:(6)==14?98.0f:(6)==15?93.388237f:0.76862746f) );
x=a+624;
fn_1_496FC(x,((14)==1?20.0f:(14)==2?10.0f:(14)==3?0.6f:(14)==4?456.0f:(14)==5?0.125f:(14)==6?5.0f:(14)==7?1.4444444f:(14)==8?1.0f:(14)==9?46.0f:(14)==10?52.0f:(14)==11?0.5f:(14)==12?71.0f:(14)==13?22.0f:(14)==14?98.0f:(14)==15?93.388237f:0.76862746f) ); fn_1_495C8(2);
switch(state->mode) {
case 5:
fn_1_4AE0C(profile_car_name(lbl_1_data_21078, arg));
fn_1_496FC(x-fn_1_4B068(profile_car_name(lbl_1_data_21078, arg)),((15)==1?20.0f:(15)==2?10.0f:(15)==3?0.6f:(15)==4?456.0f:(15)==5?0.125f:(15)==6?5.0f:(15)==7?1.4444444f:(15)==8?1.0f:(15)==9?46.0f:(15)==10?52.0f:(15)==11?0.5f:(15)==12?71.0f:(15)==13?22.0f:(15)==14?98.0f:(15)==15?93.388237f:0.76862746f) );
break;
case 0:
default:
fn_1_4AE0C(profile_car_name(lbl_1_data_212A8, arg));
fn_1_496FC(x-fn_1_4B068(profile_car_name(lbl_1_data_212A8, arg)),((15)==1?20.0f:(15)==2?10.0f:(15)==3?0.6f:(15)==4?456.0f:(15)==5?0.125f:(15)==6?5.0f:(15)==7?1.4444444f:(15)==8?1.0f:(15)==9?46.0f:(15)==10?52.0f:(15)==11?0.5f:(15)==12?71.0f:(15)==13?22.0f:(15)==14?98.0f:(15)==15?93.388237f:0.76862746f) );
break;
}
fn_1_4955C(((16)==1?20.0f:(16)==2?10.0f:(16)==3?0.6f:(16)==4?456.0f:(16)==5?0.125f:(16)==6?5.0f:(16)==7?1.4444444f:(16)==8?1.0f:(16)==9?46.0f:(16)==10?52.0f:(16)==11?0.5f:(16)==12?71.0f:(16)==13?22.0f:(16)==14?98.0f:(16)==15?93.388237f:0.76862746f) ,((16)==1?20.0f:(16)==2?10.0f:(16)==3?0.6f:(16)==4?456.0f:(16)==5?0.125f:(16)==6?5.0f:(16)==7?1.4444444f:(16)==8?1.0f:(16)==9?46.0f:(16)==10?52.0f:(16)==11?0.5f:(16)==12?71.0f:(16)==13?22.0f:(16)==14?98.0f:(16)==15?93.388237f:0.76862746f) ); fn_1_4A0D8(((char *)fzgx_pool_data_lbl_16_data_82DB0_67C));
}
/* fzgx:end fn_16_2560 */

/* fzgx:begin fn_16_2B68 noprologue */
#include "types.h"
#include "font.h"
#pragma section code_type ".fzgxpool"
static const u32 fzgx_pool_table1[1] = {0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep1(void) { const u32 *volatile cp; cp = fzgx_pool_table1; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime2(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 20.0f;
    s = 10.0f;
    s = 0.6000000238418579f;
    s = 456.0f;
    s = 0.125f;
    s = 5.0f;
    s = 1.4444444179534912f;
    s = 1.0f;
    s = 46.0f;
    s = 52.0f;
    s = 0.5f;
    s = 71.0f;
    s = 22.0f;
    s = 98.0f;
    s = 93.38823699951172f;
    s = 0.7686274647712708f;
}
static const u32 fzgx_pool_table3[1] = {0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep3(void) { const u32 *volatile cp; cp = fzgx_pool_table3; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime4(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 4503601774854144.0;
}
static const u32 fzgx_pool_table5[1] = {0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep5(void) { const u32 *volatile cp; cp = fzgx_pool_table5; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime6(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.0f;
    s = 32.0f;
    s = 28.0f;
    s = 69.0f;
    s = 338.0f;
    s = 504.0f;
    s = 24.0f;
    s = 8.0f;
    s = 0.7777777910232544f;
    s = 79.0f;
    s = 343.0f;
    s = 155.0f;
    s = 365.0f;
}
#pragma section code_type ".text"

#define CLAMP01(v) (((v) < 0.0f) ? 0.0f : (((v) > 1.0f) ? 1.0f : (v)))

struct fn_16_2B68_lbl_1_bss_8B614 {
    u8 pad_0[0xA];
    s16 unk_A;
    u8 pad_C[0x40];
    u32 unk_4C;
    u8 pad_50[0x2];
    s16 unk_52;
    s16 unk_54;
};
struct fn_16_2B68_lbl_16_data_82F28 {
    const char *unk_0[6];
    const char *unk_18[1];
};

extern struct fn_16_2B68_lbl_16_data_82F28 lbl_16_data_82F28;
extern struct fn_16_2B68_lbl_1_bss_8B614 lbl_1_bss_8B614;
extern char lbl_16_data_83430[];
extern char *lbl_1_data_212A8[];
extern const FontDrawPacket lbl_1_rodata_26F8;
extern void fn_1_52250(void);
extern void fn_1_50190(FontDrawPacket *, f32, f32, f32, f32, f32, f32);
extern void fn_1_49410(void);
extern void fn_1_494DC(s16);
extern void fn_1_495B0(u32);
extern void fn_1_49738(void (*)(void));
extern void fn_1_49748(f32);
extern void fn_1_4955C(f32, f32);
extern void fn_1_4962C(void);
extern void fn_1_495A0(f32);
extern void fn_1_496FC(f32, f32);
extern void fn_1_49514(u32 *);
extern void fn_1_4954C(f32);
extern void fn_1_49644(void);
extern s16 fn_1_12C930(s16);

void fn_16_2B68(s16 index) {
    FontDrawPacket packet;
    u32 color;
    f32 alpha;
    f32 ratio;
    f32 t0;
    f32 t1;
    s16 width;

    if (lbl_1_bss_8B614.unk_4C & 0x80000000) {
        /* the divide by 2.0f becomes a multiply by the pooled 0.5 */
        ratio = lbl_1_bss_8B614.unk_52 / (lbl_1_bss_8B614.unk_54 / 2.0f);
        t0 = CLAMP01(ratio);
        ratio = (lbl_1_bss_8B614.unk_52 - lbl_1_bss_8B614.unk_54 / 2.0f) / (lbl_1_bss_8B614.unk_54 / 2.0f);
        t1 = CLAMP01(ratio);
        if (lbl_1_bss_8B614.unk_4C & 0x10000000) {
            alpha = t1;
            width = (32.0f + (f32) (28.0f * t0));
        } else if (lbl_1_bss_8B614.unk_4C & 0x08000000) {
            width = (32.0f + (f32) (28.0f * (1.0f - t1)));
            alpha = 1.0f - t0;
        } else {
            alpha = 1.0f;
            width = 60;
        }
    } else {
        width = 60;
        alpha = 1.0f;
    }

    packet = lbl_1_rodata_26F8;
    packet.image = 0x9306;
    packet.x = 69.0f;
    packet.y = 338.0f;
    packet.z = 10.0f;
    packet.alpha = 0.6f;
    fn_1_50190(&packet, 504.0f, width, 5.0f, 5.0f, 24.0f, 8.0f);

    fn_1_49410();
    fn_1_494DC(5);
    fn_1_495B0(0x80000000);
    fn_1_49738(fn_1_52250);
    fn_1_49748(5.0f);
    fn_1_4955C(0.7777778f, 0.7777778f);
    fn_1_4962C();
    color = fzgx_pool_table5[0];
    fn_1_49514(&color);
    fn_1_496FC(79.0f, 343.0f);
    fn_1_4954C(5.0f);
    fn_1_4AE0C(lbl_16_data_82F28.unk_0[lbl_1_bss_8B614.unk_A]);
    fn_1_496FC(155.0f, 343.0f);
    fn_1_4AE0C(lbl_16_data_82F28.unk_18[lbl_1_bss_8B614.unk_A]);

    fn_1_49410();
    fn_1_494DC(5);
    fn_1_495B0(0x80000000);
    fn_1_49738(fn_1_52250);
    fn_1_49748(5.0f);
    fn_1_4955C(1.4444444f, 1.4444444f);
    fn_1_4962C();
    fn_1_495A0(alpha);
    fn_1_496FC(79.0f, 365.0f);
    fn_1_4AE0C(lbl_16_data_83430, (index == 30) ? 0 : ((index > 30) ? index : index + 1));
    fn_1_496FC(155.0f, 365.0f);
    if (index == 9) {
        fn_1_49644();
    }
    fn_1_4AE0C(lbl_1_data_212A8[fn_1_12C930(index)]);
}
/* fzgx:end fn_16_2B68 */

/* fzgx:begin fn_16_2EEC noprologue */
#include "rel/main_rel/car_name.h"
#include "types.h"
#include "font.h"
#pragma section code_type ".fzgxpool"
static const u32 fzgx_pool_table1[1] = {0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep1(void) { const u32 *volatile cp; cp = fzgx_pool_table1; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime2(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 20.0f;
    s = 10.0f;
    s = 0.6000000238418579f;
    s = 456.0f;
    s = 0.125f;
    s = 5.0f;
    s = 1.4444444179534912f;
    s = 1.0f;
    s = 46.0f;
    s = 52.0f;
    s = 0.5f;
    s = 71.0f;
    s = 22.0f;
    s = 98.0f;
    s = 93.38823699951172f;
    s = 0.7686274647712708f;
}
static const u32 fzgx_pool_table3[1] = {0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep3(void) { const u32 *volatile cp; cp = fzgx_pool_table3; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime4(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 4503601774854144.0;
}
static const u32 fzgx_pool_table5[1] = {0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep5(void) { const u32 *volatile cp; cp = fzgx_pool_table5; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime6(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.0f;
    s = 32.0f;
    s = 28.0f;
    s = 69.0f;
    s = 338.0f;
    s = 504.0f;
    s = 24.0f;
    s = 8.0f;
    s = 0.7777777910232544f;
    s = 79.0f;
    s = 343.0f;
    s = 155.0f;
    s = 365.0f;
}
static const u32 fzgx_pool_table7[1] = {0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep7(void) { const u32 *volatile cp; cp = fzgx_pool_table7; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime8(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 44.0f;
    s = 248.0f;
    s = 6.0f;
}
#pragma section code_type ".text"

#define CLAMP01(v) (((v) < 0.0f) ? 0.0f : (((v) > 1.0f) ? 1.0f : (v)))

struct fn_16_2EEC_lbl_1_bss_8B614 {
    u8 pad_0[0xA];
    s16 unk_A;
    u8 pad_C[0x40];
    u32 unk_4C;
    u8 pad_50[0x2];
    s16 unk_52;
    s16 unk_54;
};
struct fn_16_2EEC_lbl_16_data_82F28 {
    u8 pad_0[0x78];
    const char *unk_78[1];
};

extern struct fn_16_2EEC_lbl_16_data_82F28 lbl_16_data_82F28;
extern struct fn_16_2EEC_lbl_1_bss_8B614 lbl_1_bss_8B614;
extern u32 lbl_16_data_83380[44];
extern const FontDrawPacket lbl_1_rodata_26F8;
extern void fn_1_52250(void);
extern void fn_1_50190(FontDrawPacket *, f32, f32, f32, f32, f32, f32);
extern void fn_1_49410(void);
extern void fn_1_494DC(s16);
extern void fn_1_495B0(u32);
extern void fn_1_49738(u32);
extern void fn_1_49748(f32);
extern void fn_1_4955C(f32, f32);
extern void fn_1_4962C(void);
extern void fn_1_495A0(f32);
extern void fn_1_496FC(f32, f32);
extern void fn_1_49514(u32 *);
extern void fn_1_4954C(f32);
extern void fn_1_4965C(u8);
extern void fn_1_495C8(u8);

void fn_16_2EEC(s16 index, s16 x, s16 y) {
    FontDrawPacket packet;
    u32 buf[16];
    u32 color;
    f32 alpha;
    f32 ratio;
    f32 t0;
    f32 t1;
    s16 width;

    if (lbl_1_bss_8B614.unk_4C & 0x80000000) {
        /* the divide by 2.0f becomes a multiply by the pooled 0.5 */
        ratio = lbl_1_bss_8B614.unk_52 / (lbl_1_bss_8B614.unk_54 / 2.0f);
        t0 = CLAMP01(ratio);
        ratio = (lbl_1_bss_8B614.unk_52 - lbl_1_bss_8B614.unk_54 / 2.0f) / (lbl_1_bss_8B614.unk_54 / 2.0f);
        t1 = CLAMP01(ratio);
        if (lbl_1_bss_8B614.unk_4C & 0x10000000) {
            alpha = t1;
            width = (32.0f + (f32) (44.0f * t0));
        } else if (lbl_1_bss_8B614.unk_4C & 0x08000000) {
            width = (32.0f + (f32) (44.0f * (1.0f - t1)));
            alpha = 1.0f - t0;
        } else {
            alpha = 1.0f;
            width = 0x4C;
        }
    } else {
        width = 0x4C;
        alpha = 1.0f;
    }

    packet = lbl_1_rodata_26F8;
    packet.image = 0x9306;
    packet.x = x;
    packet.y = y;
    packet.z = 1.0f;
    packet.alpha = 0.6f;
    fn_1_50190(&packet, 248.0f, width, 5.0f, 5.0f, 24.0f, 8.0f);

    fn_1_49410();
    fn_1_494DC(5);
    fn_1_495B0(0x80000000);
    fn_1_49738((u32) fn_1_52250);
    fn_1_49748(5.0f);
    fn_1_4955C(0.7777778f, 0.7777778f);
    fn_1_4962C();
    fn_1_495A0(1.0f);
    fn_1_496FC(x + 10, y + 5);
    color = fzgx_pool_table7[0];
    fn_1_49514(&color);
    fn_1_4954C(0.5f);
    fn_1_4AE0C(lbl_16_data_82F28.unk_78[lbl_1_bss_8B614.unk_A]);

    packet = lbl_1_rodata_26F8;
    packet.image = lbl_16_data_83380[index];
    packet.x = x + 0x7C;
    packet.y = y + 0x29;
    if (lbl_1_bss_8B614.unk_A != 5) {
        packet.y += 6.0f;
    }
    packet.alpha = alpha;
    packet.z = 0.5f;
    packet.flags = 10;
    fn_1_4F734(&packet);

    if (lbl_1_bss_8B614.unk_A == 5) {
        fn_1_49410();
        fn_1_495B0(0x80000000);
        fn_1_4965C(2);
        fn_1_4955C(0.5f, 0.5f);
        fn_1_495C8(9);
        fn_1_496FC(x + 0x7C, y + 0x40);
        fn_1_495A0(alpha);
        fn_1_4954C(0.5f);
        fn_1_4AE0C(fn_1_7F49C(index, lbl_1_bss_8B614.unk_A, (char *)buf));
    }
}
/* fzgx:end fn_16_2EEC */

/* fzgx:begin fn_16_3340 */
#pragma push
#pragma force_active on
#pragma section code_type ".fzgxpool"
static const u32 fzgx_pool_table_0[1] = { 0xFFFF0000 };
static void fn_16_3340_fzgx_pool_primer_a(void) {
    volatile f32 f; /* Preserve the native shared literal pool's first-use order. */
    volatile f64 d; /* Preserve the shared integer-to-float conversion constant's pool slot. */
    f = 20.0f;
    f = 10.0f;
    f = 0.6f;
    f = 456.0f;
    f = 0.125f;
    f = 5.0f;
    f = 1.4444444179534912f;
    f = 1.0f;
    f = 46.0f;
    f = 52.0f;
    f = 0.5f;
    f = 71.0f;
    f = 22.0f;
    f = 98.0f;
    f = 93.38823699951172f;
    f = 0.7686274647712708f;
    d = 4503601774854144.0;
}
static const u32 fzgx_pool_table_50[1] = { 0xFFFF0000 };
static void fn_16_3340_fzgx_pool_primer_b(void) {
    volatile f32 f; /* Preserve the native shared literal pool's first-use order. */
    f = 0.0f;
    f = 32.0f;
    f = 28.0f;
    f = 69.0f;
    f = 338.0f;
    f = 504.0f;
    f = 24.0f;
    f = 8.0f;
    f = 0.7777777910232544f;
    f = 79.0f;
    f = 343.0f;
    f = 155.0f;
    f = 365.0f;
}
static const u32 fzgx_pool_table_88[1] = { 0xFFFF0000 };
static void fn_16_3340_fzgx_pool_primer_c(void) {
    volatile f32 f; /* Keep the native shared literal pool in retail order. */
    f = 44.0f;
    f = 248.0f;
    f = 6.0f;
}
static const u32 fzgx_pool_table_98[1] = { 0xFFFF0000 };
#pragma pop

#define clamp01(v) ((v) < 0.0f ? 0.0f : ((v) > 1.0f ? 1.0f : (v)))
#define PF(p,o) (*(f32 *)((u8 *)&(p) + (o)))
#define PI(p,o) (*(u32 *)((u8 *)&(p) + (o)))

void fn_16_3340(s16 arg0) {
    FontDrawPacket packet;
    u32 color;
    f32 alpha;
    f32 offset;
    f32 progress;
    s16 shift;
    s32 height;
    struct fn_16_3340_ProfileMenuState *state;
    s32 textX;
    f32 half;
    f32 t;
    f32 pulse;
    state = (struct fn_16_3340_ProfileMenuState *)&(*((struct fn_16_3340_ProfileMenuState *)&lbl_1_bss_8B614));
    offset = (state->scroll * -22);
    shift = 0;
    if ((s8)fn_1_A5DC4()) {
        shift = 94;
    }
    t = fn_1_A5DB0() / 480.0f;
    lbl_16_bss_860C0.width = 520;
    lbl_16_bss_860C0.y = (142.0f * t);
    lbl_16_bss_860C0.x = 0;
    lbl_16_bss_860C0.height = 206;
    if (((*((struct fn_16_3340_ProfileMenuState *)&lbl_1_bss_8B614)).flags & 0x80000000) && ((*((struct fn_16_3340_ProfileMenuState *)&lbl_1_bss_8B614)).flags & 0x02000000)) {
        progress = clamp01((f32)(*((struct fn_16_3340_ProfileMenuState *)&lbl_1_bss_8B614)).timer / (*((struct fn_16_3340_ProfileMenuState *)&lbl_1_bss_8B614)).duration);
        if ((*((struct fn_16_3340_ProfileMenuState *)&lbl_1_bss_8B614)).duration > 0) {
            offset = ((state->scroll - 1) * -22) - (f32)(22.0f * progress);
        } else {
            offset = (f32)(22.0f * progress) + ((state->scroll + 1) * -22);
        }
    } else {
        progress = 1.0f;
    }
    if ((*((struct fn_16_3340_ProfileMenuState *)&lbl_1_bss_8B614)).flags & 0x80000000) {
        if ((*((struct fn_16_3340_ProfileMenuState *)&lbl_1_bss_8B614)).flags & 0x10000000) {
            t = clamp01((*((struct fn_16_3340_ProfileMenuState *)&lbl_1_bss_8B614)).timer / ((*((struct fn_16_3340_ProfileMenuState *)&lbl_1_bss_8B614)).duration / 2.0f));
            half = (*((struct fn_16_3340_ProfileMenuState *)&lbl_1_bss_8B614)).duration / 2.0f;
            height = (32.0f + (f32)(236.0f * t));
            alpha = clamp01(((*((struct fn_16_3340_ProfileMenuState *)&lbl_1_bss_8B614)).timer - half) / half);
        } else if ((*((struct fn_16_3340_ProfileMenuState *)&lbl_1_bss_8B614)).flags & 0x08000000) {
            half = (*((struct fn_16_3340_ProfileMenuState *)&lbl_1_bss_8B614)).duration / 2.0f;
            t = clamp01(((*((struct fn_16_3340_ProfileMenuState *)&lbl_1_bss_8B614)).timer - half) / half);
            height = (32.0f + (f32)(236.0f * (1.0f - t)));
            alpha = 1.0f - clamp01((*((struct fn_16_3340_ProfileMenuState *)&lbl_1_bss_8B614)).timer / half);
        } else {
            alpha = 1.0f;
            height = 268;
        }
    } else {
        height = 268;
        alpha = 1.0f;
    }
    packet = lbl_1_rodata_26F8;
    PI(packet,0) = 0x9306;
    PF(packet,4) = (24 - shift);
    PF(packet,8) = 102.0f;
    PF(packet,12) = 1.0f;
    PF(packet,44) = 0.6f;
    fn_1_50190(&packet, 248.0f, (s16)height, 5.0f, 5.0f, 24.0f, 8.0f);
    fn_1_49410();
    fn_1_494DC(5);
    fn_1_495B0(0x80000000);
    fn_1_49738((u32)fn_1_52250);
    fn_1_49748(5.0f);
    fn_1_4955C(0.7777778f, 0.7777778f);
    fn_1_4962C();
    fn_1_495A0(1.0f);
    textX = 34 - shift;
    fn_1_496FC(textX, 107.0f);
    color = fzgx_pool_table_98[0];
    fn_1_49514(&color);
    fn_1_4954C(0.5f);
    fn_1_4AE0C((const char *)((&lbl_16_data_82F28.at_60)[(*((struct fn_16_3340_ProfileMenuState *)&lbl_1_bss_8B614)).language]));
    fn_1_49410();
    fn_1_495B0(0x80000000);
    fn_1_4965C(2);
    fn_1_4955C(0.625f, 0.625f);
    switch ((*((struct fn_16_3340_ProfileMenuState *)&lbl_1_bss_8B614)).language) {
    case 0:
        fn_1_49590(0.5f);
        break;
    case 5:
    default:
        break;
    }
    fn_1_496FC(textX, 141.0f + offset);
    fn_1_495A0(alpha);
    fn_1_4954C(0.5f);
    fn_1_49738((u32)fn_16_2528);
    fn_1_4966C(0.0f, 7.0f);
    fn_1_4A0D8(lbl_16_bss_B0B8.biographies[arg0][(*((struct fn_16_3340_ProfileMenuState *)&lbl_1_bss_8B614)).language]);
    if (state->scroll != 0) {
        pulse = lbl_8006D188((182.04445f * (180.0f * progress)));
        if ((*((struct fn_16_3340_ProfileMenuState *)&lbl_1_bss_8B614)).duration > 0) {
            pulse = 0.0f;
        }
        packet = lbl_1_rodata_26F8;
        PI(packet,0) = 0x9300;
        PF(packet,4) = (144 - shift);
        PF(packet,8) = 134.0f;
        PF(packet,12) = 0.1f;
        PF(packet,44) = clamp01(alpha - (f32)(0.5f * pulse));
        PI(packet,48) = 10;
        PF(packet,16) *= 0.7529412f + (f32)(0.3f * pulse);
        PF(packet,20) *= 0.7529412f + (f32)(0.3f * pulse);
        fn_1_51678(&packet, PI(packet,0), 0, 0, 20, fn_1_486C4(PI(packet,0)));
        fn_1_4F734(&packet);
    }
    if ((((s16 *)&lbl_16_bss_860B8))[0] - 10 - state->scroll > 0) {
        pulse = lbl_8006D188((182.04445f * (180.0f * progress)));
        if ((*((struct fn_16_3340_ProfileMenuState *)&lbl_1_bss_8B614)).duration < 0) {
            pulse = 0.0f;
        }
        packet = lbl_1_rodata_26F8;
        PI(packet,0) = 0x9300;
        PF(packet,4) = (144 - shift);
        PF(packet,8) = 360.0f;
        PF(packet,12) = 0.1f;
        PF(packet,44) = clamp01(alpha - (f32)(0.5f * pulse));
        PI(packet,48) = 10;
        PF(packet,16) *= 0.7529412f + (f32)(0.3f * pulse);
        PF(packet,20) *= 0.7529412f + (f32)(0.3f * pulse);
        fn_1_51678(&packet, PI(packet,0), 20, 0, 20, fn_1_486C4(PI(packet,0)));
        fn_1_4F734(&packet);
    }
}
/* fzgx:end fn_16_3340 */

/* fzgx:begin fn_16_3BCC noprologue */
#include "rel/main_rel/selection_text.h"
#include "types.h"
#include "font.h"

struct ProfileMenuState {
    u8 pad0[0xA];
    s16 language;
    u8 padC[0x40];
    u32 flags;
    u8 pad50[2];
    s16 timer;
    s16 duration;
};
extern struct ProfileMenuState lbl_1_bss_8B614;

typedef struct {
    const char *name;
    f32 unk_4;
    u8 fields_8[0xAC];
} MachineParameterRecord;
extern MachineParameterRecord lbl_1_data_28060[];
extern s32 lbl_1_data_416B8[][3];

typedef struct {
    char unk_0[6][0x40];
    char unk_180[6][0x40];
} fn_16_3BCC_lbl_16_bss_A8_entry;
extern fn_16_3BCC_lbl_16_bss_A8_entry *lbl_16_bss_A8[];

extern const FontDrawPacket lbl_1_rodata_26F8;

extern void fn_1_49410(void);
extern void fn_1_495B0(u32);
extern void fn_1_4965C(u8);
extern void fn_1_4955C(f32, f32);
extern f32 fn_1_4B068(const char *);
extern s32 fn_1_A5DC4(void);
extern void fn_1_50164(FontDrawPacket *, f32, f32, f32, f32);
extern void fn_1_495A0(f32);
extern void fn_1_496FC(f32, f32);
extern void fn_1_49514(u32 *);

/* the retail TU's .data objects this function uses, at their retail offsets, so MWCC addresses them off one
 * section base; the table's contents do not matter here (nonzero so it stays in .data), and the string
 * literals below land after the last gap, at 0x688, 0x690 and 0x694 */
char fzgx_obj_lbl_16_data_82DB0[4] = "NO.";
u8 fzgx_pool_gap_82DB4[0x174] = {1};
char *fzgx_obj_lbl_16_data_82F28[17][6] = {{(char *)1}};
u8 fzgx_pool_gap_830C0[0x378] = {1};

#pragma push
#pragma force_active on
#pragma section code_type ".fzgxpool"
static const u32 fzgx_pool_rodata_58[2] = {0xFFFF0000, 0x41A00000};
static void fzgx_pool_primer_a(void) {
    volatile f32 f; /* fzgx-allow: S2 pool primer sink */
    f = 10.0f;
}
static const u32 fzgx_pool_rodata_64[5] = {0x3F19999A, 0x43E40000, 0x3E000000, 0x40A00000, 0x3FB8E38E};
static void fzgx_pool_primer_b(void) {
    volatile f32 f; /* fzgx-allow: S2 pool primer sink */
    f = 1.0f;
}
static const u32 fzgx_pool_rodata_7C[2] = {0x42380000, 0x42500000};
static void fzgx_pool_primer_c(void) {
    volatile f32 f; /* fzgx-allow: S2 pool primer sink */
    f = 0.5f;
}
static const u32 fzgx_pool_rodata_88[6] = {0x428E0000, 0x41B00000, 0x42C40000, 0x42BAC6C7, 0x3F44C4C5, 0x00000000};
static void fzgx_pool_primer_d(void) {
    volatile f64 d; /* fzgx-allow: S2 pool primer sink */
    d = 4503601774854144.0;
}
static const u32 fzgx_pool_rodata_A8[1] = {0xFFFF0000};
static void fzgx_pool_primer_e(void) {
    volatile f32 f; /* fzgx-allow: S2 pool primer sink */
    f = 0.0f;
}
static const u32 fzgx_pool_rodata_B0[6] = {0x42000000, 0x41E00000, 0x428A0000, 0x43A90000, 0x43FC0000, 0x41C00000};
static void fzgx_pool_primer_f(void) {
    volatile f32 f; /* fzgx-allow: S2 pool primer sink */
    f = 8.0f;
}
static const u32 fzgx_pool_rodata_CC[27] = {0x3F471C72, 0x429E0000, 0x43AB8000, 0x431B0000, 0x43B68000, 0xFFFF0000, 0x42300000, 0x43780000, 0x40C00000, 0xFFFF0000, 0x43F00000, 0x430E0000, 0x436C0000, 0x42CC0000, 0x42D60000, 0x3F200000, 0x430D0000, 0x40E00000, 0x43360B61, 0x43340000, 0x43060000, 0x3DCCCCCD, 0x3F40C0C1, 0x3E99999A, 0x43B40000, 0x43300000, 0x00000000};
#pragma pop

#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define clamp01(v) ((v) < 0.0f ? 0.0f : ((v) > 1.0f ? 1.0f : (v)))

static inline char *fn_16_3BCC_array_read(char **array, s32 index) {
    return array[index];
}

/* row `row` of the .data 0x82F28 text table, in the current language */
#define LABEL(row) fn_16_3BCC_array_read(fzgx_obj_lbl_16_data_82F28[row], lbl_1_bss_8B614.language)

/* a part letter of .data 0x416B8 (1 A to 5 E) as the odd grade fn_1_14EE00 prints; any other value keeps the
 * previous grade */
#define SET_GRADE(letter)  \
    switch (letter) {      \
    case 0:                \
        grade = 1;         \
        break;             \
    case 1:                \
        grade = 1;         \
        break;             \
    case 2:                \
        grade = 3;         \
        break;             \
    case 3:                \
        grade = 5;         \
        break;             \
    case 4:                \
        grade = 7;         \
        break;             \
    case 5:                \
        grade = 9;         \
        break;             \
    }

void fn_16_3BCC(s16 arg0, s16 x, s16 y) {
    f32 top;
    FontDrawPacket packet;
    f32 labelWidth;
    f32 valueWidth;
    f32 width;
    f32 alpha;
    f32 left;
    char buffer[32];
    f32 innerLeft;
    f32 innerTop;
    f32 t;
    f32 half;
    f32 height;
    s16 grade;
    s16 shift;
    s32 h;

    shift = 0;
    fn_1_49410();
    fn_1_495B0(0x80000000);
    fn_1_4965C(2);
    fn_1_4955C(0.5f, 0.5f);
    labelWidth = MAX(fn_1_4B068(LABEL(11)), fn_1_4B068(LABEL(12)));
    labelWidth = MAX(labelWidth, fn_1_4B068(LABEL(13)));
    labelWidth = MAX(labelWidth, fn_1_4B068(LABEL(14)));
    labelWidth = MAX(labelWidth, fn_1_4B068(LABEL(15)));
    labelWidth = MAX(labelWidth, fn_1_4B068(LABEL(16)));
    valueWidth = MAX(fn_1_4B068(lbl_16_bss_A8[arg0]->unk_180[lbl_1_bss_8B614.language]),
                     fn_1_4B068(lbl_16_bss_A8[arg0]->unk_0[lbl_1_bss_8B614.language]));
    valueWidth = MAX(valueWidth, fn_1_4B068("1000kg"));
    if ((s8)fn_1_A5DC4()) {
        shift = 94;
    }
    width = 10.0f + (10.0f + (19.0f + (labelWidth + valueWidth)));
    height = 92.0f;
    if (lbl_1_bss_8B614.flags & 0x80000000) {
        if (lbl_1_bss_8B614.flags & 0x10000000) {
            t = clamp01(lbl_1_bss_8B614.timer / (lbl_1_bss_8B614.duration / 2.0f));
            half = lbl_1_bss_8B614.duration / 2.0f;
            h = (17.0f + (f32)(75.0f * t));
            alpha = clamp01((lbl_1_bss_8B614.timer - half) / half);
        } else if (lbl_1_bss_8B614.flags & 0x08000000) {
            half = lbl_1_bss_8B614.duration / 2.0f;
            t = clamp01((lbl_1_bss_8B614.timer - half) / half);
            h = (17.0f + (f32)(75.0f * (1.0f - t)));
            alpha = 1.0f - clamp01(lbl_1_bss_8B614.timer / half);
        } else {
            h = height;
            alpha = 1.0f;
        }
    } else {
        h = height;
        alpha = 1.0f;
    }
    packet = lbl_1_rodata_26F8;
    packet.image = 12;
    packet.x = shift + (left = x - width);
    packet.y = top = y - height;
    packet.z = 10.0f;
    fn_1_50164(&packet, width, (s16)h, 8.0f, 8.0f);
    fn_1_495A0(alpha);
    innerTop = 10.0f + top;
    innerLeft = 10.0f + left;
    fn_1_496FC(shift + innerLeft, innerTop);
    fn_1_4AE0C("%s\n", LABEL(11));
    fn_1_4AE0C("%s\n", LABEL(12));
    fn_1_4AE0C("%s\n", LABEL(13));
    fn_1_4AE0C("%s\n", LABEL(14));
    fn_1_4AE0C("%s\n", LABEL(15));
    fn_1_4AE0C("%s\n", LABEL(16));
    fn_1_496FC(shift + (19.0f + (labelWidth + innerLeft)), innerTop);
    fn_1_4AE0C("%s\n", lbl_16_bss_A8[arg0]->unk_180[lbl_1_bss_8B614.language]);
    fn_1_4AE0C("%s\n", lbl_16_bss_A8[arg0]->unk_0[lbl_1_bss_8B614.language]);
    fn_1_4AE0C("%4dkg\n", (s16)lbl_1_data_28060[arg0].unk_4);
    {
        u8 color[4] = {0xFF, 0xFF, 0x00, 0x00};
        fn_1_49514((u32 *)color);
    }
    SET_GRADE(lbl_1_data_416B8[arg0][0]);
    fn_1_4AE0C("%s\n", fn_1_14EE00(grade, buffer, lbl_1_bss_8B614.language));
    SET_GRADE(lbl_1_data_416B8[arg0][1]);
    fn_1_4AE0C("%s\n", fn_1_14EE00(grade, buffer, lbl_1_bss_8B614.language));
    SET_GRADE(lbl_1_data_416B8[arg0][2]);
    fn_1_4AE0C("%s\n", fn_1_14EE00(grade, buffer, lbl_1_bss_8B614.language));
}
/* fzgx:end fn_16_3BCC */

/* fzgx:begin fn_16_4490 noprologue */
#include "font.h"

extern void fn_16_2528(void);
struct fn_16_4490_Copy88 { u32 a[22]; };
struct fn_16_4490_lbl_1_bss_8B614 {
    u8 pad_0[0x30];
    s16 unk_30;
};
extern struct fn_16_4490_lbl_1_bss_8B614 lbl_1_bss_8B614;
extern u32 lbl_16_data_830C0[][4];
extern u8 lbl_16_data_83440[];
extern const struct fn_16_4490_Copy88 lbl_1_rodata_26F8;

const u32 fzgx_pool_pool_0[8] = {0xFFFF0000,0x41A00000,0x41200000,0x3F19999A,0x43E40000,0x3E000000,0x40A00000,0x3FB8E38E};
#pragma section code_type ".fzgxpool"
f32 fzgx_pool_20(void) { return 1.0f; }
const u32 fzgx_pool_pool_24[9] = {0x42380000,0x42500000,0x3F000000,0x428E0000,0x41B00000,0x42C40000,0x42BAC6C7,0x3F44C4C5,0x00000000};
f64 fzgx_pool_48(void) { return 4503601774854144.0; }
const u32 fzgx_pool_pool_50[41] = {0xFFFF0000,0x00000000,0x42000000,0x41E00000,0x428A0000,0x43A90000,0x43FC0000,0x41C00000,0x41000000,0x3F471C72,0x429E0000,0x43AB8000,0x431B0000,0x43B68000,0xFFFF0000,0x42300000,0x43780000,0x40C00000,0xFFFF0000,0x43F00000,0x430E0000,0x436C0000,0x42CC0000,0x42D60000,0x3F200000,0x430D0000,0x40E00000,0x43360B61,0x43340000,0x43060000,0x3DCCCCCD,0x3F40C0C1,0x3E99999A,0x43B40000,0x43300000,0x00000000,0xFFFF0000,0x41980000,0x41880000,0x42960000,0x42B80000};
const u32 fzgx_pool_pool_f4[1] = {0x00FFFF00};
const u32 fzgx_pool_pool_f8[1] = {0x00FFFF00};
const u32 fzgx_pool_pool_fc[1] = {0x00FFFF00};
const u32 fzgx_pool_pool_100[1] = {0x00FFFF00};
const u32 fzgx_pool_pool_104[1] = {0x00FFFF00};
const u32 fzgx_pool_pool_108[1] = {0x00FFFF00};
const u32 fzgx_pool_pool_10c[1] = {0x00FFFF00};
f32 fzgx_pool_110(void) { return 0.75f; }
f32 fzgx_pool_114(void) { return 37.0f; }
f32 fzgx_pool_118(void) { return 74.0f; }
f32 fzgx_pool_11c(void) { return 26.0f; }
f32 fzgx_pool_120(void) { return 63.0f; }
f32 fzgx_pool_124(void) { return 70.0f; }
#pragma section code_type ".text"

extern char *lbl_1_data_212A8[];
extern int fn_1_4F734(FontDrawPacket *);
extern s16 fn_1_12C930(s16);
extern void fn_1_51564(u16,u16,u16,u16,u16,u16);
extern void fn_1_5158C(FontDrawPacket *,u32,s16,s16);
extern void fn_1_49410(void);
extern void fn_1_494DC(s16);
extern void fn_1_495C8(u8);
extern void fn_1_496FC(f32,f32);
extern void fn_1_4954C(f32);
extern void fn_1_4962C(void);
extern void fn_1_495A0(f32);
extern void fn_1_49514(u32 *);
extern void fn_1_49738(void *);
extern u32 strlen(const char *);
extern f32 fn_1_4B040(const char *);
extern void fn_1_4955C(f32,f32);
extern void fn_1_4AE0C(const char *,...);

#define PF(n) (*(f32 *)&packet.a[(n)/4])
#define PW(n) (packet.a[(n)/4])
#define RF(n) (*(f32 *)(p_pool+(n)))
#define RW(n) (*(u32 *)(p_pool+(n)))

static inline f32 fn_16_4490_float(s16 value) { return value; }

static inline s32 fn_16_4490_number(s16 arg) {
    return arg==30 ? 0 : (arg>30 ? arg : arg+1);
}

static inline void fn_16_4490_digits(FontDrawPacket *packet, u32 code, s32 number, int tens) {
    s16 digit = tens ? number/10 : number%10;
    fn_1_5158C(packet, code, (digit%10), (digit/10));
}

void fn_16_4490(s16 arg0, u32 arg1, u32 arg2, u32 arg3, f32 arg4, f32 arg5, f32 arg6) {
    u8 *p_pool;
    s32 number;
    s16 digit;
    s16 i;
    f32 y;
    f32 ratio;
    u32 color;
    char buffer[64];
    struct fn_16_4490_Copy88 packet;
    p_pool = (u8 *)&fzgx_pool_pool_0;
    packet = lbl_1_rodata_26F8;
    PW(0)=0x8919;
    PF(4)=(s16)arg1; PF(8)=(s16)arg2; PF(12)=(s16)arg3;
    PF(0x2c)=arg4; PW(0x30)=0x0400000f; (*(void (**)(void))&PW(0x50))=fn_16_2528;
    PW(0x38)=fzgx_pool_pool_f4[0]; PF(0x10)*=arg5; PF(0x14)*=arg5;
    fn_1_4F734((FontDrawPacket *)&packet);
    packet = lbl_1_rodata_26F8;
    PW(0)=0x8919;
    PF(4)=(s16)arg1; PF(8)=(s16)arg2; PF(12)=(s16)arg3;
    PF(0x2c)=arg4; PW(0x30)=0x0408000d; (*(void (**)(void))&PW(0x50))=fn_16_2528;
    PW(0x38)=fzgx_pool_pool_f8[0]; PF(0x10)*=arg5; PF(0x14)*=arg5;
    fn_1_4F734((FontDrawPacket *)&packet);
    packet = lbl_1_rodata_26F8;
    PW(0)=0x8919;
    PF(4)=(s16)arg1; PF(8)=(s16)arg2; PF(12)=(s16)arg3;
    PF(0x2c)=arg4; PW(0x30)=0x04100007; (*(void (**)(void))&PW(0x50))=fn_16_2528;
    PW(0x38)=fzgx_pool_pool_fc[0]; PF(0x10)*=arg5; PF(0x14)*=arg5;
    fn_1_4F734((FontDrawPacket *)&packet);
    packet = lbl_1_rodata_26F8;
    PW(0)=0x8919;
    PF(4)=(s16)arg1; PF(8)=(s16)arg2; PF(12)=(s16)arg3;
    PF(0x2c)=arg4; PW(0x30)=0x04180005; (*(void (**)(void))&PW(0x50))=fn_16_2528;
    PW(0x38)=fzgx_pool_pool_100[0]; PF(0x10)*=arg5; PF(0x14)*=arg5;
    fn_1_4F734((FontDrawPacket *)&packet);
    packet = lbl_1_rodata_26F8;
    PW(0)=lbl_16_data_830C0[fn_1_12C930(arg0)][lbl_1_bss_8B614.unk_30];
    PF(4)=(s16)arg1; PF(8)=(s16)arg2; PF(12)=(s16)arg3-1;
    PF(0x2c)=arg4; PW(0x30)=0x0400000a; (*(void (**)(void))&PW(0x50))=fn_16_2528;
    PF(0x10)*=0.75f; PF(0x14)*=0.75f;
    PF(0x10)*=arg6; PF(0x14)*=arg6;
    fn_1_4F734((FontDrawPacket *)&packet);
    number=fn_16_4490_number(arg0);
    packet = lbl_1_rodata_26F8;
    PW(0)=0x891a;
    PF(4)=fn_16_4490_float(arg1)-(f32)(37.0f*arg5);
    y=fn_16_4490_float(arg2)-(f32)(74.0f*arg5);
    PF(8)=y; PF(12)=fn_16_4490_float(arg3);
    PF(0x2c)=arg4; PW(0x30)=0x04000005; (*(void (**)(void))&PW(0x50))=fn_16_2528;
    PW(0x38)=fzgx_pool_pool_104[0]; PF(0x10)*=arg5; PF(0x14)*=arg5;
    fn_1_51564(0,0,12,16,10,1);
    fn_16_4490_digits((FontDrawPacket *)&packet,PW(0),number,1);
    fn_1_4F734((FontDrawPacket *)&packet);
    number=fn_16_4490_number(arg0);
    packet = lbl_1_rodata_26F8;
    PW(0)=0x891a;
    PF(4)=(s16)arg1-(f32)(26.0f*arg5); PF(8)=y; PF(12)=(s16)arg3;
    PF(0x2c)=arg4; PW(0x30)=0x04000005; (*(void (**)(void))&PW(0x50))=fn_16_2528;
    PW(0x38)=fzgx_pool_pool_108[0]; PF(0x10)*=arg5; PF(0x14)*=arg5;
    fn_1_51564(0,0,12,16,10,1);
    fn_16_4490_digits((FontDrawPacket *)&packet,PW(0),number,0);
    fn_1_4F734((FontDrawPacket *)&packet);
    {
        fn_1_49410(); fn_1_494DC(9); fn_1_495C8(1);
        fn_1_496FC((s16)arg1,(s16)arg2+(f32)(63.0f*arg5));
        fn_1_4954C((s16)arg3);
        fn_1_4962C(); fn_1_495A0(arg4);
        color=fzgx_pool_pool_10c[0]; fn_1_49514(&color); fn_1_49738(fn_16_2528);
        for(i=0;i<strlen(lbl_1_data_212A8[fn_1_12C930(arg0)]);i++) {
            if ((u8)lbl_1_data_212A8[fn_1_12C930(arg0)][i]=='&') buffer[i]='_';
            else if ((u8)lbl_1_data_212A8[fn_1_12C930(arg0)][i]==0x8145U) buffer[i]='^';
            else if ((u8)lbl_1_data_212A8[fn_1_12C930(arg0)][i]=='-') buffer[i]='\\';
            else if ((u8)lbl_1_data_212A8[fn_1_12C930(arg0)][i]=='.') buffer[i]='[';
            else buffer[i]=lbl_1_data_212A8[fn_1_12C930(arg0)][i];
        }
        buffer[i]=0;
        ratio=70.0f/fn_1_4B040(buffer);
        if (ratio<1.0f) ratio=70.0f/fn_1_4B040(buffer); else ratio=1.0f;
        fn_1_4955C(ratio,1.0f);
        fn_1_4AE0C((const char *)lbl_16_data_83440,buffer);
    }
}
/* fzgx:end fn_16_4490 */

/* fzgx:begin fn_16_4E90 noprologue */
#include "types.h"
#include "font.h"
#pragma section code_type ".fzgxpool"
static const u32 fzgx_pool_table1[1] = {0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep1(void) { const u32 *volatile cp; cp = fzgx_pool_table1; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime2(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 20.0f;
    s = 10.0f;
    s = 0.6000000238418579f;
    s = 456.0f;
    s = 0.125f;
    s = 5.0f;
    s = 1.4444444179534912f;
    s = 1.0f;
    s = 46.0f;
    s = 52.0f;
    s = 0.5f;
    s = 71.0f;
    s = 22.0f;
    s = 98.0f;
    s = 93.38823699951172f;
    s = 0.7686274647712708f;
}
static const u32 fzgx_pool_table3[1] = {0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep3(void) { const u32 *volatile cp; cp = fzgx_pool_table3; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime4(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 4503601774854144.0;
}
static const u32 fzgx_pool_table5[1] = {0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep5(void) { const u32 *volatile cp; cp = fzgx_pool_table5; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime6(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.0f;
    s = 32.0f;
    s = 28.0f;
    s = 69.0f;
    s = 338.0f;
    s = 504.0f;
    s = 24.0f;
    s = 8.0f;
    s = 0.7777777910232544f;
    s = 79.0f;
    s = 343.0f;
    s = 155.0f;
    s = 365.0f;
}
static const u32 fzgx_pool_table7[1] = {0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep7(void) { const u32 *volatile cp; cp = fzgx_pool_table7; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime8(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 44.0f;
    s = 248.0f;
    s = 6.0f;
}
static const u32 fzgx_pool_table9[1] = {0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep9(void) { const u32 *volatile cp; cp = fzgx_pool_table9; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime10(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 480.0f;
    s = 142.0f;
    s = 236.0f;
    s = 102.0f;
    s = 107.0f;
    s = 0.625f;
    s = 141.0f;
    s = 7.0f;
    s = 182.04444885253906f;
    s = 180.0f;
    s = 134.0f;
    s = 0.10000000149011612f;
    s = 0.7529411911964417f;
    s = 0.30000001192092896f;
    s = 360.0f;
    d = 4503599627370496.0;
}
static const u32 fzgx_pool_table11[1] = {0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep11(void) { const u32 *volatile cp; cp = fzgx_pool_table11; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime12(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 19.0f;
    s = 17.0f;
    s = 75.0f;
    s = 92.0f;
}
static const u32 fzgx_pool_table13[7] = {0x00FFFF00, 0x00FFFF00, 0x00FFFF00, 0x00FFFF00, 0x00FFFF00, 0x00FFFF00, 0x00FFFF00};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep13(void) { const u32 *volatile cp; cp = fzgx_pool_table13; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime14(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.75f;
    s = 37.0f;
    s = 74.0f;
    s = 26.0f;
    s = 63.0f;
    s = 70.0f;
}
static const GXColor color0[1] = {{0x00, 0xFF, 0xFF, 0x00}};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep15(void) { const GXColor *volatile cp; cp = color0; }  /* fzgx-allow: S2 pool primer sink */
static const GXColor color1[1] = {{0x00, 0xFF, 0xFF, 0x00}};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep16(void) { const GXColor *volatile cp; cp = color1; }  /* fzgx-allow: S2 pool primer sink */
static const GXColor color2[1] = {{0x00, 0xFF, 0xFF, 0x00}};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep17(void) { const GXColor *volatile cp; cp = color2; }  /* fzgx-allow: S2 pool primer sink */
static const GXColor color3[1] = {{0x00, 0xFF, 0xFF, 0x00}};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep18(void) { const GXColor *volatile cp; cp = color3; }  /* fzgx-allow: S2 pool primer sink */
static const u32 color4[1] = {0x00FFFF00};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep19(void) { const u32 *volatile cp; cp = color4; }  /* fzgx-allow: S2 pool primer sink */
static const GXColor color5[1] = {{0x00, 0xFF, 0xFF, 0x00}};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep20(void) { const GXColor *volatile cp; cp = color5; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime21(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 320.0f;
    s = 216.0f;
    s = 122.0f;
    s = 200.0f;
    s = 304.0f;
    s = 40.0f;
    s = 600.0f;
    s = 0.10000002384185791f;
    s = 0.3399999737739563f;
    s = -102.0f;
    s = 0.8999999761581421f;
    s = 0.6600000262260437f;
    s = 0.8888888955116272f;
    s = 95.0f;
    s = 2.0f;
    s = 47.0f;
    s = 16.0f;
}
static const u32 fzgx_pool_table22[1] = {0x00000000};  /* fzgx-allow: A1 retail pool bytes */
#pragma section code_type ".text"

typedef struct ProfileState {
    u8 pad_0[0xA];
    s16 unk_A;
    s16 unk_C;
    u8 pad_E[0x3E];
    u32 flags;
    u8 pad_50[0x2];
    s16 unk_52;
    s16 unk_54;
} ProfileState;
#include "rel/profile/data/lbl_16_bss_860C0.h"
extern ProfileState lbl_1_bss_8B614;
extern s16 lbl_16_bss_B060[41];
extern s16 lbl_16_bss_B0B2;
extern FontDrawPacket lbl_1_rodata_26F8;
extern u8 *lbl_16_data_82F28[];
extern u16 fn_1_A5DB0(void);
extern s8 fn_1_A5DC4(void);
extern s16 fn_1_F7B80(void);
extern f32 lbl_8006D188(s32);
extern s32 fn_1_F7BE4(s16);
extern void fn_16_4490(s16, s32, s32, s32, f32, f32, f32);
extern void fn_16_2B68(s16);
extern void fn_1_138120(void *);
extern void fn_1_49410(void);
extern void fn_1_494DC(s16);
extern void fn_1_495B0(u32);
extern void fn_1_49738(u32);
extern void fn_1_52250(void);
extern void fn_1_49748(f32);
extern void fn_1_4955C(f32, f32);
extern void fn_1_4962C(void);
extern void fn_1_496FC(f32, f32);
extern void fn_1_49514(u32 *);
extern void fn_1_495A0(f32);
extern void fn_1_4AE0C(const char *, ...);
extern u16 fn_1_48690(u32);
extern u16 fn_1_486C4(u32);
extern void fn_1_133DBC(void *);
extern void fn_1_134AD4(void);
extern void fn_1_13ABA8(u32);

#define RATIO() ((f32)lbl_1_bss_8B614.unk_52 / (f32)lbl_1_bss_8B614.unk_54)

void fn_16_4E90(void *context) {
    ProfileState *state;
    f32 scale;
    u32 flags;
    f32 brightness;
    u32 active;
    f32 alpha;
    f32 depth;
    f32 sine;
    f32 position;
    f32 displacement;
    s16 selected;
    s16 offset;
    s16 index;
    s16 neighbor;
    s16 i;
    s32 next;
    s32 last;
    u32 color;
    FontDrawPacket packet;

    scale = fn_1_A5DB0() / 480.0f;
    if (fn_1_A5DC4()) {
        lbl_16_bss_860C0.width = 373;
        if (fn_1_F7B80() < 5) lbl_16_bss_860C0.width = 220;
    } else {
        lbl_16_bss_860C0.width = 520;
        if (fn_1_F7B80() < 5) lbl_16_bss_860C0.width = 290;
    }
    lbl_16_bss_860C0.x = 320.0f - (f32)(lbl_16_bss_860C0.width / 2.0f);
    lbl_16_bss_860C0.height = 201;
    lbl_16_bss_860C0.y = (216.0f - (f32)(lbl_16_bss_860C0.height / 2.0f)) * scale;
    state = &lbl_1_bss_8B614;
    flags = state->flags;
    active = flags & 0x80000000;
    if (!active || !(flags & 0x10000000)) {
        packet = lbl_1_rodata_26F8;
        packet.image = 0x890D;
        packet.x = 320.0f;
        packet.y = 122.0f;
        packet.z = 200.0f;
        packet.flags = 0x10000A;
        packet.color = color0[0];
        if (active && (flags & 0x60000000)) {
            sine = lbl_8006D188((182.04444885253906f * (180.0f * RATIO())));
            packet.scale_x *= 1.0f + (f32)(0.5f * sine);
            packet.scale_y *= 1.0f + (f32)(0.5f * sine);
            packet.alpha = 1.0f - (0.5f * sine);
        }
        fn_1_4F734(&packet);
        packet = lbl_1_rodata_26F8;
        packet.image = 0x890D;
        packet.x = 320.0f;
        packet.y = 304.0f;
        packet.z = 200.0f;
        packet.flags = 10;
        packet.color = color1[0];
        if ((state->flags & 0x80000000) && (state->flags & 0x60000000)) {
            sine = lbl_8006D188((182.04444885253906f * (180.0f * RATIO())));
            packet.scale_x *= 1.0f + (f32)(0.5f * sine);
            packet.scale_y *= 1.0f + (f32)(0.5f * sine);
            packet.alpha = 1.0f - (0.5f * sine);
        }
        fn_1_4F734(&packet);
        packet = lbl_1_rodata_26F8;
        packet.image = 0x8900;
        packet.x = 40.0f;
        packet.y = 216.0f;
        packet.z = 200.0f;
        packet.flags = 0x8000A;
        packet.color = color2[0];
        if ((state->flags & 0x80000000) && (state->flags & 0x60000000)) {
            sine = lbl_8006D188((182.04444885253906f * (180.0f * RATIO())));
            packet.scale_x *= 1.0f + (f32)(0.3f * sine);
            packet.scale_y *= 1.0f + (f32)(0.3f * sine);
            packet.alpha = 1.0f - (f32)(0.5f * sine);
        }
        fn_1_4F734(&packet);
        packet = lbl_1_rodata_26F8;
        packet.image = 0x8900;
        packet.x = 600.0f;
        packet.y = 216.0f;
        packet.z = 200.0f;
        packet.flags = 10;
        packet.color = color3[0];
        if ((state->flags & 0x80000000) && (state->flags & 0x60000000)) {
            sine = lbl_8006D188((182.04444885253906f * (180.0f * RATIO())));
            packet.scale_x *= 1.0f + (f32)(0.3f * sine);
            packet.scale_y *= 1.0f + (f32)(0.3f * sine);
            packet.alpha = 1.0f - (f32)(0.5f * sine);
        }
        fn_1_4F734(&packet);
    }

    brightness = 1.0f;
    offset = 0;
    flags = state->flags;
    depth = brightness;
    alpha = brightness;
    if (flags & 0x80000000) {
        f32 ratio = RATIO();
        if (flags & 0x10000000) {
            alpha *= ratio;
            selected = lbl_1_bss_8B614.unk_C;
        } else if (flags & 0x60000000) {
            brightness = 1.0f - (f32)(0.10000002384185791f * ratio);
            alpha = 1.0f - (f32)(0.5f * ratio);
            depth = 1.0f - (f32)(0.3399999737739563f * ratio);
            for (i = 0; i < 41; i++) {
                if (lbl_16_bss_B060[i] == lbl_1_bss_8B614.unk_C) {
                    index = i;
                    break;
                }
            }
            if (flags & 0x40000000) {
                offset = -102.0f * ratio;
                selected = lbl_1_bss_8B614.unk_C;
                do {
                    next = index - 1;
                    last = lbl_16_bss_B0B2 - 1;
                    index = (next > last) ? 0 : ((next < 0) ? last : next);
                } while (fn_1_F7BE4(lbl_16_bss_B060[index]) == 0);
            } else if (flags & 0x20000000) {
                offset = 102.0f * ratio;
                selected = lbl_1_bss_8B614.unk_C;
                do {
                    next = index + 1;
                    last = lbl_16_bss_B0B2 - 1;
                    index = (next > last) ? 0 : ((next < 0) ? last : next);
                } while (fn_1_F7BE4(lbl_16_bss_B060[index]) == 0);
            }
        }
    } else {
        selected = lbl_1_bss_8B614.unk_C;
    }
    position = 0.0f;
    for (i = 0; i < 41; i++) {
        if (lbl_16_bss_B060[i] == selected) {
            index = i;
            break;
        }
    }
    fn_16_4490(selected, 320.0f + offset, 216, 200, alpha, brightness, depth);

    position -= 1.0f;
    flags = state->flags;
    displacement = 102.0f * position;
    brightness = 0.9f;
    alpha = 0.5f;
    depth = 0.66f;
    if (flags & 0x80000000) {
        f32 ratio = RATIO();
        if (flags & 0x10000000) {
            displacement *= ratio;
            alpha *= ratio;
        } else if (flags & 0x20000000) {
            brightness += (f32)(0.10000002384185791f * ratio);
            alpha += (f32)(0.5f * ratio);
            depth += (f32)(0.3399999737739563f * ratio);
        }
    }
    neighbor = index - 1;
    if (neighbor < 0) neighbor += lbl_16_bss_B0B2;
    fn_16_4490(lbl_16_bss_B060[neighbor], 320.0f + displacement + offset, 216, 210, alpha, brightness, depth);
    if (fn_1_F7B80() >= 5) {
        position -= 1.0f;
        flags = state->flags;
        displacement = 102.0f * position;
        alpha = 0.5f;
        depth = 0.66f;
        if ((flags & 0x80000000) && (flags & 0x10000000)) {
            f32 ratio = RATIO();
            displacement *= ratio;
            alpha *= ratio;
        }
        neighbor = index - 2;
        if (neighbor < 0) neighbor += lbl_16_bss_B0B2;
        fn_16_4490(lbl_16_bss_B060[neighbor], 320.0f + displacement + offset, 216, 220, alpha, 0.9f, depth);
        position -= 1.0f;
        flags = state->flags;
        displacement = 102.0f * position;
        if ((flags & 0x80000000) && (flags & 0x10000000)) {
            f32 ratio = RATIO();
            displacement *= ratio;
            alpha *= ratio;
        }
        neighbor = index - 3;
        if (neighbor < 0) neighbor += lbl_16_bss_B0B2;
        fn_16_4490(lbl_16_bss_B060[neighbor], 320.0f + displacement + offset, 216, 220, alpha, 0.9f, depth);
    }

    flags = state->flags;
    brightness = 0.9f;
    alpha = 0.5f;
    position = 1.0f;
    displacement = 102.0f * position;
    if (flags & 0x80000000) {
        f32 ratio = RATIO();
        if (flags & 0x10000000) {
            displacement *= ratio;
            alpha *= ratio;
        } else if (flags & 0x40000000) {
            brightness += (f32)(0.10000002384185791f * ratio);
            alpha += (f32)(0.5f * ratio);
            depth = 0.66f + (f32)(0.3399999737739563f * ratio);
        }
    }
    neighbor = index + 1;
    if (neighbor > lbl_16_bss_B0B2 - 1) neighbor -= lbl_16_bss_B0B2;
    fn_16_4490(lbl_16_bss_B060[neighbor], 320.0f + displacement + offset, 216, 210, alpha, brightness, depth);
    if (fn_1_F7B80() >= 5) {
        position += 1.0f;
        flags = state->flags;
        displacement = 102.0f * position;
        alpha = 0.5f;
        if ((flags & 0x80000000) && (flags & 0x10000000)) {
            f32 ratio = RATIO();
            displacement *= ratio;
            alpha *= ratio;
        }
        neighbor = index + 2;
        if (neighbor > lbl_16_bss_B0B2 - 1) neighbor -= lbl_16_bss_B0B2;
        fn_16_4490(lbl_16_bss_B060[neighbor], 320.0f + displacement + offset, 216, 220, alpha, 0.9f, 0.66f);
        position += 1.0f;
        flags = state->flags;
        displacement = 102.0f * position;
        if ((flags & 0x80000000) && (flags & 0x10000000)) {
            f32 ratio = RATIO();
            displacement *= ratio;
            alpha *= ratio;
        }
        neighbor = index + 3;
        if (neighbor > lbl_16_bss_B0B2 - 1) neighbor -= lbl_16_bss_B0B2;
        fn_16_4490(lbl_16_bss_B060[neighbor], 320.0f + displacement + offset, 216, 220, alpha, 0.9f, 0.66f);
    }

    state = &lbl_1_bss_8B614;
    fn_1_138120(lbl_16_data_82F28[state->unk_A + 18]);
    fn_1_49410();
    fn_1_494DC(5);
    fn_1_495B0(0x80000000);
    fn_1_49738((u32)fn_1_52250);
    fn_1_49748(5.0f);
    fn_1_4955C(0.8888888955116272f, 0.8888888955116272f);
    fn_1_4962C();
    fn_1_496FC(69.0f, 79.0f);
    color = color4[0];
    fn_1_49514(&color);
    fn_1_495A0(1.0f);
    fn_1_4AE0C((const char *)lbl_16_data_82F28[state->unk_A + 12]);
    packet = lbl_1_rodata_26F8;
    packet.image = 18;
    packet.x = 69.0f;
    packet.y = 95.0f;
    packet.z = 10.0f;
    packet.color = color5[0];
    packet.scale_x = 504.0f / fn_1_48690(18);
    packet.scale_y = 2.0f / fn_1_486C4(packet.image);
    packet.alpha = 0.6f;
    fn_1_4F734(&packet);
    fn_1_133DBC((void *)1);
    fn_1_134AD4();
    fn_1_13ABA8(0x28000000);
    packet = lbl_1_rodata_26F8;
    packet.image = 0x9301;
    packet.x = 47.0f;
    packet.y = 16.0f;
    packet.z = 10.0f;
    fn_1_4F734(&packet);
    fn_16_2B68(lbl_1_bss_8B614.unk_C);
}
/* fzgx:end fn_16_4E90 */

/* fzgx:begin fn_16_5F18 noprologue */
#include "types.h"

struct fn_16_5F18_lbl_1_bss_8B614 {
    u8 pad_0[0x30];
    s16 unk_30;
};

extern struct fn_16_5F18_lbl_1_bss_8B614 lbl_1_bss_8B614;
extern u32 lbl_801A66A0[];
extern u32 lbl_801A6D00[];
extern u32 fn_1_870BC(void *, u32, void *, u32, u32, f32);
extern u8 lbl_16_bss_220[];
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

#pragma section code_type ".fzgxpool"
static const u32 fzgx_pool_table1[1] = {0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep1(void) { const u32 *volatile cp; cp = fzgx_pool_table1; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime2(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 20.0f;
    s = 10.0f;
    s = 0.6000000238418579f;
    s = 456.0f;
    s = 0.125f;
    s = 5.0f;
    s = 1.4444444179534912f;
    s = 1.0f;
    s = 46.0f;
    s = 52.0f;
    s = 0.5f;
    s = 71.0f;
    s = 22.0f;
    s = 98.0f;
    s = 93.38823699951172f;
    s = 0.7686274647712708f;
    s = 0.0f;
    d = 4503601774854144.0;
}
static const u32 fzgx_pool_table3[2] = {0xFFFF0000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep3(void) { const u32 *volatile cp; cp = fzgx_pool_table3; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime4(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 32.0f;
    s = 28.0f;
    s = 69.0f;
    s = 338.0f;
    s = 504.0f;
    s = 24.0f;
    s = 8.0f;
    s = 0.7777777910232544f;
    s = 79.0f;
    s = 343.0f;
    s = 155.0f;
    s = 365.0f;
}
static const u32 fzgx_pool_table5[1] = {0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep5(void) { const u32 *volatile cp; cp = fzgx_pool_table5; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime6(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 44.0f;
    s = 248.0f;
    s = 6.0f;
}
static const u32 fzgx_pool_table7[1] = {0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep7(void) { const u32 *volatile cp; cp = fzgx_pool_table7; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime8(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 480.0f;
    s = 142.0f;
    s = 236.0f;
    s = 102.0f;
    s = 107.0f;
    s = 0.625f;
    s = 141.0f;
    s = 7.0f;
    s = 182.04444885253906f;
    s = 180.0f;
    s = 134.0f;
    s = 0.10000000149011612f;
    s = 0.7529411911964417f;
    s = 0.30000001192092896f;
    s = 360.0f;
    d = 4503599627370496.0;
}
static const u32 fzgx_pool_table9[1] = {0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep9(void) { const u32 *volatile cp; cp = fzgx_pool_table9; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime10(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 19.0f;
    s = 17.0f;
    s = 75.0f;
    s = 92.0f;
}
static const u32 fzgx_pool_table11[7] = {0x00FFFF00, 0x00FFFF00, 0x00FFFF00, 0x00FFFF00, 0x00FFFF00, 0x00FFFF00, 0x00FFFF00};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep11(void) { const u32 *volatile cp; cp = fzgx_pool_table11; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime12(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.75f;
    s = 37.0f;
    s = 74.0f;
    s = 26.0f;
    s = 63.0f;
    s = 70.0f;
}
static const u32 fzgx_pool_table13[6] = {0x00FFFF00, 0x00FFFF00, 0x00FFFF00, 0x00FFFF00, 0x00FFFF00, 0x00FFFF00};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep13(void) { const u32 *volatile cp; cp = fzgx_pool_table13; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime14(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 320.0f;
    s = 216.0f;
    s = 122.0f;
    s = 200.0f;
    s = 304.0f;
    s = 40.0f;
    s = 600.0f;
    s = 0.10000002384185791f;
    s = 0.3399999737739563f;
    s = -102.0f;
    s = 0.8999999761581421f;
    s = 0.6600000262260437f;
    s = 0.8888888955116272f;
    s = 95.0f;
    s = 2.0f;
    s = 47.0f;
}
#pragma section code_type ".text"
s32 fn_16_5F18(u32 arg0) {
    void * v6;

    fn_8006F038((void *)(arg0 + 16), (void *)(arg0 + 28), 0);
    lbl_8006DCDC();
    fn_1_F7870(&lbl_1_data_1E5C0);
    lbl_8006D758();
    mathutil_mtxA_rotate_x((s32)(182.04444885253906f * (f32)*(s16 *)(arg0 + 40)));
    mathutil_mtxA_rotate_y((s32)(182.04444885253906f * (lbl_801A66A0[0] % 360)));
    lbl_8006E14C(2.0f);
    lbl_8006DB74((void *)(lbl_801A6D00[0] + 96));
    lbl_8006DFE8((void *)(lbl_801A6D00[0] + 96));
    fn_80072558();
    v6 = ((u8 *)&lbl_16_bss_220 + (*(s16 *)(arg0 + 12) * 1088));
    fn_1_870BC(v6, 0, v6, 0, lbl_1_bss_8B614.unk_30 & 0xFF, 1.0f);
    return 0;
}
/* fzgx:end fn_16_5F18 */

/* fzgx:begin fn_16_607C */
s32 fn_16_607C(u32 arg0) {
    struct fn_16_607C_lbl_1_bss_8B614 *p_lbl_1_bss_8B614;
    struct fn_16_607C_lbl_16_rodata_1DC loc_8;
    u32 elem;
    s16 i;
    f32 v2;
    f32 v3;

    fn_8006F038((void *)(arg0 + 52), (void *)(arg0 + 64), 0);
    lbl_8006DCDC();
    fn_1_F7870(&lbl_1_data_1E5C0);
    loc_8 = lbl_16_rodata_1DC;
    lbl_8006D7DC(&loc_8);
    lbl_8006DB74((void *)((*((struct fn_16_607C_lbl_801A6D00 *)&lbl_801A6D00)).unk_0 + 96));
    lbl_8006DFE8((void *)((*((struct fn_16_607C_lbl_801A6D00 *)&lbl_801A6D00)).unk_0 + 96));
    fn_80072558();
    v2 = (*((struct fn_16_607C_lbl_16_rodata_AC *)&lbl_16_rodata_AC)).unk_0;
    p_lbl_1_bss_8B614 = (struct fn_16_607C_lbl_1_bss_8B614 *)&(*((struct fn_16_607C_lbl_1_bss_8B614 *)&lbl_1_bss_8B614));
    *(f32 *)((u8 *)arg0 + 284) = v2;
    *(f32 *)((u8 *)arg0 + 288) = v2;
    *(f32 *)((u8 *)arg0 + 292) = v2;
    fn_1_8E728((void *)(arg0 + 116), (p_lbl_1_bss_8B614->unk_30 & 0xFF));
    fn_1_9250C((void *)(arg0 + 116));
    v3 = (*((struct fn_16_607C_lbl_16_rodata_AC *)&lbl_16_rodata_AC)).unk_0;
    elem = arg0;
    i = 0;
    while (i < (s16)fn_1_12CB04(*(s16 *)(arg0 + 12))) {
        *(f32 *)((u8 *)elem + 1540) = v3;
        *(f32 *)((u8 *)elem + 1544) = v3;
        *(f32 *)((u8 *)elem + 1548) = v3;
        fn_1_8E728((void *)(elem + 1372), (p_lbl_1_bss_8B614->unk_30 & 0xFF));
        fn_1_9250C((void *)(elem + 1372));
        elem += 1256;
        i++;
    }
    return 0;
}
/* fzgx:end fn_16_607C */

/* fzgx:begin fn_16_61D4 */
#pragma section code_type ".fzgxpool"
static const u32 fn_16_61D4_fzgx_pool_table1[1] = {0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_16_61D4_fzgx_pool_keep1(void) { const u32 *volatile cp; cp = fn_16_61D4_fzgx_pool_table1; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_16_61D4_fzgx_pool_prime2(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 20.0f;
    s = 10.0f;
    s = 0.6000000238418579f;
    s = 456.0f;
    s = 0.125f;
    s = 5.0f;
    s = 1.4444444179534912f;
    s = 1.0f;
    s = 46.0f;
    s = 52.0f;
    s = 0.5f;
    s = 71.0f;
    s = 22.0f;
    s = 98.0f;
    s = 93.38823699951172f;
    s = 0.7686274647712708f;
}
static const u32 fn_16_61D4_fzgx_pool_table3[1] = {0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_16_61D4_fzgx_pool_keep3(void) { const u32 *volatile cp; cp = fn_16_61D4_fzgx_pool_table3; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_16_61D4_fzgx_pool_prime4(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 4503601774854144.0;
}
static const u32 fn_16_61D4_fzgx_pool_table5[1] = {0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_16_61D4_fzgx_pool_keep5(void) { const u32 *volatile cp; cp = fn_16_61D4_fzgx_pool_table5; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_16_61D4_fzgx_pool_prime6(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.0f;
    s = 32.0f;
    s = 28.0f;
    s = 69.0f;
    s = 338.0f;
    s = 504.0f;
    s = 24.0f;
    s = 8.0f;
    s = 0.7777777910232544f;
    s = 79.0f;
    s = 343.0f;
    s = 155.0f;
    s = 365.0f;
}
static const u32 fn_16_61D4_fzgx_pool_table7[1] = {0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_16_61D4_fzgx_pool_keep7(void) { const u32 *volatile cp; cp = fn_16_61D4_fzgx_pool_table7; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_16_61D4_fzgx_pool_prime8(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 44.0f;
    s = 248.0f;
    s = 6.0f;
}
static const u32 fn_16_61D4_fzgx_pool_table9[1] = {0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_16_61D4_fzgx_pool_keep9(void) { const u32 *volatile cp; cp = fn_16_61D4_fzgx_pool_table9; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_16_61D4_fzgx_pool_prime10(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 480.0f;
    s = 142.0f;
    s = 236.0f;
    s = 102.0f;
    s = 107.0f;
    s = 0.625f;
    s = 141.0f;
    s = 7.0f;
    s = 182.04444885253906f;
    s = 180.0f;
    s = 134.0f;
    s = 0.10000000149011612f;
    s = 0.7529411911964417f;
    s = 0.30000001192092896f;
    s = 360.0f;
    d = 4503599627370496.0;
}
static const u32 fn_16_61D4_fzgx_pool_table11[1] = {0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_16_61D4_fzgx_pool_keep11(void) { const u32 *volatile cp; cp = fn_16_61D4_fzgx_pool_table11; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_16_61D4_fzgx_pool_prime12(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 19.0f;
    s = 17.0f;
    s = 75.0f;
    s = 92.0f;
}
static const u32 fn_16_61D4_fzgx_pool_table13[7] = {0x00FFFF00, 0x00FFFF00, 0x00FFFF00, 0x00FFFF00, 0x00FFFF00, 0x00FFFF00, 0x00FFFF00};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_16_61D4_fzgx_pool_keep13(void) { const u32 *volatile cp; cp = fn_16_61D4_fzgx_pool_table13; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_16_61D4_fzgx_pool_prime14(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.75f;
    s = 37.0f;
    s = 74.0f;
    s = 26.0f;
    s = 63.0f;
    s = 70.0f;
}
static const u32 fn_16_61D4_fzgx_pool_table15[6] = {0x00FFFF00, 0x00FFFF00, 0x00FFFF00, 0x00FFFF00, 0x00FFFF00, 0x00FFFF00};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_16_61D4_fzgx_pool_keep15(void) { const u32 *volatile cp; cp = fn_16_61D4_fzgx_pool_table15; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_16_61D4_fzgx_pool_prime16(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 320.0f;
    s = 216.0f;
    s = 122.0f;
    s = 200.0f;
    s = 304.0f;
    s = 40.0f;
    s = 600.0f;
    s = 0.10000002384185791f;
    s = 0.3399999737739563f;
    s = -102.0f;
    s = 0.8999999761581421f;
    s = 0.6600000262260437f;
    s = 0.8888888955116272f;
    s = 95.0f;
    s = 2.0f;
    s = 47.0f;
    s = 16.0f;
}
static const u32 fn_16_61D4_fzgx_pool_table17[3] = {0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_16_61D4_fzgx_pool_keep17(void) { const u32 *volatile cp; cp = fn_16_61D4_fzgx_pool_table17; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_16_61D4_fzgx_pool_prime18(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 440.0f;
    s = 484.0f;
    s = 3.0f;
    s = 1.600000023841858f;
}
#pragma section code_type ".text"




/* Clamps x to 0..1. */
static inline f32 profile_clamp01(f32 x) {
    if (x < 0.0f) {
        return 0.0f;
    } else if (x > 1.0f) {
        return 1.0f;
    }
    return x;
}

void fn_16_61D4(void) {
    ProfilePacket pkt;
    f32 t;
    f32 val;

    if ((lbl_1_bss_8B614.unk_4c & /* fzgx-allow: A1 flag bit test */ 0x80000000) != 0
        && (lbl_1_bss_8B614.unk_4c & 0x04000000) != 0) {
        t = lbl_1_bss_8B614.unk_52 / (lbl_1_bss_8B614.unk_54 / 2.0f);
        val = profile_clamp01(t);
        pkt = (*((const ProfilePacket *)&lbl_1_rodata_26F8));
        pkt.unk_04 = 440.0f;
        pkt.unk_08 = 484.0f;
        pkt.unk_0c = 3.0f;
        pkt.unk_2c = val;
        pkt.unk_30 = 14;
        fn_1_8D3F8(&lbl_16_bss_154[25], &pkt, (void *)(s32 (*)(u32))(fn_16_607C), &lbl_1_bss_8B614);
        pkt = (*((const ProfilePacket *)&lbl_1_rodata_26F8));
        pkt.unk_00 = *(u32 *)(&lbl_16_data_830C0[(s16)fn_1_12C930(lbl_1_bss_8B614.unk_0c) * 16]
                             + lbl_1_bss_8B614.unk_30 * 4);
        pkt.unk_04 = 440.0f;
        pkt.unk_08 = 456.0f;
        pkt.unk_0c = 2.0f;
        pkt.unk_2c = 1.0f - val;
        pkt.unk_30 = 14;
        pkt.unk_10 *= 1.6f;
        pkt.unk_14 *= 1.6f;
        fn_1_4F734( (FontDrawPacket*)(void *)(&pkt));
        return;
    }
    if (lbl_1_bss_8B614.unk_58 == 4) {
        pkt = (*((const ProfilePacket *)&lbl_1_rodata_26F8));
        pkt.unk_04 = 440.0f;
        pkt.unk_08 = 484.0f;
        pkt.unk_0c = 3.0f;
        pkt.unk_2c = 1.0f;
        pkt.unk_30 = 14;
        fn_1_8D3F8(&lbl_16_bss_154[25], &pkt, (void *)(s32 (*)(u32))(fn_16_607C), &lbl_1_bss_8B614);
        return;
    }
    pkt = (*((const ProfilePacket *)&lbl_1_rodata_26F8));
    pkt.unk_00 = *(u32 *)(&lbl_16_data_830C0[(s16)fn_1_12C930(lbl_1_bss_8B614.unk_0c) * 16]
                             + lbl_1_bss_8B614.unk_30 * 4);
    pkt.unk_04 = 440.0f;
    pkt.unk_08 = 456.0f;
    pkt.unk_0c = 2.0f;
    pkt.unk_2c = 1.0f;
    pkt.unk_30 = 14;
    pkt.unk_10 *= 1.6f;
    pkt.unk_14 *= 1.6f;
    fn_1_4F734( (FontDrawPacket*)(void *)(&pkt));
}
/* fzgx:end fn_16_61D4 */

/* fzgx:begin fn_16_6508 */
#pragma section code_type ".fzgxpool"
static const u32 fn_16_6508_fzgx_pool_table1[1] = {0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_16_6508_fzgx_pool_keep1(void) { const u32 *volatile cp; cp = fn_16_6508_fzgx_pool_table1; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_16_6508_fzgx_pool_prime2(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 20.0f;
    s = 10.0f;
    s = 0.6f;
    s = 456.0f;
    s = 0.125f;
    s = 5.0f;
    s = 1.4444444179534912f;
    s = 1.0f;
    s = 46.0f;
    s = 52.0f;
    s = 0.5f;
    s = 71.0f;
    s = 22.0f;
    s = 98.0f;
    s = 93.38823699951172f;
    s = 0.76862746477127075f;
}
static const u32 fn_16_6508_fzgx_pool_table3[1] = {0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_16_6508_fzgx_pool_keep3(void) { const u32 *volatile cp; cp = fn_16_6508_fzgx_pool_table3; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_16_6508_fzgx_pool_prime4(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 4503601774854144.0;
}
static const u32 fn_16_6508_fzgx_pool_table5[1] = {0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_16_6508_fzgx_pool_keep5(void) { const u32 *volatile cp; cp = fn_16_6508_fzgx_pool_table5; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_16_6508_fzgx_pool_prime6(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.0f;
    s = 32.0f;
    s = 28.0f;
    s = 69.0f;
    s = 338.0f;
    s = 504.0f;
    s = 24.0f;
    s = 8.0f;
    s = 0.7777777910232544f;
    s = 79.0f;
    s = 343.0f;
    s = 155.0f;
    s = 365.0f;
}
static const u32 fn_16_6508_fzgx_pool_table7[1] = {0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_16_6508_fzgx_pool_keep7(void) { const u32 *volatile cp; cp = fn_16_6508_fzgx_pool_table7; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_16_6508_fzgx_pool_prime8(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 44.0f;
    s = 248.0f;
    s = 6.0f;
}
static const u32 fn_16_6508_fzgx_pool_table9[1] = {0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_16_6508_fzgx_pool_keep9(void) { const u32 *volatile cp; cp = fn_16_6508_fzgx_pool_table9; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_16_6508_fzgx_pool_prime10(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 480.0f;
    s = 142.0f;
    s = 236.0f;
    s = 102.0f;
    s = 107.0f;
    s = 0.625f;
    s = 141.0f;
    s = 7.0f;
    s = 182.04444885253906f;
    s = 180.0f;
    s = 134.0f;
    s = 0.1f;
    s = 0.7529411911964417f;
    s = 0.3f;
    s = 360.0f;
    s = 176.0f;
}
static const u32 fn_16_6508_fzgx_pool_table11[2] = {0x00000000, 0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_16_6508_fzgx_pool_keep11(void) { const u32 *volatile cp; cp = fn_16_6508_fzgx_pool_table11; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_16_6508_fzgx_pool_prime12(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 19.0f;
    s = 17.0f;
    s = 75.0f;
    s = 92.0f;
}
static const u32 fn_16_6508_fzgx_pool_table13[7] = {0x00FFFF00, 0x00FFFF00, 0x00FFFF00, 0x00FFFF00, 0x00FFFF00, 0x00FFFF00, 0x00FFFF00};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_16_6508_fzgx_pool_keep13(void) { const u32 *volatile cp; cp = fn_16_6508_fzgx_pool_table13; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_16_6508_fzgx_pool_prime14(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.75f;
    s = 37.0f;
    s = 74.0f;
    s = 26.0f;
    s = 63.0f;
    s = 70.0f;
}
static const u32 fn_16_6508_fzgx_pool_table15[6] = {0x00FFFF00, 0x00FFFF00, 0x00FFFF00, 0x00FFFF00, 0x00FFFF00, 0x00FFFF00};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_16_6508_fzgx_pool_keep15(void) { const u32 *volatile cp; cp = fn_16_6508_fzgx_pool_table15; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_16_6508_fzgx_pool_prime16(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 320.0f;
    s = 216.0f;
    s = 122.0f;
    s = 200.0f;
    s = 304.0f;
    s = 40.0f;
    s = 600.0f;
    s = 0.10000002384185791f;
    s = 0.3399999737739563f;
    s = -102.0f;
    s = 0.9f;
    s = 0.66f;
    s = 0.8888888955116272f;
    s = 95.0f;
    s = 2.0f;
    s = 47.0f;
    s = 16.0f;
}
static const u32 fn_16_6508_fzgx_pool_table17[3] = {0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_16_6508_fzgx_pool_keep17(void) { const u32 *volatile cp; cp = fn_16_6508_fzgx_pool_table17; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_16_6508_fzgx_pool_prime18(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 440.0f;
    s = 484.0f;
    s = 3.0f;
    s = 1.6f;
    s = 240.0f;
    s = 300.0f;
    s = 56.0f;
    s = 0.6666666865348816f;
}
#pragma section code_type ".text"





#define MAX(a, b) ((a) > (b) ? (a) : (b))

static u32 fn_16_6508_fzgx_pool_data_lbl_16_data_82DB0[94] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0x4E4F2E00, 0x0, 0x4E414D45, 0x0, 0x43484152, 0x41435445, 0x52204C49, 0x53540000,
    0x53656C65, 0x63742061, 0x2050696C, 0x6F742074, 0x6F205669, 0x65772E20, 0x0, 0x8CA982BD,
    0x82A28370, 0x8343838D, 0x83628367, 0x82F09149, 0x82F182C5, 0x82AD82BE, 0x82B382A2, 0x81420000,  /* fzgx-allow: A1 retail data bytes */
    0x50494C4F, 0x54204441, 0x54410000, 0x4D414348, 0x494E4500, 0x4D616368, 0x696E6520, 0x496E7472,
    0x6F647563, 0x74696F6E, 0x73000000, 0x837D8356, 0x83938FD0, 0x89EE0000, 0x56696577, 0x204D6F76,
    0x69650000, 0x8380815B, 0x8372815B, 0x82F08CA9, 0x82E90000, 0x526F7461, 0x74696F6E, 0x0,
    0x89F1935D, 0x0, 0x5A6F6F6D, 0x0, 0x8359815B, 0x83800000, 0x4261636B, 0x0,
    0x96DF82E9, 0x0, 0x4D616465, 0x20427900, 0x90BB8DEC, 0x0, 0x456E6769, 0x6E650000,
    0x83478393, 0x83578393, 0x0, 0x57656967, 0x68740000, 0x918D8F64, 0x97CA0000, 0x426F6479,
    0x20537472, 0x656E6774, 0x68000000, 0x837B8366, 0x834290AB, 0x945C0000, 0x426F6F73, 0x74205374,
    0x72656E67, 0x74680000, 0x8375815B, 0x83588367, 0x90AB945C, 0x0, 0x47726970, 0x20537472,
    0x656E6774, 0x68000000, 0x834F838A, 0x83628376, 0x90AB945C, 0x0
};
static u32 fn_16_6508_fzgx_pool_data_lbl_16_data_82F28[17][6] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    (u32)lbl_16_data_82DB0__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82DB0__fzgx_offset_0, (u32)lbl_16_data_82DB8__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0,
    (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82DB8__fzgx_offset_0, (u32)lbl_16_data_82DC0__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0,
    (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82DC0__fzgx_offset_0, (u32)lbl_16_data_82DD0__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82DEC__fzgx_offset_0,
    (u32)lbl_16_data_82E10__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82E10__fzgx_offset_0, (u32)lbl_16_data_82E1C__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0,
    (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82E1C__fzgx_offset_0, (u32)lbl_16_data_82E24__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0,
    (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82E3C__fzgx_offset_0, (u32)lbl_16_data_82E48__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82E54__fzgx_offset_0,
    (u32)lbl_16_data_82E64__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82E70__fzgx_offset_0, (u32)lbl_16_data_82E78__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0,
    (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82E80__fzgx_offset_0, (u32)lbl_16_data_82E88__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0,
    (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82E90__fzgx_offset_0, (u32)lbl_16_data_82E98__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82EA0__fzgx_offset_0,
    (u32)lbl_16_data_82EA8__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82EB0__fzgx_offset_0, (u32)lbl_16_data_82EBC__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0,
    (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82EC4__fzgx_offset_0, (u32)lbl_16_data_82ECC__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0,
    (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82EDC__fzgx_offset_0, (u32)lbl_16_data_82EE8__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82EF8__fzgx_offset_0,
    (u32)lbl_16_data_82F08__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82DB4__fzgx_offset_0, (u32)lbl_16_data_82F18__fzgx_offset_0
};
static u32 fn_16_6508_fzgx_pool_data_lbl_16_data_830C0[227] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0x6500, 0x6501, 0x6502, 0x6503, 0x6D00, 0x6D01, 0x6D02, 0x6D03,
    0x8000, 0x8001, 0x8002, 0x8003, 0x5800, 0x5801, 0x5802, 0x5803,
    0x6900, 0x6901, 0x6902, 0x6903, 0x7500, 0x7501, 0x7502, 0x7503,
    0x6400, 0x6401, 0x6402, 0x6403, 0x7400, 0x7401, 0x7402, 0x7403,
    0x6300, 0x6301, 0x6302, 0x6303, 0x6C00, 0x6C01, 0x6C02, 0x6C03,
    0x5A00, 0x5A01, 0x5A02, 0x5A03, 0x6E00, 0x6E01, 0x6E02, 0x6E03,
    0x8200, 0x8201, 0x8202, 0x8203, 0x6B00, 0x6B01, 0x6B02, 0x6B03,
    0x7900, 0x7901, 0x7902, 0x7903, 0x6800, 0x6801, 0x6802, 0x6803,
    0x6A00, 0x6A01, 0x6A02, 0x6A03, 0x5900, 0x5901, 0x5902, 0x5903,
    0x6F00, 0x6F01, 0x6F02, 0x6F03, 0x5700, 0x5701, 0x5702, 0x5703,
    0x7200, 0x7201, 0x7202, 0x7203, 0x7E00, 0x7E01, 0x7E02, 0x7E03,
    0x7300, 0x7301, 0x7302, 0x7303, 0x7100, 0x7101, 0x7102, 0x7103,
    0x5B00, 0x5B01, 0x5B02, 0x5B03, 0x8100, 0x8101, 0x8102, 0x8103,
    0x6200, 0x6201, 0x6202, 0x6203, 0x7A00, 0x7A01, 0x7A02, 0x7A03,
    0x5D00, 0x5D01, 0x5D02, 0x5D03, 0x7C00, 0x7C01, 0x7C02, 0x7C03,
    0x5C00, 0x5C01, 0x5C02, 0x5C03, 0x6100, 0x6101, 0x6102, 0x6103,
    0x6000, 0x6001, 0x6002, 0x6003, 0x5E00, 0x5E01, 0x5E02, 0x5E03,
    0x7F00, 0x7F01, 0x7F02, 0x7F03, 0x5F00, 0x5F01, 0x5F02, 0x5F03,
    0x7700, 0x7701, 0x7702, 0x7703, 0x7000, 0x7001, 0x7002, 0x7003,
    0x7600, 0x7601, 0x7602, 0x7603, 0x7800, 0x7801, 0x7802, 0x7803,
    0x7D00, 0x7D01, 0x7D02, 0x7D03, 0x6700, 0x6701, 0x6702, 0x6703,
    0x7B00, 0x7B01, 0x7B02, 0x7B03, 0x6600, 0x6601, 0x6602, 0x6603,
    0x4A00, 0x5400, 0x3800, 0x3E00, 0x3700, 0x5500, 0x3000, 0x3500,
    0x3A00, 0x4000, 0x4400, 0x5000, 0x3300, 0x2E00, 0x3100, 0x4F00,
    0x3900, 0x3D00, 0x4C00, 0x3F00, 0x4800, 0x5200, 0x4500, 0x5300,
    0x3C00, 0x5600, 0x4300, 0x4200, 0x3200, 0x2F00, 0x3400, 0x3600,
    0x4D00, 0x4600, 0x4100, 0x5100, 0x4E00, 0x4700, 0x3B00, 0x4B00,
    0x4900, 0x25732530, 0x32640000, 0x81F40000, 0x25303264, 0x0, 0x31303030, 0x6B670000,
    0x25730A00, 0x2534646B, 0x670A0000
};
static u32 fzgx_pool_data_lbl_16_data_82DB0_69C[2] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0x63307838, 0x33623400
};
static u32 fzgx_pool_data_lbl_16_data_82DB0_6A4[2] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0x63307838, 0x33623200
};

static inline char * fn_16_6508_array_read(char * *array, s32 index) { return array[index]; }
void fn_16_6508(void *context) {
    fn_16_6508_ProfileState *state;
    char **namesA;
    char **namesB;
    s16 x;
    s32 y;
    u32 (*names)[6];
    FontDrawPacket pkt;

    
    pkt = lbl_1_rodata_26F8;
    state = &(*((fn_16_6508_ProfileState *)&lbl_1_bss_8B614));
    pkt.x = 320.0f;
    pkt.y = 240.0f + lbl_1_rodata_8558[state->unk_c];
    pkt.z = 300.0f;
    pkt.flags = 10;
    fn_1_8D3F8( (void *)(ProfileCar *)((((ProfileCar *)&lbl_16_bss_154))), (void *)(FontDrawPacket *)(&pkt), (void *)(s32 (*)(u32))(fn_16_5F18), (void *)(fn_16_6508_ProfileState *)(state));
    fn_16_61D4();
    fn_1_133DBC(NULL);
    fn_16_2560(state->unk_c);
    fn_1_49410();
    fn_1_495B0(0x80000000);
    fn_1_4965C(2);
    fn_1_4955C(0.5f, 0.5f);
    fn_1_495C8(8);
    fn_1_495A0(1.0f);
    fn_1_4955C(0.5f, 0.5f);

    names = fn_16_6508_fzgx_pool_data_lbl_16_data_82F28;
    namesB = (char **)names[7];
    namesA = (char **)names[6];
    x = 0x275 - (s32)MAX(fn_1_4B068(fn_16_6508_array_read(namesA, ((fn_16_6508_ProfileState *)&lbl_1_bss_8B614)->unk_a)), fn_1_4B068(fn_16_6508_array_read(namesB, ((fn_16_6508_ProfileState *)&lbl_1_bss_8B614)->unk_a)));
    if (fn_1_A5DC4()) {
        x += 0x5e;
    }
    y = x - 20;

    fn_1_496FC(y, 56.0f);
    fn_1_4954C(5.0f);
    fn_1_4955C(0.6666667f, 0.6666667f);
    fn_1_4AE0C(((char *)fzgx_pool_data_lbl_16_data_82DB0_69C));
    fn_1_4955C(0.5f, 0.5f);
    fn_1_496FC(x, 56.0f);
    fn_1_4AE0C(fn_16_6508_array_read(namesA, ((fn_16_6508_ProfileState *)&lbl_1_bss_8B614)->unk_a));

    if (((s32)fn_1_FA1A8(state->unk_c)) == 1) {
        fn_1_496FC(y, 74.0f);
        fn_1_4955C(0.6666667f, 0.6666667f);
        fn_1_4AE0C(((char *)fzgx_pool_data_lbl_16_data_82DB0_6A4));
        fn_1_4955C(0.5f, 0.5f);
        fn_1_496FC(x, 74.0f);
        fn_1_4AE0C(fn_16_6508_array_read(namesB, ((fn_16_6508_ProfileState *)&lbl_1_bss_8B614)->unk_a));
    }

    if (fn_1_A5DC4()) {
        fn_16_2EEC(state->unk_c, -0x46, 0x17c);
    } else {
        fn_16_2EEC(state->unk_c, 0x18, 0x17c);
    }
    fn_16_3340(state->unk_c);
}
/* fzgx:end fn_16_6508 */

/* fzgx:begin fn_16_6834 */
u8 lbl_16_data_83440[] = {
    0x25U, 0x73U, 0x0AU, 0x00U, 0x25U, 0x34U, 0x64U, 0x6BU, 0x67U, 0x0AU, 0x00U, 0x00U, 0x63U, 0x30U, 0x78U, 0x38U, 0x33U, 0x62U, 0x34U, 0x00U, 0x63U, 0x30U, 0x78U, 0x38U, 0x33U, 0x62U, 0x32U, 0x00U
};

f32 fn_16_6834(arg0, arg1)
u32 arg0;
f32 arg1;
{
    struct fn_16_6834_lbl_16_rodata_58 *p;
    f32 v;
    p = (struct fn_16_6834_lbl_16_rodata_58 *)&lbl_16_rodata_58;
    switch ((s16)arg0) {
    case 0: v = p->unk_70; break;
    case 1: v = p->unk_70; break;
    case 2: v = p->unk_1B0; break;
    case 3: v = p->unk_1B0; break;
    case 4: v = p->unk_8; break;
    case 5: v = p->unk_1B4; break;
    case 6: v = p->unk_70; break;
    case 7: v = p->unk_8; break;
    case 8: v = p->unk_1B8; break;
    case 9: v = p->unk_1B4; break;
    case 10: v = p->unk_1BC; break;
    case 11: v = p->unk_8; break;
    case 12: v = p->unk_1C0; break;
    case 13: v = p->unk_70; break;
    case 14: v = p->unk_1B4; break;
    case 15: v = p->unk_70; break;
    case 16: v = p->unk_8; break;
    case 17: v = p->unk_1B0; break;
    case 18: v = p->unk_180; break;
    case 19: v = p->unk_1B8; break;
    case 20: v = p->unk_1B8; break;
    case 21: v = p->unk_B8; break;
    case 22: v = p->unk_70; break;
    case 23: v = p->unk_1B4; break;
    case 24: v = p->unk_B8; break;
    case 25: v = p->unk_1BC; break;
    case 26: v = p->unk_1B0; break;
    case 27: v = p->unk_1B4; break;
    case 28: v = p->unk_1BC; break;
    case 29: v = p->unk_1B8; break;
    case 30: v = p->unk_1C4; break;
    case 31: v = p->unk_1C4; break;
    case 32: v = p->unk_34; break;
    case 33: v = p->unk_1B8; break;
    case 34: v = p->unk_1B4; break;
    case 35: v = p->unk_70; break;
    case 36: v = p->unk_8; break;
    case 37: v = p->unk_1BC; break;
    case 38: v = p->unk_8; break;
    case 39: v = p->unk_1C8; break;
    case 40: v = p->unk_1C4; break;
    default: v = p->unk_54; break;
    }
    return p->unk_1CC * v;
}
/* fzgx:end fn_16_6834 */

/* fzgx:begin fn_16_69B8 noprologue */
#include "types.h"
#pragma section code_type ".fzgxpool"
static const u32 fzgx_pool_table1[1] = {0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep1(void) { const u32 *volatile cp; cp = fzgx_pool_table1; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime2(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 20.0f;
    s = 10.0f;
    s = 0.6000000238418579f;
    s = 456.0f;
    s = 0.125f;
    s = 5.0f;
    s = 1.4444444179534912f;
    s = 1.0f;
    s = 46.0f;
    s = 52.0f;
    s = 0.5f;
    s = 71.0f;
    s = 22.0f;
    s = 98.0f;
    s = 93.38823699951172f;
    s = 0.7686274647712708f;
    s = 0.0f;
    d = 4503601774854144.0;
}
static const u32 fzgx_pool_table3[2] = {0xFFFF0000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep3(void) { const u32 *volatile cp; cp = fzgx_pool_table3; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime4(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 32.0f;
    s = 28.0f;
    s = 69.0f;
    s = 338.0f;
    s = 504.0f;
    s = 24.0f;
    s = 8.0f;
    s = 0.7777777910232544f;
    s = 79.0f;
    s = 343.0f;
    s = 155.0f;
    s = 365.0f;
}
static const u32 fzgx_pool_table5[1] = {0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep5(void) { const u32 *volatile cp; cp = fzgx_pool_table5; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime6(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 44.0f;
    s = 248.0f;
    s = 6.0f;
}
static const u32 fzgx_pool_table7[1] = {0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep7(void) { const u32 *volatile cp; cp = fzgx_pool_table7; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime8(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 480.0f;
    s = 142.0f;
    s = 236.0f;
    s = 102.0f;
    s = 107.0f;
    s = 0.625f;
    s = 141.0f;
    s = 7.0f;
    s = 182.04444885253906f;
    s = 180.0f;
    s = 134.0f;
    s = 0.10000000149011612f;
    s = 0.7529411911964417f;
    s = 0.30000001192092896f;
    s = 360.0f;
    d = 4503599627370496.0;
}
static const u32 fzgx_pool_table9[1] = {0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep9(void) { const u32 *volatile cp; cp = fzgx_pool_table9; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime10(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 19.0f;
    s = 17.0f;
    s = 75.0f;
    s = 92.0f;
}
static const u32 fzgx_pool_table11[7] = {0x00FFFF00, 0x00FFFF00, 0x00FFFF00, 0x00FFFF00, 0x00FFFF00, 0x00FFFF00, 0x00FFFF00};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep11(void) { const u32 *volatile cp; cp = fzgx_pool_table11; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime12(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.75f;
    s = 37.0f;
    s = 74.0f;
    s = 26.0f;
    s = 63.0f;
    s = 70.0f;
}
static const u32 fzgx_pool_table13[6] = {0x00FFFF00, 0x00FFFF00, 0x00FFFF00, 0x00FFFF00, 0x00FFFF00, 0x00FFFF00};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep13(void) { const u32 *volatile cp; cp = fzgx_pool_table13; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime14(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 320.0f;
    s = 216.0f;
    s = 122.0f;
    s = 200.0f;
    s = 304.0f;
    s = 40.0f;
    s = 600.0f;
    s = 0.10000002384185791f;
    s = 0.3399999737739563f;
    s = -102.0f;
    s = 0.8999999761581421f;
    s = 0.6600000262260437f;
    s = 0.8888888955116272f;
    s = 95.0f;
    s = 2.0f;
    s = 47.0f;
    s = 16.0f;
}
static const u32 fzgx_pool_table15[3] = {0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep15(void) { const u32 *volatile cp; cp = fzgx_pool_table15; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime16(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 440.0f;
    s = 484.0f;
    s = 3.0f;
    s = 1.600000023841858f;
    s = 240.0f;
    s = 300.0f;
    s = 56.0f;
    s = 0.6666666865348816f;
    s = 9.0f;
    s = 11.0f;
    s = 14.0f;
    s = 12.0f;
    s = 15.0f;
    s = 13.0f;
    s = 18.0f;
    s = 0.05000000074505806f;
}
#pragma section code_type ".text"

struct fn_16_69B8_vec3 {
    f32 x;
    f32 y;
    f32 z;
};
struct fn_16_69B8_lbl_801A6D00 {
    u32 unk_0;
};
struct fn_16_69B8_lbl_1_bss_8B614 {
    u8 pad_0[0x30];
    s16 unk_30;
};

extern struct fn_16_69B8_lbl_1_bss_8B614 lbl_1_bss_8B614;
extern struct fn_16_69B8_lbl_801A6D00 lbl_801A6D00;
extern f32 fn_16_6834(s16);
extern u32 fn_1_870BC(u32, u32, u32, u32, u32, f32);
extern u8 lbl_16_bss_220[];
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
extern void lbl_8006E0A4(void *);
extern void lbl_8006E14C(f32);

s32 fn_16_69B8(u32 arg0) {
    struct fn_16_69B8_vec3 loc_8 = { 0.0f, 0.0f, 0.0f };
    void *v5;
    loc_8.y = (-fn_16_6834(*(s16 *)(arg0 + 12)));
    fn_8006F038((void *)(arg0 + 16), (void *)(arg0 + 28), 0);
    lbl_8006DCDC();
    fn_1_F7870(&lbl_1_data_1E5C0);
    lbl_8006D758();
    mathutil_mtxA_rotate_x((s32)(182.04444885253906f * (s32)*(s16 *)(arg0 + 40)));
    mathutil_mtxA_rotate_y((s32)(182.04444885253906f * (s32)*(s16 *)(arg0 + 42)));
    lbl_8006E0A4(&loc_8);
    lbl_8006E14C(2.0f);
    lbl_8006DB74((void *)(lbl_801A6D00.unk_0 + 96));
    lbl_8006DFE8((void *)(lbl_801A6D00.unk_0 + 96));
    fn_80072558();
    v5 = (lbl_16_bss_220 + (*(s16 *)(arg0 + 12) * 1088));
    fn_1_870BC((u32)v5, 0, (u32)v5, 0, (lbl_1_bss_8B614.unk_30 & 0xFF), 1.0f);
    return 0;
}
/* fzgx:end fn_16_69B8 */

/* fzgx:begin fn_16_6B24 noprologue */
#include "types.h"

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

struct fn_16_6B24_lbl_1_bss_8B614 {
    u8 pad_0[0xA];
    s16 unk_A;
    s16 unk_C;
    u8 pad_E[0x1E];
    s32 unk_2C;
};

struct fn_16_6B24_lbl_16_data_82F28 {
    u8 pad_0[0xC0];
    u32 unk_C0[1];
    u8 pad_C4[0x14];
    u32 unk_D8[1];
    u8 pad_DC[0x14];
    u32 unk_F0[1];
};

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

extern struct fn_16_6B24_lbl_16_data_82F28 lbl_16_data_82F28;
extern struct fn_16_6B24_lbl_16_rodata_58 lbl_16_rodata_58;
extern struct fn_16_6B24_lbl_1_bss_8B614 lbl_1_bss_8B614;
extern struct fn_16_6B24_loc lbl_1_rodata_26F8;
extern f32 lbl_16_bss_154[50];
extern char lbl_16_data_83500[33];

extern s32 fn_1_A5DC4(void);
extern u32 fn_16_2560(u32);
extern u32 fn_16_2EEC(u32, u32, u32);
extern u32 fn_16_3BCC(u32, u32, u32);
extern void fn_16_69B8(void);
extern u32 fn_1_49410(void);
extern void fn_1_133DBC(void *);
extern void fn_1_4955C(f32, f32);
extern void fn_1_495B0(u32);
extern void fn_1_495C8(u8);
extern void fn_1_4965C(u8);
extern void fn_1_496FC(f32, f32);
extern void fn_1_4AE0C(const char *, ...);
extern void fn_1_8D3F8(void *, void *, void *, void *);

static inline u32 fn_16_6B24_array_read(u32 *array, s32 index) { return array[index]; }
void fn_16_6B24(void *context) {
    struct fn_16_6B24_lbl_16_rodata_58 *p_lbl_16_rodata_58;
    struct fn_16_6B24_lbl_1_bss_8B614 *p_lbl_1_bss_8B614;
    struct fn_16_6B24_loc loc_8;
    f32 v1;

    p_lbl_16_rodata_58 = (struct fn_16_6B24_lbl_16_rodata_58 *)&lbl_16_rodata_58;
    loc_8 = lbl_1_rodata_26F8;
    loc_8.unk_4 = p_lbl_16_rodata_58->unk_140;
    loc_8.unk_8 = p_lbl_16_rodata_58->unk_1A0;
    loc_8.unk_C = p_lbl_16_rodata_58->unk_1A4;
    if ((s8)fn_1_A5DC4() != 0) {
    loc_8.unk_10 = loc_8.unk_10 * p_lbl_16_rodata_58->unk_1DC;
    loc_8.unk_14 = loc_8.unk_14 * p_lbl_16_rodata_58->unk_1DC;
    }
    loc_8.unk_30 = 10;
    fn_1_8D3F8(lbl_16_bss_154, &loc_8, fn_16_69B8, &lbl_1_bss_8B614);
    fn_1_133DBC(0);
    p_lbl_1_bss_8B614 = (struct fn_16_6B24_lbl_1_bss_8B614 *)&lbl_1_bss_8B614;
    if (p_lbl_1_bss_8B614->unk_2C == 0) {
    fn_16_2560(p_lbl_1_bss_8B614->unk_C);
    if ((s8)fn_1_A5DC4() != 0) {
    fn_16_2EEC(p_lbl_1_bss_8B614->unk_C, -70, 102);
    } else {
    fn_16_2EEC(p_lbl_1_bss_8B614->unk_C, 24, 102);
    }
    fn_16_3BCC(p_lbl_1_bss_8B614->unk_C, 616, 439);
    }
    fn_1_49410();
    fn_1_495B0(0x80000000);
    fn_1_4965C(2);
    v1 = p_lbl_16_rodata_58->unk_2C;
    fn_1_4955C(v1, v1);
    fn_1_495C8(16);
    if ((s8)fn_1_A5DC4() != 0) {
    fn_1_496FC(p_lbl_16_rodata_58->unk_1E0, p_lbl_16_rodata_58->unk_10);
    } else {
    fn_1_496FC(p_lbl_16_rodata_58->unk_6C, p_lbl_16_rodata_58->unk_10);
    }
    fn_1_4AE0C(lbl_16_data_83500,
    fn_16_6B24_array_read(lbl_16_data_82F28.unk_C0, lbl_1_bss_8B614.unk_A),
    fn_16_6B24_array_read(lbl_16_data_82F28.unk_D8, lbl_1_bss_8B614.unk_A),
    fn_16_6B24_array_read(lbl_16_data_82F28.unk_F0, lbl_1_bss_8B614.unk_A));
}
/* fzgx:end fn_16_6B24 */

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
