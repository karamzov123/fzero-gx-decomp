#include "msl/math.h"
#include "types.h"
#include "version.h"
#include "dolphin/types.h"
#include "rel/main_rel/globals.h"
#include "game/pad.h"
#include "rel/main_rel/phys.h"
#include "font.h"
#include "psvec.h"
#include "rel/main_rel/ghost_state.h"
#include "rel/main_rel/car_name.h"
#include "ppc_intrinsics.h"
#include "rel/main_rel/ghost_bss.h"

typedef struct {
    u32 unk_0;  // 3 loads, 2 stores
    u32 unk_4;  // 4 loads, 3 stores
    u32 unk_8;  // 4 loads, 3 stores
    u32 unk_C;  // 4 loads, 3 stores
    u8 pad_10[0x8];
} Obj_1_bss_7E9E8;
typedef struct {
    u32 unk_0;  // 0 loads, 1 stores
    u8 unk_4;  // 0 loads, 1 stores
    u8 pad_5[0xF];
    u8 unk_14;  // 1 loads, 0 stores
    u8 pad_15[0x33];
} Obj_1_bss_7ECB4;
typedef struct {
    u32 unk_0;  // 1 loads, 2 stores
    u8 pad_4[0x58];
} Obj_1_bss_7ECFC;
typedef struct {
    u32 unk_0;  // 13 loads, 13 stores
    u32 unk_4;  // 13 loads, 13 stores
    u32 unk_8;  // 13 loads, 13 stores
    u32 unk_C;  // 13 loads, 13 stores
    u32 unk_10;  // 13 loads, 13 stores
    u32 unk_14;  // 13 loads, 13 stores
    u32 unk_18;  // 13 loads, 13 stores
    u32 unk_1C;  // 13 loads, 13 stores
    u32 unk_20;  // 13 loads, 13 stores
    void *unk_24;  // 15 loads, 14 stores
    u32 unk_28;  // 19 loads, 14 stores
    void *unk_2C;  // 18 loads, 15 stores
} Obj_1_bss_77380;
extern Obj_1_bss_77380 lbl_1_bss_77380[256];

typedef float f32;
typedef unsigned char u8;
typedef signed short s16;
typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;
typedef struct {
    u32 field_0;
    s16 field_4;
    s16 field_6;
    u8 _pad8[0x74];
    Vec3 field_7c;
    u8 _pad88[0x64];
    u8 _pad_ec[0x60];
    u8 field_14c[0xb4];
    f32 field_200;
    u8 _pad204[0x20];
    f32 field_224;
    u8 _pad228[0x24d];
    u8 field_475;
} FnObject;
typedef unsigned short u16;
typedef struct GhostHeader {
    u8 unk_0;
    u8 pad_1[0x17];
    u16 unk_18;
    u8 pad_1A[0xA];
    u8 unk_24;
    u8 unk_25;
    u16 unk_26;
} GhostHeader;
typedef struct GhostRec {
    u8 unk_0;
    u8 unk_1;
    u8 unk_2;
    u8 unk_3;
    s16 unk_4;
    u16 unk_6;
    u32 unk_8[2];
} GhostRec;
typedef void (*Cb)(void *, ...);
typedef struct {
    u32 unk_0;
    u8 unk_4;
    u8 pad_5[0xF];
    u8 unk_14;
    u8 pad_15[0x33];
} fn_1_EF4F8_Obj_1_bss_7ECB4;
typedef struct {
u8 pad0[0x324];
s32 handle;
} GhostObject;
typedef struct {
    u8 pad_0[0x1E0];
    u8 unk_1E0;
    u8 unk_1E1;
    u16 unk_1E2;
} Rec3F0;
typedef struct {
u8 pad0[0x1e0];
u8 min;
u8 sec;
u16 ms;
} GhostPlayer;
typedef struct {
    s16 unk_0[3];
    u8 pad_6[0x2];
    u32 unk_8;
    u8 pad_C[0x4];
} Source;
typedef struct {
    u16 index;    /* 0x0 */
    s16 id;       /* 0x2 */
    u32 kind;     /* 0x4 */
    u8 pad[0x18];
} fn_1_F0168_GhostEntry;
typedef struct Sig_fn_1_8D168_Fn1_8D168State {
    u8 pad[0x60];
    u32 field_60;
} Sig_fn_1_8D168_Fn1_8D168State;
typedef struct LocalStruct {
    u32 unk_0;
    f32 unk_4;
    f32 unk_8;
    f32 unk_C;
    f32 unk_10;
    f32 unk_14;
    u8 pad_18[0x14];
    f32 unk_2C;
    u32 unk_30;
    u32 unk_34;
    u32 unk_38;
    u8 pad_3C[0x1C];
} LocalStruct;
typedef struct {
    u8 unk0[0x100];
    s32 value;
} E573CObj;
typedef struct {
    u8 pad_0[0x8];
    f32 unk_8;
    f32 unk_C;
} Camera;
typedef struct {
    u8 unk_00[0x328];
    s8 unk_328;
    u8 unk_329[0x0B];
    void ***unk_334;
} fn_1_F23E8_GhostEntry;
typedef struct { f32 x, y, z; } V3;
typedef struct fn_1_EEB44_Vec3 {
f32 x;
f32 y;
f32 z;
} fn_1_EEB44_Vec3;
typedef struct { f32 x, y, z; } GVec;
typedef struct { u8 r, g, b, a; } GColor;
typedef struct Sig_fn_1_87610_Fn187610Object {
 u8 pad_000[0x328]; s8 field_328; u8 pad_329[7]; void *field_330; u8 pad_334[0x86]; s16 field_3BA;
} Sig_fn_1_87610_Fn187610Object;
typedef struct Sig_fn_1_87610_Fn187610Data {
 u8 pad_000[2]; s8 field_002; u8 pad_003[0x205]; u8 field_208[0x120];
} Sig_fn_1_87610_Fn187610Data;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} GhostVec;
typedef struct {
    u16 r;        /* 0x0 */
    u16 g;        /* 0x2 */
    u16 b;        /* 0x4 */
    u16 pad;
    u32 flags;    /* 0x8 */
    u32 pad2;
} GhostDisplayState;
typedef struct GhostVec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} GhostVec4;
typedef struct {
    f32 x, y, z, w;
} GhostQuat;
typedef struct { f32 x, y, z, w; } Quat;
typedef void (*ARQCallback)(u32 pointerToARQRequest);
typedef struct ARQRequest {
    struct ARQRequest *next;
    u32 owner;
    u32 type;
    u32 priority;
    u32 source;
    u32 dest;
    u32 length;
    ARQCallback callback;
} ARQRequest;
typedef struct GCar Obj440;
typedef struct Obj1838 {
    s16 unk_0;
    s16 unk_2;
    u32 unk_4;
    u8 unk_8[0x98]; /* Unknown record bytes: retail symbols 0x7C9B8 as one 0xA0 object, and no function of the TU names an address past its first word. */
} Obj1838;
typedef struct Ghost7C970 {
    u8 unk_0[5][3];
    u8 unk_F;
} Ghost7C970;
typedef struct {
    u8 pad_0[0x8];
    f32 unk_8;  // 1 loads, 0 stores
} fn_1_EB0D8_Obj_1_data_3E184;
typedef struct {
    u32 unk_0;  // 2 loads, 2 stores
    u8 pad_4[0x6D];
} fn_1_EB0D8_Obj_1_bss_7C85C;
struct fn_1_E35F0_lbl_801A6410 {
    u32 unk_0;
};
struct fn_1_E7E00_lbl_801A6410 {
    u32 unk_0;
};
typedef struct Obj_1A8 {
    u8 pad_0[0xA];
    s16 unk_A;
    u8 pad_C[2];
    s16 unk_E;
    u8 pad_10[0x128];
    u64 unk_138;
    u8 pad_140[0x1A8 - 0x140];
} Obj_1A8;
typedef s32 GV_EB330_fzgx_obj_lbl_1_bss_7B1A4;
typedef struct {
	u32 unk_0[9];
	u8 unk_24;
	u8 unk_25;
	u16 unk_26;
} Entry_28;
typedef Entry_28 GV_EB4BC_fzgx_obj_lbl_1_bss_7B1AC[127];
typedef void* GV_EB4BC_fzgx_obj_lbl_1_bss_7C584[127];
typedef struct {
    u8 pad_0[0x1];
    u8 unk_1;
    u8 pad_2[0x26];
} fn_1_EB85C_GhostEntry;
typedef struct { u8 r, g, b, a; } PanelColor;
typedef union {
    FontDrawPacket packet;
    f32 floats[22];
    u32 words[22];
    s16 shorts[44];
    PanelColor colors[22];
} DrawPacket;
typedef struct {
    u8 car;
    u8 course;
    u8 rest[38];
} GhostRow;
typedef s32 GV_EB8F4_fzgx_obj_lbl_1_bss_7B1A4;
typedef struct {
    u8 kind;          /* 0x00 */
    u8 pad_1[0x3];
    u8 b4;            /* 0x04 */
    u8 b5;            /* 0x05 */
    u8 b6;            /* 0x06 */
    u8 b7;            /* 0x07 */
    u32 w8[4];        /* 0x08 */
    u16 count;        /* 0x18 */
    u16 pad_1A;
    u32 w1C[3];       /* 0x1C */
} GhostRecord;
typedef s32 GV_EC910_lbl_1_bss_7B1A4__fzgx_offset_0;
typedef GhostRecord GV_EC910_lbl_1_bss_7B1AC__fzgx_offset_0[127];
typedef void * GV_EC910_lbl_1_bss_7C584__fzgx_offset_0[127];
typedef void * GV_EC910_lbl_1_bss_7C584__fzgx_offset_1FC[5];
typedef void * GV_EC910_lbl_1_bss_7C584__fzgx_offset_210[5];
typedef void * GV_EC910_lbl_1_bss_7C584__fzgx_offset_224[5];
typedef void * GV_EC910_lbl_1_bss_7C584__fzgx_offset_238[5];
typedef void * GV_EC910_lbl_1_bss_7C584__fzgx_offset_24C[5];
typedef void * GV_EC910_lbl_1_bss_7C584__fzgx_offset_260[5];
typedef void * GV_EC910_lbl_1_bss_7C584__fzgx_offset_274[5];
typedef void * GV_EC910_lbl_1_bss_7C584__fzgx_offset_288[5];
typedef void * GV_EC910_lbl_1_bss_7C584__fzgx_offset_29C[5];
typedef struct { s16 value[5]; } GV_EC910_lbl_1_bss_7C94C__fzgx_offset_4;
typedef struct { u32 value[5]; } GV_EC910_lbl_1_bss_7C94C__fzgx_offset_10;
typedef struct { u8 value[5][3]; } GV_EC910_lbl_1_bss_7C94C__fzgx_offset_24;
typedef struct {
    u32 w0;
    u32 w4;
    u32 w8;
    u32 wc;
    u32 w10;
    u32 w14;
    u8 pad18[0x16e4 - 0x18];
    u32 w16e4;
    u32 w16e8;
    u8 pad16ec[0x174c - 0x16ec];
    u8 b174c;
    u8 b174d;
    u8 count;
    u8 pad174f[0x1794 - 0x174f];
    void *a1794[5];
    void *a17a8[13];
    s32 a17dc[8];
    u8 pad17fc[0x1820 - 0x17fc];
    u32 w1820;
    u8 pad1824[0x19c8 - 0x1824];
    u8 e19c8_row0[0x620]; u8 e19c8_row1[0x620]; u8 e19c8_row2[0x620]; u8 e19c8_row3[0x620];
    u8 pad_e[0x3894 - 0x19c8 - 4 * 0x620];
    u32 w3894;
    void *p3898;
    f32 f389c;
    f32 f38a0;
    u8 b38a4;
    u8 b38a5;
    u8 b38a6;
    u8 pad38a7;
    u32 w38a8;
    u32 w38ac;
    u32 w38b0;
    u32 w38b4;
    u32 w38b8;
} PhysBlk;
typedef u32 GV_ECDFC_lbl_1_bss_7B188__fzgx_offset_4;
typedef u32 GV_ECDFC_lbl_1_bss_7C85C__fzgx_offset_8;
typedef u32 GV_ECDFC_lbl_1_bss_7C85C__fzgx_offset_C;
typedef void * GV_ECDFC_lbl_1_bss_7C914[5];
typedef u8 GV_ECDFC_lbl_1_bss_7C914__fzgx_offset_14;
typedef u32 GV_ECF68_lbl_1_data_3E52C;
typedef struct { f32 m[3][4]; } GMtx;
typedef struct {
    void **model;
    u32 a, b;
} GModelSlot;
typedef struct GCar {
    u8 pad_000[0x324];
    s32 unk_324;
    s8 unk_328;
    u8 pad_329[0x334 - 0x329];
    GModelSlot models[3];
    u8 pad_358[0x390 - 0x358];
    u32 flags;
    u8 pad_394[0x3A0 - 0x394];
    void *unk_3A0;
    u32 unk_3A4;
    u8 pad_3A8[0x3BA - 0x3A8];
    s16 unk_3BA;
} GCar;
typedef struct { u8 data[0x620]; } GObj;
typedef s32 GV_ED540_lbl_1_bss_7C854__fzgx_offset_0;
typedef s32 GV_ED540_lbl_1_bss_7C93C__fzgx_offset_0;
typedef s32 GV_ED540_lbl_1_bss_7C948__fzgx_offset_0;
typedef struct { f32 x,y,z; } EEVec;
typedef struct { void **model; u32 a,b; } EEModel;
typedef struct { u8 pad[0x334]; EEModel models[3]; } EEObject;
typedef struct {
u8 pad0[0x24];
u8 min;
u8 sec;
u16 ms;
} GhostRecord_EEB44;
typedef struct {
u8 lapDelta;
u8 flags;
u8 angleY;
u8 angleX;
s16 angleZ;
u16 pad;
u32 packed;
u32 unused;
} GhostFrame;
typedef struct {
u8 pad0[0x1d8];
u32 busy;
u16 course;
u8 pad1[0x2d4 - 0x1de];
char file[0x338 - 0x2d4];
char fmtItem[0x10];
char fmtObj[0x10];
} GhostStrings;
typedef u8 GV_EF0A0_lbl_1_bss_7EA00[56];
typedef struct {
    u8 unk_0;
    u8 pad_1[0x3];
    u32 pad_4[0x3];
} Fn1EF0A8Record;
typedef struct {
    u8 pad_0[0x16];
    s16 unk_16;
    u8 pad_18[0x30];
} Fn1EF0A8Obj;
typedef s32 GV_EF0A0_fzgx_obj_lbl_1_bss_7B190;
typedef u32 GV_EF0A0_fzgx_obj_lbl_1_bss_7B198;
typedef Fn1EF0A8Record * GV_EF0A0_lbl_1_bss_7C85C__fzgx_offset_8;
typedef Fn1EF0A8Obj GV_EF0A0_fzgx_obj_lbl_1_bss_7ECB4;
/* GFZP01 holds the ghost labels in five languages: every .data object after them sits 0xDC later. */
#define GHOST_DATA_GROWTH VERSION_SELECT(0, 0xDC, 0)
typedef struct {
    u8 pad_000[0x1D4 + GHOST_DATA_GROWTH];
    s32 state;
    u8 pad_1D8[0x08];
    s32 saved_state;
    u8 work[0x100];
} MainRelData;
typedef struct {
    u32 unk_0;
    u8 pad_4[0x2C0];
} fn_1_EF4F8_Obj_1_bss_7C584;
typedef struct {
    u32 unk_0[3];
} Fn1EF5E0Words;
typedef struct {
    u8 unk_0;
    u8 unk_1;
    u8 unk_2;
    u8 unk_3;
    u8 unk_4;
    u8 unk_5;
    u8 unk_6;
    u8 unk_7;
    u8 unk_8;
    u8 unk_9;
    u8 unk_A;
    u8 pad_B[0xD];
    s16 unk_18;
    u8 pad_1A[0x2];
    Fn1EF5E0Words unk_1C;
} Fn1EF5E0Entry;
typedef Fn1EF5E0Entry GV_EF5E0_fzgx_obj_lbl_1_bss_7B1AC[127];
typedef void * GV_EF5E0_fzgx_obj_lbl_1_bss_7C584[177];
typedef void * GV_EF5E0_lbl_1_bss_7C85C__fzgx_offset_8;
typedef s32 GV_EF5E0_lbl_1_bss_7C94C__fzgx_offset_54;
typedef struct {
    u8 pad_0[8];
    u32 unk_8;
    u32 unk_c;
    u32 unk_10;
} Obj_3B34;
typedef struct {
    u8 pad_0[0x1c];
    u32 unk_1c;
    u8 pad_20[0xc];
    u8 unk_2c[0x28];
    u8 pad_54[0x13b0];
    u32 unk_1404[0x7f];
    u8 pad_1600[0x2534];
    Obj_3B34 unk_3b34;
} GhostState;
typedef struct lbl_1_bss_7B19C_t {
    u32 unk_1c;
    u8 pad_4[0x4];
} lbl_1_bss_7B19C_t;
typedef struct lbl_1_bss_7B1AC_t {
    u8 unk_2c[0x28];
    u8 pad_28[0x13b0];
} lbl_1_bss_7B1AC_t;
typedef struct lbl_1_bss_7C584_t {
    u32 unk_1404[0x7f];
    u8 pad_1FC[0xc8];
} lbl_1_bss_7C584_t;
typedef struct lbl_1_bss_7ECB4_t {
    Obj_3B34 unk_3b34;
    u8 pad_14[0x34];
} lbl_1_bss_7ECB4_t;
typedef lbl_1_bss_7B19C_t GV_EF768_lbl_1_bss_7B19C;
typedef lbl_1_bss_7B1AC_t GV_EF768_fzgx_obj_lbl_1_bss_7B1AC;
typedef lbl_1_bss_7C584_t GV_EF768_fzgx_obj_lbl_1_bss_7C584;
typedef lbl_1_bss_7ECB4_t GV_EF768_fzgx_obj_lbl_1_bss_7ECB4;
typedef u32 GV_EF85C_lbl_1_bss_7B19C[2];
typedef u8 GV_EF978_lbl_1_bss_7C85C__fzgx_offset_72[70];
typedef GhostHeader * GV_EFA8C_lbl_1_bss_7C584__fzgx_offset_2B0[5];
typedef struct {
    u16 index;    /* 0x0 */
    s16 id;       /* 0x2 */
    u32 kind;     /* 0x4 */
    u8 pad[0x18];
} GhostEntry;
typedef GhostHeader * GV_F0508_lbl_1_bss_7C584__fzgx_offset_2B0[5];
typedef u8 * GV_F0508_lbl_1_bss_7C8CE__fzgx_offset_2;
typedef u16 GV_F0508_lbl_1_bss_7C94C__fzgx_offset_4[5];
typedef struct {
    f32 *k[5];
    f32 *a_row0[5]; f32 * a_row1[5]; f32 * a_row2[5];
    u8 pad0[0x16ec - 0x1650];
    f32 *b_row0[5]; f32 * b_row1[5]; f32 * b_row2[5];
    u8 pad1[0x1758 - 0x1728];
    V3 v[14];
    u16 h[18];
    s32 c[5];
} S;
typedef f32 * GV_F0B5C_lbl_1_bss_7C85C__fzgx_offset_10[5];
typedef f32 * GV_F0B5C_lbl_1_bss_7C85C__fzgx_offset_24[5];
typedef f32 * GV_F0B5C_lbl_1_bss_7C85C__fzgx_offset_38[5];
typedef s32 GV_F0B5C_lbl_1_bss_7C94C__fzgx_offset_58[5];
typedef s32 GV_F0D10_lbl_1_bss_7C94C__fzgx_offset_58[5];
typedef struct {
    u8 b0;
    s8 b1;
    u8 pad2[4];
    u16 h6;
    u8 pad8[8];
} GhostKey;
typedef s8 * GV_F0E00_lbl_1_bss_7C584__fzgx_offset_288[5];
typedef GhostKey * GV_F0E00_lbl_1_bss_7C85C__fzgx_offset_8;
typedef u32 GV_F0E00_lbl_1_bss_7EA00__fzgx_offset_18;
typedef Obj_1_bss_7ECFC GV_F1300_lbl_1_bss_7ECFC;
typedef u32 GV_F1300_lbl_1_bss_7EA38[159];
typedef u32 GV_F1300_lbl_1_bss_7C914[13];
typedef u32 GV_F1A24_lbl_1_bss_7C848[2];
typedef struct {
u32 unk_0;
u32 unk_4;
u32 unk_8;
u32 unk_C;
u32 unk_10;
u32 unk_14;
u32 unk_18;
u32 unk_1C;
u32 unk_20;
u32 unk_24;
u8 pad_28[0x4];
u8 arr_2C[0x1];
u8 unk_2D;
u8 unk_2E;
u8 unk_2F;
u8 arr_30[0x1];
u8 unk_31;
u8 unk_32;
u8 unk_33;
u8 arr_34[0x1];
u8 unk_35;
u8 unk_36;
u8 pad_37[0x1];
u32 unk_38;
u32 unk_3C;
u32 unk_40;
u8 arr_44[0x4];
u32 unk_48;
u32 unk_4C;
u8 arr_50[0x1];
u8 unk_51;
u16 unk_52;
u8 arr_54[0x13B0];
u32 unk_1404;
u8 arr_1408[0x1F8];
u32 unk_1600;
u8 arr_1604[0x10];
u32 unk_1614;
u8 arr_1618[0x10];
u32 unk_1628;
u8 arr_162C[0x10];
u32 unk_163C;
u8 arr_1640[0x10];
u32 unk_1650;
u8 arr_1654[0x10];
u32 unk_1664;
u8 arr_1668[0x10];
u32 unk_1678;
u8 arr_167C[0x10];
u32 unk_168C;
u8 arr_1690[0x10];
u32 unk_16A0;
u8 arr_16A4[0x10];
u32 unk_16B4;
u8 arr_16B8[0x10];
u32 unk_16C8;
u8 unk_16CC;
u8 pad_16CD[0x3];
u32 unk_16D0;
u32 unk_16D4;
u32 unk_16D8;
u32 unk_16DC;
u8 unk_16E0;
u8 pad_16E1[0x3];
u32 unk_16E4;
u32 unk_16E8;
u32 unk_16EC;
u32 unk_16F0;
u32 unk_16F4;
u32 unk_16F8;
u32 unk_16FC;
u32 unk_1700;
u32 unk_1704;
u32 unk_1708;
u32 unk_170C;
u32 unk_1710;
u32 unk_1714;
u32 unk_1718;
u32 unk_171C;
u32 unk_1720;
u32 unk_1724;
u32 unk_1728;
u32 unk_172C;
u32 unk_1730;
u32 unk_1734;
u32 unk_1738;
u32 unk_173C;
u32 unk_1740;
u32 unk_1744;
u32 unk_1748;
u8 unk_174C;
u8 unk_174D;
u8 unk_174E;
u8 pad_174F[0x1];
u32 unk_1750;
u8 unk_1754;
u8 pad_1755[0x3];
f32 unk_1758;
f32 unk_175C;
f32 unk_1760;
u8 pad_1764[0x30];
u32 unk_1794;
u8 arr_1798[0x10];
u32 unk_17A8;
u8 arr_17AC[0x10];
u32 unk_17BC;
u32 unk_17C0;
u32 unk_17C4;
u32 unk_17C8;
u32 unk_17CC;
u16 unk_17D0;
u16 unk_17D2;
u16 unk_17D4;
u16 unk_17D6;
u16 unk_17D8;
u8 pad_17DA[0x2];
u32 unk_17DC;
u32 unk_17E0;
u32 unk_17E4;
u32 unk_17E8;
u32 unk_17EC;
u8 unk_17F0;
u8 unk_17F1;
u8 unk_17F2;
u8 unk_17F3;
u8 unk_17F4;
u8 unk_17F5;
u8 unk_17F6;
u8 unk_17F7;
u8 unk_17F8;
u8 unk_17F9;
u8 unk_17FA;
u8 unk_17FB;
u8 unk_17FC;
u8 unk_17FD;
u8 unk_17FE;
u8 pad_17FF[0x1];
u16 unk_1800;
u8 arr_1802[0xA];
u8 arr_180C[0x14];
u32 unk_1820;
u32 unk_1824;
u8 arr_1828[0x10];
u16 unk_1838;
s16 unk_183A;
u32 unk_183C;
u8 pad_1840[0x18];
u8 arr_1858[0x80];
u8 arr_18D8[0x30];
u8 arr_1908[0xC0];
u8 arr_19C8[0x620];
u32 unk_1FE8;
u16 unk_1FEC;
u8 pad_1FEE[0x76];
u32 unk_2064;
u32 unk_2068;
u32 unk_206C;
u8 pad_2070[0x64];
u8 arr_20D4[0x60];
u8 arr_2134[0xB4];
f32 unk_21E8;
u8 pad_21EC[0x20];
f32 unk_220C;
u8 pad_2210[0x24D];
u8 unk_245D;
u8 pad_245E[0x141A];
u32 unk_3878;
u32 unk_387C;
u8 unk_3880;
u8 pad_3881[0x3];
u32 unk_3884;
u32 unk_3888;
u8 unk_388C;
u8 pad_388D[0x3];
u32 unk_3890;
u32 unk_3894;
u32 unk_3898;
f32 unk_389C;
f32 unk_38A0;
u8 unk_38A4;
u8 unk_38A5;
u8 unk_38A6;
u8 pad_38A7[0x1];
u32 unk_38A8;
u32 unk_38AC;
u32 unk_38B0;
u32 unk_38B4;
u32 unk_38B8;
f32 unk_38BC;
u32 unk_38C0;
u8 arr_38C4[0x30];
u8 arr_38F4[0xC0];
u32 unk_39B4;
u32 unk_39B8;
u32 unk_39BC;
u8 arr_39C0[0x30];
u32 unk_39F0;
u8 arr_39F4[0x10];
u8 arr_3A04[0x30];
u8 arr_3A34[0xC0];
u8 arr_3AF4[0xC];
u8 arr_3B00[0x30];
u32 unk_3B30;
u8 arr_3B34[0x8];
u32 unk_3B3C;
u32 unk_3B40;
u32 unk_3B44;
u8 pad_3B48[0x2];
u16 unk_3B4A;
u8 pad_3B4C[0x30];
u32 unk_3B7C;
u8 arr_3B80[0x58];
u32 unk_3BD8;
} Obj_1_bss_7B180_fn_1_F1B94;
typedef struct {
    u8 pad_0[0x20];
    s32 unk_20;
    u8 pad_24[0x16cc - 0x24];
    u8 unk_16CC;
    u8 pad_16cd[0x174e - 0x16cd];
    u8 unk_174E;
    u8 pad_174f[0x3b80 - 0x174f];
    u8 unk_3B80[1][0x11];
} GhostState_F1C54;
typedef Obj_1_bss_7E9E8 GV_F1D60_lbl_1_bss_7E9E8;
typedef u32 GV_F1D60_lbl_1_bss_7B190[2];
typedef struct {
    u8 unk_00[0x328];
    s8 unk_328;
    u8 unk_329[0x0B];
    void ***unk_334;
} GhostEntry_F23E8;
typedef struct {
    u32 unk_0;
    s16 unk_4;
    s16 unk_6;
    u8 pad_8[0x7C - 0x8];
    GhostVec unk_7C;
    u8 pad_88[0xEC - 0x88];
    u8 unk_EC[0x14C - 0xEC];
    u8 unk_14C[0x200 - 0x14C];
    f32 unk_200;
    u8 pad_204[0x224 - 0x204];
    f32 unk_224;
    u8 pad_228[0x475 - 0x228];
    u8 unk_475;
    u8 pad_476[0x620 - 0x476];
} GhostCamera;
typedef struct {
    f32 m[3][4];
} GhostMtx;
typedef u32 GV_F1D60_lbl_1_bss_7C584__fzgx_offset_1FC;
typedef u32 GV_F1D60_lbl_1_bss_7C584__fzgx_offset_210;
typedef u32 GV_F1D60_lbl_1_bss_7C584__fzgx_offset_224;
typedef u32 GV_F1D60_lbl_1_bss_7C584__fzgx_offset_238;
typedef u32 GV_F1D60_lbl_1_bss_7C85C__fzgx_offset_10;
typedef u32 GV_F1D60_lbl_1_bss_7C85C__fzgx_offset_24;
typedef u32 GV_F1D60_lbl_1_bss_7C85C__fzgx_offset_38;
typedef u32 GV_F1D60_lbl_1_bss_7C85C__fzgx_offset_4C;
typedef GhostEntry_F23E8 * GV_F1D60_lbl_1_bss_7C914__fzgx_offset_0;
typedef s32 GV_F1D60_lbl_1_bss_7C94C__fzgx_offset_58;
typedef GhostCamera GV_F1D60_lbl_1_bss_7CA58__fzgx_offset_F0[4];
typedef s32 GV_F1D60_lbl_1_bss_7ED58__fzgx_offset_0;
typedef void (*fn_1_E9680_F_OSReport)(const char *msg, ...);
typedef void (*fn_1_E9680_F_fn_1_80130)(s16, void *);
typedef void (*fn_1_E9680_F_fn_1_800C4)(s16, void *);
typedef void* (*fn_1_E9680_F_fn_1_7F518)(s16 car_type, void* car, s32 initialize);
typedef void (*fn_1_E9680_F_fn_1_681C)(u8 index, u32 *output);
typedef void (*fn_1_E9680_F_fn_1_F4F08)(u32 count, f32 *x, f32 *z, f32 *y);
typedef void (*fn_1_E9680_F_fn_8006E5FC)(f32 *arg0);
typedef void (*fn_1_EB4BC_F_OSReport)(const char*, ...);
typedef void (*fn_1_EB85C_F_OSReport)(const char *msg, ...);
typedef void (*fn_1_EB85C_F_fn_1_80058)(s8 arg0, u8 *arg1);
typedef void (*fn_1_EB85C_F_fn_1_80130)(u16 arg0, u8 *arg1);
typedef void (*fn_1_EB85C_F_fn_1_800C4)(u16 arg0, u8 *arg1);
typedef void* (*fn_1_EB85C_F_fn_1_7F518)(s16 car_type, void* car, s32 initialize);
typedef void (*fn_1_EB85C_F_fn_1_681C)(u8 index, u32 *output);
typedef void (*fn_1_EB85C_F_fn_1_F4F08)(u32 count, f32 *x, f32 *z, f32 *y);
typedef void (*fn_1_EB85C_F_fn_8006E5FC)(f32 *arg0);
typedef u32  fn_1_EB8F4_V_lbl_801A66B4;
typedef void (*fn_1_EB8F4_F_fn_1_53C9C)(u8 *, f32, f32, f32, f32, f32, const char *);
typedef s32 (*fn_1_EC910_F_ghost_test_flag)(s32);
typedef void (*fn_1_EC910_F_fn_1_F1960)(u32, void *, u32);
typedef void (*fn_1_ECF68_F_fn_1_F0B5C)(u32, void *);
typedef void (*fn_1_ECF68_F_fn_1_F0D10)(u32, void *);
typedef void (*fn_1_ECF68_F_fn_1_F0E00)(u32, void *);
typedef void (*fn_1_ED540_F_fn_1_F143C)(void *, s32, const void *, const void *, void *);
typedef void (*fn_1_ED540_F_fn_1_681C)(u32, void *);
typedef void (*fn_1_ED540_F_fn_1_494DC)(s32);
typedef u32 (*fn_1_ED540_F_fn_1_58C4)(void);
typedef void (*fn_1_ED540_F_fn_80074A60)(u32, u32);
typedef void (*fn_1_EE3F4_F_OSReport)(const char *msg, ...);
typedef void (*fn_1_EE3F4_F_fn_1_80058)(s8 arg0, u8 *arg1);
typedef void (*fn_1_EE3F4_F_fn_1_80130)(u16 arg0, u8 *arg1);
typedef void (*fn_1_EE3F4_F_fn_1_800C4)(u16 arg0, u8 *arg1);
typedef void* (*fn_1_EE3F4_F_fn_1_7F518)(s16 car_type, void* car, s32 initialize);
typedef void (*fn_1_EE3F4_F_fn_1_681C)(u8 index, u32 *output);
typedef void (*fn_1_EE3F4_F_fn_1_F4F08)(u32 count, f32 *x, f32 *z, f32 *y);
typedef void (*fn_1_EE3F4_F_fn_8006E5FC)(f32 *arg0);
typedef void (*fn_1_EE530_F_fn_1_681C)(u32, void *);
typedef void (*fn_1_EE530_F_fn_1_875B4)(void *, void *, void *, f32);
typedef void (*fn_1_EE530_F_fn_1_875EC)(void *, void *, void *, f32);
typedef void (*fn_1_EE530_F_fn_80074A60)(u32, u32);
typedef void (*fn_1_EF0A0_F_OSReport)(const char *msg, ...);
typedef void (*fn_1_EF0A0_F_fn_1_80058)(s8 arg0, u8 *arg1);
typedef void (*fn_1_EF0A0_F_fn_1_80130)(u16 arg0, u8 *arg1);
typedef void (*fn_1_EF0A0_F_fn_1_800C4)(u16 arg0, u8 *arg1);
typedef void* (*fn_1_EF0A0_F_fn_1_7F518)(s16 car_type, void* car, s32 initialize);
typedef void (*fn_1_EF0A0_F_fn_1_681C)(u8 index, u32 *output);
typedef void (*fn_1_EF0A0_F_fn_1_F4F08)(u32 count, f32 *x, f32 *z, f32 *y);
typedef void (*fn_1_EF0A0_F_fn_8006E5FC)(f32 *arg0);
typedef void (*fn_1_EF5E0_F_OSReport)(const char *msg, ...);
typedef void (*fn_1_EF5E0_F_fn_1_80058)(s8 arg0, u8 *arg1);
typedef void (*fn_1_EF5E0_F_fn_1_80130)(u16 arg0, u8 *arg1);
typedef void (*fn_1_EF5E0_F_fn_1_800C4)(u16 arg0, u8 *arg1);
typedef void* (*fn_1_EF5E0_F_fn_1_7F518)(s16 car_type, void* car, s32 initialize);
typedef void (*fn_1_EF5E0_F_fn_1_681C)(u8 index, u32 *output);
typedef void (*fn_1_EF5E0_F_fn_1_F4F08)(u32 count, f32 *x, f32 *z, f32 *y);
typedef void (*fn_1_EF5E0_F_fn_8006E5FC)(f32 *arg0);
typedef void (*fn_1_EF85C_F_OSReport)(const char *msg, ...);
typedef void (*fn_1_EF85C_F_fn_1_80058)(s8 arg0, u8 *arg1);
typedef void (*fn_1_EF85C_F_fn_1_80130)(u16 arg0, u8 *arg1);
typedef void (*fn_1_EF85C_F_fn_1_800C4)(u16 arg0, u8 *arg1);
typedef void* (*fn_1_EF85C_F_fn_1_7F518)(s16 car_type, void* car, s32 initialize);
typedef void (*fn_1_EF85C_F_fn_1_681C)(u8 index, u32 *output);
typedef void (*fn_1_EF85C_F_fn_1_F4F08)(u32 count, f32 *x, f32 *z, f32 *y);
typedef void (*fn_1_EF85C_F_fn_8006E5FC)(f32 *arg0);
typedef void (*fn_1_EF978_F_OSReport)(const char *msg, ...);
typedef void (*fn_1_EF978_F_fn_1_80058)(s8 arg0, u8 *arg1);
typedef void (*fn_1_EF978_F_fn_1_80130)(u16 arg0, u8 *arg1);
typedef void (*fn_1_EF978_F_fn_1_800C4)(u16 arg0, u8 *arg1);
typedef void* (*fn_1_EF978_F_fn_1_7F518)(s16 car_type, void* car, s32 initialize);
typedef void (*fn_1_EF978_F_fn_1_681C)(u8 index, u32 *output);
typedef void (*fn_1_EF978_F_fn_1_F4F08)(u32 count, f32 *x, f32 *z, f32 *y);
typedef void (*fn_1_EF978_F_fn_8006E5FC)(f32 *arg0);
typedef void (*fn_1_EFA8C_F_OSReport)(const char *msg, ...);
typedef void (*fn_1_EFA8C_F_fn_1_80058)(s8 arg0, u8 *arg1);
typedef void (*fn_1_EFA8C_F_fn_1_80130)(u16 arg0, u8 *arg1);
typedef void (*fn_1_EFA8C_F_fn_1_800C4)(u16 arg0, u8 *arg1);
typedef void* (*fn_1_EFA8C_F_fn_1_7F518)(s16 car_type, void* car, s32 initialize);
typedef void (*fn_1_EFA8C_F_fn_1_681C)(u8 index, u32 *output);
typedef void (*fn_1_EFA8C_F_fn_1_F4F08)(u32 count, f32 *x, f32 *z, f32 *y);
typedef void (*fn_1_EFA8C_F_fn_8006E5FC)(f32 *arg0);
typedef void (*fn_1_F0168_F_fn_1_F4F08)(u32, void *, u32, void *);
typedef void (*fn_1_F0168_F_fn_1_F1300)(u32, void *, u32, u32, u32);
typedef void (*fn_1_F0508_F_OSReport)(const char *msg, ...);
typedef void (*fn_1_F0508_F_fn_1_80058)(s8 arg0, u8 *arg1);
typedef void (*fn_1_F0508_F_fn_1_80130)(u16 arg0, u8 *arg1);
typedef void (*fn_1_F0508_F_fn_1_800C4)(u16 arg0, u8 *arg1);
typedef void* (*fn_1_F0508_F_fn_1_7F518)(s16 car_type, void* car, s32 initialize);
typedef void (*fn_1_F0508_F_fn_1_681C)(u8 index, u32 *output);
typedef void (*fn_1_F0508_F_fn_1_F4F08)(u32 count, f32 *x, f32 *z, f32 *y);
typedef void (*fn_1_F0508_F_fn_8006E5FC)(f32 *arg0);
typedef void (*fn_1_F0D10_F_OSReport)(const char *msg, ...);
typedef void (*fn_1_F0D10_F_fn_1_80058)(s8 arg0, u8 *arg1);
typedef void (*fn_1_F0D10_F_fn_1_80130)(u16 arg0, u8 *arg1);
typedef void (*fn_1_F0D10_F_fn_1_800C4)(u16 arg0, u8 *arg1);
typedef void* (*fn_1_F0D10_F_fn_1_7F518)(s16 car_type, void* car, s32 initialize);
typedef void (*fn_1_F0D10_F_fn_1_681C)(u8 index, u32 *output);
typedef void (*fn_1_F0D10_F_fn_1_F4F08)(u32 count, f32 *x, f32 *z, f32 *y);
typedef void (*fn_1_F0D10_F_fn_8006E5FC)(f32 *arg0);
typedef void (*fn_1_F1300_F_fn_1_1596DC)(s32);
typedef void (*fn_1_F1300_F_OSReport)(const char *, ...);
typedef s32 (*fn_1_F1300_F_fn_1_F0B5C)(s32, void *);
typedef s32 (*fn_1_F1300_F_fn_1_F0E00)(s32, void *);
typedef void (*fn_1_F1A24_F_OSReport)(const char *, ...);
typedef u32 (*fn_1_F1A24_F_fn_8002071C)(void);
typedef void (*fn_1_F1D60_F_OSReport)(const char *msg, ...);
typedef void (*fn_1_F1D60_F_fn_1_80058)(s8 arg0, u8 *arg1);
typedef void (*fn_1_F1D60_F_fn_1_80130)(u16 arg0, u8 *arg1);
typedef void (*fn_1_F1D60_F_fn_1_800C4)(u16 arg0, u8 *arg1);
typedef void* (*fn_1_F1D60_F_fn_1_7F518)(s16 car_type, void* car, s32 initialize);
typedef void (*fn_1_F1D60_F_fn_1_681C)(u8 index, u32 *output);
typedef void (*fn_1_F1D60_F_fn_1_F4F08)(u32 count, f32 *x, f32 *z, f32 *y);
typedef void (*fn_1_F1D60_F_fn_8006E5FC)(f32 *arg0);
extern f32 lbl_1_rodata_67A8;
extern u32 lbl_1_rodata_6A8C[3];
extern f32 lbl_1_rodata_6780[236];
extern u32 lbl_801A6410;
extern u32 lbl_1_bss_6D82C;
extern f32 lbl_1_rodata_26F8[22];
extern u8 lbl_1_data_2B0D4[112];
extern u32 lbl_1_bss_85288[2];
extern f32 lbl_1_rodata_6808;
extern f32 lbl_1_rodata_69CC;
extern f64 lbl_1_rodata_6800;
extern s32 lbl_801A66B4;
extern u32 lbl_801A66A0;
extern u32 lbl_1_rodata_6B70;
extern u32 lbl_1_rodata_6B74;
extern u32 lbl_1_rodata_6B78;
extern u32 lbl_1_rodata_6B7C;
extern u32 lbl_1_rodata_6B80;
extern u32 lbl_1_rodata_6B84;
extern u32 lbl_1_rodata_6B88;
extern u32 lbl_1_rodata_6B8C;
extern u32 lbl_1_rodata_6B90;
extern u8 fn_1_ECDFC__fzgx_offset_0[];
extern u8 fn_1_ECE00__fzgx_offset_0[];
extern u8 fn_1_ECE04__fzgx_offset_0[];
extern u8 fn_1_ECF68__fzgx_offset_0[];
extern u8 fn_1_ECF88__fzgx_offset_0[];
extern u8 fn_1_ED540__fzgx_offset_0[];
extern u8 fn_1_EE3F4__fzgx_offset_0[];
extern u8 fn_1_EE530__fzgx_offset_0[];
extern u8 fn_1_EEB44__fzgx_offset_0[];
extern u8 fn_1_EF0A0__fzgx_offset_0[];
extern u8 fn_1_EF0A4__fzgx_offset_0[];
extern u8 fn_1_EF0A8__fzgx_offset_0[];
extern u8 fn_1_EF484__fzgx_offset_0[];
extern u8 fn_1_EF488__fzgx_offset_0[];
extern u8 fn_1_EF4F4__fzgx_offset_0[];
extern u8 fn_1_EF4F8__fzgx_offset_0[];
extern u8 fn_1_EF5DC__fzgx_offset_0[];
extern u8 fn_1_EF5E0__fzgx_offset_0[];
extern u8 fn_1_EF764__fzgx_offset_0[];
extern u8 fn_1_EF768__fzgx_offset_0[];
extern u8 fn_1_EF85C__fzgx_offset_0[];
extern u8 fn_1_EF860__fzgx_offset_0[];
extern u8 fn_1_EF920__fzgx_offset_0[];
extern u8 fn_1_EF924__fzgx_offset_0[];
extern u8 fn_1_EF978__fzgx_offset_0[];
extern u8 fn_1_EF97C__fzgx_offset_0[];
extern u8 fn_1_EFA18__fzgx_offset_0[];
extern u8 fn_1_EFA1C__fzgx_offset_0[];
extern u8 fn_1_EFA4C__fzgx_offset_0[];
extern u8 fn_1_EFA88__fzgx_offset_0[];
extern u8 fn_1_EFA8C__fzgx_offset_0[];
extern u8 fn_1_F0164__fzgx_offset_0[];
extern u8 fn_1_F0168__fzgx_offset_0[];
extern u8 ghost_reset__fzgx_offset_0[];
extern const GVec lbl_1_rodata_6CBC;
extern const GColor lbl_1_rodata_6CC8;
extern const GColor lbl_1_rodata_6CCC;
extern const GColor lbl_1_rodata_6CD0;
extern const GColor lbl_1_rodata_6CD4;
extern const GColor lbl_1_rodata_6CD8;
extern const GColor lbl_1_rodata_6CDC;
extern const GColor lbl_1_rodata_6CE0;
extern const GColor lbl_1_rodata_6CE4;
extern const GColor lbl_1_rodata_6CE8;
extern V3 lbl_1_rodata_6D28;

