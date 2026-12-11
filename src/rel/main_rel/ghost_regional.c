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

/* fzgx:begin fn_1_EB0D8 noprologue */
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

/* begin rel/main_rel/globals.h (deltawave784/fzgx, CC0) */

/* end rel/main_rel/globals.h */
/* begin rel/main_rel/phys.h (deltawave784/fzgx, CC0) */
#ifndef REL_MAIN_REL_PHYS_H
#define REL_MAIN_REL_PHYS_H

/* rel/main_rel/globals.h: inlined above */

// Generated by `fzgx headers --module main_rel --tu phys.c`: globals of phys.c (referenced by its
// functions or living in its .data block), layouts recovered from every access in the module.

// lbl_1_bss_7AE88: .bss size 0x30, 11 refs from phys.c
#ifndef FZGX_TYPES_LBL_1_BSS_7AE88
#define FZGX_TYPES_LBL_1_BSS_7AE88
// one layout for every TU header that declares this symbol (librarian, typedefs.json)
typedef struct {
    u8 pad_0[0x554];
    f32 unk_554;  // 1 loads, 0 stores
    u8 pad_558[0x24];
    f32 unk_57C;  // 1 loads, 0 stores
    u8 pad_580[0x6C];
    f32 unk_5EC;  // 1 loads, 0 stores
    u8 pad_5F0[0x14EC];
    f32 unk_1ADC;  // 1 loads, 0 stores
    u8 pad_1AE0[0x24];
    f32 unk_1B04;  // 1 loads, 0 stores
    u8 pad_1B08[0x6C];
    f32 unk_1B74;  // 1 loads, 0 stores
    u8 pad_1B78[0xAFC];
    f32 unk_2674;  // 1 loads, 0 stores
    u8 pad_2678[0x24];
    f32 unk_269C;  // 1 loads, 0 stores
    u8 pad_26A0[0x6C];
    f32 unk_270C;  // 1 loads, 0 stores
    u8 pad_2710[0x508C];
    f32 unk_779C;  // 2 loads, 0 stores
    u8 pad_77A0[0x24];
    f32 unk_77C4;  // 2 loads, 0 stores
    u8 pad_77C8[0x6C];
    f32 unk_7834;  // 2 loads, 0 stores
} fn_1_EB0D8_Obj_1_bss_7AE88_At10;
typedef struct {
    u32 unk_0;  // 13 loads, 3 stores
    s16 unk_4;  // 12 loads, 3 stores
    u8 pad_6[0x2];
    u32 unk_8;  // 12 loads, 3 stores
    s16 unk_C;  // 11 loads, 5 stores
    u8 pad_E[0x2];
    fn_1_EB0D8_Obj_1_bss_7AE88_At10 *unk_10;  // 20 loads, 3 stores
    s16 unk_14;  // 11 loads, 5 stores
    u8 pad_16[0x2];
    u32 unk_18;  // 12 loads, 3 stores
    s16 unk_1C;  // 11 loads, 3 stores
    u8 pad_1E[0x2];
    u32 unk_20;  // 12 loads, 3 stores
    s16 unk_24;  // 11 loads, 4 stores
    u8 pad_26[0x2];
    u32 unk_28;  // 12 loads, 3 stores
    s16 unk_2C;  // 12 loads, 5 stores
    u8 pad_2E[0x2];
} fn_1_EB0D8_Obj_1_bss_7AE88;
#endif
extern fn_1_EB0D8_Obj_1_bss_7AE88 lbl_1_bss_7AE88;  // typedefs.json decl override

// lbl_1_bss_7B188: .bss size 0x8, 6 refs from phys.c

// lbl_1_data_3E52C: .data size 0x4, 5 refs from phys.c (own data block)

// lbl_1_data_3E358: .data size 0xC, 5 refs from phys.c (own data block)

