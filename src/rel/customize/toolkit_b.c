#include "types.h"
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
    u8 color[4];
    u8 pad3C[0x14];
    void (*draw)(void *, void *);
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

struct fn_3_1A264_lbl_1_bss_9F8_10_E20 {
    u16 unk_0;
    u8 pad_2[0x12];
};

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

struct fn_3_1A1D8_lbl_1_bss_9F8_0_E20 {
    u8 pad_0[0x10];
    u16 unk_10;
    u8 pad_12[0x2];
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

struct fn_3_1A1D8_lbl_1_bss_9F8 {
    struct fn_3_1A1D8_lbl_1_bss_9F8_0_E20 unk_0[1];
};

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

struct fn_3_1A264_lbl_1_bss_9F8 {
    u8 pad_0[0x10];
    struct fn_3_1A264_lbl_1_bss_9F8_10_E20 unk_10[1];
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

typedef struct {
    u8 r, g, b, a;
} fn_3_1C278_Fn3_1C278_Rgba;

typedef struct {
    u8 r, g, b, a;
} fn_3_1C8D0_Fn3_1C278_Rgba;

typedef struct {
    u32 image;
    f32 x, y, z;
    f32 scale_x, scale_y;
    f32 u0, v0, u1, v1;
    s16 rotation_z, rotation_y;
    f32 alpha;
    u32 flags;
    f32 depth;
    u8 color[4], color_add[4];
    u32 format;
    u16 width, height;
    void *pixels;
    void *secondary;
    void *color_ptr;
    u32 unk_54;
} fn_3_1C278_Fn3_1C278_Packet;

typedef struct {
    u32 image;
    f32 x, y, z;
    f32 scale_x, scale_y;
    f32 u0, v0, u1, v1;
    s16 rotation_z, rotation_y;
    f32 alpha;
    u32 flags;
    f32 depth;
    u8 color[4], color_add[4];
    u32 format;
    u16 width, height;
    void *pixels;
    void *secondary;
    void *color_ptr;
    u32 unk_54;
} fn_3_1C8D0_Fn3_1C278_Packet;

typedef struct {
    u8 pad_0[4];
    f32 unk_4;
    u8 pad_8[0xAC];
} Fn3_1C8D0_Entry;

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

typedef struct fn_3_273F4_FontVertex {
f32 x, y, z;
} fn_3_273F4_FontVertex;

typedef struct fn_3_273F4_FontDrawPacket fn_3_273F4_FontDrawPacket;

struct fn_3_273F4_FontDrawPacket {
u32 image;
f32 x, y, z;
f32 scale_x, scale_y;
f32 u0, v0, u1, v1;
s16 rotation_z, rotation_y;
f32 alpha;
u32 flags;
f32 depth;
u8 color[4], color_add[4];
u32 format;
u16 width, height;
void* pixels;
fn_3_273F4_FontDrawPacket* secondary;
void (*vertex_callback)(fn_3_273F4_FontDrawPacket* packet, fn_3_273F4_FontVertex* vertices);
u32 unk_54;
};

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
extern void fn_3_1C8D0(s16 id, void *color, f32 alpha);
extern u32 fn_3_2B750(s16, s16);
extern void fn_1_49410(void);
extern void fn_1_495FC(void);
extern void fn_1_495B0(u32 value);
extern void fn_1_4965C(u8 value);
extern void fn_1_495C8(u8 value);
extern void fn_1_4955C(f32 value1, f32 value2);
extern void fn_1_496FC(f32 value1, f32 value2);
extern void fn_1_4954C(f32 value);
extern void fn_1_49738(u32 value);
extern void fn_1_495A0(f32 value);
extern char *fn_1_14FEAC(s16 arg0, s16 arg1, s16 arg2, char *out, s16 arg4);
extern void fn_1_494DC(s16 index);
extern void fn_1_4962C(void);
extern void fn_1_49514(u32 *);
extern int fn_1_14EE00(s16 arg0, void *arg1, s16 arg2);
extern s16 fn_1_14EF40(void *arg0, void *arg1, void *arg2);
extern void fn_1_14F6F8(s16, s16, s16, char *);
extern void fn_1_136714(f32 arg0, f32 arg1, f32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, void* arg7);
extern void fn_1_51914(const FontDrawPacket *src);
extern void fn_1_51564(u16 first, u16 second, u16 third, u16 fourth, u16 fifth, u16 sixth);
extern void fn_1_5158C(FontDrawPacket *packet, u32 color, s16 x, s16 y);
extern void fn_1_51990(void *obj);
extern u32 fn_1_13EF64(u32, u32, u32, char *, u32, fn_3_1C278_Fn3_1C278_Rgba *, void *, f32);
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
extern void fn_1_5233C(void *arg0, void *arg1);
extern Fn3_1C8D0_Entry lbl_1_data_28060[];
extern void fn_80008BA8(void *dst, void *src, u32 size);
extern u32 lbl_1_rodata_26F8;
extern u32 lbl_801A66A8;
extern u16 fn_1_A5DB0(void);
extern s8 fn_1_A5DC4(void);
extern f32 lbl_8006D188(u32);
extern void fn_1_50164();
extern void fn_1_49590(f32 value);
extern void fn_1_4966C(f32 value1, f32 value2);
extern void fn_3_2406C(void);
extern void fn_3_240DC(void *, void *);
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
extern void fn_3_1C278(s16, s16, s16, s16, void *, f32);
extern void fn_1_133DBC(void* arg0);
extern void fn_1_8D1EC(void *, s32 (*)(u32), void *);
extern void fn_1_134AD4(void);
extern void fn_1_13ABA8(u32 arg0);
extern void fn_1_138120(void* arg0);
extern void fn_1_49748(f32 value);
extern void *fn_1_14EEC4(s16 index, void *obj, s16 subindex);
extern char *fn_1_14EA74(s16 arg0, char *arg1, s16 arg2);
extern f32 fn_1_A6FE8(void);
extern s32 fn_3_1EFE4(void);
extern u32 lbl_801A66C0[1];
extern void fn_3_2A2F8(s16, s16, s16, s16, s32);
extern void fn_3_7A08(s16 *arg0, s16 *arg1, int arg2);
extern void fn_3_225F8(s32 arg0, s32 arg1, s32 arg2);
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
extern void *fn_1_7F49C(s16 arg0, s16 arg1, void *arg2);
extern void fn_3_240A4(void);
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
extern void fn_3_28EBC(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6, u32 arg7, s16 arg8);
extern s32 fn_3_20B3C(u32);
extern void fn_3_1D338(s16);
extern void fn_3_0();
extern void fn_1_50A90(void *arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4);
extern void fn_80077B04(f32 value);
extern const f32 lbl_3_rodata_A68;
extern void fn_3_2C290(fn_3_2C290_Arg *arg0);

/* fzgx:begin fn_3_1C278 noprologue */
#include "types.h"
#include "rel/customize/globals.h"
#include "rel/customize/toolkit.h"


extern u32 lbl_801A6410;
extern void fn_1_46B4(u32, u32, u8 *, int);
extern const f32 lbl_3_rodata_740;
extern void fn_3_1ABD8(void *arg0, s16 x1, s16 y1, s16 x2, s16 y2, u32 *value);
extern void fn_3_1B130(void *, s16, s16, u32 *);
extern void fn_3_149AC(void);
extern void fn_3_1BA20(void *target, s16 x, s16 y, s16 z, s16 w, s32 *value);
extern void fn_3_1BF08(void *, s16, s16, s16, s16, u32 *);
extern u8 lbl_3_bss_A2458[8];
extern void fn_3_BD98(void);
extern void fn_3_BEF0(void);
extern void fn_3_BE88(void);
extern void fn_3_156A8(void);
extern void fn_80074188(s16, s16, s16, s16);
extern void fn_1_5233C(void *, void *);
extern struct fn_3_1A1D8_lbl_1_bss_9F8 lbl_1_bss_9F8;
extern u8 lbl_1_bss_38460[0x54];
extern u8 lbl_1_bss_7F0C0[];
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
extern void fn_3_15240(void *, s32, s16, u16, s32, s16);
extern s32 lbl_1_data_416B8[][3];
extern char *fn_1_7F49C(s16, s16, char *);
extern void fn_3_240A4(void);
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
extern u32 fn_1_F8DC4(s16, s16, void *);
extern char *fn_1_F8E30(s16, s16, char *);
extern s16 lbl_1_bss_962;
extern u32 strlen(const char *);
extern f32 fn_1_4B040(const char *);
extern s16 lbl_3_bss_20844;

#include "font.h"

/* Sprite packet as used here: the word at 0x50 carries the colour pointer. */
typedef struct {
    u32 image;
    f32 x, y, z;
    f32 scale_x, scale_y;
    f32 u0, v0, u1, v1;
    s16 rotation_z, rotation_y;
    f32 alpha;
    u32 flags;
    f32 depth;
    u8 color[4], color_add[4];
    u32 format;
    u16 width, height;
    void *pixels;
    void *secondary;
    void *color_ptr;
    u32 unk_54;
} fn_3_1C278_Fn3_1C278_Packet;

/* 16-byte records of lbl_3_bss_6D8C0, viewed from their field at +8. */
typedef struct {
    s16 name;
    u8 pad_2[14];
} fn_3_1C278_Fn3_1C278_Entry;

typedef struct {
    u8 r, g, b, a;
} fn_3_1C278_Fn3_1C278_Rgba;


extern u32 fn_3_1C8D0(s16, void *, f32);
extern char *fn_3_2B750(s16, s16);
extern void fn_1_49410(void);
extern void fn_1_495FC(void);
extern void fn_1_495B0(u32);
extern void fn_1_4965C(u8);
extern void fn_1_495C8(u8);
extern void fn_1_4955C(f32, f32);
extern void fn_1_496FC(f32, f32);
extern void fn_1_4954C(f32);
extern void fn_1_49738(void *);
extern void fn_1_495A0(f32);
extern char *fn_1_14FEAC(s16, s16, s16, char *, s16);
extern void fn_1_494DC(s16);
extern void fn_1_4962C(void);
extern void fn_1_49514(fn_3_1C278_Fn3_1C278_Rgba *);
extern char *fn_1_14EE00(s16, char *, s16);
extern s16 fn_1_14EF40(s16, s16, s16);
extern void fn_1_14F6F8(s16, s16, s16, char *);
extern void fn_1_136714(f32, f32, f32, s32, s32, s32, s32, void *);
extern void fn_1_51914(fn_3_1C278_Fn3_1C278_Packet *);
extern void fn_1_51564(u16, u16, u16, u16, u16, u16);
extern void fn_1_5158C(fn_3_1C278_Fn3_1C278_Packet *, u32, s16, s16);
extern void fn_1_51990(fn_3_1C278_Fn3_1C278_Packet *);
extern u32 fn_1_13EF64(u32, u32, u32, char *, u32, fn_3_1C278_Fn3_1C278_Rgba *, void *, f32);

#pragma section code_type ".fzgxpool"
/* Literals the TU pooled before this function (retail lbl_3_rodata_768 +0x0..+0x18). */
void fzgx_pool_fn_3_1C278(f32 *out) {
    *out = 0.7f;
}

void fzgx_pool_fn_3_1C278_colors(fn_3_1C278_Fn3_1C278_Rgba *c) {
    fn_3_1C278_Fn3_1C278_Rgba c1 = {0xFF, 0xFF, 0xFF, 0x00};
    fn_3_1C278_Fn3_1C278_Rgba c2 = {0xFF, 0xFF, 0x00, 0x00};
    fn_3_1C278_Fn3_1C278_Rgba c3 = {0xFF, 0x00, 0x00, 0x00};
    fn_3_1C278_Fn3_1C278_Rgba c4 = {0x00, 0x00, 0xFF, 0x00};
    c[0] = c1;
    c[1] = c2;
    c[2] = c3;
    c[3] = c4;
}
#pragma section code_type ".text"

void fn_3_1C278(s16 id, s16 a, s16 b, s16 c, void *color, f32 alpha) {
    char text[0x40];
    fn_3_1C278_Fn3_1C278_Packet packet;
    fn_3_1C278_Fn3_1C278_Packet icon;
    char desc[0xB8];
    fn_3_1C278_Fn3_1C278_Entry *table;
    s16 mode;
    s16 count;
    s32 col;
    s32 row;

    if (a == -1 || b == -1 || c == -1) {
        fn_3_1C8D0(id, color, alpha);
        return;
    }

    mode = lbl_3_bss_F0.unk_A;
    if (lbl_3_bss_F0.unk_A == 5) {
        fn_1_49410();
        fn_1_495FC();
        fn_1_495B0(0x80000000);
        fn_1_4965C(2);
        fn_1_495C8(1);
        fn_1_4955C(0.45833334f, 0.45833334f);
        fn_1_496FC(284.0f, 329.0f);
        fn_1_4954C(100.0f);
        if (color != NULL) {
            fn_1_49738(color);
        }
        fn_1_495A0(alpha);
        fn_1_4AE0C((const char *)&lbl_3_data_4B70, fn_1_14FEAC(a, b, c, text, mode));
    }

    fn_1_49410();
    fn_1_495C8(9);
    fn_1_494DC(0x23);
    fn_1_4962C();
    fn_1_4955C(0.9166667f, 0.9166667f);
    fn_1_496FC(284.0f, 360.0f);
    fn_1_4954C(100.0f);
    if (color != NULL) {
        fn_1_49738(color);
    }
    fn_1_495A0(alpha);
    fn_1_4AE0C((const char *)&lbl_3_data_4B70, fn_1_14FEAC(a, b, c, text, 0));

    fn_1_49410();
    fn_1_495FC();
    fn_1_495B0(0x80000000);
    fn_1_4965C(2);
    fn_1_4954C(100.0f);
    fn_1_4955C(0.5416667f, 0.5416667f);
    {
        fn_3_1C278_Fn3_1C278_Rgba color0 = {0xFF, 0xF2, 0x00, 0xFF};
        fn_1_49514(&color0);
    }
    if (color != NULL) {
        fn_1_49738(color);
    }
    fn_1_495A0(alpha);

    fn_1_496FC(441.0f, 332.0f);
    table = (fn_3_1C278_Fn3_1C278_Entry *)((u8 *)&lbl_3_bss_6D8C0 + 8);
    fn_1_4AE0C((const char *)&lbl_3_data_4B70, fn_1_14EE00(table[a].name, text, mode));
    fn_1_496FC(441.0f, 345.0f);
    fn_1_4AE0C((const char *)&lbl_3_data_4B70, fn_1_14EE00(table[c].name, text, mode));
    fn_1_496FC(441.0f, 358.0f);
    fn_1_4AE0C((const char *)&lbl_3_data_4B70, fn_1_14EE00(table[b].name, text, mode));

    count = fn_1_14EF40(a, b, c);
    fn_1_14F6F8(a, b, c, desc);

    fn_1_49410();
    fn_1_495FC();
    fn_1_495B0(0x80000000);
    fn_1_4965C(2);
    fn_1_4954C(100.0f);
    fn_1_4955C(0.48749998f, 0.5416667f);
    if (color != NULL) {
        fn_1_49738(color);
    }
    fn_1_495A0(alpha);
    fn_1_496FC(395.0f, 331.0f);
    fn_1_4AE0C(fn_3_2B750(0x1A, 0));
    fn_1_496FC(395.0f, 345.0f);
    fn_1_4AE0C(fn_3_2B750(0x1D, 0));
    fn_1_496FC(395.0f, 359.0f);
    fn_1_4AE0C(fn_3_2B750(0x1B, 0));

    packet = (*(fn_3_1C278_Fn3_1C278_Packet *)&lbl_1_rodata_26F8);
    packet.image = 0x8903;
    packet.x = 320.0f;
    packet.y = 362.0f;
    packet.z = 200.0f;
    packet.flags = 10;
    if (color != NULL) {
        packet.color_ptr = color;
        packet.flags |= 0x04000000;
    }
    packet.alpha = alpha;
    fn_1_4F734((FontDrawPacket *)&packet);

    fn_1_49410();
    fn_1_495FC();
    fn_1_495B0(0x80000000);
    fn_1_4965C(2);
    fn_1_496FC(323.0f, 381.0f);
    fn_1_4954C(100.0f);
    fn_1_4955C(0.5416667f, 0.5416667f);
    if (color != NULL) {
        fn_1_49738(color);
    }
    fn_1_495A0(alpha);
    fn_1_4AE0C((const char *)lbl_3_data_4B74, count);
    fn_1_136714(100.0f, 13.0f, alpha, count, 300, 381, 2, color);

    icon = (*(fn_3_1C278_Fn3_1C278_Packet *)&lbl_1_rodata_26F8);
    icon.image = 0x890F;
    row = id / 6;
    col = id % 6;
    icon.x = 0.007843138f + col / 6.0f;
    icon.y = 0.007843138f + row / 7.0f;
    icon.scale_x *= 0.14901961f;
    icon.scale_y *= 0.12941177f;
    fn_1_51914(&icon);

    packet = (*(fn_3_1C278_Fn3_1C278_Packet *)&lbl_1_rodata_26F8);
    packet.image = 0xA000;
    packet.flags = 10;
    fn_1_51564(0, 0, 0x78, 0x78, 6, 7);
    fn_1_5158C(&packet, packet.image, col, row);
    packet.x = 132.0f;
    packet.y = 362.0f;
    packet.z = 150.0f;
    packet.scale_x *= 0.8f;
    packet.scale_y *= 0.8f;
    fn_1_51990(&packet);
    if (color != NULL) {
        packet.color_ptr = color;
        packet.flags |= 0x04000000;
    }
    packet.alpha = alpha;
    fn_1_4F734((FontDrawPacket *)&packet);

    {
        fn_3_1C278_Fn3_1C278_Rgba color1 = {0xFF, 0xFF, 0x00, 0x00};
        fn_1_13EF64(0x1FB, 0x16A, 100, desc, 0x8906, &color1, color, 0.3f * alpha);
    }
}
/* fzgx:end fn_3_1C278 */

/* fzgx:begin fn_3_1C8D0 noprologue */
#include "types.h"
#include "rel/customize/globals.h"
#include "rel/customize/toolkit.h"


extern u32 lbl_801A6410;
extern void fn_1_46B4(u32, u32, u8 *, int);
extern const f32 lbl_3_rodata_740;
extern void fn_3_1ABD8(void *arg0, s16 x1, s16 y1, s16 x2, s16 y2, u32 *value);
extern void fn_3_1B130(void *, s16, s16, u32 *);
extern void fn_3_149AC(void);
extern void fn_3_1BA20(void *target, s16 x, s16 y, s16 z, s16 w, s32 *value);
extern void fn_3_1BF08(void *, s16, s16, s16, s16, u32 *);
extern u8 lbl_3_bss_A2458[8];
extern void fn_3_BD98(void);
extern void fn_3_BEF0(void);
extern void fn_3_BE88(void);
extern void fn_3_156A8(void);
extern void fn_80074188(s16, s16, s16, s16);
extern void fn_1_5233C(void *, void *);
extern struct fn_3_1A1D8_lbl_1_bss_9F8 lbl_1_bss_9F8;
extern u8 lbl_1_bss_38460[0x54];
extern u8 lbl_1_bss_7F0C0[];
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
extern void fn_3_15240(void *, s32, s16, u16, s32, s16);
extern s32 lbl_1_data_416B8[][3];
extern char *fn_1_7F49C(s16, s16, char *);
extern void fn_3_240A4(void);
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
extern u32 fn_1_F8DC4(s16, s16, void *);
extern char *fn_1_F8E30(s16, s16, char *);
extern s16 lbl_1_bss_962;
extern u32 strlen(const char *);
extern f32 fn_1_4B040(const char *);
extern s16 lbl_3_bss_20844;

#include "font.h"

extern u32 lbl_801A6410;
extern void fn_1_46B4(u32, u32, u8 *, int);
extern const f32 lbl_3_rodata_740;
extern void fn_3_1ABD8(void *arg0, s16 x1, s16 y1, s16 x2, s16 y2, u32 *value);
extern void fn_3_1B130(void *, s16, s16, u32 *);
extern void fn_3_149AC(void);
extern void fn_3_1BA20(void *target, s16 x, s16 y, s16 z, s16 w, s32 *value);
extern void fn_3_1BF08(void *, s16, s16, s16, s16, u32 *);

extern void fn_3_BD98(void);
extern void fn_3_BEF0(void);
extern void fn_3_BE88(void);
extern void fn_3_156A8(void);
extern void fn_80074188(s16, s16, s16, s16);
extern void fn_1_5233C(void *, void *);

#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") static void fn_3_1C8D0_fzgx_pool_prime1(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.699999988079071f;
}
static const u32 fn_3_1C8D0_fzgx_pool_table2[6] = {0xFFFFFF00, 0xFFFF0000, 0xFF000000, 0x0000FF00, 0xFFF200FF, 0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_1C8D0_fzgx_pool_keep2(void) { const u32 *volatile cp; cp = fn_3_1C8D0_fzgx_pool_table2; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_1C8D0_fzgx_pool_prime3(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.4583333432674408f;
    s = 284.0f;
    s = 329.0f;
    s = 100.0f;
    s = 0.9166666865348816f;
    s = 360.0f;
    s = 0.5416666865348816f;
    s = 441.0f;
    s = 332.0f;
    s = 345.0f;
    s = 358.0f;
    s = 0.48749998211860657f;
    s = 395.0f;
    s = 331.0f;
    s = 359.0f;
    s = 320.0f;
    s = 362.0f;
    s = 200.0f;
    s = 323.0f;
    s = 381.0f;
    s = 13.0f;
    s = 0.007843137718737125f;
    s = 6.0f;
    s = 7.0f;
    s = 0.14901961386203766f;
    s = 0.12941177189350128f;
    s = 132.0f;
    s = 150.0f;
    s = 0.800000011920929f;
    s = 0.30000001192092896f;
    s = 0.0f;
    d = 4503601774854144.0;
}
#pragma section code_type ".text"

/* Sprite packet as used here: the word at 0x50 carries the colour pointer. */
typedef struct {
    u32 image;
    f32 x, y, z;
    f32 scale_x, scale_y;
    f32 u0, v0, u1, v1;
    s16 rotation_z, rotation_y;
    f32 alpha;
    u32 flags;
    f32 depth;
    u8 color[4], color_add[4];
    u32 format;
    u16 width, height;
    void *pixels;
    void *secondary;
    void *color_ptr;
    u32 unk_54;
} fn_3_1C8D0_Fn3_1C278_Packet;

/* 16-byte records of lbl_3_bss_6D8C0, viewed from their field at +8. */
typedef struct {
    s16 name;
    u8 pad_2[14];
} fn_3_1C8D0_Fn3_1C278_Entry;

typedef struct {
    u8 r, g, b, a;
} fn_3_1C8D0_Fn3_1C278_Rgba;

extern char *fn_3_2B750(s16, s16);
extern void fn_1_49410(void);
extern void fn_1_495FC(void);
extern void fn_1_495B0(u32);
extern void fn_1_4965C(u8);
extern void fn_1_495C8(u8);
extern void fn_1_4955C(f32, f32);
extern void fn_1_496FC(f32, f32);
extern void fn_1_4954C(f32);
extern void fn_1_49738(void *);
extern void fn_1_495A0(f32);
extern char *fn_1_14FEAC(s16, s16, s16, char *, s16);
extern void fn_1_494DC(s16);
extern void fn_1_4962C(void);
extern void fn_1_49514(fn_3_1C8D0_Fn3_1C278_Rgba *);
extern char *fn_1_14EE00(s16, char *, s16);
extern s16 fn_1_14EF40(s16, s16, s16);
extern void fn_1_14F6F8(s16, s16, s16, char *);
extern void fn_1_136714(f32, f32, f32, s32, s32, s32, s32, void *);
extern void fn_1_51914(fn_3_1C8D0_Fn3_1C278_Packet *);
extern void fn_1_51564(u16, u16, u16, u16, u16, u16);
extern void fn_1_5158C(fn_3_1C8D0_Fn3_1C278_Packet *, u32, s16, s16);
extern void fn_1_51990(fn_3_1C8D0_Fn3_1C278_Packet *);
extern u32 fn_1_13EF64(u32, u32, u32, char *, u32, fn_3_1C8D0_Fn3_1C278_Rgba *, void *, f32);

typedef struct {
    u8 pad_0[4];
    f32 unk_4;
    u8 pad_8[0xAC];
} Fn3_1C8D0_Entry;
extern Fn3_1C8D0_Entry lbl_1_data_28060[];
extern void fn_80008BA8(void *, void *, u32);

#define SWAP_KIND(v) \
    switch (v) { \
    case 0: kind = 1; break; \
    case 1: kind = 1; break; \
    case 2: kind = 3; break; \
    case 3: kind = 5; break; \
    case 4: kind = 7; break; \
    case 5: kind = 9; break; \
    }

#define BAR(IMG, X, Y, Z, FLAGS) \
    packet = (*(fn_3_1C8D0_Fn3_1C278_Packet *)&lbl_1_rodata_26F8); \
    packet.image = IMG; \
    packet.x = X; \
    packet.y = Y; \
    packet.z = Z; \
    packet.flags = FLAGS; \
    if (color != NULL) { \
        packet.color_ptr = color; \
        packet.flags |= 0x04000000; \
    } \
    packet.alpha = alpha; \
    fn_1_4F734((FontDrawPacket *)&packet);

void fn_3_1C8D0(s16 id, void *color, f32 alpha) {
    char desc[0xB4];
    fn_3_1C8D0_Fn3_1C278_Packet packet;
    fn_3_1C8D0_Fn3_1C278_Packet icon;
    char text[0x40];
    s16 mode;
    s16 level;
    s16 kind;
    s32 idx;
    s32 col;
    s32 row;

    mode = lbl_3_bss_F0.unk_A;
    if (id == -1) {
        if (lbl_3_bss_F0.unk_A == 5) {
            fn_1_49410();
            fn_1_495FC();
            fn_1_495B0(0x80000000);
            fn_1_4965C(2);
            fn_1_495C8(1);
            fn_1_4955C(0.45833334f, 0.45833334f);
            fn_1_496FC(320.0f, 380.0f);
            fn_1_4954C(100.0f);
            if (color != NULL) {
                fn_1_49738(color);
            }
            fn_1_495A0(alpha);
            fn_1_4AE0C(fn_3_2B750(0xF, mode));
        }
        BAR(0x891F, 320.0f, 362.0f, 200.0f, 0xF)
        BAR(0x891F, 320.0f, 362.0f, 200.0f, 0x8000D)
        BAR(0x891F, 320.0f, 362.0f, 200.0f, 0x100007)
        BAR(0x891F, 320.0f, 362.0f, 200.0f, 0x180005)
        BAR(0x890A, 320.0f, 334.0f, 100.0f, 6)
    } else {
        u32 images[41] = {
            0x4A00, 0x5400, 0x3800, 0x3E00, 0x3700, 0x5500, 0x3000, 0x3500,
            0x3A00, 0x4000, 0x4400, 0x5000, 0x3300, 0x2E00, 0x3100, 0x4F00,
            0x3900, 0x3D00, 0x4C00, 0x3F00, 0x4800, 0x5200, 0x4500, 0x5300,
            0x3C00, 0x5600, 0x4300, 0x4200, 0x3200, 0x2F00, 0x3400, 0x3600,
            0x4D00, 0x4600, 0x4100, 0x5100, 0x4E00, 0x4700, 0x3B00, 0x4B00,
            0x4900,
        };

        if (lbl_3_bss_F0.unk_A == 5) {
            fn_1_49410();
            fn_1_495FC();
            fn_1_495B0(0x80000000);
            fn_1_4965C(2);
            fn_1_495C8(1);
            fn_1_4955C(0.45833334f, 0.45833334f);
            fn_1_496FC(284.0f, 329.0f);
            fn_1_4954C(100.0f);
            if (color != NULL) {
                fn_1_49738(color);
            }
            fn_1_495A0(alpha);
            fn_1_4AE0C((const char *)&lbl_3_data_4B70, fn_1_7F49C(id, mode, text));
        }

        packet = (*(fn_3_1C8D0_Fn3_1C278_Packet *)&lbl_1_rodata_26F8);
        idx = id;
        packet.image = images[idx];
        packet.x = 284.0f;
        packet.y = 360.0f;
        packet.z = 100.0f;
        packet.flags = 10;
        if (color != NULL) {
            packet.flags |= 0x04000000;
            packet.color_ptr = fn_3_240A4;
        }
        packet.alpha = alpha;
        fn_1_4F734((FontDrawPacket *)&packet);

        fn_80008BA8(desc, &lbl_1_data_28060[idx], 0xB4);
        level = lbl_1_data_28060[idx].unk_4;

        fn_1_49410();
        fn_1_495FC();
        fn_1_495B0(0x80000000);
        fn_1_4965C(2);
        fn_1_4954C(100.0f);
        fn_1_4955C(0.5416667f, 0.5416667f);
        {
            fn_3_1C8D0_Fn3_1C278_Rgba color0 = {0xFF, 0xF2, 0x00, 0xFF};
            fn_1_49514(&color0);
        }
        if (color != NULL) {
            fn_1_49738(color);
        }
        fn_1_495A0(alpha);

        SWAP_KIND(lbl_1_data_416B8[idx][0])
        fn_1_496FC(441.0f, 331.0f);
        fn_1_4AE0C((const char *)&lbl_3_data_4B70, fn_1_14EE00(kind, text, mode));
        SWAP_KIND(lbl_1_data_416B8[idx][1])
        fn_1_496FC(441.0f, 345.0f);
        fn_1_4AE0C((const char *)&lbl_3_data_4B70, fn_1_14EE00(kind, text, mode));
        SWAP_KIND(lbl_1_data_416B8[idx][2])
        fn_1_496FC(441.0f, 359.0f);
        fn_1_4AE0C((const char *)&lbl_3_data_4B70, fn_1_14EE00(kind, text, mode));

        fn_1_49410();
        fn_1_495FC();
        fn_1_495B0(0x80000000);
        fn_1_4965C(2);
        fn_1_4954C(100.0f);
        fn_1_4955C(0.40625f, 0.5416667f);
        if (color != NULL) {
            fn_1_49738(color);
        }
        fn_1_495A0(alpha);
        fn_1_496FC(395.0f, 331.0f);
        fn_1_4AE0C(fn_3_2B750(0x1A, 0));
        fn_1_496FC(395.0f, 345.0f);
        fn_1_4AE0C(fn_3_2B750(0x1D, 0));
        fn_1_496FC(395.0f, 359.0f);
        fn_1_4AE0C(fn_3_2B750(0x1B, 0));

        BAR(0x8903, 320.0f, 362.0f, 200.0f, 10)

        fn_1_49410();
        fn_1_495FC();
        fn_1_495B0(0x80000000);
        fn_1_4965C(2);
        fn_1_496FC(323.0f, 381.0f);
        fn_1_4954C(100.0f);
        fn_1_4955C(0.5416667f, 0.5416667f);
        if (color != NULL) {
            fn_1_49738(color);
        }
        fn_1_495A0(alpha);
        fn_1_4AE0C((const char *)lbl_3_data_4B74, level);
        fn_1_136714(100.0f, 13.0f, alpha, level, 300, 381, 2, color);

        icon = (*(fn_3_1C8D0_Fn3_1C278_Packet *)&lbl_1_rodata_26F8);
        icon.image = 0x890F;
        col = id % 6;
        row = id / 6;
        icon.x = 0.007843138f + col / 6.0f;
        icon.y = 0.007843138f + row / 7.0f;
        icon.scale_x *= 0.14901961f;
        icon.scale_y *= 0.12941177f;
        fn_1_51914(&icon);

        packet = (*(fn_3_1C8D0_Fn3_1C278_Packet *)&lbl_1_rodata_26F8);
        packet.image = 0xA000;
        packet.flags = 10;
        fn_1_51564(0, 0, 0x78, 0x78, 6, 7);
        fn_1_5158C(&packet, packet.image, col, row);
        packet.x = 132.0f;
        packet.y = 362.0f;
        packet.z = 150.0f;
        packet.scale_x *= 0.8f;
        packet.scale_y *= 0.8f;
        fn_1_51990(&packet);
        if (color != NULL) {
            packet.color_ptr = color;
            packet.flags |= 0x04000000;
        }
        packet.alpha = alpha;
        fn_1_4F734((FontDrawPacket *)&packet);

        {
            fn_3_1C8D0_Fn3_1C278_Rgba color1 = {0xFF, 0xFF, 0x00, 0x00};
            fn_1_13EF64(0x1FB, 0x16A, 100, desc, 0x8906, &color1, color, 0.3f * alpha);
        }
    }
}
/* fzgx:end fn_3_1C8D0 */

/* fzgx:begin fn_3_1D338 noprologue */
#include "types.h"

#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") static void fzgx_pool_prime1(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.699999988079071f;
}
static const u32 fzgx_pool_table2[6] = {0xFFFFFF00, 0xFFFF0000, 0xFF000000, 0x0000FF00, 0xFFF200FF, 0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep2(void) { const u32 *volatile cp; cp = fzgx_pool_table2; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime3(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.4583333432674408f;
    s = 284.0f;
    s = 329.0f;
    s = 100.0f;
    s = 0.9166666865348816f;
    s = 360.0f;
    s = 0.5416666865348816f;
    s = 441.0f;
    s = 332.0f;
    s = 345.0f;
    s = 358.0f;
    s = 0.48749998211860657f;
    s = 395.0f;
    s = 331.0f;
    s = 359.0f;
    s = 320.0f;
    s = 362.0f;
    s = 200.0f;
    s = 323.0f;
    s = 381.0f;
    s = 13.0f;
    s = 0.007843137718737125f;
    s = 6.0f;
    s = 7.0f;
    s = 0.14901961386203766f;
    s = 0.12941177189350128f;
    s = 132.0f;
    s = 150.0f;
    s = 0.800000011920929f;
    s = 0.30000001192092896f;
}
static const u32 fzgx_pool_table4[1] = {0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep4(void) { const u32 *volatile cp; cp = fzgx_pool_table4; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime5(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 4503601774854144.0;
}
static const u32 fzgx_pool_table6[43] = {0x00004A00, 0x00005400, 0x00003800, 0x00003E00, 0x00003700, 0x00005500, 0x00003000, 0x00003500, 0x00003A00, 0x00004000, 0x00004400, 0x00005000, 0x00003300, 0x00002E00, 0x00003100, 0x00004F00, 0x00003900, 0x00003D00, 0x00004C00, 0x00003F00, 0x00004800, 0x00005200, 0x00004500, 0x00005300, 0x00003C00, 0x00005600, 0x00004300, 0x00004200, 0x00003200, 0x00002F00, 0x00003400, 0x00003600, 0x00004D00, 0x00004600, 0x00004100, 0x00005100, 0x00004E00, 0x00004700, 0x00003B00, 0x00004B00, 0x00004900, 0xFFF200FF, 0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep6(void) { const u32 *volatile cp; cp = fzgx_pool_table6; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime7(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 380.0f;
    s = 334.0f;
    s = 0.40625f;
}
static const u32 fzgx_pool_color0[1] = {0x00000000};
static const u32 fzgx_pool_color1[1] = {0x00000000};
static const u32 fzgx_pool_color2[1] = {0x00000000};
static const u32 fzgx_pool_color3[1] = {0x00000000};
static const u32 fzgx_pool_color4[1] = {0x00000000};
static const u32 fzgx_pool_color5[1] = {0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep8(void) { const u32 *volatile cp; cp = fzgx_pool_color0; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime9(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 480.0f;
    s = 640.0f;
    s = 62.0f;
    s = 1.3411765098571777f;
    s = 8.0f;
    s = 0.125f;
    s = 1.0f;
    s = 0.5f;
    s = 215.0f;
    s = 3.0f;
    s = 180.0f;
    s = 90.0f;
    s = 240.0f;
    s = 44.0f;
    s = 89.9000015258789f;
    s = 40.0f;
    s = 16384.0f;
    s = 65536.0f;
    s = 60.0f;
    s = 80.0f;
    s = 460.0f;
    s = 0.6666666865348816f;
    s = 0.6078431606292725f;
    s = -3.0f;
    s = 0.0f;
    s = 0.6196078658103943f;
    s = 0.5058823823928833f;
    s = 216.0f;
    s = 0.20000000298023224f;
    s = 140.0f;
    s = 250.0f;
    s = 400.0f;
    s = 550.0f;
    s = 0.46666666865348816f;
    d = 4503599627370496.0;
}
#pragma section code_type ".text"

struct fn_3_1D338_sprite {
    u32 unk0;
    f32 x;
    f32 y;
    f32 z;
    u8 pad10[0x1C];
    f32 unk2C;
    u32 unk30;
    u8 pad34[4];
    u8 color[4];
    u8 pad3C[0x14];
    void (*draw)(void *, void *);
    u8 pad54[4];
};

struct fn_3_1D338_bss_F0 {
    u8 pad0[0xA];
    s16 unkA;
    s16 unkC;
    s16 unkE[11];
    u32 unk24;
    u8 pad28[2];
    s16 unk2A;
};

struct fn_3_1D338_a2460 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
};

extern struct fn_3_1D338_bss_F0 lbl_3_bss_F0;
extern struct fn_3_1D338_a2460 lbl_3_bss_A2460;
extern struct fn_3_1D338_sprite lbl_1_rodata_26F8;
extern u32 lbl_801A66A8;

extern u16 fn_1_A5DB0(void);
extern s8 fn_1_A5DC4(void);
extern f32 lbl_8006D188(s32);
extern void fn_1_50164(f32, f32, f32, f32, void *);
extern void fn_1_49410(void);
extern void fn_1_4954C(f32);
extern void fn_1_4955C(f32, f32);
extern void fn_1_49590(f32);
extern void fn_1_495A0(f32);
extern void fn_1_495C8(s32);
extern void fn_1_4966C(f32, f32);
extern void fn_1_496FC(f32, f32);
extern void fn_1_49738(void (*)(void *, void *));
extern void fn_1_4AE0C(const char *, ...);
extern u32 fn_3_2B750(s16, s16);
extern void fn_3_2406C(void *, void *);
extern void fn_3_240DC(void *, void *);
extern void fn_1_5233C(void *, void *);



#define SETUP_SPRITE(id, xv, yv, zv)                                          \
    do {                                                                      \
        sprite = lbl_1_rodata_26F8;                                           \
        sprite.unk0 = id;                                                   \
        sprite.x = xv;                                                      \
        sprite.y = yv;                                                      \
        sprite.z = zv;                                                      \
        sprite.unk30 = 10;                                                    \
        if (!fn_1_A5DC4()) {                                                  \
            sprite.draw = fn_3_2406C;                                         \
            sprite.unk30 |= 0x04000000;                                       \
        }                                                                     \
    } while (0)

#define SET_COLOR()                                                           \
    do {                                                                      \
        v = lbl_8006D188((16384.0f + 65536.0f *                          \
            (lbl_801A66A8 % 60) / 60.0f));                          \
        sprite.color[0] = 40.0f + (40.0f * v);                                          \
        v = lbl_8006D188((16384.0f + 65536.0f *                          \
            (lbl_801A66A8 % 60) / 60.0f));                          \
        sprite.color[1] = 80.0f + (80.0f * v);                                          \
        v = lbl_8006D188((16384.0f + 65536.0f *                          \
            (lbl_801A66A8 % 60) / 60.0f));                          \
        sprite.color[2] = 80.0f + (80.0f * v);                                          \
    } while (0)



#pragma opt_propagation off
static inline f32 fn_3_1D338_operand(f32 right, f32 left) { return left * right; }
void fn_3_1D338(s16 kind) {
    struct fn_3_1D338_sprite sprite;
    u32 v29;
    f32 f31;
    f32 f30;
    f32 f29;
    f32 v;
    f32 w;
    f32 clamped;
    f32 lab_t0;

    v29 = 640;
    f31 = fn_1_A5DB0() / 480.0f;
    f30 = 640.0f;
    f29 = 62.0f;
    if (fn_1_A5DC4()) {
        s32 w = 640;
        w *= 1.3411765098571777f; v29 = w; f30 *= 1.3411765098571777f;
    }
    if ((lbl_3_bss_F0.unk24 & 0x80000000) &&
        (lbl_3_bss_F0.unk24 & 0x20000000)) {
        if (lbl_3_bss_F0.unk2A < 8.0f) {
            f29 = 8.0f;
            {
                f32 product = ((((s16)v29 * (f32)lbl_3_bss_F0.unk2A)));
                product *= ((0.125f));
                v = product;
            }
clamped = 8.0f;
clamped = (v < clamped) ? clamped : ((v > ( (s16)v29)) ? ( (s16)v29) : v);
f30 = clamped;
        } else if (lbl_3_bss_F0.unk2A < 16) {
            v = fn_3_1D338_operand((0.125f), ((62.0f * (lbl_3_bss_F0.unk2A - 8.0f))));
clamped = (v < ( 8.0f)) ? ( 8.0f) : ((v > ( 62.0f)) ? ( 62.0f) : v);
f29 = clamped;
            f30 = (s16)v29;
        } else {
            f29 = 62.0f;
            f30 = (s16)v29;
        }
    } else if ((lbl_3_bss_F0.unk24 & 0x80000000) &&
               (lbl_3_bss_F0.unk24 & 0x10000000)) {
        if (lbl_3_bss_F0.unk2A < 8.0f) {
            v = 62.0f * (1.0f - (lbl_3_bss_F0.unk2A / 8.0f));
clamped = (v < ( 8.0f)) ? ( 8.0f) : ((v > ( 62.0f)) ? ( 62.0f) : v);
f29 = clamped;
            f30 = (s16)v29;
        } else if (lbl_3_bss_F0.unk2A < 16) {
            f29 = 8.0f;
            v = (s16)v29 * (1.0f - ((lbl_3_bss_F0.unk2A - 8.0f) / 8.0f));
clamped = (v < ( 8.0f)) ? ( 8.0f) : ((v > ( (s16)v29)) ? ( (s16)v29) : v);
f30 = clamped;
        } else {
            f30 = 8.0f;
            f29 = 8.0f;
        }
    }
    lbl_3_bss_A2460.unk0 = (320.0f - (f30 / 2.0f));
    lbl_3_bss_A2460.unk4 = f30;
    lbl_3_bss_A2460.unk2 = ((215.0f - (f29 / 2.0f)) * f31);
    lbl_3_bss_A2460.unk6 = (f29 * f31);

    sprite = lbl_1_rodata_26F8;
    sprite.unk0 = 0x8929;
    sprite.x = 320.0f;
    sprite.y = 215.0f;
    sprite.z = 100.0f;
    sprite.unk30 = 10;
    fn_1_50164(f30, f29, 3.0f, 3.0f, &sprite);

    if (fn_1_A5DC4()) {
        if (lbl_3_bss_F0.unk24 & 0x80000000) {
            if (lbl_3_bss_F0.unk24 & 0x20000000) {
                return;
            }
            if (lbl_3_bss_F0.unk24 & 0x10000000) {
                return;
            }
        }
    } else if (f30 != (s16)v29) {
        return;
    }

    switch (kind) {
    case 0:
        SETUP_SPRITE(0x8920, 180.0f, 215.0f, 90.0f);
        fn_1_50164(240.0f, 44.0f, 8.0f, 8.0f, &sprite);

        SETUP_SPRITE(0x8913, 180.0f, 215.0f, 89.9f);
        sprite.unk2C = 0.5f;
        if ((*((lbl_3_bss_F0.unkC) + lbl_3_bss_F0.unkE)) == 0) {
            SET_COLOR();
        } else {
            *(u32 *)sprite.color = (*((0) + (fzgx_pool_color0)));
        }
        fn_1_50164(240.0f, 44.0f, 7.0f, 7.0f, &sprite);

        SETUP_SPRITE(0x8920, 460.0f, 215.0f, 90.0f);
        fn_1_50164(240.0f, 44.0f, 8.0f, 8.0f, &sprite);

        SETUP_SPRITE(0x8913, 460.0f, 215.0f, 89.9f);
        sprite.unk2C = 0.5f;
        if ((*((lbl_3_bss_F0.unkC) + lbl_3_bss_F0.unkE)) == 1) {
            SET_COLOR();
        } else {
            *(u32 *)sprite.color = (*((0) + (fzgx_pool_color1)));
        }
        fn_1_50164(240.0f, 44.0f, 7.0f, 7.0f, &sprite);

        fn_1_49410();
        fn_1_495C8(9);
        fn_1_4955C(0.6666666865348816f, 0.6666666865348816f);
        switch (lbl_3_bss_F0.unkA) {
        case 5:
            fn_1_4955C(0.6078431606292725f, 0.6078431606292725f);
            break;
        case 0:
        default:
            fn_1_4966C(-3.0f, 0.0f);
            lab_t0 = 0.5f;
            fn_1_49590(lab_t0);
            fn_1_4955C(0.6196078658103943f, 0.5058823823928833f);
            break;
        }
        fn_1_496FC(180.0f, 215.0f);
        fn_1_4954C(80.0f);
        if (!fn_1_A5DC4()) {
            fn_1_49738(fn_3_240DC);
        } else {
            fn_1_49738(fn_1_5233C);
        }
        fn_1_4AE0C((const char *)fn_3_2B750(16, lbl_3_bss_F0.unkA));
        fn_1_496FC(460.0f, 215.0f);
        fn_1_4954C(80.0f);
        if (!fn_1_A5DC4()) {
            fn_1_49738(fn_3_240DC);
        } else {
            fn_1_49738(fn_1_5233C);
        }
        fn_1_4AE0C((const char *)fn_3_2B750(17, lbl_3_bss_F0.unkA));
        break;
    case 1:
    case 2:
        SETUP_SPRITE(0x8920, 100.0f, 216.0f, 90.0f);
        if (kind == 2) {
            sprite.unk2C = 0.20000000298023224f;
        }
        fn_1_50164(140.0f, 44.0f, 8.0f, 8.0f, &sprite);

        SETUP_SPRITE(0x8913, 100.0f, 216.0f, 89.9f);
        sprite.unk2C = 0.5f;
        if (kind == 2) {
            sprite.unk2C = 0.20000000298023224f;
        }
        if ((*((lbl_3_bss_F0.unkC) + lbl_3_bss_F0.unkE)) == 0) {
            SET_COLOR();
        } else {
            *(u32 *)sprite.color = (*((0) + (fzgx_pool_color2)));
        }
        fn_1_50164(140.0f, 44.0f, 7.0f, 7.0f, &sprite);

        SETUP_SPRITE(0x8920, 250.0f, 216.0f, 90.0f);
        if (kind == 2) {
            sprite.unk2C = 0.20000000298023224f;
        }
        fn_1_50164(140.0f, 44.0f, 8.0f, 8.0f, &sprite);

        SETUP_SPRITE(0x8913, 250.0f, 216.0f, 89.9f);
        sprite.unk2C = 0.5f;
        if (kind == 2) {
            sprite.unk2C = 0.20000000298023224f;
        }
        if ((*((lbl_3_bss_F0.unkC) + lbl_3_bss_F0.unkE)) == 1) {
            SET_COLOR();
        } else {
            *(u32 *)sprite.color = (*((0) + (fzgx_pool_color3)));
        }
        fn_1_50164(140.0f, 44.0f, 7.0f, 7.0f, &sprite);

        SETUP_SPRITE(0x8920, 400.0f, 216.0f, 90.0f);
        fn_1_50164(140.0f, 44.0f, 8.0f, 8.0f, &sprite);

        SETUP_SPRITE(0x8913, 400.0f, 216.0f, 89.9f);
        sprite.unk2C = 0.5f;
        if ((*((lbl_3_bss_F0.unkC) + lbl_3_bss_F0.unkE)) == 2) {
            SET_COLOR();
        } else {
            *(u32 *)sprite.color = (*((0) + (fzgx_pool_color4)));
        }
        fn_1_50164(140.0f, 44.0f, 7.0f, 7.0f, &sprite);

        SETUP_SPRITE(0x8920, 550.0f, 216.0f, 90.0f);
        fn_1_50164(140.0f, 44.0f, 8.0f, 8.0f, &sprite);

        SETUP_SPRITE(0x8913, 550.0f, 216.0f, 89.9f);
        sprite.unk2C = 0.5f;
        if ((*((lbl_3_bss_F0.unkC) + lbl_3_bss_F0.unkE)) == 3) {
            SET_COLOR();
        } else {
            *(u32 *)sprite.color = (*((0) + (fzgx_pool_color5)));
        }
        fn_1_50164(140.0f, 44.0f, 7.0f, 7.0f, &sprite);

        fn_1_49410();
        fn_1_495C8(9);
        fn_1_4955C(0.6666666865348816f, 0.6666666865348816f);
        switch (lbl_3_bss_F0.unkA) {
        case 5:
            break;
        case 0:
        default:
            fn_1_49590(0.5f);
            fn_1_4955C(0.46666666865348816f, 0.6666666865348816f);
            break;
        }
        fn_1_496FC(100.0f, 216.0f);
        fn_1_4954C(80.0f);
        if (!fn_1_A5DC4()) {
            fn_1_49738(fn_3_240DC);
        } else {
            fn_1_49738(fn_1_5233C);
        }
        if (kind == 2) {
            fn_1_495A0(0.20000000298023224f);
        }
        fn_1_4AE0C((const char *)fn_3_2B750(11, lbl_3_bss_F0.unkA));
        if (!fn_1_A5DC4()) {
            fn_1_49738(fn_3_240DC);
        } else {
            fn_1_49738(fn_1_5233C);
        }
        fn_1_496FC(250.0f, 216.0f);
        fn_1_4954C(80.0f);
        if (kind == 2) {
            fn_1_495A0(0.20000000298023224f);
        }
        fn_1_4AE0C((const char *)fn_3_2B750(12, lbl_3_bss_F0.unkA));
        if (!fn_1_A5DC4()) {
            fn_1_49738(fn_3_240DC);
        } else {
            fn_1_49738(fn_1_5233C);
        }
        fn_1_496FC(400.0f, 216.0f);
        fn_1_4954C(80.0f);
        fn_1_495A0(1.0f);
        fn_1_4AE0C((const char *)fn_3_2B750(13, lbl_3_bss_F0.unkA));
        if (!fn_1_A5DC4()) {
            fn_1_49738(fn_3_240DC);
        } else {
            fn_1_49738(fn_1_5233C);
        }
        fn_1_496FC(550.0f, 216.0f);
        fn_1_4954C(80.0f);
        fn_1_495A0(1.0f);
        fn_1_4AE0C((const char *)fn_3_2B750(14, lbl_3_bss_F0.unkA));
    }
}

#pragma opt_propagation reset
/* fzgx:end fn_3_1D338 */

/* fzgx:begin fn_3_1EC2C noprologue */
#include "types.h"
#include "rel/customize/globals.h"
#include "rel/customize/toolkit.h"


extern u32 lbl_801A6410;
extern void fn_1_46B4(u32, u32, u8 *, int);
extern const f32 lbl_3_rodata_740;
extern void fn_3_1ABD8(void *arg0, s16 x1, s16 y1, s16 x2, s16 y2, u32 *value);
extern void fn_3_1B130(void *, s16, s16, u32 *);
extern void fn_3_149AC(void);
extern void fn_3_1BA20(void *target, s16 x, s16 y, s16 z, s16 w, s32 *value);
extern void fn_3_1BF08(void *, s16, s16, s16, s16, u32 *);
extern u8 lbl_3_bss_A2458[8];
extern void fn_3_BD98(void);
extern void fn_3_BEF0(void);
extern void fn_3_BE88(void);
extern void fn_3_156A8(void);
extern void fn_80074188(s16, s16, s16, s16);
extern void fn_1_5233C(void *, void *);
extern struct fn_3_1A1D8_lbl_1_bss_9F8 lbl_1_bss_9F8;
extern u8 lbl_1_bss_38460[0x54];
extern u8 lbl_1_bss_7F0C0[];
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
extern void fn_3_15240(void *, s32, s16, u16, s32, s16);
extern s32 lbl_1_data_416B8[][3];
extern char *fn_1_7F49C(s16, s16, char *);
extern void fn_3_240A4(void);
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
extern u32 fn_1_F8DC4(s16, s16, void *);
extern char *fn_1_F8E30(s16, s16, char *);
extern s16 lbl_1_bss_962;
extern u32 strlen(const char *);
extern f32 fn_1_4B040(const char *);
extern s16 lbl_3_bss_20844;

#include "types.h"

#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") static void fn_3_1EC2C_fzgx_pool_prime1(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.699999988079071f;
}
static const u32 fn_3_1EC2C_fzgx_pool_table2[6] = {0xFFFFFF00, 0xFFFF0000, 0xFF000000, 0x0000FF00, 0xFFF200FF, 0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_1EC2C_fzgx_pool_keep2(void) { const u32 *volatile cp; cp = fn_3_1EC2C_fzgx_pool_table2; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_1EC2C_fzgx_pool_prime3(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.4583333432674408f;
    s = 284.0f;
    s = 329.0f;
    s = 100.0f;
    s = 0.9166666865348816f;
    s = 360.0f;
    s = 0.5416666865348816f;
    s = 441.0f;
    s = 332.0f;
    s = 345.0f;
    s = 358.0f;
    s = 0.48749998211860657f;
    s = 395.0f;
    s = 331.0f;
    s = 359.0f;
    s = 320.0f;
    s = 362.0f;
    s = 200.0f;
    s = 323.0f;
    s = 381.0f;
    s = 13.0f;
    s = 0.007843137718737125f;
    s = 6.0f;
    s = 7.0f;
    s = 0.14901961386203766f;
    s = 0.12941177189350128f;
    s = 132.0f;
    s = 150.0f;
    s = 0.800000011920929f;
    s = 0.30000001192092896f;
}
static const u32 fn_3_1EC2C_fzgx_pool_table4[1] = {0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_1EC2C_fzgx_pool_keep4(void) { const u32 *volatile cp; cp = fn_3_1EC2C_fzgx_pool_table4; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_1EC2C_fzgx_pool_prime5(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 4503601774854144.0;
}
static const u32 fn_3_1EC2C_fzgx_pool_table6[43] = {0x00004A00, 0x00005400, 0x00003800, 0x00003E00, 0x00003700, 0x00005500, 0x00003000, 0x00003500, 0x00003A00, 0x00004000, 0x00004400, 0x00005000, 0x00003300, 0x00002E00, 0x00003100, 0x00004F00, 0x00003900, 0x00003D00, 0x00004C00, 0x00003F00, 0x00004800, 0x00005200, 0x00004500, 0x00005300, 0x00003C00, 0x00005600, 0x00004300, 0x00004200, 0x00003200, 0x00002F00, 0x00003400, 0x00003600, 0x00004D00, 0x00004600, 0x00004100, 0x00005100, 0x00004E00, 0x00004700, 0x00003B00, 0x00004B00, 0x00004900, 0xFFF200FF, 0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_1EC2C_fzgx_pool_keep6(void) { const u32 *volatile cp; cp = fn_3_1EC2C_fzgx_pool_table6; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_1EC2C_fzgx_pool_prime7(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 380.0f;
    s = 334.0f;
    s = 0.40625f;
}
static const u32 fn_3_1EC2C_fzgx_pool_table8[6] = {0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_1EC2C_fzgx_pool_keep8(void) { const u32 *volatile cp; cp = fn_3_1EC2C_fzgx_pool_table8; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_1EC2C_fzgx_pool_prime9(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 480.0f;
    s = 640.0f;
    s = 62.0f;
    s = 1.3411765098571777f;
    s = 8.0f;
    s = 0.125f;
    s = 1.0f;
    s = 0.5f;
    s = 215.0f;
    s = 3.0f;
    s = 180.0f;
    s = 90.0f;
    s = 240.0f;
    s = 44.0f;
    s = 89.9000015258789f;
    s = 40.0f;
    s = 16384.0f;
    s = 65536.0f;
    s = 60.0f;
    s = 80.0f;
    s = 460.0f;
    s = 0.6666666865348816f;
    s = 0.6078431606292725f;
    s = -3.0f;
    s = 0.0f;
    s = 0.6196078658103943f;
    s = 0.5058823823928833f;
    s = 216.0f;
    s = 0.20000000298023224f;
    s = 140.0f;
    s = 250.0f;
    s = 400.0f;
    s = 550.0f;
    s = 0.46666666865348816f;
    d = 4503599627370496.0;
}
#pragma section code_type ".text"

typedef struct fn_3_1EC2C_Vec3 {
    f32 x;
    f32 y;
    f32 z;
} fn_3_1EC2C_Vec3;

typedef struct Bss20 {
    u8 pad_0[0xC2];
    s16 unk_C2;
} Bss20;

typedef struct Entry7E6F0 {
    s16 unk_0;
    s16 unk_2;
    u8 pad_4[0xC];
} Entry7E6F0;

typedef struct BssA2468 {
    u32 unk_0;
    fn_3_1EC2C_Vec3 unk_4;
    fn_3_1EC2C_Vec3 unk_10;
} BssA2468;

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










extern s16 lbl_3_bss_18;


extern u32 lbl_3_bss_20848;

extern void fn_80008BEC(void *, int, u32);
extern void fn_80008BA8(void *, void *, u32);
extern void fn_8006F038(fn_3_1EC2C_Vec3 *, fn_3_1EC2C_Vec3 *, s16);
extern void lbl_8006DCDC(void);
extern void lbl_8006DCA4(void);
extern void lbl_8006E0B4(f32, f32, f32);
extern void fn_1_F7870(Light1E5C0 *);
extern void mathutil_mtxA_rotate_x(s32);
extern void mathutil_mtxA_rotate_y(s32);
extern void fn_3_1F81C(void);
extern void fn_1_55FF0(f32);
extern s16 fn_1_14F118(s16, s16);
extern void fn_1_14DE80(void *, void *, void *, s16, f32);
extern void fn_1_14E054(void *, fn_3_1EC2C_Vec3 *, s16, f32);
extern void fn_1_14E198(void *, fn_3_1EC2C_Vec3 *, s16, f32);


static inline void set_eye(void) {
    fn_3_1EC2C_Vec3 at = {0.0f, 10.0f, -5.0f};
    fn_80008BA8(&((BssA2468 *)&lbl_3_bss_A2468)->unk_4, &at, 12);
}

static inline void set_target(void) {
    fn_3_1EC2C_Vec3 up = {0.0f, 0.0f, 0.0f};
    fn_80008BA8(&((BssA2468 *)&lbl_3_bss_A2468)->unk_10, &up, 12);
}

s32 fn_3_1EC2C(void) {
    Light1E5C0 *src;
    Entry7E6F0 *entry;
    Light1E5C0 light;
    f32 k;
    f32 a;
    f32 b;

    entry = &(*(Entry7E6F0 (*)[])&lbl_3_bss_7E6F0)[((Bss20 *)&lbl_3_bss_20)->unk_C2];
    fn_80008BEC(&((BssA2468 *)&lbl_3_bss_A2468)->unk_4, 0, 12);
    fn_80008BEC(&((BssA2468 *)&lbl_3_bss_A2468)->unk_10, 0, 12);
    set_eye();
    set_target();
    fn_8006F038(&((BssA2468 *)&lbl_3_bss_A2468)->unk_4, &((BssA2468 *)&lbl_3_bss_A2468)->unk_10, 0);
    lbl_8006DCDC();

    src = &(*(Light1E5C0 *)&lbl_1_data_1E5C0);
    k = 0.7f;
    a = src->unk_C * k;
    b = src->unk_10 * k;
    light = *src;
    light.unk_C = a - b;
    light.unk_10 = a + b;
    light.unk_14 = src->unk_14;
    fn_1_F7870(&light);

    lbl_8006DCA4();
    lbl_8006E0B4(0.0f, -0.5f, 0.0f);
    mathutil_mtxA_rotate_x(0x2000);
    mathutil_mtxA_rotate_y(182.04444885253906f * (360 - lbl_801A66A0 % 360));
    fn_3_1F81C();
    lbl_8006DCA4();
    mathutil_mtxA_rotate_x(0x2000);
    mathutil_mtxA_rotate_y(182.04444885253906f * (lbl_801A66A0 % 360));
    fn_1_55FF0(lbl_3_bss_18 / 10.0f);

    {
    u32 out1 = 0;
    u32 out0 = 0;
    fn_3_1EC2C_Vec3 color = {0.0f, 0.0f, 0.0f};
    s16 kind = entry->unk_2;
    switch (kind) {
    case 0:
        fn_1_14DE80(&(*(u8 (*)[])&lbl_3_bss_6DE20)[fn_1_14F118(entry->unk_0, kind) * 0xA20], &out1, &out0,
                    lbl_3_bss_20848, 1.0f);
        break;
    case 1:
        fn_1_14E054(&(*(u8 (*)[])&lbl_3_bss_6DE20)[fn_1_14F118(entry->unk_0, kind) * 0xA20], &color,
                    lbl_3_bss_20848, 1.0f);
        break;
    case 2:
        fn_1_14E198(&(*(u8 (*)[])&lbl_3_bss_6DE20)[fn_1_14F118(entry->unk_0, kind) * 0xA20], &color,
                    lbl_3_bss_20848, 1.0f);
        break;
    }
    }
    return 0;
}
/* fzgx:end fn_3_1EC2C */

/* fzgx:begin fn_3_1EFE4 */
/* begin game/main_rel/shadowmap_types.h (deltawave784/fzgx, CC0) */
#ifndef GAME_MAIN_REL_SHADOWMAP_TYPES_H
#define GAME_MAIN_REL_SHADOWMAP_TYPES_H

// Types (and the externs that name them) of shadowmap.c, hoisted out of its prologue so that
// a block can compile standalone and under the prologue. Hand-owned (librarian).








#endif  // GAME_MAIN_REL_SHADOWMAP_TYPES_H

/* end game/main_rel/shadowmap_types.h */




#pragma section code_type ".fzgxpool"
/* Volatile stores preserve the retail shared literal-pool order. */
void fzgx_pool_primer_0(volatile f32 *p, volatile f64 *d) {
    *p = 0.69999998807907104f;
}
#pragma section code_type ".text"
const u32 fzgx_pool_table_4[1] = {0xffffff00};
const u32 fzgx_pool_table_8[1] = {0xffff0000};
const u32 fzgx_pool_table_C[1] = {0xff000000};
const u32 fzgx_pool_table_10[1] = {0x0000ff00};
const u32 fzgx_pool_table_14[1] = {0xfff200ff};
const u32 fzgx_pool_table_18[1] = {0xffff0000};
#pragma section code_type ".fzgxpool"
/* Volatile stores preserve the retail shared literal-pool order. */
void fzgx_pool_primer_1(volatile f32 *p, volatile f64 *d) {
    *p = 0.45833334326744080f;
    *p = 284.00000000000000f;
    *p = 329.00000000000000f;
    *p = 100.00000000000000f;
    *p = 0.91666668653488159f;
    *p = 360.00000000000000f;
    *p = 0.54166668653488159f;
    *p = 441.00000000000000f;
    *p = 332.00000000000000f;
    *p = 345.00000000000000f;
    *p = 358.00000000000000f;
    *p = 0.48749998211860657f;
    *p = 395.00000000000000f;
    *p = 331.00000000000000f;
    *p = 359.00000000000000f;
    *p = 320.00000000000000f;
    *p = 362.00000000000000f;
    *p = 200.00000000000000f;
    *p = 323.00000000000000f;
    *p = 381.00000000000000f;
    *p = 13.000000000000000f;
    *p = 0.0078431377187371254f;
    *p = 6.0000000000000000f;
    *p = 7.0000000000000000f;
    *p = 0.14901961386203766f;
    *p = 0.12941177189350128f;
    *p = 132.00000000000000f;
    *p = 150.00000000000000f;
    *p = 0.80000001192092896f;
    *p = 0.30000001192092896f;
    *d = 4503601774854144.0;
}
#pragma section code_type ".text"
const u32 fzgx_pool_table_A0[41] = {0x00004a00, 0x00005400, 0x00003800, 0x00003e00, 0x00003700, 0x00005500, 0x00003000, 0x00003500, 0x00003a00, 0x00004000, 0x00004400, 0x00005000, 0x00003300, 0x00002e00, 0x00003100, 0x00004f00, 0x00003900, 0x00003d00, 0x00004c00, 0x00003f00, 0x00004800, 0x00005200, 0x00004500, 0x00005300, 0x00003c00, 0x00005600, 0x00004300, 0x00004200, 0x00003200, 0x00002f00, 0x00003400, 0x00003600, 0x00004d00, 0x00004600, 0x00004100, 0x00005100, 0x00004e00, 0x00004700, 0x00003b00, 0x00004b00, 0x00004900};
const u32 fzgx_pool_table_144[1] = {0xfff200ff};
const u32 fzgx_pool_table_148[1] = {0xffff0000};
#pragma section code_type ".fzgxpool"
/* Volatile stores preserve the retail shared literal-pool order. */
void fzgx_pool_primer_2(volatile f32 *p, volatile f64 *d) {
    *p = 380.00000000000000f;
    *p = 334.00000000000000f;
    *p = 0.40625000000000000f;
}
#pragma section code_type ".text"
const u32 fzgx_pool_table_158[6] = {0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000};
#pragma section code_type ".fzgxpool"
/* Volatile stores preserve the retail shared literal-pool order. */
void fzgx_pool_primer_3(volatile f32 *p, volatile f64 *d) {
    *p = 480.00000000000000f;
    *p = 640.00000000000000f;
    *p = 62.000000000000000f;
    *p = 1.3411765098571777f;
    *p = 8.0000000000000000f;
    *p = 0.12500000000000000f;
    *p = 1.0000000000000000f;
    *p = 0.50000000000000000f;
    *p = 215.00000000000000f;
    *p = 3.0000000000000000f;
    *p = 180.00000000000000f;
    *p = 90.000000000000000f;
    *p = 240.00000000000000f;
    *p = 44.000000000000000f;
    *p = 89.900001525878906f;
    *p = 40.000000000000000f;
    *p = 16384.000000000000f;
    *p = 65536.000000000000f;
    *p = 60.000000000000000f;
    *p = 80.000000000000000f;
    *p = 460.00000000000000f;
    *p = 0.66666668653488159f;
    *p = 0.60784316062927246f;
    *p = -3.0000000000000000f;
    *p = 0.0000000000000000f;
    *p = 0.61960786581039429f;
    *p = 0.50588238239288330f;
    *p = 216.00000000000000f;
    *p = 0.20000000298023224f;
    *p = 140.00000000000000f;
    *p = 250.00000000000000f;
    *p = 400.00000000000000f;
    *p = 550.00000000000000f;
    *p = 0.46666666865348816f;
    *d = 4503599627370496.0;
}
#pragma section code_type ".text"
const f32 fzgx_pool_table_200[9] = {0.0f, 10.0f, -5.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f};
#pragma section code_type ".fzgxpool"
/* Volatile stores preserve the retail shared literal-pool order. */
void fzgx_pool_primer_4(volatile f32 *p, volatile f64 *d) {
    *p = -0.50000000000000000f;
    *p = 182.04444885253906f;
    *p = 10.000000000000000f;
}
#pragma section code_type ".text"

s32 fn_3_1EFE4(void) {
    struct fn_3_1EFE4_lbl_3_rodata_768 *p_lbl_3_rodata_768;
    struct fn_3_1EFE4_lbl_1_data_1E5C0 *p_lbl_1_data_1E5C0;
    void *v0;
    u32 v1, v2, v3, v4;
    f32 v5, v6, v7;
    f32 v9, v10;
    f32 v17;
    u32 v18;
    s16 v23;
    u32 v24, v25, v26;
    f32 v27;
    u32 v28;
    f32 v30;
    u32 v31;
    f32 v32;
    u32 v33;
    f32 v34;
    u32 v35;
    u32 v38;
    f32 v40;
    u32 v41;
    f32 v43;
    u32 v44;
    s16 part;
    f32 t28;
    struct fn_3_1EFE4_lbl_1_data_1E5C0 loc_20;
    u32 loc_14[3];
    u32 loc_8[3];
    p_lbl_3_rodata_768 = &(*((struct fn_3_1EFE4_lbl_3_rodata_768 *)&lbl_3_rodata_768));
    v0 = ((u8 *)&lbl_3_bss_7E084 + (*(s16 *)((u8 *)&lbl_3_bss_20 + 0xc2) * 10));
    fn_80008BEC(((u8 *)&lbl_3_bss_A2468 + 4), 0, 12);
    fn_80008BEC(((u8 *)&lbl_3_bss_A2468 + 16), 0, 12);
    {
        fn_3_1EFE4_Sig_fn_8006F038_Vec3 loc_14 = {0.0f, 10.0f, -5.0f};
        fn_80008BA8( (void *)((u32)((u8 *)&lbl_3_bss_A2468 + 4)), (void *)&loc_14, 12);
    }
    {
        fn_3_1EFE4_Sig_fn_8006F038_Vec3 loc_8 = {0.0f, 0.0f, 0.0f};
        fn_80008BA8( (void *)((u32)((u8 *)&lbl_3_bss_A2468 + 16)), (void *)&loc_8, 12);
    }
    fn_8006F038( (Vec3 *)((fn_3_1EFE4_Sig_fn_8006F038_Vec3 *)((u8 *)&lbl_3_bss_A2468 + 4)), (Vec3 *)((fn_3_1EFE4_Sig_fn_8006F038_Vec3 *)((u8 *)&lbl_3_bss_A2468 + 16)), 0);
    lbl_8006DCDC();
    v5 = 0.7f;
    p_lbl_1_data_1E5C0 = &(*((struct fn_3_1EFE4_lbl_1_data_1E5C0 *)&lbl_1_data_1E5C0));
    v6 = p_lbl_1_data_1E5C0->unk_C * v5;
    v7 = p_lbl_1_data_1E5C0->unk_10 * v5;
    v9 = v6 - v7;
    v10 = v6 + v7;
    loc_20 = *p_lbl_1_data_1E5C0;
    loc_20.unk_C = v9;
    loc_20.unk_10 = v10;
    loc_20.unk_14 = p_lbl_1_data_1E5C0->unk_14;
    fn_1_F7870(&loc_20);
    lbl_8006DCA4();
    v17 = 0.0f;
    lbl_8006E0B4(v17, -0.5f, v17);
    mathutil_mtxA_rotate_x(8192);
    v18 = (*((struct fn_3_1EFE4_lbl_801A66A0 *)&lbl_801A66A0)).unk_0;
    mathutil_mtxA_rotate_y((s32)(182.04444885253906f * (360 - (v18 % 360))));
    fn_3_1F81C();
    if (lbl_3_bss_7E23C > 0) {
        v23 = *(s16 *)((u8 *)v0 + 2);
        switch (v23) {
        case 0:
            v24 = *(u32 *)((*((struct fn_3_1EFE4_lbl_1_bss_38460 *)&lbl_1_bss_38460)).unk_C + 8);
            v25 = *(u32 *)(v24 + 32);
            fn_1_56018(1);
            lbl_8006D784( (void *)(u32)((*((struct fn_3_1EFE4_lbl_801A6D00 *)&lbl_801A6D00)).unk_0 + 96));
            v26 = (*((struct fn_3_1EFE4_lbl_801A66A0 *)&lbl_801A66A0)).unk_0;
            v27 = 60.0f;
            *(f32 *)((u8 *)(*((struct fn_3_1EFE4_lbl_801A6D00 *)&lbl_801A6D00)).unk_0 + 108) = (v27 - (f32)(u32)(v26 % 120)) / v27;
            fn_1_560F0(0, (void *)((*((struct fn_3_1EFE4_lbl_801A6D00 *)&lbl_801A6D00)).unk_0 + 96));
            fn_1_56018(1);
            lbl_8006D784( (void *)(u32)((*((struct fn_3_1EFE4_lbl_801A6D00 *)&lbl_801A6D00)).unk_0 + 96));
            v28 = (*((struct fn_3_1EFE4_lbl_801A66A0 *)&lbl_801A66A0)).unk_0;
            v30 = 3.75f;
            *(f32 *)((u8 *)(*((struct fn_3_1EFE4_lbl_801A6D00 *)&lbl_801A6D00)).unk_0 + 124) = (v30 - (f32)(u32)((v28 % 60) >> 3)) / 3.5f;
            fn_1_560F0(1, (void *)((*((struct fn_3_1EFE4_lbl_801A6D00 *)&lbl_801A6D00)).unk_0 + 96));
            fn_1_56018(1);
            lbl_8006D784( (void *)(u32)((*((struct fn_3_1EFE4_lbl_801A6D00 *)&lbl_801A6D00)).unk_0 + 96));
            v31 = (*((struct fn_3_1EFE4_lbl_801A66A0 *)&lbl_801A66A0)).unk_0;
            v32 = 60.0f;
            *(f32 *)((u8 *)(*((struct fn_3_1EFE4_lbl_801A6D00 *)&lbl_801A6D00)).unk_0 + 108) = (v32 - (f32)(u32)(v31 % 120)) / v32;
            fn_1_560F0(2, (void *)((*((struct fn_3_1EFE4_lbl_801A6D00 *)&lbl_801A6D00)).unk_0 + 96));
            fn_1_56018(1);
            lbl_8006D784( (void *)(u32)((*((struct fn_3_1EFE4_lbl_801A6D00 *)&lbl_801A6D00)).unk_0 + 96));
            v33 = (*((struct fn_3_1EFE4_lbl_801A66A0 *)&lbl_801A66A0)).unk_0;
            v34 = 60.0f;
            *(f32 *)((u8 *)(*((struct fn_3_1EFE4_lbl_801A6D00 *)&lbl_801A6D00)).unk_0 + 108) = -((v34 - (f32)(u32)(v33 % 120)) / v34);
            fn_1_560F0(3, (void *)((*((struct fn_3_1EFE4_lbl_801A6D00 *)&lbl_801A6D00)).unk_0 + 96));
            lbl_8006DCA4();
            mathutil_mtxA_rotate_x(8192);
            v35 = (*((struct fn_3_1EFE4_lbl_801A66A0 *)&lbl_801A66A0)).unk_0;
            mathutil_mtxA_rotate_y((s32)(182.04444885253906f * (v35 % 360)));
            lbl_8006E14C(0.5f);
            v38 = (*((struct fn_3_1EFE4_lbl_801A66A0 *)&lbl_801A66A0)).unk_0 << 2;
            v40 = 182.04444885253906f;
            t28 = lbl_8006D188((s32)(v40 * (v38 % 360)));
            t28 = 0.2f * t28;
            lbl_8006E0B4(0.0f, t28, 0.0f);
            fn_80072558();
            fn_1_55210( (void *)((Sig_fn_1_55210_Fn55210Arg *)v25));
            break;
        case 1:
            lbl_8006DCA4();
            mathutil_mtxA_rotate_x(8192);
            fn_1_7B558(1, 1, 210, 17, 208, 208, 1.0f);
            break;
        case 2:
            lbl_8006DCA4();
            mathutil_mtxA_rotate_x(8192);
            v41 = (*((struct fn_3_1EFE4_lbl_801A66A0 *)&lbl_801A66A0)).unk_0;
            v43 = 182.04444885253906f;
            mathutil_mtxA_rotate_y((s32)(v43 * (v41 % 360)));
            fn_80072558();
            part = fn_1_F22E4(*(s16 *)((u8 *)v0 + 8));
            v44 = lbl_3_bss_20854.unk_0 + part * 1088;
            if (part < 0 || part > 40)
                v44 = 0;
            if (v44 == 0)
                return 0;
            fn_1_870BC((fn_1_568F8_Data *)v44, 1, (fn_1_568F8_Data *)v44, 0, 4, 0.5f);
            break;
        case 3:
            lbl_8006DCA4();
            mathutil_mtxA_rotate_x(8192);
            mathutil_mtxA_rotate_y(32768);
            v38 = (*((struct fn_3_1EFE4_lbl_801A66A0 *)&lbl_801A66A0)).unk_0 << 2;
            t28 = lbl_8006D188((s32)(182.04444885253906f * (v38 % 360)));
            t28 = 0.05f * t28;
            lbl_8006E14C(1.0f + t28);
            lbl_8006E14C(0.5f);
            v38 = (*((struct fn_3_1EFE4_lbl_801A66A0 *)&lbl_801A66A0)).unk_0 << 2;
            t28 = lbl_8006D188((s32)(182.04444885253906f * (v38 % 360)));
            t28 = 0.2f * t28;
            lbl_8006E0B4(0.0f, t28, 0.0f);
            fn_80072558();
            fn_1_55210( (void *)((Sig_fn_1_55210_Fn55210Arg *)*(u32 *)((u8 *)*(u32 *)((*((struct fn_3_1EFE4_lbl_1_bss_38460 *)&lbl_1_bss_38460)).unk_C + 8) + 16)));
            lbl_8006DCA4();
            mathutil_mtxA_rotate_x(8192);
            v38 = (*((struct fn_3_1EFE4_lbl_801A66A0 *)&lbl_801A66A0)).unk_0 * 3;
            mathutil_mtxA_rotate_y((s32)(182.04444885253906f * (v38 % 360)));
            lbl_8006E14C(0.5f);
            fn_80072558();
            fn_1_553C4( (void *)((Sig_fn_1_553C4_Fn1_553C4Input *)*(u32 *)((u8 *)*(u32 *)((*((struct fn_3_1EFE4_lbl_1_bss_38460 *)&lbl_1_bss_38460)).unk_C + 8) + 24)), (void *)1);
            break;
        }
    }
    return 0;
}
/* fzgx:end fn_3_1EFE4 */

/* fzgx:begin fn_3_1F81C noprologue */
#include "types.h"
#include "rel/customize/globals.h"
#include "rel/customize/toolkit.h"


extern u32 lbl_801A6410;
extern void fn_1_46B4(u32, u32, u8 *, int);
extern const f32 lbl_3_rodata_740;
extern void fn_3_1ABD8(void *arg0, s16 x1, s16 y1, s16 x2, s16 y2, u32 *value);
extern void fn_3_1B130(void *, s16, s16, u32 *);
extern void fn_3_149AC(void);
extern void fn_3_1BA20(void *target, s16 x, s16 y, s16 z, s16 w, s32 *value);
extern void fn_3_1BF08(void *, s16, s16, s16, s16, u32 *);
extern u8 lbl_3_bss_A2458[8];
extern void fn_3_BD98(void);
extern void fn_3_BEF0(void);
extern void fn_3_BE88(void);
extern void fn_3_156A8(void);
extern void fn_80074188(s16, s16, s16, s16);
extern void fn_1_5233C(void *, void *);
extern struct fn_3_1A1D8_lbl_1_bss_9F8 lbl_1_bss_9F8;
extern u8 lbl_1_bss_38460[0x54];
extern u8 lbl_1_bss_7F0C0[];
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
extern void fn_3_15240(void *, s32, s16, u16, s32, s16);
extern s32 lbl_1_data_416B8[][3];
extern char *fn_1_7F49C(s16, s16, char *);
extern void fn_3_240A4(void);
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
extern u32 fn_1_F8DC4(s16, s16, void *);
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

/* fzgx:begin fn_3_1F958 noprologue */
#include "types.h"
#include "rel/customize/globals.h"
#include "rel/customize/toolkit.h"


extern u32 lbl_801A6410;
extern void fn_1_46B4(u32, u32, u8 *, int);
extern const f32 lbl_3_rodata_740;
extern void fn_3_1ABD8(void *arg0, s16 x1, s16 y1, s16 x2, s16 y2, u32 *value);
extern void fn_3_1B130(void *, s16, s16, u32 *);
extern void fn_3_149AC(void);
extern void fn_3_1BA20(void *target, s16 x, s16 y, s16 z, s16 w, s32 *value);
extern void fn_3_1BF08(void *, s16, s16, s16, s16, u32 *);
extern u8 lbl_3_bss_A2458[8];
extern void fn_3_BD98(void);
extern void fn_3_BEF0(void);
extern void fn_3_BE88(void);
extern void fn_3_156A8(void);
extern void fn_80074188(s16, s16, s16, s16);
extern void fn_1_5233C(void *, void *);
extern struct fn_3_1A1D8_lbl_1_bss_9F8 lbl_1_bss_9F8;
extern u8 lbl_1_bss_38460[0x54];
extern u8 lbl_1_bss_7F0C0[];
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
extern void fn_3_15240(void *, s32, s16, u16, s32, s16);
extern s32 lbl_1_data_416B8[][3];
extern char *fn_1_7F49C(s16, s16, char *);
extern void fn_3_240A4(void);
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
extern u32 fn_1_F8DC4(s16, s16, void *);
extern char *fn_1_F8E30(s16, s16, char *);
extern s16 lbl_1_bss_962;
extern u32 strlen(const char *);
extern f32 fn_1_4B040(const char *);
extern s16 lbl_3_bss_20844;

#include "types.h"
#include "rel/customize/toolkit.h"

typedef struct fn_3_1F958_Sig_fn_8006F038_Vec3 { f32 x,y,z; } fn_3_1F958_Sig_fn_8006F038_Vec3;
struct fn_3_1F958_lbl_3_rodata_768 {
 f32 unk_0; u8 pad_4[0x94]; f64 unk_98; u8 pad_A0[0xE8];
 f32 unk_188; u8 pad_18C[0x44]; f32 unk_1D0; u8 pad_1D4[0x24];
 f64 unk_1F8; u8 pad_200[0x24]; f32 unk_224,unk_228,unk_22C;
 u8 pad_230[0x24]; u32 unk_254,unk_258,unk_25C,unk_260,unk_264,unk_268;
 f32 unk_26C;
};
struct fn_3_1F958_lbl_1_data_1E5C0 {
 u32 unk_0,unk_4,unk_8; f32 unk_C,unk_10,unk_14;
 u32 unk_18,unk_1C,unk_20,unk_24,unk_28,unk_2C,unk_30;
};
struct fn_3_1F958_lbl_801A66A0 {u32 unk_0;};
struct fn_3_1F958_lbl_1_bss_38460 {u8 pad_0[12]; u32 unk_C;};










extern u32 lbl_3_bss_7EC04;


extern void fn_80008BEC(void *,int,u32);
extern void fn_80008BA8(void *,void *,u32);
extern void fn_8006F038(fn_3_1F958_Sig_fn_8006F038_Vec3 *,fn_3_1F958_Sig_fn_8006F038_Vec3 *,s16);
extern void lbl_8006DCDC(void);
extern void fn_1_F7870(void *);
extern void lbl_8006DCA4(void);
extern void lbl_8006E0B4(f32,f32,f32);
extern u32 mathutil_mtxA_rotate_x(u32);
extern u32 mathutil_mtxA_rotate_y(u32);
extern u32 fn_1_56018(s32);
extern u32 lbl_8006D784(u32);
extern f32 lbl_8006D188(s16);
extern void fn_1_560F0(s32,void *);
extern void fn_80072558(void);
extern void fn_1_55210(void *);
extern void lbl_8006DB74(void *);
extern void fn_1_151BDC(void *);
extern void fn_1_14DEA4(void *,void **,void **,s16,f32);
extern void lbl_8006DAEC(void);
extern void fn_1_14E078(void *,void *,s16,f32);
extern void lbl_8006DB30(void);
extern void fn_1_14E1BC(void *,void *,s16,f32);
extern void lbl_8006DBAC(void *);
extern void fn_1_FCFA4(void *);
static inline f32 uint_float(u32 x, f64 bias) {
 union { f64 d; struct { u32 hi,lo; } w; } v;
 v.w.hi=0x43300000;
 v.w.lo=x;
 return (v.d-bias);
}
#pragma force_active on
/* Preserve the shared retail literal-pool order; volatile keeps these primer reads. */
#pragma section code_type ".fzgxpool"
#pragma section code_type ".text"
__declspec(section ".fzgxpool") static void fzgx_pool_primer_0(void) {
 volatile f32 p = 0.7f; /* Volatile retains this shared literal-pool initializer and its layout. */
}
__declspec(section ".fzgxpool") static void fzgx_pool_primer_4(void) {
 volatile u32 p[37] = {0xFFFFFF00,0xFFFF0000,0xFF000000,0x0000FF00,0xFFF200FF,0xFFFF0000,0x3EEAAAAB,0x438E0000,0x43A48000,0x42C80000,0x3F6AAAAB,0x43B40000,0x3F0AAAAB,0x43DC8000,0x43A60000,0x43AC8000,0x43B30000,0x3EF99999,0x43C58000,0x43A58000,0x43B38000,0x43A00000,0x43B50000,0x43480000,0x43A18000,0x43BE8000,0x41500000,0x3C008081,0x40C00000,0x40E00000,0x3E189899,0x3E048485,0x43040000,0x43160000,0x3F4CCCCD,0x3E99999A,0x00000000}; /* Volatile retains this shared literal-pool initializer and its layout. */
}
__declspec(section ".fzgxpool") static void fn_3_1F958_fzgx_pool_primer_98(void) {
 volatile f64 p = 4503601774854144.0; /* Volatile retains this shared literal-pool initializer and its layout. */
}
__declspec(section ".fzgxpool") static void fzgx_pool_primer_a0(void) {
 volatile u32 p[58] = {0x00004A00,0x00005400,0x00003800,0x00003E00,0x00003700,0x00005500,0x00003000,0x00003500,0x00003A00,0x00004000,0x00004400,0x00005000,0x00003300,0x00002E00,0x00003100,0x00004F00,0x00003900,0x00003D00,0x00004C00,0x00003F00,0x00004800,0x00005200,0x00004500,0x00005300,0x00003C00,0x00005600,0x00004300,0x00004200,0x00003200,0x00002F00,0x00003400,0x00003600,0x00004D00,0x00004600,0x00004100,0x00005100,0x00004E00,0x00004700,0x00003B00,0x00004B00,0x00004900,0xFFF200FF,0xFFFF0000,0x43BE0000,0x43A70000,0x3ED00000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x43F00000,0x44200000,0x42780000,0x3FABABAC,0x41000000,0x3E000000}; /* Volatile retains this shared literal-pool initializer and its layout. */
}
__declspec(section ".fzgxpool") static void fzgx_pool_primer_188(void) {
 volatile f32 p = 1.0f; /* Volatile retains this shared literal-pool initializer and its layout. */
}
__declspec(section ".fzgxpool") static void fzgx_pool_primer_18c(void) {
 volatile f32 p[17] = {0.5f,215.0f,3.0f,180.0f,90.0f,240.0f,44.0f,89.9000015258789f,40.0f,16384.0f,65536.0f,60.0f,80.0f,460.0f,0.6666666865348816f,0.6078431606292725f,-3.0f}; /* Volatile retains this shared literal-pool initializer and its layout. */
}
__declspec(section ".fzgxpool") static void fzgx_pool_primer_1d0(void) {
 volatile f32 p = 0.0f; /* Volatile retains this shared literal-pool initializer and its layout. */
}
__declspec(section ".fzgxpool") static void fzgx_pool_primer_1d4(void) {
 volatile u32 p[9] = {0x3F1E9E9F,0x3F018182,0x43580000,0x3E4CCCCD,0x430C0000,0x437A0000,0x43C80000,0x44098000,0x3EEEEEEF}; /* Volatile retains this shared literal-pool initializer and its layout. */
}
__declspec(section ".fzgxpool") static void fzgx_pool_primer_1f8(void) {
 volatile f64 p = 4503599627370496.0; /* Volatile retains this shared literal-pool initializer and its layout. */
}
__declspec(section ".fzgxpool") static void fzgx_pool_primer_200(void) {
 volatile f32 p[9] = {0.0f,10.0f,-5.0f,0.0f,0.0f,0.0f,0.0f,0.0f,0.0f}; /* Volatile retains this shared literal-pool initializer and its layout. */
}
__declspec(section ".fzgxpool") static void fzgx_pool_primer_224(void) {
 volatile f32 p = -0.5f; /* Volatile retains this shared literal-pool initializer and its layout. */
}
__declspec(section ".fzgxpool") static void fzgx_pool_primer_228(void) {
 volatile f32 p = 182.04444885253906f; /* Volatile retains this shared literal-pool initializer and its layout. */
}
__declspec(section ".fzgxpool") static void fzgx_pool_primer_22c(void) {
 volatile f32 p = 10.0f; /* Volatile retains this shared literal-pool initializer and its layout. */
}
__declspec(section ".fzgxpool") static void fzgx_pool_primer_230(void) {
 volatile f32 p[9] = {0.0f,10.0f,-5.0f,0.0f,0.0f,0.0f,3.75f,3.5f,0.05000000074505806f}; /* Volatile retains this shared literal-pool initializer and its layout. */
}
#pragma force_active reset
int fn_3_1F958(void) {
 u8 *v25;
 u32 v23;
 s32 v27;
 Obj_3_bss_20 *state;
 s16 v1;
 s32 special;
 u8 *key0;
 u8 *key1;
 u8 *key2;
 u8 *entry;
 struct fn_3_1F958_lbl_1_data_1E5C0 *p_lbl_1_data_1E5C0;
 s32 i;
 s16 v0;
 s32 enabled;
 s32 flag;
 f32 v6;
 f32 v7;
 f32 v8;
 f32 v10;
 f32 v11;
 u32 v12,v13,v14,v15,v16,v17;
 f32 v18;
 u32 v19;
 f32 amount,alpha;
 f32 matrix[12];
 struct fn_3_1F958_lbl_1_data_1E5C0 loc_28;
 void *part1,*part2;
 v0=lbl_3_bss_F0.unk_8;
 v1=lbl_3_bss_F0.unk_6;
 fn_80008BEC((u8 *)&lbl_3_bss_A2468+4,0,12);
 fn_80008BEC((u8 *)&lbl_3_bss_A2468+16,0,12);
 {
  f32 loc_1C[3]={0.0f,10.0f,-5.0f};
  fn_80008BA8((u8 *)&lbl_3_bss_A2468+4,loc_1C,12);
  {
   f32 loc_10[3]={0.0f,0.0f,0.0f};
   fn_80008BA8((u8 *)&lbl_3_bss_A2468+16,loc_10,12);
  }
 }
 fn_8006F038((fn_3_1F958_Sig_fn_8006F038_Vec3 *)((u8 *)&lbl_3_bss_A2468+4),(fn_3_1F958_Sig_fn_8006F038_Vec3 *)((u8 *)&lbl_3_bss_A2468+16),0);
 lbl_8006DCDC();
 v6=0.7f;
 p_lbl_1_data_1E5C0=(struct fn_3_1F958_lbl_1_data_1E5C0 *)&(*(struct fn_3_1F958_lbl_1_data_1E5C0 *)&lbl_1_data_1E5C0);
 v7=p_lbl_1_data_1E5C0->unk_C*v6;
 v8=p_lbl_1_data_1E5C0->unk_10*v6;
 v10=v7-v8;v11=v7+v8;
 loc_28=*p_lbl_1_data_1E5C0;
 loc_28.unk_C=v10;loc_28.unk_10=v11;loc_28.unk_14=p_lbl_1_data_1E5C0->unk_14;
 fn_1_F7870(&loc_28);
 lbl_8006DCA4();
 v18=0.0f;
 lbl_8006E0B4(v18,-0.5f,v18);
 mathutil_mtxA_rotate_x(8192);
 v19=(*(struct fn_3_1F958_lbl_801A66A0 *)&lbl_801A66A0).unk_0;
 mathutil_mtxA_rotate_y((s32)(182.04444885253906f*(360-v19%360)));
 v23=*(u32 *)(*(u32 *)((*(struct fn_3_1F958_lbl_1_bss_38460 *)&lbl_1_bss_38460).unk_C+8));
 v25=(u8 *)(v23+64);
 v27=0;
 while((s16)v27<*(u16 *)(v23+24)) {
  if((*(u32 *)v25&0x20000)!=0) {
   fn_1_56018(1);
   lbl_8006D784(lbl_801A6D00+96);
   v18=lbl_8006D188(((s32)(182.04444885253906f*((*(struct fn_3_1F958_lbl_801A66A0 *)&lbl_801A66A0).unk_0%180))+0x4000));
   *(f32 *)(lbl_801A6D00+108)=1.0f-v18;
   fn_1_560F0(0,(void *)(lbl_801A6D00+96));
  }
  v27++;v25+=32;
 }
 fn_80072558();
 fn_1_55210((void *)v23);
 lbl_8006DCA4();
 mathutil_mtxA_rotate_x(8192);
 mathutil_mtxA_rotate_y((s32)(182.04444885253906f*((*(struct fn_3_1F958_lbl_801A66A0 *)&lbl_801A66A0).unk_0%360)));
 lbl_8006DB74(matrix);
 state=(Obj_3_bss_20 *)&lbl_3_bss_20;
 entry=(u8 *)&lbl_3_bss_140+v0*0x81C0;
 key0=entry+0x81A4;key1=entry+0x81AC;key2=entry+0x81B4;
 for(i=0;(s16)i<25;i++) {
  if(state->unk_1A==(s16)i) {
   enabled=0;
   amount=lbl_3_bss_18/10.0f;
   flag=0;
   if(((*(u16 *)((*(u8 (*)[])&lbl_1_bss_9F8)+v1*20)>>10)&1)!=0 && (s32)lbl_3_bss_7EC04==0) flag=1;
   special=flag!=0;
   part1=0;part2=0;
   if((*(u32 *)entry&(3U << 30))!=0) enabled=1;
   fn_1_151BDC(0);
   if(enabled==1 && lbl_3_bss_20.unk_0==*key0) fn_1_151BDC(entry);
   if(state->unk_18==0) alpha=amount;
   else if(special) alpha=1.0f;
   else alpha=0.25f;
   fn_1_14DEA4(lbl_3_bss_6DE20+state->unk_1A*0xA20,&part1,&part2,lbl_3_bss_20848,alpha);
   lbl_8006DAEC();
   fn_1_151BDC(0);
   if(enabled==1 && state->unk_8==*key1) fn_1_151BDC(entry);
   if(state->unk_18==1) alpha=amount;
   else if(special) alpha=1.0f;
   else alpha=0.25f;
   fn_1_14E078(lbl_3_bss_6DE20+state->unk_1C*0xA20,part1,lbl_3_bss_20848,alpha);
   lbl_8006DB30();
   fn_1_151BDC(0);
   if(enabled==1 && state->unk_10==*key2) fn_1_151BDC(entry);
   if(state->unk_18==2) alpha=amount;
   else if(special) alpha=1.0f;
   else alpha=0.25f;
   fn_1_14E1BC(lbl_3_bss_6DE20+state->unk_1E*0xA20,part2,lbl_3_bss_20848,alpha);
  }
 }
 if(state->unk_18<3) {
  lbl_8006DBAC(matrix);fn_80072558();
  fn_1_FCFA4((u8 *)&lbl_3_bss_2C7C0+v0*0x10440);
 }
 return 0;
}
/* fzgx:end fn_3_1F958 */

/* fzgx:begin fn_3_1FF7C noprologue */
#include "types.h"
#include "rel/customize/globals.h"
#include "rel/customize/toolkit.h"


extern u32 lbl_801A6410;
extern void fn_1_46B4(u32, u32, u8 *, int);
extern const f32 lbl_3_rodata_740;
extern void fn_3_1ABD8(void *arg0, s16 x1, s16 y1, s16 x2, s16 y2, u32 *value);
extern void fn_3_1B130(void *, s16, s16, u32 *);
extern void fn_3_149AC(void);
extern void fn_3_1BA20(void *target, s16 x, s16 y, s16 z, s16 w, s32 *value);
extern void fn_3_1BF08(void *, s16, s16, s16, s16, u32 *);
extern u8 lbl_3_bss_A2458[8];
extern void fn_3_BD98(void);
extern void fn_3_BEF0(void);
extern void fn_3_BE88(void);
extern void fn_3_156A8(void);
extern void fn_80074188(s16, s16, s16, s16);
extern void fn_1_5233C(void *, void *);
extern struct fn_3_1A1D8_lbl_1_bss_9F8 lbl_1_bss_9F8;

/* begin game/vec3.h (deltawave784/fzgx, CC0) */
#ifndef GAME_VEC3_H
#define GAME_VEC3_H

// Three-float vector shared by the main_rel type headers (camera, car, font, ghost,
// live_camera each carried an identical private copy); Vec3f likewise (car, screen_effect,
// stcoli). Hand-owned (librarian).


typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct Vec3f {
    f32 x, y, z;
} Vec3f;

#endif  // GAME_VEC3_H

/* end game/vec3.h */

/* Primer: reproduces the TU literal pool (lbl_3_rodata_768) up to 0x270, where this
   function's own aggregate initializers start. */
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") static void fzgx_pool_prime1(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.699999988079071f;
}
static const u32 fzgx_pool_table2[6] = {0xFFFFFF00, 0xFFFF0000, 0xFF000000, 0x0000FF00, 0xFFF200FF, 0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep2(void) { const u32 *volatile cp; cp = fzgx_pool_table2; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime3(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.4583333432674408f;
    s = 284.0f;
    s = 329.0f;
    s = 100.0f;
    s = 0.9166666865348816f;
    s = 360.0f;
    s = 0.5416666865348816f;
    s = 441.0f;
    s = 332.0f;
    s = 345.0f;
    s = 358.0f;
    s = 0.48749998211860657f;
    s = 395.0f;
    s = 331.0f;
    s = 359.0f;
    s = 320.0f;
    s = 362.0f;
    s = 200.0f;
    s = 323.0f;
    s = 381.0f;
    s = 13.0f;
    s = 0.007843137718737125f;
    s = 6.0f;
    s = 7.0f;
    s = 0.14901961386203766f;
    s = 0.12941177189350128f;
    s = 132.0f;
    s = 150.0f;
    s = 0.800000011920929f;
    s = 0.30000001192092896f;
}
static const u32 fzgx_pool_table4[1] = {0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep4(void) { const u32 *volatile cp; cp = fzgx_pool_table4; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime5(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 4503601774854144.0;
}
static const u32 fzgx_pool_table6[43] = {0x00004A00, 0x00005400, 0x00003800, 0x00003E00, 0x00003700, 0x00005500, 0x00003000, 0x00003500, 0x00003A00, 0x00004000, 0x00004400, 0x00005000, 0x00003300, 0x00002E00, 0x00003100, 0x00004F00, 0x00003900, 0x00003D00, 0x00004C00, 0x00003F00, 0x00004800, 0x00005200, 0x00004500, 0x00005300, 0x00003C00, 0x00005600, 0x00004300, 0x00004200, 0x00003200, 0x00002F00, 0x00003400, 0x00003600, 0x00004D00, 0x00004600, 0x00004100, 0x00005100, 0x00004E00, 0x00004700, 0x00003B00, 0x00004B00, 0x00004900, 0xFFF200FF, 0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep6(void) { const u32 *volatile cp; cp = fzgx_pool_table6; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime7(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 380.0f;
    s = 334.0f;
    s = 0.40625f;
}
static const u32 fzgx_pool_table8[6] = {0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep8(void) { const u32 *volatile cp; cp = fzgx_pool_table8; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime9(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 480.0f;
    s = 640.0f;
    s = 62.0f;
    s = 1.3411765098571777f;
    s = 8.0f;
    s = 0.125f;
    s = 1.0f;
    s = 0.5f;
    s = 215.0f;
    s = 3.0f;
    s = 180.0f;
    s = 90.0f;
    s = 240.0f;
    s = 44.0f;
    s = 89.9000015258789f;
    s = 40.0f;
    s = 16384.0f;
    s = 65536.0f;
    s = 60.0f;
    s = 80.0f;
    s = 460.0f;
    s = 0.6666666865348816f;
    s = 0.6078431606292725f;
    s = -3.0f;
    s = 0.0f;
    s = 0.6196078658103943f;
    s = 0.5058823823928833f;
    s = 216.0f;
    s = 0.20000000298023224f;
    s = 140.0f;
    s = 250.0f;
    s = 400.0f;
    s = 550.0f;
    s = 0.46666666865348816f;
    d = 4503599627370496.0;
}
static const u32 fzgx_pool_table10[9] = {0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep10(void) { const u32 *volatile cp; cp = fzgx_pool_table10; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime11(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = -0.5f;
    s = 182.04444885253906f;
    s = 10.0f;
}
static const u32 fzgx_pool_table12[6] = {0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep12(void) { const u32 *volatile cp; cp = fzgx_pool_table12; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime13(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 3.75f;
    s = 3.5f;
    s = 0.05000000074505806f;
}
static const u32 fzgx_pool_table14[6] = {0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep14(void) { const u32 *volatile cp; cp = fzgx_pool_table14; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime15(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.25f;
}
#pragma section code_type ".text"

typedef struct {
    u32 unk_0;
    u32 unk_4;
    u32 unk_8;
    Vec3 pos;
    u32 unk_18[7];
} Fn3_1FF7C_Camera;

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

extern Fn3_1FF7C_Camera lbl_1_data_1E5C0;
extern u32 lbl_801A66A0;
extern Fn3_1FF7C_Mtx *lbl_801A6D00;
extern struct { u8 pad_0[0xC]; u8 *unk_C; } lbl_1_bss_38460;

extern void fn_80008BEC(void *, int, u32);
extern void fn_80008BA8(void *, void *, u32);
extern void fn_8006F038(Vec3 *, Vec3 *, s16);
extern void lbl_8006DCDC(void);
extern void fn_1_F7870(Fn3_1FF7C_Camera *);
extern void lbl_8006DCA4(void);
extern void lbl_8006E0B4(f32, f32, f32);
extern void mathutil_mtxA_rotate_x(s16);
extern void mathutil_mtxA_rotate_y(s16);
extern void fn_1_56018(s32);
extern void lbl_8006D784(Vec3 *);
extern f32 lbl_8006D188(s16);
extern void fn_1_560F0(s32, Vec3 *);
extern void fn_80072558(void);
extern void fn_1_55210(Fn3_1FF7C_Model *);
extern void lbl_8006DB74(Vec3 *);
extern void fn_1_151BDC(void *);
extern void fn_1_14E2DC(void *, s16, f32);
extern void lbl_8006DBAC(Vec3 *);
extern void fn_1_FCFA4(void *);

s32 fn_3_1FF7C(void) {
    Obj_3_bss_F0 *state = &lbl_3_bss_F0;
    Fn3_1FF7C_Camera cam;
    Fn3_1FF7C_Camera *src;
    f32 k;
    f32 x;
    f32 y;
    Fn3_1FF7C_Entry *entries;
    Fn3_1FF7C_Model *model;
    s16 i;
    s16 idx;

    idx = state->unk_8;

    fn_80008BEC(&lbl_3_bss_A2468.pad_0[4], 0, 12);
    fn_80008BEC(&lbl_3_bss_A2468.pad_0[0x10], 0, 12);
    {
        Vec3 a = {0.0f, 10.0f, -5.0f};
        fn_80008BA8(&lbl_3_bss_A2468.pad_0[4], &a, 12);
    }
    {
        Vec3 b = {0.0f, 0.0f, 0.0f};
        fn_80008BA8(&lbl_3_bss_A2468.pad_0[0x10], &b, 12);
    }
    fn_8006F038((Vec3 *)&lbl_3_bss_A2468.pad_0[4], (Vec3 *)&lbl_3_bss_A2468.pad_0[0x10], 0);

    lbl_8006DCDC();
    src = &lbl_1_data_1E5C0;
    k = 0.7f;
    x = src->pos.x * k;
    y = src->pos.y * k;
    cam = *src;
    cam.pos.x = x - y;
    cam.pos.y = x + y;
    cam.pos.z = src->pos.z;
    fn_1_F7870(&cam);

    lbl_8006DCA4();
    lbl_8006E0B4(0.0f, -0.5f, 0.0f);
    mathutil_mtxA_rotate_x(0x2000);
    mathutil_mtxA_rotate_y(182.04444885253906f * (360 - lbl_801A66A0 % 360));

    model = *(Fn3_1FF7C_Model **)(*(u8 **)(lbl_1_bss_38460.unk_C + 8));
    entries = model->entries;
    for (i = 0; i < model->count; i++, entries++) {
        if (entries->flags & 0x20000) {
            fn_1_56018(1);
            lbl_8006D784(&lbl_801A6D00->pos);
            lbl_801A6D00->unk_6C = 1.0f -
                lbl_8006D188((s32)(182.04444885253906f * (lbl_801A66A0 % 180)) + 0x4000);
            fn_1_560F0(0, &lbl_801A6D00->pos);
        }
    }
    fn_80072558();
    fn_1_55210(model);

    lbl_8006DCA4();
    mathutil_mtxA_rotate_x(0x2000);
    mathutil_mtxA_rotate_y(182.04444885253906f * (lbl_801A66A0 % 360));
    lbl_8006DB74(&lbl_801A6D00->pos);
    fn_1_151BDC((u8 *)&lbl_3_bss_140 + idx * 0x81C0);
    fn_1_14E2DC(lbl_3_bss_21960 + idx * 0xA20, lbl_3_bss_20848, 1.0f);
    lbl_8006DBAC(&lbl_801A6D00->pos);
    fn_80072558();
    fn_1_FCFA4((u8 *)&lbl_3_bss_2C7C0 + state->unk_8 * 0x10440);
    return 0;
}
/* fzgx:end fn_3_1FF7C */

/* fzgx:begin fn_3_20374 noprologue */
#include "types.h"
#include "rel/customize/globals.h"
#include "rel/customize/toolkit.h"
#include "font.h"
#include "types.h"

/* begin game/vec3.h (deltawave784/fzgx, CC0) */
#ifndef GAME_VEC3_H
#define GAME_VEC3_H

// Three-float vector shared by the main_rel type headers (camera, car, font, ghost,
// live_camera each carried an identical private copy); Vec3f likewise (car, screen_effect,
// stcoli). Hand-owned (librarian).


typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct Vec3f {
    f32 x, y, z;
} Vec3f;

#endif  // GAME_VEC3_H

/* end game/vec3.h */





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

typedef struct CustomizeData {
    u32 unk_00[2];
    u32 unk_08;
    u8 pad_0c[0x14];
    void *unk_20;
} CustomizeData;

struct fn_3_1A1D8_lbl_1_bss_9F8_0_E20 {
    u8 pad_0[0x10];
    u16 unk_10;
    u8 pad_12[0x2];
};

struct fn_3_1A1D8_lbl_1_bss_9F8 {
    struct fn_3_1A1D8_lbl_1_bss_9F8_0_E20 unk_0[1];
};

struct fn_3_1A264_lbl_1_bss_9F8_10_E20 {
    u16 unk_0;
    u8 pad_2[0x12];
};

struct fn_3_1A264_lbl_1_bss_9F8 {
    u8 pad_0[0x10];
    struct fn_3_1A264_lbl_1_bss_9F8_10_E20 unk_10[1];
};

typedef struct {
    u8 r, g, b, a;
} QColor;

typedef struct { u32 id; f32 x,y,z; u32 rest[18]; } Packet23524;

struct fn_3_1D338_sprite {
    u32 unk0;
    f32 x;
    f32 y;
    f32 z;
    u8 pad10[0x1C];
    f32 unk2C;
    u32 unk30;
    u8 pad34[4];
    u8 color[4];
    u8 pad3C[0x14];
    void (*draw)(void *, void *);
    u8 pad54[4];
};

struct fn_3_23724_Copy88 {
    u32 flags;
    f32 x, y, z;
    u32 pad[8];
    u32 mode;
    u32 tail[9];
};

typedef struct {
    u32 flags;
    u8 pad[0x1c];
} fn_3_1F81C_CustomizeEntry;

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

struct fn_3_20374_lbl_1_data_1E5C0 {
u32 unk_0,unk_4,unk_8; f32 unk_C,unk_10,unk_14; u32 unk_18,unk_1C,unk_20,unk_24,unk_28,unk_2C,unk_30;
};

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

struct fn_3_2BFB4_lbl_3_rodata_768 {
    u8 pad_0[0x22C];
    f32 unk_22C;
    u8 pad_230[0x1E8];
    f32 unk_418;
    u8 pad_41C[0x25C];
    f32 unk_678;
};

struct fn_3_2C164_lbl_3_rodata_768 {
    u8 pad_0[0x22C];
    f32 unk_22C;
    u8 pad_230[0x1E8];
    f32 unk_418;
    u8 pad_41C[0x25C];
    f32 unk_678;
};

struct fn_3_20374_lbl_3_rodata_768 {
f32 unk_0; u8 pad_4[0x94]; f64 unk_98; u8 pad_A0[0xE8]; f32 unk_188;
u8 pad_18C[0x6C]; f64 unk_1F8; u8 pad_200[0x28]; f32 unk_228;
u8 pad_22C[0x5C]; f32 unk_288,unk_28C,unk_290,unk_294,unk_298,unk_29C,unk_2A0,unk_2A4,unk_2A8;
};

typedef struct Sig_fn_1_87610_Fn187610Data {
u8 pad_000[2]; s8 field_002; u8 pad_003[0x205]; u8 field_208[0x120];
} Sig_fn_1_87610_Fn187610Data;

typedef struct Sig_fn_8006F038_Vec3 { f32 x,y,z; } Sig_fn_8006F038_Vec3;

struct fn_3_2B268_lbl_1_bss_7F0C0 {
    u8 pad_0[0x48F8];
    u32 unk_48F8;
};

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

typedef s32 (*Sig_fn_1_8D210_fn_1_8D210_callback)(u32);

struct fn_3_2BFB4_lbl_801A66B4 {
    u32 unk_0;
};

typedef struct Rgba {
    u8 r, g, b, a;
} Rgba;

typedef struct {
    u32 unk_0;
    u32 unk_4;
    u32 unk_8;
    Vec3 pos;
    u32 unk_18[7];
} Fn3_1FF7C_Camera;

typedef struct {
    u8 pad_0[0x60];
    Vec3 pos;
    f32 unk_6C;
} Fn3_1FF7C_Mtx;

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
extern const f32 lbl_3_rodata_740;
extern void fn_3_1B130(void *data, s16 x, s16 y, Rgba color);
extern void fn_3_BE10(void);
extern void fn_3_BEF0(void);
extern void fn_3_1445C(void);
extern void fn_3_BE88(void);
extern void fn_80008BA8(u32 *, void *, s32);
extern s32 memcmp(u32 arg0, u32 arg1, u32 arg2);
extern struct fn_3_1A1D8_lbl_1_bss_9F8 lbl_1_bss_9F8;
extern u32 fn_3_141A8(u32);
extern u8 fn_3_1443C(void);
extern u32 fn_3_14064(void);
extern u32 fn_3_1401C(void);
extern u32 fn_3_1402C(u8 index);
extern void fn_1_A2D84(u32 arg0);
extern void fn_80008BEC(void *dest, int value, u32 size);
extern void fn_3_1B4BC(void *, s16, s16, s16, s16, u32 *);
extern void fn_3_149AC();
extern void fn_3_14794(void *, u32, u32, u32 *);
extern void fn_3_146C0(void *arg0, s16 x, s16 y, s16 delta, u32 *arg4);
extern u32 lbl_1_rodata_26F8;
extern u32 lbl_801A66A8;
extern u16 fn_1_A5DB0(void);
extern s32 fn_1_A5DC4(void);
extern f32 lbl_8006D188(s32);
extern void fn_1_50164();
extern void fn_1_49410(void);
extern void fn_1_4954C(f32 value);
extern void fn_1_4955C(f32 value1, f32 value2);
extern void fn_1_49590(f32 value);
extern void fn_1_495A0(f32 value);
extern void fn_1_495C8(u8 value);
extern void fn_1_4966C(f32 value1, f32 value2);
extern void fn_1_496FC(f32 value1, f32 value2);
extern void fn_1_49738(u32 value);
extern u32 fn_3_2B750(s16, s16);
extern void fn_3_2406C(void);
extern void fn_3_240DC(void *, void *);
extern void fn_1_5233C(void *arg0, void *arg1);
extern struct fn_3_20374_lbl_1_data_1E5C0 lbl_1_data_1E5C0;
extern u32 lbl_801A66A0;
extern CustomizeObject *lbl_801A6D00;
extern void fn_8006F038(Vec3 *arg0, Vec3 *arg1, s16 arg2);
extern void lbl_8006DCDC(void);
extern void fn_1_F7870(const void *value);
extern void lbl_8006DCA4(void);
extern void lbl_8006E0B4(f32, f32, f32);
extern void mathutil_mtxA_rotate_x(s32);
extern void mathutil_mtxA_rotate_y(s32);
extern u32 fn_1_56018(s32 value);
extern void lbl_8006D784(void *);
extern void fn_1_560F0(s32 index, void *arg);
extern void fn_80072558(void);
extern void fn_1_55210(CustomizeObject *);
extern void lbl_8006DB74(void*);
extern void fn_1_151BDC(u32 value);
extern void fn_1_14E2DC(void *, s16, f32);
extern void lbl_8006DBAC(Vec3 *);
extern void fn_1_FCFA4(void *);
extern void fn_1_50190(void *arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5);
extern f32 lbl_3_rodata_768[];
extern s32 fn_3_1FF7C(void);
extern s32 fn_3_837C(s16 arg0);
extern u32 fn_3_23A1C(u32, u32, u32, u32, u32);
extern u32 fn_3_26A34(u32, u32, u32);
extern u32 fn_3_1C278(s16, u8, u8, u8, u32, f32);
extern void fn_1_133DBC(void* arg0);
extern void fn_1_8D1EC(void *, s32 (*)(u32), void *);
extern void fn_1_134AD4(void);
extern u32 fn_1_13ABA8(u32);
extern void fn_1_138120(void *);
extern void fn_1_495B0(u32 value);
extern void fn_1_4965C(u8 value);
extern void fn_1_49748(f32 value);
extern void fn_1_49514(u32 *value);
extern void *fn_1_14EEC4(s16 index, void *obj, s16 subindex);
extern char *fn_1_14EA74(s32, char *, s16);
extern int fn_1_14EE00(s16 arg0, void *arg1, s16 arg2);
extern f32 fn_1_A6FE8(void);
extern u8 lbl_1_bss_7F0C0[];
extern u32 fn_3_1EFE4(void);
extern u32 lbl_801A66C0[1];
extern void fn_3_2A2F8(s16, s16, s16, s16, s32);
extern void fn_3_7A08(s16 *arg0, s16 *arg1, int arg2);
extern u32 fn_3_225F8(u32, u32, u32);
extern void fn_1_54278(u32 arg0, u32 arg1);
extern void fn_1_5428C(f32 value);
extern void fn_1_53BD8(void *, f32, f32, f32, f32, f32);
extern void fn_1_495FC(void);
extern u32 fn_3_2B778(s16, u32, u32, u32, u32);
extern f32 lbl_8006D118(f32 *, f32);
extern void fzgx_usef(f32);
extern void fzgx_used(f64);
extern void fzgx_usep(void *);
extern s32 fzgx_sink_s;
extern u32 fzgx_sink_u;
extern void fn_3_1AB34(void *obj, s16 start, s16 base, u32 *items);
extern u32 fn_3_17820();
extern void fn_3_1ADA4(void *, int, int, int, int);
extern void fn_3_1AE40(void *data, u32 x1, u32 y1, s16 x2, s16 y2);
extern void fn_3_1AEE4(void *data, u32 x1, u32 y1, u32 x2, u32 y2);
extern void fn_3_1B008(void *data, u32 x1, u32 y1, u32 x2, u32 y2);
extern u8 lbl_3_bss_A2458[8];
extern void fn_3_BD98(void);
extern u8 fn_3_1441C(void);
extern void fn_3_14008(void);
extern const QColor lbl_3_rodata_744[9];
extern void fn_3_152BC(u32, s32, s32, s32, s32, QColor);
extern void fn_3_14E18(void *arg0, u32 arg1, u32 arg2, s16 arg3, u32 arg4);
extern const f32 lbl_3_rodata_8F0;
extern const f32 lbl_3_rodata_990[297];
extern CustomizeRoot lbl_1_bss_38460;
extern u32 fn_1_870BC(u32,u32,Sig_fn_1_87610_Fn187610Data*,u32,u32,f32);
extern void fn_1_5621C(f32 value0, f32 value1, f32 value2, f32 value3);
extern void lbl_8006D7DC(void*);
extern void lbl_8006DFE8(void*);
extern void lbl_8006E14C(f32);
extern s32 fn_3_1EC2C(u32);
extern void fn_3_23724(u32 arg0, u32 arg1, u32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6);
extern u32 fn_3_21300(u32,u32,u32);
extern u32 fn_80074188(u32 arg0, u32 arg1, u32 arg2, u32 arg3);
extern u32 fn_1_151E20(u32 value, s16 index);
extern void fn_1_A9868();
extern void fn_1_AA188(s32, s32, s32, s32, void *, void *, void *, void *);
extern void fn_1_AA538(void);
extern void fn_1_4E0F4(void);
extern s32 lbl_3_bss_24370;
extern f64 lbl_3_rodata_800;
extern void fn_1_51564(u16 first, u16 second, u16 third, u16 fourth, u16 fifth, u16 sixth);
extern void fn_1_5158C(FontDrawPacket *, u32, s16, s16);
extern int sprintf(char *s, const char *format, ...);
extern struct fn_3_2BFB4_lbl_801A66B4 lbl_801A66B4;
extern u8 fn_1_B7C00(void);
extern u32 lbl_801A6410;
extern void fn_1_46B4(u32 arg0, u32 arg1, const char *arg2, int arg3);
extern void fn_3_1ABD8(void *arg0, s16 x1, s16 y1, s16 x2, s16 y2, u32 *value);
extern void fn_3_1BA20(void *arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s32 *arg5);
extern void fn_3_1BF08(void *data, s16 x1, s16 y1, s16 x2, s16 y2, u32 *color);
extern void fn_3_156A8(void);
extern void fn_3_1ACE4(void *data, s32 first_a, s32 second_a, s32 first_b, s32 second_b, u32 *values);

#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") static void fzgx_pool_prime1(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.699999988079071f;
}
static const unsigned long fzgx_pool_table2[6] = {0xFFFFFF00, 0xFFFF0000, 0xFF000000, 0x0000FF00, 0xFFF200FF, 0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep2(void) { const unsigned long *volatile cp; cp = fzgx_pool_table2; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime3(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.4583333432674408f;
    s = 284.0f;
    s = 329.0f;
    s = 100.0f;
    s = 0.9166666865348816f;
    s = 360.0f;
    s = 0.5416666865348816f;
    s = 441.0f;
    s = 332.0f;
    s = 345.0f;
    s = 358.0f;
    s = 0.48749998211860657f;
    s = 395.0f;
    s = 331.0f;
    s = 359.0f;
    s = 320.0f;
    s = 362.0f;
    s = 200.0f;
    s = 323.0f;
    s = 381.0f;
    s = 13.0f;
    s = 0.007843137718737125f;
    s = 6.0f;
    s = 7.0f;
    s = 0.14901961386203766f;
    s = 0.12941177189350128f;
    s = 132.0f;
    s = 150.0f;
    s = 0.800000011920929f;
    s = 0.30000001192092896f;
    s = 0.0f;
    d = 4503601774854144.0;
}
static const unsigned long fzgx_pool_table4[43] = {0x00004A00, 0x00005400, 0x00003800, 0x00003E00, 0x00003700, 0x00005500, 0x00003000, 0x00003500, 0x00003A00, 0x00004000, 0x00004400, 0x00005000, 0x00003300, 0x00002E00, 0x00003100, 0x00004F00, 0x00003900, 0x00003D00, 0x00004C00, 0x00003F00, 0x00004800, 0x00005200, 0x00004500, 0x00005300, 0x00003C00, 0x00005600, 0x00004300, 0x00004200, 0x00003200, 0x00002F00, 0x00003400, 0x00003600, 0x00004D00, 0x00004600, 0x00004100, 0x00005100, 0x00004E00, 0x00004700, 0x00003B00, 0x00004B00, 0x00004900, 0xFFF200FF, 0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep4(void) { const unsigned long *volatile cp; cp = fzgx_pool_table4; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime5(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 380.0f;
    s = 334.0f;
    s = 0.40625f;
}
static const unsigned long fzgx_pool_table6[6] = {0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep6(void) { const unsigned long *volatile cp; cp = fzgx_pool_table6; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime7(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 480.0f;
    s = 640.0f;
    s = 62.0f;
    s = 1.3411765098571777f;
    s = 8.0f;
    s = 0.125f;
    s = 1.0f;
    s = 0.5f;
    s = 215.0f;
    s = 3.0f;
    s = 180.0f;
    s = 90.0f;
    s = 240.0f;
    s = 44.0f;
    s = 89.9000015258789f;
    s = 40.0f;
    s = 16384.0f;
    s = 65536.0f;
    s = 60.0f;
    s = 80.0f;
    s = 460.0f;
    s = 0.6666666865348816f;
    s = 0.6078431606292725f;
    s = -3.0f;
}
static const unsigned long fzgx_pool_table8[1] = {0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep8(void) { const unsigned long *volatile cp; cp = fzgx_pool_table8; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime9(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.6196078658103943f;
    s = 0.5058823823928833f;
    s = 216.0f;
    s = 0.20000000298023224f;
    s = 140.0f;
    s = 250.0f;
    s = 400.0f;
    s = 550.0f;
    s = 0.46666666865348816f;
    d = 4503599627370496.0;
}
static const unsigned long fzgx_pool_table10[9] = {0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep10(void) { const unsigned long *volatile cp; cp = fzgx_pool_table10; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime11(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = -0.5f;
    s = 182.04444885253906f;
    s = 10.0f;
}
static const unsigned long fzgx_pool_table12[6] = {0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep12(void) { const unsigned long *volatile cp; cp = fzgx_pool_table12; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime13(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 3.75f;
    s = 3.5f;
    s = 0.05000000074505806f;
}
static const unsigned long fzgx_pool_table14[6] = {0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep14(void) { const unsigned long *volatile cp; cp = fzgx_pool_table14; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime15(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.25f;
}
static const unsigned long fzgx_pool_table16[6] = {0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep16(void) { const unsigned long *volatile cp; cp = fzgx_pool_table16; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime17(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 3.5176470279693604f;
    s = 8.79411792755127f;
    s = 10.55294132232666f;
    s = 315.0f;
    s = 2.0f;
    s = 1.2999999523162842f;
    s = 0.6000000238418579f;
    s = 0.6274510025978088f;
    s = 0.7529411911964417f;
    s = 3.5999999046325684f;
}
#pragma section code_type ".text"
struct fn_3_20374_Arg0 { u32 unk_0; f32 unk_4; u32 unk_8; };
typedef struct { s16 unk_0; u16 pad; u32 unk_4; } Entry;
s32 fn_3_20374(struct fn_3_20374_Arg0 *arg0) {
const struct fn_3_20374_lbl_3_rodata_768 *p_lbl_3_rodata_768;
struct fn_3_20374_lbl_1_data_1E5C0 *p_lbl_1_data_1E5C0;
Entry *v14,*v16;
s16 v13,v15,v17;
s32 v20;
u32 v19,v28,v25;
f32 v1,v2,v3,v18;

f32 loc_54[12];
struct fn_3_20374_lbl_1_data_1E5C0 loc_20;
struct fn_3_20374_Arg0 loc_14;
f32 loc_8[3];
loc_14=*arg0;
p_lbl_3_rodata_768=&(*((const struct fn_3_20374_lbl_3_rodata_768 *)&lbl_3_rodata_768));
fn_80008BEC(&lbl_3_bss_A2468.pad_0[4],0,12);
fn_80008BEC(&lbl_3_bss_A2468.pad_0[16],0,12);
lbl_3_bss_A2468.unk_14=loc_14.unk_4;
fn_8006F038( (Vec3 *)((Sig_fn_8006F038_Vec3*)&lbl_3_bss_A2468.pad_0[4]), (Vec3 *)((Sig_fn_8006F038_Vec3*)&lbl_3_bss_A2468.pad_0[16]),0);
lbl_8006DCDC();
v1=0.7f;
p_lbl_1_data_1E5C0=&lbl_1_data_1E5C0;
v2=(p_lbl_1_data_1E5C0->unk_C*v1);
v3=(p_lbl_1_data_1E5C0->unk_10*v1);
loc_20=*p_lbl_1_data_1E5C0;
loc_20.unk_C=v2-v3;
loc_20.unk_10=v2+v3;
loc_20.unk_14=p_lbl_1_data_1E5C0->unk_14;
fn_1_F7870(&loc_20);
for(v13=0;v13<7;v13++) {
f32 row;
f32 index=v13;
f32 spacing=3.5176470279693604f;
row=(index*spacing)-8.79411792755127f;
v14=(Entry*)((u8*)&lbl_3_bss_2C584+v13*56);
for(v15=0;v15<7;v15++) {
v16=&v14[v15];
v17=v16->unk_0;
v20=0;
if(v17==-1) continue;
v19=v16->unk_4;
if(v19&0x40000000) continue;
if(v19&0x80000000) continue;
if(v19&0x08000000) v20=1;
fn_80008BA8( (u32 *)(loc_8),&loc_14,12);
{
f32 step, column;
step=3.5176470279693604f;
v18=10.55294132232666f;
column=v15;
loc_8[0]+=(column*step)-v18;
loc_8[2]+=row;
}
lbl_8006D7DC(loc_8);
mathutil_mtxA_rotate_x((182.04444885253906f*(315.0f-(2.0f*loc_8[2]))));
if(lbl_3_data_C4==v17 && v20!=1) {
v25=lbl_801A66A0;
mathutil_mtxA_rotate_y((182.04444885253906f*(v25%360)));
lbl_8006E14C(1.2999999523162842f);
} else mathutil_mtxA_rotate_y(0x6000);
lbl_8006E14C(0.6000000238418579f);
lbl_8006DB74(loc_54);
lbl_8006DFE8(loc_54);
fn_80072558();
v28=lbl_3_bss_20854.unk_0+v17*0x440;
if(v28==0) return 0;
if(v20==1) {
v18=0.6274510025978088f;
fn_1_5621C(v18,v18,v18,0.7529411911964417f);
}
v18=1.0f;
fn_1_870BC(v28,1,(Sig_fn_1_87610_Fn187610Data*)v28,0,4,v18);
v18=1.0f;
fn_1_5621C(v18,v18,v18,v18);
}
}
return 0;
}
/* fzgx:end fn_3_20374 */

/* fzgx:begin fn_3_20748 noprologue */
#include "types.h"
#include "rel/customize/globals.h"
#include "rel/customize/toolkit.h"
#include "font.h"
#include "types.h"

/* begin game/vec3.h (deltawave784/fzgx, CC0) */
#ifndef GAME_VEC3_H
#define GAME_VEC3_H

// Three-float vector shared by the main_rel type headers (camera, car, font, ghost,
// live_camera each carried an identical private copy); Vec3f likewise (car, screen_effect,
// stcoli). Hand-owned (librarian).


typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct Vec3f {
    f32 x, y, z;
} Vec3f;

#endif  // GAME_VEC3_H

/* end game/vec3.h */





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

typedef struct CustomizeData {
    u32 unk_00[2];
    u32 unk_08;
    u8 pad_0c[0x14];
    void *unk_20;
} CustomizeData;

struct fn_3_1A1D8_lbl_1_bss_9F8_0_E20 {
    u8 pad_0[0x10];
    u16 unk_10;
    u8 pad_12[0x2];
};

struct fn_3_1A1D8_lbl_1_bss_9F8 {
    struct fn_3_1A1D8_lbl_1_bss_9F8_0_E20 unk_0[1];
};

struct fn_3_1A264_lbl_1_bss_9F8_10_E20 {
    u16 unk_0;
    u8 pad_2[0x12];
};

struct fn_3_1A264_lbl_1_bss_9F8 {
    u8 pad_0[0x10];
    struct fn_3_1A264_lbl_1_bss_9F8_10_E20 unk_10[1];
};

typedef struct {
    u8 r, g, b, a;
} QColor;

typedef struct { u32 id; f32 x,y,z; u32 rest[18]; } Packet23524;

struct fn_3_1D338_sprite {
    u32 unk0;
    f32 x;
    f32 y;
    f32 z;
    u8 pad10[0x1C];
    f32 unk2C;
    u32 unk30;
    u8 pad34[4];
    u8 color[4];
    u8 pad3C[0x14];
    void (*draw)(void *, void *);
    u8 pad54[4];
};

struct fn_3_23724_Copy88 {
    u32 flags;
    f32 x, y, z;
    u32 pad[8];
    u32 mode;
    u32 tail[9];
};

typedef struct {
    u32 flags;
    u8 pad[0x1c];
} fn_3_1F81C_CustomizeEntry;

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

struct fn_3_20374_lbl_1_data_1E5C0 {
u32 unk_0,unk_4,unk_8; f32 unk_C,unk_10,unk_14; u32 unk_18,unk_1C,unk_20,unk_24,unk_28,unk_2C,unk_30;
};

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

struct fn_3_2BFB4_lbl_3_rodata_768 {
    u8 pad_0[0x22C];
    f32 unk_22C;
    u8 pad_230[0x1E8];
    f32 unk_418;
    u8 pad_41C[0x25C];
    f32 unk_678;
};

struct fn_3_2C164_lbl_3_rodata_768 {
    u8 pad_0[0x22C];
    f32 unk_22C;
    u8 pad_230[0x1E8];
    f32 unk_418;
    u8 pad_41C[0x25C];
    f32 unk_678;
};

struct fn_3_20374_lbl_3_rodata_768 {
f32 unk_0; u8 pad_4[0x94]; f64 unk_98; u8 pad_A0[0xE8]; f32 unk_188;
u8 pad_18C[0x6C]; f64 unk_1F8; u8 pad_200[0x28]; f32 unk_228;
u8 pad_22C[0x5C]; f32 unk_288,unk_28C,unk_290,unk_294,unk_298,unk_29C,unk_2A0,unk_2A4,unk_2A8;
};

typedef struct Sig_fn_1_87610_Fn187610Data {
u8 pad_000[2]; s8 field_002; u8 pad_003[0x205]; u8 field_208[0x120];
} Sig_fn_1_87610_Fn187610Data;

typedef struct Sig_fn_8006F038_Vec3 { f32 x,y,z; } Sig_fn_8006F038_Vec3;

struct fn_3_2B268_lbl_1_bss_7F0C0 {
    u8 pad_0[0x48F8];
    u32 unk_48F8;
};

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

typedef s32 (*Sig_fn_1_8D210_fn_1_8D210_callback)(u32);

struct fn_3_2BFB4_lbl_801A66B4 {
    u32 unk_0;
};

typedef struct Rgba {
    u8 r, g, b, a;
} Rgba;

typedef struct {
    u32 unk_0;
    u32 unk_4;
    u32 unk_8;
    Vec3 pos;
    u32 unk_18[7];
} Fn3_1FF7C_Camera;

typedef struct {
    u8 pad_0[0x60];
    Vec3 pos;
    f32 unk_6C;
} Fn3_1FF7C_Mtx;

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
extern const f32 lbl_3_rodata_740;
extern void fn_3_1B130(void *data, s16 x, s16 y, Rgba color);
extern void fn_3_BE10(void);
extern void fn_3_BEF0(void);
extern void fn_3_1445C(void);
extern void fn_3_BE88(void);
extern void fn_80008BA8(u32 *, void *, s32);
extern s32 memcmp(u32 arg0, u32 arg1, u32 arg2);
extern struct fn_3_1A1D8_lbl_1_bss_9F8 lbl_1_bss_9F8;
extern u32 fn_3_141A8(u32);
extern u8 fn_3_1443C(void);
extern u32 fn_3_14064(void);
extern u32 fn_3_1401C(void);
extern u32 fn_3_1402C(u8 index);
extern void fn_1_A2D84(u32 arg0);
extern void fn_80008BEC(void *dest, int value, u32 size);
extern void fn_3_1B4BC(void *, s16, s16, s16, s16, u32 *);
extern void fn_3_149AC();
extern void fn_3_14794(void *, u32, u32, u32 *);
extern void fn_3_146C0(void *arg0, s16 x, s16 y, s16 delta, u32 *arg4);
extern u32 lbl_1_rodata_26F8;
extern u32 lbl_801A66A8;
extern u16 fn_1_A5DB0(void);
extern s32 fn_1_A5DC4(void);
extern f32 lbl_8006D188(s32);
extern void fn_1_50164();
extern void fn_1_49410(void);
extern void fn_1_4954C(f32 value);
extern void fn_1_4955C(f32 value1, f32 value2);
extern void fn_1_49590(f32 value);
extern void fn_1_495A0(f32 value);
extern void fn_1_495C8(u8 value);
extern void fn_1_4966C(f32 value1, f32 value2);
extern void fn_1_496FC(f32 value1, f32 value2);
extern void fn_1_49738(u32 value);
extern u32 fn_3_2B750(s16, s16);
extern void fn_3_2406C(void);
extern void fn_3_240DC(void *, void *);
extern void fn_1_5233C(void *arg0, void *arg1);
extern struct fn_3_20374_lbl_1_data_1E5C0 lbl_1_data_1E5C0;
extern u32 lbl_801A66A0;
extern CustomizeObject *lbl_801A6D00;
extern void fn_8006F038(Vec3 *arg0, Vec3 *arg1, s16 arg2);
extern void lbl_8006DCDC(void);
extern void fn_1_F7870(const void *value);
extern void lbl_8006DCA4(void);
extern void lbl_8006E0B4(f32, f32, f32);
extern void mathutil_mtxA_rotate_x(s32);
extern void mathutil_mtxA_rotate_y(s32);
extern u32 fn_1_56018(s32 value);
extern void lbl_8006D784(void *);
extern void fn_1_560F0(s32 index, void *arg);
extern void fn_80072558(void);
extern void fn_1_55210(CustomizeObject *);
extern void lbl_8006DB74(void*);
extern void fn_1_151BDC(u32 value);
extern void fn_1_14E2DC(void *, s16, f32);
extern void lbl_8006DBAC(Vec3 *);
extern void fn_1_FCFA4(void *);
extern void fn_1_50190(void *arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5);
extern f32 lbl_3_rodata_768[];
extern s32 fn_3_1FF7C(void);
extern s32 fn_3_837C(s16 arg0);
extern u32 fn_3_23A1C(u32, u32, u32, u32, u32);
extern u32 fn_3_26A34(u32, u32, u32);
extern u32 fn_3_1C278(s16, u8, u8, u8, u32, f32);
extern void fn_1_133DBC(void* arg0);
extern void fn_1_8D1EC(void *, s32 (*)(u32), void *);
extern void fn_1_134AD4(void);
extern u32 fn_1_13ABA8(u32);
extern void fn_1_138120(void *);
extern void fn_1_495B0(u32 value);
extern void fn_1_4965C(u8 value);
extern void fn_1_49748(f32 value);
extern void fn_1_49514(u32 *value);
extern void *fn_1_14EEC4(s16 index, void *obj, s16 subindex);
extern char *fn_1_14EA74(s32, char *, s16);
extern int fn_1_14EE00(s16 arg0, void *arg1, s16 arg2);
extern f32 fn_1_A6FE8(void);
extern u8 lbl_1_bss_7F0C0[];
extern u32 fn_3_1EFE4(void);
extern u32 lbl_801A66C0[1];
extern void fn_3_2A2F8(s16, s16, s16, s16, s32);
extern void fn_3_7A08(s16 *arg0, s16 *arg1, int arg2);
extern u32 fn_3_225F8(u32, u32, u32);
extern void fn_1_54278(u32 arg0, u32 arg1);
extern void fn_1_5428C(f32 value);
extern void fn_1_53BD8(void *, f32, f32, f32, f32, f32);
extern void fn_1_495FC(void);
extern u32 fn_3_2B778(s16, u32, u32, u32, u32);
extern f32 lbl_8006D118(f32 *, f32);
extern void fzgx_usef(f32);
extern void fzgx_used(f64);
extern void fzgx_usep(void *);
extern s32 fzgx_sink_s;
extern u32 fzgx_sink_u;
extern void fn_3_1AB34(void *obj, s16 start, s16 base, u32 *items);
extern u32 fn_3_17820();
extern void fn_3_1ADA4(void *, int, int, int, int);
extern void fn_3_1AE40(void *data, u32 x1, u32 y1, s16 x2, s16 y2);
extern void fn_3_1AEE4(void *data, u32 x1, u32 y1, u32 x2, u32 y2);
extern void fn_3_1B008(void *data, u32 x1, u32 y1, u32 x2, u32 y2);
extern u8 lbl_3_bss_A2458[8];
extern void fn_3_BD98(void);
extern u8 fn_3_1441C(void);
extern void fn_3_14008(void);
extern const QColor lbl_3_rodata_744[9];
extern void fn_3_152BC(u32, s32, s32, s32, s32, QColor);
extern void fn_3_14E18(void *arg0, u32 arg1, u32 arg2, s16 arg3, u32 arg4);
extern const f32 lbl_3_rodata_8F0;
extern const f32 lbl_3_rodata_990[297];
extern CustomizeRoot lbl_1_bss_38460;
extern u32 fn_1_870BC(u32,u32,Sig_fn_1_87610_Fn187610Data*,u32,u32,f32);
extern void fn_1_5621C(f32 value0, f32 value1, f32 value2, f32 value3);
extern void lbl_8006D7DC(void*);
extern void lbl_8006DFE8(void*);
extern void lbl_8006E14C(f32);
extern s32 fn_3_1EC2C(u32);
extern void fn_3_23724(u32 arg0, u32 arg1, u32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6);
extern u32 fn_3_21300(u32,u32,u32);
extern u32 fn_80074188(u32 arg0, u32 arg1, u32 arg2, u32 arg3);
extern u32 fn_1_151E20(u32 value, s16 index);
extern void fn_1_A9868();
extern void fn_1_AA188(s32, s32, s32, s32, void *, void *, void *, void *);
extern void fn_1_AA538(void);
extern void fn_1_4E0F4(void);
extern s32 lbl_3_bss_24370;
extern f64 lbl_3_rodata_800;
extern void fn_1_51564(u16 first, u16 second, u16 third, u16 fourth, u16 fifth, u16 sixth);
extern void fn_1_5158C(FontDrawPacket *, u32, s16, s16);
extern int sprintf(char *s, const char *format, ...);
extern struct fn_3_2BFB4_lbl_801A66B4 lbl_801A66B4;
extern u8 fn_1_B7C00(void);
extern u32 lbl_801A6410;
extern void fn_1_46B4(u32 arg0, u32 arg1, const char *arg2, int arg3);
extern void fn_3_1ABD8(void *arg0, s16 x1, s16 y1, s16 x2, s16 y2, u32 *value);
extern void fn_3_1BA20(void *arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s32 *arg5);
extern void fn_3_1BF08(void *data, s16 x1, s16 y1, s16 x2, s16 y2, u32 *color);
extern void fn_3_156A8(void);
extern void fn_3_1ACE4(void *data, s32 first_a, s32 second_a, s32 first_b, s32 second_b, u32 *values);

#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") static void fzgx_pool_prime1(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.699999988079071f;
}
static const unsigned long fzgx_pool_table2[6] = {0xFFFFFF00, 0xFFFF0000, 0xFF000000, 0x0000FF00, 0xFFF200FF, 0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep2(void) { const unsigned long *volatile cp; cp = fzgx_pool_table2; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime3(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.4583333432674408f;
    s = 284.0f;
    s = 329.0f;
    s = 100.0f;
    s = 0.9166666865348816f;
    s = 360.0f;
    s = 0.5416666865348816f;
    s = 441.0f;
    s = 332.0f;
    s = 345.0f;
    s = 358.0f;
    s = 0.48749998211860657f;
    s = 395.0f;
    s = 331.0f;
    s = 359.0f;
    s = 320.0f;
    s = 362.0f;
    s = 200.0f;
    s = 323.0f;
    s = 381.0f;
    s = 13.0f;
    s = 0.007843137718737125f;
    s = 6.0f;
    s = 7.0f;
    s = 0.14901961386203766f;
    s = 0.12941177189350128f;
    s = 132.0f;
    s = 150.0f;
    s = 0.800000011920929f;
    s = 0.30000001192092896f;
    s = 0.0f;
    d = 4503601774854144.0;
}
static const unsigned long fzgx_pool_table4[43] = {0x00004A00, 0x00005400, 0x00003800, 0x00003E00, 0x00003700, 0x00005500, 0x00003000, 0x00003500, 0x00003A00, 0x00004000, 0x00004400, 0x00005000, 0x00003300, 0x00002E00, 0x00003100, 0x00004F00, 0x00003900, 0x00003D00, 0x00004C00, 0x00003F00, 0x00004800, 0x00005200, 0x00004500, 0x00005300, 0x00003C00, 0x00005600, 0x00004300, 0x00004200, 0x00003200, 0x00002F00, 0x00003400, 0x00003600, 0x00004D00, 0x00004600, 0x00004100, 0x00005100, 0x00004E00, 0x00004700, 0x00003B00, 0x00004B00, 0x00004900, 0xFFF200FF, 0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep4(void) { const unsigned long *volatile cp; cp = fzgx_pool_table4; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime5(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 380.0f;
    s = 334.0f;
    s = 0.40625f;
}
static const unsigned long fzgx_pool_table6[6] = {0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep6(void) { const unsigned long *volatile cp; cp = fzgx_pool_table6; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime7(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 480.0f;
    s = 640.0f;
    s = 62.0f;
    s = 1.3411765098571777f;
    s = 8.0f;
    s = 0.125f;
    s = 1.0f;
    s = 0.5f;
    s = 215.0f;
    s = 3.0f;
    s = 180.0f;
    s = 90.0f;
    s = 240.0f;
    s = 44.0f;
    s = 89.9000015258789f;
    s = 40.0f;
    s = 16384.0f;
    s = 65536.0f;
    s = 60.0f;
    s = 80.0f;
    s = 460.0f;
    s = 0.6666666865348816f;
    s = 0.6078431606292725f;
    s = -3.0f;
}
static const unsigned long fzgx_pool_table8[1] = {0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep8(void) { const unsigned long *volatile cp; cp = fzgx_pool_table8; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime9(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.6196078658103943f;
    s = 0.5058823823928833f;
    s = 216.0f;
    s = 0.20000000298023224f;
    s = 140.0f;
    s = 250.0f;
    s = 400.0f;
    s = 550.0f;
    s = 0.46666666865348816f;
    d = 4503599627370496.0;
}
static const unsigned long fzgx_pool_table10[9] = {0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep10(void) { const unsigned long *volatile cp; cp = fzgx_pool_table10; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime11(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = -0.5f;
    s = 182.04444885253906f;
    s = 10.0f;
}
static const unsigned long fzgx_pool_table12[6] = {0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep12(void) { const unsigned long *volatile cp; cp = fzgx_pool_table12; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime13(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 3.75f;
    s = 3.5f;
    s = 0.05000000074505806f;
}
static const unsigned long fzgx_pool_table14[6] = {0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep14(void) { const unsigned long *volatile cp; cp = fzgx_pool_table14; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime15(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.25f;
}
static const unsigned long fzgx_pool_table16[6] = {0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep16(void) { const unsigned long *volatile cp; cp = fzgx_pool_table16; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime17(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 3.5176470279693604f;
    s = 8.79411792755127f;
    s = 10.55294132232666f;
    s = 315.0f;
    s = 2.0f;
    s = 1.2999999523162842f;
    s = 0.6000000238418579f;
    s = 0.6274510025978088f;
    s = 0.7529411911964417f;
    s = 3.5999999046325684f;
}
#pragma section code_type ".text"
struct fn_3_20748_Arg0 { u32 unk_0; f32 unk_4; u32 unk_8; };
typedef struct { s16 unk_0; u16 pad; u32 unk_4; } fn_3_20748_Entry;
s32 fn_3_20748(struct fn_3_20748_Arg0 *arg0) {
const struct fn_3_20374_lbl_3_rodata_768 *p_lbl_3_rodata_768;
struct fn_3_20374_lbl_1_data_1E5C0 *p_lbl_1_data_1E5C0;
fn_3_20748_Entry *v14,*v16;
s16 v13,v15,v17;
u32 v19,v28,v25;
f32 v1,v2,v3,v18;
f32 loc_54[12];
struct fn_3_20374_lbl_1_data_1E5C0 loc_20;
struct fn_3_20748_Arg0 loc_14;
f32 loc_8[3];
s16 lo, hi;
loc_14=*arg0;
p_lbl_3_rodata_768=&(*((const struct fn_3_20374_lbl_3_rodata_768 *)&lbl_3_rodata_768));
fn_80008BEC(&lbl_3_bss_A2468.pad_0[4],0,12);
fn_80008BEC(&lbl_3_bss_A2468.pad_0[16],0,12);
lbl_3_bss_A2468.unk_14=loc_14.unk_4;
fn_8006F038( (Vec3 *)((Sig_fn_8006F038_Vec3*)&lbl_3_bss_A2468.pad_0[4]), (Vec3 *)((Sig_fn_8006F038_Vec3*)&lbl_3_bss_A2468.pad_0[16]),0);
lbl_8006DCDC();
v1=0.7f;
p_lbl_1_data_1E5C0=&lbl_1_data_1E5C0;
v2=(p_lbl_1_data_1E5C0->unk_C*v1);
v3=(p_lbl_1_data_1E5C0->unk_10*v1);
loc_20=*p_lbl_1_data_1E5C0;
loc_20.unk_C=v2-v3;
loc_20.unk_10=v2+v3;
loc_20.unk_14=p_lbl_1_data_1E5C0->unk_14;
fn_1_F7870(&loc_20);
for(v13=0;v13<7;v13++) {
f32 index=v13;
f32 spacing=3.5999999046325684f;
v14=(fn_3_20748_Entry*)((u8*)&lbl_3_bss_2C584+v13*56);
for(v15=0;v15<7;v15++) {
v16=&v14[v15];
v17=v16->unk_0;
if(v17==-1) continue;
v19=v16->unk_4;
if(v19&0x40000000) continue;
if(v19&0x80000000) continue;
fn_3_7A08(&lo,&hi,3);
if((lbl_3_bss_F0.unk_24&0x80000000) && (lbl_3_bss_F0.unk_24&0x00800000)) {
if(v13<lo-1 || v13>hi+1) continue;
} else {
if(v13<lo || v13>hi) continue;
}
fn_80008BA8( (u32 *)(loc_8),&loc_14,12);
{
f32 step, column;
step=3.5176470279693604f;
v18=10.55294132232666f;
column=v15;
loc_8[0]+=(column*step)-v18;
loc_8[2]+=((index*spacing)-9.0f);
}
lbl_8006D7DC(loc_8);
mathutil_mtxA_rotate_x((182.04444885253906f*(315.0f-(2.0f*loc_8[2]))));
if(lbl_3_data_C4==v17) {
v25=lbl_801A66A0;
mathutil_mtxA_rotate_y((182.04444885253906f*(v25%360)));
lbl_8006E14C(1.2999999523162842f);
} else mathutil_mtxA_rotate_y(0x6000);
lbl_8006E14C(0.6000000238418579f);
lbl_8006DB74(loc_54);
lbl_8006DFE8(loc_54);
fn_80072558();
v28=lbl_3_bss_20854.unk_0+v17*0x440;
if(v28==0) return 0;
v18=1.0f;
fn_1_870BC(v28,1,(Sig_fn_1_87610_Fn187610Data*)v28,0,4,v18);
}
}
return 0;
}
/* fzgx:end fn_3_20748 */

/* fzgx:begin fn_3_20B3C noprologue */
#include "types.h"
#include "rel/customize/globals.h"
#include "rel/customize/toolkit.h"


extern u32 lbl_801A6410;
extern void fn_1_46B4(u32, u32, u8 *, int);
extern const f32 lbl_3_rodata_740;
extern void fn_3_1ABD8(void *arg0, s16 x1, s16 y1, s16 x2, s16 y2, u32 *value);
extern void fn_3_1B130(void *, s16, s16, u32 *);
extern void fn_3_149AC(void);
extern void fn_3_1BA20(void *target, s16 x, s16 y, s16 z, s16 w, s32 *value);
extern void fn_3_1BF08(void *, s16, s16, s16, s16, u32 *);
extern u8 lbl_3_bss_A2458[8];
extern void fn_3_BD98(void);
extern void fn_3_BEF0(void);
extern void fn_3_BE88(void);
extern void fn_3_156A8(void);
extern void fn_80074188(s16, s16, s16, s16);
extern void fn_1_5233C(void *, void *);
extern struct fn_3_1A1D8_lbl_1_bss_9F8 lbl_1_bss_9F8;

#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") static void fzgx_pool_prime1(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.699999988079071f;
}
static const u32 fzgx_pool_table1[37] = {0xFFFFFF00, 0xFFFF0000, 0xFF000000, 0x0000FF00, 0xFFF200FF, 0xFFFF0000, 0x3EEAAAAB, 0x438E0000, 0x43A48000, 0x42C80000, 0x3F6AAAAB, 0x43B40000, 0x3F0AAAAB, 0x43DC8000, 0x43A60000, 0x43AC8000, 0x43B30000, 0x3EF99999, 0x43C58000, 0x43A58000, 0x43B38000, 0x43A00000, 0x43B50000, 0x43480000, 0x43A18000, 0x43BE8000, 0x41500000, 0x3C008081, 0x40C00000, 0x40E00000, 0x3E189899, 0x3E048485, 0x43040000, 0x43160000, 0x3F4CCCCD, 0x3E99999A, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep1(void) { const u32 *volatile cp; cp = fzgx_pool_table1; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime2(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 4503601774854144.0;
}
static const u32 fzgx_pool_table2[58] = {0x00004A00, 0x00005400, 0x00003800, 0x00003E00, 0x00003700, 0x00005500, 0x00003000, 0x00003500, 0x00003A00, 0x00004000, 0x00004400, 0x00005000, 0x00003300, 0x00002E00, 0x00003100, 0x00004F00, 0x00003900, 0x00003D00, 0x00004C00, 0x00003F00, 0x00004800, 0x00005200, 0x00004500, 0x00005300, 0x00003C00, 0x00005600, 0x00004300, 0x00004200, 0x00003200, 0x00002F00, 0x00003400, 0x00003600, 0x00004D00, 0x00004600, 0x00004100, 0x00005100, 0x00004E00, 0x00004700, 0x00003B00, 0x00004B00, 0x00004900, 0xFFF200FF, 0xFFFF0000, 0x43BE0000, 0x43A70000, 0x3ED00000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x43F00000, 0x44200000, 0x42780000, 0x3FABABAC, 0x41000000, 0x3E000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep2(void) { const u32 *volatile cp; cp = fzgx_pool_table2; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime3(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 1.0f;
    s = 0.5f;
}
static const u32 fzgx_pool_table3[16] = {0x43570000, 0x40400000, 0x43340000, 0x42B40000, 0x43700000, 0x42300000, 0x42B3CCCD, 0x42200000, 0x46800000, 0x47800000, 0x42700000, 0x42A00000, 0x43E60000, 0x3F2AAAAB, 0x3F1B9B9C, 0xC0400000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep3(void) { const u32 *volatile cp; cp = fzgx_pool_table3; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime4(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.0f;
}
static const u32 fzgx_pool_table4[3] = {0x3F1E9E9F, 0x3F018182, 0x43580000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep4(void) { const u32 *volatile cp; cp = fzgx_pool_table4; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime5(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.20000000298023224f;
}
static const u32 fzgx_pool_table5[5] = {0x430C0000, 0x437A0000, 0x43C80000, 0x44098000, 0x3EEEEEEF};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep5(void) { const u32 *volatile cp; cp = fzgx_pool_table5; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime6(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 4503599627370496.0;
}
static const u32 fzgx_pool_table6[10] = {0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0xBF000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep6(void) { const u32 *volatile cp; cp = fzgx_pool_table6; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime7(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 182.04444885253906f;
    s = 10.0f;
}
static const u32 fzgx_pool_table7[8] = {0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000, 0x40700000, 0x40600000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep7(void) { const u32 *volatile cp; cp = fzgx_pool_table7; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime8(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.05000000074505806f;
}
static const u32 fzgx_pool_table8[33] = {0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000, 0x3E800000, 0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000, 0x40612121, 0x410CB4B5, 0x4128D8D9, 0x439D8000, 0x40000000, 0x3FA66666, 0x3F19999A, 0x3F20A0A1, 0x3F40C0C1, 0x40666666, 0x41100000, 0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep8(void) { const u32 *volatile cp; cp = fzgx_pool_table8; }  /* fzgx-allow: S2 pool primer sink */
#pragma section code_type ".text"

typedef struct { f32 x, y, z; } fn_3_20B3C_Vec;

typedef struct {
    u32 unk_0;
    u32 unk_4;
    u32 unk_8;
    fn_3_20B3C_Vec unk_C;
    u32 unk_18[7];
} fn_3_20B3C_Camera;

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
    u8 pad_0[0x60];
    fn_3_20B3C_Vec unk_60;
    f32 unk_6C;
} fn_3_20B3C_Mtx;

extern fn_3_20B3C_Camera lbl_1_data_1E5C0;
extern u32 lbl_801A66A0;
extern fn_3_20B3C_Mtx *lbl_801A6D00;
extern struct { u8 pad_0[0xC]; u8 *unk_C; } lbl_1_bss_38460;
extern u8 lbl_3_bss_20860[];

extern void fn_80008BEC(void *, int, u32);
extern void fn_80008BA8(void *, void *, u32);
extern void fn_8006F038(fn_3_20B3C_Vec *, fn_3_20B3C_Vec *, s16);
extern void lbl_8006DCDC(void);
extern void fn_1_F7870(fn_3_20B3C_Camera *);
extern void lbl_8006DCA4(void);
extern void lbl_8006E0A4(void *);
extern void lbl_8006E0B4(f32, f32, f32);
extern void lbl_8006E14C(f32);
extern void mathutil_mtxA_rotate_y(s32);
extern void fn_1_56018(s32);
extern void lbl_8006D784(fn_3_20B3C_Vec *);
extern f32 lbl_8006D188(s16);
extern void fn_1_560F0(s32, fn_3_20B3C_Vec *);
extern void fn_80072558(void);
extern void fn_1_55210(fn_3_20B3C_Model *);
extern void lbl_8006DB74(f32 *);
extern void lbl_8006DBAC(f32 *);
extern void fn_1_151BDC(u32);
extern void fn_1_55FF0(f32);
extern void fn_1_14E2DC(void *, s16, f32);
extern void fn_1_FCFA4(void *);
extern void fn_1_870BC(void *, s8, void *, s32, u8, f32);

static inline void fn_3_20B3C_model(void) {
    s16 j;
    fn_3_20B3C_Model *model;
    fn_3_20B3C_Entry *entries;

    model = *(fn_3_20B3C_Model **)(*(u8 **)(lbl_1_bss_38460.unk_C + 8));
    entries = model->unk_40;
    for (j = 0; j < model->unk_18; j++, entries++) {
        if (entries->unk_0 & 0x20000) {
            fn_1_56018(1);
            lbl_8006D784(&lbl_801A6D00->unk_60);
            lbl_801A6D00->unk_6C = 1.0f -
                lbl_8006D188((s32)(182.04444885253906f * (lbl_801A66A0 % 180)) + 0x4000);
            fn_1_560F0(0, &lbl_801A6D00->unk_60);
        }
    }
    fn_80072558();
    fn_1_55210(model);
}

s32 fn_3_20B3C(s16 *arg0) {
    s16 order[4] = {0, 3, 2, 1};
    s16 base[4] = {0, 1, 2, 3};
    fn_3_20B3C_Camera *src;
    f32 mtx[12];
    fn_3_20B3C_Camera cam;
    fn_3_20B3C_Vec pos;
    Obj_3_bss_140 *entry;
    f32 k;
    f32 x;
    f32 y;
    f32 r;
    f32 f;
    s16 angle;
    s16 start;
    s16 i;
    Obj_3_bss_2C7C0_At0 *part;
    u8 kind;

    fn_80008BEC(&lbl_3_bss_A2468.pad_0[4], 0, 12);
    fn_80008BEC(&lbl_3_bss_A2468.pad_0[0x10], 0, 12);
    {
        fn_3_20B3C_Vec a = {0.0f, 5.0f, -15.0f};
        fn_80008BA8(&lbl_3_bss_A2468.pad_0[4], &a, 12);
    }
    {
        fn_3_20B3C_Vec b = {0.0f, 0.0f, 0.0f};
        fn_80008BA8(&lbl_3_bss_A2468.pad_0[0x10], &b, 12);
    }
    fn_8006F038((fn_3_20B3C_Vec *)&lbl_3_bss_A2468.pad_0[4], (fn_3_20B3C_Vec *)&lbl_3_bss_A2468.pad_0[0x10], 0);

    lbl_8006DCDC();
    src = &lbl_1_data_1E5C0;
    k = 0.7f;
    x = src->unk_C.x * k;
    y = src->unk_C.y * k;
    cam = *src;
    cam.unk_C.x = x - y;
    cam.unk_C.y = x + y;
    cam.unk_C.z = src->unk_C.z;
    fn_1_F7870(&cam);

    r = 5.211764812469482f;
    for (i = 0; i < 4; i++) {
        if ((lbl_3_bss_F0.unk_24 & 0x80000000) && (lbl_3_bss_F0.unk_24 & 0x40000000)) {
            start = lbl_3_bss_F0.unk_2A;
        } else {
            start = base[*arg0] * 90;
        }
        pos.y = 0.0f;
        angle = start + order[i] * 90;
        angle %= 360;
        f = 182.04444885253906f * angle;
        pos.x = -r * lbl_8006D188(f);
        pos.z = -r * lbl_8006D188((s32)f + 0x4000);
        lbl_8006DCA4();
        pos.y -= 0.5f;
        lbl_8006E0A4(&pos);
        mathutil_mtxA_rotate_y(182.04444885253906f * (360 - lbl_801A66A0 % 360));

        fn_3_20B3C_model();

        lbl_8006DCA4();
        lbl_8006E0A4(&pos);
        entry = (Obj_3_bss_140 *)((u8 *)&lbl_3_bss_140 + i * 0x81C0);
        if (!(entry->unk_0 & 0x80000000)) {
            mathutil_mtxA_rotate_y(0x82D8);
            lbl_8006E14C(1.0f + (0.05f * lbl_8006D188(182.04444885253906f * ((lbl_801A66A0 * 4) % 360))));
            lbl_8006E14C(0.5f);
            lbl_8006E0B4(0.0f, 0.2f * lbl_8006D188(182.04444885253906f * ((lbl_801A66A0 * 4) % 360)), 0.0f);
            fn_80072558();
            fn_1_55210(*(fn_3_20B3C_Model **)(*(u8 **)(lbl_1_bss_38460.unk_C + 8) + 8));
        } else if (entry->unk_0 & 0x40000000) {
            fn_1_151BDC((u32)entry);
            mathutil_mtxA_rotate_y(182.04444885253906f * (lbl_801A66A0 % 360));
            lbl_8006DB74(mtx);
            fn_1_55FF0(lbl_3_bss_18 / 10.0f);
            fn_1_14E2DC(lbl_3_bss_21960 + i * 0xA20, lbl_3_bss_20848, 1.0f);
            kind = entry->unk_7;
            if (kind != 0 && kind <= 4) {
                part = ((Obj_3_bss_2C7C0 *)((u8 *)&lbl_3_bss_2C7C0 + i * 0x10440))->unk_0;
                if (part != NULL && part->unk_3A4 != 0) {
                    part->unk_3A0 = (u32)(lbl_3_bss_21960 + i * 0xA20);
                    part->unk_390 |= 0x04000000;
                    lbl_8006DBAC(mtx);
                    fn_1_FCFA4((u8 *)&lbl_3_bss_2C7C0 + i * 0x10440);
                    part->unk_390 &= ~0x04000000;
                    part->unk_3A0 = 0;
                }
            }
        } else {
            mathutil_mtxA_rotate_y(182.04444885253906f * (lbl_801A66A0 % 360));
            fn_1_870BC(lbl_3_bss_20860 + i * 0x440, 1, lbl_3_bss_20860 + i * 0x440, 0, 4, 1.0f);
            kind = entry->unk_7;
            if (kind != 0 && kind <= 4) {
                part = ((Obj_3_bss_2C7C0 *)((u8 *)&lbl_3_bss_2C7C0 + i * 0x10440))->unk_0;
                if (part != NULL && part->unk_3A4 != 0) {
                    fn_1_FCFA4((u8 *)&lbl_3_bss_2C7C0 + i * 0x10440);
                }
            }
        }
    }
    return 0;
}
/* fzgx:end fn_3_20B3C */

/* fzgx:begin fn_3_21300 noprologue */
#include "types.h"
#include "rel/customize/globals.h"
#include "rel/customize/toolkit.h"


extern u32 lbl_801A6410;
extern void fn_1_46B4(u32, u32, u8 *, int);
extern const f32 lbl_3_rodata_740;
extern void fn_3_1ABD8(void *arg0, s16 x1, s16 y1, s16 x2, s16 y2, u32 *value);
extern void fn_3_1B130(void *, s16, s16, u32 *);
extern void fn_3_149AC(void);
extern void fn_3_1BA20(void *target, s16 x, s16 y, s16 z, s16 w, s32 *value);
extern void fn_3_1BF08(void *, s16, s16, s16, s16, u32 *);
extern u8 lbl_3_bss_A2458[8];
extern void fn_3_BD98(void);
extern void fn_3_BEF0(void);
extern void fn_3_BE88(void);
extern void fn_3_156A8(void);
extern void fn_80074188(s16, s16, s16, s16);
extern void fn_1_5233C(void *, void *);
extern struct fn_3_1A1D8_lbl_1_bss_9F8 lbl_1_bss_9F8;
extern u8 lbl_1_bss_38460[0x54];
extern u8 lbl_1_bss_7F0C0[];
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
extern void fn_3_15240(void *, s32, s16, u16, s32, s16);
extern s32 lbl_1_data_416B8[][3];
extern char *fn_1_7F49C(s16, s16, char *);
extern void fn_3_240A4(void);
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
extern u32 fn_1_F8DC4(s16, s16, void *);
extern char *fn_1_F8E30(s16, s16, char *);
extern s16 lbl_1_bss_962;
extern u32 strlen(const char *);
extern f32 fn_1_4B040(const char *);
extern s16 lbl_3_bss_20844;

#include "font.h"

extern u32 lbl_801A6410;
extern void fn_1_46B4(u32, u32, u8 *, int);
extern const f32 lbl_3_rodata_740;
extern void fn_3_1ABD8(void *arg0, s16 x1, s16 y1, s16 x2, s16 y2, u32 *value);
extern void fn_3_1B130(void *, s16, s16, u32 *);
extern void fn_3_149AC(void);
extern void fn_3_1BA20(void *target, s16 x, s16 y, s16 z, s16 w, s32 *value);
extern void fn_3_1BF08(void *, s16, s16, s16, s16, u32 *);

extern void fn_3_BD98(void);
extern void fn_3_BEF0(void);
extern void fn_3_BE88(void);
extern void fn_3_156A8(void);
extern void fn_80074188(s16, s16, s16, s16);
extern void fn_1_5233C(void *, void *);

#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") static void fn_3_21300_fzgx_pool_prime1(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.699999988079071f;
}
static const unsigned long fn_3_21300_fzgx_pool_table2[6] = {0xFFFFFF00, 0xFFFF0000, 0xFF000000, 0x0000FF00, 0xFFF200FF, 0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_21300_fzgx_pool_keep2(void) { const unsigned long *volatile cp; cp = fn_3_21300_fzgx_pool_table2; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_21300_fzgx_pool_prime3(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.4583333432674408f;
    s = 284.0f;
    s = 329.0f;
    s = 100.0f;
    s = 0.9166666865348816f;
    s = 360.0f;
    s = 0.5416666865348816f;
    s = 441.0f;
    s = 332.0f;
    s = 345.0f;
    s = 358.0f;
    s = 0.48749998211860657f;
    s = 395.0f;
    s = 331.0f;
    s = 359.0f;
    s = 320.0f;
    s = 362.0f;
    s = 200.0f;
    s = 323.0f;
    s = 381.0f;
    s = 13.0f;
    s = 0.007843137718737125f;
    s = 6.0f;
    s = 7.0f;
    s = 0.14901961386203766f;
    s = 0.12941177189350128f;
    s = 132.0f;
    s = 150.0f;
    s = 0.800000011920929f;
    s = 0.30000001192092896f;
    s = 0.0f;
    d = 4503601774854144.0;
}
static const unsigned long fn_3_21300_fzgx_pool_table4[43] = {0x00004A00, 0x00005400, 0x00003800, 0x00003E00, 0x00003700, 0x00005500, 0x00003000, 0x00003500, 0x00003A00, 0x00004000, 0x00004400, 0x00005000, 0x00003300, 0x00002E00, 0x00003100, 0x00004F00, 0x00003900, 0x00003D00, 0x00004C00, 0x00003F00, 0x00004800, 0x00005200, 0x00004500, 0x00005300, 0x00003C00, 0x00005600, 0x00004300, 0x00004200, 0x00003200, 0x00002F00, 0x00003400, 0x00003600, 0x00004D00, 0x00004600, 0x00004100, 0x00005100, 0x00004E00, 0x00004700, 0x00003B00, 0x00004B00, 0x00004900, 0xFFF200FF, 0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_21300_fzgx_pool_keep4(void) { const unsigned long *volatile cp; cp = fn_3_21300_fzgx_pool_table4; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_21300_fzgx_pool_prime5(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 380.0f;
    s = 334.0f;
    s = 0.40625f;
}
static const unsigned long fn_3_21300_fzgx_pool_table6[6] = {0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_21300_fzgx_pool_keep6(void) { const unsigned long *volatile cp; cp = fn_3_21300_fzgx_pool_table6; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_21300_fzgx_pool_prime7(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 480.0f;
    s = 640.0f;
    s = 62.0f;
    s = 1.3411765098571777f;
    s = 8.0f;
    s = 0.125f;
    s = 1.0f;
    s = 0.5f;
    s = 215.0f;
    s = 3.0f;
    s = 180.0f;
    s = 90.0f;
    s = 240.0f;
    s = 44.0f;
    s = 89.9000015258789f;
    s = 40.0f;
    s = 16384.0f;
    s = 65536.0f;
    s = 60.0f;
    s = 80.0f;
    s = 460.0f;
    s = 0.6666666865348816f;
    s = 0.6078431606292725f;
    s = -3.0f;
}
static const unsigned long fn_3_21300_fzgx_pool_table8[1] = {0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_21300_fzgx_pool_keep8(void) { const unsigned long *volatile cp; cp = fn_3_21300_fzgx_pool_table8; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_21300_fzgx_pool_prime9(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.6196078658103943f;
    s = 0.5058823823928833f;
    s = 216.0f;
    s = 0.20000000298023224f;
    s = 140.0f;
    s = 250.0f;
    s = 400.0f;
    s = 550.0f;
    s = 0.46666666865348816f;
    d = 4503599627370496.0;
}
static const unsigned long fn_3_21300_fzgx_pool_table10[9] = {0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_21300_fzgx_pool_keep10(void) { const unsigned long *volatile cp; cp = fn_3_21300_fzgx_pool_table10; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_21300_fzgx_pool_prime11(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = -0.5f;
    s = 182.04444885253906f;
    s = 10.0f;
}
static const unsigned long fn_3_21300_fzgx_pool_table12[6] = {0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_21300_fzgx_pool_keep12(void) { const unsigned long *volatile cp; cp = fn_3_21300_fzgx_pool_table12; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_21300_fzgx_pool_prime13(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 3.75f;
    s = 3.5f;
    s = 0.05000000074505806f;
}
static const unsigned long fn_3_21300_fzgx_pool_table14[6] = {0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_21300_fzgx_pool_keep14(void) { const unsigned long *volatile cp; cp = fn_3_21300_fzgx_pool_table14; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_21300_fzgx_pool_prime15(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.25f;
}
static const unsigned long fn_3_21300_fzgx_pool_table16[6] = {0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_21300_fzgx_pool_keep16(void) { const unsigned long *volatile cp; cp = fn_3_21300_fzgx_pool_table16; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_21300_fzgx_pool_prime17(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 3.5176470279693604f;
    s = 8.79411792755127f;
    s = 10.55294132232666f;
    s = 315.0f;
    s = 2.0f;
    s = 1.2999999523162842f;
    s = 0.6000000238418579f;
    s = 0.6274510025978088f;
    s = 0.7529411911964417f;
    s = 3.5999999046325684f;
    s = 9.0f;
}
static const unsigned long fn_3_21300_fzgx_pool_table18[2] = {0x00000000, 0x41200000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_21300_fzgx_pool_keep18(void) { const unsigned long *volatile cp; cp = fn_3_21300_fzgx_pool_table18; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_21300_fzgx_pool_prime19(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = -5.0f;
}
static const unsigned long fn_3_21300_fzgx_pool_table20[16] = {0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000003, 0x00020001, 0x00000001, 0x00020003, 0x00000000, 0x40A00000, 0xC1700000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_21300_fzgx_pool_keep20(void) { const unsigned long *volatile cp; cp = fn_3_21300_fzgx_pool_table20; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_21300_fzgx_pool_prime21(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 5.211764812469482f;
}
static const unsigned long fn_3_21300_fzgx_pool_table22[2] = {0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_21300_fzgx_pool_keep22(void) { const unsigned long *volatile cp; cp = fn_3_21300_fzgx_pool_table22; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_21300_fzgx_pool_prime23(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = -0.21176470816135406f;
}
static const unsigned long fn_3_21300_fzgx_pool_table24[6] = {0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_21300_fzgx_pool_keep24(void) { const unsigned long *volatile cp; cp = fn_3_21300_fzgx_pool_table24; }  /* fzgx-allow: S2 pool primer sink */
static const u32 fn_3_21300_color328[1] = { 0x00FFFF00 }; /* fzgx-allow: A1 retail pool bytes */
static const u32 fn_3_21300_color32C[1] = { 0x00FFFF00 }; /* fzgx-allow: A1 retail pool bytes */
static const u32 fn_3_21300_color330[1] = { 0x00FF0000 }; /* fzgx-allow: A1 retail pool bytes */
static const u32 fn_3_21300_color334[1] = { 0x00FF0000 }; /* fzgx-allow: A1 retail pool bytes */
static const u32 fn_3_21300_color338[1] = { 0x00FF0000 }; /* fzgx-allow: A1 retail pool bytes */
static const u32 fn_3_21300_color33C[1] = { 0x00FF0000 }; /* fzgx-allow: A1 retail pool bytes */
static const u32 fn_3_21300_color340[1] = { 0xFFFF0000 }; /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_21300_fzgx_pool_keep25(void) { const unsigned long *volatile cp; cp = fn_3_21300_color328; } /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_21300_fzgx_pool_keep26(void) { const unsigned long *volatile cp; cp = fn_3_21300_color32C; } /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_21300_fzgx_pool_keep27(void) { const unsigned long *volatile cp; cp = fn_3_21300_color330; } /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_21300_fzgx_pool_keep28(void) { const unsigned long *volatile cp; cp = fn_3_21300_color334; } /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_keep29(void) { const unsigned long *volatile cp; cp = fn_3_21300_color338; } /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_21300_fzgx_pool_keep30(void) { const unsigned long *volatile cp; cp = fn_3_21300_color33C; } /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_keep31(void) { const unsigned long *volatile cp; cp = fn_3_21300_color340; } /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime32(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 266.0f;
    s = 120.0f;
    s = 547.0f;
    s = 173.0f;
    s = 23.0f;
    s = 223.0f;
    s = 257.0f;
    s = 20.0f;
    s = 12.0f;
    s = 67.75f;
    s = 2.5f;
    s = 0.3499999940395355f;
    s = 0.15000000596046448f;
    s = 11.0f;
    s = 16.0f;
}
#pragma section code_type ".text"

struct fn_3_21300_Copy88 { u32 a[22]; };
struct fn_3_21300_Entry {
    s16 unk_0;
    s16 unk_2;
    f32 unk_4;
    s16 unk_8;
    s16 unk_A;
    u8 pad_C[4];
};
extern u32 lbl_1_rodata_26F8;

extern f32 lbl_8006D188(u32);
extern u16 fn_1_A5DB0(void);
extern u32 fn_3_2B750(s16, s16);
extern void fn_3_7A08(s16 *, s16 *, int);
extern void fn_3_2406C(void);
extern void fn_3_240DC(void *, void *);
extern void fn_1_49410(void);
extern void fn_1_495B0(u32);
extern void fn_1_4965C(u8);
extern void fn_1_495C8(u8);
extern void fn_1_4955C(f32, f32);
extern void fn_1_496FC(f32, f32);
extern void fn_1_4954C(f32);
extern void fn_1_49748(f32);
extern void fn_1_49514(u32 *);
extern void fn_1_49738(void *);
extern void fn_1_4AE0C(const char *, ...);
extern void fn_1_50190(void *, f32, f32, f32, f32, f32, f32);
extern void fn_1_50164(f32, f32, f32, f32, void *);
extern char *fn_1_14EA74(s32, char *, s16);
extern int fn_1_14EE00(s16, void *, s16);
extern void fn_1_51564(u16, u16, u16, u16, u16, u16);
extern void fn_1_5158C(FontDrawPacket *, u32, s16, s16);

#define PF(off) (*(f32 *)((u8 *)&loc_60 + (off)))
#define PC(off) (*(u8 *)((u8 *)&loc_60 + (off)))
#define DRAW() fn_1_4F734((FontDrawPacket *)&loc_60)
#define RESET() (loc_60 = *(struct fn_3_21300_Copy88 *)&lbl_1_rodata_26F8)
#define CALLBACK() (*(void (**)(void))((u8 *)&loc_60 + 80) = fn_3_2406C)
#define STATE() fn_1_49410(); fn_1_495B0(0x80000000); fn_1_4965C(2); fn_1_4955C(0.5f,0.5f)
#define TEXTSTATE() fn_1_4954C(10.0f); fn_1_49738(fn_3_240DC); fn_1_49748(1.0f)

static u32 fzgx_pool_data_lbl_3_data_3D50[909] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0x5265616C, 0x6C793F0A, 0x0, 0x0, 0x82DC82B6, 0x82C53F0A, 0x0, 0x5945530A,
    0x0, 0x82CD82A2, 0xA000000, 0x4E4F0A00, 0x82A282A2, 0x82A60A00, 0x63307838, 0x33613420,
    0x48656C70, 0x0, 0x63307838, 0x33613400, 0x63307838, 0x33613420, 0x90E096BE, 0x0,
    0x48656C70, 0x204D7367, 0x0, 0x834B838C, 0x815B8357, 0x936F985E, 0x82C582AB, 0x82E9837D,  /* fzgx-allow: A1 retail data bytes */
    0x83568393, 0x82CD8141, 0xA283129, 0x20837081, 0x5B836382, 0xC5916782, 0xDD97A782, 0xC482BD83,
    0x49838A83, 0x57836983, 0x8B837D83, 0x5683930A, 0x28322920, 0x8E679770, 0x82C582AB, 0x82E9834C,
    0x83838389, 0x834E835E, 0x90EA9770, 0x837D8356, 0x83930A82, 0xC682C882, 0xE882DC82, 0xB781420A,
    0x8DC591E5, 0x256482C2, 0x82DC82C5, 0x936F985E, 0x82B782E9, 0x82B182C6, 0x82AA82C5, 0x82AB82DC,
    0x82B78142, 0xA0A834B, 0x838C815B, 0x8357936F, 0x985E82B5, 0x82BD837D, 0x83568393, 0x82CD8141,
    0x8341815B, 0x8350815B, 0x836894C5, 0x82C982C4, 0x8E679770, 0x82B782E9, 0x82B182C6, 0x82AA82C5,
    0x82AB82DC, 0x82A48142, 0xA288381, 0x8382838A, 0x815B834A, 0x815B8368, 0x82F0917D, 0x93FC82B5,  /* fzgx-allow: A1 retail data bytes */
    0x82BD8FEA, 0x8D8782CC, 0x82DD2900, 0x596F7520, 0x63616E20, 0x6368616E, 0x67652063, 0x6F6C6F72,
    0x732E2000, 0x8370815B, 0x836382F0, 0x8CF08AB7, 0x82B582C4, 0x82AD82BE, 0x82B382A2, 0xA000000,
    0x834A8389, 0x815B82F0, 0x95CF82A6, 0x82C482AD, 0x82BE82B3, 0x82A20A00, 0x83688389, 0x8343836F,  /* fzgx-allow: A1 retail data bytes */
    0x82F09149, 0x82F182C5, 0x82AD82BE, 0x82B382A2, 0xA000000, 0x82B182B1, 0x82C59483, 0x82C182BD,
    0x82AD82E9, 0x82DC82CD, 0x8351815B, 0x83809286, 0x82C98E67, 0x82A682E9, 0x82E682A4, 0x82C982C8,
    0x82E882DC, 0x82B70A00, 0x82B182B1, 0x82C58370, 0x815B8363, 0x82F09483, 0x82C182C4, 0x82A982E7,  /* fzgx-allow: A1 retail data bytes */
    0x8370815B, 0x8363834A, 0x815B82F0, 0x916782DF, 0x81420A00, 0x83418343, 0x83658380, 0x82F09483,  /* fzgx-allow: A1 retail data bytes */
    0x82A22083, 0x51815B83, 0x8082F082, 0xB582DC82, 0xB582E582, 0xA481420A, 0x0, 0x4368616E,  /* fzgx-allow: A1 retail data bytes */
    0x67652050, 0x61727473, 0xA000000, 0x8370815B, 0x83638360, 0x83468393, 0x83570A00, 0x4368616E,
    0x67652043, 0x6F6C6F72, 0xA000000, 0x834A8389, 0x815B8360, 0x83468393, 0x83570A00, 0x41747461,  /* fzgx-allow: A1 retail data bytes */
    0x63680A45, 0x6D626C65, 0x6D0A0000, 0x83478393, 0x8375838C, 0x838082F0, 0x935C82E9, 0xA000000,
    0x436C6561, 0x720A5265, 0x67697374, 0x72617469, 0x6F6E0A00, 0x936F985E, 0x834E838A, 0x83410A00,
    0x4E6F2044, 0x6174610A, 0x0, 0x8366815B, 0x835E82AA, 0x82A082E8, 0x82DC82B9, 0x82F10A00,
    0x43726561, 0x74652061, 0x6E640A52, 0x65676973, 0x74657220, 0x616E0A4F, 0x72696769, 0x6E616C20,
    0x4D616368, 0x696E650A, 0x0, 0x8349838A, 0x83578369, 0x838B837D, 0x83568393, 0x82F08DEC,
    0x90AC82B5, 0x82C4936F, 0x985E0A00, 0x52656769, 0x73746572, 0x20610A50, 0x696C6F74, 0x2D457863,
    0x6C757369, 0x76650A4D, 0x61636869, 0x6E650A00, 0x83708343, 0x838D8362, 0x836790EA, 0x9770837D,
    0x83568393, 0x82F0936F, 0x985E0A00, 0x50696C6F, 0x742D6578, 0x636C7573, 0x69766520, 0x6D616368,
    0x696E6520, 0x61766169, 0x6C61626C, 0x65210A00, 0x83708343, 0x838D8362, 0x836790EA, 0x9770837D,
    0x83568393, 0x82F08EE8, 0x82C993FC, 0x82EA82E9, 0x82B182C6, 0x82AA82C5, 0x82AB82DC, 0x82B70A00,
    0x4F726967, 0x696E616C, 0x206D6163, 0x68696E65, 0x20706172, 0x74732061, 0x7661696C, 0x61626C65,
    0x210A0000, 0x8349838A, 0x83578369, 0x838B837D, 0x83568393, 0x90EA9770, 0x8370815B, 0x836382F0,
    0x8EE882C9, 0x93FC82EA, 0x82E982B1, 0x82C682AA, 0x82C582AB, 0x82DC82B7, 0xA000000, 0x596F7520,
    0x63616E20, 0x67657420, 0x76617269, 0x6F757320, 0x6974656D, 0x730A0000, 0x82A282EB, 0x82A282EB,
    0x82C88341, 0x83438365, 0x838082F0, 0x8EE882C9, 0x93FC82EA, 0x82E982B1, 0x82C682AA, 0x82C582AB,
    0x82DC82B7, 0xA000000, 0x4974656D, 0xA000000, 0x83418343, 0x83658380, 0x0, 0x50617274,
    0x730A0000, 0x8370815B, 0x83630000, 0x426F6479, 0x20506172, 0x74730A00, 0x837B8366, 0x83428370,
    0x815B8363, 0x0, 0x436F636B, 0x70697420, 0x50617274, 0x730A0000, 0x83528362, 0x834E8373,  /* fzgx-allow: A1 retail data bytes */
    0x83628367, 0x8370815B, 0x83630000, 0x426F6F73, 0x74657220, 0x50617274, 0x730A0000, 0x8375815B,
    0x8358835E, 0x815B8370, 0x815B8363, 0x0, 0x424F4459, 0x0, 0x837B8366, 0x83420000,  /* fzgx-allow: A1 retail data bytes */
    0x47524950, 0x0, 0x834F838A, 0x83628376, 0x0, 0x434F434B, 0x50495400, 0x83528362,
    0x834E8373, 0x83628367, 0x0, 0x424F4F53, 0x54000000, 0x8375815B, 0x8358835E, 0x815B0000,  /* fzgx-allow: A1 retail data bytes */
    0x424F4F53, 0x54455200, 0x50696C6F, 0x740A0000, 0x83708343, 0x838D8362, 0x83670000, 0x57656967,
    0x68740A00, 0x8F6497CA, 0x0, 0x53747265, 0x6E677468, 0x0, 0x90AB945C, 0x0,
    0x5469636B, 0x65740A00, 0x83608350, 0x83628367, 0x0, 0x52000000, 0x47000000, 0x42000000,
    0x53656C65, 0x63742061, 0x2050696C, 0x6F740000, 0x83708343, 0x838D8362, 0x836782F0, 0x914982F1,
    0x82C582AD, 0x82BE82B3, 0x82A28142, 0x0, 0x53656C65, 0x63742050, 0x61727473, 0x0,
    0x8370815B, 0x836382F0, 0x914982F1, 0x82C582AD, 0x82BE82B3, 0x82A28142, 0x0, 0x42757920,
    0x50617274, 0x73000000, 0x8370815B, 0x836382F0, 0x948382C1, 0x82C482AD, 0x82BE82B3, 0x82A28142,
    0x0, 0x42757920, 0x4974656D, 0x73000000, 0x83418343, 0x83658380, 0x82F09483, 0x82C182C4,
    0x82AD82BE, 0x82B382A2, 0x81420000, 0x52656769, 0x73746572, 0x696E6720, 0x61207069, 0x6C6F742D,  /* fzgx-allow: A1 retail data bytes */
    0x73706563, 0x69666963, 0x206D6163, 0x68696E65, 0x2E200000, 0x83708343, 0x838D8362, 0x836790EA,
    0x9770837D, 0x83568393, 0x82F0936F, 0x985E82B5, 0x82DC82B7, 0x81420000, 0x596F7520, 0x63616E20,  /* fzgx-allow: A1 retail data bytes */
    0x72656769, 0x73746572, 0x20476172, 0x61676520, 0x44617461, 0x20666F72, 0x20757020, 0x746F2066,
    0x6F757220, 0x6D616368, 0x696E6573, 0x2E200000, 0x834B838C, 0x815B8357, 0x8366815B, 0x835E82C9,  /* fzgx-allow: A1 retail data bytes */
    0x3491E482, 0xDC82C583, 0x7D835683, 0x9382F093, 0x6F985E82, 0xC582AB82, 0xDC82B781, 0x42000000,
    0x596F7520, 0x63616E20, 0x62757920, 0x61206D61, 0x6368696E, 0x65210000, 0x837D8356, 0x839382F0,
    0x948382A4, 0x82B182C6, 0x82AA82C5, 0x82AB82DC, 0x82B78142, 0x0, 0x596F7520, 0x63616E20,
    0x6368616E, 0x67652070, 0x61727420, 0x636F6C6F, 0x72732E20, 0x0, 0x8370815B, 0x836382CC,
    0x904682F0, 0x95CF82A6, 0x82E982B1, 0x82C682AA, 0x82C582AB, 0x82DC82B7, 0x81420000, 0x47617261,  /* fzgx-allow: A1 retail data bytes */
    0x67650000, 0x834B838C, 0x815B8357, 0x0, 0x456D626C, 0x656D2045, 0x6469746F, 0x72000000,  /* fzgx-allow: A1 retail data bytes */
    0x83478393, 0x8375838C, 0x83808347, 0x83668342, 0x835E0000, 0x462D5A45, 0x524F2053, 0x686F7000,
    0x462D5A45, 0x524F8356, 0x83878362, 0x83760000, 0x55736520, 0x63307838, 0x33616420, 0x6F722063,
    0x30783833, 0x62352074, 0x6F207365, 0x6C656374, 0x2E200000, 0x63307838, 0x33616482, 0xA9633078,
    0x38336235, 0x82C58D80, 0x96DA82F0, 0x914982F1, 0x82C582AD, 0x82BE82B3, 0x82A28142, 0x0,
    0x54686572, 0x65206973, 0x206E6F20, 0x6974656D, 0x0, 0x83418343, 0x83658380, 0x82CD3182,
    0xC282E082, 0xA082E882, 0xDC82B982, 0xF10A0000, 0x48656C70, 0x204D6573, 0x73616765, 0x0,
    0x48656C70, 0x204D7373, 0x61676500, 0x8377838B, 0x83768381, 0x8362835A, 0x815B8357, 0x0,  /* fzgx-allow: A1 retail data bytes */
    0x41636365, 0x7373696E, 0x67207468, 0x65204D65, 0x6D6F7279, 0x20436172, 0x64000000, 0x83818382,
    0x838A815B, 0x834A815B, 0x836882C9, 0x8341834E, 0x835A8358, 0x928682C5, 0x82B78142, 0x20202000,
    0x696E2053, 0x6C6F7420, 0x412E0000, 0x696E2053, 0x6C6F7420, 0x422E0000, (u32)lbl_3_data_3D50__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0,
    (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D60__fzgx_offset_0, (u32)lbl_3_data_3D6C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0,
    (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D74__fzgx_offset_0, (u32)lbl_3_data_3D7C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D80__fzgx_offset_0,
    (u32)lbl_3_data_3D88__fzgx_offset_0, (u32)lbl_3_data_3D98__fzgx_offset_0, (u32)lbl_3_data_3D98__fzgx_offset_0, (u32)lbl_3_data_3D98__fzgx_offset_0, (u32)lbl_3_data_3D98__fzgx_offset_0, (u32)lbl_3_data_3DA0__fzgx_offset_0, (u32)lbl_3_data_3DB0__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0,
    (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3DBC__fzgx_offset_0, (u32)lbl_3_data_3EBC__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0,
    (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3ED4__fzgx_offset_0, (u32)lbl_3_data_3DB0__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3EF0__fzgx_offset_0,
    (u32)lbl_3_data_3DB0__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3F08__fzgx_offset_0, (u32)lbl_3_data_3DB0__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0,
    (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3F24__fzgx_offset_0, (u32)lbl_3_data_3DB0__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0,
    (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3F58__fzgx_offset_0, (u32)lbl_3_data_3DB0__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3F84__fzgx_offset_0,
    (u32)lbl_3_data_3FAC__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3FBC__fzgx_offset_0, (u32)lbl_3_data_3FCC__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0,
    (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3FDC__fzgx_offset_0, (u32)lbl_3_data_3FEC__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0,
    (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3FFC__fzgx_offset_0, (u32)lbl_3_data_4010__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_4024__fzgx_offset_0,
    (u32)lbl_3_data_4030__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_403C__fzgx_offset_0, (u32)lbl_3_data_4050__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0,
    (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_407C__fzgx_offset_0, (u32)lbl_3_data_409C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0,
    (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_40C0__fzgx_offset_0, (u32)lbl_3_data_40DC__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_4100__fzgx_offset_0,
    (u32)lbl_3_data_4130__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_4154__fzgx_offset_0, (u32)lbl_3_data_418C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0,
    (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_41A8__fzgx_offset_0, (u32)lbl_3_data_41D8__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0,
    (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_41E0__fzgx_offset_0, (u32)lbl_3_data_41EC__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_41F4__fzgx_offset_0,
    (u32)lbl_3_data_41FC__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_4208__fzgx_offset_0, (u32)lbl_3_data_4218__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0,
    (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_4228__fzgx_offset_0, (u32)lbl_3_data_423C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0,
    (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_424C__fzgx_offset_0, (u32)lbl_3_data_4260__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_4268__fzgx_offset_0,
    (u32)lbl_3_data_4270__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_4278__fzgx_offset_0, (u32)lbl_3_data_4284__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0,
    (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_428C__fzgx_offset_0, (u32)lbl_3_data_429C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0,
    (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_42A4__fzgx_offset_0, (u32)lbl_3_data_42B0__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_42A4__fzgx_offset_0,
    (u32)lbl_3_data_42B8__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_42C0__fzgx_offset_0, (u32)lbl_3_data_42CC__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0,
    (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_42D4__fzgx_offset_0, (u32)lbl_3_data_42DC__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0,
    (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_42E8__fzgx_offset_0, (u32)lbl_3_data_42F0__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_42F8__fzgx_offset_0,
    (u32)lbl_3_data_4304__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_4304__fzgx_offset_0, (u32)lbl_3_data_4308__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0,
    (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_4308__fzgx_offset_0, (u32)lbl_3_data_430C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0,
    (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_430C__fzgx_offset_0, (u32)lbl_3_data_4310__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_4320__fzgx_offset_0,
    (u32)lbl_3_data_4340__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_4350__fzgx_offset_0, (u32)lbl_3_data_436C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0,
    (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_4378__fzgx_offset_0, (u32)lbl_3_data_4394__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0,
    (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_43A0__fzgx_offset_0, (u32)lbl_3_data_43BC__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_43E4__fzgx_offset_0,
    (u32)lbl_3_data_4408__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_4440__fzgx_offset_0, (u32)lbl_3_data_4470__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0,
    (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_4488__fzgx_offset_0, (u32)lbl_3_data_44A8__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0,
    (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_44C8__fzgx_offset_0, (u32)lbl_3_data_44EC__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_44F4__fzgx_offset_0,
    (u32)lbl_3_data_4500__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_4510__fzgx_offset_0, (u32)lbl_3_data_4524__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0,
    (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_4530__fzgx_offset_0, (u32)lbl_3_data_4540__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0,
    (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_4564__fzgx_offset_0, (u32)lbl_3_data_4590__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_45A4__fzgx_offset_0,
    (u32)lbl_3_data_45C0__fzgx_offset_0, (u32)lbl_3_data_45C0__fzgx_offset_0, (u32)lbl_3_data_45D0__fzgx_offset_0, (u32)lbl_3_data_45D0__fzgx_offset_0, (u32)lbl_3_data_45D0__fzgx_offset_0, (u32)lbl_3_data_45DC__fzgx_offset_0, (u32)lbl_3_data_45F0__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0,
    (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_460C__fzgx_offset_0, (u32)lbl_3_data_4630__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0,
    (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_463C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0, (u32)lbl_3_data_3D5C__fzgx_offset_0,
    0x25730A00, 0x57656967, 0x68742025, 0x34646B67, 0xA000000
};
static u32 fzgx_pool_data_lbl_3_data_4B84[1] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0x25730000
};
static u32 fzgx_pool_data_lbl_3_data_3D50_E38[2] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0x28257329, 0x0
};
#define fzgx_pool_data_lbl_3_data_3D50_E40 "%4dkg"
#pragma section code_type ".fzgxpool"
static void fzgx_data_layout_lbl_3_data_3D50(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: keeps the retail .data objects in retail order */
    s = *(u8 *)fzgx_pool_data_lbl_3_data_3D50;
    s = *(u8 *)fzgx_pool_data_lbl_3_data_4B84;
    s = *(u8 *)fzgx_pool_data_lbl_3_data_3D50_E38;
    s = *(u8 *)fzgx_pool_data_lbl_3_data_3D50_E40;
}
#pragma section code_type ".text"

void fn_3_21300(s16 arg0, s16 arg1, s16 arg2) {
    s16 v40;
    s32 v59;
    s32 v60;
    s16 number;
    s16 v0;
    s32 id;
    s16 kind;
    s16 amount;
    s16 value;
    s16 flag;
    f32 v5;
    u16 t0;
    f32 v38;
    s32 v42;
    s32 v41;
    s32 v53;
    s32 v54;
    s32 v55;
    s32 v56;
    s32 v57;
    s32 v58;
    struct fn_3_21300_Copy88 loc_60;
    char loc_20[64];
    u32 loc_1C;
    u32 loc_18;
    u32 loc_14;
    u32 loc_10;
    u32 loc_C;
    s16 loc_A;
    s16 loc_8;
    s16 tens;
    s16 units;
    f32 rowY;
    f32 pulse;
    s32 clamped;
    s32 xpos0;
    s32 xpos1;
    s32 xpos2;
    s32 xpos3;
    s32 xpos4;
    s32 xpos5;
    s32 xpos6;
    s32 xpos7;
    s32 xpos8;
    s16 flag2;
    Obj_3_bss_F0 *p_lbl_3_bss_F0;

    p_lbl_3_bss_F0 = &lbl_3_bss_F0;
    v0 = p_lbl_3_bss_F0->unk_A;
    
    t0 = fn_1_A5DB0();
    v5 = t0 / 480.0f;
    lbl_3_bss_A2460.unk_0 = 30;
    lbl_3_bss_A2460.unk_2 = (266.0f * v5);
    lbl_3_bss_A2460.unk_4 = 640;
    lbl_3_bss_A2460.unk_6 = (120.0f * v5);
    fn_3_7A08(&loc_A, &loc_8, 6);
    RESET();
    loc_60.a[0] = 0xA321;
    PF(4) = arg0;
    PF(8) = arg1;
    PF(12) = arg2;
    loc_60.a[12] = 10;
    fn_1_50190(&loc_60, 547.0f, 173.0f, 7.0f, 7.0f, 23.0f, 7.0f);
    if (loc_A > 0) {
        RESET();
        loc_60.a[0] = 0xA317;
        PF(4) = 223.0f;
        PF(8) = 257.0f;
        PF(12) = 10.0f;
        loc_60.a[12] = 10;
        loc_60.a[14] = fn_3_21300_color328[0];
        if ((lbl_3_bss_F0.unk_24 & 0x80000000) && (lbl_3_bss_F0.unk_24 & 0x08000000)) {
            s16 dir = lbl_3_bss_F0.unk_2C;
            if (dir < 0) {
                pulse = lbl_8006D188((s32)(182.04444885253906f * (180.0f * ((f32)lbl_3_bss_F0.unk_2A / dir))));
                PF(16) *= 1.0f + 0.5f * pulse;
                PF(20) *= 1.0f + 0.5f * pulse;
                PF(44) = 1.0f - 0.5f * pulse;
            }
        }
        DRAW();
    }
    if (loc_8 < lbl_3_bss_7EBA0 - 1) {
        RESET();
        loc_60.a[0] = 0xA317;
        PF(4) = 223.0f;
        PF(8) = 395.0f;
        PF(12) = 10.0f;
        loc_60.a[12] = 0x10000A;
        loc_60.a[14] = fn_3_21300_color32C[0];
        if ((lbl_3_bss_F0.unk_24 & 0x80000000) && (lbl_3_bss_F0.unk_24 & 0x08000000)) {
            s16 dir = lbl_3_bss_F0.unk_2C;
            if (dir > 0) {
                pulse = lbl_8006D188((s32)(182.04444885253906f * (180.0f * ((f32)lbl_3_bss_F0.unk_2A / dir))));
                PF(16) *= 1.0f + 0.5f * pulse;
                PF(20) *= 1.0f + 0.5f * pulse;
                PF(44) = 1.0f - 0.5f * pulse;
            }
        }
        DRAW();
    }
    v38 = 20.0f * (f32)*(s16 *)&lbl_3_bss_20.pad_2E[0x96];
    STATE();
#define v40 arg0
#define v41 arg1
#define v42 (v41 - 82)
    fn_1_496FC((v40 - 137), v42);
    fn_1_4954C(10.0f);
    fn_1_49748(1.0f);
    loc_1C = fn_3_21300_color330[0];
    fn_1_49514(&loc_1C);
    fn_1_4AE0C((const char *)fn_3_2B750(22, v0));
    STATE();
    fn_1_496FC((v40 + 41), v42);
    fn_1_4954C(10.0f);
    fn_1_49748(1.0f);
    loc_18 = fn_3_21300_color334[0];
    fn_1_49514(&loc_18);
    fn_1_4AE0C((const char *)fn_3_2B750(32, v0));
    STATE();
    switch (lbl_3_bss_F0.unk_A) {
    default:
    case 5:
        fn_1_496FC((v40 + 98), v42);
        break;
    case 0:
        fn_1_496FC((v40 + 92), v42);
        break;
    }
    fn_1_4954C(10.0f);
    fn_1_49748(1.0f);
    loc_14 = fn_3_21300_color338[0];
    fn_1_49514(&loc_14);
    fn_1_4AE0C((const char *)(((u8 *)fzgx_pool_data_lbl_3_data_4B84)), fn_3_2B750(33, v0));
    {
        struct fn_3_21300_Entry *entry = (struct fn_3_21300_Entry *)&lbl_3_bss_7E6F0;
        entry += *(s16 *)&lbl_3_bss_20.pad_2E[0x94];
        switch (entry->unk_2) {
        case 0: fn_1_4AE0C((const char *)(((u8 *)fzgx_pool_data_lbl_3_data_3D50_E38)), fn_3_2B750(26, 0)); break;
        case 1: fn_1_4AE0C((const char *)(((u8 *)fzgx_pool_data_lbl_3_data_3D50_E38)), fn_3_2B750(28, 0)); break;
        case 2: fn_1_4AE0C((const char *)(((u8 *)fzgx_pool_data_lbl_3_data_3D50_E38)), fn_3_2B750(30, 0)); break;
        }
    }
    STATE();
    switch (p_lbl_3_bss_F0->unk_A) {
    default:
    case 5:
        fn_1_496FC((v40 + 207), v42);
        break;
    case 0:
        fn_1_496FC((v40 + 227), v42);
        break;
    }
    fn_1_4954C(10.0f);
    fn_1_49748(1.0f);
    loc_10 = fn_3_21300_color33C[0];
    fn_1_49514(&loc_10);
    fn_1_4AE0C((const char *)fn_3_2B750(34, v0));
    xpos0 = v40 - 271;
    xpos1 = v40 - 269;
    xpos2 = v40 - 153;
    v53 = v41 - 51;
    v54 = v41 - 45;
    xpos3 = v40 + 19;
    v55 = v41 - 40;
    v56 = v41 - 47;
    xpos4 = v40 + 105;
    v57 = v41 - 39;
    v58 = v41 - 48;
    xpos5 = v40 + 233;
#define v59 (v40 - 202)
    xpos6 = v40 + 204;
    xpos7 = v40 + 236;
    xpos8 = v40 + 248;
    for (v60 = 0; (s16)v60 < lbl_3_bss_7EBA0; v60++) {
        number = ((struct fn_3_21300_Entry *)&lbl_3_bss_7E6F0)[v60].unk_4;
        id = ((struct fn_3_21300_Entry *)&lbl_3_bss_7E6F0)[v60].unk_0;
        kind = ((struct fn_3_21300_Entry *)&lbl_3_bss_7E6F0)[v60].unk_2;
        amount = ((struct fn_3_21300_Entry *)&lbl_3_bss_7E6F0)[v60].unk_8;
        value = ((struct fn_3_21300_Entry *)&lbl_3_bss_7E6F0)[v60].unk_A;
        flag = fn_1_F8158(id);
        flag2 = fn_1_F809C(id);
        if ((s16)v60 >= loc_A - 2 && (s16)v60 <= loc_8 + 2) {
            if ((s16)v60 == *(s16 *)&lbl_3_bss_20.pad_2E[0x94]) {
                RESET();
                loc_60.a[0] = 0xA31E;
                PF(4) = xpos0;
                PF(8) = v38 + (v53 + v60 * 20);
                PF(12) = 12.0f;
                PF(16) *= 67.75f;
                PF(20) *= 2.5f;
                PC(56) = (40.0f + (40.0f * lbl_8006D188((s32)(16384.0f + ((65536.0f * (lbl_801A66A8 % 60)) / 60.0f)))));
                PC(57) = (80.0f + (80.0f * lbl_8006D188((s32)(16384.0f + ((65536.0f * (lbl_801A66A8 % 60)) / 60.0f)))));
                PC(58) = (80.0f + (80.0f * lbl_8006D188((s32)(16384.0f + ((65536.0f * (lbl_801A66A8 % 60)) / 60.0f)))));
                PF(44) = 0.35f + (0.15f * lbl_8006D188((s32)(16384.0f + ((65536.0f * (lbl_801A66A8 % 60)) / 60.0f))));
                DRAW();
            }
            if (flag != 0) {
                RESET();
                loc_60.a[0] = 0xA30B;
                PF(4) = xpos1;
                PF(8) = v38 + (v54 + v60 * 20);
                PF(12) = 10.0f;
                loc_60.a[12] = 0x04000000;
                CALLBACK();
                DRAW();
            }
            fn_1_49410();
            fn_1_495B0(0x80000000);
            fn_1_4965C(2);
            fn_1_495C8(9);
            fn_1_4955C(0.5f, 0.5f);
            fn_1_496FC(v59, rowY = v38 + (v55 + v60 * 20));
            TEXTSTATE();
            RESET();
            switch (kind) {
            case 0:
                loc_60.a[0] = 0xA316;
                fn_1_4AE0C((const char *)fn_3_2B750(26, v0));
                break;
            case 1:
                loc_60.a[0] = 0xA314;
                fn_1_4AE0C((const char *)fn_3_2B750(28, v0));
                break;
            case 2:
                loc_60.a[0] = 0xA313;
                fn_1_4AE0C((const char *)fn_3_2B750(30, v0));
                break;
            }
            PF(4) = v59;
            PF(8) = rowY;
            PF(12) = 11.0f;
            loc_60.a[12] = 0x0400000A;
            CALLBACK();
            fn_1_50164(80.0f, 16.0f, 6.0f, 6.0f, &loc_60);
            STATE();
            fn_1_496FC(xpos2, rowY = v38 + (v56 + v60 * 20));
            TEXTSTATE();
            fn_1_4AE0C((const char *)(((u8 *)fzgx_pool_data_lbl_3_data_4B84)), fn_1_14EA74(id, loc_20, v0));
            STATE();
            fn_1_496FC(xpos3, rowY);
            TEXTSTATE();
            {
                const char *format = "%4dkg";
                fn_1_4AE0C(format, number);
            }
            STATE();
            fn_1_496FC(xpos4, rowY);
            TEXTSTATE();
            loc_C = fn_3_21300_color340[0];
            fn_1_49514(&loc_C);
            fn_1_4AE0C((const char *)(((u8 *)fzgx_pool_data_lbl_3_data_4B84)), fn_1_14EE00(amount, loc_20, v0));
            if (flag2 != 0) {
                RESET();
                loc_60.a[0] = 0xA30F;
                PF(4) = xpos5;
                PF(8) = v38 + (v57 + v60 * 20);
                PF(12) = 10.0f;
                loc_60.a[12] = 0x0400000A;
                CALLBACK();
                DRAW();
            } else {
                RESET();
                loc_60.a[0] = 0xA302;
                PF(4) = xpos6;
                rowY = v38 + (v58 + v60 * 20);
                PF(8) = rowY;
                PF(12) = 10.0f;
                loc_60.a[12] = 0x04000000;
                CALLBACK();
                PF(20) = 0.8f;
                PF(16) = 0.8f;
                DRAW();
                clamped = value < 0 ? 0 : (value > 99 ? 99 : value);
                value = clamped;
                tens = ((value / 10) % 10);
                RESET();
                loc_60.a[0] = 0xA31F;
                PF(4) = xpos7;
                PF(8) = rowY;
                PF(12) = 10.0f;
                loc_60.a[12] = 0x04000000;
                CALLBACK();
                fn_1_51564(0, 0, 12, 16, 10, 9);
                fn_1_5158C((FontDrawPacket *)&loc_60, loc_60.a[0], (tens % 10), (tens / 10));
                DRAW();
                RESET();
                loc_60.a[0] = 0xA31F;
                PF(4) = xpos8;
                PF(8) = rowY;
                PF(12) = 10.0f;
                loc_60.a[12] = 0x04000000;
                CALLBACK();
                fn_1_51564(0, 0, 12, 16, 10, 9);
                units = (value % 10);
                fn_1_5158C((FontDrawPacket *)&loc_60, loc_60.a[0], (units % 10), (units / 10));
                DRAW();
            }
        }
    }
}
/* fzgx:end fn_3_21300 */

/* fzgx:begin fn_3_225F8 noprologue */
#include "types.h"
#include "rel/customize/globals.h"
#include "rel/customize/toolkit.h"


extern u32 lbl_801A6410;
extern void fn_1_46B4(u32, u32, u8 *, int);
extern const f32 lbl_3_rodata_740;
extern void fn_3_1ABD8(void *arg0, s16 x1, s16 y1, s16 x2, s16 y2, u32 *value);
extern void fn_3_1B130(void *, s16, s16, u32 *);
extern void fn_3_149AC(void);
extern void fn_3_1BA20(void *target, s16 x, s16 y, s16 z, s16 w, s32 *value);
extern void fn_3_1BF08(void *, s16, s16, s16, s16, u32 *);
extern u8 lbl_3_bss_A2458[8];
extern void fn_3_BD98(void);
extern void fn_3_BEF0(void);
extern void fn_3_BE88(void);
extern void fn_3_156A8(void);
extern void fn_80074188(s16, s16, s16, s16);
extern void fn_1_5233C(void *, void *);
extern struct fn_3_1A1D8_lbl_1_bss_9F8 lbl_1_bss_9F8;
extern u8 lbl_1_bss_38460[0x54];
extern u8 lbl_1_bss_7F0C0[];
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
extern void fn_3_15240(void *, s32, s16, u16, s32, s16);
extern s32 lbl_1_data_416B8[][3];
extern char *fn_1_7F49C(s16, s16, char *);
extern void fn_3_240A4(void);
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
extern u32 fn_1_F8DC4(s16, s16, void *);
extern char *fn_1_F8E30(s16, s16, char *);
extern s16 lbl_1_bss_962;
extern u32 strlen(const char *);
extern f32 fn_1_4B040(const char *);
extern s16 lbl_3_bss_20844;

#include "font.h"

extern u32 lbl_801A6410;
extern void fn_1_46B4(u32, u32, u8 *, int);
extern const f32 lbl_3_rodata_740;
extern void fn_3_1ABD8(void *arg0, s16 x1, s16 y1, s16 x2, s16 y2, u32 *value);
extern void fn_3_1B130(void *, s16, s16, u32 *);
extern void fn_3_149AC(void);
extern void fn_3_1BA20(void *target, s16 x, s16 y, s16 z, s16 w, s32 *value);
extern void fn_3_1BF08(void *, s16, s16, s16, s16, u32 *);
extern u8 lbl_3_bss_A2458[8];
extern void fn_3_BD98(void);
extern void fn_3_BEF0(void);
extern void fn_3_BE88(void);
extern void fn_3_156A8(void);
extern void fn_80074188(s16, s16, s16, s16);
extern void fn_1_5233C(void *, void *);
extern struct fn_3_1A1D8_lbl_1_bss_9F8 lbl_1_bss_9F8;

extern u32 lbl_801A6410;
extern void fn_1_46B4(u32, u32, u8 *, int);
extern const f32 lbl_3_rodata_740;
extern void fn_3_1ABD8(void *arg0, s16 x1, s16 y1, s16 x2, s16 y2, u32 *value);
extern void fn_3_1B130(void *, s16, s16, u32 *);
extern void fn_3_149AC(void);
extern void fn_3_1BA20(void *target, s16 x, s16 y, s16 z, s16 w, s32 *value);
extern void fn_3_1BF08(void *, s16, s16, s16, s16, u32 *);

extern void fn_3_BD98(void);
extern void fn_3_BEF0(void);
extern void fn_3_BE88(void);
extern void fn_3_156A8(void);
extern void fn_80074188(s16, s16, s16, s16);
extern void fn_1_5233C(void *, void *);

struct fn_3_225F8_Copy88 { u32 a[22]; };
struct fn_3_225F8_lbl_3_rodata_768 {
    u8 pad_0[0x28]; f32 unk_28;
    u8 pad_2C[0x20]; f32 unk_4C;
    u8 pad_50[0x24]; f32 unk_74; f32 unk_78;
    u8 pad_7C[0x10]; f32 unk_8C;
    u8 pad_90[0x8]; f64 unk_98;
    u8 pad_A0[0xD0]; f32 unk_170;
    u8 pad_174[0x14]; f32 unk_188; f32 unk_18C;
    u8 pad_190[0x8]; f32 unk_198;
    u8 pad_19C[0x10]; f32 unk_1AC; f32 unk_1B0; f32 unk_1B4;
    f32 unk_1B8; f32 unk_1BC;
    u8 pad_1C0[0x38]; f64 unk_1F8;
    u8 pad_200[0x28]; f32 unk_228; f32 unk_22C;
    u8 pad_230[0x11C]; f32 unk_34C;
    u8 pad_350[0x4]; f32 unk_354; f32 unk_358;
    u8 pad_35C[0x4]; f32 unk_360; f32 unk_364; f32 unk_368;
    f32 unk_36C; f32 unk_370; f32 unk_374; f32 unk_378; f32 unk_37C;
    u32 unk_380; u32 unk_384; u32 unk_388; u32 unk_38C;
    f32 unk_390; f32 unk_394; f32 unk_398;
};

extern f32 lbl_8006D188(u32);
extern int fn_1_4F734(FontDrawPacket *);
extern u16 fn_1_A5DB0(void);
extern u32 fn_3_2B750(s16, s16);
extern u32 lbl_1_rodata_26F8;

extern void fn_1_49410(void);
extern void fn_1_49514(u32 *);
extern void fn_1_4954C(f32);
extern void fn_1_4955C(f32, f32);
extern void fn_1_495B0(u32);
extern void fn_1_4965C(u8);
extern void fn_1_496FC(f32, f32);
extern void fn_1_49748(f32);
extern void fn_1_4AE0C(const char *, ...);
extern void fn_1_50190(void *, f32, f32, f32, f32, f32, f32);
extern void fn_3_7A08(s16 *, s16 *, int);
extern void fn_1_495C8(u8);
extern void fn_1_49738(void *);
extern void fn_1_50164(f32, f32, f32, f32, void *);
extern void fn_1_51564(u16, u16, u16, u16, u16, u16);
extern void fn_1_5158C(FontDrawPacket *, u32, s16, s16);
extern void fn_3_2406C(void);
extern void fn_3_240DC(void *, void *);

#define PF(off) (*(f32 *)((u8 *)&loc_54 + (off)))
#define PB(off) (*((u8 *)&loc_54 + (off)))
#define PP(off) (*(void **)((u8 *)&loc_54 + (off)))
#define RESET_PACKET() (loc_54 = *(struct fn_3_225F8_Copy88 *)&lbl_1_rodata_26F8)
#define R p_lbl_3_rodata_768
const u32 fzgx_pool_fn_3_225F8_pad0[10] = { 0x3F333333, 0xFFFFFF00, 0xFFFF0000, 0xFF000000, 0x0000FF00, 0xFFF200FF, 0xFFFF0000, 0x3EEAAAAB, 0x438E0000, 0x43A48000 };
#pragma section code_type ".fzgxpool"
f32 fzgx_fn_3_225F8_prime28(void) { return 100.0f; }
#pragma section code_type ".text"
const u32 fzgx_pool_fn_3_225F8_pad2C[8] = { 0x3F6AAAAB, 0x43B40000, 0x3F0AAAAB, 0x43DC8000, 0x43A60000, 0x43AC8000, 0x43B30000, 0x3EF99999 };
#pragma section code_type ".fzgxpool"
f32 fzgx_fn_3_225F8_prime4C(void) { return 395.0f; }
#pragma section code_type ".text"
const u32 fzgx_pool_fn_3_225F8_pad50[9] = { 0x43A58000, 0x43B38000, 0x43A00000, 0x43B50000, 0x43480000, 0x43A18000, 0x43BE8000, 0x41500000, 0x3C008081 };
#pragma section code_type ".fzgxpool"
f32 fzgx_fn_3_225F8_prime74(void) { return 6.0f; }
#pragma section code_type ".text"
#pragma section code_type ".fzgxpool"
f32 fzgx_fn_3_225F8_prime78(void) { return 7.0f; }
#pragma section code_type ".text"
const u32 fzgx_pool_fn_3_225F8_pad7C[4] = { 0x3E189899, 0x3E048485, 0x43040000, 0x43160000 };
#pragma section code_type ".fzgxpool"
f32 fzgx_fn_3_225F8_prime8C(void) { return 0.8f; }
#pragma section code_type ".text"
const u32 fzgx_pool_fn_3_225F8_pad90[2] = { 0x3E99999A, 0x00000000 };
#pragma section code_type ".fzgxpool"
f64 fzgx_fn_3_225F8_prime98(void) { return 4503601774854144.0; }
#pragma section code_type ".text"
const u32 fzgx_pool_fn_3_225F8_padA0[52] = { 0x00004A00, 0x00005400, 0x00003800, 0x00003E00, 0x00003700, 0x00005500, 0x00003000, 0x00003500, 0x00003A00, 0x00004000, 0x00004400, 0x00005000, 0x00003300, 0x00002E00, 0x00003100, 0x00004F00, 0x00003900, 0x00003D00, 0x00004C00, 0x00003F00, 0x00004800, 0x00005200, 0x00004500, 0x00005300, 0x00003C00, 0x00005600, 0x00004300, 0x00004200, 0x00003200, 0x00002F00, 0x00003400, 0x00003600, 0x00004D00, 0x00004600, 0x00004100, 0x00005100, 0x00004E00, 0x00004700, 0x00003B00, 0x00004B00, 0x00004900, 0xFFF200FF, 0xFFFF0000, 0x43BE0000, 0x43A70000, 0x3ED00000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000 };
#pragma section code_type ".fzgxpool"
f32 fzgx_fn_3_225F8_prime170(void) { return 480.0f; }
#pragma section code_type ".text"
const u32 fzgx_pool_fn_3_225F8_pad174[5] = { 0x44200000, 0x42780000, 0x3FABABAC, 0x41000000, 0x3E000000 };
#pragma section code_type ".fzgxpool"
f32 fzgx_fn_3_225F8_prime188(void) { return 1.0f; }
#pragma section code_type ".text"
#pragma section code_type ".fzgxpool"
f32 fzgx_fn_3_225F8_prime18C(void) { return 0.5f; }
#pragma section code_type ".text"
const u32 fzgx_pool_fn_3_225F8_pad190[2] = { 0x43570000, 0x40400000 };
#pragma section code_type ".fzgxpool"
f32 fzgx_fn_3_225F8_prime198(void) { return 180.0f; }
#pragma section code_type ".text"
const u32 fzgx_pool_fn_3_225F8_pad19C[4] = { 0x42B40000, 0x43700000, 0x42300000, 0x42B3CCCD };
#pragma section code_type ".fzgxpool"
f32 fzgx_fn_3_225F8_prime1AC(void) { return 40.0f; }
#pragma section code_type ".text"
#pragma section code_type ".fzgxpool"
f32 fzgx_fn_3_225F8_prime1B0(void) { return 16384.0f; }
#pragma section code_type ".text"
#pragma section code_type ".fzgxpool"
f32 fzgx_fn_3_225F8_prime1B4(void) { return 65536.0f; }
#pragma section code_type ".text"
#pragma section code_type ".fzgxpool"
f32 fzgx_fn_3_225F8_prime1B8(void) { return 60.0f; }
#pragma section code_type ".text"
#pragma section code_type ".fzgxpool"
f32 fzgx_fn_3_225F8_prime1BC(void) { return 80.0f; }
#pragma section code_type ".text"
const u32 fzgx_pool_fn_3_225F8_pad1C0[14] = { 0x43E60000, 0x3F2AAAAB, 0x3F1B9B9C, 0xC0400000, 0x00000000, 0x3F1E9E9F, 0x3F018182, 0x43580000, 0x3E4CCCCD, 0x430C0000, 0x437A0000, 0x43C80000, 0x44098000, 0x3EEEEEEF };  /* fzgx-allow: A1 retail pool bytes */
#pragma section code_type ".fzgxpool"
f64 fzgx_fn_3_225F8_prime1F8(void) { return 4503599627370496.0; }
#pragma section code_type ".text"
const u32 fzgx_pool_fn_3_225F8_pad200[10] = { 0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0xBF000000 };  /* fzgx-allow: A1 retail pool bytes */
#pragma section code_type ".fzgxpool"
f32 fzgx_fn_3_225F8_prime228(void) { return 182.04444885253906f; }
#pragma section code_type ".text"
#pragma section code_type ".fzgxpool"
f32 fzgx_fn_3_225F8_prime22C(void) { return 10.0f; }
#pragma section code_type ".text"
const u32 fzgx_pool_fn_3_225F8_pad230[71] = { 0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000, 0x40700000, 0x40600000, 0x3D4CCCCD, 0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000, 0x3E800000, 0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000, 0x40612121, 0x410CB4B5, 0x4128D8D9, 0x439D8000, 0x40000000, 0x3FA66666, 0x3F19999A, 0x3F20A0A1, 0x3F40C0C1, 0x40666666, 0x41100000, 0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000003, 0x00020001, 0x00000001, 0x00020003, 0x00000000, 0x40A00000, 0xC1700000, 0x00000000, 0x00000000, 0x00000000, 0x40A6C6C7, 0x00000000, 0x00000000, 0xBE58D8D9, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00FFFF00, 0x00FFFF00, 0x00FF0000, 0x00FF0000, 0x00FF0000, 0x00FF0000, 0xFFFF0000, 0x43850000, 0x42F00000 };  /* fzgx-allow: A1 retail pool bytes */
#pragma section code_type ".fzgxpool"
f32 fzgx_fn_3_225F8_prime34C(void) { return 547.0f; }
#pragma section code_type ".text"
const u32 fzgx_pool_fn_3_225F8_pad350[1] = { 0x432D0000 };
#pragma section code_type ".fzgxpool"
f32 fzgx_fn_3_225F8_prime354(void) { return 23.0f; }
#pragma section code_type ".text"
#pragma section code_type ".fzgxpool"
f32 fzgx_fn_3_225F8_prime358(void) { return 223.0f; }
#pragma section code_type ".text"
const u32 fzgx_pool_fn_3_225F8_pad35C[1] = { 0x43808000 };
#pragma section code_type ".fzgxpool"
f32 fzgx_fn_3_225F8_prime360(void) { return 20.0f; }
#pragma section code_type ".text"
#pragma section code_type ".fzgxpool"
f32 fzgx_fn_3_225F8_prime364(void) { return 12.0f; }
#pragma section code_type ".text"
#pragma section code_type ".fzgxpool"
f32 fzgx_fn_3_225F8_prime368(void) { return 67.75f; }
#pragma section code_type ".text"
#pragma section code_type ".fzgxpool"
f32 fzgx_fn_3_225F8_prime36C(void) { return 2.5f; }
#pragma section code_type ".text"
#pragma section code_type ".fzgxpool"
f32 fzgx_fn_3_225F8_prime370(void) { return 0.35f; }
#pragma section code_type ".text"
#pragma section code_type ".fzgxpool"
f32 fzgx_fn_3_225F8_prime374(void) { return 0.15f; }
#pragma section code_type ".text"
#pragma section code_type ".fzgxpool"
f32 fzgx_fn_3_225F8_prime378(void) { return 11.0f; }
#pragma section code_type ".text"
#pragma section code_type ".fzgxpool"
f32 fzgx_fn_3_225F8_prime37C(void) { return 16.0f; }
#pragma section code_type ".text"
const u32 lbl_3_rodata_990__fzgx_offset_158[1] = { 0x00FFFF00 };
const u32 lbl_3_rodata_990__fzgx_offset_15C[1] = { 0x00FFFF00 };
const u32 lbl_3_rodata_990__fzgx_offset_160[1] = { 0x00FF0000 };
const u32 lbl_3_rodata_990__fzgx_offset_164[1] = { 0x00FF0000 };
#pragma section code_type ".fzgxpool"
f32 fzgx_fn_3_225F8_prime390(void) { return 286.0f; }
#pragma section code_type ".text"
#pragma section code_type ".fzgxpool"
f32 fzgx_fn_3_225F8_prime394(void) { return 153.0f; }
#pragma section code_type ".text"
#pragma section code_type ".fzgxpool"
f32 fzgx_fn_3_225F8_prime398(void) { return 277.0f; }
#pragma section code_type ".text"
#pragma opt_common_subs off
void fn_3_225F8(s32 arg0, s32 arg1, s32 arg2) {
    struct fn_3_225F8_lbl_3_rodata_768 *p_lbl_3_rodata_768;
    u8 *p_lbl_3_bss_7E084;
    f32 v1; f32 v2; f32 v3; f32 v4; f32 v5;
    s32 v6; f64 v7; u32 v8;
    f32 v9; f32 v10; f32 v11;
    u32 v12; u32 v13; s16 v14; f64 v15;
    f32 v16; f32 v17; f32 v18; f32 v19; f32 v20; f32 v21; f32 v22; f32 v23;
    u32 v24; u32 v25; s16 v26; f64 v27;
    f32 v28; f32 v29; f32 v30; f32 v31; f32 v32; f32 v33; f32 v34; f32 v35;
    f64 v36; f32 v37; f32 v38; f32 v39;
    s16 v40; s16 v41;
    s32 v42; s32 v43; f64 v44; f32 v45; s32 v46; f64 v47;
    s32 v48; s32 v49; s32 v50; s32 v51; s32 v52; s32 v53; s32 v54;
    s32 v55; s16 v0; u32 v56; u32 v57; u32 v58; u32 v59; u32 v60; u32 v61;
    struct fn_3_225F8_Copy88 loc_54;
    char loc_14[64];
    u32 loc_10;
    u32 loc_C;
    s16 loc_A;
    s16 loc_8;
    u16 t0;
    f32 t3;
    f32 t5;
    u32 t15;
    u32 t25;
    s16 id;
    s16 category;
    s16 count;
    s16 available;
    s16 owned;
    f32 textY;
    s16 number;
    s16 digit;
    s16 digit2;
    s32 xHighlight;
    s32 xAvailable;
    s32 xOwned;
    s32 xTens;
    s32 xOnes;

    v0 = lbl_3_bss_F0.unk_A;
    p_lbl_3_rodata_768 = (struct fn_3_225F8_lbl_3_rodata_768 *)&lbl_3_rodata_768;
    t0 = fn_1_A5DB0();
    v1 = (u32)(t0 & 0xFFFF);
    v2 = 480.0f;
    v3 = 100.0f;
    v4 = 286.0f;
    v5 = (v1 / v2);
    lbl_3_bss_A2460.unk_0 = 30;
    lbl_3_bss_A2460.unk_4 = 640;
    lbl_3_bss_A2460.unk_2 = v4 * v5;
    lbl_3_bss_A2460.unk_6 = v3 * v5;
    fn_3_7A08(&loc_A, &loc_8, 5);
    RESET_PACKET();
    v7 = 4503601774854144.0;
    v8 = (0x10000 - 23775);
    v9 = 7.0f;
    v11 = (s16)arg1;
    v10 = (s16)arg0;
    loc_54.a[0] = v8;
    PF(4) = v10;
    PF(8) = v11;
    PF(12) = (s16)arg2;
    loc_54.a[12] = 10;
    fn_1_50190(&loc_54, 547.0f, 153.0f, v9, v9, 23.0f, v9);
    if (loc_A > 0) {
        RESET_PACKET();
        v13 = (0x10000 - 23785);
        loc_54.a[0] = v13;
        PF(4) = 223.0f;
        PF(8) = 277.0f;
        PF(12) = 10.0f;
        loc_54.a[12] = 10;
        loc_54.a[14] = lbl_3_rodata_990__fzgx_offset_158[0];
        v12 = lbl_3_bss_F0.unk_24;
        if ((v12 & ~0x7FFFFFFF) != 0 && (v12 & 0x8000000) != 0) {
            v14 = lbl_3_bss_F0.unk_2C;
            if (v14 < 0) {
                v15 = 4503601774854144.0;
                v16 = 180.0f;
                v17 = lbl_3_bss_F0.unk_2A;
                v18 = 182.04444885253906f;
                t3 = lbl_8006D188((s32)(v18 * (v16 * (v17 / v14))));
                v19 = 1.0f;
                v22 = PF(16) * (v21 = (v19 + (0.5f * t3)));
                v23 = (PF(20) * v21);
                PF(44) = (v19 - (0.5f * t3));
                PF(16) = v22;
                PF(20) = v23;
            }
        }
        fn_1_4F734((FontDrawPacket *)&loc_54);
    }
    if (loc_8 < (lbl_3_bss_7E23C - 1)) {
        RESET_PACKET();
        v25 = (0x10000 - 23785);
        loc_54.a[0] = v25;
        PF(4) = 223.0f;
        PF(8) = 395.0f;
        PF(12) = 10.0f;
        loc_54.a[12] = (0x100000 + 10);
        loc_54.a[14] = lbl_3_rodata_990__fzgx_offset_15C[0];
        v24 = lbl_3_bss_F0.unk_24;
        if ((v24 & ~0x7FFFFFFF) != 0 && (v24 & 0x8000000) != 0) {
            v26 = lbl_3_bss_F0.unk_2C;
            if (v26 > 0) {
                v27 = 4503601774854144.0;
                v28 = 180.0f;
                v29 = lbl_3_bss_F0.unk_2A;
                v30 = 182.04444885253906f;
                t5 = lbl_8006D188((s32)(v30 * (v28 * (v29 / v26))));
                v31 = 1.0f;
                v34 = PF(16) * (v33 = (v31 + (0.5f * t5)));
                v35 = (PF(20) * v33);
                PF(44) = (v31 - (0.5f * t5));
                PF(16) = v34;
                PF(20) = v35;
            }
        }
        fn_1_4F734((FontDrawPacket *)&loc_54);
    }
    v36 = 4503601774854144.0;
    v37 = 20.0f;
    v38 = (v37 * (s32)*(s16 *)((u8 *)&lbl_3_bss_20 + 0xC4));
    fn_1_49410();
    fn_1_495B0(0x80000000);
    fn_1_4965C(2);
    v39 = 0.5f;
    fn_1_4955C(v39, v39);
    v40 = arg0;
    v41 = arg1;
    v42 = (v40 - 153);
    v43 = (v41 - 72);
    v44 = 4503601774854144.0;
    fn_1_496FC(v42, v43);
    fn_1_4954C(10.0f);
    fn_1_49748(1.0f);
    loc_10 = lbl_3_rodata_990__fzgx_offset_160[0];
    fn_1_49514(&loc_10);
    t15 = fn_3_2B750(21, v0);
    fn_1_4AE0C((const char *)t15);
    fn_1_49410();
    fn_1_495B0(0x80000000);
    fn_1_4965C(2);
    v45 = 0.5f;
    fn_1_4955C(v45, v45);
    v46 = (v40 + 204);
    v47 = 4503601774854144.0;
    fn_1_496FC(v46, v43);
    fn_1_4954C(10.0f);
    fn_1_49748(1.0f);
    loc_C = lbl_3_rodata_990__fzgx_offset_164[0];
    fn_1_49514(&loc_C);
    t25 = fn_3_2B750(34, v0);
    fn_1_4AE0C((const char *)t25);
    v61 = (u32)&lbl_3_bss_20;
    v48 = (v41 - 40);
    p_lbl_3_bss_7E084 = (u8 *)&lbl_3_bss_7E084;
    xHighlight = v40 - 271;
    v49 = (v41 - 35);
    v50 = (v41 - 30);
    xAvailable = v40 - 269;
    v51 = (v41 - 37);
    v52 = (v41 - 29);
    xOwned = v40 + 233;
    v53 = (v41 - 38);
    v54 = (v40 - 202);
    xTens = v40 + 236;
    xOnes = v40 + 248;
#define xHighlight (v40 - 271)
#define xAvailable (v40 - 269)
#define xOwned (v40 + 233)
#define xTens (v40 + 236)
#define xOnes (v40 + 248)
    v55 = 0;
    for (; (s16)v55 < lbl_3_bss_7E23C; v55++) {
        id = *(s16 *)(p_lbl_3_bss_7E084 + v55 * 10);
        category = *(s16 *)(p_lbl_3_bss_7E084 + v55 * 10 + 2);
        count = *(s16 *)(p_lbl_3_bss_7E084 + v55 * 10 + 4);
        available = fn_1_F965C(id);
        owned = fn_1_F9028(id);
        if ((s16)v55 >= loc_A - 2 && (s16)v55 <= loc_8 + 2) {
            if ((s16)v55 == *(s16 *)(v61 + 0xC2)) {
                RESET_PACKET();
                loc_54.a[0] = 0xA31E;
                PF(4) = xHighlight;
                PF(8) = v38 + (v48 + v55 * 20);
                PF(12) = 12.0f;
                PF(16) *= 67.75f;
                PF(20) *= 2.5f;
                t3 = lbl_8006D188((s32)(16384.0f + (65536.0f * (lbl_801A66A8 % 60)) / 60.0f));
                v56 = lbl_801A66A8 % 60;
                PB(56) = 40.0f + (40.0f * t3);
                t3 = lbl_8006D188((s32)(16384.0f + (65536.0f * v56) / 60.0f));
                v56 = lbl_801A66A8 % 60;
                PB(57) = 80.0f + (80.0f * t3);
                t3 = lbl_8006D188((s32)(16384.0f + (65536.0f * v56) / 60.0f));
                v56 = lbl_801A66A8 % 60;
                PB(58) = 80.0f + (80.0f * t3);
                PF(44) = 0.35f + (0.15f * lbl_8006D188((s32)(16384.0f + (65536.0f * v56) / 60.0f)));
                PF(44) = 0.5f;
                fn_1_4F734((FontDrawPacket *)&loc_54);
            }
            if (available) {
                RESET_PACKET();
                loc_54.a[0] = 0xA30B;
                PF(4) = xAvailable;
                PF(8) = v38 + (v49 + v55 * 20);
                PF(12) = 10.0f;
                loc_54.a[12] = 0x04000000;
                PP(80) = fn_3_2406C;
                fn_1_4F734((FontDrawPacket *)&loc_54);
            }
            fn_1_49410();
            fn_1_495B0(0x80000000);
            fn_1_4965C(2);
            fn_1_495C8(9);
            fn_1_4955C(0.5f, 0.5f);
            fn_1_496FC((s32)v54, textY = v38 + (v50 + v55 * 20));
            fn_1_4954C(10.0f);
            fn_1_49738(fn_3_240DC);
            fn_1_49748(1.0f);
            RESET_PACKET();
            switch (category) {
                case 0: loc_54.a[0] = 0xA315; break;
                case 1: loc_54.a[0] = 0xA313; break;
                case 2: loc_54.a[0] = 0xA312; break;
                case 3: loc_54.a[0] = 0xA314; break;
            }
            fn_1_4AE0C((const char *)fn_1_F8DC4(category, v0, loc_14));
            PF(4) = (s32)v54;
            PF(8) = textY;
            PF(12) = 11.0f;
            loc_54.a[12] = 0x0400000A;
            PP(80) = fn_3_2406C;
            fn_1_50164(80.0f, 16.0f, 6.0f, 6.0f, &loc_54);
            fn_1_49410();
            fn_1_495B0(0x80000000);
            fn_1_4965C(2);
            fn_1_4955C(0.5f, 0.5f);
            fn_1_496FC(v42, v38 + (v51 + v55 * 20));
            fn_1_4954C(10.0f);
            fn_1_49738(fn_3_240DC);
            fn_1_49748(1.0f);
            fn_1_4AE0C(fn_1_F8E30(id, v0, loc_14));
            if (owned) {
                RESET_PACKET();
                loc_54.a[0] = 0xA30F;
                PF(4) = xOwned;
                PF(8) = v38 + (v52 + v55 * 20);
                PF(12) = 10.0f;
                loc_54.a[12] = 0x0400000A;
                PP(80) = fn_3_2406C;
                fn_1_4F734((FontDrawPacket *)&loc_54);
            } else {
                RESET_PACKET();
                loc_54.a[0] = 0xA302;
                PF(4) = v46;
                textY = v38 + (v53 + v55 * 20);
                PF(8) = textY;
                PF(12) = 10.0f;
                loc_54.a[12] = 0x04000000;
                PP(80) = fn_3_2406C;
                PF(20) = 0.8f;
                PF(16) = 0.8f;
                fn_1_4F734((FontDrawPacket *)&loc_54);
                number = count < 0 ? 0 : count > 99 ? 99 : count;
                digit = number / 10 % 10;
                RESET_PACKET();
                loc_54.a[0] = 0xA31F;
                PF(8) = textY;
                PF(4) = xTens;
                PF(12) = 10.0f;
                loc_54.a[12] = 0x04000000;
                PP(80) = fn_3_2406C;
                fn_1_51564(0, 0, 12, 16, 10, 9);
                fn_1_5158C((FontDrawPacket *)&loc_54, loc_54.a[0], (digit % 10), (digit / 10));
                fn_1_4F734((FontDrawPacket *)&loc_54);
                RESET_PACKET();
                loc_54.a[0] = 0xA31F;
                PF(8) = textY;
                PF(4) = xOnes;
                PF(12) = 10.0f;
                loc_54.a[12] = 0x04000000;
                PP(80) = fn_3_2406C;
                fn_1_51564(0, 0, 12, 16, 10, 9);
                digit2 = number % 10;
                fn_1_5158C((FontDrawPacket *)&loc_54, loc_54.a[0], (digit2 % 10), (digit2 / 10));
                fn_1_4F734((FontDrawPacket *)&loc_54);
            }
        }
    }
}
#pragma opt_common_subs reset
/* fzgx:end fn_3_225F8 */

/* fzgx:begin fn_3_23524 noprologue */
#include "types.h"
#include "rel/customize/globals.h"
#include "rel/customize/toolkit.h"


extern u32 lbl_801A6410;
extern void fn_1_46B4(u32, u32, u8 *, int);
extern const f32 lbl_3_rodata_740;
extern void fn_3_1ABD8(void *arg0, s16 x1, s16 y1, s16 x2, s16 y2, u32 *value);
extern void fn_3_1B130(void *, s16, s16, u32 *);
extern void fn_3_149AC(void);
extern void fn_3_1BA20(void *target, s16 x, s16 y, s16 z, s16 w, s32 *value);
extern void fn_3_1BF08(void *, s16, s16, s16, s16, u32 *);
extern u8 lbl_3_bss_A2458[8];
extern void fn_3_BD98(void);
extern void fn_3_BEF0(void);
extern void fn_3_BE88(void);
extern void fn_3_156A8(void);
extern void fn_80074188(s16, s16, s16, s16);
extern void fn_1_5233C(void *, void *);
extern struct fn_3_1A1D8_lbl_1_bss_9F8 lbl_1_bss_9F8;
extern u8 lbl_1_bss_38460[0x54];
extern u8 lbl_1_bss_7F0C0[];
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
extern void fn_3_15240(void *, s32, s16, u16, s32, s16);
extern s32 lbl_1_data_416B8[][3];
extern char *fn_1_7F49C(s16, s16, char *);
extern void fn_3_240A4(void);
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
extern u32 fn_1_F8DC4(s16, s16, void *);
extern char *fn_1_F8E30(s16, s16, char *);
extern s16 lbl_1_bss_962;
extern u32 strlen(const char *);
extern f32 fn_1_4B040(const char *);
extern s16 lbl_3_bss_20844;

#include "font.h"

/* begin game/vec3.h (deltawave784/fzgx, CC0) */
#ifndef GAME_VEC3_H
#define GAME_VEC3_H

// Three-float vector shared by the main_rel type headers (camera, car, font, ghost,
// live_camera each carried an identical private copy); Vec3f likewise (car, screen_effect,
// stcoli). Hand-owned (librarian).


typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct Vec3f {
    f32 x, y, z;
} Vec3f;

#endif  // GAME_VEC3_H

/* end game/vec3.h */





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

typedef struct CustomizeData {
    u32 unk_00[2];
    u32 unk_08;
    u8 pad_0c[0x14];
    void *unk_20;
} CustomizeData;

struct fn_3_1A1D8_lbl_1_bss_9F8_0_E20 {
    u8 pad_0[0x10];
    u16 unk_10;
    u8 pad_12[0x2];
};

struct fn_3_1A1D8_lbl_1_bss_9F8 {
    struct fn_3_1A1D8_lbl_1_bss_9F8_0_E20 unk_0[1];
};

struct fn_3_1A264_lbl_1_bss_9F8_10_E20 {
    u16 unk_0;
    u8 pad_2[0x12];
};

struct fn_3_1A264_lbl_1_bss_9F8 {
    u8 pad_0[0x10];
    struct fn_3_1A264_lbl_1_bss_9F8_10_E20 unk_10[1];
};

typedef struct {
    u8 r, g, b, a;
} QColor;

typedef struct { u32 id; f32 x,y,z; u32 rest[18]; } Packet23524;

struct fn_3_1D338_sprite {
    u32 unk0;
    f32 x;
    f32 y;
    f32 z;
    u8 pad10[0x1C];
    f32 unk2C;
    u32 unk30;
    u8 pad34[4];
    u8 color[4];
    u8 pad3C[0x14];
    void (*draw)(void *, void *);
    u8 pad54[4];
};

struct fn_3_23724_Copy88 {
    u32 flags;
    f32 x, y, z;
    u32 pad[8];
    u32 mode;
    u32 tail[9];
};

typedef struct {
    u32 flags;
    u8 pad[0x1c];
} fn_3_1F81C_CustomizeEntry;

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

struct fn_3_20374_lbl_1_data_1E5C0 {
u32 unk_0,unk_4,unk_8; f32 unk_C,unk_10,unk_14; u32 unk_18,unk_1C,unk_20,unk_24,unk_28,unk_2C,unk_30;
};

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

struct fn_3_2BFB4_lbl_3_rodata_768 {
    u8 pad_0[0x22C];
    f32 unk_22C;
    u8 pad_230[0x1E8];
    f32 unk_418;
    u8 pad_41C[0x25C];
    f32 unk_678;
};

struct fn_3_2C164_lbl_3_rodata_768 {
    u8 pad_0[0x22C];
    f32 unk_22C;
    u8 pad_230[0x1E8];
    f32 unk_418;
    u8 pad_41C[0x25C];
    f32 unk_678;
};

struct fn_3_20374_lbl_3_rodata_768 {
f32 unk_0; u8 pad_4[0x94]; f64 unk_98; u8 pad_A0[0xE8]; f32 unk_188;
u8 pad_18C[0x6C]; f64 unk_1F8; u8 pad_200[0x28]; f32 unk_228;
u8 pad_22C[0x5C]; f32 unk_288,unk_28C,unk_290,unk_294,unk_298,unk_29C,unk_2A0,unk_2A4,unk_2A8;
};

typedef struct Sig_fn_1_87610_Fn187610Data {
u8 pad_000[2]; s8 field_002; u8 pad_003[0x205]; u8 field_208[0x120];
} Sig_fn_1_87610_Fn187610Data;

typedef struct Sig_fn_8006F038_Vec3 { f32 x,y,z; } Sig_fn_8006F038_Vec3;

struct fn_3_2B268_lbl_1_bss_7F0C0 {
    u8 pad_0[0x48F8];
    u32 unk_48F8;
};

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

typedef s32 (*Sig_fn_1_8D210_fn_1_8D210_callback)(u32);

struct fn_3_2BFB4_lbl_801A66B4 {
    u32 unk_0;
};

typedef struct Rgba {
    u8 r, g, b, a;
} Rgba;

typedef struct {
    u32 unk_0;
    u32 unk_4;
    u32 unk_8;
    Vec3 pos;
    u32 unk_18[7];
} Fn3_1FF7C_Camera;

typedef struct {
    u8 pad_0[0x60];
    Vec3 pos;
    f32 unk_6C;
} Fn3_1FF7C_Mtx;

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
extern void fn_3_BE10(void);
extern void fn_3_1445C(void);
extern void fn_80008BA8(u32 *, void *, s32);
extern s32 memcmp(u32 arg0, u32 arg1, u32 arg2);
extern u32 fn_3_141A8(u32);
extern u8 fn_3_1443C(void);
extern u32 fn_3_14064(void);
extern u32 fn_3_1401C(void);
extern u32 fn_3_1402C(u8 index);
extern void fn_1_A2D84(u32 arg0);
extern void fn_80008BEC(void *dest, int value, u32 size);
extern void fn_3_1B4BC(void *, s16, s16, s16, s16, u32 *);
extern void fn_3_14794(void *, u32, u32, u32 *);
extern void fn_3_146C0(void *arg0, s16 x, s16 y, s16 delta, u32 *arg4);
extern u16 fn_1_A5DB0(void);
extern s32 fn_1_A5DC4(void);
extern f32 lbl_8006D188(s32);
extern void fn_1_50164();
extern void fn_1_49410(void);
extern void fn_1_4954C(f32 value);
extern void fn_1_4955C(f32 value1, f32 value2);
extern void fn_1_49590(f32 value);
extern void fn_1_495A0(f32 value);
extern void fn_1_495C8(u8 value);
extern void fn_1_4966C(f32 value1, f32 value2);
extern void fn_1_496FC(f32 value1, f32 value2);
extern void fn_1_49738(u32 value);
extern u32 fn_3_2B750(s16, s16);
extern void fn_3_2406C(void);
extern void fn_3_240DC(void *, void *);
extern void fn_8006F038(Vec3 *arg0, Vec3 *arg1, s16 arg2);
extern void lbl_8006DCDC(void);
extern void fn_1_F7870(const void *value);
extern void lbl_8006DCA4(void);
extern void lbl_8006E0B4(f32, f32, f32);
extern void mathutil_mtxA_rotate_x(s32);
extern void mathutil_mtxA_rotate_y(s32);
extern u32 fn_1_56018(s32 value);
extern void lbl_8006D784(void *);
extern void fn_1_560F0(s32 index, void *arg);
extern void fn_80072558(void);
extern void fn_1_55210(CustomizeObject *);
extern void lbl_8006DB74(void*);
extern void fn_1_151BDC(u32 value);
extern void fn_1_14E2DC(void *, s16, f32);
extern void lbl_8006DBAC(Vec3 *);
extern void fn_1_FCFA4(void *);
extern void fn_1_50190(void *arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5);
extern s32 fn_3_1FF7C(void);
extern s32 fn_3_837C(s16 arg0);
extern u32 fn_3_23A1C(u32, u32, u32, u32, u32);
extern u32 fn_3_26A34(u32, u32, u32);
extern u32 fn_3_1C278(s16, u8, u8, u8, u32, f32);
extern void fn_1_133DBC(void* arg0);
extern void fn_1_8D1EC(void *, s32 (*)(u32), void *);
extern void fn_1_134AD4(void);
extern u32 fn_1_13ABA8(u32);
extern void fn_1_138120(void *);
extern void fn_1_495B0(u32 value);
extern void fn_1_4965C(u8 value);
extern void fn_1_49748(f32 value);
extern void fn_1_49514(u32 *value);
extern void *fn_1_14EEC4(s16 index, void *obj, s16 subindex);
extern char *fn_1_14EA74(s32, char *, s16);
extern int fn_1_14EE00(s16 arg0, void *arg1, s16 arg2);
extern f32 fn_1_A6FE8(void);
extern u32 fn_3_1EFE4(void);
extern u32 lbl_801A66C0[1];
extern void fn_3_2A2F8(s16, s16, s16, s16, s32);
extern void fn_3_7A08(s16 *arg0, s16 *arg1, int arg2);
extern u32 fn_3_225F8(u32, u32, u32);
extern void fn_1_54278(u32 arg0, u32 arg1);
extern void fn_1_5428C(f32 value);
extern void fn_1_53BD8(void *, f32, f32, f32, f32, f32);
extern void fn_1_495FC(void);
extern u32 fn_3_2B778(s16, u32, u32, u32, u32);
extern f32 lbl_8006D118(f32 *, f32);
extern void fzgx_usef(f32);
extern void fzgx_used(f64);
extern void fzgx_usep(void *);
extern s32 fzgx_sink_s;
extern u32 fzgx_sink_u;
extern void fn_3_1AB34(void *obj, s16 start, s16 base, u32 *items);
extern u32 fn_3_17820();
extern void fn_3_1ADA4(void *, int, int, int, int);
extern void fn_3_1AE40(void *data, u32 x1, u32 y1, s16 x2, s16 y2);
extern void fn_3_1AEE4(void *data, u32 x1, u32 y1, u32 x2, u32 y2);
extern void fn_3_1B008(void *data, u32 x1, u32 y1, u32 x2, u32 y2);
extern u8 fn_3_1441C(void);
extern void fn_3_14008(void);
extern void fn_3_152BC(u32, s32, s32, s32, s32, QColor);
extern void fn_3_14E18(void *arg0, u32 arg1, u32 arg2, s16 arg3, u32 arg4);
extern const f32 lbl_3_rodata_990[297];
extern u32 fn_1_870BC(u32,u32,Sig_fn_1_87610_Fn187610Data*,u32,u32,f32);
extern void fn_1_5621C(f32 value0, f32 value1, f32 value2, f32 value3);
extern void lbl_8006D7DC(void*);
extern void lbl_8006DFE8(void*);
extern void lbl_8006E14C(f32);
extern s32 fn_3_1EC2C(u32);
extern void fn_3_23724(u32 arg0, u32 arg1, u32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6);
extern u32 fn_3_21300(u32,u32,u32);
extern u32 fn_1_151E20(u32 value, s16 index);
extern void fn_1_A9868();
extern void fn_1_AA188(s32, s32, s32, s32, void *, void *, void *, void *);
extern void fn_1_AA538(void);
extern void fn_1_4E0F4(void);
extern s32 lbl_3_bss_24370;
extern f64 lbl_3_rodata_800;
extern void fn_1_51564(u16 first, u16 second, u16 third, u16 fourth, u16 fifth, u16 sixth);
extern void fn_1_5158C(FontDrawPacket *, u32, s16, s16);
extern int sprintf(char *s, const char *format, ...);
extern u8 fn_1_B7C00(void);
extern void fn_3_1ACE4(void *data, s32 first_a, s32 second_a, s32 first_b, s32 second_b, u32 *values);

#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") static void fn_3_23524_fzgx_pool_prime1(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.699999988079071f;
}
static const u32 fn_3_23524_fzgx_pool_table2[6] = {0xFFFFFF00, 0xFFFF0000, 0xFF000000, 0x0000FF00, 0xFFF200FF, 0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_23524_fzgx_pool_keep2(void) { const u32 *volatile cp; cp = fn_3_23524_fzgx_pool_table2; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_23524_fzgx_pool_prime3(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.4583333432674408f;
    s = 284.0f;
    s = 329.0f;
    s = 100.0f;
    s = 0.9166666865348816f;
    s = 360.0f;
    s = 0.5416666865348816f;
    s = 441.0f;
    s = 332.0f;
    s = 345.0f;
    s = 358.0f;
    s = 0.48749998211860657f;
    s = 395.0f;
    s = 331.0f;
    s = 359.0f;
    s = 320.0f;
    s = 362.0f;
    s = 200.0f;
    s = 323.0f;
    s = 381.0f;
    s = 13.0f;
    s = 0.007843137718737125f;
    s = 6.0f;
    s = 7.0f;
    s = 0.14901961386203766f;
    s = 0.12941177189350128f;
    s = 132.0f;
    s = 150.0f;
    s = 0.800000011920929f;
    s = 0.30000001192092896f;
}
static const u32 fn_3_23524_fzgx_pool_table4[1] = {0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_23524_fzgx_pool_keep4(void) { const u32 *volatile cp; cp = fn_3_23524_fzgx_pool_table4; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_23524_fzgx_pool_prime5(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 4503601774854144.0;
}
static const u32 fn_3_23524_fzgx_pool_table6[43] = {0x00004A00, 0x00005400, 0x00003800, 0x00003E00, 0x00003700, 0x00005500, 0x00003000, 0x00003500, 0x00003A00, 0x00004000, 0x00004400, 0x00005000, 0x00003300, 0x00002E00, 0x00003100, 0x00004F00, 0x00003900, 0x00003D00, 0x00004C00, 0x00003F00, 0x00004800, 0x00005200, 0x00004500, 0x00005300, 0x00003C00, 0x00005600, 0x00004300, 0x00004200, 0x00003200, 0x00002F00, 0x00003400, 0x00003600, 0x00004D00, 0x00004600, 0x00004100, 0x00005100, 0x00004E00, 0x00004700, 0x00003B00, 0x00004B00, 0x00004900, 0xFFF200FF, 0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_23524_fzgx_pool_keep6(void) { const u32 *volatile cp; cp = fn_3_23524_fzgx_pool_table6; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_23524_fzgx_pool_prime7(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 380.0f;
    s = 334.0f;
    s = 0.40625f;
}
static const u32 fn_3_23524_fzgx_pool_table8[6] = {0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_23524_fzgx_pool_keep8(void) { const u32 *volatile cp; cp = fn_3_23524_fzgx_pool_table8; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_23524_fzgx_pool_prime9(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 480.0f;
    s = 640.0f;
    s = 62.0f;
    s = 1.3411765098571777f;
    s = 8.0f;
    s = 0.125f;
    s = 1.0f;
    s = 0.5f;
    s = 215.0f;
    s = 3.0f;
    s = 180.0f;
    s = 90.0f;
    s = 240.0f;
    s = 44.0f;
    s = 89.9000015258789f;
    s = 40.0f;
    s = 16384.0f;
    s = 65536.0f;
    s = 60.0f;
    s = 80.0f;
    s = 460.0f;
    s = 0.6666666865348816f;
    s = 0.6078431606292725f;
    s = -3.0f;
    s = 0.0f;
    s = 0.6196078658103943f;
    s = 0.5058823823928833f;
    s = 216.0f;
    s = 0.20000000298023224f;
    s = 140.0f;
    s = 250.0f;
    s = 400.0f;
    s = 550.0f;
    s = 0.46666666865348816f;
    d = 4503599627370496.0;
}
static const u32 fn_3_23524_fzgx_pool_table10[9] = {0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_23524_fzgx_pool_keep10(void) { const u32 *volatile cp; cp = fn_3_23524_fzgx_pool_table10; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_23524_fzgx_pool_prime11(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = -0.5f;
    s = 182.04444885253906f;
    s = 10.0f;
}
static const u32 fn_3_23524_fzgx_pool_table12[6] = {0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_23524_fzgx_pool_keep12(void) { const u32 *volatile cp; cp = fn_3_23524_fzgx_pool_table12; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_23524_fzgx_pool_prime13(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 3.75f;
    s = 3.5f;
    s = 0.05000000074505806f;
}
static const u32 fn_3_23524_fzgx_pool_table14[6] = {0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_23524_fzgx_pool_keep14(void) { const u32 *volatile cp; cp = fn_3_23524_fzgx_pool_table14; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_23524_fzgx_pool_prime15(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.25f;
}
static const u32 fn_3_23524_fzgx_pool_table16[6] = {0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_23524_fzgx_pool_keep16(void) { const u32 *volatile cp; cp = fn_3_23524_fzgx_pool_table16; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_23524_fzgx_pool_prime17(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 3.5176470279693604f;
    s = 8.79411792755127f;
    s = 10.55294132232666f;
    s = 315.0f;
    s = 2.0f;
    s = 1.2999999523162842f;
    s = 0.6000000238418579f;
    s = 0.6274510025978088f;
    s = 0.7529411911964417f;
    s = 3.5999999046325684f;
    s = 9.0f;
}
static const u32 fn_3_23524_fzgx_pool_table18[2] = {0x00000000, 0x41200000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_23524_fzgx_pool_keep18(void) { const u32 *volatile cp; cp = fn_3_23524_fzgx_pool_table18; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_23524_fzgx_pool_prime19(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = -5.0f;
}
static const u32 fn_3_23524_fzgx_pool_table20[16] = {0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000003, 0x00020001, 0x00000001, 0x00020003, 0x00000000, 0x40A00000, 0xC1700000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_23524_fzgx_pool_keep20(void) { const u32 *volatile cp; cp = fn_3_23524_fzgx_pool_table20; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_23524_fzgx_pool_prime21(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 5.211764812469482f;
}
static const u32 fn_3_23524_fzgx_pool_table22[2] = {0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_23524_fzgx_pool_keep22(void) { const u32 *volatile cp; cp = fn_3_23524_fzgx_pool_table22; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_23524_fzgx_pool_prime23(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = -0.21176470816135406f;
}
static const u32 fn_3_23524_fzgx_pool_table24[13] = {0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00FFFF00, 0x00FFFF00, 0x00FF0000, 0x00FF0000, 0x00FF0000, 0x00FF0000, 0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_23524_fzgx_pool_keep24(void) { const u32 *volatile cp; cp = fn_3_23524_fzgx_pool_table24; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_23524_fzgx_pool_prime25(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 266.0f;
    s = 120.0f;
    s = 547.0f;
    s = 173.0f;
    s = 23.0f;
    s = 223.0f;
    s = 257.0f;
    s = 20.0f;
    s = 12.0f;
    s = 67.75f;
    s = 2.5f;
    s = 0.3499999940395355f;
    s = 0.15000000596046448f;
    s = 11.0f;
    s = 16.0f;
}
static const u32 fn_3_23524_fzgx_pool_table26[4] = {0x00FFFF00, 0x00FFFF00, 0x00FF0000, 0x00FF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_23524_fzgx_pool_keep26(void) { const u32 *volatile cp; cp = fn_3_23524_fzgx_pool_table26; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_23524_fzgx_pool_prime27(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 286.0f;
    s = 153.0f;
    s = 277.0f;
    s = -71.0f;
    s = 172.0f;
    s = 63.0f;
}
#pragma section code_type ".text"
#define F(off) ((off)==0x74 ? 6.0f : (off)==0x188 ? 1.0f : (off)==0x18c ? 0.5f : (off)==0x1d0 ? 0.0f : (off)==0x22c ? 10.0f : (off)==0x37c ? 16.0f : (off)==0x39c ? -71.0f : (off)==0x3a0 ? 172.0f : 63.0f)
void fn_3_23524(void) {
    Packet23524 packet;
    s16 a,b;
    f32 scale;
    f32 t;
    f32 *pool = lbl_3_rodata_768;
    fn_1_133DBC((void *)1);
    lbl_3_bss_241E0.unk_38 = 0;
    lbl_3_bss_241E0.unk_58 = 0;
    lbl_3_bss_241E0.unk_0 = F(0x1d0);
    lbl_3_bss_241E0.unk_4 = F(0x39c);
    lbl_3_bss_241E0.unk_8 = lbl_3_bss_241E0.unk_20;
    lbl_3_bss_241E0.unk_C = lbl_3_bss_241E0.unk_24;
    lbl_3_bss_241E0.unk_48 = fn_1_A6FE8();
    fn_1_8D1EC(&lbl_3_bss_241E0, fn_3_1EC2C, 0);
    fn_3_2A2F8(0x228,0x19,5,15,*(s32 *)(lbl_1_bss_7F0C0+0x48f8));
    t = F(0x74)/lbl_3_bss_7EBA0;
    scale = t < F(0x1d0) ? F(0x1d0) : t > F(0x188) ? F(0x188) : t;
    fn_3_7A08(&a,&b,6);
    t = (a+b)/2.0f;
    fn_3_23724(0x252,0xe6,10,F(0x37c),F(0x3a0),
        t/(lbl_3_bss_7EBA0-F(0x188)),scale);
    fn_3_21300(0x12f,0x13c,0xc8);
    fn_1_134AD4();
    fn_1_13ABA8(0x28000000);
    packet = (*((const Packet23524 *)&lbl_1_rodata_26F8));
    packet.id = 0xa310;
    packet.x = F(0x3a4);
    packet.y = F(0x37c);
    packet.z = F(0x22c);
    fn_1_4F734((FontDrawPacket *)&packet);
}
/* fzgx:end fn_3_23524 */

/* fzgx:begin fn_3_23724 noprologue */
#include "types.h"
#include "rel/customize/globals.h"
#include "rel/customize/toolkit.h"


extern u32 lbl_801A6410;
extern void fn_1_46B4(u32, u32, u8 *, int);
extern const f32 lbl_3_rodata_740;
extern void fn_3_1ABD8(void *arg0, s16 x1, s16 y1, s16 x2, s16 y2, u32 *value);
extern void fn_3_1B130(void *, s16, s16, u32 *);
extern void fn_3_149AC(void);
extern void fn_3_1BA20(void *target, s16 x, s16 y, s16 z, s16 w, s32 *value);
extern void fn_3_1BF08(void *, s16, s16, s16, s16, u32 *);
extern u8 lbl_3_bss_A2458[8];
extern void fn_3_BD98(void);
extern void fn_3_BEF0(void);
extern void fn_3_BE88(void);
extern void fn_3_156A8(void);
extern void fn_80074188(s16, s16, s16, s16);
extern void fn_1_5233C(void *, void *);
extern struct fn_3_1A1D8_lbl_1_bss_9F8 lbl_1_bss_9F8;
extern u8 lbl_1_bss_38460[0x54];
extern u8 lbl_1_bss_7F0C0[];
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
extern void fn_3_15240(void *, s32, s16, u16, s32, s16);
extern s32 lbl_1_data_416B8[][3];
extern char *fn_1_7F49C(s16, s16, char *);
extern void fn_3_240A4(void);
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
extern u32 fn_1_F8DC4(s16, s16, void *);
extern char *fn_1_F8E30(s16, s16, char *);
extern s16 lbl_1_bss_962;
extern u32 strlen(const char *);
extern f32 fn_1_4B040(const char *);
extern s16 lbl_3_bss_20844;

extern u32 lbl_801A6410;
extern void fn_1_46B4(u32, u32, u8 *, int);
extern const f32 lbl_3_rodata_740;
extern void fn_3_1ABD8(void *arg0, s16 x1, s16 y1, s16 x2, s16 y2, u32 *value);
extern void fn_3_1B130(void *, s16, s16, u32 *);
extern void fn_3_149AC(void);
extern void fn_3_1BA20(void *target, s16 x, s16 y, s16 z, s16 w, s32 *value);
extern void fn_3_1BF08(void *, s16, s16, s16, s16, u32 *);
extern u8 lbl_3_bss_A2458[8];
extern void fn_3_BD98(void);
extern void fn_3_BEF0(void);
extern void fn_3_BE88(void);
extern void fn_3_156A8(void);
extern void fn_80074188(s16, s16, s16, s16);
extern void fn_1_5233C(void *, void *);
extern struct fn_3_1A1D8_lbl_1_bss_9F8 lbl_1_bss_9F8;
extern u8 lbl_1_bss_38460[0x54];
extern u8 lbl_1_bss_7F0C0[];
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
extern void fn_3_15240(void *, s32, s16, u16, s32, s16);
extern s32 lbl_1_data_416B8[][3];
extern char *fn_1_7F49C(s16, s16, char *);
extern void fn_3_240A4(void);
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
extern u32 fn_1_F8DC4(s16, s16, void *);
extern char *fn_1_F8E30(s16, s16, char *);
extern s16 lbl_1_bss_962;
extern u32 strlen(const char *);
extern f32 fn_1_4B040(const char *);
extern s16 lbl_3_bss_20844;

extern u32 lbl_801A6410;
extern void fn_1_46B4(u32, u32, u8 *, int);
extern const f32 lbl_3_rodata_740;
extern void fn_3_1ABD8(void *arg0, s16 x1, s16 y1, s16 x2, s16 y2, u32 *value);
extern void fn_3_1B130(void *, s16, s16, u32 *);
extern void fn_3_149AC(void);
extern void fn_3_1BA20(void *target, s16 x, s16 y, s16 z, s16 w, s32 *value);
extern void fn_3_1BF08(void *, s16, s16, s16, s16, u32 *);


extern void fn_3_BD98(void);
extern void fn_3_BEF0(void);
extern void fn_3_BE88(void);
extern void fn_3_156A8(void);
extern void fn_80074188(s16, s16, s16, s16);
extern void fn_1_5233C(void *, void *);



#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") static void fn_3_23724_fzgx_pool_prime1(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.699999988079071f;
}
static const u32 fn_3_23724_fzgx_pool_table2[6] = {0xFFFFFF00, 0xFFFF0000, 0xFF000000, 0x0000FF00, 0xFFF200FF, 0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_23724_fzgx_pool_keep2(void) { const u32 *volatile cp; cp = fn_3_23724_fzgx_pool_table2; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_23724_fzgx_pool_prime3(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.4583333432674408f;
    s = 284.0f;
    s = 329.0f;
    s = 100.0f;
    s = 0.9166666865348816f;
    s = 360.0f;
    s = 0.5416666865348816f;
    s = 441.0f;
    s = 332.0f;
    s = 345.0f;
    s = 358.0f;
    s = 0.48749998211860657f;
    s = 395.0f;
    s = 331.0f;
    s = 359.0f;
    s = 320.0f;
    s = 362.0f;
    s = 200.0f;
    s = 323.0f;
    s = 381.0f;
    s = 13.0f;
    s = 0.007843137718737125f;
    s = 6.0f;
    s = 7.0f;
    s = 0.14901961386203766f;
    s = 0.12941177189350128f;
    s = 132.0f;
    s = 150.0f;
    s = 0.800000011920929f;
    s = 0.30000001192092896f;
}
static const u32 fn_3_23724_fzgx_pool_table4[1] = {0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_23724_fzgx_pool_keep4(void) { const u32 *volatile cp; cp = fn_3_23724_fzgx_pool_table4; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_23724_fzgx_pool_prime5(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 4503601774854144.0;
}
static const u32 fn_3_23724_fzgx_pool_table6[43] = {0x00004A00, 0x00005400, 0x00003800, 0x00003E00, 0x00003700, 0x00005500, 0x00003000, 0x00003500, 0x00003A00, 0x00004000, 0x00004400, 0x00005000, 0x00003300, 0x00002E00, 0x00003100, 0x00004F00, 0x00003900, 0x00003D00, 0x00004C00, 0x00003F00, 0x00004800, 0x00005200, 0x00004500, 0x00005300, 0x00003C00, 0x00005600, 0x00004300, 0x00004200, 0x00003200, 0x00002F00, 0x00003400, 0x00003600, 0x00004D00, 0x00004600, 0x00004100, 0x00005100, 0x00004E00, 0x00004700, 0x00003B00, 0x00004B00, 0x00004900, 0xFFF200FF, 0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_23724_fzgx_pool_keep6(void) { const u32 *volatile cp; cp = fn_3_23724_fzgx_pool_table6; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_23724_fzgx_pool_prime7(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 380.0f;
    s = 334.0f;
    s = 0.40625f;
}
static const u32 fn_3_23724_fzgx_pool_table8[6] = {0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_23724_fzgx_pool_keep8(void) { const u32 *volatile cp; cp = fn_3_23724_fzgx_pool_table8; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_23724_fzgx_pool_prime9(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 480.0f;
    s = 640.0f;
    s = 62.0f;
    s = 1.3411765098571777f;
    s = 8.0f;
    s = 0.125f;
    s = 1.0f;
    s = 0.5f;
    s = 215.0f;
    s = 3.0f;
    s = 180.0f;
    s = 90.0f;
    s = 240.0f;
    s = 44.0f;
    s = 89.9000015258789f;
    s = 40.0f;
    s = 16384.0f;
    s = 65536.0f;
    s = 60.0f;
    s = 80.0f;
    s = 460.0f;
    s = 0.6666666865348816f;
    s = 0.6078431606292725f;
    s = -3.0f;
    s = 0.0f;
    s = 0.6196078658103943f;
    s = 0.5058823823928833f;
    s = 216.0f;
    s = 0.20000000298023224f;
    s = 140.0f;
    s = 250.0f;
    s = 400.0f;
    s = 550.0f;
    s = 0.46666666865348816f;
    d = 4503599627370496.0;
}
static const u32 fn_3_23724_fzgx_pool_table10[9] = {0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_23724_fzgx_pool_keep10(void) { const u32 *volatile cp; cp = fn_3_23724_fzgx_pool_table10; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_23724_fzgx_pool_prime11(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = -0.5f;
    s = 182.04444885253906f;
    s = 10.0f;
}
static const u32 fn_3_23724_fzgx_pool_table12[6] = {0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_23724_fzgx_pool_keep12(void) { const u32 *volatile cp; cp = fn_3_23724_fzgx_pool_table12; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_23724_fzgx_pool_prime13(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 3.75f;
    s = 3.5f;
    s = 0.05000000074505806f;
}
static const u32 fn_3_23724_fzgx_pool_table14[6] = {0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_23724_fzgx_pool_keep14(void) { const u32 *volatile cp; cp = fn_3_23724_fzgx_pool_table14; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_23724_fzgx_pool_prime15(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.25f;
}
static const u32 fn_3_23724_fzgx_pool_table16[6] = {0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_23724_fzgx_pool_keep16(void) { const u32 *volatile cp; cp = fn_3_23724_fzgx_pool_table16; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_23724_fzgx_pool_prime17(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 3.5176470279693604f;
    s = 8.79411792755127f;
    s = 10.55294132232666f;
    s = 315.0f;
    s = 2.0f;
    s = 1.2999999523162842f;
    s = 0.6000000238418579f;
    s = 0.6274510025978088f;
    s = 0.7529411911964417f;
    s = 3.5999999046325684f;
    s = 9.0f;
}
static const u32 fn_3_23724_fzgx_pool_table18[2] = {0x00000000, 0x41200000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_23724_fzgx_pool_keep18(void) { const u32 *volatile cp; cp = fn_3_23724_fzgx_pool_table18; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_23724_fzgx_pool_prime19(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = -5.0f;
}
static const u32 fn_3_23724_fzgx_pool_table20[16] = {0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000003, 0x00020001, 0x00000001, 0x00020003, 0x00000000, 0x40A00000, 0xC1700000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_23724_fzgx_pool_keep20(void) { const u32 *volatile cp; cp = fn_3_23724_fzgx_pool_table20; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_23724_fzgx_pool_prime21(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 5.211764812469482f;
}
static const u32 fn_3_23724_fzgx_pool_table22[2] = {0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_23724_fzgx_pool_keep22(void) { const u32 *volatile cp; cp = fn_3_23724_fzgx_pool_table22; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_23724_fzgx_pool_prime23(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = -0.21176470816135406f;
}
static const u32 fn_3_23724_fzgx_pool_table24[13] = {0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00FFFF00, 0x00FFFF00, 0x00FF0000, 0x00FF0000, 0x00FF0000, 0x00FF0000, 0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_23724_fzgx_pool_keep24(void) { const u32 *volatile cp; cp = fn_3_23724_fzgx_pool_table24; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_23724_fzgx_pool_prime25(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 266.0f;
    s = 120.0f;
    s = 547.0f;
    s = 173.0f;
    s = 23.0f;
    s = 223.0f;
    s = 257.0f;
    s = 20.0f;
    s = 12.0f;
    s = 67.75f;
    s = 2.5f;
    s = 0.3499999940395355f;
    s = 0.15000000596046448f;
    s = 11.0f;
    s = 16.0f;
}
static const u32 fn_3_23724_fzgx_pool_table26[4] = {0x00FFFF00, 0x00FFFF00, 0x00FF0000, 0x00FF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_23724_fzgx_pool_keep26(void) { const u32 *volatile cp; cp = fn_3_23724_fzgx_pool_table26; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_23724_fzgx_pool_prime27(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 286.0f;
    s = 153.0f;
    s = 277.0f;
    s = -71.0f;
    s = 172.0f;
    s = 63.0f;
    s = 4.0f;
    s = 24.0f;
    s = 5.0f;
}
static const u32 fn_3_23724_fzgx_pool_table28[1] = {0x00170018};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_23724_fzgx_pool_keep28(void) { const u32 *volatile cp; cp = fn_3_23724_fzgx_pool_table28; }  /* fzgx-allow: S2 pool primer sink */
#pragma section code_type ".text"

struct fn_3_23724_Unk88 {
    u32 field00;
    f32 field04;
    f32 field08;
    f32 field0C;
    u32 field10[18];
};


extern void fn_1_50190(void *, f32, f32, f32, f32, f32, f32);
extern void fn_1_50164(f32, f32, f32, f32, void *);

void fn_3_23724(s16 arg0, s16 arg1, s16 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6) {
    struct fn_3_23724_Unk88 u;
    f32 t0;
    f32 t1;
    f32 t2;
    f32 t3;
    f32 t4;
    f32 t5;
    f32 lab_t3;
    t0 = arg4 - 4.0f;
    t1 = t0 - 24.0f;
    u = *(struct fn_3_23724_Unk88 *)(*(u8 (*)[])&lbl_1_rodata_26F8);
    u.field00 = 0x8921;
    u.field04 = arg0;
    u.field08 = arg1;
    u.field0C = arg2;
    u.field10[8] = 6;
    lab_t3 = 7.0f;
    fn_1_50190(&u, arg3, arg4, lab_t3, 7.0f, 23.0f, 7.0f);
    t2 = t1 * ((arg6 < 0.0f) ? 0.0f : ((arg6 > 1.0f) ? 1.0f : arg6));
    u = *(struct fn_3_23724_Unk88 *)(*(u8 (*)[])&lbl_1_rodata_26F8);
    u.field00 = 0x8902;
    u.field04 = arg0;
    t4 = (24.0f + (t1 * ((arg5 < 0.0f) ? 0.0f : ((arg5 > 1.0f) ? 1.0f : arg5))) < ((((t2 / 2.0f))) + (24.0f)))
        ? (((t2 / 2.0f) + 24.0f))
        : ((t3 = 24.0f) + (t1 * ((arg5 < 0.0f) ? 0.0f : ((arg5 > 1.0f) ? 1.0f : arg5))) > t0 - ((t2 / 2.0f)))
        ? t0 - ((t2 / 2.0f))
        : t3 + (t1 * ((arg5 < 0.0f) ? 0.0f : ((arg5 > 1.0f) ? 1.0f : arg5)));
    t5 = (((arg1) + t4));
    u.field08 = t5;
    u.field0C = (arg2 - 1);
    u.field10[8] = 10;
    fn_1_50164(12.0f, t2, 5.0f, 5.0f, &u);
}
/* fzgx:end fn_3_23724 */

/* fzgx:begin fn_3_23A1C noprologue */
#include "types.h"
#include "rel/customize/globals.h"
#include "rel/customize/toolkit.h"


extern u32 lbl_801A6410;
extern void fn_1_46B4(u32, u32, u8 *, int);
extern const f32 lbl_3_rodata_740;
extern void fn_3_1ABD8(void *arg0, s16 x1, s16 y1, s16 x2, s16 y2, u32 *value);
extern void fn_3_1B130(void *, s16, s16, u32 *);
extern void fn_3_149AC(void);
extern void fn_3_1BA20(void *target, s16 x, s16 y, s16 z, s16 w, s32 *value);
extern void fn_3_1BF08(void *, s16, s16, s16, s16, u32 *);
extern u8 lbl_3_bss_A2458[8];
extern void fn_3_BD98(void);
extern void fn_3_BEF0(void);
extern void fn_3_BE88(void);
extern void fn_3_156A8(void);
extern void fn_80074188(s16, s16, s16, s16);
extern void fn_1_5233C(void *, void *);
extern struct fn_3_1A1D8_lbl_1_bss_9F8 lbl_1_bss_9F8;
extern u8 lbl_1_bss_38460[0x54];
extern u8 lbl_1_bss_7F0C0[];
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
extern void fn_3_15240(void *, s32, s16, u16, s32, s16);
extern s32 lbl_1_data_416B8[][3];
extern char *fn_1_7F49C(s16, s16, char *);
extern void fn_3_240A4(void);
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
extern u32 fn_1_F8DC4(s16, s16, void *);
extern char *fn_1_F8E30(s16, s16, char *);
extern s16 lbl_1_bss_962;
extern u32 strlen(const char *);
extern f32 fn_1_4B040(const char *);
extern s16 lbl_3_bss_20844;

#pragma pool_data on

struct fn_3_23A1C_Copy88 {
 u32 id; f32 x,y,z; u8 pad_10[0x1c]; f32 alpha; u32 count;
 u8 pad_34[4]; u8 r,g,b,a; u8 pad_3C[0x1c];
};
struct fn_3_23A1C_lbl_3_rodata_768 {
 u8 pad_0[0x98]; f64 unk_98; u8 pad_A0[0xE8]; f32 unk_188;
 u8 pad_18C[0x224]; f32 unk_3B0; u32 unk_3B4; u32 unk_3B8;
 u32 unk_3BC,unk_3C0; f32 unk_3C4; f32 unk_3C8,unk_3CC,unk_3D0,unk_3D4;
};


const u32 fzgx_pool_table_0[7] = {0x3F333333,0xFFFFFF00,0xFFFF0000,0xFF000000,0x0000FF00,0xFFF200FF,0xFFFF0000};
#pragma section code_type ".fzgxpool"
f32 fzgx_pool_primer_1c(void) { return 0.4583333432674408f; }
#pragma section code_type ".text"
const u32 fzgx_pool_table_20[5] = {0x438E0000,0x43A48000,0x42C80000,0x3F6AAAAB,0x43B40000};
#pragma section code_type ".fzgxpool"
f32 fzgx_pool_primer_34(void) { return 0.5416666865348816f; }
#pragma section code_type ".text"
const u32 fzgx_pool_table_38[16] = {0x43DC8000,0x43A60000,0x43AC8000,0x43B30000,0x3EF99999,0x43C58000,0x43A58000,0x43B38000,0x43A00000,0x43B50000,0x43480000,0x43A18000,0x43BE8000,0x41500000,0x3C008081,0x40C00000};
#pragma section code_type ".fzgxpool"
f32 fzgx_pool_primer_78(void) { return 7.0f; }
#pragma section code_type ".text"
const u32 fzgx_pool_table_7c[7] = {0x3E189899,0x3E048485,0x43040000,0x43160000,0x3F4CCCCD,0x3E99999A,0x00000000};
#pragma section code_type ".fzgxpool"
f64 fzgx_pool_primer_98(void) { return 4503601774854144.0; }
#pragma section code_type ".text"
const u32 fzgx_pool_table_a0[56] = {0x00004A00,0x00005400,0x00003800,0x00003E00,0x00003700,0x00005500,0x00003000,0x00003500,0x00003A00,0x00004000,0x00004400,0x00005000,0x00003300,0x00002E00,0x00003100,0x00004F00,0x00003900,0x00003D00,0x00004C00,0x00003F00,0x00004800,0x00005200,0x00004500,0x00005300,0x00003C00,0x00005600,0x00004300,0x00004200,0x00003200,0x00002F00,0x00003400,0x00003600,0x00004D00,0x00004600,0x00004100,0x00005100,0x00004E00,0x00004700,0x00003B00,0x00004B00,0x00004900,0xFFF200FF,0xFFFF0000,0x43BE0000,0x43A70000,0x3ED00000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x43F00000,0x44200000,0x42780000,0x3FABABAC};
#pragma section code_type ".fzgxpool"
f32 fzgx_pool_primer_180(void) { return 8.0f; }
#pragma section code_type ".text"
const u32 fzgx_pool_table_184[1] = {0x3E000000};
#pragma section code_type ".fzgxpool"
f32 fzgx_pool_primer_188(void) { return 1.0f; }
#pragma section code_type ".text"
#pragma section code_type ".fzgxpool"
f32 fzgx_pool_primer_18c(void) { return 0.5f; }
#pragma section code_type ".text"
const u32 fzgx_pool_table_190[7] = {0x43570000,0x40400000,0x43340000,0x42B40000,0x43700000,0x42300000,0x42B3CCCD};
#pragma section code_type ".fzgxpool"
f32 fzgx_pool_primer_1ac(void) { return 40.0f; }
#pragma section code_type ".text"
#pragma section code_type ".fzgxpool"
f32 fzgx_pool_primer_1b0(void) { return 16384.0f; }
#pragma section code_type ".text"
#pragma section code_type ".fzgxpool"
f32 fzgx_pool_primer_1b4(void) { return 65536.0f; }
#pragma section code_type ".text"
#pragma section code_type ".fzgxpool"
f32 fzgx_pool_primer_1b8(void) { return 60.0f; }
#pragma section code_type ".text"
#pragma section code_type ".fzgxpool"
f32 fzgx_pool_primer_1bc(void) { return 80.0f; }
#pragma section code_type ".text"
const u32 fzgx_pool_table_1c0[4] = {0x43E60000,0x3F2AAAAB,0x3F1B9B9C,3225419776u /* -3.0f */};
#pragma section code_type ".fzgxpool"
f32 fzgx_pool_primer_1d0(void) { return 0.0f; }
#pragma section code_type ".text"
const u32 fzgx_pool_table_1d4[3] = {0x3F1E9E9F,0x3F018182,0x43580000};
#pragma section code_type ".fzgxpool"
f32 fzgx_pool_primer_1e0(void) { return 0.20000000298023224f; }
#pragma section code_type ".text"
const u32 fzgx_pool_table_1e4[5] = {0x430C0000,0x437A0000,0x43C80000,0x44098000,0x3EEEEEEF};
#pragma section code_type ".fzgxpool"
f64 fzgx_pool_primer_1f8(void) { return 4503599627370496.0; }
#pragma section code_type ".text"
/* 3231711232u is -5.0f, 3245342720u is -15.0f (decimal so they are not read as addresses) */
const u32 fzgx_pool_table_200[108] = {0x00000000,0x41200000,3231711232u,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0xBF000000,0x43360B61,0x41200000,0x00000000,0x41200000,3231711232u,0x00000000,0x00000000,0x00000000,0x40700000,0x40600000,0x3D4CCCCD,0x00000000,0x41200000,3231711232u,0x00000000,0x00000000,0x00000000,0x3E800000,0x00000000,0x41200000,3231711232u,0x00000000,0x00000000,0x00000000,0x40612121,0x410CB4B5,0x4128D8D9,0x439D8000,0x40000000,0x3FA66666,0x3F19999A,0x3F20A0A1,0x3F40C0C1,0x40666666,0x41100000,0x00000000,0x41200000,3231711232u,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000003,0x00020001,0x00000001,0x00020003,0x00000000,0x40A00000,3245342720u,0x00000000,0x00000000,0x00000000,0x40A6C6C7,0x00000000,0x00000000,0xBE58D8D9,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00FFFF00,0x00FFFF00,0x00FF0000,0x00FF0000,0x00FF0000,0x00FF0000,0xFFFF0000,0x43850000,0x42F00000,0x4408C000,0x432D0000,0x41B80000,0x435F0000,0x43808000,0x41A00000,0x41400000,0x42878000,0x40200000,0x3EB33333,0x3E19999A,0x41300000,0x41800000,0x00FFFF00,0x00FFFF00,0x00FF0000,0x00FF0000,0x438F0000,0x43190000,0x438A8000,0xC28E0000,0x432C0000,0x427C0000,0x40800000,0x41C00000};
#pragma section code_type ".fzgxpool"
f32 fzgx_pool_primer_3b0(void) { return 5.0f; }
#pragma section code_type ".text"
/* volatile: keeps each pooled word a real lwz from the pool instead of a folded li */
const volatile u32 fzgx_pool_table_3b4[1] = {0x00170018}; /* volatile: pool word load */
const volatile u32 fzgx_pool_table_3b8[1] = {0x0019001F}; /* volatile: pool word load */
const volatile u32 fzgx_pool_table_3bc[1] = {0xFFFFFF00}; /* volatile: pool word load */
const volatile u32 fzgx_pool_table_3c0[1] = {0xFFFF0000}; /* volatile: pool word load */
#pragma section code_type ".fzgxpool"
f32 fzgx_pool_primer_3c4(void) { return 0.10000000149011612f; }
#pragma section code_type ".text"
#pragma section code_type ".fzgxpool"
f32 fzgx_pool_primer_3c8(void) { return 127.0f; }
#pragma section code_type ".text"
#pragma section code_type ".fzgxpool"
f32 fzgx_pool_primer_3cc(void) { return -2.0f; }
#pragma section code_type ".text"
#pragma section code_type ".fzgxpool"
f32 fzgx_pool_primer_3d0(void) { return 15.0f; }
#pragma section code_type ".text"
#pragma section code_type ".fzgxpool"
f32 fzgx_pool_primer_3d4(void) { return 0.4166666567325592f; }
#pragma section code_type ".text"




extern char *lbl_1_data_21078[], *lbl_1_data_212A8[];
extern void fn_1_5233C(void *, void *);
extern void fn_1_50164(f32,f32,f32,f32,void *);
extern f32 lbl_8006D188(u32);
extern void fn_1_49410(void);
extern void fn_1_495C8(u8);
extern void fn_1_4955C(f32,f32);
extern void fn_1_4966C(f32,f32);
extern void fn_1_49514(u32 *);
extern void fn_1_496FC(f32,f32);
extern void fn_1_4954C(f32);
extern void fn_1_49738(void *);
extern void fn_1_495A0(f32);
extern void fn_1_49590(f32);
extern void fn_1_4AE0C(const char *,...);
extern void fn_1_495B0(u32);
extern void fn_1_4965C(u8);
extern void fn_1_49748(f32);
extern s16 fn_1_12C930(s16);
extern char *fn_1_14EA74(s16,char *,s16);
extern u32 fn_3_2B750(s16,s16);

void fn_3_23A1C(s16 arg0,u32 arg1,u32 arg2,s16 arg3,s32 arg4) {
 struct fn_3_23A1C_lbl_3_rodata_768 *p_lbl_3_rodata_768 = &(*(struct fn_3_23A1C_lbl_3_rodata_768 *)&lbl_3_rodata_768);
 Obj_3_bss_F0 *p_lbl_3_bss_F0 = &lbl_3_bss_F0;
 Obj_3_bss_20 *p_lbl_3_bss_20 = &lbl_3_bss_20;
 struct fn_3_23A1C_Copy88 *p_lbl_1_rodata_26F8 = &(*(struct fn_3_23A1C_Copy88 *)&lbl_1_rodata_26F8);
 s32 xBase;
 s32 x;
 s32 v3;
 s32 v4=0;
 s32 v1 = p_lbl_3_bss_F0->unk_A;
 f32 v11 = (s16)arg2 - 0.1f;
 f32 v12 = 15.0f;
 f32 v2 = 1.0f;
 f32 v13 = 5.0f;
 s32 v7=0;
 struct fn_3_23A1C_Copy88 loc_58;
 char buffer[64];
 struct { u32 a[2]; } loc_10;
 u32 color1,color2;
 v3=arg3;
 while ((s16)v4 < 4) {
  loc_10.a[0]=fzgx_pool_table_3b4[0];
  loc_10.a[1]=fzgx_pool_table_3b8[0];
  loc_58=(*(struct fn_3_23A1C_Copy88 *)&lbl_1_rodata_26F8);
  xBase=arg0;
  x=xBase+v4*v3;
  loc_58.id=0x8904;
  loc_58.x=x;
  loc_58.y=(s16)arg1;
  loc_58.z=(s16)arg2;
  loc_58.count=10;
  if(arg4==1 && (s16)v4==3) loc_58.alpha=0.2f;
  fn_1_50164(127.0f,40.0f,8.0f,8.0f,&loc_58);
  if(p_lbl_3_bss_20->unk_18==(s16)v4) {
   loc_58=(*(struct fn_3_23A1C_Copy88 *)&lbl_1_rodata_26F8);
   loc_58.id=0x8913;
   loc_58.x=x;
   loc_58.y=(s16)arg1;
   loc_58.z=v11;
   loc_58.count=10;
   loc_58.alpha=0.5f;
   if(arg4==1 && (s16)v4==3) loc_58.alpha=0.2f;
   loc_58.r=(40.0f+(40.0f*lbl_8006D188((s32)(16384.0f+(65536.0f*(lbl_801A66A8%60))/60.0f))));
   loc_58.g=(80.0f+(80.0f*lbl_8006D188((s32)(16384.0f+(65536.0f*(lbl_801A66A8%60))/60.0f))));
   loc_58.b=(80.0f+(80.0f*lbl_8006D188((s32)(16384.0f+(65536.0f*(lbl_801A66A8%60))/60.0f))));
   fn_1_50164(127.0f,40.0f,7.0f,7.0f,&loc_58);
  }
  fn_1_49410();
  fn_1_495C8(1);
  switch(p_lbl_3_bss_F0->unk_A) {
  case 5: default: fn_1_4955C(0.5416666865348816f,0.5416666865348816f); break;
  case 0: fn_1_4955C(0.4583333432674408f,0.5416666865348816f); break;
  }
  fn_1_4966C(-2.0f,0.0f);
  color1=fzgx_pool_table_3bc[0];
  fn_1_49514(&color1);
  fn_1_496FC(loc_58.x,loc_58.y-v12);
  fn_1_4954C(loc_58.z-v2);
  fn_1_49738(fn_1_5233C);
  if(arg4==1 && (s16)v4==3) fn_1_495A0(0.2f);
  switch(p_lbl_3_bss_F0->unk_A) {
  case 0: default: fn_1_49590(0.5f); break;
  case 5: break;
  }
  fn_1_4AE0C((char *)fn_3_2B750(((s16 *)loc_10.a)[v4],v1));
  fn_1_49410();
  fn_1_495C8(1);
  fn_1_495B0(0x80000000);
  fn_1_4965C(2);
  fn_1_4955C(0.4166666567325592f,0.5f);
  color2=fzgx_pool_table_3c0[0];
  fn_1_49514(&color2);
  fn_1_496FC(loc_58.x,(v13+loc_58.y)-v2);
  fn_1_4954C(loc_58.z-v2);
  fn_1_49738(fn_1_5233C);
  fn_1_49748(1.0f);
  if(arg4==1 && (s16)v4==3) fn_1_495A0(0.2f);
  switch(p_lbl_3_bss_F0->unk_A) {
  case 0: default: fn_1_49590(0.5f); break;
  case 5: break;
  }
  if((s16)v4==3) {
   s16 id=*(s16 *)((u8 *)p_lbl_3_bss_20+0xce);
   switch(p_lbl_3_bss_F0->unk_A) {
   case 5: fn_1_4AE0C((char *)&lbl_3_data_4B70,lbl_1_data_21078[fn_1_12C930(id)]); break;
   default: fn_1_4AE0C((char *)&lbl_3_data_4B70,lbl_1_data_212A8[fn_1_12C930(id)]); break;
   }
  } else {
   fn_1_4AE0C((char *)lbl_3_data_4B84,fn_1_14EA74(((s16 (*)[8])&lbl_3_bss_6D8C0)[((u8 *)p_lbl_3_bss_20)[v4*8]][0],buffer,v1));
  }
  v7+=v3;
  v4++;
 }
}
/* fzgx:end fn_3_23A1C */

/* fzgx:begin fn_3_2406C noprologue */
#include "types.h"


extern void fn_80074188(s16, s16, s16, s16);

void fn_3_2406C(void) {
    fn_80074188((*(s16 (*)[4])&lbl_3_bss_A2460)[0], (*(s16 (*)[4])&lbl_3_bss_A2460)[1],
                (*(s16 (*)[4])&lbl_3_bss_A2460)[2], (*(s16 (*)[4])&lbl_3_bss_A2460)[3]);
}
/* fzgx:end fn_3_2406C */

/* fzgx:begin fn_3_240A4 noprologue */
#include "types.h"

extern void fn_80074188(s16, s16, s16, s16);

void fn_3_240A4(void) {
    fn_80074188((*(s16 (*)[21])&lbl_3_bss_A248C)[0], (*(s16 (*)[21])&lbl_3_bss_A248C)[1],
                (*(s16 (*)[21])&lbl_3_bss_A248C)[2], (*(s16 (*)[21])&lbl_3_bss_A248C)[3]);
}
/* fzgx:end fn_3_240A4 */

/* fzgx:begin fn_3_240DC noprologue */
#include "types.h"


extern void fn_80074188(s16, s16, s16, s16);
extern void fn_1_5233C(void *, void *);

void fn_3_240DC(void *arg0, void *arg1) {
    fn_80074188((*(s16 (*)[4])&lbl_3_bss_A2460)[0],
                (*(s16 (*)[4])&lbl_3_bss_A2460)[1],
                (*(s16 (*)[4])&lbl_3_bss_A2460)[2],
                (*(s16 (*)[4])&lbl_3_bss_A2460)[3]);
    fn_1_5233C(arg0, arg1);
}
/* fzgx:end fn_3_240DC */

/* fzgx:begin fn_3_24138 noprologue */
#include "types.h"
#include "rel/customize/globals.h"
#include "rel/customize/toolkit.h"


extern u32 lbl_801A6410;
extern void fn_1_46B4(u32, u32, u8 *, int);
extern const f32 lbl_3_rodata_740;
extern void fn_3_1ABD8(void *arg0, s16 x1, s16 y1, s16 x2, s16 y2, u32 *value);
extern void fn_3_1B130(void *, s16, s16, u32 *);
extern void fn_3_149AC(void);
extern void fn_3_1BA20(void *target, s16 x, s16 y, s16 z, s16 w, s32 *value);
extern void fn_3_1BF08(void *, s16, s16, s16, s16, u32 *);
extern u8 lbl_3_bss_A2458[8];
extern void fn_3_BD98(void);
extern void fn_3_BEF0(void);
extern void fn_3_BE88(void);
extern void fn_3_156A8(void);
extern void fn_80074188(s16, s16, s16, s16);
extern void fn_1_5233C(void *, void *);
extern struct fn_3_1A1D8_lbl_1_bss_9F8 lbl_1_bss_9F8;
extern u8 lbl_1_bss_38460[0x54];
extern u8 lbl_1_bss_7F0C0[];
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
extern void fn_3_15240(void *, s32, s16, u16, s32, s16);
extern s32 lbl_1_data_416B8[][3];
extern char *fn_1_7F49C(s16, s16, char *);
extern void fn_3_240A4(void);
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
extern u32 fn_1_F8DC4(s16, s16, void *);
extern char *fn_1_F8E30(s16, s16, char *);
extern s16 lbl_1_bss_962;
extern u32 strlen(const char *);
extern f32 fn_1_4B040(const char *);
extern s16 lbl_3_bss_20844;

#include "font.h"

struct fn_3_24138_Color { u8 r, g, b, a; };
struct fn_3_24138_Copy88 {
    u32 id;
    f32 x, y, z, scale_x, scale_y;
    u32 unk_18[5];
    f32 alpha;
    u32 flags;
    u32 unk_34;
    struct fn_3_24138_Color color;
    u32 unk_3C[7];
};




extern u16 fn_1_A5DB0(void);
extern void fn_1_50190(void *, f32, f32, f32, f32, f32, f32);
extern void fn_1_49410(void);
extern void fn_1_495B0(u32);
extern void fn_1_4965C(u8);
extern void fn_1_4955C(f32, f32);
extern void fn_1_496FC(f32, f32);
extern void fn_1_4954C(f32);
extern void fn_1_5233C(void *, void *);
extern void fn_1_49738(void *);
extern void fn_1_49748(f32);
extern void fn_1_49514(void *);
extern char *fn_1_14EEC4(s16, void *, s16);
extern void fn_1_4AE0C(const char *, ...);
extern f32 lbl_8006D188(u32);
extern char *fn_1_14EA74(s16, void *, s16);
extern char *fn_1_14EE00(s16, void *, s16);
extern u32 fn_3_2B750(s16, s16);
extern void fn_3_7A08(s16 *, s16 *, int);
extern void fn_3_240DC(void *, void *);

/* Literal-pool primer: reproduces the TU's .rodata pool ahead of this
   function (other functions' literals and aggregate initializers). */
#pragma section code_type ".fzgxpool"
void fzgx_pool_00(void) {
    struct { u32 w[7]; } b = { 0x3F333333, 0xFFFFFF00, 0xFFFF0000, 0xFF000000, 0x0000FF00, 0xFFF200FF, 0xFFFF0000 };
    fn_1_49514(&b);
    fn_1_4954C(0.4583333432674408f);
}
void fzgx_pool_01(void) {
    struct { u32 w[22]; } b = { 0x438E0000, 0x43A48000, 0x42C80000, 0x3F6AAAAB, 0x43B40000, 0x3F0AAAAB, 0x43DC8000, 0x43A60000,
        0x43AC8000, 0x43B30000, 0x3EF99999, 0x43C58000, 0x43A58000, 0x43B38000, 0x43A00000, 0x43B50000,
        0x43480000, 0x43A18000, 0x43BE8000, 0x41500000, 0x3C008081, 0x40C00000 };
    fn_1_49514(&b);
    fn_1_4954C(7.0f);
}
void fzgx_pool_02(s32 a) {
    struct { u32 w[6]; } b = { 0x3E189899, 0x3E048485, 0x43040000, 0x43160000, 0x3F4CCCCD, 0x3E99999A };
    fn_1_49514(&b);
    fn_1_4954C(a);
}
void fzgx_pool_03(void) {
    struct { u32 w[52]; } b = {
        0x00004A00, 0x00005400, 0x00003800, 0x00003E00, 0x00003700, 0x00005500, 0x00003000, 0x00003500,
        0x00003A00, 0x00004000, 0x00004400, 0x00005000, 0x00003300, 0x00002E00, 0x00003100, 0x00004F00,
        0x00003900, 0x00003D00, 0x00004C00, 0x00003F00, 0x00004800, 0x00005200, 0x00004500, 0x00005300,
        0x00003C00, 0x00005600, 0x00004300, 0x00004200, 0x00003200, 0x00002F00, 0x00003400, 0x00003600,
        0x00004D00, 0x00004600, 0x00004100, 0x00005100, 0x00004E00, 0x00004700, 0x00003B00, 0x00004B00,
        0x00004900, 0xFFF200FF, 0xFFFF0000, 0x43BE0000, 0x43A70000, 0x3ED00000, 0, 0,
        0, 0, 0, 0 };
    fn_1_49514(&b);
    fn_1_4954C(480.0f);
}
void fzgx_pool_04(void) {
    struct { u32 w[5]; } b = { 0x44200000, 0x42780000, 0x3FABABAC, 0x41000000, 0x3E000000 };
    fn_1_49514(&b);
    fn_1_4954C(1.0f);
    fn_1_4954C(0.5f);
}
void fzgx_pool_05(void) {
    struct { u32 w[2]; } b = { 0x43570000, 0x40400000 };
    fn_1_49514(&b);
    fn_1_4954C(180.0f);
}
void fzgx_pool_06(void) {
    struct { u32 w[4]; } b = { 0x42B40000, 0x43700000, 0x42300000, 0x42B3CCCD };
    fn_1_49514(&b);
    fn_1_4954C(40.0f);
    fn_1_4954C(16384.0f);
    fn_1_4954C(65536.0f);
    fn_1_4954C(60.0f);
    fn_1_4954C(80.0f);
}
void fzgx_pool_07(void) {
    struct { u32 w[7]; } b = { 0x43E60000, 0x3F2AAAAB, 0x3F1B9B9C, 0xC0400000, 0x00000000, 0x3F1E9E9F, 0x3F018182 };  /* fzgx-allow: A1 retail data bytes */
    fn_1_49514(&b);
    fn_1_4954C(216.0f);
}
void fzgx_pool_08(void) {
    struct { u32 w[2]; } b = { 0x3E4CCCCD, 0x430C0000 };
    fn_1_49514(&b);
    fn_1_4954C(250.0f);
}
void fzgx_pool_09(u32 a) {
    struct { u32 w[3]; } b = { 0x43C80000, 0x44098000, 0x3EEEEEEF };
    fn_1_49514(&b);
    fn_1_4954C(a);
}
void fzgx_pool_10(void) {
    struct { u32 w[10]; } b = { 0x00000000, 0x41200000, 0xC0A00000, 0, 0, 0, 0, 0, 0, 0xBF000000 };  /* fzgx-allow: A1 retail data bytes */
    fn_1_49514(&b);
    fn_1_4954C(182.04444885253906f);
    fn_1_4954C(10.0f);
}
void fzgx_pool_11(void) {
    struct { u32 w[73]; } b = {
        0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000, 0x40700000, 0x40600000,  /* fzgx-allow: A1 retail data bytes */
        0x3D4CCCCD, 0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000, 0x3E800000,  /* fzgx-allow: A1 retail data bytes */
        0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000, 0x40612121, 0x410CB4B5,  /* fzgx-allow: A1 retail data bytes */
        0x4128D8D9, 0x439D8000, 0x40000000, 0x3FA66666, 0x3F19999A, 0x3F20A0A1, 0x3F40C0C1, 0x40666666,
        0x41100000, 0x00000000, 0x41200000, 0xC0A00000, 0, 0, 0, 0,  /* fzgx-allow: A1 retail data bytes */
        0x00000000, 0x00000000, 0x00000003, 0x00020001, 0x00000001, 0x00020003, 0x00000000, 0x40A00000,
        0xC1700000, 0x00000000, 0x00000000, 0x00000000, 0x40A6C6C7, 0x00000000, 0x00000000, 0xBE58D8D9,  /* fzgx-allow: A1 retail data bytes */
        0, 0, 0, 0, 0x00000000, 0x00000000, 0x00FFFF00, 0x00FFFF00,
        0x00FF0000, 0x00FF0000, 0x00FF0000, 0x00FF0000, 0xFFFF0000, 0x43850000, 0x42F00000, 0x4408C000,
        0x432D0000 };
    fn_1_49514(&b);
    fn_1_4954C(23.0f);
}
void fzgx_pool_12(void) {
    struct { u32 w[5]; } b = { 0x435F0000, 0x43808000, 0x41A00000, 0x41400000, 0x42878000 };
    fn_1_49514(&b);
    fn_1_4954C(2.5f);
    fn_1_4954C(0.35f);
    fn_1_4954C(0.15f);
    fn_1_4954C(11.0f);
}
void fzgx_pool_13(void) {
    struct { u32 w[19]; } b = { 0x41800000,
        0x00FFFF00, 0x00FFFF00, 0x00FF0000, 0x00FF0000, 0x438F0000, 0x43190000, 0x438A8000, 0xC28E0000,
        0x432C0000, 0x427C0000, 0x40800000, 0x41C00000, 0x40A00000, 0x00170018, 0x0019001F, 0xFFFFFF00,
        0xFFFF0000, 0x3DCCCCCD };
    fn_1_49514(&b);
    fn_1_4954C(127.0f);
}
void fzgx_pool_14(void) {
    struct { u32 w[3]; } b = { 0xC0000000, 0x41700000, 0x3ED55555 };  /* fzgx-allow: A1 retail data bytes */
    fn_1_49514(&b);
}
#pragma section code_type ".text"

static inline void fn_3_24138_print_weight(const char *format, const s32 *value) {
    union {
        s32 value;
        struct { signed int high : 16; signed int low : 16; } halves;
    } converted;
    converted.value = *value;
    fn_1_4AE0C(format, converted.halves.low);
}

void fn_3_24138(u32 arg0, u32 arg1, u32 arg2) {
    Obj_3_bss_F0 *p_lbl_3_bss_F0;
    s16 v0;
    f32 v5;
    s16 first, last;
    struct { char chars[64]; } text;
    struct fn_3_24138_Copy88 packet;
    Obj_3_bss_20 *category_state;
    Obj_3_bss_20 *menu;
    Obj_3_bss_6D8C0 *entries;
    f32 scroll, row_y;
    s32 i;
    s16 item;
    s32 weight;
    s16 kind;
    f32 wave;
    p_lbl_3_bss_F0 = (Obj_3_bss_F0 *)&lbl_3_bss_F0;
    v0 = p_lbl_3_bss_F0->unk_A;
    v5 = fn_1_A5DB0() / 480.0f;
    lbl_3_bss_A2460.unk_0 = 38;
    lbl_3_bss_A2460.unk_2 = 161.0f * v5;
    lbl_3_bss_A2460.unk_4 = 260;
    lbl_3_bss_A2460.unk_6 = 127.0f * v5;
    packet = (*(struct fn_3_24138_Copy88 *)&lbl_1_rodata_26F8);
    packet.id = 0x8921;
    packet.x = (s16)arg0;
    packet.y = (s16)arg1;
    packet.z = (s16)arg2;
    packet.flags = 10;
    fn_1_50190(&packet, 278.0f, 184.0f, 7.0f, 7.0f, 23.0f, 7.0f);
    category_state = (Obj_3_bss_20 *)&lbl_3_bss_20;
    if (category_state->unk_18 != 4) {
        fn_1_49410();
        fn_1_495B0(0x80000000);
        fn_1_4965C(2);
        fn_1_4955C(0.4583333432674408f, 0.4583333432674408f);
        fn_1_496FC(47.0f, 127.0f);
        fn_1_4954C(10.0f);
        fn_1_49738(fn_1_5233C);
        fn_1_49748(1.0f);
        {
            struct fn_3_24138_Color color0 = {25, 255, 25, 0};
            fn_1_49514(&color0);
        }
        fn_1_4AE0C((char *)lbl_3_data_4B84, fn_1_14EEC4(category_state->unk_18, &text, v0));
        fn_1_49410();
        fn_1_495B0(0x80000000);
        fn_1_4965C(2);
        fn_1_4955C(0.4583333432674408f, 0.4583333432674408f);
        switch (p_lbl_3_bss_F0->unk_A) {
        case 5: default: fn_1_496FC(216.0f, 127.0f); break;
        case 0: fn_1_496FC(197.0f, 127.0f); break;
        }
        fn_1_4954C(10.0f);
        fn_1_49738(fn_1_5233C);
        fn_1_49748(1.0f);
        {
            struct fn_3_24138_Color color1 = {25, 255, 25, 0};
            fn_1_49514(&color1);
        }
        fn_1_4AE0C((char *)fn_3_2B750(32, v0));
        fn_1_49410();
        fn_1_495B0(0x80000000);
        fn_1_4965C(2);
        fn_1_4955C(0.4583333432674408f, 0.4583333432674408f);
        switch (p_lbl_3_bss_F0->unk_A) {
        case 5: default: fn_1_496FC(269.0f, 127.0f); break;
        case 0: fn_1_496FC(250.0f, 127.0f); break;
        }
        fn_1_4954C(10.0f);
        fn_1_49738(fn_1_5233C);
        fn_1_49748(1.0f);
        {
            struct fn_3_24138_Color color2 = {25, 255, 25, 0};
            fn_1_49514(&color2);
        }
        fn_1_4AE0C((char *)fn_3_2B750(33, v0));
    }
    fn_3_7A08(&first, &last, 6);
    if (first > 0) {
        struct fn_3_24138_Color cyan = {0, 255, 255, 0};
        packet = (*(struct fn_3_24138_Copy88 *)&lbl_1_rodata_26F8);
        packet.id = 0x890D;
        packet.x = 181.0f;
        packet.y = 152.0f;
        packet.z = 10.0f;
        packet.flags = 10;
        packet.color = cyan;
        if ((lbl_3_bss_F0.unk_24 & 0x80000000) && (lbl_3_bss_F0.unk_24 & 0x08000000) && lbl_3_bss_F0.unk_2C < 0) {
            wave = lbl_8006D188((s32)(182.04444885253906f * (180.0f * ((f32)lbl_3_bss_F0.unk_2A / lbl_3_bss_F0.unk_2C))));
            packet.scale_x *= 1.0f + 0.5f * wave;
            packet.scale_y *= 1.0f + 0.5f * wave;
            packet.alpha = 1.0f - 0.5f * wave;
        }
        fn_1_4F734((FontDrawPacket *)&packet);
    }
    if (last < *(&lbl_3_bss_20.unk_20 + category_state->unk_18 * 27) - 1) {
        struct fn_3_24138_Color cyan = {0, 255, 255, 0};
        packet = (*(struct fn_3_24138_Copy88 *)&lbl_1_rodata_26F8);
        packet.id = 0x890D;
        packet.x = 181.0f;
        packet.y = 297.0f;
        packet.z = 10.0f;
        packet.flags = 0x10000A;
        packet.color = cyan;
        if ((lbl_3_bss_F0.unk_24 & 0x80000000) && (lbl_3_bss_F0.unk_24 & 0x08000000) && lbl_3_bss_F0.unk_2C > 0) {
            wave = lbl_8006D188((s32)(182.04444885253906f * (180.0f * ((f32)lbl_3_bss_F0.unk_2A / lbl_3_bss_F0.unk_2C))));
            packet.scale_x *= 1.0f + 0.5f * wave;
            packet.scale_y *= 1.0f + 0.5f * wave;
            packet.alpha = 1.0f - 0.5f * wave;
        }
        fn_1_4F734((FontDrawPacket *)&packet);
    }
    menu = (Obj_3_bss_20 *)&lbl_3_bss_20;
    scroll = 23.0f * (f32)*(s16 *)((u8 *)menu + 0xC4);
    for (i = 0; (s16)i < ((Obj_3_bss_20 *)((u8 *)menu + category_state->unk_18 * 0x36))->unk_20; i++) {
        entries = (Obj_3_bss_6D8C0 *)&lbl_3_bss_6D8C0;
        item = *(&((Obj_3_bss_20 *)((u8 *)menu + category_state->unk_18 * 0x36))->unk_22 + i);
        kind = ((Obj_3_bss_6D8C0 *)((u8 *)entries + item * 16))->unk_8;
        weight = ((Obj_3_bss_6D8C0 *)((u8 *)entries + item * 16))->unk_4;
        if (item == *((u8 *)menu + category_state->unk_18 * 8)) {
            packet = (*(struct fn_3_24138_Copy88 *)&lbl_1_rodata_26F8);
            packet.id = 0x891E;
            packet.x = (s16)arg0 - 137;
            packet.y = scroll + ((s16)arg1 - 57 + i * 23);
            packet.z = 11.0f;
            packet.scale_x *= 34.25f;
            packet.scale_y *= 2.5f;
            packet.color.r = (40.0f + (40.0f * lbl_8006D188((s32)(16384.0f + (65536.0f * (lbl_801A66A8 % 60) / 60.0f)))));
            packet.color.g = (80.0f + (80.0f * lbl_8006D188((s32)(16384.0f + (65536.0f * (lbl_801A66A8 % 60) / 60.0f)))));
            packet.color.b = (80.0f + (80.0f * lbl_8006D188((s32)(16384.0f + (65536.0f * (lbl_801A66A8 % 60) / 60.0f)))));
            packet.alpha = 0.35f + (0.15f * lbl_8006D188((s32)(16384.0f + (65536.0f * (lbl_801A66A8 % 60) / 60.0f))));
            fn_1_4F734((FontDrawPacket *)&packet);
        }
        fn_1_49410();
        fn_1_495B0(0x80000000);
        fn_1_4965C(2);
        fn_1_4955C(0.4583333432674408f, 0.4583333432674408f);
        row_y = scroll + (161 + i * 23);
        fn_1_496FC(38.0f, row_y);
        fn_1_4954C(10.0f);
        fn_1_49738(fn_3_240DC);
        fn_1_49748(1.0f);
        fn_1_4AE0C((char *)lbl_3_data_4B84, fn_1_14EA74(item, &text, v0));
        fn_1_49410();
        fn_1_495B0(0x80000000);
        fn_1_4965C(2);
        fn_1_4955C(0.4583333432674408f, 0.4583333432674408f);
        fn_1_496FC(198.0f, row_y);
        fn_1_4954C(10.0f);
        fn_1_49738(fn_3_240DC);
        fn_1_49748(1.0f);
        fn_1_4AE0C((char *)&lbl_3_data_4B98, (s16)(s64)weight);
        fn_1_49410();
        fn_1_495B0(0x80000000);
        fn_1_4965C(2);
        fn_1_4955C(0.4583333432674408f, 0.4583333432674408f);
        fn_1_496FC(276.0f, row_y);
        fn_1_4954C(10.0f);
        fn_1_49738(fn_3_240DC);
        fn_1_49748(1.0f);
        {
            struct fn_3_24138_Color color3 = {255, 255, 0, 0};
            fn_1_49514(&color3);
        }
        fn_1_4AE0C((char *)lbl_3_data_4B84, fn_1_14EE00(kind, &text, v0));
    }
}
/* fzgx:end fn_3_24138 */

/* fzgx:begin fn_3_24BC0 */



struct fn_3_24BC0_Copy88 { u32 a[22]; };
struct fn_3_24BC0_Copy176 { u32 a[44]; };

const u32 fzgx_pool_lbl_3_rodata_768[38] = {0x3F333333,0xFFFFFF00,0xFFFF0000,0xFF000000,0x0000FF00,0xFFF200FF,0xFFFF0000,0x3EEAAAAB,0x438E0000,0x43A48000,0x42C80000,0x3F6AAAAB,0x43B40000,0x3F0AAAAB,0x43DC8000,0x43A60000,0x43AC8000,0x43B30000,0x3EF99999,0x43C58000,0x43A58000,0x43B38000,0x43A00000,0x43B50000,0x43480000,0x43A18000,0x43BE8000,0x41500000,0x3C008081,0x40C00000,0x40E00000,0x3E189899,0x3E048485,0x43040000,0x43160000,0x3F4CCCCD,0x3E99999A,0x00000000};
#pragma section code_type ".fzgxpool"
f64 fzgx_pool_98(void) { return 4503601774854144.0; }
const u32 fzgx_pool_pool_a0[58] = {0x00004A00,0x00005400,0x00003800,0x00003E00,0x00003700,0x00005500,0x00003000,0x00003500,0x00003A00,0x00004000,0x00004400,0x00005000,0x00003300,0x00002E00,0x00003100,0x00004F00,0x00003900,0x00003D00,0x00004C00,0x00003F00,0x00004800,0x00005200,0x00004500,0x00005300,0x00003C00,0x00005600,0x00004300,0x00004200,0x00003200,0x00002F00,0x00003400,0x00003600,0x00004D00,0x00004600,0x00004100,0x00005100,0x00004E00,0x00004700,0x00003B00,0x00004B00,0x00004900,0xFFF200FF,0xFFFF0000,0x43BE0000,0x43A70000,0x3ED00000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x43F00000,0x44200000,0x42780000,0x3FABABAC,0x41000000,0x3E000000};
f32 fzgx_pool_188(void) { return 1.0f; }
const u32 fzgx_pool_pool_18c[134] = {0x3F000000,0x43570000,0x40400000,0x43340000,0x42B40000,0x43700000,0x42300000,0x42B3CCCD,0x42200000,0x46800000,0x47800000,0x42700000,0x42A00000,0x43E60000,0x3F2AAAAB,0x3F1B9B9C,3225419776U,0x00000000,0x3F1E9E9F,0x3F018182,0x43580000,0x3E4CCCCD,0x430C0000,0x437A0000,0x43C80000,0x44098000,0x3EEEEEEF,0x43300000,0x00000000,0x00000000,0x41200000,3231711232U,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0xBF000000,0x43360B61,0x41200000,0x00000000,0x41200000,3231711232U,0x00000000,0x00000000,0x00000000,0x40700000,0x40600000,0x3D4CCCCD,0x00000000,0x41200000,3231711232U,0x00000000,0x00000000,0x00000000,0x3E800000,0x00000000,0x41200000,3231711232U,0x00000000,0x00000000,0x00000000,0x40612121,0x410CB4B5,0x4128D8D9,0x439D8000,0x40000000,0x3FA66666,0x3F19999A,0x3F20A0A1,0x3F40C0C1,0x40666666,0x41100000,0x00000000,0x41200000,3231711232U,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000003,0x00020001,0x00000001,0x00020003,0x00000000,0x40A00000,3245342720U,0x00000000,0x00000000,0x00000000,0x40A6C6C7,0x00000000,0x00000000,0xBE58D8D9,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00FFFF00,0x00FFFF00,0x00FF0000,0x00FF0000,0x00FF0000,0x00FF0000,0xFFFF0000,0x43850000,0x42F00000,0x4408C000,0x432D0000,0x41B80000,0x435F0000,0x43808000,0x41A00000,0x41400000,0x42878000,0x40200000,0x3EB33333,0x3E19999A,0x41300000,0x41800000,0x00FFFF00,0x00FFFF00,0x00FF0000,0x00FF0000,0x438F0000,0x43190000,0x438A8000,0xC28E0000,0x432C0000};
f32 fzgx_pool_3a4(void) { return 63.0f; }
const u32 fzgx_pool_pool_3a8[31] = {0x40800000,0x41C00000,0x40A00000,0x00170018,0x0019001F,0xFFFFFF00,0xFFFF0000,0x3DCCCCCD,0x42FE0000,3221225472U,0x41700000,0x3ED55555,0x19FF1900,0x19FF1900,0x19FF1900,0x00FFFF00,0x00FFFF00,0xFFFF0000,0x43210000,0x438B0000,0x43380000,0x423C0000,0x43450000,0x43868000,0x43350000,0x43180000,0x43948000,0x42090000,0x42180000,0x43460000,0x438A0000};
const u32 fzgx_pool_pool_424[1] = {0x00FFFF00};
const u32 fzgx_pool_pool_428[1] = {0x00FFFF00};
const u32 fzgx_pool_pool_42c[1] = {0x00FFFF00};
const u32 fzgx_pool_pool_430[1] = {0x00FFFF00};
const struct fn_3_24BC0_Copy176 fzgx_pool_pool_434 = {{0x00006500,0x00006D00,0x00008000,0x00005800,0x00006900,0x00007500,0x00006400,0x00007400,0x00006300,0x00006C00,0x00005A00,0x00006E00,0x00008200,0x00006B00,0x00007900,0x00006800,0x00006A00,0x00005900,0x00006F00,0x00005700,0x00007200,0x00007E00,0x00007300,0x00007100,0x00005B00,0x00008100,0x00006200,0x00007A00,0x00005D00,0x00007C00,0x00005C00,0x00006100,0x00006000,0x00005E00,0x00007F00,0x00005F00,0x00007700,0x00007000,0x00007600,0x00007800,0x00007D00,0x00006700,0x00007B00,0x00006600}};
const u32 fzgx_pool_pool_4e4[1] = {0x00FFFF00};
const u32 fzgx_pool_pool_4e8[1] = {0x00FFFF00};
const u32 fzgx_pool_pool_4ec[1] = {0x00FFFF00};
f32 fzgx_pool_4f0(void) { return 0.75f; }
f32 fzgx_pool_4f4(void) { return 37.0f; }
f32 fzgx_pool_4f8(void) { return 74.0f; }
f32 fzgx_pool_4fc(void) { return 26.0f; }
f32 fzgx_pool_500(void) { return 70.0f; }
#pragma section code_type ".text"


#define PF(n) (*(f32 *)&packet.a[(n)/4])
#define PW(n) (packet.a[(n)/4])
#define RF(n) (*(f32 *)(p_lbl_3_rodata_768+(n)))
#define RW(n) (*(u32 *)(p_lbl_3_rodata_768+(n)))

static inline f32 fn_3_24BC0_float(s16 value) { return value; }

static inline s32 fn_3_24BC0_number(s16 arg) {
    return arg==30 ? 0 : (arg>30 ? arg : arg+1);
}

static inline void fn_3_24BC0_digits(FontDrawPacket *packet, u32 code, s32 number, int tens) {
    s16 digit = tens ? number/10 : number%10;
    fn_1_5158C(packet, code, (digit%10), (digit/10));
}

void fn_3_24BC0(s16 arg0, u32 arg1, u32 arg2, u32 arg3, f32 arg4, f32 arg5, f32 arg6) {
    u8 *p_lbl_3_rodata_768;
    s32 number;
    s16 digit;
    s16 i;
    f32 y;
    f32 ratio;
    u32 color;
    char buffer[64];
    struct fn_3_24BC0_Copy88 packet;
    struct fn_3_24BC0_Copy176 table;
    p_lbl_3_rodata_768 = (u8 *)&fzgx_pool_lbl_3_rodata_768;
    packet = *(struct fn_3_24BC0_Copy88 *)&lbl_1_rodata_26F8;
    PW(0)=0x8919;
    PF(4)=(s16)arg1; PF(8)=(s16)arg2; PF(12)=(s16)arg3;
    PF(0x2c)=arg4; PW(0x30)=0x0400000f; (*(void (**)(void))&PW(0x50))=fn_3_2406C;
    PW(0x38)=fzgx_pool_pool_424[0]; PF(0x10)*=arg5; PF(0x14)*=arg5;
    fn_1_4F734((FontDrawPacket *)&packet);
    packet = *(struct fn_3_24BC0_Copy88 *)&lbl_1_rodata_26F8;
    PW(0)=0x8919;
    PF(4)=(s16)arg1; PF(8)=(s16)arg2; PF(12)=(s16)arg3;
    PF(0x2c)=arg4; PW(0x30)=0x0408000d; (*(void (**)(void))&PW(0x50))=fn_3_2406C;
    PW(0x38)=fzgx_pool_pool_428[0]; PF(0x10)*=arg5; PF(0x14)*=arg5;
    fn_1_4F734((FontDrawPacket *)&packet);
    packet = *(struct fn_3_24BC0_Copy88 *)&lbl_1_rodata_26F8;
    PW(0)=0x8919;
    PF(4)=(s16)arg1; PF(8)=(s16)arg2; PF(12)=(s16)arg3;
    PF(0x2c)=arg4; PW(0x30)=0x04100007; (*(void (**)(void))&PW(0x50))=fn_3_2406C;
    PW(0x38)=fzgx_pool_pool_42c[0]; PF(0x10)*=arg5; PF(0x14)*=arg5;
    fn_1_4F734((FontDrawPacket *)&packet);
    packet = *(struct fn_3_24BC0_Copy88 *)&lbl_1_rodata_26F8;
    PW(0)=0x8919;
    PF(4)=(s16)arg1; PF(8)=(s16)arg2; PF(12)=(s16)arg3;
    PF(0x2c)=arg4; PW(0x30)=0x04180005; (*(void (**)(void))&PW(0x50))=fn_3_2406C;
    PW(0x38)=fzgx_pool_pool_430[0]; PF(0x10)*=arg5; PF(0x14)*=arg5;
    fn_1_4F734((FontDrawPacket *)&packet);
    table = fzgx_pool_pool_434;
    packet = *(struct fn_3_24BC0_Copy88 *)&lbl_1_rodata_26F8;
    PW(0)=table.a[fn_1_12C930(arg0)];
    PF(4)=(s16)arg1; PF(8)=(s16)arg2; PF(12)=(s16)arg3-1;
    PF(0x2c)=arg4; PW(0x30)=0x0400000a; (*(void (**)(void))&PW(0x50))=fn_3_2406C;
    PF(0x10)*=0.75f; PF(0x14)*=0.75f;
    PF(0x10)*=arg6; PF(0x14)*=arg6;
    fn_1_4F734((FontDrawPacket *)&packet);
    number=fn_3_24BC0_number(arg0);
    packet = *(struct fn_3_24BC0_Copy88 *)&lbl_1_rodata_26F8;
    PW(0)=0x891a;
    PF(4)=fn_3_24BC0_float(arg1)-(37.0f*arg5);
    y=fn_3_24BC0_float(arg2)-(74.0f*arg5);
    PF(8)=y; PF(12)=fn_3_24BC0_float(arg3);
    PF(0x2c)=arg4; PW(0x30)=0x04000005; (*(void (**)(void))&PW(0x50))=fn_3_2406C;
    PW(0x38)=fzgx_pool_pool_4e4[0]; PF(0x10)*=arg5; PF(0x14)*=arg5;
    fn_1_51564(0,0,12,16,10,1);
    fn_3_24BC0_digits((FontDrawPacket *)&packet,PW(0),number,1);
    fn_1_4F734((FontDrawPacket *)&packet);
    number=fn_3_24BC0_number(arg0);
    packet = *(struct fn_3_24BC0_Copy88 *)&lbl_1_rodata_26F8;
    PW(0)=0x891a;
    PF(4)=(s16)arg1-(26.0f*arg5); PF(8)=y; PF(12)=(s16)arg3;
    PF(0x2c)=arg4; PW(0x30)=0x04000005; (*(void (**)(void))&PW(0x50))=fn_3_2406C;
    PW(0x38)=fzgx_pool_pool_4e8[0]; PF(0x10)*=arg5; PF(0x14)*=arg5;
    fn_1_51564(0,0,12,16,10,1);
    fn_3_24BC0_digits((FontDrawPacket *)&packet,PW(0),number,0);
    fn_1_4F734((FontDrawPacket *)&packet);
    if (lbl_1_bss_962 != 93) {
        fn_1_49410(); fn_1_494DC(9); fn_1_495C8(1);
        fn_1_496FC((s16)arg1,(s16)arg2+(63.0f*arg5));
        fn_1_4954C((s16)arg3);
        fn_1_4962C(); fn_1_495A0(arg4);
        color=fzgx_pool_pool_4ec[0]; fn_1_49514(&color); fn_1_49738( (u32)(void *)(fn_3_2406C));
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
        fn_1_4AE0C((const char *)&lbl_3_data_4B70,buffer);
    }
}
/* fzgx:end fn_3_24BC0 */

/* fzgx:begin fn_3_255DC noprologue */
#include "types.h"
#include "rel/customize/globals.h"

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

#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") static void fzgx_pool_prime1(fn_3_255DC_Rgba *o) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    { fn_3_255DC_Rgba c = {0x3F, 0x33, 0x33, 0x33}; *o++ = c; }
}
static const u32 fzgx_pool_table2[21] = {0xFFFFFF00, 0xFFFF0000, 0xFF000000, 0x0000FF00, 0xFFF200FF, 0xFFFF0000, 0x3EEAAAAB, 0x438E0000, 0x43A48000, 0x42C80000, 0x3F6AAAAB, 0x43B40000, 0x3F0AAAAB, 0x43DC8000, 0x43A60000, 0x43AC8000, 0x43B30000, 0x3EF99999, 0x43C58000, 0x43A58000, 0x43B38000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep2(void) { const u32 *volatile cp; cp = fzgx_pool_table2; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime3(fn_3_255DC_Rgba *o) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 320.0f;
}
static const u32 fzgx_pool_table4[1] = {0x43B50000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep4(void) { const u32 *volatile cp; cp = fzgx_pool_table4; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime5(fn_3_255DC_Rgba *o) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 200.0f;
}
static const u32 fzgx_pool_table6[4] = {0x43A18000, 0x43BE8000, 0x41500000, 0x3C008081};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep6(void) { const u32 *volatile cp; cp = fzgx_pool_table6; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime7(fn_3_255DC_Rgba *o) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 6.0f;
    s = 7.0f;
}
static const u32 fzgx_pool_table8[5] = {0x3E189899, 0x3E048485, 0x43040000, 0x43160000, 0x3F4CCCCD};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep8(void) { const u32 *volatile cp; cp = fzgx_pool_table8; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime9(fn_3_255DC_Rgba *o) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.3f;
}
static const u32 fzgx_pool_table10[1] = {0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep10(void) { const u32 *volatile cp; cp = fzgx_pool_table10; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime11(fn_3_255DC_Rgba *o) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 4503601774854144.0;
}
static const u32 fzgx_pool_table12[52] = {0x00004A00, 0x00005400, 0x00003800, 0x00003E00, 0x00003700, 0x00005500, 0x00003000, 0x00003500, 0x00003A00, 0x00004000, 0x00004400, 0x00005000, 0x00003300, 0x00002E00, 0x00003100, 0x00004F00, 0x00003900, 0x00003D00, 0x00004C00, 0x00003F00, 0x00004800, 0x00005200, 0x00004500, 0x00005300, 0x00003C00, 0x00005600, 0x00004300, 0x00004200, 0x00003200, 0x00002F00, 0x00003400, 0x00003600, 0x00004D00, 0x00004600, 0x00004100, 0x00005100, 0x00004E00, 0x00004700, 0x00003B00, 0x00004B00, 0x00004900, 0xFFF200FF, 0xFFFF0000, 0x43BE0000, 0x43A70000, 0x3ED00000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep12(void) { const u32 *volatile cp; cp = fzgx_pool_table12; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime13(fn_3_255DC_Rgba *o) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 480.0f;
}
static const u32 fzgx_pool_table14[5] = {0x44200000, 0x42780000, 0x3FABABAC, 0x41000000, 0x3E000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep14(void) { const u32 *volatile cp; cp = fzgx_pool_table14; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime15(fn_3_255DC_Rgba *o) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 1.0f;
    s = 0.5f;
}
static const u32 fzgx_pool_table16[2] = {0x43570000, 0x40400000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep16(void) { const u32 *volatile cp; cp = fzgx_pool_table16; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime17(fn_3_255DC_Rgba *o) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 180.0f;
}
static const u32 fzgx_pool_table18[4] = {0x42B40000, 0x43700000, 0x42300000, 0x42B3CCCD};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep18(void) { const u32 *volatile cp; cp = fzgx_pool_table18; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime19(fn_3_255DC_Rgba *o) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 40.0f;
}
static const u32 fzgx_pool_table20[8] = {0x46800000, 0x47800000, 0x42700000, 0x42A00000, 0x43E60000, 0x3F2AAAAB, 0x3F1B9B9C, 0xC0400000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep20(void) { const u32 *volatile cp; cp = fzgx_pool_table20; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime21(fn_3_255DC_Rgba *o) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.0f;
}
static const u32 fzgx_pool_table22[2] = {0x3F1E9E9F, 0x3F018182};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep22(void) { const u32 *volatile cp; cp = fzgx_pool_table22; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime23(fn_3_255DC_Rgba *o) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 216.0f;
}
static const u32 fzgx_pool_table24[6] = {0x3E4CCCCD, 0x430C0000, 0x437A0000, 0x43C80000, 0x44098000, 0x3EEEEEEF};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep24(void) { const u32 *volatile cp; cp = fzgx_pool_table24; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime25(fn_3_255DC_Rgba *o) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 4503599627370496.0;
}
static const u32 fzgx_pool_table26[10] = {0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0xBF000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep26(void) { const u32 *volatile cp; cp = fzgx_pool_table26; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime27(fn_3_255DC_Rgba *o) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 182.04444885253906f;
    s = 10.0f;
}
static const u32 fzgx_pool_table28[32] = {0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000, 0x40700000, 0x40600000, 0x3D4CCCCD, 0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000, 0x3E800000, 0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000, 0x40612121, 0x410CB4B5, 0x4128D8D9, 0x439D8000, 0x40000000, 0x3FA66666, 0x3F19999A, 0x3F20A0A1, 0x3F40C0C1, 0x40666666};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep28(void) { const u32 *volatile cp; cp = fzgx_pool_table28; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime29(fn_3_255DC_Rgba *o) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 9.0f;
}
static const u32 fzgx_pool_table30[40] = {0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000003, 0x00020001, 0x00000001, 0x00020003, 0x00000000, 0x40A00000, 0xC1700000, 0x00000000, 0x00000000, 0x00000000, 0x40A6C6C7, 0x00000000, 0x00000000, 0xBE58D8D9, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00FFFF00, 0x00FFFF00, 0x00FF0000, 0x00FF0000, 0x00FF0000, 0x00FF0000, 0xFFFF0000, 0x43850000, 0x42F00000, 0x4408C000, 0x432D0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep30(void) { const u32 *volatile cp; cp = fzgx_pool_table30; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime31(fn_3_255DC_Rgba *o) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 23.0f;
}
static const u32 fzgx_pool_table32[3] = {0x435F0000, 0x43808000, 0x41A00000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep32(void) { const u32 *volatile cp; cp = fzgx_pool_table32; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime33(fn_3_255DC_Rgba *o) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 12.0f;
}
static const u32 fzgx_pool_table34[5] = {0x42878000, 0x40200000, 0x3EB33333, 0x3E19999A, 0x41300000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep34(void) { const u32 *volatile cp; cp = fzgx_pool_table34; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime35(fn_3_255DC_Rgba *o) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 16.0f;
}
static const u32 fzgx_pool_table36[11] = {0x00FFFF00, 0x00FFFF00, 0x00FF0000, 0x00FF0000, 0x438F0000, 0x43190000, 0x438A8000, 0xC28E0000, 0x432C0000, 0x427C0000, 0x40800000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep36(void) { const u32 *volatile cp; cp = fzgx_pool_table36; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime37(fn_3_255DC_Rgba *o) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 24.0f;
    s = 5.0f;
}
static const u32 fzgx_pool_table38[17] = {0x00170018, 0x0019001F, 0xFFFFFF00, 0xFFFF0000, 0x3DCCCCCD, 0x42FE0000, 0xC0000000, 0x41700000, 0x3ED55555, 0x19FF1900, 0x19FF1900, 0x19FF1900, 0x00FFFF00, 0x00FFFF00, 0xFFFF0000, 0x43210000, 0x438B0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep38(void) { const u32 *volatile cp; cp = fzgx_pool_table38; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime39(fn_3_255DC_Rgba *o) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 184.0f;
}
static const u32 fzgx_pool_table40[66] = {0x423C0000, 0x43450000, 0x43868000, 0x43350000, 0x43180000, 0x43948000, 0x42090000, 0x42180000, 0x43460000, 0x438A0000, 0x00FFFF00, 0x00FFFF00, 0x00FFFF00, 0x00FFFF00, 0x00006500, 0x00006D00, 0x00008000, 0x00005800, 0x00006900, 0x00007500, 0x00006400, 0x00007400, 0x00006300, 0x00006C00, 0x00005A00, 0x00006E00, 0x00008200, 0x00006B00, 0x00007900, 0x00006800, 0x00006A00, 0x00005900, 0x00006F00, 0x00005700, 0x00007200, 0x00007E00, 0x00007300, 0x00007100, 0x00005B00, 0x00008100, 0x00006200, 0x00007A00, 0x00005D00, 0x00007C00, 0x00005C00, 0x00006100, 0x00006000, 0x00005E00, 0x00007F00, 0x00005F00, 0x00007700, 0x00007000, 0x00007600, 0x00007800, 0x00007D00, 0x00006700, 0x00007B00, 0x00006600, 0x00FFFF00, 0x00FFFF00, 0x00FFFF00, 0x3F400000, 0x42140000, 0x42940000, 0x41D00000, 0x428C0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep40(void) { const u32 *volatile cp; cp = fzgx_pool_table40; }  /* fzgx-allow: S2 pool primer sink */
#pragma section code_type ".text"

typedef struct {
    u8 id;
    u8 pad_1[3];
    u32 object[1];
} CustomizePart;
typedef struct {
    s16 count;
    s16 items[26];
} CustomizeChoices;
typedef struct {
    CustomizePart parts[3];
    s16 category;
    s16 variants[3];
    CustomizeChoices choices[3];
    s16 index;
    s16 scroll;
    u8 pad_C6[8];
    s16 machine;
} CustomizePanel;

typedef struct {
    f32 unk_0;
    f32 unk_4;
    f32 unk_8;
    f32 unk_C;
    u8 pad_10[0x10];
    f32 unk_20;
    f32 unk_24;
    u8 pad_28[0x10];
    u8 unk_38;
    u8 pad_39[0xF];
    f32 unk_48;
    u8 pad_4C[0xC];
    u32 unk_58;
    u8 pad_5C[0x134];
} Obj_3_bss_241E0;

typedef struct {
    s16 unk_0;
    s16 unk_2;
    s16 unk_4;
    s16 unk_6;
} Obj_3_bss_A2460;

extern CustomizePanel lbl_3_bss_20;
extern Obj_3_bss_241E0 lbl_3_bss_241E0;
extern Obj_3_bss_A2460 lbl_3_bss_A2460;
extern s16 lbl_3_bss_7EBAC;
extern s16 lbl_3_bss_7EBB0[41];
extern s16 lbl_3_bss_7EC02;
extern const fn_3_255DC_Packet lbl_1_rodata_26F8;

extern void fn_1_133DBC(void *);
extern void fn_1_8D1EC(void *, int (*)(void), void *);
extern int fn_3_1F958(void);
extern void fn_3_24138(u32, u32, u32);
extern void fn_3_7A08(s16 *, s16 *, int);
extern void fn_1_50190(fn_3_255DC_Packet *, f32, f32, f32, f32, f32, f32);
extern void fn_1_50164(f32, f32, f32, f32, fn_3_255DC_Packet *);
extern u32 fn_3_2B750(s16, s16);
extern void fn_1_138120(void *);
extern u16 fn_1_A5DB0(void);
extern s8 fn_1_A5DC4(void);
extern s16 fn_1_F7B80(void);
extern f32 lbl_8006D188(s32);
extern int fn_1_4F734(fn_3_255DC_Packet *);
extern s32 fn_1_F7BE4(s16);
extern void fn_3_24BC0(s16, u32, u32, u32, f32, f32, f32);
extern void fn_1_134AD4(void);
extern s32 fn_3_837C(s16);
extern u32 fn_1_13ABA8(u32);
extern void fn_3_23A1C(s16, u32, u32, s16, s32);
extern void fn_3_1C278(s16, s16, s16, s16, void *, f32);

#define CLAMP(x, lo, hi) ((x) < (lo) ? (lo) : ((x) > (hi) ? (hi) : (x)))


void fn_3_255DC(void) {
    s16 mode;
    fn_3_255DC_Packet packet;

    mode = lbl_3_bss_F0.unk_A;
    if (lbl_3_bss_20.category != 3) {
        fn_3_255DC_Packet bar;
        s16 first;
        s16 last;
        f32 ratio;
        f32 scroll;
        f32 height;
        f32 y;
        s16 i;
        s16 cat;

        fn_1_133DBC((void *)1);
        lbl_3_bss_241E0.unk_38 = 0;
        lbl_3_bss_241E0.unk_58 = 0;
        lbl_3_bss_241E0.unk_0 = 147.0f;
        lbl_3_bss_241E0.unk_4 = 0.0f;
        lbl_3_bss_241E0.unk_8 = lbl_3_bss_241E0.unk_20;
        lbl_3_bss_241E0.unk_C = lbl_3_bss_241E0.unk_24;
        fn_1_8D1EC(&lbl_3_bss_241E0, fn_3_1F958, NULL);
        fn_3_24138(0xA6, 0xD6, 0xC8);
        cat = lbl_3_bss_20.category;
        ratio = CLAMP(6.0f / lbl_3_bss_20.choices[cat].count, 0.0f, 1.0f);
        for (i = 0; i < lbl_3_bss_20.choices[cat].count; i++) {
            if (lbl_3_bss_20.choices[cat].items[i] == lbl_3_bss_20.parts[cat].id) {
                break;
            }
        }
        fn_3_7A08(&first, &last, 6);
        scroll = ((first + last) / 2.0f) / (lbl_3_bss_20.choices[lbl_3_bss_20.category].count - 1.0f);
        bar = lbl_1_rodata_26F8;
        bar.image = 0x8921;
        bar.x = 317.0f;
        bar.y = 122.0f;
        bar.z = 10.0f;
        bar.flags = 6;
        fn_1_50190(&bar, 16.0f, 184.0f, 7.0f, 7.0f, 23.0f, 7.0f);
        height = 156.0f * CLAMP(ratio, 0.0f, 1.0f);
        bar = lbl_1_rodata_26F8;
        bar.image = 0x8902;
        bar.x = 317.0f;
        y = CLAMP(24.0f + 156.0f * CLAMP(scroll, 0.0f, 1.0f), 24.0f + height / 2.0f, 180.0f - height / 2.0f);
        bar.y = 122.0f + y;
        bar.z = 9.0f;
        bar.flags = 10;
        fn_1_50164(12.0f, height, 5.0f, 5.0f, &bar);
        fn_1_138120((void *)fn_3_2B750(0x27, mode));
    } else {
        f32 pulse;
        f32 slideCenter;
        f32 shiftX;
        f32 slide;
        f32 alpha;
        f32 scale;
        f32 iconScale;
        f32 slot;
        f32 heightScale;
        s16 offset;
        s16 index;
        s16 neighbor;
        s16 i;
        s16 machine;

        heightScale = fn_1_A5DB0() / 480.0f;
        if (fn_1_A5DC4()) {
            lbl_3_bss_A2460.unk_4 = 373;
            if (fn_1_F7B80() < 5) {
                lbl_3_bss_A2460.unk_4 = 220;
            }
        } else {
            lbl_3_bss_A2460.unk_4 = 520;
            if (lbl_3_bss_7EBAC < 5) {
                lbl_3_bss_A2460.unk_4 = 290;
            }
        }
        lbl_3_bss_A2460.unk_0 = 320.0f - lbl_3_bss_A2460.unk_4 / 2.0f;
        lbl_3_bss_A2460.unk_6 = 201;
        lbl_3_bss_A2460.unk_2 = (216.0f - lbl_3_bss_A2460.unk_6 / 2.0f) * heightScale;
        fn_1_133DBC((void *)1);
        if (!((lbl_3_bss_F0.unk_24 & 0x80000000) && (lbl_3_bss_F0.unk_24 & 0x01000000))) {
            packet = lbl_1_rodata_26F8;
            packet.image = 0x890D;
            packet.x = 320.0f;
            packet.y = 122.0f;
            packet.z = 200.0f;
            packet.flags = 0x0010000A;
            {
                fn_3_255DC_Rgba color = {0x00, 0xFF, 0xFF, 0x00};
                packet.color = color;
            }
            if ((lbl_3_bss_F0.unk_24 & 0x80000000) && (lbl_3_bss_F0.unk_24 & 0x06000000)) {
                pulse = lbl_8006D188(182.04444885253906f * (180.0f * ((f32)lbl_3_bss_F0.unk_2A / lbl_3_bss_F0.unk_2C)));
                packet.scale_x *= 1.0f + 0.5f * pulse;
                packet.scale_y *= 1.0f + 0.5f * pulse;
                packet.alpha = 1.0f - 0.5f * pulse;
            }
            fn_1_4F734(&packet);

            packet = lbl_1_rodata_26F8;
            packet.image = 0x890D;
            packet.x = 320.0f;
            packet.y = 304.0f;
            packet.z = 200.0f;
            packet.flags = 0x0000000A;
            {
                fn_3_255DC_Rgba color = {0x00, 0xFF, 0xFF, 0x00};
                packet.color = color;
            }
            if ((lbl_3_bss_F0.unk_24 & 0x80000000) && (lbl_3_bss_F0.unk_24 & 0x06000000)) {
                pulse = lbl_8006D188(182.04444885253906f * (180.0f * ((f32)lbl_3_bss_F0.unk_2A / lbl_3_bss_F0.unk_2C)));
                packet.scale_x *= 1.0f + 0.5f * pulse;
                packet.scale_y *= 1.0f + 0.5f * pulse;
                packet.alpha = 1.0f - 0.5f * pulse;
            }
            fn_1_4F734(&packet);

            packet = lbl_1_rodata_26F8;
            packet.image = 0x8900;
            packet.x = 40.0f;
            packet.y = 216.0f;
            packet.z = 200.0f;
            packet.flags = 0x0008000A;
            {
                fn_3_255DC_Rgba color = {0x00, 0xFF, 0xFF, 0x00};
                packet.color = color;
            }
            if ((lbl_3_bss_F0.unk_24 & 0x80000000) && (lbl_3_bss_F0.unk_24 & 0x06000000)) {
                pulse = lbl_8006D188(182.04444885253906f * (180.0f * ((f32)lbl_3_bss_F0.unk_2A / lbl_3_bss_F0.unk_2C)));
                packet.scale_x *= 1.0f + 0.3f * pulse;
                packet.scale_y *= 1.0f + 0.3f * pulse;
                packet.alpha = 1.0f - 0.5f * pulse;
            }
            fn_1_4F734(&packet);

            packet = lbl_1_rodata_26F8;
            packet.image = 0x8900;
            packet.x = 600.0f;
            packet.y = 216.0f;
            packet.z = 200.0f;
            packet.flags = 0x0000000A;
            {
                fn_3_255DC_Rgba color = {0x00, 0xFF, 0xFF, 0x00};
                packet.color = color;
            }
            if ((lbl_3_bss_F0.unk_24 & 0x80000000) && (lbl_3_bss_F0.unk_24 & 0x06000000)) {
                pulse = lbl_8006D188(182.04444885253906f * (180.0f * ((f32)lbl_3_bss_F0.unk_2A / lbl_3_bss_F0.unk_2C)));
                packet.scale_x *= 1.0f + 0.3f * pulse;
                packet.scale_y *= 1.0f + 0.3f * pulse;
                packet.alpha = 1.0f - 0.5f * pulse;
            }
            fn_1_4F734(&packet);
        }

        alpha = iconScale = scale = 1.0f;
        offset = 0;
        if (lbl_3_bss_F0.unk_24 & 0x80000000) {
            slideCenter = (f32)lbl_3_bss_F0.unk_2A / lbl_3_bss_F0.unk_2C;
            if (lbl_3_bss_F0.unk_24 & 0x01000000) {
                alpha *= slideCenter;
                machine = lbl_3_bss_20.machine;
            } else {
                scale = 1.0f - (1.0f - 0.9f) * slideCenter;
                alpha = 1.0f - (1.0f - 0.5f) * slideCenter;
                iconScale = 1.0f - (1.0f - 0.66f) * slideCenter;
                for (i = 0; i < 41; i++) {
                    if (lbl_3_bss_20.machine == lbl_3_bss_7EBB0[i]) {
                        index = i;
                        break;
                    }
                }
                if (lbl_3_bss_F0.unk_24 & 0x04000000) {
                    offset = -102.0f * slideCenter;
                    do {
                        s32 next = index - 1;
                        s32 last = lbl_3_bss_7EC02 - 1;
                        if (next > last) {
                            next = 0;
                        } else if (next < 0) {
                            next = last;
                        }
                        index = next;
                    } while (!fn_1_F7BE4(lbl_3_bss_7EBB0[index]));
                } else if (lbl_3_bss_F0.unk_24 & 0x02000000) {
                    offset = 102.0f * slideCenter;
                    do {
                        s32 next = index + 1;
                        s32 last = lbl_3_bss_7EC02 - 1;
                        if (next > last) {
                            next = 0;
                        } else if (next < 0) {
                            next = last;
                        }
                        index = next;
                    } while (!fn_1_F7BE4(lbl_3_bss_7EBB0[index]));
                }
                machine = lbl_3_bss_20.machine;
            }
        } else {
            machine = lbl_3_bss_20.machine;
        }
        slot = 0.0f;
        for (i = 0; i < 41; i++) {
            if (machine == lbl_3_bss_7EBB0[i]) {
                index = i;
                break;
            }
        }
        fn_3_24BC0(machine, (s32)(320.0f + offset), 0xD8, 0xC8, alpha, scale, iconScale);

        slot -= 1.0f;
        shiftX = 102.0f * slot;
        scale = 0.9f;
        alpha = 0.5f;
        iconScale = 0.66f;
        if (lbl_3_bss_F0.unk_24 & 0x80000000) {
            slide = (f32)lbl_3_bss_F0.unk_2A / lbl_3_bss_F0.unk_2C;
            if (lbl_3_bss_F0.unk_24 & 0x01000000) {
                shiftX *= slide;
                alpha *= slide;
            } else if (lbl_3_bss_F0.unk_24 & 0x02000000) {
                scale = 0.9f + (1.0f - 0.9f) * slide;
                alpha = 0.5f + (1.0f - 0.5f) * slide;
                iconScale = 0.66f + (1.0f - 0.66f) * slide;
            }
        }
        neighbor = index - 1;
        if (neighbor < 0) {
            neighbor += lbl_3_bss_7EC02;
        }
        fn_3_24BC0(lbl_3_bss_7EBB0[neighbor], (s32)(320.0f + shiftX + offset), 0xD8, 0xD2, alpha, scale, iconScale);
        if (lbl_3_bss_7EBAC >= 5) {
            slot -= 1.0f;
            shiftX = 102.0f * slot;
            alpha = 0.5f;
            scale = 0.9f;
            iconScale = 0.66f;
            if ((lbl_3_bss_F0.unk_24 & 0x80000000) && (lbl_3_bss_F0.unk_24 & 0x01000000)) {
                slide = (f32)lbl_3_bss_F0.unk_2A / lbl_3_bss_F0.unk_2C;
                shiftX *= slide;
                alpha *= slide;
            }
            neighbor = index - 2;
            if (neighbor < 0) {
                neighbor += lbl_3_bss_7EC02;
            }
            fn_3_24BC0(lbl_3_bss_7EBB0[neighbor], (s32)(320.0f + shiftX + offset), 0xD8, 0xDC, alpha, scale, iconScale);
            slot -= 1.0f;
            shiftX = 102.0f * slot;
            if ((lbl_3_bss_F0.unk_24 & 0x80000000) && (lbl_3_bss_F0.unk_24 & 0x01000000)) {
                slide = (f32)lbl_3_bss_F0.unk_2A / lbl_3_bss_F0.unk_2C;
                shiftX *= slide;
                alpha *= slide;
            }
            neighbor = index - 3;
            if (neighbor < 0) {
                neighbor += lbl_3_bss_7EC02;
            }
            fn_3_24BC0(lbl_3_bss_7EBB0[neighbor], (s32)(320.0f + shiftX + offset), 0xD8, 0xDC, alpha, scale, iconScale);
        }

        scale = 0.9f;
        alpha = 0.5f;
        slot = 1.0f;
        shiftX = 102.0f * slot;
        if (lbl_3_bss_F0.unk_24 & 0x80000000) {
            slide = (f32)lbl_3_bss_F0.unk_2A / lbl_3_bss_F0.unk_2C;
            if (lbl_3_bss_F0.unk_24 & 0x01000000) {
                shiftX *= slide;
                alpha *= slide;
            } else if (lbl_3_bss_F0.unk_24 & 0x04000000) {
                scale = 0.9f + (1.0f - 0.9f) * slide;
                alpha = 0.5f + (1.0f - 0.5f) * slide;
                iconScale = 0.66f + (1.0f - 0.66f) * slide;
            }
        }
        neighbor = index + 1;
        if (neighbor > lbl_3_bss_7EC02 - 1) {
            neighbor -= lbl_3_bss_7EC02;
        }
        fn_3_24BC0(lbl_3_bss_7EBB0[neighbor], (s32)(320.0f + shiftX + offset), 0xD8, 0xD2, alpha, scale, iconScale);
        if (lbl_3_bss_7EBAC >= 5) {
            slot += 1.0f;
            shiftX = 102.0f * slot;
            alpha = 0.5f;
            scale = 0.9f;
            iconScale = 0.66f;
            if ((lbl_3_bss_F0.unk_24 & 0x80000000) && (lbl_3_bss_F0.unk_24 & 0x01000000)) {
                slide = (f32)lbl_3_bss_F0.unk_2A / lbl_3_bss_F0.unk_2C;
                shiftX *= slide;
                alpha *= slide;
            }
            neighbor = index + 2;
            if (neighbor > lbl_3_bss_7EC02 - 1) {
                neighbor -= lbl_3_bss_7EC02;
            }
            fn_3_24BC0(lbl_3_bss_7EBB0[neighbor], (s32)(320.0f + shiftX + offset), 0xD8, 0xDC, alpha, scale, iconScale);
            slot += 1.0f;
            shiftX = 102.0f * slot;
            if ((lbl_3_bss_F0.unk_24 & 0x80000000) && (lbl_3_bss_F0.unk_24 & 0x01000000)) {
                slide = (f32)lbl_3_bss_F0.unk_2A / lbl_3_bss_F0.unk_2C;
                shiftX *= slide;
                alpha *= slide;
            }
            neighbor = index + 3;
            if (neighbor > lbl_3_bss_7EC02 - 1) {
                neighbor -= lbl_3_bss_7EC02;
            }
            fn_3_24BC0(lbl_3_bss_7EBB0[neighbor], (s32)(320.0f + shiftX + offset), 0xD8, 0xDC, alpha, scale, iconScale);
        }
        fn_1_138120((void *)fn_3_2B750(0x26, mode));
    }
    fn_1_134AD4();
    if (fn_3_837C(lbl_3_bss_F0.unk_8) == 1) {
        fn_1_13ABA8(0x28100000);
    } else {
        fn_1_13ABA8(0x28000000);
    }
    packet = lbl_1_rodata_26F8;
    packet.image = 0x890C;
    packet.x = 95.0f;
    packet.y = 16.0f;
    packet.z = 10.0f;
    fn_1_4F734(&packet);
    fn_3_23A1C(0x5A, 0x5A, 0xA, 0x97, 0);
    fn_3_1C278(lbl_3_bss_20.machine, lbl_3_bss_20.parts[0].id, lbl_3_bss_20.parts[1].id, lbl_3_bss_20.parts[2].id, NULL, 1.0f);
}
/* fzgx:end fn_3_255DC */

/* fzgx:begin fn_3_268D0 */


typedef union Color {
    u8 bytes[4];
    u32 word;
} Color;

void fn_3_268D0(fn_3_268D0_CustomizeObject *self) {
    f32 *table = lbl_3_rodata_768;
    Color color;
    u32 value;

    fn_80008BA8( (void *)(u32 *)(&value), &self->pad054, 4);
    color.bytes[0] = ((u8)fn_1_151E20(value, 0));
    color.bytes[1] = ((u8)fn_1_151E20(value, 1));
    color.bytes[2] = ((u8)fn_1_151E20(value, 2));
    color.bytes[3] = 0xff;

    if (fn_1_A9868(), fn_1_A5DC4()) {
        u32 a;
        u32 b;
        u32 c;
        u32 d;

        f32 fx = self->x - table[317];
        f32 fy = self->y - table[29];
        d = self->resource;
        c = color.word;
        b = c;
        a = d;
        fn_1_AA188(fx, fy, 0x81, 0xb, &a, &b, &c, &d);
    } else {
        u32 a;
        u32 b;
        u32 c;
        u32 d;

        f32 fx = self->x - table[338];
        f32 fy = self->y - table[29];
        d = self->resource;
        c = color.word;
        b = c;
        a = d;
        fn_1_AA188(fx, fy, 0xaa, 0xb, &a, &b, &c, &d);
    }
    fn_1_AA538();
    fn_1_4E0F4();
}
/* fzgx:end fn_3_268D0 */

/* fzgx:begin fn_3_26A34 noprologue */
#include "types.h"
#include "rel/customize/globals.h"
#include "rel/customize/toolkit.h"


extern u32 lbl_801A6410;
extern void fn_1_46B4(u32, u32, u8 *, int);
extern const f32 lbl_3_rodata_740;
extern void fn_3_1ABD8(void *arg0, s16 x1, s16 y1, s16 x2, s16 y2, u32 *value);
extern void fn_3_1B130(void *, s16, s16, u32 *);
extern void fn_3_149AC(void);
extern void fn_3_1BA20(void *target, s16 x, s16 y, s16 z, s16 w, s32 *value);
extern void fn_3_1BF08(void *, s16, s16, s16, s16, u32 *);
extern u8 lbl_3_bss_A2458[8];
extern void fn_3_BD98(void);
extern void fn_3_BEF0(void);
extern void fn_3_BE88(void);
extern void fn_3_156A8(void);
extern void fn_80074188(s16, s16, s16, s16);
extern void fn_1_5233C(void *, void *);
extern struct fn_3_1A1D8_lbl_1_bss_9F8 lbl_1_bss_9F8;
extern u8 lbl_1_bss_38460[0x54];
extern u8 lbl_1_bss_7F0C0[];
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
extern void fn_3_15240(void *, s32, s16, u16, s32, s16);
extern s32 lbl_1_data_416B8[][3];
extern char *fn_1_7F49C(s16, s16, char *);
extern void fn_3_240A4(void);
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
extern u32 fn_1_F8DC4(s16, s16, void *);
extern char *fn_1_F8E30(s16, s16, char *);
extern s16 lbl_1_bss_962;
extern u32 strlen(const char *);
extern f32 fn_1_4B040(const char *);
extern s16 lbl_3_bss_20844;

#include "font.h"

/* Primer: reproduces the TU literal pool (lbl_3_rodata_768) up to 0x54C, where this
   function's own aggregate initializers start. */
#pragma section code_type ".fzgxpool"
static const u32 fn_3_26A34_fzgx_pool_table1[38] = {
    0x3F333333, 0xFFFFFF00, 0xFFFF0000, 0xFF000000, 0x0000FF00, 0xFFF200FF, 0xFFFF0000, 0x3EEAAAAB,
    0x438E0000, 0x43A48000, 0x42C80000, 0x3F6AAAAB, 0x43B40000, 0x3F0AAAAB, 0x43DC8000, 0x43A60000,
    0x43AC8000, 0x43B30000, 0x3EF99999, 0x43C58000, 0x43A58000, 0x43B38000, 0x43A00000, 0x43B50000,
    0x43480000, 0x43A18000, 0x43BE8000, 0x41500000, 0x3C008081, 0x40C00000, 0x40E00000, 0x3E189899,
    0x3E048485, 0x43040000, 0x43160000, 0x3F4CCCCD, 0x3E99999A, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_26A34_fzgx_pool_keep1(void) { const u32 *volatile cp; cp = fn_3_26A34_fzgx_pool_table1; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_26A34_fzgx_pool_prime2(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 4503601774854144.0;
}
static const u32 fn_3_26A34_fzgx_pool_table3[56] = {
    0x00004A00, 0x00005400, 0x00003800, 0x00003E00, 0x00003700, 0x00005500, 0x00003000, 0x00003500,
    0x00003A00, 0x00004000, 0x00004400, 0x00005000, 0x00003300, 0x00002E00, 0x00003100, 0x00004F00,
    0x00003900, 0x00003D00, 0x00004C00, 0x00003F00, 0x00004800, 0x00005200, 0x00004500, 0x00005300,
    0x00003C00, 0x00005600, 0x00004300, 0x00004200, 0x00003200, 0x00002F00, 0x00003400, 0x00003600,
    0x00004D00, 0x00004600, 0x00004100, 0x00005100, 0x00004E00, 0x00004700, 0x00003B00, 0x00004B00,
    0x00004900, 0xFFF200FF, 0xFFFF0000, 0x43BE0000, 0x43A70000, 0x3ED00000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x43F00000, 0x44200000, 0x42780000, 0x3FABABAC};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_26A34_fzgx_pool_keep3(void) { const u32 *volatile cp; cp = fn_3_26A34_fzgx_pool_table3; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_26A34_fzgx_pool_prime4(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 8.0f;
}
static const u32 fn_3_26A34_fzgx_pool_table5[1] = {0x3E000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_26A34_fzgx_pool_keep5(void) { const u32 *volatile cp; cp = fn_3_26A34_fzgx_pool_table5; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_26A34_fzgx_pool_prime6(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 1.0f;
    s = 0.5f;
}
static const u32 fn_3_26A34_fzgx_pool_table7[1] = {0x43570000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_26A34_fzgx_pool_keep7(void) { const u32 *volatile cp; cp = fn_3_26A34_fzgx_pool_table7; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_26A34_fzgx_pool_prime8(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 3.0f;
}
static const u32 fn_3_26A34_fzgx_pool_table9[5] = {0x43340000, 0x42B40000, 0x43700000, 0x42300000, 0x42B3CCCD};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_26A34_fzgx_pool_keep9(void) { const u32 *volatile cp; cp = fn_3_26A34_fzgx_pool_table9; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_26A34_fzgx_pool_prime10(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 40.0f;
    s = 16384.0f;
    s = 65536.0f;
    s = 60.0f;
    s = 80.0f;
}
static const u32 fn_3_26A34_fzgx_pool_table11[4] = {0x43E60000, 0x3F2AAAAB, 0x3F1B9B9C, 0xC0400000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_26A34_fzgx_pool_keep11(void) { const u32 *volatile cp; cp = fn_3_26A34_fzgx_pool_table11; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_26A34_fzgx_pool_prime12(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.0f;
}
static const u32 fn_3_26A34_fzgx_pool_table13[9] = {0x3F1E9E9F, 0x3F018182, 0x43580000, 0x3E4CCCCD, 0x430C0000, 0x437A0000, 0x43C80000, 0x44098000, 0x3EEEEEEF};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_26A34_fzgx_pool_keep13(void) { const u32 *volatile cp; cp = fn_3_26A34_fzgx_pool_table13; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_26A34_fzgx_pool_prime14(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 4503599627370496.0;
}
static const u32 fzgx_pool_table15[89] = {
    0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,  /* fzgx-allow: A1 retail pool bytes */
    0x00000000, 0xBF000000, 0x43360B61, 0x41200000, 0x00000000, 0x41200000, 0xC0A00000, 0x00000000,  /* fzgx-allow: A1 retail pool bytes */
    0x00000000, 0x00000000, 0x40700000, 0x40600000, 0x3D4CCCCD, 0x00000000, 0x41200000, 0xC0A00000,  /* fzgx-allow: A1 retail pool bytes */
    0x00000000, 0x00000000, 0x00000000, 0x3E800000, 0x00000000, 0x41200000, 0xC0A00000, 0x00000000,  /* fzgx-allow: A1 retail pool bytes */
    0x00000000, 0x00000000, 0x40612121, 0x410CB4B5, 0x4128D8D9, 0x439D8000, 0x40000000, 0x3FA66666,
    0x3F19999A, 0x3F20A0A1, 0x3F40C0C1, 0x40666666, 0x41100000, 0x00000000, 0x41200000, 0xC0A00000,  /* fzgx-allow: A1 retail pool bytes */
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000003, 0x00020001,
    0x00000001, 0x00020003, 0x00000000, 0x40A00000, 0xC1700000, 0x00000000, 0x00000000, 0x00000000,  /* fzgx-allow: A1 retail pool bytes */
    0x40A6C6C7, 0x00000000, 0x00000000, 0xBE58D8D9, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00FFFF00, 0x00FFFF00, 0x00FF0000, 0x00FF0000, 0x00FF0000, 0x00FF0000,
    0xFFFF0000, 0x43850000, 0x42F00000, 0x4408C000, 0x432D0000, 0x41B80000, 0x435F0000, 0x43808000,
    0x41A00000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep15(void) { const u32 *volatile cp; cp = fzgx_pool_table15; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime16(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 12.0f;
}
static const u32 fzgx_pool_table17[1] = {0x42878000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep17(void) { const u32 *volatile cp; cp = fzgx_pool_table17; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime18(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 2.5f;
    s = 0.3499999940395355f;
    s = 0.15000000596046448f;
}
static const u32 fzgx_pool_table19[10] = {0x41300000, 0x41800000, 0x00FFFF00, 0x00FFFF00, 0x00FF0000, 0x00FF0000, 0x438F0000, 0x43190000, 0x438A8000, 0xC28E0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep19(void) { const u32 *volatile cp; cp = fzgx_pool_table19; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime20(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 172.0f;
}
static const u32 fzgx_pool_table21[20] = {
    0x427C0000, 0x40800000, 0x41C00000, 0x40A00000, 0x00170018, 0x0019001F, 0xFFFFFF00, 0xFFFF0000,
    0x3DCCCCCD, 0x42FE0000, 0xC0000000, 0x41700000, 0x3ED55555, 0x19FF1900, 0x19FF1900, 0x19FF1900,  /* fzgx-allow: A1 retail pool bytes */
    0x00FFFF00, 0x00FFFF00, 0xFFFF0000, 0x43210000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep21(void) { const u32 *volatile cp; cp = fzgx_pool_table21; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime22(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 278.0f;
}
static const u32 fzgx_pool_table23[7] = {0x43380000, 0x423C0000, 0x43450000, 0x43868000, 0x43350000, 0x43180000, 0x43948000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep23(void) { const u32 *volatile cp; cp = fzgx_pool_table23; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime24(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 34.25f;
}
static const u32 fzgx_pool_table25[73] = {
    0x42180000, 0x43460000, 0x438A0000, 0x00FFFF00, 0x00FFFF00, 0x00FFFF00, 0x00FFFF00, 0x00006500,
    0x00006D00, 0x00008000, 0x00005800, 0x00006900, 0x00007500, 0x00006400, 0x00007400, 0x00006300,
    0x00006C00, 0x00005A00, 0x00006E00, 0x00008200, 0x00006B00, 0x00007900, 0x00006800, 0x00006A00,
    0x00005900, 0x00006F00, 0x00005700, 0x00007200, 0x00007E00, 0x00007300, 0x00007100, 0x00005B00,
    0x00008100, 0x00006200, 0x00007A00, 0x00005D00, 0x00007C00, 0x00005C00, 0x00006100, 0x00006000,
    0x00005E00, 0x00007F00, 0x00005F00, 0x00007700, 0x00007000, 0x00007600, 0x00007800, 0x00007D00,
    0x00006700, 0x00007B00, 0x00006600, 0x00FFFF00, 0x00FFFF00, 0x00FFFF00, 0x3F400000, 0x42140000,
    0x42940000, 0x41D00000, 0x428C0000, 0x00FFFF00, 0x00FFFF00, 0x00FFFF00, 0x00FFFF00, 0x43130000,
    0x439E8000, 0x42F40000, 0x431C0000, 0x43980000, 0x44160000, 0x3DCCCCD0, 0x3EAE147A, 0xC2CC0000,
    0x42CC0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_26A34_fzgx_pool_keep25(void) { const u32 *volatile cp; cp = fzgx_pool_table25; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime26(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.8999999761581421f;
}
static const u32 fzgx_pool_table27[3] = {0x3F28F5C3, 0x42BE0000, 0x42A80000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_26A34_fzgx_pool_keep27(void) { const u32 *volatile cp; cp = fzgx_pool_table27; }  /* fzgx-allow: S2 pool primer sink */
#pragma section code_type ".text"

typedef struct fn_3_26A34_Rgba {
    u8 r, g, b, a;
} fn_3_26A34_Rgba;






extern u32 fn_1_151E20(u32, s16);
extern void fn_1_151E74(u32 *, s16, int);
extern f32 lbl_8006D188(s32);
extern u32 fn_3_2B750(s16, s16);
extern void fn_1_49410(void);
extern void fn_1_49514(u32 *);
extern void fn_1_4954C(f32);
extern void fn_1_4955C(f32, f32);
extern void fn_1_495B0(u32);
extern void fn_1_495FC(void);
extern void fn_1_4965C(u8);
extern void fn_1_496FC(f32, f32);
extern void fn_1_50164(void *, f32, f32, f32, f32);
extern void fn_1_50190(void *, f32, f32, f32, f32, f32, f32);
extern void fn_3_268D0(const FontDrawPacket *, FontVertex *);
extern void fn_80008BA8(void *, void *, u32);

void fn_3_26A34(s16 x, s16 y, s16 z) {
    FontDrawPacket pkt;
    u32 color;
    s16 i;
    u32 obj;
    f32 depth2;
    f32 depth;
    u32 value;

    depth = z - 10;
    obj = *(u32 *)((u8 *)&lbl_3_bss_20 + (lbl_3_bss_20.unk_18 << 3) +
                   (((s16 *)((u8 *)&lbl_3_bss_20 + 0xC6))[lbl_3_bss_20.unk_18] << 2) + 4);

    pkt = *(FontDrawPacket *)(*(u8 (*)[])&lbl_1_rodata_26F8);
    pkt.image = 0x8904;
    pkt.x = x;
    pkt.y = y;
    pkt.z = z;
    pkt.flags = 10;
    fn_1_50190(&pkt, 278.0f, 116.0f, 8.0f, 8.0f, 30.0f, 8.0f);

    pkt = *(FontDrawPacket *)(*(u8 (*)[])&lbl_1_rodata_26F8);
    pkt.image = 0x8910;
    pkt.x = 34.0f;
    pkt.y = 195.0f;
    pkt.z = z - 10;
    pkt.scale_y *= 0.9f;
    fn_1_4F734(&pkt);

    pkt = *(FontDrawPacket *)(*(u8 (*)[])&lbl_1_rodata_26F8);
    pkt.image = 0x8912;
    pkt.x = 270.0f;
    pkt.y = 202.0f;
    pkt.z = depth;
    pkt.flags = 10;
    fn_1_50164(&pkt, 40.0f, 14.0f, 3.0f, 3.0f);

    pkt = *(FontDrawPacket *)(*(u8 (*)[])&lbl_1_rodata_26F8);
    depth2 = 1.0f + depth;
    pkt.image = 0x12;
    pkt.x = 270.0f;
    pkt.y = 202.0f;
    pkt.z = depth2;
    pkt.color[0] = fn_1_151E20(obj, 0);
    pkt.color[1] = fn_1_151E20(obj, 1);
    pkt.color[2] = fn_1_151E20(obj, 2);
    pkt.flags = 10;
    fn_1_50164(&pkt, 40.0f, 14.0f, 3.0f, 3.0f);

    for (i = 0; i < 3; i++) {
        value = fn_1_151E20(obj, i);
        {
        s16 names[3] = {35, 36, 37};

        pkt = *(FontDrawPacket *)(*(u8 (*)[])&lbl_1_rodata_26F8);
        pkt.image = 0x8912;
        pkt.x = 204.0f;
        pkt.y = i * 24 + 238;
        pkt.z = depth;
        pkt.flags = 10;
        fn_1_50164(&pkt, 172.0f, 12.0f, 3.0f, 3.0f);

        pkt = *(FontDrawPacket *)(*(u8 (*)[])&lbl_1_rodata_26F8);
        pkt.image = 0x12;
        pkt.x = 204.0f;
        pkt.y = i * 24 + 238;
        pkt.z = depth2;
        pkt.flags = 0x400000A;
        pkt.alpha = 0.0f;
        pkt.scale_x *= 21.5f;
        pkt.scale_y *= 1.5f;
        pkt.color[0] = fn_1_151E20(obj, 0);
        pkt.color[1] = fn_1_151E20(obj, 1);
        pkt.color[2] = fn_1_151E20(obj, 2);
        pkt.color[3] = 255;
        fn_1_151E74(&color, 0, pkt.color[0]);
        fn_1_151E74(&color, 1, pkt.color[1]);
        fn_1_151E74(&color, 2, pkt.color[2]);
        switch (i) {
        case 0:
            pkt.color[0] = 0;
            fn_1_151E74(&color, 0, 255);
            break;
        case 1:
            pkt.color[1] = 0;
            fn_1_151E74(&color, 1, 255);
            break;
        case 2:
            pkt.color[2] = 0;
            fn_1_151E74(&color, 2, 255);
            break;
        }
        fn_80008BA8(&pkt.unk_54, &color, 4);
        pkt.vertex_callback = fn_3_268D0;
        fn_1_4F734(&pkt);

        fn_1_49410();
        fn_1_495FC();
        fn_1_495B0(0x80000000);
        fn_1_4965C(2);
        fn_1_4955C(0.5f, 0.5f);
        fn_1_496FC(48.0f, i * 24 + 232);
        fn_1_4954C(depth);
        {
            fn_3_26A34_Rgba white = {255, 255, 255, 0};
            fn_1_49514((u32 *)&white);
        }
        if (i == *(s16 *)((u8 *)&lbl_3_bss_20 + 0xCC)) {
            fn_3_26A34_Rgba yellow = {255, 255, 0, 0};
            fn_1_49514((u32 *)&yellow);
        }
        fn_1_4AE0C((const char *)fn_3_2B750(names[i], lbl_3_bss_F0.unk_A));
        fn_1_4AE0C((const char *)(*(u8 (*)[])&lbl_3_data_4BA0), value);

        {
        fn_3_26A34_Rgba bar = {255, 242, 0, 0};
        pkt = *(FontDrawPacket *)(*(u8 (*)[])&lbl_1_rodata_26F8);
        pkt.image = 0x8911;
        pkt.x = 117.0f + 166.0f * value / 255.0f;
        pkt.y = i * 24 + 244;
        pkt.z = depth;
        *(fn_3_26A34_Rgba *)pkt.color = bar;
        fn_1_4F734(&pkt);
        }

        if (i == *(s16 *)((u8 *)&lbl_3_bss_20 + 0xCC)) {
            pkt = *(FontDrawPacket *)(*(u8 (*)[])&lbl_1_rodata_26F8);
            pkt.image = 0x891E;
            pkt.x = 29.0f;
            pkt.y = i * 24 + 228;
            pkt.z = z - 1;
            pkt.color[0] = 40.0f + 40.0f * lbl_8006D188(16384.0f + 65536.0f * (lbl_801A66A8 % 60) / 60.0f);
            pkt.color[1] = 80.0f + 80.0f * lbl_8006D188(16384.0f + 65536.0f * (lbl_801A66A8 % 60) / 60.0f);
            pkt.color[2] = 80.0f + 80.0f * lbl_8006D188(16384.0f + 65536.0f * (lbl_801A66A8 % 60) / 60.0f);
            pkt.scale_x = 34.25f;
            pkt.scale_y = 2.5f;
            pkt.alpha = 0.35f + 0.15f * lbl_8006D188(16384.0f + 65536.0f * (lbl_801A66A8 % 60) / 60.0f);
            fn_1_4F734(&pkt);
        }
        }
    }
}
/* fzgx:end fn_3_26A34 */

/* fzgx:begin fn_3_273F4 noprologue */
typedef signed short s16;
typedef signed long s32;


typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long u32;


typedef float f32;


typedef struct {
u8 unk_0;
u8 unk_1;
u8 pad_2[0x2];
s16 unk_4;
s16 unk_6;
s16 unk_8;
s16 unk_A;
s16 unk_C;
s16 unk_E;
u8 pad_10[0x14];
u32 unk_24;
s16 unk_28;
s16 unk_2A;
s16 unk_2C;
u8 pad_2E[0x2];
} Obj_3_bss_F0;
extern Obj_3_bss_F0 lbl_3_bss_F0;


typedef struct {
u8 unk_0;
u8 pad_1[0x3];
u32 unk_4;
u8 unk_8;
u8 pad_9[0x7];
u8 unk_10;
u8 pad_11[0x7];
s16 unk_18;
s16 unk_1A;
s16 unk_1C;
s16 unk_1E;
s16 unk_20;
s16 unk_22;
s16 unk_24;
u8 pad_26[0x4];
s16 unk_2A;
s16 unk_2C;
u8 pad_2E[0xA2];
} Obj_3_bss_20;
extern Obj_3_bss_20 lbl_3_bss_20;


typedef struct {
f32 unk_0;
f32 unk_4;
f32 unk_8;
f32 unk_C;
u8 pad_10[0x10];
f32 unk_20;
f32 unk_24;
u8 pad_28[0x10];
u8 unk_38;
u8 pad_39[0xF];
f32 unk_48;
u8 pad_4C[0xC];
u32 unk_58;
u8 pad_5C[0x134];
} Obj_3_bss_241E0;
extern Obj_3_bss_241E0 lbl_3_bss_241E0;


typedef struct {
u8 pad_0[0x2];
s16 unk_2;
f32 unk_4;
s16 unk_8;
u8 pad_A[0x4A6];
} Obj_3_bss_6D8C0;
extern Obj_3_bss_6D8C0 lbl_3_bss_6D8C0;


extern u8 lbl_3_data_4B84[0x14];


extern u32 lbl_3_data_4B98;


typedef struct FontDrawPacket FontDrawPacket;
typedef struct FontVertex {
f32 x, y, z;
} FontVertex;
struct FontDrawPacket {
u32 image;
f32 x, y, z;
f32 scale_x, scale_y;
f32 u0, v0, u1, v1;
s16 rotation_z, rotation_y;
f32 alpha;
u32 flags;
f32 depth;
u8 color[4], color_add[4];
u32 format;
u16 width, height;
void* pixels;
FontDrawPacket* secondary;
void (*vertex_callback)(FontDrawPacket* packet, FontVertex* vertices);
u32 unk_54;
};
void fn_1_4A0D8(const char* text);
void fn_1_4AE0C(const char* format, ...);
int fn_1_4F734(FontDrawPacket* packet);
void fn_1_4EDAC(FontDrawPacket* packet, f32 width, f32 height);
void fn_1_51678(FontDrawPacket* packet, u32 image, s16 x, s16 y, s16 width, s16 height);
void fn_1_517EC(FontDrawPacket* packet, s16 x, s16 y, s16 width, s16 height,
s16 texture_width, s16 texture_height);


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


extern u32 lbl_1_rodata_26F8;


extern void fn_1_49410(void);
extern void fn_1_4954C(f32 value);
extern void fn_1_4955C(f32 value1, f32 value2);


extern void fn_1_496FC(f32 value1, f32 value2);
extern void fn_1_49738(u32 value);
extern u32 fn_3_2B750(s16, s16);


extern void fn_1_5233C(void *arg0, void *arg1);


extern void fn_1_50190(void *arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5);
extern f32 lbl_3_rodata_768[];
extern s32 fn_3_1FF7C(void);
extern s32 fn_3_837C(s16 arg0);
extern u32 fn_3_23A1C(u32, u32, u32, u32, u32);
extern u32 fn_3_26A34(u32, u32, u32);
extern u32 fn_3_1C278(s16, u8, u8, u8, u32, f32);
extern void fn_1_133DBC(void* arg0);
extern void fn_1_8D1EC(void *, s32 (*)(u32), void *);
extern void fn_1_134AD4(void);
extern u32 fn_1_13ABA8(u32);
extern void fn_1_138120(void *);
extern void fn_1_495B0(u32 value);
extern void fn_1_4965C(u8 value);
extern void fn_1_49748(f32 value);
extern void fn_1_49514(u32 *value);
extern void *fn_1_14EEC4(s16 index, void *obj, s16 subindex);
extern char *fn_1_14EA74(s32, char *, s16);
extern int fn_1_14EE00(s16 arg0, void *arg1, s16 arg2);


struct Sig_fn_1_8D1EC_fn_1_8D210_car;

#pragma opt_propagation off


#pragma opt_common_subs off

void fn_3_273F4(void) {
f32 h;
f32 w;
f32 y;
f32 x;
fn_3_273F4_Pool *pool;
s16 mode;
Obj_3_bss_20 *cfg;
Obj_3_bss_F0 *state;
u32 slot;
s16 value;
Obj_3_bss_6D8C0 *entry;
char buf[64];
FontDrawPacket pkt;
u32 color0;
u32 color1;
u32 color2;
u32 color3;
state = &lbl_3_bss_F0;
mode = state->unk_A;
pool = ((fn_3_273F4_Pool *)&lbl_3_rodata_768);
fn_1_133DBC((void *)1);
x = pool->unk_514;
y = pool->unk_1D0;
w = lbl_3_bss_241E0.unk_20;
h = lbl_3_bss_241E0.unk_24;
lbl_3_bss_241E0.unk_38 = 0;
lbl_3_bss_241E0.unk_58 = 0;
lbl_3_bss_241E0.unk_0 = x;
lbl_3_bss_241E0.unk_4 = y;
lbl_3_bss_241E0.unk_8 = w;
lbl_3_bss_241E0.unk_C = h;
fn_1_8D1EC( ((struct Sig_fn_1_8D1EC_fn_1_8D210_car *)&lbl_3_bss_241E0), (s32 (*)(u32))fn_3_1FF7C, 0);
fn_1_134AD4();
if (fn_3_837C(lbl_3_bss_F0.unk_8) == 1) {
fn_1_13ABA8(0x28100000);
} else {
fn_1_13ABA8(0x28000000);
}
fn_1_138120((void *)fn_3_2B750(45, state->unk_A));
fn_3_23A1C(90, 90, 10, 151, 1);
cfg = &lbl_3_bss_20;
slot = *((u8 *)cfg + cfg->unk_18 * 8);
entry = (Obj_3_bss_6D8C0 *)((u8 *)&lbl_3_bss_6D8C0 + (s16)slot * 16);
{
s16 id;
id = entry->unk_8;
value = entry->unk_4;
pkt = (*((const FontDrawPacket *)&lbl_1_rodata_26F8));
pkt.image = 0x8904;
pkt.x = pool->unk_5AC;
pkt.y = pool->unk_51C;
pkt.z = pool->unk_60;
fn_1_50190(&pkt, pool->unk_3F4, pool->unk_5B0, pool->unk_180, pool->unk_180, pool->unk_564,
pool->unk_180);
fn_1_49410(); fn_1_495B0(0x80000000); fn_1_4965C(2); fn_1_4955C(pool->unk_1C, pool->unk_1C) ;
fn_1_496FC(pool->unk_418, pool->unk_5B4);
fn_1_4954C(pool->unk_5B8); fn_1_49738( (u32)(fn_1_5233C)); fn_1_49748(pool->unk_188) ;
color0 = pool->unk_59C;
fn_1_49514(&color0);
fn_1_4AE0C((const char *)lbl_3_data_4B84, fn_1_14EEC4(cfg->unk_18, buf, mode));
fn_1_49410(); fn_1_495B0(0x80000000); fn_1_4965C(2); fn_1_4955C(pool->unk_1C, pool->unk_1C) ;
switch (state->unk_A) {
default:
case 5:
fn_1_496FC(pool->unk_5BC, pool->unk_5B4);
break;
case 0:
fn_1_496FC(pool->unk_5C0, pool->unk_5B4);
break;
}
fn_1_4954C(pool->unk_5B8); fn_1_49738( (u32)(fn_1_5233C)); fn_1_49748(pool->unk_188) ;
color1 = pool->unk_5A0;
fn_1_49514(&color1);
fn_1_4AE0C((const char *)fn_3_2B750(0x20, mode));
fn_1_49410(); fn_1_495B0(0x80000000); fn_1_4965C(2); fn_1_4955C(pool->unk_1C, pool->unk_1C) ;
switch (state->unk_A) {
default:
case 5:
fn_1_496FC(pool->unk_404, pool->unk_5B4);
break;
case 0:
fn_1_496FC(pool->unk_5C4, pool->unk_5B4);
break;
}
fn_1_4954C(pool->unk_5B8); fn_1_49738( (u32)(fn_1_5233C)); fn_1_49748(pool->unk_188) ;
color2 = pool->unk_5A4;
fn_1_49514(&color2);
fn_1_4AE0C((const char *)fn_3_2B750(0x21, mode));
fn_1_49410(); fn_1_495B0(0x80000000); fn_1_4965C(2); fn_1_4955C(pool->unk_1C, pool->unk_1C) ;
fn_1_496FC(pool->unk_418, pool->unk_5C8);
fn_1_4954C(pool->unk_5B8); fn_1_49738( (u32)(fn_1_5233C)); fn_1_49748(pool->unk_188) ;
fn_1_4AE0C((const char *)lbl_3_data_4B84, fn_1_14EA74(slot, buf, mode));
fn_1_49410(); fn_1_495B0(0x80000000); fn_1_4965C(2); fn_1_4955C(pool->unk_1C, pool->unk_1C) ;
fn_1_496FC(pool->unk_5BC, pool->unk_5C8);
fn_1_4954C(pool->unk_5B8); fn_1_49738( (u32)(fn_1_5233C)); fn_1_49748(pool->unk_188) ;
fn_1_4AE0C((const char *)&lbl_3_data_4B98, value);
fn_1_49410(); fn_1_495B0(0x80000000); fn_1_4965C(2); fn_1_4955C(pool->unk_1C, pool->unk_1C) ;
fn_1_496FC(pool->unk_5CC, pool->unk_5C8);
fn_1_4954C(pool->unk_5B8); fn_1_49738( (u32)(fn_1_5233C)); fn_1_49748(pool->unk_188) ;
color3 = pool->unk_5A8;
fn_1_49514(&color3);
fn_1_4AE0C((const char *)lbl_3_data_4B84, fn_1_14EE00(id, buf, mode));
}
fn_3_26A34(0xa6, 0xf8, 0xc8);
pkt = (*((const FontDrawPacket *)&lbl_1_rodata_26F8));
pkt.image = 0x890c;
pkt.x = pool->unk_544;
pkt.y = pool->unk_37C;
pkt.z = pool->unk_22C;
fn_1_4F734(&pkt);
fn_3_1C278(*(s16 *)((u8 *)&lbl_3_bss_20 + 0xce), lbl_3_bss_20.unk_0, lbl_3_bss_20.unk_8,
lbl_3_bss_20.unk_10, 0, pool->unk_188);
}

#pragma opt_common_subs reset


#pragma opt_propagation reset
/* fzgx:end fn_3_273F4 */

/* fzgx:begin fn_3_278F8 noprologue */
#include "types.h"
#include "rel/customize/globals.h"
#include "rel/customize/toolkit.h"


extern u32 lbl_801A6410;
extern void fn_1_46B4(u32, u32, u8 *, int);
extern const f32 lbl_3_rodata_740;
extern void fn_3_1ABD8(void *arg0, s16 x1, s16 y1, s16 x2, s16 y2, u32 *value);
extern void fn_3_1B130(void *, s16, s16, u32 *);
extern void fn_3_149AC(void);
extern void fn_3_1BA20(void *target, s16 x, s16 y, s16 z, s16 w, s32 *value);
extern void fn_3_1BF08(void *, s16, s16, s16, s16, u32 *);
extern u8 lbl_3_bss_A2458[8];
extern void fn_3_BD98(void);
extern void fn_3_BEF0(void);
extern void fn_3_BE88(void);
extern void fn_3_156A8(void);
extern void fn_80074188(s16, s16, s16, s16);
extern void fn_1_5233C(void *, void *);
extern struct fn_3_1A1D8_lbl_1_bss_9F8 lbl_1_bss_9F8;
extern u8 lbl_1_bss_38460[0x54];
extern u8 lbl_1_bss_7F0C0[];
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
extern void fn_3_15240(void *, s32, s16, u16, s32, s16);
extern s32 lbl_1_data_416B8[][3];
extern char *fn_1_7F49C(s16, s16, char *);
extern void fn_3_240A4(void);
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
extern u32 fn_1_F8DC4(s16, s16, void *);
extern char *fn_1_F8E30(s16, s16, char *);
extern s16 lbl_1_bss_962;
extern u32 strlen(const char *);
extern f32 fn_1_4B040(const char *);
extern s16 lbl_3_bss_20844;

#include "font.h"

#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") static void fn_3_278F8_fzgx_pool_prime1(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.699999988079071f;
}
static const unsigned long fn_3_278F8_fzgx_pool_table2[6] = {0xFFFFFF00, 0xFFFF0000, 0xFF000000, 0x0000FF00, 0xFFF200FF, 0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_278F8_fzgx_pool_keep2(void) { const unsigned long *volatile cp; cp = fn_3_278F8_fzgx_pool_table2; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_278F8_fzgx_pool_prime3(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.4583333432674408f;
    s = 284.0f;
    s = 329.0f;
    s = 100.0f;
    s = 0.9166666865348816f;
    s = 360.0f;
    s = 0.5416666865348816f;
    s = 441.0f;
    s = 332.0f;
    s = 345.0f;
    s = 358.0f;
    s = 0.48749998211860657f;
    s = 395.0f;
    s = 331.0f;
    s = 359.0f;
    s = 320.0f;
    s = 362.0f;
    s = 200.0f;
    s = 323.0f;
    s = 381.0f;
    s = 13.0f;
    s = 0.007843137718737125f;
    s = 6.0f;
    s = 7.0f;
    s = 0.14901961386203766f;
    s = 0.12941177189350128f;
    s = 132.0f;
    s = 150.0f;
    s = 0.800000011920929f;
    s = 0.30000001192092896f;
}
static const unsigned long fn_3_278F8_fzgx_pool_table4[1] = {0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_278F8_fzgx_pool_keep4(void) { const unsigned long *volatile cp; cp = fn_3_278F8_fzgx_pool_table4; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_278F8_fzgx_pool_prime5(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    d = 4503601774854144.0;
}
static const unsigned long fn_3_278F8_fzgx_pool_table6[43] = {0x00004A00, 0x00005400, 0x00003800, 0x00003E00, 0x00003700, 0x00005500, 0x00003000, 0x00003500, 0x00003A00, 0x00004000, 0x00004400, 0x00005000, 0x00003300, 0x00002E00, 0x00003100, 0x00004F00, 0x00003900, 0x00003D00, 0x00004C00, 0x00003F00, 0x00004800, 0x00005200, 0x00004500, 0x00005300, 0x00003C00, 0x00005600, 0x00004300, 0x00004200, 0x00003200, 0x00002F00, 0x00003400, 0x00003600, 0x00004D00, 0x00004600, 0x00004100, 0x00005100, 0x00004E00, 0x00004700, 0x00003B00, 0x00004B00, 0x00004900, 0xFFF200FF, 0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_278F8_fzgx_pool_keep6(void) { const unsigned long *volatile cp; cp = fn_3_278F8_fzgx_pool_table6; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_278F8_fzgx_pool_prime7(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 380.0f;
    s = 334.0f;
    s = 0.40625f;
}
static const unsigned long fn_3_278F8_fzgx_pool_table8[6] = {0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_278F8_fzgx_pool_keep8(void) { const unsigned long *volatile cp; cp = fn_3_278F8_fzgx_pool_table8; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_278F8_fzgx_pool_prime9(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 480.0f;
    s = 640.0f;
    s = 62.0f;
    s = 1.3411765098571777f;
    s = 8.0f;
    s = 0.125f;
    s = 1.0f;
    s = 0.5f;
    s = 215.0f;
    s = 3.0f;
    s = 180.0f;
    s = 90.0f;
    s = 240.0f;
    s = 44.0f;
    s = 89.9000015258789f;
    s = 40.0f;
    s = 16384.0f;
    s = 65536.0f;
    s = 60.0f;
    s = 80.0f;
    s = 460.0f;
    s = 0.6666666865348816f;
    s = 0.6078431606292725f;
    s = -3.0f;
    s = 0.0f;
    s = 0.6196078658103943f;
    s = 0.5058823823928833f;
    s = 216.0f;
    s = 0.20000000298023224f;
    s = 140.0f;
    s = 250.0f;
    s = 400.0f;
    s = 550.0f;
    s = 0.46666666865348816f;
    d = 4503599627370496.0;
}
static const unsigned long fn_3_278F8_fzgx_pool_table10[9] = {0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_278F8_fzgx_pool_keep10(void) { const unsigned long *volatile cp; cp = fn_3_278F8_fzgx_pool_table10; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_278F8_fzgx_pool_prime11(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = -0.5f;
    s = 182.04444885253906f;
    s = 10.0f;
}
static const unsigned long fn_3_278F8_fzgx_pool_table12[6] = {0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_278F8_fzgx_pool_keep12(void) { const unsigned long *volatile cp; cp = fn_3_278F8_fzgx_pool_table12; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_278F8_fzgx_pool_prime13(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 3.75f;
    s = 3.5f;
    s = 0.05000000074505806f;
}
static const unsigned long fn_3_278F8_fzgx_pool_table14[6] = {0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_278F8_fzgx_pool_keep14(void) { const unsigned long *volatile cp; cp = fn_3_278F8_fzgx_pool_table14; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_278F8_fzgx_pool_prime15(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.25f;
}
static const unsigned long fn_3_278F8_fzgx_pool_table16[6] = {0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_278F8_fzgx_pool_keep16(void) { const unsigned long *volatile cp; cp = fn_3_278F8_fzgx_pool_table16; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_278F8_fzgx_pool_prime17(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 3.5176470279693604f;
    s = 8.79411792755127f;
    s = 10.55294132232666f;
    s = 315.0f;
    s = 2.0f;
    s = 1.2999999523162842f;
    s = 0.6000000238418579f;
    s = 0.6274510025978088f;
    s = 0.7529411911964417f;
    s = 3.5999999046325684f;
    s = 9.0f;
}
static const unsigned long fn_3_278F8_fzgx_pool_table18[2] = {0x00000000, 0x41200000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_278F8_fzgx_pool_keep18(void) { const unsigned long *volatile cp; cp = fn_3_278F8_fzgx_pool_table18; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_278F8_fzgx_pool_prime19(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = -5.0f;
}
static const unsigned long fn_3_278F8_fzgx_pool_table20[16] = {0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000003, 0x00020001, 0x00000001, 0x00020003, 0x00000000, 0x40A00000, 0xC1700000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_278F8_fzgx_pool_keep20(void) { const unsigned long *volatile cp; cp = fn_3_278F8_fzgx_pool_table20; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_278F8_fzgx_pool_prime21(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 5.211764812469482f;
}
static const unsigned long fn_3_278F8_fzgx_pool_table22[2] = {0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_278F8_fzgx_pool_keep22(void) { const unsigned long *volatile cp; cp = fn_3_278F8_fzgx_pool_table22; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_278F8_fzgx_pool_prime23(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = -0.21176470816135406f;
}
static const unsigned long fn_3_278F8_fzgx_pool_table24[13] = {0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00FFFF00, 0x00FFFF00, 0x00FF0000, 0x00FF0000, 0x00FF0000, 0x00FF0000, 0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_278F8_fzgx_pool_keep24(void) { const unsigned long *volatile cp; cp = fn_3_278F8_fzgx_pool_table24; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_278F8_fzgx_pool_prime25(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 266.0f;
    s = 120.0f;
    s = 547.0f;
    s = 173.0f;
    s = 23.0f;
    s = 223.0f;
    s = 257.0f;
    s = 20.0f;
    s = 12.0f;
    s = 67.75f;
    s = 2.5f;
    s = 0.3499999940395355f;
    s = 0.15000000596046448f;
    s = 11.0f;
    s = 16.0f;
}
static const unsigned long fn_3_278F8_fzgx_pool_table26[4] = {0x00FFFF00, 0x00FFFF00, 0x00FF0000, 0x00FF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_278F8_fzgx_pool_keep26(void) { const unsigned long *volatile cp; cp = fn_3_278F8_fzgx_pool_table26; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_278F8_fzgx_pool_prime27(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 286.0f;
    s = 153.0f;
    s = 277.0f;
    s = -71.0f;
    s = 172.0f;
    s = 63.0f;
    s = 4.0f;
    s = 24.0f;
    s = 5.0f;
}
static const unsigned long fn_3_278F8_fzgx_pool_table28[4] = {0x00170018, 0x0019001F, 0xFFFFFF00, 0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_278F8_fzgx_pool_keep28(void) { const unsigned long *volatile cp; cp = fn_3_278F8_fzgx_pool_table28; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_278F8_fzgx_pool_prime29(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.10000000149011612f;
    s = 127.0f;
    s = -2.0f;
    s = 15.0f;
    s = 0.4166666567325592f;
}
static const unsigned long fn_3_278F8_fzgx_pool_table30[6] = {0x19FF1900, 0x19FF1900, 0x19FF1900, 0x00FFFF00, 0x00FFFF00, 0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_278F8_fzgx_pool_keep30(void) { const unsigned long *volatile cp; cp = fn_3_278F8_fzgx_pool_table30; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_278F8_fzgx_pool_prime31(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 161.0f;
    s = 278.0f;
    s = 184.0f;
    s = 47.0f;
    s = 197.0f;
    s = 269.0f;
    s = 181.0f;
    s = 152.0f;
    s = 297.0f;
    s = 34.25f;
    s = 38.0f;
    s = 198.0f;
    s = 276.0f;
}
static const unsigned long fn_3_278F8_fzgx_pool_table32[51] = {0x00FFFF00, 0x00FFFF00, 0x00FFFF00, 0x00FFFF00, 0x00006500, 0x00006D00, 0x00008000, 0x00005800, 0x00006900, 0x00007500, 0x00006400, 0x00007400, 0x00006300, 0x00006C00, 0x00005A00, 0x00006E00, 0x00008200, 0x00006B00, 0x00007900, 0x00006800, 0x00006A00, 0x00005900, 0x00006F00, 0x00005700, 0x00007200, 0x00007E00, 0x00007300, 0x00007100, 0x00005B00, 0x00008100, 0x00006200, 0x00007A00, 0x00005D00, 0x00007C00, 0x00005C00, 0x00006100, 0x00006000, 0x00005E00, 0x00007F00, 0x00005F00, 0x00007700, 0x00007000, 0x00007600, 0x00007800, 0x00007D00, 0x00006700, 0x00007B00, 0x00006600, 0x00FFFF00, 0x00FFFF00, 0x00FFFF00};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_278F8_fzgx_pool_keep32(void) { const unsigned long *volatile cp; cp = fn_3_278F8_fzgx_pool_table32; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_278F8_fzgx_pool_prime33(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.75f;
    s = 37.0f;
    s = 74.0f;
    s = 26.0f;
    s = 70.0f;
}
static const unsigned long fn_3_278F8_fzgx_pool_table34[4] = {0x00FFFF00, 0x00FFFF00, 0x00FFFF00, 0x00FFFF00};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_278F8_fzgx_pool_keep34(void) { const unsigned long *volatile cp; cp = fn_3_278F8_fzgx_pool_table34; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_278F8_fzgx_pool_prime35(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 147.0f;
    s = 317.0f;
    s = 122.0f;
    s = 156.0f;
    s = 304.0f;
    s = 600.0f;
    s = 0.10000002384185791f;
    s = 0.3399999737739563f;
    s = -102.0f;
    s = 102.0f;
    s = 0.8999999761581421f;
    s = 0.6600000262260437f;
    s = 95.0f;
    s = 84.0f;
}
static const unsigned long fn_3_278F8_fzgx_pool_table36[5] = {0x00230024, 0x00250000, 0xFFFFFF00, 0xFFFF0000, 0xFFF20000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_278F8_fzgx_pool_keep36(void) { const unsigned long *volatile cp; cp = fn_3_278F8_fzgx_pool_table36; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_278F8_fzgx_pool_prime37(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 116.0f;
    s = 30.0f;
    s = 34.0f;
    s = 195.0f;
    s = 270.0f;
    s = 202.0f;
    s = 14.0f;
    s = 204.0f;
    s = 21.5f;
    s = 1.5f;
    s = 48.0f;
    s = 117.0f;
    s = 166.0f;
    s = 255.0f;
    s = 29.0f;
}
static const unsigned long fn_3_278F8_fzgx_pool_table38[4] = {0x19FF1900, 0x19FF1900, 0x19FF1900, 0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_278F8_fzgx_pool_keep38(void) { const unsigned long *volatile cp; cp = fn_3_278F8_fzgx_pool_table38; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_278F8_fzgx_pool_prime39(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 27.0f;
    s = 64.0f;
    s = 128.0f;
    s = 199.0f;
    s = 214.0f;
    s = 194.0f;
    s = 249.0f;
    s = 157.0f;
    s = 282.0f;
}
#pragma section code_type ".text"


extern void fn_3_2406C(void);
extern void fn_1_51564(u16, u16, u16, u16, u16, u16);
extern void fn_1_5158C(FontDrawPacket *, u32, s16, s16);
extern f32 lbl_8006D188(s32);



void fn_3_278F8(s16 x, s16 y, s16 z, s16 value, s16 id, s16 enabled, s16 level, s16 special,
                u32 icon, s16 left, s16 right) {
    FontDrawPacket pkt;
    f32 back;
    s16 digit;
    void (*cb)(void);
    u32 t;
    f32 pulse;

    back = (z - 20);
    cb = fn_3_2406C;

    pkt = (*(const FontDrawPacket *)&lbl_1_rodata_26F8);
    pkt.image = icon;
    pkt.x = x;
    pkt.y = y;
    pkt.z = z;
    pkt.flags = 10;
    if (cb) {
        pkt.vertex_callback = (void (*)(const FontDrawPacket *, FontVertex *))cb;
        pkt.flags |= 0x4000000;
    }
    pkt.alpha = 1.0f;
    fn_1_4F734(&pkt);

    if (enabled) {
        pkt = (*(const FontDrawPacket *)&lbl_1_rodata_26F8);
        pkt.image = 0xA324;
        pkt.x = x;
        pkt.y = (y - 10);
        pkt.z = (z + 1);
        pkt.flags = 10;
        if (cb) {
            pkt.vertex_callback = (void (*)(const FontDrawPacket *, FontVertex *))cb;
            pkt.flags |= 0x4000000;
        }
        pkt.alpha = 1.0f;
        fn_1_4F734(&pkt);
    } else {
        value = value < 0 ? 0 : (value > 99 ? 99 : value);

        pkt = (*(const FontDrawPacket *)&lbl_1_rodata_26F8);
        pkt.image = 0xA302;
        pkt.x = (x - 27);
        pkt.y = (y + 16);
        pkt.z = (z + 1);
        if (cb) {
            pkt.vertex_callback = (void (*)(const FontDrawPacket *, FontVertex *))cb;
            pkt.flags |= 0x4000000;
        }
        pkt.scale_x = pkt.scale_y = 0.8f;
        pkt.alpha = 1.0f;
        fn_1_4F734(&pkt);

        digit = value / 10 % 10;
        pkt = (*(const FontDrawPacket *)&lbl_1_rodata_26F8);
        pkt.image = 0xA31F;
        pkt.x = (x + 3);
        pkt.y = (y + 16);
        pkt.z = (z + 1);
        if (cb) {
            pkt.vertex_callback = (void (*)(const FontDrawPacket *, FontVertex *))cb;
            pkt.flags |= 0x4000000;
        }
        pkt.alpha = 1.0f;
        fn_1_51564(0, 0, 12, 16, 10, 1);
        fn_1_5158C(&pkt, pkt.image, digit % 10, digit / 10);
        fn_1_4F734(&pkt);

        value = value % 10;
        pkt = (*(const FontDrawPacket *)&lbl_1_rodata_26F8);
        pkt.image = 0xA31F;
        pkt.x = (x + 15);
        pkt.y = (y + 16);
        pkt.z = (z + 1);
        if (cb) {
            pkt.vertex_callback = (void (*)(const FontDrawPacket *, FontVertex *))cb;
            pkt.flags |= 0x4000000;
        }
        pkt.alpha = 1.0f;
        fn_1_51564(0, 0, 12, 16, 10, 1);
        fn_1_5158C(&pkt, pkt.image, value % 10, value / 10);
        fn_1_4F734(&pkt);
    }

    if (level) {
        pkt = (*(const FontDrawPacket *)&lbl_1_rodata_26F8);
        t = lbl_801A66A0;
        pkt.image = 0xA30C;
        pkt.x = x;
        pkt.y = (y - 10);
        pkt.z = (z + 1);
        pkt.flags = 10;
        pkt.rotation_z = 182.04444885253906f * (t % 360);
        pulse = 0.125f * lbl_8006D188(182.04444885253906f * (t * 2 % 360));
        pkt.scale_x = pkt.scale_y = 1.0f + pulse;
        if (cb) {
            pkt.vertex_callback = (void (*)(const FontDrawPacket *, FontVertex *))cb;
            pkt.flags |= 0x4000000;
        }
        pkt.alpha = 1.0f;
        fn_1_4F734(&pkt);

        pkt = (*(const FontDrawPacket *)&lbl_1_rodata_26F8);
        pkt.image = 0xA30B;
        pkt.x = x;
        pkt.y = (y - 10);
        pkt.z = back;
        pkt.flags = 10;
        if (cb) {
            pkt.vertex_callback = (void (*)(const FontDrawPacket *, FontVertex *))cb;
            pkt.flags |= 0x4000000;
        }
        pkt.alpha = 1.0f;
        fn_1_4F734(&pkt);
    }

    if (special) {
        pkt = (*(const FontDrawPacket *)&lbl_1_rodata_26F8);
        pkt.image = 0xA30F;
        pkt.x = x;
        pkt.y = (y - 10);
        pkt.z = back;
        pkt.flags = 10;
        if (cb) {
            pkt.vertex_callback = (void (*)(const FontDrawPacket *, FontVertex *))cb;
            pkt.flags |= 0x4000000;
        }
        pkt.alpha = 1.0f;
        fn_1_4F734(&pkt);
    }

    if (left) {
        pkt = (*(const FontDrawPacket *)&lbl_1_rodata_26F8);
        pkt.image = 0xA323;
        pkt.x = (x - 26);
        if (left > 1) {
            pkt.image = 0xA322;
            pkt.x = (x - 28);
        }
        pkt.y = (y - 36);
        pkt.z = z;
        pkt.flags = 7;
        if (cb) {
            pkt.vertex_callback = (void (*)(const FontDrawPacket *, FontVertex *))cb;
            pkt.flags |= 0x4000000;
        }
        pkt.alpha = 1.0f;
        fn_1_4F734(&pkt);
    }

    if (right) {
        pkt = (*(const FontDrawPacket *)&lbl_1_rodata_26F8);
        pkt.image = 0xA323;
        pkt.x = (x + 26);
        if (right > 1) {
            pkt.image = 0xA322;
            pkt.x = (x + 28);
        }
        pkt.y = (y - 36);
        pkt.z = z;
        pkt.flags = 0x80005;
        if (cb) {
            pkt.vertex_callback = (void (*)(const FontDrawPacket *, FontVertex *))cb;
            pkt.flags |= 0x4000000;
        }
        pkt.alpha = 1.0f;
        fn_1_4F734(&pkt);
    }
}
/* fzgx:end fn_3_278F8 */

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
    void *unk50;
    u8 pad54[4];
} Packet;



void fn_3_28378(s16 arg0, s16 arg1, s16 arg2, s32 arg3) {
    u32 fzgx_value;
    s16 c = arg2;
    s32 d = arg3;
    void *fnptr = &fn_3_2406C;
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

/* fzgx:begin fn_3_286BC noprologue */
#include "types.h"
#include "rel/customize/globals.h"
#include "rel/customize/toolkit.h"


extern u32 lbl_801A6410;
extern void fn_1_46B4(u32, u32, u8 *, int);
extern const f32 lbl_3_rodata_740;
extern void fn_3_1ABD8(void *arg0, s16 x1, s16 y1, s16 x2, s16 y2, u32 *value);
extern void fn_3_1B130(void *, s16, s16, u32 *);
extern void fn_3_149AC(void);
extern void fn_3_1BA20(void *target, s16 x, s16 y, s16 z, s16 w, s32 *value);
extern void fn_3_1BF08(void *, s16, s16, s16, s16, u32 *);
extern u8 lbl_3_bss_A2458[8];
extern void fn_3_BD98(void);
extern void fn_3_BEF0(void);
extern void fn_3_BE88(void);
extern void fn_3_156A8(void);
extern void fn_80074188(s16, s16, s16, s16);
extern void fn_1_5233C(void *, void *);
extern struct fn_3_1A1D8_lbl_1_bss_9F8 lbl_1_bss_9F8;
extern u8 lbl_1_bss_38460[0x54];
extern u8 lbl_1_bss_7F0C0[];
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
extern void fn_3_15240(void *, s32, s16, u16, s32, s16);
extern s32 lbl_1_data_416B8[][3];
extern char *fn_1_7F49C(s16, s16, char *);
extern void fn_3_240A4(void);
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
extern u32 fn_1_F8DC4(s16, s16, void *);
extern char *fn_1_F8E30(s16, s16, char *);
extern s16 lbl_1_bss_962;
extern u32 strlen(const char *);
extern f32 fn_1_4B040(const char *);
extern s16 lbl_3_bss_20844;

#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") static void fn_3_286BC_fzgx_pool_prime1(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.699999988079071f;
}
static const unsigned long fn_3_286BC_fzgx_pool_table2[6] = {0xFFFFFF00, 0xFFFF0000, 0xFF000000, 0x0000FF00, 0xFFF200FF, 0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_286BC_fzgx_pool_keep2(void) { const unsigned long *volatile cp; cp = fn_3_286BC_fzgx_pool_table2; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_286BC_fzgx_pool_prime3(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.4583333432674408f;
    s = 284.0f;
    s = 329.0f;
    s = 100.0f;
    s = 0.9166666865348816f;
    s = 360.0f;
    s = 0.5416666865348816f;
    s = 441.0f;
    s = 332.0f;
    s = 345.0f;
    s = 358.0f;
    s = 0.48749998211860657f;
    s = 395.0f;
    s = 331.0f;
    s = 359.0f;
    s = 320.0f;
    s = 362.0f;
    s = 200.0f;
    s = 323.0f;
    s = 381.0f;
    s = 13.0f;
    s = 0.007843137718737125f;
    s = 6.0f;
    s = 7.0f;
    s = 0.14901961386203766f;
    s = 0.12941177189350128f;
    s = 132.0f;
    s = 150.0f;
    s = 0.800000011920929f;
    s = 0.30000001192092896f;
}
static const unsigned long fn_3_286BC_fzgx_pool_table4[1] = {0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_286BC_fzgx_pool_keep4(void) { const unsigned long *volatile cp; cp = fn_3_286BC_fzgx_pool_table4; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_286BC_fzgx_pool_prime5(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    d = 4503601774854144.0;
}
static const unsigned long fn_3_286BC_fzgx_pool_table6[43] = {0x00004A00, 0x00005400, 0x00003800, 0x00003E00, 0x00003700, 0x00005500, 0x00003000, 0x00003500, 0x00003A00, 0x00004000, 0x00004400, 0x00005000, 0x00003300, 0x00002E00, 0x00003100, 0x00004F00, 0x00003900, 0x00003D00, 0x00004C00, 0x00003F00, 0x00004800, 0x00005200, 0x00004500, 0x00005300, 0x00003C00, 0x00005600, 0x00004300, 0x00004200, 0x00003200, 0x00002F00, 0x00003400, 0x00003600, 0x00004D00, 0x00004600, 0x00004100, 0x00005100, 0x00004E00, 0x00004700, 0x00003B00, 0x00004B00, 0x00004900, 0xFFF200FF, 0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_286BC_fzgx_pool_keep6(void) { const unsigned long *volatile cp; cp = fn_3_286BC_fzgx_pool_table6; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_286BC_fzgx_pool_prime7(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 380.0f;
    s = 334.0f;
    s = 0.40625f;
}
static const unsigned long fn_3_286BC_fzgx_pool_table8[6] = {0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_286BC_fzgx_pool_keep8(void) { const unsigned long *volatile cp; cp = fn_3_286BC_fzgx_pool_table8; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_286BC_fzgx_pool_prime9(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 480.0f;
    s = 640.0f;
    s = 62.0f;
    s = 1.3411765098571777f;
    s = 8.0f;
    s = 0.125f;
    s = 1.0f;
    s = 0.5f;
    s = 215.0f;
    s = 3.0f;
    s = 180.0f;
    s = 90.0f;
    s = 240.0f;
    s = 44.0f;
    s = 89.9000015258789f;
    s = 40.0f;
    s = 16384.0f;
    s = 65536.0f;
    s = 60.0f;
    s = 80.0f;
    s = 460.0f;
    s = 0.6666666865348816f;
    s = 0.6078431606292725f;
    s = -3.0f;
    s = 0.0f;
    s = 0.6196078658103943f;
    s = 0.5058823823928833f;
    s = 216.0f;
    s = 0.20000000298023224f;
    s = 140.0f;
    s = 250.0f;
    s = 400.0f;
    s = 550.0f;
    s = 0.46666666865348816f;
    d = 4503599627370496.0;
}
static const unsigned long fn_3_286BC_fzgx_pool_table10[9] = {0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_286BC_fzgx_pool_keep10(void) { const unsigned long *volatile cp; cp = fn_3_286BC_fzgx_pool_table10; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_286BC_fzgx_pool_prime11(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = -0.5f;
    s = 182.04444885253906f;
    s = 10.0f;
}
static const unsigned long fn_3_286BC_fzgx_pool_table12[6] = {0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_286BC_fzgx_pool_keep12(void) { const unsigned long *volatile cp; cp = fn_3_286BC_fzgx_pool_table12; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_286BC_fzgx_pool_prime13(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 3.75f;
    s = 3.5f;
    s = 0.05000000074505806f;
}
static const unsigned long fn_3_286BC_fzgx_pool_table14[6] = {0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_286BC_fzgx_pool_keep14(void) { const unsigned long *volatile cp; cp = fn_3_286BC_fzgx_pool_table14; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_286BC_fzgx_pool_prime15(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.25f;
}
static const unsigned long fn_3_286BC_fzgx_pool_table16[6] = {0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_286BC_fzgx_pool_keep16(void) { const unsigned long *volatile cp; cp = fn_3_286BC_fzgx_pool_table16; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_286BC_fzgx_pool_prime17(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 3.5176470279693604f;
    s = 8.79411792755127f;
    s = 10.55294132232666f;
    s = 315.0f;
    s = 2.0f;
    s = 1.2999999523162842f;
    s = 0.6000000238418579f;
    s = 0.6274510025978088f;
    s = 0.7529411911964417f;
    s = 3.5999999046325684f;
    s = 9.0f;
}
static const unsigned long fn_3_286BC_fzgx_pool_table18[2] = {0x00000000, 0x41200000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_286BC_fzgx_pool_keep18(void) { const unsigned long *volatile cp; cp = fn_3_286BC_fzgx_pool_table18; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_286BC_fzgx_pool_prime19(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = -5.0f;
}
static const unsigned long fn_3_286BC_fzgx_pool_table20[16] = {0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000003, 0x00020001, 0x00000001, 0x00020003, 0x00000000, 0x40A00000, 0xC1700000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_286BC_fzgx_pool_keep20(void) { const unsigned long *volatile cp; cp = fn_3_286BC_fzgx_pool_table20; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_286BC_fzgx_pool_prime21(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 5.211764812469482f;
}
static const unsigned long fn_3_286BC_fzgx_pool_table22[2] = {0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_286BC_fzgx_pool_keep22(void) { const unsigned long *volatile cp; cp = fn_3_286BC_fzgx_pool_table22; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_286BC_fzgx_pool_prime23(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = -0.21176470816135406f;
}
static const unsigned long fn_3_286BC_fzgx_pool_table24[13] = {0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00FFFF00, 0x00FFFF00, 0x00FF0000, 0x00FF0000, 0x00FF0000, 0x00FF0000, 0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_286BC_fzgx_pool_keep24(void) { const unsigned long *volatile cp; cp = fn_3_286BC_fzgx_pool_table24; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_286BC_fzgx_pool_prime25(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 266.0f;
    s = 120.0f;
    s = 547.0f;
    s = 173.0f;
    s = 23.0f;
    s = 223.0f;
    s = 257.0f;
    s = 20.0f;
    s = 12.0f;
    s = 67.75f;
    s = 2.5f;
    s = 0.3499999940395355f;
    s = 0.15000000596046448f;
    s = 11.0f;
    s = 16.0f;
}
static const unsigned long fn_3_286BC_fzgx_pool_table26[4] = {0x00FFFF00, 0x00FFFF00, 0x00FF0000, 0x00FF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_286BC_fzgx_pool_keep26(void) { const unsigned long *volatile cp; cp = fn_3_286BC_fzgx_pool_table26; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_286BC_fzgx_pool_prime27(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 286.0f;
    s = 153.0f;
    s = 277.0f;
    s = -71.0f;
    s = 172.0f;
    s = 63.0f;
    s = 4.0f;
    s = 24.0f;
    s = 5.0f;
}
static const unsigned long fn_3_286BC_fzgx_pool_table28[4] = {0x00170018, 0x0019001F, 0xFFFFFF00, 0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_286BC_fzgx_pool_keep28(void) { const unsigned long *volatile cp; cp = fn_3_286BC_fzgx_pool_table28; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_286BC_fzgx_pool_prime29(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.10000000149011612f;
    s = 127.0f;
    s = -2.0f;
    s = 15.0f;
    s = 0.4166666567325592f;
}
static const unsigned long fn_3_286BC_fzgx_pool_table30[6] = {0x19FF1900, 0x19FF1900, 0x19FF1900, 0x00FFFF00, 0x00FFFF00, 0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_286BC_fzgx_pool_keep30(void) { const unsigned long *volatile cp; cp = fn_3_286BC_fzgx_pool_table30; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_286BC_fzgx_pool_prime31(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 161.0f;
    s = 278.0f;
    s = 184.0f;
    s = 47.0f;
    s = 197.0f;
    s = 269.0f;
    s = 181.0f;
    s = 152.0f;
    s = 297.0f;
    s = 34.25f;
    s = 38.0f;
    s = 198.0f;
    s = 276.0f;
}
static const unsigned long fn_3_286BC_fzgx_pool_table32[51] = {0x00FFFF00, 0x00FFFF00, 0x00FFFF00, 0x00FFFF00, 0x00006500, 0x00006D00, 0x00008000, 0x00005800, 0x00006900, 0x00007500, 0x00006400, 0x00007400, 0x00006300, 0x00006C00, 0x00005A00, 0x00006E00, 0x00008200, 0x00006B00, 0x00007900, 0x00006800, 0x00006A00, 0x00005900, 0x00006F00, 0x00005700, 0x00007200, 0x00007E00, 0x00007300, 0x00007100, 0x00005B00, 0x00008100, 0x00006200, 0x00007A00, 0x00005D00, 0x00007C00, 0x00005C00, 0x00006100, 0x00006000, 0x00005E00, 0x00007F00, 0x00005F00, 0x00007700, 0x00007000, 0x00007600, 0x00007800, 0x00007D00, 0x00006700, 0x00007B00, 0x00006600, 0x00FFFF00, 0x00FFFF00, 0x00FFFF00};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_286BC_fzgx_pool_keep32(void) { const unsigned long *volatile cp; cp = fn_3_286BC_fzgx_pool_table32; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_286BC_fzgx_pool_prime33(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.75f;
    s = 37.0f;
    s = 74.0f;
    s = 26.0f;
    s = 70.0f;
}
static const unsigned long fn_3_286BC_fzgx_pool_table34[4] = {0x00FFFF00, 0x00FFFF00, 0x00FFFF00, 0x00FFFF00};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_286BC_fzgx_pool_keep34(void) { const unsigned long *volatile cp; cp = fn_3_286BC_fzgx_pool_table34; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_286BC_fzgx_pool_prime35(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 147.0f;
    s = 317.0f;
    s = 122.0f;
    s = 156.0f;
    s = 304.0f;
    s = 600.0f;
    s = 0.10000002384185791f;
    s = 0.3399999737739563f;
    s = -102.0f;
    s = 102.0f;
    s = 0.8999999761581421f;
    s = 0.6600000262260437f;
    s = 95.0f;
    s = 84.0f;
}
static const unsigned long fn_3_286BC_fzgx_pool_table36[5] = {0x00230024, 0x00250000, 0xFFFFFF00, 0xFFFF0000, 0xFFF20000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_286BC_fzgx_pool_keep36(void) { const unsigned long *volatile cp; cp = fn_3_286BC_fzgx_pool_table36; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_286BC_fzgx_pool_prime37(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 116.0f;
    s = 30.0f;
    s = 34.0f;
    s = 195.0f;
    s = 270.0f;
    s = 202.0f;
    s = 14.0f;
    s = 204.0f;
    s = 21.5f;
    s = 1.5f;
    s = 48.0f;
    s = 117.0f;
    s = 166.0f;
    s = 255.0f;
    s = 29.0f;
}
static const unsigned long fn_3_286BC_fzgx_pool_table38[4] = {0x19FF1900, 0x19FF1900, 0x19FF1900, 0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_286BC_fzgx_pool_keep38(void) { const unsigned long *volatile cp; cp = fn_3_286BC_fzgx_pool_table38; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_286BC_fzgx_pool_prime39(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 27.0f;
    s = 64.0f;
    s = 128.0f;
    s = 199.0f;
    s = 214.0f;
    s = 194.0f;
    s = 249.0f;
    s = 157.0f;
    s = 282.0f;
}
#pragma section code_type ".text"

#include "font.h"


typedef struct { f32 x, y, z; } fn_3_286BC_Vec;
struct fn_3_286BC_Copy88 { u32 a[22]; };




extern s32 fn_1_F7EDC(s16);
extern u16 fn_1_A5DB0(void);
extern u32 fn_1_8D5F0(s16);
extern s32 fn_1_F7C48(s16);
extern s16 fn_1_8D640(s16);
extern void fn_3_2406C(void);
struct Sig_fn_3_20374_fn_3_20374_Arg0 { u32 unk_0, unk_4, unk_8; };
extern s32 fn_3_20374(struct Sig_fn_3_20374_fn_3_20374_Arg0 *);
extern u32 fn_1_8D3F8(void *, void *, void *, void *);
extern void fn_1_133DBC(void *);
extern void fn_1_134AD4(void);
extern u32 fn_1_13ABA8(u32);
extern int fn_1_4F734(FontDrawPacket *);
extern void fn_1_51678(FontDrawPacket *, u32, s16, s16, s16, s16);
extern void fn_3_7A08(s16 *, s16 *, int);
extern f32 lbl_8006D188(u32);
extern void fn_3_2A2F8(s16, s16, s16, s16, s32);
extern u32 fn_3_278F8(s16, s16, u32, s16, s16, s16, s16, s16, u32, u32, u32);
extern void fn_3_28378(s16, s16, u32, u32);
extern u32 fn_3_1C8D0(s16, void *, f32);

static inline void fn_3_286BC_SetViewport(s16 x, s16 y, s16 w, s16 h) {
    lbl_3_bss_A2460.unk_4 = w;
    lbl_3_bss_A2460.unk_0 = x;
    lbl_3_bss_A2460.unk_6 = h;
    lbl_3_bss_A2460.unk_2 = y;
}

#define PACKF(p,n) (*(f32 *)&(p).a[(n)])
#define SCROLL (*(s16 *)((u8 *)&lbl_3_bss_20 + 0xC4))

void fn_3_286BC(void) {
    s32 x;
    s32 y;
    s16 col;
    s32 v1;
    u32 edge;
    u32 width;
    s16 sx;
    s16 sy;
    s16 id;
    s16 enabled;
    s16 special;
    s16 level;
    u32 icon;
    s16 row;
    Obj_3_bss_F0 *p_lbl_3_bss_F0;
    s16 v0;
    u32 v2;
    s16 v3;
    s32 v4;
    s16 v5;
    f32 v7;
    f32 v8;
    f32 v9;
    f32 v10;
    f32 v12;
    f32 v13;
    s16 first, last;
    struct fn_3_286BC_Copy88 packet2;
    struct fn_3_286BC_Copy88 packet1;
    s16 maxrows;
    Obj_3_bss_2C584 *entry;
    f32 pulse, scale;
    u16 t2;

    v1 = 0;
    v0 = 0;
    while (v0 < 41) {
        if ((fn_1_8D5F0(v0) & 0x10000000) != 0 && fn_1_F7EDC(v0) != 0) {
            v1 = 1;
            break;
        }
        v0++;
    }
    p_lbl_3_bss_F0 = &lbl_3_bss_F0;
    v2 = p_lbl_3_bss_F0->unk_24;
    if ((v2 & 0x80000000) && (v2 & 0x800000)) {
        v4 = 1;
        if (p_lbl_3_bss_F0->unk_28 > 0) v4 = -1;
        v5 = v4;
        v7 = 76.0f;
        v8 = (v7 * v5);
        v9 = (v7 * (SCROLL - v5));
        v3 = (v9 + (v8 * ((f32)lbl_3_bss_F0.unk_2A / lbl_3_bss_F0.unk_2C)));
    } else {
        v3 = (SCROLL * 76);
    }
    t2 = fn_1_A5DB0();
    v10 = t2 / 480.0f;
    v12 = 229.0f;
    v13 = 74.0f;
    fn_3_286BC_SetViewport(0, v13 * v10, 640, v12 * v10);
    {
    fn_3_286BC_Vec loc_1C = {0.0f, -20.0f, 0.0f};
    packet1 = (*(struct fn_3_286BC_Copy88 *)&lbl_1_rodata_26F8);
    PACKF(packet1,1) = 320.0f;
    PACKF(packet1,2) = 299.0f + v3;
    PACKF(packet1,3) = 80.0f;
    packet1.a[12] = 10;
    packet1.a[12] |= 0x04000000;
    packet1.a[20] = (u32)fn_3_2406C;
    lbl_3_bss_241E0.unk_38 = 1;
    lbl_3_bss_241E0.unk_58 = 1;
    lbl_3_bss_241E0.unk_4 = 0.0f;
    lbl_3_bss_241E0.unk_0 = 0.0f;
    lbl_3_bss_241E0.unk_8 = lbl_3_bss_241E0.unk_20;
    lbl_3_bss_241E0.unk_C = lbl_3_bss_241E0.unk_24;
    lbl_3_bss_241E0.unk_48 = 1.3333333730697632f;
    fn_1_8D3F8(&lbl_3_bss_241E0, &packet1, fn_3_20374, &loc_1C);
    }
    fn_1_133DBC((void *)1);
    fn_1_134AD4();
    fn_1_13ABA8(0x28000000);
    packet2 = (*(struct fn_3_286BC_Copy88 *)&lbl_1_rodata_26F8);
    packet2.a[0] = 0xA310;
    PACKF(packet2,1) = 63.0f;
    PACKF(packet2,2) = 16.0f;
    PACKF(packet2,3) = 10.0f;
    fn_1_4F734((FontDrawPacket *)&packet2);
    maxrows = 3;
    if (v1 == 1) maxrows = 5;
    fn_3_7A08(&first, &last, 3);
    if (first > 0 || ((p_lbl_3_bss_F0->unk_24 & 0x80000000) && (p_lbl_3_bss_F0->unk_24 & 0x800000) && lbl_3_bss_F0.unk_2C < 0)) {
        packet2 = (*(struct fn_3_286BC_Copy88 *)&lbl_1_rodata_26F8);
        packet2.a[0] = 0xA30D;
        PACKF(packet2,1) = 320.0f;
        PACKF(packet2,2) = 69.0f;
        PACKF(packet2,3) = 85.0f;
        PACKF(packet2,4) = PACKF(packet2,5) = 1.0f;
        PACKF(packet2,11) = 1.0f;
        packet2.a[12] = 10;
        fn_1_51678((FontDrawPacket *)&packet2, 0xA30D, 0, 0, 20, 12);
        if ((p_lbl_3_bss_F0->unk_24 & 0x80000000) && (p_lbl_3_bss_F0->unk_24 & 0x800000) && lbl_3_bss_F0.unk_2C < 0) {
            pulse = lbl_8006D188((s32)(182.04444885253906f * (180.0f * ((f32)lbl_3_bss_F0.unk_2A / lbl_3_bss_F0.unk_2C))));
            PACKF(packet2,4) *= 1.0f + 0.5f * pulse;
            PACKF(packet2,5) *= 1.0f + 0.5f * pulse;
            PACKF(packet2,11) = 1.0f - 0.5f * pulse;
        }
        fn_1_4F734((FontDrawPacket *)&packet2);
    }
    if (last < maxrows || ((p_lbl_3_bss_F0->unk_24 & 0x80000000) && (p_lbl_3_bss_F0->unk_24 & 0x800000) && lbl_3_bss_F0.unk_2C > 0)) {
        packet2 = (*(struct fn_3_286BC_Copy88 *)&lbl_1_rodata_26F8);
        packet2.a[0] = 0xA30D;
        PACKF(packet2,1) = 320.0f;
        PACKF(packet2,2) = 309.0f;
        PACKF(packet2,3) = 85.0f;
        PACKF(packet2,4) = PACKF(packet2,5) = 1.0f;
        PACKF(packet2,11) = 1.0f;
        packet2.a[12] = 10;
        fn_1_51678((FontDrawPacket *)&packet2, 0xA30D, 20, 0, 20, 12);
        if ((p_lbl_3_bss_F0->unk_24 & 0x80000000) && (p_lbl_3_bss_F0->unk_24 & 0x800000) && lbl_3_bss_F0.unk_2C > 0) {
            pulse = lbl_8006D188((s32)(182.04444885253906f * (180.0f * ((f32)lbl_3_bss_F0.unk_2A / lbl_3_bss_F0.unk_2C))));
            PACKF(packet2,4) *= 1.0f + 0.5f * pulse;
            PACKF(packet2,5) *= 1.0f + 0.5f * pulse;
            PACKF(packet2,11) = 1.0f - 0.5f * pulse;
        }
        fn_1_4F734((FontDrawPacket *)&packet2);
    }
    fn_3_2A2F8(552, 25, 5, 15, *(s32 *)(lbl_1_bss_7F0C0 + 0x48F8));
    for (row = 0; row < 7; row++) {
        for (col = 0; col < 7; col++) {
            entry = (Obj_3_bss_2C584 *)((u8 *)&lbl_3_bss_2C584 + row * 56 + col * 8);
            edge = 0;
            id = entry->unk_0;
            enabled = entry->unk_4 >> 31;
            special = (entry->unk_4 >> 27) & 1;
            level = fn_1_F7C48(id);
            icon = 0xA305;
            if (special == 1) level = 0;
            if (fn_1_8D5F0(id) & 0x10000000) icon = 0xA306;
            if (id != -1 && !(entry->unk_4 & 0x40000000)) {
                sx = 74 + col * 82;
                sy = 113 + row * 76;
                if (col == 0) edge = 2;
                if (col == 6) width = 2;
                else if ((v1 == 0 && id == 30) || (v1 == 1 && id == 40)) width = 2;
                else width = 1;
                fn_3_278F8(sx, (sy + v3), 90, fn_1_8D640(id), id, enabled, level, special, icon, edge, width);
                if (id == lbl_3_data_C4) {
                    fn_3_28378(sx, (sy - 10 + v3), 81, 0xA30E);
                }
            }
        }
    }
    fn_3_1C8D0(fn_1_F7EDC(lbl_3_data_C4) != 0 ? lbl_3_data_C4 : -1, 0, 1.0f);
}
/* fzgx:end fn_3_286BC */

/* fzgx:begin fn_3_28EBC noprologue */
#include "font.h"

#pragma force_active on
static const u32 fzgx_pool_table_18c[] = {0x3F000000,0x43570000,0x40400000,0x43340000,0x42B40000,0x43700000,0x42300000,0x42B3CCCD,0x42200000,0x46800000,0x47800000,0x42700000,0x42A00000,0x43E60000,0x3F2AAAAB,0x3F1B9B9C,0xC0400000,0x00000000,0x3F1E9E9F,0x3F018182,0x43580000,0x3E4CCCCD,0x430C0000,0x437A0000,0x43C80000,0x44098000,0x3EEEEEEF};  /* fzgx-allow: A1 retail pool bytes */
static const u32 fn_3_28EBC_fzgx_pool_table_200[] = {0x00000000,0x41200000,0xC0A00000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0x00000000,0xBF000000};  /* fzgx-allow: A1 retail pool bytes */
#pragma force_active reset


struct fn_3_28EBC_Copy88 {
    u32 id;
    f32 x, y, z, sx, sy;
    u8 pad18[0x10];
    s16 angle;
    u8 pad2a[2];
    f32 alpha;
    u32 flags;
    u8 pad34[0x1c];
    void (*callback)(void);
    u32 end;
};
struct fn_3_28EBC_lbl_3_rodata_768 {
    u8 pad_0[0x98];
    f64 unk_98;
    u8 pad_a0[0xe4];
    f32 eighth;
    f32 one;
    u8 pad18c[0x6c];
    f64 unsigned_bias;
    u8 pad200[0x28];
    f32 degrees;
};






extern void fn_3_2406C(void);
extern f32 lbl_8006D188(u32);

#define finish(p, cb, one) finish_impl(p, cb)
static inline void finish_impl(struct fn_3_28EBC_Copy88 *p, void (*cb)(void)) {
    if (cb) {
        p->callback = cb;
        p->flags |= 0x4000000;
    }
    p->alpha = 1.0f;
    fn_1_4F734((FontDrawPacket *)p);
}
#pragma opt_propagation off
void fn_3_28EBC(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6, u32 arg7, s16 arg8) {
    struct fn_3_28EBC_lbl_3_rodata_768 *p_lbl_3_rodata_768;
    struct fn_3_28EBC_Copy88 p;
    s16 v0;
    void (*cb)(void);
    f32 back;
    v0 = arg2;
    p_lbl_3_rodata_768 = (struct fn_3_28EBC_lbl_3_rodata_768 *)&(*(struct fn_3_28EBC_lbl_3_rodata_768 *)&lbl_3_rodata_768);
    back = (v0 - 20);
    cb = fn_3_2406C;
    p = (*(struct fn_3_28EBC_Copy88 *)&lbl_1_rodata_26F8);
    p.id = arg6;
    p.x = (s16)arg0;
    p.y = (s16)arg1;
    p.z = (s16)arg2;
    p.flags = 10;
    if (fn_3_2406C) {
        p.callback = cb;
        p.flags |= 0x4000000;
    }
    p.alpha = 1.0f;
    fn_1_4F734((FontDrawPacket *)&p);
    if ((s16)arg4) {
        p = (*(struct fn_3_28EBC_Copy88 *)&lbl_1_rodata_26F8);
        p.id = 0x892a;
        p.x = (s16)arg0;
        p.y = (s16)arg1;
        p.z = v0 + 1;
        p.flags = 10;
        finish(&p, cb, p_lbl_3_rodata_768->one);
    }
    if ((s16)arg5) {
        p = (*(struct fn_3_28EBC_Copy88 *)&lbl_1_rodata_26F8);
        p.id = 0x8908;
        p.x = (s16)arg0;
        p.y = (s16)arg1;
        p.z = v0 + 1;
        p.flags = 10;
        p.angle = (lbl_801A66A0 % 360) * 182.04444885253906f;
        p.sx = p.sy = 1.0f + (0.125f * lbl_8006D188((s32)(((lbl_801A66A0 * 2) % 360) * 182.04444885253906f)));
        finish(&p, cb, p_lbl_3_rodata_768->one);
        p = (*(struct fn_3_28EBC_Copy88 *)&lbl_1_rodata_26F8);
        p.id = 0x8907;
        p.x = (s16)arg0;
        p.y = (s16)arg1;
        p.z = back;
        p.flags = 10;
        finish(&p, cb, p_lbl_3_rodata_768->one);
    }
    if ((s16)arg7) {
        s32 arrow_x;
        p = (*(struct fn_3_28EBC_Copy88 *)&lbl_1_rodata_26F8);
        arrow_x = (s16)arg0;
        p.id = 0x8923;
        p.x = arrow_x - 26;
        if ((s16)arg7 > 1) {
            p.id = 0x8922;
            p.x = arrow_x - 28;
        }
        p.y = (s16)arg1 - 36;
        p.z = (s16)arg2;
        p.flags = 7;
        finish(&p, cb, p_lbl_3_rodata_768->one);
    }
    if (arg8) {
        s32 arrow_x;
        p = (*(struct fn_3_28EBC_Copy88 *)&lbl_1_rodata_26F8);
        arrow_x = (s16)arg0;
        p.id = 0x8923;
        p.x = arrow_x + 26;
        if (arg8 > 1) {
            p.id = 0x8922;
            p.x = arrow_x + 28;
        }
        p.y = (s16)arg1 - 36;
        p.z = (s16)arg2;
        p.flags = 0x80005;
        finish(&p, cb, p_lbl_3_rodata_768->one);
    }
}
/* fzgx:end fn_3_28EBC */

/* fzgx:begin fn_3_29508 noprologue */
#include "types.h"
#include "rel/customize/globals.h"
#include "rel/customize/toolkit.h"


extern u32 lbl_801A6410;
extern void fn_1_46B4(u32, u32, u8 *, int);
extern const f32 lbl_3_rodata_740;
extern void fn_3_1ABD8(void *arg0, s16 x1, s16 y1, s16 x2, s16 y2, u32 *value);
extern void fn_3_1B130(void *, s16, s16, u32 *);
extern void fn_3_149AC(void);
extern void fn_3_1BA20(void *target, s16 x, s16 y, s16 z, s16 w, s32 *value);
extern void fn_3_1BF08(void *, s16, s16, s16, s16, u32 *);
extern u8 lbl_3_bss_A2458[8];
extern void fn_3_BD98(void);
extern void fn_3_BEF0(void);
extern void fn_3_BE88(void);
extern void fn_3_156A8(void);
extern void fn_80074188(s16, s16, s16, s16);
extern void fn_1_5233C(void *, void *);
extern struct fn_3_1A1D8_lbl_1_bss_9F8 lbl_1_bss_9F8;
extern u8 lbl_1_bss_38460[0x54];
extern u8 lbl_1_bss_7F0C0[];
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
extern void fn_3_15240(void *, s32, s16, u16, s32, s16);
extern s32 lbl_1_data_416B8[][3];
extern char *fn_1_7F49C(s16, s16, char *);
extern void fn_3_240A4(void);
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
extern u32 fn_1_F8DC4(s16, s16, void *);
extern char *fn_1_F8E30(s16, s16, char *);
extern s16 lbl_1_bss_962;
extern u32 strlen(const char *);
extern f32 fn_1_4B040(const char *);
extern s16 lbl_3_bss_20844;

#include "font.h"

#pragma section code_type ".fzgxpool"
static const u32 fn_3_29508_fzgx_pool_table1[22] = {0x3F333333, 0xFFFFFF00, 0xFFFF0000, 0xFF000000, 0x0000FF00, 0xFFF200FF, 0xFFFF0000, 0x3EEAAAAB, 0x438E0000, 0x43A48000, 0x42C80000, 0x3F6AAAAB, 0x43B40000, 0x3F0AAAAB, 0x43DC8000, 0x43A60000, 0x43AC8000, 0x43B30000, 0x3EF99999, 0x43C58000, 0x43A58000, 0x43B38000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_29508_fzgx_pool_keep1(void) { const u32 *volatile cp; cp = fn_3_29508_fzgx_pool_table1; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_29508_fzgx_pool_prime1(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 320.0f;
}
static const u32 fn_3_29508_fzgx_pool_table2[15] = {0x43B50000, 0x43480000, 0x43A18000, 0x43BE8000, 0x41500000, 0x3C008081, 0x40C00000, 0x40E00000, 0x3E189899, 0x3E048485, 0x43040000, 0x43160000, 0x3F4CCCCD, 0x3E99999A, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_29508_fzgx_pool_keep2(void) { const u32 *volatile cp; cp = fn_3_29508_fzgx_pool_table2; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_29508_fzgx_pool_prime2(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 4503601774854144.0;
}
static const u32 fn_3_29508_fzgx_pool_table3[52] = {0x00004A00, 0x00005400, 0x00003800, 0x00003E00, 0x00003700, 0x00005500, 0x00003000, 0x00003500, 0x00003A00, 0x00004000, 0x00004400, 0x00005000, 0x00003300, 0x00002E00, 0x00003100, 0x00004F00, 0x00003900, 0x00003D00, 0x00004C00, 0x00003F00, 0x00004800, 0x00005200, 0x00004500, 0x00005300, 0x00003C00, 0x00005600, 0x00004300, 0x00004200, 0x00003200, 0x00002F00, 0x00003400, 0x00003600, 0x00004D00, 0x00004600, 0x00004100, 0x00005100, 0x00004E00, 0x00004700, 0x00003B00, 0x00004B00, 0x00004900, 0xFFF200FF, 0xFFFF0000, 0x43BE0000, 0x43A70000, 0x3ED00000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_29508_fzgx_pool_keep3(void) { const u32 *volatile cp; cp = fn_3_29508_fzgx_pool_table3; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_29508_fzgx_pool_prime3(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 480.0f;
}
static const u32 fn_3_29508_fzgx_pool_table4[5] = {0x44200000, 0x42780000, 0x3FABABAC, 0x41000000, 0x3E000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_29508_fzgx_pool_keep4(void) { const u32 *volatile cp; cp = fn_3_29508_fzgx_pool_table4; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_29508_fzgx_pool_prime4(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 1.0f;
    s = 0.5f;
}
static const u32 fn_3_29508_fzgx_pool_table5[2] = {0x43570000, 0x40400000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_29508_fzgx_pool_keep5(void) { const u32 *volatile cp; cp = fn_3_29508_fzgx_pool_table5; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_29508_fzgx_pool_prime5(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 180.0f;
}
static const u32 fn_3_29508_fzgx_pool_table6[8] = {0x42B40000, 0x43700000, 0x42300000, 0x42B3CCCD, 0x42200000, 0x46800000, 0x47800000, 0x42700000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_29508_fzgx_pool_keep6(void) { const u32 *volatile cp; cp = fn_3_29508_fzgx_pool_table6; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_29508_fzgx_pool_prime6(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 80.0f;
}
static const u32 fn_3_29508_fzgx_pool_table7[4] = {0x43E60000, 0x3F2AAAAB, 0x3F1B9B9C, 0xC0400000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_29508_fzgx_pool_keep7(void) { const u32 *volatile cp; cp = fn_3_29508_fzgx_pool_table7; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_29508_fzgx_pool_prime7(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.0f;
}
static const u32 fn_3_29508_fzgx_pool_table8[9] = {0x3F1E9E9F, 0x3F018182, 0x43580000, 0x3E4CCCCD, 0x430C0000, 0x437A0000, 0x43C80000, 0x44098000, 0x3EEEEEEF};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_29508_fzgx_pool_keep8(void) { const u32 *volatile cp; cp = fn_3_29508_fzgx_pool_table8; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_29508_fzgx_pool_prime8(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 4503599627370496.0;
}
static const u32 fn_3_29508_fzgx_pool_table9[10] = {0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0xBF000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_29508_fzgx_pool_keep9(void) { const u32 *volatile cp; cp = fn_3_29508_fzgx_pool_table9; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_29508_fzgx_pool_prime9(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 182.04444885253906f;
    s = 10.0f;
}
static const u32 fn_3_29508_fzgx_pool_table10[83] = {0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000, 0x40700000, 0x40600000, 0x3D4CCCCD, 0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000, 0x3E800000, 0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000, 0x40612121, 0x410CB4B5, 0x4128D8D9, 0x439D8000, 0x40000000, 0x3FA66666, 0x3F19999A, 0x3F20A0A1, 0x3F40C0C1, 0x40666666, 0x41100000, 0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000003, 0x00020001, 0x00000001, 0x00020003, 0x00000000, 0x40A00000, 0xC1700000, 0x00000000, 0x00000000, 0x00000000, 0x40A6C6C7, 0x00000000, 0x00000000, 0xBE58D8D9, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00FFFF00, 0x00FFFF00, 0x00FF0000, 0x00FF0000, 0x00FF0000, 0x00FF0000, 0xFFFF0000, 0x43850000, 0x42F00000, 0x4408C000, 0x432D0000, 0x41B80000, 0x435F0000, 0x43808000, 0x41A00000, 0x41400000, 0x42878000, 0x40200000, 0x3EB33333, 0x3E19999A, 0x41300000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_29508_fzgx_pool_keep10(void) { const u32 *volatile cp; cp = fn_3_29508_fzgx_pool_table10; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_29508_fzgx_pool_prime10(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 16.0f;
}
static const u32 fn_3_29508_fzgx_pool_table11[94] = {0x00FFFF00, 0x00FFFF00, 0x00FF0000, 0x00FF0000, 0x438F0000, 0x43190000, 0x438A8000, 0xC28E0000, 0x432C0000, 0x427C0000, 0x40800000, 0x41C00000, 0x40A00000, 0x00170018, 0x0019001F, 0xFFFFFF00, 0xFFFF0000, 0x3DCCCCCD, 0x42FE0000, 0xC0000000, 0x41700000, 0x3ED55555, 0x19FF1900, 0x19FF1900, 0x19FF1900, 0x00FFFF00, 0x00FFFF00, 0xFFFF0000, 0x43210000, 0x438B0000, 0x43380000, 0x423C0000, 0x43450000, 0x43868000, 0x43350000, 0x43180000, 0x43948000, 0x42090000, 0x42180000, 0x43460000, 0x438A0000, 0x00FFFF00, 0x00FFFF00, 0x00FFFF00, 0x00FFFF00, 0x00006500, 0x00006D00, 0x00008000, 0x00005800, 0x00006900, 0x00007500, 0x00006400, 0x00007400, 0x00006300, 0x00006C00, 0x00005A00, 0x00006E00, 0x00008200, 0x00006B00, 0x00007900, 0x00006800, 0x00006A00, 0x00005900, 0x00006F00, 0x00005700, 0x00007200, 0x00007E00, 0x00007300, 0x00007100, 0x00005B00, 0x00008100, 0x00006200, 0x00007A00, 0x00005D00, 0x00007C00, 0x00005C00, 0x00006100, 0x00006000, 0x00005E00, 0x00007F00, 0x00005F00, 0x00007700, 0x00007000, 0x00007600, 0x00007800, 0x00007D00, 0x00006700, 0x00007B00, 0x00006600, 0x00FFFF00, 0x00FFFF00, 0x00FFFF00, 0x3F400000, 0x42140000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_29508_fzgx_pool_keep11(void) { const u32 *volatile cp; cp = fn_3_29508_fzgx_pool_table11; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_29508_fzgx_pool_prime11(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 74.0f;
}
static const u32 fn_3_29508_fzgx_pool_table12[18] = {0x41D00000, 0x428C0000, 0x00FFFF00, 0x00FFFF00, 0x00FFFF00, 0x00FFFF00, 0x43130000, 0x439E8000, 0x42F40000, 0x431C0000, 0x43980000, 0x44160000, 0x3DCCCCD0, 0x3EAE147A, 0xC2CC0000, 0x42CC0000, 0x3F666666, 0x3F28F5C3};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_29508_fzgx_pool_keep12(void) { const u32 *volatile cp; cp = fn_3_29508_fzgx_pool_table12; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_29508_fzgx_pool_prime12(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 95.0f;
}
static const u32 fn_3_29508_fzgx_pool_table13[37] = {0x42A80000, 0x00230024, 0x00250000, 0xFFFFFF00, 0xFFFF0000, 0xFFF20000, 0x42E80000, 0x41F00000, 0x42080000, 0x43430000, 0x43870000, 0x434A0000, 0x41600000, 0x434C0000, 0x41AC0000, 0x3FC00000, 0x42400000, 0x42EA0000, 0x43260000, 0x437F0000, 0x41E80000, 0x19FF1900, 0x19FF1900, 0x19FF1900, 0xFFFF0000, 0x41D80000, 0x42800000, 0x43000000, 0x43470000, 0x43560000, 0x43420000, 0x43790000, 0x431D0000, 0x438D0000, 0x00000000, 0xC1A00000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_29508_fzgx_pool_keep13(void) { const u32 *volatile cp; cp = fn_3_29508_fzgx_pool_table13; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_29508_fzgx_pool_prime13(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 76.0f;
    s = 229.0f;
}
static const u32 fn_3_29508_fzgx_pool_table14[1] = {0x43958000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_29508_fzgx_pool_keep14(void) { const u32 *volatile cp; cp = fn_3_29508_fzgx_pool_table14; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_29508_fzgx_pool_prime14(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 1.3333333730697632f;
    s = 69.0f;
    s = 85.0f;
    s = 309.0f;
}
#pragma section code_type ".text"

typedef struct { f32 x, y, z; } fn_3_29508_Vec;
struct fn_3_29508_Copy88 { u32 a[22]; };


extern u16 fn_1_A5DB0(void);
extern u32 fn_1_8D5F0(s16);
extern s32 fn_1_F7BE4(s16);
extern void fn_3_2406C(void);
struct fn_3_29508_Arg0 { u32 unk_0, unk_4, unk_8; };
extern s32 fn_3_20748(struct fn_3_29508_Arg0 *);
extern u32 fn_1_8D3F8(void *, void *, void *, void *);
extern void fn_1_133DBC(void *);
extern void fn_1_134AD4(void);
extern u32 fn_1_13ABA8(u32);
extern char *fn_3_2B750(s16, s16);
extern void fn_1_138120(void *);
extern int fn_1_4F734(FontDrawPacket *);
extern void fn_1_51678(FontDrawPacket *, u32, s16, s16, s16, s16);
extern void fn_3_7A08(s16 *, s16 *, int);
extern f32 lbl_8006D188(u32);
/* the definition types these u32 but casts each to s16 (all but arg6); retail passes y unextended until the call */
extern void fn_3_28EBC(s16, s16, s16, s16, s16, s16, u32, s16, s16);
extern void fn_3_28378(s16, s16, s16, s32);
extern u32 fn_3_1C8D0(s16, void *, f32);

static inline void fn_3_29508_SetViewport(s16 x, s16 y, s16 w, s16 h) {
    lbl_3_bss_A2460.unk_4 = w;
    lbl_3_bss_A2460.unk_0 = x;
    lbl_3_bss_A2460.unk_6 = h;
    lbl_3_bss_A2460.unk_2 = y;
}

#define PACKF(p,n) (*(f32 *)&(p).a[(n)])
#define SCROLL (*(s16 *)((u8 *)&lbl_3_bss_20 + 0xC4))

void fn_3_29508(void) {
    s16 col;
    s16 offset;
    s16 limit;
    s16 sx;
    s16 sy;
    s16 id;
    s16 enabled;
    s32 found;
    Obj_3_bss_F0 *p_lbl_3_bss_F0;
    s16 i;
    u32 flags;
    s16 edge;
    s32 dir;
    s16 step;
    f32 rowh;
    f32 base;
    f32 cur;
    f32 scale;
    f32 h;
    f32 y;
    s16 first, last;
    struct fn_3_29508_Copy88 packet2;
    struct fn_3_29508_Copy88 packet1;
    s16 width;
    Obj_3_bss_2C584 *entry;
    f32 pulse;
    u16 height;

    found = 0;
    i = 0;
    while (i < 41) {
        if ((fn_1_8D5F0(i) & 0x10000000) != 0 && fn_1_F7BE4(i) != 0) {
            found = 1;
            break;
        }
        i++;
    }
    p_lbl_3_bss_F0 = &lbl_3_bss_F0;
    flags = p_lbl_3_bss_F0->unk_24;
    if ((flags & 0x80000000) && (flags & 0x800000)) {
        dir = 1;
        if (p_lbl_3_bss_F0->unk_28 > 0) dir = -1;
        step = dir;
        rowh = 76.0f;
        base = (rowh * step);
        cur = (rowh * (SCROLL - step));
        offset = (cur + (base * ((f32)lbl_3_bss_F0.unk_2A / lbl_3_bss_F0.unk_2C)));
    } else {
        offset = (SCROLL * 76);
    }
    height = fn_1_A5DB0();
    scale = height / 480.0f;
    h = 229.0f;
    y = 74.0f;
    fn_3_29508_SetViewport(0, y * scale, 640, h * scale);
    {
    fn_3_29508_Vec loc_14 = {0.0f, -20.0f, 0.0f};
    packet1 = (*(struct fn_3_29508_Copy88 *)&lbl_1_rodata_26F8);
    PACKF(packet1,1) = 320.0f;
    PACKF(packet1,2) = 308.0f + offset;
    PACKF(packet1,3) = 80.0f;
    packet1.a[12] = 10;
    lbl_3_bss_241E0.unk_38 = 1;
    lbl_3_bss_241E0.unk_58 = 1;
    lbl_3_bss_241E0.unk_4 = 0.0f;
    lbl_3_bss_241E0.unk_0 = 0.0f;
    lbl_3_bss_241E0.unk_8 = lbl_3_bss_241E0.unk_20;
    lbl_3_bss_241E0.unk_C = lbl_3_bss_241E0.unk_24;
    packet1.a[12] |= 0x04000000;
    packet1.a[20] = (u32)fn_3_2406C;
    lbl_3_bss_241E0.unk_48 = 1.3333333730697632f;
    fn_1_8D3F8(&lbl_3_bss_241E0, &packet1, fn_3_20748, &loc_14);
    }
    fn_1_133DBC((void *)1);
    fn_1_134AD4();
    fn_1_13ABA8(0x28100000);
    fn_1_138120(fn_3_2B750(0x2A, lbl_3_bss_F0.unk_A));
    packet2 = (*(struct fn_3_29508_Copy88 *)&lbl_1_rodata_26F8);
    packet2.a[0] = 0x890C;
    PACKF(packet2,1) = 95.0f;
    PACKF(packet2,2) = 16.0f;
    PACKF(packet2,3) = 10.0f;
    fn_1_4F734((FontDrawPacket *)&packet2);
    limit = 4;
    if (found == 1) limit = 5;
    fn_3_7A08(&first, &last, 3);
    if (first > 0 || ((p_lbl_3_bss_F0->unk_24 & 0x80000000) && (p_lbl_3_bss_F0->unk_24 & 0x800000) && lbl_3_bss_F0.unk_2C < 0)) {
        packet2 = (*(struct fn_3_29508_Copy88 *)&lbl_1_rodata_26F8);
        packet2.a[0] = 0x8909;
        PACKF(packet2,1) = 320.0f;
        PACKF(packet2,2) = 69.0f;
        PACKF(packet2,3) = 85.0f;
        PACKF(packet2,4) = PACKF(packet2,5) = 1.0f;
        PACKF(packet2,11) = 1.0f;
        packet2.a[12] = 10;
        fn_1_51678((FontDrawPacket *)&packet2, 0x8909, 0, 0, 20, 12);
        if ((p_lbl_3_bss_F0->unk_24 & 0x80000000) && (p_lbl_3_bss_F0->unk_24 & 0x800000) && lbl_3_bss_F0.unk_2C < 0) {
            pulse = lbl_8006D188((s32)(182.04444885253906f * (180.0f * ((f32)lbl_3_bss_F0.unk_2A / lbl_3_bss_F0.unk_2C))));
            PACKF(packet2,4) *= 1.0f + 0.5f * pulse;
            PACKF(packet2,5) *= 1.0f + 0.5f * pulse;
            PACKF(packet2,11) = 1.0f - 0.5f * pulse;
        }
        fn_1_4F734((FontDrawPacket *)&packet2);
    }
    if (last < limit || ((p_lbl_3_bss_F0->unk_24 & 0x80000000) && (p_lbl_3_bss_F0->unk_24 & 0x800000) && lbl_3_bss_F0.unk_2C > 0)) {
        packet2 = (*(struct fn_3_29508_Copy88 *)&lbl_1_rodata_26F8);
        packet2.a[0] = 0x8909;
        PACKF(packet2,1) = 320.0f;
        PACKF(packet2,2) = 309.0f;
        PACKF(packet2,3) = 85.0f;
        PACKF(packet2,4) = PACKF(packet2,5) = 1.0f;
        PACKF(packet2,11) = 1.0f;
        packet2.a[12] = 10;
        fn_1_51678((FontDrawPacket *)&packet2, 0x8909, 20, 0, 20, 12);
        if ((p_lbl_3_bss_F0->unk_24 & 0x80000000) && (p_lbl_3_bss_F0->unk_24 & 0x800000) && lbl_3_bss_F0.unk_2C > 0) {
            pulse = lbl_8006D188((s32)(182.04444885253906f * (180.0f * ((f32)lbl_3_bss_F0.unk_2A / lbl_3_bss_F0.unk_2C))));
            PACKF(packet2,4) *= 1.0f + 0.5f * pulse;
            PACKF(packet2,5) *= 1.0f + 0.5f * pulse;
            PACKF(packet2,11) = 1.0f - 0.5f * pulse;
        }
        fn_1_4F734((FontDrawPacket *)&packet2);
    }
    for (i = 0; i < 7; i++) {
        for (col = 0; col < 7; col++) {
            entry = (Obj_3_bss_2C584 *)((u8 *)&lbl_3_bss_2C584 + i * 56 + col * 8);
            edge = 0;
            id = entry->unk_0;
            enabled = entry->unk_4 >> 31;
            if (id != -1 && !(entry->unk_4 & 0x40000000)) {
                sx = 74 + col * 82;
                sy = 113 + i * 76;
                if (col == 0) edge = 2;
                if (col == 6) width = 2;
                else if ((found == 0 && id == 30) || (found == 1 && id == 40)) width = 2;
                else width = 1;
                fn_3_28EBC(sx, sy + offset, 90, id, enabled, 0, 0x8905, edge, width);
                if (id == lbl_3_data_C4) {
                    fn_3_28378(sx, sy + offset, 81, 0x890B);
                }
            }
        }
    }
    fn_3_1C8D0(fn_1_F7BE4(lbl_3_data_C4) != 0 ? lbl_3_data_C4 : -1, 0, 1.0f);
}
/* fzgx:end fn_3_29508 */

/* fzgx:begin fn_3_29C94 noprologue */
#include "ppc_intrinsics.h"
#include "types.h"
#include "rel/customize/globals.h"
#include "rel/customize/toolkit.h"


extern u32 lbl_801A6410;
extern void fn_1_46B4(u32, u32, u8 *, int);
extern const f32 lbl_3_rodata_740;
extern void fn_3_1ABD8(void *arg0, s16 x1, s16 y1, s16 x2, s16 y2, u32 *value);
extern void fn_3_1B130(void *, s16, s16, u32 *);
extern void fn_3_149AC(void);
extern void fn_3_1BA20(void *target, s16 x, s16 y, s16 z, s16 w, s32 *value);
extern void fn_3_1BF08(void *, s16, s16, s16, s16, u32 *);
extern u8 lbl_3_bss_A2458[8];
extern void fn_3_BD98(void);
extern void fn_3_BEF0(void);
extern void fn_3_BE88(void);
extern void fn_3_156A8(void);
extern void fn_80074188(s16, s16, s16, s16);
extern void fn_1_5233C(void *, void *);
extern struct fn_3_1A1D8_lbl_1_bss_9F8 lbl_1_bss_9F8;
extern u8 lbl_1_bss_38460[0x54];
extern u8 lbl_1_bss_7F0C0[];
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
extern void fn_3_15240(void *, s32, s16, u16, s32, s16);
extern s32 lbl_1_data_416B8[][3];
extern char *fn_1_7F49C(s16, s16, char *);
extern void fn_3_240A4(void);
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
extern u32 fn_1_F8DC4(s16, s16, void *);
extern char *fn_1_F8E30(s16, s16, char *);
extern s16 lbl_1_bss_962;
extern u32 strlen(const char *);
extern f32 fn_1_4B040(const char *);
extern s16 lbl_3_bss_20844;

#include "font.h"

/* retail .rodata 0x768-0xD70: the TU's literal pool up to this function's own aggregates, so its constants land at their retail offsets */
#pragma section code_type ".fzgxpool"
static const u32 fn_3_29C94_fzgx_pool_table1[10] = {0x3F333333, 0xFFFFFF00, 0xFFFF0000, 0xFF000000, 0x0000FF00, 0xFFF200FF, 0xFFFF0000, 0x3EEAAAAB, 0x438E0000, 0x43A48000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_29C94_fzgx_pool_keep1(void) { const u32 *volatile cp; cp = fn_3_29C94_fzgx_pool_table1; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_29C94_fzgx_pool_prime1(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 100.0f;
}
static const u32 fn_3_29C94_fzgx_pool_table2[11] = {0x3F6AAAAB, 0x43B40000, 0x3F0AAAAB, 0x43DC8000, 0x43A60000, 0x43AC8000, 0x43B30000, 0x3EF99999, 0x43C58000, 0x43A58000, 0x43B38000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_29C94_fzgx_pool_keep2(void) { const u32 *volatile cp; cp = fn_3_29C94_fzgx_pool_table2; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_29C94_fzgx_pool_prime2(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 320.0f;
    s = 362.0f;
}
static const u32 fn_3_29C94_fzgx_pool_table3[14] = {0x43480000, 0x43A18000, 0x43BE8000, 0x41500000, 0x3C008081, 0x40C00000, 0x40E00000, 0x3E189899, 0x3E048485, 0x43040000, 0x43160000, 0x3F4CCCCD, 0x3E99999A, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_29C94_fzgx_pool_keep3(void) { const u32 *volatile cp; cp = fn_3_29C94_fzgx_pool_table3; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_29C94_fzgx_pool_prime3(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 4503601774854144.0;
}
static const u32 fn_3_29C94_fzgx_pool_table4[52] = {0x00004A00, 0x00005400, 0x00003800, 0x00003E00, 0x00003700, 0x00005500, 0x00003000, 0x00003500, 0x00003A00, 0x00004000, 0x00004400, 0x00005000, 0x00003300, 0x00002E00, 0x00003100, 0x00004F00, 0x00003900, 0x00003D00, 0x00004C00, 0x00003F00, 0x00004800, 0x00005200, 0x00004500, 0x00005300, 0x00003C00, 0x00005600, 0x00004300, 0x00004200, 0x00003200, 0x00002F00, 0x00003400, 0x00003600, 0x00004D00, 0x00004600, 0x00004100, 0x00005100, 0x00004E00, 0x00004700, 0x00003B00, 0x00004B00, 0x00004900, 0xFFF200FF, 0xFFFF0000, 0x43BE0000, 0x43A70000, 0x3ED00000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_29C94_fzgx_pool_keep4(void) { const u32 *volatile cp; cp = fn_3_29C94_fzgx_pool_table4; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_29C94_fzgx_pool_prime4(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 480.0f;
}
static const u32 fn_3_29C94_fzgx_pool_table5[5] = {0x44200000, 0x42780000, 0x3FABABAC, 0x41000000, 0x3E000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_29C94_fzgx_pool_keep5(void) { const u32 *volatile cp; cp = fn_3_29C94_fzgx_pool_table5; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_29C94_fzgx_pool_prime5(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 1.0f;
    s = 0.5f;
}
static const u32 fn_3_29C94_fzgx_pool_table6[2] = {0x43570000, 0x40400000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_29C94_fzgx_pool_keep6(void) { const u32 *volatile cp; cp = fn_3_29C94_fzgx_pool_table6; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_29C94_fzgx_pool_prime6(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 180.0f;
    s = 90.0f;
    s = 240.0f;
}
static const u32 fn_3_29C94_fzgx_pool_table7[11] = {0x42300000, 0x42B3CCCD, 0x42200000, 0x46800000, 0x47800000, 0x42700000, 0x42A00000, 0x43E60000, 0x3F2AAAAB, 0x3F1B9B9C, 0xC0400000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_29C94_fzgx_pool_keep7(void) { const u32 *volatile cp; cp = fn_3_29C94_fzgx_pool_table7; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_29C94_fzgx_pool_prime7(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.0f;
}
static const u32 fn_3_29C94_fzgx_pool_table8[9] = {0x3F1E9E9F, 0x3F018182, 0x43580000, 0x3E4CCCCD, 0x430C0000, 0x437A0000, 0x43C80000, 0x44098000, 0x3EEEEEEF};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_29C94_fzgx_pool_keep8(void) { const u32 *volatile cp; cp = fn_3_29C94_fzgx_pool_table8; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_29C94_fzgx_pool_prime8(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 4503599627370496.0;
}
static const u32 fn_3_29C94_fzgx_pool_table9[10] = {0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0xBF000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_29C94_fzgx_pool_keep9(void) { const u32 *volatile cp; cp = fn_3_29C94_fzgx_pool_table9; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_29C94_fzgx_pool_prime9(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 182.04444885253906f;
    s = 10.0f;
}
static const u32 fn_3_29C94_fzgx_pool_table10[83] = {0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000, 0x40700000, 0x40600000, 0x3D4CCCCD, 0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000, 0x3E800000, 0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000, 0x40612121, 0x410CB4B5, 0x4128D8D9, 0x439D8000, 0x40000000, 0x3FA66666, 0x3F19999A, 0x3F20A0A1, 0x3F40C0C1, 0x40666666, 0x41100000, 0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000003, 0x00020001, 0x00000001, 0x00020003, 0x00000000, 0x40A00000, 0xC1700000, 0x00000000, 0x00000000, 0x00000000, 0x40A6C6C7, 0x00000000, 0x00000000, 0xBE58D8D9, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00FFFF00, 0x00FFFF00, 0x00FF0000, 0x00FF0000, 0x00FF0000, 0x00FF0000, 0xFFFF0000, 0x43850000, 0x42F00000, 0x4408C000, 0x432D0000, 0x41B80000, 0x435F0000, 0x43808000, 0x41A00000, 0x41400000, 0x42878000, 0x40200000, 0x3EB33333, 0x3E19999A, 0x41300000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_29C94_fzgx_pool_keep10(void) { const u32 *volatile cp; cp = fn_3_29C94_fzgx_pool_table10; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_29C94_fzgx_pool_prime10(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 16.0f;
}
static const u32 fn_3_29C94_fzgx_pool_table11[113] = {0x00FFFF00, 0x00FFFF00, 0x00FF0000, 0x00FF0000, 0x438F0000, 0x43190000, 0x438A8000, 0xC28E0000, 0x432C0000, 0x427C0000, 0x40800000, 0x41C00000, 0x40A00000, 0x00170018, 0x0019001F, 0xFFFFFF00, 0xFFFF0000, 0x3DCCCCCD, 0x42FE0000, 0xC0000000, 0x41700000, 0x3ED55555, 0x19FF1900, 0x19FF1900, 0x19FF1900, 0x00FFFF00, 0x00FFFF00, 0xFFFF0000, 0x43210000, 0x438B0000, 0x43380000, 0x423C0000, 0x43450000, 0x43868000, 0x43350000, 0x43180000, 0x43948000, 0x42090000, 0x42180000, 0x43460000, 0x438A0000, 0x00FFFF00, 0x00FFFF00, 0x00FFFF00, 0x00FFFF00, 0x00006500, 0x00006D00, 0x00008000, 0x00005800, 0x00006900, 0x00007500, 0x00006400, 0x00007400, 0x00006300, 0x00006C00, 0x00005A00, 0x00006E00, 0x00008200, 0x00006B00, 0x00007900, 0x00006800, 0x00006A00, 0x00005900, 0x00006F00, 0x00005700, 0x00007200, 0x00007E00, 0x00007300, 0x00007100, 0x00005B00, 0x00008100, 0x00006200, 0x00007A00, 0x00005D00, 0x00007C00, 0x00005C00, 0x00006100, 0x00006000, 0x00005E00, 0x00007F00, 0x00005F00, 0x00007700, 0x00007000, 0x00007600, 0x00007800, 0x00007D00, 0x00006700, 0x00007B00, 0x00006600, 0x00FFFF00, 0x00FFFF00, 0x00FFFF00, 0x3F400000, 0x42140000, 0x42940000, 0x41D00000, 0x428C0000, 0x00FFFF00, 0x00FFFF00, 0x00FFFF00, 0x00FFFF00, 0x43130000, 0x439E8000, 0x42F40000, 0x431C0000, 0x43980000, 0x44160000, 0x3DCCCCD0, 0x3EAE147A, 0xC2CC0000, 0x42CC0000, 0x3F666666, 0x3F28F5C3};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_29C94_fzgx_pool_keep11(void) { const u32 *volatile cp; cp = fn_3_29C94_fzgx_pool_table11; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_29C94_fzgx_pool_prime11(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 95.0f;
}
static const u32 fn_3_29C94_fzgx_pool_table12[48] = {0x42A80000, 0x00230024, 0x00250000, 0xFFFFFF00, 0xFFFF0000, 0xFFF20000, 0x42E80000, 0x41F00000, 0x42080000, 0x43430000, 0x43870000, 0x434A0000, 0x41600000, 0x434C0000, 0x41AC0000, 0x3FC00000, 0x42400000, 0x42EA0000, 0x43260000, 0x437F0000, 0x41E80000, 0x19FF1900, 0x19FF1900, 0x19FF1900, 0xFFFF0000, 0x41D80000, 0x42800000, 0x43000000, 0x43470000, 0x43560000, 0x43420000, 0x43790000, 0x431D0000, 0x438D0000, 0x00000000, 0xC1A00000, 0x00000000, 0x42980000, 0x43650000, 0x43958000, 0x3FAAAAAB, 0x428A0000, 0x42AA0000, 0x439A8000, 0x00000000, 0xC1A00000, 0x00000000, 0x439A0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_29C94_fzgx_pool_keep12(void) { const u32 *volatile cp; cp = fn_3_29C94_fzgx_pool_table12; }  /* fzgx-allow: S2 pool primer sink */
#pragma section code_type ".text"

typedef struct { u8 r, g, b, a; } fn_3_29C94_Rgba;


extern void fn_1_133DBC(void *);
extern f32 fn_1_A6FE8(void);
extern void fn_1_8D1EC(void *, s32 (*)(u32), void *);
extern s32 fn_3_20B3C(u32);
extern void fn_1_134AD4(void);
extern u32 fn_1_13ABA8(u32);
extern void fn_1_138120(void *);
extern u32 fn_3_2B750(s16, s16);
extern void fn_3_1D338(s16);
extern void fn_1_49410(void);
extern void fn_1_495C8(u8);
extern void fn_1_496FC(f32, f32);
extern void fn_1_49514(u32 *);
extern u16 fn_1_A5DB0(void);
extern f32 lbl_8006D188(s16);
extern void fn_3_0(s16);
extern void fn_3_1C278(s16, s16, s16, s16, void *, f32);

/* lbl_3_bss_140 holds 0x81C0-byte records (as in fn_3_0); retail reads these bytes as (base + field) + offset */
#define REC_BYTE(off, field) (*(u8 *)((u32)&lbl_3_bss_140 + (field) + (off)))

static inline void draw_slot(s16 idx, f32 alpha) {
    s32 off = idx * 0x81C0;
    u32 flags = *(u32 *)((u8 *)&lbl_3_bss_140 + off);
    if (!(flags & 0x80000000)) {
        fn_3_1C278(-1, -1, -1, -1, 0, alpha);
    } else if (!(flags & 0x40000000)) {
        fn_3_1C278(REC_BYTE(off, 0x81A0), -1, -1, -1, 0, alpha);
    } else {
        fn_3_1C278(REC_BYTE(off, 0x81A0), REC_BYTE(off, 0x81A4), REC_BYTE(off, 0x81AC), REC_BYTE(off, 0x81B4), 0, alpha);
    }
}

/* retail keeps the halving multiplies apart from the subtracts (fmuls; fsubs, no fnmsubs) */
void fn_3_29C94(void) {
    s16 *p8;
    Obj_3_bss_F0 *st;
    Obj_3_bss_F0 *st2;
    u32 flags;
    f32 frac, scale, a, b;
    s16 dir;
    s16 m;
    s16 idx;
    FontDrawPacket pkt;

    fn_1_133DBC((void *)1);
    lbl_3_bss_241E0.unk_38 = 0;
    lbl_3_bss_241E0.unk_58 = 0;
    lbl_3_bss_241E0.unk_0 = 0.0f;
    lbl_3_bss_241E0.unk_4 = -98.0f;
    lbl_3_bss_241E0.unk_8 = lbl_3_bss_241E0.unk_20;
    lbl_3_bss_241E0.unk_C = lbl_3_bss_241E0.unk_24;
    lbl_3_bss_241E0.unk_48 = fn_1_A6FE8();
    fn_1_8D1EC(&lbl_3_bss_241E0, fn_3_20B3C, p8 = &lbl_3_bss_F0.unk_8);
    fn_1_134AD4();
    fn_1_13ABA8(0x28000000);
    st2 = &lbl_3_bss_F0;
    fn_1_138120((void *)fn_3_2B750(43, st2->unk_A));
    flags = *(u32 *)((u8 *)&lbl_3_bss_140 + *p8 * 0x81C0);
    if (!(flags & 0x80000000)) {
        if (lbl_3_bss_F0.unk_C == 1 || ((lbl_3_bss_F0.unk_24 & 0x80000000) && (lbl_3_bss_F0.unk_24 & 0x10000000))) {
            fn_3_1D338(0);
        }
    } else {
        st = &lbl_3_bss_F0;
        m = st->unk_C;
        if (m == 1 || ((st->unk_24 & 0x80000000) && (st->unk_24 & 0x10000000))) {
            if (!(flags & 0x40000000)) {
                fn_3_1D338(2);
            } else {
                fn_3_1D338(1);
            }
        } else if (m == 2) {
            s16 ids[2] = {2, 1};
            fn_1_49410();
            fn_1_495C8(1);
            fn_1_496FC(320.0f, 240.0f);
            {
                fn_3_29C94_Rgba c = {0xFF, 0x00, 0x00, 0x00};
                fn_1_49514((u32 *)&c);
            }
            fn_1_4AE0C((const char *)fn_3_2B750(0, st2->unk_A));
            {
                fn_3_29C94_Rgba c = {0xFF, 0xFF, 0xFF, 0x00};
                fn_1_49514((u32 *)&c);
            }
            for (m = 0; m <= 1; m++) {
                {
                    fn_3_29C94_Rgba c = {0xFF, 0xFF, 0xFF, 0x00};
                    fn_1_49514((u32 *)&c);
                }
                if ((&lbl_3_bss_F0.unk_E)[st->unk_C] == m) {
                    fn_3_29C94_Rgba c = {0x00, 0xFF, 0x00, 0x00};
                    fn_1_49514((u32 *)&c);
                }
                fn_1_4AE0C((const char *)fn_3_2B750(ids[m], st2->unk_A));
                {
                    fn_3_29C94_Rgba c = {0xFF, 0xFF, 0xFF, 0x00};
                    fn_1_49514((u32 *)&c);
                }
            }
        }
    }
    pkt = (*(const FontDrawPacket *)&lbl_1_rodata_26F8);
    pkt.image = 0x890C;
    pkt.x = 95.0f;
    pkt.y = 16.0f;
    pkt.z = 10.0f;
    fn_1_4F734(&pkt);
    scale = fn_1_A5DB0() / 480.0f;
    st = &lbl_3_bss_F0;
    frac = PPC_FABS((f32)(st->unk_2C - st->unk_2A)) / 90.0;
    a = PPC_FABS(lbl_8006D188(((s32)(182.04444885253906f * (180.0f * frac)) + 0x4000)));
    b = PPC_FABS(lbl_8006D188((182.04444885253906f * (90.0f * frac))));
    lbl_3_bss_A248C.unk_4 = 640;
    lbl_3_bss_A248C.unk_0 = 320.0f - lbl_3_bss_A248C.unk_4 / 2.0f;
    lbl_3_bss_A248C.unk_6 = 100.0f * a;
    lbl_3_bss_A248C.unk_2 = (362.0f - lbl_3_bss_A248C.unk_6 / 2.0f) * scale;
    if ((lbl_3_bss_F0.unk_24 & 0x80000000) && (lbl_3_bss_F0.unk_24 & 0x40000000)) {
        dir = 1;
        idx = *p8;
        if (st->unk_2C > st->unk_2A) {
            dir = -1;
        }
        idx = (idx + dir + 4) % 4;
        fn_3_0(idx);
        draw_slot(idx, b);
        fn_3_0(*p8);
        draw_slot(*p8, 1.0f - b);
    } else {
        draw_slot(*p8, 1.0f);
    }
}
/* fzgx:end fn_3_29C94 */

/* fzgx:begin fn_3_2A2F8 noprologue */
#include "font.h"

struct fn_3_2A2F8_Copy88 { u32 a[22]; };
extern s32 lbl_3_bss_24370;
extern f64 lbl_3_rodata_800;


extern int fn_1_4F734(FontDrawPacket *);
extern void fn_1_51564(u16, u16, u16, u16, u16, u16);
extern void fn_1_5158C(FontDrawPacket *, u32, s16, s16);

void fn_3_2A2F8(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s32 arg4) {
    s32 digit;
    s32 value;
    FontDrawPacket loc_8;

    if (arg4 < 0) {
        value = 0;
    } else {
        value = 0x1869F;
        if (arg4 <= 0x1869F) {
            value = arg4;
        }
    }
    if (lbl_3_bss_24370 - 1 > value) {
        value = lbl_3_bss_24370 - 1;
    }
    lbl_3_bss_24370 = value;

    loc_8 = *(const FontDrawPacket *)(&lbl_1_rodata_26F8);
    loc_8.image = 0xA302;
    loc_8.x = (arg0 - 0x32);
    loc_8.y = arg1;
    loc_8.z = (arg2 - 1);
    fn_1_4F734(&loc_8);

    loc_8 = *(const FontDrawPacket *)(&lbl_1_rodata_26F8);
    loc_8.image = 0xA311;
    loc_8.x = (arg0 - 0x3F);
    loc_8.y = (arg1 - 0xF);
    loc_8.z = arg2;
    fn_1_4F734(&loc_8);

    digit = lbl_3_bss_24370 % 10;
    loc_8 = *(const FontDrawPacket *)(&lbl_1_rodata_26F8);
    loc_8.image = 0xA300;
    loc_8.x = ((((arg3 * 3) + arg0) + (3)));
    loc_8.y = arg1;
    loc_8.z = (arg2 - 2);
    fn_1_51564(0, 0, 0x10, 0x14, 0xA, 1);
    fn_1_5158C(&loc_8, loc_8.image, (digit % 10), (digit / 10));
    fn_1_4F734(&loc_8);

    digit = (lbl_3_bss_24370 / 10) % 10;
    loc_8 = *(const FontDrawPacket *)(&lbl_1_rodata_26F8);
    loc_8.image = 0xA300;
    loc_8.x = ((((arg3 * 2) + arg0) + (3)));
    loc_8.y = arg1;
    loc_8.z = (arg2 - 2);
    fn_1_51564(0, 0, 0x10, 0x14, 0xA, 1);
    fn_1_5158C(&loc_8, loc_8.image, (digit % 10), (digit / 10));
    fn_1_4F734(&loc_8);

    digit = (lbl_3_bss_24370 / 100) % 10;
    loc_8 = *(const FontDrawPacket *)(&lbl_1_rodata_26F8);
    loc_8.image = 0xA300;
    loc_8.x = (((((arg0) + arg3)) + (3)));
    loc_8.y = arg1;
    loc_8.z = (arg2 - 2);
    fn_1_51564(0, 0, 0x10, 0x14, 0xA, 1);
    fn_1_5158C(&loc_8, loc_8.image, (digit % 10), (digit / 10));
    fn_1_4F734(&loc_8);

    digit = (lbl_3_bss_24370 / 1000) % 10;
    loc_8 = *(const FontDrawPacket *)(&lbl_1_rodata_26F8);
    loc_8.image = 0xA300;
    loc_8.x = (arg0 + 3);
    loc_8.y = arg1;
    loc_8.z = (arg2 - 2);
    fn_1_51564(0, 0, 0x10, 0x14, 0xA, 1);
    fn_1_5158C(&loc_8, loc_8.image, (digit % 10), (digit / 10));
    fn_1_4F734(&loc_8);

    digit = (lbl_3_bss_24370 / 10000) % 10;
    loc_8 = *(const FontDrawPacket *)(&lbl_1_rodata_26F8);
    loc_8.image = 0xA300;
    loc_8.x = ((arg0 - arg3) + 3);
    loc_8.y = arg1;
    loc_8.z = (arg2 - 2);
    fn_1_51564(0, 0, 0x10, 0x14, 0xA, 1);
    fn_1_5158C(&loc_8, loc_8.image, (digit % 10), (digit / 10));
    fn_1_4F734(&loc_8);
}
/* fzgx:end fn_3_2A2F8 */

/* fzgx:begin fn_3_2AAF4 noprologue */
#include "types.h"
#include "rel/customize/globals.h"
#include "rel/customize/toolkit.h"


extern u32 lbl_801A6410;
extern void fn_1_46B4(u32, u32, u8 *, int);
extern const f32 lbl_3_rodata_740;
extern void fn_3_1ABD8(void *arg0, s16 x1, s16 y1, s16 x2, s16 y2, u32 *value);
extern void fn_3_1B130(void *, s16, s16, u32 *);
extern void fn_3_149AC(void);
extern void fn_3_1BA20(void *target, s16 x, s16 y, s16 z, s16 w, s32 *value);
extern void fn_3_1BF08(void *, s16, s16, s16, s16, u32 *);
extern u8 lbl_3_bss_A2458[8];
extern void fn_3_BD98(void);
extern void fn_3_BEF0(void);
extern void fn_3_BE88(void);
extern void fn_3_156A8(void);
extern void fn_80074188(s16, s16, s16, s16);
extern void fn_1_5233C(void *, void *);
extern struct fn_3_1A1D8_lbl_1_bss_9F8 lbl_1_bss_9F8;
extern u8 lbl_1_bss_38460[0x54];
extern u8 lbl_1_bss_7F0C0[];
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
extern void fn_3_15240(void *, s32, s16, u16, s32, s16);
extern s32 lbl_1_data_416B8[][3];
extern char *fn_1_7F49C(s16, s16, char *);
extern void fn_3_240A4(void);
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
extern u32 fn_1_F8DC4(s16, s16, void *);
extern char *fn_1_F8E30(s16, s16, char *);
extern s16 lbl_1_bss_962;
extern u32 strlen(const char *);
extern f32 fn_1_4B040(const char *);
extern s16 lbl_3_bss_20844;

#include "font.h"

extern u32 lbl_801A6410;
extern void fn_1_46B4(u32, u32, u8 *, int);
extern const f32 lbl_3_rodata_740;
extern void fn_3_1ABD8(void *arg0, s16 x1, s16 y1, s16 x2, s16 y2, u32 *value);
extern void fn_3_1B130(void *, s16, s16, u32 *);
extern void fn_3_149AC(void);
extern void fn_3_1BA20(void *target, s16 x, s16 y, s16 z, s16 w, s32 *value);
extern void fn_3_1BF08(void *, s16, s16, s16, s16, u32 *);

extern void fn_3_BD98(void);
extern void fn_3_BEF0(void);
extern void fn_3_BE88(void);
extern void fn_3_156A8(void);
extern void fn_80074188(s16, s16, s16, s16);
extern void fn_1_5233C(void *, void *);

struct fn_3_2AAF4_Copy88 { u32 a[22]; };
struct fn_3_2AAF4_Color { u8 r, g, b, a; };
struct fn_3_2AAF4_lbl_3_rodata_768 {
    u8 pad_0[0x60]; f32 unk_60;
    u8 pad_64[0x34]; f64 unk_98;
    u8 pad_A0[0xE0]; f32 unk_180;
    u8 pad_184[8]; f32 unk_18C;
    u8 pad_190[8]; f32 unk_198;
    u8 pad_19C[0x10]; f32 unk_1AC;
    f32 unk_1B0, unk_1B4, unk_1B8, unk_1BC;
    u8 pad_1C0[0x10]; f32 unk_1D0;
    u8 pad_1D4[0x24]; f64 unk_1F8;
    u8 pad_200[0x2C]; f32 unk_22C;
    u8 pad_230[0x174]; f32 unk_3A4;
    u8 pad_3A8[0x24]; f32 unk_3CC;
    u8 pad_3D0[0x148]; f32 unk_518;
    u8 pad_51C[0x9C]; f32 unk_5B8;
    u8 pad_5BC[0x74]; u32 unk_630;
    f32 unk_634, unk_638;
    u32 unk_63C, unk_640, unk_644, unk_648, unk_64C, unk_650, unk_654, unk_658, unk_65C, unk_660;
    f32 unk_664, unk_668, unk_66C, unk_670, unk_674, unk_678, unk_67C, unk_680, unk_684, unk_688;
};
struct fn_3_2AAF4_lbl_1_bss_7F0C0 {
    u8 pad_0[0x48F8]; u32 unk_48F8;
};

extern void fn_3_2A2F8(s16, s16, s16, s16, s32);
extern u32 fn_3_2B750(s16, s16);
extern f32 lbl_8006D188(u32);
extern u32 fn_1_50A90(void *, u32, u32, u32, u32);
extern void fn_1_50164(f32, f32, f32, f32, void *);
extern void fn_1_49410(void);
extern void fn_1_496FC(f32, f32);
extern void fn_1_4954C(f32);
extern void fn_1_4955C(f32, f32);
extern void fn_1_49590(f32);
extern void fn_1_4966C(f32, f32);
extern void fn_1_4AE0C(const char *, ...);
extern void fn_1_133DBC(void *);
extern void fn_1_134AD4(void);
extern u32 fn_1_13ABA8(u32);
#define FLT(p,n) (*(f32 *)((u8 *)(p) + (n)))
#define BYTE(p,n) (*(u8 *)((u8 *)(p) + (n)))

/* Shared retail literal-pool layout. */
const u32 fzgx_pool_table_0[24] = {0x3F333333, 0xFFFFFF00, 0xFFFF0000, 0xFF000000, 0x0000FF00, 0xFFF200FF, 0xFFFF0000, 0x3EEAAAAB, 0x438E0000, 0x43A48000, 0x42C80000, 0x3F6AAAAB, 0x43B40000, 0x3F0AAAAB, 0x43DC8000, 0x43A60000, 0x43AC8000, 0x43B30000, 0x3EF99999, 0x43C58000, 0x43A58000, 0x43B38000, 0x43A00000, 0x43B50000};
#pragma section code_type ".fzgxpool"
static void fzgx_pool_prime_60(f32 *out) { *out = 200.0f; }
#pragma section code_type ".text"
const u32 fzgx_pool_table_64[13] = {0x43A18000, 0x43BE8000, 0x41500000, 0x3C008081, 0x40C00000, 0x40E00000, 0x3E189899, 0x3E048485, 0x43040000, 0x43160000, 0x3F4CCCCD, 0x3E99999A, 0x00000000};
#pragma section code_type ".fzgxpool"
static void fzgx_pool_prime_98(f64 *out) { *out = 4503601774854144.0; }
#pragma section code_type ".text"
const u32 fzgx_pool_table_a0[56] = {0x00004A00, 0x00005400, 0x00003800, 0x00003E00, 0x00003700, 0x00005500, 0x00003000, 0x00003500, 0x00003A00, 0x00004000, 0x00004400, 0x00005000, 0x00003300, 0x00002E00, 0x00003100, 0x00004F00, 0x00003900, 0x00003D00, 0x00004C00, 0x00003F00, 0x00004800, 0x00005200, 0x00004500, 0x00005300, 0x00003C00, 0x00005600, 0x00004300, 0x00004200, 0x00003200, 0x00002F00, 0x00003400, 0x00003600, 0x00004D00, 0x00004600, 0x00004100, 0x00005100, 0x00004E00, 0x00004700, 0x00003B00, 0x00004B00, 0x00004900, 0xFFF200FF, 0xFFFF0000, 0x43BE0000, 0x43A70000, 0x3ED00000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x43F00000, 0x44200000, 0x42780000, 0x3FABABAC};
#pragma section code_type ".fzgxpool"
static void fzgx_pool_prime_180(f32 *out) { *out = 8.0f; }
#pragma section code_type ".text"
const u32 fzgx_pool_table_184[2] = {0x3E000000, 0x3F800000};
#pragma section code_type ".fzgxpool"
static void fzgx_pool_prime_18c(f32 *out) { *out = 0.5f; }
#pragma section code_type ".text"
const u32 fzgx_pool_table_190[2] = {0x43570000, 0x40400000};
#pragma section code_type ".fzgxpool"
static void fzgx_pool_prime_198(f32 *out) { *out = 180.0f; }
#pragma section code_type ".text"
const u32 fzgx_pool_table_19c[4] = {0x42B40000, 0x43700000, 0x42300000, 0x42B3CCCD};
#pragma section code_type ".fzgxpool"
static void fzgx_pool_prime_1ac(f32 *out) { *out = 40.0f; }
#pragma section code_type ".text"
#pragma section code_type ".fzgxpool"
static void fzgx_pool_prime_1b0(f32 *out) { *out = 16384.0f; }
#pragma section code_type ".text"
#pragma section code_type ".fzgxpool"
static void fzgx_pool_prime_1b4(f32 *out) { *out = 65536.0f; }
#pragma section code_type ".text"
#pragma section code_type ".fzgxpool"
static void fzgx_pool_prime_1b8(f32 *out) { *out = 60.0f; }
#pragma section code_type ".text"
#pragma section code_type ".fzgxpool"
static void fzgx_pool_prime_1bc(f32 *out) { *out = 80.0f; }
#pragma section code_type ".text"
/* These u32 tables hold IEEE-754 literal-pool bits, not addresses. */
const u32 fzgx_pool_table_1c0[4] = {0x43E60000, 0x3F2AAAAB, 0x3F1B9B9C, 3225419776U};
#pragma section code_type ".fzgxpool"
static void fzgx_pool_prime_1d0(f32 *out) { *out = 0.0f; }
#pragma section code_type ".text"
const u32 fzgx_pool_table_1d4[9] = {0x3F1E9E9F, 0x3F018182, 0x43580000, 0x3E4CCCCD, 0x430C0000, 0x437A0000, 0x43C80000, 0x44098000, 0x3EEEEEEF};
#pragma section code_type ".fzgxpool"
static void fzgx_pool_prime_1f8(f64 *out) { *out = 4503599627370496.0; }
#pragma section code_type ".text"
const u32 fzgx_pool_table_200[11] = {0x00000000, 0x41200000, 3231711232U, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0xBF000000, 0x43360B61};
#pragma section code_type ".fzgxpool"
static void fzgx_pool_prime_22c(f32 *out) { *out = 10.0f; }
#pragma section code_type ".text"
const u32 fzgx_pool_table_230[93] = {0x00000000, 0x41200000, 3231711232U, 0x00000000, 0x00000000, 0x00000000, 0x40700000, 0x40600000, 0x3D4CCCCD, 0x00000000, 0x41200000, 3231711232U, 0x00000000, 0x00000000, 0x00000000, 0x3E800000, 0x00000000, 0x41200000, 3231711232U, 0x00000000, 0x00000000, 0x00000000, 0x40612121, 0x410CB4B5, 0x4128D8D9, 0x439D8000, 0x40000000, 0x3FA66666, 0x3F19999A, 0x3F20A0A1, 0x3F40C0C1, 0x40666666, 0x41100000, 0x00000000, 0x41200000, 3231711232U, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000003, 0x00020001, 0x00000001, 0x00020003, 0x00000000, 0x40A00000, 3245342720U, 0x00000000, 0x00000000, 0x00000000, 0x40A6C6C7, 0x00000000, 0x00000000, 0xBE58D8D9, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00FFFF00, 0x00FFFF00, 0x00FF0000, 0x00FF0000, 0x00FF0000, 0x00FF0000, 0xFFFF0000, 0x43850000, 0x42F00000, 0x4408C000, 0x432D0000, 0x41B80000, 0x435F0000, 0x43808000, 0x41A00000, 0x41400000, 0x42878000, 0x40200000, 0x3EB33333, 0x3E19999A, 0x41300000, 0x41800000, 0x00FFFF00, 0x00FFFF00, 0x00FF0000, 0x00FF0000, 0x438F0000, 0x43190000, 0x438A8000, 0xC28E0000, 0x432C0000};
#pragma section code_type ".fzgxpool"
static void fzgx_pool_prime_3a4(f32 *out) { *out = 63.0f; }
#pragma section code_type ".text"
const u32 fzgx_pool_table_3a8[9] = {0x40800000, 0x41C00000, 0x40A00000, 0x00170018, 0x0019001F, 0xFFFFFF00, 0xFFFF0000, 0x3DCCCCCD, 0x42FE0000};
#pragma section code_type ".fzgxpool"
static void fzgx_pool_prime_3cc(f32 *out) { *out = -2.0f; }
#pragma section code_type ".text"
const u32 fzgx_pool_table_3d0[82] = {0x41700000, 0x3ED55555, 0x19FF1900, 0x19FF1900, 0x19FF1900, 0x00FFFF00, 0x00FFFF00, 0xFFFF0000, 0x43210000, 0x438B0000, 0x43380000, 0x423C0000, 0x43450000, 0x43868000, 0x43350000, 0x43180000, 0x43948000, 0x42090000, 0x42180000, 0x43460000, 0x438A0000, 0x00FFFF00, 0x00FFFF00, 0x00FFFF00, 0x00FFFF00, 0x00006500, 0x00006D00, 0x00008000, 0x00005800, 0x00006900, 0x00007500, 0x00006400, 0x00007400, 0x00006300, 0x00006C00, 0x00005A00, 0x00006E00, 0x00008200, 0x00006B00, 0x00007900, 0x00006800, 0x00006A00, 0x00005900, 0x00006F00, 0x00005700, 0x00007200, 0x00007E00, 0x00007300, 0x00007100, 0x00005B00, 0x00008100, 0x00006200, 0x00007A00, 0x00005D00, 0x00007C00, 0x00005C00, 0x00006100, 0x00006000, 0x00005E00, 0x00007F00, 0x00005F00, 0x00007700, 0x00007000, 0x00007600, 0x00007800, 0x00007D00, 0x00006700, 0x00007B00, 0x00006600, 0x00FFFF00, 0x00FFFF00, 0x00FFFF00, 0x3F400000, 0x42140000, 0x42940000, 0x41D00000, 0x428C0000, 0x00FFFF00, 0x00FFFF00, 0x00FFFF00, 0x00FFFF00, 0x43130000};
#pragma section code_type ".fzgxpool"
static void fzgx_pool_prime_518(f32 *out) { *out = 317.0f; }
#pragma section code_type ".text"
const u32 fzgx_pool_table_51c[39] = {0x42F40000, 0x431C0000, 0x43980000, 0x44160000, 0x3DCCCCD0, 0x3EAE147A, 0xC2CC0000, 0x42CC0000, 0x3F666666, 0x3F28F5C3, 0x42BE0000, 0x42A80000, 0x00230024, 0x00250000, 0xFFFFFF00, 0xFFFF0000, 0xFFF20000, 0x42E80000, 0x41F00000, 0x42080000, 0x43430000, 0x43870000, 0x434A0000, 0x41600000, 0x434C0000, 0x41AC0000, 0x3FC00000, 0x42400000, 0x42EA0000, 0x43260000, 0x437F0000, 0x41E80000, 0x19FF1900, 0x19FF1900, 0x19FF1900, 0xFFFF0000, 0x41D80000, 0x42800000, 0x43000000};
#pragma section code_type ".fzgxpool"
static void fzgx_pool_prime_5b8(f32 *out) { *out = 199.0f; }
#pragma section code_type ".text"
const u32 fzgx_pool_table_5bc[29] = {0x43560000, 0x43420000, 0x43790000, 0x431D0000, 0x438D0000, 0x00000000, 0xC1A00000, 0x00000000, 0x42980000, 0x43650000, 0x43958000, 0x3FAAAAAB, 0x428A0000, 0x42AA0000, 0x439A8000, 0x00000000, 0xC1A00000, 0x00000000, 0x439A0000, 0x00020001, 0xFF000000, 0xFFFFFF00, 0xFFFFFF00, 0x00FF0000, 0xFFFFFF00, 0xC2C40000, 0x00000000, 0x40568000, 0x00000000};
const struct fn_3_2AAF4_Color fzgx_pool_black = {0, 0, 0, 0};
#pragma section code_type ".fzgxpool"
static void fzgx_pool_prime_634(f32 *out) { *out = 56.35000228881836f; }
#pragma section code_type ".text"
#pragma section code_type ".fzgxpool"
static void fzgx_pool_prime_638(f32 *out) { *out = 9.449999809265137f; }
#pragma section code_type ".text"
void fn_3_2AAF4(void) {
    Obj_3_bss_F0 *p_lbl_3_bss_F0;
    struct fn_3_2AAF4_lbl_3_rodata_768 *p_lbl_3_rodata_768;
    s16 *p_lbl_3_bss_20844;
    u8 *p_lbl_1_rodata_26F8;
    f32 v1;
    f32 v2;
    f32 v3;
    f64 v4;
    f32 v5;
    u32 v6;
    f32 v7;
    f32 v8;
    s32 v9;
    s16 v0;
    f32 v27;
    f32 v28;
    f32 v29;
    f32 v30;
    f32 v31;
    f32 v32;
    f32 v33;
    f32 v34;
    s32 v35;
    u32 v36;
    struct fn_3_2AAF4_Copy88 loc_84;
    struct fn_3_2AAF4_Copy88 loc_28;
    u32 loc_20[3];
    u32 loc_14[3];
    u32 loc_8[3];

    p_lbl_3_bss_F0 = (Obj_3_bss_F0 *)&lbl_3_bss_F0;
    p_lbl_3_rodata_768 = (struct fn_3_2AAF4_lbl_3_rodata_768 *)&(*(struct fn_3_2AAF4_lbl_3_rodata_768 *)&lbl_3_rodata_768);
    v0 = p_lbl_3_bss_F0->unk_A;
    loc_84 = *(struct fn_3_2AAF4_Copy88 *)&(*(u8 (*)[])&lbl_1_rodata_26F8);
    v1 = 63.0f;
    v2 = 17.0f;
    loc_84.a[0] = 0xA310;
    FLT(&loc_84, 4) = v1;
    FLT(&loc_84, 8) = v2;
    FLT(&loc_84, 12) = 10.0f;
    fn_1_4F734((FontDrawPacket *)&loc_84);
    fn_3_2A2F8(552, 25, 5, 15, (*(struct fn_3_2AAF4_lbl_1_bss_7F0C0 *)&lbl_1_bss_7F0C0).unk_48F8);
    v3 = 317.0f;
    v4 = 4503601774854144.0;
    v27 = 200.0f;
    v28 = 56.35000228881836f;
    v29 = 9.449999809265137f;
    p_lbl_3_bss_20844 = &lbl_3_bss_20844;
    p_lbl_1_rodata_26F8 = (u8 *)&(*(u8 (*)[])&lbl_1_rodata_26F8);
    v5 = 0.5f;
    v6 = 0xA30A;
    v30 = 199.0f;
    v31 = 131.0f;
    v7 = 190.0f;
    v36 = 0xA320;
    v32 = 167.0f;
    v33 = 180.0f;
    v8 = 211.0f;
    v34 = 190.10000610351562f;
    v9 = 0;
    while ((s16)v9 < 3) {
        u32 loc_20[3] = {0xA309, 0xA307, 0xA308};
        u32 loc_14[3] = {0xA31C, 0xA318, 0xA31A};
        u32 loc_8[3] = {0xA31D, 0xA319, 0xA31B};
        v35 = (lbl_3_bss_20844 == (s16)v9);
        loc_28 = *(struct fn_3_2AAF4_Copy88 *)&(*(u8 (*)[])&lbl_1_rodata_26F8);
        loc_28.a[0] = 0xA31E;
        FLT(&loc_28, 4) = v3;
        FLT(&loc_28, 8) = (s16)(138 + v9 * 98);
        FLT(&loc_28, 12) = v27;
        FLT(&loc_28, 16) *= v28;
        FLT(&loc_28, 20) *= v29;
        loc_28.a[12] = 10;
        if (v35) {
            BYTE(&loc_28, 0x38) = (40.0f + (40.0f * lbl_8006D188((s32)(16384.0f + 65536.0f * (lbl_801A66A8 % 60) / 60.0f))));
            BYTE(&loc_28, 0x39) = (80.0f + (80.0f * lbl_8006D188((s32)(16384.0f + 65536.0f * (lbl_801A66A8 % 60) / 60.0f))));
            BYTE(&loc_28, 0x3A) = (80.0f + (80.0f * lbl_8006D188((s32)(16384.0f + 65536.0f * (lbl_801A66A8 % 60) / 60.0f))));
        } else {
            *(struct fn_3_2AAF4_Color *)&loc_28.a[14] = fzgx_pool_black;
        }
        FLT(&loc_28, 0x2C) = v5;
        fn_1_4F734((FontDrawPacket *)&loc_28);
        loc_28 = *(struct fn_3_2AAF4_Copy88 *)&(*(u8 (*)[])&lbl_1_rodata_26F8);
        loc_28.a[0] = v6;
        FLT(&loc_28, 4) = v3;
        FLT(&loc_28, 8) = (s16)(138 + v9 * 98);
        FLT(&loc_28, 12) = v30;
        loc_28.a[12] = 10;
        fn_1_50A90(&loc_28, 30, 28, 460, 84);
        loc_84 = *(struct fn_3_2AAF4_Copy88 *)&(*(u8 (*)[])&lbl_1_rodata_26F8);
        loc_84.a[0] = v36;
        FLT(&loc_84, 4) = v31;
        FLT(&loc_84, 8) = 112 + v9 * 98;
        FLT(&loc_84, 12) = v7;
        fn_1_50164(72.0f, 54.0f, 8.0f, 8.0f, &loc_84);
        loc_84 = *(struct fn_3_2AAF4_Copy88 *)&(*(u8 (*)[])&lbl_1_rodata_26F8);
        loc_84.a[0] = loc_20[v9];
        FLT(&loc_84, 4) = v32;
        FLT(&loc_84, 8) = 139 + v9 * 98;
        FLT(&loc_84, 12) = v33;
        loc_84.a[12] = 10;
        fn_1_4F734((FontDrawPacket *)&loc_84);
        loc_84 = *(struct fn_3_2AAF4_Copy88 *)&(*(u8 (*)[])&lbl_1_rodata_26F8);
        loc_84.a[0] = loc_14[v9];
        FLT(&loc_84, 4) = v8;
        FLT(&loc_84, 8) = 119 + v9 * 98;
        FLT(&loc_84, 12) = v7;
        fn_1_4F734((FontDrawPacket *)&loc_84);
        loc_84 = *(struct fn_3_2AAF4_Copy88 *)&(*(u8 (*)[])&lbl_1_rodata_26F8);
        loc_84.a[0] = loc_8[v9];
        FLT(&loc_84, 4) = v8;
        FLT(&loc_84, 8) = 119 + v9 * 98;
        FLT(&loc_84, 12) = v34;
        {
            struct fn_3_2AAF4_Color color = {255, 242, 0, 255};
            *(struct fn_3_2AAF4_Color *)&loc_84.a[14] = color;
        }
        FLT(&loc_84, 0x2C) = v5;
        fn_1_4F734((FontDrawPacket *)&loc_84);
        fn_1_49410();
        fn_1_496FC(211.0f, 149 + v9 * 98);
        fn_1_4954C(190.0f);
        switch (p_lbl_3_bss_F0->unk_A) {
        default:
        case 5:
            fn_1_4955C(0.5f, 0.5f);
            break;
        case 0:
            fn_1_49590(0.5f);
            fn_1_4966C(-2.0f, 0.0f);
            fn_1_4955C(0.48627451062202454f, 0.6117647290229797f);
            break;
        }
        switch ((s16)v9) {
        case 0: fn_1_4AE0C((const char *)fn_3_2B750(18, v0)); break;
        case 1: fn_1_4AE0C((const char *)fn_3_2B750(19, v0)); break;
        case 2: fn_1_4AE0C((const char *)fn_3_2B750(20, v0)); break;
        }
        v9++;
    }
    fn_1_133DBC((void *)1);
    fn_1_134AD4();
    fn_1_13ABA8(0x28000000);
}
/* fzgx:end fn_3_2AAF4 */

/* fzgx:begin fn_3_2B268 noprologue */
#include "types.h"
#include "rel/customize/globals.h"
#include "rel/customize/toolkit.h"


extern u32 lbl_801A6410;
extern void fn_1_46B4(u32, u32, u8 *, int);
extern const f32 lbl_3_rodata_740;
extern void fn_3_1ABD8(void *arg0, s16 x1, s16 y1, s16 x2, s16 y2, u32 *value);
extern void fn_3_1B130(void *, s16, s16, u32 *);
extern void fn_3_149AC(void);
extern void fn_3_1BA20(void *target, s16 x, s16 y, s16 z, s16 w, s32 *value);
extern void fn_3_1BF08(void *, s16, s16, s16, s16, u32 *);
extern u8 lbl_3_bss_A2458[8];
extern void fn_3_BD98(void);
extern void fn_3_BEF0(void);
extern void fn_3_BE88(void);
extern void fn_3_156A8(void);
extern void fn_80074188(s16, s16, s16, s16);
extern void fn_1_5233C(void *, void *);
extern struct fn_3_1A1D8_lbl_1_bss_9F8 lbl_1_bss_9F8;
extern u8 lbl_1_bss_38460[0x54];
extern u8 lbl_1_bss_7F0C0[];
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
extern void fn_3_15240(void *, s32, s16, u16, s32, s16);
extern s32 lbl_1_data_416B8[][3];
extern char *fn_1_7F49C(s16, s16, char *);
extern void fn_3_240A4(void);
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
extern u32 fn_1_F8DC4(s16, s16, void *);
extern char *fn_1_F8E30(s16, s16, char *);
extern s16 lbl_1_bss_962;
extern u32 strlen(const char *);
extern f32 fn_1_4B040(const char *);
extern s16 lbl_3_bss_20844;

#include "font.h"

extern u32 lbl_801A6410;
extern void fn_1_46B4(u32, u32, u8 *, int);
extern const f32 lbl_3_rodata_740;
extern void fn_3_1ABD8(void *arg0, s16 x1, s16 y1, s16 x2, s16 y2, u32 *value);
extern void fn_3_1B130(void *, s16, s16, u32 *);
extern void fn_3_149AC(void);
extern void fn_3_1BA20(void *target, s16 x, s16 y, s16 z, s16 w, s32 *value);
extern void fn_3_1BF08(void *, s16, s16, s16, s16, u32 *);


extern void fn_3_BD98(void);
extern void fn_3_BEF0(void);
extern void fn_3_BE88(void);
extern void fn_3_156A8(void);
extern void fn_80074188(s16, s16, s16, s16);
extern void fn_1_5233C(void *, void *);





#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") static void fn_3_2B268_fzgx_pool_prime1(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.699999988079071f;
}
static const u32 fn_3_2B268_fzgx_pool_table2[6] = {0xFFFFFF00, 0xFFFF0000, 0xFF000000, 0x0000FF00, 0xFFF200FF, 0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_2B268_fzgx_pool_keep2(void) { const u32 *volatile cp; cp = fn_3_2B268_fzgx_pool_table2; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_2B268_fzgx_pool_prime3(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.4583333432674408f;
    s = 284.0f;
    s = 329.0f;
    s = 100.0f;
    s = 0.9166666865348816f;
    s = 360.0f;
    s = 0.5416666865348816f;
    s = 441.0f;
    s = 332.0f;
    s = 345.0f;
    s = 358.0f;
    s = 0.48749998211860657f;
    s = 395.0f;
    s = 331.0f;
    s = 359.0f;
    s = 320.0f;
    s = 362.0f;
    s = 200.0f;
    s = 323.0f;
    s = 381.0f;
    s = 13.0f;
    s = 0.007843137718737125f;
    s = 6.0f;
    s = 7.0f;
    s = 0.14901961386203766f;
    s = 0.12941177189350128f;
    s = 132.0f;
    s = 150.0f;
    s = 0.800000011920929f;
    s = 0.30000001192092896f;
}
static const u32 fn_3_2B268_fzgx_pool_table4[1] = {0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_2B268_fzgx_pool_keep4(void) { const u32 *volatile cp; cp = fn_3_2B268_fzgx_pool_table4; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_2B268_fzgx_pool_prime5(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 4503601774854144.0;
}
static const u32 fn_3_2B268_fzgx_pool_table6[43] = {0x00004A00, 0x00005400, 0x00003800, 0x00003E00, 0x00003700, 0x00005500, 0x00003000, 0x00003500, 0x00003A00, 0x00004000, 0x00004400, 0x00005000, 0x00003300, 0x00002E00, 0x00003100, 0x00004F00, 0x00003900, 0x00003D00, 0x00004C00, 0x00003F00, 0x00004800, 0x00005200, 0x00004500, 0x00005300, 0x00003C00, 0x00005600, 0x00004300, 0x00004200, 0x00003200, 0x00002F00, 0x00003400, 0x00003600, 0x00004D00, 0x00004600, 0x00004100, 0x00005100, 0x00004E00, 0x00004700, 0x00003B00, 0x00004B00, 0x00004900, 0xFFF200FF, 0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_2B268_fzgx_pool_keep6(void) { const u32 *volatile cp; cp = fn_3_2B268_fzgx_pool_table6; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_2B268_fzgx_pool_prime7(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 380.0f;
    s = 334.0f;
    s = 0.40625f;
}
static const u32 fn_3_2B268_fzgx_pool_table8[6] = {0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_2B268_fzgx_pool_keep8(void) { const u32 *volatile cp; cp = fn_3_2B268_fzgx_pool_table8; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_2B268_fzgx_pool_prime9(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 480.0f;
    s = 640.0f;
    s = 62.0f;
    s = 1.3411765098571777f;
    s = 8.0f;
    s = 0.125f;
    s = 1.0f;
    s = 0.5f;
    s = 215.0f;
    s = 3.0f;
    s = 180.0f;
    s = 90.0f;
    s = 240.0f;
    s = 44.0f;
    s = 89.9000015258789f;
    s = 40.0f;
    s = 16384.0f;
    s = 65536.0f;
    s = 60.0f;
    s = 80.0f;
    s = 460.0f;
    s = 0.6666666865348816f;
    s = 0.6078431606292725f;
    s = -3.0f;
    s = 0.0f;
    s = 0.6196078658103943f;
    s = 0.5058823823928833f;
    s = 216.0f;
    s = 0.20000000298023224f;
    s = 140.0f;
    s = 250.0f;
    s = 400.0f;
    s = 550.0f;
    s = 0.46666666865348816f;
    d = 4503599627370496.0;
}
static const u32 fn_3_2B268_fzgx_pool_table10[9] = {0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_2B268_fzgx_pool_keep10(void) { const u32 *volatile cp; cp = fn_3_2B268_fzgx_pool_table10; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_2B268_fzgx_pool_prime11(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = -0.5f;
    s = 182.04444885253906f;
    s = 10.0f;
}
static const u32 fn_3_2B268_fzgx_pool_table12[6] = {0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_2B268_fzgx_pool_keep12(void) { const u32 *volatile cp; cp = fn_3_2B268_fzgx_pool_table12; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_2B268_fzgx_pool_prime13(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 3.75f;
    s = 3.5f;
    s = 0.05000000074505806f;
}
static const u32 fn_3_2B268_fzgx_pool_table14[6] = {0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_2B268_fzgx_pool_keep14(void) { const u32 *volatile cp; cp = fn_3_2B268_fzgx_pool_table14; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_2B268_fzgx_pool_prime15(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.25f;
}
static const u32 fn_3_2B268_fzgx_pool_table16[6] = {0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_2B268_fzgx_pool_keep16(void) { const u32 *volatile cp; cp = fn_3_2B268_fzgx_pool_table16; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_2B268_fzgx_pool_prime17(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 3.5176470279693604f;
    s = 8.79411792755127f;
    s = 10.55294132232666f;
    s = 315.0f;
    s = 2.0f;
    s = 1.2999999523162842f;
    s = 0.6000000238418579f;
    s = 0.6274510025978088f;
    s = 0.7529411911964417f;
    s = 3.5999999046325684f;
    s = 9.0f;
}
static const u32 fn_3_2B268_fzgx_pool_table18[2] = {0x00000000, 0x41200000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_2B268_fzgx_pool_keep18(void) { const u32 *volatile cp; cp = fn_3_2B268_fzgx_pool_table18; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_2B268_fzgx_pool_prime19(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = -5.0f;
}
static const u32 fn_3_2B268_fzgx_pool_table20[16] = {0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000003, 0x00020001, 0x00000001, 0x00020003, 0x00000000, 0x40A00000, 0xC1700000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_2B268_fzgx_pool_keep20(void) { const u32 *volatile cp; cp = fn_3_2B268_fzgx_pool_table20; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_2B268_fzgx_pool_prime21(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 5.211764812469482f;
}
static const u32 fn_3_2B268_fzgx_pool_table22[2] = {0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_2B268_fzgx_pool_keep22(void) { const u32 *volatile cp; cp = fn_3_2B268_fzgx_pool_table22; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_2B268_fzgx_pool_prime23(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = -0.21176470816135406f;
}
static const u32 fn_3_2B268_fzgx_pool_table24[13] = {0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00FFFF00, 0x00FFFF00, 0x00FF0000, 0x00FF0000, 0x00FF0000, 0x00FF0000, 0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_2B268_fzgx_pool_keep24(void) { const u32 *volatile cp; cp = fn_3_2B268_fzgx_pool_table24; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_2B268_fzgx_pool_prime25(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 266.0f;
    s = 120.0f;
    s = 547.0f;
    s = 173.0f;
    s = 23.0f;
    s = 223.0f;
    s = 257.0f;
    s = 20.0f;
    s = 12.0f;
    s = 67.75f;
    s = 2.5f;
    s = 0.3499999940395355f;
    s = 0.15000000596046448f;
    s = 11.0f;
    s = 16.0f;
}
static const u32 fn_3_2B268_fzgx_pool_table26[4] = {0x00FFFF00, 0x00FFFF00, 0x00FF0000, 0x00FF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_2B268_fzgx_pool_keep26(void) { const u32 *volatile cp; cp = fn_3_2B268_fzgx_pool_table26; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_2B268_fzgx_pool_prime27(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 286.0f;
    s = 153.0f;
    s = 277.0f;
    s = -71.0f;
    s = 172.0f;
    s = 63.0f;
    s = 4.0f;
    s = 24.0f;
    s = 5.0f;
}
static const u32 fn_3_2B268_fzgx_pool_table28[4] = {0x00170018, 0x0019001F, 0xFFFFFF00, 0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_2B268_fzgx_pool_keep28(void) { const u32 *volatile cp; cp = fn_3_2B268_fzgx_pool_table28; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_2B268_fzgx_pool_prime29(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.10000000149011612f;
    s = 127.0f;
    s = -2.0f;
    s = 15.0f;
    s = 0.4166666567325592f;
}
static const u32 fn_3_2B268_fzgx_pool_table30[6] = {0x19FF1900, 0x19FF1900, 0x19FF1900, 0x00FFFF00, 0x00FFFF00, 0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_2B268_fzgx_pool_keep30(void) { const u32 *volatile cp; cp = fn_3_2B268_fzgx_pool_table30; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_2B268_fzgx_pool_prime31(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 161.0f;
    s = 278.0f;
    s = 184.0f;
    s = 47.0f;
    s = 197.0f;
    s = 269.0f;
    s = 181.0f;
    s = 152.0f;
    s = 297.0f;
    s = 34.25f;
    s = 38.0f;
    s = 198.0f;
    s = 276.0f;
}
static const u32 fn_3_2B268_fzgx_pool_table32[51] = {0x00FFFF00, 0x00FFFF00, 0x00FFFF00, 0x00FFFF00, 0x00006500, 0x00006D00, 0x00008000, 0x00005800, 0x00006900, 0x00007500, 0x00006400, 0x00007400, 0x00006300, 0x00006C00, 0x00005A00, 0x00006E00, 0x00008200, 0x00006B00, 0x00007900, 0x00006800, 0x00006A00, 0x00005900, 0x00006F00, 0x00005700, 0x00007200, 0x00007E00, 0x00007300, 0x00007100, 0x00005B00, 0x00008100, 0x00006200, 0x00007A00, 0x00005D00, 0x00007C00, 0x00005C00, 0x00006100, 0x00006000, 0x00005E00, 0x00007F00, 0x00005F00, 0x00007700, 0x00007000, 0x00007600, 0x00007800, 0x00007D00, 0x00006700, 0x00007B00, 0x00006600, 0x00FFFF00, 0x00FFFF00, 0x00FFFF00};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_2B268_fzgx_pool_keep32(void) { const u32 *volatile cp; cp = fn_3_2B268_fzgx_pool_table32; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_2B268_fzgx_pool_prime33(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.75f;
    s = 37.0f;
    s = 74.0f;
    s = 26.0f;
    s = 70.0f;
}
static const u32 fn_3_2B268_fzgx_pool_table34[4] = {0x00FFFF00, 0x00FFFF00, 0x00FFFF00, 0x00FFFF00};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_2B268_fzgx_pool_keep34(void) { const u32 *volatile cp; cp = fn_3_2B268_fzgx_pool_table34; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_2B268_fzgx_pool_prime35(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 147.0f;
    s = 317.0f;
    s = 122.0f;
    s = 156.0f;
    s = 304.0f;
    s = 600.0f;
    s = 0.10000002384185791f;
    s = 0.3399999737739563f;
    s = -102.0f;
    s = 102.0f;
    s = 0.8999999761581421f;
    s = 0.6600000262260437f;
    s = 95.0f;
    s = 84.0f;
}
static const u32 fn_3_2B268_fzgx_pool_table36[5] = {0x00230024, 0x00250000, 0xFFFFFF00, 0xFFFF0000, 0xFFF20000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_2B268_fzgx_pool_keep36(void) { const u32 *volatile cp; cp = fn_3_2B268_fzgx_pool_table36; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_2B268_fzgx_pool_prime37(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 116.0f;
    s = 30.0f;
    s = 34.0f;
    s = 195.0f;
    s = 270.0f;
    s = 202.0f;
    s = 14.0f;
    s = 204.0f;
    s = 21.5f;
    s = 1.5f;
    s = 48.0f;
    s = 117.0f;
    s = 166.0f;
    s = 255.0f;
    s = 29.0f;
}
static const u32 fn_3_2B268_fzgx_pool_table38[4] = {0x19FF1900, 0x19FF1900, 0x19FF1900, 0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_3_2B268_fzgx_pool_keep38(void) { const u32 *volatile cp; cp = fn_3_2B268_fzgx_pool_table38; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_3_2B268_fzgx_pool_prime39(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 27.0f;
    s = 64.0f;
    s = 128.0f;
    s = 199.0f;
    s = 214.0f;
    s = 194.0f;
    s = 249.0f;
    s = 157.0f;
    s = 282.0f;
}
static const u32 fzgx_pool_table40[3] = {0x00000000, 0xC1A00000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep40(void) { const u32 *volatile cp; cp = fzgx_pool_table40; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime41(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 76.0f;
    s = 229.0f;
    s = 299.0f;
    s = 1.3333333730697632f;
    s = 69.0f;
    s = 85.0f;
    s = 309.0f;
}
static const u32 fzgx_pool_table42[3] = {0x00000000, 0xC1A00000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep42(void) { const u32 *volatile cp; cp = fzgx_pool_table42; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime43(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 308.0f;
}
static const u32 fzgx_pool_table44[6] = {0x00020001, 0xFF000000, 0xFFFFFF00, 0xFFFFFF00, 0x00FF0000, 0xFFFFFF00};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep44(void) { const u32 *volatile cp; cp = fzgx_pool_table44; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime45(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = -98.0f;
}
static const u32 fzgx_pool_table46[1] = {0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep46(void) { const u32 *volatile cp; cp = fzgx_pool_table46; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime47(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 90.0;
}
static const u32 fzgx_pool_table48[1] = {0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep48(void) { const u32 *volatile cp; cp = fzgx_pool_table48; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime49(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 56.35000228881836f;
    s = 9.449999809265137f;
}
static const u32 fzgx_pool_table50[10] = {0x0000A309, 0x0000A307, 0x0000A308, 0x0000A31C, 0x0000A318, 0x0000A31A, 0x0000A31D, 0x0000A319, 0x0000A31B, 0xFFF200FF};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep50(void) { const u32 *volatile cp; cp = fzgx_pool_table50; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime51(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 17.0f;
    s = 131.0f;
    s = 190.0f;
    s = 72.0f;
    s = 54.0f;
    s = 167.0f;
    s = 211.0f;
    s = 190.10000610351562f;
    s = 0.48627451062202454f;
    s = 0.6117647290229797f;
}
static const u32 fzgx_pool_table52[1] = {0xFFFFFFFF};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep52(void) { const u32 *volatile cp; cp = fzgx_pool_table52; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime53(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 594.0f;
    s = 124.0f;
    s = 148.0f;
    s = 25.0f;
    s = 300.0f;
    s = 0.0010000000474974513f;
}
#pragma section code_type ".text"
typedef s32 (*fn_3_2B268_Sig_fn_1_8D210_fn_1_8D210_callback)(u32);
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
struct fn_3_2B268_Copy88 { u32 a[22]; };
struct fn_3_2B268_lbl_3_rodata_768 {
    u8 pad_0[0x28];
    f32 unk_28;
    u8 pad_2c[0x2c];
    f32 unk_58;
    u8 pad_5c[0x1c];
    f32 unk_78;
    u8 pad_7c[0x1c];
    f64 unk_98;
    u8 pad_a0[0xe8];
    f32 unk_188;
    f32 unk_18C;
    u8 pad_190[0x10];
    f32 unk_1A0;
    u8 pad_1a4[0x2c];
    f32 unk_1D0;
    u8 pad_1d4[0x14];
    f32 unk_1E8;
    u8 pad_1ec[0xc];
    f64 unk_1F8;
    u8 pad_200[0x2c];
    f32 unk_22C;
    u8 pad_230[0x80];
    f32 unk_2B0;
    u8 pad_2b4[0xa0];
    f32 unk_354;
    u8 pad_358[0xc];
    f32 unk_364;
    u8 pad_368[0x14];
    f32 unk_37C;
    u8 pad_380[0x1c];
    f32 unk_39C;
    u8 pad_3a0[0x4];
    f32 unk_3A4;
    u8 pad_3a8[0x4];
    f32 unk_3AC;
    f32 unk_3B0;
    u8 pad_3b4[0x10];
    f32 unk_3C4;
    u8 pad_3c8[0x44];
    f32 unk_40C;
    u8 pad_410[0xe0];
    f32 unk_4F0;
    u8 pad_4f4[0x198];
    u32 unk_68C;
    f32 unk_690;
    f32 unk_694;
    f32 unk_698;
    f32 unk_69C;
    f32 unk_6A0;
    f32 unk_6A4;
};

struct fn_3_2B268_fn_3_2B268_lbl_1_bss_7F0C0 {
    u8 pad_0[0x48F8];
    u32 unk_48F8;
};
extern f32 fn_1_A6FE8(void);


extern u32 fn_3_1EFE4(void);


extern u32 lbl_801A66C0[1];
extern void fn_1_133DBC(void *);
extern void fn_1_8D1EC(fn_3_2B268_Sig_fn_1_8D210_fn_1_8D210_car *, fn_3_2B268_Sig_fn_1_8D210_fn_1_8D210_callback, void *);
extern void fn_3_2A2F8(s16, s16, s16, s16, s32);
extern void fn_3_7A08(s16 *, s16 *, int);
extern u32 fn_1_50190(void *, f32, f32, f32, f32, f32, f32);
extern void fn_1_50164(void *, f32, f32, f32, f32, f32, f32);
extern u32 fn_3_225F8(u32, u32, u32);
extern void fn_1_134AD4(void);
extern u32 fn_1_13ABA8(u32);
extern int fn_1_4F734(FontDrawPacket *);
extern void fn_1_54278(u32, u32);
extern void fn_1_5428C(f32);
extern void fn_1_53BD8(void *, f32, f32, f32, f32, f32);
extern void fn_1_49410(void);
extern void fn_1_495FC(void);
extern void fn_1_495B0(u32);
extern void fn_1_4965C(u8);
extern void fn_1_495C8(u8);
extern void fn_1_496FC(f32, f32);
extern void fn_1_4954C(f32);
extern void fn_1_495A0(f32);
extern void fn_1_4955C(f32, f32);
extern u32 fn_3_2B750(s16, s16);
extern void fn_1_4AE0C(const char *, ...);
#define clamp(value, min, max) ((value) < (min) ? (min) : (value) > (max) ? (max) : (value))
void fn_3_2B268(void) {
    f32 v0;
    f32 v1;
    f32 v3;
    f64 v4;
    f32 v5;
    f32 v6;
    f32 v7;
    f64 v8;
    u32 v9;
    f32 v10;
    u32 loc_C;
    FontDrawPacket loc_68;
    FontDrawPacket loc_10;
    s16 loc_A;
    s16 loc_8;
    f32 t1;
    f32 width;
    f32 half;
    f32 center;
    f32 fade;
    f32 time;
    fn_1_133DBC((void *)1);
    lbl_3_bss_241E0.unk_38 = 0;
    lbl_3_bss_241E0.unk_58 = 0;
    lbl_3_bss_241E0.unk_0 = 0.0f;
    lbl_3_bss_241E0.unk_4 = -71.0f;
    lbl_3_bss_241E0.unk_8 = lbl_3_bss_241E0.unk_20;
    lbl_3_bss_241E0.unk_C = lbl_3_bss_241E0.unk_24;
    t1 = fn_1_A6FE8();
    lbl_3_bss_241E0.unk_48 = t1;
    fn_1_8D1EC((fn_3_2B268_Sig_fn_1_8D210_fn_1_8D210_car *)&lbl_3_bss_241E0, (fn_3_2B268_Sig_fn_1_8D210_fn_1_8D210_callback)fn_3_1EFE4, (void *)0);
    fn_3_2A2F8(552, 25, 5, 15, (*(struct fn_3_2B268_fn_3_2B268_lbl_1_bss_7F0C0 *)&lbl_1_bss_7F0C0).unk_48F8);
    v4 = 4503601774854144.0;
    v5 = 5.0f;
    v6 = (v5 / lbl_3_bss_7E23C);
    v7 = clamp(v6, 0.0f, 1.0f);
    fn_3_7A08(&loc_A, &loc_8, 5);
    v8 = 4503601774854144.0;
    v0 = (loc_A + loc_8);
    v1 = 0.5f;
    v10 = ((v0 * v1) / (lbl_3_bss_7E23C - 1.0f));
    loc_10 = *(FontDrawPacket *)&lbl_1_rodata_26F8;
    v3 = 7.0f;
    loc_10.image = 0x8921;
    loc_10.x = 594.0f;
    loc_10.y = 250.0f;
    loc_10.z = 10.0f;
    loc_10.flags = 6;
    fn_1_50190(&loc_10, 16.0f, 152.0f, v3, v3, 23.0f, v3);
    width = 124.0f * clamp(v7, 0.0f, 1.0f);
    loc_10 = *(FontDrawPacket *)&lbl_1_rodata_26F8;
    loc_10.image = 0x8902;
    loc_10.x = 594.0f;
    center = clamp(24.0f + (124.0f * clamp(v10, 0.0f, 1.0f)),
                   24.0f + (half = (width * (v0 = 0.5f))), 148.0f - half);
    loc_10.y = 250.0f + center;
    loc_10.z = 9.0f;
    loc_10.flags = 10;
    v3 = 5.0f;
    fn_1_50164(&loc_10, 12.0f, width, v3, v3, loc_10.y, center);
    fn_3_225F8(303, 326, 200);
    fn_1_134AD4();
    fn_1_13ABA8(0x28000000);
    loc_68 = *(FontDrawPacket *)&lbl_1_rodata_26F8;
    loc_68.image = 0xA310;
    loc_68.x = 63.0f;
    loc_68.y = 16.0f;
    loc_68.z = 10.0f;
    fn_1_4F734(&loc_68);
    if (lbl_3_bss_7E23C == 0) {
        fade = 1.0f;
        v9 = lbl_801A66C0[0];
        if (v9 < 25) {
            time = v9 / 25.0f;
            v1 = fade - time;
            fn_1_54278((s32)((320.0f * v1) * v1), 0);
            fade = time * time;
        } else {
            fn_1_54278(0, 0);
        }
        fn_1_5428C(fade);
        loc_C = fzgx_pool_table52[0];
        fn_1_53BD8(&loc_C, 320.0f, 240.0f, 300.0f, 100.0f, 0.1f);
        fn_1_49410();
        fn_1_495FC();
        fn_1_495B0(0x80000000);
        fn_1_4965C(2);
        fn_1_495C8(9);
        fn_1_496FC(320.0f, 240.0f);
        fn_1_4954C(0.001f);
        fn_1_495A0(fade);
        v1 = 0.75f;
        fn_1_4955C(v1, v1);
        fn_1_4AE0C((const char *)fn_3_2B750(50, lbl_3_bss_F0.unk_A));
        fn_1_54278(0, 0);
    }
}
/* fzgx:end fn_3_2B268 */

/* fzgx:begin fn_3_2B750 noprologue */
#include "types.h"



u32 fn_3_2B750(s16 arg0, s16 arg1) {
    return *(u32 *)((*(u8 (*)[1320])&lbl_3_data_4648) + arg0 * 0x18 + arg1 * 4);
}
/* fzgx:end fn_3_2B750 */

/* fzgx:begin fn_3_2B774 noprologue */
// fn_3_2B774: empty in retail (single blr).
void fn_3_2B774(void) {
}
/* fzgx:end fn_3_2B774 */

/* fzgx:begin fn_3_2B778 noprologue */
#include "types.h"
#include "rel/customize/globals.h"
#include "rel/customize/toolkit.h"


extern u32 lbl_801A6410;
extern void fn_1_46B4(u32, u32, u8 *, int);
extern const f32 lbl_3_rodata_740;
extern void fn_3_1ABD8(void *arg0, s16 x1, s16 y1, s16 x2, s16 y2, u32 *value);
extern void fn_3_1B130(void *, s16, s16, u32 *);
extern void fn_3_149AC(void);
extern void fn_3_1BA20(void *target, s16 x, s16 y, s16 z, s16 w, s32 *value);
extern void fn_3_1BF08(void *, s16, s16, s16, s16, u32 *);
extern u8 lbl_3_bss_A2458[8];
extern void fn_3_BD98(void);
extern void fn_3_BEF0(void);
extern void fn_3_BE88(void);
extern void fn_3_156A8(void);
extern void fn_80074188(s16, s16, s16, s16);
extern void fn_1_5233C(void *, void *);
extern struct fn_3_1A1D8_lbl_1_bss_9F8 lbl_1_bss_9F8;
extern u8 lbl_1_bss_38460[0x54];
extern u8 lbl_1_bss_7F0C0[];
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
extern void fn_3_15240(void *, s32, s16, u16, s32, s16);
extern s32 lbl_1_data_416B8[][3];
extern char *fn_1_7F49C(s16, s16, char *);
extern void fn_3_240A4(void);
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
extern u32 fn_1_F8DC4(s16, s16, void *);
extern char *fn_1_F8E30(s16, s16, char *);
extern s16 lbl_1_bss_962;
extern u32 strlen(const char *);
extern f32 fn_1_4B040(const char *);
extern s16 lbl_3_bss_20844;

#include "font.h"

struct fn_3_2B778_Color { u8 r, g, b, a; };
#pragma pool_data on
#pragma force_active on
#pragma section code_type ".fzgxpool"
static const u32 fzgx_pool_table_0[10] = {
    0x3F333333, 4294967040u, 4294901760u, 4278190080u,
    0x0000FF00, 4294050047u, 4294901760u, 0x3EEAAAAB,
    0x438E0000, 0x43A48000
};
static f32 fzgx_pool_primer_28(void) { return 100.0f; }
static const u32 fzgx_pool_table_2C[27] = {
    0x3F6AAAAB, 0x43B40000, 0x3F0AAAAB, 0x43DC8000,
    0x43A60000, 0x43AC8000, 0x43B30000, 0x3EF99999,
    0x43C58000, 0x43A58000, 0x43B38000, 0x43A00000,
    0x43B50000, 0x43480000, 0x43A18000, 0x43BE8000,
    0x41500000, 0x3C008081, 0x40C00000, 0x40E00000,
    0x3E189899, 0x3E048485, 0x43040000, 0x43160000,
    0x3F4CCCCD, 0x3E99999A, 0x00000000
};
static f32 fn_3_2B778_fzgx_pool_primer_98(s32 x) { return (f32)x; }
static const u32 fzgx_pool_table_A0[56] = {
    0x00004A00, 0x00005400, 0x00003800, 0x00003E00,
    0x00003700, 0x00005500, 0x00003000, 0x00003500,
    0x00003A00, 0x00004000, 0x00004400, 0x00005000,
    0x00003300, 0x00002E00, 0x00003100, 0x00004F00,
    0x00003900, 0x00003D00, 0x00004C00, 0x00003F00,
    0x00004800, 0x00005200, 0x00004500, 0x00005300,
    0x00003C00, 0x00005600, 0x00004300, 0x00004200,
    0x00003200, 0x00002F00, 0x00003400, 0x00003600,
    0x00004D00, 0x00004600, 0x00004100, 0x00005100,
    0x00004E00, 0x00004700, 0x00003B00, 0x00004B00,
    0x00004900, 4294050047u, 4294901760u, 0x43BE0000,
    0x43A70000, 0x3ED00000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x43F00000, 0x44200000, 0x42780000, 0x3FABABAC
};
static f32 fzgx_pool_primer_180(void) { return 8.0f; }
static const u32 fzgx_pool_table_184[2] = {
    0x3E000000, 0x3F800000
};
static f32 fzgx_pool_primer_18C(void) { return 0.5f; }
static const u32 fzgx_pool_table_190[7] = {
    0x43570000, 0x40400000, 0x43340000, 0x42B40000,
    0x43700000, 0x42300000, 0x42B3CCCD
};
static f32 fzgx_pool_primer_1AC(f32 x) { x += 40.0f; x += 16384.0f; x += 65536.0f; x += 60.0f; x += 80.0f; return x; }
static const u32 fzgx_pool_table_1C0[14] = {
    0x43E60000, 0x3F2AAAAB, 0x3F1B9B9C, 3225419776u,
    0x00000000, 0x3F1E9E9F, 0x3F018182, 0x43580000,
    0x3E4CCCCD, 0x430C0000, 0x437A0000, 0x43C80000,
    0x44098000, 0x3EEEEEEF
};
static f32 fzgx_pool_primer_1F8(u32 x) { return (f32)x; }
static const u32 fn_3_2B778_fzgx_pool_table_200[88] = {
    0x00000000, 0x41200000, 3231711232u, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 3204448256u, 0x43360B61, 0x41200000,
    0x00000000, 0x41200000, 3231711232u, 0x00000000,
    0x00000000, 0x00000000, 0x40700000, 0x40600000,
    0x3D4CCCCD, 0x00000000, 0x41200000, 3231711232u,
    0x00000000, 0x00000000, 0x00000000, 0x3E800000,
    0x00000000, 0x41200000, 3231711232u, 0x00000000,
    0x00000000, 0x00000000, 0x40612121, 0x410CB4B5,
    0x4128D8D9, 0x439D8000, 0x40000000, 0x3FA66666,
    0x3F19999A, 0x3F20A0A1, 0x3F40C0C1, 0x40666666,
    0x41100000, 0x00000000, 0x41200000, 3231711232u,
    0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000003, 0x00020001,
    0x00000001, 0x00020003, 0x00000000, 0x40A00000,
    3245342720u, 0x00000000, 0x00000000, 0x00000000,
    0x40A6C6C7, 0x00000000, 0x00000000, 3193493721u,
    0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00FFFF00, 0x00FFFF00,
    0x00FF0000, 0x00FF0000, 0x00FF0000, 0x00FF0000,
    4294901760u, 0x43850000, 0x42F00000, 0x4408C000,
    0x432D0000, 0x41B80000, 0x435F0000, 0x43808000
};
static f32 fzgx_pool_primer_360(void) { return 20.0f; }
static const u32 fzgx_pool_table_364[146] = {
    0x41400000, 0x42878000, 0x40200000, 0x3EB33333,
    0x3E19999A, 0x41300000, 0x41800000, 0x00FFFF00,
    0x00FFFF00, 0x00FF0000, 0x00FF0000, 0x438F0000,
    0x43190000, 0x438A8000, 3264086016u, 0x432C0000,
    0x427C0000, 0x40800000, 0x41C00000, 0x40A00000,
    0x00170018, 0x0019001F, 4294967040u, 4294901760u,
    0x3DCCCCCD, 0x42FE0000, 3221225472u, 0x41700000,
    0x3ED55555, 0x19FF1900, 0x19FF1900, 0x19FF1900,
    0x00FFFF00, 0x00FFFF00, 4294901760u, 0x43210000,
    0x438B0000, 0x43380000, 0x423C0000, 0x43450000,
    0x43868000, 0x43350000, 0x43180000, 0x43948000,
    0x42090000, 0x42180000, 0x43460000, 0x438A0000,
    0x00FFFF00, 0x00FFFF00, 0x00FFFF00, 0x00FFFF00,
    0x00006500, 0x00006D00, 0x00008000, 0x00005800,
    0x00006900, 0x00007500, 0x00006400, 0x00007400,
    0x00006300, 0x00006C00, 0x00005A00, 0x00006E00,
    0x00008200, 0x00006B00, 0x00007900, 0x00006800,
    0x00006A00, 0x00005900, 0x00006F00, 0x00005700,
    0x00007200, 0x00007E00, 0x00007300, 0x00007100,
    0x00005B00, 0x00008100, 0x00006200, 0x00007A00,
    0x00005D00, 0x00007C00, 0x00005C00, 0x00006100,
    0x00006000, 0x00005E00, 0x00007F00, 0x00005F00,
    0x00007700, 0x00007000, 0x00007600, 0x00007800,
    0x00007D00, 0x00006700, 0x00007B00, 0x00006600,
    0x00FFFF00, 0x00FFFF00, 0x00FFFF00, 0x3F400000,
    0x42140000, 0x42940000, 0x41D00000, 0x428C0000,
    0x00FFFF00, 0x00FFFF00, 0x00FFFF00, 0x00FFFF00,
    0x43130000, 0x439E8000, 0x42F40000, 0x431C0000,
    0x43980000, 0x44160000, 0x3DCCCCD0, 0x3EAE147A,
    3268149248u, 0x42CC0000, 0x3F666666, 0x3F28F5C3,
    0x42BE0000, 0x42A80000, 0x00230024, 0x00250000,
    4294967040u, 4294901760u, 4294049792u, 0x42E80000,
    0x41F00000, 0x42080000, 0x43430000, 0x43870000,
    0x434A0000, 0x41600000, 0x434C0000, 0x41AC0000,
    0x3FC00000, 0x42400000, 0x42EA0000, 0x43260000,
    0x437F0000, 0x41E80000, 0x19FF1900, 0x19FF1900,
    0x19FF1900, 4294901760u
};
static f32 fzgx_pool_primer_5AC(void) { return 27.0f; }
static const u32 fzgx_pool_table_5B0[63] = {
    0x42800000, 0x43000000, 0x43470000, 0x43560000,
    0x43420000, 0x43790000, 0x431D0000, 0x438D0000,
    0x00000000, 3248488448u, 0x00000000, 0x42980000,
    0x43650000, 0x43958000, 0x3FAAAAAB, 0x428A0000,
    0x42AA0000, 0x439A8000, 0x00000000, 3248488448u,
    0x00000000, 0x439A0000, 0x00020001, 4278190080u,
    4294967040u, 4294967040u, 0x00FF0000, 4294967040u,
    3267624960u, 0x00000000, 0x40568000, 0x00000000,
    0x00000000, 0x42616667, 0x41173333, 0x0000A309,
    0x0000A307, 0x0000A308, 0x0000A31C, 0x0000A318,
    0x0000A31A, 0x0000A31D, 0x0000A319, 0x0000A31B,
    4294050047u, 0x41880000, 0x43030000, 0x433E0000,
    0x42900000, 0x42580000, 0x43270000, 0x43530000,
    0x433E199A, 0x3EF8F8F9, 0x3F1C9C9D, 4294967295u,
    0x44148000, 0x42F80000, 0x43140000, 0x41C80000,
    0x43960000, 0x3A83126F, 0x00000000
};
static const struct fn_3_2B778_Color fzgx_pool_color_6AC = {0, 0, 0, 0};
static const struct fn_3_2B778_Color fzgx_pool_color_6B0 = {255, 208, 0, 0};
static f32 fzgx_pool_primer_6B4(void) { return 136.0f; }
#pragma section code_type ".text"
#pragma force_active reset

struct fn_3_2B778_lbl_801A66A8 {
    u32 unk_0;
};

extern f32 lbl_8006D188(u32);


extern u32 fn_1_50A90(void *, u32, u32, u32, u32);


extern u8 fn_1_B7C00(void);
extern void fn_1_49410(void);
extern void fn_1_4954C(f32);
extern void fn_1_4955C(f32, f32);
extern void fn_1_495B0(u32);
extern void fn_1_495C8(u8);
extern void fn_1_495FC(void);
extern void fn_1_4965C(u8);
extern void fn_1_496FC(f32, f32);
extern void fn_1_50164(f32, f32, f32, f32, void *);

/* Pulsing colour channel: base + base * sin(phase of a 60-frame cycle). */
#define PULSE(base) \
    ((base) + ((base) * lbl_8006D188((s32)(16384.0f + 65536.0f * ((*(struct fn_3_2B778_lbl_801A66A8 *)&lbl_801A66A8).unk_0 % 60) / 60.0f))))

void fn_3_2B778(s32 x, s32 y, s16 z, s16 idx, s32 selected) {
    s16 sel;
    s16 bx;
    s16 by;
    FontDrawPacket pkt;

    bx = x - 90;
    by = y - 112;
    if (fn_1_B7C00() != 0) {
        return;
    }
    pkt = *(FontDrawPacket *)&lbl_1_rodata_26F8;
    pkt.image = 18;
    pkt.x = (s16)x;
    pkt.y = (s16)y;
    pkt.z = z;
    pkt.flags = 10;
    if (selected == 1) {
        pkt.color[0] = PULSE(40.0f);
        pkt.color[1] = PULSE(80.0f);
        pkt.color[2] = PULSE(80.0f);
    } else {
        *(struct fn_3_2B778_Color *)pkt.color = fzgx_pool_color_6AC;
    }
    pkt.alpha = 0.5f;
    pkt.scale_x = 20.0f;
    pkt.scale_y = 27.0f;
    fn_1_4F734(&pkt);

    {
    s16 zz;
    pkt = *(FontDrawPacket *)&lbl_1_rodata_26F8;
    zz = z;
    pkt.image = 0xA109;
    pkt.x = (s16)x;
    pkt.y = (s16)y;
    pkt.z = zz - 1;
    pkt.flags = 10;
    fn_1_50A90(&pkt, 30, 28, 180, 224);

    pkt = *(FontDrawPacket *)&lbl_1_rodata_26F8;
    sel = idx;
    switch (sel) {
    case 0:
        pkt.image = 0x8506;
        break;
    case 1:
        pkt.image = 0x8504;
        break;
    case 2:
        pkt.image = 0x8508;
        break;
    default:
        pkt.image = 0x8506;
        break;
    }
    pkt.x = bx + 90;
    pkt.y = by + 53;
    pkt.z = zz - 3;
    pkt.flags = 10;
    fn_1_4F734(&pkt);

    pkt = *(FontDrawPacket *)&lbl_1_rodata_26F8;
    switch (sel) {
    case 0:
        pkt.image = 0x8507;
        break;
    case 1:
        pkt.image = 0x8505;
        break;
    case 2:
        pkt.image = 0x8509;
        break;
    default:
        pkt.image = 0x8507;
        break;
    }
    pkt.x = bx + 90;
    pkt.y = by + 53;
    pkt.z = zz - 2;
    *(struct fn_3_2B778_Color *)pkt.color = fzgx_pool_color_6B0;
    pkt.flags = 10;
    pkt.alpha = 0.5f;
    fn_1_4F734(&pkt);

    if (lbl_3_bss_F0.unk_A == 5) {
        fn_1_49410();
        fn_1_495FC();
        fn_1_495B0(0x80000000);
        fn_1_4965C(2);
        fn_1_495C8(9);
        fn_1_4955C(0.5f, 0.5f);
        fn_1_496FC(bx + 90, by + 92);
        fn_1_4954C(zz - 2);
        switch (sel) {
        case 0:
            fn_1_4AE0C((const char *)(&lbl_3_data_4648.unk_0)[276 + lbl_3_bss_F0.unk_A]);
            break;
        case 1:
            fn_1_4AE0C((const char *)(&lbl_3_data_4648.unk_0)[282 + lbl_3_bss_F0.unk_A]);
            break;
        case 2:
            fn_1_4AE0C((const char *)(&lbl_3_data_4648.unk_0)[288 + lbl_3_bss_F0.unk_A]);
            break;
        default:
            fn_1_4AE0C((const char *)(&lbl_3_data_4648.unk_0)[276 + lbl_3_bss_F0.unk_A]);
            break;
        }
    }

    pkt = *(FontDrawPacket *)&lbl_1_rodata_26F8;
    switch (sel) {
    case 0:
        pkt.image = 0x8501;
        break;
    case 1:
        pkt.image = 0x8500;
        break;
    case 2:
        pkt.image = 0x8502;
        break;
    default:
        pkt.image = 0x8501;
        break;
    }
    pkt.x = bx + 90;
    pkt.y = by + 154;
    pkt.z = zz - 3;
    pkt.flags = 10;
    fn_1_4F734(&pkt);

    pkt = *(FontDrawPacket *)&lbl_1_rodata_26F8;
    pkt.image = 12;
    pkt.x = bx + 90;
    pkt.y = by + 154;
    pkt.z = zz - 2;
    pkt.flags = 10;
    fn_1_50164(136.0f, 100.0f, 8.0f, 8.0f, &pkt);
    }
}
/* fzgx:end fn_3_2B778 */

/* fzgx:begin fn_3_2BFB4 noprologue */
#include "types.h"
#include "font.h"

struct fn_3_2BFB4_lbl_3_data_3D50 {
    u8 pad_0[0x8F8];
    u8 unk_8F8[0x800];
};
struct fn_3_2BFB4_lbl_3_rodata_768 {
    u8 pad_0[0x22C];
    f32 unk_22C;
    u8 pad_230[0x1E8];
    f32 unk_418;
    u8 pad_41C[0x25C];
    f32 unk_678;
};
struct fn_3_2BFB4_lbl_801A66B4 {
    u32 unk_0;
};

extern int fn_1_4F734(FontDrawPacket *);
extern int sprintf(char *, const char *, ...);
extern struct fn_3_2BFB4_lbl_3_data_3D50 lbl_3_data_3D50;
extern struct fn_3_2BFB4_lbl_3_rodata_768 lbl_3_rodata_768;
extern struct fn_3_2BFB4_lbl_801A66B4 lbl_801A66B4;
extern u32 fn_1_134AD4(void);
extern u32 fn_1_13ABA8(u32);
extern u32 lbl_1_rodata_26F8;
extern u8 fn_1_B7C00(void);
extern void fn_1_133DBC(void *);
extern void fn_1_138120(void *);

#pragma opt_propagation off
void fn_3_2BFB4(void) {
    struct fn_3_2BFB4_lbl_3_data_3D50 *p_lbl_3_data_3D50;
    struct fn_3_2BFB4_lbl_3_rodata_768 *p_lbl_3_rodata_768;
    u8 * v2;
    u8 t5;
    f32 v4;
    f32 v1;
    f32 v0;
    struct { u32 a[66]; } loc_60;
    FontDrawPacket loc_8;
    u32 lab_t3;

    p_lbl_3_data_3D50 = (struct fn_3_2BFB4_lbl_3_data_3D50 *)&lbl_3_data_3D50;
    p_lbl_3_rodata_768 = (struct fn_3_2BFB4_lbl_3_rodata_768 *)&lbl_3_rodata_768;
    fn_1_133DBC((void *)1);
    fn_1_134AD4();
    fn_1_13ABA8(0);
    loc_8 = *(FontDrawPacket *)&lbl_1_rodata_26F8;


    v0 = p_lbl_3_rodata_768->unk_678;
    v1 = p_lbl_3_rodata_768->unk_418;
    v4 = p_lbl_3_rodata_768->unk_22C;
    loc_8.image = (0x10000 - 31485);
    loc_8.x = v0;
    loc_8.y = v1;
    loc_8.z = v4;
    loc_8.flags = 10;
    fn_1_4F734((FontDrawPacket *)&loc_8);
    fn_1_13ABA8(0x28000000);
    if ((s32)lbl_801A66B4.unk_0 == 0) {
    t5 = fn_1_B7C00();
    if ((t5 & 0x1) != 0) {
    v2 = (u8 *)(p_lbl_3_data_3D50);
    v2 = (v2 + 0x8f8);
    v2 = (v2 + ((s16)lbl_801A66B4.unk_0 << 2));
    lab_t3 = *(u32 *)(v2 + 0x4f8);
    sprintf((char *)&loc_60, (const char *)((u8 *)p_lbl_3_data_3D50 + 0xe58), *(u32 *)(v2 + 0x4e0), lab_t3);
    } else {
    if ((((t5) & ((0xFF) & (0x2)))) != 0) {
    v2 = ((u8 *)p_lbl_3_data_3D50 + 0x8f8);
    v2 = (v2 + ((s16)lbl_801A66B4.unk_0 << 2));
    lab_t3 = *(u32 *)(v2 + 0x510);
    sprintf(((char *)&loc_60), (const char *)((u8 *)p_lbl_3_data_3D50 + 0xe58), *(u32 *)(v2 + 0x4e0), lab_t3);
    } else {
    v2 = ((u8 *)p_lbl_3_data_3D50 + 0x8f8);
    v2 = (v2 + ((s16)lbl_801A66B4.unk_0 << 2));
    sprintf((char *)&loc_60, (const char *)((u8 *)p_lbl_3_data_3D50 + 0xe60), *(u32 *)(v2 + 0x4e0));
    }
    }
    } else {
    v2 = ((u8 *)p_lbl_3_data_3D50 + 0x8f8);
    v2 = (u8 *)(v2 + ((s16)lbl_801A66B4.unk_0 << 2));
    sprintf((char *)&loc_60, (const char *)((u8 *)p_lbl_3_data_3D50 + 0xe60), *(u32 *)(v2 + 0x4e0));
    }
    fn_1_138120(&loc_60);
}
#pragma opt_propagation reset
/* fzgx:end fn_3_2BFB4 */

/* fzgx:begin fn_3_2C164 noprologue */
#include "ppc_intrinsics.h"
#include "types.h"
#include "font.h"

struct fn_3_2C164_Copy88 { u32 a[22]; };
struct fn_3_2C164_lbl_3_bss_F0 {
    u8 pad_0[0x4];
    s16 unk_4;
    u8 pad_6[0x4];
    s16 unk_A;
};
struct fn_3_2C164_lbl_3_rodata_768 {
    u8 pad_0[0x22C];
    f32 unk_22C;
    u8 pad_230[0x1E8];
    f32 unk_418;
    u8 pad_41C[0x25C];
    f32 unk_678;
};
struct fn_3_2C164_lbl_3_data_4648 {
    u8 pad_0[0x498];
    u32 unk_498[1];
};

extern int fn_1_4F734(FontDrawPacket *);
extern struct fn_3_2C164_lbl_3_bss_F0 lbl_3_bss_F0;
extern struct fn_3_2C164_lbl_3_data_4648 lbl_3_data_4648;
extern struct fn_3_2C164_lbl_3_rodata_768 lbl_3_rodata_768;
extern u32 fn_1_134AD4(void);
extern u32 fn_1_13ABA8(u32);
extern u32 fn_3_2B778(s16, u32, u32, u32, u32);
extern u32 lbl_1_rodata_26F8;
extern void fn_1_133DBC(void *);
extern void fn_1_138120(void *);

void fn_3_2C164(void) {
    f32 fzgx_live;
    struct fn_3_2C164_lbl_3_bss_F0 *p_lbl_3_bss_F0;
    struct fn_3_2C164_lbl_3_rodata_768 *p_lbl_3_rodata_768;
    s32 v0;
    s32 v1;
    f32 v2;
    f32 v3;
    FontDrawPacket loc_8;
    /* frame */
{
    s32 fzgx_loop_v0_1245;
    fzgx_loop_v0_1245 = 0;
    v1 = 128;
    p_lbl_3_rodata_768 = (struct fn_3_2C164_lbl_3_rodata_768 *)&lbl_3_rodata_768;
    p_lbl_3_bss_F0 = (struct fn_3_2C164_lbl_3_bss_F0 *)&lbl_3_bss_F0;
    while ((s16)fzgx_loop_v0_1245 < 3) {
    fn_3_2B778(v1, 236, 10, fzgx_loop_v0_1245, ((u32)PPC_CNTLZW(((s16)fzgx_loop_v0_1245 - p_lbl_3_bss_F0->unk_4)) >> 5));
    v1 += 192;
    fzgx_loop_v0_1245++;
    }
    v0 = fzgx_loop_v0_1245;
}
    fn_1_133DBC((void *)1);
    fn_1_134AD4();
    fn_1_13ABA8(0x28000000);
    loc_8 = *(FontDrawPacket *)&lbl_1_rodata_26F8;
    v2 = p_lbl_3_rodata_768->unk_678;
    fzgx_live = p_lbl_3_rodata_768->unk_418;
    v3 = fzgx_live;
    loc_8.image = (0x10000 - 31485);
    loc_8.x = v2;
    loc_8.y = v3;
    loc_8.z = p_lbl_3_rodata_768->unk_22C;
    loc_8.flags = 10;
    fn_1_4F734((FontDrawPacket *)&loc_8);
    fn_1_138120((void *)lbl_3_data_4648.unk_498[lbl_3_bss_F0.unk_A]);
}
/* fzgx:end fn_3_2C164 */

/* fzgx:begin fn_3_2C290 noprologue */
#include "types.h"
#include "types.h"
#include "types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/shadowmap.h"
#include "psvec.h"

/* begin game/vec3.h (deltawave784/fzgx, CC0) */
#ifndef GAME_VEC3_H
#define GAME_VEC3_H

// Three-float vector shared by the main_rel type headers (camera, car, font, ghost,
// live_camera each carried an identical private copy); Vec3f likewise (car, screen_effect,
// stcoli). Hand-owned (librarian).


typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct Vec3f {
    f32 x, y, z;
} Vec3f;

#endif  // GAME_VEC3_H

/* end game/vec3.h */
/* begin game/main_rel/shadowmap_types.h (deltawave784/fzgx, CC0) */
#ifndef GAME_MAIN_REL_SHADOWMAP_TYPES_H
#define GAME_MAIN_REL_SHADOWMAP_TYPES_H

// Types (and the externs that name them) of shadowmap.c, hoisted out of its prologue so that
// a block can compile standalone and under the prologue. Hand-owned (librarian).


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

extern fn_1_568F8_Pool lbl_1_rodata_28B0;
extern void fn_1_870BC(fn_1_568F8_Data *, s8, fn_1_568F8_Data *, s32, u8, f32);
extern void C_MTXOrtho(fn_1_568F8_Mtx44 *, f32, f32, f32, f32, f32, f32);
extern void fn_800737E4(fn_1_568F8_Mtx44 *, s32);
extern void fn_800744F8(fn_1_568F8_Color, u32);
extern void fn_800725DC(fn_1_568F8_Color);
extern void fn_80072614(fn_1_568F8_Color);

#endif  // GAME_MAIN_REL_SHADOWMAP_TYPES_H

/* end game/main_rel/shadowmap_types.h */

#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") static void fzgx_pool_prime1(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.699999988079071f;
}
static const unsigned long fzgx_pool_table2[6] = {0xFFFFFF00, 0xFFFF0000, 0xFF000000, 0x0000FF00, 0xFFF200FF, 0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep2(void) { const unsigned long *volatile cp; cp = fzgx_pool_table2; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime3(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.4583333432674408f;
    s = 284.0f;
    s = 329.0f;
    s = 100.0f;
    s = 0.9166666865348816f;
    s = 360.0f;
    s = 0.5416666865348816f;
    s = 441.0f;
    s = 332.0f;
    s = 345.0f;
    s = 358.0f;
    s = 0.48749998211860657f;
    s = 395.0f;
    s = 331.0f;
    s = 359.0f;
    s = 320.0f;
    s = 362.0f;
    s = 200.0f;
    s = 323.0f;
    s = 381.0f;
    s = 13.0f;
    s = 0.007843137718737125f;
    s = 6.0f;
    s = 7.0f;
    s = 0.14901961386203766f;
    s = 0.12941177189350128f;
    s = 132.0f;
    s = 150.0f;
    s = 0.800000011920929f;
    s = 0.30000001192092896f;
}
static const unsigned long fzgx_pool_table4[1] = {0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep4(void) { const unsigned long *volatile cp; cp = fzgx_pool_table4; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime5(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    d = 4503601774854144.0;
}
static const unsigned long fzgx_pool_table6[43] = {0x00004A00, 0x00005400, 0x00003800, 0x00003E00, 0x00003700, 0x00005500, 0x00003000, 0x00003500, 0x00003A00, 0x00004000, 0x00004400, 0x00005000, 0x00003300, 0x00002E00, 0x00003100, 0x00004F00, 0x00003900, 0x00003D00, 0x00004C00, 0x00003F00, 0x00004800, 0x00005200, 0x00004500, 0x00005300, 0x00003C00, 0x00005600, 0x00004300, 0x00004200, 0x00003200, 0x00002F00, 0x00003400, 0x00003600, 0x00004D00, 0x00004600, 0x00004100, 0x00005100, 0x00004E00, 0x00004700, 0x00003B00, 0x00004B00, 0x00004900, 0xFFF200FF, 0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep6(void) { const unsigned long *volatile cp; cp = fzgx_pool_table6; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime7(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 380.0f;
    s = 334.0f;
    s = 0.40625f;
}
static const unsigned long fzgx_pool_table8[6] = {0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep8(void) { const unsigned long *volatile cp; cp = fzgx_pool_table8; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime9(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 480.0f;
    s = 640.0f;
    s = 62.0f;
    s = 1.3411765098571777f;
    s = 8.0f;
    s = 0.125f;
    s = 1.0f;
    s = 0.5f;
    s = 215.0f;
    s = 3.0f;
    s = 180.0f;
    s = 90.0f;
    s = 240.0f;
    s = 44.0f;
    s = 89.9000015258789f;
    s = 40.0f;
    s = 16384.0f;
    s = 65536.0f;
    s = 60.0f;
    s = 80.0f;
    s = 460.0f;
    s = 0.6666666865348816f;
    s = 0.6078431606292725f;
    s = -3.0f;
    s = 0.0f;
    s = 0.6196078658103943f;
    s = 0.5058823823928833f;
    s = 216.0f;
    s = 0.20000000298023224f;
    s = 140.0f;
    s = 250.0f;
    s = 400.0f;
    s = 550.0f;
    s = 0.46666666865348816f;
    d = 4503599627370496.0;
}
static const unsigned long fzgx_pool_table10[9] = {0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep10(void) { const unsigned long *volatile cp; cp = fzgx_pool_table10; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime11(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = -0.5f;
    s = 182.04444885253906f;
    s = 10.0f;
}
static const unsigned long fzgx_pool_table12[6] = {0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep12(void) { const unsigned long *volatile cp; cp = fzgx_pool_table12; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime13(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 3.75f;
    s = 3.5f;
    s = 0.05000000074505806f;
}
static const unsigned long fzgx_pool_table14[6] = {0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep14(void) { const unsigned long *volatile cp; cp = fzgx_pool_table14; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime15(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.25f;
}
static const unsigned long fzgx_pool_table16[6] = {0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep16(void) { const unsigned long *volatile cp; cp = fzgx_pool_table16; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime17(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 3.5176470279693604f;
    s = 8.79411792755127f;
    s = 10.55294132232666f;
    s = 315.0f;
    s = 2.0f;
    s = 1.2999999523162842f;
    s = 0.6000000238418579f;
    s = 0.6274510025978088f;
    s = 0.7529411911964417f;
    s = 3.5999999046325684f;
    s = 9.0f;
}
static const unsigned long fzgx_pool_table18[2] = {0x00000000, 0x41200000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep18(void) { const unsigned long *volatile cp; cp = fzgx_pool_table18; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime19(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = -5.0f;
}
static const unsigned long fzgx_pool_table20[16] = {0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000003, 0x00020001, 0x00000001, 0x00020003, 0x00000000, 0x40A00000, 0xC1700000, 0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep20(void) { const unsigned long *volatile cp; cp = fzgx_pool_table20; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime21(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 5.211764812469482f;
}
static const unsigned long fzgx_pool_table22[2] = {0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep22(void) { const unsigned long *volatile cp; cp = fzgx_pool_table22; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime23(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = -0.21176470816135406f;
}
static const unsigned long fzgx_pool_table24[13] = {0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00FFFF00, 0x00FFFF00, 0x00FF0000, 0x00FF0000, 0x00FF0000, 0x00FF0000, 0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep24(void) { const unsigned long *volatile cp; cp = fzgx_pool_table24; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime25(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 266.0f;
    s = 120.0f;
    s = 547.0f;
    s = 173.0f;
    s = 23.0f;
    s = 223.0f;
    s = 257.0f;
    s = 20.0f;
    s = 12.0f;
    s = 67.75f;
    s = 2.5f;
    s = 0.3499999940395355f;
    s = 0.15000000596046448f;
    s = 11.0f;
    s = 16.0f;
}
static const unsigned long fzgx_pool_table26[4] = {0x00FFFF00, 0x00FFFF00, 0x00FF0000, 0x00FF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep26(void) { const unsigned long *volatile cp; cp = fzgx_pool_table26; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime27(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 286.0f;
    s = 153.0f;
    s = 277.0f;
    s = -71.0f;
    s = 172.0f;
    s = 63.0f;
    s = 4.0f;
    s = 24.0f;
    s = 5.0f;
}
static const unsigned long fzgx_pool_table28[4] = {0x00170018, 0x0019001F, 0xFFFFFF00, 0xFFFF0000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep28(void) { const unsigned long *volatile cp; cp = fzgx_pool_table28; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime29(void) {
    volatile float s; volatile double d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.10000000149011612f;
    s = 127.0f;
    s = -2.0f;
    s = 15.0f;
    s = 0.4166666567325592f;
}
#pragma section code_type ".text"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} fn_3_2C290_Vec;

typedef struct {
    u32 unk_0[3];
    f32 x;
    f32 y;
    f32 z;
    u32 unk_18[7];
} fn_3_2C290_Light;

typedef struct {
    u8 pad_0[0x34];
    s16 unk_34;
    u8 pad_36[2];
    fn_3_2C290_Vec unk_38;
    fn_3_2C290_Vec unk_44;
} fn_3_2C290_State;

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

typedef struct {
    u8 pad_0[0x60];
    u8 unk_60[0xC];
    f32 unk_6C;
} fn_3_2C290_Fx;

typedef struct {
    u8 pad_0[0x390];
    u32 flags;
    u8 pad_394[0xC];
    u32 unk_3A0;
} fn_3_2C290_Racer;

typedef struct {
    fn_3_2C290_Racer *racer;
} fn_3_2C290_Arg;

typedef struct {
    f32 m[3][4];
} fn_3_2C290_Mtx;

extern fn_3_2C290_Light lbl_1_data_1E5C0;
extern fn_3_2C290_Bss38460 lbl_1_bss_38460;
extern u32 lbl_801A66A0;
extern fn_3_2C290_Fx *lbl_801A6D00;

extern void fn_8006F038(fn_3_2C290_Vec *, fn_3_2C290_Vec *, s16);
extern void lbl_8006DCDC(void);
extern void fn_1_F7870(fn_3_2C290_Light *);
extern f32 lbl_8006D188(s16);
extern void lbl_8006DCA4(void);
extern void lbl_8006E0A4(fn_3_2C290_Vec *);
extern void mathutil_mtxA_rotate_y(s16);
extern void fn_80077B04(f32);
extern u32 fn_1_56018(s32);
extern void lbl_8006D784(void *);
extern void fn_1_560F0(s32, void *);
extern void fn_80072558(void);
extern void fn_1_55210(fn_3_2C290_Model *);
extern void lbl_8006DB74(fn_3_2C290_Mtx *);
extern void fn_1_14E2DC(u32, u32, f32);
extern void lbl_8006DBAC(fn_3_2C290_Mtx *);
extern void fn_1_FCFA4(void *);
extern void fn_1_870BC(fn_1_568F8_Data *, s8, fn_1_568F8_Data *, s32, u8, f32);

#pragma opt_propagation off
extern const f32 lbl_3_rodata_A68;
static inline void fn_3_2C290_place(fn_3_2C290_Vec *pos) {
    f32 angle;
    s32 deg;

    deg = 0;
    pos->y = 0.0f;
    angle = 182.04445f * (s16)(deg % 360);
    {
        f32 radius;
        f32 sine = lbl_8006D188(angle);
        radius = 5.2117648f;
        radius = -radius;
        pos->x = radius * sine;
        pos->z = radius * lbl_8006D188((s32)angle + 0x4000);
    }
    lbl_8006DCA4();
    pos->y -= 0.5f;
    lbl_8006E0A4(pos);
}



/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */
u32 fzgx_obj_lbl_3_bss_A2460[2];
u32 fzgx_obj_lbl_3_bss_A2468[9];
u32 fzgx_obj_lbl_3_bss_A248C[2];
s16 lbl_3_bss_A248C__fzgx_offset_8;
u16 lbl_3_bss_A248C__fzgx_offset_A;
fn_3_2C290_Vec lbl_3_bss_A248C__fzgx_offset_C;
fn_3_2C290_Vec lbl_3_bss_A248C__fzgx_offset_18;
u32 lbl_3_bss_A248C__fzgx_offset_24;
u16 lbl_3_bss_A248C__fzgx_offset_28;

#pragma section code_type ".fzgxpool"
static void fzgx_bss_layout(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
    s = *(u8 *)&fzgx_obj_lbl_3_bss_A2460;
    s = *(u8 *)&fzgx_obj_lbl_3_bss_A2468;
    s = *(u8 *)&fzgx_obj_lbl_3_bss_A248C;
    s = *(u8 *)&lbl_3_bss_A248C__fzgx_offset_8;
    s = *(u8 *)&lbl_3_bss_A248C__fzgx_offset_A;
    s = *(u8 *)&lbl_3_bss_A248C__fzgx_offset_C;
    s = *(u8 *)&lbl_3_bss_A248C__fzgx_offset_18;
    s = *(u8 *)&lbl_3_bss_A248C__fzgx_offset_24;
    s = *(u8 *)&lbl_3_bss_A248C__fzgx_offset_28;
}
#pragma section code_type ".text"

void fn_3_2C290(fn_3_2C290_Arg *arg0) {
    fn_3_2C290_Mtx mtx;
    fn_3_2C290_Entry *entry;
    fn_3_2C290_Model *model;
    s16 i;
    fn_3_2C290_Vec pos;
    f32 angle;
    f32 factor;
    f32 sourceX;
    f32 a;
    f32 b;
    s32 fade;
    fn_3_2C290_Racer *racer;

    racer = arg0->racer;
    fn_8006F038(&lbl_3_bss_A248C__fzgx_offset_C, &lbl_3_bss_A248C__fzgx_offset_18, 0);
    lbl_8006DCDC();

{
    fn_3_2C290_Light light;
    /* rotate the light direction by 45 degrees */
    light = lbl_1_data_1E5C0;
    {
        factor = 0.7f;
        sourceX = lbl_1_data_1E5C0.x;
        a = sourceX * factor;
        b = lbl_1_data_1E5C0.y * factor;
    }
    light.x = a - b;
    light.y = a + b;
    light.z = lbl_1_data_1E5C0.z;
    fn_1_F7870(&light);
}

    fn_3_2C290_place(&pos);
    mathutil_mtxA_rotate_y(182.04445f * (360 - lbl_801A66A0 % 360));

    fade = -lbl_3_bss_A248C__fzgx_offset_8;
    fade = (fade < 0) ? 0 : ((fade > 15) ? 15 : fade);
    fn_80077B04(1.0f - fade / 15.0f);

    if (lbl_3_bss_A248C__fzgx_offset_8 >= -1) {
        model = *lbl_1_bss_38460.holder->model;
        entry = model->entries;
        for (i = 0; i < model->count; i++, entry++) {
            if (entry->flags & 0x20000) {
                fn_1_56018(1);
                lbl_8006D784(lbl_801A6D00->unk_60);
                lbl_801A6D00->unk_6C = 1.0f - lbl_8006D188((s32)(182.04445f * (lbl_801A66A0 % 180)) + 0x4000);
                fn_1_560F0(0, lbl_801A6D00->unk_60);
            }
        }
        fn_80072558();
        fn_1_55210(model);
    }

    fn_80077B04(1.0f);
    lbl_8006DCA4();
    lbl_8006E0A4(&pos);
    if (racer->flags & 0x04000000) {
        mathutil_mtxA_rotate_y(182.04445f * (lbl_801A66A0 % 360));
        lbl_8006DB74(&mtx);
        fn_1_14E2DC(racer->unk_3A0, 0, 1.0f);
        lbl_8006DBAC(&mtx);
        fn_1_FCFA4(arg0);
    } else {
        mathutil_mtxA_rotate_y(182.04445f * (lbl_801A66A0 % 360));
        fn_1_870BC((fn_1_568F8_Data *)racer, 0, (fn_1_568F8_Data *)racer, 0, 4, 1.0f);
        fn_1_FCFA4(arg0);
    }
}
#pragma opt_dead_assignments reset
/* fzgx:end fn_3_2C290 */

/* fzgx:begin fn_3_2C73C noprologue */
#include "types.h"
#include "rel/customize/globals.h"
#include "rel/customize/toolkit.h"


extern u32 lbl_801A6410;
extern void fn_1_46B4(u32, u32, u8 *, int);
extern const f32 lbl_3_rodata_740;
extern void fn_3_1ABD8(void *arg0, s16 x1, s16 y1, s16 x2, s16 y2, u32 *value);
extern void fn_3_1B130(void *, s16, s16, u32 *);
extern void fn_3_149AC(void);
extern void fn_3_1BA20(void *target, s16 x, s16 y, s16 z, s16 w, s32 *value);
extern void fn_3_1BF08(void *, s16, s16, s16, s16, u32 *);
extern u8 lbl_3_bss_A2458[8];
extern void fn_3_BD98(void);
extern void fn_3_BEF0(void);
extern void fn_3_BE88(void);
extern void fn_3_156A8(void);
extern void fn_80074188(s16, s16, s16, s16);
extern void fn_1_5233C(void *, void *);
extern struct fn_3_1A1D8_lbl_1_bss_9F8 lbl_1_bss_9F8;


#define CLAMP(v, lo, hi) ((v) < (lo) ? (lo) : ((v) > (hi) ? (hi) : (v)))

typedef struct { f32 x, y, z; } fn_3_2C73C_Vec;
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

typedef struct {
    s16 x, y, z;
} fn_3_2C73C_Src;

struct fn_3_2C73C_State {
    u8 pad_0[0x34];
    s16 unk_34;
    u8 pad_36[0x2];
    fn_3_2C73C_Vec pos;     /* 0x38 */
    fn_3_2C73C_Word3 init;  /* 0x44 */
    fn_3_2C73C_Src src; /* 0x50 */
};




typedef struct {
    u8 pad_0[0x390];
    u32 flags;
} fn_3_2C73C_Obj;

#pragma force_active on
Obj_3_bss_A2460 lbl_3_bss_A2460;
static u8 fzgx_bss_gap_8[0x2C];
s16 lbl_3_bss_A2494;
fn_3_2C73C_Vec lbl_3_bss_A2498;
fn_3_2C73C_Word3 lbl_3_bss_A24A4;
fn_3_2C73C_Src lbl_3_bss_A24B0;
static const u32 fzgx_pool_table_0[98] = {
    0x3F333333, 0xFFFFFF00, 0xFFFF0000, 0xFF000000, 0x0000FF00, 0xFFF200FF, 0xFFFF0000, 0x3EEAAAAB,
    0x438E0000, 0x43A48000, 0x42C80000, 0x3F6AAAAB, 0x43B40000, 0x3F0AAAAB, 0x43DC8000, 0x43A60000,
    0x43AC8000, 0x43B30000, 0x3EF99999, 0x43C58000, 0x43A58000, 0x43B38000, 0x43A00000, 0x43B50000,
    0x43480000, 0x43A18000, 0x43BE8000, 0x41500000, 0x3C008081, 0x40C00000, 0x40E00000, 0x3E189899,
    0x3E048485, 0x43040000, 0x43160000, 0x3F4CCCCD, 0x3E99999A, 0x00000000, 0x43300000, 0x80000000,
    0x00004A00, 0x00005400, 0x00003800, 0x00003E00, 0x00003700, 0x00005500, 0x00003000, 0x00003500,
    0x00003A00, 0x00004000, 0x00004400, 0x00005000, 0x00003300, 0x00002E00, 0x00003100, 0x00004F00,
    0x00003900, 0x00003D00, 0x00004C00, 0x00003F00, 0x00004800, 0x00005200, 0x00004500, 0x00005300,
    0x00003C00, 0x00005600, 0x00004300, 0x00004200, 0x00003200, 0x00002F00, 0x00003400, 0x00003600,
    0x00004D00, 0x00004600, 0x00004100, 0x00005100, 0x00004E00, 0x00004700, 0x00003B00, 0x00004B00,
    0x00004900, 0xFFF200FF, 0xFFFF0000, 0x43BE0000, 0x43A70000, 0x3ED00000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x43F00000, 0x44200000, 0x42780000, 0x3FABABAC,
    0x41000000, 0x3E000000,
};
#pragma section code_type ".fzgxpool"
static void fzgx_pool_prime_188(volatile f32 *p) { *p = 1.0f; }  /* fzgx-allow: S2 volatile keeps the verified access order */
#pragma section code_type ".text"
static const u32 fzgx_pool_table_18c[17] = {
    0x3F000000, 0x43570000, 0x40400000, 0x43340000, 0x42B40000, 0x43700000, 0x42300000, 0x42B3CCCD,
    0x42200000, 0x46800000, 0x47800000, 0x42700000, 0x42A00000, 0x43E60000, 0x3F2AAAAB, 0x3F1B9B9C,
    0xC0400000,  /* fzgx-allow: A1 retail pool bytes */
};
#pragma section code_type ".fzgxpool"
static void fzgx_pool_prime_1d0(volatile f32 *p) { *p = 0.0f; }  /* fzgx-allow: S2 volatile keeps the verified access order */
#pragma section code_type ".text"
static const u32 fzgx_pool_table_1d4[22] = {
    0x3F1E9E9F, 0x3F018182, 0x43580000, 0x3E4CCCCD, 0x430C0000, 0x437A0000, 0x43C80000, 0x44098000,
    0x3EEEEEEF, 0x43300000, 0x00000000, 0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000,  /* fzgx-allow: A1 retail pool bytes */
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0xBF000000, 0x43360B61,
};
#pragma section code_type ".fzgxpool"
static void fzgx_pool_prime_22c(volatile f32 *p) { *p = 10.0f; }  /* fzgx-allow: S2 volatile keeps the verified access order */
#pragma section code_type ".text"
static const u32 fzgx_pool_table_230[210] = {
    0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000, 0x40700000, 0x40600000,  /* fzgx-allow: A1 retail pool bytes */
    0x3D4CCCCD, 0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000, 0x3E800000,  /* fzgx-allow: A1 retail pool bytes */
    0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000, 0x40612121, 0x410CB4B5,  /* fzgx-allow: A1 retail pool bytes */
    0x4128D8D9, 0x439D8000, 0x40000000, 0x3FA66666, 0x3F19999A, 0x3F20A0A1, 0x3F40C0C1, 0x40666666,
    0x41100000, 0x00000000, 0x41200000, 0xC0A00000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,  /* fzgx-allow: A1 retail pool bytes */
    0x00000000, 0x00000000, 0x00000003, 0x00020001, 0x00000001, 0x00020003, 0x00000000, 0x40A00000,
    0xC1700000, 0x00000000, 0x00000000, 0x00000000, 0x40A6C6C7, 0x00000000, 0x00000000, 0xBE58D8D9,  /* fzgx-allow: A1 retail pool bytes */
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00FFFF00, 0x00FFFF00,
    0x00FF0000, 0x00FF0000, 0x00FF0000, 0x00FF0000, 0xFFFF0000, 0x43850000, 0x42F00000, 0x4408C000,
    0x432D0000, 0x41B80000, 0x435F0000, 0x43808000, 0x41A00000, 0x41400000, 0x42878000, 0x40200000,
    0x3EB33333, 0x3E19999A, 0x41300000, 0x41800000, 0x00FFFF00, 0x00FFFF00, 0x00FF0000, 0x00FF0000,
    0x438F0000, 0x43190000, 0x438A8000, 0xC28E0000, 0x432C0000, 0x427C0000, 0x40800000, 0x41C00000,
    0x40A00000, 0x00170018, 0x0019001F, 0xFFFFFF00, 0xFFFF0000, 0x3DCCCCCD, 0x42FE0000, 0xC0000000,  /* fzgx-allow: A1 retail pool bytes */
    0x41700000, 0x3ED55555, 0x19FF1900, 0x19FF1900, 0x19FF1900, 0x00FFFF00, 0x00FFFF00, 0xFFFF0000,
    0x43210000, 0x438B0000, 0x43380000, 0x423C0000, 0x43450000, 0x43868000, 0x43350000, 0x43180000,
    0x43948000, 0x42090000, 0x42180000, 0x43460000, 0x438A0000, 0x00FFFF00, 0x00FFFF00, 0x00FFFF00,
    0x00FFFF00, 0x00006500, 0x00006D00, 0x00008000, 0x00005800, 0x00006900, 0x00007500, 0x00006400,
    0x00007400, 0x00006300, 0x00006C00, 0x00005A00, 0x00006E00, 0x00008200, 0x00006B00, 0x00007900,
    0x00006800, 0x00006A00, 0x00005900, 0x00006F00, 0x00005700, 0x00007200, 0x00007E00, 0x00007300,
    0x00007100, 0x00005B00, 0x00008100, 0x00006200, 0x00007A00, 0x00005D00, 0x00007C00, 0x00005C00,
    0x00006100, 0x00006000, 0x00005E00, 0x00007F00, 0x00005F00, 0x00007700, 0x00007000, 0x00007600,
    0x00007800, 0x00007D00, 0x00006700, 0x00007B00, 0x00006600, 0x00FFFF00, 0x00FFFF00, 0x00FFFF00,
    0x3F400000, 0x42140000, 0x42940000, 0x41D00000, 0x428C0000, 0x00FFFF00, 0x00FFFF00, 0x00FFFF00,
    0x00FFFF00, 0x43130000, 0x439E8000, 0x42F40000, 0x431C0000, 0x43980000, 0x44160000, 0x3DCCCCD0,
    0x3EAE147A, 0xC2CC0000, 0x42CC0000, 0x3F666666, 0x3F28F5C3, 0x42BE0000, 0x42A80000, 0x00230024,
    0x00250000, 0xFFFFFF00, 0xFFFF0000, 0xFFF20000, 0x42E80000, 0x41F00000, 0x42080000, 0x43430000,
    0x43870000, 0x434A0000,
};
#pragma section code_type ".fzgxpool"
static void fzgx_pool_prime_578(volatile f32 *p) { *p = 14.0f; }  /* fzgx-allow: S2 volatile keeps the verified access order */
#pragma section code_type ".text"
static const u32 fzgx_pool_table_57c[79] = {
    0x434C0000, 0x41AC0000, 0x3FC00000, 0x42400000, 0x42EA0000, 0x43260000, 0x437F0000, 0x41E80000,
    0x19FF1900, 0x19FF1900, 0x19FF1900, 0xFFFF0000, 0x41D80000, 0x42800000, 0x43000000, 0x43470000,
    0x43560000, 0x43420000, 0x43790000, 0x431D0000, 0x438D0000, 0x00000000, 0xC1A00000, 0x00000000,
    0x42980000, 0x43650000, 0x43958000, 0x3FAAAAAB, 0x428A0000, 0x42AA0000, 0x439A8000, 0x00000000,
    0xC1A00000, 0x00000000, 0x439A0000, 0x00020001, 0xFF000000, 0xFFFFFF00, 0xFFFFFF00, 0x00FF0000,
    0xFFFFFF00, 0xC2C40000, 0x00000000, 0x40568000, 0x00000000, 0x00000000, 0x42616667, 0x41173333,
    0x0000A309, 0x0000A307, 0x0000A308, 0x0000A31C, 0x0000A318, 0x0000A31A, 0x0000A31D, 0x0000A319,
    0x0000A31B, 0xFFF200FF, 0x41880000, 0x43030000, 0x433E0000, 0x42900000, 0x42580000, 0x43270000,
    0x43530000, 0x433E199A, 0x3EF8F8F9, 0x3F1C9C9D, 0xFFFFFFFF, 0x44148000, 0x42F80000, 0x43140000,
    0x41C80000, 0x43960000, 0x3A83126F, 0x00000000, 0x00000000, 0xFFD00000, 0x43080000,
};
static const fn_3_2C73C_Word3 fn_3_2C73C_init = {0, 0, 0};
#pragma section code_type ".fzgxpool"
static void fzgx_pool_prime_6c4(volatile f32 *p) { *p = -99.0f; }  /* fzgx-allow: S2 volatile keeps the verified access order */
#pragma section code_type ".text"
#pragma section code_type ".fzgxpool"
static void fzgx_pool_prime_6c8(volatile f32 *p) { *p = 4.30000019f; }  /* fzgx-allow: S2 volatile keeps the verified access order */
#pragma section code_type ".text"
#pragma force_active reset

#pragma force_active on
Obj_3_bss_A2460 lbl_3_bss_A2460;
static u8 fzgx_bss_gap_8[0x2C];
s16 lbl_3_bss_A2494;
fn_3_2C73C_Vec lbl_3_bss_A2498;
fn_3_2C73C_Word3 lbl_3_bss_A24A4;
fn_3_2C73C_Src lbl_3_bss_A24B0;
#pragma section code_type ".fzgxpool"
static void fzgx_bss_prime(void) {
    lbl_3_bss_A2460.unk_0 = 0;
    fzgx_bss_gap_8[0] = 0;
    lbl_3_bss_A2494 = 0;
    lbl_3_bss_A2498.x = 0.0f;
    lbl_3_bss_A24A4.a = 0;
    lbl_3_bss_A24B0.x = 0;
}
#pragma section code_type ".text"
#pragma force_active reset
extern u32 fn_3_2C290(void *);
extern void fn_1_151BDC(u32);
extern void fn_1_8D1EC(void *, u32 (*)(void *), void *);

static inline void fn_3_2C73C_set(fn_3_2C73C_Vec *out, f32 z, f32 y, f32 x) {
    out->x = x;
    out->y = y;
    out->z = z;
}

extern const struct fn_3_2C73C_Pool lbl_3_rodata_768;

static inline void fn_3_2C73C_lerp(fn_3_2C73C_Vec *a, fn_3_2C73C_Vec *b,
    fn_3_2C73C_Src * __restrict src, f32 inv, f32 ratio) {
    f32 x, y, z;
    x = a->x * inv + b->x * ratio;
    y = a->y * inv + b->y * ratio;
    z = a->z * inv + b->z * ratio;
    lbl_3_bss_A24B0 = *src;
    fn_3_2C73C_set(&lbl_3_bss_A2498, z, y, x);
}

#pragma opt_lifetimes off
#pragma opt_propagation off
void fn_3_2C73C(u32 arg0, fn_3_2C73C_Obj **ctx, fn_3_2C73C_Vec *a, fn_3_2C73C_Vec *b,
                fn_3_2C73C_Src * __restrict src, f32 value, f32 max) {
    const struct fn_3_2C73C_Pool *pool;
    fn_3_2C73C_Obj *obj;
    f32 base_y;
    f32 scale_y;
    f32 t;
    f32 ratio;
    f32 inv;
    f32 clamped_y;

    pool = &lbl_3_rodata_768;
    obj = *ctx;

    t = pool->zero;
    t = CLAMP(value, t, max);
    ratio = t / max;
    inv = pool->one - ratio;
    fn_3_2C73C_lerp(a, b, src, inv, ratio);
    lbl_3_bss_A24A4 = pool->init;
    lbl_3_bss_A2494 = t;
    lbl_3_bss_241E0.unk_38 = 0;
    lbl_3_bss_241E0.unk_58 = 0;

    {
        f32 scale = pool->fourteen;
        value = pool->zero;
        value = CLAMP(t, value, pool->ten);
        value = scale * value;
        lbl_3_bss_241E0.unk_0 = value;
    }
    base_y = pool->base_y;
    scale_y = pool->scale_y;
    clamped_y = CLAMP(t, pool->zero, max);
    lbl_3_bss_241E0.unk_4 = base_y + scale_y * clamped_y;

    if (obj->flags & 0x04000000) {
        fn_1_151BDC(arg0);
    }
    fn_1_8D1EC(&lbl_3_bss_241E0, fn_3_2C290, ctx);
}
/* fzgx:end fn_3_2C73C */