extern u32 lbl_8006DCA4(void);
extern void fn_8006F828(void *arg0, Vec3 *arg1, f32 arg2);
extern void fn_80008BEC(void *, int, u32);
extern void fn_80008BA8(void *, const void *, u32);
extern u8 *strstr(u8 *str, const u8 *needle);
extern size_t strlen(const char *str);
extern void fn_1_8CED0(void* object, s32 value0, s32 value1);
extern void fn_1_8D0A4(void* object);
extern void fn_800734A8(s32 stage, s32 coord, s32 map, s32 color);
extern void fn_80072EDC(s32 stage, s32 mode);
extern void fn_800745A4(u32 coord, s32 func, s32 source, u32 matrix, u8 normalize, u32 postMatrix);
extern void fn_80073778(void *object, s32 index);
extern void fn_80015C1C(f32 *out, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7, f32 arg8, f32 arg9);
extern void lbl_8006DFFC(void *, void *, void *);
extern void GXLoadTexMtxImm(void *, u32, s32);
extern f32 fn_1_A6FE8(void);
extern s32 fn_1_E8938(u32 arg0, u32 arg1);
extern u32 fn_1_3F8C0(void);
extern int fn_80008E84(int heap);
void fn_1_EE530(void);
extern void fn_1_BC29C(u8 *);
extern void fn_1_B9C0C(void);
extern void fn_1_1596DC(int);
extern void fn_1_484CC(s32);
extern void fn_1_12EF80(s16, s16 *, s16 *);
extern void fn_1_9C724(void);
extern void fn_1_DD890(void *);
extern void fn_1_9CC40(void);
extern void *fn_1_4630(u32, u32, const char *, int);
extern void *fn_1_435C(void *manager);
extern s32 fn_1_3F8C(const char *, void (*)(void), u32, u32);
void fn_1_E9BA8(void);
void fn_1_E9C68(void);
extern int sprintf(char *, char *, ...);
extern s32 DVDConvertPathToEntrynum(const char *pathPtr);
extern void OSReport(const char *, ...);
extern s32 fn_1_45730(const char *, void *);
extern s32 fn_1_45B2C(void *);
extern void fn_1_458A0(void *, void *, u32, u32);
extern void fn_1_45850(void *);
extern void DCFlushRange(void *addr, u32 size);
void fn_1_F0508(void);
void fn_1_F1D8C(s32 index);
void fn_1_F1A24(void);
extern void fn_1_46B4(int heap, void *allocation, const char *file, int line);
extern void fn_1_14DBCC(void *);
extern void fn_1_12A734(s32);
extern void fn_1_7F934(void *);
extern void fn_80071718(u32);
extern void fn_1_426C(u32 arg0);
extern void *fn_1_3F0D8(u32, f32 *, u8 *);
void fn_1_F18C0(const u32 *in, u32 *x, u32 *y, u32 *z);
f32 fn_1_F1650(const u32 *value);
extern u8 *fn_1_36AD0(void);
void fn_1_F0168(void);
extern void DCInvalidateRange(void *, u32);
extern void fn_80006E10(char *);
extern void fn_1_14D728(Source *, void *);
extern void fn_1_80058(s8, void *);
extern void fn_1_80130();
extern void fn_1_800C4();
extern void * fn_1_7F518(s16, void *, s32);
extern u32 fn_1_12A350(char *name, u32 arg1);
extern void fn_1_12A2B8(u32 value);
extern void fn_1_12A2D0(s32 value);
extern void fn_1_12AB38(void *arg0);
extern void fn_1_80294(void *, void *, s32);
extern void fn_1_984F0(void *);
extern void fn_1_8D168(Sig_fn_1_8D168_Fn1_8D168State *);
extern void fn_1_E4A38(u32 arg0, u16 arg1, u16 arg2, Cb arg3);
extern s32 fn_1_4E92C(s32 arg0, u32 arg1, s16 arg2, s16 arg3, u32 arg4);
extern s16 fn_1_E573C(E573CObj *self);
extern Camera *game_camera_get(void);
extern u32 fn_1_E3C38(u32, u32);
extern s16 fn_1_E5430(s16 index);
extern void * fn_1_E54A8(s16 type, s16 index);
extern f32 fn_1_A71AC(void);
extern s16 fn_1_7B054(void);
extern char *strcpy(char *dst, const char *src);
extern s32 fn_8006FC5C(void *, void *, size_t);
extern s8 fn_1_A5DC4(void);
extern void fn_80077E0C(void *);
extern void fn_80076134(void);
extern char *strcat(char *dest, const char *src);
extern s16 fn_1_E5724(void *base);
extern s16 fn_1_E572C(void *base);
extern u32 fn_1_E57C4(void *base);
extern u8 *fn_1_E5748(u8 *self);
extern u8 *fn_1_E5750(u8 *self);
extern f32 fn_1_E5758(u8 *self);
extern u8 *fn_1_E5760(u8 *self);
extern u8 *fn_1_E5768(u8 *self);
extern f32 fn_1_E57A4(void *base);
extern f32 fn_1_E57AC(void *base);
extern f32 fn_1_E57B4(void *base);
extern f32 fn_1_E57BC(void *base);
extern void * fn_1_E57CC(void *base);
extern void * fn_1_E57D4(void *base);
extern void * fn_1_E57DC(void *base);
extern f32 fn_1_E57E4(void *base);
extern f32 fn_1_E57EC(void *base);
extern void fn_1_4955C(f32, f32);
extern void fn_1_496FC(f32, f32);
extern void fn_1_A8DD4(const char *format, ...);
extern void fn_1_A8EF8(u16 arg0, u16 arg1);
extern int fn_1_B7E98(int index);
extern void fn_1_B9BE0(void);
extern void fn_1_AA6D8(s32, s32, void *);
void fn_1_F1D70(void);
extern u8 fn_1_B7C00(void);
extern int fn_1_B7CD4(void);
void fn_1_EC910(void);
s32 fn_1_F21B8(s32 arg);
extern void fn_1_53B14(u8 *, f32, f32, f32, f32, f32);
void fn_1_53C9C(u8 *color, f32 x, f32 y, f32 z, f32 s, f32 t, const char *id);
extern void fn_1_BFE20(s32 arg0, s32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6);
s32 ghost_test_flag(s32 index);
extern void fn_1_A2D84(u32);
void fn_1_F1E30(s32 index);
void fn_1_F1ED0(s32 index);
extern void fn_1_49410(void);
extern void fn_1_49614(void);
extern void fn_1_4966C(f32, f32);
extern void fn_1_4954C(f32);
extern void fn_1_495B0(u32);
extern void fn_1_49590(f32);
extern void fn_1_49514(void *);
s32 fn_1_F2280(s32 arg);
extern f32 lbl_8006D188(s16);
void ghost_reset(void);
void fn_1_ECE00(void);
void fn_1_ECF68(void);
extern void fn_1_ED540(void);
void fn_1_EF0A0(void);
void fn_1_EF5E0(void);
void fn_1_EF768(void);
void fn_1_EF860(void);
void fn_1_EF924(void);
void fn_1_EF97C(void);
void fn_1_EFA1C(void);
void fn_1_EF0A8(void);
void fn_1_EF488(void);
void fn_1_EF4F8(void);
void fn_1_EFA8C(void);
void fn_1_F1960(u32 aramAddr, void *buf, u32 len);
extern void * fn_1_8627C(s32);
extern s32 fn_1_F2F34(void);
void fn_1_ECF88(void);
extern void fn_1_98634(f32);
extern void fn_1_983CC(void *, void *);
void fn_1_F23E8(void);
void fn_1_F143C(FnObject *obj, s32 index, const f32 *a, const f32 *b, void *arg5);
extern f32 lbl_8006D0B4(f32);
extern f32 __fmadds(f32, f32, f32);
extern s32 fn_1_3F164(void);
s32 fn_1_F17B4(const void *value);
u32 fn_1_F1588(void);
extern void * fn_1_86254(int);
extern void fn_1_8645C(int, void *);
s32 fn_1_F0B5C(s32 i, V3 *out);
s32 fn_1_F0D10(s32 i, void *mtx);
s32 fn_1_F0E00(s32 idx, s32 *out);
extern void fn_8006F5C4(s16 *, s16 *, s16 *);
void ghost_pack_bits(u32 *out, const u32 *x, const u32 *y, const u32 *z);
extern void lbl_8006DBAC(void *);
extern int fn_1_4C10(void);
extern void fn_1_56298(f32, f32, f32, f32);
extern void fn_1_5621C(f32, f32, f32, f32);
extern s32 fn_1_5910(void);
extern void fn_1_681C(u8, void *);
extern void fn_1_56000(u8, u8, u8);
extern void fn_1_55FF0(f32);
extern void fn_1_14E5E4(void *, s16, f32);
extern void fn_1_556B8(void *);
extern void fn_1_87610(void *, void *);
extern void fn_1_875B4(void *, void *, s8, f32);
extern void fn_1_875EC(void *, void *, s8, f32);
extern void fn_1_495FC(void);
extern void fn_1_495C8(u8 value);
extern void fn_1_494DC(s16);
extern u32 fn_1_58C4(void);
extern f32 fn_1_51AC0(f32);
extern f32 fn_1_519FC(f32);
extern void fn_1_495A0(f32);
extern void lbl_8006DD14(void *, void *);
extern void lbl_8006D758(void);
extern void lbl_8006DB74(void *);
extern f32 lbl_8006D668(void *);
extern void lbl_8006E0A4(void *);
extern void lbl_8006DFC4(void *);
extern void lbl_8006E14C(f32);
extern void fn_80072558(void);
extern u32 lbl_8006DAEC(void);
extern void lbl_8006DC20(void);
extern void fn_80074A60(s32, s32);
extern void OSPanic(char *, int, char *, ...);
extern void fn_80074A6C(void);
extern u8 fn_1_3F114(void);
extern void fn_1_C0510(void *);
extern void fn_1_B9DE8(Obj_1_bss_7ECB4 *obj);
extern s32 fn_1_B7C5C(void);
extern void fn_1_C1394(void);
void fn_1_F1950(void);
extern u32 fn_8002071C(void);
extern void fn_800206FC(u32);
extern u32 ARGetDMAStatus(void);
extern void lbl_8006D7DC(void *a);
extern f64 fn_80088598(f64, f64);
extern s32 fn_1_465D0(char *, s32);
extern void fn_1_14F46C(GhostDisplayState *, void *);
extern void fn_1_F4F08(u32, void *, f32 *, void *);
void fn_1_F1300(u32 count, GhostVec4 *records, const u8 *xbytes, const s16 *values, const u8 *zbytes);
extern f32 fn_1_F4E3C(s32, f32 *, f32 *, f32 *, f32);
extern void mathutil_mtxA_rotate_z(s16 value);
extern void mathutil_mtxA_rotate_y(s16 value);
extern void mathutil_mtxA_rotate_x(s16 value);
extern void fn_8006E5FC(void *);
extern void ARQPostRequest(ARQRequest *request, u32 owner, u32 type, u32 priority, u32 source, u32 dest, u32 length, ARQCallback callback);
extern void fn_1_F5458(void *arg0, u32 count, f32 value, f32 *samples, void *table);
extern void lbl_8006E0B4(f32, f32, f32);
extern void mathutil_mtxA_from_quat(void *);
void fn_1_F190C(s32 slot);
extern void fn_1_48418(int index);
extern void fn_1_159440(int index, int flag);
extern s32 fn_1_BA144(fn_1_EF4F8_Obj_1_bss_7ECB4 *arg0);
extern void fn_1_BC310(fn_1_EF4F8_Obj_1_bss_7ECB4 *);
void fn_1_ECDFC(void);
void fn_1_ECE04(void);
void fn_1_EE3F4(void);
void fn_1_EEB44(void);
void fn_1_EF0A4(void);
void fn_1_EF484(void);
void fn_1_EF4F4(void);
void fn_1_EF5DC(void);
void fn_1_EF764(void);
void fn_1_EF85C(void);
void fn_1_EF920(void);
void fn_1_EF978(void);
void fn_1_EFA18(void);
void fn_1_EFA4C(void);
void fn_1_EFA88(void);
void fn_1_F0164(void);
extern void fn_1_8D1C8(void *object, void (*callback)(void), int arg);

/* @@DATA@@ */
u32 lbl_1_bss_7E9E8[4];
s32 lbl_1_bss_7E9F8;
s32 lbl_1_bss_7E9FC;
u8 lbl_1_bss_7EA00;
s32 lbl_1_bss_7EA04;
s32 lbl_1_bss_7EA08;
u8 lbl_1_bss_7EA0C;
s32 lbl_1_bss_7EA10;
u32 lbl_1_bss_7EA14;
void *lbl_1_bss_7EA18;
f32 lbl_1_bss_7EA1C;
f32 lbl_1_bss_7EA20;
s8 lbl_1_bss_7EA24;
u8 lbl_1_bss_7EA25;
u8 lbl_1_bss_7EA26;
u32 lbl_1_bss_7EA28;
u32 lbl_1_bss_7EA2C;
u32 lbl_1_bss_7EA30;
u32 lbl_1_bss_7EA34;
u32 lbl_1_bss_7EA38;
f32 lbl_1_bss_7EA3C;
u32 lbl_1_bss_7EA40;
GMtx lbl_1_bss_7EA44[5];
GVec lbl_1_bss_7EB34[5];
s32 lbl_1_bss_7EB70[5];
u8 lbl_1_bss_7EB84[5][0x30];
u8 lbl_1_bss_7EC74[5][0xC];
s32 lbl_1_bss_7ECB0;
Obj_1_bss_7ECB4 lbl_1_bss_7ECB4;
u32 lbl_1_bss_7ECFC;
char lbl_1_bss_7ED00[5][0x11];
u32 lbl_1_bss_7ED58[158];


/* fzgx-tu: fn_1_E9680 */

#ifndef FZGX_TYPEDEF_Vec3

#define FZGX_TYPEDEF_Vec3

#endif

#ifndef FZGX_TYPEDEF_FnObject

#define FZGX_TYPEDEF_FnObject

#endif

#ifndef FZGX_TYPEDEF_GhostObject

#define FZGX_TYPEDEF_GhostObject

#endif

#ifndef FZGX_TYPEDEF_Rec3F0

#define FZGX_TYPEDEF_Rec3F0

#endif

#ifndef FZGX_TYPEDEF_GhostPlayer

#define FZGX_TYPEDEF_GhostPlayer

#endif

#ifndef FZGX_TYPEDEF_Source

#define FZGX_TYPEDEF_Source

#endif

#ifndef FZGX_TYPEDEF_Sig_fn_1_8D168_Fn1_8D168State

#define FZGX_TYPEDEF_Sig_fn_1_8D168_Fn1_8D168State

#endif

#ifndef FZGX_TYPEDEF_LocalStruct

#define FZGX_TYPEDEF_LocalStruct

#endif

#ifndef FZGX_TYPEDEF_E573CObj

#define FZGX_TYPEDEF_E573CObj

#endif

#ifndef FZGX_TYPEDEF_Camera

#define FZGX_TYPEDEF_Camera

#endif

#ifndef FZGX_TYPEDEF_V3

#define FZGX_TYPEDEF_V3

#endif

#ifndef FZGX_TYPEDEF_GVec

#define FZGX_TYPEDEF_GVec

#endif

#ifndef FZGX_TYPEDEF_GColor

#define FZGX_TYPEDEF_GColor

#endif

#ifndef FZGX_TYPEDEF_Sig_fn_1_87610_Fn187610Object

#define FZGX_TYPEDEF_Sig_fn_1_87610_Fn187610Object

#endif

#ifndef FZGX_TYPEDEF_Sig_fn_1_87610_Fn187610Data

#define FZGX_TYPEDEF_Sig_fn_1_87610_Fn187610Data

#endif

#ifndef FZGX_TYPEDEF_GhostVec

#define FZGX_TYPEDEF_GhostVec

#endif

#ifndef FZGX_TYPEDEF_GhostDisplayState

#define FZGX_TYPEDEF_GhostDisplayState

#endif

#ifndef FZGX_TYPEDEF_GhostVec4

#define FZGX_TYPEDEF_GhostVec4

#endif

#ifndef FZGX_TYPEDEF_GhostQuat

#define FZGX_TYPEDEF_GhostQuat

#endif

#ifndef FZGX_TYPEDEF_ARQRequest

#define FZGX_TYPEDEF_ARQRequest

#endif

/* The TU owns its .bss run 0x7B180..0x7E9E8, in retail order (law 14): the explicit-zero scalars come first, in
 * definition order; the other objects follow in first-reference order. */
typedef struct Rec10 {
    u8 unk_0;
    u8 unk_1;
    u8 unk_2;
    u8 unk_3;
    s16 unk_4;
    u16 unk_6;
    u32 unk_8[2];
} Rec10;

/* Unknown retail objects: the second words of the 8-byte objects and the unread 0x7B198/0x7B1A4 words. */

u32 lbl_1_bss_7B180 = 0;

u32 lbl_1_bss_7B184 = 0;

s32 lbl_1_bss_7B188 = 0;

s32 lbl_1_bss_7B18C = 0;

u32 lbl_1_bss_7B190 = 0;

u32 lbl_1_bss_7B194 = 0;

s32 lbl_1_bss_7B198 = 0;

u32 lbl_1_bss_7B19C = 0;

s32 lbl_1_bss_7B1A0 = 0;

u32 lbl_1_bss_7B1A4 = 0;

u32 lbl_1_bss_7B1A8 = 0;

u8 lbl_1_bss_7B1AC[0x7F][0x28];

u8 lbl_1_bss_7C584[0x1FC];

f32 *lbl_1_bss_7C780[5];

f32 *lbl_1_bss_7C794[5];

f32 *lbl_1_bss_7C7A8[5];

f32 *lbl_1_bss_7C7BC[5];

u8 *lbl_1_bss_7C7D0[5];

s16 *lbl_1_bss_7C7E4[5];

u8 *lbl_1_bss_7C7F8[5];

u8 *lbl_1_bss_7C80C[5];

u16 *lbl_1_bss_7C820[5];

u8 *lbl_1_bss_7C834[5];

s32 lbl_1_bss_7C848;

u8 lbl_1_bss_7C84C[4];

u32 lbl_1_bss_7C850;

u32 lbl_1_bss_7C854;

u32 lbl_1_bss_7C858;

u32 lbl_1_bss_7C85C;

u8 lbl_1_bss_7C860[4];

Rec10 *lbl_1_bss_7C864;

u8 *lbl_1_bss_7C868;

void *lbl_1_bss_7C86C[5];

void *lbl_1_bss_7C880[5];

void *lbl_1_bss_7C894[5];

void *lbl_1_bss_7C8A8[5];

s32 lbl_1_bss_7C8BC;

s32 lbl_1_bss_7C8C0;

u32 lbl_1_bss_7C8C4;

u32 lbl_1_bss_7C8C8;

u8 lbl_1_bss_7C8CC;

u8 lbl_1_bss_7C8CD;

u8 lbl_1_bss_7C8CE;

void *lbl_1_bss_7C8D0;

u8 lbl_1_bss_7C8D4[4];

GVec lbl_1_bss_7C8D8[5];

Obj440 *lbl_1_bss_7C914[5];

void *lbl_1_bss_7C928[5];

u32 lbl_1_bss_7C93C;

u32 lbl_1_bss_7C940;

u32 lbl_1_bss_7C944;

u32 lbl_1_bss_7C948;

s32 lbl_1_bss_7C94C;

s16 lbl_1_bss_7C950[6];

s32 lbl_1_bss_7C95C[5];

Ghost7C970 lbl_1_bss_7C970;

u16 lbl_1_bss_7C980[6];

u32 lbl_1_bss_7C98C[5];

u32 lbl_1_bss_7C9A0;

u32 lbl_1_bss_7C9A4[5];

Obj1838 lbl_1_bss_7C9B8;

GMtx lbl_1_bss_7CA58[5];

GObj lbl_1_bss_7CB48[5];

char *lbl_1_data_3E3A0[8] = {"OVERTAKE", "JUMP", "ENEMYHIT", "WALLHIT", "SIDEBYSIDE", "START", "GOAL", "LAP"};

char *lbl_1_data_3E3E4[3] = {"ghost00.bin", "ghost01.bin", "ghost02.bin"};

void (*lbl_1_data_3E3F0[17])(void) = {
    fn_1_ECDFC, fn_1_ECE04, fn_1_ECF88, fn_1_EE3F4, fn_1_EEB44, fn_1_EF5DC, fn_1_EF764, fn_1_EF85C, fn_1_EF920,
    fn_1_EF978, fn_1_EFA18, fn_1_EF0A4, fn_1_EF484, fn_1_EF4F4, fn_1_EFA88, fn_1_EFA4C, fn_1_F0164};

void (*lbl_1_data_3E434[17])(void) = {
    fn_1_ECE00, fn_1_ECF68, fn_1_ED540, fn_1_EE530, fn_1_EF0A0, fn_1_EF5E0, fn_1_EF768, fn_1_EF860, fn_1_EF924,
    fn_1_EF97C, fn_1_EFA1C, fn_1_EF0A8, fn_1_EF488, fn_1_EF4F8, fn_1_EFA8C, ghost_reset, fn_1_F0168};

#if VERSION == VERSION_PAL
/* GFZP01 localises the ghost labels: EN, DE, FR, ES, IT, then the Japanese slot. */
char *lbl_1_data_3E4A4[6] = {"Original Machine", "Original Gleiter", "Machine originale", "Nave original", "Vettura Originale", "\x83\x49\x83\x8a\x83\x57\x83\x69\x83\x8b\x83\x7d\x83\x56\x83\x93"};
#else
char *lbl_1_data_3E4A4[6] = {"Original Machine", "", "", "", "", "\x83\x49\x83\x8a\x83\x57\x83\x69\x83\x8b\x83\x7d\x83\x56\x83\x93"};
#endif

#if VERSION == VERSION_PAL
char *lbl_1_data_3E4DC[6] = {"Staff Ghost", "Top-Geist", "Fant\364me des Cr\351ateurs", "Creadores", "Staff Fantasma", "\x83\x58\x83\x5e\x83\x62\x83\x74\x83\x53\x81\x5b\x83\x58\x83\x67"};
#else
char *lbl_1_data_3E4DC[6] = {"Staff Ghost", "", "", "", "", "\x83\x58\x83\x5e\x83\x62\x83\x74\x83\x53\x81\x5b\x83\x58\x83\x67"};
#endif

#if VERSION == VERSION_PAL
char *lbl_1_data_3E514[6] = {"SELECT GHOST", "AUSWAHL GEIST", "SELECTION DU FANTOME", "ELIGE UNA NAVE FANTASMA", "SELEZIONA FANTASMA", "GHOST SELECT"};
#else
char *lbl_1_data_3E514[6] = {"SELECT GHOST", "", "", "", "", "GHOST SELECT"};
#endif

s32 lbl_1_data_3E52C = -1;

s32 lbl_1_data_3E530 = -1;

s16 lbl_1_data_3E534 = -1;

s32 lbl_1_data_3E538 = -1;

s32 lbl_1_data_3E53C[30] = {
    0xC, 0x1D, 0xE, 0x17, 0x4, 0x0, 0x16, 0x1D, 0xC, 0x17, 0x16, 0x0, 0x1D, 0x1B, 0x4,
    0xF, 0x4, 0x0, 0x1D, 0x11, 0x15, 0xC, 0x14, 0x0, 0x27, 0x5, 0x1F, 0x4, 0x28, 0x1F};

u32 lbl_1_data_3E5B4[30] = {
    0x0003B3C4, 0x000382B3, 0x001382E7, 0x0013B38B, 0x0020F129, 0x00000000, 0x0010714B, 0x002192B1, 0x001230A9, 0x0021A322,
    0x0011A225, 0x00000000, 0x0022838D, 0x00218381, 0x0023B075, 0x00232128, 0x00232328, 0x00000000, 0x0023A28A, 0x00209351,
    0x00206394, 0x0023B04C, 0x0020310C, 0x00000000, 0x001062B2, 0x001260B2, 0x00206345, 0x00312110, 0x003322E4, 0x0002E37D};

void fn_1_E9680(void) {
    u32* p0;
    u32* p1;
    u32* p2;
    u32* p3;
    u32* p4;
    u32* p5;
    u32* p6;
    u32* p7;
    u32* p8;
    u32* p9;
    int i;

    fn_80008BEC(lbl_1_bss_7B1AC, 0, 0x13d8);
    fn_80008BEC(lbl_1_bss_7C584, 0, 0x1fc);

    p0 = (u32*)lbl_1_bss_7C780;
    p1 = (u32*)lbl_1_bss_7C794;
    p2 = (u32*)lbl_1_bss_7C7A8;
    p3 = (u32*)lbl_1_bss_7C7BC;
    p4 = (u32*)lbl_1_bss_7C7D0;
    p5 = (u32*)lbl_1_bss_7C7E4;
    p6 = (u32*)lbl_1_bss_7C7F8;
    p7 = (u32*)lbl_1_bss_7C80C;
    p8 = (u32*)lbl_1_bss_7C820;
    p9 = (u32*)lbl_1_bss_7C834;

    for (i = 5; i != 0; i--) {
        *p0++ = 0;
        *p1++ = 0;
        *p2++ = 0;
        *p3++ = 0;
        *p4++ = 0;
        *p5++ = 0;
        *p6++ = 0;
        *p7++ = 0;
        *p8++ = 0;
        *p9++ = 0;
    }

    lbl_1_bss_7C848 = -1;
    lbl_1_bss_7C84C[0] = 0xff;
    lbl_1_bss_7C850 = 0;
}

/* fzgx-tu: fn_1_E9770 */

void fn_1_E9770(u32 a, u32 b, u8 race_type, u8 course) {
    u8 file1[0x5C];
    u8 file2[0x5C];
    char path1[0x100];
    char path2[0x100];
    s32 size;
    int i;
    s16 mode;

    mode = lbl_1_bss_960;
    lbl_1_bss_7C854 = 0;
    lbl_1_bss_7C858 = 0;
    if ((mode != 9 || lbl_1_bss_7C848 == -1) && race_type != 2 && race_type != 10) {
        lbl_1_bss_7B188 = 0;
        return;
    }
    if (mode == 9) {
        lbl_1_bss_7C85C = ((u32)fn_80008E84(fn_1_3F8C0()));
    }
    lbl_1_bss_7C860[0] = course;
    lbl_1_bss_7B188 = 1;
    lbl_1_bss_7C864 = fn_1_4630(lbl_801A6410, 0x119400, "ghost.c", 0x229);
    lbl_1_bss_7C868 = fn_1_4630(lbl_801A6410, 0x1C200, "ghost.c", 0x22A);
    for (i = 0; i < 5; i++) {
        lbl_1_bss_7C86C[i] = 0;
        lbl_1_bss_7C880[i] = 0;
        lbl_1_bss_7C894[i] = 0;
        lbl_1_bss_7C8A8[i] = 0;
    }
    lbl_1_bss_7C8BC = 0;
    lbl_1_bss_7C8C0 = 0;
    lbl_1_bss_7C8C4 = a;
    lbl_1_bss_7C8C8 = b;
    fn_1_435C( (void *)(u32)(a));
    lbl_1_bss_7C8BC = fn_1_3F8C("GhostCalc", fn_1_E9BA8, 0, 0x1D);
    fn_1_435C( (void *)(u32)(b));
    lbl_1_bss_7C8C0 = fn_1_3F8C("GhostDisp", fn_1_E9C68, 0, 0x1A);
    lbl_1_bss_7B190 = 0;
    lbl_1_data_3E530 = -1;
    lbl_1_bss_7C8CC = 0;
    lbl_1_bss_7C8CD = 0;
    if (lbl_1_bss_7C848 >= 0) {
        lbl_1_bss_7C834[0] = fn_1_4630(lbl_801A6410, 0x3EA8, "ghost.c", 0x25E);
        sprintf(path1, "story_ghost/%s", lbl_1_data_3E3E4[lbl_1_bss_7C848]);
        OSReport("StoryGhost : %s  %d\n", path1, DVDConvertPathToEntrynum(path1));
        if (fn_1_45730(path1, file1) != 0) {
            lbl_1_bss_7C8CE++;
            size = (fn_1_45B2C(file1) + 0x1F) & ~0x1F;
            lbl_1_bss_7C8D0 = fn_1_4630(lbl_801A6410, size, "ghost.c", 0x264);
            DCFlushRange(lbl_1_bss_7C8D0, size + 0x20);
            fn_1_458A0(file1, lbl_1_bss_7C8D0, size, 0);
            fn_1_45850(file1);
            fn_1_F0508();
        }
    }
    if (lbl_1_bss_7C84C[0] != 0xFF) {
        lbl_1_bss_7C834[lbl_1_bss_7C8CE - 1] =
            fn_1_4630(lbl_801A6410, 0x3EA8, "ghost.c", 0x27A);
        sprintf(path2, "./staff_ghost/ghost%d.dat", lbl_1_bss_7C84C[0]);
        if (fn_1_45730(path2, file2) != 0) {
            size = (fn_1_45B2C(file2) + 0x1F) & ~0x1F;
            lbl_1_bss_7C8D0 = fn_1_4630(lbl_801A6410, size, "ghost.c", 0x27E);
            DCFlushRange(lbl_1_bss_7C8D0, size + 0x20);
            fn_1_458A0(file2, lbl_1_bss_7C8D0, size, 0);
            fn_1_45850(file2);
            fn_1_F0508();
        } else {
            lbl_1_bss_7C8CE--;
            fn_1_F1D8C(0);
        }
    }
    fn_1_F1A24();
    if (lbl_1_bss_7C8D4[0] != 0) {
        lbl_1_data_3E52C = 0xE;
    } else if (lbl_1_bss_7C84C[0] != 0xFF || lbl_1_bss_7C848 >= 0) {
        lbl_1_data_3E52C = 0x10;
    }
    fn_80008BEC(lbl_1_bss_7C8D8, 0, 0x3C);
    fn_80008BEC(lbl_1_bss_7C914, 0, 0x14);
    fn_80008BEC(lbl_1_bss_7C928, 0, 0x14);
    lbl_1_bss_7C93C = 0;
    lbl_1_bss_7B1A0 = 0;
    lbl_1_bss_7C940 = 1;
    lbl_1_bss_7C944 = 0;
    lbl_1_bss_7C948 = 1;
    if (lbl_1_bss_960 == 9) {
        fn_80008E84(lbl_1_bss_7C85C);
    }
    lbl_1_bss_7C94C = 1;
    lbl_1_bss_7B18C = 0;
    lbl_1_data_3E534 = -1;
}

