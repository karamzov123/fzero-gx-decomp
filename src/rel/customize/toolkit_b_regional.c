/* Previously matched Japan/PAL units of toolkit_b.c, retained until that TU matches those releases as one unit. */
#include "types.h"
#include "game/pad.h"
#include "rel/customize/globals.h"
#include "rel/main_rel/globals.h"
#include "rel/customize/toolkit.h"
#include "font.h"
#include "rel/main_rel/shadowmap.h"
#include "psvec.h"




struct fn_3_1D338_sprite {
    u32 unk0;
    f32 x;
    f32 y;
    f32 z;
    u8 pad10[0x1C];
    f32 unk2C;
    u32 unk30;
    u8 pad34[4];
    GXColor color;
    u8 pad3C[0x14];
    FontVertexCallback draw;
    u8 pad54[4];
};

typedef struct fn_1_568F8_Color {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} fn_1_568F8_Color;

typedef struct fn_1_568F8_Vec3 {
    f32 x;
    f32 y;
    f32 z;
} fn_1_568F8_Vec3;

typedef struct fn_1_568F8_Pool {
    fn_1_568F8_Color tev_color;  // 0x00
    f32 zero;                    // 0x04
    fn_1_568F8_Vec3 axis_x;      // 0x08
    fn_1_568F8_Vec3 axis_y;      // 0x14
    fn_1_568F8_Vec3 axis_z;      // 0x20
    fn_1_568F8_Vec3 up;          // 0x2c
    fn_1_568F8_Color clear_color;  // 0x38
    fn_1_568F8_Color chan_color;   // 0x3c
    f32 neg_three;               // 0x40
    f32 one;                     // 0x44
    f32 twenty;                  // 0x48
    f32 three;                   // 0x4c
    f32 hundred;                 // 0x50
    f32 size;                    // 0x54
} fn_1_568F8_Pool;

typedef struct fn_1_568F8_Data {
    u8 pad_0[0x38c];
    u8 light_mask;               // 0x38c
    u8 pad_38d[0x2b];
    s16 light_param;             // 0x3b8
} fn_1_568F8_Data;

typedef struct fn_1_568F8_Mtx44 {
    f32 m[4][4];
} fn_1_568F8_Mtx44;

typedef struct {
    u32 flags;
    u8 pad[0x1c];
} fn_3_1F81C_CustomizeEntry;

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct {
    u32 unk_0;
    u32 unk_4;
    u32 unk_8;
    Vec3 pos;
    u32 unk_18[7];
} Fn3_1FF7C_Camera;

typedef struct Vec3f {
    f32 x, y, z;
} Vec3f;

typedef struct {
    u32 flags;
    u8 pad_4[0x1C];
} Fn3_1FF7C_Entry;

typedef struct {
    u8 pad_0[0x18];
    u16 count;
    u8 pad_1A[0x26];
    Fn3_1FF7C_Entry entries[1];
} Fn3_1FF7C_Model;

typedef struct {
    u8 pad_0[0x60];
    Vec3 pos;
    f32 unk_6C;
} Fn3_1FF7C_Mtx;

typedef struct Sig_fn_1_8D210_fn_1_8D210_car {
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
} Sig_fn_1_8D210_fn_1_8D210_car;

struct fn_3_2BFB4_lbl_801A66B4 {
    u32 unk_0;
};

typedef struct {
    u8 pad_0[0x8];
    u16 unk_8;
    u8 pad_A[0x6];
    u16 unk_10;
    u16 unk_12;
} fn_3_1A648_Pad;

typedef struct fn_3_273F4_Pool {
    u8 pad_0[0x1c];
    f32 unk_1C;
    u8 pad_20[0x40];
    f32 unk_60;
    u8 pad_64[0x11c];
    f32 unk_180;
    u8 pad_184[0x4];
    f32 unk_188;
    u8 pad_18C[0x44];
    f32 unk_1D0;
    u8 pad_1D4[0x58];
    f32 unk_22C;
    u8 pad_230[0x14c];
    f32 unk_37C;
    u8 pad_380[0x74];
    f32 unk_3F4;
    u8 pad_3F8[0xc];
    f32 unk_404;
    u8 pad_408[0x10];
    f32 unk_418;
    u8 pad_41C[0xf8];
    f32 unk_514;
    u8 pad_518[0x4];
    f32 unk_51C;
    u8 pad_520[0x24];
    f32 unk_544;
    u8 pad_548[0x1c];
    f32 unk_564;
    u8 pad_568[0x34];
    u32 unk_59C;
    u32 unk_5A0;
    u32 unk_5A4;
    u32 unk_5A8;
    f32 unk_5AC;
    f32 unk_5B0;
    f32 unk_5B4;
    f32 unk_5B8;
    f32 unk_5BC;
    f32 unk_5C0;
    f32 unk_5C4;
    f32 unk_5C8;
    f32 unk_5CC;
} fn_3_273F4_Pool;

struct fn_3_23724_lbl_3_rodata_768 {
    u8 pad_0[0x78];
    f32 seven;
    u8 pad_7C[0x10C];
    f32 one;
    f32 half;
    u8 pad_190[0x40];
    f32 zero;
    u8 pad_1D4[0x180];
    f32 twentythree;
    u8 pad_358[0xC];
    f32 twelve;
    u8 pad_368[0x40];
    f32 unk_3A8;
    f32 unk_3AC;
    f32 five;
};

typedef s32 (*Sig_fn_1_8D210_fn_1_8D210_callback)(u32);

struct fn_3_20374_lbl_3_rodata_768 {
f32 unk_0; u8 pad_4[0x94]; f64 unk_98; u8 pad_A0[0xE8]; f32 unk_188;
u8 pad_18C[0x6C]; f64 unk_1F8; u8 pad_200[0x28]; f32 unk_228;
u8 pad_22C[0x5C]; f32 unk_288,unk_28C,unk_290,unk_294,unk_298,unk_29C,unk_2A0,unk_2A4,unk_2A8;
};

struct fn_3_23724_Copy88 {
    u32 flags;
    f32 x, y, z;
    u32 pad[8];
    u32 mode;
    u32 tail[9];
};

struct fn_3_2B268_lbl_1_bss_7F0C0 {
    u8 pad_0[0x48F8];
    u32 unk_48F8;
};

