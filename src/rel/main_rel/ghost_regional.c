/* Previously matched Japan/PAL units of ghost.c, retained until that TU matches those releases as one unit. */
#include "types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/ghost.h"

extern void fn_1_F23E8(void);
extern void fn_1_EE530(void);
extern u8 fn_1_B7C00(void);
extern void fn_1_B9BE0(void);
extern void fn_1_B9DE8(Obj_1_bss_7ECB4 *obj);
extern u8 lbl_1_bss_7EA00[56];
extern int fn_1_B7CD4(void);
extern int fn_1_B7C5C(void);
extern u32 lbl_1_bss_7B19C[2];
extern u32 lbl_801A6410[];
extern void fn_1_46B4(u32, u32, void *, u32);
extern void fn_1_C1394(void);
extern void OSReport(const char *, ...);
extern void fn_1_49410(void);
extern void fn_1_495FC(void);
extern const f32 lbl_1_rodata_6D20;
extern const f32 lbl_1_rodata_6D24;
extern void fn_1_496FC(f32, f32);
extern void fn_1_495C8(s32);
extern s32 lbl_1_bss_7B198;
extern void fn_1_4AE0C(void *, ...);
extern u8 lbl_1_bss_7C85C__fzgx_offset_72[70];
extern void fn_1_F1D70(void);
extern u32 lbl_1_bss_7EA38[159];
extern const f64 lbl_1_rodata_6B68;
extern const f32 lbl_1_rodata_6D10;
extern const f32 lbl_1_rodata_6D44;
extern void fn_80008BEC(void *dst, int value, int size);
extern void fn_1_F1950(void);
extern u32 fn_8002071C(void *arg);
extern void fn_800206FC(u32 arg);
extern u32 ARGetDMAStatus(void);
extern void DCFlushRange(void *addr, u32 size);
extern u32 lbl_1_bss_7C848[2];
extern u8 lbl_1_bss_7C85C__fzgx_offset_71;
extern u32 lbl_1_bss_7C948;
extern void fn_1_12EF80(s16 arg, s16 *out_a, s16 *out_b);
extern u32 lbl_1_bss_7B190[2];
extern u32 lbl_1_bss_7ED58[158];

extern void fn_1_12EF80(s16 arg, s16 *out_a, s16 *out_b);

extern void OSReport(const char *, ...);
extern void fn_1_12EF80(s16 arg, s16 *out_a, s16 *out_b);

extern void fn_1_12EF80(s16 arg, s16 *out_a, s16 *out_b);

extern void fn_1_12EF80(s16 arg, s16 *out_a, s16 *out_b);
extern f64 lbl_1_rodata_6C88;
extern void fn_80008BA8(u32 *out, const void *value, s32 size);
extern s32 fn_1_F21B8(s32 arg);
extern void fn_1_F0D10(s32, void *);
extern void fn_1_F0B5C(s32, void *);
extern void fn_1_F0E00(s32, void *);
extern s32 fn_1_3F164(void);
extern void fn_1_B9C0C(void);
extern void fn_1_1596DC(s32);
extern void fn_1_484CC(s32);
extern u32 lbl_1_bss_7C914[13];
extern const f32 lbl_1_rodata_6D38;
extern const f32 lbl_1_rodata_6D3C;
extern const f32 lbl_1_rodata_6D40;
extern void lbl_8006DD14(void *a, void *b);
extern f32 lbl_8006D0B4(f32 x);
extern void lbl_8006D7DC(void *a);
extern void lbl_8006DFC4(void *a);
extern void lbl_8006DB74(void *a);
extern const f32 lbl_1_rodata_6BBC;
extern const f32 lbl_1_rodata_6BD0;
extern const f64 lbl_1_rodata_6D48;
extern const f32 lbl_1_rodata_6D50;
extern f64 fn_80088598(f64, f64);

/* fzgx:begin fn_1_F1B78 */
void fn_1_F1B78(u32 value) {
    lbl_1_bss_7C848[0] = value;
}
/* fzgx:end fn_1_F1B78 */

/* fzgx:begin fn_1_F1B94 */
typedef signed short s16;

typedef unsigned char u8;
typedef unsigned short u16;

typedef float f32;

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

