#include "rel/main_rel/course_background.h"
#include "rel/main_rel/machine_display.h"
#include "rel/main_rel/car_name.h"
#include "types.h"
#include "game/vec3.h"
#include "version.h"
#include "rel/main_rel/sprite_color.h"
#include "ppc_intrinsics.h"
#include "dolphin/types.h"
#include "msl/math.h"
#include "rel/main_rel/globals.h"
#include "game/pad.h"
#include "rel/main_rel/sel_static_disp.h"
#include "font.h"
#include "rel/main_rel/custom_memcard.h"
#include "rel/main_rel/burner.h"
#include "fpscr_trunc.h"
#include "psvec.h"

typedef struct {
    f32 x, y, z;
} StatVec;

/* machine parameter record (0xB4 bytes, see burner.h MachineParameterRecord) */
typedef struct {
    const char *name;
    f32 unk_4;
    f32 unk_8;
    f32 unk_C;
    u8 pad_10[0x10];
    f32 unk_20;
    u8 pad_24[0x20];
    f32 unk_44;
    u8 pad_48[0xC];
    StatVec unk_54;
    u8 pad_60[0xC];
    StatVec unk_6C;
    u8 pad_78[0x3C];
} StatRecord;


typedef struct {
    u32 value[22];
} Fn139F18Data;

typedef struct StaticDispParams {
    s32 id;
    f32 x;
    f32 y;
    f32 z;
    u32 unk1[8];
    s32 count;
    u32 unk2[9];
} StaticDispParams;

struct Struct_26F8 {
    u32 unk00;
    f32 unk04;
    f32 unk08;
    f32 unk0C;
    u8 pad10[0x1C];
    f32 unk2C;
    u32 unk30;
    u8 pad34[4];
    u32 unk38;
    u8 pad3C[0x1C];
};

typedef struct {
    s32 type;
    f32 x;
    f32 y;
    f32 z;
    f32 sx;
    f32 sy;
    u8 pad_18[0x18];
    u32 flags;
    u32 pad_34;
    u32 color;
    u8 pad_3C[0x1C];
} FontPkt;

typedef struct {
    u32 f00;
    f32 f04;
    f32 f08;
    f32 f0C;
    f32 f10;
    f32 f14;
    u8  f18[0x18];
    u32 f30;
    u32 f34;
    u8  f38;
    u8  f39;
    u8  f3A;
    u8  f3B[0x15];
    u32 f50;
    u32 f54;
} fn_1_141360_Pkt;

struct fn_1_1418EC_Pkt {
	u32 index;
	f32 x;
	f32 y;
	f32 z;
	u8 pad[32];
	u32 flags;
	u8 tail[36];
};

struct fn_1_13ABA8_packet {
    u32 flags;
    f32 x, y, z;
    u32 tail[18];
};

struct fn_1_13A460_Loc {
    u32 a0[1];
    f32 f_04;
    f32 f_08;
    f32 f_0C;
    f32 f_10;
    f32 f_14;
    u8 pad_18[0x18];
    u32 n_30;
    u8 pad_34[0x24];
};

typedef struct Sig_fn_8006F038_Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Sig_fn_8006F038_Vec3;

typedef struct {
    u8 pad_0[0x54];
    f32 unk_54;
} Fn1392E0Arg0;

typedef struct {
    f32 unk_0;
    f32 unk_4;
    u8 pad_8[0x1C];
    f32 unk_24;
    f32 unk_28;
} Fn1392E0Arg1;


typedef struct fn_1_13A460_Sig_fn_1_8D3F8_Fn1_8D3F8Car {
    f32 field_00;
    f32 field_04;
    f32 field_08;
    f32 field_0c;
    f32 field_10;
    f32 field_14;
    f32 field_18;
    f32 field_1c;
    f32 field_20;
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
    u8 field_40[4];
    f32 field_44;
    f32 field_48;
    f32 field_4c;
    f32 field_50;
    s16 field_54;
    u8 pad_56[2];
    s32 field_58;
    u8 field_5c[4];
    u32 field_60;
} fn_1_13A460_Sig_fn_1_8D3F8_Fn1_8D3F8Car;

struct fn_1_13ABA8_lbl_1_rodata_8C14 {
    u32 unk_0; u32 unk_4; u32 unk_8; u32 unk_C; u32 unk_10; u32 unk_14;
};

struct fn_1_13ABA8_lbl_1_rodata_8C2C {
    u32 unk_0; u32 unk_4; u32 unk_8; u32 unk_C; u32 unk_10; u32 unk_14;
};

typedef struct {
    u32 words[22];
} FnData;

typedef struct {
    char s[17]; } fn_1_13EA9C_Str17;

typedef struct { char s[29]; } fn_1_13EA9C_Str29;

typedef struct { u8 a, b, c, d; } Ent;

typedef struct { Ent e[5]; } Tbl;

struct S16 {
	u32 a;
	u32 b;
	u32 c;
	u16 d;
};