typedef struct {
    u8 r, g, b, a;
} QColor;

typedef struct CustomizeObject CustomizeObject;

struct CustomizeObject {
    u8 pad0[0x18];
    u16 count;
    u8 pad1[0x26];
    fn_3_1F81C_CustomizeEntry entries[1];
    u8 pad2[0xc];
    f32 value;
};

typedef struct {
    CustomizeObject *object;
} CustomizeSlot;

typedef struct {
    u8 pad0[8];
    CustomizeSlot *slot;
} CustomizeManager;

typedef struct {
    u8 pad0[0xc];
    CustomizeManager *manager;
} CustomizeRoot;

struct QView {
    u8 unk_0;
    u8 pad_1[0x3];
    u32 unk_4;
    u32 unk_8;
    u8 pad_C[0x2];
    u8 unk_E;
    u8 pad_F[0x1];
    u8 unk_10;
};

struct fn_3_20374_lbl_1_data_1E5C0 {
u32 unk_0,unk_4,unk_8; f32 unk_C,unk_10,unk_14; u32 unk_18,unk_1C,unk_20,unk_24,unk_28,unk_2C,unk_30;
};

struct fn_3_2C164_lbl_3_rodata_768 {
    u8 pad_0[0x22C];
    f32 unk_22C;
    u8 pad_230[0x1E8];
    f32 unk_418;
    u8 pad_41C[0x25C];
    f32 unk_678;
};

struct fn_3_2BFB4_lbl_3_rodata_768 {
    u8 pad_0[0x22C];
    f32 unk_22C;
    u8 pad_230[0x1E8];
    f32 unk_418;
    u8 pad_41C[0x25C];
    f32 unk_678;
};

typedef struct { u32 id; f32 x,y,z; u32 rest[18]; } Packet23524;

typedef struct Rgba {
    u8 r, g, b, a;
} Rgba;

typedef struct Sig_fn_1_87610_Fn187610Data {
u8 pad_000[2]; s8 field_002; u8 pad_003[0x205]; u8 field_208[0x120];
} Sig_fn_1_87610_Fn187610Data;

typedef struct CustomizeData {
    u32 unk_00[2];
    u32 unk_08;
    u8 pad_0c[0x14];
    void *unk_20;
} CustomizeData;



#include "rel/customize/toolkit_render.h"


typedef struct {
    u8 r, g, b, a;
} fn_3_255DC_Rgba;

typedef struct {
    u32 image;
    f32 x, y, z;
    f32 scale_x, scale_y;
    f32 u0, v0, u1, v1;
    s16 rotation_z, rotation_y;
    f32 alpha;
    u32 flags;
    f32 depth;
    fn_3_255DC_Rgba color;
    u8 color_add[4];
    u32 format;
    u16 width, height;
    void *pixels;
    void *secondary;
    void *vertex_callback;
    u32 unk_54;
} fn_3_255DC_Packet;

typedef struct { f32 x, y, z; } fn_3_20B3C_Vec;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} fn_3_2C290_Vec;

typedef struct fn_3_1EC2C_Vec3 {
    f32 x;
    f32 y;
    f32 z;
} fn_3_1EC2C_Vec3;

typedef struct fn_3_1F958_Sig_fn_8006F038_Vec3 { f32 x,y,z; } fn_3_1F958_Sig_fn_8006F038_Vec3;

typedef struct fn_3_1EFE4_Sig_fn_8006F038_Vec3 {
    f32 x;
    f32 y;
    f32 z;
} fn_3_1EFE4_Sig_fn_8006F038_Vec3;

typedef struct Light1E5C0 {
    u32 unk_0;
    u32 unk_4;
    u32 unk_8;
    f32 unk_C;
    f32 unk_10;
    f32 unk_14;
    u32 unk_18;
    u32 unk_1C;
    u32 unk_20;
    u32 unk_24;
    u32 unk_28;
    u32 unk_2C;
    u32 unk_30;
} Light1E5C0;

typedef struct {
    u32 unk_0[3];
    f32 x;
    f32 y;
    f32 z;
    u32 unk_18[7];
} fn_3_2C290_Light;

typedef struct {
    u32 unk_0;
    u32 unk_4;
    u32 unk_8;
    fn_3_20B3C_Vec unk_C;
    u32 unk_18[7];
} fn_3_20B3C_Camera;

typedef struct {
    u32 flags;
    u8 pad_4[0x1C];
} fn_3_2C290_Entry;

typedef struct {
    u8 pad_0[0x18];
    u16 count;
    u8 pad_1A[0x26];
    fn_3_2C290_Entry entries[1];
} fn_3_2C290_Model;

typedef struct {
    u8 pad_0[0x8];
    fn_3_2C290_Model **model;
} fn_3_2C290_Holder;

typedef struct {
    u8 pad_0[0xC];
    fn_3_2C290_Holder *holder;
} fn_3_2C290_Bss38460;

struct fn_3_1EFE4_lbl_1_bss_38460 {
    u8 pad_0[0xC];
    u32 unk_C;
};

struct fn_3_1EFE4_lbl_1_data_1E5C0 {
    u32 unk_0;
    u32 unk_4;
    u32 unk_8;
    f32 unk_C;
    f32 unk_10;
    f32 unk_14;
    u32 unk_18;
    u32 unk_1C;
    u32 unk_20;
    u32 unk_24;
    u32 unk_28;
    u32 unk_2C;
    u32 unk_30;
};

typedef struct { u32 a, b, c; } fn_3_2C73C_Word3;

struct fn_3_2C73C_Pool {
    u8 pad_0[0x188];
    f32 one;            /* 0x188 */
    u8 pad_18C[0x1D0 - 0x18C];
    f32 zero;           /* 0x1D0 */
    u8 pad_1D4[0x22C - 0x1D4];
    f32 ten;            /* 0x22C */
    u8 pad_230[0x578 - 0x230];
    f32 fourteen;       /* 0x578 */
    u8 pad_57C[0x6B8 - 0x57C];
    fn_3_2C73C_Word3 init; /* 0x6B8 */
    f32 base_y;         /* 0x6C4 */
    f32 scale_y;        /* 0x6C8 */
};