extern u8 *fn_1_3F0D8(u32 index, f32 *value, u8 *flag);
u32 fn_1_F1B94(void) {
f32 a;
u8 b;
u8 *base = (u8 *)&lbl_1_bss_7B180;
u8 *rec;
u32 result;
u8 *cur;
u32 t0;
u32 t1;
if (lbl_1_bss_960 == 9) {
if (*(s32 *)(base + 0x16c8) >= 0) {
rec = fn_1_3F0D8(0, &a, &b);
cur = *(u8 **)(base + 0x16b4);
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
return *(base + 0x174c);
}
/* fzgx:end fn_1_F1B94 */

/* fzgx:begin fn_1_EB85C noprologue */
#include "types.h"
#include "dolphin/types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/ghost.h"
#include "game/pad.h"
#include "rel/main_rel/phys.h"
#include "font.h"
#include "psvec.h"
#include "rel/main_rel/ghost_state.h"
#include "rel/main_rel/ghost_bss.h"
#include "rel/main_rel/car_name.h"
#include "ppc_intrinsics.h"

typedef float f32;

typedef unsigned char u8;

typedef signed short s16;

#ifndef FZGX_TYPEDEF_Vec3
#define FZGX_TYPEDEF_Vec3
typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;
#endif

#ifndef FZGX_TYPEDEF_FnObject
#define FZGX_TYPEDEF_FnObject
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
#endif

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

#ifndef FZGX_TYPEDEF_GhostObject
#define FZGX_TYPEDEF_GhostObject
typedef struct {
u8 pad0[0x324];
s32 handle;
} GhostObject;
#endif

#ifndef FZGX_TYPEDEF_Rec3F0
#define FZGX_TYPEDEF_Rec3F0
typedef struct {
    u8 pad_0[0x1E0];
    u8 unk_1E0;
    u8 unk_1E1;
    u16 unk_1E2;
} Rec3F0;
#endif

#ifndef FZGX_TYPEDEF_GhostPlayer
#define FZGX_TYPEDEF_GhostPlayer
typedef struct {
u8 pad0[0x1e0];
u8 min;
u8 sec;
u16 ms;
} GhostPlayer;
#endif

#ifndef FZGX_TYPEDEF_Source
#define FZGX_TYPEDEF_Source
typedef struct {
    s16 unk_0[3];
    u8 pad_6[0x2];
    u32 unk_8;
    u8 pad_C[0x4];
} Source;
#endif

typedef struct {
    u16 index;    /* 0x0 */
    s16 id;       /* 0x2 */
    u32 kind;     /* 0x4 */
    u8 pad[0x18];
} fn_1_F0168_GhostEntry;

#ifndef FZGX_TYPEDEF_Sig_fn_1_8D168_Fn1_8D168State
#define FZGX_TYPEDEF_Sig_fn_1_8D168_Fn1_8D168State
typedef struct Sig_fn_1_8D168_Fn1_8D168State {
    u8 pad[0x60];
    u32 field_60;
} Sig_fn_1_8D168_Fn1_8D168State;
#endif

#ifndef FZGX_TYPEDEF_LocalStruct
#define FZGX_TYPEDEF_LocalStruct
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
#endif

#ifndef FZGX_TYPEDEF_E573CObj
#define FZGX_TYPEDEF_E573CObj
typedef struct {
    u8 unk0[0x100];
    s32 value;
} E573CObj;
#endif

#ifndef FZGX_TYPEDEF_Camera
#define FZGX_TYPEDEF_Camera
typedef struct {
    u8 pad_0[0x8];
    f32 unk_8;
    f32 unk_C;
} Camera;
#endif

typedef struct {
    u8 unk_00[0x328];
    s8 unk_328;
    u8 unk_329[0x0B];
    void ***unk_334;
} fn_1_F23E8_GhostEntry;

#ifndef FZGX_TYPEDEF_V3
#define FZGX_TYPEDEF_V3
typedef struct { f32 x, y, z; } V3;
#endif

typedef struct fn_1_EEB44_Vec3 {
f32 x;
f32 y;
f32 z;
} fn_1_EEB44_Vec3;

#ifndef FZGX_TYPEDEF_GVec
#define FZGX_TYPEDEF_GVec
typedef struct { f32 x, y, z; } GVec;
#endif

#ifndef FZGX_TYPEDEF_GColor
#define FZGX_TYPEDEF_GColor
typedef struct { u8 r, g, b, a; } GColor;
#endif

#ifndef FZGX_TYPEDEF_Sig_fn_1_87610_Fn187610Object
#define FZGX_TYPEDEF_Sig_fn_1_87610_Fn187610Object
typedef struct Sig_fn_1_87610_Fn187610Object {
 u8 pad_000[0x328]; s8 field_328; u8 pad_329[7]; void *field_330; u8 pad_334[0x86]; s16 field_3BA;
} Sig_fn_1_87610_Fn187610Object;
#endif

#ifndef FZGX_TYPEDEF_Sig_fn_1_87610_Fn187610Data
#define FZGX_TYPEDEF_Sig_fn_1_87610_Fn187610Data
typedef struct Sig_fn_1_87610_Fn187610Data {
 u8 pad_000[2]; s8 field_002; u8 pad_003[0x205]; u8 field_208[0x120];
} Sig_fn_1_87610_Fn187610Data;
#endif

#ifndef FZGX_TYPEDEF_GhostVec
#define FZGX_TYPEDEF_GhostVec
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} GhostVec;
#endif

#ifndef FZGX_TYPEDEF_GhostDisplayState
#define FZGX_TYPEDEF_GhostDisplayState
typedef struct {
    u16 r;        /* 0x0 */
    u16 g;        /* 0x2 */
    u16 b;        /* 0x4 */
    u16 pad;
    u32 flags;    /* 0x8 */
    u32 pad2;
} GhostDisplayState;
#endif

#ifndef FZGX_TYPEDEF_GhostVec4
#define FZGX_TYPEDEF_GhostVec4
typedef struct GhostVec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} GhostVec4;
#endif