// (*((fn_1_EB0D8_Obj_1_bss_7AEB8 *)&lbl_1_bss_7AEB8)): .bss size 0x294, 4 refs from phys.c
typedef struct {
    u32 unk_0;  // 2 loads, 0 stores
    u8 pad_4[0x1E0];
    s16 unk_1E4;  // 1 loads, 0 stores
    u8 pad_1E6[0x6];
    f32 unk_1EC;  // 1 loads, 0 stores
    f32 unk_1F0;  // 1 loads, 0 stores
    f32 unk_1F4;  // 1 loads, 0 stores
    f32 unk_1F8;  // 1 loads, 0 stores
    f32 unk_1FC;  // 1 loads, 0 stores
    f32 unk_200;  // 1 loads, 0 stores
    f32 unk_204;  // 1 loads, 0 stores
    f32 unk_208;  // 1 loads, 0 stores
    f32 unk_20C;  // 1 loads, 0 stores
    u8 pad_210[0x30];
    u16 unk_240;  // 2 loads, 0 stores
    u16 unk_242;  // 2 loads, 0 stores
    u32 unk_244;  // 1 loads, 0 stores
    u8 pad_248[0xC];
    f32 unk_254;  // 1 loads, 2 stores
    f32 unk_258;  // 0 loads, 2 stores
    f32 unk_25C;  // 0 loads, 1 stores
    f32 unk_260;  // 0 loads, 1 stores
    u8 pad_264[0xC];
    u32 unk_270;  // 1 loads, 0 stores
    u8 pad_274[0x20];
} fn_1_EB0D8_Obj_1_bss_7AEB8;

// lbl_1_data_3DC98: .data size 0x6, 4 refs from phys.c

// (*((fn_1_EB0D8_Obj_1_data_3E184 *)&lbl_1_data_3E184)): .data size 0xC, 3 refs from phys.c (own data block)
typedef struct {
    u8 pad_0[0x8];
    f32 unk_8;  // 1 loads, 0 stores
} fn_1_EB0D8_Obj_1_data_3E184;

// lbl_1_data_3DDB4: .data size 0x88, 3 refs from phys.c (own data block)

// (*((fn_1_EB0D8_Obj_1_bss_7C85C *)&lbl_1_bss_7C85C)): .bss size 0x71, 2 refs from phys.c
typedef struct {
    u32 unk_0;  // 2 loads, 2 stores
    u8 pad_4[0x6D];
} fn_1_EB0D8_Obj_1_bss_7C85C;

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

struct fn_1_E35F0_lbl_801A6410 {
    u32 unk_0;
};

struct fn_1_E7E00_lbl_801A6410 {
    u32 unk_0;
};

#ifndef FZGX_TYPEDEF_LocalStruct
#define FZGX_TYPEDEF_LocalStruct
#endif

typedef struct Obj_1A8 {
    u8 pad_0[0xA];
    s16 unk_A;
    u8 pad_C[2];
    s16 unk_E;
    u8 pad_10[0x128];
    u64 unk_138;
    u8 pad_140[0x1A8 - 0x140];
} Obj_1A8;

#ifndef FZGX_TYPEDEF_E573CObj
#define FZGX_TYPEDEF_E573CObj
#endif

#ifndef FZGX_TYPEDEF_Camera
#define FZGX_TYPEDEF_Camera
#endif


#endif  // GAME_MAIN_REL_PHYS_TYPES_H

/* end game/main_rel/phys_types.h */

extern void fn_1_8D1C8(void *object, void (*callback)(void), int arg);

#pragma opt_propagation off
void *fn_1_EB0D8(u32 i) {
    u32 *lengths;
    f32 **values;
    u32 n;
    GhostBss *base = (GhostBss *)&lbl_1_bss_7B180;
    u32 off;
    if ((s32)base->unk_8 == 0) {
        return 0;
    }
    off = i << 2;
    {
        u32 *a = &base->unk_1794;
        if (*(u32 *)((u8 *)a + off) == 0) {
            u32 *b = &base->unk_17A8;
            if (*(u32 *)((u8 *)b + off) == 0) {
                return 0;
            }
        }
    }
    {
        u32 off = i << 1;
        u16 *counts = &base->unk_1800;
        n = *(u16 *)((u8 *)counts + off);
    }
    if (n <= 1) {
        goto fail; /* Keep the verified branch to fail. */
    }
    {
        lengths = &base->unk_1824;
        values = (f32 **)&base->unk_1600;
        if ((*(f32 **)((u8 *)values + off))[*(u32 *)((u8 *)lengths + off) - 1] <= n) {
fail:
            return 0;
        }
    }
    if ((s32)base->unk_20 != 0 && base->unk_16CC != 255) {
        u32 c = base->unk_174E;
        u32 d = c - 2;
        if (i == d) {
            u32 j = c - 1;
            u8 *result = (u8 *)&base->unk_1758;
            return result + j * 12;
        }
        if (i == c - 1) {
            u32 off = d * 12;
            u8 *result = (u8 *)&base->unk_1758;
            return result + off;
        }
        {
            u32 off = i * 12;
            u8 *result = (u8 *)&base->unk_1758;
            return result + off;
        }
    }
    {
        u32 off = i * 12;
        u8 *result = (u8 *)&base->unk_1758;
        return result + off;
    }
}
#pragma opt_propagation reset
/* fzgx:end fn_1_EB0D8 */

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