struct fn_3_1EFE4_lbl_3_rodata_768 {
    f32 unk_0;
    u8 pad_4[0x184];
    f32 unk_188;
    f32 unk_18C;
    u8 pad_190[0x28];
    f32 unk_1B8;
    u8 pad_1BC[0x14];
    f32 unk_1D0;
    u8 pad_1D4[0xC];
    f32 unk_1E0;
    u8 pad_1E4[0x14];
    f64 unk_1F8;
    u8 pad_200[0x24];
    f32 unk_224;
    f32 unk_228;
    u8 pad_22C[0x4];
    u32 unk_230;
    u32 unk_234;
    u32 unk_238;
    u32 unk_23C;
    u32 unk_240;
    u32 unk_244;
    f32 unk_248;
    f32 unk_24C;
    f32 unk_250;
};

struct fn_3_1EFE4_lbl_801A66A0 {
    u32 unk_0;
};

typedef struct {
    u8 pad_0[0x60];
    u8 unk_60[0xC];
    f32 unk_6C;
} fn_3_2C290_Fx;

typedef struct {
    u8 pad_0[0x60];
    fn_3_20B3C_Vec unk_60;
    f32 unk_6C;
} fn_3_20B3C_Mtx;

struct fn_3_1EFE4_lbl_801A6D00 {
    u32 unk_0;
};

typedef struct {
    u32 unk_0;
    u8 pad_4[0x1C];
} fn_3_20B3C_Entry;

typedef struct {
    u8 pad_0[0x18];
    u16 unk_18;
    u8 pad_1A[0x26];
    fn_3_20B3C_Entry unk_40[1];
} fn_3_20B3C_Model;

typedef struct {
    u8 pad_00[0x1a];
    u16 count_b;
    u16 count_c;
} Sig_fn_1_55210_Fn55210Arg;

typedef struct fn_3_1F81C_CustomizeObject fn_3_1F81C_CustomizeObject;

struct fn_3_1F81C_CustomizeObject {
    u8 pad0[0x18];
    u16 count;
    u8 pad1[0x26];
    fn_3_1F81C_CustomizeEntry entries[1];
    u8 pad2[0xc];
    f32 value;
};

typedef struct {
    u8 pad_00[0x1a];
    u16 unk_1a;
    u16 unk_1c;
} Sig_fn_1_553C4_Fn1_553C4Input;

typedef struct {
    f32 m[3][4];
} fn_3_2C290_Mtx;

typedef struct fn_3_2B268_Sig_fn_1_8D210_fn_1_8D210_car {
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
} fn_3_2B268_Sig_fn_1_8D210_fn_1_8D210_car;

typedef s32 (*fn_3_2B268_Sig_fn_1_8D210_fn_1_8D210_callback)(u32);

typedef struct fn_3_268D0_CustomizeObject {
    u8 pad000[4];
    f32 x;
    f32 y;
    u8 pad00c[0x2c];
    u32 resource;
    u8 pad03c[0x18];
    u8 pad054[0];
} fn_3_268D0_CustomizeObject;




struct fn_3_20374_Arg0 { u32 unk_0; f32 unk_4; u32 unk_8; };

struct fn_3_20748_Arg0 { u32 unk_0; f32 unk_4; u32 unk_8; };

typedef struct {
    u8 pad_0[0x390];
    u32 flags;
    u8 pad_394[0xC];
    u32 unk_3A0;
} fn_3_2C290_Racer;