/* fzgx-tu: fn_1_E9BA8 */

void fn_1_E9BA8(void) {
    
    s32 next;
    if ((s32)lbl_1_bss_7B188 == 0) return;
    if (fn_1_4C10() != 0) return;
    if (lbl_1_bss_960 == 9) {
        lbl_1_bss_7C85C = ((u32)fn_80008E84(fn_1_3F8C0()));
    }
    next = lbl_1_data_3E530;
    if (next >= 0) {
        lbl_1_data_3E52C = next;
        lbl_1_data_3E530 = -1;
    }
    if (lbl_1_data_3E52C >= 0) {
        lbl_1_data_3E3F0[lbl_1_data_3E52C]();
    }
    if (lbl_1_bss_960 == 9) {
        fn_80008E84(lbl_1_bss_7C85C);
    }
}

/* fzgx-tu: fn_1_E9C68 */

// Updates the active physics callback and refreshes its associated state.

void fn_1_E9C68(void) {
    u32 value;

    if ((s32)lbl_1_bss_7B188 == 0) {
        return;
    }

    if (lbl_1_bss_960 == 9) {
        value = ((u32)fn_80008E84(fn_1_3F8C0()));
        lbl_1_bss_7C85C = value;
    }

    if (lbl_1_data_3E52C >= 0) {
        lbl_1_data_3E434[lbl_1_data_3E52C]();
    }

    if (lbl_1_bss_960 == 9) {
        fn_80008E84(lbl_1_bss_7C85C);
    }
}

/* fzgx-tu: fn_1_E9CFC */

/* frees one ghost.c allocation from the game heap (fn_1_46B4) and clears its slot */

static inline void free_entry_E9CFC(void **p, int line) {
    if (*p != NULL) {
        fn_1_46B4(lbl_801A6410, (void *)(*p), "ghost.c", line);
        *p = NULL;
    }
}

/* Undoes fn_1_E9770 when the ghost state is active: frees the ghost.c heap allocations and the five slots'
 * car objects, passes the "GhostCalc"/"GhostDisp" handles from fn_1_E9770 to fn_1_426C, zeroes the 127 entries
 * at .bss 0x7B1AC and resets the state words. */
void fn_1_E9CFC(void) {
    char pcarobj_name[0x100];
    char carobj_name[0x100];
    char save_name[0x100];
    u32 i;
    u32 tick;

    if (lbl_1_bss_7B188 == 0) {
        return;
    }
    if (lbl_1_bss_960 == 9) {
        lbl_1_bss_7C85C = ((u32)fn_80008E84(fn_1_3F8C0()));
    }
    lbl_1_bss_7B188 = 0;
    free_entry_E9CFC((void **)&lbl_1_bss_7C864, 0x353);
    free_entry_E9CFC((void **)&lbl_1_bss_7C868, 0x358);
    for (i = 0; i < 5; i++) {
        lbl_1_bss_7C950[i] = -1;
        lbl_1_bss_7C95C[i] = 0;
        lbl_1_bss_7C970.unk_0[i][0] = 0;
        lbl_1_bss_7C970.unk_0[i][1] = 0;
        lbl_1_bss_7C970.unk_0[i][2] = 0;
    }
    for (i = 0; i < 5; i++) {
        if (lbl_1_bss_7C928[i] != NULL) {
            fn_1_14DBCC(lbl_1_bss_7C928[i]);
            fn_1_46B4(lbl_801A6410, (void *)(lbl_1_bss_7C928[i]), "ghost.c", 0x369);
            sprintf(pcarobj_name, "pcarobj[%d]\n", i);
            lbl_1_bss_7C928[i] = NULL;
        }
        if (lbl_1_bss_7C914[i] != NULL) {
            if (lbl_1_bss_7C914[i]->unk_324 != -1) {
                fn_1_12A734(lbl_1_bss_7C914[i]->unk_324);
                lbl_1_bss_7C914[i]->unk_324 = -1;
            }
            fn_1_7F934(lbl_1_bss_7C914[i]);
            fn_1_46B4(lbl_801A6410, (void *)(lbl_1_bss_7C914[i]), "ghost.c", 0x378);
            sprintf(carobj_name, "carobj[%d]\n", i);
            lbl_1_bss_7C914[i] = NULL;
        }
        free_entry_E9CFC((void **)&lbl_1_bss_7C86C[i], 0x381);
        free_entry_E9CFC((void **)&lbl_1_bss_7C880[i], 0x382);
        free_entry_E9CFC((void **)&lbl_1_bss_7C894[i], 0x383);
        free_entry_E9CFC((void **)&lbl_1_bss_7C8A8[i], 0x384);
        free_entry_E9CFC((void **)&lbl_1_bss_7C780[i], 0x385);
        free_entry_E9CFC((void **)&lbl_1_bss_7C794[i], 0x386);
        free_entry_E9CFC((void **)&lbl_1_bss_7C7A8[i], 0x387);
        free_entry_E9CFC((void **)&lbl_1_bss_7C7BC[i], 0x388);
        free_entry_E9CFC((void **)&lbl_1_bss_7C7D0[i], 0x389);
        free_entry_E9CFC((void **)&lbl_1_bss_7C7E4[i], 0x38A);
        free_entry_E9CFC((void **)&lbl_1_bss_7C7F8[i], 0x38B);
        free_entry_E9CFC((void **)&lbl_1_bss_7C80C[i], 0x38C);
        free_entry_E9CFC((void **)&lbl_1_bss_7C820[i], 0x38D);
        sprintf(save_name, "save_???[%d]\n", i);
        free_entry_E9CFC((void **)&lbl_1_bss_7C834[i], 0x395);
    }
    if (lbl_1_bss_6D82C != 0) {
        tick = ((u32)fn_80008E84(fn_1_3F8C0()));
        fn_80071718(lbl_1_bss_6D82C);
        lbl_1_bss_6D82C = 0;
        fn_80008E84(tick);
    }
    lbl_1_data_3E530 = -1;
    lbl_1_data_3E52C = -1;
    lbl_1_bss_7C848 = -1;
    lbl_1_bss_7C8CE = 0;
    lbl_1_bss_7C8D4[0] = 0;
    lbl_1_bss_7C944 = 0;
    lbl_1_bss_7B190 = 0;
    lbl_1_bss_7C84C[0] = 0xFF;
    if (lbl_1_bss_960 == 9) {
        fn_80008E84(lbl_1_bss_7C85C);
    }
    fn_1_435C( (void *)(u32)(lbl_1_bss_7C8C4));
    if (lbl_1_bss_7C8BC != 0) {
        fn_1_426C(lbl_1_bss_7C8BC);
    }
    fn_1_435C( (void *)(u32)(lbl_1_bss_7C8C8));
    if (lbl_1_bss_7C8C0 != 0) {
        fn_1_426C(lbl_1_bss_7C8C0);
    }
    lbl_1_bss_7C8C4 = 0;
    lbl_1_bss_7C8C8 = 0;
    lbl_1_bss_7C8BC = 0;
    lbl_1_bss_7C8C0 = 0;
    for (i = 0; i < 0x7F; i++) {
        fn_80008BEC(lbl_1_bss_7B1AC[i], 0, 0x28);
    }
    lbl_1_bss_7C94C = 1;
    lbl_1_bss_7B18C = 0;
    lbl_1_data_3E534 = -1;
}

/* fzgx-tu: fn_1_EA314 */

/* a 16-byte record of the list at .bss 0x7B180+0x16E4 */

/* the 0x440-byte object allocated per slot at +0x1794 */

/* the record fn_1_3F0D8 returns */

#ifndef FZGX_TYPEDEF_Rec3F0

#define FZGX_TYPEDEF_Rec3F0

#endif

/* the parts record fn_1_14D728 reads (sel_static_disp.c's Source, with its third index and 4 more bytes) */

#ifndef FZGX_TYPEDEF_Source

#define FZGX_TYPEDEF_Source

#endif

void fn_1_EA314(s32 arg) {
    char save1[0x100];
    char save2[0x100];
    char pcarobj[0x100];
    char carobj[0x100];
    char path[0x20];
    char name[0x20];
    Source parts;
    f32 value;
    u32 a;
    u32 b;
    u32 c;
    u32 a2;
    u32 b2;
    u32 c2;
    u8 flag;
    Rec3F0 *rec;
    u8 slot;
    u32 idx;
    u32 time;
    s32 ok;
    u8 *marks;
    u32 marked;
    u32 i;
    u32 step;
    u32 total;
    Rec10 *dst;
    u8 acc8;
    u32 kept;
    u32 slot2;
    Rec10 *recs;
    f32 acc;
    u32 last;
    u8 *p;

    if (lbl_1_bss_7B188 != 0) {
        if (lbl_1_bss_960 == 9) {
            lbl_1_bss_7C85C = fn_80008E84(fn_1_3F8C0());
        }
        lbl_1_bss_7C854 = 0;
        lbl_1_bss_7B190 = 0;
        fn_80008BEC(lbl_1_bss_7C980, 0, 10);
        fn_80008BEC(lbl_1_bss_7C8D8, 0, 0x3C);
        if (arg == 0 && lbl_1_bss_7B18C != 0 && lbl_1_bss_7C94C == 0 && lbl_1_bss_960 != 9) {
            rec = fn_1_3F0D8(0, &value, &flag);
            slot = lbl_1_bss_7C8CE;
            time = rec->unk_1E1 * 1000 + rec->unk_1E0 * 60000 + rec->unk_1E2;
            ok = 0;
            if (slot >= 5 && lbl_1_bss_7B1A0 == 0) {
                ok = 0;
            } else if (lbl_1_bss_7B1A0 == 0) {
                ok = 1;
            } else if (time < lbl_1_bss_7C98C[slot - 1] && lbl_1_bss_7B1A0 != 0) {
                ok = 1;
            }
            if (ok) {
                marked = 0;
                marks = lbl_1_bss_7C868;
                for (i = 0; i < lbl_1_bss_7C9A0; i++) {
                    if (marks[i] != 0) {
                        marked++;
                    }
                }
                total = lbl_1_bss_7C9A0 + 1;
                for (step = 1; step <= 40; total++, step++) {
                    if ((1 + marked + total / step) * 16 < 16000) {
                        break;
                    }
                }
                if (step <= 40) {
                    if (step != 1) {
                        dst = lbl_1_bss_7C864;
                        acc8 = 0;
                        kept = 0;
                        for (i = 0; i < lbl_1_bss_7C9A0; i++) {
                            if (i % step == 0 || lbl_1_bss_7C868[i] != 0) {
                                kept++;
                                *dst = lbl_1_bss_7C864[i];
                                dst->unk_0 = acc8;
                                acc8 = 0;
                                dst++;
                            }
                            acc8 += lbl_1_bss_7C864[i].unk_0;
                        }
                        for (i = 0; i < lbl_1_bss_7C9A0; i++) {
                            lbl_1_bss_7C868[i] = 0;
                        }
                        lbl_1_bss_7C9A0 = kept;
                    }
                    if (lbl_1_bss_7B1A0 != 0) {
                        lbl_1_bss_7C8CE--;
                    }
                    idx = lbl_1_bss_7C8CE;
                    if (lbl_1_bss_7C780[idx] != NULL) {
                        fn_1_46B4(lbl_801A6410, (void *)(lbl_1_bss_7C780[idx]), "ghost.c", 1089);
                        lbl_1_bss_7C780[idx] = NULL;
                    }
                    if (lbl_1_bss_7C794[idx] != NULL) {
                        fn_1_46B4(lbl_801A6410, (void *)(lbl_1_bss_7C794[idx]), "ghost.c", 1090);
                        lbl_1_bss_7C794[idx] = NULL;
                    }
                    if (lbl_1_bss_7C7A8[idx] != NULL) {
                        fn_1_46B4(lbl_801A6410, (void *)(lbl_1_bss_7C7A8[idx]), "ghost.c", 1091);
                        lbl_1_bss_7C7A8[idx] = NULL;
                    }
                    if (lbl_1_bss_7C7BC[idx] != NULL) {
                        fn_1_46B4(lbl_801A6410, (void *)(lbl_1_bss_7C7BC[idx]), "ghost.c", 1092);
                        lbl_1_bss_7C7BC[idx] = NULL;
                    }
                    if (lbl_1_bss_7C7D0[idx] != NULL) {
                        fn_1_46B4(lbl_801A6410, (void *)(lbl_1_bss_7C7D0[idx]), "ghost.c", 1093);
                        lbl_1_bss_7C7D0[idx] = NULL;
                    }
                    if (lbl_1_bss_7C7E4[idx] != NULL) {
                        fn_1_46B4(lbl_801A6410, (void *)(lbl_1_bss_7C7E4[idx]), "ghost.c", 1094);
                        lbl_1_bss_7C7E4[idx] = NULL;
                    }
                    if (lbl_1_bss_7C7F8[idx] != NULL) {
                        fn_1_46B4(lbl_801A6410, (void *)(lbl_1_bss_7C7F8[idx]), "ghost.c", 1095);
                        lbl_1_bss_7C7F8[idx] = NULL;
                    }
                    if (lbl_1_bss_7C80C[idx] != NULL) {
                        fn_1_46B4(lbl_801A6410, (void *)(lbl_1_bss_7C80C[idx]), "ghost.c", 1096);
                        lbl_1_bss_7C80C[idx] = NULL;
                    }
                    if (lbl_1_bss_7C820[idx] != NULL) {
                        fn_1_46B4(lbl_801A6410, (void *)(lbl_1_bss_7C820[idx]), "ghost.c", 1097);
                        lbl_1_bss_7C820[idx] = NULL;
                    }
                    sprintf(save1, "save_???[%d]\n", idx);
                    lbl_1_bss_7C9A4[idx] = lbl_1_bss_7C9A0;
                    lbl_1_bss_7C794[idx] = fn_1_4630(lbl_801A6410, lbl_1_bss_7C9A4[idx] * 4, "ghost.c", 1105);
                    lbl_1_bss_7C7A8[idx] = fn_1_4630(lbl_801A6410, lbl_1_bss_7C9A4[idx] * 4, "ghost.c", 1106);
                    lbl_1_bss_7C7BC[idx] = fn_1_4630(lbl_801A6410, lbl_1_bss_7C9A4[idx] * 4, "ghost.c", 1107);
                    lbl_1_bss_7C780[idx] = fn_1_4630(lbl_801A6410, lbl_1_bss_7C9A4[idx] * 4, "ghost.c", 1108);
                    lbl_1_bss_7C7D0[idx] = fn_1_4630(lbl_801A6410, lbl_1_bss_7C9A4[idx], "ghost.c", 1109);
                    lbl_1_bss_7C7E4[idx] = fn_1_4630(lbl_801A6410, lbl_1_bss_7C9A4[idx] * 2, "ghost.c", 1110);
                    lbl_1_bss_7C7F8[idx] = fn_1_4630(lbl_801A6410, lbl_1_bss_7C9A4[idx], "ghost.c", 1111);
                    lbl_1_bss_7C80C[idx] = fn_1_4630(lbl_801A6410, lbl_1_bss_7C9A4[idx], "ghost.c", 1112);
                    lbl_1_bss_7C820[idx] = fn_1_4630(lbl_801A6410, lbl_1_bss_7C9A4[idx] * 2, "ghost.c", 1113);
                    sprintf(save2, "save_???[%d]\n", idx);

                    slot2 = lbl_1_bss_7C8CE;
                    recs = lbl_1_bss_7C864;
                    acc = 0.0f;
                    for (i = 0; i < lbl_1_bss_7C9A4[slot2] - 1; i++) {
                        lbl_1_bss_7C780[slot2][i] = acc;
                        fn_1_F18C0(recs[i].unk_8, &a, &b, &c);
                        lbl_1_bss_7C794[slot2][i] = fn_1_F1650(&a);
                        lbl_1_bss_7C7A8[slot2][i] = fn_1_F1650(&b);
                        lbl_1_bss_7C7BC[slot2][i] = fn_1_F1650(&c);
                        lbl_1_bss_7C7D0[slot2][i] = recs[i].unk_2;
                        lbl_1_bss_7C7E4[slot2][i] = recs[i].unk_4;
                        lbl_1_bss_7C7F8[slot2][i] = recs[i].unk_3;
                        lbl_1_bss_7C80C[slot2][i] = recs[i].unk_1;
                        lbl_1_bss_7C820[slot2][i] = recs[i].unk_6;
                        acc += recs[i + 1].unk_0;
                    }
                    last = lbl_1_bss_7C9A4[slot2] - 1;
                    lbl_1_bss_7C780[slot2][last] = acc;
                    fn_1_F18C0(recs[last].unk_8, &a2, &b2, &c2);
                    lbl_1_bss_7C794[slot2][last] = fn_1_F1650(&a2);
                    lbl_1_bss_7C7A8[slot2][last] = fn_1_F1650(&b2);
                    lbl_1_bss_7C7BC[slot2][last] = fn_1_F1650(&c2);
                    lbl_1_bss_7C7D0[slot2][last] = recs[last].unk_2;
                    lbl_1_bss_7C7E4[slot2][last] = recs[last].unk_4;
                    lbl_1_bss_7C7F8[slot2][last] = recs[last].unk_3;
                    lbl_1_bss_7C80C[slot2][last] = recs[last].unk_1;
                    lbl_1_bss_7C820[slot2][last] = recs[last].unk_6;
                    lbl_1_bss_7C98C[slot2] = rec->unk_1E1 * 1000 + rec->unk_1E0 * 60000 + rec->unk_1E2;
                    lbl_1_bss_7C950[slot2] = lbl_1_data_3E534;
                    if (lbl_1_data_3E534 >= 41 && lbl_1_data_3E534 < 58) {
                        p = fn_1_36AD0();
                        lbl_1_bss_7C95C[slot2] = 1;
                        lbl_1_bss_7C970.unk_0[slot2][0] = p[0x81A4];
                        lbl_1_bss_7C970.unk_0[slot2][1] = p[0x81AC];
                        lbl_1_bss_7C970.unk_0[slot2][2] = p[0x81B4];
                    } else {
                        lbl_1_bss_7C95C[slot2] = 0;
                    }
                    if (lbl_1_bss_7C834[slot2] == NULL) {
                        lbl_1_bss_7C834[slot2] = fn_1_4630(lbl_801A6410, 16040, "ghost.c", 1189);
                    }
                    lbl_1_bss_7C834[slot2][0x24] = rec->unk_1E0;
                    lbl_1_bss_7C834[slot2][0x25] = rec->unk_1E1;
                    *(u16 *)(lbl_1_bss_7C834[slot2] + 0x26) = rec->unk_1E2;
                    lbl_1_bss_7B1A0 = 1;
                    lbl_1_bss_7C8CE++;
                    fn_1_F0168();
                }
            }
        }
        for (i = 0; i < lbl_1_bss_7C8CE; i++) {
            if (lbl_1_bss_7C95C[i] != 0) {
                if (lbl_1_bss_7C928[i] != NULL) {
                    continue;
                }
                lbl_1_bss_7C928[i] = fn_1_4630(lbl_801A6410, 0xA20, "ghost.c", 1245);
                DCInvalidateRange(lbl_1_bss_7C928[i], 0xA20);
                sprintf(pcarobj, "pcarobj[%d]\n", i);
                if (lbl_1_bss_7C8CE <= 1) {
                    parts.unk_8 = 1;
                } else if (lbl_1_bss_7C8CE <= 3) {
                    parts.unk_8 = 2;
                } else {
                    parts.unk_8 = 4;
                }
                parts.unk_0[0] = lbl_1_bss_7C970.unk_0[i][0];
                parts.unk_0[1] = lbl_1_bss_7C970.unk_0[i][1];
                parts.unk_0[2] = lbl_1_bss_7C970.unk_0[i][2];
                fn_80006E10("vehicle_parts/");
                fn_1_14D728(&parts, lbl_1_bss_7C928[i]);
                fn_80006E10("..");
                lbl_1_bss_7C914[i] = fn_1_4630(lbl_801A6410, 0x440, "ghost.c", 1268);
                if (lbl_1_bss_7C8CE <= 1) {
                    lbl_1_bss_7C914[i]->unk_3BA = 0;
                } else if (lbl_1_bss_7C8CE <= 3) {
                    lbl_1_bss_7C914[i]->unk_3BA = 1;
                } else {
                    lbl_1_bss_7C914[i]->unk_3BA = 2;
                }
                lbl_1_bss_7C914[i]->unk_3A0 = lbl_1_bss_7C928[i];
                lbl_1_bss_7C914[i]->flags = 0x4000000;
                lbl_1_bss_7C914[i]->unk_324 = -1;
            } else {
                if (lbl_1_bss_7C914[i] != NULL) {
                    continue;
                }
                lbl_1_bss_7C914[i] = fn_1_4630(lbl_801A6410, 0x440, "ghost.c", 1284);
                DCInvalidateRange(lbl_1_bss_7C914[i], 0x440);
                sprintf(carobj, "carobj[%d]\n", i);
                fn_1_80058(lbl_1_bss_7C950[i], &lbl_1_bss_7C9B8);
                if (lbl_1_bss_7C8CE <= 1) {
                    lbl_1_bss_7C914[i]->unk_3BA = 0;
                    fn_1_80130(lbl_1_bss_7C950[i], &lbl_1_bss_7C9B8);
                    lbl_1_bss_7C9B8.unk_4 = 1;
                } else if (lbl_1_bss_7C8CE <= 3) {
                    lbl_1_bss_7C914[i]->unk_3BA = 1;
                    fn_1_800C4(lbl_1_bss_7C950[i], &lbl_1_bss_7C9B8);
                    lbl_1_bss_7C9B8.unk_4 = 2;
                } else {
                    lbl_1_bss_7C914[i]->unk_3BA = 2;
                    fn_1_80130(lbl_1_bss_7C950[i], &lbl_1_bss_7C9B8);
                    lbl_1_bss_7C9B8.unk_4 = 4;
                }
                lbl_1_bss_7C9B8.unk_0 = i;
                DCFlushRange(lbl_1_bss_7C914[i], 0x460);
                fn_1_7F518(lbl_1_bss_7C9B8.unk_2, name, 0);
                if (lbl_1_bss_7C914[i]->unk_3BA == 1) {
                    sprintf(path, "vehicle/%s_e.arc.lz", name);
                } else {
                    sprintf(path, "vehicle/%s_p.arc.lz", name);
                }
                lbl_1_bss_7C914[i]->unk_324 = fn_1_12A350(path, 1);
                fn_1_12A2B8(1);
                fn_1_12A2D0(lbl_1_bss_7C914[i]->unk_324);
                fn_1_12AB38("vehicle/");
                fn_1_80294(&lbl_1_bss_7C9B8, lbl_1_bss_7C914[i], 1);
                fn_1_12AB38("..");
                fn_1_12A2B8(0);
                if (lbl_1_bss_7C914[i]->unk_324 != -1) {
                    fn_1_12A734(lbl_1_bss_7C914[i]->unk_324);
                    lbl_1_bss_7C914[i]->unk_324 = -1;
                }
                lbl_1_bss_7C940 = 1;
                lbl_1_bss_7C914[i]->unk_3A0 = NULL;
                lbl_1_bss_7C914[i]->flags = 0;
            }
            lbl_1_bss_7C914[i]->unk_3A4 = 0;
        }
        for (i = 0; i < 5; i++) {
            fn_80008BEC(&lbl_1_bss_7CA58[i], 0, 0x30);
        }
        for (i = 0; i < lbl_1_bss_7C8CE; i++) {
            fn_1_984F0(&lbl_1_bss_7CB48[i]);
        }
        lbl_1_data_3E530 = 0;
        lbl_1_data_3E52C = 0;
        if (lbl_1_bss_960 == 9) {
            fn_80008E84(lbl_1_bss_7C85C);
        }
    }
}

/* fzgx-tu: fn_1_EB074 */

void fn_1_EB074(u32 value) {
    lbl_1_bss_7C94C = value;
}

/* fzgx-tu: fn_1_EB080 */

// Preserve the previous mode when switching to mode 11, then update the active mode.

void fn_1_EB080(int mode) {
    u32* state = (u32*)"OVERTAKE";

    if ((int)lbl_1_bss_7B188 == 0) {
        return;
    }

    if (mode == 11) {
        state[(0x1e0 + GHOST_DATA_GROWTH) / 4] = state[(0x1d4 + GHOST_DATA_GROWTH) / 4];
    }

    state[(0x1d8 + GHOST_DATA_GROWTH) / 4] = mode;
}

/* fzgx-tu: fn_1_EB0B0 */

int fn_1_EB0B0(void) {
    return (lbl_1_bss_7B188 != 0) ? lbl_1_bss_7C8CE : 0;
}

/* fzgx-tu: fn_1_EB0D8 */

/* begin rel/main_rel/globals.h (deltawave784/fzgx, CC0) */

/* end rel/main_rel/globals.h */

/* begin rel/main_rel/phys.h (deltawave784/fzgx, CC0) */

#ifndef REL_MAIN_REL_PHYS_H

#define REL_MAIN_REL_PHYS_H

/* rel/main_rel/globals.h: inlined above */

// Generated by `fzgx headers --module main_rel --tu phys.c`: globals of phys.c (referenced by its

// functions or living in its .data block), layouts recovered from every access in the module.

// lbl_1_bss_7B188: .bss size 0x8, 6 refs from phys.c

// lbl_1_data_3E52C: .data size 0x4, 5 refs from phys.c (own data block)

// "OVERTAKE": .data size 0xC, 5 refs from phys.c (own data block)

// lbl_1_data_3DC98: .data size 0x6, 4 refs from phys.c

// (*((fn_1_EB0D8_Obj_1_data_3E184 *)&lbl_1_data_3E184)): .data size 0xC, 3 refs from phys.c (own data block)

// lbl_1_data_3DDB4: .data size 0x88, 3 refs from phys.c (own data block)

// (*((fn_1_EB0D8_Obj_1_bss_7C85C *)&lbl_1_bss_7C85C)): .bss size 0x71, 2 refs from phys.c

// lbl_1_data_3E538: .data size 0x4, 2 refs from phys.c (own data block)

// lbl_1_data_3E5B4: .data size 0x78, 2 refs from phys.c (own data block)

// lbl_1_data_3E434: .data size 0x44, 1 refs from phys.c (own data block)

// lbl_1_data_3DE3C: .data size 0x4, 1 refs from phys.c (own data block)

// lbl_1_data_3E530: .data size 0x8, 1 refs from phys.c (own data block)

// lbl_1_data_3E53C: .data size 0x78, 1 refs from phys.c (own data block)

// lbl_1_data_3E190: .data size 0x7, 1 refs from phys.c (own data block)

// lbl_1_data_3E154: .data size 0xC, 1 refs from phys.c (own data block)

// lbl_1_data_3E160: .data size 0x24, 1 refs from phys.c (own data block)

// lbl_1_data_3E150: .data size 0x4, 1 refs from phys.c (own data block)

// lbl_1_data_3DE40: .data size 0x128, 1 refs from phys.c (own data block)

#endif  // REL_MAIN_REL_PHYS_H

/* end rel/main_rel/phys.h */

/* begin game/main_rel/phys_types.h (deltawave784/fzgx, CC0) */

#ifndef GAME_MAIN_REL_PHYS_TYPES_H

#define GAME_MAIN_REL_PHYS_TYPES_H

// Types (and the externs that name them) of phys.c, hoisted out of its prologue so that

// a block can compile standalone and under the prologue. Hand-owned (librarian).

/* rel/main_rel/globals.h: inlined above */

/* rel/main_rel/phys.h: inlined above */

#ifndef FZGX_TYPEDEF_Sig_fn_1_8D168_Fn1_8D168State

#define FZGX_TYPEDEF_Sig_fn_1_8D168_Fn1_8D168State

#endif

#ifndef FZGX_TYPEDEF_LocalStruct

#define FZGX_TYPEDEF_LocalStruct

#endif

#ifndef FZGX_TYPEDEF_E573CObj

#define FZGX_TYPEDEF_E573CObj

#endif

#ifndef FZGX_TYPEDEF_Camera

#define FZGX_TYPEDEF_Camera

#endif

#endif  // GAME_MAIN_REL_PHYS_TYPES_H

/* end game/main_rel/phys_types.h */

void *fn_1_EB0D8(u32 i) {
    u32 n;
    u32 c;
    u32 d;
    if (lbl_1_bss_7B188 == 0) {
        return 0;
    }
    if (lbl_1_bss_7C914[i] == 0 && lbl_1_bss_7C928[i] == 0) {
        return 0;
    }
    n = lbl_1_bss_7C980[i];
    if (n <= 1 || lbl_1_bss_7C780[i][lbl_1_bss_7C9A4[i] - 1] <= n) {
        return 0;
    }
    if (lbl_1_bss_7B1A0 != 0 && lbl_1_bss_7C84C[0] != 255) {
        c = lbl_1_bss_7C8CE;
        d = c - 2;
        if (i == d) {
            return &lbl_1_bss_7C8D8[(c - 1)];
        }
        if (i == c - 1) {
            return &lbl_1_bss_7C8D8[d];
        }
        return &lbl_1_bss_7C8D8[i];
    }
    return &lbl_1_bss_7C8D8[i];
}

/* fzgx-tu: fn_1_EB200 */

// Return whether the active state is one of the physics states.

int fn_1_EB200(void) {
    if ((s32)lbl_1_bss_7B188 == 0) {
        return 0;
    }

    if (lbl_1_data_3E52C == 14 ||
        lbl_1_data_3E52C == 16 ||
        lbl_1_data_3E52C == 15) {
        return 1;
    }

    return 0;
}

/* fzgx-tu: fn_1_EB248 */

// Return whether the current state is one of the supported race states.

int fn_1_EB248(void) {
    if ((s32)lbl_1_bss_7B188 == 0) {
        return 0;
    }

    {
        s32 state = lbl_1_data_3E52C;

        if ((u32)(state - 9) <= 4 ||
            (u32)(state - 5) <= 2 ||
            state == 8) {
            return 1;
        }
    }

    return 0;
}

/* fzgx-tu: fn_1_EB29C */

// Reset the per-track physics state table.

void fn_1_EB29C(void) {
    lbl_1_bss_7C84C[0] = 0xFF;
    lbl_1_bss_7C8CE = 0;
    lbl_1_bss_7C8D4[0] = 0;
    lbl_1_bss_7C950[0] = -1;
    lbl_1_bss_7C95C[0] = 0;
    lbl_1_bss_7C970.unk_0[0][0] = 0;
    lbl_1_bss_7C970.unk_0[0][1] = 0;
    lbl_1_bss_7C970.unk_0[0][2] = 0;
    lbl_1_bss_7C950[1] = -1;
    lbl_1_bss_7C95C[1] = 0;
    lbl_1_bss_7C970.unk_0[1][0] = 0;
    lbl_1_bss_7C970.unk_0[1][1] = 0;
    lbl_1_bss_7C970.unk_0[1][2] = 0;
    lbl_1_bss_7C950[2] = -1;
    lbl_1_bss_7C95C[2] = 0;
    lbl_1_bss_7C970.unk_0[2][0] = 0;
    lbl_1_bss_7C970.unk_0[2][1] = 0;
    lbl_1_bss_7C970.unk_0[2][2] = 0;
    lbl_1_bss_7C950[3] = -1;
    lbl_1_bss_7C95C[3] = 0;
    lbl_1_bss_7C970.unk_0[3][0] = 0;
    lbl_1_bss_7C970.unk_0[3][1] = 0;
    lbl_1_bss_7C970.unk_0[3][2] = 0;
    lbl_1_bss_7C950[4] = -1;
    lbl_1_bss_7C95C[4] = 0;
    lbl_1_bss_7C970.unk_0[4][0] = 0;
    lbl_1_bss_7C970.unk_0[4][1] = 0;
    lbl_1_bss_7C970.unk_0[4][2] = 0;
}

/* Retail .data after the group's literals: strings that later functions of this TU use. */

#pragma explicit_zero_data on

#pragma explicit_zero_data reset

#pragma explicit_zero_data on

#pragma explicit_zero_data reset

#pragma explicit_zero_data on

#pragma explicit_zero_data reset

#undef FZGX_TYPEDEF_Vec3
#undef FZGX_TYPEDEF_FnObject
#undef FZGX_TYPEDEF_GhostObject
#undef FZGX_TYPEDEF_Rec3F0
#undef FZGX_TYPEDEF_GhostPlayer
#undef FZGX_TYPEDEF_Source
#undef FZGX_TYPEDEF_Sig_fn_1_8D168_Fn1_8D168State
#undef FZGX_TYPEDEF_LocalStruct
#undef FZGX_TYPEDEF_E573CObj
#undef FZGX_TYPEDEF_Camera
#undef FZGX_TYPEDEF_V3
#undef FZGX_TYPEDEF_GVec
#undef FZGX_TYPEDEF_GColor
#undef FZGX_TYPEDEF_Sig_fn_1_87610_Fn187610Object
#undef FZGX_TYPEDEF_Sig_fn_1_87610_Fn187610Data
#undef FZGX_TYPEDEF_GhostVec
#undef FZGX_TYPEDEF_GhostDisplayState
#undef FZGX_TYPEDEF_GhostVec4
#undef FZGX_TYPEDEF_GhostQuat
#undef FZGX_TYPEDEF_ARQRequest
#undef REL_MAIN_REL_PHYS_H
#undef GAME_MAIN_REL_PHYS_TYPES_H

/* WARNING: compiler-diff device, not original code. MWCC emits uninitialised .bss objects in first-use order;
 * retail places the record-flag words lbl_1_bss_7E9E8 before every object fn_1_EB330 touches, although the first
 * retail function that uses them is fn_1_F1D60. A function the linker stripped (it is compiled where it is
 * defined) must have touched them here; this stub stands in for it and is stripped too (strip_allow.txt). */
static void ghost_probe_7E9E8(void) { lbl_1_bss_7E9E8[0] = 0; }

/* fzgx-tu: fn_1_EB330 */


void fn_1_EB330(void) {
    
    u8 *entry = &lbl_1_bss_7C584[0];
    s32 i;
    u8 local[0x2c];

    for (i = 0; i < 0x7f; i++, entry += 4) {
        if (*(u32 *)entry != 0) {
            fn_1_46B4(lbl_801A6410, (void *)(*(u32 *)entry), (const char *)"ghost.c", 0x626);
        }
    }

    lbl_1_bss_7E9F8 = -1;
    (*(GV_EB330_fzgx_obj_lbl_1_bss_7B1A4 *)&lbl_1_bss_7B1A4) = 1;
    fn_80008BEC(&lbl_1_bss_7B1AC[0][0], 0, 0x13d8);
    fn_80008BEC(&lbl_1_bss_7C584[0], 0, 0x1fc);

    if (fn_1_B7E98(0) == 0 && fn_1_B7E98(1) == 0) {
        lbl_1_bss_7E9FC = 0;
        return;
    }

    fn_1_B9C0C();
    fn_1_B9BE0();
    fn_80008BEC(local, 0, 0x24);
    fn_80008BEC(&lbl_1_bss_77380, 0, 0x30);
    local[0] = 2;
    *(void **)(local + 0xc) = &lbl_1_bss_77380;
    *(u32 *)(local + 0x20) = 4;

    if (fn_1_B7E98(0) != 0 && fn_1_B7E98(1) != 0) {
        fn_1_AA6D8(4, 2, local);
    } else {
        fn_1_AA6D8(4, 4, local);
    }

    lbl_1_bss_7E9FC = 1;
    lbl_1_bss_7EA00 = 0;
    fn_1_F1D70();
    lbl_1_bss_7EA04 = 0x14;
    lbl_1_bss_7EA08 = 0;
    lbl_1_bss_7EA0C = 0;
    lbl_1_bss_7EA10 = 0;
}