#ifndef FZGX_TYPEDEF_GhostQuat
#define FZGX_TYPEDEF_GhostQuat
typedef struct {
    f32 x, y, z, w;
} GhostQuat;
#endif

typedef struct { f32 x, y, z, w; } Quat;

typedef void (*ARQCallback)(u32 pointerToARQRequest);

#ifndef FZGX_TYPEDEF_ARQRequest
#define FZGX_TYPEDEF_ARQRequest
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
#endif

typedef void (*Cb)(void *, ...);

extern void lbl_8006DCA4();
extern void fn_8006F828(void *arg0, Vec3 *arg1, f32 arg2);
extern void fn_80008BEC(void *dest, int value, u32 size);
extern void fn_80008BA8(void *dst, void *src, u32 size);
extern f32 lbl_1_rodata_67A8;
extern u32 lbl_1_rodata_6A8C[3];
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
extern f32 lbl_1_rodata_6780[236];
extern f32 fn_1_A6FE8(void);
extern s32 fn_1_E8938(u32 arg0, u32 arg1);
extern u32 fn_1_3F8C0(void);
extern int fn_80008E84(int heap);
extern u32 lbl_1_bss_7C94C[67];
extern void fn_1_EE530(void);
extern void fn_1_BC29C(u8 *);
extern void fn_1_B9C0C(void);
extern void fn_1_1596DC(int index);
extern void fn_1_484CC(s32 index);
extern void fn_1_12EF80(s16 value, s16 *row, s16 *column);
extern void fn_1_9C724(void);
extern void fn_1_DD890(void *);
extern void fn_1_9CC40(void);
extern u32 lbl_801A6410;
extern void *fn_1_4630(u32, u32, const char *, int);
extern void *fn_1_435C(void *manager);
extern s32 fn_1_3F8C(const char *, void (*)(void), u32, u32);
extern void fn_1_E9BA8(void);
extern void fn_1_E9C68(void);
extern int sprintf(char *s, const char *format, ...);
extern s32 DVDConvertPathToEntrynum(const char *pathPtr);
extern void OSReport(const char *msg, ...);
extern s32 fn_1_45730(const char *, void *);
extern s32 fn_1_45B2C(void *);
extern void fn_1_458A0(void *, void *, u32, u32);
extern void fn_1_45850(void *);
extern void DCFlushRange(void *addr, u32 size);
extern void fn_1_F0508(void);
extern void fn_1_F1D8C(s32 index);
extern void fn_1_F1A24(void);
extern u32 lbl_1_bss_6D82C;
extern void fn_1_46B4(int heap, void *allocation, const char *file, int line);
extern void fn_1_14DBCC(void *);
extern void fn_1_12A734(s32 idx);
extern void fn_1_7F934(void *arg0);
extern void fn_80071718(u32);
extern void fn_1_426C(u32 arg0);
extern void fzgx_touch(void *);
extern void *fn_1_3F0D8(u32, f32 *, u8 *);
extern void fn_1_F18C0(const u32 *in, u32 *x, u32 *y, u32 *z);
extern f32 fn_1_F1650(const u32 *value);
extern u8 *fn_1_36AD0(void);
extern void fn_1_F0168(void);
extern void DCInvalidateRange(void *, u32);
extern void fn_80006E10(const char *path);
extern void fn_1_14D728(Source *, void *);
extern void fn_1_80058(s8 arg0, u8 *arg1);
extern void fn_1_80130(u16 arg0, u8 *arg1);
extern void fn_1_800C4(u16 arg0, u8 *arg1);
extern void* fn_1_7F518(s16 car_type, void* car, s32 initialize);
extern u32 fn_1_12A350(char *name, u32 arg1);
extern void fn_1_12A2B8(u32 value);
extern void fn_1_12A2D0(s32 value);
extern void fn_1_12AB38(void *arg0);
extern void fn_1_80294(void *, void *, s32);
extern void fn_1_984F0(void *object);
extern u8 lbl_1_bss_7C85C__fzgx_offset_72[70];
extern void fn_1_8D168(Sig_fn_1_8D168_Fn1_8D168State *);
extern void fn_1_E4A38(u32 arg0, u16 arg1, u16 arg2, Cb arg3);
extern f32 lbl_1_rodata_26F8[22];
extern s32 fn_1_4E92C(s32 arg0, u32 arg1, s16 arg2, s16 arg3, u32 arg4);
extern s16 fn_1_E573C(E573CObj *self);
extern Camera *game_camera_get(void);
extern u32 fn_1_E3C38(u32, u32);
extern s16 fn_1_E5430(s16 index);
extern void * fn_1_E54A8(s16 type, s16 index);
extern f32 fn_1_A71AC(void);
extern s16 fn_1_7B054(void);
extern u8 lbl_1_data_2B0D4[112];
extern u32 lbl_1_bss_85288[2];
extern char *strcpy(char *dst, const char *src);
extern s32 fn_8006FC5C(void *, void *, size_t);
extern s8 fn_1_A5DC4(void);
extern void fn_80077E0C(void *);
extern void fn_80076134(void);
extern char *strcat(char *dest, const char *src);
extern f32 lbl_1_rodata_6808;
extern f32 lbl_1_rodata_69CC;
extern f64 lbl_1_rodata_6800;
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
extern void fn_1_4955C(f32 value1, f32 value2);
extern void fn_1_496FC(f32 value1, f32 value2);
extern void fn_1_A8DD4(const char *format, ...);
extern void fn_1_A8EF8(u16 arg0, u16 arg1);
extern int fn_1_B7E98(int index);
extern void fn_1_B9BE0(void);
extern void fn_1_AA6D8(s32, s32, void *);
extern void fn_1_F1D70(void);
extern u8 fn_1_B7C00(void);
extern int fn_1_B7CD4(void);
extern u32 lbl_801A66B4;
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
extern const f32 lbl_1_rodata_6B60;
extern const f64 lbl_1_rodata_6B68;
extern const f32 lbl_1_rodata_6B94;
extern const f32 lbl_1_rodata_6B98;
extern const f32 lbl_1_rodata_6B9C;
extern const f32 lbl_1_rodata_6BA0;
extern const f32 lbl_1_rodata_6BA4;
extern const f32 lbl_1_rodata_6BA8;
extern const f32 lbl_1_rodata_6BAC;
extern const f32 lbl_1_rodata_6BB0;
extern const f32 lbl_1_rodata_6BB4;
extern const f32 lbl_1_rodata_6BB8;
extern const f32 lbl_1_rodata_6BBC;
extern const f32 lbl_1_rodata_6BC0;
extern const f32 lbl_1_rodata_6BC4;
extern const f32 lbl_1_rodata_6BC8;
extern const f32 lbl_1_rodata_6BCC;
extern const f32 lbl_1_rodata_6BD0;
extern const f32 lbl_1_rodata_6BD4;
extern const f32 lbl_1_rodata_6BD8;
extern const f32 lbl_1_rodata_6BDC;
extern const f32 lbl_1_rodata_6BE0;
extern const f64 lbl_1_rodata_6BE8;
extern const f64 lbl_1_rodata_6BF0;
extern const f64 lbl_1_rodata_6BF8;
extern const f64 lbl_1_rodata_6C00;
extern const f32 lbl_1_rodata_6C08;
extern const f32 lbl_1_rodata_6C0C;
extern const f32 lbl_1_rodata_6C10;
extern const f32 lbl_1_rodata_6C14;
extern const f32 lbl_1_rodata_6C18;
extern const f64 lbl_1_rodata_6C20;
extern const f64 lbl_1_rodata_6C28;
extern const f32 lbl_1_rodata_6C30;
extern const f32 lbl_1_rodata_6C34;
extern const f32 lbl_1_rodata_6C38;
extern const f32 lbl_1_rodata_6C3C;
extern const f32 lbl_1_rodata_6C40;
extern const f32 lbl_1_rodata_6C44;
extern const f32 lbl_1_rodata_6C48;
extern const f32 lbl_1_rodata_6C4C;
extern const f64 lbl_1_rodata_6C50;
extern const f64 lbl_1_rodata_6C58;
extern const f64 lbl_1_rodata_6C60;
extern const f32 lbl_1_rodata_6C68;
extern const f64 lbl_1_rodata_6C70;
extern const f64 lbl_1_rodata_6C78;
extern const f32 lbl_1_rodata_6C80;
extern const f64 lbl_1_rodata_6C88;
extern void fn_1_EC910(void);
extern s32 fn_1_F21B8(s32 arg);
extern void fn_1_53B14(u8 *color, f32 a, f32 b, f32 c, f32 d, f32 e);
extern void fn_1_53C9C(u8 *color, s32 id, f32 x, f32 y, f32 z, f32 s, f32 t);
extern void fn_1_BFE20(s32 arg0, s32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6);
extern u32 ghost_test_flag(s32 index);
extern void fn_1_A2D84(u32 arg0);
extern void fn_1_F1E30(s32 index);
extern void fn_1_F1ED0(s32 index);
extern void fn_1_49410(void);
extern void fn_1_49614(void);
extern void fn_1_4966C(f32 value1, f32 value2);
extern void fn_1_4954C(f32 value);
extern void fn_1_495B0(u32 value);
extern void fn_1_49590(f32 value);
extern void fn_1_49514(void *);
extern s32 fn_1_F2280(s32 arg);
extern f32 lbl_8006D188(s16);
extern void ghost_reset(void);
extern void fn_1_ECE00(void);
extern void fn_1_ECF68(void);
extern void fn_1_ED540(void);
extern void fn_1_EF0A0(void);
extern void fn_1_EF5E0(void);
extern void fn_1_EF768(void);
extern void fn_1_EF860(void);
extern void fn_1_EF924(void);
extern void fn_1_EF97C(void);
extern void fn_1_EFA1C(void);
extern void fn_1_EF0A8(void);
extern void fn_1_EF488(void);
extern void fn_1_EF4F8(void);
extern void fn_1_EFA8C(void);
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
extern u8 lbl_1_data_3E358__fzgx_offset_0[];
extern u8 lbl_1_data_3E364__fzgx_offset_0[];
extern u8 lbl_1_data_3E36C__fzgx_offset_0[];
extern u8 lbl_1_data_3E378__fzgx_offset_0[];
extern u8 lbl_1_data_3E380__fzgx_offset_0[];
extern u8 lbl_1_data_3E38C__fzgx_offset_0[];
extern u8 lbl_1_data_3E394__fzgx_offset_0[];
extern u8 lbl_1_data_3E39C__fzgx_offset_0[];
extern u8 lbl_1_data_3E3C0__fzgx_offset_0[];
extern u8 lbl_1_data_3E3CC__fzgx_offset_0[];
extern u8 lbl_1_data_3E3D8__fzgx_offset_0[];
extern u8 lbl_1_data_3E478__fzgx_offset_0[];
extern u8 lbl_1_data_3E48C__fzgx_offset_0[];
extern u8 lbl_1_data_3E490__fzgx_offset_0[];
extern u8 lbl_1_data_3E4BC__fzgx_offset_0[];
extern u8 lbl_1_data_3E4C8__fzgx_offset_0[];
extern u8 lbl_1_data_3E4F4__fzgx_offset_0[];
extern u8 lbl_1_data_3E504__fzgx_offset_0[];
extern void fn_1_F1960(void *arg0, void *arg1, u32 arg2);
extern void *fn_1_8627C(s32 index);
extern const f32 lbl_1_rodata_6C90;
extern s32 fn_1_F2F34(void);
extern void fn_1_ECF88(void);
extern void fn_1_98634(f32 value);
extern void fn_1_983CC(void *, void *);
extern void fn_1_F23E8(void);
extern void fn_1_F143C(FnObject *obj, s32 index, const f32 *a, const f32 *b, void *arg5);
extern const f32 lbl_1_rodata_6C94;
extern const f64 lbl_1_rodata_6C98;
extern const f64 lbl_1_rodata_6CA0;
extern const f32 lbl_1_rodata_6CB8;
extern f32 lbl_8006D0B4(f32 x);
extern f32 __fmadds(f32, f32, f32);
extern s32 fn_1_3F164(void);
extern s32 fn_1_F17B4(const void *value);
extern u32 fn_1_F1588(void);
extern void *fn_1_86254(int index);
extern void fn_1_8645C(int index, void *arg);
extern s32 fn_1_F0B5C(s32 i, V3 *out);
extern s32 fn_1_F0D10(s32, void *);
extern s32 fn_1_F0E00(s32 idx, s32 *out);
extern void fn_8006F5C4(s16 *arg0, s16 *arg1, s16 *arg2);
extern void ghost_pack_bits(u32 *out, const u32 *x, const u32 *y, const u32 *z);
extern void lbl_8006DBAC(void *);
extern const GVec lbl_1_rodata_6CBC;
extern const f32 lbl_1_rodata_6CF4;
extern const f32 lbl_1_rodata_6CEC;
extern const f32 lbl_1_rodata_6CF0;
extern const f32 lbl_1_rodata_6CF8;
extern const f32 lbl_1_rodata_6CFC;
extern const f32 lbl_1_rodata_6D00;
extern const f64 lbl_1_rodata_6D08;
extern const f32 lbl_1_rodata_6D10;
extern const GColor lbl_1_rodata_6CC8;
extern const GColor lbl_1_rodata_6CCC;
extern const GColor lbl_1_rodata_6CD0;
extern const GColor lbl_1_rodata_6CD4;
extern const GColor lbl_1_rodata_6CD8;
extern const GColor lbl_1_rodata_6CDC;
extern const f32 lbl_1_rodata_6D14;
extern const f32 lbl_1_rodata_6D1C;
extern const f32 lbl_1_rodata_6D18;
extern const GColor lbl_1_rodata_6CE0;
extern const GColor lbl_1_rodata_6CE4;
extern const GColor lbl_1_rodata_6CE8;
extern const f32 lbl_1_rodata_6D24;
extern const f32 lbl_1_rodata_6D20;
extern int fn_1_4C10(void);
extern void fn_1_56298(f32 r, f32 g, f32 b, f32 a);
extern void fn_1_5621C(f32 r, f32 g, f32 b, f32 a);
extern s32 fn_1_5910(void);
extern void fn_1_681C(u8 index, u32 *output);
extern void fn_1_56000(u8 compareEnable, u8 compareFunc, u8 updateEnable);
extern void fn_1_55FF0(f32 scale);
extern void fn_1_14E5E4(void *arg0, s16 arg1, f32 arg2);
extern void fn_1_556B8(void *value);
extern void fn_1_87610(void *, void *);
extern void fn_1_875B4(void *, void *, s8, f32);
extern void fn_1_875EC(void *, void *, s8, f32);
extern void fn_1_495FC(void);
extern void fn_1_495C8(u8 value);
extern void fn_1_494DC(s16 index);
extern u8 fn_1_58C4(void);
extern f32 fn_1_51AC0(f32 value);
extern f32 fn_1_519FC(f32 value);
extern void fn_1_495A0(f32 value);
extern void lbl_8006DD14(void *a, void *b);
extern void lbl_8006D758(void);
extern void lbl_8006DB74(void *a);
extern f32 lbl_8006D668(void *);
extern void lbl_8006E0A4(void *);
extern void lbl_8006DFC4(void *a);
extern void lbl_8006E14C(f32);
extern void fn_80072558(void);
extern u32 lbl_8006DAEC(void);
extern void lbl_8006DC20(void);
extern void fn_80074A60(s32 source, s32 dest);
extern void OSPanic(const char *file, int line, const char *msg, ...);
extern void fn_80074A6C(void);
extern u8 fn_1_3F114(void);
extern void fn_1_C0510(void *);
extern void fn_1_B9DE8(Obj_1_bss_7ECB4 *obj);
extern u8 lbl_1_bss_7EA00[56];
extern s32 fn_1_B7C5C(void);
extern u32 lbl_1_bss_7B19C[2];
extern void fn_1_C1394(void);
extern s32 lbl_1_bss_7B198;
extern u32 lbl_1_bss_7EA38[159];
extern const f32 lbl_1_rodata_6D44;
extern void fn_1_F1950(void);
extern u32 fn_8002071C();
extern void fn_800206FC(u32 size);
extern u32 ARGetDMAStatus(void);
extern u32 lbl_1_bss_7C848[2];
extern u8 lbl_1_bss_7C85C__fzgx_offset_71;
extern u32 lbl_1_bss_7C948;
extern u32 lbl_1_bss_7B190[2];
extern u32 lbl_1_bss_7ED58[158];
extern u32 lbl_1_bss_7C914[13];
extern const f32 lbl_1_rodata_6D38;
extern const f32 lbl_1_rodata_6D3C;
extern const f32 lbl_1_rodata_6D40;
extern void lbl_8006D7DC(void *a);
extern const f64 lbl_1_rodata_6D48;
extern const f32 lbl_1_rodata_6D50;
extern void fn_80088598();
extern s32 fn_1_465D0(char *path, s32 arg1);
extern void fn_1_14F46C(GhostDisplayState *, void *);
extern void fn_1_F4F08(u32 count, f32 *x, f32 *z, f32 *y);
extern void fn_1_F1300(u32 count, GhostVec4 *records, const u8 *xbytes, const s16 *values, const u8 *zbytes);
extern V3 lbl_1_rodata_6D28;
extern f32 fn_1_F4E3C(s32 count, f32 *x, f32 *z, f32 *y, f32 value);
extern const f32 lbl_1_rodata_6D34;
extern void mathutil_mtxA_rotate_z(s16 value);
extern void mathutil_mtxA_rotate_y(s16 value);
extern void mathutil_mtxA_rotate_x(s16 value);
extern void fn_8006E5FC(f32 *arg0);
extern void ARQPostRequest(ARQRequest *request, u32 owner, u32 type, u32 priority, u32 source, u32 dest, u32 length, ARQCallback callback);
extern void fn_1_F5458(void *arg0, u32 count, f32 value, f32 *samples, void *table);
extern void lbl_8006E0B4(f32, f32, f32);
extern void mathutil_mtxA_from_quat(void *);
extern const f64 lbl_1_rodata_6CB0;
extern void fn_1_F190C();
extern void fn_1_48418(int index);
extern void fn_1_159440(int index, int flag);
extern s32 fn_1_BA144(fn_1_EF4F8_Obj_1_bss_7ECB4 *arg0);
extern void fn_1_BC310(fn_1_EF4F8_Obj_1_bss_7ECB4 *);