typedef struct {
    fn_3_2C290_Racer *racer;
} fn_3_2C290_Arg;
#include "rel/customize/data/lbl_3_data_4648.h"
extern void fn_1_49410(void);
extern void fn_1_495FC(void);
extern void fn_1_495B0(u32 value);
extern void fn_1_4965C(u8 value);
extern void fn_1_495C8(u8 value);
extern void fn_1_4955C(f32 value1, f32 value2);
extern void fn_1_496FC(f32 value1, f32 value2);
extern void fn_1_4954C(f32 value);
extern void fn_1_495A0(f32 value);
extern char *fn_1_14FEAC(s16 arg0, s16 arg1, s16 arg2, char *out, s16 arg4);
extern void fn_1_494DC(s16 index);
extern void fn_1_4962C(void);
extern void fn_1_14F6F8(s16, s16, s16, char *);
extern void fn_1_136714(f32 arg0, f32 arg1, f32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, FontVertexCallback arg7);
extern void fn_1_51914(const FontDrawPacket *src);
extern void fn_1_51564(u16 first, u16 second, u16 third, u16 fourth, u16 fifth, u16 sixth);
extern void fn_1_5158C(FontDrawPacket *packet, u32 color, s16 x, s16 y);
extern void fn_1_51990(FontDrawPacket *);
extern u32 fn_1_13EF64(u32, u32, u32, char *, u32, FontColor *, void *, f32);
extern u32 lbl_801A6410;
extern void fn_1_46B4(u32 arg0, u32 arg1, const char *arg2, int arg3);
extern const f32 lbl_3_rodata_740;
extern void fn_3_1ABD8(void *arg0, s16 x1, s16 y1, s16 x2, s16 y2, u32 *value);
extern void fn_3_1B130(void *, s16, s16, u32 *);
extern u32 fn_3_149AC(u8 *data, s16 x, s16 y);
extern void fn_3_1BA20(void *arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s32 *arg5);
extern void fn_3_1BF08(void *, s16, s16, s16, s16, u32 *);
extern void fn_3_BD98(void);
extern void fn_3_BEF0(void);
extern void fn_3_BE88(void);
extern void fn_3_156A8(void);
extern u32 fn_80074188(u32 arg0, u32 arg1, u32 arg2, u32 arg3);
extern void fn_80008BA8(void *dst, void *src, u32 size);
extern u32 lbl_1_rodata_26F8;
extern u32 lbl_801A66A8;
extern u16 fn_1_A5DB0(void);
extern s8 fn_1_A5DC4(void);
extern f32 lbl_8006D188(u32);
extern void fn_1_50164();
extern void fn_1_49590(f32 value);
extern void fn_1_4966C(f32 value1, f32 value2);
extern void fn_80008BEC(void *dest, int value, u32 size);
extern void fn_8006F038(Vec3 *arg0, Vec3 *arg1, s16 arg2);
extern void lbl_8006DCDC(void);
extern void lbl_8006DCA4(void);
extern void lbl_8006E0B4(f32, f32, f32);
extern void fn_1_F7870(const void *value);
extern void mathutil_mtxA_rotate_x(s32);
extern void mathutil_mtxA_rotate_y(s32);
extern void fn_3_1F81C(void);
extern void fn_1_55FF0(f32 scale);
extern s16 fn_1_14F118(s16 value, void *table);
extern void fn_1_14DE80();
extern void fn_1_14E054();
extern void fn_1_14E198();
extern u8 lbl_1_rodata_28B0[0x4];
extern void fn_1_870BC(fn_1_568F8_Data *, s8, fn_1_568F8_Data *, s32, u8, f32);
extern void C_MTXOrtho(fn_1_568F8_Mtx44 *, f32, f32, f32, f32, f32, f32);
extern void fn_800737E4(fn_1_568F8_Mtx44 *, s32);
extern void fn_800744F8(fn_1_568F8_Color, u32);
extern void fn_800725DC(u32 *arg0);
extern void fn_80072614(u32 *arg0);
extern s16 fn_1_F22E4(s32 arg);
extern u8 lbl_1_bss_38460[0x54];
extern u8 lbl_1_data_1E5C0[0x34];
extern f32 lbl_3_rodata_768[38];
extern u32 lbl_801A66A0;
extern u32 lbl_801A6D00;
extern u32 fn_1_56018(s32 enable);
extern void fn_1_7B558(s32 arg0, s32 arg1, u32 x, u32 y, u32 w, u32 h, f32 scale);
extern void lbl_8006D784(void *);
extern void fn_1_55210(void *value);
extern void fn_1_553C4(void *value, void *arg);
extern void fn_1_560F0(s32 index, void *mtx);
extern void fn_80072558(void);
extern void lbl_8006E14C(f32);
extern const f32 lbl_3_rodata_990[297];
extern u32 lbl_3_bss_7EC04;
extern void lbl_8006DB74(void*);
extern void fn_1_151BDC(u32 value);
extern void fn_1_14DEA4();
extern void lbl_8006DAEC(void);
extern void fn_1_14E078();
extern void lbl_8006DB30(void);
extern void fn_1_14E1BC();
extern void lbl_8006DBAC(Vec3 *);
extern void fn_1_FCFA4(void *arg0);
extern u8 lbl_3_bss_A2458[8];
extern void fn_1_14E2DC(void *parts, s16 index, f32 alpha);
extern void fn_3_BE10(void);
extern void fn_3_1445C(void);
extern s32 memcmp(u32 arg0, u32 arg1, u32 arg2);
extern void fn_3_141A8(u32 flags);
extern u8 fn_3_1443C(void);
extern u32 fn_3_14064(void);
extern u32 fn_3_1401C(void);
extern u32 fn_3_1402C(u8 index);
extern void fn_1_A2D84(u32 arg0);
extern void fn_3_1B4BC(void *, s16, s16, s16, s16, u32 *);
extern void fn_3_14794(void *, u32, u32, u32 *);
extern void fn_3_146C0(void *arg0, s16 x, s16 y, s16 delta, u32 *arg4);
extern void fn_1_50190(void *arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5);
extern s32 fn_3_1FF7C(void);
extern s32 fn_3_837C(s16 arg0);
extern void fn_3_23A1C(s16, u32, u32, s16, s32);
extern void fn_3_26A34(s16 x, s16 y, s16 z);
extern void fn_1_133DBC(void* arg0);
extern void fn_1_8D1EC(void *, s32 (*)(u32), void *);
extern void fn_1_134AD4(void);
extern void fn_1_13ABA8(u32 arg0);
extern void fn_1_138120(void* arg0);
extern void fn_1_49748(f32 value);
extern char *fn_1_14EA74(s16 arg0, char *arg1, s16 arg2);
extern f32 fn_1_A6FE8(void);
extern s32 fn_3_1EFE4(void);
extern u32 lbl_801A66C0[1];
extern void fn_3_2A2F8(s16, s16, s16, s16, s32);
extern void fn_3_7A08(s16 *arg0, s16 *arg1, int arg2);
extern void fn_3_225F8(s16 arg0, s16 arg1, s16 arg2);
extern void fn_1_54278(u32 arg0, u32 arg1);
extern void fn_1_5428C(f32 value);
extern void fn_1_53BD8(u8 *color, f32 a, f32 b, f32 c, f32 d, f32 e);
extern void fn_3_2B778(s32 x, s32 y, s16 z, s16 idx, s32 selected);
extern f32 lbl_8006D118(f32 *, f32);
extern void fzgx_usef(f32);
extern void fzgx_used(f64);
extern void fzgx_usep(void *);
extern s32 fzgx_sink_s;
extern u32 fzgx_sink_u;
extern void fn_3_1AB34(void *obj, s16 start, s16 base, u32 *items);
extern u32 fn_3_17820(void);
extern void fn_3_1ADA4(void *canvas, s32 left, s16 top, s16 right, s16 bottom);
extern void fn_3_1AE40(void *arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4);
extern void fn_3_1AEE4(void *data, u32 x1, u32 y1, u32 x2, u32 y2);
extern void fn_3_1B008(void *data, u32 x1, u32 y1, u32 x2, u32 y2);
extern u8 fn_3_1441C(void);
extern void fn_3_14008(void);
extern u32 lbl_3_rodata_744[9];
extern void fn_3_152BC(u32, s32, s32, s32, s32, QColor);
extern void fn_3_14E18(u8 *canvas, s16 x0, s16 y0, s16 x1, s16 y1);
extern const f32 lbl_3_rodata_8F0;
extern void fn_1_5621C(f32 r, f32 g, f32 b, f32 a);
extern void lbl_8006D7DC(void*);
extern void lbl_8006DFE8(void*);
extern s32 fn_3_1EC2C(void);
extern void fn_3_23724(s16 arg0, s16 arg1, s16 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6);
extern void fn_3_21300(s16 arg0, s16 arg1, s16 arg2);
extern u32 fn_1_151E20(u32 value, s16 index);
extern void fn_1_A9868(void);
extern void fn_1_AA188(s32, s32, s32, s32, void *, void *, void *, void *);
extern void fn_1_AA538(void);
extern void fn_1_4E0F4(void);
extern s32 lbl_3_bss_24370;
extern f64 lbl_3_rodata_800;
extern int sprintf(char *s, const char *format, ...);
extern u8 lbl_801A66B4[0x4];
extern u8 fn_1_B7C00(void);
extern void fn_3_1ACE4(void *data, s32 first_a, s32 second_a, s32 first_b, s32 second_b, u32 *values);
extern u8 lbl_3_bss_20860[];
extern void lbl_8006E0A4(void *);
extern void fn_3_15240(u8 *canvas, s16 x0, s16 y0, u16 n, s16 x1, s16 y1);
extern s32 lbl_1_data_416B8[][3];
extern s32 fn_1_F8158(s32 value);
extern s32 fn_1_F809C(s32 value);
extern u8 lbl_3_data_3D50__fzgx_offset_0[];
extern u8 lbl_3_data_3D5C__fzgx_offset_0[];
extern u8 lbl_3_data_3D60__fzgx_offset_0[];
extern u8 lbl_3_data_3D6C__fzgx_offset_0[];
extern u8 lbl_3_data_3D74__fzgx_offset_0[];
extern u8 lbl_3_data_3D7C__fzgx_offset_0[];
extern u8 lbl_3_data_3D80__fzgx_offset_0[];
extern u8 lbl_3_data_3D88__fzgx_offset_0[];
extern u8 lbl_3_data_3D98__fzgx_offset_0[];
extern u8 lbl_3_data_3DA0__fzgx_offset_0[];
extern u8 lbl_3_data_3DB0__fzgx_offset_0[];
extern u8 lbl_3_data_3DBC__fzgx_offset_0[];
extern u8 lbl_3_data_3EBC__fzgx_offset_0[];
extern u8 lbl_3_data_3ED4__fzgx_offset_0[];
extern u8 lbl_3_data_3EF0__fzgx_offset_0[];
extern u8 lbl_3_data_3F08__fzgx_offset_0[];
extern u8 lbl_3_data_3F24__fzgx_offset_0[];
extern u8 lbl_3_data_3F58__fzgx_offset_0[];
extern u8 lbl_3_data_3F84__fzgx_offset_0[];
extern u8 lbl_3_data_3FAC__fzgx_offset_0[];
extern u8 lbl_3_data_3FBC__fzgx_offset_0[];
extern u8 lbl_3_data_3FCC__fzgx_offset_0[];
extern u8 lbl_3_data_3FDC__fzgx_offset_0[];
extern u8 lbl_3_data_3FEC__fzgx_offset_0[];
extern u8 lbl_3_data_3FFC__fzgx_offset_0[];
extern u8 lbl_3_data_4010__fzgx_offset_0[];
extern u8 lbl_3_data_4024__fzgx_offset_0[];
extern u8 lbl_3_data_4030__fzgx_offset_0[];
extern u8 lbl_3_data_403C__fzgx_offset_0[];
extern u8 lbl_3_data_4050__fzgx_offset_0[];
extern u8 lbl_3_data_407C__fzgx_offset_0[];
extern u8 lbl_3_data_409C__fzgx_offset_0[];
extern u8 lbl_3_data_40C0__fzgx_offset_0[];
extern u8 lbl_3_data_40DC__fzgx_offset_0[];
extern u8 lbl_3_data_4100__fzgx_offset_0[];
extern u8 lbl_3_data_4130__fzgx_offset_0[];
extern u8 lbl_3_data_4154__fzgx_offset_0[];
extern u8 lbl_3_data_418C__fzgx_offset_0[];
extern u8 lbl_3_data_41A8__fzgx_offset_0[];
extern u8 lbl_3_data_41D8__fzgx_offset_0[];
extern u8 lbl_3_data_41E0__fzgx_offset_0[];
extern u8 lbl_3_data_41EC__fzgx_offset_0[];
extern u8 lbl_3_data_41F4__fzgx_offset_0[];
extern u8 lbl_3_data_41FC__fzgx_offset_0[];
extern u8 lbl_3_data_4208__fzgx_offset_0[];
extern u8 lbl_3_data_4218__fzgx_offset_0[];
extern u8 lbl_3_data_4228__fzgx_offset_0[];
extern u8 lbl_3_data_423C__fzgx_offset_0[];
extern u8 lbl_3_data_424C__fzgx_offset_0[];
extern u8 lbl_3_data_4260__fzgx_offset_0[];
extern u8 lbl_3_data_4268__fzgx_offset_0[];
extern u8 lbl_3_data_4270__fzgx_offset_0[];
extern u8 lbl_3_data_4278__fzgx_offset_0[];
extern u8 lbl_3_data_4284__fzgx_offset_0[];
extern u8 lbl_3_data_428C__fzgx_offset_0[];
extern u8 lbl_3_data_429C__fzgx_offset_0[];
extern u8 lbl_3_data_42A4__fzgx_offset_0[];
extern u8 lbl_3_data_42B0__fzgx_offset_0[];
extern u8 lbl_3_data_42B8__fzgx_offset_0[];
extern u8 lbl_3_data_42C0__fzgx_offset_0[];
extern u8 lbl_3_data_42CC__fzgx_offset_0[];
extern u8 lbl_3_data_42D4__fzgx_offset_0[];
extern u8 lbl_3_data_42DC__fzgx_offset_0[];
extern u8 lbl_3_data_42E8__fzgx_offset_0[];
extern u8 lbl_3_data_42F0__fzgx_offset_0[];
extern u8 lbl_3_data_42F8__fzgx_offset_0[];
extern u8 lbl_3_data_4304__fzgx_offset_0[];
extern u8 lbl_3_data_4308__fzgx_offset_0[];
extern u8 lbl_3_data_430C__fzgx_offset_0[];
extern u8 lbl_3_data_4310__fzgx_offset_0[];
extern u8 lbl_3_data_4320__fzgx_offset_0[];
extern u8 lbl_3_data_4340__fzgx_offset_0[];
extern u8 lbl_3_data_4350__fzgx_offset_0[];
extern u8 lbl_3_data_436C__fzgx_offset_0[];
extern u8 lbl_3_data_4378__fzgx_offset_0[];
extern u8 lbl_3_data_4394__fzgx_offset_0[];
extern u8 lbl_3_data_43A0__fzgx_offset_0[];
extern u8 lbl_3_data_43BC__fzgx_offset_0[];
extern u8 lbl_3_data_43E4__fzgx_offset_0[];
extern u8 lbl_3_data_4408__fzgx_offset_0[];
extern u8 lbl_3_data_4440__fzgx_offset_0[];
extern u8 lbl_3_data_4470__fzgx_offset_0[];
extern u8 lbl_3_data_4488__fzgx_offset_0[];
extern u8 lbl_3_data_44A8__fzgx_offset_0[];
extern u8 lbl_3_data_44C8__fzgx_offset_0[];
extern u8 lbl_3_data_44EC__fzgx_offset_0[];
extern u8 lbl_3_data_44F4__fzgx_offset_0[];
extern u8 lbl_3_data_4500__fzgx_offset_0[];
extern u8 lbl_3_data_4510__fzgx_offset_0[];
extern u8 lbl_3_data_4524__fzgx_offset_0[];
extern u8 lbl_3_data_4530__fzgx_offset_0[];
extern u8 lbl_3_data_4540__fzgx_offset_0[];
extern u8 lbl_3_data_4564__fzgx_offset_0[];
extern u8 lbl_3_data_4590__fzgx_offset_0[];
extern u8 lbl_3_data_45A4__fzgx_offset_0[];
extern u8 lbl_3_data_45C0__fzgx_offset_0[];
extern u8 lbl_3_data_45D0__fzgx_offset_0[];
extern u8 lbl_3_data_45DC__fzgx_offset_0[];
extern u8 lbl_3_data_45F0__fzgx_offset_0[];
extern u8 lbl_3_data_460C__fzgx_offset_0[];
extern u8 lbl_3_data_4630__fzgx_offset_0[];
extern u8 lbl_3_data_463C__fzgx_offset_0[];
extern s32 fn_1_F965C(s16 arg0);
extern s32 fn_1_F9028(s16 arg0);
extern void fn_1_F8DC4(s16 index0, s16 index1, void *arg0);
extern char *fn_1_F8E30(s16 index, s16 category, char *buffer);
extern s16 lbl_1_bss_962;
extern size_t strlen(const char *str);
extern f32 fn_1_4B040(const char *text);
extern s16 lbl_3_bss_20844;
extern char *lbl_1_data_212A8[];
extern s16 fn_1_12C930(s16 arg0);
extern s16 lbl_3_bss_7EBAC;
extern s16 lbl_3_bss_7EBB0[41];
extern s16 lbl_3_bss_7EC02;
extern int fn_3_1F958(void);
extern void fn_3_24138(u32, u32, u32);
extern s16 fn_1_F7B80(void);
extern s32 fn_1_F7BE4(s16 arg0);
extern void fn_3_24BC0(s16, u32, u32, u32, f32, f32, f32);
extern void fn_1_151E74(u32 *value, s16 index, int byte);
extern void fn_3_268D0(fn_3_268D0_CustomizeObject *self);
extern void fn_1_517EC(FontDrawPacket *p, s16 x, s16 y, s16 width, s16 height, s16 texture_width, s16 texture_height);
extern s32 fn_1_F7EDC(s16 value);
extern u32 fn_1_8D5F0(s16 index);
extern s16 fn_1_F7C48(s16 arg);
extern s16 fn_1_8D640(s16 index);
extern s32 fn_3_20374(struct fn_3_20374_Arg0 *arg0);
extern u32 fn_1_8D3F8(void *, void *, void *, void *);
extern void fn_3_278F8(s16 x, s16 y, s16 z, s16 value, s16 id, s16 enabled, s16 level, s16 special, u32 icon, s16 left, s16 right);
extern void fn_3_28378(s16, s16, s16, s32);
extern s32 fn_3_20748(struct fn_3_20748_Arg0 *arg0);
extern void fn_3_28EBC(s16 arg0, s16 arg1, s16 arg2, u32 arg3, s16 arg4, s16 arg5, u32 arg6, s16 arg7, s16 arg8);
extern s32 fn_3_20B3C(u32);
extern void fn_3_1D338(s16);
extern void fn_3_0();
extern void fn_1_50A90(void *arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4);
extern void fn_80077B04(f32 value);
extern const f32 lbl_3_rodata_A68;
extern void fn_3_2C290(fn_3_2C290_Arg *arg0);