/* fzgx-tu: fn_1_EB4BC */


s32 fn_1_EB4BC(void) {
	s32 j;
	s32 count;
	Entry_28 tmp;
	void* tmpbuf;
	s32 i;

	if (fn_1_B7C00() != 0) {
		return 1;
	}

	if (lbl_1_bss_7E9FC == 0) {
		return 0;
	}

	if (fn_1_B7CD4() == 0) {
		OSReport((const char*)(u8 *)"result_code: %d\n", fn_1_B7C5C());
		lbl_1_bss_7E9FC = 0;
		return 1;
	}

	for (i = 0; i < 127; i++) {
		if ((*((i) + lbl_1_bss_77380)).unk_24 != 0 && lbl_1_bss_77380[i].unk_2C != 0) {
			void* src = (*((i) + lbl_1_bss_77380)).unk_2C;
			void* buf;

			fn_80008BA8(&(*(GV_EB4BC_fzgx_obj_lbl_1_bss_7B1AC *)&lbl_1_bss_7B1AC)[i], src, 0x28);

			if ((*((i) + (*(GV_EB4BC_fzgx_obj_lbl_1_bss_7C584 *)&lbl_1_bss_7C584))) != 0) {
				fn_1_46B4(lbl_801A6410, (void *)((*((i) + (*(GV_EB4BC_fzgx_obj_lbl_1_bss_7C584 *)&lbl_1_bss_7C584)))), (const char *)((u8 *)"ghost.c"), 0x67c);
			}

			buf = fn_1_4630(lbl_801A6410, 0x3e80, (const char *)((u8 *)"ghost.c"), 0x67e);
			fn_80008BA8(buf, (u8*)src + 0x28, 0x3e80);
			fn_1_46B4(lbl_801A6410, (void *)((*((i) + lbl_1_bss_77380)).unk_2C), (const char *)((u8 *)"ghost.c"), 0x682);
			(*((i) + lbl_1_bss_77380)).unk_2C = 0;

			(*(GV_EB4BC_fzgx_obj_lbl_1_bss_7C584 *)&lbl_1_bss_7C584)[i] = fn_1_4630(lbl_801A6410, 0x3e80, (const char *)((u8 *)"ghost.c"), 0x685);
			fn_80008BA8((*((i) + (*(GV_EB4BC_fzgx_obj_lbl_1_bss_7C584 *)&lbl_1_bss_7C584))), buf, 0x3e80);
			fn_1_46B4(lbl_801A6410, (void *)buf, (const char *)((u8 *)"ghost.c"), 0x689);
		} else {
			fn_80008BEC(&(*(GV_EB4BC_fzgx_obj_lbl_1_bss_7B1AC *)&lbl_1_bss_7B1AC)[i], 0, 0x28);
			(*(GV_EB4BC_fzgx_obj_lbl_1_bss_7C584 *)&lbl_1_bss_7C584)[i] = 0;
		}
	}

	count = 0;
	for (i = 0; i < 127; i++) {
		if ((*((i) + (*(GV_EB4BC_fzgx_obj_lbl_1_bss_7C584 *)&lbl_1_bss_7C584))) != 0) {
			count++;
		}
	}

	for (i = 0; i < count - 1; i++) {
		for (j = i; j < count; j++) {
			if ((((*((i) + (*(GV_EB4BC_fzgx_obj_lbl_1_bss_7B1AC *)&lbl_1_bss_7B1AC))).unk_26) + (((*((i) + (*(GV_EB4BC_fzgx_obj_lbl_1_bss_7B1AC *)&lbl_1_bss_7B1AC))).unk_25 * 1000) + ((*((i) + (*(GV_EB4BC_fzgx_obj_lbl_1_bss_7B1AC *)&lbl_1_bss_7B1AC))).unk_24 * 60000))) >
				((((*((j) + (*(GV_EB4BC_fzgx_obj_lbl_1_bss_7B1AC *)&lbl_1_bss_7B1AC))).unk_25 * 1000) + (60000 * (*((j) + (*(GV_EB4BC_fzgx_obj_lbl_1_bss_7B1AC *)&lbl_1_bss_7B1AC))).unk_24)) + ((*((j) + (*(GV_EB4BC_fzgx_obj_lbl_1_bss_7B1AC *)&lbl_1_bss_7B1AC))).unk_26))) {
				tmp = (*((i) + (*(GV_EB4BC_fzgx_obj_lbl_1_bss_7B1AC *)&lbl_1_bss_7B1AC)));
				(*(GV_EB4BC_fzgx_obj_lbl_1_bss_7B1AC *)&lbl_1_bss_7B1AC)[i] = (*((j) + (*(GV_EB4BC_fzgx_obj_lbl_1_bss_7B1AC *)&lbl_1_bss_7B1AC)));
				(*(GV_EB4BC_fzgx_obj_lbl_1_bss_7B1AC *)&lbl_1_bss_7B1AC)[j] = tmp;

				tmpbuf = (*((i) + (*(GV_EB4BC_fzgx_obj_lbl_1_bss_7C584 *)&lbl_1_bss_7C584)));
				(*(GV_EB4BC_fzgx_obj_lbl_1_bss_7C584 *)&lbl_1_bss_7C584)[i] = (*((j) + (*(GV_EB4BC_fzgx_obj_lbl_1_bss_7C584 *)&lbl_1_bss_7C584)));
				(*(GV_EB4BC_fzgx_obj_lbl_1_bss_7C584 *)&lbl_1_bss_7C584)[j] = tmpbuf;
			}
		}
	}

	lbl_1_bss_7E9FC = 0;
	return 1;
}

#ifndef FZGX_TYPEDEF_Vec3

#define FZGX_TYPEDEF_Vec3

#endif

#ifndef FZGX_TYPEDEF_FnObject

#define FZGX_TYPEDEF_FnObject

#endif

#ifndef FZGX_TYPEDEF_GhostObject

#define FZGX_TYPEDEF_GhostObject

#endif

#ifndef FZGX_TYPEDEF_Rec3F0

#define FZGX_TYPEDEF_Rec3F0

#endif

#ifndef FZGX_TYPEDEF_GhostPlayer

#define FZGX_TYPEDEF_GhostPlayer

#endif

#ifndef FZGX_TYPEDEF_Source

#define FZGX_TYPEDEF_Source

#endif

#ifndef FZGX_TYPEDEF_Sig_fn_1_8D168_Fn1_8D168State

#define FZGX_TYPEDEF_Sig_fn_1_8D168_Fn1_8D168State

#endif

#ifndef FZGX_TYPEDEF_LocalStruct

#define FZGX_TYPEDEF_LocalStruct

#endif

#ifndef FZGX_TYPEDEF_E573CObj

#define FZGX_TYPEDEF_E573CObj

#endif

#ifndef FZGX_TYPEDEF_Camera

#define FZGX_TYPEDEF_Camera

#endif

#ifndef FZGX_TYPEDEF_V3

#define FZGX_TYPEDEF_V3

#endif

#ifndef FZGX_TYPEDEF_GVec

#define FZGX_TYPEDEF_GVec

#endif

#ifndef FZGX_TYPEDEF_GColor

#define FZGX_TYPEDEF_GColor

#endif

#ifndef FZGX_TYPEDEF_Sig_fn_1_87610_Fn187610Object

#define FZGX_TYPEDEF_Sig_fn_1_87610_Fn187610Object

#endif

#ifndef FZGX_TYPEDEF_Sig_fn_1_87610_Fn187610Data

#define FZGX_TYPEDEF_Sig_fn_1_87610_Fn187610Data

#endif

#ifndef FZGX_TYPEDEF_GhostVec

#define FZGX_TYPEDEF_GhostVec

#endif

#ifndef FZGX_TYPEDEF_GhostDisplayState

#define FZGX_TYPEDEF_GhostDisplayState

#endif

#ifndef FZGX_TYPEDEF_GhostVec4

#define FZGX_TYPEDEF_GhostVec4

#endif

#ifndef FZGX_TYPEDEF_GhostQuat

#define FZGX_TYPEDEF_GhostQuat

#endif

#ifndef FZGX_TYPEDEF_ARQRequest

#define FZGX_TYPEDEF_ARQRequest

#endif

/* fzgx-tu: fn_1_EB85C */

int fn_1_EB85C(void) {
    int result;
    fn_1_EB85C_GhostEntry *entry;
    int i;

    if (fn_1_B7C00() != 0) {
        return 0;
    }

    if ((s32)lbl_1_bss_7B1A4 == 0) {
        return 0;
    }

    result = fn_1_F21B8(lbl_1_bss_8B3A0.unk_90) != 0;
    entry = (fn_1_EB85C_GhostEntry *)&lbl_1_bss_7B1AC;
    for (i = 0; i < 0x7f; i++) {
        if (lbl_1_bss_8B3A0.unk_90 == entry[i].unk_1) {
            result++;
        }
    }

    return result;
}

#undef FZGX_TYPEDEF_Vec3
#undef FZGX_TYPEDEF_FnObject
#undef FZGX_TYPEDEF_GhostObject
#undef FZGX_TYPEDEF_Rec3F0
#undef FZGX_TYPEDEF_GhostPlayer
#undef FZGX_TYPEDEF_Source
#undef FZGX_TYPEDEF_Sig_fn_1_8D168_Fn1_8D168State
#undef FZGX_TYPEDEF_LocalStruct
#undef FZGX_TYPEDEF_E573CObj
#undef FZGX_TYPEDEF_Camera
#undef FZGX_TYPEDEF_V3
#undef FZGX_TYPEDEF_GVec
#undef FZGX_TYPEDEF_GColor
#undef FZGX_TYPEDEF_Sig_fn_1_87610_Fn187610Object
#undef FZGX_TYPEDEF_Sig_fn_1_87610_Fn187610Data
#undef FZGX_TYPEDEF_GhostVec
#undef FZGX_TYPEDEF_GhostDisplayState
#undef FZGX_TYPEDEF_GhostVec4
#undef FZGX_TYPEDEF_GhostQuat
#undef FZGX_TYPEDEF_ARQRequest

/* fzgx-tu: fn_1_EB8F4 */

#define PANEL_COLOR(x) (*(const PanelColor *)&(x))


#define PF(p,o) ((p).floats[(o)/4])

#define PW(p,o) ((p).words[(o)/4])

#define PH(p,o) ((p).shorts[(o)/2])

#define PC(p,o) ((p).colors[(o)/4])

#define PB(p,o) (*((u8 *)&(p)+(o)))

#pragma fp_contract off


void fn_1_EB8F4(void)
{
    DrawPacket arrow;
    DrawPacket selection;
    DrawPacket badge;
    char name[32];
    PanelColor panelColor;
    PanelColor selectionColor;
    PanelColor staffOnColor;
    PanelColor staffOffColor;
    PanelColor badgeColor;
    PanelColor ghostOnColor;
    PanelColor ghostOffColor;
    s16 courseA;
    s16 courseB;
    u32 count;
    u32 current;
    u32 shown;
    u8 hasStaff;
    u32 row;
    u32 i;
    u32 matches;
    u32 index;
    u32 marked;
    u32 courseIndex;
    u32 height;
    s32 oldTimer;
    s32 cursor;
    f32 t;
    f64 pulse;
    u8 *entry;

    panelColor = (PanelColor){0xFF, 0xFF, 0xFF, 0xFF};
    if (fn_1_B7C00()) return;
    if (((*(GV_EB8F4_fzgx_obj_lbl_1_bss_7B1A4 *)&lbl_1_bss_7B1A4)) == 0) return;
    if (fn_1_B7E98(0) == 0 && fn_1_B7E98(1) == 0) {
        fn_1_EC910();
        return;
    }
    if (lbl_1_bss_8B3A0.unk_90 != (lbl_1_bss_7E9F8)) {
        lbl_1_bss_7E9F8 = lbl_1_bss_8B3A0.unk_90;
        lbl_1_bss_7EA00 = 0;
        fn_1_F1D70();
        lbl_1_bss_7EA10 = 0;
    }
    {
        u32 padB, padA;
        if (((padA = lbl_1_bss_9F8[0].repeat.buttons) & 1) || ((padB = lbl_1_bss_9F8[0].repeat.analog) & 1) ||
            ((padA >> 1) & 1) || ((padB >> 1) & 1) || ((lbl_1_bss_9F8[0].pressed.buttons >> 9) & 1)) {
            lbl_1_bss_7EA00 = 0;
            fn_1_F1D70();
            lbl_1_bss_7EA10 = 0;
        }
    }
    if (fn_1_F21B8(lbl_1_bss_8B3A0.unk_90)) {
        hasStaff = 1;
        count = 1;
    } else {
        hasStaff = 0;
        count = 0;
    }
    if (((*(GV_EB8F4_fzgx_obj_lbl_1_bss_7B1A4 *)&lbl_1_bss_7B1A4)) != 0) {
        for (i = 0; i < 127; i++) {
            if (lbl_1_bss_8B3A0.unk_90 == ((GhostRow *)(&lbl_1_bss_7B1AC[0][0]))[i].course) count++;
        }
    }
    if (count == 0) return;
    oldTimer = (*(u32 *)&lbl_1_bss_7EA04);
    lbl_1_bss_7EA04 = oldTimer - 1;
    if (oldTimer > 0) {
        t = (20 - (lbl_1_bss_7EA04)) / 2e+01f;
        if (count < 7) {
            height = count * 244 / 7;
            fn_1_53B14((u8 *)&panelColor, 525.0f,
                (210 - ((244 - height) >> 1)),
                201.0f * t, t * (height + 10), 0.0208f);
        } else {
            fn_1_53B14((u8 *)&panelColor, 525.0f, 2.1e+02f,
                201.0f * t, 254.0f * t, 0.0208f);
        }
        return;
    }
    {
        fn_1_53C9C((u8 *)&panelColor,
            519.0f, 70.0f, 0.021f, 12.0f, 0.5f, lbl_1_data_3E514[(*(fn_1_EB8F4_V_lbl_801A66B4 *)&lbl_801A66B4)]);
    }
    if (count < 7) {
        height = count * 244 / 7;
        fn_1_53B14((u8 *)&panelColor, 5.2e+02f,
            (210 - ((244 - height) >> 1)), 211.0f,
            (height + 10), 0.0208f);
        fn_1_BFE20(0x265, 0x58, 0.0207f, 16.0f,
            height, 0.0f, 1.0f);
    } else {
        fn_1_53B14((u8 *)&panelColor, 5.2e+02f, 2.1e+02f,
            211.0f, 254.0f, 0.0208f);
        fn_1_BFE20(0x265, 0x58, 0.0207f, 16.0f,
            244.0f, (lbl_1_bss_7EA10) / (f32)count, 7.0f / count);
    }
    if ((lbl_1_bss_9F8[0].pressed.buttons >> 10) & 1) {
        if (lbl_1_bss_7EA00 == 0 && hasStaff) {
            index = 0;
        } else {
            matches = 0;
            for (index = 0; index < 127; index++) {
                if (lbl_1_bss_8B3A0.unk_90 == ((GhostRow *)(&lbl_1_bss_7B1AC[0][0]))[index].course) {
                    if (hasStaff) {
                        if (matches == (u32)lbl_1_bss_7EA00 - 1) { index++; break; }
                    } else {
                        if (matches == lbl_1_bss_7EA00) { index++; break; }
                    }
                    matches++;
                }
            }
        }
        marked = index;
        if (ghost_test_flag(index) == 0) fn_1_A2D84(0xA9011100);
        else fn_1_A2D84(0xA9011000);
        if (ghost_test_flag(marked) == 0) {
            int activeCount = 0;
            for (i = 0; i < 127; i++) {
                if ((u32)activeCount >= 4) fn_1_F1E30(i);
                if (ghost_test_flag(i) != 0) activeCount++;
            }
        }
        fn_1_F1ED0(marked);
    }
    if (((lbl_1_bss_9F8[0].repeat.buttons >> 3) & 1) || ((lbl_1_bss_9F8[0].repeat.analog >> 3) & 1)) {
        fn_1_A2D84(0xA9011300);
        lbl_1_bss_7EA00 = (lbl_1_bss_7EA00 + count - 1) % count;
    } else if (((lbl_1_bss_9F8[0].repeat.buttons >> 2) & 1) || ((lbl_1_bss_9F8[0].repeat.analog >> 2) & 1)) {
        fn_1_A2D84(0xA9011300);
        lbl_1_bss_7EA00 = (lbl_1_bss_7EA00 + count + 1) % count;
    }
    cursor = lbl_1_bss_7EA00;
    if (cursor < (s32)(*(u32 *)&lbl_1_bss_7EA10)) (*(u32 *)&lbl_1_bss_7EA10) = cursor;
    if (cursor - (s32)(*(u32 *)&lbl_1_bss_7EA10) > 6) (*(u32 *)&lbl_1_bss_7EA10) = cursor - 6;
    if ((lbl_1_bss_7EA10) < 0) (lbl_1_bss_7EA10) = 0;
    if (lbl_1_bss_7EA10 > count - 7) (lbl_1_bss_7EA10) = count - 7;
    if (count > 7) {
        if ((lbl_1_bss_7EA10) > 0) {
            arrow = *(DrawPacket *)lbl_1_rodata_26F8;
            PW(arrow,0) = 0x9A00;
            PF(arrow,4) = 524.0f;
            PF(arrow,8) = 84.0f;
            PW(arrow,0x30) = 10;
            PC(arrow,0x38) = (PanelColor){0x00, 0xFF, 0xFF, 0x00};
            PH(arrow,0x28) = 0x4000;
            PF(arrow,0x10) *= 0.4000000059604645 + 0.20000000298023224 * PPC_FABS(lbl_8006D188((lbl_801A66A0 << 9)));
            PF(arrow,0x14) *= 0.4000000059604645 + 0.20000000298023224 * PPC_FABS(lbl_8006D188((lbl_801A66A0 << 9)));
            PF(arrow,0x2C) = 1.0 - 0.5 * PPC_FABS(lbl_8006D188((lbl_801A66A0 << 9)));
            fn_1_4F734(&arrow.packet);
        }
        if (lbl_1_bss_7EA10 < count - 7) {
            arrow = *(DrawPacket *)lbl_1_rodata_26F8;
            PW(arrow,0) = 0x9A00;
            PF(arrow,4) = 524.0f;
            PF(arrow,8) = 336.0f;
            PW(arrow,0x30) = 10;
            PC(arrow,0x38) = (PanelColor){0x00, 0xFF, 0xFF, 0x00};
            PH(arrow,0x28) = -0x4000;
            PF(arrow,0x10) *= 0.4000000059604645 + 0.20000000298023224 * PPC_FABS(lbl_8006D188((lbl_801A66A0 << 9)));
            PF(arrow,0x14) *= 0.4000000059604645 + 0.20000000298023224 * PPC_FABS(lbl_8006D188((lbl_801A66A0 << 9)));
            PF(arrow,0x2C) = 1.0 - 0.5 * PPC_FABS(lbl_8006D188((lbl_801A66A0 << 9)));
            fn_1_4F734(&arrow.packet);
        }
    }
    selection = *(DrawPacket *)lbl_1_rodata_26F8;
    PW(selection,0) = 18;
    PF(selection,0x10) = 23.7f;
    PF(selection,0x14) = 4.26f;
    PF(selection,4) = 419.0f;
    PF(selection,8) = (88 + (lbl_1_bss_7EA00 - (lbl_1_bss_7EA10)) * 35);
    PF(selection,0x2C) = 0.7f;
    selectionColor = (PanelColor){0xFF, 0xFF, 0x00, 0xFF};
    selectionColor.b = 127.0 + 128.0 * PPC_FABS(lbl_8006D188((lbl_801A66A0 << 9)));
    PF(selection,0xc) = 0.0209f;
    PC(selection,0x38) = selectionColor;
    fn_1_4F734(&selection.packet);
    fn_1_49410();
    fn_1_49614();
    fn_1_4955C(0.56f, 0.56f);
    fn_1_4966C(-2.0f, 0.0f);
    fn_1_4954C(0.0201f);
    if ((s32)(*(fn_1_EB8F4_V_lbl_801A66B4 *)&lbl_801A66B4) != 5) {
        fn_1_495B0(0x80000000);
        fn_1_49590(0.5f);
        fn_1_4966C(0.0f, 0.0f);
    }
    if (count != 0) {
        current = lbl_1_bss_7EA10;
        shown = 0;
        row = 0;
        while (current < 127) {
            if (shown <= 6) {
                if (current == 0 && hasStaff) {
                    fn_1_12EF80(lbl_1_bss_8B3A0.unk_90, &courseA, &courseB);
                    courseIndex = courseB + (courseA - 1) * 6;
                    if ((s32)(*(fn_1_EB8F4_V_lbl_801A66B4 *)&lbl_801A66B4) != 5) fn_1_4966C(0.0f, 0.0f);
                    if (ghost_test_flag(0) != 0) {
                        staffOnColor = (PanelColor){0xFF, 0xFF, 0x00, 0x00};
                        fn_1_49514(&staffOnColor);
                    } else {
                        staffOffColor = (PanelColor){0xC0, 0xC0, 0xC0, 0x00};
                        fn_1_49514(&staffOffColor);
                    }
                    fn_1_496FC(425.0f, (row + 92));
                    fn_1_4AE0C(lbl_1_data_3E4DC[(*(fn_1_EB8F4_V_lbl_801A66B4 *)&lbl_801A66B4)]);
                    fn_1_496FC(496.0f, (row + 105));
                    fn_1_4966C(-2.0f, 0.0f);
                    courseIndex = lbl_1_data_3E5B4[courseIndex];
                    fn_1_4AE0C("%02d:%02d:%03d", (courseIndex >> 20) & 255, (courseIndex >> 12) & 255, courseIndex & 4095);
                    if (fn_1_F2280(lbl_1_bss_8B3A0.unk_90)) {
                        badge = *(DrawPacket *)lbl_1_rodata_26F8;
                        PW(badge,0) = 0xA107;
                        PW(badge,0x30) = 10;
                        PF(badge,0x18) = 0.5f;
                        PF(badge,0x20) = 0.75f;
                        PF(badge,4) = VERSION_SELECT(527.0f, 485.0f, 527.0f);
                        PF(badge,8) = (row + VERSION_SELECT(99, 112, 99));
                        pulse = PPC_FABS(lbl_8006D188(lbl_801A66A0 << 9)) < 0.1 ? 0.1
                              : PPC_FABS(lbl_8006D188(lbl_801A66A0 << 9)) > 1.0 ? 1.0
                              : PPC_FABS(lbl_8006D188(lbl_801A66A0 << 9));
                        PF(badge,0x10) = 0.8999999761581421 * (0.25 * pulse);
                        PF(badge,0x14) = 0.9f;
                        badgeColor = (PanelColor){0x00, 0x00, 0x00, 0xFF};
                        badgeColor.r = 64.0 + 191.0 * PPC_FABS(lbl_8006D188((lbl_801A66A0 << 9)));
                        badgeColor.g = 64.0 + 191.0 * PPC_FABS(lbl_8006D188((lbl_801A66A0 << 9)));
                        badgeColor.b = 64.0 + 191.0 * PPC_FABS(lbl_8006D188((lbl_801A66A0 << 9)));
                        PF(badge,0xc) = 0.02f;
                        PC(badge,0x38) = badgeColor;
                        fn_1_4F734(&badge.packet);
                    }
                    shown++;
                    row += 35;
                } else {
                    if ((s32)(*(fn_1_EB8F4_V_lbl_801A66B4 *)&lbl_801A66B4) != 5) fn_1_4966C(0.0f, 0.0f);
                    matches = 0;
                    for (index = 0; index < 127; index++) {
                        if (lbl_1_bss_8B3A0.unk_90 == ((GhostRow *)(&lbl_1_bss_7B1AC[0][0]))[index].course) {
                            if (hasStaff) {
                                if (matches == current - 1) { index++; break; }
                            } else {
                                if (matches == current) { index++; break; }
                            }
                            matches++;
                        }
                    }
                    if (index < 127) {
                        if (ghost_test_flag(index) != 0) {
                            ghostOnColor = (PanelColor){0xFF, 0xFF, 0x00, 0x00};
                            fn_1_49514(&ghostOnColor);
                        } else {
                            ghostOffColor = (PanelColor){0xC0, 0xC0, 0xC0, 0x00};
                            fn_1_49514(&ghostOffColor);
                        }
                        entry = (u8 *)&((GhostRow *)(&lbl_1_bss_7B1AC[0][0]))[index];
                        if (entry[-0x25]) {
                            fn_1_496FC(425.0f, (row + 92));
                            if (entry[-0x28] >= 0x29 && entry[-0x28] < 0x3a)
                                fn_1_4AE0C("%s", lbl_1_data_3E4A4[(*(fn_1_EB8F4_V_lbl_801A66B4 *)&lbl_801A66B4)]);
                            else
                                fn_1_4AE0C("%s", fn_1_7F49C(entry[-0x28], (s16)(*(fn_1_EB8F4_V_lbl_801A66B4 *)&lbl_801A66B4), name));
                            fn_1_4966C(-2.0f, 0.0f);
                            fn_1_496FC(496.0f, (row + 105));
                            fn_1_4AE0C("%02d:%02d:%03d", entry[-4], entry[-3], *(u16 *)(entry-2));
                            shown++;
                            row += 35;
                        }
                    }
                }
            }
            current++;
        }
    }
    fn_1_49410();
    fn_1_49614();
}

#pragma fp_contract reset

/* fzgx-tu: fn_1_EC900 */

// Return the current ghost state value.

u32 fn_1_EC900(void) {
    return lbl_1_bss_7B1A4;
}

#undef PANEL_COLOR
#undef PF
#undef PW
#undef PH
#undef PC
#undef PB

/* fzgx-tu: fn_1_EC910 */

#ifndef FZGX_TYPEDEF_GhostRecord

#define FZGX_TYPEDEF_GhostRecord

#endif


/* the retail TU's .data up to this function's last string: MWCC addresses it off one section base */


#define ghostFile    "ghost.c"

#define ghostPending (*(GV_EC910_lbl_1_bss_7B1A4__fzgx_offset_0 *)&lbl_1_bss_7B1A4)

#define ghostRecords (*(GV_EC910_lbl_1_bss_7B1AC__fzgx_offset_0 *)&lbl_1_bss_7B1AC)

#define ghostData    (*(GV_EC910_lbl_1_bss_7C584__fzgx_offset_0 *)&lbl_1_bss_7C584)

#define ghostId      lbl_1_bss_7C84C[0]

#define ghostCount   lbl_1_bss_7C8CE

#define ghostLoaded  lbl_1_bss_7C8D4[0]

#define ghostKinds   (*(GV_EC910_lbl_1_bss_7C94C__fzgx_offset_4 *)&lbl_1_bss_7C950).value

#define ghostVals    (*(GV_EC910_lbl_1_bss_7C94C__fzgx_offset_10 *)&lbl_1_bss_7C95C).value

#define ghostAttrs   (*(GV_EC910_lbl_1_bss_7C94C__fzgx_offset_24 *)&lbl_1_bss_7C970).value

#define FREE_BUF(arr, line)                                         \
    if (arr[i] != NULL) {                                           \
        fn_1_46B4(lbl_801A6410, (void *)(arr[i]), (const char *)ghostFile, line);           \
        arr[i] = NULL;                                              \
    }

void fn_1_EC910(void)
{
    char textA[256];
    char textB[256];
    char textC[256];
    Obj_1_bss_8B3A0 *state;
    GhostRecord *rec;
    u8 *p;
    u32 i;
    u32 n;

    if (ghostPending == 0) {
        return;
    }
    state = &lbl_1_bss_8B3A0;
    ghostCount = 0;
    ghostPending = 0;
    ghostId = 0xff;
    if (fn_1_F21B8(state->unk_90) != 0 && ghost_test_flag(0) != 0) {
        sprintf(textA, "./staff_ghost/ghost%d.dat", ghostId = state->unk_90);
    }

    for (i = 0; i < 5; i++) {
        FREE_BUF((*(GV_EC910_lbl_1_bss_7C584__fzgx_offset_1FC *)&lbl_1_bss_7C780), 0x85a)
        FREE_BUF((*(GV_EC910_lbl_1_bss_7C584__fzgx_offset_210 *)&lbl_1_bss_7C794), 0x85b)
        FREE_BUF((*(GV_EC910_lbl_1_bss_7C584__fzgx_offset_224 *)&lbl_1_bss_7C7A8), 0x85c)
        FREE_BUF((*(GV_EC910_lbl_1_bss_7C584__fzgx_offset_238 *)&lbl_1_bss_7C7BC), 0x85d)
        FREE_BUF((*(GV_EC910_lbl_1_bss_7C584__fzgx_offset_24C *)&lbl_1_bss_7C7D0), 0x85e)
        FREE_BUF((*(GV_EC910_lbl_1_bss_7C584__fzgx_offset_260 *)&lbl_1_bss_7C7E4), 0x85f)
        FREE_BUF((*(GV_EC910_lbl_1_bss_7C584__fzgx_offset_274 *)&lbl_1_bss_7C7F8), 0x860)
        FREE_BUF((*(GV_EC910_lbl_1_bss_7C584__fzgx_offset_288 *)&lbl_1_bss_7C80C), 0x861)
        FREE_BUF((*(GV_EC910_lbl_1_bss_7C584__fzgx_offset_29C *)&lbl_1_bss_7C820), 0x862)
        sprintf(textB, "save_\?\?\?[%d]\n", i);
    }

    ghostCount = 0;
    for (i = 0; i < 5; i++) {
        ghostKinds[i] = -1;
        ghostVals[i] = 0;
        ghostAttrs[i][0] = 0;
        ghostAttrs[i][1] = 0;
        ghostAttrs[i][2] = 0;
    }

    for (i = 0; i < 127; i++) {
        if (ghost_test_flag(i + 1) != 0) {
            rec = &ghostRecords[i];
            n = ghostCount;
            ghostAttrs[n][0] = rec->b5;
            ghostAttrs[n][1] = rec->b6;
            ghostKinds[n] = rec->kind;
            ghostVals[n] = rec->b4;
            ghostAttrs[n][2] = rec->b7;
            p = fn_1_4630(lbl_801A6410, 0x3ec0, (const char *)ghostFile, 0x87f);
            fn_80008BEC(p, 0, 0x3ea8);
            *(GhostRecord *)p = *rec;
            fn_80008BA8(p + 0x28, ghostData[i], rec->count << 4);
            fn_1_F1960(0xf24000 + ghostCount * 0x3ec0, p, 0x3ec0);
            fn_1_46B4(lbl_801A6410, (void *)p, (const char *)ghostFile, 0x895);
            ghostCount++;
        }
    }

    ghostLoaded = ghostCount;
    if (fn_1_F21B8(state->unk_90) != 0 && ghost_test_flag(0) != 0) {
        ghostCount++;
    }

    for (i = 0; i < 127; i++) {
        if (ghostData[i] != NULL) {
            fn_1_46B4(lbl_801A6410, (void *)(ghostData[i]), (const char *)ghostFile, 0x8b0);
            sprintf(textC, "ghost_data[%d]\n", i);
            ghostData[i] = NULL;
        }
    }
    fn_1_F1D70();
}

#undef FZGX_TYPEDEF_GhostRecord
#undef ghostFile
#undef ghostPending
#undef ghostRecords
#undef ghostData
#undef ghostId
#undef ghostCount
#undef ghostLoaded
#undef ghostKinds
#undef ghostVals
#undef ghostAttrs
#undef FREE_BUF

/* fzgx-tu: fn_1_ECDFC */

// fn_1_ECDFC: empty in retail (single blr).

void fn_1_ECDFC(void) {
}

/* fzgx-tu: fn_1_ECE00 */

// fn_1_ECE00: empty in retail (single blr).

void fn_1_ECE00(void) {
}

/* fzgx-tu: fn_1_ECE04 */


void fn_1_ECE04(void)
{
    

    lbl_1_bss_7EA14 = 0;
    lbl_1_bss_7C8CC = 0;
    lbl_1_bss_7C8CD = 0;
    lbl_1_bss_7EA18 = fn_1_8627C(0);
    lbl_1_bss_7EA1C = 0.0f;
    lbl_1_bss_7EA20 = 0.0f;
    lbl_1_bss_7EA24 = 0;
    lbl_1_bss_7EA25 = 0;
    lbl_1_bss_7EA26 = 0;
    lbl_1_bss_7EA28 = 0;
    if (fn_1_F2F34() == 0) {
        lbl_1_bss_7C9A0 = 0;
        lbl_1_bss_7EA2C = (*(GV_ECDFC_lbl_1_bss_7C85C__fzgx_offset_8 *)&lbl_1_bss_7C864);
        lbl_1_bss_7EA30 = (*(GV_ECDFC_lbl_1_bss_7C85C__fzgx_offset_C *)&lbl_1_bss_7C868);
        (*(GV_ECDFC_lbl_1_bss_7B188__fzgx_offset_4 *)&lbl_1_bss_7B18C) = 0;
        lbl_1_bss_7B180 = 0;
        lbl_1_bss_7B194 = 0;
        fn_1_ECF88();
        lbl_1_data_3E530 = 2;
        lbl_1_bss_7EA34 = 0;
        lbl_1_bss_7EA38 = 0;
    } else {
        lbl_1_data_3E530 = 3;
    }
    {
        s32 *pd = lbl_1_bss_7C95C;
        void **pa = (*(GV_ECDFC_lbl_1_bss_7C914 *)&lbl_1_bss_7C914);
        u8 *pe = (u8 *)&lbl_1_bss_7CB48[0];
        void **pc = (*(void * (*)[13])&(*(GV_ECDFC_lbl_1_bss_7C914__fzgx_offset_14 *)&lbl_1_bss_7C928));
        u32 i;
        for (i = 0; i < lbl_1_bss_7C8CE; i++) {
            if (*pd == 0) {
                fn_1_98634(0.3f);
                fn_1_983CC(pe, *pa);
                fn_1_98634(0.0f);
            } else {
                fn_1_98634(0.3f);
                fn_1_983CC(pe, (u8 *)*pc + 0x6e0);
                fn_1_98634(0.0f);
            }
            pd++;
            pa++;
            pe += 0x620;
            pc++;
        }
    }
}

/* fzgx-tu: fn_1_ECF68 */

void fn_1_ECF68(void) {
    fn_1_F23E8();
}

/* fzgx-tu: fn_1_ECF88 */

/* Data-ownership blocker: this block is scheduled against a declared 0x3BDC-byte object, which the
   8-byte (*(GV_ECF68_lbl_1_bss_7B180 *)&lbl_1_bss_7B180) in globals.h cannot give it (step 2 splits the objects). */
typedef GhostBss GV_ECF68_lbl_1_bss_7B180;

/* begin game/main_rel/ghost_types.h (deltawave784/fzgx@13b0aeca (CC0)) */

#ifndef GAME_MAIN_REL_GHOST_TYPES_H

#define GAME_MAIN_REL_GHOST_TYPES_H

// Types (and the externs that name them) of ghost.c, hoisted out of its prologue so that

// a block can compile standalone and under the prologue. Hand-owned (librarian).

/* rel/main_rel/globals.h: inlined above */

/* rel/main_rel/ghost.h: inlined above */

/* begin dolphin/ar.h (deltawave784/fzgx@13b0aeca (CC0)) */

#ifndef DOLPHIN_AR_H

#define DOLPHIN_AR_H

/* ARAM DMA request queue (ARQ), Dolphin SDK names. */

/* begin layout_check.h (deltawave784/fzgx@13b0aeca (CC0)) */

#ifndef LAYOUT_CHECK_H

#define LAYOUT_CHECK_H

/* Compile-time layout checks for owned types. They declare array typedefs
 * only, so they emit no code or data under MWCC: a wrong size or offset is
 * a negative array bound and fails the compile. */
#define LAYOUT_CHECK_JOIN2(a, b) a##b
#define LAYOUT_CHECK_JOIN(a, b) LAYOUT_CHECK_JOIN2(a, b)
#define CHECK_SIZE(T, size) \
    typedef char LAYOUT_CHECK_JOIN(layout_size_, T)[(sizeof(T) == size) ? 1 : -1]
#define CHECK_OFFSET(T, field, offset) \
    typedef char LAYOUT_CHECK_JOIN(LAYOUT_CHECK_JOIN(layout_offset_, T), __LINE__) \
        [((size_t)&((T *)0)->field == offset) ? 1 : -1]

#endif

/* end layout_check.h */

#ifndef FZGX_TYPEDEF_ARQRequest

#define FZGX_TYPEDEF_ARQRequest