typedef struct {
    u8 pad_0[0x1];
    u8 unk_1;
    u8 pad_2[0x26];
} fn_1_EB85C_GhostEntry;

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
/* fzgx:end fn_1_EB85C */

/* fzgx:begin fn_1_F1300 noprologue */
#include "types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/ghost.h"

extern void fn_1_F23E8(void);
extern void fn_1_EE530(void);
extern u8 fn_1_B7C00(void);
extern void fn_1_B9BE0(void);
extern void fn_1_B9DE8(Obj_1_bss_7ECB4 *obj);
extern u8 lbl_1_bss_7EA00[56];
extern int fn_1_B7CD4(void);
extern s32 fn_1_B7C5C(void);
extern u32 lbl_1_bss_7B19C[2];
extern u32 lbl_801A6410;
extern void fn_1_46B4(int heap, void *allocation, const char *file, int line);
extern void fn_1_C1394(void);
extern void OSReport(const char *, ...);
extern void fn_1_49410(void);
extern void fn_1_495FC(void);
extern const f32 lbl_1_rodata_6D20;
extern const f32 lbl_1_rodata_6D24;
extern void fn_1_496FC(f32, f32);
extern void fn_1_495C8(u8 value);
extern s32 lbl_1_bss_7B198;
extern void fn_1_4AE0C(const char* format, ...);
extern u8 lbl_1_bss_7C85C__fzgx_offset_72[70];
extern void fn_1_F1D70(void);
extern u32 lbl_1_bss_7EA38[159];
extern const f64 lbl_1_rodata_6B68;
extern const f32 lbl_1_rodata_6D10;
extern const f32 lbl_1_rodata_6D44;
extern void fn_80008BEC(void *dst, int value, u32 size);
extern void fn_1_F1950(void);
extern u32 fn_8002071C(void *arg);
extern void fn_800206FC(u32 arg);
extern u32 ARGetDMAStatus(void);
extern void DCFlushRange(void *addr, u32 size);
extern u32 lbl_1_bss_7C848[2];
extern u8 lbl_1_bss_7C85C__fzgx_offset_71;
extern u32 lbl_1_bss_7C948;
extern void fn_1_12EF80(s16 arg, s16 *out_a, s16 *out_b);
extern u32 lbl_1_bss_7B190[2];
extern u32 lbl_1_bss_7ED58[158];