/* fzgx:begin fn_3_1F81C noprologue */
#include "types.h"
#include "rel/customize/toolkit_render.h"
#include "rel/customize/globals.h"
#include "rel/customize/toolkit.h"


extern u32 lbl_801A6410;
extern const f32 lbl_3_rodata_740;
extern void fn_3_1ABD8(void *arg0, s16 x1, s16 y1, s16 x2, s16 y2, u32 *value);
extern void fn_3_1B130(void *, s16, s16, u32 *);
extern void fn_3_1BA20(void *target, s16 x, s16 y, s16 z, s16 w, s32 *value);
extern void fn_3_1BF08(void *, s16, s16, s16, s16, u32 *);
extern u8 lbl_3_bss_A2458[8];
extern void fn_3_BD98(void);
extern void fn_3_BEF0(void);
extern void fn_3_BE88(void);
extern void fn_3_156A8(void);
extern u8 lbl_1_bss_38460[0x54];
extern u8 lbl_1_data_1E5C0[0x34];
extern u32 lbl_1_rodata_26F8;
extern u8 lbl_1_rodata_28B0[0x4];
extern u32 lbl_3_rodata_744[9];
extern f32 lbl_3_rodata_768[38];
extern const f32 lbl_3_rodata_8F0;
extern u32 lbl_801A66A0;
extern u32 lbl_801A66A8;
extern u8 lbl_801A66B4[0x4];
extern u32 lbl_801A6D00;
extern s32 lbl_1_data_416B8[][3];
extern s32 fn_1_F8158(s32);
extern s32 fn_1_F809C(s32);
extern u8 lbl_3_data_3D50__fzgx_offset_0[];
extern u8 lbl_3_data_3D5C__fzgx_offset_0[];
extern u8 lbl_3_data_3D60__fzgx_offset_0[];
extern u8 lbl_3_data_3D6C__fzgx_offset_0[];
extern u8 lbl_3_data_3D74__fzgx_offset_0[];
extern u8 lbl_3_data_3D7C__fzgx_offset_0[];
extern u8 lbl_3_data_3D80__fzgx_offset_0[];
extern u8 lbl_3_data_3D88__fzgx_offset_0[];
extern u8 lbl_3_data_3D98__fzgx_offset_0[];
extern u8 lbl_3_data_3DA0__fzgx_offset_0[];
extern u8 lbl_3_data_3DB0__fzgx_offset_0[];
extern u8 lbl_3_data_3DBC__fzgx_offset_0[];
extern u8 lbl_3_data_3EBC__fzgx_offset_0[];
extern u8 lbl_3_data_3ED4__fzgx_offset_0[];
extern u8 lbl_3_data_3EF0__fzgx_offset_0[];
extern u8 lbl_3_data_3F08__fzgx_offset_0[];
extern u8 lbl_3_data_3F24__fzgx_offset_0[];
extern u8 lbl_3_data_3F58__fzgx_offset_0[];
extern u8 lbl_3_data_3F84__fzgx_offset_0[];
extern u8 lbl_3_data_3FAC__fzgx_offset_0[];
extern u8 lbl_3_data_3FBC__fzgx_offset_0[];
extern u8 lbl_3_data_3FCC__fzgx_offset_0[];
extern u8 lbl_3_data_3FDC__fzgx_offset_0[];
extern u8 lbl_3_data_3FEC__fzgx_offset_0[];
extern u8 lbl_3_data_3FFC__fzgx_offset_0[];
extern u8 lbl_3_data_4010__fzgx_offset_0[];
extern u8 lbl_3_data_4024__fzgx_offset_0[];
extern u8 lbl_3_data_4030__fzgx_offset_0[];
extern u8 lbl_3_data_403C__fzgx_offset_0[];
extern u8 lbl_3_data_4050__fzgx_offset_0[];
extern u8 lbl_3_data_407C__fzgx_offset_0[];
extern u8 lbl_3_data_409C__fzgx_offset_0[];
extern u8 lbl_3_data_40C0__fzgx_offset_0[];
extern u8 lbl_3_data_40DC__fzgx_offset_0[];
extern u8 lbl_3_data_4100__fzgx_offset_0[];
extern u8 lbl_3_data_4130__fzgx_offset_0[];
extern u8 lbl_3_data_4154__fzgx_offset_0[];
extern u8 lbl_3_data_418C__fzgx_offset_0[];
extern u8 lbl_3_data_41A8__fzgx_offset_0[];
extern u8 lbl_3_data_41D8__fzgx_offset_0[];
extern u8 lbl_3_data_41E0__fzgx_offset_0[];
extern u8 lbl_3_data_41EC__fzgx_offset_0[];
extern u8 lbl_3_data_41F4__fzgx_offset_0[];
extern u8 lbl_3_data_41FC__fzgx_offset_0[];
extern u8 lbl_3_data_4208__fzgx_offset_0[];
extern u8 lbl_3_data_4218__fzgx_offset_0[];
extern u8 lbl_3_data_4228__fzgx_offset_0[];
extern u8 lbl_3_data_423C__fzgx_offset_0[];
extern u8 lbl_3_data_424C__fzgx_offset_0[];
extern u8 lbl_3_data_4260__fzgx_offset_0[];
extern u8 lbl_3_data_4268__fzgx_offset_0[];
extern u8 lbl_3_data_4270__fzgx_offset_0[];
extern u8 lbl_3_data_4278__fzgx_offset_0[];
extern u8 lbl_3_data_4284__fzgx_offset_0[];
extern u8 lbl_3_data_428C__fzgx_offset_0[];
extern u8 lbl_3_data_429C__fzgx_offset_0[];
extern u8 lbl_3_data_42A4__fzgx_offset_0[];
extern u8 lbl_3_data_42B0__fzgx_offset_0[];
extern u8 lbl_3_data_42B8__fzgx_offset_0[];
extern u8 lbl_3_data_42C0__fzgx_offset_0[];
extern u8 lbl_3_data_42CC__fzgx_offset_0[];
extern u8 lbl_3_data_42D4__fzgx_offset_0[];
extern u8 lbl_3_data_42DC__fzgx_offset_0[];
extern u8 lbl_3_data_42E8__fzgx_offset_0[];
extern u8 lbl_3_data_42F0__fzgx_offset_0[];
extern u8 lbl_3_data_42F8__fzgx_offset_0[];
extern u8 lbl_3_data_4304__fzgx_offset_0[];
extern u8 lbl_3_data_4308__fzgx_offset_0[];
extern u8 lbl_3_data_430C__fzgx_offset_0[];
extern u8 lbl_3_data_4310__fzgx_offset_0[];
extern u8 lbl_3_data_4320__fzgx_offset_0[];
extern u8 lbl_3_data_4340__fzgx_offset_0[];
extern u8 lbl_3_data_4350__fzgx_offset_0[];
extern u8 lbl_3_data_436C__fzgx_offset_0[];
extern u8 lbl_3_data_4378__fzgx_offset_0[];
extern u8 lbl_3_data_4394__fzgx_offset_0[];
extern u8 lbl_3_data_43A0__fzgx_offset_0[];
extern u8 lbl_3_data_43BC__fzgx_offset_0[];
extern u8 lbl_3_data_43E4__fzgx_offset_0[];
extern u8 lbl_3_data_4408__fzgx_offset_0[];
extern u8 lbl_3_data_4440__fzgx_offset_0[];
extern u8 lbl_3_data_4470__fzgx_offset_0[];
extern u8 lbl_3_data_4488__fzgx_offset_0[];
extern u8 lbl_3_data_44A8__fzgx_offset_0[];
extern u8 lbl_3_data_44C8__fzgx_offset_0[];
extern u8 lbl_3_data_44EC__fzgx_offset_0[];
extern u8 lbl_3_data_44F4__fzgx_offset_0[];
extern u8 lbl_3_data_4500__fzgx_offset_0[];
extern u8 lbl_3_data_4510__fzgx_offset_0[];
extern u8 lbl_3_data_4524__fzgx_offset_0[];
extern u8 lbl_3_data_4530__fzgx_offset_0[];
extern u8 lbl_3_data_4540__fzgx_offset_0[];
extern u8 lbl_3_data_4564__fzgx_offset_0[];
extern u8 lbl_3_data_4590__fzgx_offset_0[];
extern u8 lbl_3_data_45A4__fzgx_offset_0[];
extern u8 lbl_3_data_45C0__fzgx_offset_0[];
extern u8 lbl_3_data_45D0__fzgx_offset_0[];
extern u8 lbl_3_data_45DC__fzgx_offset_0[];
extern u8 lbl_3_data_45F0__fzgx_offset_0[];
extern u8 lbl_3_data_460C__fzgx_offset_0[];
extern u8 lbl_3_data_4630__fzgx_offset_0[];
extern u8 lbl_3_data_463C__fzgx_offset_0[];
extern s32 fn_1_F965C(s16);
extern s32 fn_1_F9028(s16);
extern char *fn_1_F8E30(s16, s16, char *);
extern s16 lbl_1_bss_962;
extern u32 strlen(const char *);
extern f32 fn_1_4B040(const char *);
extern s16 lbl_3_bss_20844;