typedef struct {
    u16 unk_00;
    u8 unk_02[0x1E];
    u32 unk_20;
    u8 unk_24[0x14];
    f32 unk_38;
    f32 unk_3C;
    f32 unk_40;
    f32 unk_44;
    f32 unk_48;
    f32 unk_4C;
} Car;
extern void OSPanic(const char *file, int line, const char *msg, ...);
extern int sprintf(char *s, const char *format, ...);
extern u32 lbl_1_bss_38460[21];
extern const f32 lbl_1_rodata_85F0;
extern u32 lbl_801A66A0;
extern f32 fn_1_A6FE8(void);
extern f64 pow(f64, f64);
extern void fn_1_4E724(void *);
extern s8 fn_1_A5DC4(void);
extern u16 fn_1_48690(u32 unused);
extern u16 fn_1_486C4(u32 value);
extern void fn_1_A7024(f32 fovy, f32 aspect, f32 near, f32 far);
extern u32 fn_80074D08(u32 arg0);
extern f32 lbl_1_rodata_26F8[22];
extern u32 lbl_8006D7F4(f32, f32, f32);
extern void lbl_8006DB74(void *);
extern u32 lbl_8006DCA4(void);
extern void lbl_8006E0C8(void *);
extern void fn_1_52070(u32 value);
extern void fn_1_52088(void);
extern void fn_1_556B8(void *value);
extern void fn_1_55FF0(f32 scale);
extern void fn_1_56000(u8 compareEnable, u8 compareFunc, u8 updateEnable);
extern void fn_1_A714C(f32 *fovy, f32 *aspect, f32 *near, f32 *far);
extern void fn_8006F038(Sig_fn_8006F038_Vec3 *, Sig_fn_8006F038_Vec3 *, s16);
extern void fn_80072558(void);
extern void fn_800749B0(u32 index, void *transform);
extern void lbl_8006DCDC(void);
extern void lbl_8006E0A4(void *);
extern void lbl_8006E13C(void *);
extern void fn_1_49410(void);
extern void fn_1_495C8(s32 value);
extern void fn_1_494DC(s16 index);
extern void fn_1_496FC(f32 value1, f32 value2);
extern void fn_1_4954C(f32 value);
extern void fn_1_4955C(f32 value1, f32 value2);
extern void *fn_1_12F118(void);
extern u8* fn_1_36AD0();
extern void fn_1_49514(const GXColor *value);
extern void fn_1_5233C(const struct FontDrawPacket *, struct FontVertex *);
extern void fn_1_49738(FontVertexCallback);
extern s16 fn_1_12C930(s16);
extern void fn_1_13A9B8(s16, s16, s32, s16, s16, int, int, f32, f32);
extern void fn_1_4CF3C(f32, const char *, ...);
extern void fn_1_49748(f32 value);
extern void fn_1_14E9E4(int arg0, void *arg1);
extern void fn_1_4966C(f32 value1, f32 value2);
extern void fn_1_495FC(void);
extern void fn_1_495B0(u32 value);
extern void fn_1_4965C(u8 value);
extern void fn_1_495A0(f32 value);
extern void fn_1_49590(f32 value);
extern const f32 lbl_1_rodata_8A30;
extern s32 lbl_801A66B4;
extern void fn_1_137288(int index, void* value0, void* value1, void* value2, s16 selector);
extern void fn_1_51564(u16 first, u16 second, u16 third, u16 fourth, u16 fifth, u16 sixth);
extern void fn_1_5158C(FontDrawPacket *packet, u32 color, s16 x, s16 y);
extern void fn_1_1373B0(s32 arg0, u8* arg1, u8* arg2, u8* arg3, s16 arg4);
extern u8 fn_1_B7C00(void);
extern void fn_1_1392E0(Fn1392E0Arg0 *arg0, Fn1392E0Arg1 *arg1);
extern int fn_1_139A3C(s16);
extern f32 lbl_8006D188(u32);
extern void fn_1_49768(u8 value);
extern void fn_1_49778(s16 value1, s16 value2, s16 value3, s16 value4);
extern f32 fn_1_4B068(const char *text);
extern u8 fn_1_141F94(u8);
typedef struct {
    u32 flags;
    u8 pad_4[0x819C];
    u8 image_index;
    u8 pad_81A1[0x1F];
} MachineEntry;
extern void fn_80008BA8(void *dst, void *src, u32 size);
extern void fn_1_136CC4(u32, u32, s16, s16);
extern void fn_1_13A848(s16, s16, s32, s16, s32, f32, f32);
extern void fn_1_13A994(s16, s16, f32, f32, s32, s16, s16, s32);
extern void fn_1_14FC80(s16, MachineParameterRecord *);
extern void fn_1_22B10(MachineParameterRecord *, f32);
extern void fn_1_229EC(MachineParameterRecord *, f32 *, f32 *);
extern void fn_800728A8(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern void fn_1_A9868(void);
extern void fn_1_AA350(s16 *x, s16 *y, GXColor *color, u32 n);
extern void fn_1_AA538(void);
extern void fn_800724C8(void);
extern void fn_8007245C(u32 value);
extern void fn_80074788(u32 arg0);
extern void fn_80074660(u32 arg0);
extern void fn_80073678(u32 arg0);
extern void fn_80073898(u32 arg0);
extern void fn_80073C6C(s32 index);
extern void fn_800745A4(u32 arg0, s32 arg1, s32 arg2, u32 arg3, u32 arg4, u32 arg5);
extern void fn_800734A8(u32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern void fn_80072AB0(s32 arg0, s32 arg1, s32 arg2);
extern void fn_80072C24(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern void fn_80072D64(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u8 arg4, s32 arg5);
extern void fn_80072CC4(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern void fn_80072E20(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u8 arg4, s32 arg5);
extern void fn_800747D0(u32 arg0, u32 arg1, s32 arg2, s32 arg3, u32 arg4, s32 arg5, s32 arg6);
extern void fn_80074918(u8 arg0, s32 arg1, u8 arg2);
extern void fn_800720B0(s32 arg0);
extern void fn_80072864(u32 arg0);
extern u8 fn_1_D6740(u8);
extern int fn_1_D6698(void);
extern void fn_1_D66F8(u8 arg0, u8 *arg1, s8 *arg2);
extern void fn_1_139440(f32 value, s32 x, s32 y, s32 w, s32 h, s16 machine, s16 index);
extern s32 lbl_1_bss_8E3D0[];
extern int fn_1_D66B0(void);
extern void fn_1_8CED0(void* arg0, int arg1, int arg2);
extern void fn_1_8D3F8(void* arg0, void* arg1, void* arg2, void* arg3);
#if VERSION == VERSION_PAL
#endif
#if VERSION == VERSION_PAL
extern s32 fn_1_13B24C(s32 arg0, s32 arg1, s32 arg2, s32 width, s32 arg3, const char* arg4);
#else
extern s32 fn_1_13B24C(s32, s32, s32, s32, const char*);
#endif
extern const char *fn_1_13F7F8(s16, s16);
extern void fn_1_141C10(u8);
extern void fn_1_12EF80(s16 value, s16 *row, s16 *column);
extern void fn_1_140EE8(u8, int, int);
extern void fn_1_14108C(s16, s32, s32);
extern void fn_1_141614(s16);
extern void fn_1_141754(s32, s32);
extern u32 fn_1_40F34(void);
extern s16 fn_1_12EF24(s16 row, s16 column);
extern void fn_1_141A80(s16);
extern f32 lbl_1_bss_8E3E0;
extern s32 fn_1_12F258(void);
extern int fn_1_B7E98(int index);
extern void fn_1_50164(FontDrawPacket *, f32, f32, f32, f32);
extern int fn_1_8623C(void);
extern u32 fn_1_53FE4(FontDrawPacket *, u32);
extern void fn_1_4CE48(f32 limit, const char *text);
extern void fn_1_141338(u8 arg0, u32 arg1, u32 arg2, u32 arg3, f32 arg4);
extern void fn_1_52718(const FontDrawPacket *packet);
extern s32 fn_1_13B548(s32 arg0, s32 arg1, s32 arg2, u8 arg3);
extern s8 lbl_1_bss_9C;
extern void fn_1_133E04(s32 arg0, s32 arg1);
extern void fn_1_134AD4(void);
extern void fn_1_13ABA8(u32 arg0);
extern u16 fn_1_A5DB0(void);
extern u16 fn_1_A5D88(void);
extern void fn_1_7B558(s32 arg0, s32 arg1, u32 x, u32 y, u32 w, u32 h, f32 scale);
extern void fn_1_138144(s32 arg0, s32 arg1);
extern void fn_1_13C5EC(u8 arg0);
extern void fn_1_141360(u8 arg0, s32 arg1, s32 arg2, s32 arg3, f32 arg4, f32 arg5);
extern void fn_1_1375C0(u32 arg0, s32 arg1, s32 arg2, u32 arg3, s32 arg4);
extern void fn_1_5621C(f32 r, f32 g, f32 b, f32 a);
extern void fn_1_13E080(s32 x, s32 y, u32 image, s32 height);
typedef struct SelImageTable {
    u32 image[41];
} SelImageTable;
extern char *fn_1_14FEAC(s16, s16, s16, char *, s16);
extern void fn_1_136714(f32, f32, f32, s32, s32, s32, s32, FontVertexCallback);
extern char *fn_1_13F72C(f32 arg0, s16 arg1, char *arg2);
extern void fn_1_137364(int index, u8 *arg1, u8 *arg2, u8 *arg3, s16 selector);


typedef struct {
    u32 v[8];
} Word32;


extern char lbl_1_data_40F58[];
extern char lbl_1_data_412B8[];
extern char lbl_1_data_41340[];
extern char lbl_1_data_41364[];
extern char lbl_1_data_4137C[];
extern char lbl_1_data_413A4[];
extern char lbl_1_data_413C0[];
extern char lbl_1_data_41408[];
extern char lbl_1_data_41438[];
extern char lbl_1_data_41478[];
extern char lbl_1_data_41AF8[];
extern char lbl_1_data_41B1C[];
extern char lbl_1_data_41B24[];
extern char lbl_1_data_41BC0[];
extern char lbl_1_data_41BF8[];
extern char lbl_1_data_41C3C[];
extern char lbl_1_data_41C6C[];
extern char lbl_1_data_41CA4[];
extern char lbl_1_data_41CE8[];
extern char lbl_1_data_41D28[];
extern char lbl_1_data_41D6C[];
extern char lbl_1_data_41DA4[];
extern char lbl_1_data_41BC0[];
extern char lbl_1_data_41BF8[];
extern char lbl_1_data_41C3C[];
extern char lbl_1_data_41C6C[];
extern char lbl_1_data_41CA4[];
extern char lbl_1_data_41CE8[];
extern char lbl_1_data_41D28[];
extern char lbl_1_data_41D6C[];
extern char lbl_1_data_41DA4[];
extern char lbl_1_data_41E34[];
extern char lbl_1_data_41E44[];
extern char lbl_1_data_41E50[];
extern char lbl_1_data_41E5C[];
extern char lbl_1_data_41E64[];
extern char lbl_1_data_41E70[];
extern char lbl_1_data_41E78[];
extern char lbl_1_data_41E84[];
extern char lbl_1_data_41E8C[];
extern char lbl_1_data_41E9C[];
extern char lbl_1_data_41E34[];
extern char lbl_1_data_41E44[];
extern char lbl_1_data_41E50[];
extern char lbl_1_data_41E5C[];
extern char lbl_1_data_41E64[];
extern char lbl_1_data_41E70[];
extern char lbl_1_data_41E78[];
extern char lbl_1_data_41E84[];
extern char lbl_1_data_41E8C[];
extern char lbl_1_data_41E9C[];
extern char lbl_1_data_41EC8[];
extern char lbl_1_data_41ED4[];
extern char lbl_1_data_41EE4[];
extern char lbl_1_data_41EF0[];
extern char lbl_1_data_41F00[];
extern char lbl_1_data_41F04[];
extern char lbl_1_data_41F0C[];
extern char lbl_1_data_41F10[];
extern char lbl_1_data_41F18[];
extern char lbl_1_data_41F20[];
extern char lbl_1_data_41F28[];
extern char lbl_1_data_41F34[];
extern char lbl_1_data_41F3C[];
extern char lbl_1_data_41F48[];
extern char lbl_1_data_41F50[];
extern char lbl_1_data_41F5C[];
extern char lbl_1_data_41F68[];
extern char lbl_1_data_41F70[];
extern char lbl_1_data_41F78[];
extern char lbl_1_data_41F84[];
extern char lbl_1_data_41F98[];
extern char lbl_1_data_41FA0[];
extern char lbl_1_data_41FA8[];
extern char lbl_1_data_41FAC[];
extern char lbl_1_data_41FB4[];
extern char lbl_1_data_41FBC[];
extern char lbl_1_data_41FCC[];
extern char lbl_1_data_41FD8[];
extern char lbl_1_data_41FE8[];
extern char lbl_1_data_41FF4[];
extern char lbl_1_data_41FF8[];
extern char lbl_1_data_42000[];
extern char lbl_1_data_4200C[];
extern char lbl_1_data_42018[];
extern char lbl_1_data_42024[];
extern char lbl_1_data_42030[];
extern char lbl_1_data_4203C[];
extern char lbl_1_data_42048[];
extern char lbl_1_data_42058[];
extern char lbl_1_data_42068[];
extern char lbl_1_data_42088[];
extern char lbl_1_data_42098[];
extern char lbl_1_data_420A0[];
extern char lbl_1_data_420AC[];
extern char lbl_1_data_420B8[];
extern char lbl_1_data_420C4[];
extern char lbl_1_data_420D0[];
extern char lbl_1_data_420E0[];
extern char lbl_1_data_420E8[];
extern char lbl_1_data_420F4[];
extern char lbl_1_data_42100[];
extern char lbl_1_data_4210C[];
extern char lbl_1_data_41EC8[];
extern char lbl_1_data_41ED4[];
extern char lbl_1_data_41EE4[];
extern char lbl_1_data_41EF0[];
extern char lbl_1_data_41F00[];
extern char lbl_1_data_41F04[];
extern char lbl_1_data_41F0C[];
extern char lbl_1_data_41F10[];
extern char lbl_1_data_41F28[];
extern char lbl_1_data_41F34[];
extern char lbl_1_data_41F3C[];
extern char lbl_1_data_41F48[];
extern char lbl_1_data_41F50[];
extern char lbl_1_data_41F5C[];
extern char lbl_1_data_41F68[];
extern char lbl_1_data_41F70[];
extern char lbl_1_data_41F78[];
extern char lbl_1_data_41F84[];
extern char lbl_1_data_41F98[];
extern char lbl_1_data_41FA0[];
extern char lbl_1_data_41FA8[];
extern char lbl_1_data_41FAC[];
extern char lbl_1_data_41FB4[];
extern char lbl_1_data_41FBC[];
extern char lbl_1_data_41FCC[];
extern char lbl_1_data_41FD8[];
extern char lbl_1_data_41FE8[];
extern char lbl_1_data_41FF4[];
extern char lbl_1_data_41FF8[];
extern char lbl_1_data_42000[];
extern char lbl_1_data_4200C[];
extern char lbl_1_data_42018[];
extern char lbl_1_data_42024[];
extern char lbl_1_data_42030[];
extern char lbl_1_data_4203C[];
extern char lbl_1_data_42048[];
extern char lbl_1_data_42058[];
extern char lbl_1_data_42068[];
extern char lbl_1_data_42078[];
extern char lbl_1_data_42088[];
extern char lbl_1_data_42098[];
extern char lbl_1_data_420A0[];
extern char lbl_1_data_420AC[];
extern char lbl_1_data_420B8[];
extern char lbl_1_data_420C4[];
extern char lbl_1_data_420D0[];
extern char lbl_1_data_420E0[];
extern char lbl_1_data_420E8[];
extern char lbl_1_data_420F4[];
extern char lbl_1_data_42100[];
extern char lbl_1_data_4210C[];
typedef struct {
    u8 pad_0[0x320];
    s16 unk_320;
    u8 pad_322[0x6E];
    u32 unk_390;
    u8 pad_394[0x26];
    s16 unk_3BA;
} Sig_fn_1_FCFA4_CasTarget;
typedef struct {
    u8 unk_0[0x40F0];
    u32 unk_40F0;
    u8 pad_40F4[0xC];
} Sig_fn_1_FCFA4_CasEntry;
typedef struct Sig_fn_1_FCFA4_CasObj {
    Sig_fn_1_FCFA4_CasTarget *unk_0;
    u8 unk_4;
    u8 pad_5[7];
    u32 unk_C;
    u8 pad_10[0x10];
    Sig_fn_1_FCFA4_CasEntry entries[4];
    s32 (*unk_10420)(void);
    s32 (*unk_10424)(struct Sig_fn_1_FCFA4_CasObj *);
    u8 pad_10428[4];
    void (*unk_1042C)(struct Sig_fn_1_FCFA4_CasObj *, Sig_fn_1_FCFA4_CasEntry *);
} Sig_fn_1_FCFA4_CasObj;
typedef struct {
    u8 pad0[0x20];
    void *unk_20;
    u8 pad24[0x14];
    f32 unk_38;
    f32 unk_3C;
    f32 unk_40;
    f32 unk_44;
    f32 unk_48;
    f32 unk_4C;
    u8 pad50[0x14];
    s16 unk_64;
} Arg0Struct;

typedef struct {
    u8 pad_0[0x18];
    f32 unk_18;
    f32 unk_1C;
    void *unk_20;
    u8 pad_24[0x14];
    f32 unk_38;
    f32 unk_3C;
    f32 unk_40;
    f32 unk_44;
    f32 unk_48;
    f32 unk_4C;
    u8 pad_50[0x14];
    u16 unk_64;
    u8 pad_66[0x1A];
    void *unk_80;
} StaticDispObj;

typedef struct {
    u8 pad_0[0x44];
    f32 unk_44;
} Fn139F18Child;

typedef struct {
    u8 pad_0[0x24];
    Fn139F18Child* unk_24;
    u8 pad_28[0x10];
    f32 unk_38;
    f32 unk_3c;
    f32 unk_40;
    f32 unk_44;
    f32 unk_48;
    f32 unk_4c;
} Fn139F18Obj;

typedef struct fn_1_13A21C_Obj {
    s16 player;
    u8 pad_2[0x1E];
    u8 *icons;
    u8 pad_24[0x14];
    f32 unk_38;
    f32 unk_3C;
    f32 unk_40;
    f32 unk_44;
    f32 unk_48;
    f32 unk_4C;
} fn_1_13A21C_Obj;

struct fn_1_13A460_Arg0 {
    u16 unk_0;
    u8 pad_2[0x22];
    u32 unk_24;
    u8 pad_28[0x10];
    f32 unk_38;
    f32 unk_3C;
    f32 unk_40;
    f32 unk_44;
    f32 unk_48;
    f32 unk_4C;
};

struct Arg { s16 index; u8 pad_2[0x22]; u8 *unk_24; u8 pad_28[0x10]; f32 f[6]; };

void fn_1_1332FC(s32 left, s32 top, u8 page);

void fn_1_13354C(s32 arg0, s32 arg1, u32 arg2);

void fn_1_133748(s32 x, s32 y);


void fn_1_133968(void);

void fn_1_133A8C(void);

void fn_1_133BD8(void);

void fn_1_133DBC(s32 mode);

void fn_1_134A4C(void);


void fn_1_134AD4(void);

void fn_1_134EE4(s32 arg0, s32 arg1, s32 arg2, f32 farg0);

void fn_1_135894(s16 x, s16 y, u32 format, s16 index, s16 language, s16 slot, int arg6, f32 scale_x, f32 scale_y);

void fn_1_136174(s16 x, s16 y, f32 scale_x, f32 scale_y, s32 type, s16 glyph, s16 id, s16 slot, s32 unknown);

void fn_1_1363F0(s16 arg0, s32 arg1, s32 arg2);

void fn_1_1368A0(s32 arg0, s16 arg1, s32 arg2, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4);

void fn_1_13750C(s32 x, s32 y, s32 machine, s32 slot);

void fn_1_137548(s32 x, s32 y, s32 machine, s32 slot);

void fn_1_137584(s32 x, s32 y, s32 machine, s32 slot);

void fn_1_1380F0(void* arg0);

void fn_1_138A04(s32 x, s32 y, s32 idx);


void fn_1_138E44(s32 x, s32 y, s32 idx);

void fn_1_13923C(u32 arg0, u32 arg1);

void fn_1_139AEC(Arg0Struct *arg0);

void fn_1_139D60(StaticDispObj *self);


void fn_1_139F18(Fn139F18Obj* self);


void fn_1_13A038(Car *car);

void fn_1_13A21C(fn_1_13A21C_Obj *obj);

void fn_1_13A460(struct fn_1_13A460_Arg0 *arg0);


void fn_1_13A654(struct Arg *arg0);

void fn_1_13A848(s16 arg0, s16 arg1, s32 arg2, s16 arg3, s32 arg4, f32 arg5, f32 arg6);

void fn_1_13A994(s16 x, s16 y, f32 scaleX, f32 scaleY, s32 font, s16 machine, s16 language, s32 variant);

void fn_1_13ABA8(u32 arg0);

void fn_1_13B328(u32 buttons, s32 alternate);

void fn_1_13C134(void);

void fn_1_13C16C(void);

void fn_1_13D02C(void);
void fn_1_13DA0C(void);


void fn_1_13DC54(void);


void fn_1_13DDB8(void);

void fn_1_13E054(s32 x, s32 y);
void fn_1_13EDDC(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s32 arg4);

const char *fn_1_13F7F8(s16 arg0, s16 arg1);

void fn_1_13FB8C(u32 arg0, u32 arg1, s32 width, s32 height, s32 arg4, f32 arg5);

void fn_1_14083C(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, f32 arg5, f32 arg6);


u8 fn_1_141F94(u8 arg0);
void fn_1_13EA9C(void *arg0);
Sig_fn_1_FCFA4_CasObj *fn_1_13F8B0(u8 slot);
extern void *fn_80008BEC(void *dest, int value, u32 size);
/* Imported data, string literals restored by tools/consolidate/data_strings.py; provenance in state/dataimports/. */


char lbl_1_data_40F58[4] = "NON";

u8 *lbl_1_data_41158[45] = {
    (u8 *)&lbl_1_data_40F58,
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

char lbl_1_data_4120C[31] = "Controller %d is disconnected\n";

char lbl_1_data_4122C[4] = {
    0x00U, 0x00U, 0x00U, 0x00U
};

char lbl_1_data_41230[68] = "\203R\203\223\203g\203\215\201[\203\211%d\202\252\202\312\202\257\202\304\202\242\202\334\202"
    "\267\n\203R\203\223\203g\203\215\201[\203\211\203|\201[\203g%d\202\311\202\263\202\265\202\304"
    "\202\255\202\276\202\263\202\242\000\000";

char lbl_1_data_41274[29] = "Please set up your machine. ";

char lbl_1_data_41294[36] = "\203}\203V\203\223\202\360\203Z\203b\203e\203B\203\223\203O\202\265\202\304\202\255\202\276\202"
    "\263\202\242\201B\000";

#if VERSION == VERSION_JPN
char lbl_1_data_412B8[] = "Please set up your machine. By stick LR. ";
#else
char lbl_1_data_412B8[66] = "Press the Control Stick Left or Right to select Machine Settings.";
#endif
#if VERSION == VERSION_PAL
char help_select_settings_german[] = "Dr\374cke \203\255 nach rechts oder links, um die Einstellung des Gleiters zu w\344hlen.";
char help_select_settings_french[] = "Utilisez le Stick directionnel pour la mise au point de la machine.";
char help_select_settings_spanish[] = "Mueve el Stick de Control a derecha o izquierda para seleccionar la configuraci\363n de la nave.";
char help_select_settings_italian[] = "Muovi il Control Stick a sinistra e a destra per  scegliere le impostazioni vettura.";
#endif

char lbl_1_data_412FC[68] = "\203R\203\223\203g\203\215\201[\203\213\203X\203e\203B\203b\203N\202\314\215\266\211E\202\305"
    "\201A\203}\203V\203\223\202\360\203Z\203b\203e\203B\203\223\203O\202\265\202\304\202\255\202\276"
    "\202\263\202\242\201B\000";

#if VERSION == VERSION_JPN
char lbl_1_data_41340[] = " Decide";
#else
char lbl_1_data_41340[7] = " Enter";
#endif
#if VERSION == VERSION_PAL
char help_enter_german[] = " O.K.";
char help_enter_french[] = " Confirmer";
char help_enter_spanish[] = " Confirmar";
char help_enter_italian[] = " Conferma";
#endif

char lbl_1_data_41348[8] = " \214\210\222\350\000\000";

char lbl_1_data_41350[8] = " Cancel";
#if VERSION == VERSION_PAL
char help_cancel_german[] = " Abbruch";
char help_cancel_french[] = " Annuler";
char help_cancel_spanish[] = " Cancelar";
char help_cancel_italian[] = " Esci";
#endif

char lbl_1_data_41358[12] = " \203L\203\203\203\223\203Z\203\213";

#if VERSION == VERSION_JPN
char lbl_1_data_41364[] = " Select color";
#else
char lbl_1_data_41364[14] = " Change Color";
#endif
#if VERSION == VERSION_PAL
char help_change_color_german[] = " Farbe \344ndern";
char help_change_color_french[] = " Changer de couleur";
char help_change_color_spanish[] = " Cambiar color";
char help_change_color_italian[] = " Cambia colore";
#endif

char lbl_1_data_41374[8] = " \220F\221\326\202\246";

#if VERSION == VERSION_PAL
char lbl_1_data_4137C[] = " Return";
#else
char lbl_1_data_4137C[9] = " Return ";
#endif
#if VERSION == VERSION_PAL
char help_return_german[] = " Zur\374ck";
char help_return_french[] = " Retour";
char help_return_spanish[] = " Volver";
char help_return_italian[] = " Indietro";
#endif

char lbl_1_data_41388[8] = " \226\337\202\351\000\000";

char lbl_1_data_41390[9] = " Delete ";
#if VERSION == VERSION_PAL
char help_delete_german[] = " L\366schen ";
char help_delete_french[] = " Effacer ";
char help_delete_spanish[] = " Borrar ";
char help_delete_italian[] = " Cancella ";
#endif

char lbl_1_data_4139C[8] = " \217\301\202\267\000\000";

#if VERSION == VERSION_JPN
char lbl_1_data_413A4[] = " Load ghost";
#else
char lbl_1_data_413A4[12] = " Load Ghost";
#endif
#if VERSION == VERSION_PAL
char help_load_ghost_german[] = " Geist laden";
char help_load_ghost_french[] = " Charger un fant\364me";
char help_load_ghost_spanish[] = " Cargar fantasmas";
char help_load_ghost_italian[] = " Fantasma";
#endif

char lbl_1_data_413B0[16] = " \203S\201[\203X\203g\203\215\201[\203h";

#if VERSION == VERSION_JPN
char lbl_1_data_413C0[] = " Select ghost";
#else
char lbl_1_data_413C0[14] = " Select Ghost";
#endif
#if VERSION == VERSION_PAL
char help_select_ghost_german[] = " W\344hle Geist!";
char help_select_ghost_french[] = " S\351lection du fant\364me";
char help_select_ghost_spanish[] = " Elegir fantasma";
char help_select_ghost_italian[] = " Seleziona";
#endif

char lbl_1_data_413D0[16] = " \203S\201[\203X\203g\221I\221\360\000\000";

char lbl_1_data_413E0[10] = " Pen size";

char lbl_1_data_413EC[12] = " \203y\203\223\203T\203C\203Y";

char lbl_1_data_413F8[8] = " Rotate";
#if VERSION == VERSION_PAL
char help_rotate_german[] = " Drehen";
char help_rotate_french[] = " Pivoter";
char help_rotate_spanish[] = " Girar";
char help_rotate_italian[] = " Ruota";
#endif

char lbl_1_data_41400[8] = " \211\361\223]\000\000";

#if VERSION == VERSION_JPN
char lbl_1_data_41408[] = " Reflect";
#else
char lbl_1_data_41408[8] = " Invert";
#endif
#if VERSION == VERSION_PAL
char help_invert_german[] = " Umdrehen";
char help_invert_french[] = " Inverser";
char help_invert_spanish[] = " Invertir";
char help_invert_italian[] = " Rovescia";
#endif

char lbl_1_data_41410[8] = " \224\275\223]\000\000";

char lbl_1_data_41418[6] = " Help";
#if VERSION == VERSION_PAL
char help_help_german[] = " Hilfe";
char help_help_french[] = " Aide";
char help_help_spanish[] = " Ayuda";
char help_help_italian[] = " Aiuto";
#endif

char lbl_1_data_41420[8] = " \203w\203\213\203v";

char lbl_1_data_41428[6] = " Save";
#if VERSION == VERSION_PAL
char help_save_german[] = " Speichern";
char help_save_french[] = " Sauvegarder";
char help_save_spanish[] = " Guardar";
char help_save_italian[] = " Salva";
#endif

char lbl_1_data_41430[8] = " \203Z\201[\203u";

#if VERSION == VERSION_JPN
char lbl_1_data_41438[] = " GarageLoad";
#else
char lbl_1_data_41438[13] = " Load Garage";
#endif
#if VERSION == VERSION_PAL
char help_load_garage_german[] = " Fuhrpark laden";
char help_load_garage_french[] = " Charger le garage";
char help_load_garage_spanish[] = " Cargar garaje";
char help_load_garage_italian[] = " Carica Garage";
#endif

char lbl_1_data_41448[16] = " \203K\203\214\201[\203W\203\215\201[\203h";

char lbl_1_data_41458[13] = " Select slot";

char lbl_1_data_41468[16] = " \203X\203\215\203b\203g\221I\221\360\000\000";

#if VERSION == VERSION_JPN
char lbl_1_data_41478[] = " remove emblem";
#else
char lbl_1_data_41478[11] = " Peel off ";
#endif
#if VERSION == VERSION_PAL
char help_peel_off_german[] = " Abziehen";
char help_peel_off_french[] = " Enlever";
char help_peel_off_spanish[] = " Quitar";
char help_peel_off_italian[] = " Rimuovi";
#endif

char lbl_1_data_41484[8] = " \202\315\202\252\202\267";

#if VERSION != VERSION_JPN
char lbl_1_data_4148C[16] = " Difficulty\201F\000\000";
#if VERSION == VERSION_PAL
char help_difficulty_german[] = " Schwierigkeitsgrad:";
char help_difficulty_french[] = " Difficult\351:";
char help_difficulty_spanish[] = " Dificultad:";
char help_difficulty_italian[] = " Difficolt\340:";
#endif

char lbl_1_data_4149C[12] = " \223\357\210\325\223x\201F\000\000";

char lbl_1_data_414A8[23] = "The Next Course is %s.";
#if VERSION == VERSION_PAL
char help_next_course_german[] = "Die n\344chste Strecke ist %s.";
char help_next_course_french[] = "Prochaine course: %s.";
char help_next_course_spanish[] = "El siguiente circuito es %s.";
char help_next_course_italian[] = "La prossima pista \350 %s.";
#endif

char lbl_1_data_414C0[24] = "\216\237\202\314\203R\201[\203X\202\315%s\202\305\202\267\201B\000\000\000";
#endif

#if VERSION == VERSION_PAL
char help_save_changes_english[] = " Save changes";
char help_save_changes_german[] = " \304nderungen speichern";
char help_save_changes_french[] = " Sauvegarder les changements";
char help_save_changes_spanish[] = " Guardar cambios";
char help_save_changes_italian[] = " Salva i cambiamenti";
#endif
/* Imported data, string literals restored by tools/consolidate/data_strings.py; provenance in state/dataimports/. */

extern char lbl_1_data_4120C[];
extern char lbl_1_data_4122C[];
extern char lbl_1_data_41230[];
extern char lbl_1_data_41274[];
extern char lbl_1_data_41294[];
extern char lbl_1_data_412B8[];
extern char lbl_1_data_412FC[];
extern char lbl_1_data_41340[];
extern char lbl_1_data_41348[];
extern char lbl_1_data_41350[];
extern char lbl_1_data_41358[];
extern char lbl_1_data_41364[];
extern char lbl_1_data_41374[];
extern char lbl_1_data_4137C[];
extern char lbl_1_data_41388[];
extern char lbl_1_data_41390[];
extern char lbl_1_data_4139C[];
extern char lbl_1_data_413A4[];
extern char lbl_1_data_413B0[];
extern char lbl_1_data_413C0[];
extern char lbl_1_data_413D0[];
extern char lbl_1_data_413E0[];
extern char lbl_1_data_413EC[];
extern char lbl_1_data_413F8[];
extern char lbl_1_data_41400[];
extern char lbl_1_data_41408[];
extern char lbl_1_data_41410[];
extern char lbl_1_data_41418[];
extern char lbl_1_data_41420[];
extern char lbl_1_data_41428[];
extern char lbl_1_data_41430[];
extern char lbl_1_data_41438[];
extern char lbl_1_data_41448[];
extern char lbl_1_data_41458[];
extern char lbl_1_data_41468[];
extern char lbl_1_data_41478[];
extern char lbl_1_data_41484[];
extern char lbl_1_data_4148C[];
extern char lbl_1_data_4149C[];
extern char lbl_1_data_414A8[];
extern char lbl_1_data_414C0[];

#if VERSION == VERSION_USA
SelStaticTextTable lbl_1_data_414D8 = {
    lbl_1_data_4120C,
    lbl_1_data_4122C,
    lbl_1_data_4122C,
    lbl_1_data_4122C,
    lbl_1_data_4122C,
    lbl_1_data_41230,
    lbl_1_data_41274,
    lbl_1_data_4122C,
    lbl_1_data_4122C,
    lbl_1_data_4122C,
    lbl_1_data_4122C,
    lbl_1_data_41294,
    lbl_1_data_412B8,
    lbl_1_data_4122C,
    lbl_1_data_4122C,
    lbl_1_data_4122C,
    lbl_1_data_4122C,
    lbl_1_data_412FC,
    lbl_1_data_41340,
    lbl_1_data_4122C,
    lbl_1_data_4122C,
    lbl_1_data_4122C,
    lbl_1_data_4122C,
    lbl_1_data_41348,
    lbl_1_data_41350,
    lbl_1_data_4122C,
    lbl_1_data_4122C,
    lbl_1_data_4122C,
    lbl_1_data_4122C,
    lbl_1_data_41358,
    lbl_1_data_41364,
    lbl_1_data_4122C,
    lbl_1_data_4122C,
    lbl_1_data_4122C,
    lbl_1_data_4122C,
    lbl_1_data_41374,
    lbl_1_data_4137C,
    lbl_1_data_4122C,
    lbl_1_data_4122C,
    lbl_1_data_4122C,
    lbl_1_data_4122C,
    lbl_1_data_41388,
    lbl_1_data_41390,
    lbl_1_data_4122C,
    lbl_1_data_4122C,
    lbl_1_data_4122C,
    lbl_1_data_4122C,
    lbl_1_data_4139C,
    lbl_1_data_413A4,
    lbl_1_data_4122C,
    lbl_1_data_4122C,
    lbl_1_data_4122C,
    lbl_1_data_4122C,
    lbl_1_data_413B0,
    lbl_1_data_413C0,
    lbl_1_data_4122C,
    lbl_1_data_4122C,
    lbl_1_data_4122C,
    lbl_1_data_4122C,
    lbl_1_data_413D0,
    lbl_1_data_413E0,
    lbl_1_data_4122C,
    lbl_1_data_4122C,
    lbl_1_data_4122C,
    lbl_1_data_4122C,
    lbl_1_data_413EC,
    lbl_1_data_413F8,
    lbl_1_data_4122C,
    lbl_1_data_4122C,
    lbl_1_data_4122C,
    lbl_1_data_4122C,
    lbl_1_data_41400,
    lbl_1_data_41408,
    lbl_1_data_4122C,
    lbl_1_data_4122C,
    lbl_1_data_4122C,
    lbl_1_data_4122C,
    lbl_1_data_41410,
    lbl_1_data_41418,
    lbl_1_data_4122C,
    lbl_1_data_4122C,
    lbl_1_data_4122C,
    lbl_1_data_4122C,
    lbl_1_data_41420,
    lbl_1_data_41428,
    lbl_1_data_4122C,
    lbl_1_data_4122C,
    lbl_1_data_4122C,
    lbl_1_data_4122C,
    lbl_1_data_41430,
    lbl_1_data_41438,
    lbl_1_data_4122C,
    lbl_1_data_4122C,
    lbl_1_data_4122C,
    lbl_1_data_4122C,
    lbl_1_data_41448,
    lbl_1_data_41458,
    lbl_1_data_4122C,
    lbl_1_data_4122C,
    lbl_1_data_4122C,
    lbl_1_data_4122C,
    lbl_1_data_41468,
    lbl_1_data_41478,
    lbl_1_data_4122C,
    lbl_1_data_4122C,
    lbl_1_data_4122C,
    lbl_1_data_4122C,
    lbl_1_data_41484,
    lbl_1_data_4148C,
    lbl_1_data_4122C,
    lbl_1_data_4122C,
    lbl_1_data_4122C,
    lbl_1_data_4122C,
    lbl_1_data_4149C,
    lbl_1_data_414A8,
    lbl_1_data_4122C,
    lbl_1_data_4122C,
    lbl_1_data_4122C,
    lbl_1_data_4122C,
    lbl_1_data_414C0
};
#else
#if VERSION == VERSION_PAL
extern char help_select_settings_german[];
extern char help_select_settings_french[];
extern char help_select_settings_spanish[];
extern char help_select_settings_italian[];
extern char help_enter_german[];
extern char help_enter_french[];
extern char help_enter_spanish[];
extern char help_enter_italian[];
extern char help_cancel_german[];
extern char help_cancel_french[];
extern char help_cancel_spanish[];
extern char help_cancel_italian[];
extern char help_change_color_german[];
extern char help_change_color_french[];
extern char help_change_color_spanish[];
extern char help_change_color_italian[];
extern char help_return_german[];
extern char help_return_french[];
extern char help_return_spanish[];
extern char help_return_italian[];
extern char help_delete_german[];
extern char help_delete_french[];
extern char help_delete_spanish[];
extern char help_delete_italian[];
extern char help_load_ghost_german[];
extern char help_load_ghost_french[];
extern char help_load_ghost_spanish[];
extern char help_load_ghost_italian[];
extern char help_select_ghost_german[];
extern char help_select_ghost_french[];
extern char help_select_ghost_spanish[];
extern char help_select_ghost_italian[];
extern char help_rotate_german[];
extern char help_rotate_french[];
extern char help_rotate_spanish[];
extern char help_rotate_italian[];
extern char help_invert_german[];
extern char help_invert_french[];
extern char help_invert_spanish[];
extern char help_invert_italian[];
extern char help_help_german[];
extern char help_help_french[];
extern char help_help_spanish[];
extern char help_help_italian[];
extern char help_save_german[];
extern char help_save_french[];
extern char help_save_spanish[];
extern char help_save_italian[];
extern char help_load_garage_german[];
extern char help_load_garage_french[];
extern char help_load_garage_spanish[];
extern char help_load_garage_italian[];
extern char help_peel_off_german[];
extern char help_peel_off_french[];
extern char help_peel_off_spanish[];
extern char help_peel_off_italian[];
extern char help_difficulty_german[];
extern char help_difficulty_french[];
extern char help_difficulty_spanish[];
extern char help_difficulty_italian[];
extern char help_next_course_german[];
extern char help_next_course_french[];
extern char help_next_course_spanish[];
extern char help_next_course_italian[];
extern char help_save_changes_english[];
extern char help_save_changes_german[];
extern char help_save_changes_french[];
extern char help_save_changes_spanish[];
extern char help_save_changes_italian[];
#endif
/* each help text in English, German, French, Spanish, Italian, Japanese */
SelStaticTextTable lbl_1_data_414D8 = {{
#if VERSION == VERSION_PAL
    {lbl_1_data_4120C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_41230},
    {lbl_1_data_41274, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_41294},
    {lbl_1_data_412B8, help_select_settings_german, help_select_settings_french, help_select_settings_spanish, help_select_settings_italian, lbl_1_data_412FC},
    {lbl_1_data_41340, help_enter_german, help_enter_french, help_enter_spanish, help_enter_italian, lbl_1_data_41348},
    {lbl_1_data_41350, help_cancel_german, help_cancel_french, help_cancel_spanish, help_cancel_italian, lbl_1_data_41358},
    {lbl_1_data_41364, help_change_color_german, help_change_color_french, help_change_color_spanish, help_change_color_italian, lbl_1_data_41374},
    {lbl_1_data_4137C, help_return_german, help_return_french, help_return_spanish, help_return_italian, lbl_1_data_41388},
    {lbl_1_data_41390, help_delete_german, help_delete_french, help_delete_spanish, help_delete_italian, lbl_1_data_4139C},
    {lbl_1_data_413A4, help_load_ghost_german, help_load_ghost_french, help_load_ghost_spanish, help_load_ghost_italian, lbl_1_data_413B0},
    {lbl_1_data_413C0, help_select_ghost_german, help_select_ghost_french, help_select_ghost_spanish, help_select_ghost_italian, lbl_1_data_413D0},
    {lbl_1_data_413E0, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_413EC},
    {lbl_1_data_413F8, help_rotate_german, help_rotate_french, help_rotate_spanish, help_rotate_italian, lbl_1_data_41400},
    {lbl_1_data_41408, help_invert_german, help_invert_french, help_invert_spanish, help_invert_italian, lbl_1_data_41410},
    {lbl_1_data_41418, help_help_german, help_help_french, help_help_spanish, help_help_italian, lbl_1_data_41420},
    {lbl_1_data_41428, help_save_german, help_save_french, help_save_spanish, help_save_italian, lbl_1_data_41430},
    {lbl_1_data_41438, help_load_garage_german, help_load_garage_french, help_load_garage_spanish, help_load_garage_italian, lbl_1_data_41448},
    {lbl_1_data_41458, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_41468},
    {lbl_1_data_41478, help_peel_off_german, help_peel_off_french, help_peel_off_spanish, help_peel_off_italian, lbl_1_data_41484},
    {lbl_1_data_4148C, help_difficulty_german, help_difficulty_french, help_difficulty_spanish, help_difficulty_italian, lbl_1_data_4149C},
    {lbl_1_data_414A8, help_next_course_german, help_next_course_french, help_next_course_spanish, help_next_course_italian, lbl_1_data_414C0},
    {help_save_changes_english, help_save_changes_german, help_save_changes_french, help_save_changes_spanish, help_save_changes_italian, lbl_1_data_4122C},
#else
    {lbl_1_data_4120C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_41230},
    {lbl_1_data_41274, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_41294},
    {lbl_1_data_412B8, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_412FC},
    {lbl_1_data_41340, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_41348},
    {lbl_1_data_41350, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_41358},
    {lbl_1_data_41364, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_41374},
    {lbl_1_data_4137C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_41388},
    {lbl_1_data_41390, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4139C},
    {lbl_1_data_413A4, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_413B0},
    {lbl_1_data_413C0, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_413D0},
    {lbl_1_data_413E0, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_413EC},
    {lbl_1_data_413F8, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_41400},
    {lbl_1_data_41408, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_41410},
    {lbl_1_data_41418, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_41420},
    {lbl_1_data_41428, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_41430},
    {lbl_1_data_41438, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_41448},
    {lbl_1_data_41458, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_41468},
    {lbl_1_data_41478, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_41484},
#endif
}};
#endif
/* Imported data, string literals restored by tools/consolidate/data_strings.py; provenance in state/dataimports/. */


Obj_1_data_416B8 lbl_1_data_416B8 = {
    {0x00U, 0x00U, 0x00U, 0x05U},
    0x00000001U,
    0x00000003U,
    {0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x00U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x04U, 0x00U, 0x00U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x04U, 0x00U, 0x00U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x04U, 0x00U, 0x00U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x04U, 0x00U, 0x00U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x00U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x00U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x00U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x04U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x00U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x00U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x00U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x00U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x00U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x04U, 0x00U, 0x00U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x04U, 0x00U, 0x00U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x00U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x04U, 0x00U, 0x00U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x04U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x00U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x00U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x00U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x00U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x00U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x00U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x00U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x00U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x00U, 0x00U, 0x04U, 0x00U, 0x00U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x04U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x00U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x04U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x00U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x00U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x00U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x04U, 0x00U, 0x00U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x00U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x00U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x00U, 0x00U, 0x04U, 0x00U, 0x00U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x04U, 0x00U, 0x00U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x00U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x04U, 0x00U, 0x00U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x04U, 0x00U, 0x00U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x04U, 0x00U, 0x00U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x03U}
};

const char *lbl_1_data_418D4[0x6] = {
#if VERSION == VERSION_PAL
    "Please wait a moment.",
    "Bitte warten!",
    "Veuillez patienter un instant.",
    "Espera un momento.",
    "Un momento per favore.",
    "\202\265\202\316\202\347\202\255\202\250\221\322\202\277\202\255\202\276\202\263\202\242\201B"
#else
    "Please wait a moment. ",
    "\202\265\202\316\202\347\202\255\202\250\221\322\202\277\211\272\202\263\202\242\201B",
    "\202\265\202\316\202\347\202\255\202\250\221\322\202\277\211\272\202\263\202\242\201B",
    "\202\265\202\316\202\347\202\255\202\250\221\322\202\277\211\272\202\263\202\242\201B",
    "\202\265\202\316\202\347\202\255\202\250\221\322\202\277\211\272\202\263\202\242\201B",
    "\202\265\202\316\202\347\202\255\202\250\221\322\202\277\211\272\202\263\202\242\201B"
#endif
};

char lbl_1_data_418EC[51] = "\202\251\202\273\202\255\202\266\202\343\202\244\202\265 [ 0.0<->1.0 ] \202\263\202\242\202\261"
    "\202\244\202\273\202\255\202\266\202\343\202\244\202\265\n";

char lbl_1_data_41920[3] = "*\n";

char lbl_1_data_41924[3] = "%d";


extern void OSReport(const char* format, ...);
extern u32 lbl_1_bss_8CA6C[1605];
extern void fn_1_1324C4(void *arg0);
extern void fn_1_132774(void *arg0);

char lbl_1_data_41928[] = "NULL\n";
/* Shift-JIS: カラー. */
char lbl_1_data_41930[] = "%dP \x83\x4A\x83\x89\x81\x5B[%d]\n";

u32 lbl_1_bss_8E424;
u8 lbl_1_bss_8E404[0x20];
Sig_fn_1_FCFA4_CasObj *lbl_1_bss_8E3E4[8];
f32 lbl_1_bss_8E3E0;
s32 lbl_1_bss_8E3D0[4];


typedef struct {
    u8 pad_0[0x98];
    u8 unk_98;
    u8 pad_99[0xF];
    f32 unk_A8;
    f32 unk_AC;
    f32 unk_B0;
    u8 pad_B4[0x4E0 - 0xB4];
} EntryObj;

extern void OSReport(const char *, ...);
extern void lbl_8006D7DC(void *);
extern u32 lbl_8006DFE8(void *);
extern void fn_1_8E728(void *, u8);
extern void fn_1_9250C(void *);
extern s32 fn_1_12CB04(s16);

const s16 lbl_1_rodata_8558[42] = {
    -10, -10, -15, 0, 0, 0, 0, 0, 0, 0,
    0, -10, 10, -10, 0, -10, 0, 0, 10, 10,
    10, -10, -10, 0, -10, 0, 0, 0, 0, 10,
    0, 0, 25, 0, -5, -10, -5, 0, 0, 25,
    0, 0,
};

const u32 lbl_1_rodata_85AC[15] = {
    0x0, 0xb500, 0xb600, 0xad00, 0xb300, 0xb800, 0xb200, 0xb100, 0xae00, 0xb400,
    0xb900, 0xb000, 0xaf00, 0xb700, 0x0,
};

/* LOST CODE (docs/LOST_CODE.md): the code that first used these literals is gone; only their order at the head
 * of .rodata shows that it existed.
 * WARNING: compiler-diff device, not original code. Retail
 * creates these literals before any function of the file, in this order; the code that created them is not
 * in .text. The link strips this function (strip_allow.txt). */
static void sel_static_disp_stripped_head(f32 *out, s32 index, u32 count) {
    out[0] = 50.0f;
    out[1] = 0.75f;
    out[2] = 0.5f;
    out[3] = 100.0f;
#if VERSION != VERSION_JPN
    out[4] = 12.0f;
#endif
    out[5] = 24.0f;
    out[6] = index;
    out[7] = count;
}

static const u32 lbl_1_rodata_8610[3] = {
    0x00000000U, 0x00000000U, 0x00000000U
};

void fn_1_13198C(s16 idx, void *a1, void *a2, EntryObj *a3, EntryObj *a4, s32 mode) {
    u8 buf[60];
    u32 mask[3];
    s16 e;
    EntryObj *cur;
    s16 v;
    EntryObj *p;
    s16 i;

    e = lbl_1_bss_8B3A0.unk_C[idx].unk_2;
    if (lbl_1_bss_8B3A0.unk_94 & 0x80000000u) {
        return;
    }

    if (e == -1) {
        return;
    }

    cur = &a3[idx];
    if (0 == cur) {
        OSReport(lbl_1_data_41928);
        return;
    }

    fn_8006F038((Sig_fn_8006F038_Vec3 *)a1, (Sig_fn_8006F038_Vec3 *)a2, 0);
    lbl_8006DCDC();
    fn_1_F7870(&lbl_1_data_1E5C0);

    mask[0] = (*(((lbl_1_rodata_8610) + ((0)))));
    mask[1] = (*(((lbl_1_rodata_8610) + ((1)))));
    mask[2] = (*(((lbl_1_rodata_8610) + ((2)))));
    lbl_8006D7DC(mask);
    lbl_8006DB74(buf);

    for (v = 0; v < 8; v++) {
        if (lbl_1_bss_8B3A0.unk_C[idx].unk_8 & (1 << v)) {
            break;
        }
    }
    v %= 4;

    lbl_8006DFE8(buf);

    cur->unk_A8 = 0.0f;
    cur->unk_AC = 0.0f;
    cur->unk_B0 = 0.0f;
    fn_1_8E728(cur, v);
    if (1 == mode) {
        fn_1_13C134();
    }
    fn_1_9250C(cur);
    if (1 == mode) {
        fn_1_13C16C();
    }

    p = &a4[idx * 2];
    for (i = 0; i < (s16)fn_1_12CB04(e); i++) {
        if (p != 0) {
            p->unk_A8 = 0.0f;
            p->unk_AC = 0.0f;
            p->unk_B0 = 0.0f;
            if (p->unk_98 != v) {
                fn_1_8E728(p, v);
            }
            if (1 == mode) {
                fn_1_13C134();
            }
            fn_1_9250C(p);
            if (1 == mode) {
                fn_1_13C16C();
            }
        }
        p = ((1) + p);
    }
}

typedef struct Obj Obj;

struct Obj {
    s16 index;
    u8 pad_2[2];
    u32 field_4;
    u32 field_8;
    u8 pad_c[0x2c];
    Vec3 field_38;
    Vec3 field_44;
    u32 field_50[1];
};


s32 fn_1_131B90(Obj* obj) {
    Vec3 local_a;
    Vec3 local_b;
    s16 index;

    local_b = obj->field_44;
    local_a = obj->field_38;
    index = obj->index;
    fn_1_13198C(index, &local_a, &local_b, (void *)obj->field_4, (void *)obj->field_8,
                obj->field_50[index]);
    return 0;
}



typedef struct fn_1_568F8_Data {
    u8 pad_0[0x38c];
    u8 light_mask;               // 0x38c
    u8 pad_38d[0x2b];
    s16 light_param;             // 0x3b8
} fn_1_568F8_Data;

extern void fn_1_870BC(fn_1_568F8_Data *, s8, fn_1_568F8_Data *, s32, u8, f32);


struct fn_1_131C08_lbl_1_bss_8B3A0_0_E32 {
    u8 pad_0[0xE];
    s16 unk_E;
    u8 pad_10[4];
    u8 unk_14;
    u8 pad_15[0xB];
};
struct fn_1_131C08_Arg0 {
    s16 unk_0;
    u8 pad_2[0xA];
    fn_1_568F8_Data *unk_C;
    void *unk_10;
    s16 unk_14;
    u8 pad_16[6];
    void *unk_1C;
    u8 pad_20[0x18];
    Sig_fn_8006F038_Vec3 unk_38;
    Sig_fn_8006F038_Vec3 unk_44;
    u32 unk_50[4];
    u8 pad_60[4];
    s16 unk_64;
};


extern s16 lbl_1_bss_96A;
extern void *lbl_801A6D00;
extern void lbl_8006D758(void);
extern u32 mathutil_mtxA_rotate_x(u32);
extern u32 mathutil_mtxA_rotate_y(u32);
extern void lbl_8006E14C(f32);
extern u8 fn_1_D66B8(u8);
extern void fn_1_151BDC(void *);
extern void fn_1_14E2DC(void *, s16, f32);
extern Sig_fn_1_FCFA4_CasObj *fn_1_7F428(u32);
extern void fn_1_FCFA4(Sig_fn_1_FCFA4_CasObj *);
extern void fn_1_FD27C(Sig_fn_1_FCFA4_CasObj *, Sig_fn_1_FCFA4_CasEntry *);
extern void fn_1_FDD7C(Sig_fn_1_FCFA4_CasObj *, Sig_fn_1_FCFA4_CasEntry *);

/* Unsigned preview angles, indexed by player slot. */
u16 lbl_1_bss_8E3C8[4];

static inline void fn_1_131C08_update(u32 index, s32 active)
{
    if (active == 0) {
        lbl_1_bss_8E3C8[index] = (182.04445f * (lbl_801A66A0 % 360));
    } else {
        u16 *slot = &lbl_1_bss_8E3C8[index];
        s32 angle = *slot;
        if (angle < 0x7555) {
            *slot = ((u32)angle + 0.07 * (-5461.0f - (u32)angle));
        } else {
            *slot = ((u32)angle + 0.07 * (60074.0f - (u32)angle));
        }
    }
}

s32 fn_1_131C08(struct fn_1_131C08_Arg0 *arg0, f32 arg1)
{
    Obj_1_bss_8B3A0 *p_lbl_1_bss_8B3A0;
    s16 v0;
    s16 v7;
    s32 v2;
    u8 v6;
    u32 v12;
    s32 v13;
    u8 loc_9;
    s8 loc_8;
    f32 matrix[3][4];
    fn_1_568F8_Data *model;
    u8 *pool;
    u8 *entry;
    s16 index;
    s16 selected;
    Sig_fn_1_FCFA4_CasObj *object;
    Sig_fn_1_FCFA4_CasTarget *target;
    u8 oldMode;
    u32 flags;
    u32 bit = 1;
    u8 bits;

    v0 = arg0->unk_0;
    v7 = ((struct fn_1_131C08_lbl_1_bss_8B3A0_0_E32 *)&lbl_1_bss_8B3A0)[v0].unk_E;
    v2 = arg0->unk_50[v0];
    v6 = 0;
    while (v6 < 8) {
        bits = ((struct fn_1_131C08_lbl_1_bss_8B3A0_0_E32 *)&lbl_1_bss_8B3A0)[v0].unk_14;
        if (bits & (bit << v6)) {
            break;
        }
        v6++;
    }
    p_lbl_1_bss_8B3A0 = (Obj_1_bss_8B3A0 *)&lbl_1_bss_8B3A0;
    if ((p_lbl_1_bss_8B3A0->unk_94 & 0x40000000) && !(u8)fn_1_D6698()) {
        if (arg0->unk_64 != (u8)fn_1_D66B0()) {
            fn_1_D66F8(arg0->unk_64, &loc_9, &loc_8);
            if ((s8)loc_9 != -1) {
                v6 = loc_8;
                v7 = (s8)loc_9;
            }
        }
    }
    if (p_lbl_1_bss_8B3A0->unk_94 & 0x80000000) return 0;
    if (v7 == -1) return 0;
    fn_8006F038(&arg0->unk_38, &arg0->unk_44, 0);
    lbl_8006DCDC();
    fn_1_F7870(&lbl_1_data_1E5C0);
    if ((p_lbl_1_bss_8B3A0->unk_94 & 0x40000000) && !(u8)fn_1_D6698()) {
        v12 = arg0->unk_64;
        v13 = 0;
        if (v12 == (u8)fn_1_D66B0()) {
            s16 active;
            if (lbl_1_bss_960 == 1) {
                s32 activeOffset = lbl_1_bss_962 * 0x94;
                u8 *activeData = (u8 *)lbl_1_bss_8B3A0.unk_A4;
                activeData += activeOffset;
                active = *(s16 *)(activeData - 0x7F4);
            } else {
                active = *(s16 *)arg0->unk_1C;
            }
            if (active) v13 = 1;
        }
        fn_1_131C08_update(v12, v13);
    } else {
        s16 active;
        v12 = v0;
        if (lbl_1_bss_960 == 1) {
            s32 activeOffset = lbl_1_bss_962 * 0x94;
            u8 *activeData = (u8 *)lbl_1_bss_8B3A0.unk_A4;
            u8 *activeAddress = activeData + activeOffset;
            activeAddress += v0 * 0x1C;
            active = *(s16 *)(activeAddress - 0x7F4);
        } else {
            active = *(s16 *)((u8 *)arg0->unk_1C + v0 * 0x1C);
        }
        fn_1_131C08_update(v12, active);
    }
    lbl_8006D758();
    mathutil_mtxA_rotate_x(0xEAAA);
    mathutil_mtxA_rotate_y((s16)lbl_1_bss_8E3C8[v12]);
    lbl_8006E14C(2.0f);
    lbl_8006DB74((u8 *)lbl_801A6D00 + 0x60);
    lbl_8006DB74(matrix);
    if (v7 < 0x29) {
        model = (fn_1_568F8_Data *)((u8 *)arg0->unk_C + v7 * 0x440);
        if (!model) return 0;
        lbl_8006DFE8((u8 *)lbl_801A6D00 + 0x60);
        fn_80072558();
        if (v2 == 1) fn_1_13C134();
        fn_1_870BC(model, arg0->unk_14, model, 0, v6, 1.0f);
        if (v2 == 1) fn_1_13C16C();
    } else if (lbl_1_bss_962 != 0x14 && lbl_1_bss_96A != 0x14) {
        index = v7 - 0x29;
        entry = fn_1_12F118();
        if (entry == fn_1_36AD0()) {
            if ((p_lbl_1_bss_8B3A0->unk_94 & 0x40000000)) {
                if ((u8)fn_1_D6698()) index = v0;
                else index = fn_1_D66B8(arg0->unk_64);
            } else index = v0;
        }
        entry += index * 0x81C0;
        if (!(*(u32 *)entry & 0x80000000)) return 0;
        lbl_8006DFE8((u8 *)lbl_801A6D00 + 0x60);
        fn_80072558();
        if (*(u32 *)entry & 0x40000000) {
            fn_1_151BDC(entry);
            fn_1_14E2DC((u8 *)arg0->unk_10 + index * 0xA20, arg0->unk_14, 1.0f);
        } else {
            model = (fn_1_568F8_Data *)((u8 *)arg0->unk_C + entry[0x81A0] * 0x440);
            fn_1_870BC(model, arg0->unk_14, model, 0, v6, 1.0f);
        }
    }
    if (lbl_1_bss_962 != 0x14 && lbl_1_bss_96A != 0x14) {
        pool = fn_1_12F118();
        selected = v0;
        if (lbl_1_bss_962 == 0x10) {
            if (v7 < 0x29) return 0;
            v0 = v7 - 0x29;
            selected = v0;
        }
        if (!pool) return 0;
        entry = pool + v0 * 0x81C0;
        if (!(*(u32 *)entry & 0x80000000)) return 0;
        if (lbl_1_bss_962 == 0x10 || lbl_1_bss_962 == 0x12) {
            if (lbl_1_bss_962 == 0x10 && lbl_1_bss_8B3A0.unk_0 == 0) return 0;
            if (selected >= 8) return 0;
            if (entry[7] == 0) return 0;
            lbl_8006DFE8(matrix);
            fn_80072558();
            if (fn_1_13F8B0(selected)) {
                fn_1_FCFA4(fn_1_13F8B0(selected));
            }
        } else if (lbl_1_bss_962 == 0x24) {
            object = fn_1_7F428((u8)selected);
            if (!object) return 0;
            target = object->unk_0;
            if (selected >= 4) return 0;
            if (entry[7] == 0) return 0;
            if (!target) return 0;
            if (object) {
                oldMode = target->unk_3BA;
                flags = object->unk_C;
                lbl_8006DFE8(matrix);
                fn_80072558();
                if (lbl_1_bss_8B3A0.unk_0 == 0) {
                    target->unk_3BA = 1;
                } else {
                    target->unk_390 &= ~0x200000;
                    target->unk_3BA = 0;
                }
                object->unk_1042C = fn_1_FD27C;
                object->unk_C = 0x20000000;
                fn_1_FCFA4(object);
                object->unk_1042C = fn_1_FDD7C;
                object->unk_C = flags;
                target->unk_3BA = oldMode;
            }
        }
    }
    return 0;
}

void fn_1_132488(void *arg0) {
    if ((lbl_1_bss_8B3A0.unk_94 & 0x40000000) != 0) {
        fn_1_1324C4(arg0);
    } else {
        fn_1_132774(arg0);
    }
}

/* The scales come before the language argument: retail loads them first. */
extern void fn_1_132FB4(void);
/* As for fn_1_136174. */


void fn_1_1324C4(void *arg0) {
    s32 v0;
    s16 v1;
    s16 v2;

    v0 = lbl_1_bss_8B3A0.unk_0 == 10;
    fn_1_13D02C();
    fn_1_49410();
    if ((lbl_1_bss_8B3A0.unk_94 & 0x80000000) == 0) {
        fn_1_139F18(arg0);
        fn_1_139D60(arg0);
        if (v0 == 0) {
            fn_1_139AEC(arg0);
        }
    }
    fn_1_133DBC(1);
    fn_1_134AD4();
    fn_1_13DA0C();
    fn_1_13DC54();
    fn_1_13DDB8();
    fn_1_134A4C();
    if (v0 != 0) {
        fn_1_13E054(24, 236);
    } else {
        fn_1_132FB4();
        fn_1_13EA9C(arg0);
    }
    if (lbl_1_bss_8B3A0.unk_A4->unk_19 != 0) {
        fn_1_1380F0(((void **)lbl_1_data_418D4)[lbl_801A66B4]);
    } else {
        fn_1_1380F0((void *)fn_1_13F7F8(1, (s16)lbl_801A66B4));
    }
    fn_1_13B328(0x30800000, 0);
    v1 = fn_1_8623C();
    v2 = lbl_1_bss_8B3A0.unk_C[lbl_1_bss_8B3A0.unk_9E].unk_2;
    fn_1_134EE4(0, 1, 0, 0.0f);
    fn_1_135894(213, 366 - (lbl_801A66B4 == 5 ? 0 : (v2 > 40 ? 4 : 7)), 6, v2, 0, v1, 0, 1.0f, 1.0f);
    fn_1_136174(213, 355, 0.5f, 0.5f, 1, v2, (s16)lbl_801A66B4, v1, 0);
    fn_1_13EDDC(505, 385, v2, v1, 0);
    fn_1_1363F0(v1, 0, 1);
    fn_1_1368A0(v2, v1, 0, 373.0f, 354.0f, 68.0f, 1.0f, 1.0f);
    fn_1_13750C(23, 66, v2, v1);
    fn_1_13A848(442, 276, 1, v2, 0, 0.64f, 0.66f);
    fn_1_13A994(442, 296, 0.5f, 0.5f, 1, v2, (s16)lbl_801A66B4, 0);
}


extern void OSReport(const char* format, ...);
extern u32 lbl_1_bss_8CA6C[1605];

extern void OSReport(const char* format, ...);


typedef struct {
    u8 pad_0[0xE];
    s16 unk_E;
    u8 pad_10[0x4];
    u8 unk_14;
    u8 pad_15[0xB];
} CardSlot;

typedef struct {
    u8 pad_0[0x14];
    s16 unk_14;
    u8 pad_16[0x7E];
} Rec94;

static const GXColor lbl_1_rodata_8654 = {0x00, 0x00, 0x00, 0xFF};

void fn_1_132774(void *arg0) {
    Obj_1_bss_8B3A0 *work;
    s16 slot;
    s16 row;
    s16 index;
    s16 n;
    s16 i;
    u8 bit;
    s32 count;
    s32 sel;
    u8 pos;
    FontDrawPacket packet;
    s32 k;

    fn_1_13D02C();
    fn_1_49410();
    work = &lbl_1_bss_8B3A0;
    if (!(work->unk_94 & 0x80000000)) {
        if (work->unk_94 & 0x20000000) {
            *(s16 *)arg0 = work->unk_9E;
            fn_1_139F18(arg0);
            fn_1_139D60(arg0);
        } else if (work->unk_94 & 0x40000) {
            fn_1_13A460(arg0);
            fn_1_13A038(arg0);
        } else {
            fn_1_13A654(arg0);
            fn_1_13A21C(arg0);
        }
    } else {
        for (i = 0; i < 4; i++) {
            if (((CardSlot *)work)[i].unk_E != -1) {
                u8 *mask = &((CardSlot *)work)[i].unk_14;
                for (bit = 0; bit < 8; bit++) {
                    if (*mask & (1 << bit)) {
                        break;
                    }
                }
                fn_1_496FC(320.0f, (i * 24 + 100));
                fn_1_4AE0C(lbl_1_data_41930, i + 1, bit);
            }
        }
    }

    fn_1_133DBC(1);
    fn_1_134AD4();
    fn_1_134A4C();
    fn_1_1380F0((void *)fn_1_13F7F8(2, (s16)lbl_801A66B4));

    if (work->unk_94 & 0x20000000) {
        if (lbl_1_bss_960 == 2) {
            fn_1_13ABA8(VERSION_SELECT(0x88000000, 0x84000000, 0x88000000));
        } else if (lbl_1_bss_960 == 9) {
            fn_1_13ABA8(VERSION_SELECT(0x08000000, 0x04000000, 0x08000000));
        } else if (work->unk_94 & 0x02000000) {
            fn_1_13ABA8(VERSION_SELECT(0x28000000, 0x24000000, 0x28000000));
        } else {
            fn_1_13ABA8(VERSION_SELECT(0xA8000000, 0xA4000000, 0xA8000000));
        }
    }

    if (work->unk_94 & 0x20000000) {
        s16 card;

        sel = lbl_1_bss_8B3A0.unk_9E;
        index = sel;
        card = ((CardSlot *)&lbl_1_bss_8B3A0)[index].unk_E;
        fn_1_134EE4(0, 0, 0, 0.0f);
        fn_1_135894(0xE7, 0x16E - ((s32)lbl_801A66B4 == 5 ? 0 : (card > 0x28 ? 4 : 7)), 6, card, 0, *(s16 *)arg0, 0, 1.0f, 1.0f);
        fn_1_136174(0xE7, 0x163, 0.5f, 0.5f, 1, card, lbl_801A66B4, *(s16 *)arg0, 0);
        fn_1_1363F0((u8)(sel), 0, 0);
        fn_1_1368A0(card, (u8)(sel), 0, 395.0f, 354.0f, 113.0f, 1.0f,
                    1.0f);
        fn_1_13750C(0x12, 0x3A, card, index);
        fn_1_13A848(0x1C0, 0x114, 1, card, 0, 0.64f, 0.66f);
        fn_1_13A994(0x1C0, 0x128, 0.6f, 0.6f, 1, card, lbl_801A66B4, 0);
    } else {
        packet = *(FontDrawPacket *)lbl_1_rodata_26F8;
        packet.image = VERSION_SELECT(0x9D11, 0x9D11, 0x9D10);
        packet.x = -2.0f;
        packet.y = 424.0f;
        packet.z = 260.0f;
        fn_1_4F734(&packet);
        packet.flags = 7;
        packet.x = 640.0f - packet.x;
        fn_1_4F734(&packet);

        packet = *(FontDrawPacket *)lbl_1_rodata_26F8;
        packet.image = 0x12;
        packet.x = 20.0f;
        packet.y = 59.0f;
        packet.scale_x *= 600.0f / fn_1_48690(packet.image);
        packet.scale_y *= 396.0f / fn_1_486C4(packet.image);
        packet.z = 275.0f;
        packet.color = lbl_1_rodata_8654;
        packet.alpha = 0.5f;
        fn_1_4F734(&packet);

        fn_1_1332FC(0xF, 0x38, 0);
        fn_1_1332FC(0x269, 0x38, 1);
        fn_1_133748(0x7E, 0xFD);
        fn_1_13354C(7, 0x42, 0);
        fn_1_13354C(0x279, 0x42, 1);
        fn_1_133968();

        if (work->unk_94 & 0x40000) {
            fn_1_133A8C();
            for (row = 0, n = 0; row < 4; row++) {
                s16 card = ((CardSlot *)&lbl_1_bss_8B3A0)[row].unk_E;
                if (card != -1) {
                    switch (n) {
                    case 0:
                        k = row;
                        fn_1_138A04(0xE, 0x41, k);
                        fn_1_137548(0x26, 0x7B, card, k);
                        break;
                    case 1:
                        k = row;
                        fn_1_138A04(0xE, 0x10A, k);
                        fn_1_137548(0x26, 0x144, card, k);
                        break;
                    }
                    n++;
                }
            }
        } else {
            fn_1_1332FC(0x13C, 0x38, 0);
            fn_1_133BD8();
            for (slot = 0; slot < 4; slot++) {
                s16 card = ((CardSlot *)&lbl_1_bss_8B3A0)[slot].unk_E;
                pos = fn_1_141F94(slot);
                if (card != -1) {
                    switch (pos) {
                    case 0:
                        k = slot;
                        fn_1_138E44(0xE, 0x41, k);
                        fn_1_137584(0x1E, 0x88, card, k);
                        break;
                    case 1:
                        k = slot;
                        fn_1_138E44(0x13A, 0x41, k);
                        fn_1_137584(0x14B, 0x88, card, k);
                        break;
                    case 2:
                        k = slot;
                        fn_1_138E44(0xE, 0x10A, k);
                        fn_1_137584(0x1E, 0x151, card, k);
                        break;
                    case 3:
                        k = slot;
                        fn_1_138E44(0x13A, 0x10A, k);
                        fn_1_137584(0x14B, 0x151, card, k);
                        break;
                    }
                }
            }
            for (pos = lbl_1_bss_8B3A0.unk_4; pos < 4; pos++) {
                fn_1_13923C((pos % 2) * 0x12D + 0x1E, (pos / 2) * 0xC9 + 0x88);
            }
        }
    }

    if (lbl_1_bss_960 != 2 && !(work->unk_94 & 0x02000000)) {
        s32 car;
        s16 time;
        s16 cur = lbl_1_bss_962;

        car = lbl_1_bss_8B3A0.unk_0;
        time = ((Rec94 *)((u8 *)lbl_1_bss_8B3A0.unk_A4 - 0x818))[cur].unk_14;
        count = 0x9E;
        if ((s16)car == 0) {
            if (lbl_1_bss_8B3A0.unk_4 == 4) {
                count = 0x7E;
            } else {
                count = 0xAB;
            }
        }
        if (time > 0 || (lbl_1_bss_8B3A0.unk_140 & 0x80000000)) {
            fn_1_13FB8C(0x140, 0xF0, 0x16D, count, car == 3, 0.005f);
            fn_1_14083C(0x140, 0xF0, 0x16D, count, 10, 0.01f, 1.0f);
        }
    }
}



extern char lbl_1_data_41940[];
extern char lbl_1_data_41954[];
extern char lbl_1_data_41968[];
extern char lbl_1_data_4197C[];
extern char lbl_1_data_41990[];
extern char lbl_1_data_419A4[];
extern char lbl_1_data_419B8[];
extern char lbl_1_data_419CC[];

extern char *strncpy(char *, const char *, size_t);

void fn_1_132FB4(void) {
    FontDrawPacket packet;
    char buf[17];
    const char *tblA[4] = {lbl_1_data_41940, lbl_1_data_41954, lbl_1_data_41968, lbl_1_data_4197C};
    const char *tblB[4] = {lbl_1_data_41990, lbl_1_data_419A4, lbl_1_data_419B8, lbl_1_data_419CC};
    s32 x;
    s32 text_x;
    s32 i;
    s32 n;
    char *name;
    s32 k;

    name = buf;
    for (i = 0, n = 0, k = 0, x = 24, text_x = 67; i < 4; i++) {
        if (i == (u8)fn_1_D66B0()) {
            n++;
            k++;
        } else if (fn_1_D6740(i) != 0) {
            fn_80008BEC(name, 0, sizeof(buf));
            packet = *(FontDrawPacket *)lbl_1_rodata_26F8;
            packet.image = 0x9E14;
            fn_1_51564(0, 0, 0x18, 0x14, 2, 2);
            fn_1_5158C(&packet, packet.image, (s16)(n % 2), (s16)(n / 2));
            packet.x = x;
            packet.y = 258.0f;
            fn_1_4F734(&packet);
            strncpy(name, tblA[k], 16);
            packet = *(FontDrawPacket *)lbl_1_rodata_26F8;
            packet.image = 12;
            packet.flags = 5;
            packet.x = x;
            packet.y = 304.0f;
            fn_1_50164(&packet, 85.0f, 31.0f, 8.0f, 8.0f);
            fn_1_49410();
            fn_1_496FC(text_x, 309.0f);
            fn_1_495C8(1);
            fn_1_4955C(0.41666666f, 0.41666666f);
            fn_1_49590(0.5f);
            fn_1_4965C(2);
            fn_1_495B0(3u << 30);
            fn_1_4CE48(80.0f, name);
            fn_1_49410();
            fn_1_496FC(text_x, 320.0f);
            fn_1_495C8(1);
            fn_1_4955C(0.375f, 0.375f);
            fn_1_49590(0.5f);
            fn_1_4965C(2);
            fn_1_495B0(3u << 30);
            fn_1_4CE48(80.0f, tblB[k]);
            x += 87;
            text_x += 87;
            n++;
            k++;
        }
    }
}


/* Imported data, string literals restored by tools/consolidate/data_strings.py; provenance in state/dataimports/. */


char lbl_1_data_41940[20] = "\202\244\202\265\202\353\202\344\202\321\202\263\202\263\202\352\000\000\000";

char lbl_1_data_41954[20] = "\202\244\202\265\202\353\202\252\202\335\202\320\202\251\202\352\000\000\000";

char lbl_1_data_41968[20] = "\201\364\202\311\202\341\202\361\202\254\202\347\202\267\201\364\000\000\000";

char lbl_1_data_4197C[20] = "\203X\201[\203U\203\223\201\232\202\255\202\335\202\261\000\000\000";

char lbl_1_data_41990[20] = "\202r\202r\213\211\203\211\203C\203Z\203\223\203X\000\000\000";

char lbl_1_data_419A4[20] = "\203}\203X\203^\201[\203\211\203C\203Z\203\223\203X\000";

char lbl_1_data_419B8[20] = "\203p\203C\203\215\203b\203g\214\363\225\342\220\266\000\000\000";

char lbl_1_data_419CC[20] = "\202R\202Q\213\211\203\211\203C\203Z\203\223\203X\000\000\000";

char lbl_1_data_419E0[18] = "sel_static_disp.c";

char lbl_1_data_419F4[27] = "Error!:sels_disp_tatebou \n";

char lbl_1_data_41A10[32] = "Error!:sels_disp_tatebou_kagi \n";

static const u32 lbl_1_rodata_86D8[8] = {
    0x0000002CU, 0x0000009EU, 0x000000F5U, 0x0000017AU, 0x00000010U, 0x0000009EU, 0x000000E4U, 0x0000017AU
};

void fn_1_1332FC(s32 left, s32 top, u8 page) {
    Word32 table;
    FontDrawPacket packet;
    u32 image;
    s32 y;
    s32 j;
    s32 i;
    s32 *entry;

    table = *(Word32 *)&lbl_1_rodata_86D8;
    if (page >= 2U) {
        OSPanic((const char *)(&lbl_1_data_419E0), 0x3E9, (const char *)(&lbl_1_data_419F4));
    }

    image = 0x10000 - 0x62FD;
    y = top;
    for (i = 0; i < 5; i++) {
        packet = *(FontDrawPacket *)&lbl_1_rodata_26F8;
        packet.image = image;
        fn_1_51678(&packet, packet.image, 0, 0, 8, 0x60);
        packet.x = left;
        packet.y = y;
        packet.z = 2.0e2f;
        fn_1_4F734(&packet);
        y += 0x60;
    }

    entry = (s32 *)((u8 *)&table + page * 0x10);
    for (j = 0; j < 4; j++) {
        packet = *(FontDrawPacket *)&lbl_1_rodata_26F8;
        packet.image = image;
        fn_1_51678(&packet, packet.image, 0, 0x60, 8, 0xC);
        packet.x = left;
        packet.y = (top + *entry);
        packet.z = 1.8e2f;
        fn_1_4F734(&packet);
        entry++;
    }
}

typedef struct {
    u32 v[16];
} Defaults;

static const u32 lbl_1_rodata_8700[16] = {
    0x00000000U, 0x000C0058U, 0x00000058U, 0x000C0058U, 0x00000058U, 0x000C0058U, 0x000000B0U, 0x000C0058U, 0x000C0000U, 0x000C0058U, 0x000C0058U, 0x000C0058U, 0x000C0058U, 0x000C0058U, 0x000C00B0U, 0x000C0058U
};

void fn_1_13354C(s32 arg0, s32 arg1, u32 arg2) {
    Defaults defaults;
    FontDrawPacket packet;
    s16 *entry;
    u32 raw;
    s32 i;
    u32 sel;
    s32 acc;
    u32 magic;

    raw = arg2;
    acc = 0;
    defaults = *(Defaults *)lbl_1_rodata_8700;

    if ((u8)arg2 >= 2) {
        OSPanic((const char *)lbl_1_data_419E0, 0x427, (const char *)lbl_1_data_41A10);
    }

    sel = raw & 0xff;
    entry = (s16 *)((u8 *)&defaults + ((raw & 0xff) << 5));
    magic = 0x10000 - 0x62f7;

    for (i = 0; i < 4; i++) {
        packet = *(FontDrawPacket *)lbl_1_rodata_26F8;
        packet.image = 0x10000 - 0x62f7;
        fn_1_51678(&packet, packet.image, entry[0], entry[1], entry[2], entry[3]);
        packet.x = arg0;
        packet.y = (arg1 + acc);
        acc += entry[3];
        packet.z = 2.5e2f;
        if (sel == 1) {
            *(u32 *)((u8 *)&packet + 0x30) = 7;
        } else {
            *(u32 *)((u8 *)&packet + 0x30) = 5;
        }
        fn_1_4F734(&packet);
        entry += 4;
    }
}

typedef struct { s32 a[4]; } fn_1_133748_Offsets;

static const u32 lbl_1_rodata_8744[4] = {
    0x0000001DU, 0x000000EEU, 0x0000014AU, 0x0000021BU
};

void fn_1_133748(s32 x, s32 y) {
    fn_1_133748_Offsets offs;
    FontDrawPacket pkt;
    s32 i;

    offs = *(fn_1_133748_Offsets *)lbl_1_rodata_8744;
    for (i = 0; i < 6; i++) {
        pkt = *(FontDrawPacket *)lbl_1_rodata_26F8;
        pkt.image = 0x9D03;
        fn_1_51678(&pkt, pkt.image, 0, 0, 8, 96);
        pkt.x = (x + i * 96);
        pkt.y = y;
        pkt.z = 200.0f;
        pkt.rotation_z = -0x4000;
        pkt.flags = 0x100000;
        fn_1_4F734(&pkt);
    }
    for (i = 0; i < 4; i++) {
        pkt = *(FontDrawPacket *)lbl_1_rodata_26F8;
        pkt.image = 0x9D03;
        fn_1_51678(&pkt, pkt.image, 0, 96, 8, 12);
        pkt.x = (x + offs.a[i] - 85);
        pkt.y = y;
        pkt.z = 180.0f;
        pkt.rotation_z = -0x4000;
        pkt.flags = 0x100000;
        fn_1_4F734(&pkt);
    }
}

typedef struct {
    s16 v[9];
} IdTable;


static const u16 lbl_1_rodata_8754[10] = {
    0x000FU, 0x007DU, 0x00B2U, 0x0120U, 0x0156U, 0x01C4U, 0x01FCU, 0x0253U, 0x0268U, 0x0000U
};

void fn_1_133968(void) {
    IdTable ids;
    FontDrawPacket packet;
    u32 i;

    ids = *(IdTable *)lbl_1_rodata_8754;

    for (i = 0; i < 9; i++) {
        packet = *(FontDrawPacket *)&lbl_1_rodata_26F8;
        packet.image = (0x10000 - 26096);
        packet.x = ids.v[i];
        packet.y = 454.0f;
        packet.z = 141.0f;
        fn_1_4F734(&packet);
    }
}

void fn_1_133A8C(void) {
    FontDrawPacket packet;
    s16 result;

    packet = *(FontDrawPacket *)&lbl_1_rodata_26F8;
    packet.image = (0x10000 - 0x6300);
    result = fn_1_486C4(packet.image);
    fn_1_51678(&packet, packet.image, 0, 0, 0x14, result);
    packet.x = 25.0f;
    packet.y = 257.0f;
    packet.z = 1.8e2f;
    packet.flags = 10;
    fn_1_4F734(&packet);

    packet = *(FontDrawPacket *)&lbl_1_rodata_26F8;
    packet.image = (0x10000 - 0x6300);
    result = fn_1_486C4(packet.image);
    fn_1_51678(&packet, packet.image, 0x32, 0, 0x12, result);
    packet.x = 615.0f;
    packet.y = 257.0f;
    packet.z = 1.8e2f;
    packet.flags = 10;
    fn_1_4F734(&packet);
}

typedef union {
    u32 raw[22];
    struct {
        s32 value;
        f32 x;
        f32 y;
        f32 z;
        u8 pad[32];
        s32 count;
    } obj;
} Local;

void fn_1_133BD8(void) {
    Local local;
    s16 result;

    local = *(Local *)lbl_1_rodata_26F8;
    local.obj.value = 0x9d00;
    result = fn_1_486C4(0x9d00);
    fn_1_51678( (FontDrawPacket*)(&local.obj.value), local.obj.value, 0, 0, 0x14, result);
    local.obj.x = 25.0f;
    local.obj.y = 257.0f;
    local.obj.z = 1.8e2f;
    local.obj.count = 10;
    fn_1_4F734( (FontDrawPacket*)(&local.obj.value));

    local = *(Local *)lbl_1_rodata_26F8;
    local.obj.value = 0x9d00;
    result = fn_1_486C4(0x9d00);
    fn_1_51678( (FontDrawPacket*)(&local.obj.value), local.obj.value, 0x14, 0, 0x1c, result);
    local.obj.x = 3.2e2f;
    local.obj.y = 257.0f;
    local.obj.z = 1.8e2f;
    local.obj.count = 10;
    fn_1_4F734( (FontDrawPacket*)(&local.obj.value));

    local = *(Local *)lbl_1_rodata_26F8;
    local.obj.value = 0x9d00;
    result = fn_1_486C4(0x9d00);
    fn_1_51678( (FontDrawPacket*)(&local.obj.value), local.obj.value, 0x32, 0, 0x12, result);
    local.obj.x = 615.0f;
    local.obj.y = 257.0f;
    local.obj.z = 1.8e2f;
    local.obj.count = 10;
    fn_1_4F734( (FontDrawPacket*)(&local.obj.value));
}

void fn_1_133DBC(s32 mode) {
    fn_1_133E04(mode, 0);
}

void fn_1_133DE0(s32 mode) {
    fn_1_133E04(mode, 1);
}


/* REVIEW NOTE: only pos and target are used here. The type is inferred from the game's 0x24-byte
 * camera record (camera_state, lbl_3_bss_A2468, lbl_14_bss_92C4): camera_update_state passes the
 * vectors at 4 and 0x10 and the s16 at 0x20 to fn_8006F038, and fn_1_A7024 takes the angle at
 * 0x1C as its field of view. */
typedef struct {
    u32 flags;
    Sig_fn_8006F038_Vec3 pos;
    Sig_fn_8006F038_Vec3 target;
    f32 fov;
    s16 roll;
} SelCamera;
static const u32 lbl_1_rodata_877C[3] = {
    0x00000000U, 0xBF19999AU, 0xC1200000U
};

static const u32 lbl_1_rodata_8788[3] = {
    0x00000000U, 0xBF99999AU, 0x00000000U
};

static const GXColor lbl_1_rodata_8794 = {0x16, 0x18, 0x46, 0xFF};

static const GXColor lbl_1_rodata_8798 = {0x16, 0x18, 0x46, 0xFF};

static const GXColor lbl_1_rodata_879C = {0x16, 0x18, 0x46, 0xFF};

static const GXColor lbl_1_rodata_87A0 = {0x16, 0x18, 0x46, 0xFF};

void fn_1_133E04(s32 arg0, s32 arg1) {
    u32 *p_lbl_1_bss_38460;
    u32 v4;
    u32 v6;
    u32 v12;
    f32 v14;
    f32 v15;
    u32 v16;
    f32 v20;
    f32 period2;
    f32 step2;
    f32 limit3;
    f32 period3;
    f32 v14b;
    f32 v19;
    f32 v18;
    s32 v21;
    s32 v23;
    f32 v22;
    u32 v24;
    f32 v25;
    u32 v27;
    s32 v32;
    f32 v33;
    u32 v35;
    f32 v36;
    u32 v37;
    s32 v42;
    u32 v50;
    u32 v51;
    u32 v54;
    u32 v58;
    u32 v62;
    FontDrawPacket loc_90;
    SelCamera camera;
    f32 loc_3C[3][4];
#define loc_70 camera.pos
#define loc_7C camera.target
    f32 loc_30[3];
    f32 loc_24[3];
    u32 loc_18[3];
    f32 loc_14;
    f32 loc_10;
    f32 loc_C;
    f32 loc_8;
#define camera_pos (&loc_70)
#define camera_target (&loc_7C)
    /* frame */
    f32 t25;
    s32 t77;
    loc_70 = *(Sig_fn_8006F038_Vec3 *)&lbl_1_rodata_877C;
    loc_7C = *(Sig_fn_8006F038_Vec3 *)&lbl_1_rodata_8788;
    fn_8006F038((Sig_fn_8006F038_Vec3 *)camera_pos, (Sig_fn_8006F038_Vec3 *)camera_target, 0);
    lbl_8006DCDC();
    fn_80074D08(0);
    fn_1_A714C(&loc_14, &loc_10, &loc_C, &loc_8);
    fn_1_A7024(55.0f, 1.3333334f, 0.1f, 9.0e4f);
    fn_1_56000(0, 7, 0);
    p_lbl_1_bss_38460 = lbl_1_bss_38460;
    loc_30[0] = 0.0f;
    loc_30[1] = 0.3f;
    loc_30[2] = 8.0e1f;
    loc_24[0] = loc_24[1] = loc_24[2] = 0.2f;
    v4 = *(u32 *)((u8 *)*(u32 *)(p_lbl_1_bss_38460[1] + 8) + 8);
    *(Sig_fn_8006F038_Vec3 *)loc_18 = *(Sig_fn_8006F038_Vec3 *)((u8 *)v4 + 8);
    lbl_8006DCA4();
    lbl_8006E0A4(loc_30);
    lbl_8006E13C(loc_24);
    lbl_8006E0C8(loc_18);
    fn_80072558();
    fn_1_55FF0(1.0f);
    v6 = lbl_801A66A0;
    lbl_8006D7F4((v6 % -3000) / -3.0e3f, (v6 % 4000) / 4.0e3f, 0.0f);
    lbl_8006DB74(loc_3C);
    fn_800749B0(0, loc_3C);
    fn_1_556B8((void *)*(u32 *)((u8 *)*(u32 *)(p_lbl_1_bss_38460[1] + 8) + 8));
    loc_30[0] = 0.0f;
    loc_30[1] = 0.3f;
    loc_30[2] = 8.0e1f;
    loc_24[0] = loc_24[1] = loc_24[2] = 0.18f;
    v12 = *(u32 *)((u8 *)*(u32 *)(p_lbl_1_bss_38460[1] + 8) + 16);
    *(Sig_fn_8006F038_Vec3 *)loc_18 = *(Sig_fn_8006F038_Vec3 *)((u8 *)v12 + 8);
    lbl_8006DCA4();
    lbl_8006E0A4(loc_30);
    lbl_8006E13C(loc_24);
    lbl_8006E0C8(loc_18);
    fn_80072558();
    fn_1_55FF0(1.0f);
    fn_1_556B8((void *)*(u32 *)((u8 *)*(u32 *)(p_lbl_1_bss_38460[1] + 8) + 16));
    v14 = 0.2f;
    v15 = -25.0f;
    loc_70.y = v14;
    loc_70.z = v15;
    loc_7C.y = -1.2f;
    fn_8006F038((Sig_fn_8006F038_Vec3 *)camera_pos, (Sig_fn_8006F038_Vec3 *)camera_target, 0);
    lbl_8006DCDC();
    t25 = fn_1_A6FE8();
    fn_1_A7024(3.0e1f, t25, 0.1f, 9.0e4f);
    loc_30[0] = 0.0f;
    loc_30[1] = 0.06f;
    loc_24[1] = loc_24[0] = 0.16f;
    loc_24[2] = 0.1f;
    v16 = *(u32 *)((u8 *)*(u32 *)(p_lbl_1_bss_38460[1] + 8));
    *(Sig_fn_8006F038_Vec3 *)loc_18 = *(Sig_fn_8006F038_Vec3 *)((u8 *)v16 + 8);
    if (arg1 != 0) {
    v18 = 6.0f;
    } else {
    v18 = 2.0e1f;
    }
    v19 = 53.333332f;
    v21 = v19;
    v20 = 4.0f;
    v23 = 0;
    while ((f32)v23 < v18) {
    v24 = lbl_801A66A0;
    v22 = (v23 - 5);
    v25 = v22 * v20;
    v22 = (v24 % v21);
    v22 = v22 / v19;
    v22 = v20 * v22;
    v22 = v25 - v22;
    loc_30[2] = v22;
    lbl_8006DCA4();
    lbl_8006E0A4(loc_30);
    lbl_8006E13C(loc_24);
    lbl_8006E0C8(loc_18);
    fn_80072558();
    fn_1_55FF0(0.25f);
    fn_1_556B8((void *)*(u32 *)((u8 *)*(u32 *)(p_lbl_1_bss_38460[1] + 8)));
    v23++;
    }
    {
    loc_30[0] = 4.2f;
    loc_30[1] = 1.8f;
    loc_24[2] = loc_24[1] = loc_24[0] = 0.2f;
    v27 = *(u32 *)((u8 *)*(u32 *)(p_lbl_1_bss_38460[1] + 8) + 24);
    *(Sig_fn_8006F038_Vec3 *)loc_18 = *(Sig_fn_8006F038_Vec3 *)((u8 *)v27 + 8);
    v18 = arg1 ? 8.0f : 25.0f;
    period2 = 64.0f;
    v32 = period2;
    step2 = 3.2f;
    for (v23 = 0; (f32)v23 < v18; v23++) {
    v35 = lbl_801A66A0;
    v36 = (v23 - 5) * step2;
    v33 = (v35 % v32) / period2;
    loc_30[2] = v36 - (step2 * v33);
    lbl_8006DCA4();
    lbl_8006E0A4(loc_30);
    lbl_8006E13C(loc_24);
    lbl_8006E0C8(loc_18);
    fn_80072558();
    fn_1_55FF0(0.25f);
    fn_1_556B8((void *)*(u32 *)((u8 *)*(u32 *)(p_lbl_1_bss_38460[1] + 8) + 24));
    loc_30[0] = -loc_30[0];
    lbl_8006DCA4();
    lbl_8006E0A4(loc_30);
    lbl_8006E13C(loc_24);
    lbl_8006E0C8(loc_18);
    fn_80072558();
    fn_1_55FF0(0.25f);
    fn_1_556B8((void *)*(u32 *)((u8 *)*(u32 *)(p_lbl_1_bss_38460[1] + 8) + 24));
    loc_30[1] = -loc_30[1];
    lbl_8006DCA4();
    lbl_8006E0A4(loc_30);
    lbl_8006E13C(loc_24);
    lbl_8006E0C8(loc_18);
    fn_80072558();
    fn_1_55FF0(0.25f);
    fn_1_556B8((void *)*(u32 *)((u8 *)*(u32 *)(p_lbl_1_bss_38460[1] + 8) + 24));
    loc_30[0] = -loc_30[0];
    lbl_8006DCA4();
    lbl_8006E0A4(loc_30);
    lbl_8006E13C(loc_24);
    lbl_8006E0C8(loc_18);
    fn_80072558();
    fn_1_55FF0(0.25f);
    fn_1_556B8((void *)*(u32 *)((u8 *)*(u32 *)(p_lbl_1_bss_38460[1] + 8) + 24));
    }
    loc_30[0] = 0.0f;
    loc_30[1] = -0.14f;
    loc_24[0] = 0.56f;
    loc_24[1] = 0.4f;
    loc_24[2] = 0.5f;
    v37 = *(u32 *)((u8 *)*(u32 *)(p_lbl_1_bss_38460[1] + 8) + 32);
    *(Sig_fn_8006F038_Vec3 *)loc_18 = *(Sig_fn_8006F038_Vec3 *)((u8 *)v37 + 8);
    limit3 = arg1 ? 0.0f : 2.0e1f;
    period3 = 160.0f;
    v42 = period3;
    v14b = 4.0f;
    v23 = 0;
    while (v23 < limit3) {
    loc_30[2] = (v23 - 5) * pow(v14b, 1.5) - ((lbl_801A66A0 % v42) / period3) * pow(v14b, 1.5);
    lbl_8006DCA4();
    lbl_8006E0A4(loc_30);
    lbl_8006E13C(loc_24);
    lbl_8006E0C8(loc_18);
    fn_80072558();
    fn_1_55FF0(0.25f);
    fn_1_556B8((void *)*(u32 *)((u8 *)*(u32 *)(p_lbl_1_bss_38460[1] + 8) + 32));
    v23++;
    }
    }
    fn_1_56000(1, 3, 1);
    fn_1_A7024(loc_14, loc_10, loc_C, loc_8);
    if (arg0 != 0) {
    loc_90 = *(FontDrawPacket *)&(*((u32 *)&lbl_1_rodata_26F8));
    *(f32 *)((u8 *)&loc_90 + 4) = 3.2e2f;
    v50 = (0x10000 - 26085);
    v51 = (0x100000 + 7);
    *(u32 *)((u8 *)&loc_90 + 0) = v50;
    *(f32 *)((u8 *)&loc_90 + 8) = 44.0f;
    *(f32 *)((u8 *)&loc_90 + 12) = 4.0e2f;
    loc_90.flags = v51;
    *(GXColor *)((u8 *)&loc_90 + 56) = lbl_1_rodata_8794;
    *(f32 *)((u8 *)&loc_90 + 44) = 0.5f;
    fn_1_4E724( (void *)((FontDrawPacket *)&loc_90));
    loc_90 = *(FontDrawPacket *)&(*((u32 *)&lbl_1_rodata_26F8));
    v54 = (0x10000 - 26085);
    *(u32 *)((u8 *)&loc_90 + 0) = v54;
    *(f32 *)((u8 *)&loc_90 + 4) = 3.2e2f;
    *(f32 *)((u8 *)&loc_90 + 8) = 44.0f;
    *(f32 *)((u8 *)&loc_90 + 12) = 4.0e2f;
    loc_90.flags = 0x180000;
    *(GXColor *)((u8 *)&loc_90 + 56) = lbl_1_rodata_8798;
    *(f32 *)((u8 *)&loc_90 + 44) = 0.5f;
    fn_1_4E724( (void *)((FontDrawPacket *)&loc_90));
    loc_90 = *(FontDrawPacket *)&(*((u32 *)&lbl_1_rodata_26F8));
    v58 = (0x10000 - 26085);
    *(u32 *)((u8 *)&loc_90 + 0) = v58;
    *(f32 *)((u8 *)&loc_90 + 4) = 3.2e2f;
    *(f32 *)((u8 *)&loc_90 + 8) = 388.0f;
    *(f32 *)((u8 *)&loc_90 + 12) = 4.0e2f;
    loc_90.flags = 7;
    *(GXColor *)((u8 *)&loc_90 + 56) = lbl_1_rodata_879C;
    *(f32 *)((u8 *)&loc_90 + 44) = 0.5f;
    fn_1_4E724( (void *)((FontDrawPacket *)&loc_90));
    loc_90 = *(FontDrawPacket *)&(*((u32 *)&lbl_1_rodata_26F8));
    v62 = (0x10000 - 26085);
    *(u32 *)((u8 *)&loc_90 + 0) = v62;
    *(f32 *)((u8 *)&loc_90 + 4) = 3.2e2f;
    *(f32 *)((u8 *)&loc_90 + 8) = 388.0f;
    *(f32 *)((u8 *)&loc_90 + 12) = 4.0e2f;
    loc_90.flags = 0x80000;
    *(GXColor *)((u8 *)&loc_90 + 56) = lbl_1_rodata_87A0;
    *(f32 *)((u8 *)&loc_90 + 44) = 0.5f;
    fn_1_4E724( (void *)((FontDrawPacket *)&loc_90));
    }
    t77 = ((s32)fn_1_A5DC4());
    if ((s8)t77 != 0) {
    fn_1_52088();
    /* full-screen image stretched to 640x480 */
    loc_90 = *(FontDrawPacket *)&(*((u32 *)&lbl_1_rodata_26F8));
    loc_90.image = 18;
    loc_90.scale_x *= 6.4e2f / fn_1_48690(18);
    loc_90.scale_y *= 4.8e2f / fn_1_486C4(18);
    loc_90.alpha = 0.4f;
    loc_90.color.r = 34;
    loc_90.color.g = 34;
    loc_90.color.b = 98;
    loc_90.z = 9999.0f;
    fn_1_4E724( (void *)(FontDrawPacket *)(&loc_90));
    fn_1_52070(320);
    }
}
#undef loc_70
#undef loc_7C
#undef camera_pos
#undef camera_target

void fn_1_134A4C(void) {
    StaticDispParams params;

    params = (*((StaticDispParams *)&lbl_1_rodata_26F8));
    params.id = 0x9a14;
    params.x = 167.0f;
    params.y = 38.0f;
    params.z = 9.0e1f;
    params.count = 10;
    fn_1_4F734( (FontDrawPacket*)(&params.id));
}


void fn_1_134AD4(void) {
	FontDrawPacket p;

	p = (*((FontDrawPacket *)&lbl_1_rodata_26F8));
	p.image = 0x10000 - 0x65FC;
	p.x = 0.0f;
	p.y = 0.0f;
	p.z = 1.0e2f;
	fn_1_4F734(&p);

	p = (*((FontDrawPacket *)&lbl_1_rodata_26F8));
	p.image = 0x10000 - 0x65FB;
	p.x = 3.2e2f;
	p.y = 0.0f;
	p.z = 1.2e2f;
	fn_1_4F734(&p);

	p = (*((FontDrawPacket *)&lbl_1_rodata_26F8));
	p.image = 0x10000 - 0x65FF;
	p.x = 0.0f;
	p.y = 436.0f;
	p.z = 3.0e2f;
	fn_1_4F734(&p);

	if ((s8)fn_1_A5DC4() != 0) {
		p = (*((FontDrawPacket *)&lbl_1_rodata_26F8));
		p.image = 0x10000 - 0x65FA;
		fn_1_51678(&p, p.image, 0, 0,
			((((u32)fn_1_48690(p.image)) >> 1) & 0x7FFF),
			fn_1_486C4(p.image));
		p.x = -107.0f;
		p.y = 0.0f;
		p.z = 121.0f;
		fn_1_4F734(&p);

		p = (*((FontDrawPacket *)&lbl_1_rodata_26F8));
		p.image = 0x10000 - 0x65FA;
		fn_1_51678(&p, p.image,
			((((u32)fn_1_48690(p.image)) >> 1) & 0x7FFF), 0,
			((((u32)fn_1_48690(p.image)) >> 1) & 0x7FFF),
			fn_1_486C4(p.image));
		p.x = 747.0f;
		p.y = 0.0f;
		p.z = 122.0f;
		p.flags = 7;
		fn_1_4F734(&p);

		p = (*((FontDrawPacket *)&lbl_1_rodata_26F8));
		p.image = 0x10000 - 0x65FD;
		fn_1_51678(&p, p.image, 0, 0,
			((((u32)fn_1_48690(p.image)) >> 1) & 0x7FFF),
			fn_1_486C4(p.image));
		p.x = -107.0f;
		p.y = 421.0f;
		p.z = 302.0f;
		p.scale_y *= 0.98f;
		fn_1_4F734(&p);

		p = (*((FontDrawPacket *)&lbl_1_rodata_26F8));
		p.image = 0x10000 - 0x65FD;
		fn_1_51678(&p, p.image,
			((((u32)fn_1_48690(p.image)) >> 1) & 0x7FFF), 0,
			((((u32)fn_1_48690(p.image)) >> 1) & 0x7FFF),
			fn_1_486C4(p.image));
		p.x = 747.0f;
		p.y = 421.0f;
		p.z = 302.0f;
		p.scale_y *= 0.98f;
		p.flags = 7;
		fn_1_4F734(&p);
	}
}


void fn_1_134EE4(s32 arg0, s32 arg1, s32 arg2, f32 farg0) {
    FontDrawPacket packet;
    s16 temp_r21;
    s16 temp_r22;

    packet = *(FontDrawPacket *)lbl_1_rodata_26F8;
    packet.image = (arg1 != 0) ? 0x9E03 : 0x9B00;
    packet.x = 0.0f;
    packet.y = 298.0f;
    packet.z = 94.0f;
    fn_1_4F734(&packet);
    if (arg0 != 0) {
        packet = *(FontDrawPacket *)lbl_1_rodata_26F8;
        packet.image = 0x9C02;
        packet.x = ((s8)fn_1_A5DC4() ? 0x48 : 0x58);
        packet.y = 366.0f;
        packet.z = 65.0f;
        *(u32 *)((u8 *)&packet + 0x30) = 0xA;
        fn_1_4F734(&packet);
        packet = *(FontDrawPacket *)lbl_1_rodata_26F8;
        packet.image = 0x9C03;
        packet.x = 6.4e2f - ((s8)fn_1_A5DC4() ? 0x48 : 0x58);
        packet.y = 366.0f;
        packet.z = 65.0f;
        *(u32 *)((u8 *)&packet + 0x30) = 0xA;
        fn_1_4F734(&packet);
        if (farg0 < 0.5f) {
            packet = *(FontDrawPacket *)lbl_1_rodata_26F8;
            packet.image = 0x9C00;
            packet.x = (((s8)fn_1_A5DC4() ? 0x48 : 0x58) - 0x39);
            packet.y = 366.0f;
            packet.z = 75.0f;
            *(u32 *)((u8 *)&packet + 0x30) = 9;
            fn_1_4F734(&packet);
            packet = *(FontDrawPacket *)lbl_1_rodata_26F8;
            packet.image = 0x9C01;
            packet.x = (((s8)fn_1_A5DC4() ? 0x48 : 0x58) + 0x3A);
            packet.y = 366.0f;
            packet.z = 76.0f;
            *(u32 *)((u8 *)&packet + 0x30) = 0xB;
            fn_1_4F734(&packet);
            packet = *(FontDrawPacket *)lbl_1_rodata_26F8;
            packet.image = 0x9C00;
            packet.x = 27.0f +
                       ((6.4e2f - ((s8)fn_1_A5DC4() ? 0x48 : 0x58)) -
                        84.0f);
            packet.y = 366.0f;
            packet.z = 75.0f;
            *(u32 *)((u8 *)&packet + 0x30) = 9;
            fn_1_4F734(&packet);
            packet = *(FontDrawPacket *)lbl_1_rodata_26F8;
            packet.image = 0x9C01;
            packet.x = 142.0f +
                       ((6.4e2f - ((s8)fn_1_A5DC4() ? 0x48 : 0x58)) -
                        84.0f);
            packet.y = 366.0f;
            packet.z = 76.0f;
            *(u32 *)((u8 *)&packet + 0x30) = 0xB;
            fn_1_4F734(&packet);
        }
    }
    if ((s8)fn_1_A5DC4() != 0) {
        if (arg2 != 0) {
            packet = *(FontDrawPacket *)lbl_1_rodata_26F8;
            packet.image = 0x9B02;
            temp_r21 = fn_1_486C4(0x9B02);
            fn_1_51678(&packet, packet.image, 0, 0, (fn_1_48690(packet.image) >> 1) & 0x7FFF, temp_r21);
            packet.x = -107.0f;
            packet.y = 309.0f;
            packet.z = 78.0f;
            fn_1_4F734(&packet);
            packet = *(FontDrawPacket *)lbl_1_rodata_26F8;
            packet.image = 0x9B02;
            fn_1_51678(&packet, packet.image, 0, 0, 0xA, fn_1_486C4(0x9B02));
            packet.x = 0.0f;
            packet.y = 309.0f;
            packet.z = 78.0f;
            fn_1_4F734(&packet);
            packet = *(FontDrawPacket *)lbl_1_rodata_26F8;
            packet.image = 0x9B02;
            temp_r22 = fn_1_486C4(0x9B02);
            temp_r21 = (fn_1_48690(packet.image) >> 1) & 0x7FFF;
            fn_1_51678(&packet, packet.image, (fn_1_48690(packet.image) >> 1) & 0x7FFF, 0, temp_r21, temp_r22);
            packet.x = 747.0f;
            packet.y = 309.0f;
            packet.z = 78.0f;
            *(u32 *)((u8 *)&packet + 0x30) = 7;
            fn_1_4F734(&packet);
            packet = *(FontDrawPacket *)lbl_1_rodata_26F8;
            packet.image = 0x9B02;
            fn_1_51678(&packet, packet.image, 0, 0, 0xA, fn_1_486C4(0x9B02));
            packet.x = 6.4e2f;
            packet.y = 309.0f;
            packet.z = 78.0f;
            *(u32 *)((u8 *)&packet + 0x30) = 7;
            fn_1_4F734(&packet);
        }
{
    s32 var_r26;
    s32 var_r25;
        u32 sp20[6] = {0x0, 0x18, 0x18, 0x18, 0x18, 0x28};
        u32 sp8[6] = {0x18, 0x10, 0x10, 0x10, 0x10, 0x20};
        var_r25 = 0x152;
        var_r26 = 0;
        for (; var_r26 < 6; var_r26++) {
            packet = *(FontDrawPacket *)lbl_1_rodata_26F8;
            packet.image = 0x9B01;
            fn_1_51678(&packet, packet.image, 0, sp20[var_r26], (fn_1_48690(packet.image) >> 1) & 0x7FFF, sp8[var_r26]);
            packet.x = -107.0f;
            packet.y = var_r25;
            packet.z = 2.2e2f;
            fn_1_4F734(&packet);
            packet = *(FontDrawPacket *)lbl_1_rodata_26F8;
            packet.image = 0x9B01;
            arg0 = (s16)((fn_1_48690(packet.image) >> 1) & 0x7FFF);
            fn_1_51678(&packet, packet.image, (fn_1_48690(packet.image) >> 1) & 0x7FFF, sp20[var_r26], arg0, sp8[var_r26]);
            packet.x = 747.0f;
            packet.y = var_r25;
            packet.z = 2.2e2f;
            *(u32 *)((u8 *)&packet + 0x30) = 7;
            fn_1_4F734(&packet);
            var_r25 += sp8[var_r26];
        }
}
        fn_1_52070(0x140);
    }
}

void fn_1_135894(s16 x, s16 y, u32 format, s16 index, s16 language, s16 slot, int arg6, f32 scale_x, f32 scale_y) {
    fn_1_135D7C(x, y, format, index, scale_x, scale_y, language, slot, arg6, 6.0f);
}

static const SelImageTable lbl_1_rodata_88BC = {
    {0x00004A00U, 0x00005400U, 0x00003800U, 0x00003E00U, 0x00003700U, 0x00005500U, 0x00003000U, 0x00003500U, 0x00003A00U, 0x00004000U, 0x00004400U, 0x00005000U, 0x00003300U, 0x00002E00U, 0x00003100U, 0x00004F00U, 0x00003900U, 0x00003D00U, 0x00004C00U, 0x00003F00U, 0x00004800U, 0x00005200U, 0x00004500U, 0x00005300U, 0x00003C00U, 0x00005600U, 0x00004300U, 0x00004200U, 0x00003200U, 0x00002F00U, 0x00003400U, 0x00003600U, 0x00004D00U, 0x00004600U, 0x00004100U, 0x00005100U, 0x00004E00U, 0x00004700U, 0x00003B00U, 0x00004B00U, 0x00004900U}
};


void fn_1_1358BC(s16 x, s16 y, int format, s16 index, f32 scale_x, f32 scale_y,
                 s16 unused, s16 body, s16 cockpit, s16 booster, f32 z) {
    char buf[32];
    FontDrawPacket packet;
    SelImageTable table;
    u32 image_index;

    table = lbl_1_rodata_88BC;

    if (index >= 41 || index < 0) {
        fn_1_49410();
        switch (format) {
        case 5: fn_1_495C8(0); break;
        case 9: fn_1_495C8(8); break;
        case 13: fn_1_495C8(0x10); break;
        case 6: fn_1_495C8(1); break;
        case 10: fn_1_495C8(9); break;
        case 14: fn_1_495C8(0x11); break;
        case 7: fn_1_495C8(2); break;
        case 11: fn_1_495C8(0xa); break;
        case 15: fn_1_495C8(0x12); break;
        }
        fn_1_494DC(0x23);
        fn_1_496FC(x, y);
        fn_1_4954C(z);
        fn_1_4955C(scale_x, scale_y);
        fn_1_4962C();
        {
            fn_1_4CF3C(168.0f * scale_x, "%s\n",
                       fn_1_14FEAC(body, cockpit, booster, buf, 0));
        }
    } else {
        packet = *(FontDrawPacket *)&lbl_1_rodata_26F8;
        if (index < 0) {
            image_index = 0;
        } else {
            image_index = ((u32)index > 40) ? 40 : index;
        }
        packet.image = table.image[image_index];
        packet.x = x;
        packet.y = y;
        packet.z = z;
        packet.scale_x = packet.scale_x * scale_x;
        packet.scale_y = packet.scale_y * scale_y;
        packet.flags = format;
        fn_1_4F734(&packet);
    }
}

void fn_1_135B80(f32 scale, f32 arg7, f32 arg8, s16 x, s16 y, u32 mode, s16 index,
                 u32 unused, s16 body, s16 cockpit, s16 booster) {
    char buf1[0x20];
    char buf2[0x40];
    char* str;

    fn_1_49410();
    switch (mode) {
    case 5:
        fn_1_495C8(0);
        break;
    case 9:
        fn_1_495C8(8);
        break;
    case 13:
        fn_1_495C8(0x10);
        break;
    case 6:
        fn_1_495C8(1);
        break;
    case 10:
        fn_1_495C8(9);
        break;
    case 14:
        fn_1_495C8(0x11);
        break;
    case 7:
        fn_1_495C8(2);
        break;
    case 11:
        fn_1_495C8(0xa);
        break;
    case 15:
        fn_1_495C8(0x12);
        break;
    }
    fn_1_494DC(0x1c);
    fn_1_496FC(x, y);
    fn_1_4954C(arg8);
    fn_1_4955C(scale, arg7);
    fn_1_4962C();

    if (index >= 0x29 || index < 0) {
        fn_1_4CF3C((168.0f * scale), "%s\n", (str = fn_1_14FEAC(body, cockpit, booster, buf1, 0)));
    } else {
        fn_1_4CF3C((168.0f * scale), "%s\n", (str = fn_1_7F49C(index, 0, buf2)));
    }
}

static const SelImageTable lbl_1_rodata_8964 = {
    {0x00004A00U, 0x00005400U, 0x00003800U, 0x00003E00U, 0x00003700U, 0x00005500U, 0x00003000U, 0x00003500U, 0x00003A00U, 0x00004000U, 0x00004400U, 0x00005000U, 0x00003300U, 0x00002E00U, 0x00003100U, 0x00004F00U, 0x00003900U, 0x00003D00U, 0x00004C00U, 0x00003F00U, 0x00004800U, 0x00005200U, 0x00004500U, 0x00005300U, 0x00003C00U, 0x00005600U, 0x00004300U, 0x00004200U, 0x00003200U, 0x00002F00U, 0x00003400U, 0x00003600U, 0x00004D00U, 0x00004600U, 0x00004100U, 0x00005100U, 0x00004E00U, 0x00004700U, 0x00003B00U, 0x00004B00U, 0x00004900U}
};

void fn_1_135D7C(s16 x, s16 y, u32 format, s16 index, f32 scale_x, f32 scale_y,
                 s16 language, s16 slot, int arg6, f32 z) {
    SelMachineEntry* entry;
    u8* base;
    char name[32];
    FontDrawPacket packet;
    SelImageTable images;
    s32 i;

    images = lbl_1_rodata_8964;

    if (index < 0) return;
    if (arg6 != 0) return;

    if (index >= 0x29) {
        base = fn_1_12F118();
        if (base == fn_1_36AD0()) {
            entry = (SelMachineEntry*)base + slot;
        } else {
            entry = (SelMachineEntry*)base + (index - 0x29);
        }
        if (!(entry->flags & 0x40000000)) {
            index = entry->image_index;
            packet = *(FontDrawPacket *)&lbl_1_rodata_26F8;
            i = index < 0 ? 0 : ((u32)index > 40 ? 40 : index);
            packet.image = images.image[i];
            packet.x = x;
            packet.y = y;
            packet.z = z;
            packet.scale_x *= scale_x;
            packet.scale_y *= scale_y;
            packet.flags = format;
            fn_1_4F734(&packet);
        } else {
            fn_1_49410();
            switch (format) {
            case 5: fn_1_495C8(0); break;
            case 9: fn_1_495C8(8); break;
            case 13: fn_1_495C8(0x10); break;
            case 6: fn_1_495C8(1); break;
            case 10: fn_1_495C8(9); break;
            case 14: fn_1_495C8(0x11); break;
            case 7: fn_1_495C8(2); break;
            case 11: fn_1_495C8(0xA); break;
            case 15: fn_1_495C8(0x12); break;
            }
            fn_1_494DC(0x23);
            fn_1_496FC(x, y);
            fn_1_4954C(z);
            fn_1_4955C(scale_x, scale_y);
            fn_1_4962C();
            {
                fn_1_4CF3C(168.0f * scale_x, "%s\n",
                           fn_1_14FEAC(entry->body, entry->cockpit, entry->booster, name, language));
            }
        }
    } else {
        packet = *(FontDrawPacket *)&lbl_1_rodata_26F8;
        i = index < 0 ? 0 : ((u32)index > 40 ? 40 : index);
        packet.image = images.image[i];
        packet.x = x;
        packet.y = y;
        packet.z = z;
        packet.scale_x *= scale_x;
        packet.scale_y *= scale_y;
        packet.flags = format;
        fn_1_4F734(&packet);
    }
}

static const GXColor lbl_1_rodata_8A08 = {0xB7, 0xCE, 0xEA, 0xFF};

void fn_1_136174(s16 x, s16 y, f32 scale_x, f32 scale_y, s32 type, s16 glyph, s16 id, s16 slot, s32 unknown) {
    char buf[32];
    SelMachineEntry *base;
    SelMachineEntry *entry;

#if VERSION == VERSION_PAL
    /* PAL shows the name in Japanese alone */
    if (id != 5) {
        return;
    }
#else
    if (id == 0) {
        return;
    }
#endif
    if (glyph < 0) {
        return;
    }
    fn_1_49410();
    fn_1_496FC(x, y);
    fn_1_4955C(scale_x, scale_y);
    {
        GXColor color = lbl_1_rodata_8A08;

        fn_1_49514(&color);
    }
    fn_1_49738(fn_1_5233C);
    fn_1_49748(1.0f);
    fn_1_4954C(50.0f);
    fn_1_495C8(type);
    if (unknown) {
        fn_1_4CF3C(122.0f, "\077\077\077\077\077\n");
        return;
    }
    if (glyph >= 0x29) {
        base = (SelMachineEntry *)fn_1_12F118();
        if (base == (SelMachineEntry *)fn_1_36AD0()) {
            entry = &base[slot];
        } else {
            entry = &base[glyph - 0x29];
        }
        if (!(entry->flags & 0x40000000)) {
            fn_1_4CF3C(122.0f, "%s\n", fn_1_7F49C(entry->image_index, id, buf));
            return;
        }
        fn_1_496FC(x, y);
        fn_1_4962C();
        fn_1_4CF3C(122.0f, "%s\n", fn_1_14FEAC(entry->body, entry->cockpit, entry->booster, buf, id));
        return;
    }
    fn_1_4CF3C(122.0f, "%s\n", fn_1_7F49C(glyph, id, buf));
}

struct fn_1_1363F0_Copy88 { u32 a[22]; };

static const GXColor lbl_1_rodata_8A0C = {0xF0, 0xF2, 0x00, 0xFF};

void fn_1_1363F0(s16 arg0, s32 arg1, s32 arg2) {
    struct fn_1_1363F0_Copy88 packet;
    f32 metrics[4];
    GXColor color;
    GXColor color2;
    s16 value;
    s16 index;
    u8 *base;
    u8 *record;
    s16 i;
    packet = *(struct fn_1_1363F0_Copy88 *)lbl_1_rodata_26F8;
    packet.a[0] = 0x9A24;
    *(f32 *)&packet.a[1] = 209.0f;
    *(f32 *)&packet.a[2] = 399.0f;
    fn_1_4F734((FontDrawPacket *)&packet);
    packet = *(struct fn_1_1363F0_Copy88 *)lbl_1_rodata_26F8;
    packet.a[0] = 0x9A25;
    *(f32 *)&packet.a[1] = 313.0f;
    *(f32 *)&packet.a[2] = 399.0f;
    fn_1_4F734((FontDrawPacket *)&packet);
    fn_1_49410();
    fn_1_494DC(0x22);
    fn_1_496FC(265.0f, 399.0f);
    index = lbl_1_bss_8B3A0.unk_C[(s16)lbl_1_bss_8B3A0.unk_9E].unk_2;
    if (index >= 41) {
        base = fn_1_12F118();
        if (base == fn_1_36AD0()) {
            s32 stride = 0x81C0;
            s32 slot = arg0;
            record = base + slot * stride;
        } else {
            record = base + (index - 41) * 0x81C0;
        }
        if (*(u32 *)record & 0x40000000) {
            value = 0;
            for (i = 0; (u32)i < 3; i++) {
                fn_1_14E9E4(record[0x81A4 + i * 8], metrics);
                value = value + metrics[1];
            }
        } else {
            value = lbl_1_data_28060.entries[record[0x81A0]].unk_4;
        }
    } else {
        value = lbl_1_data_28060.entries[index].unk_4;
    }
    color = lbl_1_rodata_8A0C;
    fn_1_4966C(-5.0f, 0.0f);
    color2 = color;
    fn_1_49514(&color2);
    if (arg1) {
        fn_1_49410();
        fn_1_4955C(0.55f, 0.7f);
        fn_1_4966C(-2.0f, 0.0f);
        fn_1_4954C(5.0e1f);
        fn_1_4AE0C("\077\077\077\077");
    } else {
        fn_1_4AE0C("%4d", value);
    }
    if (arg2) {
        fn_1_136714(0.1f, 11.0f, 1.0f, value, 0x8F, 0x197, 9, 0);
    }
}

void fn_1_136714(f32 arg0, f32 arg1, f32 arg2, s32 arg3, s32 arg4, s32 arg5,
                 s32 arg6, FontVertexCallback arg7) {
    f32 value;
    char buffer[64];

    fn_1_49410();
    fn_1_495FC();
    fn_1_495B0(-2147483647 - 1);
    fn_1_4965C(2);
    fn_1_495C8((s8)arg6);
    fn_1_496FC(arg4, arg5);
    fn_1_4954C(arg0);
    value = arg1 / 24.0f;
    fn_1_4955C(value, value);
    if (arg7 != 0) {
        fn_1_49738(arg7);
    }
    fn_1_495A0(arg2);
    switch (lbl_801A66B4) {
    case 5:
        break;
    case 0:
    default:
        fn_1_49590(0.5f);
        fn_1_4955C(0.9f * arg1 / 24.0f, value);
        break;
    }
    fn_1_4AE0C(fn_1_13F72C(arg3, lbl_801A66B4, buffer));
}

#if VERSION == VERSION_PAL
/* fn_1_136714 with the text kept to a width (PAL only) */
void fn_1_136E04(f32 arg0, f32 arg1, f32 width, f32 arg2, s32 arg3, s32 arg4, s32 arg5,
                 s32 arg6, FontVertexCallback arg7) {
    f32 value;
    char buffer[64];

    fn_1_49410();
    fn_1_495FC();
    fn_1_495B0(-2147483647 - 1);
    fn_1_4965C(2);
    fn_1_495C8((s8)arg6);
    fn_1_496FC(arg4, arg5);
    fn_1_4954C(arg0);
    value = arg1 / 24.0f;
    fn_1_4955C(value, value);
    if (arg7 != 0) {
        fn_1_49738(arg7);
    }
    fn_1_495A0(arg2);
    switch (lbl_801A66B4) {
    case 5:
        break;
    case 0:
    default:
        fn_1_49590(0.5f);
        fn_1_4955C(0.9f * arg1 / 24.0f, value);
        break;
    }
    fn_1_4CF3C(width, fn_1_13F72C(arg3, lbl_801A66B4, buffer));
}
#endif

static const GXColor lbl_1_rodata_8A34 = {0xF0, 0xF2, 0x00, 0xFF};

void fn_1_1368A0(s32 arg0, s16 arg1, s32 arg2, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4) {
    FontDrawPacket loc_14;
    GXColor sp10;
    GXColor spC;
    u8 loc_8[4];
    f32 temp_f29;
    f32 temp_f31;

    sp10 = lbl_1_rodata_8A34;
    fn_1_137288(arg0, (((u8 *)(&loc_8) + 2)), (((u8 *)(&loc_8) + 1)), &loc_8, arg1);
    loc_14 = *(const FontDrawPacket *)(&lbl_1_rodata_26F8);
    loc_14.x = farg0;
    loc_14.image = 0x9A20;
    loc_14.y = farg1;
    loc_14.z = 6.0f;
    loc_14.scale_x *= farg3;
    loc_14.scale_y *= farg4;
    fn_1_4F734((FontDrawPacket *)(&loc_14));
    if (arg2 != 0) {
        fn_1_49410();
        fn_1_4955C(((0.7f) * farg3), ((0.7f) * farg4));
        fn_1_4954C(5.0e1f);
        fn_1_49738(fn_1_5233C);
        fn_1_49748(1.0f);
        spC = sp10;
        fn_1_49514(&spC);
        temp_f29 = farg0 + farg2 * farg3;
        fn_1_496FC(temp_f29, farg1 + farg4);
        fn_1_4AE0C("\077");
        fn_1_496FC(temp_f29, farg1 + 21.0f * farg4);
        fn_1_4AE0C("\077");
        fn_1_496FC(temp_f29, farg1 + 41.0f * farg4);
        fn_1_4AE0C("\077");
        return;
    }
    fn_1_51564((0U), (0U), (0x10U), (0x10U), (3U), (2U));
    loc_14 = *(const FontDrawPacket *)(&lbl_1_rodata_26F8);
    temp_f31 = farg0 + farg2 * farg3;
    loc_14.x = temp_f31;
    loc_14.image = 0x9A21;
    loc_14.y = farg1 + 2.0f * farg4;
    loc_14.z = 6.0f;
    loc_14.scale_x *= farg3;
    loc_14.scale_y *= farg4;
    loc_14.color = sp10;
    fn_1_5158C(&loc_14, 0x9A21, loc_8[2] % 3, loc_8[2] / 3);
    fn_1_4F734((FontDrawPacket *)(&loc_14));
    loc_14 = *(const FontDrawPacket *)(&lbl_1_rodata_26F8);
    loc_14.x = temp_f31;
    loc_14.image = 0x9A21;
    loc_14.y = farg1 + 22.0f * farg4;
    loc_14.z = 6.0f;
    loc_14.scale_x *= farg3;
    loc_14.scale_y *= farg4;
    loc_14.color = sp10;
    fn_1_5158C(&loc_14, 0x9A21, loc_8[1] % 3, loc_8[1] / 3);
    fn_1_4F734((FontDrawPacket *)(&loc_14));
    loc_14 = *(const FontDrawPacket *)(&lbl_1_rodata_26F8);
    loc_14.x = temp_f31;
    loc_14.image = 0x9A21;
    loc_14.y = farg1 + 42.0f * farg4;
    loc_14.z = 6.0f;
    loc_14.scale_x *= farg3;
    loc_14.scale_y *= farg4;
    loc_14.color = sp10;
    fn_1_5158C(&loc_14, 0x9A21, loc_8[0] % 3, loc_8[0] / 3);
    fn_1_4F734((FontDrawPacket *)(&loc_14));
}


void fn_1_136CC4(u32 arg0, u32 arg1, s16 arg2, s16 arg3) {
    FontDrawPacket loc_10;
    GXColor color = {0xF0, 0xF2, 0x00, 0xFF};
    u8 loc_A;
    u8 loc_9;
    u8 loc_8;
    fn_1_137288(arg2, &loc_A, &loc_9, &loc_8, arg3);
    fn_1_51564(0, 0, 64, 20, 1, 3);
    loc_10 = *(FontDrawPacket *)&lbl_1_rodata_26F8;
    loc_10.image = 0x9A20;
    loc_10.x = (s32)(arg0 + 2);
    loc_10.y = (s32)arg1;
    loc_10.z = 6.0f;
    loc_10.scale_x *= 0.8f;
    loc_10.scale_y *= 0.8f;
    loc_10.flags = 9;
    fn_1_5158C(&loc_10, 0x9A20, 0, 0);
    fn_1_4F734(&loc_10);
    loc_10 = *(FontDrawPacket *)&lbl_1_rodata_26F8;
    loc_10.image = 0x9A20;
    loc_10.x = (s32)(arg0 + 91);
    loc_10.y = (s32)arg1;
    loc_10.z = 6.0f;
    loc_10.scale_x *= 0.8f;
    loc_10.scale_y *= 0.8f;
    loc_10.flags = 9;
    fn_1_5158C(&loc_10, 0x9A20, 0, 1);
    fn_1_4F734(&loc_10);
    loc_10 = *(FontDrawPacket *)&lbl_1_rodata_26F8;
    loc_10.image = 0x9A20;
    loc_10.x = (s32)(arg0 + 179);
    loc_10.y = (s32)arg1;
    loc_10.z = 6.0f;
    loc_10.scale_x *= 0.8f;
    loc_10.scale_y *= 0.8f;
    loc_10.flags = 9;
    fn_1_5158C(&loc_10, 0x9A20, 0, 2);
    fn_1_4F734(&loc_10);
    fn_1_51564(0, 0, 16, 16, 3, 2);
    loc_10 = *(FontDrawPacket *)&lbl_1_rodata_26F8;
    loc_10.image = 0x9A21;
    loc_10.x = (s32)(arg0 + 74);
    loc_10.y = (s32)arg1;
    loc_10.z = 6.0f;
    loc_10.scale_x *= 0.8f;
    loc_10.scale_y *= 0.8f;
    loc_10.flags = 10;
    loc_10.color = color;
    fn_1_5158C(&loc_10, 0x9A21, (loc_A % 3), (loc_A / 3));
    fn_1_4F734(&loc_10);
    loc_10 = *(FontDrawPacket *)&lbl_1_rodata_26F8;
    loc_10.image = 0x9A21;
    loc_10.x = (s32)(arg0 + 162);
    loc_10.y = (s32)arg1;
    loc_10.z = 6.0f;
    loc_10.scale_x *= 0.8f;
    loc_10.scale_y *= 0.8f;
    loc_10.flags = 10;
    loc_10.color = color;
    fn_1_5158C(&loc_10, 0x9A21, (loc_9 % 3), (loc_9 / 3));
    fn_1_4F734(&loc_10);
    loc_10 = *(FontDrawPacket *)&lbl_1_rodata_26F8;
    loc_10.image = 0x9A21;
    loc_10.x = (s32)(arg0 + 250);
    loc_10.y = (s32)arg1;
    loc_10.z = 6.0f;
    loc_10.scale_x *= 0.8f;
    loc_10.scale_y *= 0.8f;
    loc_10.flags = 10;
    loc_10.color = color;
    fn_1_5158C(&loc_10, 0x9A21, (loc_8 % 3), (loc_8 / 3));
    fn_1_4F734(&loc_10);
}

// Selects the display data source and emits either its configured value or the fallback value.
/* LOST CODE (docs/LOST_CODE.md): the code that first used these three literals is gone; only their position
 * between fn_1_136CC4 and fn_1_137288 shows that it existed.
 * WARNING: compiler-diff device, not original code. Retail
 * creates these three literals here, between fn_1_136CC4 and fn_1_137288, but no code in .text loads
 * them from this position. The link strips this function (strip_allow.txt). */
static void sel_static_disp_stripped_scales(f32 *out) {
    out[0] = 0.87f;
    out[1] = 9.0f;
    out[2] = 0.65f;
}

void fn_1_137288(int index, void* value0, void* value1, void* value2, s16 selector) {
    void* entry;

    if ((s16)index >= 0x29) {
        entry = fn_1_12F118();
        if (entry == fn_1_36AD0()) {
            entry = (char*)entry + selector * 0x81c0;
        } else {
            entry = (char*)entry + ((s16)index - 0x29) * 0x81c0;
        }

        if (*(u32*)entry & 0x40000000) {
            fn_1_1373B0(index, (u8*)value0, (u8*)value1, (u8*)value2, selector);
        } else {
            fn_1_137364(*(u8*)((char*)entry + 0x81a0), (u8*)value0, (u8*)value1, (u8*)value2, selector);
        }
    } else {
        fn_1_137364(index, (u8*)value0, (u8*)value1, (u8*)value2, selector);
    }
}

// The table path takes the same selector as the custom path, but does not use it.
// Writes the indexed three-byte value, or the fallback value when the index is out of range.
void fn_1_137364(int index, u8* arg1, u8* arg2, u8* arg3, s16 selector) {
    s16 arg0 = index;

    if (arg0 < 0x29) {
        u32* values = (u32*)&lbl_1_data_416B8;

        *arg1 = values[arg0 * 3];
        *arg2 = values[arg0 * 3 + 1];
        *arg3 = values[arg0 * 3 + 2];
    } else {
        *arg2 = 2;
        *arg1 = 2;
        *arg3 = 2;
    }
}

void fn_1_1373B0(s32 arg0, u8* arg1, u8* arg2, u8* arg3, s16 arg4) {
    u8 *base;
    s16 i;
    int level;
    struct {
        u8 unk[8];
        s16 value;
    } info;

    base = fn_1_12F118();
    if (base == fn_1_36AD0()) {
        base += arg4 * 0x81c0;
    } else {
        base += ((s16)arg0 - 0x29) * 0x81c0;
    }

    for (i = 0; i < 3u; i++) {
        fn_1_14E9E4(base[0x81a4 + i * 8], &info);
        switch (info.value) {
        case 0: level = 1; break;
        case 1: level = 1; break;
        case 2: level = 2; break;
        case 3: level = 2; break;
        case 4: level = 3; break;
        case 5: level = 3; break;
        case 6: level = 4; break;
        case 7: level = 4; break;
        case 8: level = 5; break;
        case 9: level = 5; break;
        }
        switch (i) {
        case 0: *arg1 = level; break;
        case 1: *arg3 = level; break;
        case 2: *arg2 = level; break;
        }
    }
}

void fn_1_13750C(s32 x, s32 y, s32 machine, s32 slot) {
    fn_1_1375C0(0, x, y, machine, slot);
}

void fn_1_137548(s32 x, s32 y, s32 machine, s32 slot) {
    fn_1_1375C0(1, x, y, machine, slot);
}

void fn_1_137584(s32 x, s32 y, s32 machine, s32 slot) {
    fn_1_1375C0(2, x, y, machine, slot);
}

typedef struct {
    u32 id;
    f32 y, bgX, bgY, w, h, x, barY, barH, leftX, rightX, textX, textY;
} PanelConfig;
typedef struct { PanelConfig a[3]; } PanelConfigs;
typedef struct {
    u32 id;
    f32 x, y, z, sx, sy;
    u32 a[5];
    f32 alpha;
    u32 flags;
    u32 b[7];
    void (*callback)(void *, void *);
    f32 user;
} PanelPacket;
typedef struct { s32 a[6]; } PanelWidths;

static const u8 lbl_1_rodata_8A5C[156] = {
    0x00U, 0x00U, 0x9BU, 0x03U, 0x00U, 0x00U, 0x00U, 0x00U, 0x41U, 0x80U, 0x00U, 0x00U, 0x41U, 0x40U, 0x00U, 0x00U, 0x43U, 0x76U, 0x00U, 0x00U, 0x43U, 0x0FU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x43U, 0x1FU, 0x00U, 0x00U, 0x43U, 0x13U, 0x00U, 0x00U, 0x41U, 0x70U, 0x00U, 0x00U, 0x43U, 0x75U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x9DU, 0x01U, 0x40U, 0x40U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0xC0U, 0x80U, 0x00U, 0x00U, 0x43U, 0x29U, 0x00U, 0x00U, 0x42U, 0xC4U, 0x00U, 0x00U, 0xC1U, 0x80U, 0x00U, 0x00U, 0x42U, 0xD8U, 0x00U, 0x00U, 0x42U, 0xD0U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x43U, 0x18U, 0x00U, 0x00U, 0xC0U, 0xC0U, 0x00U, 0x00U, 0xC0U, 0x40U, 0x00U, 0x00U, 0x00U, 0x00U, 0x9DU, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0xC0U, 0xE0U, 0x00U, 0x00U, 0x43U, 0x0BU, 0x00U, 0x00U, 0x42U, 0xB0U, 0x00U, 0x00U, 0xC1U, 0x80U, 0x00U, 0x00U, 0x42U, 0xBEU, 0x00U, 0x00U, 0x42U, 0xBEU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x42U, 0xF4U, 0x00U, 0x00U, 0xBFU, 0x80U, 0x00U, 0x00U, 0xC1U, 0x80U, 0x00U, 0x00U
};

static const u32 lbl_1_rodata_8AF8[6] = {
    0x00000043U, 0x00000043U, 0x00000043U, 0x00000043U, 0x00000043U, 0x0000001EU
};

static const u32 lbl_1_rodata_8B10[6] = {
    0x00000034U, 0x00000034U, 0x00000034U, 0x00000034U, 0x00000034U, 0x0000002BU
};

void fn_1_1375C0(u32 arg0, s32 arg1, s32 arg2, u32 arg3, s32 arg4) {
    PanelConfigs table = *(PanelConfigs *)lbl_1_rodata_8A5C;
    PanelPacket back;
    PanelPacket draw;
    PanelWidths left;
    PanelWidths right;
    PanelConfig *p = &table.a[arg0];
    f32 pulse;
    f32 fade;
    s32 position;
    u8 value;
    back = *(PanelPacket *)lbl_1_rodata_26F8;
    back.id = p->id;
    back.x = arg1;
    back.y = arg2 + p->y;
    back.z = 8.0f;
    fn_1_4F734((FontDrawPacket *)&back);

    back = *(PanelPacket *)lbl_1_rodata_26F8;
    back.id = 18;
    back.x = arg1 + p->bgX;
    back.y = arg2 + p->bgY;
    back.z = 6.0f;
    back.sx *= (p->w - 16.0f) / fn_1_48690(18);
    back.sy *= p->h / fn_1_486C4(back.id);
    back.alpha = 0.0f;
    back.flags = 0x4000000;
    back.user = arg4;
    back.callback = (void (*)(void *, void *))fn_1_1392E0;
    fn_1_4F734((FontDrawPacket *)&back);
    if (lbl_1_bss_8B3A0.unk_94 & 0x40000000) arg4 = 0;
    if (fn_1_139A3C((s16)arg4)) {
        pulse = 0.0f;
    } else {
        pulse = 0.4f + ((0.6f * (1.0f + lbl_8006D188((s32)((65536.0f * (lbl_801A66A0 % 60)) / 6.0e1f)))) / 2.0f);
    }
    value = (&lbl_1_bss_8B3A0.unk_9F)[arg4];
    position = (arg1 + p->x) + 16.0f * (100 - value) / 100.0f + (p->w - 2.0f) * value / 100.0f;
    draw = *(PanelPacket *)lbl_1_rodata_26F8;
    draw.id = 0x9A0B;
    draw.x = position;
    draw.y = arg2 + p->barY;
    draw.z = 5.0f;
    fade = 1.0f - (0.5f * pulse);
    draw.flags = 6;
    draw.alpha = fade;
    fn_1_4F734((FontDrawPacket *)&draw);
    if (position > 16.0f + (arg1 + p->x)) {
        draw = *(PanelPacket *)lbl_1_rodata_26F8;
        draw.id = 0x9A0C;
        draw.x = (position - 12);
        draw.y = arg2 + p->barY;
        draw.z = 5.0f;
        draw.flags = 7;
        draw.alpha = pulse;
        fn_1_4F734((FontDrawPacket *)&draw);
    }
    if (position < p->w + (arg1 + p->x) - 2.0f) {
        draw = *(PanelPacket *)lbl_1_rodata_26F8;
        draw.id = 0x9A0C;
        draw.x = (position + 12);
        draw.y = arg2 + p->barY;
        draw.z = 5.0f;
        draw.flags = 0x80005;
        draw.alpha = pulse;
        fn_1_4F734((FontDrawPacket *)&draw);
    }
    draw = *(PanelPacket *)lbl_1_rodata_26F8;
    draw.id = 0x9A0D;
    draw.x = position;
    draw.y = arg2 + p->barY;
    draw.z = 5.5f;
    draw.sy = p->barH / fn_1_486C4(draw.id);
    draw.flags = 14;
    draw.alpha = fade;
    fn_1_4F734((FontDrawPacket *)&draw);
    left = *(PanelWidths *)lbl_1_rodata_8AF8;
    right = *(PanelWidths *)lbl_1_rodata_8B10;
    draw = *(PanelPacket *)lbl_1_rodata_26F8;
    draw.id = 0x9A23;
    fn_1_51678((FontDrawPacket *)&draw, 0x9A23, 0, 0, left.a[lbl_801A66B4], 20);
    draw.x = arg1 + p->leftX;
    draw.y = arg2 + p->barY;
    draw.z = 7.0f;
    draw.flags = 5;
    if (position < 16.0f + (arg1 + p->x) + left.a[lbl_801A66B4]) draw.alpha = 0.4f;
    fn_1_4F734((FontDrawPacket *)&draw);
    draw = *(PanelPacket *)lbl_1_rodata_26F8;
    draw.id = 0x9A23;
    fn_1_51678((FontDrawPacket *)&draw, 0x9A23, (72 - right.a[lbl_801A66B4]), 20, right.a[lbl_801A66B4], 20);
    draw.x = arg1 + p->rightX;
    draw.y = arg2 + p->barY;
    draw.z = 7.0f;
    draw.flags = 7;
    if (position > p->w + (arg1 + p->x) - 16.0f - right.a[lbl_801A66B4]) draw.alpha = 0.4f;
    fn_1_4F734((FontDrawPacket *)&draw);
    if ((s32)arg0 != 0) {
        fn_1_49410();
        fn_1_494DC(4);
        fn_1_4966C(-4.0f, 0.0f);
        fn_1_496FC(arg1 + p->textX, arg2 + p->textY);
        fn_1_4A0D8((char *)lbl_1_data_41AF8);
    }
}

void fn_1_1380F0(void* arg0) {
    fn_1_138144( (s32)(void*)(arg0), lbl_1_bss_8B3A0.unk_94 & 0x40000000);
}

void fn_1_138120(void* arg0) {
    fn_1_138144( (s32)(void*)(arg0), 0);
}

/* the sizes of the bar: PAL has its own */
#if VERSION == VERSION_PAL
#define BAR_LEFT 308.0f
#define BAR_HEIGHT 18.0f
#define BAR_END_WIDTH 2.0e1f
#else
#define BAR_LEFT 312.0f
#define BAR_HEIGHT 16.0f
#define BAR_END_WIDTH 16.0f
#endif


static const GXColor lbl_1_rodata_8B44 = {0x00, 0x00, 0x00, 0xFF};

static const GXColor lbl_1_rodata_8B48 = {0x00, 0x00, 0x00, 0xFF};

static const GXColor lbl_1_rodata_8B4C = {0x00, 0x00, 0x00, 0xFF};

static const GXColor lbl_1_rodata_8B50 = {0x00, 0x00, 0x00, 0xFF};

static const GXColor lbl_1_rodata_8B54 = {0x00, 0x00, 0x00, 0xFF};

void fn_1_138144(s32 arg0, s32 arg1) {
    FontPkt p;
    s32 v0;
    f32 f31;
    f32 f30;
    f32 left = BAR_LEFT;
    f32 top = 27.0f;
    f32 height = BAR_HEIGHT;

    v0 = (fn_1_A5DC4() != 0 ? 747.0f : 6.4e2f);
    fn_1_49410();
    fn_1_4954C(1.1e2f);
#if VERSION == VERSION_PAL
    fn_1_4955C(0.8333333f, 0.75f);
#else
    fn_1_4955C(0.6666667f, 0.6666667f);
#endif
    fn_1_49768(1);
    fn_1_49778(left, top, (s16)v0 - left, height);
    if ((s32)lbl_801A66B4 != 5) {
        fn_1_49590(0.5f);
        fn_1_495B0(0x80000000);
    }
    f31 = fn_1_4B068( (const char *)(s32)(arg0));
#if VERSION == VERSION_PAL
    f31 += 1.0e2f;
#else
    if ((s32)lbl_801A66B4 != 5 && f31 > 2.0e2f) {
        fn_1_4955C(0.53333336f, 0.6666667f);
        f31 = fn_1_4B068( (const char *)(s32)(arg0));
    }
    f31 += 8.0e1f;
#endif
    f30 = (lbl_801A66A0 % (s32)f31);
    if (fn_1_A5DC4() != 0) {
        fn_1_496FC((328.0f + (4.0f * f31)) - f30, 27.0f);
        fn_1_4A0D8((const char *)arg0);
        fn_1_496FC((328.0f + (3.0f * f31)) - f30, 27.0f);
        fn_1_4A0D8((const char *)arg0);
    }
    fn_1_496FC((328.0f + (2.0f * f31)) - f30, 27.0f);
    fn_1_4A0D8((const char *)arg0);
    fn_1_496FC((328.0f + f31) - f30, 27.0f);
    fn_1_4A0D8((const char *)arg0);
    fn_1_496FC(328.0f - f30, 27.0f);
    fn_1_4A0D8((const char *)arg0);
    fn_1_496FC((328.0f - f31) - f30, 27.0f);
    fn_1_4A0D8((const char *)arg0);
    fn_1_49768(0);
    if (fn_1_A5DC4() != 0) {
        p = (*((const FontPkt *)&lbl_1_rodata_26F8));
        p.type = 5;
        p.x = 3.2e2f;
        p.y = 27.0f;
        *(GXColor *)&p.color = lbl_1_rodata_8B44;
        p.sx = p.sx * (BAR_END_WIDTH / fn_1_48690(5));
        p.sy = p.sy * (BAR_HEIGHT / fn_1_486C4(p.type));
        p.z = 9.0e1f;
        p.flags = 0x80000;
        fn_1_4F734( (FontDrawPacket*)(FontPkt *)(&p));
        p.x = 715.0f;
        p.flags = 0;
        fn_1_4F734( (FontDrawPacket*)(FontPkt *)(&p));

        p = (*((const FontPkt *)&lbl_1_rodata_26F8));
        p.type = 18;
        p.x = (s16)v0;
        p.y = 27.0f;
        p.z = 9.0e1f;
        *(GXColor *)&p.color = lbl_1_rodata_8B48;
        p.sx = p.sx * (16.0f / fn_1_486C4(18));
        p.sy = p.sy * (BAR_HEIGHT / fn_1_486C4(p.type));
        p.flags = 7;
        fn_1_4F734( (FontDrawPacket*)(FontPkt *)(&p));

        p = (*((const FontPkt *)&lbl_1_rodata_26F8));
        p.type = 18;
        p.x = -106.0f;
        p.y = 27.0f;
        p.z = 9.0e1f;
        *(GXColor *)&p.color = lbl_1_rodata_8B4C;
        p.sx = p.sx * (1.2e2f / fn_1_486C4(18));
        p.sy = p.sy * (BAR_HEIGHT / fn_1_486C4(p.type));
        fn_1_4F734( (FontDrawPacket*)(FontPkt *)(&p));
    } else {
        p = (*((const FontPkt *)&lbl_1_rodata_26F8));
        p.type = 5;
        p.x = 3.2e2f;
        p.y = 27.0f;
        *(GXColor *)&p.color = lbl_1_rodata_8B50;
        p.sx = p.sx * (BAR_END_WIDTH / fn_1_48690(5));
        p.sy = p.sy * (BAR_HEIGHT / fn_1_486C4(p.type));
        p.z = 9.0e1f;
        p.flags = 0x80000;
        fn_1_4F734( (FontDrawPacket*)(FontPkt *)(&p));
        p.x = (arg1 != 0 ? 520 : 616);
        p.flags = 0;
        fn_1_4F734( (FontDrawPacket*)(FontPkt *)(&p));

        p = (*((const FontPkt *)&lbl_1_rodata_26F8));
        p.type = 18;
        p.x = 6.4e2f;
        p.y = 27.0f;
        p.z = 9.0e1f;
        *(GXColor *)&p.color = lbl_1_rodata_8B54;
        if (lbl_1_bss_8B3A0.unk_94 & 0x40000000) {
            p.sx = p.sx * (16.0f / fn_1_486C4(18));
        }
        p.sy = p.sy * (BAR_HEIGHT / fn_1_486C4(p.type));
        p.flags = 7;
        fn_1_4F734( (FontDrawPacket*)(FontPkt *)(&p));
    }
}

/* An image id for this version: Japan lacks one image of these groups, so the later ids are one lower. */
#define SEL_IMAGE(id) VERSION_SELECT(id, id, (id) - 1)
/* An offset into this file's .data from its button names on: the text before them differs in size. */
#define SEL_TEXT(offset) ((offset) + VERSION_SELECT(0, 0x578, -0x90))


void fn_1_138A04(s32 x, s32 y, s32 idx) {
    const char *data;
    s32 py;
    s16 kind;
    u8 color;
    s16 w;
    FontDrawPacket pkt;

    data = (const char *)&lbl_1_data_40F58;
    kind = lbl_1_bss_8B3A0.unk_C[idx].unk_2;
    color = fn_1_141F94(idx);

    pkt = *(const FontDrawPacket *)&lbl_1_rodata_26F8;
    pkt.image = SEL_IMAGE(0x9D0C);
    w = fn_1_486C4(SEL_IMAGE(0x9D0C));
    fn_1_51678(&pkt, pkt.image, 0, 0, 285, w);
    pkt.x = x;
    pkt.y = y;
    pkt.z = 1.0e2f;
    fn_1_4F734(&pkt);

    fn_1_51564(0, 0, 24, 20, 2, 2);
    pkt = *(const FontDrawPacket *)&lbl_1_rodata_26F8;
    pkt.image = SEL_IMAGE(0x9D0B);
    pkt.x = x + 18;
    pkt.y = y + 18;
    pkt.z = 80.0f;
    pkt.flags = 10;
    fn_1_5158C(&pkt, pkt.image, (color % 2), (color / 2));
    fn_1_4F734(&pkt);

    pkt = *(const FontDrawPacket *)&lbl_1_rodata_26F8;
    pkt.image = 0x9D08;
    pkt.x = x + 7;
    pkt.y = y + 33;
    pkt.z = 8.0e1f;
    fn_1_4F734(&pkt);

    {
        f32 scale = 0.87f;
        fn_1_135D7C(x + 36, y + 18, 9, kind, scale, scale, 0, idx, 0, 6.0f);
    }
    fn_1_136CC4(x + 16, y + 42, kind, idx);
    fn_1_13A848(x + 467, y + 129, 1, kind, 0, 0.6f, 0.64f);
    fn_1_13A994(x + 467, y + 148, 0.6f, 0.6f, 1, kind, lbl_801A66B4, 0);

    fn_1_49410();
    fn_1_495C8(10);
    fn_1_494DC(4);
    fn_1_4966C(-4.0f, 0.0f);
    fn_1_4954C(1.0f);
    fn_1_496FC(613.0f, py = color * 201 + 242);
    fn_1_4A0D8(data + SEL_TEXT(0xBA8));
    fn_1_49410();
    fn_1_495C8(10);
    fn_1_4954C(1.0f);
    fn_1_4955C(0.75f, 0.75f);
    fn_1_496FC(519.0f, py);
    fn_1_4A0D8(data + SEL_TEXT(0xBB8));
    fn_1_4954C(1.0f);
    fn_1_496FC(591.0f, py);
    fn_1_4A0D8(data + SEL_TEXT(0xBC0));
}


void fn_1_138E44(s32 x, s32 y, s32 idx) {
    const char *data = (const char *)&lbl_1_data_40F58;
    u8 t;
    s32 tx;
    s32 col;
    s32 tc;
    s32 row;
    s32 ty;
    s16 v;
    FontDrawPacket p;

    v = lbl_1_bss_8B3A0.unk_C[idx].unk_2;
    t = fn_1_141F94(idx);

    p = *(const FontDrawPacket *)&lbl_1_rodata_26F8;
    tc = t;
    p.image = SEL_IMAGE(0x9D0C);
    p.x = x;
    p.y = y;
    p.z = 100 - tc;
    fn_1_4F734(&p);
    fn_1_51564(0, 0, 24, 20, 2, 2);

    p = *(const FontDrawPacket *)&lbl_1_rodata_26F8;
    p.image = SEL_IMAGE(0x9D0B);
    p.x = x + 18;
    p.y = y + 18;
    p.z = 8.0e1f;
    p.flags = 10;
    col = tc % 2;
    row = t / 2;
    fn_1_5158C(&p, SEL_IMAGE(0x9D0B), col, row);
    fn_1_4F734(&p);

    p = *(const FontDrawPacket *)&lbl_1_rodata_26F8;
    p.image = 0x9D08;
    p.x = x + 7;
    p.y = y + 33;
    p.z = 8.0e1f;
    fn_1_4F734(&p);

    fn_1_135D7C(x + 36, y + 18, 9, v, 0.87f, 0.87f, 0, idx, 0, 6.0f);
    fn_1_136CC4(x + 16, y + 42, v, idx);

    fn_1_49410();
    fn_1_495C8(10);
    fn_1_494DC(4);
    fn_1_4966C(-4.0f, 0.0f);
    fn_1_4954C(1.0e1f);
    tx = col * 301;
    fn_1_496FC(tx + 312, ty = row * 201 + 242);
    fn_1_4A0D8(data + SEL_TEXT(0xBA8));

    fn_1_49410();
    fn_1_495C8(10);
    fn_1_4954C(1.0f);
    fn_1_4955C(0.75f, 0.75f);
    fn_1_496FC(tx + 218, ty);
    fn_1_4A0D8(data + SEL_TEXT(0xBB8));
    fn_1_4954C(1.0f);
    fn_1_496FC(tx + 290, ty);
    fn_1_4A0D8(data + SEL_TEXT(0xBC0));
}

void fn_1_13923C(u32 arg0, u32 arg1) {
    f32 v0;
    u32 v1;
    f32 v2;
    FontDrawPacket loc_8;
    /* frame */
    loc_8 = *(const FontDrawPacket *)&lbl_1_rodata_26F8;
    v0 = (s32)arg0;
    v1 = VERSION_SELECT(0x9D0A, 0x9D0A, 0x9D11);
    loc_8.image = v1;
    v2 = (s32)arg1;
    loc_8.x = v0;
    loc_8.y = v2;
    loc_8.z = 3.0e2f;
    fn_1_4F734((FontDrawPacket *)&loc_8);
}

void fn_1_1392E0(Fn1392E0Arg0 *arg0, Fn1392E0Arg1 *arg1) {
    Obj_1_bss_8B3A0 *base;
    u8 *ptr;
    s32 index;
    s32 offset;
    f32 value;

    index = arg0->unk_54;
    base = &lbl_1_bss_8B3A0;
    ptr = (u8 *)base + 0x9F;
    value = ptr[index] / 1.0e2f;
    offset = base->unk_C[index].unk_2;

    if (base->unk_94 & 0x40000000) {
        if ((u8)fn_1_D6698() == 0) {
            s8 a;
            s8 b;

            fn_1_D66F8(0, (u8 *)(&a), &b);
            offset = a;
            value = ptr[0] / 1.0e2f;
        }
    }

    fn_1_139440(value, arg1->unk_0, arg1->unk_4,
                (arg1->unk_24 - arg1->unk_0),
                (arg1->unk_28 - arg1->unk_4), offset, index);
}

#if VERSION == VERSION_JPN
extern u32 lbl_801A6410;
extern void *fn_1_4630(u32 heap, u32 size, const char *file, s32 line);
extern void fn_1_46B4(u32 arg0, u32 arg1, const char *arg2, int arg3);
#endif

void fn_1_139440(f32 value, s32 x, s32 y, s32 w, s32 h, s16 machine, s16 index) {
#if VERSION == VERSION_JPN
    s16 *xs;
    s16 *ys;
    GXColor *colors;
#else
    s16 xs[302];
    s16 ys[302];
    GXColor colors[602];
#endif
    MachineParameterRecord params;
    f32 pos;
    f32 mag;
    GXColor color;
    s32 i;
    s16 *px;
    s16 *py;
    GXColor *pc;
    s32 frame;
    s32 slot;
    s32 active;
    f32 phase;
    f32 speed;

    pos = 0.0f;
    mag = 0.0f;
    slot = index;
#if VERSION == VERSION_JPN
    /* Japan's buffers come from the heap, their sizes the counts of their elements */
    px = xs = (s16 *)fn_1_4630(lbl_801A6410, 302, lbl_1_data_419E0, 3071);
    py = ys = (s16 *)fn_1_4630(lbl_801A6410, 302, lbl_1_data_419E0, 3072);
    pc = colors = (GXColor *)fn_1_4630(lbl_801A6410, 602, lbl_1_data_419E0, 3073);
#else
    px = xs;
    py = ys;
    pc = colors;
#endif
    if (lbl_1_bss_8B3A0.unk_94 & 0x40000000) {
        slot = 0;
    }
    active = fn_1_139A3C(slot);
    if (machine < 41) {
        fn_80008BA8(&params, &lbl_1_data_28060.entries[machine], sizeof(params));
    } else if (!(((MachineEntry *)fn_1_36AD0())[index].flags & 0x40000000)) {
        fn_80008BA8(&params, &lbl_1_data_28060.entries[((MachineEntry *)fn_1_36AD0())[index].image_index], sizeof(params));
    } else {
        fn_1_14FC80(index, &params);
    }
    fn_1_22B10(&params, value);
    for (i = 0; i < 750; i++) {
        GXColor c0 = {0xEB, 0xEB, 0x14, 0xFF};
        GXColor c1 = {0x13, 0xEB, 0xEB, 0xFF};
        GXColor c2 = {0xEB, 0x14, 0x14, 0xFF};
        GXColor c3 = {0x14, 0x14, 0xEB, 0xFF};
        frame = lbl_801A66A0;
        fn_1_229EC(&params, &pos, &mag);
        speed = pos;
        if (i % 10 == 0 || i == 749) {
            phase = 1.0f + 0.5f * (i / 7.5e2f) - (frame % 220) / 2.2e2f;
            phase = phase - fpscr_trunc(phase);
            if (active != 0 && (frame - lbl_1_bss_8B3A0.unk_F0[slot] > i / 50 || (s32)lbl_1_bss_8B3A0.unk_100[slot] == 9)) {
                if (phase < 0.5f) {
                    GXColor first, second;
                    second = c3;
                    first = c2;
                    color = fn_1_539CC(&first, &second, 1.0f - 2.0f * phase);
                } else {
                    GXColor first, second;
                    second = c2;
                    first = c3;
                    color = fn_1_539CC(&first, &second, 1.0f - (2.0f * phase - 1.0f));
                }
            } else {
                if (phase < 0.5f) {
                    GXColor first, second;
                    second = c1;
                    first = c0;
                    color = fn_1_539CC(&first, &second, 1.0f - 2.0f * phase);
                } else {
                    GXColor first, second;
                    second = c0;
                    first = c1;
                    color = fn_1_539CC(&first, &second, 1.0f - (2.0f * phase - 1.0f));
                }
            }
            color.a = 0xA0;
            *px++ = x + i * w / 750;
            *py++ = y + h;
            *pc++ = color;
            *px++ = x + i * w / 750;
            *py++ = (y + h) - (f32)h * speed / 6.0f;
            *pc++ = color;
        }
    }
    fn_800728A8(1, 4, 5, 0);
    fn_1_A9868();
    fn_1_AA350(xs, ys, colors, 0x98);
    fn_1_AA538();
    fn_800724C8();
    fn_8007245C(0x2200);
    fn_80074788(0);
    fn_80074660(1);
    fn_80073678(1);
    fn_80073898(0);
    fn_80073C6C(0);
    fn_800745A4(0, 1, 4, 0x3C, 0, 0x7D);
    fn_800734A8(0, 0, 0, 0xFF);
    fn_80072AB0(0, 0, 0);
    fn_80072C24(0, 0xF, 2, 8, 4);
    fn_80072D64(0, 0, 0, 0, 1, 0);
    fn_80072CC4(0, 7, 1, 4, 2);
    fn_80072E20(0, 0, 0, 0, 1, 0);
    fn_800747D0(4, 0, 0, 0, 0, 2, 2);
    fn_80074918(1, 7, 0);
    fn_800728A8(1, 4, 5, 0);
    fn_800720B0(0);
    fn_80072864(2);
#if VERSION == VERSION_JPN
    fn_1_46B4(lbl_801A6410, (u32)xs, (const char *)lbl_1_data_419E0, 3201);
    fn_1_46B4(lbl_801A6410, (u32)ys, (const char *)lbl_1_data_419E0, 3202);
    fn_1_46B4(lbl_801A6410, (u32)colors, (const char *)lbl_1_data_419E0, 3203);
#endif
}

int fn_1_139A3C(s16 arg0) {
    s32 index = arg0;

    if (lbl_1_bss_8B3A0.unk_F0[index] == 0) {
        lbl_1_bss_8E3D0[index] = 0;
    }

    if ((s32)lbl_1_bss_8B3A0.unk_100[index] == 7 &&
        (s32)lbl_1_bss_8B3A0.unk_110[index] != 0) {
        lbl_1_bss_8E3D0[index] = 1;
    } else if ((s32)lbl_1_bss_8B3A0.unk_100[index] == 8 ||
               (s32)lbl_1_bss_8B3A0.unk_100[index] == 9) {
        if ((s32)lbl_1_bss_8B3A0.unk_110[index] == 0) {
            lbl_1_bss_8E3D0[index] = 0;
        }
    }

    return lbl_1_bss_8E3D0[index];
}


void fn_1_139AEC(Arg0Struct *arg0) {
    FontDrawPacket sp8 = *(const FontDrawPacket *)&lbl_1_rodata_26F8;
    s32 var_r31;
    s16 i;
    s16 var_r29;

    arg0->unk_38 = 0.5f;
    arg0->unk_3C = -4.5f;
    arg0->unk_40 = -17.5f;
    arg0->unk_44 = 0.5f;
    arg0->unk_48 = 0.0f;
    arg0->unk_4C = 0.0f;

    sp8 = *(const FontDrawPacket *)&lbl_1_rodata_26F8;

    sp8.x = 4.2e2f;
    sp8.y = 2.4e2f;
    sp8.z = 1.8e2f;
    sp8.flags = 10;

    if (lbl_1_bss_8CA28.unk_0 != 0) {
        sp8.scale_x *= 2.0f;
        sp8.scale_y *= 2.0f;
    }

    if (!(lbl_1_bss_8B3A0.unk_94 & 0x40000000)) {
        return;
    }

    sp8.scale_x *= 0.6f;
    sp8.scale_y *= 0.72f;
    sp8.scale_x *= 1.2f;
    sp8.scale_y *= 1.2f;
    sp8.y = 294.0f;

    i = 0;
    var_r29 = 1;
    var_r31 = 0x64;
    for (; i < 4; i++) {
        if (!(u8)fn_1_D6740((u8)i)) {
            continue;
        }
        if (i == (u8)fn_1_D66B0()) {
            continue;
        }

        sp8.x = (var_r29 - 1) * 87 + 66;
        fn_1_8CED0((u8 *)arg0->unk_20 + var_r31, 140, 100);
        *(f32 *)((u8 *)arg0->unk_20 + var_r31 + 0x44) = 3.0e1f;
        arg0->unk_64 = i;
        fn_1_8D3F8((u8 *)arg0->unk_20 + var_r31, &sp8, fn_1_131C08, arg0);
        var_r31 += 100;
        var_r29++;
    }
}

/* 0x20-byte stride view of the state table at lbl_1_bss_8B3A0. */
typedef struct {
    u8 pad_0[0xE];
    s16 unk_E;
    u8 pad_10[0x10];
} BssEntry20;


void fn_1_139D60(StaticDispObj *self) {
    BssEntry20 *entries = (BssEntry20 *)&lbl_1_bss_8B3A0;
    s16 index;
    int offset;
    u8 values[0x58];
    u32 *src;
    u32 *dst;
    int count;

    index = *(s16 *)self;
    offset = entries[index].unk_E;
    self->unk_38 = 0.5f;
    self->unk_3C = -4.5f;
    self->unk_40 = -17.5f;
    self->unk_44 = 0.5f;
    self->unk_48 = 0.0f;
    self->unk_4C = 0.0f;

    src = (u32 *)lbl_1_rodata_26F8 - 1;
    dst = (u32 *)values - 1;
    count = 11;
    while (count--) {
        dst[1] = src[1];
        dst[2] = src[2];
        dst += 2;
        src += 2;
    }

    ((f32 *)((u8 *)values - 4))[2] = 4.2e2f;
    if (offset < 0x29) {
        offset = lbl_1_rodata_8558[offset] + 0xf0;
    } else {
        offset = 0xf0;
    }
    ((f32 *)((u8 *)values - 4))[3] = offset;
    ((f32 *)((u8 *)values - 4))[4] = 1.8e2f;
    ((u32 *)((u8 *)values - 4))[13] = 10;
    if (lbl_1_bss_8CA28.unk_0 != 0) {
        ((f32 *)((u8 *)values - 4))[5] *= 2.0f;
        ((f32 *)(values - 4))[6] *= 2.0f;
    }

    self->unk_64 = (u8)fn_1_D66B0();
    fn_1_8CED0(self->unk_20, 0x230, 0x190);
    ((f32 *)self->unk_20)[0x44 / 4] = 3.0e1f;
    if ((lbl_1_bss_8B3A0.unk_94 & 0x40000000) != 0) {
        self->unk_64 = (u8)fn_1_D66B0();
    }
    fn_1_8D3F8(self->unk_20, values, fn_1_131C08, self);
}


void fn_1_139F18(Fn139F18Obj* self) {
    Fn139F18Data local;

    self->unk_38 = 0.0f;
    self->unk_3c = 0.5f;
    self->unk_40 = -2.9f;
    self->unk_44 = 0.0f;
    self->unk_48 = 0.5f;
    self->unk_4c = 0.0f;

    local = (*((Fn139F18Data *)&lbl_1_rodata_26F8));
    ((f32*)local.value)[1] = 442.0f;
    ((f32*)local.value)[2] = 2.0e2f;
    ((f32*)local.value)[3] = 1.0e1f;
    local.value[12] = 10;

    if (lbl_1_bss_8CA28.unk_0 != 0) {
        ((f32*)local.value)[4] *= 2.0f;
        ((f32*)local.value)[5] *= 2.0f;
    }

    fn_1_8CED0(self->unk_24, 0x280, 0x18c);
    self->unk_24->unk_44 = 3.0e1f;
    fn_1_8D3F8(self->unk_24, &local, fn_1_131B90, self);
}

typedef struct {
    f32 unk_00;
    f32 unk_04;
    f32 unk_08;
    f32 unk_0C;
    f32 unk_10;
    f32 unk_14;
    f32 unk_18;
    f32 unk_1C;
    f32 unk_20;
    f32 unk_24;
    f32 unk_28;
    f32 unk_2C;
    u32 unk_30;
    u8 unk_34[0x24];
} Track;


typedef struct {
    f32 unk_00;
    f32 unk_04;
    f32 unk_08;
    f32 unk_0C;
    f32 unk_10;
    f32 unk_14;
    f32 unk_18;
    f32 unk_1C;
    f32 unk_20;
    f32 unk_24;
    u16 unk_28;
    u16 unk_2A;
    u16 unk_2C;
    u16 unk_2E;
    u16 unk_30;
    u16 unk_32;
    u32 unk_34;
    u8 unk_38;
    u8 unk_39;
    u8 unk_3A;
    u8 unk_3B;
    u32 unk_3C;
    u8 unk_40[4];
    f32 unk_44;
    f32 unk_48;
    f32 unk_4C;
    f32 unk_50;
    u16 unk_54;
    u16 unk_56;
    u32 unk_58;
    u8 unk_5C[4];
} fn_1_13A038_Sig_fn_1_8CED0_Fn1_8CED0State;

typedef struct {
    f32 field_00;
    f32 field_04;
    f32 field_08;
    f32 field_0c;
    f32 field_10;
    f32 field_14;
    f32 field_18;
    f32 field_1c;
    f32 field_20;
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
    u8 field_40[4];
    f32 field_44;
    f32 field_48;
    f32 field_4c;
    f32 field_50;
    s16 field_54;
    u8 pad_56[2];
    s32 field_58;
    u8 field_5c[4];
    u32 field_60;
} fn_1_13A038_Sig_fn_1_8D3F8_Fn1_8D3F8Car;


void fn_1_13A038(Car *car)
{
    Track v;
    s32 x;
    u32 off;
    s32 i;

    car->unk_38 = 0.0f;
    car->unk_3C = -4.2f;
    car->unk_40 = -17.0f;
    car->unk_44 = 0.0f;
    car->unk_4C = 0.0f;

    i = 0;
    x = 140;
    off = 0;

    for (; i < 4; i++) {
        s16 kind = lbl_1_bss_8B3A0.unk_C[i].unk_2;

        if (kind == -1)
            continue;

        car->unk_00 = i;

        if (kind == 0x20)
            car->unk_48 = 3.48f;
        else if (kind == 0x27)
            car->unk_48 = 3.12f;
        else
            car->unk_48 = 2.2f;

        v = (*(Track *)&lbl_1_rodata_26F8);
        v.unk_04 = 312.0f;
        v.unk_08 = x;
        v.unk_0C = 161.0f;
        v.unk_30 = 10;

        if (lbl_1_bss_8CA28.unk_0 != 0) {
            v.unk_10 *= 2.0f;
            v.unk_14 *= 2.0f;
        }

        v.unk_10 *= 1.1822916f;
        v.unk_14 *= 1.1822916f;

        fn_1_8CED0((fn_1_13A038_Sig_fn_1_8CED0_Fn1_8CED0State *)(car->unk_20 + off), 0x1A0, 0xC0);
        *(f32 *)(car->unk_20 + off + 0x44) = 3.0e1f;
        fn_1_8D3F8((fn_1_13A038_Sig_fn_1_8D3F8_Fn1_8D3F8Car *)(car->unk_20 + off), &v, fn_1_131C08, car);

        x += 201;
        off += 100;
    }
}

typedef struct fn_1_13A21C_Player {
    u8 pad_0[0xE];
    s16 character;
    u8 pad_10[0x10];
} fn_1_13A21C_Player;


void fn_1_13A21C(fn_1_13A21C_Obj *obj) {
    FontDrawPacket packet;
    s32 offset;
    s32 i;
    s16 character;
    u8 slot;

    obj->unk_38 = 0.6f;
    obj->unk_3C = -1.3f;
    obj->unk_40 = -16.0f;
    obj->unk_44 = 0.2f;
    obj->unk_4C = 0.0f;
    for (i = 0, offset = 0; i < 4; i++) {
        character = ((fn_1_13A21C_Player *)&lbl_1_bss_8B3A0)[i].character;
        slot = fn_1_141F94((u8)i);
        if (character == -1) {
            continue;
        }
        obj->player = i;
        if (character == 0x20) {
            obj->unk_48 = 1.12f;
        } else if (character == 0x27) {
            obj->unk_48 = 0.6f;
        } else if (character == 0x1D) {
            obj->unk_48 = 0.12f;
        } else {
            obj->unk_48 = 0.0f;
        }
        packet = *(const FontDrawPacket *)lbl_1_rodata_26F8;
        packet.x = (slot % 2) * 0x12D + 0xE3;
        packet.y = (slot >> 1) * 0xCA + 0xB0;
        packet.z = 161.0f;
        packet.flags = 10;
        if (*(u8 *)&lbl_1_bss_8CA28) {
            packet.scale_x *= 2.0f;
            packet.scale_y *= 2.0f;
        }
        packet.scale_x *= 1.1f;
        packet.scale_y *= 1.1f;
        fn_1_8CED0(obj->icons + offset, 0xA0, 0x78);
        *(f32 *)(obj->icons + offset + 0x44) = 30.0f;
        fn_1_8D3F8(obj->icons + offset, &packet, fn_1_131C08, obj);
        offset += 0x64;
    }
}


struct fn_1_13A460_Ent {
    u8 pad_0[0xE];
    s16 unk_E;
    u8 pad_10[0x10];
};

void fn_1_13A460(struct fn_1_13A460_Arg0 *arg0) {
    struct fn_1_13A460_Loc loc;
    s32 i;
    s32 row;

    arg0->unk_38 = 0.2f;
    arg0->unk_3C = 0.5f;
    arg0->unk_40 = -2.5f;
    arg0->unk_44 = 0.45f;
    arg0->unk_48 = 0.6f;
    arg0->unk_4C = 0.0f;
    row = 0;
    for (i = 0; i < 4; i++) {
        s32 v = ((struct fn_1_13A460_Ent *)&lbl_1_bss_8B3A0)[i].unk_E;
        if (v != -1) {
            arg0->unk_0 = i;
            loc = *(const struct fn_1_13A460_Loc *)&lbl_1_rodata_26F8;
            loc.f_04 = 406.0f;
            loc.f_08 = 156 + row * 201;
            loc.f_0C = 160.0f;
            loc.n_30 = 10;
            if (lbl_1_bss_8CA28.unk_0 != 0) {
                loc.f_10 *= 2.0f;
                loc.f_14 *= 2.0f;
            }
            loc.f_10 *= 1.0192307f;
            loc.f_14 *= 1.0192307f;
            if (v == 0x21) {
                loc.f_08 -= 16.0f;
            }
            fn_1_8CED0(&((fn_1_13A460_Sig_fn_1_8D3F8_Fn1_8D3F8Car *)arg0->unk_24)[row], 0x1A0, 0xC0);
            ((fn_1_13A460_Sig_fn_1_8D3F8_Fn1_8D3F8Car *)arg0->unk_24)[row].field_44 = 30.0f;
            fn_1_8D3F8(&((fn_1_13A460_Sig_fn_1_8D3F8_Fn1_8D3F8Car *)arg0->unk_24)[row], &loc, (void *)fn_1_131B90, arg0);
            row++;
        }
    }
}

typedef signed short s16;


typedef unsigned char u8;
typedef unsigned short u16;


typedef float f32;


typedef struct {
u8 pad_0[0x19];
u8 unk_19;
} fn_1_13A654_Obj_1_bss_8B3A0_AtA4;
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
fn_1_13A654_Obj_1_bss_8B3A0_AtA4 *unk_A4;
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
} fn_1_13A654_Obj_1_bss_8B3A0;


typedef struct {
u8 unk_0;
u8 pad_1[0x17];
} fn_1_13A654_Obj_1_bss_8CA28;


struct Elem { u8 pad_0[0xe]; s16 unk_E; u8 pad_10[0x10]; };


struct fn_1_13A654_Copy88 { f32 a[22]; };


void fn_1_13A654(struct Arg *arg0) {
s32 off;
s32 i;
struct fn_1_13A654_Copy88 loc;
i = 0;
arg0->f[0] = 0.0f;
arg0->f[1] = 0.62f;
arg0->f[2] = -2.64f;
arg0->f[3] = 0.03f;
arg0->f[4] = 0.64f;
arg0->f[5] = 0.0f;
off = 0;
for (; i < 4; i++) {
s16 v = (((struct Elem *)&(*((fn_1_13A654_Obj_1_bss_8B3A0 *)&lbl_1_bss_8B3A0))))[i].unk_E;
u8 k = fn_1_141F94((u8)i);
if (v != -1) {
arg0->index = i;
loc = (*((struct fn_1_13A654_Copy88 *)&lbl_1_rodata_26F8));
loc.a[1] = ((k % 2) * 300 + 224);
loc.a[2] = (((k >> 1) & 0x7f) * 200 + 176);
loc.a[3] = 1.6e2f;
((s32 *)&loc)[12] = 10;
if ((*((u8 *)&(*((fn_1_13A654_Obj_1_bss_8CA28 *)&lbl_1_bss_8CA28)))) != 0) {
loc.a[4] *= 2.0f;
loc.a[5] *= 2.0f;
}
loc.a[4] *= 1.0857143f;
loc.a[5] *= 1.0857143f;
fn_1_8CED0(arg0->unk_24 + off, 0xa0, 0x8c);
*(f32 *)(arg0->unk_24 + off + 0x44) = 3.0e1f;
fn_1_8D3F8(arg0->unk_24 + off, &loc, fn_1_131B90, arg0);
off += 100;
}
}
}

void fn_1_13A848(s16 arg0, s16 arg1, s32 arg2, s16 arg3, s32 arg4, f32 arg5, f32 arg6) {
    fn_1_49410();
    fn_1_494DC(8);
    fn_1_495B0(0x8001u << 16);
    fn_1_49738(&fn_1_5233C);
    fn_1_49748(0.0f);
    fn_1_4954C(6.0f);
    fn_1_495C8(arg2);
    fn_1_4966C(1.0f, 0.0f);
    fn_1_4955C(arg5, arg6);
    fn_1_49590(0.5f);
    fn_1_496FC(arg0, arg1);
    if (arg4 == 1) {
        fn_1_4A0D8( (const char*)(&lbl_1_data_41B1C));
    } else {
        fn_1_4A0D8(lbl_1_data_212A8[fn_1_12C930(arg3)]);
    }
}

void fn_1_13A994(s16 x, s16 y, f32 scaleX, f32 scaleY, s32 font, s16 machine, s16 language, s32 variant) {
    fn_1_13A9B8(x, y, font, machine, language, variant, -1, scaleX, scaleY);
}

static const GXColor lbl_1_rodata_8C10 = {0xB7, 0xCE, 0xEA, 0xFF};

void fn_1_13A9B8(s16 arg0, s16 arg1, s32 arg2, s16 arg3, s16 arg4, int arg5, int arg6, f32 arg7, f32 arg8) {
    GXColor local;

#if VERSION == VERSION_PAL
    /* PAL shows the name in Japanese alone */
    if (arg4 != 5) return;
#else
    if (arg4 == 0) return;
#endif
    fn_1_49410();
    local = lbl_1_rodata_8C10;
    fn_1_49514(&local);
    fn_1_49738(fn_1_5233C);
    fn_1_49748(0.0f);
    fn_1_4954C(6.0f);
    fn_1_495C8(arg2);
    fn_1_4955C(arg7, arg8);
    fn_1_49590(0.5f);
    fn_1_496FC(arg0, arg1);

    if (arg6 != -1) {
        if (arg5 != 0) {
            fn_1_4CF3C((f32)arg6, (const char *)lbl_1_data_41B24);
        } else {
            fn_1_4CF3C((f32)arg6, "%s\n", lbl_1_data_21078[fn_1_12C930(arg3)]);
        }
    } else if (arg5 != 0) {
        fn_1_4AE0C((const char *)lbl_1_data_41B24);
    } else {
        s16 index = fn_1_12C930(arg3);
        fn_1_4AE0C("%s\n", lbl_1_data_21078[index]);
    }
}


/* PAL has one more button in front of these, and gives the text a width and a height */
#if VERSION == VERSION_PAL
#define HELP_BIT(bit) ((bit) >= 4 ? (bit) + 1 : (bit))
#define HELP_TEXT(x, width, height, text) fn_1_13B24C(pass, x, 439, width, height, text)
#else
#define HELP_BIT(bit) (bit)
#define HELP_TEXT(x, width, height, text) fn_1_13B24C(pass, x, 439, height, text)
#endif
#define DRAW_CASE(bit,offset,id) \
    case bit: \
        width += HELP_TEXT(width + start, 21, 21, (const char*)(p_lbl_1_data_40F58 + SEL_TEXT(offset))); \
        width += HELP_TEXT(width + start, textWidth, textHeight, fn_1_13F7F8(id, (s32)lbl_801A66B4)); \
        break;


char lbl_1_data_41AF8[0x24] = "BALANCE\000    COLOR    OK\000\203\241\203\257\000\000\000\000\203\237";
char lbl_1_data_41B1C[0x6] = "\077\077\077\077\077";
char lbl_1_data_41B24[0x18] = "\077\077\077\077\077\077\077\012\000\000\000\000\203\240\000\000\203\262\000\000\203\264";
char lbl_1_data_41B3C[0x18] = "\203\244\000\000\203\255\203\265\203\320\000\000\203\255\203\265\000\000\000\000\203\260";

#if VERSION != VERSION_JPN
static const struct fn_1_13ABA8_lbl_1_rodata_8C14 lbl_1_rodata_8C14 = {
    0x00000006U, 0x0000000AU, 0x0000000AU, 0x0000000AU, 0x0000000AU, 0x0000000AU
};
#endif

#if VERSION != VERSION_JPN
#if VERSION == VERSION_PAL
static const struct fn_1_13ABA8_lbl_1_rodata_8C2C rgn_lbl_1_rodata_8FC0 = {13, 13, 13, 13, 13, 15};
#endif
static const struct fn_1_13ABA8_lbl_1_rodata_8C2C lbl_1_rodata_8C2C = {
    0x0000000EU, 0x0000000FU, 0x0000000FU, 0x0000000FU, 0x0000000FU, 0x0000000FU
};
#endif

void fn_1_13ABA8(u32 arg0) {
    struct fn_1_13ABA8_packet loc_38;
#if VERSION != VERSION_JPN
    struct fn_1_13ABA8_lbl_1_rodata_8C14 loc_20;
#if VERSION == VERSION_PAL
    struct fn_1_13ABA8_lbl_1_rodata_8C2C loc_widths;
#endif
    struct fn_1_13ABA8_lbl_1_rodata_8C2C loc_8;
#endif
    s32 start;
    s32 pass;
    s32 width;
#if VERSION == VERSION_PAL
    s32 textWidth;
#endif
    s32 textHeight;
    u8 *p_lbl_1_data_40F58;
    u32 remaining;
    u32 bit;
    s32 totalWidth;
    u8 nextBit;
    u32 bitMask;
    p_lbl_1_data_40F58 = (u8*)&lbl_1_data_40F58;
    totalWidth = 0;
#if VERSION != VERSION_JPN
    loc_20 = lbl_1_rodata_8C14;
#if VERSION == VERSION_PAL
    loc_widths = rgn_lbl_1_rodata_8FC0;
#endif
    loc_8 = lbl_1_rodata_8C2C;
#endif
    loc_38 = (*((struct fn_1_13ABA8_packet *)&lbl_1_rodata_26F8));
    loc_38.flags = 0x9A02;
    loc_38.x = 0.0f;
    loc_38.y = 415.0f;
    loc_38.z = 1.4e2f;
    fn_1_4F734((FontDrawPacket*)&loc_38);
    if (fn_1_B7C00() != 0) return;
    fn_1_49410();
    fn_1_495C8(8);
    fn_1_49590(0.5f);
    fn_1_495B0(0x80000000);
    for (pass = 0; pass <= 1; pass++) {
#if VERSION == VERSION_JPN
        textHeight = 15;
#else
#if VERSION == VERSION_PAL
        textWidth = ((s32*)&loc_widths)[(s32)lbl_801A66B4];
#endif
        textHeight = ((s32*)&loc_8)[(s32)lbl_801A66B4];
#endif
        start = 320 - totalWidth / 2;
        remaining = arg0;
        width = 0;
        nextBit = PPC_CNTLZW(arg0);
        for (; remaining != 0;
             nextBit = PPC_CNTLZW(remaining)) {
            bit = nextBit;
            switch (bit) {
                DRAW_CASE(HELP_BIT(4), 0xBC0, 3)
                DRAW_CASE(HELP_BIT(1), 0xBD8, 4)
                DRAW_CASE(HELP_BIT(0), 0xBB8, 5)
                DRAW_CASE(HELP_BIT(8), 0xBDC, 8)
                DRAW_CASE(HELP_BIT(9), 0xBE0, 9)
                DRAW_CASE(HELP_BIT(2), 0xBD8, 6)
                DRAW_CASE(HELP_BIT(5), 0xBE4, 10)
                DRAW_CASE(HELP_BIT(6), 0xBE8, 11)
                DRAW_CASE(HELP_BIT(7), 0xBF0, 12)
                DRAW_CASE(HELP_BIT(10), 0xBF8, 13)
                DRAW_CASE(HELP_BIT(3), 0xBD8, 7)
                DRAW_CASE(HELP_BIT(11), 0xBDC, 14)
                DRAW_CASE(HELP_BIT(12), 0xBDC, 15)
                DRAW_CASE(HELP_BIT(13), 0xBB8, 16)
                DRAW_CASE(HELP_BIT(14), 0xBE0, 17)
#if VERSION == VERSION_PAL
                DRAW_CASE(4, 0xBD8, 20)
#endif
            }
#if VERSION == VERSION_JPN
            width += 10;
#else
            width += ((s32 *)&loc_20)[(s32)lbl_801A66B4];
#endif
            bitMask = 0x80000000U >> bit;
            remaining &= ~bitMask;
        }
#if VERSION == VERSION_JPN
        width -= 10;
#else
        width -= ((s32 *)&loc_20)[(s32)lbl_801A66B4];
#endif
        if (pass == 0) totalWidth = width;
    }
}

char lbl_1_data_41B90[12] = " \225\266\216\232\221I\221\360\000\000";
char lbl_1_data_41B9C[8] = " \221I\221\360\000\000";
char lbl_1_data_41BA4[16] = " \203Z\203b\203e\203B\203\223\203O\000\000";
char lbl_1_data_41BB4[12] = " \203X\203L\203b\203v\000\000";
/* the next course's hint */
#if VERSION == VERSION_USA
char lbl_1_data_41BC0[53] = "Relax and pick up all of the capsules on the course!";
char lbl_1_data_41BF8[66] = "Dodge the boulders falling in your path! Use your booster wisely!";
char lbl_1_data_41C3C[45] = "Make the most of the jumps along your route!";
char lbl_1_data_41C6C[56] = "Restore your energy by making the rival machines crash!";
char lbl_1_data_41CA4[66] = "Get the energy tanks along the course to slightly restore energy!";
char lbl_1_data_41CE8[62] = "If you use the Drift Turn effectively, your speed won't drop!";
char lbl_1_data_41D28[66] = "Make sure you get the most out of the Pit Areas along the course!";
char lbl_1_data_41D6C[56] = "Avoid Deathborn's attacks while dodging the land mines!";
char lbl_1_data_41DA4[61] = "There's no guardrail! Use your Slide and Drift Turns wisely!";
#elif VERSION == VERSION_PAL
char lbl_1_data_41BC0[] = "Relax and pick up all of the capsules on the course!";
char rgn_lbl_1_data_4AE24[] = "Atme tief durch und sammle alle Kapseln auf der Strecke ein.";
char rgn_lbl_1_data_4AE64[] = "Relaxez-vous et ramassez toutes les capsules sur la piste.";
char rgn_lbl_1_data_4AEA0[] = "Rel\341jate y recoge todas las c\341psulas de la pista.";
char rgn_lbl_1_data_4AED4[] = "Rilassati e raccogli tutte le capsule sul tracciato.";
char lbl_1_data_41BF8[] = "Dodge the boulders falling in your path! Use your booster wisely!";
char rgn_lbl_1_data_4AF50[] = "Weiche den Felsen, die auf die Fahrbahn rollen, aus! Setze deinen Turbo wohl\374berlegt ein!";
char rgn_lbl_1_data_4AFAC[] = "Evitez les rochers qui tombent devant vous! Utilisez judicieusement vos boosters!";
char rgn_lbl_1_data_4B000[] = "\241Esquiva las rocas que caer\341n en tu camino! \241Aprovecha bien el turbo!";
char rgn_lbl_1_data_4B048[] = "Evita i massi che cadono! Usa il turbo con saggezza!";
char lbl_1_data_41C3C[] = "Make the most of the jumps along your route!";
char rgn_lbl_1_data_4B0B0[] = "Versuche auf dieser Strecke so oft wie m\366glich zu springen!";
char rgn_lbl_1_data_4B0EC[] = "Faites le plus de sauts possible pour gagner du temps. ";
char rgn_lbl_1_data_4B124[] = "\241S\341cale el m\341ximo partido a las plataformas de salto que ir\341s encontrado!";
char rgn_lbl_1_data_4B170[] = "Usa le pedane di salto lungo il percorso!";
char lbl_1_data_41C6C[] = "Restore your energy by making the rival machines crash!";
char rgn_lbl_1_data_4B1D4[] = "Regeneriere Energie, indem du die gegnerischen Gleiter von der Strecke bef\366rderst!";
char rgn_lbl_1_data_4B228[] = "R\351cup\351rez votre \351nergie en d\351truisant les v\351hicules adverses!";
char rgn_lbl_1_data_4B268[] = "\241Destruye las naves rivales para recuperar energ\355a!";
char rgn_lbl_1_data_4B29C[] = "Recupera energia distruggendo le vetture rivali.";
char lbl_1_data_41CA4[] = "Get the energy tanks along the course to slightly restore energy!";
char rgn_lbl_1_data_4B314[] = "Sammle die Energietanks auf der Strecke ein, um Energie zu regenerieren!";
char rgn_lbl_1_data_4B360[] = "Ramassez les capsules pour r\351cup\351rer de l'\351nergie!";
char rgn_lbl_1_data_4B394[] = "\241Recoge los tanques del circuito para recuperar energ\355a!";
char rgn_lbl_1_data_4B3D0[] = "Recupera i Serbatoi d'energia sul tracciato per ottenere energia!";
char lbl_1_data_41CE8[] = "If you use the Drift Turn effectively, your speed won't drop!";
char rgn_lbl_1_data_4B454[] = "Wenn du geschickt durch die Kurven driftest, verlierst du keine Geschwindigkeit!";
char rgn_lbl_1_data_4B4A8[] = "Utilisez correctement votre d\351rive pour ne pas perdre de vitesse!";
char rgn_lbl_1_data_4B4EC[] = "\241Aprende a hacer giros con derrape para no perder velocidad en las curvas!";
char rgn_lbl_1_data_4B538[] = "Utilizzando con efficacia la Scivolata decisa, la tua velocit\340 non caler\340!";
char lbl_1_data_41D28[] = "Make sure you get the most out of the Pit Areas along the course!";
char rgn_lbl_1_data_4B5C8[] = "Hole aus den Energiestreifen auf der Strecke das Maximum heraus!";
char rgn_lbl_1_data_4B60C[] = "Assurez-vous de recharger votre \351nergie durant la course!";
char rgn_lbl_1_data_4B648[] = "\241Esquiva las zonas con trampas!";
char rgn_lbl_1_data_4B668[] = "Usa al meglio le Aree di Rifornimento lungo il tracciato!";
char lbl_1_data_41D6C[] = "Avoid Deathborn's attacks while dodging the land mines!";
char rgn_lbl_1_data_4B6DC[] = "Weiche Deathborns Attacken und den Bodenminen aus!";
char rgn_lbl_1_data_4B710[] = "Evitez les attaques de Deathborn tout en slalomant entre les mines!";
char rgn_lbl_1_data_4B754[] = "\241Evita los ataques de Deathborn y esquiva las minas!";
char rgn_lbl_1_data_4B78C[] = "Evita gli attacchi di Deathborn mentre schivi le mine!";
char lbl_1_data_41DA4[] = "There's no guardrail! Use your Slide and Drift Turns wisely!";
char rgn_lbl_1_data_4B804[] = "Es gibt keine Leitplanken! Setze deine Slides und Drifts \374berlegt ein!";
char rgn_lbl_1_data_4B84C[] = "Il n'y a pas de rail de s\351curit\351! Utilisez au mieux votre d\351rive et vos glissades!";
char rgn_lbl_1_data_4B8A0[] = "\241No hay quitamiedos! \241Usa bien los giros con derrape y los giros deslizantes!";
char rgn_lbl_1_data_4B8F0[] = "Non c'\350 guardrail! Usa la Scivolata e la Scivolata decisa!";
#else
char lbl_1_data_41BC0[] = "\202\240\202\271\202\347\202\270\202\311\201A\202\320\202\306\202\302\202\270\202\302\201A\212m\216\300\202\311\203J\203v\203Z\203\213\202\360\203Q\203b\203g\202\265\202\304\202\242\202\261\202\244\201I";
char lbl_1_data_41BF8[] = "\223]\202\252\202\301\202\304\202\255\202\351\212\342\202\360\202\244\202\334\202\255\202\251\202\355\202\273\202\244\201I\202\275\202\276\202\265\201A\203u\201[\203X\203^\201[\202\314\216g\202\242\202\267\202\254\202\311\202\315\222\215\210\323\202\265\202\346\202\244\201I";
char lbl_1_data_41C3C[] = "\203R\201[\203X\217\343\202\311\220\335\222u\202\263\202\352\202\275\203W\203\203\203\223\203v\221\344\202\360\202\244\202\334\202\255\216g\202\250\202\244\201I";
char lbl_1_data_41C6C[] = "\223G\202\314\203}\203V\203\223\202\360\203N\203\211\203b\203V\203\205\202\263\202\271\202\351\202\306\201A\203G\203l\203\213\203M\201[\202\252\217\255\202\265\211\361\225\234\202\267\202\351\202\274\201I";
char lbl_1_data_41CA4[] = "\203R\201[\203X\217\343\202\314\203G\203l\203\213\203M\201[\203^\203\223\203N\202\360\216\346\202\351\202\306\201A\203G\203l\203\213\203M\201[\202\252\217\255\202\265\211\361\225\234\202\267\202\351\202\274\201I";
char lbl_1_data_41CE8[] = "\203h\203\212\203t\203g\203^\201[\203\223\202\360\202\244\202\334\202\255\216g\202\246\202\316\201A\203X\203s\201[\203h\202\252\227\216\202\277\202\310\202\242\202\274\201I";
char lbl_1_data_41D28[] = "\203s\203b\203g\203G\203\212\203A\202\305\203G\203l\203\213\203M\201[\202\360\217\134\225\252\202\311\211\361\225\234\202\263\202\271\202\346\202\244\201I";
char lbl_1_data_41D6C[] = "\222n\227\213\202\311\213C\202\360\202\302\202\257\202\310\202\252\202\347\201A\203f\203X\203{\201[\203\223\202\314\215U\214\202\202\360\202\244\202\334\202\255\202\251\202\355\202\273\202\244\201I";
char lbl_1_data_41DA4[] = "\203K\201[\203h\203r\201[\203\200\202\252\221S\202\255\226\263\202\242\202\274\201I\203X\203\211\203C\203h\203^\201[\203\223\202\306\203h\203\212\203t\203g\203^\201[\203\223\202\360\202\244\202\334\202\255\216g\202\250\202\244\201I";
#endif
char lbl_1_data_41DE4[3] = "%s";
#if VERSION == VERSION_JPN
/* "The next course is %s." */
char rgn_lbl_1_data_409B4[] = "\216\237\202\314\203R\201[\203X\202\315%s\202\305\202\267\201B";
#endif
f32 lbl_1_data_41DE8 = 1.0f;
char lbl_1_data_41DEC[4] = "%1d";

typedef struct {
    const char *p[9];
} ButtonLabels;


#if VERSION == VERSION_PAL
s32 fn_1_13B24C(s32 arg0, s32 arg1, s32 arg2, s32 width, s32 arg3, const char* arg4)
#else
s32 fn_1_13B24C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, const char* arg4)
#endif
{
#if VERSION == VERSION_PAL
    fn_1_4955C(width / 24.0f, arg3 / 24.0f);
#else
    f32 temp;

    temp = arg3 / 24.0f;
    fn_1_4955C(temp, temp);
#endif
    if (arg0 != 0) {
        fn_1_496FC(arg1, arg2);
        fn_1_4A0D8(arg4);
    }
    return fn_1_4B068(arg4);
}


void fn_1_13B328(u32 buttons, s32 alternate) {
    FontDrawPacket packet;
    const char *label;
    s32 start;
    s32 pass;
    s32 totalWidth;
    s32 width;
    u32 remaining;
    u8 button;

    totalWidth = 0;
    packet = *(FontDrawPacket *)lbl_1_rodata_26F8;
    packet.image = (alternate != 0) ? 0x9E02 : 0x9A02;
    packet.x = 0.0f;
    packet.y = 415.0f;
    packet.z = 1.4e2f;
    fn_1_4F734(&packet);

    if (lbl_1_bss_8B3A0.unk_129 != 0) {
        fn_1_49410();
        fn_1_49590(0.5f);
        pass = 0;
        do {
            remaining = buttons;
            button = PPC_CNTLZW(buttons);
            width = 0;
            start = 320 - totalWidth / 2;
            while (remaining != 0) {
                ButtonLabels tab = {lbl_1_data_41B90, lbl_1_data_41B9C, lbl_1_data_41BA4, lbl_1_data_41374, lbl_1_data_413D0, lbl_1_data_4139C, lbl_1_data_4122C, lbl_1_data_41BB4, lbl_1_data_41348};
                width += fn_1_13B548(pass, width + start, 0x1AC, button);
                if (button != 6) {
                    label = tab.p[button];
                    fn_1_4955C(0.5833333f, 0.5833333f);
                    if (pass != 0) {
                        fn_1_496FC((width + start), 432.0f);
                        fn_1_4A0D8(label);
                    }
                    width += (s32)fn_1_4B068(label);
                    width += 0x18;
                }
                remaining &= ~(0x80000000U >> button);
                button = PPC_CNTLZW(remaining);
            }
            if (pass == 0) {
                totalWidth = width - 0x18;
            }
            pass++;
        } while (pass <= 1);
    }
}

static const GXColor lbl_1_rodata_8C78 = {0x00, 0x00, 0x00, 0x00};

static const GXColor lbl_1_rodata_8C7C = {0x00, 0x00, 0x00, 0x00};

static const GXColor lbl_1_rodata_8C80 = {0xFF, 0xFF, 0xFF, 0x00};

static const GXColor lbl_1_rodata_8C84 = {0xFF, 0xFF, 0xFF, 0x00};

static const GXColor lbl_1_rodata_8C88 = {0xFF, 0xFF, 0xFF, 0x00};

static const GXColor lbl_1_rodata_8C8C = {0xFF, 0xFF, 0xFF, 0x00};

static const GXColor lbl_1_rodata_8C90 = {0xFF, 0xFF, 0xFF, 0x00};

static const GXColor lbl_1_rodata_8C94 = {0xFF, 0xFF, 0xFF, 0x00};

static const GXColor lbl_1_rodata_8C98 = {0xFF, 0xFF, 0xFF, 0x00};

s32 fn_1_13B548(s32 arg0, s32 arg1, s32 arg2, u8 arg3) {
    u32 v64;
    u32 v4;
    s32 unk_1;
    s32 v1;
    s32 v10;
    s32 v11;
    s32 v65 = 0;
    s32 v12;
    u32 v13;
    s32 v14;
    u32 v15;
    s32 v16;
    u32 v17;
    s32 v18;
    u32 v19;
    s32 v20;
    u32 v36;
    u32 v37;
    FontDrawPacket loc_10;
    GXColor loc_C;
    GXColor loc_8;
    s16 t3;
    if ((s32)arg0 != 0) {
        loc_C = lbl_1_rodata_8C78;
        loc_8 = lbl_1_rodata_8C7C;
        loc_10 = *(FontDrawPacket *)lbl_1_rodata_26F8;
        v1 = (u8)arg3;
        loc_10.x = arg1;
        loc_10.y = arg2;
        loc_10.z = 13.0f;
        switch (v1) {
        case 0: case 1: case 2: case 3: case 4: case 6:
            loc_10.image = 0x9E09;
            fn_1_4F734(&loc_10);
            break;
        case 5: case 7: case 8:
            loc_10.image = 0x9E11;
            fn_1_4F734(&loc_10);
            break;
        }
        v64 = lbl_801A66A0;
        v4 = v64 % 60;
        unk_1 = v4 < 30;
        if (unk_1) {
            loc_C = lbl_1_rodata_8C80;
        }
        if (!unk_1) {
            loc_8 = lbl_1_rodata_8C84;
        }
        switch (v1) {
        case 0:
            v10 = 0;
            v11 = 0;
            v12 = 9;
            switch ((s32)(v64 % 240) / 60) {
            case 0:
                v13 = v4 / 3;
                v14 = 11;
                if (v13 < 11) v14 = v13;
                v10 = v14;
                break;
            case 1:
                v15 = v4 / 3;
                v16 = 11;
                if (v15 < 11) v16 = v15;
                v11 = v16;
                break;
            case 2:
                v17 = v4 / 3;
                v18 = 9;
                if (v17 < 9) v18 = v17;
                v12 = 9 - v18;
                break;
            case 3:
                v19 = v4 / 3;
                v20 = 9;
                if (v19 < 9) v20 = v19;
                v12 = v20 + 10;
                break;
            }
            loc_10 = *(FontDrawPacket *)lbl_1_rodata_26F8;
            loc_10.image = 0x9E12;
            loc_10.x = 15.5 + arg1;
            loc_10.y = (arg2 - 2);
            loc_10.z = 9.0f;
            fn_1_4F734(&loc_10);
            t3 = fn_1_48690(loc_10.image);
            fn_1_51678(&loc_10, loc_10.image, 0, v12, t3, 10);
            loc_10.y += v12;
            loc_10.z = 7.0f;
            loc_10.color_add = lbl_1_rodata_8C88;
            fn_1_4F734(&loc_10);
            loc_10 = *(FontDrawPacket *)lbl_1_rodata_26F8;
            loc_10.image = 0x9E0B;
            loc_10.x = (arg1 - 8);
            loc_10.y = arg2;
            loc_10.z = 9.0f;
            fn_1_4F734(&loc_10);
            fn_1_51678(&loc_10, loc_10.image, 0, 0, 8, v10);
            loc_10.z = 7.0f;
            loc_10.color_add = lbl_1_rodata_8C8C;
            fn_1_4F734(&loc_10);
            loc_10 = *(FontDrawPacket *)lbl_1_rodata_26F8;
            loc_10.image = 0x9E0B;
            loc_10.x = (arg1 + 37);
            loc_10.y = arg2;
            loc_10.z = 9.0f;
            loc_10.flags = 0x80000;
            fn_1_4F734(&loc_10);
            fn_1_51678(&loc_10, loc_10.image, 0, 0, 8, v11);
            loc_10.z = 7.0f;
            loc_10.color_add = lbl_1_rodata_8C90;
            fn_1_4F734(&loc_10);
            break;
        case 1: case 2:
            v10 = 0;
            v11 = v10;
            switch ((s32)(v64 % 120) / 60) {
            case 0:
                v10 = 11;
                v36 = v4 / 3;
                if (v36 < 11) v10 = v36;
                break;
            case 1:
                v11 = 11;
                v37 = v4 / 3;
                if (v37 < 11) v11 = v37;
                break;
            }
            loc_10 = *(FontDrawPacket *)lbl_1_rodata_26F8;
            loc_10.image = 0x9E0B;
            loc_10.x = (arg1 - 8);
            loc_10.y = arg2;
            loc_10.z = 9.0f;
            fn_1_4F734(&loc_10);
            fn_1_51678(&loc_10, loc_10.image, 0, 0, 8, v10);
            loc_10.z = 7.0f;
            loc_10.color_add = lbl_1_rodata_8C94;
            fn_1_4F734(&loc_10);
            loc_10 = *(FontDrawPacket *)lbl_1_rodata_26F8;
            loc_10.image = 0x9E0B;
            loc_10.x = (arg1 + 37);
            loc_10.y = arg2;
            loc_10.z = 9.0f;
            loc_10.flags = 0x80000;
            fn_1_4F734(&loc_10);
            fn_1_51678(&loc_10, loc_10.image, 0, 0, 8, v11);
            loc_10.z = 7.0f;
            loc_10.color_add = lbl_1_rodata_8C98;
            fn_1_4F734(&loc_10);
            break;
        case 3: case 4:
            loc_10 = *(FontDrawPacket *)lbl_1_rodata_26F8;
            loc_10.image = 0x9E10;
            loc_10.x = (arg1 + 6);
            loc_10.y = (arg2 + 6);
            loc_10.z = 9.0f;
            loc_10.color_add = loc_C;
            fn_1_4F734(&loc_10);
            loc_10 = *(FontDrawPacket *)lbl_1_rodata_26F8;
            loc_10.image = 0x9E10;
            loc_10.x = (arg1 + 24);
            loc_10.y = (arg2 + 6);
            loc_10.z = 9.0f;
            loc_10.flags = 0x80000;
            loc_10.color_add = loc_8;
            fn_1_4F734(&loc_10);
            break;
        case 6:
            loc_10 = *(FontDrawPacket *)lbl_1_rodata_26F8;
            loc_10.x = 16.5 + arg1;
            loc_10.y = (arg2 + 9);
            loc_10.image = 0x9E07;
            loc_10.z = 9.0f;
            loc_10.color_add = loc_C;
            fn_1_4F734(&loc_10);
            loc_10 = *(FontDrawPacket *)lbl_1_rodata_26F8;
            loc_10.image = 0x9E07;
            loc_10.x = (arg1 + 27);
            loc_10.y = (arg2 + 9);
            loc_10.z = 9.0f;
            loc_10.scale_x *= 0.5f;
            loc_10.scale_y *= 0.5f;
            loc_10.color_add = loc_C;
            fn_1_4F734(&loc_10);
            break;
        case 5:
            loc_10 = *(FontDrawPacket *)lbl_1_rodata_26F8;
            loc_10.image = 0x9E08;
            loc_10.x = (arg1 + 3);
            loc_10.y = (arg2 + 5);
            loc_10.z = 9.0f;
            loc_10.color_add = loc_C;
            fn_1_4F734(&loc_10);
            break;
        case 7: case 8:
            loc_10 = *(FontDrawPacket *)lbl_1_rodata_26F8;
            loc_10.image = 0x9E06;
            loc_10.x = (arg1 + 14);
            loc_10.y = (arg2 + 1);
            loc_10.z = 9.0f;
            loc_10.color_add = loc_C;
            fn_1_4F734(&loc_10);
            break;
        }
    }
    switch ((arg3 & 0xFF)) {
    case 0: case 1: case 2: v65 = 43; break;
    case 3: case 4: v65 = 35; break;
    case 6: v65 = 39; break;
    case 5: case 7: case 8: v65 = 24; break;
    }
    return v65;
}

void fn_1_13C134(void) {
    fn_1_5621C(0.0f, 0.0f,
               0.0f, 0.75f);
}

void fn_1_13C16C(void) {
    fn_1_5621C(1.0f, 1.0f,
               1.0f, 1.0f);
}

struct Copy88 { u32 words[22]; };
#if VERSION == VERSION_JPN
struct Copy200 { u32 words[10]; };  /* one language */
#else
struct Copy200 { u32 words[10][5]; };
#endif

static char *const lbl_1_rodata_8CB0[][VERSION_SELECT(5, 5, 1)] = {
#if VERSION != VERSION_JPN
    {lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C},
#endif
#if VERSION == VERSION_USA
    {lbl_1_data_41BC0, lbl_1_data_41BC0, lbl_1_data_41BC0, lbl_1_data_41BC0, lbl_1_data_41BC0},
    {lbl_1_data_41BF8, lbl_1_data_41BF8, lbl_1_data_41BF8, lbl_1_data_41BF8, lbl_1_data_41BF8},
    {lbl_1_data_41C3C, lbl_1_data_41C3C, lbl_1_data_41C3C, lbl_1_data_41C3C, lbl_1_data_41C3C},
    {lbl_1_data_41C6C, lbl_1_data_41C6C, lbl_1_data_41C6C, lbl_1_data_41C6C, lbl_1_data_41C6C},
    {lbl_1_data_41CA4, lbl_1_data_41CA4, lbl_1_data_41CA4, lbl_1_data_41CA4, lbl_1_data_41CA4},
    {lbl_1_data_41CE8, lbl_1_data_41CE8, lbl_1_data_41CE8, lbl_1_data_41CE8, lbl_1_data_41CE8},
    {lbl_1_data_41D28, lbl_1_data_41D28, lbl_1_data_41D28, lbl_1_data_41D28, lbl_1_data_41D28},
    {lbl_1_data_41D6C, lbl_1_data_41D6C, lbl_1_data_41D6C, lbl_1_data_41D6C, lbl_1_data_41D6C},
    {lbl_1_data_41DA4, lbl_1_data_41DA4, lbl_1_data_41DA4, lbl_1_data_41DA4, lbl_1_data_41DA4},
#endif
#if VERSION == VERSION_JPN
    {lbl_1_data_4122C},
    {lbl_1_data_41BC0},
    {lbl_1_data_41BF8},
    {lbl_1_data_41C3C},
    {lbl_1_data_41C6C},
    {lbl_1_data_41CA4},
    {lbl_1_data_41CE8},
    {lbl_1_data_41D28},
    {lbl_1_data_41D6C},
    {lbl_1_data_41DA4},
#endif
#if VERSION == VERSION_PAL
    {lbl_1_data_41BC0, rgn_lbl_1_data_4AE24, rgn_lbl_1_data_4AE64, rgn_lbl_1_data_4AEA0, rgn_lbl_1_data_4AED4},
    {lbl_1_data_41BF8, rgn_lbl_1_data_4AF50, rgn_lbl_1_data_4AFAC, rgn_lbl_1_data_4B000, rgn_lbl_1_data_4B048},
    {lbl_1_data_41C3C, rgn_lbl_1_data_4B0B0, rgn_lbl_1_data_4B0EC, rgn_lbl_1_data_4B124, rgn_lbl_1_data_4B170},
    {lbl_1_data_41C6C, rgn_lbl_1_data_4B1D4, rgn_lbl_1_data_4B228, rgn_lbl_1_data_4B268, rgn_lbl_1_data_4B29C},
    {lbl_1_data_41CA4, rgn_lbl_1_data_4B314, rgn_lbl_1_data_4B360, rgn_lbl_1_data_4B394, rgn_lbl_1_data_4B3D0},
    {lbl_1_data_41CE8, rgn_lbl_1_data_4B454, rgn_lbl_1_data_4B4A8, rgn_lbl_1_data_4B4EC, rgn_lbl_1_data_4B538},
    {lbl_1_data_41D28, rgn_lbl_1_data_4B5C8, rgn_lbl_1_data_4B60C, rgn_lbl_1_data_4B648, rgn_lbl_1_data_4B668},
    {lbl_1_data_41D6C, rgn_lbl_1_data_4B6DC, rgn_lbl_1_data_4B710, rgn_lbl_1_data_4B754, rgn_lbl_1_data_4B78C},
    {lbl_1_data_41DA4, rgn_lbl_1_data_4B804, rgn_lbl_1_data_4B84C, rgn_lbl_1_data_4B8A0, rgn_lbl_1_data_4B8F0},
#endif
};

void fn_1_13C1A0(u8 *arg0) {
    char buf[256];
    struct Copy88 loc_60;
    struct Copy88 loc_8;
    struct Copy200 loc_B8;
    s8 tempbyte;
    u32 idx;
    f32 var_f31;
    f32 left = 0.0f;
    f32 top = 1.1e2f;
    f32 right = 1.0f;

    fn_1_133E04( (s32)(void*)((void *)1), 0);
    fn_1_134AD4();
    if (lbl_1_bss_960 == 9) {
        loc_B8 = *(struct Copy200 *)lbl_1_rodata_8CB0;
        tempbyte = lbl_1_bss_9C;
        loc_60 = *(struct Copy88 *)(&lbl_1_rodata_26F8);
        (*((0) + loc_60.words)) = 0xBA16;
        *(f32 *)((u8 *)&loc_60 + 4) = 167.0f;
        *(f32 *)((u8 *)&loc_60 + 8) = 38.0f;
        *(f32 *)((u8 *)&loc_60 + 12) = 9.0e1f;
        *(u32 *)((u8 *)&loc_60 + 0x30) = 0xA;
        fn_1_4F734((FontDrawPacket *)&loc_60);
        fn_1_13ABA8(VERSION_SELECT(0x28000000, 0x24000000, 0x28000000));
        fn_1_140EE8(arg0[0], 0, 1);
        if (tempbyte == 2 || tempbyte == 4 || tempbyte == 5 || tempbyte == 6) {
            var_f31 = 1.1f;
        } else {
            var_f31 = 1.5f;
        }
        fn_1_7B558(1, 1, left * fn_1_A5D88(), top, right * fn_1_A5D88(),
                   (fn_1_A5DB0() - top) - 1.0e1f, var_f31);
#if VERSION == VERSION_JPN
        sprintf(buf, lbl_1_data_41DE4, loc_B8.words[(s8)tempbyte]);
#else
        sprintf(buf, lbl_1_data_41DE4, loc_B8.words[tempbyte][lbl_801A66B4]);
#endif
        fn_1_138144( (s32)(void*)(buf), lbl_1_bss_8B3A0.unk_94 & 0x40000000);
        return;
    }
    loc_8 = *(struct Copy88 *)(&lbl_1_rodata_26F8);
    (*((0) + loc_8.words)) = 0x9A12;
    *(f32 *)((u8 *)&loc_8 + 4) = 167.0f;
    *(f32 *)((u8 *)&loc_8 + 8) = 38.0f;
    *(f32 *)((u8 *)&loc_8 + 12) = 9.0e1f;
    *(u32 *)((u8 *)&loc_8 + 0x30) = 0xA;
    fn_1_4F734((FontDrawPacket *)&loc_8);
    fn_1_13ABA8(VERSION_SELECT(0x08000000, 0x04000000, 0x08000000));
    fn_1_13C5EC(arg0[0]);
    fn_1_7B558(1, 1, (0.1f * fn_1_A5D88()), 0, (0.8f * fn_1_A5D88()),
               (0.8f * fn_1_A5DB0()), 1.3f);
#if VERSION == VERSION_JPN
    sprintf(buf, rgn_lbl_1_data_409B4, *(u32 *)(lbl_1_data_2BD54 + arg0[0] * 0x18 + lbl_801A66B4 * 4));
#else
    idx = lbl_801A66B4;
    sprintf(buf, fn_1_13F7F8(0x13, idx),
            *(u32 *)(lbl_1_data_2BD54 + arg0[0] * 0x18 + idx * 4));
#endif
    fn_1_138144( (s32)(void*)(buf), lbl_1_bss_8B3A0.unk_94 & 0x40000000);
}

void fn_1_13C5EC(u8 arg0) {
    FontDrawPacket packet;
    s16 group;
    s16 sel;
    s32 y;
    s32 i;
    s16 id;
    s32 selected;
    s32 tick;
    s32 glow;
    f32 t;
    s32 icon;
    s16 idx;
    f32 alpha;
    f32 pulse;

    sel = 0;
    if (lbl_1_bss_960 != 9) {
        fn_1_141C10(arg0);
    }
    id = arg0;
    fn_1_12EF80(id, &group, &sel);
    fn_1_140EE8(arg0, 0, 0);
    if (fn_1_B7C00() != 0) {
        return;
    }
    fn_1_14108C(group, 0x44, 0x78);
    fn_1_141614(id);
    fn_1_141754(0x4D, 0x15C);
    for (i = 0, y = 154; i < 5; i++, y += 82) {
        GXColor hi = {0x00, 0x00, 0x00, 0x00};
        GXColor lo = {0xFF, 0xFF, 0xFF, 0x00};
        selected = (i == sel);
        if (selected) {
            pulse = 40.0f * (1.0f + lbl_8006D188((s32)(65536.0f * (lbl_801A66A0 % 60) / 60.0f)));
            hi.r = hi.g = hi.b = pulse / 2.0f;
        }
        if (!selected) {
            lo.r = lo.g = lo.b = 0xA0;
        }
        if (i == sel) {
            if (((s32)fn_1_40F34()) >= 40) {
                lbl_1_bss_8E3E0 = lbl_1_bss_8E3E0 + 0.3f * (lbl_1_bss_8E3E0 - 41.0f);
                lbl_1_bss_8E3E0 = ((lbl_1_bss_8E3E0 < (0.0f)) ? (0.0f) : ((lbl_1_bss_8E3E0 > (40.0f)) ? (40.0f) : lbl_1_bss_8E3E0));
            } else {
                lbl_1_bss_8E3E0 = 40.0f;
            }
            if ((((s32)fn_1_40F34()) > 75) ? 0 : (((s32)fn_1_40F34()) >= 60)) {
                tick = ((s32)fn_1_40F34()) - 60;
                /* the frame number becomes the angle in place, as `t` does in fn_1_13EF64 */
                t = tick % 30;
                t = 65536.0f * t / 30.0f;
                glow = 255.0f * lbl_8006D188((s32)t);
            } else {
                glow = 0;
            }
            if (((s32)fn_1_40F34()) >= 190) {
                lbl_1_data_41DE8 = lbl_1_data_41DE8 + 0.5f * (0.05f - lbl_1_data_41DE8);
                lbl_1_data_41DE8 = ((lbl_1_data_41DE8 < (0.05f)) ? (0.05f) : ((lbl_1_data_41DE8 > (1.0f)) ? (1.0f) : lbl_1_data_41DE8));
            } else {
                lbl_1_data_41DE8 = 1.0f;
            }
            alpha = (40.0f - lbl_1_bss_8E3E0) / 40.0f;
            packet = *(FontDrawPacket *)lbl_1_rodata_26F8;
            packet.image = 0xA10D;
            packet.x = y - (40.0f + lbl_1_bss_8E3E0);
            packet.y = 366.0f - (40.0f + lbl_1_bss_8E3E0);
            packet.z = 35.0f;
            packet.alpha = alpha;
            fn_1_4F734(&packet);

            packet = *(FontDrawPacket *)lbl_1_rodata_26F8;
            packet.image = 0xA10D;
            packet.x = y + (40.0f + lbl_1_bss_8E3E0);
            packet.y = 366.0f - (40.0f + lbl_1_bss_8E3E0);
            packet.z = 35.0f;
            packet.flags = 0x80007;
            packet.alpha = alpha;
            fn_1_4F734(&packet);

            packet = *(FontDrawPacket *)lbl_1_rodata_26F8;
            packet.image = 0xA10D;
            packet.x = y - (40.0f + lbl_1_bss_8E3E0);
            packet.y = 366.0f + (40.0f + lbl_1_bss_8E3E0);
            packet.z = 35.0f;
            packet.flags = 0x10000D;
            packet.alpha = alpha;
            fn_1_4F734(&packet);

            packet = *(FontDrawPacket *)lbl_1_rodata_26F8;
            packet.image = 0xA10D;
            packet.x = y + (40.0f + lbl_1_bss_8E3E0);
            packet.y = 366.0f + (40.0f + lbl_1_bss_8E3E0);
            packet.z = 35.0f;
            packet.flags = 0x18000F;
            packet.alpha = alpha;
            fn_1_4F734(&packet);

            if (lbl_1_data_41DE8 > 0.060000002f) {
                packet = *(FontDrawPacket *)lbl_1_rodata_26F8;
                packet.image = 0xA10C;
                packet.x = y;
                packet.y = 366.0f;
                packet.z = 35.0f;
                packet.scale_x *= (2.0f - alpha) / lbl_1_data_41DE8;
                packet.scale_y *= (2.0f - alpha) * lbl_1_data_41DE8;
                packet.flags = 10;
                packet.alpha = alpha;
                packet.color_add.r = packet.color_add.g = packet.color_add.b = (((128.0f * (1.0f - lbl_1_data_41DE8) + glow) < (0.0f)) ? (0.0f) : (((128.0f * (1.0f - lbl_1_data_41DE8) + glow) > (255.0f)) ? (255.0f) : (128.0f * (1.0f - lbl_1_data_41DE8) + glow)));
                fn_1_4F734(&packet);
            }
        }
        idx = fn_1_12EF24(group, i);
        if (lbl_1_bss_8B3A0.unk_8C == 0) {
            idx = lbl_1_bss_8B3A0.unk_90;
        }
        icon = lbl_1_data_2B144[lbl_1_data_2B0D4[idx]];

        packet = *(FontDrawPacket *)lbl_1_rodata_26F8;
        packet.x = y;
        packet.y = 366.0f;
        packet.z = 60.0f;
        packet.flags = 10;
        packet.image = 0xA100;
        fn_1_51564(0, 0, 0x48, 0x48, 7, 2);
        fn_1_5158C(&packet, packet.image, (icon - 1) % 7, (icon - 1) / 7);
        packet.color_add = hi;
        packet.color = lo;
        fn_1_4F734(&packet);

        packet = *(FontDrawPacket *)lbl_1_rodata_26F8;
        packet.image = 0xA10E;
        packet.x = y;
        packet.y = 366.0f;
        packet.z = 50.0f;
        packet.color_add = hi;
        packet.flags = 10;
        fn_1_4F734(&packet);

        packet = *(FontDrawPacket *)lbl_1_rodata_26F8;
        packet.image = SEL_IMAGE(0xA12F);
        packet.x = y;
        packet.y = 366.0f;
        packet.z = 40.0f;
        packet.flags = 10;
        fn_1_4F734(&packet);
    }
    if (sel != -1) {
        fn_1_141A80(id);
    }
}

static inline void setTimerColor(GXColor color) {
    fn_1_49514(&color);
}

static const GXColor lbl_1_rodata_8DA0 = {0xFF, 0xE6, 0x00, 0x00};

static const GXColor lbl_1_rodata_8DA4 = {0xFF, 0xFF, 0xFF, 0x00};

static const GXColor lbl_1_rodata_8DA8 = {0xFF, 0x00, 0x00, 0x00};

void fn_1_13D02C(void) {
    s32 v0;
    f32 v12;
    u32 v13;
    u32 v14;
    s32 v20;
    u32 v21;
    f32 v22;
    u32 v23;
    FontDrawPacket loc_38;
    GXColor color, normal, accent, warning;
    GXColor warningStart, warningEnd, normalStart, normalEnd;
    s32 t0;
    s32 t1;
    f32 t3;
    t0 = fn_1_12F258();
    if ((u32)(t0 + 0x10000) != 65535) {
        t1 = fn_1_12F258();
        v0 = (u32)t1 / 60 + 1;
    } else {
        v0 = 0;
    }
    normal = lbl_1_rodata_8DA0;
    accent = lbl_1_rodata_8DA4;
    warning = lbl_1_rodata_8DA8;
    t3 = lbl_8006D188((s32)(65536.0f * (fn_1_12F258() % 60 % 120) / 120.0f));
    v20 = 0;
    if ((lbl_1_bss_8B3A0.unk_94 & 0x40000000) != 0) {
        if (v0 > 99) {
            v13 = 9;
            v14 = 9;
        } else {
            v13 = (v0 / 10) & 0xFF;
            v14 = (v0 % 10) & 0xFF;
        }
        switch (*(s16 *)&(*((u16 *)&lbl_1_bss_962))) {
        case 16: case 24:
            if (v0 < 10) v20 = 1;
            break;
        case 15: case 18: case 19: case 23:
            if (v0 < 6) v20 = 1;
            break;
        case 14:
            if (v0 < 4) v20 = 1;
            break;
        }
        if (v20 != 0) {
            v12 = (1.0f - t3);
            warningEnd = accent;
            warningStart = warning;
            color = fn_1_539CC(&warningStart, &warningEnd, v12);
        } else {
            v12 = (1.0f - t3);
            normalEnd = accent;
            normalStart = normal;
            color = fn_1_539CC(&normalStart, &normalEnd, v12);
        }
        loc_38 = *(FontDrawPacket *)&lbl_1_rodata_26F8;
        loc_38.image = (0x10000 - 25064);
        loc_38.x = 536.0f;
        loc_38.y = 10.0f;
        loc_38.z = 15.0f;
        fn_1_4F734((FontDrawPacket *)&loc_38);
        fn_1_49410();
        v12 = 561.0f;
        fn_1_496FC(v12, 35.0f);
        fn_1_495C8(9);
        fn_1_494DC(37);
        setTimerColor(color);
        v12 = 13.0f;
        fn_1_4954C(v12);
        v21 = (v13 & 0xFF);
        fn_1_4AE0C(lbl_1_data_41DEC, v21);
        fn_1_494DC(38);
        v12 = 561.0f;
        fn_1_496FC(v12, 35.0f);
        setTimerColor(normal);
        v12 = 11.0f;
        fn_1_4954C(v12);
        v12 = 0.3f;
        v22 = (v12 + (0.4f * t3));
        v12 = v22;
        fn_1_495A0(v12);
        fn_1_4AE0C(lbl_1_data_41DEC, v21);
        fn_1_49410();
        v12 = 599.0f;
        fn_1_496FC(v12, 35.0f);
        fn_1_495C8(9);
        fn_1_494DC(37);
        setTimerColor(color);
        v12 = 13.0f;
        fn_1_4954C(v12);
        v23 = (v14 & 0xFF);
        fn_1_4AE0C(lbl_1_data_41DEC, v23);
        fn_1_494DC(38);
        v12 = 599.0f;
        fn_1_496FC(v12, 35.0f);
        setTimerColor(normal);
        v12 = 11.0f;
        fn_1_4954C(v12);
        v12 = v22;
        fn_1_495A0(v12);
        fn_1_4AE0C(lbl_1_data_41DEC, v23);
    }
}

char lbl_1_data_41E1C[0x8] = "NO DATA";
char lbl_1_data_41E24[0xF] = "%02d;%02d<%03d";
#if VERSION == VERSION_USA
char lbl_1_data_41E34[16] = "Very Heavy Load";
char lbl_1_data_41E44[0x9] = "\222\264\217d\227\312\213\211";
#endif

void fn_1_13D460(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    FontDrawPacket setup;
    FontDrawPacket packet;
    s32 total;
    s32 i;
    s32 count;

    setup = *(FontDrawPacket *)&lbl_1_rodata_26F8;
    setup.image = arg3 ? (0x10000 - 0x61FF) : (0x10000 - 0x68F8);
    setup.y = arg1;
    setup.z = 6.0e1f;

    count = arg2 - 0x18;
    packet = setup;
    packet.x = arg0;
    fn_1_51678(&packet, setup.image, 0, 0, 0xC, 4);
    fn_1_4F734(&packet);

    packet = setup;
    total = arg0 + arg2;
    packet.x = total;
    fn_1_51678(&packet, setup.image, 0, 0, 0xC, 4);
    *(u32 *)((u8 *)&packet + 0x30) = 0x80007;
    fn_1_4F734(&packet);

    i = 0;

    while (i < count / fn_1_48690(setup.image)) {
        packet = setup;
        packet.x = arg0 + 0xC + i * fn_1_48690(setup.image);
        fn_1_51678(&packet, setup.image, 0, 4, 0x10, 4);
        fn_1_4F734(&packet);
        i++;
    }

    packet = setup;
    packet.x = arg0 + 0xC + i * fn_1_48690(setup.image);
    fn_1_51678(&packet, setup.image, 0, 4, ((total - 0xC) - packet.x), 4);
    fn_1_4F734(&packet);

    packet = setup;
    packet.x = (arg0 + 0xC);
    packet.z -= 0.1f;
    fn_1_51678(&packet, setup.image, 0xC, 0, 4, 4);
    fn_1_4F734(&packet);
    packet.x += 9.0f;
    fn_1_4F734(&packet);
    packet.x += 19.0f;
    fn_1_4F734(&packet);
    packet.x += 9.0f;
    fn_1_4F734(&packet);

    packet = setup;
    packet.x = (total - 0x34);
    packet.z -= 0.1f;
    fn_1_51678(&packet, setup.image, 0xC, 0, 4, 4);
    fn_1_4F734(&packet);
    packet.x += 9.0f;
    fn_1_4F734(&packet);
    packet.x += 19.0f;
    fn_1_4F734(&packet);
    packet.x += 9.0f;
    fn_1_4F734(&packet);

    if (arg2 > 0x15E) {
        packet = setup;
        packet.x = (arg0 + 0x100);
        packet.z -= 0.1f;
        fn_1_51678(&packet, setup.image, 0xC, 0, 4, 4);
        fn_1_4F734(&packet);
        packet.x += 9.0f;
        fn_1_4F734(&packet);
        packet.x += 19.0f;
        fn_1_4F734(&packet);
        packet.x += 9.0f;
        fn_1_4F734(&packet);
    }
}


// Register the three groups of static display configurations.
static const GXColor lbl_1_rodata_8DC0 = {0x00, 0xFF, 0xFF, 0x00};

static const GXColor lbl_1_rodata_8DC4 = {0x00, 0xFF, 0xFF, 0x00};

static const GXColor lbl_1_rodata_8DC8 = {0x00, 0xFF, 0xFF, 0x00};

void fn_1_13DA0C(void) {
    struct Struct_26F8 config;

    config = (*((const struct Struct_26F8 *)&lbl_1_rodata_26F8));
    config.unk00 = 0x9E1C;
    config.unk04 = 3.2e2f;
    config.unk08 = 172.0f;
    config.unk0C = 3.0e2f;
    config.unk2C = 0.3f;
    *(GXColor *)&config.unk38 = lbl_1_rodata_8DC0;
    config.unk30 = 0xF;
    fn_1_4F734( (FontDrawPacket*)(&config));

    config.unk30 = 0x8000D;
    fn_1_4F734( (FontDrawPacket*)(&config));

    config.unk30 = 0x100007;
    fn_1_4F734( (FontDrawPacket*)(&config));

    config.unk30 = 0x180005;
    fn_1_4F734( (FontDrawPacket*)(&config));

    config = (*((const struct Struct_26F8 *)&lbl_1_rodata_26F8));
    config.unk00 = 0x9E1D;
    config.unk04 = 44.0f;
    config.unk08 = 172.0f;
    config.unk0C = 2.0e2f;
    *(GXColor *)&config.unk38 = lbl_1_rodata_8DC4;
    config.unk2C = 0.3f;
    config.unk30 = 0xD;
    fn_1_4F734( (FontDrawPacket*)(&config));

    config.unk30 = 0x100005;
    fn_1_4F734( (FontDrawPacket*)(&config));

    config = (*((const struct Struct_26F8 *)&lbl_1_rodata_26F8));
    config.unk00 = 0x9E1E;
    config.unk04 = 596.0f;
    config.unk08 = 172.0f;
    config.unk0C = 2.0e2f;
    *(GXColor *)&config.unk38 = lbl_1_rodata_8DC8;
    config.unk2C = 0.3f;
    config.unk30 = 0xF;
    fn_1_4F734( (FontDrawPacket*)(&config));

    config.unk30 = 0x100007;
    fn_1_4F734( (FontDrawPacket*)(&config));
}


static const GXColor lbl_1_rodata_8DD4 = {0x40, 0x40, 0x40, 0x00};

static const GXColor lbl_1_rodata_8DD8 = {0xA0, 0xFF, 0xFF, 0x00};

void fn_1_13DC54(void) {
    FnData data;
    u32 value;

    data = *(FnData *)lbl_1_rodata_26F8;
    *(u32 *)((u8 *)&data + 0) = 0x9E0A;
    *(f32 *)((u8 *)&data + 4) = 53.0f;
    *(f32 *)((u8 *)&data + 8) = 389.0f;
    *(f32 *)((u8 *)&data + 12) = 6.0e1f;
    *(u32 *)((u8 *)&data + 48) = 10;
    fn_1_4F734( (FontDrawPacket*)(&data));

    data = *(FnData *)lbl_1_rodata_26F8;
    *(f32 *)((u8 *)&data + 4) = 587.0f;
    *(f32 *)((u8 *)&data + 8) = 389.0f;
    *(f32 *)((u8 *)&data + 12) = 6.0e1f;
    if (fn_1_B7E98(1) == 0) {
        value = *(u32 *)&lbl_1_rodata_8DD4;
        *(u32 *)((u8 *)&data + 56) = value;
    }

    *(u32 *)((u8 *)&data + 0) = 0x9E0C;
    *(u32 *)((u8 *)&data + 48) = 10;
    fn_1_4F734( (FontDrawPacket*)(&data));
    if (fn_1_B7E98(1) != 0) {
        *(u32 *)((u8 *)&data + 0) = 0x9E26;
        *(u32 *)((u8 *)&data + 56) = *(u32 *)&lbl_1_rodata_8DD8;
        *(f32 *)((u8 *)&data + 44) = 0.65f;
        *(f32 *)((u8 *)&data + 12) += 5.0f;
        fn_1_4F734( (FontDrawPacket*)(&data));
    }
}

typedef struct {
	u32 image;
	f32 x;
	f32 y;
	f32 z;
	u8 pad0[0x1C];
	f32 field_2C;
	u32 flags;
	u8 pad1[4];
	GXColor color;
	u8 color_add[3];
	u8 pad2[0x19];
} fn_1_13DDB8_Packet;


static const GXColor lbl_1_rodata_8DE8 = {0xFF, 0x94, 0x15, 0x00};

static const GXColor lbl_1_rodata_8DEC = {0x00, 0xFF, 0x00, 0x00};

void fn_1_13DDB8(void) {
	fn_1_13DDB8_Packet p;

	p = *(fn_1_13DDB8_Packet *)lbl_1_rodata_26F8;
	p.image = 0x10000 - 25055;
	p.x = 62.0f;
	p.y = 396.0f;
	p.z = 80.0f;
	p.field_2C = 0.3f;
	p.flags = 10;
	p.color = lbl_1_rodata_8DE8;
	p.color_add[0] = p.color_add[1] = p.color_add[2] = 160.0f * (1.0f + lbl_8006D188((s32)(65536.0f * (lbl_801A66A0 % 120) / 120.0f))) / 2.0f;
	p.field_2C = 0.3f;
	fn_1_4F734((FontDrawPacket *)&p);

	if (fn_1_B7E98(1)) {
		p = *(fn_1_13DDB8_Packet *)lbl_1_rodata_26F8;
		p.image = 0x10000 - 25055;
		p.x = 578.0f;
		p.y = 396.0f;
		p.z = 80.0f;
		p.flags = 0x8000A;
		p.color = lbl_1_rodata_8DEC;
		p.color_add[0] = p.color_add[1] = p.color_add[2] = 80.0f * (1.0f + lbl_8006D188((s32)(65536.0f * (lbl_801A66A0 % 120) / 120.0f))) / 2.0f;
		p.field_2C = 0.3f;
		fn_1_4F734((FontDrawPacket *)&p);
	}
}

void fn_1_13E054(s32 x, s32 y) {
    fn_1_13E080(x, y, 0xA204, 31);
}

#if VERSION == VERSION_USA
char lbl_1_data_41E50[11] = "Heavy Load";
char lbl_1_data_41E5C[8] = "\217d\227\312\213\211\000";
char lbl_1_data_41E64[12] = "Medium Load";
char lbl_1_data_41E70[8] = "\222\206\227\312\213\211\000";
char lbl_1_data_41E78[11] = "Light Load";
char lbl_1_data_41E84[8] = "\214y\227\312\213\211\000";
char lbl_1_data_41E8C[16] = "Very Light Load";
char lbl_1_data_41E9C[12] = "\222\264\214y\227\312\213\211\000\000\000";
#elif VERSION == VERSION_PAL
char lbl_1_data_41E34[] = "Very Heavy Load";
char rgn_lbl_1_data_4B98C[] = "Sehr schwer";
char rgn_lbl_1_data_4B998[] = "Tr\350s lourd";
char rgn_lbl_1_data_4B9A4[] = "Muy pesada";
char rgn_lbl_1_data_4B9B0[] = "Carico molto pesante";
char lbl_1_data_41E44[] = "\222\264\217d\227\312\213\211";
char lbl_1_data_41E50[] = "Heavy Load";
char rgn_lbl_1_data_4B9E0[] = "Schwer";
char rgn_lbl_1_data_4B9E8[] = "Lourd";
char rgn_lbl_1_data_4B9F0[] = "Pesada";
char rgn_lbl_1_data_4B9F8[] = "Carico pesante";
char lbl_1_data_41E5C[] = "\217d\227\312\213\211";
char lbl_1_data_41E64[] = "Medium Load";
char rgn_lbl_1_data_4BA1C[] = "Mittelschwer";
char rgn_lbl_1_data_4BA2C[] = "Poids moyen";
char rgn_lbl_1_data_4BA38[] = "Normal";
char rgn_lbl_1_data_4BA40[] = "Carico medio";
char lbl_1_data_41E70[] = "\222\206\227\312\213\211";
char lbl_1_data_41E78[] = "Light Load";
char rgn_lbl_1_data_4BA64[] = "Leicht";
char rgn_lbl_1_data_4BA6C[] = "L\351ger";
char rgn_lbl_1_data_4BA74[] = "Ligera";
char rgn_lbl_1_data_4BA7C[] = "Carico leggero";
char lbl_1_data_41E84[] = "\214y\227\312\213\211";
char lbl_1_data_41E8C[] = "Very Light Load";
char rgn_lbl_1_data_4BAA4[] = "Sehr leicht";
char rgn_lbl_1_data_4BAB0[] = "Tr\350s l\351ger";
char rgn_lbl_1_data_4BABC[] = "Muy ligera";
char rgn_lbl_1_data_4BAC8[] = "Carico molto leggero";
char lbl_1_data_41E9C[] = "\222\264\214y\227\312\213\211";
#else
char lbl_1_data_41E34[] = "Ultra Heavy Class";
char lbl_1_data_41E44[] = "\222\264\217d\227\312\213\211";
char lbl_1_data_41E50[] = "Heavy Class";
char lbl_1_data_41E5C[] = "\217d\227\312\213\211";
char lbl_1_data_41E64[] = "Middle Class";
char lbl_1_data_41E70[] = "\222\206\227\312\213\211";
char lbl_1_data_41E78[] = "Light Class";
char lbl_1_data_41E84[] = "\214y\227\312\213\211";
char lbl_1_data_41E8C[] = "Ultra Light Class";
char lbl_1_data_41E9C[] = "\222\264\214y\227\312\213\211";
#endif


/* fn_1_128E8C's output: the course record (time, machine and its parts) */
typedef struct {
    u8 minutes;
    u8 seconds;
    u16 ms;
    u8 machine[4];  /* [0] machine id (41+ = custom, then three part ids) */
    u8 unk_8;       /* 0-100, the bar position */
    u8 unk_9;       /* cell of the 6x7 sheet at 0xA000 */
    u16 unk_A;
    u8 pad_C[0xC];
    u16 valid;
} RecordTime;


extern void fn_1_128E8C(u8, RecordTime *);
extern void fn_1_52250(const FontDrawPacket *, FontVertex *);
/* retail evaluates the scales before the language argument, so they precede it (same registers);
 * sel_static_disp.c's definitions list them later. Both callees still match with this order. */
/* Parameter order from the call sites: retail evaluates the two scale floats before the
 * language argument, so they precede it (the GPR and FPR argument numbering is unchanged;
 * the definitions still match in this order). */

/* the course record panel at (x, y): with no record (or the default 8'44"287), a box the size of `image`
 * with a centred message; otherwise `image`, the time, the bar, the machine (with its parts when custom)
 * and the cell from unk_9 */
static const GXColor lbl_1_rodata_8DF8 = {0x80, 0x80, 0x80, 0xFF};

static const GXColor lbl_1_rodata_8DFC = {0x00, 0xFF, 0x00, 0xFF};

void fn_1_13E080(s32 x, s32 y, u32 image, s32 height) {
    FontDrawPacket packet;
    RecordTime rec;
    s16 a;
    s16 b;
    s32 row;
    s32 col;
    u8 machine;
    s32 bottom;
    f32 offset;

    fn_1_12EF80(lbl_1_bss_8B3A0.unk_90, &a, &b);
    fn_1_128E8C((a - 6) * 6 + b, &rec);
    if (rec.valid == 0 || (rec.minutes == 8 && rec.seconds == 44 && rec.ms == 287)) {
        packet = *(FontDrawPacket *)lbl_1_rodata_26F8;
        packet.image = 12;
        packet.x = x;
        bottom = y + height;
        packet.y = bottom;
        packet.z = 50.0f;
        packet.color = lbl_1_rodata_8DF8;
        fn_1_50164(&packet, fn_1_48690(image), fn_1_486C4(image), 8.0f, 8.0f);
        fn_1_49410();
        fn_1_494DC(5);
        fn_1_495B0(0x80000000);
        fn_1_49738(fn_1_52250);
        fn_1_49748(5.0f);
        fn_1_495C8(9);
        fn_1_496FC(x + fn_1_48690(image) / 2, bottom + fn_1_486C4(image) / 2);
        fn_1_4AE0C((const char *)&lbl_1_data_41E1C);
        return;
    }

    packet = *(FontDrawPacket *)lbl_1_rodata_26F8;
    packet.image = image;
    packet.x = x;
    packet.y = y + height;
    packet.z = 50.0f;
    fn_1_4F734(&packet);

    packet = *(FontDrawPacket *)lbl_1_rodata_26F8;
    packet.image = 0x9E05;
    packet.flags = 5;
    packet.x = x + 169;
    packet.y = y + 37;
    packet.z = 0.11f;
    fn_1_4F734(&packet);

    packet = *(FontDrawPacket *)lbl_1_rodata_26F8;
    packet.image = 0x9E04;
    packet.flags = 6;
    offset = 24.0f * (rec.unk_8 / 100.0f);
    packet.x = (x + 173) + offset;
    packet.y = y + 36;
    packet.z = 0.09f;
    fn_1_4F734(&packet);

    packet = *(FontDrawPacket *)lbl_1_rodata_26F8;
    packet.image = 0x9E28;
    packet.flags = 5;
    packet.u0 = 0.0f;
    packet.u1 = 1.0f;
    packet.v0 = 0.5f;
    packet.v1 = 0.625f;
    packet.x = x + 62;
    packet.y = y + 59;
    packet.scale_x = 1.0f;
    packet.scale_y = 0.125f;
    packet.z = 0.09f;
    packet.color = lbl_1_rodata_8DFC;
    fn_1_4F734(&packet);

    fn_1_49410();
    fn_1_495B0(0x80000000);
    fn_1_495C8(0);
    fn_1_494DC(0x24);
    fn_1_4954C(0.09f);
    fn_1_4955C(0.86f, 0.86f);
    fn_1_496FC(x + 74, y + 70);
    fn_1_4AE0C((const char *)lbl_1_data_41E24, rec.minutes, rec.seconds, rec.ms);

    machine = rec.machine[0];
    if (machine < 41) {
        packet = *(FontDrawPacket *)lbl_1_rodata_26F8;
        row = machine / 6;
        col = machine % 6;
        packet.image = 0x9E2D;
        packet.flags = 10;
        packet.u0 = 0.16666667f * col;
        packet.u1 = 0.16666667f * (col + 1);
        packet.v0 = 0.14285715f * row;
        packet.v1 = 0.14285715f * (row + 1);
        packet.x = x + 29;
        packet.y = y + 60;
        packet.scale_x = 0.13333334f;
        packet.scale_y = 0.11428572f;
        packet.z = 0.09f;
        fn_1_4F734(&packet);
        fn_1_135D7C(x + 132, y + 45, 10, rec.machine[0], 0.6f, 0.6f,
                    lbl_801A66B4, 0, 0, 6.0f);
    } else {
        packet = *(FontDrawPacket *)lbl_1_rodata_26F8;
        packet.image = 0x9E2D;
        packet.flags = 10;
        packet.u0 = 0.8333334f;
        packet.u1 = 1.0f;
        packet.v0 = 0.8571429f;
        packet.v1 = 1.0f;
        packet.x = x + 29;
        packet.y = y + 60;
        packet.scale_x = 0.13333334f;
        packet.scale_y = 0.11428572f;
        packet.z = 0.09f;
        fn_1_4F734(&packet);
        fn_1_1358BC(x + 132, y + 46, 10, rec.machine[0], 0.49f, 0.49f,
                    lbl_801A66B4, rec.machine[1], rec.machine[2], rec.machine[3], 6.0f);
    }

    packet = *(FontDrawPacket *)lbl_1_rodata_26F8;
    row = rec.unk_9 / 6;
    col = rec.unk_9 % 6;
    packet.image = 0xA000;
    packet.flags = 10;
    packet.u0 = 0.16666667f * col;
    packet.u1 = 0.16666667f * (col + 1);
    packet.v0 = 0.14285715f * row;
    packet.v1 = 0.14285715f * (row + 1);
    packet.x = x + 226;
    packet.y = y + 60;
    packet.scale_x = 0.062222224f;
    packet.scale_y = 0.053333335f;
    packet.z = 0.09f;
    fn_1_4F734(&packet);
}

/* WARNING: compiler-diff device, not original code: the pragma and the two pointer locals. Retail works out the
 * addresses of the two strings on the stack once, at the start, and keeps them in r30 and r29 until their one use
 * each, twelve and twenty-one calls later. MWCC otherwise forms such an address where it is used (`addi r3,r1,40`
 * at the call): 94 diff lines. The passes behind this pragma replace a pointer variable that holds the address of
 * a local by that address; pointer analysis off alone does not stop them. Measured (GC/2.5, the file's compiler):
 * the same 94 lines with the arrays passed directly, and with the drawing of a label or the whole body as an inline
 * function that takes the strings; 94 lines also under GC/1.3.2, 2.0, 2.6 and 2.7.
 * Round 5 also measured, all 94 lines: `register`, const and u8 pointers, casts of `&name`, assigning the pointers after
 * the first call, an array of the two pointers, init through a pointer, and block boundaries (`if (1)`, `switch (0)`,
 * a jump label) between assignment and use; `-opt nopropagation` for the whole file changes 28 other functions.
 * The one-member structs and the two named constants are not needed for the code: `char name[] = "..."` with the
 * same pointers and pragma gives the same instructions. They stay because the constants would lose their names.
 * Compiler log (tools/capture/irolog.py, GC 2.5 build identical to the shipped one, 2026-12-16): the forward is
 * IRO_ExpressionPropagation (`Found expression propagation at 162 from 16` and `228 from 20`). Copy propagation
 * treats only integer and float literals as constants; this pass forwards any expression within one basic block,
 * so only a branch between definition and use keeps the pointer, and retail has none there. */
#pragma opt_propagation off
static const fn_1_13EA9C_Str17 lbl_1_rodata_8E38 = {"\202\262\202\335\202\250\202\251\202\275\202\334\202\253\201\232"};

static const fn_1_13EA9C_Str29 lbl_1_rodata_8E4C = {"\202\261\202\320\202\302\202\266\202\314\202Q\202P\213\211\203\211\203C\203Z\203\223\203X\201\232"};

void fn_1_13EA9C(void *arg0) {
    fn_1_13EA9C_Str17 name = lbl_1_rodata_8E38;
    fn_1_13EA9C_Str29 text = lbl_1_rodata_8E4C;
    FontDrawPacket packet;
    int n;
    char *namep = name.s;
    char *textp = text.s;

    n = fn_1_8623C();

    packet = *(FontDrawPacket *)lbl_1_rodata_26F8;
    packet.image = 12;
    packet.flags = 5;
    packet.x = 360.0f;
    packet.y = 68.0f;
    packet.z = 0.09f;
    fn_1_50164(&packet, 260.0f, 30.0f, 8.0f, 8.0f);

    packet = *(FontDrawPacket *)lbl_1_rodata_26F8;
    packet.image = 0x9E14;
    fn_1_51564(0, 0, 24, 20, 2, 2);
    fn_1_5158C(&packet, packet.image, n % 2, n / 2);
    packet.x = 365.0f;
    packet.y = 83.0f;
    packet.z = 0.08f;
    packet.scale_x *= 0.75f;
    packet.scale_y *= 0.75f;
    packet.flags = 9;
    fn_1_4F734(&packet);

    fn_1_49410();
    fn_1_496FC(388.0f, 83.0f);
    fn_1_495C8(8);
    fn_1_4955C(0.5833333f, 0.5833333f);
    fn_1_4965C(2);
    fn_1_495B0(0x40000000);
    fn_1_49590(0.5f);
    fn_1_4CE48(72.0f, namep);

    packet = *(FontDrawPacket *)lbl_1_rodata_26F8;
    packet.x = 476.0f;
    packet.y = 83.0f;
    packet.z = 0.08f;
    packet.flags = 10;
    packet.image = 0x9500;
    fn_1_53FE4(&packet, 0);

    fn_1_49410();
    fn_1_496FC(488.0f, 83.0f);
    fn_1_495C8(8);
    fn_1_4955C(0.5833333f, 0.5833333f);
    fn_1_4965C(2);
    fn_1_495B0(0x40000000);
    fn_1_49590(0.5f);
    fn_1_4CE48(124.0f, textp);
}
#pragma opt_propagation reset

extern void fn_1_13EE60(s16, s16, void *);
extern void fn_1_13EF64(s16, s16, s16, StatRecord *, s32, GXColor *, FontVertexCallback, f32);

// Build the selected display data unless the caller requested the cached path.
static const GXColor lbl_1_rodata_8E8C = {0xFF, 0xFF, 0x00, 0x00};

void fn_1_13EDDC(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s32 arg4) {
    StatRecord display_data;
    GXColor color;

    if (arg4 != 1) {
        fn_1_13EE60(arg2, arg3, &display_data);
        color = lbl_1_rodata_8E8C;
        fn_1_13EF64(arg0, arg1, 2, &display_data, 0x9e20, &color, 0, 0.5f);
    }
}


extern void fn_1_14F6F8(u8 arg0, u8 arg1, u8 arg2, void *arg3);

void fn_1_13EE60(s16 arg0, s16 arg1, void *arg2) {
    void *base;
    SelMachineEntry *entry;

    if (arg0 >= 0x29) {
        base = fn_1_12F118();
        if (base == fn_1_36AD0()) {
            entry = &((SelMachineEntry *)base)[arg1];
        } else {
            entry = &((SelMachineEntry *)base)[arg0 - 0x29];
        }
        if ((entry->flags & 0x40000000) != 0) {
            fn_1_14F6F8(entry->body, entry->cockpit,
                        entry->booster, arg2);
        } else {
            fn_80008BA8(arg2,
                        &lbl_1_data_28060.entries[entry->image_index],
                        sizeof(MachineParameterRecord));
        }
    } else {
        fn_80008BA8(arg2, &lbl_1_data_28060.entries[arg0],
                    sizeof(MachineParameterRecord));
    }
}


extern f32 lbl_8006D0B4(f32);  /* square root */

static inline f32 stat_clamp(f32 x, f32 lo, f32 hi) {
    f32 r;
    if (x < lo) {
        r = lo;
    } else if (x > hi) {
        r = hi;
    } else {
        r = x;
    }
    return r;
}

void fn_1_13EF64(s16 x, s16 y, s16 z, StatRecord *rec, s32 image, GXColor *colorp, FontVertexCallback callback, f32 alpha) {
    GXColor color;
    FontDrawPacket packet;
    f32 dx;
    f32 dz;
    f32 t;
    f32 a;
    f32 b;
    f32 d;
    f32 len;
    f32 weight;
    f32 h;      /* level from unk_44 */
    f32 left;
    f32 right;
    f32 g;
    f32 w;      /* weight term, then the bottom level */

    color = *colorp;

    t = stat_clamp(rec->unk_44, 0.4f, 1.3f);
    t = (t - 0.4f) / 0.9f;
    t = stat_clamp(t, 0.0f, 1.0f);
    t = 1.0f + 5.0f * (1.0f - t);
    h = stat_clamp(t, 0.0f, 5.0f);

    d = 0.45f - rec->unk_8;
    b = rec->unk_C - 0.1f;
    a = d;
    if (d < 0.0f) {
        a *= 0.25f;
        b *= 0.75f;
    }
    a += 1.0f;
    b += 1.0f;
    a = b * a - 1.0f;
    t = 0.5f + 2.5f * a;
    t = stat_clamp(t, 0.1f, 1.0f);
    left = t;
    if (t < 0.5f) {
        left *= 0.7f;
    }

    left *= 5.0f;
    dx = 0.5f * (rec->unk_54.x + rec->unk_6C.x);
    dz = 0.5f * (rec->unk_6C.z - rec->unk_54.z);
    w = (rec->unk_4 - 700.0f) / 1700.0f;
    g = 1.0f + (rec->unk_20 - 70.0f) / 130.0f;
    len = lbl_8006D0B4(dx * dx + dz * dz);
    weight = rec->unk_4;
    len = weight * len / 9000.0f;
    w = stat_clamp(0.8f * (g - w - len), 0.0f, 1.0f);
    w *= 5.0f;

    t = (weight - 200.0f) / 2800.0f;
    t = stat_clamp(t, 0.0f, 0.75f);
    t = rec->unk_8 * (1.35f - t);
    t = stat_clamp(t, 0.3f, 0.7f);
    t = (t - 0.3f) / 0.39999998f;
    t = stat_clamp(t, 0.0f, 1.0f);
    t = 1.0f + 5.0f * t;
    right = stat_clamp(t, 0.0f, 5.0f);

    if (image == 18) {
        h *= 3.0f;
        left *= 3.0f;
        right *= 3.0f;
    }

    packet = *(FontDrawPacket *)lbl_1_rodata_26F8;
    packet.image = image;
    packet.x = x;
    packet.y = y;
    packet.z = z;
    packet.flags = 0x8000D;
    packet.scale_x = left / 5.0f;
    packet.scale_y = h / 5.0f;
    packet.color = color;
    packet.alpha = alpha;
    if (callback != NULL) {
        packet.vertex_callback = callback;
        packet.flags |= 0x4000000;
    }
    fn_1_4F734(&packet);

    packet = *(FontDrawPacket *)lbl_1_rodata_26F8;
    packet.image = image;
    packet.x = x;
    packet.y = y;
    packet.z = z;
    packet.flags = 15;
    packet.scale_x = right / 5.0f;
    packet.scale_y = h / 5.0f;
    packet.color = color;
    packet.alpha = alpha;
    if (callback != NULL) {
        packet.vertex_callback = callback;
        packet.flags |= 0x4000000;
    }
    fn_1_4F734(&packet);

    packet = *(FontDrawPacket *)lbl_1_rodata_26F8;
    packet.image = image;
    packet.x = x;
    packet.y = y;
    packet.z = z;
    packet.flags = 0x180005;
    packet.scale_x = left / 5.0f;
    packet.scale_y = w / 5.0f;
    packet.color = color;
    packet.alpha = alpha;
    if (callback != NULL) {
        packet.vertex_callback = callback;
        packet.flags |= 0x4000000;
    }
    fn_1_4F734(&packet);

    packet = *(FontDrawPacket *)lbl_1_rodata_26F8;
    packet.image = image;
    packet.x = x;
    packet.y = y;
    packet.z = z;
    packet.flags = 0x100007;
    packet.scale_x = right / 5.0f;
    packet.scale_y = w / 5.0f;
    packet.color = color;
    packet.alpha = alpha;
    if (callback != NULL) {
        packet.vertex_callback = callback;
        packet.flags |= 0x4000000;
    }
    fn_1_4F734(&packet);
}

extern char *strcpy(char *dst, const char *src);
extern u32 lbl_801A6410;
extern void fn_1_46B4(u32 arg0, u32 arg1, const char *arg2, int arg3);
extern s32 fn_1_45D0();
extern void fn_1_FC414(void *arg0, void *arg1);
extern void fn_1_7F3AC(void* object);

typedef struct {
    s16 first;
    u16 pad;
    u32 vals[6];
} fn_1_13F72C_Entry;

typedef struct {
    fn_1_13F72C_Entry e[5];
} EntryTable;

/* A threshold and its label in English, German, French, Spanish, Italian, Japanese. */
typedef struct {
    u32 value;
    char *text[6];
} TextRow;

static const TextRow lbl_1_rodata_8EB4[] = {
#if VERSION != VERSION_PAL
    {0x0AF00000U, {lbl_1_data_41E34, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_41E44}},
    {0x07080000U, {lbl_1_data_41E50, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_41E5C}},
    {0x04B00000U, {lbl_1_data_41E64, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_41E70}},
    {0x03200000U, {lbl_1_data_41E78, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_41E84}},
    {0x00000000U, {lbl_1_data_41E8C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_41E9C}},
#else
    {0x0AF00000U, {lbl_1_data_41E34, rgn_lbl_1_data_4B98C, rgn_lbl_1_data_4B998, rgn_lbl_1_data_4B9A4, rgn_lbl_1_data_4B9B0, lbl_1_data_41E44}},
    {0x07080000U, {lbl_1_data_41E50, rgn_lbl_1_data_4B9E0, rgn_lbl_1_data_4B9E8, rgn_lbl_1_data_4B9F0, rgn_lbl_1_data_4B9F8, lbl_1_data_41E5C}},
    {0x04B00000U, {lbl_1_data_41E64, rgn_lbl_1_data_4BA1C, rgn_lbl_1_data_4BA2C, rgn_lbl_1_data_4BA38, rgn_lbl_1_data_4BA40, lbl_1_data_41E70}},
    {0x03200000U, {lbl_1_data_41E78, rgn_lbl_1_data_4BA64, rgn_lbl_1_data_4BA6C, rgn_lbl_1_data_4BA74, rgn_lbl_1_data_4BA7C, lbl_1_data_41E84}},
    {0x00000000U, {lbl_1_data_41E8C, rgn_lbl_1_data_4BAA4, rgn_lbl_1_data_4BAB0, rgn_lbl_1_data_4BABC, rgn_lbl_1_data_4BAC8, lbl_1_data_41E9C}},
#endif
};

char *fn_1_13F72C(f32 farg0, s16 arg0, char *arg1) {
    EntryTable tbl;
    fn_1_13F72C_Entry* p;
    s16 i;

    tbl = *(const EntryTable*)lbl_1_rodata_8EB4;
    p = tbl.e;
    i = 0;
    while (1) {
        if (farg0 >= p->first) {
            strcpy(arg1, (const char *)(tbl.e[i].vals[arg0]));
            return arg1;
        }
        p++;
        i++;
    }
}

const char *fn_1_13F7F8(s16 arg0, s16 arg1) {
    return (const char *)lbl_1_data_414D8.text[arg0][arg1];
}

// Clear the cached display-resource handles before loading a new selection.
void fn_1_13F81C(void) {
    lbl_1_bss_8E3E4[0] = NULL;
    lbl_1_bss_8E3E4[1] = NULL;
    lbl_1_bss_8E3E4[2] = NULL;
    lbl_1_bss_8E3E4[3] = NULL;
    lbl_1_bss_8E3E4[4] = NULL;
    lbl_1_bss_8E3E4[5] = NULL;
    lbl_1_bss_8E3E4[6] = NULL;
    lbl_1_bss_8E3E4[7] = NULL;
}

// Load the selected display resource, store its handle, and activate it.
void fn_1_13F848(u32 arg0) {
    u32 selected_slot = arg0 & 0xFF;

    lbl_1_bss_8E3E4[selected_slot] =
        (Sig_fn_1_FCFA4_CasObj *)fn_1_45D0(lbl_801A6410, 0x10440, lbl_1_data_419E0, VERSION_SELECT(5369, 5412, 5343));
    fn_1_FC414(lbl_1_bss_8E3E4[selected_slot], (void *)(1));
}

// Resolve a cached display handle from the key's low-byte slot.
Sig_fn_1_FCFA4_CasObj *fn_1_13F8B0(u8 slot) {
    return lbl_1_bss_8E3E4[slot];
}

void fn_1_13F8C4(s32 arg_sp0) {
    s32 temp_r27;
    u8 var_r26;
    void *temp_r4;

    var_r26 = 0;
    while (var_r26 < 8U) {
        temp_r27 = (var_r26 * 4) & 0x3FC;
        temp_r4 = *(void **)((u8 *)lbl_1_bss_8E3E4 + temp_r27);
        if (temp_r4 != NULL) {
            fn_1_46B4(lbl_801A6410, (u32)(temp_r4), (const char *)(&lbl_1_data_419E0), VERSION_SELECT(5387, 5430, 5361));
        }
        *(void **)((u8 *)lbl_1_bss_8E3E4 + temp_r27) = NULL;
        var_r26 += 1;
            }
}

// Clear the cached static-display handles before rebuilding the resource set.
void fn_1_13F948(void) {
    ((u32 *)lbl_1_bss_8E404)[0] = 0;
    ((u32 *)lbl_1_bss_8E404)[1] = 0;
    ((u32 *)lbl_1_bss_8E404)[2] = 0;
    ((u32 *)lbl_1_bss_8E404)[3] = 0;
    ((u32 *)lbl_1_bss_8E404)[4] = 0;
    ((u32 *)lbl_1_bss_8E404)[5] = 0;
    ((u32 *)lbl_1_bss_8E404)[6] = 0;
    ((u32 *)lbl_1_bss_8E404)[7] = 0;
}

// Allocate and initialize the static-display resource for a byte-sized slot.
u32 fn_1_13F974(u32 slot_arg) {
    u32 slot = slot_arg & 0xFF;
    u32* resource_slots = (u32*)lbl_1_bss_8E404;

    resource_slots[slot] =
        fn_1_45D0(lbl_801A6410, 0x440, lbl_1_data_419E0, VERSION_SELECT(5416, 5459, 5390));
    return (u32)fn_80008BEC((void *)resource_slots[slot], 0, 0x440);
}

// Look up the static-display object stored in the caller-selected byte slot.
u32 fn_1_13F9DC(u32 slot) {
    return ((u32*)lbl_1_bss_8E404)[slot & 0xFF];
}

typedef struct {
    char pad[0x3A4];
    u32 unk_3A4;
} FnObject;

// Releases each active static-display object before clearing its slot.
void fn_1_13F9F0(void) {
    u8 slot;

    for (slot = 0; slot < 8; slot++) {
        if (((u32 *)lbl_1_bss_8E404)[slot] != 0) {
            if (((FnObject *)((u32 *)lbl_1_bss_8E404)[slot])->unk_3A4 != 0) {
                fn_1_7F3AC((void *)((u32 *)lbl_1_bss_8E404)[slot]);
            }
            fn_1_46B4(lbl_801A6410, (((u32 *)lbl_1_bss_8E404)[slot]), (const char *)(lbl_1_data_419E0), VERSION_SELECT(5438, 5481, 5412));
        }
        ((u32 *)lbl_1_bss_8E404)[slot] = 0;
    }
}

u32 fn_1_13FA88(s16 arg0) {
    switch (arg0) {
    case 4:
        return 1;
    case 6:
        if (lbl_1_bss_8B3A0.unk_4 == 3) {
            break;
        }
        return 1;
    case 3:
        if (lbl_1_bss_8B3A0.unk_4 == 4) {
            return 1;
        }
        break;
    case 7:
        if (lbl_1_bss_8B3A0.unk_4 == 2) {
            break;
        }
        return 1;
    case 5:
        return 1;
    }
    return 0;
}

int fn_1_13FB24(u32 arg0) {
    switch ((s16)arg0) {
    case 6:
        return 1;
    case 3:
        return 1;
    case 7:
        return 1;
    case 1:
        return 1;
    case 5:
        if (lbl_1_bss_8B3A0.unk_12C != 0) {
            break;
        }
        return 1;
    }
    return 0;
}

extern u32 lbl_801A66A8;
extern void fn_1_495FC(void);
extern u32 fn_1_4DCB8(u32);
extern void fn_1_4953C(u16);
typedef struct {
    char *text[VERSION_SELECT(9, 9, 7)][6];
} Data_lbl_1_rodata_8F40;
/* the words of the settings; Japan's table has no With and Without */
typedef Data_lbl_1_rodata_8F40 PanelWords;
typedef struct {
    char *text[9][6];
} Data_lbl_1_rodata_9018;
typedef struct {
    char *text[4][6];
} Data_lbl_1_rodata_90F0;

#if VERSION == VERSION_USA
char lbl_1_data_41EC8[12] = "Live Camera";
char lbl_1_data_41ED4[16] = "\203\211\203C\203u\203J\203\201\203\211\000\000\000";
char lbl_1_data_41EE4[11] = "Course Map";
char lbl_1_data_41EF0[16] = "\203R\201[\203X\203}\203b\203v\000\000\000";
char lbl_1_data_41F00[3] = "On";
char lbl_1_data_41F04[8] = "\202\240\202\350\000\000\000";
char lbl_1_data_41F0C[4] = "Off";
char lbl_1_data_41F10[8] = "\202\310\202\265\000\000\000";
char lbl_1_data_41F18[5] = "With";
char lbl_1_data_41F20[8] = "Without";
char lbl_1_data_41F28[9] = "Vertical";
char lbl_1_data_41F34[8] = "\202\275\202\304\000\000\000";
char lbl_1_data_41F3C[11] = "Horizontal";
char lbl_1_data_41F48[8] = "\202\346\202\261\000\000\000";
char lbl_1_data_41F50[9] = "Free Run";
char lbl_1_data_41F5C[12] = "\203t\203\212\201[\203\211\203\223\000";
char lbl_1_data_41F68[7] = "LAP(S)";
char lbl_1_data_41F70[8] = "\216\374\211\361\220\224\000";
char lbl_1_data_41F78[9] = "Handicap";
char lbl_1_data_41F84[20] = "\203n\203\223\203f\203B\203L\203\203\203b\203v\000\000\000";
char lbl_1_data_41F98[8] = "Restore";
char lbl_1_data_41FA0[8] = "\225\234\212\210\000\000\000";
char lbl_1_data_41FA8[4] = "CPU";
char lbl_1_data_41FAC[6] = "Class";
char lbl_1_data_41FB4[8] = "\203N\203\211\203X\000";
char lbl_1_data_41FBC[15] = "Fourth Monitor";
char lbl_1_data_41FCC[12] = "4th\203\202\203j\203^\201[";
char lbl_1_data_41FD8[13] = "Split Screen";
char lbl_1_data_41FE8[12] = "\211\346\226\312\225\252\212\204\000\000\000";
char lbl_1_data_41FF4[3] = "OK";
char lbl_1_data_41FF8[7] = "Novice";
char lbl_1_data_42000[11] = "Novice GER";
char lbl_1_data_4200C[11] = "Novice FRA";
char lbl_1_data_42018[11] = "Novice SPA";
char lbl_1_data_42024[11] = "Novice ITA";
char lbl_1_data_42030[12] = "\203m\201[\203r\203X\000\000\000";
char lbl_1_data_4203C[9] = "Standard";
char lbl_1_data_42048[13] = "Standard GER";
char lbl_1_data_42058[13] = "Standard FRA";
char lbl_1_data_42068[13] = "Standard SPA";
char lbl_1_data_42078[13] = "Standard ITA";
char lbl_1_data_42088[16] = "\203X\203^\203\223\203_\201[\203h\000\000\000";
char lbl_1_data_42098[7] = "Expert";
char lbl_1_data_420A0[11] = "Expert GER";
char lbl_1_data_420AC[11] = "Expert FRA";
char lbl_1_data_420B8[11] = "Expert SPA";
char lbl_1_data_420C4[11] = "Expert ITA";
char lbl_1_data_420D0[16] = "\203G\203L\203X\203p\201[\203g\000\000\000";
char lbl_1_data_420E0[7] = "Master";
char lbl_1_data_420E8[11] = "Master GER";
char lbl_1_data_420F4[11] = "Master FRA";
char lbl_1_data_42100[11] = "Master SPA";
char lbl_1_data_4210C[11] = "Master ITA";
#elif VERSION == VERSION_PAL
char lbl_1_data_41EC8[] = "Live Camera";
char rgn_lbl_1_data_4BB18[] = "Live-Kamera";
char rgn_lbl_1_data_4BB24[] = "En direct";
char rgn_lbl_1_data_4BB30[] = "retransmisi\363n";
char rgn_lbl_1_data_4BB40[] = "Visuale dal vivo";
char lbl_1_data_41ED4[] = "\203\211\203C\203u\203J\203\201\203\211";
char lbl_1_data_41EE4[] = "Course Map";
char rgn_lbl_1_data_4BB70[] = "Streckenkarte";
char rgn_lbl_1_data_4BB80[] = "Plan de la course";
char rgn_lbl_1_data_4BB94[] = "mapa circuito";
char rgn_lbl_1_data_4BBA4[] = "Mappa pista";
char lbl_1_data_41EF0[] = "\203R\201[\203X\203}\203b\203v";
char lbl_1_data_41F00[] = "On";
char rgn_lbl_1_data_4BBC4[] = "EIN";
char rgn_lbl_1_data_4BBC8[] = "Marche";
char rgn_lbl_1_data_4BBD0[] = "s\355";
char rgn_lbl_1_data_4BBD4[] = "S\354";
char lbl_1_data_41F04[] = "\202\240\202\350";
char lbl_1_data_41F0C[] = "Off";
char rgn_lbl_1_data_4BBE4[] = "AUS";
char rgn_lbl_1_data_4BBE8[] = "Arr\352t";
char rgn_lbl_1_data_4BBF0[] = "no";
char rgn_lbl_1_data_4BBF4[] = "No";
char lbl_1_data_41F10[] = "\202\310\202\265";
char lbl_1_data_41F18[] = "With";
char rgn_lbl_1_data_4BC08[] = "mit";
char rgn_lbl_1_data_4BC0C[] = "Avec";
char lbl_1_data_41F20[] = "Without";
char rgn_lbl_1_data_4BC1C[] = "ohne";
char rgn_lbl_1_data_4BC24[] = "Sans";
char lbl_1_data_41F28[] = "Vertical";
char rgn_lbl_1_data_4BC38[] = "Vertikal";
char rgn_lbl_1_data_4BC44[] = "Verticale";
char rgn_lbl_1_data_4BC50[] = "vertical";
char lbl_1_data_41F34[] = "\202\275\202\304";
char lbl_1_data_41F3C[] = "Horizontal";
char rgn_lbl_1_data_4BC70[] = "Horizontale";
char rgn_lbl_1_data_4BC7C[] = "horizontal";
char rgn_lbl_1_data_4BC88[] = "Orizzontale";
char lbl_1_data_41F48[] = "\202\346\202\261";
char lbl_1_data_41F50[] = "Free Run";
char rgn_lbl_1_data_4BCA8[] = "Freies Rennen";
char rgn_lbl_1_data_4BCB8[] = "Course libre";
char rgn_lbl_1_data_4BCC8[] = "carrera libre";
char rgn_lbl_1_data_4BCD8[] = "Corsa libera";
char lbl_1_data_41F5C[] = "\203t\203\212\201[\203\211\203\223";
char lbl_1_data_41F68[] = "LAP(S)";
char rgn_lbl_1_data_4BCFC[] = "RUNDE(N)";
char rgn_lbl_1_data_4BD08[] = "Tour(s)";
char rgn_lbl_1_data_4BD10[] = "Vueltas";
char rgn_lbl_1_data_4BD18[] = "Giri:";
char lbl_1_data_41F70[] = "\216\374\211\361\220\224";
char lbl_1_data_41F78[] = "Handicap";
char rgn_lbl_1_data_4BD34[] = "Vantaggio";
char lbl_1_data_41F84[] = "\203n\203\223\203f\203B\203L\203\203\203b\203v";
char lbl_1_data_41F98[] = "Restore";
char rgn_lbl_1_data_4BD5C[] = "Wiederherstellen";
char rgn_lbl_1_data_4BD70[] = "R\351cup\351ration";
char rgn_lbl_1_data_4BD80[] = "Rescate";
char rgn_lbl_1_data_4BD88[] = "Recupero";
char lbl_1_data_41FA0[] = "\225\234\212\210";
char lbl_1_data_41FA8[] = "CPU";
char lbl_1_data_41FAC[] = "Class";
char rgn_lbl_1_data_4BDA8[] = "Klasse";
char rgn_lbl_1_data_4BDB0[] = "CATEGORIE";
char rgn_lbl_1_data_4BDBC[] = "Categor\355a";
char rgn_lbl_1_data_4BDC8[] = "Categoria";
char lbl_1_data_41FB4[] = "\203N\203\211\203X";
char lbl_1_data_41FBC[] = "Fourth Monitor";
char rgn_lbl_1_data_4BDEC[] = "Vierter Monitor";
char rgn_lbl_1_data_4BDFC[] = "4\350me \351cran";
char rgn_lbl_1_data_4BE08[] = "Cuarto monitor";
char rgn_lbl_1_data_4BE18[] = "Quarto monitor";
char lbl_1_data_41FCC[] = "4th\203\202\203j\203^\201[";
char lbl_1_data_41FD8[] = "Split Screen";
char rgn_lbl_1_data_4BE44[] = "Bildschirmteilung";
char rgn_lbl_1_data_4BE58[] = "Division de l'\351cran";
char rgn_lbl_1_data_4BE6C[] = "Dividir pantalla";
char rgn_lbl_1_data_4BE80[] = "Divis. schermo";
char lbl_1_data_41FE8[] = "\211\346\226\312\225\252\212\204";
char lbl_1_data_41FF4[] = "OK";
char rgn_lbl_1_data_4BEA0[] = "O.K.";
char rgn_lbl_1_data_4BEA8[] = "VALE";
char rgn_lbl_1_data_4BEB0[] = "Conferma";
char lbl_1_data_41FF8[] = "Novice";
char lbl_1_data_42000[] = "Einsteiger";
char lbl_1_data_4200C[] = "DEBUTANT";
char lbl_1_data_42018[] = "principiante";
char lbl_1_data_42024[] = "Principiante";
char lbl_1_data_42030[] = "\203m\201[\203r\203X";
char lbl_1_data_4203C[] = "Standard";
char lbl_1_data_42048[] = "Fortgeschrittener";
char lbl_1_data_42058[] = "STANDART";
char lbl_1_data_42068[] = "normal";
char lbl_1_data_42088[] = "\203X\203^\203\223\203_\201[\203h";
char lbl_1_data_42098[] = "Expert";
char lbl_1_data_420A0[] = "Profi";
char lbl_1_data_420AC[] = "EXPERT";
char lbl_1_data_420B8[] = "experto";
char lbl_1_data_420C4[] = "Esperto";
char lbl_1_data_420D0[] = "\203G\203L\203X\203p\201[\203g";
char lbl_1_data_420E0[] = "Master";
char lbl_1_data_420E8[] = "Experte(n)";
char lbl_1_data_420F4[] = "MAITRE";
char lbl_1_data_42100[] = "campe\363n";
char lbl_1_data_4210C[] = "Campione";
#else
char lbl_1_data_41EC8[] = "Live Camera";
char lbl_1_data_41ED4[] = "\203\211\203C\203u\203J\203\201\203\211";
char lbl_1_data_41EE4[] = "Map";
char lbl_1_data_41EF0[] = "\203R\201[\203X\203}\203b\203v";
char lbl_1_data_41F00[] = "On";
char lbl_1_data_41F04[] = "\202\240\202\350";
char lbl_1_data_41F0C[] = "Off";
char lbl_1_data_41F10[] = "\202\310\202\265";
char lbl_1_data_41F28[] = "Virtical";
char lbl_1_data_41F34[] = "\202\275\202\304";
char lbl_1_data_41F3C[] = "Hrizontal";
char lbl_1_data_41F48[] = "\202\346\202\261";
char lbl_1_data_41F50[] = "FreeRun";
char lbl_1_data_41F5C[] = "\203t\203\212\201[\203\211\203\223";
char lbl_1_data_41F68[] = "Laps";
char lbl_1_data_41F70[] = "\216\374\211\361\220\224";
char lbl_1_data_41F78[] = "Handicap";
char lbl_1_data_41F84[] = "\203n\203\223\203f\203B\203L\203\203\203b\203v";
char lbl_1_data_41F98[] = "Rivive";
char lbl_1_data_41FA0[] = "\225\234\212\210";
char lbl_1_data_41FA8[] = "CPU";
char rgn_lbl_1_data_40B80[] = "Enemy Num";
char lbl_1_data_41FAC[] = "CPU Level";
char lbl_1_data_41FB4[] = "\203N\203\211\203X";
char lbl_1_data_41FBC[] = "Blank Screen";
char lbl_1_data_41FCC[] = "4th\203\202\203j\203^\201[";
char lbl_1_data_41FD8[] = "Split Type";
char lbl_1_data_41FE8[] = "\211\346\226\312\225\252\212\204";
char lbl_1_data_41FF4[] = "OK";
char lbl_1_data_41FF8[] = "Novice";
char lbl_1_data_42000[] = "Novice GER";
char lbl_1_data_4200C[] = "Novice FRA";
char lbl_1_data_42018[] = "Novice SPA";
char lbl_1_data_42024[] = "Novice ITA";
char lbl_1_data_42030[] = "\203m\201[\203r\203X";
char lbl_1_data_4203C[] = "Standard";
char lbl_1_data_42048[] = "Standard GER";
char lbl_1_data_42058[] = "Standard FRA";
char lbl_1_data_42068[] = "Standard SPA";
char lbl_1_data_42078[] = "Standard ITA";
char lbl_1_data_42088[] = "\203X\203^\203\223\203_\201[\203h";
char lbl_1_data_42098[] = "Expert";
char lbl_1_data_420A0[] = "Expert GER";
char lbl_1_data_420AC[] = "Expert FRA";
char lbl_1_data_420B8[] = "Expert SPA";
char lbl_1_data_420C4[] = "Expert ITA";
char lbl_1_data_420D0[] = "\203G\203L\203X\203p\201[\203g";
char lbl_1_data_420E0[] = "Master";
char lbl_1_data_420E8[] = "Master GER";
char lbl_1_data_420F4[] = "Master FRA";
char lbl_1_data_42100[] = "Master SPA";
char lbl_1_data_4210C[] = "Master ITA";
#endif

static inline s16 fn_1_13FB8C_hidden(s16 row, Obj_1_bss_8B3A0 *state) {
    switch (row) {
    case 6: return 1;
    case 3: return 1;
    case 7: return 1;
    case 1: return 1;
    case 5: if (state->unk_12C == 0) return 1;
    default: return 0;
    }
}
static inline s16 fn_1_13FB8C_hidden0(s16 row, Obj_1_bss_8B3A0 *state) {
    switch (row) {
    case 4: return 1;
    case 6: if (state->unk_4 != 3) return 1; break;
    case 3: if (state->unk_4 == 4) return 1; break;
    case 7: if (state->unk_4 != 2) return 1; break;
    case 5: return 1;
    }
    return 0;
}
/* REVIEW NOTE: PANEL_MAX is inferred. Retail evaluates the clamped quotient again at each use, which a
   macro argument does and an inline function does not; fn_1_14083C has the same pair. */
#define PANEL_MAX(a, b) ((a) > (b) ? (a) : (b))
#define PANEL_CLAMP(v,lo,hi) ((v) < (lo) ? (lo) : ((v) > (hi) ? (hi) : (v)))
/* An offset into this file's .data, whose text before here differs in size */
#define PANEL_TEXT(offset) ((offset) + VERSION_SELECT(0, (offset) >= 0x11CC ? 0x11EC : 0xE98, (offset) >= 0x11CC ? -0x70 : -0x84))
#define PRINT_VALUE(n) fn_1_4AE0C((char *)&p_lbl_1_data_40F58[PANEL_TEXT(0xe8c)], values.text[n][lbl_801A66B4])
/* PAL keeps the longer words of its languages to a width */
#if VERSION == VERSION_PAL
#define PRINT_FIT(width, text) fn_1_4CF3C(width, (char *)&p_lbl_1_data_40F58[PANEL_TEXT(0xe8c)], text)
#else
#define PRINT_FIT(width, text) fn_1_4AE0C((char *)&p_lbl_1_data_40F58[PANEL_TEXT(0xe8c)], text)
#endif
#define PRINT_WORD(n) PRINT_FIT(124.0f, values.text[n][lbl_801A66B4])

char lbl_1_data_42118[28] = "\203}\203X\203^\201[\000\000\000\000%s \000\201\243\000\000%02d";

static const Data_lbl_1_rodata_8F40 lbl_1_rodata_8F40 = {{
#if VERSION != VERSION_PAL
    {lbl_1_data_41EC8, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_41ED4},
    {lbl_1_data_41EE4, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_41EF0},
    {lbl_1_data_41F00, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_41F04},
    {lbl_1_data_41F0C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_41F10},
#endif
#if VERSION == VERSION_USA
    {lbl_1_data_41F18, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_41F04},
    {lbl_1_data_41F20, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_41F10},
#endif
#if VERSION != VERSION_PAL
    {lbl_1_data_41F28, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_41F34},
    {lbl_1_data_41F3C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_41F48},
    {lbl_1_data_41F50, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_41F5C},
#else
    {lbl_1_data_41EC8, rgn_lbl_1_data_4BB18, rgn_lbl_1_data_4BB24, rgn_lbl_1_data_4BB30, rgn_lbl_1_data_4BB40, lbl_1_data_41ED4},
    {lbl_1_data_41EE4, rgn_lbl_1_data_4BB70, rgn_lbl_1_data_4BB80, rgn_lbl_1_data_4BB94, rgn_lbl_1_data_4BBA4, lbl_1_data_41EF0},
    {lbl_1_data_41F00, rgn_lbl_1_data_4BBC4, rgn_lbl_1_data_4BBC8, rgn_lbl_1_data_4BBD0, rgn_lbl_1_data_4BBD4, lbl_1_data_41F04},
    {lbl_1_data_41F0C, rgn_lbl_1_data_4BBE4, rgn_lbl_1_data_4BBE8, rgn_lbl_1_data_4BBF0, rgn_lbl_1_data_4BBF4, lbl_1_data_41F10},
    {lbl_1_data_41F18, rgn_lbl_1_data_4BC08, rgn_lbl_1_data_4BC0C, rgn_lbl_1_data_4BBD0, rgn_lbl_1_data_4BBD4, lbl_1_data_41F04},
    {lbl_1_data_41F20, rgn_lbl_1_data_4BC1C, rgn_lbl_1_data_4BC24, rgn_lbl_1_data_4BBF0, rgn_lbl_1_data_4BBF4, lbl_1_data_41F10},
    {lbl_1_data_41F28, rgn_lbl_1_data_4BC38, rgn_lbl_1_data_4BC44, rgn_lbl_1_data_4BC50, rgn_lbl_1_data_4BC44, lbl_1_data_41F34},
    {lbl_1_data_41F3C, lbl_1_data_41F3C, rgn_lbl_1_data_4BC70, rgn_lbl_1_data_4BC7C, rgn_lbl_1_data_4BC88, lbl_1_data_41F48},
    {lbl_1_data_41F50, rgn_lbl_1_data_4BCA8, rgn_lbl_1_data_4BCB8, rgn_lbl_1_data_4BCC8, rgn_lbl_1_data_4BCD8, lbl_1_data_41F5C},
#endif
}};

static const Data_lbl_1_rodata_9018 lbl_1_rodata_9018 = {{
#if VERSION != VERSION_PAL
    {lbl_1_data_41F68, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_41F70},
    {lbl_1_data_41F78, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_41F84},
    {lbl_1_data_41F98, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_41FA0},
    {lbl_1_data_41FA8, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_41FA8},
#endif
#if VERSION == VERSION_USA
    {lbl_1_data_41FA8, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_41FA8},
#endif
#if VERSION == VERSION_JPN
    {rgn_lbl_1_data_40B80, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_41FA8},
#endif
#if VERSION != VERSION_PAL
    {lbl_1_data_41FAC, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_41FB4},
    {lbl_1_data_41FBC, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_41FCC},
    {lbl_1_data_41FD8, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_41FE8},
    {lbl_1_data_41FF4, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_4122C, lbl_1_data_41FF4},
#else
    {lbl_1_data_41F68, rgn_lbl_1_data_4BCFC, rgn_lbl_1_data_4BD08, rgn_lbl_1_data_4BD10, rgn_lbl_1_data_4BD18, lbl_1_data_41F70},
    {lbl_1_data_41F78, lbl_1_data_41F78, lbl_1_data_41F78, lbl_1_data_41F78, rgn_lbl_1_data_4BD34, lbl_1_data_41F84},
    {lbl_1_data_41F98, rgn_lbl_1_data_4BD5C, rgn_lbl_1_data_4BD70, rgn_lbl_1_data_4BD80, rgn_lbl_1_data_4BD88, lbl_1_data_41FA0},
    {lbl_1_data_41FA8, lbl_1_data_41FA8, lbl_1_data_41FA8, lbl_1_data_41FA8, lbl_1_data_41FA8, lbl_1_data_41FA8},
    {lbl_1_data_41FA8, lbl_1_data_41FA8, lbl_1_data_41FA8, lbl_1_data_41FA8, lbl_1_data_41FA8, lbl_1_data_41FA8},
    {lbl_1_data_41FAC, rgn_lbl_1_data_4BDA8, rgn_lbl_1_data_4BDB0, rgn_lbl_1_data_4BDBC, rgn_lbl_1_data_4BDC8, lbl_1_data_41FB4},
    {lbl_1_data_41FBC, rgn_lbl_1_data_4BDEC, rgn_lbl_1_data_4BDFC, rgn_lbl_1_data_4BE08, rgn_lbl_1_data_4BE18, lbl_1_data_41FCC},
    {lbl_1_data_41FD8, rgn_lbl_1_data_4BE44, rgn_lbl_1_data_4BE58, rgn_lbl_1_data_4BE6C, rgn_lbl_1_data_4BE80, lbl_1_data_41FE8},
    {lbl_1_data_41FF4, rgn_lbl_1_data_4BEA0, lbl_1_data_41FF4, rgn_lbl_1_data_4BEA8, rgn_lbl_1_data_4BEB0, lbl_1_data_41FF4},
#endif
}};

static const Data_lbl_1_rodata_90F0 lbl_1_rodata_90F0 = {{
    {lbl_1_data_41FF8, lbl_1_data_42000, lbl_1_data_4200C, lbl_1_data_42018, lbl_1_data_42024, lbl_1_data_42030},
#if VERSION != VERSION_PAL
    {lbl_1_data_4203C, lbl_1_data_42048, lbl_1_data_42058, lbl_1_data_42068, lbl_1_data_42078, lbl_1_data_42088},
#else
    {lbl_1_data_4203C, lbl_1_data_42048, lbl_1_data_42058, lbl_1_data_42068, lbl_1_data_4203C, lbl_1_data_42088},
#endif
    {lbl_1_data_42098, lbl_1_data_420A0, lbl_1_data_420AC, lbl_1_data_420B8, lbl_1_data_420C4, lbl_1_data_420D0},
    {lbl_1_data_420E0, lbl_1_data_420E8, lbl_1_data_420F4, lbl_1_data_42100, lbl_1_data_4210C, lbl_1_data_42118},
}};

void fn_1_13FB8C(u32 arg0, u32 arg1, s32 width, s32 height, s32 arg4, f32 arg5) {
    u8 *p_lbl_1_data_40F58;
    PanelWords values;
    Data_lbl_1_rodata_9018 labels;
    Data_lbl_1_rodata_90F0 choices;
    char *(*labelRow)[6];
    s32 valueX;
    s16 row;
    s16 originX;
    s16 originY;
    f32 selectedAlpha;
    f32 arrowLeft;
    f32 arrowRight;
    f32 arrowOffset;
    f32 scale;
    f32 alpha;
    f32 half;
    f32 delta;
    u32 oldFont;
    Obj_1_bss_8B3A0 *state;
    p_lbl_1_data_40F58 = (u8 *)&lbl_1_data_40F58;
    values = *(const PanelWords *)&lbl_1_rodata_8F40;
    labels = lbl_1_rodata_9018;
    choices = lbl_1_rodata_90F0;
    alpha = 1.0f;
    scale = 0.8f;
    originX = arg0 + 21 - (s16)width / 2;
    originY = arg1 + 21 - (s16)height / 2;
#if VERSION != VERSION_JPN
    if ((s32)lbl_801A66B4 != 5) scale = 0.73333335f;
#endif
    if ((lbl_1_bss_8B3A0.unk_140 & 0x80000000) && (lbl_1_bss_8B3A0.unk_140 & 0x20)) {
        half = lbl_1_bss_8B3A0.unk_148 / 2.0f;
        if (lbl_1_bss_8B3A0.unk_140 & 2) {
            alpha = PANEL_CLAMP(PANEL_MAX(lbl_1_bss_8B3A0.unk_146 - half, 0.0f) / half, 0.0f, 1.0f);
        } else if (lbl_1_bss_8B3A0.unk_140 & 1) {
            alpha = 1.0f - PANEL_CLAMP(lbl_1_bss_8B3A0.unk_146 / half, 0.0f, 1.0f);
        }
    } else if (lbl_1_bss_8B3A0.unk_0 == -1) {
        return;
    }
    fn_1_49410();
    fn_1_495FC();
    fn_1_495B0(0x80000000);
    fn_1_4965C(2);
    fn_1_4955C(scale, scale);
    fn_1_495A0(alpha);
    fn_1_4954C(arg5);
    labelRow = labels.text;
    state = (Obj_1_bss_8B3A0 *)&lbl_1_bss_8B3A0;
    arrowOffset = 12.0f * scale;
    selectedAlpha = 0.5f * alpha;
    arrowLeft = (originX + 158) + arrowOffset;
    arrowRight = (originX + 301) + arrowOffset;
    valueX = originX + 238;
    for (row = 0; row < 9; labelRow++, row++) {
        GXColor color = {0xFF, 0xFF, 0xFF, 0x00};
        fn_1_49514(&color);
        if (row == state->unk_92) {
            FontDrawPacket packet;
            packet = *(FontDrawPacket *)lbl_1_rodata_26F8;
            packet.image = 18;
            packet.x = (s16)arg0;
            packet.y = (originY - 2);
            packet.z = 0.010009999f;
            packet.flags = 6;
            packet.scale_x *= 44.0f;
            packet.scale_y *= 3.0f;
            packet.color.r = (52.0f + (27.0f * lbl_8006D188((s32)(16384.0f + (65536.0f * (lbl_801A66A8 % 60)) / 60.0f))));
            packet.color.g = (112.0f + (47.0f * lbl_8006D188((s32)(16384.0f + (65536.0f * (lbl_801A66A8 % 60)) / 60.0f))));
            packet.color.b = (112.0f + (47.0f * lbl_8006D188((s32)(16384.0f + (65536.0f * (lbl_801A66A8 % 60)) / 60.0f))));
            packet.alpha = selectedAlpha;
            fn_1_4F734(&packet);
        }
        if (arg4 == 1 && fn_1_13FB8C_hidden(row, state) && row != 5) continue;
        if (arg4 == 0 && fn_1_13FB8C_hidden0(row, state)) continue;
        if (row == 8) {
            fn_1_496FC((s16)arg0, originY);
            fn_1_495C8(1);
            fn_1_4AE0C((char *)&p_lbl_1_data_40F58[PANEL_TEXT(0x11cc)], (*labelRow)[lbl_801A66B4]);
        } else {
            if (arg4 == 1 && fn_1_13FB8C_hidden(row, state) && row == 5) {
                GXColor disabledColor = {0x80, 0x80, 0x80, 0x00};
                fn_1_49514(&disabledColor);
            }
            fn_1_496FC(originX, originY);
            fn_1_495C8(0);
#if VERSION == VERSION_PAL
            fn_1_4CF3C(155.0f, (char *)&p_lbl_1_data_40F58[PANEL_TEXT(0x11cc)], (*labelRow)[lbl_801A66B4]);
#else
            fn_1_4AE0C((char *)&p_lbl_1_data_40F58[PANEL_TEXT(0x11cc)], (*labelRow)[lbl_801A66B4]);
#endif
            {
                alpha = originY + arrowOffset;
                fn_1_496FC(arrowLeft, alpha);
                oldFont = fn_1_4DCB8(10);
                fn_1_4953C(0x4444);
                fn_1_4AE0C((char *)&p_lbl_1_data_40F58[PANEL_TEXT(0x11d0)]);
                fn_1_4DCB8(oldFont);
                fn_1_496FC(arrowRight, alpha);
                oldFont = fn_1_4DCB8(10);
                fn_1_4953C(0xbbbb);
                fn_1_4AE0C((char *)&p_lbl_1_data_40F58[PANEL_TEXT(0x11d0)]);
                fn_1_4DCB8(oldFont);
                fn_1_4953C(0);
            }
        }
        fn_1_496FC(valueX, originY);
        fn_1_495C8(1);
#if VERSION == VERSION_PAL
        if ((s32)lbl_801A66B4 != 5) {
            fn_1_49590(0.5f);
        }
#endif
        switch (row) {
        case 4:
            fn_1_4AE0C((char *)&p_lbl_1_data_40F58[PANEL_TEXT(0x11d4)], state->unk_12C);
            break;
        case 6:
            if (state->unk_12E == 0) PRINT_WORD(0);
            else PRINT_WORD(1);
            break;
        case 3:
            if (state->unk_130 == 0) PRINT_VALUE(VERSION_SELECT(5, 5, 3));
            else PRINT_VALUE(VERSION_SELECT(4, 4, 2));
            break;
        case 1:
            if (state->unk_132 == 0) PRINT_VALUE(3);
            else PRINT_VALUE(2);
            break;
        case 7:
            if (state->unk_134 == 0) PRINT_WORD(VERSION_SELECT(7, 7, 5));
            else PRINT_WORD(VERSION_SELECT(6, 6, 4));
            break;
        case 2:
            if (arg4 == 1) {
                if (state->unk_136 == 0) PRINT_VALUE(3);
                else PRINT_VALUE(2);
            } else {
                if (state->unk_138 == 0) PRINT_VALUE(3);
                else PRINT_VALUE(2);
            }
            break;
        case 0:
            if (arg4 == 1) {
                s16 count = state->unk_13A;
                if (count == 0) PRINT_WORD(VERSION_SELECT(8, 8, 6));
                else fn_1_4AE0C((char *)&p_lbl_1_data_40F58[PANEL_TEXT(0x11d4)], count);
            } else fn_1_4AE0C((char *)&p_lbl_1_data_40F58[PANEL_TEXT(0x11d4)], state->unk_13C);
            break;
        case 5:
            PRINT_FIT(124.0f, choices.text[state->unk_8][lbl_801A66B4]);
            break;
        }
        originY += 23;
    }
}

#if VERSION == VERSION_JPN
char rgn_lbl_1_data_40D74[] = "\223\357\210\325\223x\201F";
char rgn_lbl_1_data_40D80[] = "Difficulty:";
#endif
u32 lbl_1_data_42194 = 0x819A0000U;

extern const f32 lbl_1_rodata_85F0, lbl_1_rodata_8A30;

#define CLAMP(x) ((x) < 0.0f ? 0.0f : (x) > 1.0f ? 1.0f : (x))
#define MAXF(a, b) ((a) > (b) ? (a) : (b))
/* REVIEW NOTE: the clamps are inferred. The first rate is worked out once (stat_clamp); the others are
   worked out again at each use (the macros). */

static const GXColor lbl_1_rodata_9170 = {0x00, 0x00, 0x00, 0x00};

void fn_1_14083C(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, f32 arg5, f32 arg6) {
    FontDrawPacket packet;
    f32 rate;
    f32 half;
    f32 width;
    f32 inner;
    f32 fade;

    rate = 1.0f;
    if (lbl_1_bss_8B3A0.unk_140 & 0x80000000) {
        half = lbl_1_bss_8B3A0.unk_148 / 2.0f;
        if (lbl_1_bss_8B3A0.unk_140 & 2) {
            rate = stat_clamp(lbl_1_bss_8B3A0.unk_146 / half, 0.0f, 1.0f);
        } else if (lbl_1_bss_8B3A0.unk_140 & 1) {
            rate = 1.0f - CLAMP(MAXF(lbl_1_bss_8B3A0.unk_146 - half, 0.0f) / half);
        }
    } else if (lbl_1_bss_8B3A0.unk_0 == -1) {
        return;
    }
    packet = *(FontDrawPacket *)lbl_1_rodata_26F8;
    packet.image = 0xA109;
    packet.x = (s16)arg0;
    packet.y = (s16)arg1;
    packet.z = arg5;
    width = (s16)arg2 * rate;
    fade = width / 96.0f;
    packet.alpha = arg6 * CLAMP(fade);
    packet.flags = arg4;
    fn_1_50164(&packet, MAXF(width, 97.0f), MAXF(((s16)arg3 * rate), 57.0f), 44.0f, 28.0f);

    packet = *(FontDrawPacket *)lbl_1_rodata_26F8;
    packet.image = 18;
    packet.x = (s16)arg0;
    packet.y = (s16)arg1;
    packet.z = 0.5f + arg5;
    packet.flags = arg4;
    inner = 0.99f * width;
    packet.alpha = 0.64705884f * CLAMP(inner / 96.0f);
    *(GXColor *)&packet.color = lbl_1_rodata_9170;
    fn_1_50164(&packet, MAXF(inner, 96.0f), MAXF(0.9f * ((s16)arg3 * rate), 56.0f), 2.0f, 2.0f);

    packet = *(FontDrawPacket *)lbl_1_rodata_26F8;
    packet.image = 0xA109;
    packet.flags = 6;
    packet.x = (s16)arg0;
    packet.y = (s16)arg1 - MAXF(((s16)arg3 * rate), 57.0f) / 2.0f;
    packet.z = arg5 - 1e-6f;
    packet.alpha = arg6 * CLAMP(fade);
    fn_1_51678(&packet, packet.image, 68, 0, 8, 28);
    fn_1_4F734(&packet);

    packet = *(FontDrawPacket *)lbl_1_rodata_26F8;
    packet.image = 0xA109;
    packet.flags = 14;
    packet.x = (s16)arg0;
    packet.y = (s16)arg1 + MAXF(((s16)arg3 * rate), 57.0f) / 2.0f;
    packet.z = arg5 - 1e-6f;
    packet.alpha = arg6 * CLAMP(fade);
    fn_1_51678(&packet, packet.image, 68, 64, 8, 28);
    fn_1_4F734(&packet);
}


const u32 lbl_1_rodata_9194[10] = {
    0x0000A400U, 0x0000A400U, 0x0000A500U, 0x0000A600U, 0x0000A700U, 0x0000A800U, 0x0000A900U, 0x0000AA00U, 0x0000AB00U, 0x0000AC00U
};

void fn_1_140EE8(u8 arg0, int arg1, int arg2) {
    u32 choices[10];
    FontDrawPacket obj = *(FontDrawPacket *)lbl_1_rodata_26F8;
    int index;
    if (arg2 != 0) {
        choices[0] = lbl_1_rodata_9194[0];
        choices[1] = lbl_1_rodata_9194[1];
        choices[2] = lbl_1_rodata_9194[2];
        choices[3] = lbl_1_rodata_9194[3];
        choices[4] = lbl_1_rodata_9194[4];
        choices[5] = lbl_1_rodata_9194[5];
        choices[6] = lbl_1_rodata_9194[6];
        choices[7] = lbl_1_rodata_9194[7];
        choices[8] = lbl_1_rodata_9194[8];
        choices[9] = lbl_1_rodata_9194[9];
        index = arg0 - 0x24;
        obj.image = choices[index < 0 ? 0 : index > 9 ? 9 : index];
    } else {
        obj.image = lbl_1_rodata_85AC[lbl_1_data_2B144[lbl_1_data_2B0D4[arg0]]];
    }
    obj.x = 3.2e2f;
    obj.y = 2.4e2f;
    if (arg1 == 0) {
        obj.color.b = 0xB4;
        obj.color.g = 0xB4;
        obj.color.r = 0xB4;
    }
    obj.alpha = 0.8f;
    obj.flags = 10;
    if (fn_1_A5DC4() || arg1 != 0) {
        obj.scale_x *= 1.34f;
        obj.scale_y *= 1.34f;
    }
    fn_1_4E724(&obj);
}

typedef struct {
    u32 words[11];
} U32x11;

extern int fn_1_4F734(FontDrawPacket *);

static const u32 lbl_1_rodata_91C0[11] = {
    0x0000A102U, 0x0000A102U, 0x0000A103U, 0x0000A104U, 0x0000A105U, 0x0000A106U, 0x0000A106U, 0x0000A106U, 0x0000A106U, 0x0000A102U, 0x0000A102U
};

void fn_1_14108C(s16 arg0, s32 arg1, s32 arg2) {
    U32x11 ids;
    FontDrawPacket packet;
    f32 v;

    ids = *(U32x11 *)lbl_1_rodata_91C0;

    packet = *(FontDrawPacket *)lbl_1_rodata_26F8;
    packet.image = ids.words[arg0];
    packet.x = arg1;
    packet.y = arg2;
    packet.z = 5.0e1f;
    packet.scale_x *= 0.58f;
    packet.scale_y *= 0.58f;
    packet.flags = 10;
    fn_1_4F734(&packet);

    v = 6.4e2f - arg1;
    packet.x = v;
    fn_1_4F734(&packet);

    packet = *(FontDrawPacket *)lbl_1_rodata_26F8;
    packet.image = 0x10000 - 0x5EF7;
    packet.x = arg1;
    packet.y = arg2;
    packet.z = 6.0e1f;
    packet.scale_x *= 0.47f;
    packet.scale_y *= 0.58f;
    packet.flags = 10;
    fn_1_4F734(&packet);

    packet.x = v;
    fn_1_4F734(&packet);

    fn_1_141338(arg0, arg1, arg2, 0x2D, 0.58f);
    fn_1_141338(arg0, (s32)v, arg2, 0x2D, 0.58f);
}

// Pass through the caller's arguments and append the default scale factor.
void fn_1_141338(u8 arg0, u32 arg1, u32 arg2, u32 arg3, f32 arg4) {
    fn_1_141360(arg0, arg1, arg2, arg3, arg4, 1.0f);
}


static const Tbl lbl_1_rodata_91F4 = {{
    {0xFF, 0x83, 0xF2, 0x00},
    {0x00, 0xCA, 0xFF, 0x00},
    {0x00, 0xF0, 0xAE, 0x00},
    {0xF0, 0xEC, 0xAA, 0x00},
    {0xD4, 0x18, 0x93, 0x00}
}};

void fn_1_141360(u8 arg0, s32 arg1, s32 arg2, s32 arg3, f32 arg4, f32 arg5)
{
    Tbl tbl;
    fn_1_141360_Pkt pkt;
    s32 idx;
    s32 j;
    f32 v;

    tbl = lbl_1_rodata_91F4;
    j = (arg0 & 0xFF) - 1;
    if (j < 0) {
        idx = 0;
    } else {
        idx = 4;
        if ((u32)j <= 4) {
            idx = j;
        }
    }
    v = arg5 * (0.55f + 0.1f * (1.0f + lbl_8006D188((s32)(65536.0f * (lbl_801A66A0 % 4) / 4.0f))) / 2.0f);
    pkt = (*((fn_1_141360_Pkt *)&lbl_1_rodata_26F8));
    pkt.f00 = SEL_IMAGE(0x10000 - 0x5EEE);
    pkt.f04 = arg1;
    pkt.f08 = arg2;
    pkt.f0C = arg3;
    pkt.f10 = pkt.f10 * arg4;
    pkt.f14 = pkt.f14 * arg4;
    pkt.f38 = (v * tbl.e[(u8)idx].a);
    pkt.f39 = (v * tbl.e[(u8)idx].b);
    pkt.f3A = (v * tbl.e[(u8)idx].c);
    pkt.f30 = 0x4000000 + 0xA;
    pkt.f50 = (u32)fn_1_52718;
    fn_1_4F734( (FontDrawPacket*)(fn_1_141360_Pkt *)(&pkt));
}


void fn_1_141614(s16 arg0) {
    fn_1_49410();
    fn_1_494DC(8);
    fn_1_49738(fn_1_5233C);
    fn_1_49748(0.0f);
    fn_1_495B0(1u << 31);
    fn_1_495C8(1);
    fn_1_4955C(0.9583333f, 0.9583333f);
    fn_1_4966C(2.0f, 0.0f);
    fn_1_496FC(3.2e2f, 79.0f);
    fn_1_4A0D8( (*(void**)(lbl_1_data_2AA24 +
            4 * lbl_1_data_2B0D4[(s16)arg0])));

    fn_1_49410();
    fn_1_49738(fn_1_5233C);
    fn_1_49748(0.0f);
    fn_1_495B0(1u << 31);
    fn_1_495C8(1);
    fn_1_4966C(2.0f, 0.0f);
    fn_1_4955C(0.75f, 0.75f);
    fn_1_496FC(3.2e2f, 105.0f);
    fn_1_4A0D8( (((void**)(lbl_1_data_2BD54 + (s16)arg0 * 24))[lbl_801A66B4]));
}

typedef struct {
    u32 w[3];
} Copy9214;

typedef struct {
    u32 w0;
    u32 w1;
    u16 h;
} Copy9220;

static const u32 lbl_1_rodata_9214[3] = {
    0x002C0014U, 0x00140014U, 0x0014002CU
};

static const u16 lbl_1_rodata_9220[6] = {
    0x0060U, 0x0052U, 0x0052U, 0x0052U, 0x0060U, 0x0000U
};

void fn_1_141754(s32 arg0, s32 arg1) {
    FontDrawPacket packet;
    Copy9214 copy9214;
    Copy9220 copy9220;
    u8 *var_r29;
    u8 *var_r28;
    s32 var_r27;
    s32 var_r26;
    u32 i;
    u32 image;
    FontDrawPacket *src;

    copy9214.w[0] = *lbl_1_rodata_9214;
    copy9214.w[1] = *(u32 *)((u8 *)lbl_1_rodata_9214 + 4);
    copy9214.w[2] = *(u32 *)((u8 *)lbl_1_rodata_9214 + 8);
    copy9220.w0 = *(u32 *)(lbl_1_rodata_9220);
    copy9220.w1 = *(u32 *)((u8 *)lbl_1_rodata_9220 + 4);
    copy9220.h = *(u16 *)((u8 *)lbl_1_rodata_9220 + 8);
    image = (0x10000 - 0x5EF1);
    var_r27 = 0;
    var_r26 = 0;
    var_r29 = (u8 *)&copy9214;
    var_r28 = (u8 *)&copy9220;
    i = 0;
    src = (FontDrawPacket *)&lbl_1_rodata_26F8;
    do {
        packet = *src;
        packet.image = image;
        fn_1_51678(&packet, packet.image, var_r26, 0, *(u16 *)var_r29,
                   fn_1_486C4(packet.image));
        packet.x = ((((arg0) + (0x16)) + var_r27));
        packet.y = (arg1 + 0x12);
        packet.z = 7.0e1f;
        packet.flags = 10;
        fn_1_4F734(&packet);
        var_r27 += *(u16 *)var_r28;
        var_r26 += *(u16 *)var_r29;
        if (i == 4) {
            var_r26 += 0x14;
        }
        i += 1;
        var_r29 += 2;
        var_r28 += 2;
    } while (i < 6);
}


static const struct S16 lbl_1_rodata_922C = {0x2C0014, 0x140014, 0x140014, 0x2C};

static const u32 lbl_1_rodata_923C[3] = {
    0x00600052U, 0x00520052U, 0x00520060U
};

void fn_1_1418EC(s32 arg0, s32 arg1) {
	struct S16 wid;
	u32 ln[3];
	struct fn_1_1418EC_Pkt pkt;
	u32 xoff = 0;
	s32 aoff = 0;
	u32 i;
	u32 a0 = arg0;
	s32 a1 = arg1;
	u32 id = 0xA10F;
	s16 w;

	wid.a = lbl_1_rodata_922C.a;
	wid.b = lbl_1_rodata_922C.b;
	wid.c = lbl_1_rodata_922C.c;
	wid.d = lbl_1_rodata_922C.d;

	ln[0] = ((lbl_1_rodata_923C)[0]);
	ln[1] = ((lbl_1_rodata_923C)[1]);
	ln[2] = ((lbl_1_rodata_923C)[2]);

	for (i = 0; i < 7; i++) {
		pkt = (*((struct fn_1_1418EC_Pkt *)&lbl_1_rodata_26F8));
		pkt.index = id;
		w = fn_1_486C4(pkt.index);
		fn_1_51678((FontDrawPacket *)&pkt, pkt.index, aoff, 0,
			((u16 *)&wid)[i], w);
		pkt.x = (s32)((((a0) + (0x16)) + xoff));
		pkt.y = a1 + 0x12;
		pkt.z = 7.0e1f;
		pkt.flags = 10;
		fn_1_4F734((FontDrawPacket *)&pkt);
		xoff += ((u16 *)ln)[i];
		aoff += ((u16 *)&wid)[i];
	}
}


typedef struct {
    u8 a[111];
} Data_lbl_1_rodata_9248;


static const Data_lbl_1_rodata_9248 lbl_1_rodata_9248 = {
    {0x00U, 0x01U, 0x00U, 0x04U, 0x00U, 0x04U, 0x00U, 0x02U, 0x03U, 0x04U, 0x03U, 0x03U, 0x00U, 0x03U, 0x02U, 0x02U, 0x01U, 0x04U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x00U, 0x03U, 0x04U, 0x02U, 0x05U, 0x06U, 0x03U, 0x00U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U, 0x01U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U}
};

void fn_1_141A80(s16 arg0) {
    Data_lbl_1_rodata_9248 loc;
    u8 i;
#if VERSION == VERSION_JPN
    const char *data = (const char *)&lbl_1_data_40F58;
#endif
    loc = lbl_1_rodata_9248;
    fn_1_49410();
    fn_1_49738(fn_1_5233C);
    fn_1_49748(0.0f);
    fn_1_4955C(0.75f, 0.75f);
    fn_1_496FC(VERSION_SELECT(2.2e2f, 3.2e2f, 273.0f), 3.0e2f);
#if VERSION == VERSION_JPN
    if ((s32)lbl_801A66B4 == 5) {
        fn_1_4A0D8(data + 0x11CC);
    } else {
        fn_1_495B0(0x80000000);
        fn_1_4A0D8(data + 0x11D8);
    }
#else
    fn_1_495B0(0x80000000);
#if VERSION == VERSION_PAL
    fn_1_495C8(2);
#endif
    {
        s32 selection = (&lbl_801A66B4)[0];
        f32 scale = VERSION_SELECT(1.0e2f, 150.0f, 1.0e2f);
        fn_1_4CE48(scale, (const char *)lbl_1_data_414D8.text[18][(s16)selection]);
    }
#if VERSION == VERSION_PAL
    fn_1_495C8(0);
#endif
#endif
    for (i = 1; i <= loc.a[(arg0 < 0) ? 0 : ((arg0 > 110) ? 110 : arg0)]; i++) {
        fn_1_496FC((i * 18 + VERSION_SELECT(300, 300, 323)), 3.0e2f);
#if VERSION == VERSION_JPN
        fn_1_4A0D8(data + 0x11E4);
#else
        fn_1_4A0D8((const char *)&lbl_1_data_42194);
#endif
    }
}

extern GamePad lbl_1_bss_9F8[4];
extern u8 lbl_1_bss_8B5F0;
extern u8 lbl_1_bss_8B5F1;
extern u8 fn_1_F8CF0(s32);
extern void fn_1_49528(u32 *);

void fn_1_141C10(u8 arg0) {
    s32 flag;
    s32 blink;
    u8 *table;
    u32 idx;
    f32 wave;
    f32 scaled;
    s32 level;
    FontDrawPacket packet;
    u8 bytes[4];
    u32 color;

    flag = 0;
    blink = 0;
    if ((lbl_1_bss_9F8[lbl_1_bss_8B3A0.unk_9E].pressed.buttons >> 4) & 1) {
        lbl_1_bss_8E424 = lbl_801A66A0;
    }
    table = lbl_1_data_2B0D4;
    idx = arg0;
    if (table[idx] == 1 || table[idx] == 17) {
        if (fn_1_F8CF0(0)) {
            flag = 1;
            if (lbl_1_bss_8B5F0 == 1) {
                blink = 1;
            } else {
                blink = 0;
            }
        }
    }
    if (table[idx] == 4) {
        if (fn_1_F8CF0(1)) {
            flag = 1;
            if (lbl_1_bss_8B5F1 == 1) {
                blink = 1;
            } else {
                blink = 0;
            }
        }
    }
    if (flag == 0) {
        return;
    }

    packet = *(FontDrawPacket *)lbl_1_rodata_26F8;
    packet.image = 0x10000 - 0x5EF5;
    packet.x = 3.2e2f;
    packet.y = 144.0f;
    packet.z = 1.0e1f;
    packet.flags = 10;
    if (blink == 0) {
        packet.color.b = 0x80;
        packet.color.g = 0x80;
        packet.color.r = 0x80;
    }
    if (blink != 0) {
        if (lbl_801A66A0 - lbl_1_bss_8E424 < 15) {
            wave = lbl_8006D188((s32)(16384.0f + (65536.0f * (((s32)lbl_801A66A0 - (s32)lbl_1_bss_8E424) % 60)) / 6.0e1f));
            level = (128.0f * wave);
            packet.color_add.b = level;
            packet.color_add.g = level;
            packet.color_add.r = level;
        }
    }
    fn_1_4F734(&packet);

    fn_1_49410();
    fn_1_496FC(3.2e2f, 168.0f);
    fn_1_4954C(9.0f);
    fn_1_495C8(9);
    if (blink == 0) {
        scaled = 1.0f + lbl_8006D188((s32)(16384.0f + (65536.0f * (((s32)lbl_801A66A0 - (s32)lbl_1_bss_8E424) % 60)) / 6.0e1f));
        bytes[3] = 0;
        level = (64.0f * scaled / 2.0f);
        bytes[2] = level;
        bytes[1] = level;
        bytes[0] = level;
        color = *(u32 *)bytes;
        fn_1_49528(&color);
    }
    fn_1_4A0D8((const char *)lbl_1_data_41B3C);
}

typedef struct fn_1_141F94_Entry {
    u8 pad[0x0E];
    s16 value;
    u8 tail[0x10];
} fn_1_141F94_Entry;


u8 fn_1_141F94(u8 arg0) {
    fn_1_141F94_Entry *entry;
    u32 index = arg0 & 0xFF;
    u8 count = 0;

    if (index >= 4) {
        return 0;
    }
    entry = (((fn_1_141F94_Entry *)&lbl_1_bss_8B3A0));
    if ((((fn_1_141F94_Entry *)&lbl_1_bss_8B3A0))[(u8)arg0].value == -1) {
        return 0;
    }
    for (; (s32)index > 0; index--) {
        if (entry->value != -1) {
            count++;
        }
        entry++;
    }
    return count;
}

typedef struct fn_1_142004_Entry {
    u8 pad[0x0E];
    s16 value;
    u8 tail[0x10];
} fn_1_142004_Entry;


int fn_1_142004(u8 arg0) {
    fn_1_142004_Entry *entry = (((fn_1_142004_Entry *)&lbl_1_bss_8B3A0));
    s32 index = -1;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (entry->value != -1) {
            if (++index == arg0) {
                return i;
            }
        }
        entry++;
    }
    return 0;
}

void fn_1_1420A4(void) {
    ((void (**)(void))lbl_1_data_4244C)[lbl_1_bss_8E51D]();
}