extern void fn_1_12EF80(s16 arg, s16 *out_a, s16 *out_b);

extern void OSReport(const char *, ...);
extern void fn_1_12EF80(s16 arg, s16 *out_a, s16 *out_b);

extern void fn_1_12EF80(s16 arg, s16 *out_a, s16 *out_b);

extern void fn_1_12EF80(s16 arg, s16 *out_a, s16 *out_b);
extern const f64 lbl_1_rodata_6C88;
extern void fn_80008BA8(void *, const void *, u32);
extern s32 fn_1_F21B8(s32 arg);
extern s32 fn_1_F0D10(s32, void *);
extern s32 fn_1_F0B5C(s32, void *);
extern s32 fn_1_F0E00(s32, void *);
extern s32 fn_1_3F164(void);
extern void fn_1_B9C0C(void);
extern void fn_1_1596DC(s32);
extern void fn_1_484CC(s32);
extern u32 lbl_1_bss_7C914[13];
extern const f32 lbl_1_rodata_6D38;
extern const f32 lbl_1_rodata_6D3C;
extern const f32 lbl_1_rodata_6D40;
extern void lbl_8006DD14(void *a, void *b);
extern f32 lbl_8006D0B4(f32 x);
extern void lbl_8006D7DC(void *a);
extern void lbl_8006DFC4(void *a);
extern void lbl_8006DB74(void *a);
extern const f32 lbl_1_rodata_6BBC;
extern const f32 lbl_1_rodata_6BD0;
extern const f64 lbl_1_rodata_6D48;
extern const f32 lbl_1_rodata_6D50;
extern f64 fn_80088598(f64, f64);