extern const f32 lbl_3_rodata_990[297];



typedef struct fn_3_1F81C_CustomizeObject fn_3_1F81C_CustomizeObject;

typedef struct {
    u32 flags;
    u8 pad[0x1c];
} fn_3_1F81C_CustomizeEntry;

struct fn_3_1F81C_CustomizeObject {
    u8 pad0[0x18];
    u16 count;
    u8 pad1[0x26];
    fn_3_1F81C_CustomizeEntry entries[1];
    u8 pad2[0xc];
    f32 value;
};

typedef struct {
    fn_3_1F81C_CustomizeObject *object;
} fn_3_1F81C_CustomizeSlot;

typedef struct {
    u8 pad0[8];
    fn_3_1F81C_CustomizeSlot *slot;
} fn_3_1F81C_CustomizeManager;

typedef struct {
    u8 pad0[0xc];
    fn_3_1F81C_CustomizeManager *manager;
} fn_3_1F81C_CustomizeRoot;





extern void fn_1_56018(s32);
extern void lbl_8006D784(void *);
extern f32 lbl_8006D188(s16);
extern void fn_1_560F0(s32, void *);
extern void fn_80072558(void);
extern void fn_1_55210(fn_3_1F81C_CustomizeObject *);

void fn_3_1F81C(void) {
    s16 i;
    fn_3_1F81C_CustomizeObject *obj;
    fn_3_1F81C_CustomizeEntry *entry;
    u32 n;

    i = 0;
    obj = ((fn_3_1F81C_CustomizeRoot *)&lbl_1_bss_38460)->manager->slot->object;
    entry = obj->entries;
    for (; i < obj->count; i++, entry++) {
        if (entry->flags & 0x20000) {
            fn_1_56018(1);
            lbl_8006D784(&(*(fn_3_1F81C_CustomizeObject * *)&lbl_801A6D00)->pad2[0]);
            n = lbl_801A66A0;
            (*(fn_3_1F81C_CustomizeObject * *)&lbl_801A6D00)->value = (*(const f32 (*)[28])&lbl_3_rodata_8F0)[0] -
                lbl_8006D188(((s32)(lbl_3_rodata_990[0] * (n % 180)) + 0x4000));
            fn_1_560F0(0, &(*(fn_3_1F81C_CustomizeObject * *)&lbl_801A6D00)->pad2[0]);
        }
    }
    fn_80072558();
    fn_1_55210(obj);
}
/* fzgx:end fn_3_1F81C */