#endif

CHECK_OFFSET(ARQRequest, dest, 0x14);

CHECK_SIZE(ARQRequest, 0x20);

#endif

/* end dolphin/ar.h */

/* begin game/vec3.h (deltawave784/fzgx@13b0aeca (CC0)) */

#ifndef GAME_VEC3_H

#define GAME_VEC3_H

// Three-float vector shared by the main_rel type headers (camera, car, font, ghost,

// live_camera each carried an identical private copy); Vec3f likewise (car, screen_effect,

// stcoli). Hand-owned (librarian).

#ifndef FZGX_TYPEDEF_Vec3

#define FZGX_TYPEDEF_Vec3

#endif

#endif  // GAME_VEC3_H

/* end game/vec3.h */

#ifndef FZGX_TYPEDEF_FnObject

#define FZGX_TYPEDEF_FnObject

#endif

#endif  // GAME_MAIN_REL_GHOST_TYPES_H

/* end game/main_rel/ghost_types.h */

/* game/vec3.h: inlined above */

void fn_1_ECF88(void) {
        u32 v0;
    u32 v1;
    void *v3;
    u32 v8;
    f32 v9;
    f32 v14;
    u32 v28;
    u8 v42;
    s32 v46;
    u32 v44;
    f32 loc_1C[3][4];
    u32 loc_18;
    u32 loc_14;
    u32 loc_10;
    s16 loc_C;
    s16 loc_A;
    s16 loc_8;
    v0 = lbl_1_bss_7C9A0;
    v1 = ((v0 / 40 + lbl_1_bss_7EA34) << 4) + 40;
    if (v0 >= 28800 || v1 > 16000) {
        lbl_1_bss_7B190 = 1;
    } else {
        lbl_1_bss_7EA3C = 1.0f - v1 / 1.6e+04f;
        v3 = fn_1_86254(0);
        {
            /* These flag reads are separate snapshots in the retail code. */
            u32 mask = -((*(volatile u32 *)v3 >> 2) & 1);
            lbl_1_bss_7EA40 = (lbl_1_bss_7EA40 + 1) & mask;
        }
        /* Volatile: this flag read is a separate snapshot after the counter update. */
        if ((*(u32 *)v3 & 8) != 0) {
            lbl_1_bss_7EA38++;
        } else if (lbl_1_bss_7EA38 != 0) {
            lbl_1_bss_7EA38 = 0;
        }
        if ((s32)fn_1_F1588() != 0) {
            *(u8 *)lbl_1_bss_7EA30 = 1;
        } else {
            v1 = *(u32 *)v3;
            if ((v1 & 4) != 0 && (s32)lbl_1_bss_7EA40 < 3) {
                for (v8 = lbl_1_bss_7B180 - 14; v8 < lbl_1_bss_7B180 - 10; v8++) {
                    if ((s32)v8 > 0) {
                        *(u8 *)((*(u32 *)&lbl_1_bss_7C868) + v8) = 1;
                    }
                }
                lbl_1_bss_7B194 = 1;
                *(u8 *)lbl_1_bss_7EA30 = 1;
            } else {
                if ((v1 & 0x800000) != 0 || (v1 & 0x10) != 0) {
                    f32 y = *(f32 *)((u8 *)v3 + 152);
                    v9 = *(f32 *)((u8 *)v3 + 148) * *(f32 *)((u8 *)v3 + 148);
                    v9 = __fmadds(y, y, v9);
                    v9 = __fmadds(*(f32 *)((u8 *)v3 + 156), *(f32 *)((u8 *)v3 + 156), v9);
                    v9 = lbl_8006D0B4(v9);
                    {
                    f64 speed = v9 / *(f32 *)((u8 *)v3 + 8);
                    if (216.0 * speed > 500.0) {
                        lbl_1_bss_7B194 = 1;
                        *(u8 *)lbl_1_bss_7EA30 = 1;
                        /* Goto: this successful speed test skips the remaining flag tests. */
                        goto packed_flag;
                    }
                    }
                }
                if (*(u16 *)((u8 *)v3 + 532) == 60) {
                    lbl_1_bss_7B194 = 1;
                    *(u8 *)lbl_1_bss_7EA30 = 1;
                } else if ((s32)lbl_1_bss_7B194 != 0) {
                    lbl_1_bss_7B194 = 0;
                    *(u8 *)lbl_1_bss_7EA30 = 1;
                } else {
                    *(u8 *)lbl_1_bss_7EA30 = 0;
                }
            }
        }
packed_flag:
        if (*(u8 *)lbl_1_bss_7EA30 != 0) {
            lbl_1_bss_7EA34++;
        }
        fn_1_8645C(0, loc_1C);
        lbl_8006DBAC((Vec3 *)loc_1C);
        fn_8006F5C4(&loc_8, &loc_A, &loc_C);
        *(u8 *)(lbl_1_bss_7EA2C + 2) = loc_C >> 8;
        *(u16 *)(lbl_1_bss_7EA2C + 4) = loc_A;
        *(u8 *)(lbl_1_bss_7EA2C + 3) = loc_8 >> 8;
        *(u8 *)lbl_1_bss_7EA2C = lbl_1_bss_7B180 - lbl_1_bss_7B184;
        loc_18 = fn_1_F17B4(&loc_1C[0][3]);
        loc_14 = fn_1_F17B4(&loc_1C[1][3]);
        loc_10 = fn_1_F17B4(&loc_1C[2][3]);
        ghost_pack_bits((u32 *)(lbl_1_bss_7EA2C + 8), &loc_18, &loc_14, &loc_10);

        v14 = *(f32 *)((*(u32 *)&lbl_1_bss_7EA18) + 256) / *(f32 *)((*(u32 *)&lbl_1_bss_7EA18) + 252);
        lbl_1_bss_7EA20 = v14;
        if (0.8 < v14 &&lbl_1_bss_7EA1C < 0.2) {
            lbl_1_bss_7EA24--;
        } else if (0.8 < lbl_1_bss_7EA1C && v14 < 0.2) {
            lbl_1_bss_7EA24++;
        }
        lbl_1_bss_7EA1C = v14;
        *(u8 *)(lbl_1_bss_7EA2C + 1) = lbl_1_bss_7EA24;
        *(u16 *)(lbl_1_bss_7EA2C + 6) = (s32)(65535.0f * lbl_1_bss_7EA20);
        lbl_1_bss_7EA2C += 16;
        lbl_1_bss_7EA30++;
        lbl_1_bss_7C9A0++;
        lbl_1_bss_7B184 = lbl_1_bss_7B180;
        lbl_1_bss_7B180++;

        if ((s32)(*(GV_ECF68_lbl_1_data_3E52C *)&lbl_1_data_3E52C) == 2) {
            for (v28 = 0; v28 < lbl_1_bss_7C8CE; v28++) {
                fn_1_F0D10(v28, &lbl_1_bss_7EA44[v28]);
                fn_1_F0B5C(v28, (V3 *)&lbl_1_bss_7EB34[v28]);
                fn_1_F0E00(v28, &lbl_1_bss_7EB70[v28]);
                if (fn_1_3F164() == 0) {
                    if (lbl_1_bss_7C980[v28] < lbl_1_bss_7C780[v28][lbl_1_bss_7C9A4[v28] - 1]) {
                        lbl_1_bss_7C980[v28]++;
                    }
                }
                fn_1_F0D10(v28, lbl_1_bss_7EB84[v28]);
                fn_1_F0B5C(v28, (V3 *)lbl_1_bss_7EC74[v28]);
                if ((s32)lbl_1_bss_7C948 != 0) {
                    fn_1_F143C((FnObject *)&lbl_1_bss_7CB48[v28], v28, (const f32 *)lbl_1_bss_7EC74[v28], (const f32 *)&lbl_1_bss_7EB34[v28], lbl_1_bss_7EB84[v28]);
                } else {
                    fn_80008BEC(&lbl_1_bss_7CB48[v28], 0, 1568);
                }
            }
            if ((*(u32 *)v3 & 0x40000) != 0) {
                /* Keep the current-lap snapshot for the following comparisons. */
                s32 currentLap;
                /* Volatile: retain this lap snapshot for both comparisons below. */
                if ((s8)lbl_1_bss_7EA25 != (currentLap = *(s8 *)&lbl_1_bss_7EA24)) {
                    v42 = lbl_1_bss_7EA26;
                    if (currentLap > (s8)v42 && (s8)v42 < 3) {
                        lbl_1_bss_7EA26 = v42 + 1;
                        lbl_1_bss_7EA28 = 120;
                        v46 = 0xF0000001;
                        lbl_1_bss_7ECB0 = v46;
                        for (v44 = 0; v44 < lbl_1_bss_7C8CE; v44++) {
                            if (v46 < lbl_1_bss_7EB70[v44]) {
                                v46 = lbl_1_bss_7EB70[v44];
                            }
                        }
                        lbl_1_bss_7ECB0 = v46;
                        if ((s32)lbl_1_bss_7C854 != 0) {
                            lbl_1_bss_7ECB0 = v46 + lbl_1_bss_7C854;
                        }
                    }
                }
            }
            lbl_1_bss_7EA25 = lbl_1_bss_7EA24;
        }
    }
}

#undef GAME_MAIN_REL_GHOST_TYPES_H
#undef DOLPHIN_AR_H
#undef LAYOUT_CHECK_H
#undef LAYOUT_CHECK_JOIN2
#undef LAYOUT_CHECK_JOIN
#undef CHECK_SIZE
#undef CHECK_OFFSET
#undef FZGX_TYPEDEF_ARQRequest
#undef GAME_VEC3_H
#undef FZGX_TYPEDEF_Vec3
#undef FZGX_TYPEDEF_FnObject

/* fzgx-tu: fn_1_ED540 */

#ifndef FZGX_TYPEDEF_GVec

#define FZGX_TYPEDEF_GVec

#endif

#ifndef FZGX_TYPEDEF_GColor

#define FZGX_TYPEDEF_GColor

#endif

/* the retail TU .data ahead of the string literals */


#define gclamp(x, lo, hi) ((x) < (lo) ? (lo) : ((x) > (hi) ? (hi) : (x)))

#define gfade(d) (2.0f * (gclamp((d) - 15.0f, 0.0f, 5e+01f) / 35.0f))

#define SCREEN_SCALE (fn_1_58C4() == 1 ? 1.0f : 0.8f)

#define SIGN_CHAR(t) ((t) > 0 ? ':' : ((t) < 0 ? ';' : ' '))

#pragma opt_common_subs off

#pragma opt_lifetimes off

/* Dead-store elimination off, as fn_1_F23E8 in this file: retail keeps the fade reset
 * before the ghost loop until register allocation. */
#pragma opt_dead_assignments off
void fn_1_ED540(void) {
    GVec *posTable;
    GMtx *shadow;
    s32 i;
    s32 best;
    s32 lod;
    f32 d;
    f32 fade;
    f32 len;
    f32 alpha;
    u16 frames;
    GMtx mtx;
    GMtx mtx2;
    GVec pos;
    GVec cam;

    if (lbl_1_bss_7B188 == 0) {
        return;
    }
    if (fn_1_4C10() != 0) {
        s32 n;
        for (n = 0; n < lbl_1_bss_7C8CE; n++) {
            fn_1_984F0(&lbl_1_bss_7CB48[n]);
        }
        return;
    }
    if (lbl_1_bss_7C8CE <= 1) {
        lod = 0;
    } else if (lbl_1_bss_7C8CE <= 3) {
        lod = 1;
    } else {
        lod = 2;
    }
    posTable = lbl_1_bss_7C8D8;
    shadow = lbl_1_bss_7CA58;
    best = 0x80000001;  /* fzgx-allow: A1 sentinel (INT_MIN + 1), not an address */
    fade = 0.0f;  /* reset before the loop; every path sets fade again before reading it */
    for (i = 0; i < lbl_1_bss_7C8CE; i++) {
        fn_80008BEC(shadow, 0, sizeof(GMtx));
        lbl_8006DD14(&lbl_1_bss_7EA44[i], &mtx);
        pos = lbl_1_bss_7EB34[i];
        {
            s32 t = lbl_1_bss_7EB70[i];
            if (best < t) {
                best = t;
            }
        }
        if (lbl_1_bss_7C848 >= 0) {
            if (i == 0 && lbl_1_bss_7C980[0] <= 1) {
                GVec up = {0.0f, 0.34f, 0.0f};
                lbl_8006D758();
                lbl_8006DB74(&mtx2);
                fn_1_F143C((FnObject *)&lbl_1_bss_7CB48[1], 0, (const f32 *)&up, (const f32 *)&up, &mtx2);
                fn_1_F23E8();
                fn_1_98634(0.3f);
                fn_1_983CC(&lbl_1_bss_7CB48[1], lbl_1_bss_7C914[0]);
                fn_1_98634(0.0f);
            } else {
                fn_1_984F0(&lbl_1_bss_7CB48[1]);
            }
        }
        frames = lbl_1_bss_7C980[i];
        if (frames > 1 && !(lbl_1_bss_7C780[i][lbl_1_bss_7C9A4[i] - 1] <= frames)) {
            if (lbl_1_bss_7C780[i][lbl_1_bss_7C9A4[i] - 1] <= (frames + 1) && (*(GV_ED540_lbl_1_bss_7C854__fzgx_offset_0 *)&lbl_1_bss_7C854) == 0) {
                (*(GV_ED540_lbl_1_bss_7C854__fzgx_offset_0 *)&lbl_1_bss_7C854) = 1;
            }
            d = 0.0f;
            fn_1_56298(d, d, d, d);
            d = 1.0f;
            fn_1_5621C(d, d, d, d);
            fn_1_681C((u8)fn_1_5910(), &cam);
            {
                f32 dz;
                f32 dy;
                f32 dist;
                f32 dx;
                dx = cam.x;
                dx -= pos.x;
                dy = cam.y;
                dy -= pos.y;
                dz = cam.z;
                dz -= pos.z;
                dist = dx * dx;
                dist += dy * dy;
                dist += dz * dz;
                fade = gclamp(gfade(dist), 0.0f, 0.5f);
            }
            if (fade < 0.05f) {
                goto next; /* skip the draw; the loop tail still advances the shadow pointer */
            }
            fn_1_681C((u8)fn_1_5910(), &cam);
            psvec_sub(&pos, &cam, &cam);
            d = cam.x * cam.x;
            d = cam.y * cam.y + d;
            d = cam.z * cam.z + d;
            len = lbl_8006D0B4(d);
            lbl_8006D668(&cam);
            psvec_scale(&cam, 0.05f, &cam);
            psvec_add(&pos, &cam, &cam);
            fn_1_56000(1, 3, 1);
            lbl_8006DCA4();
            lbl_8006E0A4(&cam);
            lbl_8006DFC4(&mtx);
            lbl_8006E14C((0.05f + len) / len);
            fn_80072558();
            fn_1_55FF0(0.01f);
            if (lbl_1_bss_7B1A0 != 0 && i == lbl_1_bss_7C8CE - 1) {
                d = 0.7f;
                fn_1_5621C(d, d, 1.0f, 1.0f);
            } else {
                d = 1.0f;
                fn_1_5621C(d, d, 0.7f, d);
            }
            if (lbl_1_bss_7C928[i] != NULL) {
                fn_1_14E5E4(lbl_1_bss_7C928[i], lbl_1_bss_7C914[i]->unk_3BA, 0.01f);
            } else if (lbl_1_bss_7C914[i] != NULL) {
                fn_1_556B8(*lbl_1_bss_7C914[i]->models[lod].model);
                lbl_8006DAEC();
                fn_1_87610(lbl_1_bss_7C914[i], lbl_1_bss_7C914[i]);
                { GCar *car = lbl_1_bss_7C914[i]; fn_1_875B4(car, car, car->unk_3BA, 0.01f); }
                lbl_8006DC20();
            }
            d = 1.0f;
            fn_1_5621C(d, d, d, d);
            fn_1_56000(1, 3, 1);
            fn_1_681C((u8)fn_1_5910(), &cam);
            {
                f32 dz;
                f32 dy;
                f32 dist;
                f32 dx;
                dx = cam.x;
                dx -= pos.x;
                dy = cam.y;
                dy -= pos.y;
                dz = cam.z;
                dz -= pos.z;
                dist = dx * dx;
                dist += dy * dy;
                dist += dz * dz;
                fade = gclamp(gfade(dist), 0.0f, 0.5f);
            }
            lbl_8006DCA4();
            lbl_8006E0A4(&pos);
            lbl_8006DFC4(&mtx);
            lbl_8006DB74(shadow);
            fn_80072558();
            {
                s32 j;
                for (j = 0; j < i; j++) {
                    if (PPC_FABS(lbl_1_bss_7C8D8[i].x - posTable[j].x) < 0.0010000000474974513 &&
                        PPC_FABS(lbl_1_bss_7C8D8[i].y - posTable[j].y) < 0.0010000000474974513 &&
                        PPC_FABS(lbl_1_bss_7C8D8[i].z - posTable[j].z) < 0.0010000000474974513) {
                        if (lbl_801A66A0 / 60 % 5 == i) {
                            fn_80008BEC(&lbl_1_bss_7CA58[j], 0, sizeof(GMtx));
                        } else {
                            fn_80008BEC(shadow, 0, sizeof(GMtx));
                        }
                    }
                    break;
                }
            }
            if (lbl_1_bss_7C980[i] < 60) {
                fade *= lbl_1_bss_7C980[i] / 6e+01f;
            }
            fn_1_55FF0(fade);
            fn_80074A60(4, 1);
            if (lbl_1_bss_7B1A0 != 0 && i == lbl_1_bss_7C8CE - 1) {
                d = 0.7f;
                fn_1_5621C(d, d, 1.0f, 1.0f);
            } else {
                d = 1.0f;
                fn_1_5621C(d, d, 0.7f, d);
            }
            if (lbl_1_bss_7C914[i] != NULL) {
                lbl_8006DB74(&mtx);
                if (lbl_1_bss_7C914[i]->flags & 0x4000000) {
                    if (lbl_1_bss_7C914[i]->unk_3A0 == NULL) {
                        return;
                    }
                    fn_1_14E5E4(lbl_1_bss_7C914[i]->unk_3A0, lod, fade);
                } else {
                    if (lbl_1_bss_7C914[i]->unk_328 >= 41) {
                        OSPanic("ghost.c", 2845, "type is invalid\n");
                    }
                    fn_1_556B8(*lbl_1_bss_7C914[i]->models[lod].model);
                    lbl_8006DAEC();
                    fn_1_87610(lbl_1_bss_7C914[i], lbl_1_bss_7C914[i]);
                    fn_1_875EC(lbl_1_bss_7C914[i], lbl_1_bss_7C914[i], lbl_1_bss_7C914[i]->unk_3BA, fade);
                    lbl_8006DC20();
                }
            }
            fn_80074A6C();
            d = 1.0f;
            fn_1_5621C(d, d, d, d);
            fn_1_56000(1, 3, 1);
        }
next:
        shadow++;
    }

    if ((*(GV_ED540_lbl_1_bss_7C948__fzgx_offset_0 *)&lbl_1_bss_7C948) != 0 && (lbl_1_bss_960 == 2 || lbl_1_bss_960 == 9)) {
        if ((*(GV_ED540_lbl_1_bss_7C854__fzgx_offset_0 *)&lbl_1_bss_7C854) != 0) {
            (*(GV_ED540_lbl_1_bss_7C93C__fzgx_offset_0 *)&lbl_1_bss_7C93C) = (*(GV_ED540_lbl_1_bss_7C854__fzgx_offset_0 *)&lbl_1_bss_7C854) + best;
            if (fn_1_3F164() == 0) {
                (*(GV_ED540_lbl_1_bss_7C854__fzgx_offset_0 *)&lbl_1_bss_7C854) += 16;
            }
        } else {
            (*(GV_ED540_lbl_1_bss_7C93C__fzgx_offset_0 *)&lbl_1_bss_7C93C) = best;
        }
        if (lbl_1_bss_7C8CE != 0) {
            fn_1_49410();
            fn_1_495FC();
            fn_1_495C8(2);
            fn_1_494DC(10);
            fn_1_495B0(0x80000000);
            if ((*(GV_ED540_lbl_1_bss_7C854__fzgx_offset_0 *)&lbl_1_bss_7C854) != 0) {
                if ((*(GV_ED540_lbl_1_bss_7C93C__fzgx_offset_0 *)&lbl_1_bss_7C93C) > 0) {
                    GColor color = {0xBF, 0x40, 0x40, 0x00};
                    fn_1_49514(&color);
                } else if ((*(GV_ED540_lbl_1_bss_7C93C__fzgx_offset_0 *)&lbl_1_bss_7C93C) == 0) {
                    GColor color = {0xBF, 0xBF, 0xBF, 0x00};
                    fn_1_49514(&color);
                } else {
                    GColor color = {0x40, 0x40, 0xBF, 0x00};
                    fn_1_49514(&color);
                }
            } else {
                if ((*(GV_ED540_lbl_1_bss_7C93C__fzgx_offset_0 *)&lbl_1_bss_7C93C) > 0) {
                    GColor color = {0xFF, 0x80, 0x80, 0x00};
                    fn_1_49514(&color);
                } else if ((*(GV_ED540_lbl_1_bss_7C93C__fzgx_offset_0 *)&lbl_1_bss_7C93C) == 0) {
                    GColor color = {0xFF, 0xFF, 0xFF, 0x00};
                    fn_1_49514(&color);
                } else {
                    GColor color = {0x80, 0x80, 0xFF, 0x00};
                    fn_1_49514(&color);
                }
            }
            fn_1_4955C(0.5f * SCREEN_SCALE, 0.5f * SCREEN_SCALE);
            fn_1_496FC(fn_1_519FC(617.0f), fn_1_51AC0(2.7e+02f));
            fn_1_4AE0C("%c%02d<%02d=%03d", SIGN_CHAR((*(GV_ED540_lbl_1_bss_7C93C__fzgx_offset_0 *)&lbl_1_bss_7C93C)),
                       PPC_ABS((*(GV_ED540_lbl_1_bss_7C93C__fzgx_offset_0 *)&lbl_1_bss_7C93C)) / 60000, PPC_ABS((*(GV_ED540_lbl_1_bss_7C93C__fzgx_offset_0 *)&lbl_1_bss_7C93C)) % 60000 / 1000, PPC_ABS((*(GV_ED540_lbl_1_bss_7C93C__fzgx_offset_0 *)&lbl_1_bss_7C93C)) % 1000);
        }
    }
    if (lbl_1_bss_7C8CE != 0 && lbl_1_bss_7EA28 != 0) {
        if (lbl_1_bss_7EA28 % 20 > 7) {
            fn_1_49410();
            fn_1_495FC();
            fn_1_495C8(9);
            if (lbl_1_bss_7EA28 > 165) {
                alpha = (180 - lbl_1_bss_7EA28) / 15.0f;
            } else if (lbl_1_bss_7EA28 < 15) {
                alpha = lbl_1_bss_7EA28 / 15.0f;
            } else {
                alpha = 1.0f;
            }
            fn_1_494DC(10);
            fn_1_495B0(0x80000000);
            if (lbl_1_bss_7ECB0 > 0) {
                GColor color = {0xFF, 0x80, 0x80, 0x00};
                fn_1_49514(&color);
            } else if (lbl_1_bss_7ECB0 == 0) {
                GColor color = {0xFF, 0xFF, 0xFF, 0x00};
                fn_1_49514(&color);
            } else {
                GColor color = {0x80, 0x80, 0xFF, 0x00};
                fn_1_49514(&color);
            }
            fn_1_4955C(alpha * SCREEN_SCALE, SCREEN_SCALE);
            fn_1_495A0(0.5f * alpha);
            fn_1_496FC(fn_1_519FC(3.2e+02f), fn_1_51AC0(2.4e+02f));
            fn_1_4AE0C("%c%02d<%02d=%03d", SIGN_CHAR(lbl_1_bss_7ECB0),
                       PPC_ABS(lbl_1_bss_7ECB0) / 60000, PPC_ABS(lbl_1_bss_7ECB0) % 60000 / 1000, PPC_ABS(lbl_1_bss_7ECB0) % 1000);
        }
        if (fn_1_3F164() == 0) {
            lbl_1_bss_7EA28--;
        }
    }
}

#pragma opt_dead_assignments reset

#pragma opt_lifetimes reset

#pragma opt_common_subs reset

#undef FZGX_TYPEDEF_GVec
#undef FZGX_TYPEDEF_GColor
#undef gclamp
#undef gfade
#undef SCREEN_SCALE
#undef SIGN_CHAR

#ifndef FZGX_TYPEDEF_Vec3

#define FZGX_TYPEDEF_Vec3

#endif

#ifndef FZGX_TYPEDEF_FnObject

#define FZGX_TYPEDEF_FnObject

#endif

#ifndef FZGX_TYPEDEF_GhostObject

#define FZGX_TYPEDEF_GhostObject

#endif

#ifndef FZGX_TYPEDEF_Rec3F0

#define FZGX_TYPEDEF_Rec3F0

#endif

#ifndef FZGX_TYPEDEF_GhostPlayer

#define FZGX_TYPEDEF_GhostPlayer

#endif

#ifndef FZGX_TYPEDEF_Source

#define FZGX_TYPEDEF_Source

#endif

#ifndef FZGX_TYPEDEF_Sig_fn_1_8D168_Fn1_8D168State

#define FZGX_TYPEDEF_Sig_fn_1_8D168_Fn1_8D168State

#endif

#ifndef FZGX_TYPEDEF_LocalStruct

#define FZGX_TYPEDEF_LocalStruct

#endif

#ifndef FZGX_TYPEDEF_E573CObj

#define FZGX_TYPEDEF_E573CObj

#endif

#ifndef FZGX_TYPEDEF_Camera

#define FZGX_TYPEDEF_Camera

#endif

#ifndef FZGX_TYPEDEF_V3

#define FZGX_TYPEDEF_V3

#endif

#ifndef FZGX_TYPEDEF_GVec

#define FZGX_TYPEDEF_GVec

#endif

#ifndef FZGX_TYPEDEF_GColor

#define FZGX_TYPEDEF_GColor

#endif

#ifndef FZGX_TYPEDEF_Sig_fn_1_87610_Fn187610Object

#define FZGX_TYPEDEF_Sig_fn_1_87610_Fn187610Object

#endif

#ifndef FZGX_TYPEDEF_Sig_fn_1_87610_Fn187610Data

#define FZGX_TYPEDEF_Sig_fn_1_87610_Fn187610Data

#endif

#ifndef FZGX_TYPEDEF_GhostVec

#define FZGX_TYPEDEF_GhostVec

#endif

#ifndef FZGX_TYPEDEF_GhostDisplayState

#define FZGX_TYPEDEF_GhostDisplayState

#endif

#ifndef FZGX_TYPEDEF_GhostVec4

#define FZGX_TYPEDEF_GhostVec4

#endif

#ifndef FZGX_TYPEDEF_GhostQuat

#define FZGX_TYPEDEF_GhostQuat

#endif

#ifndef FZGX_TYPEDEF_ARQRequest

#define FZGX_TYPEDEF_ARQRequest

#endif

/* fzgx-tu: fn_1_EE3F4 */

void fn_1_EE3F4(void) {
    u8 *base;
    void *unk_38c4;
    void *unk_39b4;
    void *unk_39f0;
    f32 **unk_1600;
    u32 *unk_1824;
    u16 *unk_1800;
    void *unk_3a04;
    void *unk_3af4;
    void *unk_19c8;
    s32 i;
    u16 value;
    f32 converted;
    base = (u8 *)&lbl_1_bss_7B180;
    i = 0;
    unk_38c4 = (u8 *)lbl_1_bss_7EA44;
    unk_39b4 = (u8 *)lbl_1_bss_7EB34;
    unk_39f0 = (u8 *)lbl_1_bss_7EB70;
    unk_1600 = (f32 **)(u8 *)lbl_1_bss_7C780;
    unk_1824 = (u32 *)lbl_1_bss_7C9A4;
    unk_1800 = (u16 *)lbl_1_bss_7C980;
    unk_3a04 = (u8 *)lbl_1_bss_7EB84;
    unk_3af4 = (u8 *)lbl_1_bss_7EC74;
    unk_19c8 = (u8 *)lbl_1_bss_7CB48;

    while ((u32)i < lbl_1_bss_7C8CE) {
        fn_1_F0D10(i, unk_38c4);
        fn_1_F0B5C(i, (V3 *)(void *)((V3 *)(void *)(unk_39b4)));
        fn_1_F0E00(i, (s32 *)(void *)((s32 *)(void *)(unk_39f0)));
        if (!fn_1_3F164()) {
            value = *unk_1800;
            converted = value;
            if (converted < (*unk_1600)[*unk_1824 - 1]) {
                *unk_1800 = value + 1;
            }
        }
        fn_1_F0D10(i, unk_3a04);
        fn_1_F0B5C(i, (V3 *)(void *)((V3 *)(void *)(unk_3af4)));
        fn_1_F143C( (FnObject *)(void *)(unk_19c8), i, (const f32 *)(void *)(unk_3af4), (const f32 *)(void *)(unk_39b4), unk_3a04);
        unk_38c4 = (u8 *)unk_38c4 + 0x30;
        unk_39b4 = (u8 *)unk_39b4 + 0xc;
        unk_39f0 = (u8 *)unk_39f0 + 4;
        unk_1600++;
        unk_1824++;
        unk_1800++;
        unk_3a04 = (u8 *)unk_3a04 + 0x30;
        unk_3af4 = (u8 *)unk_3af4 + 0xc;
        unk_19c8 = (u8 *)unk_19c8 + 0x620;
        i++;
    }
}

#undef FZGX_TYPEDEF_Vec3
#undef FZGX_TYPEDEF_FnObject
#undef FZGX_TYPEDEF_GhostObject
#undef FZGX_TYPEDEF_Rec3F0
#undef FZGX_TYPEDEF_GhostPlayer
#undef FZGX_TYPEDEF_Source
#undef FZGX_TYPEDEF_Sig_fn_1_8D168_Fn1_8D168State
#undef FZGX_TYPEDEF_LocalStruct
#undef FZGX_TYPEDEF_E573CObj
#undef FZGX_TYPEDEF_Camera
#undef FZGX_TYPEDEF_V3
#undef FZGX_TYPEDEF_GVec
#undef FZGX_TYPEDEF_GColor
#undef FZGX_TYPEDEF_Sig_fn_1_87610_Fn187610Object
#undef FZGX_TYPEDEF_Sig_fn_1_87610_Fn187610Data
#undef FZGX_TYPEDEF_GhostVec
#undef FZGX_TYPEDEF_GhostDisplayState
#undef FZGX_TYPEDEF_GhostVec4
#undef FZGX_TYPEDEF_GhostQuat
#undef FZGX_TYPEDEF_ARQRequest

/* fzgx-tu: fn_1_EE530 */

/* Data-ownership blocker: this block is scheduled against a declared 0x3BDC-byte object, which the
   8-byte (*(GV_EE530_lbl_1_bss_7B180 *)&lbl_1_bss_7B180) in globals.h cannot give it (step 2 splits the objects). */
typedef GhostBss GV_EE530_lbl_1_bss_7B180;

#ifndef FZGX_TYPEDEF_Sig_fn_1_87610_Fn187610Data

#define FZGX_TYPEDEF_Sig_fn_1_87610_Fn187610Data

#endif

#ifndef FZGX_TYPEDEF_Sig_fn_1_87610_Fn187610Object

#define FZGX_TYPEDEF_Sig_fn_1_87610_Fn187610Object

#endif

#define eeclamp(x,lo,hi) ((x)<(lo)?(lo):((x)>(hi)?(hi):(x)))

static inline f32 eefade(f32 value) { return 2.0f*(eeclamp(value-15.0f,0.0f,5e+01f)/35.0f); }

#pragma opt_common_subs off

#pragma opt_lifetimes off

void fn_1_EE530(void) {
  u8 *v2;
 f32 **v5;
 u32 *v6;
 u8 *v7, *v8; u32 v10; u8 *v4, *v3, *v1;
 u32 v0;
 s32 v9;
 u32 off;
 u32 v11;
 s32 v13;
 f32 v12;
 f32 v21;
 f32 v30,v29,v31,v32,v33,v34,v35;
 f32 dx;
 s8 v37;
 f32 loc_50[12];
 f32 loc_20[12];
 f32 loc_14[3];
 f32 loc_8[3];
 if ((s32)lbl_1_bss_7B188 != 0) {
 if (lbl_1_bss_7C8CE <= 1) v0=0;
 else if (lbl_1_bss_7C8CE <= 3) v0=1;
 else v0=2;

 v1=(u8 *)(u8 *)lbl_1_bss_7EA44;
 v2=(u8 *)(u32 *)lbl_1_bss_7EB34;
 v3=(u8 *)&lbl_1_bss_7EB70[0];
 v4=(u8 *)&lbl_1_bss_7C980[0];
 v5=(f32 **)(u32 *)&lbl_1_bss_7C780[0];
 v6=&lbl_1_bss_7C9A4[0];
 v7=(u8 *)(u32 *)&lbl_1_bss_7C928[0];
 v8=(u8 *)(u32 *)&lbl_1_bss_7C914[0];
 off=v0*12;
 v9=-32767;
 for(v10=0;v10<lbl_1_bss_7C8CE;v10++) {
 lbl_8006DD14((void *)v1,loc_50);
 v13=*(s32 *)v3;
 *(EEVec *)loc_14=*(EEVec *)v2;
 if(v9<v13) v9=v13;
 if (*(u16 *)v4>1 &&
 !((*(f32 **)v5)[*v6-1] <= (f32)*(u16 *)v4)) {
 v12=0.0f;
 fn_1_56298(v12,v12,v12,v12);
 v12=1.0f;
 fn_1_5621C(v12,v12,v12,v12);
 fn_1_681C((u8)fn_1_5910(),(u32 *)loc_8);
 psvec_sub(loc_14,loc_8,loc_8);
 v12=loc_8[0]*loc_8[0];
 v12=loc_8[1]*loc_8[1]+v12;
 v12=loc_8[2]*loc_8[2]+v12;
 v21=lbl_8006D0B4(v12);
 lbl_8006D668(loc_8);
 psvec_scale(loc_8,0.05f,loc_8);
 psvec_add(loc_14,loc_8,loc_8);
 fn_1_56000(1,3,1);
 lbl_8006DCA4();
 lbl_8006E0A4(loc_8);
 lbl_8006DFC4(loc_50);
 lbl_8006E14C((0.05f+v21)/v21);
 fn_80072558();
 fn_1_55FF0(0.01f);
 if ((s32)lbl_1_bss_7B1A0 != 0 && v10==lbl_1_bss_7C8CE-1) {
 v12=0.7f; fn_1_5621C(v12,v12,1.0f,1.0f);
 } else {v12=1.0f; fn_1_5621C(v12,v12,0.7f,v12);}
 v11=*(u32 *)v7;
 if(v11) {
 fn_1_14E5E4((void *)v11,*(s16 *)((u8 *)*(u32 *)v8+954),0.01f);
 } else {
 v11=*(u32 *)v8;
 if(v11) {
 fn_1_556B8(**(void ***)(off+v11+820));
 lbl_8006DAEC();
 v11=*(u32 *)v8;
 fn_1_87610((Sig_fn_1_87610_Fn187610Object *)v11,(Sig_fn_1_87610_Fn187610Data *)v11);
 v11=*(u32 *)v8;
 fn_1_875B4((void *)v11,(void *)v11,(s8)*(s16 *)(v11+954),0.01f);
 lbl_8006DC20();
 }}
 v12=0.0f; fn_1_5621C(v12,v12,v12,v12);
 fn_1_56000(1,3,1);
 fn_1_681C((u8)fn_1_5910(),(u32 *)loc_8);
 dx=loc_8[0];
 dx-=loc_14[0];
 v29=loc_8[1];
 v29-=loc_14[1];
 v30=loc_8[2];
 v30-=loc_14[2];
 v31=dx*dx;
 v31=v29*v29+v31;
 v31=v30*v30+v31;
 v33=eeclamp(eefade(v31),0.0f,0.5f);
 lbl_8006DCA4();lbl_8006E0A4(loc_14);lbl_8006DFC4(loc_50);fn_80072558();fn_80074A60(4,1);
 if((s32)lbl_1_bss_7B1A0!=0 && v10==lbl_1_bss_7C8CE-1) {
 v12=0.7f;fn_1_5621C(v12,v12,1.0f,1.0f);
 }else {v12=1.0f;fn_1_5621C(v12,v12,0.7f,v12);}
 v11=*(u32 *)v8;
 if(v11) {
 v37=(s8)*(s16 *)(v11+954);
 lbl_8006DB74(loc_20);
 v11=*(u32 *)v8;
 if((*(u32 *)(v11+912)&0x4000000)!=0) {
 v11=*(u32 *)(v11+928);
 if(!v11) return;
 fn_1_14E5E4((void *)v11,v37,v33);
 } else {
 if((s8)*(u8 *)(v11+808)>=41) OSPanic((char *)"ghost.c",3173,(char *)"type is invalid\n");
 {
 u32 object;
 v11=v37*12;
 object=*(u32 *)v8;
 fn_1_556B8(**(void ***)(object+v11+820));
 }
 lbl_8006DAEC();
 v11=*(u32 *)v8;
 fn_1_87610((Sig_fn_1_87610_Fn187610Object *)v11,(Sig_fn_1_87610_Fn187610Data *)v11);
 v11=*(u32 *)v8;
 fn_1_875EC((void *)v11,(void *)v11,(s8)*(s16 *)(v11+954),v33);
 lbl_8006DC20();
 }}
 fn_80074A6C();
 v12=1.0f;fn_1_5621C(v12,v12,v12,v12);fn_1_56000(1,3,1);
 }
 v1+=48; v2+=12; v3+=4; v4+=2; v5++; v6++; v7+=4; v8+=4;
 }
 }
}