extern const f32 lbl_1_rodata_6B60;

extern void lbl_8006D758(void);
extern void mathutil_mtxA_rotate_z(s16 value);
extern void mathutil_mtxA_rotate_y(s16 value);
extern void mathutil_mtxA_rotate_x(s16 value);
extern void fn_8006E5FC(void *value);

#ifndef FZGX_TYPEDEF_GhostVec4
#define FZGX_TYPEDEF_GhostVec4
typedef struct GhostVec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} GhostVec4;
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
        if (dot < lbl_1_rodata_6B60) {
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
/* fzgx:end fn_1_F1300 */

/* fzgx:begin fn_1_F143C noprologue */
#ifndef FZGX_TYPEDEF_Vec3
#define FZGX_TYPEDEF_Vec3
typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;
#endif

#ifndef FZGX_TYPEDEF_FnObject
#define FZGX_TYPEDEF_FnObject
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
#endif

#pragma opt_common_subs off
void fn_1_F143C(FnObject *obj, s32 index, const f32 *a, const f32 *b, void *arg5) {
    u32 *entry;
    f32 dz;
    f32 dy;
    f32 dx;
    f32 d2;
    f32 t;

    obj->field_4 = -2;
    entry = (u32 *)lbl_1_bss_7C914[index];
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

    if (d2 < lbl_1_rodata_6D38) {
        t = lbl_8006D0B4(d2 / lbl_1_rodata_6D38);
        t = lbl_8006D0B4(t);
        obj->field_224 = lbl_1_rodata_6D3C * t;
        obj->field_200 = lbl_1_rodata_6D40 * t;
    } else {
        obj->field_224 = lbl_1_rodata_6D3C;
        obj->field_200 = lbl_1_rodata_6D40;
    }

    lbl_8006D7DC((void *)a);
    lbl_8006DFC4(arg5);
    lbl_8006DB74(obj->field_14c);
}
#pragma opt_common_subs reset
/* fzgx:end fn_1_F143C */

/* fzgx:begin fn_1_F1588 noprologue */
u32 fn_1_F1588(void) {
    u32 value = lbl_1_bss_7EA38[0];

    if (value == 0) {
        return 0;
    }

    if (value < lbl_1_rodata_6D10) {
        return value % 6 == 0;
    }

    if (value < lbl_1_rodata_6D44) {
        return value % 10 == 0;
    }

    return (value & 0xf) == 0;
}
/* fzgx:end fn_1_F1588 */

/* fzgx:begin fn_1_F1650 noprologue */
#include "types.h"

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
    f32 fraction = lbl_1_rodata_6BD0;
    f32 place = 0.5f;
    u32 mantissa = bits & 0x7fff;

    for (i = 0; i < 15; i++) {
        if (mantissa & (1 << (14 - i))) {
            fraction += place;
        }
        place *= 0.5f;
    }

    fraction *= fn_80088598(lbl_1_rodata_6D48, (s32)exponent);

    if (sign != 0) {
        fraction *= lbl_1_rodata_6D50;
    }

    return fraction;
    }
}
/* fzgx:end fn_1_F1650 */