/* fzgx:begin fn_1_EE3F4 noprologue */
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
    unk_38c4 = base + 0x38c4;
    unk_39b4 = base + 0x39b4;
    unk_39f0 = base + 0x39f0;
    unk_1600 = (f32 **)(base + 0x1600);
    unk_1824 = (u32 *)(base + 0x1824);
    unk_1800 = (u16 *)(base + 0x1800);
    unk_3a04 = base + 0x3a04;
    unk_3af4 = base + 0x3af4;
    unk_19c8 = base + 0x19c8;

    while ((u32)i < base[0x174e]) {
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
/* fzgx:end fn_1_EE3F4 */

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

/* fzgx:begin fn_1_ECF88 noprologue */
#include "rel/main_rel/ghost_bss.h"
/* Data-ownership blocker: this block is scheduled against a declared 0x3BDC-byte object, which the
   8-byte lbl_1_bss_7B180 in globals.h cannot give it (step 2 splits the objects). */
extern GhostBss lbl_1_bss_7B180;
#include "types.h"
#include "types.h"
#include "types.h"
#include "types.h"
#include "dolphin/types.h"
#include "types.h"
#include "types.h"

extern u32 lbl_1_data_3E52C;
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

typedef void (*ARQCallback)(u32 pointerToARQRequest);

#ifndef FZGX_TYPEDEF_ARQRequest
#define FZGX_TYPEDEF_ARQRequest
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
typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;
#endif

#endif  // GAME_VEC3_H

/* end game/vec3.h */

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

extern void fn_1_F143C(FnObject *obj, s32 index, const f32 *a, const f32 *b, void *arg5);

#endif  // GAME_MAIN_REL_GHOST_TYPES_H

/* end game/main_rel/ghost_types.h */
/* game/vec3.h: inlined above */


extern const f32 lbl_1_rodata_6C94;
extern const f32 lbl_1_rodata_6BD0;
extern const f64 lbl_1_rodata_6C98;
extern const f64 lbl_1_rodata_6CA0;
extern const f32 lbl_1_rodata_6CB8;
extern f32 lbl_8006D0B4(f32);
extern f32 __fmadds(f32, f32, f32);
extern s32 fn_1_3F164(void);
extern s32 fn_1_F17B4(const void *);
extern u32 fn_1_F1588(void);
extern void *fn_1_86254(int);
extern void fn_1_8645C(int, void *);
extern void fn_1_F0B5C(u32, void *);
extern void fn_1_F0D10(u32, void *);
extern void fn_1_F0E00(u32, void *);
extern void fn_1_F143C(FnObject *, s32, const f32 *, const f32 *, void *);
extern void fn_80008BEC(void *, int, u32);
extern void fn_8006F5C4(s16 *, s16 *, s16 *);
extern void ghost_pack_bits(u32 *, const u32 *, const u32 *, const u32 *);
extern void lbl_8006DBAC(void *);

void fn_1_ECF88(void) {
    GhostBss *p_lbl_1_bss_7B180;
    u32 v0;
    u32 v1;
    void *v3;
    u32 v8;
    f32 v9;
    f32 v14;
    void *v37;
    void *v36;
    u32 *v35;
    u32 *v34;
    u32 *v33;
    u16 *v32;
    void *v31;
    void *v30;
    void *v29;
    u32 v28;
    void *v19;
    u16 v39;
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

    p_lbl_1_bss_7B180 = (GhostBss *)&lbl_1_bss_7B180;
    v0 = p_lbl_1_bss_7B180->unk_1820;
    v1 = ((v0 / 40 + p_lbl_1_bss_7B180->unk_38B4) << 4) + 40;
    if (v0 >= 28800 || v1 > 16000) {
        p_lbl_1_bss_7B180->unk_10 = 1;
    } else {
        p_lbl_1_bss_7B180->unk_38BC = lbl_1_rodata_6BD0 - v1 / lbl_1_rodata_6C94;
        v3 = fn_1_86254(0);
        {
            /* These flag reads are separate snapshots in the retail code. */
            u32 mask = -((*(volatile u32 *)v3 >> 2) & 1);
            p_lbl_1_bss_7B180->unk_38C0 = (p_lbl_1_bss_7B180->unk_38C0 + 1) & mask;
        }
        /* Volatile: this flag read is a separate snapshot after the counter update. */
        if ((*(u32 *)v3 & 8) != 0) {
            p_lbl_1_bss_7B180->unk_38B8++;
        } else if (p_lbl_1_bss_7B180->unk_38B8 != 0) {
            p_lbl_1_bss_7B180->unk_38B8 = 0;
        }
        if ((s32)fn_1_F1588() != 0) {
            *(u8 *)p_lbl_1_bss_7B180->unk_38B0 = 1;
        } else {
            v1 = *(u32 *)v3;
            if ((v1 & 4) != 0 && (s32)p_lbl_1_bss_7B180->unk_38C0 < 3) {
                for (v8 = p_lbl_1_bss_7B180->unk_0 - 14; v8 < p_lbl_1_bss_7B180->unk_0 - 10; v8++) {
                    if ((s32)v8 > 0) {
                        *(u8 *)(p_lbl_1_bss_7B180->unk_16E8 + v8) = 1;
                    }
                }
                p_lbl_1_bss_7B180->unk_14 = 1;
                *(u8 *)p_lbl_1_bss_7B180->unk_38B0 = 1;
            } else {
                if ((v1 & 0x800000) != 0 || (v1 & 0x10) != 0) {
                    f32 y = *(f32 *)((u8 *)v3 + 152);
                    v9 = *(f32 *)((u8 *)v3 + 148) * *(f32 *)((u8 *)v3 + 148);
                    v9 = __fmadds(y, y, v9);
                    v9 = __fmadds(*(f32 *)((u8 *)v3 + 156), *(f32 *)((u8 *)v3 + 156), v9);
                    v9 = lbl_8006D0B4(v9);
                    {
                    f64 speed = v9 / *(f32 *)((u8 *)v3 + 8);
                    if (lbl_1_rodata_6C98 * speed > lbl_1_rodata_6CA0) {
                        p_lbl_1_bss_7B180->unk_14 = 1;
                        *(u8 *)p_lbl_1_bss_7B180->unk_38B0 = 1;
                        /* Goto: this successful speed test skips the remaining flag tests. */
                        goto packed_flag;
                    }
                    }
                }
                if (*(u16 *)((u8 *)v3 + 532) == 60) {
                    p_lbl_1_bss_7B180->unk_14 = 1;
                    *(u8 *)p_lbl_1_bss_7B180->unk_38B0 = 1;
                } else if ((s32)p_lbl_1_bss_7B180->unk_14 != 0) {
                    p_lbl_1_bss_7B180->unk_14 = 0;
                    *(u8 *)p_lbl_1_bss_7B180->unk_38B0 = 1;
                } else {
                    *(u8 *)p_lbl_1_bss_7B180->unk_38B0 = 0;
                }
            }
        }
packed_flag:
        if (*(u8 *)p_lbl_1_bss_7B180->unk_38B0 != 0) {
            p_lbl_1_bss_7B180->unk_38B4++;
        }
        fn_1_8645C(0, loc_1C);
        lbl_8006DBAC((Vec3 *)loc_1C);
        fn_8006F5C4(&loc_8, &loc_A, &loc_C);
        *(u8 *)(p_lbl_1_bss_7B180->unk_38AC + 2) = loc_C >> 8;
        *(u16 *)(p_lbl_1_bss_7B180->unk_38AC + 4) = loc_A;
        *(u8 *)(p_lbl_1_bss_7B180->unk_38AC + 3) = loc_8 >> 8;
        *(u8 *)p_lbl_1_bss_7B180->unk_38AC = p_lbl_1_bss_7B180->unk_0 - p_lbl_1_bss_7B180->unk_4;
        loc_18 = fn_1_F17B4(&loc_1C[0][3]);
        loc_14 = fn_1_F17B4(&loc_1C[1][3]);
        loc_10 = fn_1_F17B4(&loc_1C[2][3]);
        ghost_pack_bits((u32 *)(p_lbl_1_bss_7B180->unk_38AC + 8), &loc_18, &loc_14, &loc_10);

        v14 = *(f32 *)(p_lbl_1_bss_7B180->unk_3898 + 256) / *(f32 *)(p_lbl_1_bss_7B180->unk_3898 + 252);
        p_lbl_1_bss_7B180->unk_38A0 = v14;
        if (0.8 < v14 && p_lbl_1_bss_7B180->unk_389C < 0.2) {
            p_lbl_1_bss_7B180->unk_38A4--;
        } else if (0.8 < p_lbl_1_bss_7B180->unk_389C && v14 < 0.2) {
            p_lbl_1_bss_7B180->unk_38A4++;
        }
        p_lbl_1_bss_7B180->unk_389C = v14;
        *(u8 *)(p_lbl_1_bss_7B180->unk_38AC + 1) = p_lbl_1_bss_7B180->unk_38A4;
        *(u16 *)(p_lbl_1_bss_7B180->unk_38AC + 6) = (s32)(lbl_1_rodata_6CB8 * p_lbl_1_bss_7B180->unk_38A0);
        p_lbl_1_bss_7B180->unk_38AC += 16;
        p_lbl_1_bss_7B180->unk_38B0++;
        p_lbl_1_bss_7B180->unk_1820++;
        p_lbl_1_bss_7B180->unk_4 = p_lbl_1_bss_7B180->unk_0;
        p_lbl_1_bss_7B180->unk_0++;

        if ((s32)lbl_1_data_3E52C == 2) {
            v19 = &p_lbl_1_bss_7B180->unk_39F0;
            v37 = p_lbl_1_bss_7B180->arr_38C4;
            v36 = &p_lbl_1_bss_7B180->unk_39B4;
            v35 = v19;
            v34 = &p_lbl_1_bss_7B180->unk_1600;
            v33 = &p_lbl_1_bss_7B180->unk_1824;
            v32 = &p_lbl_1_bss_7B180->unk_1800;
            v31 = p_lbl_1_bss_7B180->arr_3A04;
            v30 = p_lbl_1_bss_7B180->arr_3AF4;
            v29 = p_lbl_1_bss_7B180->arr_19C8;
            for (v28 = 0; v28 < p_lbl_1_bss_7B180->unk_174E; v28++) {
                fn_1_F0D10(v28, (void *)v37);
                fn_1_F0B5C(v28, v36);
                fn_1_F0E00(v28, v35);
                if (fn_1_3F164() == 0) {
                    v39 = *v32;
                    if (v39 < ((f32 *)*v34)[*v33 - 1]) {
                        *v32 = v39 + 1;
                    }
                }
                fn_1_F0D10(v28, (void *)v31);
                fn_1_F0B5C(v28, v30);
                if ((s32)p_lbl_1_bss_7B180->unk_17C8 != 0) {
                    fn_1_F143C((FnObject *)v29, v28, v30, v36, v31);
                } else {
                    fn_80008BEC(v29, 0, 1568);
                }
                v37 = (u8 *)v37 + 48;
                v36 = (u8 *)v36 + 12;
                v35++;
                v34++;
                v33++;
                v32++;
                v31 = (u8 *)v31 + 48;
                v30 = (u8 *)v30 + 12;
                v29 = (u8 *)v29 + 1568;
            }
            if ((*(u32 *)v3 & 0x40000) != 0) {
                /* Keep the current-lap snapshot for the following comparisons. */
                s32 currentLap;
                /* Volatile: retain this lap snapshot for both comparisons below. */
                if ((s8)p_lbl_1_bss_7B180->unk_38A5 != (currentLap = *(s8 *)&p_lbl_1_bss_7B180->unk_38A4)) {
                    v42 = p_lbl_1_bss_7B180->unk_38A6;
                    if (currentLap > (s8)v42 && (s8)v42 < 3) {
                        p_lbl_1_bss_7B180->unk_38A6 = v42 + 1;
                        p_lbl_1_bss_7B180->unk_38A8 = 120;
                        v46 = 0xF0000001;
                        p_lbl_1_bss_7B180->unk_3B30 = v46;
                        for (v44 = 0; v44 < p_lbl_1_bss_7B180->unk_174E; v44++) {
                            if (v46 < *(s32 *)v19) {
                                v46 = *(s32 *)v19;
                            }
                            v19 = (u8 *)v19 + 4;
                        }
                        p_lbl_1_bss_7B180->unk_3B30 = v46;
                        if ((s32)p_lbl_1_bss_7B180->unk_16D4 != 0) {
                            p_lbl_1_bss_7B180->unk_3B30 = v46 + p_lbl_1_bss_7B180->unk_16D4;
                        }
                    }
                }
            }
            p_lbl_1_bss_7B180->unk_38A5 = p_lbl_1_bss_7B180->unk_38A4;
        }
    }
}
/* fzgx:end fn_1_ECF88 */

/* fzgx:begin fn_1_EC900 noprologue */
#include "dolphin/types.h"

extern u32 lbl_1_bss_7B1A4;

// Return the current ghost state value.
u32 fn_1_EC900(void) {
    return lbl_1_bss_7B1A4;
}
/* fzgx:end fn_1_EC900 */