#pragma opt_lifetimes reset

#pragma opt_common_subs reset

#undef FZGX_TYPEDEF_Sig_fn_1_87610_Fn187610Data
#undef FZGX_TYPEDEF_Sig_fn_1_87610_Fn187610Object
#undef eeclamp

/* fzgx-tu: fn_1_EEB44 */

/* Data-ownership blocker: this block is scheduled against a declared 0x3BDC-byte object, which the
   8-byte (*(GV_EEB44_lbl_1_bss_7B180 *)&lbl_1_bss_7B180) in globals.h cannot give it (step 2 splits the objects). */
typedef GhostBss GV_EEB44_lbl_1_bss_7B180;

#ifndef FZGX_TYPEDEF_Vec3

#define FZGX_TYPEDEF_Vec3

#endif

#ifndef FZGX_TYPEDEF_GhostPlayer

#define FZGX_TYPEDEF_GhostPlayer

#endif

#ifndef FZGX_TYPEDEF_GhostObject

#define FZGX_TYPEDEF_GhostObject

#endif

void fn_1_EEB44(void)
{
char objName[0x100];
char itemName[0x100];
f32 mtx[3][4];
f32 speed;
u32 packed0;
u32 packed1;
u32 packed2;
s16 angZ;
s16 angY;
s16 angX;
u8 misc;
GhostPlayer *player;
GhostRecord_EEB44 *rec;
GhostRecord_EEB44 **recs;
s16 *course;
u32 ptime;
u32 rtime;
u32 i;
struct { u32 value; } ghostCounter;
union { u8 *slot; GhostObject **objs; } cursor;
union { void **items; u8 *ghost; } otherCursor;
s32 j;
s32 count;
s32 f;
u8 *lapFlags;
u32 ghostIndex;
if ((s32)lbl_1_bss_7B188 != 0 &&lbl_1_bss_7EA2C != 0 ) {
if ((s32)lbl_1_bss_7EA14 != 0) {
lbl_1_data_3E530 = 0;
} else {
i = 0;
cursor.slot = (u8 *)lbl_1_bss_7CA58;
for (; i < 5; i++) {
fn_80008BEC(cursor.slot, 0, 0x30);
cursor.slot += 0x30;
}
if (lbl_1_bss_960 == 9) {
if ((s32)lbl_1_bss_7C848 >= 0 && (s32)lbl_1_bss_7C94C == 0) {
player = fn_1_3F0D8(0, &speed, &misc);
ptime = ((player)->min * 60000 + (player)->sec * 1000 + (player)->ms) ;
rec = (GhostRecord_EEB44 *)(*(u32 *)&lbl_1_bss_7C834[0]);
if (ptime >= ((rec)->min * 60000 + (rec)->sec * 1000 + (rec)->ms) ) {
lbl_1_bss_7C8CC = 3;
} else {
lbl_1_bss_7C8CC = 1;
}
} else if ((s32)lbl_1_bss_7C94C != 0) {
lbl_1_bss_7C8CC = 0;
} else if (lbl_1_bss_7C8CE == 0) {
lbl_1_bss_7C8CC = 0;
}
} else {
if (lbl_1_bss_7C8CE != 0 && (s32)lbl_1_bss_7C94C == 0) {
player = fn_1_3F0D8(0, &speed, &misc);
ptime = ((player)->min * 60000 + (player)->sec * 1000 + (player)->ms) ;
count = lbl_1_bss_7C8CE;
lbl_1_bss_7C8CC = 1;
recs = (GhostRecord_EEB44 **)(u32 *)&lbl_1_bss_7C834[0];
for (j = 0; j < count; j++) {
rec = recs[j];
if (ptime >= ((rec)->min * 60000 + (rec)->sec * 1000 + (rec)->ms) ) {
lbl_1_bss_7C8CC = 3;
}
}
} else if ((s32)lbl_1_bss_7C94C != 0) {
lbl_1_bss_7C8CC = 0;
} else if (lbl_1_bss_7C8CE == 0) {
lbl_1_bss_7C8CC = 0;
}
}
if (lbl_1_bss_7C84C[0] != 0xff) {
player = fn_1_3F0D8(0, &speed, &misc);
ptime = ((player)->min * 60000 + (player)->sec * 1000 + (player)->ms) ;
if ((s32)lbl_1_bss_7B1A0 != 0) {
recs = (GhostRecord_EEB44 **)(u32 *)&lbl_1_bss_7C834[0];
recs += lbl_1_bss_7C8CE;
rec = recs[-2];
rtime = ((rec)->min * 60000 + (rec)->sec * 1000 + (rec)->ms) ;
} else {
recs = (GhostRecord_EEB44 **)(u32 *)&lbl_1_bss_7C834[0];
recs += lbl_1_bss_7C8CE;
rec = recs[-1];
rtime = ((rec)->min * 60000 + (rec)->sec * 1000 + (rec)->ms) ;
}
if (rtime > ptime) {
lbl_1_bss_7C8CD = 1;
} else {
lbl_1_bss_7C8CD = 3;
}
} else {
lbl_1_bss_7C8CD = 0;
}
lbl_1_bss_7EA14 = 1;
fn_1_8645C(0, mtx);
for (f = lbl_1_bss_7B180 - 3; f < lbl_1_bss_7B180; f++) {
if (f > 0 && f < 0x7080) {
lapFlags = (u8 *)(*(u32 *)&lbl_1_bss_7C868);
lapFlags[f] = 1;
}
}
lbl_8006DBAC((Vec3 *)mtx);
fn_8006F5C4(&angX, &angY, &angZ);
((GhostFrame *)lbl_1_bss_7EA2C)->angleY = angZ >> 8;
((GhostFrame *)lbl_1_bss_7EA2C)->angleZ = angY;
((GhostFrame *)lbl_1_bss_7EA2C)->angleX = angX >> 8;
((GhostFrame *)lbl_1_bss_7EA2C)->lapDelta = lbl_1_bss_7B180 - lbl_1_bss_7B184;
packed0 = fn_1_F17B4(&mtx[0][3]);
packed1 = fn_1_F17B4(&mtx[1][3]);
packed2 = fn_1_F17B4(&mtx[2][3]);
ghost_pack_bits(&((GhostFrame *)lbl_1_bss_7EA2C)->packed, &packed0, &packed1, &packed2);
((GhostFrame *)lbl_1_bss_7EA2C)->flags = fn_1_3F114();
((GhostFrame *)lbl_1_bss_7EA2C)->pad = 0;
*(u8 *)lbl_1_bss_7EA30 = 1;
lbl_1_bss_7EA2C += sizeof(GhostFrame);
lbl_1_bss_7EA30++;
lbl_1_bss_7C9A0++;
lbl_1_bss_7B184 = lbl_1_bss_7B180;
lbl_1_bss_7B180++;
lbl_1_bss_7B18C = 1;
lbl_1_data_3E534 = 0;
course = fn_1_86254(0);
if (course != ((void *)0) ) {
lbl_1_data_3E534 = course[3];
}
cursor.objs = (GhostObject **)(u32 *)&lbl_1_bss_7C914[0];
otherCursor.items = (void **)(u32 *)&lbl_1_bss_7C928[0];
{
for (i = 0; i < 5; i++) {
if (cursor.objs[i] != ((void *)0) ) {
if (cursor.objs[i]->handle != -1) {
fn_1_12A734(cursor.objs[i]->handle);
cursor.objs[i]->handle = -1;
}
fn_1_7F934(cursor.objs[i]);
fn_1_46B4(lbl_801A6410, (void *)(cursor.objs[i]), "ghost.c", 0xd89);
sprintf(objName, "carobj[%d]\n", i);
cursor.objs[i] = ((void *)0) ;
}
if (otherCursor.items[i] != ((void *)0) ) {
fn_1_14DBCC(otherCursor.items[i]);
fn_1_46B4(lbl_801A6410, (void *)(otherCursor.items[i]), "ghost.c", 0xd93);
sprintf(itemName, "pcarobj[%d]\n", i);
otherCursor.items[i] = ((void *)0) ;
}
}
}
otherCursor.ghost = (u8 *)lbl_1_bss_7CB48;
for (ghostCounter.value = 0; ghostCounter.value < lbl_1_bss_7C8CE; ghostCounter.value++) {
fn_1_984F0(otherCursor.ghost + ghostCounter.value * 0x620);
}
lbl_1_data_3E530 = 0;
}
}
return;
}

#undef FZGX_TYPEDEF_Vec3
#undef FZGX_TYPEDEF_GhostPlayer
#undef FZGX_TYPEDEF_GhostObject

#ifndef FZGX_TYPEDEF_Vec3

#define FZGX_TYPEDEF_Vec3

#endif

#ifndef FZGX_TYPEDEF_FnObject

#define FZGX_TYPEDEF_FnObject

#endif

#ifndef FZGX_TYPEDEF_GhostObject

#define FZGX_TYPEDEF_GhostObject

#endif

#ifndef FZGX_TYPEDEF_Rec3F0

#define FZGX_TYPEDEF_Rec3F0

#endif

#ifndef FZGX_TYPEDEF_GhostPlayer

#define FZGX_TYPEDEF_GhostPlayer

#endif

#ifndef FZGX_TYPEDEF_Source

#define FZGX_TYPEDEF_Source

#endif

#ifndef FZGX_TYPEDEF_Sig_fn_1_8D168_Fn1_8D168State

#define FZGX_TYPEDEF_Sig_fn_1_8D168_Fn1_8D168State

#endif

#ifndef FZGX_TYPEDEF_LocalStruct

#define FZGX_TYPEDEF_LocalStruct

#endif

#ifndef FZGX_TYPEDEF_E573CObj

#define FZGX_TYPEDEF_E573CObj

#endif

#ifndef FZGX_TYPEDEF_Camera

#define FZGX_TYPEDEF_Camera

#endif

#ifndef FZGX_TYPEDEF_V3

#define FZGX_TYPEDEF_V3

#endif

#ifndef FZGX_TYPEDEF_GVec

#define FZGX_TYPEDEF_GVec

#endif

#ifndef FZGX_TYPEDEF_GColor

#define FZGX_TYPEDEF_GColor

#endif

#ifndef FZGX_TYPEDEF_Sig_fn_1_87610_Fn187610Object

#define FZGX_TYPEDEF_Sig_fn_1_87610_Fn187610Object

#endif

#ifndef FZGX_TYPEDEF_Sig_fn_1_87610_Fn187610Data

#define FZGX_TYPEDEF_Sig_fn_1_87610_Fn187610Data

#endif

#ifndef FZGX_TYPEDEF_GhostVec

#define FZGX_TYPEDEF_GhostVec

#endif

#ifndef FZGX_TYPEDEF_GhostDisplayState

#define FZGX_TYPEDEF_GhostDisplayState

#endif

#ifndef FZGX_TYPEDEF_GhostVec4

#define FZGX_TYPEDEF_GhostVec4

#endif

#ifndef FZGX_TYPEDEF_GhostQuat

#define FZGX_TYPEDEF_GhostQuat

#endif

#ifndef FZGX_TYPEDEF_ARQRequest

#define FZGX_TYPEDEF_ARQRequest

#endif

/* fzgx-tu: fn_1_EF0A0 */

// fn_1_EF0A0: empty in retail (single blr).

void fn_1_EF0A0(void) {
}

/* fzgx-tu: fn_1_EF0A4 */

// fn_1_EF0A4: empty in retail (single blr).

void fn_1_EF0A4(void) {
}

/* fzgx-tu: fn_1_EF0A8 */

/* a 16-byte record of the buffer at lbl_1_bss_7C85C+0x8 */

/* local view of lbl_1_bss_7ECB4 */


void fn_1_EF0A8(void) {
    u8 *flags;
    u32 step;
    Fn1EF0A8Record *dst;
    u32 sum;
    u32 kept;
    u32 count;
    u32 used;
    u32 total;
    u32 i;

    for (i = 0; i < lbl_1_bss_7C8CE; i++) {
        fn_1_F0D10(i, &lbl_1_bss_7EA44[i]);
        fn_1_F0B5C(i, (V3 *)&lbl_1_bss_7EB34[i]);
        fn_1_F0E00(i, &lbl_1_bss_7EB70[i]);
        if (fn_1_3F164() == 0) {
            if (lbl_1_bss_7C980[i] <
                lbl_1_bss_7C780[i][lbl_1_bss_7C9A4[i] - 1]) {
                lbl_1_bss_7C980[i]++;
            }
        }
        fn_1_F0D10(i, lbl_1_bss_7EB84[i]);
        fn_1_F0B5C(i, (V3 *)(void *)((V3 *)(void *)(lbl_1_bss_7EC74[i])));
        fn_1_F143C( (FnObject *)(void *)(&lbl_1_bss_7CB48[i]), i, (const f32 *)(void *)(lbl_1_bss_7EC74[i]), (const f32 *)&lbl_1_bss_7EB34[i], lbl_1_bss_7EB84[i]);
    }
    fn_1_EE530();

    count = lbl_1_bss_7C9A0;
    flags = lbl_1_bss_7C868;
    used = 0;
    for (i = 0; i < count; i++) {
        if (flags[i] != 0) {
            used++;
        }
    }
    for (total = count + 1, step = 1; step <= 40; total++, step++) {
        if ((used + 1 + total / step) * 16 < 0x3E80) {
            break;
        }
    }

    if (step > 40) {
        (*(GV_EF0A0_fzgx_obj_lbl_1_bss_7B190 *)&lbl_1_bss_7B190) = 1;
    } else if (step != 1) {
        dst = (*(GV_EF0A0_lbl_1_bss_7C85C__fzgx_offset_8 *)&lbl_1_bss_7C864);
        sum = 0;
        kept = 0;
        for (i = 0; i < lbl_1_bss_7C9A0; i++) {
            if (i % step == 0 || lbl_1_bss_7C868[i] != 0) {
                kept++;
                *dst = (*(GV_EF0A0_lbl_1_bss_7C85C__fzgx_offset_8 *)&lbl_1_bss_7C864)[i];
                dst->unk_0 = sum;
                sum = 0;
                dst++;
            }
            sum += (*(GV_EF0A0_lbl_1_bss_7C85C__fzgx_offset_8 *)&lbl_1_bss_7C864)[i].unk_0;
        }
        for (i = 0; i < lbl_1_bss_7C9A0; i++) {
            lbl_1_bss_7C868[i] = 0;
        }
        lbl_1_bss_7C9A0 = kept;
    }

    (*(GV_EF0A0_fzgx_obj_lbl_1_bss_7B198 *)&lbl_1_bss_7B198) = 0;
    if ((*(GV_EF0A0_fzgx_obj_lbl_1_bss_7B190 *)&lbl_1_bss_7B190) != 0) {
        lbl_1_data_3E52C = 9;
    } else {
        fn_80008BEC(&(*(GV_EF0A0_fzgx_obj_lbl_1_bss_7ECB4 *)&lbl_1_bss_7ECB4), 0, 0x48);
        fn_1_F190C(0);
        fn_1_F190C(1);
        (*(GV_EF0A0_fzgx_obj_lbl_1_bss_7ECB4 *)&lbl_1_bss_7ECB4).unk_16 = 0;
        lbl_1_data_3E52C = 0xC;
        if (lbl_1_bss_960 != 2) {
            fn_1_48418(2);
            fn_1_159440(2, 0);
        }
    }
}

/* fzgx-tu: fn_1_EF484 */

// fn_1_EF484: empty in retail (single blr).

void fn_1_EF484(void) {
}

/* fzgx-tu: fn_1_EF488 */

void fn_1_EF488(void) {
    fn_1_EE530();
    if (!fn_1_B7C00()) {
        fn_1_B9BE0();
        fn_1_B9DE8(&lbl_1_bss_7ECB4);
        lbl_1_bss_7ECB4.unk_0 = 4;
        lbl_1_bss_7ECB4.unk_4 = 9;
        (*(GV_EF0A0_lbl_1_bss_7EA00 *)&lbl_1_bss_7EA00)[0] = 0;
        lbl_1_data_3E52C = 13;
    }
}

/* fzgx-tu: fn_1_EF4F4 */

// fn_1_EF4F4: empty in retail (single blr).

void fn_1_EF4F4(void) {
}

/* fzgx-tu: fn_1_EF4F8 */

void fn_1_EF4F8(void) {
    struct { u32 * value; } entries;
    s32 i;
    MainRelData *data;
    u32 *global;
    s32 zero;
    s32 status;

    data = &(*(MainRelData *)"OVERTAKE");
    fn_1_EE530();
    status = (s8)fn_1_BA144(&(*(fn_1_EF4F8_Obj_1_bss_7ECB4 *)&lbl_1_bss_7ECB4));
    if (status == 2) {
        fn_1_BC310(&(*(fn_1_EF4F8_Obj_1_bss_7ECB4 *)&lbl_1_bss_7ECB4));
        return;
    }
    if (status == 0) {
        data->state = 5;
        return;
    }

    fn_1_BC29C((u8 *)&lbl_1_bss_7ECB4);
    fn_1_B9C0C();
    entries.value = (u32 *)&(*(fn_1_EF4F8_Obj_1_bss_7C584 *)&lbl_1_bss_7C584);
    global = &(*(u32 *)&lbl_801A6410);
    i = 0;
    zero = 0;
    for (; i < 0x7F; i++) {
        if (*entries.value != 0) {
            fn_1_46B4(*global, (void *)(*entries.value), (const char *)(void *)(&data->work[0xF0]), 0xEBA);
            *entries.value = zero;
        }
        entries.value++;
    }
    data->state = data->saved_state;
    fn_1_1596DC(2);
    fn_1_484CC(2);
}

/* fzgx-tu: fn_1_EF5DC */

// fn_1_EF5DC: empty in retail (single blr).

void fn_1_EF5DC(void) {
}

#undef FZGX_TYPEDEF_Vec3
#undef FZGX_TYPEDEF_FnObject
#undef FZGX_TYPEDEF_GhostObject
#undef FZGX_TYPEDEF_Rec3F0
#undef FZGX_TYPEDEF_GhostPlayer
#undef FZGX_TYPEDEF_Source
#undef FZGX_TYPEDEF_Sig_fn_1_8D168_Fn1_8D168State
#undef FZGX_TYPEDEF_LocalStruct
#undef FZGX_TYPEDEF_E573CObj
#undef FZGX_TYPEDEF_Camera
#undef FZGX_TYPEDEF_V3
#undef FZGX_TYPEDEF_GVec
#undef FZGX_TYPEDEF_GColor
#undef FZGX_TYPEDEF_Sig_fn_1_87610_Fn187610Object
#undef FZGX_TYPEDEF_Sig_fn_1_87610_Fn187610Data
#undef FZGX_TYPEDEF_GhostVec
#undef FZGX_TYPEDEF_GhostDisplayState
#undef FZGX_TYPEDEF_GhostVec4
#undef FZGX_TYPEDEF_GhostQuat
#undef FZGX_TYPEDEF_ARQRequest

#ifndef FZGX_TYPEDEF_Vec3

#define FZGX_TYPEDEF_Vec3

#endif

#ifndef FZGX_TYPEDEF_FnObject

#define FZGX_TYPEDEF_FnObject

#endif

#ifndef FZGX_TYPEDEF_GhostObject

#define FZGX_TYPEDEF_GhostObject

#endif

#ifndef FZGX_TYPEDEF_Rec3F0

#define FZGX_TYPEDEF_Rec3F0

#endif

#ifndef FZGX_TYPEDEF_GhostPlayer

#define FZGX_TYPEDEF_GhostPlayer

#endif

#ifndef FZGX_TYPEDEF_Source

#define FZGX_TYPEDEF_Source

#endif

#ifndef FZGX_TYPEDEF_Sig_fn_1_8D168_Fn1_8D168State

#define FZGX_TYPEDEF_Sig_fn_1_8D168_Fn1_8D168State

#endif

#ifndef FZGX_TYPEDEF_LocalStruct

#define FZGX_TYPEDEF_LocalStruct

#endif

#ifndef FZGX_TYPEDEF_E573CObj

#define FZGX_TYPEDEF_E573CObj

#endif

#ifndef FZGX_TYPEDEF_Camera

#define FZGX_TYPEDEF_Camera

#endif

#ifndef FZGX_TYPEDEF_V3

#define FZGX_TYPEDEF_V3

#endif

#ifndef FZGX_TYPEDEF_GVec

#define FZGX_TYPEDEF_GVec

#endif

#ifndef FZGX_TYPEDEF_GColor

#define FZGX_TYPEDEF_GColor

#endif

#ifndef FZGX_TYPEDEF_Sig_fn_1_87610_Fn187610Object

#define FZGX_TYPEDEF_Sig_fn_1_87610_Fn187610Object

#endif

#ifndef FZGX_TYPEDEF_Sig_fn_1_87610_Fn187610Data

#define FZGX_TYPEDEF_Sig_fn_1_87610_Fn187610Data

#endif

#ifndef FZGX_TYPEDEF_GhostVec

#define FZGX_TYPEDEF_GhostVec

#endif

#ifndef FZGX_TYPEDEF_GhostDisplayState

#define FZGX_TYPEDEF_GhostDisplayState

#endif

#ifndef FZGX_TYPEDEF_GhostVec4

#define FZGX_TYPEDEF_GhostVec4

#endif

#ifndef FZGX_TYPEDEF_GhostQuat

#define FZGX_TYPEDEF_GhostQuat

#endif

#ifndef FZGX_TYPEDEF_ARQRequest

#define FZGX_TYPEDEF_ARQRequest

#endif

/* fzgx-tu: fn_1_EF5E0 */

/* three words copied as one (retail loads two before storing them, MWCC's struct-copy order) */

/* local view of a lbl_1_bss_7B1AC entry */

/* the retail TU's .data objects this function uses, at their retail offsets, so MWCC addresses them off one
 * section base; its .bss primer comes first, which gives the .bss base r30 and the .data base r29 as in retail */


/* the retail TU's .bss objects this function uses, at their retail offsets, so MWCC addresses them off one
 * section base */


void fn_1_EF5E0(void) {
    f32 a;
    u8 b;
    s16 value;
    u8 *record;
    u8 *records;
    void *buffer;

    if (lbl_1_bss_7B188 != 0 && lbl_1_bss_7B18C != 0) {
        fn_1_EE530();
        if ((*(GV_EF5E0_fzgx_obj_lbl_1_bss_7C584 *)&lbl_1_bss_7C584)[0] != NULL) {
            fn_1_46B4(lbl_801A6410, (void *)((*(GV_EF5E0_fzgx_obj_lbl_1_bss_7C584 *)&lbl_1_bss_7C584)[0]), (const char *)"ghost.c", 0xEDD);
        }
        buffer = ((void *)fn_1_4630(lbl_801A6410, 0x3E80, (const char *)"ghost.c", 0xEE0));
        fn_80008BA8(buffer, (*(GV_EF5E0_lbl_1_bss_7C85C__fzgx_offset_8 *)&lbl_1_bss_7C864), 0x3E80);
        record = fn_1_3F0D8(0, &a, &b);
        value = lbl_1_data_3E534;
        (*(GV_EF5E0_fzgx_obj_lbl_1_bss_7B1AC *)&lbl_1_bss_7B1AC)[0].unk_0 = value;
        (*(GV_EF5E0_fzgx_obj_lbl_1_bss_7B1AC *)&lbl_1_bss_7B1AC)[0].unk_1 = lbl_1_bss_7C860[0];
        (*(GV_EF5E0_fzgx_obj_lbl_1_bss_7B1AC *)&lbl_1_bss_7B1AC)[0].unk_18 = (*(GV_EF5E0_lbl_1_bss_7C94C__fzgx_offset_54 *)&lbl_1_bss_7C9A0);
        (*(GV_EF5E0_fzgx_obj_lbl_1_bss_7B1AC *)&lbl_1_bss_7B1AC)[0].unk_1C = *(Fn1EF5E0Words *)(record + 0x1D8);
        (*(GV_EF5E0_fzgx_obj_lbl_1_bss_7B1AC *)&lbl_1_bss_7B1AC)[0].unk_8 = 0x46;
        (*(GV_EF5E0_fzgx_obj_lbl_1_bss_7B1AC *)&lbl_1_bss_7B1AC)[0].unk_9 = 0x5A;
        (*(GV_EF5E0_fzgx_obj_lbl_1_bss_7B1AC *)&lbl_1_bss_7B1AC)[0].unk_A = 0;
        (*(GV_EF5E0_fzgx_obj_lbl_1_bss_7B1AC *)&lbl_1_bss_7B1AC)[0].unk_3 = 1;
        if (value >= 0x29 && value < 0x3A) {
            records = fn_1_36AD0();
            (*(GV_EF5E0_fzgx_obj_lbl_1_bss_7B1AC *)&lbl_1_bss_7B1AC)[0].unk_4 = 1;
            (*(GV_EF5E0_fzgx_obj_lbl_1_bss_7B1AC *)&lbl_1_bss_7B1AC)[0].unk_5 = records[0x81A4];
            (*(GV_EF5E0_fzgx_obj_lbl_1_bss_7B1AC *)&lbl_1_bss_7B1AC)[0].unk_6 = records[0x81AC];
            (*(GV_EF5E0_fzgx_obj_lbl_1_bss_7B1AC *)&lbl_1_bss_7B1AC)[0].unk_7 = records[0x81B4];
        } else {
            (*(GV_EF5E0_fzgx_obj_lbl_1_bss_7B1AC *)&lbl_1_bss_7B1AC)[0].unk_4 = 0;
        }
        (*(GV_EF5E0_fzgx_obj_lbl_1_bss_7B1AC *)&lbl_1_bss_7B1AC)[0].unk_2 = lbl_1_bss_8B3A0.unk_9F << 8;
        (*(GV_EF5E0_fzgx_obj_lbl_1_bss_7C584 *)&lbl_1_bss_7C584)[0] = buffer;
        lbl_1_data_3E52C = 6;
    }
}

/* fzgx-tu: fn_1_EF764 */

// fn_1_EF764: empty in retail (single blr).

void fn_1_EF764(void) {
}

#undef FZGX_TYPEDEF_Vec3
#undef FZGX_TYPEDEF_FnObject
#undef FZGX_TYPEDEF_GhostObject
#undef FZGX_TYPEDEF_Rec3F0
#undef FZGX_TYPEDEF_GhostPlayer
#undef FZGX_TYPEDEF_Source
#undef FZGX_TYPEDEF_Sig_fn_1_8D168_Fn1_8D168State
#undef FZGX_TYPEDEF_LocalStruct
#undef FZGX_TYPEDEF_E573CObj
#undef FZGX_TYPEDEF_Camera
#undef FZGX_TYPEDEF_V3
#undef FZGX_TYPEDEF_GVec
#undef FZGX_TYPEDEF_GColor
#undef FZGX_TYPEDEF_Sig_fn_1_87610_Fn187610Object
#undef FZGX_TYPEDEF_Sig_fn_1_87610_Fn187610Data
#undef FZGX_TYPEDEF_GhostVec
#undef FZGX_TYPEDEF_GhostDisplayState
#undef FZGX_TYPEDEF_GhostVec4
#undef FZGX_TYPEDEF_GhostQuat
#undef FZGX_TYPEDEF_ARQRequest

/* fzgx-tu: fn_1_EF768 */

#ifndef FZGX_TYPEDEF_GhostState

#define FZGX_TYPEDEF_GhostState

#endif


void fn_1_EF768(void) {
    u32 *p;
    u32 i;
    u32 v;
    u32 h;
    Obj_3B34 *o;

    
    fn_1_EE530();
    h = (u32)fn_1_4630(lbl_801A6410, 0x3ea8, (const char *)"ghost.c", 0xf14);
    (*(GV_EF768_lbl_1_bss_7B19C *)&lbl_1_bss_7B19C).unk_1c = h;
    fn_80008BA8((void *)h, (*(GV_EF768_fzgx_obj_lbl_1_bss_7B1AC *)&lbl_1_bss_7B1AC).unk_2c, 0x28);
    fn_80008BA8((void *)((*(GV_EF768_lbl_1_bss_7B19C *)&lbl_1_bss_7B19C).unk_1c + 0x28), (const void *)(*(GV_EF768_fzgx_obj_lbl_1_bss_7C584 *)&lbl_1_bss_7C584).unk_1404[0], 0x3e80);
    o = &(*(GV_EF768_fzgx_obj_lbl_1_bss_7ECB4 *)&lbl_1_bss_7ECB4).unk_3b34;
    o->unk_8 = (*(GV_EF768_lbl_1_bss_7B19C *)&lbl_1_bss_7B19C).unk_1c;
    o->unk_c = 0x3ea8;
    o->unk_10 = 2;
    fn_1_C0510(o);
    p = (*(GV_EF768_fzgx_obj_lbl_1_bss_7C584 *)&lbl_1_bss_7C584).unk_1404;
    for (i = 0; i < 0x7f; i++) {
        v = p[i];
        if (v != 0) {
            fn_1_46B4(lbl_801A6410, (void *)v, (const char *)"ghost.c", 0xf28);
            p[i] = 0;
        }
    }
    lbl_1_data_3E52C = 7;
}

#undef FZGX_TYPEDEF_GhostState

#ifndef FZGX_TYPEDEF_Vec3

#define FZGX_TYPEDEF_Vec3

#endif

#ifndef FZGX_TYPEDEF_FnObject

#define FZGX_TYPEDEF_FnObject

#endif

#ifndef FZGX_TYPEDEF_GhostObject

#define FZGX_TYPEDEF_GhostObject

#endif

#ifndef FZGX_TYPEDEF_Rec3F0

#define FZGX_TYPEDEF_Rec3F0

#endif

#ifndef FZGX_TYPEDEF_GhostPlayer

#define FZGX_TYPEDEF_GhostPlayer

#endif

#ifndef FZGX_TYPEDEF_Source

#define FZGX_TYPEDEF_Source

#endif

#ifndef FZGX_TYPEDEF_Sig_fn_1_8D168_Fn1_8D168State

#define FZGX_TYPEDEF_Sig_fn_1_8D168_Fn1_8D168State

#endif

#ifndef FZGX_TYPEDEF_LocalStruct

#define FZGX_TYPEDEF_LocalStruct

#endif

#ifndef FZGX_TYPEDEF_E573CObj

#define FZGX_TYPEDEF_E573CObj

#endif

#ifndef FZGX_TYPEDEF_Camera

#define FZGX_TYPEDEF_Camera

#endif

#ifndef FZGX_TYPEDEF_V3

#define FZGX_TYPEDEF_V3

#endif

#ifndef FZGX_TYPEDEF_GVec

#define FZGX_TYPEDEF_GVec

#endif

#ifndef FZGX_TYPEDEF_GColor

#define FZGX_TYPEDEF_GColor

#endif

#ifndef FZGX_TYPEDEF_Sig_fn_1_87610_Fn187610Object

#define FZGX_TYPEDEF_Sig_fn_1_87610_Fn187610Object

#endif

#ifndef FZGX_TYPEDEF_Sig_fn_1_87610_Fn187610Data

#define FZGX_TYPEDEF_Sig_fn_1_87610_Fn187610Data

#endif

#ifndef FZGX_TYPEDEF_GhostVec

#define FZGX_TYPEDEF_GhostVec

#endif

#ifndef FZGX_TYPEDEF_GhostDisplayState

#define FZGX_TYPEDEF_GhostDisplayState

#endif

#ifndef FZGX_TYPEDEF_GhostVec4

#define FZGX_TYPEDEF_GhostVec4

#endif

#ifndef FZGX_TYPEDEF_GhostQuat

#define FZGX_TYPEDEF_GhostQuat

#endif

#ifndef FZGX_TYPEDEF_ARQRequest

#define FZGX_TYPEDEF_ARQRequest

#endif

/* fzgx-tu: fn_1_EF85C */

// fn_1_EF85C: empty in retail (single blr).

void fn_1_EF85C(void) {
}

/* fzgx-tu: fn_1_EF860 */

void fn_1_EF860(void) {
        u32 value;

    fn_1_EE530();
    if (!fn_1_B7C00()) {
        if (!fn_1_B7CD4()) {
            value = ((int)fn_1_B7C5C());
            OSReport("result_code: %d\n", value);
        }
        if ((*(GV_EF85C_lbl_1_bss_7B19C *)&lbl_1_bss_7B19C)[0] != 0) {
            fn_1_46B4(lbl_801A6410, (void *)((*(GV_EF85C_lbl_1_bss_7B19C *)&lbl_1_bss_7B19C)[0]),
                      "ghost.c", 0xf44);
            (*(GV_EF85C_lbl_1_bss_7B19C *)&lbl_1_bss_7B19C)[0] = 0;
        }
        if (lbl_1_bss_7ECB4.unk_14 == (s8)8) {
            fn_1_C1394();
            lbl_1_data_3E52C = 0xd;
        } else {
            lbl_1_data_3E52C = 8;
        }
    }
}

/* fzgx-tu: fn_1_EF920 */

// fn_1_EF920: empty in retail (single blr).

void fn_1_EF920(void) {
}

/* fzgx-tu: fn_1_EF924 */

void fn_1_EF924(void) {
    fn_1_EE530();
    lbl_1_data_3E52C = lbl_1_data_3E538;
    fn_1_BC29C((((u8 *)&lbl_1_bss_7ECB4)));
    fn_1_B9C0C();
    fn_1_1596DC(2);
    fn_1_484CC(2);
}

#undef FZGX_TYPEDEF_Vec3
#undef FZGX_TYPEDEF_FnObject
#undef FZGX_TYPEDEF_GhostObject
#undef FZGX_TYPEDEF_Rec3F0
#undef FZGX_TYPEDEF_GhostPlayer
#undef FZGX_TYPEDEF_Source
#undef FZGX_TYPEDEF_Sig_fn_1_8D168_Fn1_8D168State
#undef FZGX_TYPEDEF_LocalStruct
#undef FZGX_TYPEDEF_E573CObj
#undef FZGX_TYPEDEF_Camera
#undef FZGX_TYPEDEF_V3
#undef FZGX_TYPEDEF_GVec
#undef FZGX_TYPEDEF_GColor
#undef FZGX_TYPEDEF_Sig_fn_1_87610_Fn187610Object
#undef FZGX_TYPEDEF_Sig_fn_1_87610_Fn187610Data
#undef FZGX_TYPEDEF_GhostVec
#undef FZGX_TYPEDEF_GhostDisplayState
#undef FZGX_TYPEDEF_GhostVec4
#undef FZGX_TYPEDEF_GhostQuat
#undef FZGX_TYPEDEF_ARQRequest

#ifndef FZGX_TYPEDEF_Vec3

#define FZGX_TYPEDEF_Vec3

#endif

#ifndef FZGX_TYPEDEF_FnObject

#define FZGX_TYPEDEF_FnObject

#endif

#ifndef FZGX_TYPEDEF_GhostObject

#define FZGX_TYPEDEF_GhostObject

#endif

#ifndef FZGX_TYPEDEF_Rec3F0

#define FZGX_TYPEDEF_Rec3F0

#endif

#ifndef FZGX_TYPEDEF_GhostPlayer

#define FZGX_TYPEDEF_GhostPlayer

#endif

#ifndef FZGX_TYPEDEF_Source

#define FZGX_TYPEDEF_Source

#endif

#ifndef FZGX_TYPEDEF_Sig_fn_1_8D168_Fn1_8D168State

#define FZGX_TYPEDEF_Sig_fn_1_8D168_Fn1_8D168State

#endif

#ifndef FZGX_TYPEDEF_LocalStruct

#define FZGX_TYPEDEF_LocalStruct