/* fzgx:begin fn_3_28378 */
typedef struct Packet {
    u32 unk0;
    f32 x;
    f32 y;
    f32 z;
    u8 pad10[0x1c];
    f32 unk2c;
    u32 unk30;
    u8 pad34[0x1c];
    FontVertexCallback unk50;
    u8 pad54[4];
} Packet;



void fn_3_28378(s16 arg0, s16 arg1, s16 arg2, s32 arg3) {
    u32 fzgx_value;
    s16 c = arg2;
    s32 d = arg3;
    FontVertexCallback fnptr = fn_3_2406C;
    Packet packet;

    packet = (*(const Packet *)&lbl_1_rodata_26F8);
    packet.unk0 = d;
    packet.x = (arg0 - 8);
    packet.y = (arg1 - 1);
    packet.z = c;
    packet.unk30 = 0xf;
    if (fn_3_2406C) {
        packet.unk50 = fnptr;
        packet.unk30 |= 0x4000000;
    }
    packet.unk2c = (*(f32 (*)[28])&lbl_3_rodata_8F0)[0];
    fn_1_4F734( (FontDrawPacket*)(Packet *)(&packet));

    packet = (*(const Packet *)&lbl_1_rodata_26F8);
    packet.unk0 = d;
    packet.x = (arg0 + 8);
    packet.y = (arg1 - 1);
    packet.z = c;
    packet.unk30 = 0x8000d;
    if (fnptr) {
        packet.unk50 = fnptr;
        packet.unk30 |= 0x4000000;
    }
    packet.unk2c = (*(f32 (*)[28])&lbl_3_rodata_8F0)[0];
    fn_1_4F734( (FontDrawPacket*)(Packet *)(&packet));

    packet = (*(const Packet *)&lbl_1_rodata_26F8);
    packet.unk0 = d;
    packet.x = (arg0 - 8);
    packet.y = (arg1 + 1);
    packet.z = c;
    fzgx_value = 0x100007;
    packet.unk30 = fzgx_value;
    if (fnptr) {
        packet.unk50 = fnptr;
        packet.unk30 |= 0x4000000;
    }
    packet.unk2c = (*(f32 (*)[28])&lbl_3_rodata_8F0)[0];
    fn_1_4F734( (FontDrawPacket*)(Packet *)(&packet));

    packet = (*(const Packet *)&lbl_1_rodata_26F8);
    packet.unk0 = d;
    packet.x = (arg0 + 8);
    packet.y = (arg1 + 1);
    packet.z = c;
    packet.unk30 = 0x180005;
    if (fnptr) {
        packet.unk50 = fnptr;
        packet.unk30 |= 0x4000000;
    }
    packet.unk2c = (*(f32 (*)[28])&lbl_3_rodata_8F0)[0];
    fn_1_4F734( (FontDrawPacket*)(Packet *)(&packet));
}
/* fzgx:end fn_3_28378 */