/* fzgx:begin fn_1_F17B4 noprologue */
#include "ppc_intrinsics.h"
#include "types.h"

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
/* fzgx:end fn_1_F17B4 */

/* fzgx:begin ghost_pack_bits noprologue */
void ghost_pack_bits(u32 *out, const u32 *x, const u32 *y, const u32 *z) {
    out[0] = 0;
    out[1] = 0;
    out[0] += x[0] << 10;
    out[0] += y[0] >> 11;
    out[1] += y[0] << 21;
    out[1] += z[0];
}
/* fzgx:end ghost_pack_bits */

/* fzgx:begin fn_1_F18C0 noprologue */
void fn_1_F18C0(const u32 *in, u32 *x, u32 *y, u32 *z) {
    x[0] = (in[0] >> 10) & 0x1fffff;
    y[0] = 0;
    y[0] += (in[0] & 0x3ff) << 11;
    y[0] += in[1] >> 21;
    z[0] = in[1] & 0x1fffff;
}
/* fzgx:end fn_1_F18C0 */

/* fzgx:begin fn_1_F190C noprologue */
void fn_1_F190C(void) {
    fn_80008BEC(&lbl_1_bss_7B1AC, 0, 0x13d8);
    fn_80008BEC(&lbl_1_bss_7C584, 0, 0x1fc);
}
/* fzgx:end fn_1_F190C */