#endif

#ifndef FZGX_TYPEDEF_E573CObj

#define FZGX_TYPEDEF_E573CObj

#endif

#ifndef FZGX_TYPEDEF_Camera

#define FZGX_TYPEDEF_Camera

#endif

#ifndef FZGX_TYPEDEF_V3

#define FZGX_TYPEDEF_V3

#endif

#ifndef FZGX_TYPEDEF_GVec

#define FZGX_TYPEDEF_GVec

#endif

#ifndef FZGX_TYPEDEF_GColor

#define FZGX_TYPEDEF_GColor

#endif

#ifndef FZGX_TYPEDEF_Sig_fn_1_87610_Fn187610Object

#define FZGX_TYPEDEF_Sig_fn_1_87610_Fn187610Object

#endif

#ifndef FZGX_TYPEDEF_Sig_fn_1_87610_Fn187610Data

#define FZGX_TYPEDEF_Sig_fn_1_87610_Fn187610Data

#endif

#ifndef FZGX_TYPEDEF_GhostVec

#define FZGX_TYPEDEF_GhostVec

#endif

#ifndef FZGX_TYPEDEF_GhostDisplayState

#define FZGX_TYPEDEF_GhostDisplayState

#endif

#ifndef FZGX_TYPEDEF_GhostVec4

#define FZGX_TYPEDEF_GhostVec4

#endif

#ifndef FZGX_TYPEDEF_GhostQuat

#define FZGX_TYPEDEF_GhostQuat

#endif

#ifndef FZGX_TYPEDEF_ARQRequest

#define FZGX_TYPEDEF_ARQRequest

#endif

/* fzgx-tu: fn_1_EF978 */

// fn_1_EF978: empty in retail (single blr).

void fn_1_EF978(void) {
}

/* fzgx-tu: fn_1_EF97C */

void fn_1_EF97C(void) {
    
    fn_1_EE530();

    if ((lbl_1_bss_9F8[0].pressed.buttons >> 8) & 1) {
        lbl_1_data_3E52C = 10;
    }

    fn_1_49410();
    fn_1_495FC();
    fn_1_496FC(3.2e+02f, 2.4e+02f);
    fn_1_495C8(9);

    if (lbl_1_bss_7B198) {
        fn_1_4AE0C("\x82\xc7\x82\xbf\x82\xe7\x82\xcc\x83X\x83\x8d\x83""b\x83g\x82\xc9\x82\xe0\n\x83\x81\x83\x82\x83\x8a\x81[\x83J\x81[\x83h\x82\xaa\x82\xcd\x82\xa2\x82\xc1\x82\xc4\x82\xdc\x82\xb9\x82\xf1\nA\x83{\x83^\x83\x93\x82\xf0\x82\xa8\x82\xb5\x82\xc4\x82\xad\x82\xbe\x82\xb3\x82\xa2");
    } else {
        fn_1_4AE0C("\x83S\x81[\x83X\x83g\x83""f\x81[\x83^\x82\xaa\x82\xa8\x82\xa8\x82\xab\x82\xb7\x82\xac\x82\xc4\n\x83Z\x81[\x83u\x82\xc5\x82\xab\x82\xdc\x82\xb9\x82\xf1\n\nA\x83{\x83^\x83\x93\x82\xf0\x82\xa8\x82\xb5\x82\xc4\x82\xad\x82\xbe\x82\xb3\x82\xa2");
    }
}

/* fzgx-tu: fn_1_EFA18 */

// fn_1_EFA18: empty in retail (single blr).

void fn_1_EFA18(void) {
}

/* fzgx-tu: fn_1_EFA1C */

void fn_1_EFA1C(void) {
    fn_1_EE530();
    lbl_1_data_3E52C = lbl_1_data_3E538;
}

/* fzgx-tu: fn_1_EFA4C */

// fn_1_EFA4C: empty in retail (single blr).

void fn_1_EFA4C(void) {
}

/* fzgx-tu: ghost_reset */

void ghost_reset(void) {
    (*(GV_EF978_lbl_1_bss_7C85C__fzgx_offset_72 *)&lbl_1_bss_7C8CE)[0] = 0;
    lbl_1_data_3E52C = -1;
    fn_1_F1D70();
}

/* fzgx-tu: fn_1_EFA88 */

// fn_1_EFA88: empty in retail (single blr).

void fn_1_EFA88(void) {
}

#undef FZGX_TYPEDEF_Vec3
#undef FZGX_TYPEDEF_FnObject
#undef FZGX_TYPEDEF_GhostObject
#undef FZGX_TYPEDEF_Rec3F0
#undef FZGX_TYPEDEF_GhostPlayer
#undef FZGX_TYPEDEF_Source
#undef FZGX_TYPEDEF_Sig_fn_1_8D168_Fn1_8D168State
#undef FZGX_TYPEDEF_LocalStruct
#undef FZGX_TYPEDEF_E573CObj
#undef FZGX_TYPEDEF_Camera
#undef FZGX_TYPEDEF_V3
#undef FZGX_TYPEDEF_GVec
#undef FZGX_TYPEDEF_GColor
#undef FZGX_TYPEDEF_Sig_fn_1_87610_Fn187610Object
#undef FZGX_TYPEDEF_Sig_fn_1_87610_Fn187610Data
#undef FZGX_TYPEDEF_GhostVec
#undef FZGX_TYPEDEF_GhostDisplayState
#undef FZGX_TYPEDEF_GhostVec4
#undef FZGX_TYPEDEF_GhostQuat
#undef FZGX_TYPEDEF_ARQRequest

#ifndef FZGX_TYPEDEF_Vec3

#define FZGX_TYPEDEF_Vec3

#endif

#ifndef FZGX_TYPEDEF_FnObject

#define FZGX_TYPEDEF_FnObject

#endif

#ifndef FZGX_TYPEDEF_GhostObject

#define FZGX_TYPEDEF_GhostObject

#endif

#ifndef FZGX_TYPEDEF_Rec3F0

#define FZGX_TYPEDEF_Rec3F0

#endif

#ifndef FZGX_TYPEDEF_GhostPlayer

#define FZGX_TYPEDEF_GhostPlayer

#endif

#ifndef FZGX_TYPEDEF_Source

#define FZGX_TYPEDEF_Source

#endif

#ifndef FZGX_TYPEDEF_Sig_fn_1_8D168_Fn1_8D168State

#define FZGX_TYPEDEF_Sig_fn_1_8D168_Fn1_8D168State

#endif

#ifndef FZGX_TYPEDEF_LocalStruct

#define FZGX_TYPEDEF_LocalStruct

#endif

#ifndef FZGX_TYPEDEF_E573CObj

#define FZGX_TYPEDEF_E573CObj

#endif

#ifndef FZGX_TYPEDEF_Camera

#define FZGX_TYPEDEF_Camera

#endif

#ifndef FZGX_TYPEDEF_V3

#define FZGX_TYPEDEF_V3

#endif

#ifndef FZGX_TYPEDEF_GVec

#define FZGX_TYPEDEF_GVec

#endif

#ifndef FZGX_TYPEDEF_GColor

#define FZGX_TYPEDEF_GColor

#endif

#ifndef FZGX_TYPEDEF_Sig_fn_1_87610_Fn187610Object

#define FZGX_TYPEDEF_Sig_fn_1_87610_Fn187610Object

#endif

#ifndef FZGX_TYPEDEF_Sig_fn_1_87610_Fn187610Data

#define FZGX_TYPEDEF_Sig_fn_1_87610_Fn187610Data

#endif

#ifndef FZGX_TYPEDEF_GhostVec

#define FZGX_TYPEDEF_GhostVec

#endif

#ifndef FZGX_TYPEDEF_GhostDisplayState

#define FZGX_TYPEDEF_GhostDisplayState

#endif

#ifndef FZGX_TYPEDEF_GhostVec4

#define FZGX_TYPEDEF_GhostVec4

#endif

#ifndef FZGX_TYPEDEF_GhostQuat

#define FZGX_TYPEDEF_GhostQuat

#endif

#ifndef FZGX_TYPEDEF_ARQRequest

#define FZGX_TYPEDEF_ARQRequest

#endif

/* fzgx-tu: fn_1_EFA8C */


/* the retail TU's .data objects this function uses, at their retail offsets, so MWCC addresses them off one
 * section base */


static inline void fn_1_EFA8C_store_record(u32 idx, u32 i, GhostRec *rec, u32 *x, u32 *y, u32 *z) {
    fn_1_F18C0(rec->unk_8, x, y, z);
    lbl_1_bss_7C794[idx][i] = fn_1_F1650(x);
    lbl_1_bss_7C7A8[idx][i] = fn_1_F1650(y);
    lbl_1_bss_7C7BC[idx][i] = fn_1_F1650(z);
    lbl_1_bss_7C7D0[idx][i] = rec->unk_2;
    lbl_1_bss_7C7E4[idx][i] = rec->unk_4;
    lbl_1_bss_7C7F8[idx][i] = rec->unk_3;
    lbl_1_bss_7C80C[idx][i] = rec->unk_1;
    lbl_1_bss_7C820[idx][i] = rec->unk_6;
}

void fn_1_EFA8C(void) {
    u32 idx;
    GhostRec *buf;
    GhostHeader *hdr;
    u32 i;
    u32 last;
    f32 t;
    u32 x;
    u32 y;
    u32 z;
    char msg[0x100];
    char msg2[0x100];

    for (i = 0; i < lbl_1_bss_7C8D4[0]; i++) {
        if (lbl_1_bss_7C780[i] != NULL) {
            fn_1_46B4( (u32)(void *)(lbl_801A6410), (void *)(lbl_1_bss_7C780[i]), (const char *)"ghost.c", 0xFA4);
            lbl_1_bss_7C780[i] = NULL;
        }
        if (lbl_1_bss_7C794[i] != NULL) {
            fn_1_46B4( (u32)(void *)(lbl_801A6410), (void *)(lbl_1_bss_7C794[i]), (const char *)"ghost.c", 0xFA5);
            lbl_1_bss_7C794[i] = NULL;
        }
        if (lbl_1_bss_7C7A8[i] != NULL) {
            fn_1_46B4( (u32)(void *)(lbl_801A6410), (void *)(lbl_1_bss_7C7A8[i]), (const char *)"ghost.c", 0xFA6);
            lbl_1_bss_7C7A8[i] = NULL;
        }
        if (lbl_1_bss_7C7BC[i] != NULL) {
            fn_1_46B4( (u32)(void *)(lbl_801A6410), (void *)(lbl_1_bss_7C7BC[i]), (const char *)"ghost.c", 0xFA7);
            lbl_1_bss_7C7BC[i] = NULL;
        }
        if (lbl_1_bss_7C7D0[i] != NULL) {
            fn_1_46B4( (u32)(void *)(lbl_801A6410), (void *)(lbl_1_bss_7C7D0[i]), (const char *)"ghost.c", 0xFA8);
            lbl_1_bss_7C7D0[i] = NULL;
        }
        if (lbl_1_bss_7C7E4[i] != NULL) {
            fn_1_46B4( (u32)(void *)(lbl_801A6410), (void *)(lbl_1_bss_7C7E4[i]), (const char *)"ghost.c", 0xFA9);
            lbl_1_bss_7C7E4[i] = NULL;
        }
        if (lbl_1_bss_7C7F8[i] != NULL) {
            fn_1_46B4( (u32)(void *)(lbl_801A6410), (void *)(lbl_1_bss_7C7F8[i]), (const char *)"ghost.c", 0xFAA);
            lbl_1_bss_7C7F8[i] = NULL;
        }
        if (lbl_1_bss_7C80C[i] != NULL) {
            fn_1_46B4( (u32)(void *)(lbl_801A6410), (void *)(lbl_1_bss_7C80C[i]), (const char *)"ghost.c", 0xFAB);
            lbl_1_bss_7C80C[i] = NULL;
        }
        if (lbl_1_bss_7C820[i] != NULL) {
            fn_1_46B4( (u32)(void *)(lbl_801A6410), (void *)(lbl_1_bss_7C820[i]), (const char *)"ghost.c", 0xFAC);
            lbl_1_bss_7C820[i] = NULL;
        }
        sprintf(msg, "save_???[%d]\n", i);
    }

    for (idx = 0; idx < lbl_1_bss_7C8D4[0]; idx++) {
        lbl_1_bss_7C9A4[idx] = (*(GV_EFA8C_lbl_1_bss_7C584__fzgx_offset_2B0 *)&lbl_1_bss_7C834)[idx]->unk_18;
        lbl_1_bss_7C794[idx] = ((void *)fn_1_4630(lbl_801A6410, lbl_1_bss_7C9A4[idx] * 4, (const char *)"ghost.c", 0xFB8));
        lbl_1_bss_7C7A8[idx] = ((void *)fn_1_4630(lbl_801A6410, lbl_1_bss_7C9A4[idx] * 4, (const char *)"ghost.c", 0xFB9));
        lbl_1_bss_7C7BC[idx] = ((void *)fn_1_4630(lbl_801A6410, lbl_1_bss_7C9A4[idx] * 4, (const char *)"ghost.c", 0xFBA));
        lbl_1_bss_7C780[idx] = ((void *)fn_1_4630(lbl_801A6410, lbl_1_bss_7C9A4[idx] * 4, (const char *)"ghost.c", 0xFBB));
        lbl_1_bss_7C7D0[idx] = ((void *)fn_1_4630(lbl_801A6410, lbl_1_bss_7C9A4[idx], (const char *)"ghost.c", 0xFBC));
        lbl_1_bss_7C7E4[idx] = ((void *)fn_1_4630(lbl_801A6410, lbl_1_bss_7C9A4[idx] * 2, (const char *)"ghost.c", 0xFBD));
        lbl_1_bss_7C7F8[idx] = ((void *)fn_1_4630(lbl_801A6410, lbl_1_bss_7C9A4[idx], (const char *)"ghost.c", 0xFBE));
        lbl_1_bss_7C80C[idx] = ((void *)fn_1_4630(lbl_801A6410, lbl_1_bss_7C9A4[idx], (const char *)"ghost.c", 0xFBF));
        lbl_1_bss_7C820[idx] = ((void *)fn_1_4630(lbl_801A6410, lbl_1_bss_7C9A4[idx] * 2, (const char *)"ghost.c", 0xFC0));
        sprintf(msg2, "save_???[%d]\n", idx);
    }

    for (idx = 0; idx < lbl_1_bss_7C8D4[0]; idx++) {
        buf = (GhostRec *)((*(GV_EFA8C_lbl_1_bss_7C584__fzgx_offset_2B0 *)&lbl_1_bss_7C834)[idx] + 1);
        t = 0.0f;
        for (i = 0; i < lbl_1_bss_7C9A4[idx] - 1; i++) {
            lbl_1_bss_7C780[idx][i] = t;
            fn_1_EFA8C_store_record(idx, i, &buf[i], &x, &y, &z);
            t += buf[i + 1].unk_0;
        }

        last = lbl_1_bss_7C9A4[idx] - 1;
        lbl_1_bss_7C780[idx][last] = t;
        fn_1_EFA8C_store_record(idx, last, &buf[last], &x, &y, &z);

        hdr = (*(GV_EFA8C_lbl_1_bss_7C584__fzgx_offset_2B0 *)&lbl_1_bss_7C834)[idx];
        lbl_1_bss_7C98C[idx] = hdr->unk_25 * 1000 + hdr->unk_24 * 60000 + hdr->unk_26;
    }
    lbl_1_data_3E52C = 0x10;
}

/* fzgx-tu: fn_1_F0164 */

// fn_1_F0164: empty in retail (single blr).

void fn_1_F0164(void) {
}

#undef FZGX_TYPEDEF_Vec3
#undef FZGX_TYPEDEF_FnObject
#undef FZGX_TYPEDEF_GhostObject
#undef FZGX_TYPEDEF_Rec3F0
#undef FZGX_TYPEDEF_GhostPlayer
#undef FZGX_TYPEDEF_Source
#undef FZGX_TYPEDEF_Sig_fn_1_8D168_Fn1_8D168State
#undef FZGX_TYPEDEF_LocalStruct
#undef FZGX_TYPEDEF_E573CObj
#undef FZGX_TYPEDEF_Camera
#undef FZGX_TYPEDEF_V3
#undef FZGX_TYPEDEF_GVec
#undef FZGX_TYPEDEF_GColor
#undef FZGX_TYPEDEF_Sig_fn_1_87610_Fn187610Object
#undef FZGX_TYPEDEF_Sig_fn_1_87610_Fn187610Data
#undef FZGX_TYPEDEF_GhostVec
#undef FZGX_TYPEDEF_GhostDisplayState
#undef FZGX_TYPEDEF_GhostVec4
#undef FZGX_TYPEDEF_GhostQuat
#undef FZGX_TYPEDEF_ARQRequest

/* fzgx-tu: fn_1_F0168 */

#ifndef FZGX_TYPEDEF_GhostDisplayState

#define FZGX_TYPEDEF_GhostDisplayState

#endif

#ifndef FZGX_TYPEDEF_GhostEntry

#define FZGX_TYPEDEF_GhostEntry

#endif


void fn_1_F0168(void)
{
    s32 *loaded = lbl_1_bss_7C95C;
    s16 *ids = lbl_1_bss_7C950;
    f32 **xs = lbl_1_bss_7C794;
    f32 **ys;
    GhostEntry *entry = (GhostEntry *)&lbl_1_bss_7C9B8;
    u8 (*colors)[3] = lbl_1_bss_7C970.unk_0;
    void **outX = lbl_1_bss_7C86C;
    u32 *frames = lbl_1_bss_7C9A4;
    f32 **times = lbl_1_bss_7C780;
    void **outY = lbl_1_bss_7C880;
    void **outZ;
    f32 **zs;
    void **outRot;
    u8 **rotZ;
    s16 **rotY;
    u8 **rotX;
    u16 *flags;
    u32 i;
    u8 count;
    GhostDisplayState state;
    char name[0x20];
    char text[0x30];
    u8 buf[0xa20] __attribute__((aligned(32)));

    ys = lbl_1_bss_7C7A8;
    outZ = lbl_1_bss_7C894;
    zs = lbl_1_bss_7C7BC;
    outRot = lbl_1_bss_7C8A8;
    rotZ = lbl_1_bss_7C7F8;
    rotY = lbl_1_bss_7C7E4;
    rotX = lbl_1_bss_7C7D0;
    flags = lbl_1_bss_7C980;

    for (i = 0; i < lbl_1_bss_7C8CE; i++) {
        if (*loaded == 0) {
            fn_1_80058((s8)*ids, entry);
            count = lbl_1_bss_7C8CE;
            entry->index = i;
            if (count <= 1) {
                entry->kind = 1;
            } else if (count <= 3) {
                entry->kind = 2;
            } else {
                entry->kind = 4;
            }
            fn_1_7F518(entry->id, name, 0);
            if (entry->kind == 2) {
                sprintf(text, "vehicle/%s_e.arc.lz", name);
            } else {
                sprintf(text, "vehicle/%s_p.arc.lz", name);
            }
            fn_1_465D0(text, 1);
            entry++;
        } else {
            if (lbl_1_bss_7C8CE <= 1) {
                state.flags = 1;
            } else if (lbl_1_bss_7C8CE <= 3) {
                state.flags = 2;
            } else {
                state.flags = 4;
            }
            state.r = (*colors)[0];
            state.g = (*colors)[1];
            state.b = (*colors)[2];
            fn_80006E10("vehicle_parts/");
            fn_1_14F46C(&state, buf);
            fn_80006E10("..");
        }

        if (*outX != NULL) {
            fn_1_46B4(lbl_801A6410, *outX, "ghost.c", 0x1039);
        }
        *outX = fn_1_4630(lbl_801A6410, *frames << 2, "ghost.c", 0x103a);
        fn_1_F4F08(*frames, *times, *xs, *outX);

        if (*outY != NULL) {
            fn_1_46B4(lbl_801A6410, *outY, "ghost.c", 0x103d);
        }
        *outY = fn_1_4630(lbl_801A6410, *frames << 2, "ghost.c", 0x103e);
        fn_1_F4F08(*frames, *times, *ys, *outY);

        if (*outZ != NULL) {
            fn_1_46B4(lbl_801A6410, *outZ, "ghost.c", 0x1041);
        }
        *outZ = fn_1_4630(lbl_801A6410, *frames << 2, "ghost.c", 0x1042);
        fn_1_F4F08(*frames, *times, *zs, *outZ);

        if (*outRot != NULL) {
            fn_1_46B4(lbl_801A6410, *outRot, "ghost.c", 0x1047);
        }
        *outRot = fn_1_4630(lbl_801A6410, *frames << 4, "ghost.c", 0x1048);
        fn_1_F1300(*frames, *outRot, *rotX, *rotY, *rotZ);

        *flags = 0;
        loaded++;
        ids++;
        xs++;
        colors++;
        outX++;
        frames++;
        times++;
        outY++;
        ys++;
        outZ++;
        zs++;
        outRot++;
        rotZ++;
        rotY++;
        rotX++;
        flags++;
    }
    lbl_1_bss_7C940 = 0;
    lbl_1_data_3E52C = -1;
}

#undef FZGX_TYPEDEF_GhostDisplayState
#undef FZGX_TYPEDEF_GhostEntry

#ifndef FZGX_TYPEDEF_Vec3

#define FZGX_TYPEDEF_Vec3

#endif

#ifndef FZGX_TYPEDEF_FnObject

#define FZGX_TYPEDEF_FnObject

#endif

#ifndef FZGX_TYPEDEF_GhostObject

#define FZGX_TYPEDEF_GhostObject

#endif

#ifndef FZGX_TYPEDEF_Rec3F0

#define FZGX_TYPEDEF_Rec3F0

#endif

#ifndef FZGX_TYPEDEF_GhostPlayer

#define FZGX_TYPEDEF_GhostPlayer

#endif

#ifndef FZGX_TYPEDEF_Source

#define FZGX_TYPEDEF_Source

#endif

#ifndef FZGX_TYPEDEF_Sig_fn_1_8D168_Fn1_8D168State

#define FZGX_TYPEDEF_Sig_fn_1_8D168_Fn1_8D168State

#endif

#ifndef FZGX_TYPEDEF_LocalStruct

#define FZGX_TYPEDEF_LocalStruct

#endif

#ifndef FZGX_TYPEDEF_E573CObj

#define FZGX_TYPEDEF_E573CObj

#endif

#ifndef FZGX_TYPEDEF_Camera

#define FZGX_TYPEDEF_Camera

#endif

#ifndef FZGX_TYPEDEF_V3

#define FZGX_TYPEDEF_V3

#endif

#ifndef FZGX_TYPEDEF_GVec

#define FZGX_TYPEDEF_GVec

#endif

#ifndef FZGX_TYPEDEF_GColor

#define FZGX_TYPEDEF_GColor

#endif

#ifndef FZGX_TYPEDEF_Sig_fn_1_87610_Fn187610Object

#define FZGX_TYPEDEF_Sig_fn_1_87610_Fn187610Object

#endif

#ifndef FZGX_TYPEDEF_Sig_fn_1_87610_Fn187610Data

#define FZGX_TYPEDEF_Sig_fn_1_87610_Fn187610Data

#endif

#ifndef FZGX_TYPEDEF_GhostVec

#define FZGX_TYPEDEF_GhostVec

#endif

#ifndef FZGX_TYPEDEF_GhostDisplayState

#define FZGX_TYPEDEF_GhostDisplayState

#endif

#ifndef FZGX_TYPEDEF_GhostVec4

#define FZGX_TYPEDEF_GhostVec4

#endif

#ifndef FZGX_TYPEDEF_GhostQuat

#define FZGX_TYPEDEF_GhostQuat

#endif

#ifndef FZGX_TYPEDEF_ARQRequest

#define FZGX_TYPEDEF_ARQRequest

#endif

/* fzgx-tu: fn_1_F0508 */


static inline void fn_1_F0508_store_record(u32 idx, u32 i, GhostRec *rec) {
    u32 z;
    u32 y;
    u32 x;

    fn_1_F18C0(rec->unk_8, &x, &y, &z);
    lbl_1_bss_7C794[idx][i] = fn_1_F1650(&x);
    lbl_1_bss_7C7A8[idx][i] = fn_1_F1650(&y);
    lbl_1_bss_7C7BC[idx][i] = fn_1_F1650(&z);
    lbl_1_bss_7C7D0[idx][i] = rec->unk_2;
    lbl_1_bss_7C7E4[idx][i] = rec->unk_4;
    lbl_1_bss_7C7F8[idx][i] = rec->unk_3;
    lbl_1_bss_7C80C[idx][i] = rec->unk_1;
    lbl_1_bss_7C820[idx][i] = rec->unk_6;
}

void fn_1_F0508(void) {
    u32 idx;
    u8 *src;
    GhostRec *buf;
    GhostHeader *hdr;
    u32 i;
    u32 last;
    f32 t;
    char msg[0x100];
    char msg2[0x100];

    idx = (lbl_1_bss_960 == 9) ? 0 : lbl_1_bss_7C8CE - 1;
    src = (*(GV_F0508_lbl_1_bss_7C8CE__fzgx_offset_2 *)&lbl_1_bss_7C8D0);
    fn_80008BA8((*(GV_F0508_lbl_1_bss_7C584__fzgx_offset_2B0 *)&lbl_1_bss_7C834)[idx], src, 0x28);
    buf = ((void *)fn_1_4630(lbl_801A6410, 0x3E80, (const char *)((((char *)"ghost.c"))), 0x106E));
    fn_80008BA8(buf, src + 0x28, 0x3E80);
    (*(GV_F0508_lbl_1_bss_7C94C__fzgx_offset_4 *)&lbl_1_bss_7C950)[idx] = (*(GV_F0508_lbl_1_bss_7C584__fzgx_offset_2B0 *)&lbl_1_bss_7C834)[idx]->unk_0;

    if (lbl_1_bss_7C780[idx] != NULL) {
        fn_1_46B4( (u32)(void *)(lbl_801A6410), (void *)(lbl_1_bss_7C780[idx]), (const char *)((((char *)"ghost.c"))), 0x1078);
        lbl_1_bss_7C780[idx] = NULL;
    }
    if (lbl_1_bss_7C794[idx] != NULL) {
        fn_1_46B4( (u32)(void *)(lbl_801A6410), (void *)(lbl_1_bss_7C794[idx]), (const char *)((((char *)"ghost.c"))), 0x1079);
        lbl_1_bss_7C794[idx] = NULL;
    }
    if (lbl_1_bss_7C7A8[idx] != NULL) {
        fn_1_46B4( (u32)(void *)(lbl_801A6410), (void *)(lbl_1_bss_7C7A8[idx]), (const char *)((((char *)"ghost.c"))), 0x107A);
        lbl_1_bss_7C7A8[idx] = NULL;
    }
    if (lbl_1_bss_7C7BC[idx] != NULL) {
        fn_1_46B4( (u32)(void *)(lbl_801A6410), (void *)(lbl_1_bss_7C7BC[idx]), (const char *)((((char *)"ghost.c"))), 0x107B);
        lbl_1_bss_7C7BC[idx] = NULL;
    }
    if (lbl_1_bss_7C7D0[idx] != NULL) {
        fn_1_46B4( (u32)(void *)(lbl_801A6410), (void *)(lbl_1_bss_7C7D0[idx]), (const char *)((((char *)"ghost.c"))), 0x107C);
        lbl_1_bss_7C7D0[idx] = NULL;
    }
    if (lbl_1_bss_7C7E4[idx] != NULL) {
        fn_1_46B4( (u32)(void *)(lbl_801A6410), (void *)(lbl_1_bss_7C7E4[idx]), (const char *)((((char *)"ghost.c"))), 0x107D);
        lbl_1_bss_7C7E4[idx] = NULL;
    }
    if (lbl_1_bss_7C7F8[idx] != NULL) {
        fn_1_46B4( (u32)(void *)(lbl_801A6410), (void *)(lbl_1_bss_7C7F8[idx]), (const char *)((((char *)"ghost.c"))), 0x107E);
        lbl_1_bss_7C7F8[idx] = NULL;
    }
    if (lbl_1_bss_7C80C[idx] != NULL) {
        fn_1_46B4( (u32)(void *)(lbl_801A6410), (void *)(lbl_1_bss_7C80C[idx]), (const char *)((((char *)"ghost.c"))), 0x107F);
        lbl_1_bss_7C80C[idx] = NULL;
    }
    if (lbl_1_bss_7C820[idx] != NULL) {
        fn_1_46B4( (u32)(void *)(lbl_801A6410), (void *)(lbl_1_bss_7C820[idx]), (const char *)((((char *)"ghost.c"))), 0x1080);
        lbl_1_bss_7C820[idx] = NULL;
    }

    sprintf(msg, (((char *)"save_\?\?\?[%d]\n")), idx);
    lbl_1_bss_7C9A4[idx] = (*(GV_F0508_lbl_1_bss_7C584__fzgx_offset_2B0 *)&lbl_1_bss_7C834)[idx]->unk_18;
    lbl_1_bss_7C794[idx] = ((void *)fn_1_4630(lbl_801A6410, lbl_1_bss_7C9A4[idx] * 4, (const char *)((((char *)"ghost.c"))), 0x108A));
    lbl_1_bss_7C7A8[idx] = ((void *)fn_1_4630(lbl_801A6410, lbl_1_bss_7C9A4[idx] * 4, (const char *)((((char *)"ghost.c"))), 0x108B));
    lbl_1_bss_7C7BC[idx] = ((void *)fn_1_4630(lbl_801A6410, lbl_1_bss_7C9A4[idx] * 4, (const char *)((((char *)"ghost.c"))), 0x108C));
    lbl_1_bss_7C780[idx] = ((void *)fn_1_4630(lbl_801A6410, lbl_1_bss_7C9A4[idx] * 4, (const char *)((((char *)"ghost.c"))), 0x108D));
    lbl_1_bss_7C7D0[idx] = ((void *)fn_1_4630(lbl_801A6410, lbl_1_bss_7C9A4[idx], (const char *)((((char *)"ghost.c"))), 0x108E));
    lbl_1_bss_7C7E4[idx] = ((void *)fn_1_4630(lbl_801A6410, lbl_1_bss_7C9A4[idx] * 2, (const char *)((((char *)"ghost.c"))), 0x108F));
    lbl_1_bss_7C7F8[idx] = ((void *)fn_1_4630(lbl_801A6410, lbl_1_bss_7C9A4[idx], (const char *)((((char *)"ghost.c"))), 0x1090));
    lbl_1_bss_7C80C[idx] = ((void *)fn_1_4630(lbl_801A6410, lbl_1_bss_7C9A4[idx], (const char *)((((char *)"ghost.c"))), 0x1091));
    lbl_1_bss_7C820[idx] = ((void *)fn_1_4630(lbl_801A6410, lbl_1_bss_7C9A4[idx] * 2, (const char *)((((char *)"ghost.c"))), 0x1092));
    sprintf(msg2, (((char *)"save_\?\?\?[%d]\n")), idx);

    t = 0.0f;
    for (i = 0; i < lbl_1_bss_7C9A4[idx] - 1; i++) {
        lbl_1_bss_7C780[idx][i] = t;
        fn_1_F0508_store_record(idx, i, &buf[i]);
        t += buf[i + 1].unk_0;
    }

    last = lbl_1_bss_7C9A4[idx] - 1;
    lbl_1_bss_7C780[idx][last] = t;
    fn_1_F0508_store_record(idx, last, &buf[last]);

    hdr = (*(GV_F0508_lbl_1_bss_7C584__fzgx_offset_2B0 *)&lbl_1_bss_7C834)[idx];
    lbl_1_bss_7C98C[idx] = hdr->unk_25 * 1000 + hdr->unk_24 * 60000 + hdr->unk_26;
    fn_1_46B4( (u32)(void *)(lbl_801A6410), (void *)(buf), (const char *)((((char *)"ghost.c"))), 0x10D7);
    fn_1_46B4( (u32)(void *)(lbl_801A6410), (void *)((*(GV_F0508_lbl_1_bss_7C8CE__fzgx_offset_2 *)&lbl_1_bss_7C8D0)), (const char *)((((char *)"ghost.c"))), 0x10D8);
}

#undef FZGX_TYPEDEF_Vec3
#undef FZGX_TYPEDEF_FnObject
#undef FZGX_TYPEDEF_GhostObject
#undef FZGX_TYPEDEF_Rec3F0
#undef FZGX_TYPEDEF_GhostPlayer
#undef FZGX_TYPEDEF_Source
#undef FZGX_TYPEDEF_Sig_fn_1_8D168_Fn1_8D168State
#undef FZGX_TYPEDEF_LocalStruct
#undef FZGX_TYPEDEF_E573CObj
#undef FZGX_TYPEDEF_Camera
#undef FZGX_TYPEDEF_V3
#undef FZGX_TYPEDEF_GVec
#undef FZGX_TYPEDEF_GColor
#undef FZGX_TYPEDEF_Sig_fn_1_87610_Fn187610Object
#undef FZGX_TYPEDEF_Sig_fn_1_87610_Fn187610Data
#undef FZGX_TYPEDEF_GhostVec
#undef FZGX_TYPEDEF_GhostDisplayState
#undef FZGX_TYPEDEF_GhostVec4
#undef FZGX_TYPEDEF_GhostQuat
#undef FZGX_TYPEDEF_ARQRequest

/* fzgx-tu: fn_1_F0B5C */

#ifndef FZGX_TYPEDEF_V3

#define FZGX_TYPEDEF_V3

#endif


#pragma opt_propagation off

s32 fn_1_F0B5C(s32 i, V3 *out) {
    u16 *frames;
    s32 *counts;
    V3 def = {0.0f, 10000.0f, 0.0f};
    frames = lbl_1_bss_7C980;
    out->x = fn_1_F4E3C((counts = (*(GV_F0B5C_lbl_1_bss_7C94C__fzgx_offset_58 *)&lbl_1_bss_7C9A4))[i], lbl_1_bss_7C780[i], lbl_1_bss_7C794[i], (*(GV_F0B5C_lbl_1_bss_7C85C__fzgx_offset_10 *)&lbl_1_bss_7C86C)[i], frames[i]);
    out->y = fn_1_F4E3C(counts[i], lbl_1_bss_7C780[i], lbl_1_bss_7C7A8[i], (*(GV_F0B5C_lbl_1_bss_7C85C__fzgx_offset_24 *)&lbl_1_bss_7C880)[i], frames[i]);
    out->z = fn_1_F4E3C(counts[i], lbl_1_bss_7C780[i], lbl_1_bss_7C7BC[i], (*(GV_F0B5C_lbl_1_bss_7C85C__fzgx_offset_38 *)&lbl_1_bss_7C894)[i], frames[i]);
    if (frames[i] >= lbl_1_bss_7C780[i][counts[i] - 1]) {
        *out = def;
        return 0;
    }
    (*(V3 (*)[14])&lbl_1_bss_7C8D8[0])[i] = *out;
    return 1;
}

#pragma opt_propagation reset

#undef FZGX_TYPEDEF_V3

#ifndef FZGX_TYPEDEF_Vec3

#define FZGX_TYPEDEF_Vec3

#endif

#ifndef FZGX_TYPEDEF_FnObject

#define FZGX_TYPEDEF_FnObject

#endif

#ifndef FZGX_TYPEDEF_GhostObject

#define FZGX_TYPEDEF_GhostObject

#endif

#ifndef FZGX_TYPEDEF_Rec3F0

#define FZGX_TYPEDEF_Rec3F0

#endif

#ifndef FZGX_TYPEDEF_GhostPlayer

#define FZGX_TYPEDEF_GhostPlayer

#endif

#ifndef FZGX_TYPEDEF_Source

#define FZGX_TYPEDEF_Source

#endif

#ifndef FZGX_TYPEDEF_Sig_fn_1_8D168_Fn1_8D168State

#define FZGX_TYPEDEF_Sig_fn_1_8D168_Fn1_8D168State

#endif

#ifndef FZGX_TYPEDEF_LocalStruct

#define FZGX_TYPEDEF_LocalStruct

#endif

#ifndef FZGX_TYPEDEF_E573CObj

#define FZGX_TYPEDEF_E573CObj

#endif

#ifndef FZGX_TYPEDEF_Camera

#define FZGX_TYPEDEF_Camera

#endif

#ifndef FZGX_TYPEDEF_V3

#define FZGX_TYPEDEF_V3

#endif

#ifndef FZGX_TYPEDEF_GVec

#define FZGX_TYPEDEF_GVec

#endif

#ifndef FZGX_TYPEDEF_GColor

#define FZGX_TYPEDEF_GColor

#endif

#ifndef FZGX_TYPEDEF_Sig_fn_1_87610_Fn187610Object

#define FZGX_TYPEDEF_Sig_fn_1_87610_Fn187610Object

#endif

#ifndef FZGX_TYPEDEF_Sig_fn_1_87610_Fn187610Data

#define FZGX_TYPEDEF_Sig_fn_1_87610_Fn187610Data

#endif

#ifndef FZGX_TYPEDEF_GhostVec

#define FZGX_TYPEDEF_GhostVec

#endif

#ifndef FZGX_TYPEDEF_GhostDisplayState

#define FZGX_TYPEDEF_GhostDisplayState

#endif

#ifndef FZGX_TYPEDEF_GhostVec4

#define FZGX_TYPEDEF_GhostVec4

#endif

#ifndef FZGX_TYPEDEF_GhostQuat

#define FZGX_TYPEDEF_GhostQuat

#endif

#ifndef FZGX_TYPEDEF_ARQRequest

#define FZGX_TYPEDEF_ARQRequest

#endif

/* fzgx-tu: fn_1_F0D10 */


s32 fn_1_F0D10(s32 i, void *mtx) {
    Quat q;

    fn_1_F5458((void *)((GhostQuat *)(Quat *)(&q)), (u32)((*(GV_F0D10_lbl_1_bss_7C94C__fzgx_offset_58 *)&lbl_1_bss_7C9A4)[i]), lbl_1_bss_7C980[i], (f32 *)((u32)(f32 *)(lbl_1_bss_7C780[i])), (void *)((u32)(void *)(lbl_1_bss_7C8A8[i])));
    if (lbl_1_bss_7C980[i] >=
        lbl_1_bss_7C780[i][(*(GV_F0D10_lbl_1_bss_7C94C__fzgx_offset_58 *)&lbl_1_bss_7C9A4)[i] - 1]) {
        fn_80008BEC(mtx, 0, 0x30);
        return 0;
    }
    mathutil_mtxA_from_quat(&q);
    lbl_8006DB74(mtx);
    return 1;
}

#undef FZGX_TYPEDEF_Vec3
#undef FZGX_TYPEDEF_FnObject
#undef FZGX_TYPEDEF_GhostObject
#undef FZGX_TYPEDEF_Rec3F0
#undef FZGX_TYPEDEF_GhostPlayer
#undef FZGX_TYPEDEF_Source
#undef FZGX_TYPEDEF_Sig_fn_1_8D168_Fn1_8D168State
#undef FZGX_TYPEDEF_LocalStruct
#undef FZGX_TYPEDEF_E573CObj
#undef FZGX_TYPEDEF_Camera
#undef FZGX_TYPEDEF_V3
#undef FZGX_TYPEDEF_GVec
#undef FZGX_TYPEDEF_GColor
#undef FZGX_TYPEDEF_Sig_fn_1_87610_Fn187610Object
#undef FZGX_TYPEDEF_Sig_fn_1_87610_Fn187610Data
#undef FZGX_TYPEDEF_GhostVec
#undef FZGX_TYPEDEF_GhostDisplayState
#undef FZGX_TYPEDEF_GhostVec4
#undef FZGX_TYPEDEF_GhostQuat
#undef FZGX_TYPEDEF_ARQRequest

/* fzgx-tu: fn_1_F0E00 */

/* File-scope objects in retail order. */

s32 fn_1_F0E00(s32 idx, s32 *out) {
    u32 cur;
    u32 target;
    s32 i;
    f32 *tbl;
    u16 v;

    if ((*(GV_F0E00_lbl_1_bss_7EA00__fzgx_offset_18 *)&lbl_1_bss_7EA18) == 0) {
        *out = 0;
        return 0;
    }
    v = lbl_1_bss_7C980[idx];
#define tbl lbl_1_bss_7C780[idx]
    if (v >= tbl[lbl_1_bss_7C9A4[idx] - 1]) {
        cur = fn_1_3F114() * 0xFFFF;
    } else {
        f32 t0;
        u32 a;
        u32 b;
        u32 lo;
        u32 hi;
        u16 *vals;
        s8 *hiw;
        f32 r;

        for (i = 0; v > tbl[i]; i++) {
        }
        a = v;
        i--;
        vals = lbl_1_bss_7C820[idx];
        t0 = tbl[i];
        lo = vals[i];
        hi = vals[i + 1];
        a = a - t0;
        hiw = (*(GV_F0E00_lbl_1_bss_7C584__fzgx_offset_288 *)&lbl_1_bss_7C80C)[idx];
        lo += hiw[i] * 0xFFFF;
        hi += hiw[i + 1] * 0xFFFF;
        b = tbl[i + 1] - t0;
        r = (f32)a / b;
        cur = (f32)(lo * (1.0f - r)) + (f32)(hi * r);
    }
    target = 65535.0f * (lbl_1_bss_7EA20 + lbl_1_bss_7EA24);
    if (target > cur) {
        GhostKey *keys = (*(GV_F0E00_lbl_1_bss_7C85C__fzgx_offset_8 *)&lbl_1_bss_7C864);
        u32 n = lbl_1_bss_7C9A0;
        f32 sum = 0.0f;
        f32 key;
        s32 lo;

        do {
            n--;
            key = keys[n].h6;
            key += (keys[n].b1 * 0xFFFF);
            sum += keys[n].b0;
        } while (cur < key);
        lo = keys[n].h6 + keys[n].b1 * 0xFFFF;
        sum -= (f32)(cur - lo) /
               (u32)(keys[n + 1].h6 + keys[n + 1].b1 * 0xFFFF - lo);
        *out = 1e+03f * -sum / 6e+01f;
    } else {
        s8 *h;
        u16 *p;
        s8 *hiw = (*(GV_F0E00_lbl_1_bss_7C584__fzgx_offset_288 *)&lbl_1_bss_7C80C)[idx];
        u16 *vals = lbl_1_bss_7C820[idx];
        s32 j;
        s32 lo;
        u32 a;
        u32 b;
        f32 key;
        f32 r;
        f32 *t;

        h = hiw;
        p = vals;
        j = 0;
        do {
            key = (*p + *h * 0xFFFF);
            h++;
            p++;
            j++;
        } while (target > key);
        j -= 2;
        a = target;
        lo = vals[j] + hiw[j] * 0xFFFF;
        a -= lo;
        b = vals[j + 1] + hiw[j + 1] * 0xFFFF - lo;
        r = (f32)a / b;
        t = lbl_1_bss_7C780[idx];
        r = t[j] + (f32)(r * (t[j + 1] - t[j]));
        r = lbl_1_bss_7C980[idx] - r;
        *out = 1e+03f * r / 6e+01f;
    }
    return 1;
}

#undef tbl

/* fzgx-tu: fn_1_F1300 */

#ifndef FZGX_TYPEDEF_GhostVec4

#define FZGX_TYPEDEF_GhostVec4

#endif

void fn_1_F1300(u32 count, GhostVec4 *records, const u8 *xbytes,
                const s16 *values, const u8 *zbytes) {
    f32 fzgx_live_;
    f32 *fzgx_value;
    f32 fzgx_live;
    u32 k;
    const u8 * bytes_b_local = zbytes;
    const s16 * values_local = values;
    s16 sample;
    GhostVec4 *current;
    GhostVec4 *next;
    u32 i;

    current = records;
    next = records + 1;
    i = 0;
    while (i < count) {
        lbl_8006D758();
        sample = (s8)*bytes_b_local << 8;
        mathutil_mtxA_rotate_z(sample);
        mathutil_mtxA_rotate_y(*values_local);
        sample = (s8)xbytes[i] << 8;
        mathutil_mtxA_rotate_x(sample);
        fn_8006E5FC(records);
        values_local++;
        i++;
        bytes_b_local++;
        records++;
    }

    for (k = 0; k < count - 1; k++) {
        f32 a;
        f32 b;
        f32 c;
        f32 d;
        f32 dot;

        a = current->x * next->x;
        b = current->y * next->y;
        fzgx_live_ = next->z;
        c = current->z * fzgx_live_;
        fzgx_live = current->w;
        d = fzgx_live * next->w;
        dot = a + b + c + d;
        if (dot < 0.0f) {
            fzgx_value = &next->x;
            *fzgx_value = -next->x;
            next->y = -next->y;
            next->z = -next->z;
            next->w = -next->w;
        }
        current++;
        next++;
    }
}

/* fzgx-tu: fn_1_F143C */

#ifndef FZGX_TYPEDEF_Vec3

#define FZGX_TYPEDEF_Vec3

#endif

#ifndef FZGX_TYPEDEF_FnObject

#define FZGX_TYPEDEF_FnObject

#endif


void fn_1_F143C(FnObject *obj, s32 index, const f32 *a, const f32 *b, void *arg5) {
    u32 *entry;
    f32 dz;
    f32 dy;
    f32 dx;
    f32 d2;
    f32 t;

    obj->field_4 = -2;
    entry = (u32 *)(*(GV_F1300_lbl_1_bss_7C914 *)&lbl_1_bss_7C914)[index];
    if (entry != 0) {
        obj->field_6 = *((s8 *)entry + 0x328);
    }

    obj->field_7c = *(const Vec3 *)a;
    obj->field_0 = 0x400;
    lbl_8006DD14(arg5, obj->_pad_ec);
    obj->field_475 = 0;

    dx = a[0];
    dx = dx - b[0];
    dy = a[1];
    dy = dy - b[1];
    dz = a[2];
    dz = dz - b[2];
    d2 = dx * dx;
    d2 = d2 + dy * dy;
    d2 = d2 + dz * dz;

    if (d2 < 1e+01f) {
        t = lbl_8006D0B4(d2 / 1e+01f);
        t = lbl_8006D0B4(t);
        obj->field_224 = 5.0f * t;
        obj->field_200 = 2.5f * t;
    } else {
        obj->field_224 = 5.0f;
        obj->field_200 = 2.5f;
    }

    lbl_8006D7DC((void *)a);
    lbl_8006DFC4(arg5);
    lbl_8006DB74(obj->field_14c);
}


/* fzgx-tu: fn_1_F1588 */

u32 fn_1_F1588(void) {
    u32 value = (*(GV_F1300_lbl_1_bss_7EA38 *)&lbl_1_bss_7EA38)[0];

    if (value == 0) {
        return 0;
    }

    if (value < 6e+01f) {
        return value % 6 == 0;
    }

    if (value < 9e+01f) {
        return value % 10 == 0;
    }

    return (value & 0xf) == 0;
}

/* fzgx-tu: fn_1_F1650 */

f32 fn_1_F1650(const u32 *value) {
    s32 i;
    u32 bits = value[0];
    s32 sign = ((bits >> 20) & 1);
    u32 exponent = (bits >> 15) & 0x1f;
    f32 place;
    f32 fraction;

    if ((bits >> 15) & 0x10) {
        exponent = ~(exponent - 16);
        exponent = exponent * -1;
    } else {
        exponent = exponent - 15;
    }

    {
    f32 fraction = 1.0f;
    f32 place = 0.5f;
    u32 mantissa = bits & 0x7fff;

    for (i = 0; i < 15; i++) {
        if (mantissa & (1 << (14 - i))) {
            fraction += place;
        }
        place *= 0.5f;
    }

    fraction *= fn_80088598(2.0, (s32)exponent);

    if (sign != 0) {
        fraction *= -1.0f;
    }

    return fraction;
    }
}

/* fzgx-tu: fn_1_F17B4 */

s32 fn_1_F17B4(const void *value) {
    u32 bits;
    s32 exponent;
    s32 sign;
    s32 fraction;
    f64 converted;
    s32 magnitude;
    s32 result;

    fn_80008BA8(&bits, value, 4);

    exponent = ((bits >> 23) & 0xff) - 0x7f;
    sign = bits >> 31;
    fraction = bits & 0x7fffff;

    if (exponent >= 0) {
        exponent = (exponent << 27) >> 27;
        exponent += 0xf;
    } else {
        converted = (f32)exponent;
        converted = PPC_FABS(converted);
        magnitude = converted;
        magnitude = (magnitude << 27) >> 27;
        exponent = ~magnitude + 0x10;
        exponent = (exponent << 27) >> 27;
    }

    result = sign << 20;
    result += exponent << 15;
    result += fraction >> 8;
    return result;
}

/* fzgx-tu: ghost_pack_bits */

void ghost_pack_bits(u32 *out, const u32 *x, const u32 *y, const u32 *z) {
    out[0] = 0;
    out[1] = 0;
    out[0] += x[0] << 10;
    out[0] += y[0] >> 11;
    out[1] += y[0] << 21;
    out[1] += z[0];
}

/* fzgx-tu: fn_1_F18C0 */

void fn_1_F18C0(const u32 *in, u32 *x, u32 *y, u32 *z) {
    x[0] = (in[0] >> 10) & 0x1fffff;
    y[0] = 0;
    y[0] += (in[0] & 0x3ff) << 11;
    y[0] += in[1] >> 21;
    z[0] = in[1] & 0x1fffff;
}

/* fzgx-tu: fn_1_F190C */

void fn_1_F190C(s32 slot) {
    fn_80008BEC(&lbl_1_bss_7B1AC, 0, 0x13d8);
    fn_80008BEC(&lbl_1_bss_7C584, 0, 0x1fc);
}

/* fzgx-tu: fn_1_F1950 */

// Set the transfer completion flag for the asynchronous callback.

void fn_1_F1950(void) {
    (*(GV_F1300_lbl_1_bss_7ECFC *)&lbl_1_bss_7ECFC).unk_0 = 1;
}

/* fzgx-tu: fn_1_F1960 */

#ifndef FZGX_TYPEDEF_ARQRequest

#define FZGX_TYPEDEF_ARQRequest

#endif

void fn_1_F1960(u32 aramAddr, void *buf, u32 len) {
    u32 result;
    u8 temp[0x20];
    // The completion flag is updated asynchronously by the callback.
    volatile u32 *flag;

    result = fn_8002071C();
    fn_800206FC(len);
    lbl_1_bss_7ECFC = 0;
    while (ARGetDMAStatus() != 0) {
    }
    DCFlushRange(buf, len);
    ARQPostRequest((ARQRequest *)temp, 1, 0, 1, (u32)buf, aramAddr, len, (ARQCallback)fn_1_F1950);
    flag = &lbl_1_bss_7ECFC;
    while ((s32)*flag == 0) {
    }
    fn_800206FC(result);
}

#undef FZGX_TYPEDEF_GhostVec4
#undef FZGX_TYPEDEF_Vec3
#undef FZGX_TYPEDEF_FnObject
#undef FZGX_TYPEDEF_ARQRequest

/* fzgx-tu: fn_1_F1A24 */

#ifndef FZGX_TYPEDEF_ARQRequest

#define FZGX_TYPEDEF_ARQRequest

#endif

static inline void fn_1_F1A24_read(void *buf, u32 addr, u32 len) {
    s8 work[0x18];
    u32 old;

    old = fn_8002071C();
    fn_800206FC(len);
    lbl_1_bss_7ECFC = 0;
    while (ARGetDMAStatus() != 0) {
    }
    DCInvalidateRange(buf, len);
    ARQPostRequest((ARQRequest *)work, 1, 1, 1, addr, (u32)buf, len, (ARQCallback)fn_1_F1950);
    // The completion flag is set asynchronously by fn_1_F1950.
    while (*(volatile s32 *)&lbl_1_bss_7ECFC == 0) {
    }
    fn_800206FC(old);
}

void fn_1_F1A24(void) {
    u8 **entry;
    u32 addr;
    u8 *buffer;
    u32 i;

    entry = lbl_1_bss_7C834;
    addr = 0xf24000;
    i = 0;
    while (i < lbl_1_bss_7C8D4[0]) {
        if (*entry != NULL) {
            fn_1_46B4(lbl_801A6410, *entry, "ghost.c", 0x12a7);
        }
        *entry = fn_1_4630(lbl_801A6410, 0x3ec0, "ghost.c", 0x12a9);
        fn_1_F1A24_read(*entry, addr, 0x3ec0);
        buffer = *entry;
        OSReport("car_type1: %d\n", *buffer);
        OSReport("name1: %s\n", buffer + 8);
        OSReport("frame1: %d\n", *(u16 *)(buffer + 0x18));
        entry++;
        addr += 0x3ec0;
        i++;
    }
}

/* fzgx-tu: fn_1_F1B78 */

void fn_1_F1B78(u32 value) {
    (*(GV_F1A24_lbl_1_bss_7C848 *)&lbl_1_bss_7C848)[0] = value;
}

/* fzgx-tu: fn_1_F1B84 */

u8 fn_1_F1B84(void) {
    return lbl_1_bss_7C8CD;
}

/* fzgx-tu: fn_1_F1B94 */

u32 fn_1_F1B94(void) {
f32 a;
u8 b;
u8 *rec;
u32 result;
u8 *cur;
u32 t0;
u32 t1;
if (lbl_1_bss_960 == 9) {
if (lbl_1_bss_7C848 >= 0) {
rec = fn_1_3F0D8(0, &a, &b);
cur = *(u8 **)(u8 *)lbl_1_bss_7C834;
result = 1;
t0 = rec[0x1e0] * 60000 + rec[0x1e1] * 1000 + *(u16 *)(rec + 0x1e2);
t1 = cur[0x24] * 60000 + cur[0x25] * 1000 + *(u16 *)(cur + 0x26);
if (t0 >= t1) {
result = 3;
}
return result;
}
return 0;
}
return lbl_1_bss_7C8CC;
}


/* WARNING: compiler-diff device, not original code. The retail linker removed the functions that printed these
 * .data strings (the four ghost battle names and the time formats), so their bodies are not known. Retail keeps
 * the strings between the literals of fn_1_ED540 and fn_1_F1C54; only real uses keep them. The stub is stripped
 * at link (strip_allow.txt). */
static void ghost_debug_strings(s32 value, char *name) {
    OSReport("CHAMPION GHOST BATTLE");
    OSReport("RIVAL GHOST BATTLE");
    OSReport("GHOST BY EACH MACHINE BATTLE");
    OSReport("STAFF GHOST BATTLE");
    OSReport("%02d", value);
    OSReport("%03d", value);
    OSReport("'");
}

/* fzgx-tu: fn_1_F1C54 */


char *fn_1_F1C54(s32 index) {
    if (lbl_1_bss_7C84C[0] != 0xff && ((index == lbl_1_bss_7C8CE - 1 && lbl_1_bss_7B1A0 == 0) ||
                      (index == lbl_1_bss_7C8CE - 2 && lbl_1_bss_7B1A0 != 0))) {
        sprintf(lbl_1_bss_7ED00[index], "STAFF");
    } else if (lbl_1_bss_7C84C[0] != 0xff && index == lbl_1_bss_7C8CE - 1 && lbl_1_bss_7B1A0 != 0) {
        sprintf(lbl_1_bss_7ED00[index], "G%d", index);
    } else {
        sprintf(lbl_1_bss_7ED00[index], "G%d", index + 1);
    }
    return lbl_1_bss_7ED00[index];
}

#undef FZGX_TYPEDEF_ARQRequest

#ifndef FZGX_TYPEDEF_Vec3

#define FZGX_TYPEDEF_Vec3

#endif

#ifndef FZGX_TYPEDEF_FnObject

#define FZGX_TYPEDEF_FnObject

#endif

#ifndef FZGX_TYPEDEF_GhostObject

#define FZGX_TYPEDEF_GhostObject

#endif

#ifndef FZGX_TYPEDEF_Rec3F0

#define FZGX_TYPEDEF_Rec3F0

#endif

#ifndef FZGX_TYPEDEF_GhostPlayer

#define FZGX_TYPEDEF_GhostPlayer

#endif

#ifndef FZGX_TYPEDEF_Source

#define FZGX_TYPEDEF_Source

#endif

#ifndef FZGX_TYPEDEF_Sig_fn_1_8D168_Fn1_8D168State

#define FZGX_TYPEDEF_Sig_fn_1_8D168_Fn1_8D168State

#endif

#ifndef FZGX_TYPEDEF_LocalStruct

#define FZGX_TYPEDEF_LocalStruct

#endif

#ifndef FZGX_TYPEDEF_E573CObj

#define FZGX_TYPEDEF_E573CObj

#endif

#ifndef FZGX_TYPEDEF_Camera

#define FZGX_TYPEDEF_Camera

#endif

#ifndef FZGX_TYPEDEF_V3

#define FZGX_TYPEDEF_V3

#endif

#ifndef FZGX_TYPEDEF_GVec

#define FZGX_TYPEDEF_GVec

#endif

#ifndef FZGX_TYPEDEF_GColor

#define FZGX_TYPEDEF_GColor

#endif

#ifndef FZGX_TYPEDEF_Sig_fn_1_87610_Fn187610Object

#define FZGX_TYPEDEF_Sig_fn_1_87610_Fn187610Object

#endif

#ifndef FZGX_TYPEDEF_Sig_fn_1_87610_Fn187610Data

#define FZGX_TYPEDEF_Sig_fn_1_87610_Fn187610Data

#endif

#ifndef FZGX_TYPEDEF_GhostVec

#define FZGX_TYPEDEF_GhostVec

#endif

#ifndef FZGX_TYPEDEF_GhostDisplayState

#define FZGX_TYPEDEF_GhostDisplayState

#endif

#ifndef FZGX_TYPEDEF_GhostVec4

#define FZGX_TYPEDEF_GhostVec4

#endif

#ifndef FZGX_TYPEDEF_GhostQuat

#define FZGX_TYPEDEF_GhostQuat

#endif

#ifndef FZGX_TYPEDEF_ARQRequest

#define FZGX_TYPEDEF_ARQRequest

#endif

/* fzgx-tu: fn_1_F1D60 */

u32 fn_1_F1D60(void) {
    return lbl_1_bss_7C948;
}

/* fzgx-tu: fn_1_F1D70 */

void fn_1_F1D70(void) {
    (*(GV_F1D60_lbl_1_bss_7E9E8 *)&lbl_1_bss_7E9E8).unk_0 = 0;
    (*(GV_F1D60_lbl_1_bss_7E9E8 *)&lbl_1_bss_7E9E8).unk_4 = 0;
    (*(GV_F1D60_lbl_1_bss_7E9E8 *)&lbl_1_bss_7E9E8).unk_8 = 0;
    (*(GV_F1D60_lbl_1_bss_7E9E8 *)&lbl_1_bss_7E9E8).unk_C = 0;
}

/* fzgx-tu: fn_1_F1D8C */

void fn_1_F1D8C(s32 index) {
    if (index < 0x20) {
        (*(GV_F1D60_lbl_1_bss_7E9E8 *)&lbl_1_bss_7E9E8).unk_0 |= 1 << index;
        return;
    }
    if (index < 0x40) {
        (*(GV_F1D60_lbl_1_bss_7E9E8 *)&lbl_1_bss_7E9E8).unk_4 |= 1 << (index - 0x20);
        return;
    }
    if (index < 0x60) {
        (*(GV_F1D60_lbl_1_bss_7E9E8 *)&lbl_1_bss_7E9E8).unk_8 |= 1 << (index - 0x40);
        return;
    }
    (*(GV_F1D60_lbl_1_bss_7E9E8 *)&lbl_1_bss_7E9E8).unk_C |= 1 << (index - 0x60);
}

/* fzgx-tu: fn_1_F1E30 */

void fn_1_F1E30(s32 index) {
    if (index < 0x20) {
        (*(GV_F1D60_lbl_1_bss_7E9E8 *)&lbl_1_bss_7E9E8).unk_0 &= ~(1 << index);
    } else if (index < 0x40) {
        (*(GV_F1D60_lbl_1_bss_7E9E8 *)&lbl_1_bss_7E9E8).unk_4 &= ~(1 << (index - 0x20));
    } else if (index < 0x60) {
        (*(GV_F1D60_lbl_1_bss_7E9E8 *)&lbl_1_bss_7E9E8).unk_8 &= ~(1 << (index - 0x40));
    } else {
        (*(GV_F1D60_lbl_1_bss_7E9E8 *)&lbl_1_bss_7E9E8).unk_C &= ~(1 << (index - 0x60));
    }
}

/* fzgx-tu: fn_1_F1ED0 */

void fn_1_F1ED0(s32 index) {
    if (index < 0x20) {
        (*(GV_F1D60_lbl_1_bss_7E9E8 *)&lbl_1_bss_7E9E8).unk_0 ^= 1 << index;
        return;
    }
    if (index < 0x40) {
        (*(GV_F1D60_lbl_1_bss_7E9E8 *)&lbl_1_bss_7E9E8).unk_4 ^= 1 << (index - 0x20);
        return;
    }
    if (index < 0x60) {
        (*(GV_F1D60_lbl_1_bss_7E9E8 *)&lbl_1_bss_7E9E8).unk_8 ^= 1 << (index - 0x40);
        return;
    }
    (*(GV_F1D60_lbl_1_bss_7E9E8 *)&lbl_1_bss_7E9E8).unk_C ^= 1 << (index - 0x60);
}

/* fzgx-tu: ghost_test_flag */

// Tests whether a ghost flag is set in the corresponding 32-bit flag word.

s32 ghost_test_flag(s32 index) {
    if (index < 0x20) {
        return (*(GV_F1D60_lbl_1_bss_7E9E8 *)&lbl_1_bss_7E9E8).unk_0 & (1 << index);
    }
    if (index < 0x40) {
        return (*(GV_F1D60_lbl_1_bss_7E9E8 *)&lbl_1_bss_7E9E8).unk_4 & (1 << (index - 0x20));
    }
    if (index < 0x60) {
        return (*(GV_F1D60_lbl_1_bss_7E9E8 *)&lbl_1_bss_7E9E8).unk_8 & (1 << (index - 0x40));
    }
    return (*(GV_F1D60_lbl_1_bss_7E9E8 *)&lbl_1_bss_7E9E8).unk_C & (1 << (index - 0x60));
}

/* fzgx-tu: fn_1_F2008 */

// Records the flag for the ghost entry identified by the decoded pair.

void fn_1_F2008(s32 arg) {
    s16 a;
    s16 b;
    s32 index;
    u8 *ghost_data;

    fn_1_12EF80(arg, &a, &b);
    index = (a - 1) * 6 + b;
    ghost_data = (u8 *)&lbl_1_bss_7F0C0;
    ghost_data[0x4938 + index] |= 1;
}

/* fzgx-tu: ghost_test_record_flag0 */

// Tests the record flag selected by the supplied ghost identifier.

u32 ghost_test_record_flag0(s32 arg) {
    s16 a;
    s16 b;
    s32 index;
    u8 *record_flags;

    fn_1_12EF80(arg, &a, &b);
    index = (a - 1) * 6 + b;
    record_flags = (u8 *)&lbl_1_bss_7F0C0;
    return record_flags[0x4938 + index] & 1;
}

/* fzgx-tu: ghost_set_record_flag1 */

// Sets the second record flag for the record associated with arg.

void ghost_set_record_flag1(s32 arg) {
    s16 a;
    s16 b;
    s32 index;
    u8 *record_flags;

    fn_1_12EF80(arg, &a, &b);
    index = (a - 1) * 6 + b;
    record_flags = (u8 *)&lbl_1_bss_7F0C0;
    record_flags[0x4938 + index] |= 2;
}

/* fzgx-tu: fn_1_F210C */

u32 fn_1_F210C(s32 arg) {
    s16 out_a;
    s16 out_b;
    s32 index;
    u8 *flags;

    fn_1_12EF80(arg, &out_a, &out_b);
    index = (out_a - 1) * 6 + out_b;
    flags = (u8 *)&lbl_1_bss_7F0C0;
    return flags[0x4938 + index] & 2;
}

/* fzgx-tu: ghost_set_record_flag2 */

// Set the second flag on the record selected by the argument.

void ghost_set_record_flag2(s32 arg) {
    s16 record_group;
    s16 record_index;
    s32 flag_index;
    u8 *flags;

    fn_1_12EF80(arg, &record_group, &record_index);
    flag_index = (record_group - 1) * 6 + record_index;
    flags = (u8 *)&lbl_1_bss_7F0C0;
    flags[0x4938 + flag_index] |= 4;
}

/* fzgx-tu: fn_1_F21B8 */

// Return the selected record's second flag bit after decoding its table position.

s32 fn_1_F21B8(s32 arg) {
    s16 a;
    s16 b;
    s32 index;
    u8 *flags;

    fn_1_12EF80(arg, &a, &b);
    index = (a - 1) * 6 + b;
    flags = (u8 *)&lbl_1_bss_7F0C0;
    return flags[0x4938 + index] & 4;
}

/* fzgx-tu: fn_1_F220C */

// Logs the resolved course coordinates and marks the corresponding course as visited.

void fn_1_F220C(s32 arg) {
    s16 a;
    s16 b;
    s32 index;

    fn_1_12EF80(arg, &a, &b);
    index = (a - 1) * 6 + b;
    OSReport((const char *)"cid: %d  rid: %d  array_num: %d\n", a, b, index);
    ((u8 *)&lbl_1_bss_7F0C0)[0x4938 + index] |= 8;
}

/* fzgx-tu: fn_1_F2280 */

// Returns the flag for the state selected by the converted coordinates.

s32 fn_1_F2280(s32 arg) {
    s16 group;
    s16 entry;
    s32 index;
    u8 *state_flags;

    fn_1_12EF80(arg, &group, &entry);
    index = (group - 1) * 6 + entry;
    state_flags = (u8 *)&lbl_1_bss_7F0C0;
    return state_flags[0x4938 + index] & 8;
}

/* fzgx-tu: fn_1_F22D4 */

u32 fn_1_F22D4(void) {
    return (*(GV_F1D60_lbl_1_bss_7B190 *)&lbl_1_bss_7B190)[0];
}

/* fzgx-tu: fn_1_F22E4 */

// Maps a course selection to its associated data value.

s16 fn_1_F22E4(s32 arg) {
    s16 group;
    s16 entry;
    s32 index;

    fn_1_12EF80(arg, &group, &entry);
    index = (group - 1) * 6 + entry;
    return ((s32 *)lbl_1_data_3E53C)[index];
}

/* fzgx-tu: fn_1_F2338 */

u32 fn_1_F2338(s32 value, u32 target) {
    s16 group;
    s16 entry;
    u32 packed;
    u32 hour;
    u32 minute;
    u32 low;

    value = value;
    fn_1_12EF80(value, &group, &entry);
    packed = (*(u32 (*)[30])&lbl_1_data_3E5B4)[(group - 1) * 6 + entry];
    minute = (packed >> 12) & 0xff;
    hour = (packed >> 20) & 0xff;
    minute += 0xa;
    low = packed & 0xfff;

    if (minute > 0x3c) {
        minute -= 0x3c;
        hour += 1;
    }

    packed = (hour << 20) | (minute << 12) | low;
    if (packed > target) {
        return 1;
    }
    return 0;
}

/* fzgx-tu: fn_1_F23D8 */

void fn_1_F23D8(void) {
    lbl_1_bss_7ED58[0] = 0;
}

/* fzgx-tu: fn_1_F23E8 */

#ifndef FZGX_TYPEDEF_GhostVec

#define FZGX_TYPEDEF_GhostVec

#endif

/* One per-player camera record, 0x620 bytes (stride used by fn_1_EE3F4). */

#ifndef FZGX_TYPEDEF_GhostQuat

#define FZGX_TYPEDEF_GhostQuat

#endif


#define ghostCameras (*(GV_F1D60_lbl_1_bss_7CA58__fzgx_offset_F0 *)&lbl_1_bss_7CB48)

#define ghostEntry (*(GV_F1D60_lbl_1_bss_7C914__fzgx_offset_0 *)&lbl_1_bss_7C914)

#define ghostFrame (*(GV_F1D60_lbl_1_bss_7C94C__fzgx_offset_58 *)&lbl_1_bss_7C9A4)

#define ghostTimer (*(GV_F1D60_lbl_1_bss_7ED58__fzgx_offset_0 *)&lbl_1_bss_7ED58)

#pragma opt_dead_assignments off

void fn_1_F23E8(void) {
    GhostMtx mtx;
    GhostQuat quat;
    GhostVec pos;
    f32 height;
    f32 scale;
    f32 lab_t4;
    f32 lab_t4_;

    if (lbl_1_bss_960 == 9 && lbl_1_bss_7C848 != -1) {
        lab_t4_ = 0.0f;
        fn_1_F5458((void *)(&quat), (u32)(ghostFrame), lab_t4_, (f32 *)((*(GV_F1D60_lbl_1_bss_7C584__fzgx_offset_1FC *)&lbl_1_bss_7C780)), (void *)((*(GV_F1D60_lbl_1_bss_7C85C__fzgx_offset_4C *)&lbl_1_bss_7C8A8)));
        lab_t4 = 0.0f;
        pos.x = fn_1_F4E3C(ghostFrame, (f32 *)(*(GV_F1D60_lbl_1_bss_7C584__fzgx_offset_1FC *)&lbl_1_bss_7C780), (f32 *)(*(GV_F1D60_lbl_1_bss_7C584__fzgx_offset_210 *)&lbl_1_bss_7C794), (f32 *)(*(GV_F1D60_lbl_1_bss_7C85C__fzgx_offset_10 *)&lbl_1_bss_7C86C), lab_t4);
        lab_t4 = 0.0f;
        pos.y = fn_1_F4E3C(ghostFrame, (f32 *)(*(GV_F1D60_lbl_1_bss_7C584__fzgx_offset_1FC *)&lbl_1_bss_7C780), (f32 *)(*(GV_F1D60_lbl_1_bss_7C584__fzgx_offset_224 *)&lbl_1_bss_7C7A8), (f32 *)(*(GV_F1D60_lbl_1_bss_7C85C__fzgx_offset_24 *)&lbl_1_bss_7C880), lab_t4);
        lab_t4 = 0.0f;
        pos.z = fn_1_F4E3C(ghostFrame, (f32 *)(*(GV_F1D60_lbl_1_bss_7C584__fzgx_offset_1FC *)&lbl_1_bss_7C780), (f32 *)(*(GV_F1D60_lbl_1_bss_7C584__fzgx_offset_238 *)&lbl_1_bss_7C7BC), (f32 *)(*(GV_F1D60_lbl_1_bss_7C85C__fzgx_offset_38 *)&lbl_1_bss_7C894), lab_t4);

        if (ghostTimer > 180 && ghostTimer < 300) {
            height = ghostTimer - 180;
            height /= 1.2e+02f;
            scale = height * height;
            height *= 0.34f;
        } else if (ghostTimer >= 300) {
            height = 0.34f;
            scale = 1.0f;
        } else {
            height = 0.0f;
            scale = height;
        }

        fn_1_56298(0.0f, 0.0f, 0.0f, 0.0f);
        fn_1_5621C(1.0f, 1.0f, 1.0f, 1.0f);
        fn_80074A60(4, 1);
        mathutil_mtxA_from_quat(&quat);
        lbl_8006DB74(&mtx);

        ghostCameras[1].unk_7C = pos;
        ghostCameras[1].unk_7C.y += height;
        lbl_8006D7DC(&ghostCameras[1].unk_7C);
        lbl_8006DB74(ghostCameras[1].unk_14C);
        ghostCameras[1].unk_224 = 5.0f * scale;
        ghostCameras[1].unk_200 = 2.5f * scale;
        lbl_8006DCA4();
        lbl_8006E0A4(&pos);
        lbl_8006E0B4(0.0f, height, 0.0f);
        lbl_8006DFC4(&mtx);
        fn_80072558();
        fn_1_55FF0(0.5f * scale);
        fn_1_556B8(*ghostEntry->unk_334);
        fn_1_55FF0(1.0f);
        fn_80074A6C();

        if (ghostTimer == 0) {
            ghostCameras[1].unk_4 = -2;
            if (ghostEntry != NULL) {
                ghostCameras[1].unk_6 = ghostEntry->unk_328;
            }
            ghostCameras[1].unk_7C = pos;
            ghostCameras[1].unk_0 = 0x400;
            lbl_8006D758();
            lbl_8006DB74(ghostCameras[1].unk_EC);
            ghostCameras[1].unk_475 = 0;
            ghostCameras[1].unk_224 = 5.0f;
            ghostCameras[1].unk_200 = 2.5f;
            lbl_8006D7DC(&pos);
            lbl_8006DB74(ghostCameras[1].unk_14C);
            fn_1_98634(0.3f);
            fn_1_983CC(&ghostCameras[1], ghostEntry);
            fn_1_98634(0.0f);
        }
        ghostTimer++;
    }
}

#pragma opt_dead_assignments reset

/* fzgx-tu: fn_1_F2740 */

u32 fn_1_F2740(u32 a, u32 b) {
    if (a >= 6) {
        return 0;
    }
    if (b >= 6) {
        return 0;
    }
    return ((u32 *)lbl_1_data_3E5B4)[(a - 1) * 6 + b];
}