/* fzgx:begin fn_1_F1950 noprologue */
// Set the transfer completion flag for the asynchronous callback.
void fn_1_F1950(void) {
    lbl_1_bss_7ECFC.unk_0 = 1;
}
/* fzgx:end fn_1_F1950 */

/* fzgx:begin fn_1_F1960 noprologue */
#ifndef FZGX_TYPEDEF_ARQRequest
#define FZGX_TYPEDEF_ARQRequest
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
#endif

extern void ARQPostRequest(ARQRequest *request, u32 owner, u32 type, u32 priority, u32 source, u32 dest, u32 length, ARQCallback callback);

void fn_1_F1960(void *arg0, void *arg1, u32 arg2) {
    u32 result;
    u8 temp[0x20];
    // The completion flag is updated asynchronously by the callback.
    volatile u32 *flag;

    result = fn_8002071C(arg0);
    fn_800206FC(arg2);
    lbl_1_bss_7ECFC.unk_0 = 0;
    while (ARGetDMAStatus() != 0) {
    }
    DCFlushRange(arg1, arg2);
    ARQPostRequest((ARQRequest *)temp, 1, 0, 1, (u32)arg1, (u32)arg0, arg2, (ARQCallback)fn_1_F1950);
    flag = &lbl_1_bss_7ECFC.unk_0;
    while ((s32)*flag == 0) {
    }
    fn_800206FC(result);
}
/* fzgx:end fn_1_F1960 */

/* fzgx:begin fn_1_ECF68 noprologue */
extern void fn_1_F23E8(void);

void fn_1_ECF68(void) {
    fn_1_F23E8();
}
/* fzgx:end fn_1_ECF68 */

/* fzgx:begin fn_1_EC900 noprologue */
#include "dolphin/types.h"

extern u32 lbl_1_bss_7B1A4;

// Return the current ghost state value.
u32 fn_1_EC900(void) {
    return lbl_1_bss_7B1A4;
}
/* fzgx:end fn_1_EC900 */
