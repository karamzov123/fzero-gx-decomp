#include "types.h"
#include "dolphin/types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/ghost.h"
#include "game/pad.h"
#include "rel/main_rel/phys.h"
#include "font.h"
#include "psvec.h"







typedef float f32;

typedef unsigned char u8;

typedef unsigned long u32;

typedef signed short s16;

typedef struct fn_1_ECF88_Vec3 {
    f32 x;
    f32 y;
    f32 z;
} fn_1_ECF88_Vec3;

typedef struct {
    u32 field_0;
    s16 field_4;
    s16 field_6;
    u8 _pad8[0x74];
    fn_1_ECF88_Vec3 field_7c;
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

typedef signed long s32;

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
extern void lbl_8006DCA4();
extern f32 fn_1_A71AC(void);
extern void fn_8006F828(void *base, f32 *out);
extern void fn_1_E4A38(u32 arg0, u16 arg1, u16 arg2, Cb arg3);
extern void fn_80008BEC(void *dest, int value, u32 size);
extern void fn_80008BA8(void *dst, void *src, u32 size);
extern f32 lbl_1_rodata_67A8;
extern u32 lbl_1_rodata_6A8C[3];
extern u8 *strstr(u8 *str, const u8 *needle);
extern size_t strlen(const char *str);
extern void fn_1_8CED0(void* object, s32 value0, s32 value1);
extern void fn_1_8D0A4(void* object);
extern void fn_800734A8(u32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern void fn_80072EDC(s32 arg0, s32 arg1);
extern void fn_800745A4(u32 arg0, s32 arg1, s32 arg2, u32 arg3, u32 arg4, u32 arg5);
extern void fn_80073778(void *obj, s32 index);
extern void fn_80015C1C(f32 *out, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7, f32 arg8, f32 arg9);
extern void lbl_8006DFFC(void *, void *, void *);
extern void GXLoadTexMtxImm(void *, u32, s32);
extern f32 lbl_1_rodata_6780[236];
extern f32 fn_1_A6FE8(void);
extern s32 fn_1_E8938(u32 arg0, u32 arg1);
extern void fn_1_8D1C8(u32 arg0, u32 arg1, u32 arg2);
extern u32 fn_1_3F8C0(void);
extern int fn_80008E84(int heap);
extern u32 lbl_1_bss_7C94C[67];
extern void fn_1_EE530(void);
extern void fn_1_BC29C();
extern void fn_1_B9C0C(void);
extern void fn_1_1596DC(int index);
extern void fn_1_484CC(s32 index);
extern void fn_1_12EF80(s16 value, s16 *row, s16 *column);
extern void fn_1_9C724(void);
extern void fn_1_DD890(void *);
extern void fn_1_9CC40(void);
extern u32 lbl_801A6410[];
extern u32 fn_1_4630();
extern u32 fn_1_435C(u32 value);
extern s32 fn_1_3F8C(char *name, void *func, void *arg, u32 priority);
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
extern void fn_1_F1D8C(s32);
extern void fn_1_F1A24(void);
extern int fn_1_4C10(void);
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
extern u32 lbl_1_bss_6D82C;
extern void fn_1_46B4(u32 arg0, u32 arg1, const char *arg2, int arg3);
extern void fn_1_14DBCC(void *);
extern void fn_1_12A734(s32 idx);
extern void fn_1_7F934(void *arg0);
extern void fn_80071718(u32);
extern void fn_1_426C(u32 arg0);
extern void fzgx_touch(void *);
extern u8 *fn_1_3F0D8(u32, f32 *, u8 *);
extern void fn_1_F18C0(const u32 *, u32 *, u32 *, u32 *);
extern f32 fn_1_F1650(const u32 *);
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
extern f32 lbl_1_rodata_26F8[22];
extern s32 fn_1_4E92C(s32 arg0, u32 arg1, s16 arg2, s16 arg3, u32 arg4);
extern s16 fn_1_E573C(E573CObj *self);
extern Camera *game_camera_get(void);
extern u32 fn_1_E3C38(u32, u32);
extern s16 fn_1_E5430(s16 index);
extern void *fn_1_E54A8(s16 type, s16 index);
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
extern void *fn_1_E57CC(void *base);
extern void *fn_1_E57D4(void *base);
extern void *fn_1_E57DC(void *base);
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
extern u8 fn_1_B7CD4(void);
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
extern f64 lbl_1_rodata_6C88;
extern void fn_1_EC910(void);
extern s32 fn_1_F21B8(s32);
extern void fn_1_53B14(u8 *color, f32 a, f32 b, f32 c, f32 d, f32 e);
extern void fn_1_53C9C(u8 *, f32, f32, f32, f32, f32, const char *);
extern void fn_1_BFE20(s32 arg0, s32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6);
extern u32 ghost_test_flag(s32);
extern void fn_1_A2D84(u32 arg0);
extern void fn_1_F1E30(s32);
extern void fn_1_F1ED0(s32);
extern void fn_1_49410(void);
extern void fn_1_49614(void);
extern void fn_1_4966C(f32 value1, f32 value2);
extern void fn_1_4954C(f32 value);
extern void fn_1_495B0(u32 value);
extern void fn_1_49590(f32 value);
extern void fn_1_49514(u32 *);
extern s32 fn_1_F2280(s32);
extern void *fn_1_7F49C(s16 arg0, s16 arg1, void *arg2);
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
extern void fn_1_F1960(u32, void *, u32);
extern u32 fn_1_8627C(s32 index);
extern const f32 lbl_1_rodata_6C90;
extern u32 fn_1_F2F34(void);
extern void fn_1_ECF88(void);
extern void fn_1_98634(f32 value);
extern void fn_1_983CC(void *, void *);
extern void fn_1_F143C(FnObject *, s32, const f32 *, const f32 *, void *);
extern const f32 lbl_1_rodata_6C94;
extern const f64 lbl_1_rodata_6C98;
extern const f64 lbl_1_rodata_6CA0;
extern const volatile f64 lbl_1_rodata_6CA8; /* volatile preserves retail constant reload */
extern const f64 lbl_1_rodata_6CB0;
extern const f32 lbl_1_rodata_6CB8;
extern f32 lbl_8006D0B4(f32 x);
extern f32 __fmadds(f32, f32, f32);
extern s32 fn_1_3F164(void);
extern s32 fn_1_F17B4(const void *);
extern u32 fn_1_F1588(void);
extern void *fn_1_86254(int index);
extern void fn_1_8645C(int index, void *arg);
extern s32 fn_1_F0B5C(s32 i, V3 *out);
extern s32 fn_1_F0D10(s32 i, void *mtx);
extern s32 fn_1_F0E00(s32 idx, s32 *out);
extern void fn_8006F5C4(s16 *arg0, s16 *arg1, s16 *arg2);
extern void ghost_pack_bits(u32 *, const u32 *, const u32 *, const u32 *);
extern void lbl_8006DBAC(fn_1_ECF88_Vec3 *);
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
extern void fn_1_F23E8(void);
extern void fn_1_56298(f32 r, f32 g, f32 b, f32 a);
extern void fn_1_5621C(f32 r, f32 g, f32 b, f32 a);
extern u32 fn_1_5910(void);
extern void fn_1_681C(u32 index, u32 *output);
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
extern void fn_80074A60(u32 arg0, u32 arg1);
extern void OSPanic(const char *file, int line, const char *msg, ...);
extern void fn_80074A6C(void);
extern u8 fn_1_3F114(void);
extern void fn_1_F190C();
extern void fn_1_48418(int index);
extern void fn_1_159440(int index, int flag);
extern s32 fn_1_BA144(fn_1_EF4F8_Obj_1_bss_7ECB4 *arg0);
extern void fn_1_BC310(fn_1_EF4F8_Obj_1_bss_7ECB4 *);
extern void fn_1_C0510(void *);
extern s32 fn_1_465D0(char *path, s32 arg1);
extern void fn_1_14F46C(GhostDisplayState *, void *);
extern void fn_1_F4F08(u32 count, f32 *x, f32 *z, f32 *y);
extern void fn_1_F1300(u32 count, GhostVec4 *records, const u8 *xbytes, const s16 *values, const u8 *zbytes);
extern V3 lbl_1_rodata_6D28;
extern f32 fn_1_F4E3C(s32 count, f32 *x, f32 *z, f32 *y, f32 value);
extern u32 fn_1_F5458(GhostQuat *, s32, u32, u32, f32);
extern void mathutil_mtxA_from_quat(Quat *q);
extern const f32 lbl_1_rodata_6D34;
extern void mathutil_mtxA_rotate_z(s16 value);
extern void mathutil_mtxA_rotate_y(s16 value);
extern void mathutil_mtxA_rotate_x(s16 value);
extern void fn_8006E5FC(f32 *arg0);
extern void ARQPostRequest(ARQRequest *request, u32 owner, u32 type, u32 priority, u32 source, u32 dest, u32 length, ARQCallback callback);
extern void fn_1_F1950(void);
extern u32 fn_8002071C();
extern u32 fn_800206FC(u32 arg0);
extern u32 ARGetDMAStatus(void);
extern void lbl_8006D7DC(void *a);
extern void lbl_8006E0B4(f32, f32, f32);
extern void fn_1_B9DE8(Obj_1_bss_7ECB4 *obj);
extern u8 lbl_1_bss_7EA00[56];
extern u32 fn_1_B7C5C(void);
extern u32 lbl_1_bss_7B19C[2];
extern void fn_1_C1394(void);
extern s32 lbl_1_bss_7B198;
extern u32 lbl_1_bss_7EA38[159];
extern const f32 lbl_1_rodata_6D44;
extern u32 lbl_1_bss_7C848[2];
extern u8 lbl_1_bss_7C85C__fzgx_offset_71;
extern u32 lbl_1_bss_7C948;
extern u32 lbl_1_bss_7B190[2];
extern u32 lbl_1_bss_7ED58[158];
extern u32 lbl_1_bss_7C914[13];
extern const f32 lbl_1_rodata_6D38;
extern const f32 lbl_1_rodata_6D3C;
extern const f32 lbl_1_rodata_6D40;
extern const f64 lbl_1_rodata_6D48;
extern const f32 lbl_1_rodata_6D50;
extern void fn_80088598();

/* fzgx:begin fn_1_E9680 noprologue */
#include "types.h"
#include "game/pad.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/phys.h"

extern void lbl_8006DCA4(void *base, void *arg);
extern void fn_1_A71AC(void);
extern void fn_8006F828(void *base, f32 *out);
extern void fn_1_E4A38(void *base, s32 x, s32 y, void *arg);
extern void fn_80008BEC(void *dst, void *value, u32 size);
extern void fn_80008BA8(void *dst, void *value, u32 size);
extern f32 lbl_1_rodata_67A8;
extern u32 lbl_1_rodata_6A8C[3];
extern u32 strstr(const u8* left, const char* right);
extern u32 strlen(const char* string);
extern void fn_1_8CED0(void* object, s32 value0, s32 value1);
extern void fn_1_8D0A4(void* object);
extern void fn_800734A8(u32, u32, u32, u32);
extern void fn_80072EDC(u32, s32);
extern void fn_800745A4(u32, s32, s32, u32, s32, s32);
extern void fn_80073778(void *, u32);
extern void fn_80015C1C(void *, f32, f32, f32, f32, f32, f32, f32, f32, f32);
extern void lbl_8006DFFC(void *, void *, void *);
extern void GXLoadTexMtxImm(void *, u32, s32);
extern f32 lbl_1_rodata_6780[236];
extern f32 fn_1_A6FE8(void);
extern void fn_1_E8938(void);
extern void fn_1_8D1C8(void *object, void (*callback)(void), int arg);
extern u32 fn_1_3F8C0(void);
extern u32 fn_80008E84(u32 value);
extern u32 lbl_1_bss_7C94C[67];
extern void fn_1_EE530(void);
extern u8 lbl_1_bss_7ECB4[72];
extern void fn_1_BC29C(u8 *);
extern void fn_1_B9C0C(void);
extern void fn_1_1596DC(s32);
extern void fn_1_484CC(s32);

extern void fn_80008BEC(void *dst, void *value, u32 size);
extern void fn_80008BA8(void *dst, void *value, u32 size);

extern f32 lbl_1_rodata_67A8;
extern u32 lbl_1_rodata_6A8C[3];
extern void fn_80008BA8(void *dst, void *value, u32 size);
extern void fn_1_12EF80(s16 arg, s16 *out_group, s16 *out_entry);
extern void fn_1_9C724(void);
extern void fn_1_DD890(void *);
extern void fn_1_9CC40(void);

void fn_1_E9680(void) {
    u8* base = (u8*)&lbl_1_bss_7B180;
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

    fn_80008BEC(base + 0x2c, 0, 0x13d8);
    fn_80008BEC(base + 0x1404, 0, 0x1fc);

    p0 = (u32*)(base + 0x1600);
    p1 = (u32*)(base + 0x1614);
    p2 = (u32*)(base + 0x1628);
    p3 = (u32*)(base + 0x163c);
    p4 = (u32*)(base + 0x1650);
    p5 = (u32*)(base + 0x1664);
    p6 = (u32*)(base + 0x1678);
    p7 = (u32*)(base + 0x168c);
    p8 = (u32*)(base + 0x16a0);
    p9 = (u32*)(base + 0x16b4);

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

    *(s32*)(base + 0x16c8) = -1;
    *(u8*)(base + 0x16cc) = 0xff;
    *(u32*)(base + 0x16d0) = 0;
}
/* fzgx:end fn_1_E9680 */

/* fzgx:begin fn_1_E9770 noprologue */
extern u32 lbl_801A6410[];
extern void *fn_1_4630(u32, u32, const char *, int);
extern u32 fn_1_3F8C0(void);
extern u32 fn_80008E84(u32 value);
extern void fn_1_435C(u32);
extern s32 fn_1_3F8C(const char *, void (*)(void), u32, u32);
extern void fn_1_E9BA8(void);
extern void fn_1_E9C68(void);
extern int sprintf(char *, const char *, ...);
extern s32 DVDConvertPathToEntrynum(const char *);
extern void OSReport(const char *, ...);
extern s32 fn_1_45730(const char *, void *);
extern s32 fn_1_45B2C(void *);
extern void fn_1_458A0(void *, void *, u32, u32);
extern void fn_1_45850(void *);
extern void DCFlushRange(void *, u32);
extern void fn_1_F0508(void);
extern void fn_1_F1D8C(s32);
extern void fn_1_F1A24(void);
extern void fn_80008BEC(void *dst, void *value, u32 size);

/* the retail TU's .bss objects this function uses, at their retail offsets, so MWCC addresses them off one
 * section base; the fzgx_pool_gap_ objects span the retail objects in between, which this function does not touch */
u32 fzgx_obj_lbl_1_bss_7B180[2];
u32 fzgx_obj_lbl_1_bss_7B188;
u32 lbl_1_bss_7B188__fzgx_offset_4;
u32 fzgx_obj_lbl_1_bss_7B190;
u8 fzgx_pool_gap_7B194[0x8];
u32 fzgx_obj_lbl_1_bss_7B19C;
u32 lbl_1_bss_7B19C__fzgx_offset_4;
u8 fzgx_pool_gap_7B1A4[0x13E0];
u32 fzgx_obj_lbl_1_bss_7C584;
u8 fzgx_pool_gap_7C588[0x2AC];
void *lbl_1_bss_7C584__fzgx_offset_2B0[5];
s32 fzgx_obj_lbl_1_bss_7C848;
u8 lbl_1_bss_7C848__fzgx_offset_4;
u8 fzgx_pool_gap_7C84D;
u8 fzgx_pool_gap_7C84E;
u8 fzgx_pool_gap_7C84F;
u32 fzgx_obj_lbl_1_bss_7C850;
u32 lbl_1_bss_7C850__fzgx_offset_4;
u32 lbl_1_bss_7C850__fzgx_offset_8;
u32 fzgx_obj_lbl_1_bss_7C85C;
u8 lbl_1_bss_7C85C__fzgx_offset_4;
u8 fzgx_pool_gap_7C861;
u8 fzgx_pool_gap_7C862;
u8 fzgx_pool_gap_7C863;
void *lbl_1_bss_7C85C__fzgx_offset_8;
void *lbl_1_bss_7C85C__fzgx_offset_C;
u32 lbl_1_bss_7C85C__fzgx_offset_10[5];
u32 lbl_1_bss_7C85C__fzgx_offset_24[5];
u32 lbl_1_bss_7C85C__fzgx_offset_38[5];
u32 lbl_1_bss_7C85C__fzgx_offset_4C[5];
s32 lbl_1_bss_7C85C__fzgx_offset_60;
s32 lbl_1_bss_7C85C__fzgx_offset_64;
u32 lbl_1_bss_7C85C__fzgx_offset_68;
u32 lbl_1_bss_7C85C__fzgx_offset_6C;
u8 lbl_1_bss_7C85C__fzgx_offset_70;
u8 fzgx_obj_lbl_1_bss_7C8CD;
u8 fzgx_obj_lbl_1_bss_7C8CE;
u8 fzgx_pool_gap_7C8CF;
void *lbl_1_bss_7C8CE__fzgx_offset_2;
u8 lbl_1_bss_7C8CE__fzgx_offset_6;
u8 fzgx_pool_gap_7C8D5;
u8 fzgx_pool_gap_7C8D6;
u8 fzgx_pool_gap_7C8D7;
u8 lbl_1_bss_7C8CE__fzgx_offset_A[0x3C];
u8 fzgx_obj_lbl_1_bss_7C914[0x14];
u8 lbl_1_bss_7C914__fzgx_offset_14[0x14];
u32 lbl_1_bss_7C914__fzgx_offset_28;
u32 lbl_1_bss_7C914__fzgx_offset_2C;
u32 lbl_1_bss_7C914__fzgx_offset_30;
u32 fzgx_obj_lbl_1_bss_7C948;
u32 fzgx_obj_lbl_1_bss_7C94C;

/* the retail TU's .data objects this function uses, at their retail offsets; its strings follow at 0x3E62C */
u8 fzgx_obj_lbl_1_data_3E358[0xC] = {1};
u8 fzgx_pool_gap_3E364[0x5C] = {1};
char fzgx_pool_data_3E3C0[0xC] = "ghost00.bin";
char fzgx_pool_data_3E3CC[0xC] = "ghost01.bin";
char fzgx_pool_data_3E3D8[0xC] = "ghost02.bin";
char *fzgx_pool_data_3E3E4[3] = {fzgx_pool_data_3E3C0, fzgx_pool_data_3E3CC, fzgx_pool_data_3E3D8};
u8 fzgx_pool_gap_3E3F0[0x13C] = {1};
s32 fzgx_obj_lbl_1_data_3E52C = 1;
s32 fzgx_obj_lbl_1_data_3E530 = 1;
s16 lbl_1_data_3E530__fzgx_offset_4 = 1;
s16 fzgx_pool_gap_3E536 = 1;
u8 fzgx_pool_gap_3E538[0xF4] = {1};

#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") static void fzgx_bss_prime(void) {
    volatile u32 s;  /* fzgx-allow: S2 primer sink */
    s = fzgx_obj_lbl_1_bss_7B180[0];
    s = fzgx_obj_lbl_1_bss_7B188;
    s = lbl_1_bss_7B188__fzgx_offset_4;
    s = fzgx_obj_lbl_1_bss_7B190;
    s = fzgx_pool_gap_7B194[0];
    s = fzgx_obj_lbl_1_bss_7B19C;
    s = lbl_1_bss_7B19C__fzgx_offset_4;
    s = fzgx_pool_gap_7B1A4[0];
    s = fzgx_obj_lbl_1_bss_7C584;
    s = fzgx_pool_gap_7C588[0];
    s = (u32)lbl_1_bss_7C584__fzgx_offset_2B0[0];
    s = fzgx_obj_lbl_1_bss_7C848;
    s = lbl_1_bss_7C848__fzgx_offset_4;
    s = fzgx_pool_gap_7C84D;
    s = fzgx_pool_gap_7C84E;
    s = fzgx_pool_gap_7C84F;
    s = fzgx_obj_lbl_1_bss_7C850;
    s = lbl_1_bss_7C850__fzgx_offset_4;
    s = lbl_1_bss_7C850__fzgx_offset_8;
    s = fzgx_obj_lbl_1_bss_7C85C;
    s = lbl_1_bss_7C85C__fzgx_offset_4;
    s = fzgx_pool_gap_7C861;
    s = fzgx_pool_gap_7C862;
    s = fzgx_pool_gap_7C863;
    s = (u32)lbl_1_bss_7C85C__fzgx_offset_8;
    s = (u32)lbl_1_bss_7C85C__fzgx_offset_C;
    s = lbl_1_bss_7C85C__fzgx_offset_10[0];
    s = lbl_1_bss_7C85C__fzgx_offset_24[0];
    s = lbl_1_bss_7C85C__fzgx_offset_38[0];
    s = lbl_1_bss_7C85C__fzgx_offset_4C[0];
    s = lbl_1_bss_7C85C__fzgx_offset_60;
    s = lbl_1_bss_7C85C__fzgx_offset_64;
    s = lbl_1_bss_7C85C__fzgx_offset_68;
    s = lbl_1_bss_7C85C__fzgx_offset_6C;
    s = lbl_1_bss_7C85C__fzgx_offset_70;
    s = fzgx_obj_lbl_1_bss_7C8CD;
    s = fzgx_obj_lbl_1_bss_7C8CE;
    s = fzgx_pool_gap_7C8CF;
    s = (u32)lbl_1_bss_7C8CE__fzgx_offset_2;
    s = lbl_1_bss_7C8CE__fzgx_offset_6;
    s = fzgx_pool_gap_7C8D5;
    s = fzgx_pool_gap_7C8D6;
    s = fzgx_pool_gap_7C8D7;
    s = lbl_1_bss_7C8CE__fzgx_offset_A[0];
    s = fzgx_obj_lbl_1_bss_7C914[0];
    s = lbl_1_bss_7C914__fzgx_offset_14[0];
    s = lbl_1_bss_7C914__fzgx_offset_28;
    s = lbl_1_bss_7C914__fzgx_offset_2C;
    s = lbl_1_bss_7C914__fzgx_offset_30;
    s = fzgx_obj_lbl_1_bss_7C948;
    s = fzgx_obj_lbl_1_bss_7C94C;
    s = fzgx_obj_lbl_1_data_3E358[0];
    s = fzgx_pool_gap_3E364[0];
    s = fzgx_pool_data_3E3C0[0];
    s = fzgx_pool_data_3E3CC[0];
    s = fzgx_pool_data_3E3D8[0];
    s = (u32)fzgx_pool_data_3E3E4[0];
    s = fzgx_pool_gap_3E3F0[0];
    s = fzgx_obj_lbl_1_data_3E52C;
    s = fzgx_obj_lbl_1_data_3E530;
    s = lbl_1_data_3E530__fzgx_offset_4;
    s = fzgx_pool_gap_3E536;
    s = fzgx_pool_gap_3E538[0];
}
#pragma section code_type ".text"

void fn_1_E9770(u32 a, u32 b, u8 race_type, u8 course) {
    u8 file1[0x5C];
    u8 file2[0x5C];
    char path1[0x100];
    char path2[0x100];
    s32 size;
    int i;
    s16 mode;

    mode = lbl_1_bss_960;
    lbl_1_bss_7C850__fzgx_offset_4 = 0;
    lbl_1_bss_7C850__fzgx_offset_8 = 0;
    if ((mode != 9 || fzgx_obj_lbl_1_bss_7C848 == -1) && race_type != 2 && race_type != 10) {
        fzgx_obj_lbl_1_bss_7B188 = 0;
        return;
    }
    if (mode == 9) {
        fzgx_obj_lbl_1_bss_7C85C = fn_80008E84(fn_1_3F8C0());
    }
    lbl_1_bss_7C85C__fzgx_offset_4 = course;
    fzgx_obj_lbl_1_bss_7B188 = 1;
    lbl_1_bss_7C85C__fzgx_offset_8 = fn_1_4630(lbl_801A6410[0], 0x119400, "ghost.c", 0x229);
    lbl_1_bss_7C85C__fzgx_offset_C = fn_1_4630(lbl_801A6410[0], 0x1C200, "ghost.c", 0x22A);
    for (i = 0; i < 5; i++) {
        lbl_1_bss_7C85C__fzgx_offset_10[i] = 0;
        lbl_1_bss_7C85C__fzgx_offset_24[i] = 0;
        lbl_1_bss_7C85C__fzgx_offset_38[i] = 0;
        lbl_1_bss_7C85C__fzgx_offset_4C[i] = 0;
    }
    lbl_1_bss_7C85C__fzgx_offset_60 = 0;
    lbl_1_bss_7C85C__fzgx_offset_64 = 0;
    lbl_1_bss_7C85C__fzgx_offset_68 = a;
    lbl_1_bss_7C85C__fzgx_offset_6C = b;
    fn_1_435C(a);
    lbl_1_bss_7C85C__fzgx_offset_60 = fn_1_3F8C("GhostCalc", fn_1_E9BA8, 0, 0x1D);
    fn_1_435C(b);
    lbl_1_bss_7C85C__fzgx_offset_64 = fn_1_3F8C("GhostDisp", fn_1_E9C68, 0, 0x1A);
    fzgx_obj_lbl_1_bss_7B190 = 0;
    fzgx_obj_lbl_1_data_3E530 = -1;
    lbl_1_bss_7C85C__fzgx_offset_70 = 0;
    fzgx_obj_lbl_1_bss_7C8CD = 0;
    if (fzgx_obj_lbl_1_bss_7C848 >= 0) {
        lbl_1_bss_7C584__fzgx_offset_2B0[0] = fn_1_4630(lbl_801A6410[0], 0x3EA8, "ghost.c", 0x25E);
        sprintf(path1, "story_ghost/%s", fzgx_pool_data_3E3E4[fzgx_obj_lbl_1_bss_7C848]);
        OSReport("StoryGhost : %s  %d\n", path1, DVDConvertPathToEntrynum(path1));
        if (fn_1_45730(path1, file1) != 0) {
            fzgx_obj_lbl_1_bss_7C8CE++;
            size = (fn_1_45B2C(file1) + 0x1F) & ~0x1F;
            lbl_1_bss_7C8CE__fzgx_offset_2 = fn_1_4630(lbl_801A6410[0], size, "ghost.c", 0x264);
            DCFlushRange(lbl_1_bss_7C8CE__fzgx_offset_2, size + 0x20);
            fn_1_458A0(file1, lbl_1_bss_7C8CE__fzgx_offset_2, size, 0);
            fn_1_45850(file1);
            fn_1_F0508();
        }
    }
    if (lbl_1_bss_7C848__fzgx_offset_4 != 0xFF) {
        lbl_1_bss_7C584__fzgx_offset_2B0[fzgx_obj_lbl_1_bss_7C8CE - 1] =
            fn_1_4630(lbl_801A6410[0], 0x3EA8, "ghost.c", 0x27A);
        sprintf(path2, "./staff_ghost/ghost%d.dat", lbl_1_bss_7C848__fzgx_offset_4);
        if (fn_1_45730(path2, file2) != 0) {
            size = (fn_1_45B2C(file2) + 0x1F) & ~0x1F;
            lbl_1_bss_7C8CE__fzgx_offset_2 = fn_1_4630(lbl_801A6410[0], size, "ghost.c", 0x27E);
            DCFlushRange(lbl_1_bss_7C8CE__fzgx_offset_2, size + 0x20);
            fn_1_458A0(file2, lbl_1_bss_7C8CE__fzgx_offset_2, size, 0);
            fn_1_45850(file2);
            fn_1_F0508();
        } else {
            fzgx_obj_lbl_1_bss_7C8CE--;
            fn_1_F1D8C(0);
        }
    }
    fn_1_F1A24();
    if (lbl_1_bss_7C8CE__fzgx_offset_6 != 0) {
        fzgx_obj_lbl_1_data_3E52C = 0xE;
    } else if (lbl_1_bss_7C848__fzgx_offset_4 != 0xFF || fzgx_obj_lbl_1_bss_7C848 >= 0) {
        fzgx_obj_lbl_1_data_3E52C = 0x10;
    }
    fn_80008BEC(lbl_1_bss_7C8CE__fzgx_offset_A, 0, 0x3C);
    fn_80008BEC(fzgx_obj_lbl_1_bss_7C914, 0, 0x14);
    fn_80008BEC(lbl_1_bss_7C914__fzgx_offset_14, 0, 0x14);
    lbl_1_bss_7C914__fzgx_offset_28 = 0;
    lbl_1_bss_7B19C__fzgx_offset_4 = 0;
    lbl_1_bss_7C914__fzgx_offset_2C = 1;
    lbl_1_bss_7C914__fzgx_offset_30 = 0;
    fzgx_obj_lbl_1_bss_7C948 = 1;
    if (lbl_1_bss_960 == 9) {
        fn_80008E84(fzgx_obj_lbl_1_bss_7C85C);
    }
    fzgx_obj_lbl_1_bss_7C94C = 1;
    lbl_1_bss_7B188__fzgx_offset_4 = 0;
    lbl_1_data_3E530__fzgx_offset_4 = -1;
}
/* fzgx:end fn_1_E9770 */

/* fzgx:begin fn_1_E9BA8 */




typedef void (*GhostHandler)(void);

static u32 fzgx_pool_native_lbl_1_data_3E358_gap_0[38] = {0x4F564552, 0x54414B45, 0x00000000, 0x4A554D50, 0x00000000, 0x454E454D, 0x59484954, 0x00000000, 0x57414C4C, 0x48495400, 0x53494445, 0x42595349, 0x44450000, 0x53544152, 0x54000000, 0x474F414C, 0x00000000, 0x4C415000, (u32)lbl_1_data_3E358__fzgx_offset_0, (u32)lbl_1_data_3E364__fzgx_offset_0, (u32)lbl_1_data_3E36C__fzgx_offset_0, (u32)lbl_1_data_3E378__fzgx_offset_0, (u32)lbl_1_data_3E380__fzgx_offset_0, (u32)lbl_1_data_3E38C__fzgx_offset_0, (u32)lbl_1_data_3E394__fzgx_offset_0, (u32)lbl_1_data_3E39C__fzgx_offset_0, 0x67686F73, 0x7430302E, 0x62696E00, 0x67686F73, 0x7430312E, 0x62696E00, 0x67686F73, 0x7430322E, 0x62696E00, (u32)lbl_1_data_3E3C0__fzgx_offset_0, (u32)lbl_1_data_3E3CC__fzgx_offset_0, (u32)lbl_1_data_3E3D8__fzgx_offset_0}; /* fzgx-allow: A1 measured pool bytes and bindings */
static GhostHandler fzgx_pool_native_lbl_1_data_3E358_handlers[17] = {(GhostHandler)fn_1_ECDFC__fzgx_offset_0, (GhostHandler)fn_1_ECE04__fzgx_offset_0, (GhostHandler)fn_1_ECF88__fzgx_offset_0, (GhostHandler)fn_1_EE3F4__fzgx_offset_0, (GhostHandler)fn_1_EEB44__fzgx_offset_0, (GhostHandler)fn_1_EF5DC__fzgx_offset_0, (GhostHandler)fn_1_EF764__fzgx_offset_0, (GhostHandler)fn_1_EF85C__fzgx_offset_0, (GhostHandler)fn_1_EF920__fzgx_offset_0, (GhostHandler)fn_1_EF978__fzgx_offset_0, (GhostHandler)fn_1_EFA18__fzgx_offset_0, (GhostHandler)fn_1_EF0A4__fzgx_offset_0, (GhostHandler)fn_1_EF484__fzgx_offset_0, (GhostHandler)fn_1_EF4F4__fzgx_offset_0, (GhostHandler)fn_1_EFA88__fzgx_offset_0, (GhostHandler)fn_1_EFA4C__fzgx_offset_0, (GhostHandler)fn_1_F0164__fzgx_offset_0}; /* fzgx-allow: A1 measured pool bytes and bindings */
static u32 fzgx_pool_native_lbl_1_data_3E358_gap_DC[62] = {(u32)fn_1_ECE00__fzgx_offset_0, (u32)fn_1_ECF68__fzgx_offset_0, (u32)fn_1_ED540__fzgx_offset_0, (u32)fn_1_EE530__fzgx_offset_0, (u32)fn_1_EF0A0__fzgx_offset_0, (u32)fn_1_EF5E0__fzgx_offset_0, (u32)fn_1_EF768__fzgx_offset_0, (u32)fn_1_EF860__fzgx_offset_0, (u32)fn_1_EF924__fzgx_offset_0, (u32)fn_1_EF97C__fzgx_offset_0, (u32)fn_1_EFA1C__fzgx_offset_0, (u32)fn_1_EF0A8__fzgx_offset_0, (u32)fn_1_EF488__fzgx_offset_0, (u32)fn_1_EF4F8__fzgx_offset_0, (u32)fn_1_EFA8C__fzgx_offset_0, (u32)ghost_reset__fzgx_offset_0, (u32)fn_1_F0168__fzgx_offset_0, 0x4F726967, 0x696E616C, 0x204D6163, 0x68696E65, 0x00000000, 0x00000000, 0x8349838A, 0x83578369, 0x838B837D, 0x83568393, 0x00000000, (u32)lbl_1_data_3E478__fzgx_offset_0, (u32)lbl_1_data_3E48C__fzgx_offset_0, (u32)lbl_1_data_3E48C__fzgx_offset_0, (u32)lbl_1_data_3E48C__fzgx_offset_0, (u32)lbl_1_data_3E48C__fzgx_offset_0, (u32)lbl_1_data_3E490__fzgx_offset_0, 0x53746166, 0x66204768, 0x6F737400, 0x8358835E, 0x83628374, 0x8353815B, 0x83588367, 0x00000000, (u32)lbl_1_data_3E4BC__fzgx_offset_0, (u32)lbl_1_data_3E48C__fzgx_offset_0, (u32)lbl_1_data_3E48C__fzgx_offset_0, (u32)lbl_1_data_3E48C__fzgx_offset_0, (u32)lbl_1_data_3E48C__fzgx_offset_0, (u32)lbl_1_data_3E4C8__fzgx_offset_0, 0x53454C45, 0x43542047, 0x484F5354, 0x00000000, 0x47484F53, 0x54205345, 0x4C454354, 0x00000000, (u32)lbl_1_data_3E4F4__fzgx_offset_0, (u32)lbl_1_data_3E48C__fzgx_offset_0, (u32)lbl_1_data_3E48C__fzgx_offset_0, (u32)lbl_1_data_3E48C__fzgx_offset_0, (u32)lbl_1_data_3E48C__fzgx_offset_0, (u32)lbl_1_data_3E504__fzgx_offset_0}; /* fzgx-allow: A1 measured pool bytes and bindings */
static s32 fzgx_pool_native_lbl_1_data_3E358_current = 0xFFFFFFFF; /* fzgx-allow: A1 measured pool bytes and bindings */
static s32 fzgx_pool_native_lbl_1_data_3E358_pending[2] = {0xFFFFFFFF, 0xFFFF0000}; /* fzgx-allow: A1 measured pool bytes and bindings */

void fn_1_E9BA8(void) {
    
    s32 next;
    if ((s32)lbl_1_bss_7B188 == 0) return;
    if (fn_1_4C10() != 0) return;
    if (lbl_1_bss_960 == 9) {
        lbl_1_bss_7C85C.unk_0 = ((u32)fn_80008E84(fn_1_3F8C0()));
    }
    next = fzgx_pool_native_lbl_1_data_3E358_pending[0];
    if (next >= 0) {
        fzgx_pool_native_lbl_1_data_3E358_current = next;
        fzgx_pool_native_lbl_1_data_3E358_pending[0] = -1;
    }
    if (fzgx_pool_native_lbl_1_data_3E358_current >= 0) {
        fzgx_pool_native_lbl_1_data_3E358_handlers[fzgx_pool_native_lbl_1_data_3E358_current]();
    }
    if (lbl_1_bss_960 == 9) {
        fn_80008E84(lbl_1_bss_7C85C.unk_0);
    }
}
/* fzgx:end fn_1_E9BA8 */

/* fzgx:begin fn_1_E9C68 */
// Updates the active physics callback and refreshes its associated state.
void fn_1_E9C68(void) {
    u32 value;

    if ((s32)lbl_1_bss_7B188 == 0) {
        return;
    }

    if (lbl_1_bss_960 == 9) {
        value = ((u32)fn_80008E84(fn_1_3F8C0()));
        lbl_1_bss_7C85C.unk_0 = value;
    }

    if ((s32)lbl_1_data_3E52C >= 0) {
        ((void (**)(void))lbl_1_data_3E434)[lbl_1_data_3E52C]();
    }

    if (lbl_1_bss_960 == 9) {
        fn_80008E84(lbl_1_bss_7C85C.unk_0);
    }
}
/* fzgx:end fn_1_E9C68 */

/* fzgx:begin fn_1_E9CFC noprologue */
#include "types.h"
#include "game/pad.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/phys.h"

extern void lbl_8006DCA4(void *base, void *arg);
extern void fn_1_A71AC(void);
extern void fn_8006F828(void *base, f32 *out);
extern void fn_1_E4A38(void *base, s32 x, s32 y, void *arg);
extern void fn_80008BEC(void *dst, void *value, u32 size);
extern void fn_80008BA8(void *dst, void *value, u32 size);
extern f32 lbl_1_rodata_67A8;
extern u32 lbl_1_rodata_6A8C[3];
extern u32 strstr(const u8* left, const char* right);
extern u32 strlen(const char* string);
extern void fn_1_8CED0(void* object, s32 value0, s32 value1);
extern void fn_1_8D0A4(void* object);
extern void fn_800734A8(u32, u32, u32, u32);
extern void fn_80072EDC(u32, s32);
extern void fn_800745A4(u32, s32, s32, u32, s32, s32);
extern void fn_80073778(void *, u32);
extern void fn_80015C1C(void *, f32, f32, f32, f32, f32, f32, f32, f32, f32);
extern void lbl_8006DFFC(void *, void *, void *);
extern void GXLoadTexMtxImm(void *, u32, s32);
extern f32 lbl_1_rodata_6780[236];
extern f32 fn_1_A6FE8(void);
extern void fn_1_E8938(void);
extern void fn_1_8D1C8(void *object, void (*callback)(void), int arg);
extern u32 fn_1_3F8C0(void);
extern u32 fn_80008E84(u32 value);
extern u32 lbl_1_bss_7C94C[67];
extern void fn_1_EE530(void);
extern u8 lbl_1_bss_7ECB4[72];
extern void fn_1_BC29C(u8 *);
extern void fn_1_B9C0C(void);
extern void fn_1_1596DC(s32);
extern void fn_1_484CC(s32);

extern void fn_80008BEC(void *dst, void *value, u32 size);
extern void fn_80008BA8(void *dst, void *value, u32 size);

extern f32 lbl_1_rodata_67A8;
extern u32 lbl_1_rodata_6A8C[3];
extern void fn_80008BA8(void *dst, void *value, u32 size);
extern void fn_1_12EF80(s16 arg, s16 *out_group, s16 *out_entry);
extern void fn_1_9C724(void);
extern void fn_1_DD890(void *);
extern void fn_1_9CC40(void);

extern u32 lbl_801A6410[];
extern u32 lbl_1_bss_6D82C;
extern void fn_1_46B4(u32, void *, const char *, int);
extern u32 fn_1_3F8C0(void);
extern u32 fn_80008E84(u32 value);
extern void fn_1_14DBCC(void *);
extern void fn_1_12A734(s32);
extern void fn_1_7F934(void *);
extern void fn_80071718(u32);
extern void fn_1_435C(u32);
extern void fn_1_426C(s32);
extern int sprintf(char *, const char *, ...);
extern void fn_80008BEC(void *dst, void *value, u32 size);
extern void fzgx_touch(void *);

typedef struct {
    u8 pad_0[0x324];
    s32 unk_324;
} fn_1_E9CFC_Obj;

/* the retail TU's .bss objects this function uses, at their retail offsets, so MWCC addresses them off one
 * section base; the fzgx_pool_gap_ objects span the retail objects in between, which this function does not touch */
u32 fzgx_obj_lbl_1_bss_7B180[2];
s32 fzgx_obj_lbl_1_bss_7B188;
u32 lbl_1_bss_7B188__fzgx_offset_4;
u32 fzgx_obj_lbl_1_bss_7B190;
u8 fzgx_pool_gap_7B194[0x18];
u8 fzgx_obj_lbl_1_bss_7B1AC[0x7F][0x28];
u32 fzgx_obj_lbl_1_bss_7C584;
u8 fzgx_pool_gap_7C588[0x1F8];
void *lbl_1_bss_7C584__fzgx_offset_1FC[5];
void *lbl_1_bss_7C584__fzgx_offset_210[5];
void *lbl_1_bss_7C584__fzgx_offset_224[5];
void *lbl_1_bss_7C584__fzgx_offset_238[5];
void *lbl_1_bss_7C584__fzgx_offset_24C[5];
void *lbl_1_bss_7C584__fzgx_offset_260[5];
void *lbl_1_bss_7C584__fzgx_offset_274[5];
void *lbl_1_bss_7C584__fzgx_offset_288[5];
void *lbl_1_bss_7C584__fzgx_offset_29C[5];
void *lbl_1_bss_7C584__fzgx_offset_2B0[5];
s32 fzgx_obj_lbl_1_bss_7C848;
u8 lbl_1_bss_7C848__fzgx_offset_4;
u8 fzgx_pool_gap_7C84D;
u8 fzgx_pool_gap_7C84E;
u8 fzgx_pool_gap_7C84F;
u8 fzgx_obj_lbl_1_bss_7C850[0xC];
u32 fzgx_obj_lbl_1_bss_7C85C;
u32 lbl_1_bss_7C85C__fzgx_offset_4;
void *lbl_1_bss_7C85C__fzgx_offset_8;
void *lbl_1_bss_7C85C__fzgx_offset_C;
void *lbl_1_bss_7C85C__fzgx_offset_10[5];
void *lbl_1_bss_7C85C__fzgx_offset_24[5];
void *lbl_1_bss_7C85C__fzgx_offset_38[5];
void *lbl_1_bss_7C85C__fzgx_offset_4C[5];
s32 lbl_1_bss_7C85C__fzgx_offset_60;
s32 lbl_1_bss_7C85C__fzgx_offset_64;
u32 lbl_1_bss_7C85C__fzgx_offset_68;
u32 lbl_1_bss_7C85C__fzgx_offset_6C;
u8 lbl_1_bss_7C85C__fzgx_offset_70;
u8 fzgx_obj_lbl_1_bss_7C8CD;
u8 fzgx_obj_lbl_1_bss_7C8CE;
u8 fzgx_pool_gap_7C8CF;
u8 fzgx_pool_gap_7C8D0[4];
u8 lbl_1_bss_7C8CE__fzgx_offset_6;
u8 fzgx_pool_gap_7C8D5;
u8 fzgx_pool_gap_7C8D6;
u8 fzgx_pool_gap_7C8D7;
u8 fzgx_pool_gap_7C8D8[0x3C];
fn_1_E9CFC_Obj *fzgx_obj_lbl_1_bss_7C914[5];
void *lbl_1_bss_7C914__fzgx_offset_14[5];
u32 lbl_1_bss_7C914__fzgx_offset_28;
u32 lbl_1_bss_7C914__fzgx_offset_2C;
u32 lbl_1_bss_7C914__fzgx_offset_30;
u32 fzgx_obj_lbl_1_bss_7C948;
u32 fzgx_obj_lbl_1_bss_7C94C;
s16 lbl_1_bss_7C94C__fzgx_offset_4[5];
s16 fzgx_pool_gap_7C95A;
u32 lbl_1_bss_7C94C__fzgx_offset_10[5];
u8 lbl_1_bss_7C94C__fzgx_offset_24[5][3];

/* the retail TU's .data objects this function uses, at their retail offsets; its strings follow at 0x3E62C */
u8 fzgx_obj_lbl_1_data_3E358[0xC] = {1};
u8 fzgx_pool_gap_3E364[0x1C8] = {1};
s32 fzgx_obj_lbl_1_data_3E52C = 1;
s32 fzgx_obj_lbl_1_data_3E530 = 1;
s16 lbl_1_data_3E530__fzgx_offset_4 = 1;
s16 fzgx_pool_gap_3E536 = 1;
u8 fzgx_pool_gap_3E538[0xF4] = {1};

#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") static void fzgx_bss_prime(void) {
    volatile u32 s;  /* fzgx-allow: S2 primer sink */
    s = fzgx_obj_lbl_1_bss_7B180[0];
    s = fzgx_obj_lbl_1_bss_7B188;
    s = lbl_1_bss_7B188__fzgx_offset_4;
    s = fzgx_obj_lbl_1_bss_7B190;
    s = fzgx_pool_gap_7B194[0];
    s = fzgx_obj_lbl_1_bss_7B1AC[0][0];
    s = fzgx_obj_lbl_1_bss_7C584;
    s = fzgx_pool_gap_7C588[0];
    s = (u32)lbl_1_bss_7C584__fzgx_offset_1FC[0];
    s = (u32)lbl_1_bss_7C584__fzgx_offset_210[0];
    s = (u32)lbl_1_bss_7C584__fzgx_offset_224[0];
    s = (u32)lbl_1_bss_7C584__fzgx_offset_238[0];
    s = (u32)lbl_1_bss_7C584__fzgx_offset_24C[0];
    s = (u32)lbl_1_bss_7C584__fzgx_offset_260[0];
    s = (u32)lbl_1_bss_7C584__fzgx_offset_274[0];
    s = (u32)lbl_1_bss_7C584__fzgx_offset_288[0];
    s = (u32)lbl_1_bss_7C584__fzgx_offset_29C[0];
    s = (u32)lbl_1_bss_7C584__fzgx_offset_2B0[0];
    s = fzgx_obj_lbl_1_bss_7C848;
    s = lbl_1_bss_7C848__fzgx_offset_4;
    s = fzgx_pool_gap_7C84D;
    s = fzgx_pool_gap_7C84E;
    s = fzgx_pool_gap_7C84F;
    s = fzgx_obj_lbl_1_bss_7C850[0];
    s = fzgx_obj_lbl_1_bss_7C85C;
    s = lbl_1_bss_7C85C__fzgx_offset_4;
    s = (u32)lbl_1_bss_7C85C__fzgx_offset_8;
    s = (u32)lbl_1_bss_7C85C__fzgx_offset_C;
    s = (u32)lbl_1_bss_7C85C__fzgx_offset_10[0];
    s = (u32)lbl_1_bss_7C85C__fzgx_offset_24[0];
    s = (u32)lbl_1_bss_7C85C__fzgx_offset_38[0];
    s = (u32)lbl_1_bss_7C85C__fzgx_offset_4C[0];
    s = lbl_1_bss_7C85C__fzgx_offset_60;
    s = lbl_1_bss_7C85C__fzgx_offset_64;
    s = lbl_1_bss_7C85C__fzgx_offset_68;
    s = lbl_1_bss_7C85C__fzgx_offset_6C;
    s = lbl_1_bss_7C85C__fzgx_offset_70;
    s = fzgx_obj_lbl_1_bss_7C8CD;
    s = fzgx_obj_lbl_1_bss_7C8CE;
    s = fzgx_pool_gap_7C8CF;
    s = fzgx_pool_gap_7C8D0[0];
    s = lbl_1_bss_7C8CE__fzgx_offset_6;
    s = fzgx_pool_gap_7C8D5;
    s = fzgx_pool_gap_7C8D6;
    s = fzgx_pool_gap_7C8D7;
    s = fzgx_pool_gap_7C8D8[0];
    s = (u32)fzgx_obj_lbl_1_bss_7C914[0];
    s = (u32)lbl_1_bss_7C914__fzgx_offset_14[0];
    s = lbl_1_bss_7C914__fzgx_offset_28;
    s = lbl_1_bss_7C914__fzgx_offset_2C;
    s = lbl_1_bss_7C914__fzgx_offset_30;
    s = fzgx_obj_lbl_1_bss_7C948;
    s = fzgx_obj_lbl_1_bss_7C94C;
    s = lbl_1_bss_7C94C__fzgx_offset_4[0];
    s = fzgx_pool_gap_7C95A;
    s = lbl_1_bss_7C94C__fzgx_offset_10[0];
    s = lbl_1_bss_7C94C__fzgx_offset_24[0][0];
}
__declspec(section ".fzgxpool") static void fzgx_data_prime(void) {
    volatile u32 s;  /* fzgx-allow: S2 primer sink */
    s = fzgx_obj_lbl_1_data_3E358[0];
    s = fzgx_pool_gap_3E364[0];
    s = fzgx_obj_lbl_1_data_3E52C;
    s = fzgx_obj_lbl_1_data_3E530;
    s = lbl_1_data_3E530__fzgx_offset_4;
    s = fzgx_pool_gap_3E536;
    s = fzgx_pool_gap_3E538[0];
    /* the TU's strings before this function's own, in retail order */
    fzgx_touch("ghost.c");
    fzgx_touch("GhostCalc");
    fzgx_touch("GhostDisp");
    fzgx_touch("story_ghost/%s");
    fzgx_touch("StoryGhost : %s  %d\n");
    fzgx_touch("./staff_ghost/ghost%d.dat");
}
#pragma section code_type ".text"

/* frees one ghost.c allocation from the game heap (fn_1_46B4) and clears its slot */
static inline void free_entry_E9CFC(void **p, int line) {
    if (*p != NULL) {
        fn_1_46B4(lbl_801A6410[0], *p, "ghost.c", line);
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

    if (fzgx_obj_lbl_1_bss_7B188 == 0) {
        return;
    }
    if (lbl_1_bss_960 == 9) {
        fzgx_obj_lbl_1_bss_7C85C = fn_80008E84(fn_1_3F8C0());
    }
    fzgx_obj_lbl_1_bss_7B188 = 0;
    free_entry_E9CFC(&lbl_1_bss_7C85C__fzgx_offset_8, 0x353);
    free_entry_E9CFC(&lbl_1_bss_7C85C__fzgx_offset_C, 0x358);
    for (i = 0; i < 5; i++) {
        lbl_1_bss_7C94C__fzgx_offset_4[i] = -1;
        lbl_1_bss_7C94C__fzgx_offset_10[i] = 0;
        lbl_1_bss_7C94C__fzgx_offset_24[i][0] = 0;
        lbl_1_bss_7C94C__fzgx_offset_24[i][1] = 0;
        lbl_1_bss_7C94C__fzgx_offset_24[i][2] = 0;
    }
    for (i = 0; i < 5; i++) {
        if (lbl_1_bss_7C914__fzgx_offset_14[i] != NULL) {
            fn_1_14DBCC(lbl_1_bss_7C914__fzgx_offset_14[i]);
            fn_1_46B4(lbl_801A6410[0], lbl_1_bss_7C914__fzgx_offset_14[i], "ghost.c", 0x369);
            sprintf(pcarobj_name, "pcarobj[%d]\n", i);
            lbl_1_bss_7C914__fzgx_offset_14[i] = NULL;
        }
        if (fzgx_obj_lbl_1_bss_7C914[i] != NULL) {
            if (fzgx_obj_lbl_1_bss_7C914[i]->unk_324 != -1) {
                fn_1_12A734(fzgx_obj_lbl_1_bss_7C914[i]->unk_324);
                fzgx_obj_lbl_1_bss_7C914[i]->unk_324 = -1;
            }
            fn_1_7F934(fzgx_obj_lbl_1_bss_7C914[i]);
            fn_1_46B4(lbl_801A6410[0], fzgx_obj_lbl_1_bss_7C914[i], "ghost.c", 0x378);
            sprintf(carobj_name, "carobj[%d]\n", i);
            fzgx_obj_lbl_1_bss_7C914[i] = NULL;
        }
        free_entry_E9CFC(&lbl_1_bss_7C85C__fzgx_offset_10[i], 0x381);
        free_entry_E9CFC(&lbl_1_bss_7C85C__fzgx_offset_24[i], 0x382);
        free_entry_E9CFC(&lbl_1_bss_7C85C__fzgx_offset_38[i], 0x383);
        free_entry_E9CFC(&lbl_1_bss_7C85C__fzgx_offset_4C[i], 0x384);
        free_entry_E9CFC(&lbl_1_bss_7C584__fzgx_offset_1FC[i], 0x385);
        free_entry_E9CFC(&lbl_1_bss_7C584__fzgx_offset_210[i], 0x386);
        free_entry_E9CFC(&lbl_1_bss_7C584__fzgx_offset_224[i], 0x387);
        free_entry_E9CFC(&lbl_1_bss_7C584__fzgx_offset_238[i], 0x388);
        free_entry_E9CFC(&lbl_1_bss_7C584__fzgx_offset_24C[i], 0x389);
        free_entry_E9CFC(&lbl_1_bss_7C584__fzgx_offset_260[i], 0x38A);
        free_entry_E9CFC(&lbl_1_bss_7C584__fzgx_offset_274[i], 0x38B);
        free_entry_E9CFC(&lbl_1_bss_7C584__fzgx_offset_288[i], 0x38C);
        free_entry_E9CFC(&lbl_1_bss_7C584__fzgx_offset_29C[i], 0x38D);
        sprintf(save_name, "save_???[%d]\n", i);
        free_entry_E9CFC(&lbl_1_bss_7C584__fzgx_offset_2B0[i], 0x395);
    }
    if (lbl_1_bss_6D82C != 0) {
        tick = fn_80008E84(fn_1_3F8C0());
        fn_80071718(lbl_1_bss_6D82C);
        lbl_1_bss_6D82C = 0;
        fn_80008E84(tick);
    }
    fzgx_obj_lbl_1_data_3E530 = -1;
    fzgx_obj_lbl_1_data_3E52C = -1;
    fzgx_obj_lbl_1_bss_7C848 = -1;
    fzgx_obj_lbl_1_bss_7C8CE = 0;
    lbl_1_bss_7C8CE__fzgx_offset_6 = 0;
    lbl_1_bss_7C914__fzgx_offset_30 = 0;
    fzgx_obj_lbl_1_bss_7B190 = 0;
    lbl_1_bss_7C848__fzgx_offset_4 = 0xFF;
    if (lbl_1_bss_960 == 9) {
        fn_80008E84(fzgx_obj_lbl_1_bss_7C85C);
    }
    fn_1_435C(lbl_1_bss_7C85C__fzgx_offset_68);
    if (lbl_1_bss_7C85C__fzgx_offset_60 != 0) {
        fn_1_426C(lbl_1_bss_7C85C__fzgx_offset_60);
    }
    fn_1_435C(lbl_1_bss_7C85C__fzgx_offset_6C);
    if (lbl_1_bss_7C85C__fzgx_offset_64 != 0) {
        fn_1_426C(lbl_1_bss_7C85C__fzgx_offset_64);
    }
    lbl_1_bss_7C85C__fzgx_offset_68 = 0;
    lbl_1_bss_7C85C__fzgx_offset_6C = 0;
    lbl_1_bss_7C85C__fzgx_offset_60 = 0;
    lbl_1_bss_7C85C__fzgx_offset_64 = 0;
    for (i = 0; i < 0x7F; i++) {
        fn_80008BEC(fzgx_obj_lbl_1_bss_7B1AC[i], 0, 0x28);
    }
    fzgx_obj_lbl_1_bss_7C94C = 1;
    lbl_1_bss_7B188__fzgx_offset_4 = 0;
    lbl_1_data_3E530__fzgx_offset_4 = -1;
}
/* fzgx:end fn_1_E9CFC */

/* fzgx:begin fn_1_EA314 noprologue */
#include "types.h"
#include "game/pad.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/phys.h"

extern void lbl_8006DCA4(void *base, void *arg);
extern void fn_1_A71AC(void);
extern void fn_8006F828(void *base, f32 *out);
extern void fn_1_E4A38(void *base, s32 x, s32 y, void *arg);
extern void fn_80008BEC(void *dst, void *value, u32 size);
extern void fn_80008BA8(void *dst, void *value, u32 size);
extern f32 lbl_1_rodata_67A8;
extern u32 lbl_1_rodata_6A8C[3];
extern u32 strstr(const u8* left, const char* right);
extern u32 strlen(const char* string);
extern void fn_1_8CED0(void* object, s32 value0, s32 value1);
extern void fn_1_8D0A4(void* object);
extern void fn_800734A8(u32, u32, u32, u32);
extern void fn_80072EDC(u32, s32);
extern void fn_800745A4(u32, s32, s32, u32, s32, s32);
extern void fn_80073778(void *, u32);
extern void fn_80015C1C(void *, f32, f32, f32, f32, f32, f32, f32, f32, f32);
extern void lbl_8006DFFC(void *, void *, void *);
extern void GXLoadTexMtxImm(void *, u32, s32);
extern f32 lbl_1_rodata_6780[236];
extern f32 fn_1_A6FE8(void);
extern void fn_1_E8938(void);
extern void fn_1_8D1C8(void *object, void (*callback)(void), int arg);
extern u32 fn_1_3F8C0(void);
extern u32 fn_80008E84(u32 value);
extern u32 lbl_1_bss_7C94C[67];
extern void fn_1_EE530(void);
extern u8 lbl_1_bss_7ECB4[72];
extern void fn_1_BC29C(u8 *);
extern void fn_1_B9C0C(void);
extern void fn_1_1596DC(s32);
extern void fn_1_484CC(s32);

extern void fn_80008BEC(void *dst, void *value, u32 size);
extern void fn_80008BA8(void *dst, void *value, u32 size);

extern f32 lbl_1_rodata_67A8;
extern u32 lbl_1_rodata_6A8C[3];
extern void fn_80008BA8(void *dst, void *value, u32 size);
extern void fn_1_12EF80(s16 arg, s16 *out_group, s16 *out_entry);
extern void fn_1_9C724(void);
extern void fn_1_DD890(void *);
extern void fn_1_9CC40(void);

/* a 16-byte record of the list at .bss 0x7B180+0x16E4 */
typedef struct {
    u8 unk_0;
    u8 unk_1;
    u8 unk_2;
    u8 unk_3;
    s16 unk_4;
    u16 unk_6;
    u32 unk_8[2];
} Rec10;

/* the 0x440-byte object allocated per slot at +0x1794 */
typedef struct {
    u8 pad_0[0x324];
    s32 unk_324;
    u8 pad_328[0x68];
    u32 unk_390;
    u8 pad_394[0xC];
    void *unk_3A0;
    u32 unk_3A4;
    u8 pad_3A8[0x12];
    s16 unk_3BA;
} Obj440;

typedef struct {
    s16 unk_0;
    s16 unk_2;
    u32 unk_4;
} Obj1838;

/* the record fn_1_3F0D8 returns */
typedef struct {
    u8 pad_0[0x1E0];
    u8 unk_1E0;
    u8 unk_1E1;
    u16 unk_1E2;
} Rec3F0;

/* the parts record fn_1_14D728 reads (sel_static_disp.c's Source, with its third index and 4 more bytes) */
typedef struct {
    s16 unk_0[3];
    u8 pad_6[0x2];
    u32 unk_8;
    u8 pad_C[0x4];
} Source;

extern u32 lbl_801A6410;

extern u32 fn_1_3F8C0(void);
extern u32 fn_80008E84(u32);
extern Rec3F0 *fn_1_3F0D8(u32, f32 *, u8 *);
extern void fn_1_46B4(u32, void *, const char *, s32);
extern void *fn_1_4630(u32, u32, const char *, s32);
extern int sprintf(char *, const char *, ...);
extern void fn_1_F18C0(const u32 *, u32 *, u32 *, u32 *);
extern f32 fn_1_F1650(const u32 *);
extern u8 *fn_1_36AD0(void);
extern void fn_1_F0168(void);
extern void DCInvalidateRange(void *, u32);
extern void DCFlushRange(void *, u32);
extern void fn_80006E10(const char *);
extern void fn_1_14D728(Source *, void *);
extern void fn_1_80058(s8, void *);
extern void fn_1_80130(s16, void *);
extern void fn_1_800C4(s16, void *);
extern void *fn_1_7F518(s16, void *, s32);
extern s32 fn_1_12A350(void *, s32);
extern void fn_1_12A2B8(u32);
extern void fn_1_12A2D0(s32);
extern void fn_1_12AB38(const char *);
extern void fn_1_80294(void *, void *, s32);
extern void fn_1_12A734(s32);
extern void fn_1_984F0(void *);
extern void fzgx_touch(void *);

/* the retail TU's .bss objects from 0x7B180 that this function uses, at their retail offsets, so MWCC
 * addresses them off one section base; the fzgx_pool_gap_ objects span the objects it does not touch */
u32 fzgx_obj_lbl_1_bss_7B180[2];
s32 fzgx_obj_lbl_1_bss_7B188;
s32 lbl_1_bss_7B188__fzgx_offset_4;
u32 fzgx_obj_lbl_1_bss_7B190;
u32 fzgx_pool_gap_7B194;
u32 fzgx_pool_gap_7B198;
u32 fzgx_obj_lbl_1_bss_7B19C;
s32 lbl_1_bss_7B19C__fzgx_offset_4;
u8 fzgx_pool_gap_7B1A4[0x13E0];
u8 fzgx_obj_lbl_1_bss_7C584[0x1FC];
f32 *lbl_1_bss_7C584__fzgx_offset_1FC[5];
f32 *lbl_1_bss_7C584__fzgx_offset_210[5];
f32 *lbl_1_bss_7C584__fzgx_offset_224[5];
f32 *lbl_1_bss_7C584__fzgx_offset_238[5];
u8 *lbl_1_bss_7C584__fzgx_offset_24C[5];
s16 *lbl_1_bss_7C584__fzgx_offset_260[5];
u8 *lbl_1_bss_7C584__fzgx_offset_274[5];
u8 *lbl_1_bss_7C584__fzgx_offset_288[5];
u16 *lbl_1_bss_7C584__fzgx_offset_29C[5];
u8 *lbl_1_bss_7C584__fzgx_offset_2B0[5];
u32 fzgx_pool_gap_7C848[2];
u32 fzgx_obj_lbl_1_bss_7C850;
u32 lbl_1_bss_7C850__fzgx_offset_4;
u32 fzgx_pool_gap_7C858;
u32 fzgx_obj_lbl_1_bss_7C85C;
u32 fzgx_pool_gap_7C860;
Rec10 *lbl_1_bss_7C85C__fzgx_offset_8;
u8 *lbl_1_bss_7C85C__fzgx_offset_C;
u8 fzgx_pool_gap_7C86C[0x61];
u8 fzgx_pool_gap_7C8CD;
u8 fzgx_obj_lbl_1_bss_7C8CE;
u8 fzgx_pool_gap_7C8CF;
u8 fzgx_pool_gap_7C8D0[0x8];
u8 lbl_1_bss_7C8CE__fzgx_offset_A[0x3C];
Obj440 *fzgx_obj_lbl_1_bss_7C914[5];
void *lbl_1_bss_7C914__fzgx_offset_14[5];
u32 fzgx_pool_gap_7C93C;
u32 lbl_1_bss_7C914__fzgx_offset_2C;
u32 fzgx_pool_gap_7C944;
u32 fzgx_pool_gap_7C948;
s32 fzgx_obj_lbl_1_bss_7C94C;
s16 lbl_1_bss_7C94C__fzgx_offset_4[6];
s32 lbl_1_bss_7C94C__fzgx_offset_10[5];
u8 lbl_1_bss_7C94C__fzgx_offset_24[5][3];
u8 fzgx_pool_gap_7C97F;
u8 lbl_1_bss_7C94C__fzgx_offset_34[0xC];
u32 lbl_1_bss_7C94C__fzgx_offset_40[5];
u32 lbl_1_bss_7C94C__fzgx_offset_54;
u32 lbl_1_bss_7C94C__fzgx_offset_58[5];
Obj1838 lbl_1_bss_7C94C__fzgx_offset_6C;
u8 fzgx_pool_gap_7C9C0[0x98];
u8 fzgx_obj_lbl_1_bss_7CA58[5][0x30];
u8 lbl_1_bss_7CA58__fzgx_offset_F0[5][0x620];

/* the retail TU's .data objects this function uses, at their retail offsets; its strings follow at 0x3E62C */
u8 fzgx_obj_lbl_1_data_3E358[0xC] = {1};
u8 fzgx_pool_gap_3E364[0x1C8] = {1};
u32 fzgx_obj_lbl_1_data_3E52C = 1;
u32 fzgx_obj_lbl_1_data_3E530 = 1;
s16 lbl_1_data_3E530__fzgx_offset_4 = 1;
s16 fzgx_pool_gap_3E536 = 1;
u8 fzgx_pool_gap_3E538[0xF4] = {1};

#pragma section code_type ".fzgxpool"
static void fzgx_bss_layout(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
    s = *(u8 *)&fzgx_obj_lbl_1_bss_7B180;
    s = *(u8 *)&fzgx_obj_lbl_1_bss_7B188;
    s = *(u8 *)&lbl_1_bss_7B188__fzgx_offset_4;
    s = *(u8 *)&fzgx_obj_lbl_1_bss_7B190;
    s = *(u8 *)&fzgx_pool_gap_7B194;
    s = *(u8 *)&fzgx_pool_gap_7B198;
    s = *(u8 *)&fzgx_obj_lbl_1_bss_7B19C;
    s = *(u8 *)&lbl_1_bss_7B19C__fzgx_offset_4;
    s = *(u8 *)&fzgx_pool_gap_7B1A4;
    s = *(u8 *)&fzgx_obj_lbl_1_bss_7C584;
    s = *(u8 *)&lbl_1_bss_7C584__fzgx_offset_1FC;
    s = *(u8 *)&lbl_1_bss_7C584__fzgx_offset_210;
    s = *(u8 *)&lbl_1_bss_7C584__fzgx_offset_224;
    s = *(u8 *)&lbl_1_bss_7C584__fzgx_offset_238;
    s = *(u8 *)&lbl_1_bss_7C584__fzgx_offset_24C;
    s = *(u8 *)&lbl_1_bss_7C584__fzgx_offset_260;
    s = *(u8 *)&lbl_1_bss_7C584__fzgx_offset_274;
    s = *(u8 *)&lbl_1_bss_7C584__fzgx_offset_288;
    s = *(u8 *)&lbl_1_bss_7C584__fzgx_offset_29C;
    s = *(u8 *)&lbl_1_bss_7C584__fzgx_offset_2B0;
    s = *(u8 *)&fzgx_pool_gap_7C848;
    s = *(u8 *)&fzgx_obj_lbl_1_bss_7C850;
    s = *(u8 *)&lbl_1_bss_7C850__fzgx_offset_4;
    s = *(u8 *)&fzgx_pool_gap_7C858;
    s = *(u8 *)&fzgx_obj_lbl_1_bss_7C85C;
    s = *(u8 *)&fzgx_pool_gap_7C860;
    s = *(u8 *)&lbl_1_bss_7C85C__fzgx_offset_8;
    s = *(u8 *)&lbl_1_bss_7C85C__fzgx_offset_C;
    s = *(u8 *)&fzgx_pool_gap_7C86C;
    s = *(u8 *)&fzgx_pool_gap_7C8CD;
    s = fzgx_obj_lbl_1_bss_7C8CE;
    s = *(u8 *)&fzgx_pool_gap_7C8CF;
    s = *(u8 *)&fzgx_pool_gap_7C8D0;
    s = *(u8 *)&lbl_1_bss_7C8CE__fzgx_offset_A;
    s = *(u8 *)&fzgx_obj_lbl_1_bss_7C914;
    s = *(u8 *)&lbl_1_bss_7C914__fzgx_offset_14;
    s = *(u8 *)&fzgx_pool_gap_7C93C;
    s = *(u8 *)&lbl_1_bss_7C914__fzgx_offset_2C;
    s = *(u8 *)&fzgx_pool_gap_7C944;
    s = *(u8 *)&fzgx_pool_gap_7C948;
    s = *(u8 *)&fzgx_obj_lbl_1_bss_7C94C;
    s = *(u8 *)&lbl_1_bss_7C94C__fzgx_offset_4;
    s = *(u8 *)&lbl_1_bss_7C94C__fzgx_offset_10;
    s = *(u8 *)&lbl_1_bss_7C94C__fzgx_offset_24;
    s = *(u8 *)&fzgx_pool_gap_7C97F;
    s = *(u8 *)&lbl_1_bss_7C94C__fzgx_offset_34;
    s = *(u8 *)&lbl_1_bss_7C94C__fzgx_offset_40;
    s = *(u8 *)&lbl_1_bss_7C94C__fzgx_offset_54;
    s = *(u8 *)&lbl_1_bss_7C94C__fzgx_offset_58;
    s = *(u8 *)&lbl_1_bss_7C94C__fzgx_offset_6C;
    s = *(u8 *)&fzgx_pool_gap_7C9C0;
    s = *(u8 *)&fzgx_obj_lbl_1_bss_7CA58;
    s = *(u8 *)&lbl_1_bss_7CA58__fzgx_offset_F0;
    s = *(u8 *)&fzgx_obj_lbl_1_data_3E358;
    s = *(u8 *)&fzgx_pool_gap_3E364;
    s = *(u8 *)&fzgx_obj_lbl_1_data_3E52C;
    s = *(u8 *)&fzgx_obj_lbl_1_data_3E530;
    s = *(u8 *)&lbl_1_data_3E530__fzgx_offset_4;
    s = *(u8 *)&fzgx_pool_gap_3E536;
    s = *(u8 *)&fzgx_pool_gap_3E538;
    /* the TU's strings before this function's own, in retail order */
    fzgx_touch("ghost.c");
    fzgx_touch("GhostCalc");
    fzgx_touch("GhostDisp");
    fzgx_touch("story_ghost/%s");
    fzgx_touch("StoryGhost : %s  %d\n");
    fzgx_touch("./staff_ghost/ghost%d.dat");
    fzgx_touch("pcarobj[%d]\n");
    fzgx_touch("carobj[%d]\n");
}
#pragma section code_type ".text"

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

    if (fzgx_obj_lbl_1_bss_7B188 != 0) {
        if (lbl_1_bss_960 == 9) {
            fzgx_obj_lbl_1_bss_7C85C = fn_80008E84(fn_1_3F8C0());
        }
        lbl_1_bss_7C850__fzgx_offset_4 = 0;
        fzgx_obj_lbl_1_bss_7B190 = 0;
        fn_80008BEC(lbl_1_bss_7C94C__fzgx_offset_34, 0, 10);
        fn_80008BEC(lbl_1_bss_7C8CE__fzgx_offset_A, 0, 0x3C);
        if (arg == 0 && lbl_1_bss_7B188__fzgx_offset_4 != 0 && fzgx_obj_lbl_1_bss_7C94C == 0 && lbl_1_bss_960 != 9) {
            rec = fn_1_3F0D8(0, &value, &flag);
            slot = fzgx_obj_lbl_1_bss_7C8CE;
            time = rec->unk_1E1 * 1000 + rec->unk_1E0 * 60000 + rec->unk_1E2;
            ok = 0;
            if (slot >= 5 && lbl_1_bss_7B19C__fzgx_offset_4 == 0) {
                ok = 0;
            } else if (lbl_1_bss_7B19C__fzgx_offset_4 == 0) {
                ok = 1;
            } else if (time < lbl_1_bss_7C94C__fzgx_offset_40[slot - 1] && lbl_1_bss_7B19C__fzgx_offset_4 != 0) {
                ok = 1;
            }
            if (ok) {
                marked = 0;
                marks = lbl_1_bss_7C85C__fzgx_offset_C;
                for (i = 0; i < lbl_1_bss_7C94C__fzgx_offset_54; i++) {
                    if (marks[i] != 0) {
                        marked++;
                    }
                }
                total = lbl_1_bss_7C94C__fzgx_offset_54 + 1;
                for (step = 1; step <= 40; total++, step++) {
                    if ((1 + marked + total / step) * 16 < 16000) {
                        break;
                    }
                }
                if (step <= 40) {
                    if (step != 1) {
                        dst = lbl_1_bss_7C85C__fzgx_offset_8;
                        acc8 = 0;
                        kept = 0;
                        for (i = 0; i < lbl_1_bss_7C94C__fzgx_offset_54; i++) {
                            if (i % step == 0 || lbl_1_bss_7C85C__fzgx_offset_C[i] != 0) {
                                kept++;
                                *dst = lbl_1_bss_7C85C__fzgx_offset_8[i];
                                dst->unk_0 = acc8;
                                acc8 = 0;
                                dst++;
                            }
                            acc8 += lbl_1_bss_7C85C__fzgx_offset_8[i].unk_0;
                        }
                        for (i = 0; i < lbl_1_bss_7C94C__fzgx_offset_54; i++) {
                            lbl_1_bss_7C85C__fzgx_offset_C[i] = 0;
                        }
                        lbl_1_bss_7C94C__fzgx_offset_54 = kept;
                    }
                    if (lbl_1_bss_7B19C__fzgx_offset_4 != 0) {
                        fzgx_obj_lbl_1_bss_7C8CE--;
                    }
                    idx = fzgx_obj_lbl_1_bss_7C8CE;
                    if (lbl_1_bss_7C584__fzgx_offset_1FC[idx] != NULL) {
                        fn_1_46B4(lbl_801A6410, lbl_1_bss_7C584__fzgx_offset_1FC[idx], "ghost.c", 1089);
                        lbl_1_bss_7C584__fzgx_offset_1FC[idx] = NULL;
                    }
                    if (lbl_1_bss_7C584__fzgx_offset_210[idx] != NULL) {
                        fn_1_46B4(lbl_801A6410, lbl_1_bss_7C584__fzgx_offset_210[idx], "ghost.c", 1090);
                        lbl_1_bss_7C584__fzgx_offset_210[idx] = NULL;
                    }
                    if (lbl_1_bss_7C584__fzgx_offset_224[idx] != NULL) {
                        fn_1_46B4(lbl_801A6410, lbl_1_bss_7C584__fzgx_offset_224[idx], "ghost.c", 1091);
                        lbl_1_bss_7C584__fzgx_offset_224[idx] = NULL;
                    }
                    if (lbl_1_bss_7C584__fzgx_offset_238[idx] != NULL) {
                        fn_1_46B4(lbl_801A6410, lbl_1_bss_7C584__fzgx_offset_238[idx], "ghost.c", 1092);
                        lbl_1_bss_7C584__fzgx_offset_238[idx] = NULL;
                    }
                    if (lbl_1_bss_7C584__fzgx_offset_24C[idx] != NULL) {
                        fn_1_46B4(lbl_801A6410, lbl_1_bss_7C584__fzgx_offset_24C[idx], "ghost.c", 1093);
                        lbl_1_bss_7C584__fzgx_offset_24C[idx] = NULL;
                    }
                    if (lbl_1_bss_7C584__fzgx_offset_260[idx] != NULL) {
                        fn_1_46B4(lbl_801A6410, lbl_1_bss_7C584__fzgx_offset_260[idx], "ghost.c", 1094);
                        lbl_1_bss_7C584__fzgx_offset_260[idx] = NULL;
                    }
                    if (lbl_1_bss_7C584__fzgx_offset_274[idx] != NULL) {
                        fn_1_46B4(lbl_801A6410, lbl_1_bss_7C584__fzgx_offset_274[idx], "ghost.c", 1095);
                        lbl_1_bss_7C584__fzgx_offset_274[idx] = NULL;
                    }
                    if (lbl_1_bss_7C584__fzgx_offset_288[idx] != NULL) {
                        fn_1_46B4(lbl_801A6410, lbl_1_bss_7C584__fzgx_offset_288[idx], "ghost.c", 1096);
                        lbl_1_bss_7C584__fzgx_offset_288[idx] = NULL;
                    }
                    if (lbl_1_bss_7C584__fzgx_offset_29C[idx] != NULL) {
                        fn_1_46B4(lbl_801A6410, lbl_1_bss_7C584__fzgx_offset_29C[idx], "ghost.c", 1097);
                        lbl_1_bss_7C584__fzgx_offset_29C[idx] = NULL;
                    }
                    sprintf(save1, "save_???[%d]\n", idx);
                    lbl_1_bss_7C94C__fzgx_offset_58[idx] = lbl_1_bss_7C94C__fzgx_offset_54;
                    lbl_1_bss_7C584__fzgx_offset_210[idx] = fn_1_4630(lbl_801A6410, lbl_1_bss_7C94C__fzgx_offset_58[idx] * 4, "ghost.c", 1105);
                    lbl_1_bss_7C584__fzgx_offset_224[idx] = fn_1_4630(lbl_801A6410, lbl_1_bss_7C94C__fzgx_offset_58[idx] * 4, "ghost.c", 1106);
                    lbl_1_bss_7C584__fzgx_offset_238[idx] = fn_1_4630(lbl_801A6410, lbl_1_bss_7C94C__fzgx_offset_58[idx] * 4, "ghost.c", 1107);
                    lbl_1_bss_7C584__fzgx_offset_1FC[idx] = fn_1_4630(lbl_801A6410, lbl_1_bss_7C94C__fzgx_offset_58[idx] * 4, "ghost.c", 1108);
                    lbl_1_bss_7C584__fzgx_offset_24C[idx] = fn_1_4630(lbl_801A6410, lbl_1_bss_7C94C__fzgx_offset_58[idx], "ghost.c", 1109);
                    lbl_1_bss_7C584__fzgx_offset_260[idx] = fn_1_4630(lbl_801A6410, lbl_1_bss_7C94C__fzgx_offset_58[idx] * 2, "ghost.c", 1110);
                    lbl_1_bss_7C584__fzgx_offset_274[idx] = fn_1_4630(lbl_801A6410, lbl_1_bss_7C94C__fzgx_offset_58[idx], "ghost.c", 1111);
                    lbl_1_bss_7C584__fzgx_offset_288[idx] = fn_1_4630(lbl_801A6410, lbl_1_bss_7C94C__fzgx_offset_58[idx], "ghost.c", 1112);
                    lbl_1_bss_7C584__fzgx_offset_29C[idx] = fn_1_4630(lbl_801A6410, lbl_1_bss_7C94C__fzgx_offset_58[idx] * 2, "ghost.c", 1113);
                    sprintf(save2, "save_???[%d]\n", idx);

                    slot2 = fzgx_obj_lbl_1_bss_7C8CE;
                    recs = lbl_1_bss_7C85C__fzgx_offset_8;
                    acc = 0.0f;
                    for (i = 0; i < lbl_1_bss_7C94C__fzgx_offset_58[slot2] - 1; i++) {
                        lbl_1_bss_7C584__fzgx_offset_1FC[slot2][i] = acc;
                        fn_1_F18C0(recs[i].unk_8, &a, &b, &c);
                        lbl_1_bss_7C584__fzgx_offset_210[slot2][i] = fn_1_F1650(&a);
                        lbl_1_bss_7C584__fzgx_offset_224[slot2][i] = fn_1_F1650(&b);
                        lbl_1_bss_7C584__fzgx_offset_238[slot2][i] = fn_1_F1650(&c);
                        lbl_1_bss_7C584__fzgx_offset_24C[slot2][i] = recs[i].unk_2;
                        lbl_1_bss_7C584__fzgx_offset_260[slot2][i] = recs[i].unk_4;
                        lbl_1_bss_7C584__fzgx_offset_274[slot2][i] = recs[i].unk_3;
                        lbl_1_bss_7C584__fzgx_offset_288[slot2][i] = recs[i].unk_1;
                        lbl_1_bss_7C584__fzgx_offset_29C[slot2][i] = recs[i].unk_6;
                        acc += recs[i + 1].unk_0;
                    }
                    last = lbl_1_bss_7C94C__fzgx_offset_58[slot2] - 1;
                    lbl_1_bss_7C584__fzgx_offset_1FC[slot2][last] = acc;
                    fn_1_F18C0(recs[last].unk_8, &a2, &b2, &c2);
                    lbl_1_bss_7C584__fzgx_offset_210[slot2][last] = fn_1_F1650(&a2);
                    lbl_1_bss_7C584__fzgx_offset_224[slot2][last] = fn_1_F1650(&b2);
                    lbl_1_bss_7C584__fzgx_offset_238[slot2][last] = fn_1_F1650(&c2);
                    lbl_1_bss_7C584__fzgx_offset_24C[slot2][last] = recs[last].unk_2;
                    lbl_1_bss_7C584__fzgx_offset_260[slot2][last] = recs[last].unk_4;
                    lbl_1_bss_7C584__fzgx_offset_274[slot2][last] = recs[last].unk_3;
                    lbl_1_bss_7C584__fzgx_offset_288[slot2][last] = recs[last].unk_1;
                    lbl_1_bss_7C584__fzgx_offset_29C[slot2][last] = recs[last].unk_6;
                    lbl_1_bss_7C94C__fzgx_offset_40[slot2] = rec->unk_1E1 * 1000 + rec->unk_1E0 * 60000 + rec->unk_1E2;
                    lbl_1_bss_7C94C__fzgx_offset_4[slot2] = lbl_1_data_3E530__fzgx_offset_4;
                    if (lbl_1_data_3E530__fzgx_offset_4 >= 41 && lbl_1_data_3E530__fzgx_offset_4 < 58) {
                        p = fn_1_36AD0();
                        lbl_1_bss_7C94C__fzgx_offset_10[slot2] = 1;
                        lbl_1_bss_7C94C__fzgx_offset_24[slot2][0] = p[0x81A4];
                        lbl_1_bss_7C94C__fzgx_offset_24[slot2][1] = p[0x81AC];
                        lbl_1_bss_7C94C__fzgx_offset_24[slot2][2] = p[0x81B4];
                    } else {
                        lbl_1_bss_7C94C__fzgx_offset_10[slot2] = 0;
                    }
                    if (lbl_1_bss_7C584__fzgx_offset_2B0[slot2] == NULL) {
                        lbl_1_bss_7C584__fzgx_offset_2B0[slot2] = fn_1_4630(lbl_801A6410, 16040, "ghost.c", 1189);
                    }
                    lbl_1_bss_7C584__fzgx_offset_2B0[slot2][0x24] = rec->unk_1E0;
                    lbl_1_bss_7C584__fzgx_offset_2B0[slot2][0x25] = rec->unk_1E1;
                    *(u16 *)(lbl_1_bss_7C584__fzgx_offset_2B0[slot2] + 0x26) = rec->unk_1E2;
                    lbl_1_bss_7B19C__fzgx_offset_4 = 1;
                    fzgx_obj_lbl_1_bss_7C8CE++;
                    fn_1_F0168();
                }
            }
        }
        for (i = 0; i < fzgx_obj_lbl_1_bss_7C8CE; i++) {
            if (lbl_1_bss_7C94C__fzgx_offset_10[i] != 0) {
                if (lbl_1_bss_7C914__fzgx_offset_14[i] != NULL) {
                    continue;
                }
                lbl_1_bss_7C914__fzgx_offset_14[i] = fn_1_4630(lbl_801A6410, 0xA20, "ghost.c", 1245);
                DCInvalidateRange(lbl_1_bss_7C914__fzgx_offset_14[i], 0xA20);
                sprintf(pcarobj, "pcarobj[%d]\n", i);
                if (fzgx_obj_lbl_1_bss_7C8CE <= 1) {
                    parts.unk_8 = 1;
                } else if (fzgx_obj_lbl_1_bss_7C8CE <= 3) {
                    parts.unk_8 = 2;
                } else {
                    parts.unk_8 = 4;
                }
                parts.unk_0[0] = lbl_1_bss_7C94C__fzgx_offset_24[i][0];
                parts.unk_0[1] = lbl_1_bss_7C94C__fzgx_offset_24[i][1];
                parts.unk_0[2] = lbl_1_bss_7C94C__fzgx_offset_24[i][2];
                fn_80006E10("vehicle_parts/");
                fn_1_14D728(&parts, lbl_1_bss_7C914__fzgx_offset_14[i]);
                fn_80006E10("..");
                fzgx_obj_lbl_1_bss_7C914[i] = fn_1_4630(lbl_801A6410, 0x440, "ghost.c", 1268);
                if (fzgx_obj_lbl_1_bss_7C8CE <= 1) {
                    fzgx_obj_lbl_1_bss_7C914[i]->unk_3BA = 0;
                } else if (fzgx_obj_lbl_1_bss_7C8CE <= 3) {
                    fzgx_obj_lbl_1_bss_7C914[i]->unk_3BA = 1;
                } else {
                    fzgx_obj_lbl_1_bss_7C914[i]->unk_3BA = 2;
                }
                fzgx_obj_lbl_1_bss_7C914[i]->unk_3A0 = lbl_1_bss_7C914__fzgx_offset_14[i];
                fzgx_obj_lbl_1_bss_7C914[i]->unk_390 = 0x4000000;
                fzgx_obj_lbl_1_bss_7C914[i]->unk_324 = -1;
            } else {
                if (fzgx_obj_lbl_1_bss_7C914[i] != NULL) {
                    continue;
                }
                fzgx_obj_lbl_1_bss_7C914[i] = fn_1_4630(lbl_801A6410, 0x440, "ghost.c", 1284);
                DCInvalidateRange(fzgx_obj_lbl_1_bss_7C914[i], 0x440);
                sprintf(carobj, "carobj[%d]\n", i);
                fn_1_80058(lbl_1_bss_7C94C__fzgx_offset_4[i], &lbl_1_bss_7C94C__fzgx_offset_6C);
                if (fzgx_obj_lbl_1_bss_7C8CE <= 1) {
                    fzgx_obj_lbl_1_bss_7C914[i]->unk_3BA = 0;
                    fn_1_80130(lbl_1_bss_7C94C__fzgx_offset_4[i], &lbl_1_bss_7C94C__fzgx_offset_6C);
                    lbl_1_bss_7C94C__fzgx_offset_6C.unk_4 = 1;
                } else if (fzgx_obj_lbl_1_bss_7C8CE <= 3) {
                    fzgx_obj_lbl_1_bss_7C914[i]->unk_3BA = 1;
                    fn_1_800C4(lbl_1_bss_7C94C__fzgx_offset_4[i], &lbl_1_bss_7C94C__fzgx_offset_6C);
                    lbl_1_bss_7C94C__fzgx_offset_6C.unk_4 = 2;
                } else {
                    fzgx_obj_lbl_1_bss_7C914[i]->unk_3BA = 2;
                    fn_1_80130(lbl_1_bss_7C94C__fzgx_offset_4[i], &lbl_1_bss_7C94C__fzgx_offset_6C);
                    lbl_1_bss_7C94C__fzgx_offset_6C.unk_4 = 4;
                }
                lbl_1_bss_7C94C__fzgx_offset_6C.unk_0 = i;
                DCFlushRange(fzgx_obj_lbl_1_bss_7C914[i], 0x460);
                fn_1_7F518(lbl_1_bss_7C94C__fzgx_offset_6C.unk_2, name, 0);
                if (fzgx_obj_lbl_1_bss_7C914[i]->unk_3BA == 1) {
                    sprintf(path, "vehicle/%s_e.arc.lz", name);
                } else {
                    sprintf(path, "vehicle/%s_p.arc.lz", name);
                }
                fzgx_obj_lbl_1_bss_7C914[i]->unk_324 = fn_1_12A350(path, 1);
                fn_1_12A2B8(1);
                fn_1_12A2D0(fzgx_obj_lbl_1_bss_7C914[i]->unk_324);
                fn_1_12AB38("vehicle/");
                fn_1_80294(&lbl_1_bss_7C94C__fzgx_offset_6C, fzgx_obj_lbl_1_bss_7C914[i], 1);
                fn_1_12AB38("..");
                fn_1_12A2B8(0);
                if (fzgx_obj_lbl_1_bss_7C914[i]->unk_324 != -1) {
                    fn_1_12A734(fzgx_obj_lbl_1_bss_7C914[i]->unk_324);
                    fzgx_obj_lbl_1_bss_7C914[i]->unk_324 = -1;
                }
                lbl_1_bss_7C914__fzgx_offset_2C = 1;
                fzgx_obj_lbl_1_bss_7C914[i]->unk_3A0 = NULL;
                fzgx_obj_lbl_1_bss_7C914[i]->unk_390 = 0;
            }
            fzgx_obj_lbl_1_bss_7C914[i]->unk_3A4 = 0;
        }
        for (i = 0; i < 5; i++) {
            fn_80008BEC(fzgx_obj_lbl_1_bss_7CA58[i], 0, 0x30);
        }
        for (i = 0; i < fzgx_obj_lbl_1_bss_7C8CE; i++) {
            fn_1_984F0(lbl_1_bss_7CA58__fzgx_offset_F0[i]);
        }
        fzgx_obj_lbl_1_data_3E530 = 0;
        fzgx_obj_lbl_1_data_3E52C = 0;
        if (lbl_1_bss_960 == 9) {
            fn_80008E84(fzgx_obj_lbl_1_bss_7C85C);
        }
    }
}
/* fzgx:end fn_1_EA314 */

/* fzgx:begin fn_1_EB074 noprologue */
void fn_1_EB074(u32 value) {
    lbl_1_bss_7C94C[0] = value;
}
/* fzgx:end fn_1_EB074 */

/* fzgx:begin fn_1_EB080 noprologue */
// Preserve the previous mode when switching to mode 11, then update the active mode.
void fn_1_EB080(int mode) {
    u32* state = (u32*)lbl_1_data_3E358;

    if ((int)lbl_1_bss_7B188 == 0) {
        return;
    }

    if (mode == 11) {
        state[0x1e0 / 4] = state[0x1d4 / 4];
    }

    state[0x1d8 / 4] = mode;
}
/* fzgx:end fn_1_EB080 */

/* fzgx:begin fn_1_EB0B0 noprologue */
#include "types.h"
#include "game/pad.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/phys.h"

extern void lbl_8006DCA4(void *base, void *arg);
extern void fn_1_A71AC(void);
extern void fn_8006F828(void *base, f32 *out);
extern void fn_1_E4A38(void *base, s32 x, s32 y, void *arg);
extern void fn_80008BEC(void *dst, void *value, u32 size);
extern void fn_80008BA8(void *dst, void *value, u32 size);
extern f32 lbl_1_rodata_67A8;
extern u32 lbl_1_rodata_6A8C[3];
extern u32 strstr(const u8* left, const char* right);
extern u32 strlen(const char* string);
extern void fn_1_8CED0(void* object, s32 value0, s32 value1);
extern void fn_1_8D0A4(void* object);
extern void fn_800734A8(u32, u32, u32, u32);
extern void fn_80072EDC(u32, s32);
extern void fn_800745A4(u32, s32, s32, u32, s32, s32);
extern void fn_80073778(void *, u32);
extern void fn_80015C1C(void *, f32, f32, f32, f32, f32, f32, f32, f32, f32);
extern void lbl_8006DFFC(void *, void *, void *);
extern void GXLoadTexMtxImm(void *, u32, s32);
extern f32 lbl_1_rodata_6780[236];
extern f32 fn_1_A6FE8(void);
extern void fn_1_E8938(void);
extern void fn_1_8D1C8(void *object, void (*callback)(void), int arg);
extern u32 fn_1_3F8C0(void);
extern u32 fn_80008E84(u32 value);
extern u32 lbl_1_bss_7C94C[67];
extern void fn_1_EE530(void);
extern u8 lbl_1_bss_7ECB4[72];
extern void fn_1_BC29C(u8 *);
extern void fn_1_B9C0C(void);
extern void fn_1_1596DC(s32);
extern void fn_1_484CC(s32);

extern void fn_80008BEC(void *dst, void *value, u32 size);
extern void fn_80008BA8(void *dst, void *value, u32 size);

extern f32 lbl_1_rodata_67A8;
extern u32 lbl_1_rodata_6A8C[3];
extern void fn_80008BA8(void *dst, void *value, u32 size);
extern void fn_1_12EF80(s16 arg, s16 *out_group, s16 *out_entry);
extern void fn_1_9C724(void);
extern void fn_1_DD890(void *);
extern void fn_1_9CC40(void);

extern u32 lbl_1_bss_7B188;
extern u8 lbl_1_bss_7C85C__fzgx_offset_72;

int fn_1_EB0B0(void) {
    return (lbl_1_bss_7B188 != 0) ? lbl_1_bss_7C85C__fzgx_offset_72 : 0;
}
/* fzgx:end fn_1_EB0B0 */

/* fzgx:begin fn_1_EB0D8 noprologue */
#include "types.h"
#include "types.h"
#include "types.h"
#include "types.h"

/* begin rel/main_rel/globals.h (deltawave784/fzgx, CC0) */
#ifndef REL_MAIN_REL_GLOBALS_H
#define REL_MAIN_REL_GLOBALS_H


// Generated by `fzgx headers --module main_rel`: layouts recovered from every access in the
// module's disassembly (matched or not). Field names are offsets until the librarian names them;
// offsets and widths are facts, names are not. Regenerate rather than hand-edit padding.

// lbl_1_bss_960: .bss size 0x2, referenced by 110 functions, shape {'object': 231}
extern s16 lbl_1_bss_960;  // typedefs.json decl override

// lbl_1_data_2A7E0: .data size 0xF8, referenced by 99 functions, shape {'object': 160}
// object reached through lbl_1_data_2A7E0.unk_3C
typedef struct {
    u32 unk_0;  // 29 loads, 17 stores
    u32 unk_4;  // 6 loads, 12 stores
    u32 unk_8;  // 6 loads, 10 stores
    u32 unk_C;  // 3 loads, 11 stores
    u32 unk_10;  // 10 loads, 9 stores
    u32 unk_14;  // 0 loads, 3 stores
    u32 unk_18;  // 0 loads, 3 stores
    u32 unk_1C;  // 0 loads, 3 stores
    u32 unk_20;  // 0 loads, 4 stores
    u32 unk_24;  // 0 loads, 4 stores
    u32 unk_28;  // 0 loads, 5 stores
    u32 unk_2C;  // 2 loads, 5 stores
    u32 unk_30;  // 2 loads, 6 stores
    u32 unk_34;  // 2 loads, 6 stores
    u8 unk_38;  // 2 loads, 6 stores
    u8 unk_39;  // 0 loads, 1 stores
    u8 unk_3A;  // 0 loads, 1 stores
    u8 unk_3B;  // 0 loads, 1 stores
    u32 unk_3C;  // 0 loads, 4 stores
    u32 unk_40;  // 0 loads, 2 stores
    u32 unk_44;  // 0 loads, 2 stores
    u32 unk_48;  // 0 loads, 2 stores
    u32 unk_4C;  // 0 loads, 3 stores
    u32 unk_50;  // 0 loads, 3 stores
    u32 unk_54;  // 0 loads, 3 stores
    u16 unk_58;  // 0 loads, 3 stores
    u16 unk_5A;  // 0 loads, 1 stores
    u8 unk_5C;  // 4 loads, 3 stores
    u8 unk_5D;  // 13 loads, 6 stores
    u8 unk_5E;  // 4 loads, 2 stores
    u8 pad_5F[0x1];
    u32 unk_60;  // 1 loads, 1 stores
    u8 pad_64[0x10];
    u32 unk_74;  // 2 loads, 5 stores
    u8 pad_78[0xC];
    u32 unk_84;  // 22 loads, 5 stores
    u32 unk_88;  // 0 loads, 4 stores
    u8 pad_8C[0x4];
    u32 unk_90;  // 10 loads, 10 stores
    u8 pad_94[0x18];
    u32 unk_AC;  // 0 loads, 1 stores
    u32 unk_B0;  // 0 loads, 1 stores
    u32 unk_B4;  // 0 loads, 1 stores
    u32 unk_B8;  // 0 loads, 1 stores
    u32 unk_BC;  // 0 loads, 1 stores
    u32 unk_C0;  // 0 loads, 1 stores
    u32 unk_C4;  // 1 loads, 2 stores
    u32 unk_C8;  // 0 loads, 1 stores
    u32 unk_CC;  // 0 loads, 1 stores
    u32 unk_D0;  // 0 loads, 1 stores
    u32 unk_D4;  // 0 loads, 1 stores
    u32 unk_D8;  // 0 loads, 1 stores
    u32 unk_DC;  // 0 loads, 1 stores
    u32 unk_E0;  // 0 loads, 1 stores
    u32 unk_E4;  // 0 loads, 1 stores
    u32 unk_E8;  // 0 loads, 1 stores
    u32 unk_EC;  // 0 loads, 1 stores
    u32 unk_F0;  // 0 loads, 1 stores
    u32 unk_F4;  // 0 loads, 1 stores
    u32 unk_F8;  // 0 loads, 1 stores
    u8 pad_FC[0x8];
    u32 unk_104;  // 0 loads, 1 stores
    u8 pad_108[0xC];
    u32 unk_114;  // 0 loads, 1 stores
    u32 unk_118;  // 0 loads, 1 stores
    u32 unk_11C;  // 0 loads, 1 stores
    u32 unk_120;  // 0 loads, 1 stores
    u32 unk_124;  // 0 loads, 1 stores
    u8 pad_128[0x24];
    u32 unk_14C;  // 0 loads, 1 stores
    u32 unk_150;  // 0 loads, 1 stores
    u32 unk_154;  // 0 loads, 1 stores
    u32 unk_158;  // 0 loads, 1 stores
    u32 unk_15C;  // 0 loads, 1 stores
    u32 unk_160;  // 0 loads, 1 stores
    u32 unk_164;  // 0 loads, 1 stores
    u32 unk_168;  // 0 loads, 1 stores
    u32 unk_16C;  // 3 loads, 2 stores
    u32 unk_170;  // 4 loads, 3 stores
    u32 unk_174;  // 0 loads, 1 stores
    u32 unk_178;  // 0 loads, 1 stores
    u32 unk_17C;  // 0 loads, 1 stores
    u32 unk_180;  // 0 loads, 1 stores
    u32 unk_184;  // 0 loads, 1 stores
    u32 unk_188;  // 0 loads, 1 stores
    u32 unk_18C;  // 0 loads, 1 stores
    u32 unk_190;  // 0 loads, 1 stores
    u32 unk_194;  // 0 loads, 1 stores
    u32 unk_198;  // 0 loads, 1 stores
    u8 pad_19C[0x50];
    u32 unk_1EC;  // 0 loads, 1 stores
    u32 unk_1F0;  // 0 loads, 1 stores
    u32 unk_1F4;  // 0 loads, 1 stores
    u32 unk_1F8;  // 0 loads, 1 stores
    u32 unk_1FC;  // 0 loads, 1 stores
    u32 unk_200;  // 0 loads, 1 stores
    u32 unk_204;  // 0 loads, 2 stores
    u32 unk_208;  // 0 loads, 1 stores
    u32 unk_20C;  // 0 loads, 1 stores
    u32 unk_210;  // 0 loads, 1 stores
    u32 unk_214;  // 0 loads, 1 stores
    u32 unk_218;  // 0 loads, 1 stores
    u32 unk_21C;  // 0 loads, 1 stores
    u32 unk_220;  // 0 loads, 1 stores
    u32 unk_224;  // 0 loads, 1 stores
    u32 unk_228;  // 0 loads, 1 stores
    u32 unk_22C;  // 0 loads, 1 stores
    u32 unk_230;  // 0 loads, 1 stores
    u32 unk_234;  // 0 loads, 1 stores
    u32 unk_238;  // 0 loads, 1 stores
    u8 pad_23C[0xC8];
    f32 unk_304;  // 1 loads, 1 stores
    u8 pad_308[0xFC];
    f32 unk_404;  // 0 loads, 1 stores
    u8 pad_408[0x1C];
    u32 unk_424;  // 0 loads, 1 stores
    u32 unk_428;  // 0 loads, 1 stores
    u32 unk_42C;  // 0 loads, 1 stores
    f32 unk_430;  // 0 loads, 1 stores
    u8 pad_434[0x28C];
    f32 unk_6C0;  // 1 loads, 1 stores
    u8 pad_6C4[0x8];
    u32 unk_6CC;  // 2 loads, 1 stores
    u32 unk_6D0;  // 0 loads, 1 stores
    u32 unk_6D4;  // 5 loads, 2 stores
    u32 unk_6D8;  // 0 loads, 1 stores
    u8 pad_6DC[0x4];
    u32 unk_6E0;  // 2 loads, 2 stores
    u8 pad_6E4[0x2BC];
    u32 unk_9A0;  // 1 loads, 2 stores
    u32 unk_9A4;  // 1 loads, 1 stores
    u32 unk_9A8;  // 1 loads, 1 stores
    u32 unk_9AC;  // 1 loads, 1 stores
    u32 unk_9B0;  // 1 loads, 1 stores
    u32 unk_9B4;  // 1 loads, 1 stores
    u32 unk_9B8;  // 1 loads, 1 stores
    u32 unk_9BC;  // 1 loads, 1 stores
    u8 pad_9C0[0x130];
    f32 unk_AF0;  // 0 loads, 1 stores
    u8 pad_AF4[0xE0];
    u32 unk_BD4;  // 2 loads, 1 stores
    u32 unk_BD8;  // 0 loads, 1 stores
    u8 pad_BDC[0x528];
    u32 unk_1104;  // 0 loads, 1 stores
    u32 unk_1108;  // 1 loads, 0 stores
    u8 pad_110C[0x4];
    u32 unk_1110;  // 0 loads, 1 stores
    u8 pad_1114[0x470];
    u32 unk_1584;  // 1 loads, 1 stores
    u32 unk_1588;  // 0 loads, 1 stores
    u8 pad_158C[0x320];
    u32 unk_18AC;  // 0 loads, 1 stores
    u8 pad_18B0[0x3A8];
    u32 unk_1C58;  // 7 loads, 2 stores
    u32 unk_1C5C;  // 7 loads, 2 stores
    u8 pad_1C60[0x5FC];
    u32 unk_225C;  // 0 loads, 1 stores
    u32 unk_2260;  // 0 loads, 1 stores
    u8 pad_2264[0x4C0];
    u32 unk_2724;  // 3 loads, 2 stores
} Obj_1_data_2A7E0_At3C;
typedef struct {
    s16 unk_0;  // 10 loads, 0 stores
    u8 unk_2;  // 0 loads, 1 stores
    u8 pad_3[0x11];
    u32 unk_14;  // 0 loads, 1 stores
    u8 pad_18[0x4];
    f32 unk_1C;  // 6 loads, 0 stores
    u8 pad_20[0xC];
    u32 unk_2C;  // 0 loads, 3 stores
    u8 pad_30[0x4];
    u32 unk_34;  // 0 loads, 1 stores
    u32 unk_38;  // 1 loads, 0 stores
    Obj_1_data_2A7E0_At3C *unk_3C;  // 75 loads, 0 stores
    u8 pad_40[0x8];
    u32 unk_48;  // 2 loads, 1 stores
    u32 unk_4C;  // 2 loads, 1 stores
    u32 unk_50;  // 3 loads, 1 stores
    u32 unk_54;  // 0 loads, 2 stores
    u32 unk_58;  // 0 loads, 1 stores
    u32 unk_5C;  // 3 loads, 1 stores
    u32 unk_60;  // 5 loads, 1 stores
    u32 unk_64;  // 0 loads, 1 stores
    u32 unk_68;  // 2 loads, 1 stores
    u32 unk_6C;  // 2 loads, 1 stores
    u8 unk_70;  // 3 loads, 2 stores
    u8 pad_71[0x3];
    u32 unk_74;  // 2 loads, 2 stores
    u32 unk_78;  // 3 loads, 0 stores
    u32 unk_7C;  // 5 loads, 1 stores
    u32 unk_80;  // 3 loads, 1 stores
    u8 pad_84[0x4];
    u32 unk_88;  // 3 loads, 0 stores
    u32 unk_8C;  // 1 loads, 0 stores
    u8 pad_90[0xC];
    f32 unk_9C;  // 2 loads, 1 stores
    u16 unk_A0;  // 2 loads, 0 stores
    u8 pad_A2[0x56];
} Obj_1_data_2A7E0;
extern Obj_1_data_2A7E0 lbl_1_data_2A7E0;

// lbl_1_bss_3C30: .bss size 0x14BC, referenced by 95 functions, shape {'object': 411}
typedef struct {
    u32 unk_0;  // 35 loads, 5 stores
    u8 unk_4;  // 3 loads, 0 stores
    u8 unk_5;  // 34 loads, 2 stores
    u8 unk_6;  // 12 loads, 0 stores
    u8 unk_7;  // 1 loads, 0 stores
    u8 unk_8;  // 47 loads, 0 stores
    u8 unk_9;  // 55 loads, 0 stores
    u8 pad_A[0x3];
    u8 unk_D;  // 1 loads, 0 stores
    u8 unk_E;  // 4 loads, 0 stores
    u8 unk_F;  // 1 loads, 0 stores
    u8 pad_10[0x1C];
    u32 unk_2C;  // 1 loads, 0 stores
    u8 pad_30[0x74];
    u16 unk_A4;  // 2 loads, 0 stores
    u8 unk_A6;  // 3 loads, 0 stores
    u8 unk_A7;  // 39 loads, 0 stores
    u8 pad_A8[0x2C];
    u32 unk_D4;  // 2 loads, 0 stores
    u16 unk_D8;  // 5 loads, 6 stores
    u16 unk_DA;  // 1 loads, 2 stores
    u8 unk_DC;  // 7 loads, 3 stores
    u8 unk_DD;  // 2 loads, 3 stores
    u8 unk_DE;  // 1 loads, 0 stores
    u8 unk_DF;  // 1 loads, 0 stores
    u8 unk_E0;  // 1 loads, 0 stores
    u8 unk_E1;  // 1 loads, 0 stores
    u8 unk_E2;  // 1 loads, 2 stores
    u8 pad_E3[0x4];
    u8 unk_E7;  // 0 loads, 2 stores
    u8 pad_E8[0x4];
    u16 unk_EC;  // 1 loads, 2 stores
    u8 pad_EE[0xA];
    u32 unk_F8;  // 2 loads, 1 stores
    u8 pad_FC[0x10];
    u32 unk_10C;  // 1 loads, 1 stores
    u8 pad_110[0x10];
    u16 unk_120;  // 3 loads, 3 stores
    u16 unk_122;  // 1 loads, 0 stores
    u16 unk_124;  // 1 loads, 0 stores
    u16 unk_126;  // 1 loads, 0 stores
    u16 unk_128;  // 1 loads, 0 stores
    u8 pad_12A[0x2];
    u32 unk_12C;  // 0 loads, 1 stores
    u8 pad_130[0x1C];
    u32 unk_14C;  // 2 loads, 3 stores
    u8 pad_150[0x4];
    u8 unk_154;  // 4 loads, 0 stores
    u8 unk_155;  // 2 loads, 0 stores
    u8 unk_156;  // 3 loads, 0 stores
    u8 unk_157;  // 1 loads, 3 stores
    u8 pad_158[0x1A];
    u16 unk_172;  // 1 loads, 2 stores
    u8 pad_174[0x4];
    u16 unk_178;  // 0 loads, 1 stores
    u8 pad_17A[0x1];
    u8 unk_17B;  // 7 loads, 0 stores
    u8 unk_17C;  // 0 loads, 1 stores
    u8 pad_17D[0x7A];
    u8 unk_1F7;  // 0 loads, 1 stores
    u8 pad_1F8[0x20];
    u16 unk_218;  // 0 loads, 1 stores
    u8 pad_21A[0x2];
    u8 unk_21C;  // 0 loads, 1 stores
    u8 pad_21D[0x7A];
    u8 unk_297;  // 0 loads, 1 stores
    u8 pad_298[0x20];
    u16 unk_2B8;  // 0 loads, 1 stores
    u8 pad_2BA[0x2];
    u8 unk_2BC;  // 0 loads, 1 stores
    u8 pad_2BD[0x7A];
    u8 unk_337;  // 0 loads, 1 stores
    u8 pad_338[0x20];
    u16 unk_358;  // 0 loads, 1 stores
    u8 pad_35A[0x2];
    u8 unk_35C;  // 0 loads, 1 stores
    u8 pad_35D[0x7A];
    u8 unk_3D7;  // 0 loads, 1 stores
    u8 pad_3D8[0x20];
    u16 unk_3F8;  // 0 loads, 1 stores
    u8 pad_3FA[0x2];
    u8 unk_3FC;  // 0 loads, 1 stores
    u8 pad_3FD[0x7A];
    u8 unk_477;  // 0 loads, 1 stores
    u8 pad_478[0xF1C];
    u8 unk_1394;  // 1 loads, 0 stores
    u8 pad_1395[0x1F];
    u32 unk_13B4;  // 2 loads, 1 stores
    u8 pad_13B8[0x1C];
    u32 unk_13D4;  // 1 loads, 1 stores
    u8 pad_13D8[0x1C];
    u8 unk_13F4;  // 4 loads, 1 stores
    u8 unk_13F5;  // 3 loads, 1 stores
    u8 unk_13F6;  // 2 loads, 0 stores
    u8 pad_13F7[0x1];
    u16 unk_13F8;  // 0 loads, 1 stores
    u16 unk_13FA;  // 0 loads, 1 stores
    u16 unk_13FC;  // 0 loads, 1 stores
    u16 unk_13FE;  // 0 loads, 1 stores
    u16 unk_1400;  // 0 loads, 1 stores
    u8 unk_1402;  // 0 loads, 1 stores
    u8 pad_1403[0x2];
    u8 unk_1405;  // 2 loads, 0 stores
    u8 pad_1406[0x5E];
    u32 unk_1464;  // 5 loads, 1 stores
    u8 pad_1468[0x4];
    u8 unk_146C;  // 1 loads, 1 stores
    u8 unk_146D;  // 1 loads, 1 stores
    u16 unk_146E;  // 1 loads, 1 stores
    u8 unk_1470;  // 1 loads, 1 stores
    u8 pad_1471[0x3];
    u32 unk_1474;  // 3 loads, 1 stores
    u16 unk_1478;  // 2 loads, 1 stores
    u16 unk_147A;  // 0 loads, 1 stores
    u16 unk_147C;  // 0 loads, 1 stores
    u16 unk_147E;  // 0 loads, 1 stores
    u32 unk_1480;  // 3 loads, 1 stores
    u32 unk_1484;  // 0 loads, 1 stores
    u32 unk_1488;  // 0 loads, 1 stores
    u32 unk_148C;  // 0 loads, 1 stores
    u32 unk_1490;  // 0 loads, 1 stores
    u32 unk_1494;  // 0 loads, 1 stores
    u32 unk_1498;  // 0 loads, 1 stores
    u32 unk_149C;  // 0 loads, 1 stores
    u32 unk_14A0;  // 0 loads, 1 stores
    u32 unk_14A4;  // 0 loads, 1 stores
    u32 unk_14A8;  // 1 loads, 1 stores
    u8 pad_14AC[0x10];
} Obj_1_bss_3C30;
extern Obj_1_bss_3C30 lbl_1_bss_3C30;

// lbl_1_bss_8B3A0: .bss size 0x14C, referenced by 87 functions, shape {'object': 253}
// object reached through lbl_1_bss_8B3A0.unk_A4
typedef struct {
    u8 pad_0[0x19];
    u8 unk_19;  // 1 loads, 0 stores
} Obj_1_bss_8B3A0_AtA4;
typedef struct {
    s16 unk_0;  // 12 loads, 2 stores
    u8 pad_2[0x2];
    s16 unk_4;  // 13 loads, 0 stores
    u8 pad_6[0x2];
    s16 unk_8;  // 7 loads, 2 stores
    u8 pad_A[0x4];
    s16 unk_E;  // 24 loads, 0 stores
    u8 pad_10[0x4];
    u8 unk_14;  // 7 loads, 2 stores
    u8 pad_15[0x19];
    s16 unk_2E;  // 1 loads, 0 stores
    u8 pad_30[0x5C];
    s16 unk_8C;  // 2 loads, 0 stores
    u8 pad_8E[0x2];
    s16 unk_90;  // 15 loads, 0 stores
    s16 unk_92;  // 1 loads, 0 stores
    u32 unk_94;  // 60 loads, 3 stores
    u8 pad_98[0x6];
    u8 unk_9E;  // 7 loads, 0 stores
    u8 unk_9F;  // 8 loads, 3 stores
    u8 pad_A0[0x4];
    Obj_1_bss_8B3A0_AtA4 *unk_A4;  // 4 loads, 0 stores
    u8 pad_A8[0x8];
    s16 unk_B0;  // 1 loads, 1 stores
    s16 unk_B2;  // 1 loads, 1 stores
    u8 pad_B4[0xC];
    s16 unk_C0;  // 2 loads, 4 stores
    s16 unk_C2;  // 2 loads, 4 stores
    u8 pad_C4[0xC];
    s16 unk_D0;  // 1 loads, 2 stores
    s16 unk_D2;  // 1 loads, 2 stores
    u8 pad_D4[0xC];
    u32 unk_E0;  // 0 loads, 2 stores
    u32 unk_E4;  // 0 loads, 1 stores
    u32 unk_E8;  // 0 loads, 1 stores
    u32 unk_EC;  // 0 loads, 1 stores
    u32 unk_F0;  // 2 loads, 2 stores
    u32 unk_F4;  // 0 loads, 1 stores
    u32 unk_F8;  // 0 loads, 1 stores
    u32 unk_FC;  // 0 loads, 1 stores
    u32 unk_100;  // 2 loads, 2 stores
    u32 unk_104;  // 0 loads, 1 stores
    u32 unk_108;  // 0 loads, 1 stores
    u32 unk_10C;  // 0 loads, 1 stores
    u32 unk_110;  // 2 loads, 2 stores
    u32 unk_114;  // 0 loads, 1 stores
    u32 unk_118;  // 0 loads, 1 stores
    u32 unk_11C;  // 0 loads, 1 stores
    u32 unk_120;  // 0 loads, 2 stores
    u32 unk_124;  // 1 loads, 2 stores
    u8 unk_128;  // 0 loads, 1 stores
    u8 unk_129;  // 1 loads, 2 stores
    u8 pad_12A[0x2];
    s16 unk_12C;  // 4 loads, 0 stores
    s16 unk_12E;  // 1 loads, 0 stores
    s16 unk_130;  // 1 loads, 0 stores
    s16 unk_132;  // 1 loads, 0 stores
    s16 unk_134;  // 1 loads, 0 stores
    s16 unk_136;  // 1 loads, 0 stores
    s16 unk_138;  // 1 loads, 0 stores
    s16 unk_13A;  // 1 loads, 0 stores
    s16 unk_13C;  // 1 loads, 0 stores
    u8 pad_13E[0x2];
    u32 unk_140;  // 3 loads, 0 stores
    u8 pad_144[0x2];
    s16 unk_146;  // 4 loads, 0 stores
    s16 unk_148;  // 2 loads, 0 stores
    u8 pad_14A[0x2];
} Obj_1_bss_8B3A0;
extern Obj_1_bss_8B3A0 lbl_1_bss_8B3A0;

// lbl_1_bss_3BE0: .bss size 0x4, referenced by 77 functions, shape {'object': 259, 'pointer': 61}
typedef struct {
    u32 unk_0;  // 7 loads, 0 stores
    f32 unk_4;  // 1 loads, 0 stores
    u32 unk_8;  // 28 loads, 0 stores
    u32 unk_C;  // 40 loads, 0 stores
    u8 pad_10[0x4];
    u32 unk_14;  // 2 loads, 1 stores
    u32 unk_18;  // 9 loads, 0 stores
    u32 unk_1C;  // 11 loads, 1 stores
    u8 pad_20[0x4];
    u32 unk_24;  // 2 loads, 1 stores
    u8 pad_28[0x4];
    u32 unk_2C;  // 1 loads, 1 stores
    u8 pad_30[0xC];
    u32 unk_3C;  // 1 loads, 1 stores
    u8 pad_40[0x4];
    u32 unk_44;  // 1 loads, 1 stores
    u32 unk_48;  // 22 loads, 0 stores
    u32 unk_4C;  // 1 loads, 0 stores
    u32 unk_50;  // 1 loads, 0 stores
    u32 unk_54;  // 40 loads, 1 stores
    u8 pad_58[0x4];
    u32 unk_5C;  // 1 loads, 0 stores
    u32 unk_60;  // 1 loads, 1 stores
    u32 unk_64;  // 3 loads, 0 stores
    u32 unk_68;  // 6 loads, 1 stores
    u32 unk_6C;  // 1 loads, 0 stores
    u32 unk_70;  // 2 loads, 1 stores
    u32 unk_74;  // 1 loads, 0 stores
    u32 unk_78;  // 1 loads, 1 stores
    u8 pad_7C[0x1];
    u8 unk_7D;  // 11 loads, 0 stores
    u8 pad_7E[0x2];
    u32 unk_80;  // 5 loads, 1 stores
    u32 unk_84;  // 2 loads, 1 stores
    u32 unk_88;  // 1 loads, 0 stores
    u32 unk_8C;  // 1 loads, 1 stores
    u32 unk_90;  // 10 loads, 1 stores
    u32 unk_94;  // 1 loads, 0 stores
    u32 unk_98;  // 2 loads, 1 stores
    u32 unk_9C;  // 1 loads, 0 stores
    u32 unk_A0;  // 2 loads, 1 stores
    u32 unk_A4;  // 7 loads, 0 stores
    u32 unk_A8;  // 7 loads, 1 stores
    u32 unk_AC;  // 1 loads, 0 stores
    u32 unk_B0;  // 2 loads, 1 stores
    u32 unk_B4;  // 6 loads, 0 stores
    u32 unk_B8;  // 4 loads, 1 stores
    u32 unk_BC;  // 5 loads, 1 stores
    f32 unk_C0;  // 1 loads, 0 stores
    f32 unk_C4;  // 1 loads, 0 stores
    f32 unk_C8;  // 1 loads, 0 stores
    f32 unk_CC;  // 1 loads, 0 stores
    u32 unk_D0;  // 3 loads, 0 stores
    u32 unk_D4;  // 2 loads, 0 stores
} Obj_1_bss_3BE0_Target;
extern Obj_1_bss_3BE0_Target *lbl_1_bss_3BE0;

// lbl_1_bss_9F8: .bss size 0x50, referenced by 67 functions, shape {'object': 304}
typedef struct {
    u16 unk_0;  // 25 loads, 0 stores
    u16 unk_2;  // 35 loads, 0 stores
    u8 pad_4[0x4];
    u16 unk_8;  // 108 loads, 0 stores
    u16 unk_A;  // 22 loads, 0 stores
    u8 pad_C[0x4];
    u16 unk_10;  // 56 loads, 0 stores
    u16 unk_12;  // 53 loads, 0 stores
    u8 pad_14[0x3C];
} Obj_1_bss_9F8;
extern Obj_1_bss_9F8 lbl_1_bss_9F8;

// lbl_1_bss_7F0C0: .bss size 0x5360, referenced by 66 functions, shape {'object': 191}
typedef struct {
    u32 unk_0;  // 4 loads, 1 stores
    u32 unk_4;  // 4 loads, 1 stores
    u32 unk_8;  // 2 loads, 1 stores
    u32 unk_C;  // 2 loads, 1 stores
    u32 unk_10;  // 2 loads, 1 stores
    u32 unk_14;  // 2 loads, 1 stores
    u32 unk_18;  // 3 loads, 1 stores
    u32 unk_1C;  // 3 loads, 1 stores
    u32 unk_20;  // 3 loads, 1 stores
    u32 unk_24;  // 3 loads, 1 stores
    u32 unk_28;  // 3 loads, 1 stores
    u32 unk_2C;  // 3 loads, 1 stores
    u8 pad_30[0x18];
    u32 unk_48;  // 3 loads, 3 stores
    u32 unk_4C;  // 3 loads, 3 stores
    u32 unk_50;  // 3 loads, 3 stores
    u32 unk_54;  // 3 loads, 3 stores
    u32 unk_58;  // 3 loads, 3 stores
    u32 unk_5C;  // 3 loads, 3 stores
    u8 pad_60[0x4];
    u16 unk_64;  // 2 loads, 2 stores
    u16 unk_66;  // 2 loads, 2 stores
    u16 unk_68;  // 2 loads, 2 stores
    u16 unk_6A;  // 3 loads, 3 stores
    u8 pad_6C[0x8C];
    u32 unk_F8;  // 4 loads, 2 stores
    u32 unk_FC;  // 2 loads, 0 stores
    u32 unk_100;  // 12 loads, 12 stores
    u32 unk_104;  // 5 loads, 2 stores
    u32 unk_108;  // 2 loads, 0 stores
    u32 unk_10C;  // 2 loads, 0 stores
    u32 unk_110;  // 12 loads, 9 stores
    u32 unk_114;  // 6 loads, 3 stores
    u8 pad_118[0x120];
    u32 unk_238;  // 2 loads, 0 stores
    u32 unk_23C;  // 2 loads, 0 stores
    u32 unk_240;  // 2 loads, 0 stores
    u32 unk_244;  // 2 loads, 0 stores
    u32 unk_248;  // 2 loads, 0 stores
    u32 unk_24C;  // 2 loads, 0 stores
    u32 unk_250;  // 2 loads, 0 stores
    u32 unk_254;  // 2 loads, 0 stores
    u16 unk_258;  // 2 loads, 0 stores
    u8 pad_25A[0x5106];
} Obj_1_bss_7F0C0;
extern Obj_1_bss_7F0C0 lbl_1_bss_7F0C0;

// lbl_1_bss_6D838: .bss size 0x4, referenced by 66 functions, shape {'object': 72, 'pointer': 33}
typedef struct {
    u32 unk_0;  // 1 loads, 0 stores
    s16 unk_4;  // 2 loads, 0 stores
    s16 unk_6;  // 1 loads, 0 stores
    u8 pad_8[0x2C];
    f32 unk_34;  // 1 loads, 0 stores
    f32 unk_38;  // 1 loads, 0 stores
    u8 pad_3C[0x40];
    u32 unk_7C;  // 1 loads, 0 stores
    u32 unk_80;  // 1 loads, 0 stores
    u32 unk_84;  // 1 loads, 0 stores
    u32 unk_88;  // 1 loads, 0 stores
    u32 unk_8C;  // 1 loads, 0 stores
    u32 unk_90;  // 1 loads, 0 stores
    u8 pad_94[0xE8];
    f32 unk_17C;  // 1 loads, 0 stores
    u8 pad_180[0x4];
    f32 unk_184;  // 1 loads, 0 stores
    s16 unk_188;  // 1 loads, 0 stores
    u8 pad_18A[0x32];
    u32 unk_1BC;  // 1 loads, 0 stores
    u32 unk_1C0;  // 1 loads, 0 stores
    u32 unk_1C4;  // 1 loads, 0 stores
    u8 pad_1C8[0x2C];
    f32 unk_1F4;  // 1 loads, 0 stores
    f32 unk_1F8;  // 1 loads, 0 stores
    f32 unk_1FC;  // 1 loads, 0 stores
    f32 unk_200;  // 1 loads, 0 stores
    f32 unk_204;  // 1 loads, 0 stores
    u8 pad_208[0xC];
    u16 unk_214;  // 1 loads, 0 stores
    u8 pad_216[0x2];
    u32 unk_218;  // 1 loads, 0 stores
    u8 pad_21C[0x8];
    f32 unk_224;  // 1 loads, 0 stores
    u8 pad_228[0x24C];
    u8 unk_474;  // 3 loads, 0 stores
    u8 unk_475;  // 1 loads, 0 stores
    u8 pad_476[0xE];
    u32 unk_484;  // 2 loads, 0 stores
    u8 pad_488[0x14];
    u32 unk_49C;  // 5 loads, 0 stores
    u32 unk_4A0;  // 1 loads, 0 stores
    u32 unk_4A4;  // 1 loads, 0 stores
    u32 unk_4A8;  // 1 loads, 0 stores
    u8 pad_4AC[0xE0];
    u32 unk_58C;  // 1 loads, 0 stores
    u8 pad_590[0x90];
} Obj_1_bss_6D838_Target;
extern Obj_1_bss_6D838_Target *lbl_1_bss_6D838;  // array of 0x620-byte records

// lbl_1_bss_3C00: .bss size 0x4, referenced by 58 functions, shape {'object': 2442}
// the stcoli/game .bss run from 0x3C00 as one view: retail addresses every object of the TU off this base (dtk sizes it 4; the objects at 3C04..38200 are separate symbols). Offsets from base-relative loads/stores in retail.
typedef struct {
    u8 unk_0;
    u8 pad_1[0x3];
    u32 unk_4;
    u32 unk_8;
    u32 unk_C;
    u8 unk_10;
    u8 pad_11[0x1];
    u8 unk_12;
    u8 pad_13[0x1];
    u32 unk_14;
    u32 unk_18;
    u32 unk_1C;
    u8 unk_20;
    u8 pad_21[0x3];
    u32 unk_24;
    u8 pad_28[0x2];
    s16 unk_2A;
    u8 pad_2C[0x4];
    u32 unk_30;
    u8 unk_34;
    u8 unk_35;
    u8 unk_36;
    u8 unk_37;
    u8 unk_38;
    u8 unk_39;
    u8 unk_3A;
    u8 unk_3B;
    u8 unk_3C;
    u8 unk_3D;
    u8 unk_3E;
    u8 pad_3F[0x1D];
    u32 unk_5C;
    u8 pad_60[0x70];
    u8 arr_D0[0x4];
    u16 unk_D4;
    u8 unk_D6;
    u8 unk_D7;
    u32 unk_D8;
    u32 unk_DC;
    u32 unk_E0;
    u32 unk_E4;
    u32 unk_E8;
    u32 unk_EC;
    u32 unk_F0;
    u32 unk_F4;
    u32 unk_F8;
    u32 unk_FC;
    u32 unk_100;
    u8 arr_104[0x8];
    u8 unk_10C;
    u8 pad_10D[0x73];
    u8 unk_180;
    u8 unk_181;
    u8 unk_182;
    u8 pad_183[0x1];
    u8 unk_184;
    u8 unk_185;
    u8 unk_186;
    u8 unk_187;
    u8 pad_188[0x125C];
    u32 unk_13E4;
    u32 unk_13E8;
    u32 unk_13EC;
    u8 pad_13F0[0x14];
    u32 unk_1404;
    u32 unk_1408;
    u32 unk_140C;
    u8 pad_1410[0x14];
    u8 unk_1424;
    u8 unk_1425;
    u8 unk_1426;
    u8 pad_1427[0x1];
    u16 unk_1428;
    u16 unk_142A;
    u16 unk_142C;
    u16 unk_142E;
    u16 unk_1430;
    u8 unk_1432;
    u8 unk_1433;
    u8 unk_1434;
    u8 unk_1435;
    u8 pad_1436[0x3E];
    u32 unk_1474;
    u32 unk_1478;
    u8 pad_147C[0x10];
    u16 unk_148C;
    u8 unk_148E;
    u8 unk_148F;
    u8 unk_1490;
    u8 unk_1491;
    u8 unk_1492;
    u8 unk_1493;
    u32 unk_1494;
    u8 unk_1498;
    u8 unk_1499;
    u8 unk_149A;
    u8 unk_149B;
    u8 unk_149C;
    u8 unk_149D;
    u16 unk_149E;
    u8 unk_14A0;
    u8 unk_14A1;
    u8 unk_14A2;
    u8 unk_14A3;
    u32 unk_14A4;
    u8 pad_14A8[0x18];
    u32 unk_14C0;
    u32 unk_14C4;
    u32 unk_14C8;
    u32 unk_14CC;
    u32 unk_14D0;
    u32 unk_14D4;
    u32 unk_14D8;
    u8 pad_14DC[0xC];
    u16 unk_14E8;
    u8 pad_14EA[0x2];
    u16 unk_14EC;
    u16 unk_14EE;
    u16 unk_14F0;
    u16 unk_14F2;
    u8 unk_14F4;
    u8 pad_14F5[0x3];
    u32 unk_14F8;
    u16 unk_14FC;
    u8 pad_14FE[0x2];
    u32 unk_1500;
    u8 unk_1504;
    u8 pad_1505[0x3];
    u8 unk_1508;
    u8 unk_1509;
    u8 pad_150A[0x1];
    u8 unk_150B;
    u32 unk_150C;
    u8 pad_1510[0x28];
    u16 unk_1538;
    u8 unk_153A;
    u8 unk_153B;
    u8 pad_153C[0xC];
    u16 unk_1548;
    u16 unk_154A;
    u8 pad_154C[0x8];
    f32 unk_1554;
    u8 unk_1558;
    u8 pad_1559[0xBF];
    u8 unk_1618;
    u8 unk_1619;
    u8 unk_161A;
    u8 unk_161B;
    u8 unk_161C;
    u8 unk_161D;
    u8 pad_161E[0x5];
    u8 unk_1623;
    u8 unk_1624;
    u8 pad_1625[0x3];
    u32 unk_1628;
    u32 unk_162C;
    char *unk_1630;
    u8 unk_1634;
    u8 pad_1635[0x3];
    u32 unk_1638;
    u8 unk_163C;
    u8 unk_163D;
    u8 unk_163E;
    u8 unk_163F;
    u8 unk_1640;
    u8 unk_1641;
    u8 unk_1642;
    u8 unk_1643;
    u8 unk_1644;
    u8 unk_1645;
    u8 arr_1646[0x16];
    u8 arr_165C[0xF0];
    u8 arr_174C[0xA0];
    u8 unk_17EC;
    u8 unk_17ED;
    u8 unk_17EE;
    u8 pad_17EF[0x5];
    u16 unk_17F4;
    u8 pad_17F6[0x2];
    u32 unk_17F8;
    u32 unk_17FC;
    u32 unk_1800;
    u32 unk_1804;
    u32 unk_1808;
    u32 unk_180C;
    u8 arr_1810[0x20770];
    u16 unk_21F80;
    u8 pad_21F82[0x2];
    u32 unk_21F84;
    u32 unk_21F88;
    u32 unk_21F8C;
    u32 unk_21F90;
    u32 unk_21F94;
    u16 unk_21F98;
    u8 pad_21F9A[0x2];
    u32 unk_21F9C;
    u32 unk_21FA0;
    u32 unk_21FA4;
    u8 unk_21FA8;
    u8 arr_21FA9[0x1F];
    u8 unk_21FC8;
    u8 unk_21FC9;
    u8 unk_21FCA;
    u8 unk_21FCB;
    u8 unk_21FCC;
    u8 unk_21FCD;
    u8 unk_21FCE;
    u8 unk_21FCF;
    u8 arr_21FD0[0x16];
    u16 unk_21FE6;
    u16 unk_21FE8;
    u8 unk_21FEA;
    u8 pad_21FEB[0x1];
    u32 unk_21FEC;
    u32 unk_21FF0;
    u32 unk_21FF4;
    f32 unk_21FF8;
    f32 unk_21FFC;
    u32 unk_22000;
    u32 unk_22004;
    u32 unk_22008;
    u32 unk_2200C;
    u32 unk_22010;
    u32 unk_22014;
    u32 unk_22018;
    u32 unk_2201C;
    u32 unk_22020;
    u32 unk_22024;
    u32 unk_22028;
    u32 unk_2202C;
    f32 unk_22030;
    f32 unk_22034;
    u32 unk_22038;
    u32 unk_2203C;
    u32 unk_22040;
    u32 unk_22044;
    u16 unk_22048;
    u8 arr_2204A[0x3A];
    u8 arr_22084[0x20];
    u32 unk_220A4;
    u32 unk_220A8;
    u32 unk_220AC;
    u32 unk_220B0;
    u32 unk_220B4;
    u32 unk_220B8;
    u32 unk_220BC;
    u32 unk_220C0;
    u32 unk_220C4;
    u32 unk_220C8;
    u32 unk_220CC;
    u32 unk_220D0;
    u8 arr_220D4[0x163];
    u8 unk_22237;
    u8 pad_22238[0x1C];
    u32 unk_22254;
    u32 unk_22258;
    u32 unk_2225C;
    u32 unk_22260;
    u32 unk_22264;
    u32 unk_22268;
    u32 unk_2226C;
    u32 unk_22270;
    u32 unk_22274;
    u32 unk_22278;
    u32 unk_2227C;
    u32 unk_22280;
    u32 unk_22284;
    u32 unk_22288;
    u32 unk_2228C;
    u8 unk_22290;
    u8 pad_22291[0x3];
    u32 unk_22294;
    u8 unk_22298;
    u8 arr_22299[0x3];
    u16 unk_2229C;
    u8 pad_2229E[0x2];
    u32 unk_222A0;
    u8 unk_222A4;
    u8 pad_222A5[0x3];
    u32 unk_222A8;
    u8 pad_222AC[0x10];
    u8 arr_222BC[0x3A0];
    u8 unk_2265C;
    u8 unk_2265D;
    u8 unk_2265E;
    u8 unk_2265F;
    u8 unk_22660;
    u8 unk_22661;
    u8 arr_22662[0x1A];
    u32 unk_2267C;
    u32 unk_22680;
    u32 unk_22684;
    u32 unk_22688;
    u32 unk_2268C;
    u32 unk_22690;
    u8 arr_22694[0x60];
    u8 unk_226F4;
    u8 pad_226F5[0x3];
    u32 unk_226F8;
    u8 arr_226FC[0x4];
    u16 unk_22700;
    u8 pad_22702[0x2];
    f32 unk_22704;
    f32 unk_22708;
    f32 unk_2270C;
    f32 unk_22710;
    u8 arr_22714[0x7F0];
    u8 arr_22F04[0x4];
    u32 unk_22F08;
    u32 unk_22F0C;
    u32 unk_22F10;
    u32 unk_22F14;
    u8 unk_22F18;
    u8 unk_22F19;
    u8 unk_22F1A;
    u8 unk_22F1B;
    u8 unk_22F1C;
    u8 unk_22F1D;
    u8 unk_22F1E;
    u8 pad_22F1F[0x1];
    u8 unk_22F20;
    u8 unk_22F21;
    u8 unk_22F22;
    u8 unk_22F23;
    u8 unk_22F24;
    u8 unk_22F25;
    u8 unk_22F26;
    u8 unk_22F27;
    u8 arr_22F28[0x18];
    f32 unk_22F40;
    f32 unk_22F44;
    u32 unk_22F48;
    u32 unk_22F4C;
    u32 unk_22F50;
    u8 unk_22F54;
    u8 pad_22F55[0x3];
    u32 unk_22F58;
    u8 arr_22F5C[0x1E];
    u16 unk_22F7A;
    u8 unk_22F7C;
    u8 pad_22F7D[0x3];
    u8 arr_22F80[0x96];
    u8 unk_23016;
    u8 pad_23017[0x1];
    u32 unk_23018;
    u32 unk_2301C;
    u32 unk_23020;
    u8 unk_23024;
    u8 pad_23025[0x3];
    u32 unk_23028;
    u32 unk_2302C;
    u32 unk_23030;
    u32 unk_23034;
    u32 unk_23038;
    u32 unk_2303C;
    u32 unk_23040;
    u32 unk_23044;
    f32 unk_23048;
    f32 unk_2304C;
    f32 unk_23050;
    f32 unk_23054;
    u8 unk_23058;
    u8 pad_23059[0x3];
    u32 unk_2305C;
    u32 unk_23060;
    u32 unk_23064;
    u16 unk_23068;
    u8 unk_2306A;
    u8 pad_2306B[0x1];
    u8 arr_2306C[0x4];
    u8 arr_23070[0x4];
    u32 unk_23074;
    u32 unk_23078;
    u32 unk_2307C;
    u32 unk_23080;
    u16 unk_23084;
    u16 unk_23086;
    u32 unk_23088;
    u32 unk_2308C;
    u32 unk_23090;
    u32 unk_23094;
    u32 unk_23098;
    u32 unk_2309C;
    u32 unk_230A0;
    u32 unk_230A4;
    u8 pad_230A8[0x28];
    u32 unk_230D0;
    u8 pad_230D4[0x4];
    u8 arr_230D8[0x70];
    u8 arr_23148[0x1380];
    u8 arr_244C8[0x2718];
    u8 arr_26BE0[0x324];
    u32 unk_26F04;
    u8 unk_26F08;
    u8 pad_26F09[0x43B];
    u32 unk_27344;
    u8 unk_27348;
    u8 pad_27349[0x43B];
    u32 unk_27784;
    u8 unk_27788;
    u8 pad_27789[0x43B];
    u32 unk_27BC4;
    u8 unk_27BC8;
    u8 pad_27BC9[0x43B];
    u32 unk_28004;
    u8 unk_28008;
    u8 pad_28009[0x43B];
    u32 unk_28444;
    u8 unk_28448;
    u8 pad_28449[0x43B];
    u32 unk_28884;
    u8 unk_28888;
    u8 pad_28889[0x43B];
    u32 unk_28CC4;
    u8 unk_28CC8;
    u8 pad_28CC9[0x117];
    u8 arr_28DE0[0x8C40];
    u8 arr_31A20[0xA20];
    u8 arr_32440[0x1E60];
    u8 arr_342A0[0x190];
    u8 arr_34430[0x190];
    u8 arr_345C0[0x10];
    u8 arr_345D0[0x20];
    u8 arr_345F0[0x4];
    u8 unk_345F4;
    u8 pad_345F5[0xB];
    u8 unk_34600;
} Obj_1_bss_3C00;
extern Obj_1_bss_3C00 lbl_1_bss_3C00;  // typedefs.json decl override

// lbl_1_bss_38458: .bss size 0x4, referenced by 43 functions, shape {'object': 62, 'pointer': 9}
typedef struct {
    u8 pad_0[0x8];
    u32 unk_8;  // 58 loads, 0 stores
} Obj_1_bss_38458_Target;
extern Obj_1_bss_38458_Target *lbl_1_bss_38458;

// lbl_1_bss_F68: .bss size 0x4, referenced by 42 functions, shape {'object': 140, 'pointer': 7}
typedef struct {
    u32 unk_0;  // 10 loads, 1 stores
    u16 unk_4;  // 0 loads, 2 stores
    u8 pad_6[0x1C];
    s16 unk_22;  // 4 loads, 4 stores
    u16 unk_24;  // 0 loads, 1 stores
    u8 pad_26[0x1E];
    s16 unk_44;  // 1 loads, 1 stores
    u16 unk_46;  // 0 loads, 1 stores
    u8 unk_48;  // 30 loads, 13 stores
    u8 unk_49;  // 2 loads, 1 stores
    u8 unk_4A;  // 2 loads, 1 stores
    u8 unk_4B;  // 2 loads, 2 stores
    u8 unk_4C;  // 2 loads, 2 stores
    u8 unk_4D;  // 1 loads, 1 stores
    u8 pad_4E[0x2];
    u32 unk_50;  // 5 loads, 1 stores
    u32 unk_54;  // 2 loads, 1 stores
    f32 unk_58;  // 0 loads, 3 stores
    f32 unk_5C;  // 1 loads, 3 stores
} Obj_1_bss_F68_Target;
extern Obj_1_bss_F68_Target *lbl_1_bss_F68;

// lbl_1_data_1D628: .data size 0x4, referenced by 41 functions, shape {'object': 189}
extern u32 lbl_1_data_1D628;

// lbl_1_bss_4B9CC: .bss size 0x5C, referenced by 38 functions, shape {'object': 237}
typedef struct {
    f32 unk_0;  // 2 loads, 10 stores
    f32 unk_4;  // 3 loads, 8 stores
    f32 unk_8;  // 2 loads, 7 stores
    s16 unk_C;  // 9 loads, 7 stores
    s16 unk_E;  // 2 loads, 3 stores
    u32 unk_10;  // 2 loads, 9 stores
    u32 unk_14;  // 0 loads, 6 stores
    f32 unk_18;  // 2 loads, 3 stores
    f32 unk_1C;  // 7 loads, 15 stores
    f32 unk_20;  // 3 loads, 11 stores
    f32 unk_24;  // 0 loads, 3 stores
    f32 unk_28;  // 2 loads, 3 stores
    u32 unk_2C;  // 11 loads, 11 stores
    u16 unk_30;  // 0 loads, 2 stores
    u16 unk_32;  // 0 loads, 3 stores
    u16 unk_34;  // 0 loads, 3 stores
    u8 unk_36;  // 0 loads, 3 stores
    u8 unk_37;  // 0 loads, 4 stores
    f32 unk_38;  // 0 loads, 3 stores
    f32 unk_3C;  // 6 loads, 3 stores
    f32 unk_40;  // 1 loads, 3 stores
    u8 unk_44;  // 3 loads, 3 stores
    u8 unk_45;  // 3 loads, 3 stores
    u8 unk_46;  // 6 loads, 3 stores
    u8 unk_47;  // 3 loads, 3 stores
    s16 unk_48;  // 3 loads, 3 stores
    s16 unk_4A;  // 3 loads, 3 stores
    s16 unk_4C;  // 3 loads, 3 stores
    s16 unk_4E;  // 3 loads, 3 stores
    f32 unk_50;  // 0 loads, 3 stores
    u32 unk_54;  // 2 loads, 3 stores
    u32 unk_58;  // 3 loads, 3 stores
} Obj_1_bss_4B9CC;
extern Obj_1_bss_4B9CC lbl_1_bss_4B9CC;

// lbl_1_bss_6EA98: .bss size 0x4, referenced by 33 functions, shape {'object': 584}
extern u32 lbl_1_bss_6EA98;

// lbl_1_bss_716C0: .bss size 0x8, referenced by 32 functions, shape {'object': 780}
extern u8 lbl_1_bss_716C0;

// lbl_1_data_3FFBC: .data size 0x574, referenced by 31 functions, shape {}
extern u8 lbl_1_data_3FFBC[0x574];

// lbl_1_bss_7B180: .bss size 0x8, referenced by 29 functions, shape {'object': 873}
// the ghost .bss run from 0x7B180 as one view: retail addresses the TU's objects off this base (dtk sizes it 8; the objects at 7B188..7ED5C are separate symbols). Offsets from base-relative loads/stores in retail; mixed-width offsets are byte arrays.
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
} Obj_1_bss_7B180;
extern Obj_1_bss_7B180 lbl_1_bss_7B180;  // typedefs.json decl override

// lbl_1_data_3D544: .data size 0x10, referenced by 26 functions, shape {'object': 11}
typedef struct {
    u32 unk_0;  // 4 loads, 4 stores
    u8 pad_4[0x4];
    u8 unk_8;  // 1 loads, 0 stores
    u8 pad_9[0x7];
} Obj_1_data_3D544;
extern Obj_1_data_3D544 lbl_1_data_3D544;

// lbl_1_data_40530: .data size 0x6C, referenced by 26 functions, shape {}
extern char lbl_1_data_40530[0x6C];  // 'accessory.c'

// lbl_1_data_35AC8: .data size 0x4, referenced by 25 functions, shape {'object': 108}
extern u32 lbl_1_data_35AC8;

// lbl_1_bss_6D820: .bss size 0x4, referenced by 23 functions, shape {'object': 283}
extern u8 lbl_1_bss_6D820;

// lbl_1_bss_6C7A4: .bss size 0x28, referenced by 23 functions, shape {'object': 84}
typedef struct {
    u32 unk_0;  // 5 loads, 1 stores
    u8 unk_4;  // 5 loads, 2 stores
    u8 unk_5;  // 0 loads, 1 stores
    u8 unk_6;  // 0 loads, 1 stores
    u8 unk_7;  // 0 loads, 1 stores
    f32 unk_8;  // 9 loads, 2 stores
    u8 unk_C;  // 6 loads, 1 stores
    u8 unk_D;  // 1 loads, 1 stores
    u8 unk_E;  // 1 loads, 1 stores
    u8 unk_F;  // 1 loads, 0 stores
    u8 unk_10;  // 6 loads, 1 stores
    u8 unk_11;  // 1 loads, 1 stores
    u8 unk_12;  // 0 loads, 1 stores
    u8 unk_13;  // 0 loads, 1 stores
    u8 unk_14;  // 5 loads, 1 stores
    u8 unk_15;  // 0 loads, 1 stores
    u8 unk_16;  // 0 loads, 1 stores
    u8 pad_17[0x1];
    u32 unk_18;  // 5 loads, 1 stores
    u32 unk_1C;  // 5 loads, 1 stores
    u32 unk_20;  // 6 loads, 1 stores
    u32 unk_24;  // 6 loads, 1 stores
} Obj_1_bss_6C7A4;
extern Obj_1_bss_6C7A4 lbl_1_bss_6C7A4;

// lbl_1_bss_7EFD8: .bss size 0x44, referenced by 22 functions, shape {'object': 121}
// object reached through lbl_1_bss_7EFD8.unk_40
typedef struct {
    u8 unk_0;  // 1 loads, 0 stores
    u8 pad_1[0x97];
    u32 unk_98;  // 1 loads, 1 stores
    u32 unk_9C;  // 1 loads, 1 stores
    u16 unk_A0;  // 5 loads, 4 stores
    u16 unk_A2;  // 1 loads, 0 stores
} Obj_1_bss_7EFD8_At40;
typedef struct {
    u32 unk_0;  // 11 loads, 8 stores
    u32 unk_4;  // 1 loads, 2 stores
    u32 unk_8;  // 2 loads, 1 stores
    u32 unk_C;  // 3 loads, 1 stores
    u32 unk_10;  // 0 loads, 2 stores
    u32 unk_14;  // 2 loads, 2 stores
    u8 unk_18;  // 1 loads, 1 stores
    u8 unk_19;  // 0 loads, 4 stores
    u8 unk_1A;  // 1 loads, 3 stores
    u8 unk_1B;  // 1 loads, 3 stores
    u8 unk_1C;  // 0 loads, 2 stores
    u8 unk_1D;  // 0 loads, 1 stores
    u8 unk_1E;  // 0 loads, 1 stores
    u8 unk_1F;  // 0 loads, 1 stores
    u8 unk_20;  // 0 loads, 3 stores
    u8 unk_21;  // 0 loads, 2 stores
    u8 unk_22;  // 0 loads, 2 stores
    u8 unk_23;  // 0 loads, 2 stores
    u8 unk_24;  // 1 loads, 1 stores
    u8 unk_25;  // 0 loads, 1 stores
    u8 unk_26;  // 0 loads, 1 stores
    u8 unk_27;  // 0 loads, 1 stores
    u32 unk_28;  // 1 loads, 0 stores
    u8 pad_2C[0xC];
    u8 unk_38;  // 1 loads, 0 stores
    u8 pad_39[0x3];
    u8 unk_3C;  // 1 loads, 0 stores
    u8 pad_3D[0x3];
    Obj_1_bss_7EFD8_At40 *unk_40;  // 50 loads, 0 stores
} Obj_1_bss_7EFD8;
extern Obj_1_bss_7EFD8 lbl_1_bss_7EFD8;

// lbl_1_data_5730: .data size 0xC, referenced by 21 functions, shape {'object': 98}
extern char lbl_1_data_5730[0xC];  // 'OVERTAKE'

// lbl_1_bss_6EAB4: .bss size 0x12, referenced by 21 functions, shape {'object': 69}
typedef struct {
    u32 unk_0;  // 43 loads, 26 stores
    u8 pad_4[0xE];
} Obj_1_bss_6EAB4;
extern Obj_1_bss_6EAB4 lbl_1_bss_6EAB4;

// lbl_1_bss_4C688: .bss size 0x2000, referenced by 21 functions, shape {'object': 39}
typedef struct {
    u32 unk_0;  // 3 loads, 3 stores
    u8 pad_4[0x4];
    u32 unk_8;  // 1 loads, 0 stores
    u32 unk_C;  // 1 loads, 0 stores
    u8 pad_10[0x68];
    u32 unk_78;  // 1 loads, 0 stores
    u32 unk_7C;  // 1 loads, 0 stores
    u32 unk_80;  // 8 loads, 3 stores
    u8 pad_84[0x7C];
    u32 unk_100;  // 0 loads, 3 stores
    u8 pad_104[0x7C];
    u32 unk_180;  // 0 loads, 3 stores
    u8 pad_184[0x7C];
    u32 unk_200;  // 0 loads, 3 stores
    u8 pad_204[0x7C];
    u32 unk_280;  // 0 loads, 3 stores
    u8 pad_284[0x7C];
    u32 unk_300;  // 0 loads, 3 stores
    u8 pad_304[0x7C];
    u32 unk_380;  // 0 loads, 3 stores
    u8 pad_384[0x1C7C];
} Obj_1_bss_4C688;
extern Obj_1_bss_4C688 lbl_1_bss_4C688;

// lbl_1_data_3C7B8: .data size 0xA, referenced by 21 functions, shape {'object': 52}
extern char lbl_1_data_3C7B8[0xA];  // 'memcard.c'

// lbl_1_bss_84420: .bss size 0x8, referenced by 21 functions, shape {'object': 32, 'pointer': 10}
extern u32 lbl_1_bss_84420;

#endif  // REL_MAIN_REL_GLOBALS_H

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
} Obj_1_bss_7AE88_At10;
typedef struct {
    u32 unk_0;  // 13 loads, 3 stores
    s16 unk_4;  // 12 loads, 3 stores
    u8 pad_6[0x2];
    u32 unk_8;  // 12 loads, 3 stores
    s16 unk_C;  // 11 loads, 5 stores
    u8 pad_E[0x2];
    Obj_1_bss_7AE88_At10 *unk_10;  // 20 loads, 3 stores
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
} Obj_1_bss_7AE88;
#endif
extern Obj_1_bss_7AE88 lbl_1_bss_7AE88;  // typedefs.json decl override

// lbl_1_bss_7B188: .bss size 0x8, 6 refs from phys.c
extern u32 lbl_1_bss_7B188;

// lbl_1_data_3E52C: .data size 0x4, 5 refs from phys.c (own data block)
extern u32 lbl_1_data_3E52C;

// lbl_1_data_3E358: .data size 0xC, 5 refs from phys.c (own data block)
extern u8 lbl_1_data_3E358[0xC];

// lbl_1_bss_7AEB8: .bss size 0x294, 4 refs from phys.c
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
} Obj_1_bss_7AEB8;
extern Obj_1_bss_7AEB8 lbl_1_bss_7AEB8;

// lbl_1_data_3DC98: .data size 0x6, 4 refs from phys.c
extern u32 lbl_1_data_3DC98;

// lbl_1_data_3E184: .data size 0xC, 3 refs from phys.c (own data block)
typedef struct {
    u8 pad_0[0x8];
    f32 unk_8;  // 1 loads, 0 stores
} Obj_1_data_3E184;
extern Obj_1_data_3E184 lbl_1_data_3E184;

// lbl_1_data_3DDB4: .data size 0x88, 3 refs from phys.c (own data block)
extern u8 lbl_1_data_3DDB4[0x88];

// lbl_1_bss_7C85C: .bss size 0x71, 2 refs from phys.c
typedef struct {
    u32 unk_0;  // 2 loads, 2 stores
    u8 pad_4[0x6D];
} Obj_1_bss_7C85C;
extern Obj_1_bss_7C85C lbl_1_bss_7C85C;

// lbl_1_data_3E538: .data size 0x4, 2 refs from phys.c (own data block)
extern u32 lbl_1_data_3E538;

// lbl_1_data_3E5B4: .data size 0x78, 2 refs from phys.c (own data block)
extern u8 lbl_1_data_3E5B4[0x78];

// lbl_1_data_3E434: .data size 0x44, 1 refs from phys.c (own data block)
extern u8 lbl_1_data_3E434[0x44];

// lbl_1_data_3DE3C: .data size 0x4, 1 refs from phys.c (own data block)
extern u32 lbl_1_data_3DE3C;

// lbl_1_data_3E530: .data size 0x8, 1 refs from phys.c (own data block)
extern u32 lbl_1_data_3E530;

// lbl_1_data_3E53C: .data size 0x78, 1 refs from phys.c (own data block)
extern u8 lbl_1_data_3E53C[0x78];

// lbl_1_data_3E190: .data size 0x7, 1 refs from phys.c (own data block)
extern u32 lbl_1_data_3E190;

// lbl_1_data_3E154: .data size 0xC, 1 refs from phys.c (own data block)
extern u8 lbl_1_data_3E154[0xC];

// lbl_1_data_3E160: .data size 0x24, 1 refs from phys.c (own data block)
extern u8 lbl_1_data_3E160[0x24];

// lbl_1_data_3E150: .data size 0x4, 1 refs from phys.c (own data block)
extern u32 lbl_1_data_3E150;

// lbl_1_data_3DE40: .data size 0x128, 1 refs from phys.c (own data block)
extern u8 lbl_1_data_3DE40[0x128];

#endif  // REL_MAIN_REL_PHYS_H

/* end rel/main_rel/phys.h */
/* begin game/main_rel/phys_types.h (deltawave784/fzgx, CC0) */
#ifndef GAME_MAIN_REL_PHYS_TYPES_H
#define GAME_MAIN_REL_PHYS_TYPES_H

// Types (and the externs that name them) of phys.c, hoisted out of its prologue so that
// a block can compile standalone and under the prologue. Hand-owned (librarian).

/* rel/main_rel/globals.h: inlined above */
/* rel/main_rel/phys.h: inlined above */

typedef struct Sig_fn_1_8D168_Fn1_8D168State {
    u8 pad[0x60];
    u32 field_60;
} Sig_fn_1_8D168_Fn1_8D168State;

struct fn_1_E35F0_lbl_801A6410 {
    u32 unk_0;
};

struct fn_1_E7E00_lbl_801A6410 {
    u32 unk_0;
};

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

typedef struct Obj_1A8 {
    u8 pad_0[0xA];
    s16 unk_A;
    u8 pad_C[2];
    s16 unk_E;
    u8 pad_10[0x128];
    u64 unk_138;
    u8 pad_140[0x1A8 - 0x140];
} Obj_1A8;

typedef struct {
    u8 unk0[0x100];
    s32 value;
} E573CObj;

typedef struct {
    u8 pad_0[0x8];
    f32 unk_8;
    f32 unk_C;
} Camera;

typedef void (*Cb)(void *, ...);
extern void fn_1_8D168(Sig_fn_1_8D168_Fn1_8D168State *);
extern void fn_1_E4A38(u32 arg0, u16 arg1, u16 arg2, Cb arg3);
extern const LocalStruct lbl_1_rodata_26F8;
extern void fn_1_4E92C(LocalStruct *, u32, u16, u16, u32);
extern s16 fn_1_E573C(E573CObj *self);
extern Camera *game_camera_get(void);

#endif  // GAME_MAIN_REL_PHYS_TYPES_H

/* end game/main_rel/phys_types.h */

extern u32 lbl_801A6410;
extern void fn_1_46B4(u32 arg0, u32 arg1, const char *arg2, int arg3);
extern u32 fn_1_E3C38(u32, u32);
extern s16 fn_1_E5430(s16 index);
extern void * fn_1_E54A8(s16 type, s16 index);
extern void lbl_8006DCA4(void *base, void *arg);
extern f32 fn_1_A71AC(void);
extern void fn_8006F828(void *base, f32 *out);
extern s16 fn_1_7B054(void);
extern u8 lbl_1_data_2B0D4[112];
extern u32 lbl_1_bss_85288[2];
extern char *strcpy(char *dst, const char *src);
extern size_t strlen(const char *str);
extern s32 fn_8006FC5C(void *, void *, size_t);
extern s32 fn_1_A5DC4(void);
extern void fn_1_9C724(void);
extern void fn_1_DD890(void *);
extern void fn_1_9CC40(void);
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
extern void fn_1_4AE0C(const char* format, ...);
extern void fn_1_A8DD4(const char *format, ...);
extern void fn_1_A8EF8(u16 arg0, u16 arg1);
extern void fn_80008BEC(void *dest, int value, u32 size);
extern void fn_1_12EF80(s16 arg, s16 *out_group, s16 *out_entry);
extern void fn_80008BA8(u32 arg0, u32 arg1, u32 arg2);
extern f32 lbl_1_rodata_67A8;
extern u32 lbl_1_rodata_6A8C[3];
extern u32 strstr(const u8* left, const char* right);
extern void fn_1_8CED0(void* object, s32 value0, s32 value1);
extern void fn_1_8D0A4(void* object);
extern void fn_800734A8(u32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern void fn_80072EDC(s32 arg0, s32 arg1);
extern void fn_800745A4(u32 arg0, s32 arg1, s32 arg2, u32 arg3, u32 arg4, u32 arg5);
extern void fn_80073778(void *obj, s32 index);
extern void fn_80015C1C(f32 *out, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7, f32 arg8, f32 arg9);
extern void lbl_8006DFFC(void *, void *, void *);
extern void GXLoadTexMtxImm(void *, u32, s32);
extern f32 lbl_1_rodata_6780[236];
extern f32 fn_1_A6FE8(void);
extern void fn_1_E8938(void);
extern void fn_1_8D1C8(u32 arg0, u32 arg1, u32 arg2);
extern u32 fn_1_3F8C0(void);
extern u32 fn_80008E84(u32 arg0);
extern u32 lbl_1_bss_7C94C[67];
extern void fn_1_EE530(void);
extern u8 lbl_1_bss_7ECB4[72];
extern void fn_1_BC29C();
extern void fn_1_B9C0C(void);
extern void fn_1_1596DC(int index);
extern void fn_1_484CC(s32 index);
extern u32 fn_1_4630();
extern u8 lbl_1_bss_7C85C__fzgx_offset_72;

#pragma opt_propagation off
void *fn_1_EB0D8(u32 i) {
    u32 *lengths;
    f32 **values;
    u32 n;
    Obj_1_bss_7B180 *base = &lbl_1_bss_7B180;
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
/* fzgx:end fn_1_EB0D8 */

/* fzgx:begin fn_1_EB200 noprologue */
#include "types.h"
#include "game/pad.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/phys.h"

extern void lbl_8006DCA4(void *base, void *arg);
extern void fn_1_A71AC(void);
extern void fn_8006F828(void *base, f32 *out);
extern void fn_1_E4A38(void *base, s32 x, s32 y, void *arg);
extern void fn_80008BEC(void *dst, void *value, u32 size);
extern void fn_80008BA8(void *dst, void *value, u32 size);
extern f32 lbl_1_rodata_67A8;
extern u32 lbl_1_rodata_6A8C[3];
extern u32 strstr(const u8* left, const char* right);
extern u32 strlen(const char* string);
extern void fn_1_8CED0(void* object, s32 value0, s32 value1);
extern void fn_1_8D0A4(void* object);
extern void fn_800734A8(u32, u32, u32, u32);
extern void fn_80072EDC(u32, s32);
extern void fn_800745A4(u32, s32, s32, u32, s32, s32);
extern void fn_80073778(void *, u32);
extern void fn_80015C1C(void *, f32, f32, f32, f32, f32, f32, f32, f32, f32);
extern void lbl_8006DFFC(void *, void *, void *);
extern void GXLoadTexMtxImm(void *, u32, s32);
extern f32 lbl_1_rodata_6780[236];
extern f32 fn_1_A6FE8(void);
extern void fn_1_E8938(void);
extern void fn_1_8D1C8(void *object, void (*callback)(void), int arg);
extern u32 fn_1_3F8C0(void);
extern u32 fn_80008E84(u32 value);
extern u32 lbl_1_bss_7C94C[67];
extern void fn_1_EE530(void);
extern u8 lbl_1_bss_7ECB4[72];
extern void fn_1_BC29C(u8 *);
extern void fn_1_B9C0C(void);
extern void fn_1_1596DC(s32);
extern void fn_1_484CC(s32);

extern void fn_80008BEC(void *dst, void *value, u32 size);
extern void fn_80008BA8(void *dst, void *value, u32 size);

extern f32 lbl_1_rodata_67A8;
extern u32 lbl_1_rodata_6A8C[3];
extern void fn_80008BA8(void *dst, void *value, u32 size);
extern void fn_1_12EF80(s16 arg, s16 *out_group, s16 *out_entry);
extern void fn_1_9C724(void);
extern void fn_1_DD890(void *);
extern void fn_1_9CC40(void);

// Return whether the active state is one of the physics states.
int fn_1_EB200(void) {
    if ((s32)lbl_1_bss_7B188 == 0) {
        return 0;
    }

    if ((s32)lbl_1_data_3E52C == 14 ||
        (s32)lbl_1_data_3E52C == 16 ||
        (s32)lbl_1_data_3E52C == 15) {
        return 1;
    }

    return 0;
}
/* fzgx:end fn_1_EB200 */

/* fzgx:begin fn_1_EB248 noprologue */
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
/* fzgx:end fn_1_EB248 */

/* fzgx:begin fn_1_EB29C noprologue */
extern void lbl_8006DCA4(void *base, void *arg);
extern void fn_1_A71AC(void);
extern void fn_8006F828(void *base, f32 *out);
extern void fn_1_E4A38(void *base, s32 x, s32 y, void *arg);
extern void fn_80008BEC(void *dst, void *value, u32 size);
extern void fn_80008BA8(void *dst, void *value, u32 size);
extern f32 lbl_1_rodata_67A8;
extern u32 lbl_1_rodata_6A8C[3];
extern u32 strstr(const u8* left, const char* right);
extern u32 strlen(const char* string);
extern void fn_1_8CED0(void* object, s32 value0, s32 value1);
extern void fn_1_8D0A4(void* object);
extern void fn_800734A8(u32, u32, u32, u32);
extern void fn_80072EDC(u32, s32);
extern void fn_800745A4(u32, s32, s32, u32, s32, s32);
extern void fn_80073778(void *, u32);
extern void fn_80015C1C(void *, f32, f32, f32, f32, f32, f32, f32, f32, f32);
extern void lbl_8006DFFC(void *, void *, void *);
extern void GXLoadTexMtxImm(void *, u32, s32);
extern f32 lbl_1_rodata_6780[236];
extern f32 fn_1_A6FE8(void);
extern void fn_1_E8938(void);
extern void fn_1_8D1C8(void *object, void (*callback)(void), int arg);
extern u32 fn_1_3F8C0(void);
extern u32 fn_80008E84(u32 value);
extern u32 lbl_1_bss_7C94C[67];
extern void fn_1_EE530(void);
extern u8 lbl_1_bss_7ECB4[72];
extern void fn_1_BC29C(u8 *);
extern void fn_1_B9C0C(void);
extern void fn_1_1596DC(s32);
extern void fn_1_484CC(s32);

extern void fn_80008BEC(void *dst, void *value, u32 size);
extern void fn_80008BA8(void *dst, void *value, u32 size);

extern f32 lbl_1_rodata_67A8;
extern u32 lbl_1_rodata_6A8C[3];
extern void fn_80008BA8(void *dst, void *value, u32 size);
extern void fn_1_12EF80(s16 arg, s16 *out_group, s16 *out_entry);
extern void fn_1_9C724(void);
extern void fn_1_DD890(void *);
extern void fn_1_9CC40(void);

typedef struct {
    u8 pad_0[0x16CC];
    u8 unk_16CC;
    u8 pad_16CD[0x174E - 0x16CD];
    u8 unk_174E;
    u8 pad_174F[0x1754 - 0x174F];
    u8 unk_1754;
    u8 pad_1755[0x17D0 - 0x1755];
    s16 unk_17D0[5];
    u32 unk_17DC[5];
    u8 unk_17F0[15];
} PhysState_7B180;

// Reset the per-track physics state table.
/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */
u32 fzgx_obj_lbl_1_bss_7B180[2];
u32 fzgx_obj_lbl_1_bss_7B188[2];
u32 lbl_1_bss_7B190[2];
u32 lbl_1_bss_7B198;
u32 lbl_1_bss_7B19C[2];
u32 fzgx_obj_lbl_1_bss_7B1A4[2];
u32 fzgx_obj_lbl_1_bss_7B1AC[1270];
u32 fzgx_obj_lbl_1_bss_7C584[177];
u32 lbl_1_bss_7C848__fzgx_offset_0;
u8 lbl_1_bss_7C848__fzgx_offset_4;
u8 lbl_1_bss_7C848__fzgx_offset_5;
u16 lbl_1_bss_7C848__fzgx_offset_6;
u32 lbl_1_bss_7C850[3];
u32 fzgx_obj_lbl_1_bss_7C85C[28];
u8 lbl_1_bss_7C85C__fzgx_offset_70;
u8 lbl_1_bss_7C85C__fzgx_offset_71;
u8 lbl_1_bss_7C85C__fzgx_offset_72;
u8 lbl_1_bss_7C8CE__fzgx_offset_1;
u32 lbl_1_bss_7C8CE__fzgx_offset_2;
u8 lbl_1_bss_7C8CE__fzgx_offset_6;
u8 lbl_1_bss_7C8CE__fzgx_offset_7;
u16 lbl_1_bss_7C8CE__fzgx_offset_8;
u32 lbl_1_bss_7C8CE__fzgx_offset_A[15];
u32 lbl_1_bss_7C914[13];
u32 lbl_1_bss_7C948;
u32 lbl_1_bss_7C94C__fzgx_offset_0;
s16 lbl_1_bss_7C94C__fzgx_offset_4[5];
u16 lbl_1_bss_7C94C__fzgx_offset_E;
u32 lbl_1_bss_7C94C__fzgx_offset_10[5];
u8 lbl_1_bss_7C94C__fzgx_offset_24[15];
u8 lbl_1_bss_7C94C__fzgx_offset_33;
u32 lbl_1_bss_7C94C__fzgx_offset_34[54];

#pragma section code_type ".fzgxpool"
static void fzgx_bss_layout(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
    s = *(u8 *)&fzgx_obj_lbl_1_bss_7B180;
    s = *(u8 *)&fzgx_obj_lbl_1_bss_7B188;
    s = *(u8 *)&lbl_1_bss_7B190;
    s = *(u8 *)&lbl_1_bss_7B198;
    s = *(u8 *)&lbl_1_bss_7B19C;
    s = *(u8 *)&fzgx_obj_lbl_1_bss_7B1A4;
    s = *(u8 *)&fzgx_obj_lbl_1_bss_7B1AC;
    s = *(u8 *)&fzgx_obj_lbl_1_bss_7C584;
    s = *(u8 *)&lbl_1_bss_7C848__fzgx_offset_0;
    s = lbl_1_bss_7C848__fzgx_offset_4;
    s = lbl_1_bss_7C848__fzgx_offset_5;
    s = *(u8 *)&lbl_1_bss_7C848__fzgx_offset_6;
    s = *(u8 *)&lbl_1_bss_7C850;
    s = *(u8 *)&fzgx_obj_lbl_1_bss_7C85C;
    s = lbl_1_bss_7C85C__fzgx_offset_70;
    s = lbl_1_bss_7C85C__fzgx_offset_71;
    s = lbl_1_bss_7C85C__fzgx_offset_72;
    s = lbl_1_bss_7C8CE__fzgx_offset_1;
    s = *(u8 *)&lbl_1_bss_7C8CE__fzgx_offset_2;
    s = lbl_1_bss_7C8CE__fzgx_offset_6;
    s = lbl_1_bss_7C8CE__fzgx_offset_7;
    s = *(u8 *)&lbl_1_bss_7C8CE__fzgx_offset_8;
    s = *(u8 *)&lbl_1_bss_7C8CE__fzgx_offset_A;
    s = *(u8 *)&lbl_1_bss_7C914;
    s = *(u8 *)&lbl_1_bss_7C948;
    s = *(u8 *)&lbl_1_bss_7C94C__fzgx_offset_0;
    s = *(u8 *)&lbl_1_bss_7C94C__fzgx_offset_4;
    s = *(u8 *)&lbl_1_bss_7C94C__fzgx_offset_E;
    s = *(u8 *)&lbl_1_bss_7C94C__fzgx_offset_10;
    s = *(u8 *)&lbl_1_bss_7C94C__fzgx_offset_24;
    s = lbl_1_bss_7C94C__fzgx_offset_33;
    s = *(u8 *)&lbl_1_bss_7C94C__fzgx_offset_34;
}
#pragma section code_type ".text"

void fn_1_EB29C(void) {
    

    lbl_1_bss_7C848__fzgx_offset_4 = 0xFF;
    lbl_1_bss_7C85C__fzgx_offset_72 = 0;
    lbl_1_bss_7C8CE__fzgx_offset_6 = 0;
    lbl_1_bss_7C94C__fzgx_offset_4[0] = -1;
    lbl_1_bss_7C94C__fzgx_offset_10[0] = 0;
    lbl_1_bss_7C94C__fzgx_offset_24[0] = 0;
    lbl_1_bss_7C94C__fzgx_offset_24[1] = 0;
    lbl_1_bss_7C94C__fzgx_offset_24[2] = 0;
    lbl_1_bss_7C94C__fzgx_offset_4[1] = -1;
    lbl_1_bss_7C94C__fzgx_offset_10[1] = 0;
    lbl_1_bss_7C94C__fzgx_offset_24[3] = 0;
    lbl_1_bss_7C94C__fzgx_offset_24[4] = 0;
    lbl_1_bss_7C94C__fzgx_offset_24[5] = 0;
    lbl_1_bss_7C94C__fzgx_offset_4[2] = -1;
    lbl_1_bss_7C94C__fzgx_offset_10[2] = 0;
    lbl_1_bss_7C94C__fzgx_offset_24[6] = 0;
    lbl_1_bss_7C94C__fzgx_offset_24[7] = 0;
    lbl_1_bss_7C94C__fzgx_offset_24[8] = 0;
    lbl_1_bss_7C94C__fzgx_offset_4[3] = -1;
    lbl_1_bss_7C94C__fzgx_offset_10[3] = 0;
    lbl_1_bss_7C94C__fzgx_offset_24[9] = 0;
    lbl_1_bss_7C94C__fzgx_offset_24[10] = 0;
    lbl_1_bss_7C94C__fzgx_offset_24[11] = 0;
    lbl_1_bss_7C94C__fzgx_offset_4[4] = -1;
    lbl_1_bss_7C94C__fzgx_offset_10[4] = 0;
    lbl_1_bss_7C94C__fzgx_offset_24[12] = 0;
    lbl_1_bss_7C94C__fzgx_offset_24[13] = 0;
    lbl_1_bss_7C94C__fzgx_offset_24[14] = 0;
}
/* fzgx:end fn_1_EB29C */

/* fzgx:begin fn_1_EB330 noprologue */
#include "types.h"
#include "rel/main_rel/ghost.h"

extern u32 lbl_801A6410;
extern u8 lbl_1_data_3E62C[128];
extern void fn_1_46B4(u32, u32, u8 *, s32);
extern s32 fn_1_B7E98(s32);
extern void fn_1_B9C0C(void);
extern void fn_1_B9BE0(void);
extern void fn_1_AA6D8(s32, s32, void *);
extern void fn_1_F1D70(void);
extern void fn_80008BEC(void *, s32, u32);

/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */
u32 fzgx_obj_lbl_1_bss_7B180[2];
u32 fzgx_obj_lbl_1_bss_7B188[2];
u32 lbl_1_bss_7B190[2];
u32 lbl_1_bss_7B198;
u32 lbl_1_bss_7B19C[2];
s32 fzgx_obj_lbl_1_bss_7B1A4;
u32 lbl_1_bss_7B1A4__fzgx_offset_4;
u8 fzgx_obj_lbl_1_bss_7B1AC;
u8 lbl_1_bss_7B1AC__fzgx_offset_1;
u16 lbl_1_bss_7B1AC__fzgx_offset_2;
u32 lbl_1_bss_7B1AC__fzgx_offset_4[1269];
u8 fzgx_obj_lbl_1_bss_7C584;
u8 lbl_1_bss_7C584__fzgx_offset_1;
u16 lbl_1_bss_7C584__fzgx_offset_2;
u32 lbl_1_bss_7C584__fzgx_offset_4[176];
u32 lbl_1_bss_7C848[2];
u32 lbl_1_bss_7C850[3];
u32 fzgx_obj_lbl_1_bss_7C85C[28];
u8 lbl_1_bss_7C85C__fzgx_offset_70;
u8 lbl_1_bss_7C85C__fzgx_offset_71;
u16 lbl_1_bss_7C85C__fzgx_offset_72;
u32 lbl_1_bss_7C8CE__fzgx_offset_2[17];
u32 lbl_1_bss_7C914[13];
u32 lbl_1_bss_7C948;
u32 lbl_1_bss_7C94C[67];
u32 lbl_1_bss_7CA58[2020];
u32 lbl_1_bss_7E9E8__fzgx_offset_0[4];
s32 lbl_1_bss_7E9E8__fzgx_offset_10;
s32 lbl_1_bss_7E9E8__fzgx_offset_14;
u8 lbl_1_bss_7EA00;
u8 lbl_1_bss_7EA00__fzgx_offset_1;
u16 lbl_1_bss_7EA00__fzgx_offset_2;
s32 lbl_1_bss_7EA00__fzgx_offset_4;
s32 lbl_1_bss_7EA00__fzgx_offset_8;
u8 lbl_1_bss_7EA00__fzgx_offset_C;
u8 lbl_1_bss_7EA00__fzgx_offset_D;
u16 lbl_1_bss_7EA00__fzgx_offset_E;
s32 lbl_1_bss_7EA00__fzgx_offset_10;
u32 lbl_1_bss_7EA00__fzgx_offset_14[9];

#pragma section code_type ".fzgxpool"
static void fzgx_bss_layout(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
    s = *(u8 *)&fzgx_obj_lbl_1_bss_7B180;
    s = *(u8 *)&fzgx_obj_lbl_1_bss_7B188;
    s = *(u8 *)&lbl_1_bss_7B190;
    s = *(u8 *)&lbl_1_bss_7B198;
    s = *(u8 *)&lbl_1_bss_7B19C;
    s = *(u8 *)&fzgx_obj_lbl_1_bss_7B1A4;
    s = *(u8 *)&lbl_1_bss_7B1A4__fzgx_offset_4;
    s = fzgx_obj_lbl_1_bss_7B1AC;
    s = lbl_1_bss_7B1AC__fzgx_offset_1;
    s = *(u8 *)&lbl_1_bss_7B1AC__fzgx_offset_2;
    s = *(u8 *)&lbl_1_bss_7B1AC__fzgx_offset_4;
    s = fzgx_obj_lbl_1_bss_7C584;
    s = lbl_1_bss_7C584__fzgx_offset_1;
    s = *(u8 *)&lbl_1_bss_7C584__fzgx_offset_2;
    s = *(u8 *)&lbl_1_bss_7C584__fzgx_offset_4;
    s = *(u8 *)&lbl_1_bss_7C848;
    s = *(u8 *)&lbl_1_bss_7C850;
    s = *(u8 *)&fzgx_obj_lbl_1_bss_7C85C;
    s = lbl_1_bss_7C85C__fzgx_offset_70;
    s = lbl_1_bss_7C85C__fzgx_offset_71;
    s = *(u8 *)&lbl_1_bss_7C85C__fzgx_offset_72;
    s = *(u8 *)&lbl_1_bss_7C8CE__fzgx_offset_2;
    s = *(u8 *)&lbl_1_bss_7C914;
    s = *(u8 *)&lbl_1_bss_7C948;
    s = *(u8 *)&lbl_1_bss_7C94C;
    s = *(u8 *)&lbl_1_bss_7CA58;
    s = *(u8 *)&lbl_1_bss_7E9E8__fzgx_offset_0;
    s = *(u8 *)&lbl_1_bss_7E9E8__fzgx_offset_10;
    s = *(u8 *)&lbl_1_bss_7E9E8__fzgx_offset_14;
    s = lbl_1_bss_7EA00;
    s = lbl_1_bss_7EA00__fzgx_offset_1;
    s = *(u8 *)&lbl_1_bss_7EA00__fzgx_offset_2;
    s = *(u8 *)&lbl_1_bss_7EA00__fzgx_offset_4;
    s = *(u8 *)&lbl_1_bss_7EA00__fzgx_offset_8;
    s = lbl_1_bss_7EA00__fzgx_offset_C;
    s = lbl_1_bss_7EA00__fzgx_offset_D;
    s = *(u8 *)&lbl_1_bss_7EA00__fzgx_offset_E;
    s = *(u8 *)&lbl_1_bss_7EA00__fzgx_offset_10;
    s = *(u8 *)&lbl_1_bss_7EA00__fzgx_offset_14;
}
#pragma section code_type ".text"

void fn_1_EB330(void) {
    
    u8 *entry = &fzgx_obj_lbl_1_bss_7C584;
    s32 i;
    u8 local[0x2c];

    for (i = 0; i < 0x7f; i++, entry += 4) {
        if (*(u32 *)entry != 0) {
            fn_1_46B4(lbl_801A6410, *(u32 *)entry, lbl_1_data_3E62C, 0x626);
        }
    }

    lbl_1_bss_7E9E8__fzgx_offset_10 = -1;
    fzgx_obj_lbl_1_bss_7B1A4 = 1;
    fn_80008BEC(&fzgx_obj_lbl_1_bss_7B1AC, 0, 0x13d8);
    fn_80008BEC(&fzgx_obj_lbl_1_bss_7C584, 0, 0x1fc);

    if (fn_1_B7E98(0) == 0 && fn_1_B7E98(1) == 0) {
        lbl_1_bss_7E9E8__fzgx_offset_14 = 0;
        return;
    }

    fn_1_B9C0C();
    fn_1_B9BE0();
    fn_80008BEC(local, 0, 0x24);
    fn_80008BEC(&lbl_1_bss_77380, 0, 0x30);
    local[0] = 2;
    *(u32 *)(local + 0xc) = (u32)&lbl_1_bss_77380;
    *(u32 *)(local + 0x20) = 4;

    if (fn_1_B7E98(0) != 0 && fn_1_B7E98(1) != 0) {
        fn_1_AA6D8(4, 2, local);
    } else {
        fn_1_AA6D8(4, 4, local);
    }

    lbl_1_bss_7E9E8__fzgx_offset_14 = 1;
    lbl_1_bss_7EA00 = 0;
    fn_1_F1D70();
    lbl_1_bss_7EA00__fzgx_offset_4 = 0x14;
    lbl_1_bss_7EA00__fzgx_offset_8 = 0;
    lbl_1_bss_7EA00__fzgx_offset_C = 0;
    lbl_1_bss_7EA00__fzgx_offset_10 = 0;
}
/* fzgx:end fn_1_EB330 */

/* fzgx:begin fn_1_EB4BC noprologue */
#include "types.h"

typedef struct {
	u32 unk_0[9];
	u8 unk_24;
	u8 unk_25;
	u16 unk_26;
} Entry_28;

typedef struct {
	u32 unk_0[9];
	void* unk_24;
	u32 pad_28;
	void* unk_2C;
} Slot_30;

extern Slot_30 lbl_1_bss_77380[127];
extern u32 lbl_801A6410;
extern u8 fn_1_B7C00(void);
extern s32 fn_1_B7CD4(void);
extern void* fn_1_4630(u32, u32, u8*, s32);
extern void fn_1_46B4(u32, void*, u8*, s32);
extern void fn_80008BA8(void*, void*, s32);
extern void fn_80008BEC(void*, s32, u32);
extern void OSReport(const char*, ...);

/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */
u32 fzgx_obj_lbl_1_bss_7B180[2];
u32 fzgx_obj_lbl_1_bss_7B188[2];
u32 lbl_1_bss_7B190[2];
u32 lbl_1_bss_7B198;
u32 lbl_1_bss_7B19C[2];
u32 fzgx_obj_lbl_1_bss_7B1A4[2];
Entry_28 fzgx_obj_lbl_1_bss_7B1AC[127];
void* fzgx_obj_lbl_1_bss_7C584[127];
u32 lbl_1_bss_7C584__fzgx_offset_1FC[50];
u32 lbl_1_bss_7C848[2];
u32 lbl_1_bss_7C850[3];
u32 fzgx_obj_lbl_1_bss_7C85C[28];
u8 lbl_1_bss_7C85C__fzgx_offset_70;
u8 lbl_1_bss_7C85C__fzgx_offset_71;
u16 lbl_1_bss_7C85C__fzgx_offset_72;
u32 lbl_1_bss_7C8CE__fzgx_offset_2[17];
u32 lbl_1_bss_7C914[13];
u32 lbl_1_bss_7C948;
u32 lbl_1_bss_7C94C[67];
u32 lbl_1_bss_7CA58[2020];
u32 lbl_1_bss_7E9E8__fzgx_offset_0[5];
s32 lbl_1_bss_7E9E8__fzgx_offset_14;

#pragma section code_type ".fzgxpool"
static void fzgx_bss_layout(void) {
	volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
	s = *(u8 *)&fzgx_obj_lbl_1_bss_7B180;
	s = *(u8 *)&fzgx_obj_lbl_1_bss_7B188;
	s = *(u8 *)&lbl_1_bss_7B190;
	s = *(u8 *)&lbl_1_bss_7B198;
	s = *(u8 *)&lbl_1_bss_7B19C;
	s = *(u8 *)&fzgx_obj_lbl_1_bss_7B1A4;
	s = *(u8 *)&fzgx_obj_lbl_1_bss_7B1AC;
	s = *(u8 *)&fzgx_obj_lbl_1_bss_7C584;
	s = *(u8 *)&lbl_1_bss_7C584__fzgx_offset_1FC;
	s = *(u8 *)&lbl_1_bss_7C848;
	s = *(u8 *)&lbl_1_bss_7C850;
	s = *(u8 *)&fzgx_obj_lbl_1_bss_7C85C;
	s = lbl_1_bss_7C85C__fzgx_offset_70;
	s = lbl_1_bss_7C85C__fzgx_offset_71;
	s = *(u8 *)&lbl_1_bss_7C85C__fzgx_offset_72;
	s = *(u8 *)&lbl_1_bss_7C8CE__fzgx_offset_2;
	s = *(u8 *)&lbl_1_bss_7C914;
	s = *(u8 *)&lbl_1_bss_7C948;
	s = *(u8 *)&lbl_1_bss_7C94C;
	s = *(u8 *)&lbl_1_bss_7CA58;
	s = *(u8 *)&lbl_1_bss_7E9E8__fzgx_offset_0;
	s = *(u8 *)&lbl_1_bss_7E9E8__fzgx_offset_14;
}
#pragma section code_type ".text"

#pragma section code_type ".fzgxpool"
static void fzgx_string_layout(void) {
    /* fzgx-allow: S2 layout primer: MWCC emits string literals in first-use order; the section is dropped at integration */
    OSReport("ghost.c");
    OSReport("GhostCalc");
    OSReport("GhostDisp");
    OSReport("story_ghost/%s");
    OSReport("StoryGhost : %s  %d\n");
    OSReport("./staff_ghost/ghost%d.dat");
    OSReport("pcarobj[%d]\n");
    OSReport("carobj[%d]\n");
    OSReport("save_???[%d]\n");
    OSReport("vehicle_parts/");
    OSReport("..");
    OSReport("vehicle/%s_e.arc.lz");
    OSReport("vehicle/%s_p.arc.lz");
    OSReport("vehicle/");
    OSReport("result_code: %d\n");
}
#pragma section code_type ".text"

s32 fn_1_EB4BC(void) {
	s32 j;
	s32 count;
	Entry_28 tmp;
	void* tmpbuf;
	s32 i;

	if (fn_1_B7C00() != 0) {
		return 1;
	}

	if (lbl_1_bss_7E9E8__fzgx_offset_14 == 0) {
		return 0;
	}

	if (fn_1_B7CD4() == 0) {
		OSReport((const char*)(u8 *)"result_code: %d\n", fn_1_B7C5C());
		lbl_1_bss_7E9E8__fzgx_offset_14 = 0;
		return 1;
	}

	for (i = 0; i < 127; i++) {
		if ((*((i) + lbl_1_bss_77380)).unk_24 != 0 && lbl_1_bss_77380[i].unk_2C != 0) {
			void* src = (*((i) + lbl_1_bss_77380)).unk_2C;
			void* buf;

			fn_80008BA8(&fzgx_obj_lbl_1_bss_7B1AC[i], src, 0x28);

			if ((*((i) + fzgx_obj_lbl_1_bss_7C584)) != 0) {
				fn_1_46B4(lbl_801A6410, (*((i) + fzgx_obj_lbl_1_bss_7C584)), (u8 *)"ghost.c", 0x67c);
			}

			buf = fn_1_4630(lbl_801A6410, 0x3e80, (u8 *)"ghost.c", 0x67e);
			fn_80008BA8(buf, (u8*)src + 0x28, 0x3e80);
			fn_1_46B4(lbl_801A6410, (*((i) + lbl_1_bss_77380)).unk_2C, (u8 *)"ghost.c", 0x682);
			(*((i) + lbl_1_bss_77380)).unk_2C = 0;

			fzgx_obj_lbl_1_bss_7C584[i] = fn_1_4630(lbl_801A6410, 0x3e80, (u8 *)"ghost.c", 0x685);
			fn_80008BA8((*((i) + fzgx_obj_lbl_1_bss_7C584)), buf, 0x3e80);
			fn_1_46B4(lbl_801A6410, buf, (u8 *)"ghost.c", 0x689);
		} else {
			fn_80008BEC(&fzgx_obj_lbl_1_bss_7B1AC[i], 0, 0x28);
			fzgx_obj_lbl_1_bss_7C584[i] = 0;
		}
	}

	count = 0;
	for (i = 0; i < 127; i++) {
		if ((*((i) + fzgx_obj_lbl_1_bss_7C584)) != 0) {
			count++;
		}
	}

	for (i = 0; i < count - 1; i++) {
		for (j = i; j < count; j++) {
			if ((((*((i) + fzgx_obj_lbl_1_bss_7B1AC)).unk_26) + (((*((i) + fzgx_obj_lbl_1_bss_7B1AC)).unk_25 * 1000) + ((*((i) + fzgx_obj_lbl_1_bss_7B1AC)).unk_24 * 60000))) >
				((((*((j) + fzgx_obj_lbl_1_bss_7B1AC)).unk_25 * 1000) + (60000 * (*((j) + fzgx_obj_lbl_1_bss_7B1AC)).unk_24)) + ((*((j) + fzgx_obj_lbl_1_bss_7B1AC)).unk_26))) {
				tmp = (*((i) + fzgx_obj_lbl_1_bss_7B1AC));
				fzgx_obj_lbl_1_bss_7B1AC[i] = (*((j) + fzgx_obj_lbl_1_bss_7B1AC));
				fzgx_obj_lbl_1_bss_7B1AC[j] = tmp;

				tmpbuf = (*((i) + fzgx_obj_lbl_1_bss_7C584));
				fzgx_obj_lbl_1_bss_7C584[i] = (*((j) + fzgx_obj_lbl_1_bss_7C584));
				fzgx_obj_lbl_1_bss_7C584[j] = tmpbuf;
			}
		}
	}

	lbl_1_bss_7E9E8__fzgx_offset_14 = 0;
	return 1;
}
/* fzgx:end fn_1_EB4BC */

/* fzgx:begin fn_1_EB85C */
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

/* fzgx:begin fn_1_EB8F4 noprologue */
#include "ppc_intrinsics.h"
#include "dolphin/types.h"
#include "rel/main_rel/ghost.h"
#include "font.h"


extern u32 lbl_801A66B4;
extern u32 lbl_801A66A0;
typedef union { struct { u8 r, g, b, a; }; u32 word; } PanelColor;
extern u32 lbl_1_rodata_6B70;
extern u32 lbl_1_rodata_6B74;
extern u32 lbl_1_rodata_6B78;
extern u32 lbl_1_rodata_6B7C;
extern u32 lbl_1_rodata_6B80;
extern u32 lbl_1_rodata_6B84;
extern u32 lbl_1_rodata_6B88;
extern u32 lbl_1_rodata_6B8C;
extern u32 lbl_1_rodata_6B90;
#define PANEL_COLOR(x) (*(const PanelColor *)&(x))
extern f32 lbl_1_rodata_26F8[22];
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
extern u8 fn_1_B7C00(void);
extern int fn_1_B7E98(int);
extern void fn_1_EC910(void);
extern void fn_1_F1D70(void);
extern s32 fn_1_F21B8(s32);
extern void fn_1_53B14(u8 *, f32, f32, f32, f32, f32);
extern void fn_1_53C9C(u8 *, f32, f32, f32, f32, f32, const char *);
extern void fn_1_BFE20(s16, s16, f32, f32, f32, f32, f32);
extern u32 ghost_test_flag(s32);
extern void fn_1_A2D84(u32);
extern void fn_1_F1E30(s32);
extern void fn_1_F1ED0(s32);
extern int fn_1_4F734(FontDrawPacket *);
extern void fn_1_49410(void);
extern void fn_1_49614(void);
extern void fn_1_4955C(f32, f32);
extern void fn_1_4966C(f32, f32);
extern void fn_1_4954C(f32);
extern void fn_1_495B0(u32);
extern void fn_1_49590(f32);
extern void fn_1_12EF80(s16, s16 *, s16 *);
extern void fn_1_49514(u32 *);
extern void fn_1_496FC(f32, f32);
extern void fn_1_4AE0C(const char *, ...);
extern s32 fn_1_F2280(s32);
extern void *fn_1_7F49C(s16, s16, void *);
extern f32 lbl_8006D188(s16);

extern void ghost_reset(void);
extern void fn_1_ECE00(void);
extern void fn_1_ECF68(void);
extern void fn_1_ED540(void);
extern void fn_1_EE530(void);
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
extern void fn_1_F0168(void);
u8 lbl_1_data_3E358[12] = "OVERTAKE";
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
static union { u32 w[52]; u32 v[52]; } fzgx_pool_init_lbl_1_data_3E358__fzgx_offset_C = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    0x4A554D50, 0x0, 0x454E454D, 0x59484954, 0x0, 0x57414C4C, 0x48495400, 0x53494445,
    0x42595349, 0x44450000, 0x53544152, 0x54000000, 0x474F414C, 0x0, 0x4C415000, (u32)lbl_1_data_3E358__fzgx_offset_0,
    (u32)lbl_1_data_3E364__fzgx_offset_0, (u32)lbl_1_data_3E36C__fzgx_offset_0, (u32)lbl_1_data_3E378__fzgx_offset_0, (u32)lbl_1_data_3E380__fzgx_offset_0, (u32)lbl_1_data_3E38C__fzgx_offset_0, (u32)lbl_1_data_3E394__fzgx_offset_0, (u32)lbl_1_data_3E39C__fzgx_offset_0, 0x67686F73,
    0x7430302E, 0x62696E00, 0x67686F73, 0x7430312E, 0x62696E00, 0x67686F73, 0x7430322E, 0x62696E00,
    (u32)lbl_1_data_3E3C0__fzgx_offset_0, (u32)lbl_1_data_3E3CC__fzgx_offset_0, (u32)lbl_1_data_3E3D8__fzgx_offset_0, (u32)fn_1_ECDFC__fzgx_offset_0, (u32)fn_1_ECE04__fzgx_offset_0, (u32)fn_1_ECF88__fzgx_offset_0, (u32)fn_1_EE3F4__fzgx_offset_0, (u32)fn_1_EEB44__fzgx_offset_0,
    (u32)fn_1_EF5DC__fzgx_offset_0, (u32)fn_1_EF764__fzgx_offset_0, (u32)fn_1_EF85C__fzgx_offset_0, (u32)fn_1_EF920__fzgx_offset_0, (u32)fn_1_EF978__fzgx_offset_0, (u32)fn_1_EFA18__fzgx_offset_0, (u32)fn_1_EF0A4__fzgx_offset_0, (u32)fn_1_EF484__fzgx_offset_0,
    (u32)fn_1_EF4F4__fzgx_offset_0, (u32)fn_1_EFA88__fzgx_offset_0, (u32)fn_1_EFA4C__fzgx_offset_0, (u32)fn_1_F0164__fzgx_offset_0
}};
static union { u32 w[17]; void (*v[17])(void); } fzgx_pool_init_lbl_1_data_3E434 = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    (u32)fn_1_ECE00__fzgx_offset_0, (u32)fn_1_ECF68__fzgx_offset_0, (u32)fn_1_ED540__fzgx_offset_0, (u32)fn_1_EE530__fzgx_offset_0, (u32)fn_1_EF0A0__fzgx_offset_0, (u32)fn_1_EF5E0__fzgx_offset_0, (u32)fn_1_EF768__fzgx_offset_0, (u32)fn_1_EF860__fzgx_offset_0,
    (u32)fn_1_EF924__fzgx_offset_0, (u32)fn_1_EF97C__fzgx_offset_0, (u32)fn_1_EFA1C__fzgx_offset_0, (u32)fn_1_EF0A8__fzgx_offset_0, (u32)fn_1_EF488__fzgx_offset_0, (u32)fn_1_EF4F8__fzgx_offset_0, (u32)fn_1_EFA8C__fzgx_offset_0, (u32)ghost_reset__fzgx_offset_0,
    (u32)fn_1_F0168__fzgx_offset_0
}};
char fzgx_pool_lbl_1_data_3E478[20] = "Original Machine";
u32 lbl_1_data_3E48C[1] = {0};
u32 lbl_1_data_3E490[5] = {0x8349838A, 0x83578369, 0x838B837D, 0x83568393, 0x00000000};
static union { u32 w[6]; char *v[6]; } fzgx_pool_init_lbl_1_data_3E4A4 = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    (u32)lbl_1_data_3E478__fzgx_offset_0, (u32)lbl_1_data_3E48C__fzgx_offset_0, (u32)lbl_1_data_3E48C__fzgx_offset_0, (u32)lbl_1_data_3E48C__fzgx_offset_0, (u32)lbl_1_data_3E48C__fzgx_offset_0, (u32)lbl_1_data_3E490__fzgx_offset_0
}};
char lbl_1_data_3E4BC[12] = "Staff Ghost";
u32 lbl_1_data_3E4C8[5] = {0x8358835E, 0x83628374, 0x8353815B, 0x83588367, 0x00000000};
static union { u32 w[6]; char *v[6]; } fzgx_pool_init_lbl_1_data_3E4DC = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    (u32)lbl_1_data_3E4BC__fzgx_offset_0, (u32)lbl_1_data_3E48C__fzgx_offset_0, (u32)lbl_1_data_3E48C__fzgx_offset_0, (u32)lbl_1_data_3E48C__fzgx_offset_0, (u32)lbl_1_data_3E48C__fzgx_offset_0, (u32)lbl_1_data_3E4C8__fzgx_offset_0
}};
char fzgx_pool_lbl_1_data_3E4F4[16] = "SELECT GHOST";
char fzgx_pool_lbl_1_data_3E504[16] = "GHOST SELECT";
static char *fzgx_pool_init_lbl_1_data_3E514[6] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    (char *)lbl_1_data_3E4F4__fzgx_offset_0, (char *)lbl_1_data_3E48C__fzgx_offset_0, (char *)lbl_1_data_3E48C__fzgx_offset_0, (char *)lbl_1_data_3E48C__fzgx_offset_0, (char *)lbl_1_data_3E48C__fzgx_offset_0, (char *)lbl_1_data_3E504__fzgx_offset_0
};
u32 lbl_1_data_3E52C = 0xFFFFFFFF;
static union { u32 w[33]; u32 v[33]; } fzgx_pool_init_lbl_1_data_3E358__fzgx_offset_1D8 = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    0xFFFFFFFF, 0xFFFF0000, 0xFFFFFFFF, 0xC, 0x1D, 0xE, 0x17, 0x4,
    0x0, 0x16, 0x1D, 0xC, 0x17, 0x16, 0x0, 0x1D,
    0x1B, 0x4, 0xF, 0x4, 0x0, 0x1D, 0x11, 0x15,
    0xC, 0x14, 0x0, 0x27, 0x5, 0x1F, 0x4, 0x28,
    0x1F
}};
u32 lbl_1_data_3E5B4[30] = {0x0003B3C4, 0x000382B3, 0x001382E7, 0x0013B38B, 0x0020F129, 0x00000000, 0x0010714B, 0x002192B1, 0x001230A9, 0x0021A322, 0x0011A225, 0x00000000, 0x0022838D, 0x00218381, 0x0023B075, 0x00232128, 0x00232328, 0x00000000, 0x0023A28A, 0x00209351, 0x00206394, 0x0023B04C, 0x0020310C, 0x00000000, 0x001062B2, 0x001260B2, 0x00206345, 0x00312110, 0x003322E4, 0x0002E37D};
static union { u32 w[59]; u32 v[59]; } fzgx_pool_init_lbl_1_data_3E358__fzgx_offset_2D4 = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    0x67686F73, 0x742E6300, 0x47686F73, 0x7443616C, 0x63000000, 0x47686F73, 0x74446973, 0x70000000,
    0x73746F72, 0x795F6768, 0x6F73742F, 0x25730000, 0x53746F72, 0x7947686F, 0x7374203A, 0x20257320,
    0x2025640A, 0x0, 0x2E2F7374, 0x6166665F, 0x67686F73, 0x742F6768, 0x6F737425, 0x642E6461,
    0x74000000, 0x70636172, 0x6F626A5B, 0x25645D0A, 0x0, 0x6361726F, 0x626A5B25, 0x645D0A00,
    0x73617665, 0x5F3F3F3F, 0x5B25645D, 0xA000000, 0x76656869, 0x636C655F, 0x70617274, 0x732F0000,
    0x2E2E0000, 0x76656869, 0x636C652F, 0x25735F65, 0x2E617263, 0x2E6C7A00, 0x76656869, 0x636C652F,
    0x25735F70, 0x2E617263, 0x2E6C7A00, 0x76656869, 0x636C652F, 0x0, 0x72657375, 0x6C745F63,
    0x6F64653A, 0x2025640A, 0x0
}};
static union { u32 w[4]; char v[16]; } fzgx_pool_init_lbl_1_data_3E718 = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    0x25303264, 0x3A253032, 0x643A2530, 0x33640000
}};
static union { u32 w[1]; char v[4]; } fzgx_pool_init_lbl_1_data_3E728 = {{  /* fzgx-allow: A1 retail data bytes and bindings */
    0x25730000
}};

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
extern Obj_1_bss_8B3A0 lbl_1_bss_8B3A0;
extern Obj_1_bss_9F8 lbl_1_bss_9F8;
#define PF(p,o) ((p).floats[(o)/4])
#define PW(p,o) ((p).words[(o)/4])
#define PH(p,o) ((p).shorts[(o)/2])
#define PC(p,o) ((p).colors[(o)/4])
#define PB(p,o) (*((u8 *)&(p)+(o)))

#pragma fp_contract off
/* file-scope objects of the retail TU (from a matched sibling), in retail order: MWCC addresses them off one section base */
u32 fzgx_obj_lbl_1_bss_7B180[2];
u32 fzgx_obj_lbl_1_bss_7B188[2];
u32 lbl_1_bss_7B190[2];
u32 lbl_1_bss_7B198;
u32 lbl_1_bss_7B19C[2];
s32 fzgx_obj_lbl_1_bss_7B1A4;
u32 lbl_1_bss_7B1A4__fzgx_offset_4;
u8 fzgx_obj_lbl_1_bss_7B1AC;
u8 lbl_1_bss_7B1AC__fzgx_offset_1;
u16 lbl_1_bss_7B1AC__fzgx_offset_2;
u32 lbl_1_bss_7B1AC__fzgx_offset_4[1269];
u8 fzgx_obj_lbl_1_bss_7C584;
u8 lbl_1_bss_7C584__fzgx_offset_1;
u16 lbl_1_bss_7C584__fzgx_offset_2;
u32 lbl_1_bss_7C584__fzgx_offset_4[176];
u32 lbl_1_bss_7C848[2];
u32 lbl_1_bss_7C850[3];
u32 fzgx_obj_lbl_1_bss_7C85C[28];
u8 lbl_1_bss_7C85C__fzgx_offset_70;
u8 lbl_1_bss_7C85C__fzgx_offset_71;
u16 lbl_1_bss_7C85C__fzgx_offset_72;
u32 lbl_1_bss_7C8CE__fzgx_offset_2[17];
u32 lbl_1_bss_7C914[13];
u32 lbl_1_bss_7C948;
u32 lbl_1_bss_7C94C[67];
u32 lbl_1_bss_7CA58[2020];
u32 lbl_1_bss_7E9E8__fzgx_offset_0[4];
s32 lbl_1_bss_7E9E8__fzgx_offset_10;
s32 lbl_1_bss_7E9E8__fzgx_offset_14;
u8 lbl_1_bss_7EA00;
u8 lbl_1_bss_7EA00__fzgx_offset_1;
u16 lbl_1_bss_7EA00__fzgx_offset_2;
s32 lbl_1_bss_7EA00__fzgx_offset_4;
s32 lbl_1_bss_7EA00__fzgx_offset_8;
u8 lbl_1_bss_7EA00__fzgx_offset_C;
u8 lbl_1_bss_7EA00__fzgx_offset_D;
u16 lbl_1_bss_7EA00__fzgx_offset_E;
s32 lbl_1_bss_7EA00__fzgx_offset_10;
u32 lbl_1_bss_7EA00__fzgx_offset_14[9];

#pragma section code_type ".fzgxpool"
static void fzgx_bss_layout(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
    s = *(u8 *)&fzgx_obj_lbl_1_bss_7B180;
    s = *(u8 *)&fzgx_obj_lbl_1_bss_7B188;
    s = *(u8 *)&lbl_1_bss_7B190;
    s = *(u8 *)&lbl_1_bss_7B198;
    s = *(u8 *)&lbl_1_bss_7B19C;
    s = *(u8 *)&fzgx_obj_lbl_1_bss_7B1A4;
    s = *(u8 *)&lbl_1_bss_7B1A4__fzgx_offset_4;
    s = fzgx_obj_lbl_1_bss_7B1AC;
    s = lbl_1_bss_7B1AC__fzgx_offset_1;
    s = *(u8 *)&lbl_1_bss_7B1AC__fzgx_offset_2;
    s = *(u8 *)&lbl_1_bss_7B1AC__fzgx_offset_4;
    s = fzgx_obj_lbl_1_bss_7C584;
    s = lbl_1_bss_7C584__fzgx_offset_1;
    s = *(u8 *)&lbl_1_bss_7C584__fzgx_offset_2;
    s = *(u8 *)&lbl_1_bss_7C584__fzgx_offset_4;
    s = *(u8 *)&lbl_1_bss_7C848;
    s = *(u8 *)&lbl_1_bss_7C850;
    s = *(u8 *)&fzgx_obj_lbl_1_bss_7C85C;
    s = lbl_1_bss_7C85C__fzgx_offset_70;
    s = lbl_1_bss_7C85C__fzgx_offset_71;
    s = *(u8 *)&lbl_1_bss_7C85C__fzgx_offset_72;
    s = *(u8 *)&lbl_1_bss_7C8CE__fzgx_offset_2;
    s = *(u8 *)&lbl_1_bss_7C914;
    s = *(u8 *)&lbl_1_bss_7C948;
    s = *(u8 *)&lbl_1_bss_7C94C;
    s = *(u8 *)&lbl_1_bss_7CA58;
    s = *(u8 *)&lbl_1_bss_7E9E8__fzgx_offset_0;
    s = *(u8 *)&lbl_1_bss_7E9E8__fzgx_offset_10;
    s = *(u8 *)&lbl_1_bss_7E9E8__fzgx_offset_14;
    s = lbl_1_bss_7EA00;
    s = lbl_1_bss_7EA00__fzgx_offset_1;
    s = *(u8 *)&lbl_1_bss_7EA00__fzgx_offset_2;
    s = *(u8 *)&lbl_1_bss_7EA00__fzgx_offset_4;
    s = *(u8 *)&lbl_1_bss_7EA00__fzgx_offset_8;
    s = lbl_1_bss_7EA00__fzgx_offset_C;
    s = lbl_1_bss_7EA00__fzgx_offset_D;
    s = *(u8 *)&lbl_1_bss_7EA00__fzgx_offset_E;
    s = *(u8 *)&lbl_1_bss_7EA00__fzgx_offset_10;
    s = *(u8 *)&lbl_1_bss_7EA00__fzgx_offset_14;
}
#pragma section code_type ".text"


void fn_1_EB8F4(void)
{
    Obj_1_bss_7B180 *bssBase = ((void *)&fzgx_obj_lbl_1_bss_7B180);
#define lbl_1_bss_7B180 (*bssBase)
    DrawPacket arrow;
    DrawPacket selection;
    DrawPacket badge;
    char name[32];
    u32 panelColor;
    u32 selectionColor;
    u32 staffOnColor;
    u32 staffOffColor;
    u32 badgeColor;
    u32 ghostOnColor;
    u32 ghostOffColor;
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

    panelColor = lbl_1_rodata_6B70;
    if (fn_1_B7C00()) return;
    if ((fzgx_obj_lbl_1_bss_7B1A4) == 0) return;
    if (fn_1_B7E98(0) == 0 && fn_1_B7E98(1) == 0) {
        fn_1_EC910();
        return;
    }
    if (lbl_1_bss_8B3A0.unk_90 != (lbl_1_bss_7E9E8__fzgx_offset_10)) {
        lbl_1_bss_7E9E8__fzgx_offset_10 = lbl_1_bss_8B3A0.unk_90;
        lbl_1_bss_7EA00 = 0;
        fn_1_F1D70();
        lbl_1_bss_7EA00__fzgx_offset_10 = 0;
    }
    {
        u32 padB, padA;
        if (((padA = lbl_1_bss_9F8.unk_10) & 1) || ((padB = lbl_1_bss_9F8.unk_12) & 1) ||
            ((padA >> 1) & 1) || ((padB >> 1) & 1) || ((lbl_1_bss_9F8.unk_8 >> 9) & 1)) {
            lbl_1_bss_7EA00 = 0;
            fn_1_F1D70();
            lbl_1_bss_7EA00__fzgx_offset_10 = 0;
        }
    }
    if (fn_1_F21B8(lbl_1_bss_8B3A0.unk_90)) {
        hasStaff = 1;
        count = 1;
    } else {
        hasStaff = 0;
        count = 0;
    }
    if ((fzgx_obj_lbl_1_bss_7B1A4) != 0) {
        for (i = 0; i < 127; i++) {
            if (lbl_1_bss_8B3A0.unk_90 == ((GhostRow *)(&fzgx_obj_lbl_1_bss_7B1AC))[i].course) count++;
        }
    }
    if (count == 0) return;
    oldTimer = (*(u32 *)&lbl_1_bss_7EA00__fzgx_offset_4);
    lbl_1_bss_7EA00__fzgx_offset_4 = oldTimer - 1;
    if (oldTimer > 0) {
        t = (20 - (lbl_1_bss_7EA00__fzgx_offset_4)) / lbl_1_rodata_6B94;
        if (count < 7) {
            height = count * 244 / 7;
            fn_1_53B14((u8 *)&panelColor, lbl_1_rodata_6B98,
                (210 - ((244 - height) >> 1)),
                lbl_1_rodata_6B9C * t, t * (height + 10), lbl_1_rodata_6BA0);
        } else {
            fn_1_53B14((u8 *)&panelColor, lbl_1_rodata_6B98, lbl_1_rodata_6BA4,
                lbl_1_rodata_6B9C * t, lbl_1_rodata_6BA8 * t, lbl_1_rodata_6BA0);
        }
        return;
    }
    {
        fn_1_53C9C((u8 *)&panelColor,
            lbl_1_rodata_6BAC, lbl_1_rodata_6BB0, lbl_1_rodata_6BB4, lbl_1_rodata_6BB8, lbl_1_rodata_6BBC,
            fzgx_pool_init_lbl_1_data_3E514[lbl_801A66B4]);
    }
    if (count < 7) {
        height = count * 244 / 7;
        fn_1_53B14((u8 *)&panelColor, lbl_1_rodata_6BC0,
            (210 - ((244 - height) >> 1)), lbl_1_rodata_6BC4,
            (height + 10), lbl_1_rodata_6BA0);
        fn_1_BFE20(0x265, 0x58, lbl_1_rodata_6BC8, lbl_1_rodata_6BCC,
            height, lbl_1_rodata_6B60, lbl_1_rodata_6BD0);
    } else {
        fn_1_53B14((u8 *)&panelColor, lbl_1_rodata_6BC0, lbl_1_rodata_6BA4,
            lbl_1_rodata_6BC4, lbl_1_rodata_6BA8, lbl_1_rodata_6BA0);
        fn_1_BFE20(0x265, 0x58, lbl_1_rodata_6BC8, lbl_1_rodata_6BCC,
            lbl_1_rodata_6BD4, (lbl_1_bss_7EA00__fzgx_offset_10) / (f32)count, lbl_1_rodata_6BD8 / count);
    }
    if ((lbl_1_bss_9F8.unk_8 >> 10) & 1) {
        if (lbl_1_bss_7EA00 == 0 && hasStaff) {
            index = 0;
        } else {
            matches = 0;
            for (index = 0; index < 127; index++) {
                if (lbl_1_bss_8B3A0.unk_90 == ((GhostRow *)(&fzgx_obj_lbl_1_bss_7B1AC))[index].course) {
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
        if ((s32)ghost_test_flag(index) == 0) fn_1_A2D84(0xA9011100);
        else fn_1_A2D84(0xA9011000);
        if ((s32)ghost_test_flag(marked) == 0) {
            int activeCount = 0;
            for (i = 0; i < 127; i++) {
                if ((u32)activeCount >= 4) fn_1_F1E30(i);
                if ((s32)ghost_test_flag(i) != 0) activeCount++;
            }
        }
        fn_1_F1ED0(marked);
    }
    if (((lbl_1_bss_9F8.unk_10 >> 3) & 1) || ((lbl_1_bss_9F8.unk_12 >> 3) & 1)) {
        fn_1_A2D84(0xA9011300);
        lbl_1_bss_7EA00 = (lbl_1_bss_7EA00 + count - 1) % count;
    } else if (((lbl_1_bss_9F8.unk_10 >> 2) & 1) || ((lbl_1_bss_9F8.unk_12 >> 2) & 1)) {
        fn_1_A2D84(0xA9011300);
        lbl_1_bss_7EA00 = (lbl_1_bss_7EA00 + count + 1) % count;
    }
    cursor = lbl_1_bss_7EA00;
    if (cursor < (s32)(*(u32 *)&lbl_1_bss_7EA00__fzgx_offset_10)) (*(u32 *)&lbl_1_bss_7EA00__fzgx_offset_10) = cursor;
    if (cursor - (s32)(*(u32 *)&lbl_1_bss_7EA00__fzgx_offset_10) > 6) (*(u32 *)&lbl_1_bss_7EA00__fzgx_offset_10) = cursor - 6;
    if ((lbl_1_bss_7EA00__fzgx_offset_10) < 0) (lbl_1_bss_7EA00__fzgx_offset_10) = 0;
    if (lbl_1_bss_7EA00__fzgx_offset_10 > count - 7) (lbl_1_bss_7EA00__fzgx_offset_10) = count - 7;
    if (count > 7) {
        if ((lbl_1_bss_7EA00__fzgx_offset_10) > 0) {
            arrow = *(DrawPacket *)lbl_1_rodata_26F8;
            PW(arrow,0) = 0x9A00;
            PF(arrow,4) = lbl_1_rodata_6BDC;
            PF(arrow,8) = lbl_1_rodata_6BE0;
            PW(arrow,0x30) = 10;
            PW(arrow,0x38) = lbl_1_rodata_6B74;
            PH(arrow,0x28) = 0x4000;
            PF(arrow,0x10) *= lbl_1_rodata_6BE8 + lbl_1_rodata_6BF0 * PPC_FABS(lbl_8006D188((lbl_801A66A0 << 9)));
            PF(arrow,0x14) *= lbl_1_rodata_6BE8 + lbl_1_rodata_6BF0 * PPC_FABS(lbl_8006D188((lbl_801A66A0 << 9)));
            PF(arrow,0x2C) = lbl_1_rodata_6BF8 - lbl_1_rodata_6C00 * PPC_FABS(lbl_8006D188((lbl_801A66A0 << 9)));
            fn_1_4F734(&arrow.packet);
        }
        if (lbl_1_bss_7EA00__fzgx_offset_10 < count - 7) {
            arrow = *(DrawPacket *)lbl_1_rodata_26F8;
            PW(arrow,0) = 0x9A00;
            PF(arrow,4) = lbl_1_rodata_6BDC;
            PF(arrow,8) = lbl_1_rodata_6C08;
            PW(arrow,0x30) = 10;
            PW(arrow,0x38) = lbl_1_rodata_6B78;
            PH(arrow,0x28) = -0x4000;
            PF(arrow,0x10) *= lbl_1_rodata_6BE8 + lbl_1_rodata_6BF0 * PPC_FABS(lbl_8006D188((lbl_801A66A0 << 9)));
            PF(arrow,0x14) *= lbl_1_rodata_6BE8 + lbl_1_rodata_6BF0 * PPC_FABS(lbl_8006D188((lbl_801A66A0 << 9)));
            PF(arrow,0x2C) = lbl_1_rodata_6BF8 - lbl_1_rodata_6C00 * PPC_FABS(lbl_8006D188((lbl_801A66A0 << 9)));
            fn_1_4F734(&arrow.packet);
        }
    }
    selection = *(DrawPacket *)lbl_1_rodata_26F8;
    PW(selection,0) = 18;
    PF(selection,0x10) = lbl_1_rodata_6C0C;
    PF(selection,0x14) = lbl_1_rodata_6C10;
    PF(selection,4) = lbl_1_rodata_6C14;
    PF(selection,8) = (88 + (lbl_1_bss_7EA00 - (lbl_1_bss_7EA00__fzgx_offset_10)) * 35);
    PF(selection,0x2C) = lbl_1_rodata_6C18;
    selectionColor = lbl_1_rodata_6B7C;
    ((u8 *)&selectionColor)[2] = lbl_1_rodata_6C20 + lbl_1_rodata_6C28 * PPC_FABS(lbl_8006D188((lbl_801A66A0 << 9)));
    PF(selection,0xc) = lbl_1_rodata_6C30;
    PW(selection,0x38) = selectionColor;
    fn_1_4F734(&selection.packet);
    fn_1_49410();
    fn_1_49614();
    fn_1_4955C(lbl_1_rodata_6C34, lbl_1_rodata_6C34);
    fn_1_4966C(lbl_1_rodata_6C38, lbl_1_rodata_6B60);
    fn_1_4954C(lbl_1_rodata_6C3C);
    if ((s32)lbl_801A66B4 != 5) {
        fn_1_495B0(0x80000000);
        fn_1_49590(lbl_1_rodata_6BBC);
        fn_1_4966C(lbl_1_rodata_6B60, lbl_1_rodata_6B60);
    }
    if (count != 0) {
        current = lbl_1_bss_7EA00__fzgx_offset_10;
        shown = 0;
        row = 0;
        while (current < 127) {
            if (shown <= 6) {
                if (current == 0 && hasStaff) {
                    fn_1_12EF80(lbl_1_bss_8B3A0.unk_90, &courseA, &courseB);
                    courseIndex = courseB + (courseA - 1) * 6;
                    if ((s32)lbl_801A66B4 != 5) fn_1_4966C(lbl_1_rodata_6B60, lbl_1_rodata_6B60);
                    if ((s32)ghost_test_flag(0) != 0) {
                        staffOnColor = lbl_1_rodata_6B80;
                        fn_1_49514(&staffOnColor);
                    } else {
                        staffOffColor = lbl_1_rodata_6B84;
                        fn_1_49514(&staffOffColor);
                    }
                    fn_1_496FC(lbl_1_rodata_6C40, (row + 92));
                    fn_1_4AE0C(fzgx_pool_init_lbl_1_data_3E4DC.v[lbl_801A66B4]);
                    fn_1_496FC(lbl_1_rodata_6C44, (row + 105));
                    fn_1_4966C(lbl_1_rodata_6C38, lbl_1_rodata_6B60);
                    courseIndex = lbl_1_data_3E5B4[courseIndex];
                    fn_1_4AE0C(fzgx_pool_init_lbl_1_data_3E718.v, (courseIndex >> 20) & 255, (courseIndex >> 12) & 255, courseIndex & 4095);
                    if (fn_1_F2280(lbl_1_bss_8B3A0.unk_90)) {
                        badge = *(DrawPacket *)lbl_1_rodata_26F8;
                        PW(badge,0) = 0xA107;
                        PW(badge,0x30) = 10;
                        PF(badge,0x18) = lbl_1_rodata_6BBC;
                        PF(badge,0x20) = lbl_1_rodata_6C48;
                        PF(badge,4) = lbl_1_rodata_6C4C;
                        PF(badge,8) = (row + 99);
                        if (PPC_FABS(lbl_8006D188((lbl_801A66A0 << 9))) < lbl_1_rodata_6C50) {
                            pulse = lbl_1_rodata_6C50;
                        } else if (PPC_FABS(lbl_8006D188((lbl_801A66A0 << 9))) > lbl_1_rodata_6BF8) {
                            pulse = lbl_1_rodata_6BF8;
                        } else {
                            pulse = PPC_FABS(lbl_8006D188((lbl_801A66A0 << 9)));
                        }
                        PF(badge,0x10) = lbl_1_rodata_6C58 * (lbl_1_rodata_6C60 * pulse);
                        PF(badge,0x14) = lbl_1_rodata_6C68;
                        badgeColor = lbl_1_rodata_6B88;
                        ((u8 *)&badgeColor)[0] = lbl_1_rodata_6C70 + lbl_1_rodata_6C78 * PPC_FABS(lbl_8006D188((lbl_801A66A0 << 9)));
                        ((u8 *)&badgeColor)[1] = lbl_1_rodata_6C70 + lbl_1_rodata_6C78 * PPC_FABS(lbl_8006D188((lbl_801A66A0 << 9)));
                        ((u8 *)&badgeColor)[2] = lbl_1_rodata_6C70 + lbl_1_rodata_6C78 * PPC_FABS(lbl_8006D188((lbl_801A66A0 << 9)));
                        PF(badge,0xc) = lbl_1_rodata_6C80;
                        PW(badge,0x38) = badgeColor;
                        fn_1_4F734(&badge.packet);
                    }
                    shown++;
                    row += 35;
                } else {
                    if ((s32)lbl_801A66B4 != 5) fn_1_4966C(lbl_1_rodata_6B60, lbl_1_rodata_6B60);
                    matches = 0;
                    for (index = 0; index < 127; index++) {
                        if (lbl_1_bss_8B3A0.unk_90 == ((GhostRow *)(&fzgx_obj_lbl_1_bss_7B1AC))[index].course) {
                            if (hasStaff) {
                                if (matches == current - 1) { index++; break; }
                            } else {
                                if (matches == current) { index++; break; }
                            }
                            matches++;
                        }
                    }
                    if (index < 127) {
                        if ((s32)ghost_test_flag(index) != 0) {
                            ghostOnColor = lbl_1_rodata_6B8C;
                            fn_1_49514(&ghostOnColor);
                        } else {
                            ghostOffColor = lbl_1_rodata_6B90;
                            fn_1_49514(&ghostOffColor);
                        }
                        entry = (u8 *)&((GhostRow *)(&fzgx_obj_lbl_1_bss_7B1AC))[index];
                        if (entry[-0x25]) {
                            fn_1_496FC(lbl_1_rodata_6C40, (row + 92));
                            if (entry[-0x28] >= 0x29 && entry[-0x28] < 0x3a)
                                fn_1_4AE0C(fzgx_pool_init_lbl_1_data_3E728.v, fzgx_pool_init_lbl_1_data_3E4A4.v[lbl_801A66B4]);
                            else
                                fn_1_4AE0C(fzgx_pool_init_lbl_1_data_3E728.v, fn_1_7F49C(entry[-0x28], (s16)lbl_801A66B4, name));
                            fn_1_4966C(lbl_1_rodata_6C38, lbl_1_rodata_6B60);
                            fn_1_496FC(lbl_1_rodata_6C44, (row + 105));
                            fn_1_4AE0C(fzgx_pool_init_lbl_1_data_3E718.v, entry[-4], entry[-3], *(u16 *)(entry-2));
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
/* fzgx:end fn_1_EB8F4 */

/* fzgx:begin fn_1_EC900 */
// Return the current ghost state value.
u32 fn_1_EC900(void) {
    return lbl_1_bss_7B1A4;
}
/* fzgx:end fn_1_EC900 */

/* fzgx:begin fn_1_EC910 noprologue */
#include "dolphin/types.h"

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

typedef struct {
    u8 pad_0[0x90];
    s16 unk_90;
} GhostLoadState;

extern GhostLoadState lbl_1_bss_8B3A0;
extern void *lbl_801A6410;

extern int sprintf(char *, const char *, ...);
extern s32 fn_1_F21B8(s32);
extern s32 ghost_test_flag(s32);
extern void fn_1_46B4(void *, void *, const char *, int);
extern void *fn_1_4630(void *, u32, const char *, int);
extern void fn_1_F1960(u32, void *, u32);
extern void fn_1_F1D70(void);
extern void fn_80008BA8(void *, void *, u32);
extern void fn_80008BEC(void *, int, u32);

/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */
u32 fzgx_obj_lbl_1_bss_7B180[2];
u32 lbl_1_bss_7B188__fzgx_offset_0[2];
u32 lbl_1_bss_7B190__fzgx_offset_0[2];
u32 lbl_1_bss_7B198__fzgx_offset_0[1];
u32 lbl_1_bss_7B19C__fzgx_offset_0[2];
s32 lbl_1_bss_7B1A4__fzgx_offset_0;            /* load pending */
u32 lbl_1_bss_7B1A4__fzgx_offset_4;
GhostRecord lbl_1_bss_7B1AC__fzgx_offset_0[127];  /* ghost headers */
void *lbl_1_bss_7C584__fzgx_offset_0[127];      /* ghost data buffers */
void *lbl_1_bss_7C584__fzgx_offset_1FC[5];
void *lbl_1_bss_7C584__fzgx_offset_210[5];
void *lbl_1_bss_7C584__fzgx_offset_224[5];
void *lbl_1_bss_7C584__fzgx_offset_238[5];
void *lbl_1_bss_7C584__fzgx_offset_24C[5];
void *lbl_1_bss_7C584__fzgx_offset_260[5];
void *lbl_1_bss_7C584__fzgx_offset_274[5];
void *lbl_1_bss_7C584__fzgx_offset_288[5];
void *lbl_1_bss_7C584__fzgx_offset_29C[5];
u32 lbl_1_bss_7C584__fzgx_offset_2B0[5];
u32 lbl_1_bss_7C848__fzgx_offset_0[1];
u8 lbl_1_bss_7C848__fzgx_offset_4;
u8 lbl_1_bss_7C848__fzgx_offset_5;
u16 lbl_1_bss_7C848__fzgx_offset_6;
u32 lbl_1_bss_7C850__fzgx_offset_0[3];
u32 lbl_1_bss_7C85C__fzgx_offset_0[28];
u8 lbl_1_bss_7C85C__fzgx_offset_70;
u8 lbl_1_bss_7C8CD__fzgx_offset_0;
u8 lbl_1_bss_7C8CE__fzgx_offset_0;           /* loaded ghost count */
u8 lbl_1_bss_7C8CE__fzgx_offset_1;
u32 lbl_1_bss_7C8CE__fzgx_offset_2;
u8 lbl_1_bss_7C8CE__fzgx_offset_6;
u8 lbl_1_bss_7C8CE__fzgx_offset_7;
u16 lbl_1_bss_7C8CE__fzgx_offset_8;
u32 lbl_1_bss_7C8CE__fzgx_offset_A[15];
u32 lbl_1_bss_7C914__fzgx_offset_0[13];
u32 lbl_1_bss_7C948__fzgx_offset_0[1];
u32 lbl_1_bss_7C94C__fzgx_offset_0[1];
struct { s16 value[5]; } lbl_1_bss_7C94C__fzgx_offset_4;
u16 lbl_1_bss_7C94C__fzgx_offset_E;
struct { u32 value[5]; } lbl_1_bss_7C94C__fzgx_offset_10;
struct { u8 value[5][3]; } lbl_1_bss_7C94C__fzgx_offset_24;

extern void fn_1_ECE00(void);
extern void fn_1_ECF68(void);
extern void fn_1_ED540(void);
extern void fn_1_EE530(void);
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
extern void ghost_reset(void);
extern void fn_1_F0168(void);

/* the retail TU's .data up to this function's last string: MWCC addresses it off one section base */
u32 fzgx_pool_table_0[55] = {
    0x4F564552, 0x54414B45, 0x00000000, 0x4A554D50,
    0x00000000, 0x454E454D, 0x59484954, 0x00000000,
    0x57414C4C, 0x48495400, 0x53494445, 0x42595349,
    0x44450000, 0x53544152, 0x54000000, 0x474F414C,
    0x00000000, 0x4C415000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x67686F73, 0x7430302E,
    0x62696E00, 0x67686F73, 0x7430312E, 0x62696E00,
    0x67686F73, 0x7430322E, 0x62696E00, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000,
};
u32 fzgx_pool_funcs_DC[17] = { 0 };
u32 fzgx_pool_table_120[5] = { 0x4F726967, 0x696E616C, 0x204D6163, 0x68696E65, 0x00000000 };
u32 fzgx_pool_table_134[1] = { 0x00000000 };
u32 fzgx_pool_table_138[5] = { 0x8349838A, 0x83578369, 0x838B837D, 0x83568393, 0x00000000 };
u32 fzgx_pool_ptrs_14C[6] = { 0 };
u32 fzgx_pool_table_164[3] = { 0x53746166, 0x66204768, 0x6F737400 };
u32 fzgx_pool_table_170[5] = { 0x8358835E, 0x83628374, 0x8353815B, 0x83588367, 0x00000000 };
u32 fzgx_pool_ptrs_184[6] = { 0 };
u32 fzgx_pool_table_19C[78] = {
    0x53454C45, 0x43542047, 0x484F5354, 0x00000000,
    0x47484F53, 0x54205345, 0x4C454354, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0xFFFFFFFF, 0xFFFFFFFF,
    0xFFFF0000, 0xFFFFFFFF, 0x0000000C, 0x0000001D,
    0x0000000E, 0x00000017, 0x00000004, 0x00000000,
    0x00000016, 0x0000001D, 0x0000000C, 0x00000017,
    0x00000016, 0x00000000, 0x0000001D, 0x0000001B,
    0x00000004, 0x0000000F, 0x00000004, 0x00000000,
    0x0000001D, 0x00000011, 0x00000015, 0x0000000C,
    0x00000014, 0x00000000, 0x00000027, 0x00000005,
    0x0000001F, 0x00000004, 0x00000028, 0x0000001F,
    0x0003B3C4, 0x000382B3, 0x001382E7, 0x0013B38B,
    0x0020F129, 0x00000000, 0x0010714B, 0x002192B1,
    0x001230A9, 0x0021A322, 0x0011A225, 0x00000000,
    0x0022838D, 0x00218381, 0x0023B075, 0x00232128,
    0x00232328, 0x00000000, 0x0023A28A, 0x00209351,
    0x00206394, 0x0023B04C, 0x0020310C, 0x00000000,
    0x001062B2, 0x001260B2, 0x00206345, 0x00312110,
    0x003322E4, 0x0002E37D,
};
char fzgx_pool_str_2D4[8] = "ghost.c";
char fzgx_pool_str_2DC[12] = "GhostCalc";
char fzgx_pool_str_2E8[12] = "GhostDisp";
char fzgx_pool_str_2F4[16] = "story_ghost/%s";
char fzgx_pool_str_304[24] = "StoryGhost : %s  %d\n";
char fzgx_pool_str_31C[28] = "./staff_ghost/ghost%d.dat";
char fzgx_pool_str_338[16] = "pcarobj[%d]\n";
char fzgx_pool_str_348[12] = "carobj[%d]\n";
char fzgx_pool_str_354[16] = "save_\?\?\?[%d]\n";
char fzgx_pool_str_364[16] = "vehicle_parts/";
char fzgx_pool_str_374[4] = "..";
char fzgx_pool_str_378[20] = "vehicle/%s_e.arc.lz";
char fzgx_pool_str_38C[20] = "vehicle/%s_p.arc.lz";
char fzgx_pool_str_3A0[12] = "vehicle/";
char fzgx_pool_str_3AC[20] = "result_code: %d\n";
char fzgx_pool_str_3C0[16] = "%02d:%02d:%03d";
char fzgx_pool_str_3D0[4] = "%s";
char fzgx_pool_str_3D4[16] = "ghost_data[%d]\n";

#pragma section code_type ".fzgxpool"
static void fzgx_bss_layout(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
    s = *(u8 *)&fzgx_obj_lbl_1_bss_7B180;
    s = *(u8 *)&lbl_1_bss_7B188__fzgx_offset_0;
    /* Native section-order primer. */ (void)*(volatile u8 *)&lbl_1_bss_7B190__fzgx_offset_0;
    /* Native section-order primer. */ (void)*(volatile u8 *)&lbl_1_bss_7B198__fzgx_offset_0;
    /* Native section-order primer. */ (void)*(volatile u8 *)&lbl_1_bss_7B19C__fzgx_offset_0;
    s = *(u8 *)&lbl_1_bss_7B1A4__fzgx_offset_0;
    s = *(u8 *)&lbl_1_bss_7B1A4__fzgx_offset_4;
    s = *(u8 *)&lbl_1_bss_7B1AC__fzgx_offset_0;
    s = *(u8 *)&lbl_1_bss_7C584__fzgx_offset_0;
    s = *(u8 *)&lbl_1_bss_7C584__fzgx_offset_1FC;
    s = *(u8 *)&lbl_1_bss_7C584__fzgx_offset_210;
    s = *(u8 *)&lbl_1_bss_7C584__fzgx_offset_224;
    s = *(u8 *)&lbl_1_bss_7C584__fzgx_offset_238;
    s = *(u8 *)&lbl_1_bss_7C584__fzgx_offset_24C;
    s = *(u8 *)&lbl_1_bss_7C584__fzgx_offset_260;
    s = *(u8 *)&lbl_1_bss_7C584__fzgx_offset_274;
    s = *(u8 *)&lbl_1_bss_7C584__fzgx_offset_288;
    s = *(u8 *)&lbl_1_bss_7C584__fzgx_offset_29C;
    s = *(u8 *)&lbl_1_bss_7C584__fzgx_offset_2B0;
    /* Native section-order primer. */ (void)*(volatile u8 *)&lbl_1_bss_7C848__fzgx_offset_0;
    s = lbl_1_bss_7C848__fzgx_offset_4;
    s = lbl_1_bss_7C848__fzgx_offset_5;
    s = *(u8 *)&lbl_1_bss_7C848__fzgx_offset_6;
    s = *(u8 *)&lbl_1_bss_7C850__fzgx_offset_0;
    /* Native section-order primer. */ (void)*(volatile u8 *)&lbl_1_bss_7C85C__fzgx_offset_0;
    s = lbl_1_bss_7C85C__fzgx_offset_70;
    s = lbl_1_bss_7C8CD__fzgx_offset_0;
    s = lbl_1_bss_7C8CE__fzgx_offset_0;
    s = lbl_1_bss_7C8CE__fzgx_offset_1;
    s = *(u8 *)&lbl_1_bss_7C8CE__fzgx_offset_2;
    s = lbl_1_bss_7C8CE__fzgx_offset_6;
    s = lbl_1_bss_7C8CE__fzgx_offset_7;
    s = *(u8 *)&lbl_1_bss_7C8CE__fzgx_offset_8;
    s = *(u8 *)&lbl_1_bss_7C8CE__fzgx_offset_A;
    /* Native section-order primer. */ (void)*(volatile u8 *)&lbl_1_bss_7C914__fzgx_offset_0;
    /* Native section-order primer. */ (void)*(volatile u8 *)&lbl_1_bss_7C948__fzgx_offset_0;
    /* Native section-order primer. */ (void)*(volatile u8 *)&lbl_1_bss_7C94C__fzgx_offset_0;
    s = *(u8 *)&lbl_1_bss_7C94C__fzgx_offset_4;
    s = *(u8 *)&lbl_1_bss_7C94C__fzgx_offset_E;
    s = *(u8 *)&lbl_1_bss_7C94C__fzgx_offset_10;
    s = *(u8 *)&lbl_1_bss_7C94C__fzgx_offset_24;
}
#pragma section code_type ".text"

#define ghostFile    fzgx_pool_str_2D4
#define ghostPending lbl_1_bss_7B1A4__fzgx_offset_0
#define ghostRecords lbl_1_bss_7B1AC__fzgx_offset_0
#define ghostData    lbl_1_bss_7C584__fzgx_offset_0
#define ghostId      lbl_1_bss_7C848__fzgx_offset_4
#define ghostCount   lbl_1_bss_7C8CE__fzgx_offset_0
#define ghostLoaded  lbl_1_bss_7C8CE__fzgx_offset_6
#define ghostKinds   lbl_1_bss_7C94C__fzgx_offset_4.value
#define ghostVals    lbl_1_bss_7C94C__fzgx_offset_10.value
#define ghostAttrs   lbl_1_bss_7C94C__fzgx_offset_24.value

#define FREE_BUF(arr, line)                                         \
    if (arr[i] != NULL) {                                           \
        fn_1_46B4(lbl_801A6410, arr[i], ghostFile, line);           \
        arr[i] = NULL;                                              \
    }

void fn_1_EC910(void)
{
    char textA[256];
    char textB[256];
    char textC[256];
    GhostLoadState *state;
    GhostRecord *rec;
    u8 *p;
    u32 i;
    u32 n;

    if (ghostPending == 0) {
        return;
    }
    state = &lbl_1_bss_8B3A0;
    ghostCount = 0;
    n = state->unk_90;
    ghostPending = 0;
    ghostId = 0xff;
    if (fn_1_F21B8(n) != 0 && ghost_test_flag(0) != 0) {
        sprintf(textA, fzgx_pool_str_31C, ghostId = state->unk_90);
    }

    for (i = 0; i < 5; i++) {
        FREE_BUF(lbl_1_bss_7C584__fzgx_offset_1FC, 0x85a)
        FREE_BUF(lbl_1_bss_7C584__fzgx_offset_210, 0x85b)
        FREE_BUF(lbl_1_bss_7C584__fzgx_offset_224, 0x85c)
        FREE_BUF(lbl_1_bss_7C584__fzgx_offset_238, 0x85d)
        FREE_BUF(lbl_1_bss_7C584__fzgx_offset_24C, 0x85e)
        FREE_BUF(lbl_1_bss_7C584__fzgx_offset_260, 0x85f)
        FREE_BUF(lbl_1_bss_7C584__fzgx_offset_274, 0x860)
        FREE_BUF(lbl_1_bss_7C584__fzgx_offset_288, 0x861)
        FREE_BUF(lbl_1_bss_7C584__fzgx_offset_29C, 0x862)
        sprintf(textB, fzgx_pool_str_354, i);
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
            p = fn_1_4630(lbl_801A6410, 0x3ec0, ghostFile, 0x87f);
            fn_80008BEC(p, 0, 0x3ea8);
            *(GhostRecord *)p = *rec;
            fn_80008BA8(p + 0x28, ghostData[i], rec->count << 4);
            fn_1_F1960(0xf24000 + ghostCount * 0x3ec0, p, 0x3ec0);
            fn_1_46B4(lbl_801A6410, p, ghostFile, 0x895);
            ghostCount++;
        }
    }

    ghostLoaded = ghostCount;
    if (fn_1_F21B8(state->unk_90) != 0 && ghost_test_flag(0) != 0) {
        ghostCount++;
    }

    for (i = 0; i < 127; i++) {
        if (ghostData[i] != NULL) {
            fn_1_46B4(lbl_801A6410, ghostData[i], ghostFile, 0x8b0);
            sprintf(textC, fzgx_pool_str_3D4, i);
            ghostData[i] = NULL;
        }
    }
    fn_1_F1D70();
}
/* fzgx:end fn_1_EC910 */

/* fzgx:begin fn_1_ECDFC */
// fn_1_ECDFC: empty in retail (single blr).
void fn_1_ECDFC(void) {
}
/* fzgx:end fn_1_ECDFC */

/* fzgx:begin fn_1_ECE00 */
// fn_1_ECE00: empty in retail (single blr).
void fn_1_ECE00(void) {
}
/* fzgx:end fn_1_ECE00 */

/* fzgx:begin fn_1_ECE04 noprologue */
#include "rel/main_rel/phys.h"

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

extern void *fn_1_8627C(s32);
extern const f32 lbl_1_rodata_6B60;
extern const f32 lbl_1_rodata_6C90;
extern s32 fn_1_F2F34(void);
extern void fn_1_ECF88(void);
extern void fn_1_98634(f32);
extern void fn_1_983CC(void *, void *);

/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */
u32 fzgx_obj_lbl_1_bss_7B180;
u32 lbl_1_bss_7B180__fzgx_offset_4;
u32 fzgx_obj_lbl_1_bss_7B188;
u32 lbl_1_bss_7B188__fzgx_offset_4;
u32 lbl_1_bss_7B190;
u32 lbl_1_bss_7B190__fzgx_offset_4;
u32 lbl_1_bss_7B198;
u32 lbl_1_bss_7B19C[2];
u32 fzgx_obj_lbl_1_bss_7B1A4[2];
u32 fzgx_obj_lbl_1_bss_7B1AC[1270];
u32 fzgx_obj_lbl_1_bss_7C584[177];
u32 lbl_1_bss_7C848[2];
u32 lbl_1_bss_7C850[3];
u32 fzgx_obj_lbl_1_bss_7C85C[2];
u32 lbl_1_bss_7C85C__fzgx_offset_8;
u32 lbl_1_bss_7C85C__fzgx_offset_C;
u32 lbl_1_bss_7C85C__fzgx_offset_10[24];
u8 lbl_1_bss_7C85C__fzgx_offset_70;
u8 lbl_1_bss_7C85C__fzgx_offset_71;
u8 lbl_1_bss_7C85C__fzgx_offset_72;
u8 lbl_1_bss_7C8CE__fzgx_offset_1;
u32 lbl_1_bss_7C8CE__fzgx_offset_2[17];
void *lbl_1_bss_7C914[5];
u8 lbl_1_bss_7C914__fzgx_offset_14;
u8 lbl_1_bss_7C914__fzgx_offset_15;
u16 lbl_1_bss_7C914__fzgx_offset_16;
u32 lbl_1_bss_7C914__fzgx_offset_18[7];
u32 lbl_1_bss_7C948;
u32 lbl_1_bss_7C94C[4];
s32 lbl_1_bss_7C94C__fzgx_offset_10[8];
u32 lbl_1_bss_7C94C__fzgx_offset_30[9];
u32 lbl_1_bss_7C94C__fzgx_offset_54;
u32 lbl_1_bss_7C94C__fzgx_offset_58[45];
u32 lbl_1_bss_7CA58[60];
u8 lbl_1_bss_7CA58__fzgx_offset_F0[0x620];
u32 lbl_1_bss_7CA58__fzgx_offset_710[1568];
u32 fzgx_obj_lbl_1_bss_7E9E8[6];
u32 lbl_1_bss_7EA00[5];
u32 lbl_1_bss_7EA00__fzgx_offset_14;
void *lbl_1_bss_7EA00__fzgx_offset_18;
f32 lbl_1_bss_7EA00__fzgx_offset_1C;
f32 lbl_1_bss_7EA00__fzgx_offset_20;
u8 lbl_1_bss_7EA00__fzgx_offset_24;
u8 lbl_1_bss_7EA00__fzgx_offset_25;
u8 lbl_1_bss_7EA00__fzgx_offset_26;
u8 lbl_1_bss_7EA00__fzgx_offset_27;
u32 lbl_1_bss_7EA00__fzgx_offset_28;
u32 lbl_1_bss_7EA00__fzgx_offset_2C;
u32 lbl_1_bss_7EA00__fzgx_offset_30;
u32 lbl_1_bss_7EA00__fzgx_offset_34;
u32 lbl_1_bss_7EA38;
u32 lbl_1_bss_7EA38__fzgx_offset_4[158];

#pragma section code_type ".fzgxpool"
static void fzgx_bss_layout(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
    s = *(u8 *)&fzgx_obj_lbl_1_bss_7B180;
    s = *(u8 *)&lbl_1_bss_7B180__fzgx_offset_4;
    s = *(u8 *)&fzgx_obj_lbl_1_bss_7B188;
    s = *(u8 *)&lbl_1_bss_7B188__fzgx_offset_4;
    s = *(u8 *)&lbl_1_bss_7B190;
    s = *(u8 *)&lbl_1_bss_7B190__fzgx_offset_4;
    s = *(u8 *)&lbl_1_bss_7B198;
    s = *(u8 *)&lbl_1_bss_7B19C;
    s = *(u8 *)&fzgx_obj_lbl_1_bss_7B1A4;
    s = *(u8 *)&fzgx_obj_lbl_1_bss_7B1AC;
    s = *(u8 *)&fzgx_obj_lbl_1_bss_7C584;
    s = *(u8 *)&lbl_1_bss_7C848;
    s = *(u8 *)&lbl_1_bss_7C850;
    s = *(u8 *)&fzgx_obj_lbl_1_bss_7C85C;
    s = *(u8 *)&lbl_1_bss_7C85C__fzgx_offset_8;
    s = *(u8 *)&lbl_1_bss_7C85C__fzgx_offset_C;
    s = *(u8 *)&lbl_1_bss_7C85C__fzgx_offset_10;
    s = lbl_1_bss_7C85C__fzgx_offset_70;
    s = lbl_1_bss_7C85C__fzgx_offset_71;
    s = lbl_1_bss_7C85C__fzgx_offset_72;
    s = lbl_1_bss_7C8CE__fzgx_offset_1;
    s = *(u8 *)&lbl_1_bss_7C8CE__fzgx_offset_2;
    s = *(u8 *)&lbl_1_bss_7C914;
    s = lbl_1_bss_7C914__fzgx_offset_14;
    s = lbl_1_bss_7C914__fzgx_offset_15;
    s = *(u8 *)&lbl_1_bss_7C914__fzgx_offset_16;
    s = *(u8 *)&lbl_1_bss_7C914__fzgx_offset_18;
    s = *(u8 *)&lbl_1_bss_7C948;
    s = *(u8 *)&lbl_1_bss_7C94C;
    s = *(u8 *)&lbl_1_bss_7C94C__fzgx_offset_10;
    s = *(u8 *)&lbl_1_bss_7C94C__fzgx_offset_30;
    s = *(u8 *)&lbl_1_bss_7C94C__fzgx_offset_54;
    s = *(u8 *)&lbl_1_bss_7C94C__fzgx_offset_58;
    s = *(u8 *)&lbl_1_bss_7CA58;
    s = *(u8 *)&lbl_1_bss_7CA58__fzgx_offset_F0;
    s = *(u8 *)&lbl_1_bss_7CA58__fzgx_offset_710;
    s = *(u8 *)&fzgx_obj_lbl_1_bss_7E9E8;
    s = *(u8 *)&lbl_1_bss_7EA00;
    s = *(u8 *)&lbl_1_bss_7EA00__fzgx_offset_14;
    s = *(u8 *)&lbl_1_bss_7EA00__fzgx_offset_18;
    s = *(u8 *)&lbl_1_bss_7EA00__fzgx_offset_1C;
    s = *(u8 *)&lbl_1_bss_7EA00__fzgx_offset_20;
    s = lbl_1_bss_7EA00__fzgx_offset_24;
    s = lbl_1_bss_7EA00__fzgx_offset_25;
    s = lbl_1_bss_7EA00__fzgx_offset_26;
    s = lbl_1_bss_7EA00__fzgx_offset_27;
    s = *(u8 *)&lbl_1_bss_7EA00__fzgx_offset_28;
    s = *(u8 *)&lbl_1_bss_7EA00__fzgx_offset_2C;
    s = *(u8 *)&lbl_1_bss_7EA00__fzgx_offset_30;
    s = *(u8 *)&lbl_1_bss_7EA00__fzgx_offset_34;
    s = *(u8 *)&lbl_1_bss_7EA38;
    s = *(u8 *)&lbl_1_bss_7EA38__fzgx_offset_4;
}
#pragma section code_type ".text"

void fn_1_ECE04(void)
{
    

    lbl_1_bss_7EA00__fzgx_offset_14 = 0;
    lbl_1_bss_7C85C__fzgx_offset_70 = 0;
    lbl_1_bss_7C85C__fzgx_offset_71 = 0;
    lbl_1_bss_7EA00__fzgx_offset_18 = fn_1_8627C(0);
    lbl_1_bss_7EA00__fzgx_offset_24 = 0;
    lbl_1_bss_7EA00__fzgx_offset_1C = lbl_1_rodata_6B60;
    lbl_1_bss_7EA00__fzgx_offset_20 = lbl_1_rodata_6B60;
    lbl_1_bss_7EA00__fzgx_offset_25 = 0;
    lbl_1_bss_7EA00__fzgx_offset_26 = 0;
    lbl_1_bss_7EA00__fzgx_offset_28 = 0;
    if (fn_1_F2F34() == 0) {
        lbl_1_bss_7C94C__fzgx_offset_54 = 0;
        lbl_1_bss_7EA00__fzgx_offset_2C = lbl_1_bss_7C85C__fzgx_offset_8;
        lbl_1_bss_7EA00__fzgx_offset_30 = lbl_1_bss_7C85C__fzgx_offset_C;
        lbl_1_bss_7B188__fzgx_offset_4 = 0;
        fzgx_obj_lbl_1_bss_7B180 = 0;
        lbl_1_bss_7B190__fzgx_offset_4 = 0;
        fn_1_ECF88();
        lbl_1_data_3E530 = 2;
        lbl_1_bss_7EA00__fzgx_offset_34 = 0;
        lbl_1_bss_7EA38 = 0;
    } else {
        lbl_1_data_3E530 = 3;
    }
    {
        s32 *pd = lbl_1_bss_7C94C__fzgx_offset_10;
        void **pa = lbl_1_bss_7C914;
        u8 *pe = lbl_1_bss_7CA58__fzgx_offset_F0;
        void **pc = (*(void * (*)[13])&lbl_1_bss_7C914__fzgx_offset_14);
        u32 i;
        for (i = 0; i < lbl_1_bss_7C85C__fzgx_offset_72; i++) {
            if (*pd == 0) {
                fn_1_98634(lbl_1_rodata_6C90);
                fn_1_983CC(pe, *pa);
                fn_1_98634(lbl_1_rodata_6B60);
            } else {
                fn_1_98634(lbl_1_rodata_6C90);
                fn_1_983CC(pe, (u8 *)*pc + 0x6e0);
                fn_1_98634(lbl_1_rodata_6B60);
            }
            pd++;
            pa++;
            pe += 0x620;
            pc++;
        }
    }
}
/* fzgx:end fn_1_ECE04 */

/* fzgx:begin fn_1_ECF68 */
void fn_1_ECF68(void) {
    fn_1_F23E8();
}
/* fzgx:end fn_1_ECF68 */

/* fzgx:begin fn_1_ECF88 noprologue */
#include "types.h"
#include "types.h"
#include "types.h"
#include "types.h"
#include "dolphin/types.h"
#include "types.h"
#include "types.h"

#ifndef REL_MAIN_REL_GHOST_H
#define REL_MAIN_REL_GHOST_H
#ifndef REL_MAIN_REL_GLOBALS_H
#define REL_MAIN_REL_GLOBALS_H

// lbl_1_bss_7B180: .bss size 0x8, referenced by 29 functions, shape {'object': 873}
// the ghost .bss run from 0x7B180 as one view: retail addresses the TU's objects off this base (dtk sizes it 8; the objects at 7B188..7ED5C are separate symbols). Offsets from base-relative loads/stores in retail; mixed-width offsets are byte arrays.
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
} Obj_1_bss_7B180;
extern Obj_1_bss_7B180 lbl_1_bss_7B180;

#endif  // REL_MAIN_REL_GLOBALS_H

// lbl_1_data_3E52C: .data size 0x4, 5 refs from ghost.c
extern u32 lbl_1_data_3E52C;

#endif  // REL_MAIN_REL_GHOST_H

/* end rel/main_rel/ghost.h */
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


typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

#endif  // GAME_VEC3_H

/* end game/vec3.h */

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

extern void fn_1_F143C(FnObject *obj, s32 index, const f32 *a, const f32 *b, void *arg5);

#endif  // GAME_MAIN_REL_GHOST_TYPES_H

/* end game/main_rel/ghost_types.h */
/* game/vec3.h: inlined above */


extern const f32 lbl_1_rodata_6C94;
extern const f32 lbl_1_rodata_6BD0;
extern const f64 lbl_1_rodata_6C98;
extern const f64 lbl_1_rodata_6CA0;
/* Volatile: retail reloads the shared lap threshold in the second branch. */
extern const volatile f64 lbl_1_rodata_6CA8; /* volatile preserves retail constant reload */
extern const f64 lbl_1_rodata_6CB0;
extern const f32 lbl_1_rodata_6CB8;
extern f32 lbl_8006D0B4(f32);
extern f32 __fmadds(f32, f32, f32);
extern s32 fn_1_3F164(void);
extern s32 fn_1_F17B4(const void *);
extern u32 fn_1_F1588(void);
extern void *fn_1_86254(int);
extern void fn_1_8645C(int, void *);
extern void fn_1_F0B5C(u32, void *);
extern void fn_1_F0D10(u32, u32);
extern void fn_1_F0E00(u32, void *);
extern void fn_1_F143C(FnObject *, s32, const f32 *, const f32 *, void *);
extern void fn_80008BEC(void *, int, u32);
extern void fn_8006F5C4(s16 *, s16 *, s16 *);
extern void ghost_pack_bits(u32 *, const u32 *, const u32 *, const u32 *);
extern void lbl_8006DBAC(Vec3 *);

void fn_1_ECF88(void) {
    Obj_1_bss_7B180 *p_lbl_1_bss_7B180;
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

    p_lbl_1_bss_7B180 = &lbl_1_bss_7B180;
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
        if (lbl_1_rodata_6CA8 < v14 && p_lbl_1_bss_7B180->unk_389C < lbl_1_rodata_6CB0) {
            p_lbl_1_bss_7B180->unk_38A4--;
        } else if (lbl_1_rodata_6CA8 < p_lbl_1_bss_7B180->unk_389C && v14 < lbl_1_rodata_6CB0) {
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
                fn_1_F0D10(v28, (u32)v37);
                fn_1_F0B5C(v28, v36);
                fn_1_F0E00(v28, v35);
                if (fn_1_3F164() == 0) {
                    v39 = *v32;
                    if (v39 < ((f32 *)*v34)[*v33 - 1]) {
                        *v32 = v39 + 1;
                    }
                }
                fn_1_F0D10(v28, (u32)v31);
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

/* fzgx:begin fn_1_ED540 noprologue */
#include "ppc_intrinsics.h"
#include "types.h"
#include "psvec.h"


typedef struct { f32 x, y, z; } GVec;
typedef struct { u8 r, g, b, a; } GColor;
typedef struct { f32 m[3][4]; } GMtx;

typedef struct {
    void **model;
    u32 a, b;
} GModelSlot;


typedef struct GCar {
    u8 pad_000[0x328];
    s8 unk_328;
    u8 pad_329[0x334 - 0x329];
    GModelSlot models[3];
    u8 pad_358[0x390 - 0x358];
    u32 flags;
    u8 pad_394[0x3A0 - 0x394];
    void *unk_3A0;
    u8 pad_3A4[0x3BA - 0x3A4];
    s16 unk_3BA;
} GCar;

typedef struct { u8 data[0x620]; } GObj;

u32 lbl_1_bss_7B180[2];
s32 ghostActive;
u32 lbl_1_bss_7B188__fzgx_offset_4;
u32 lbl_1_bss_7B190[2];
u32 lbl_1_bss_7B198;
u32 lbl_1_bss_7B19C;
s32 ghostLastFlag;
u32 lbl_1_bss_7B1A4[2];
u8 lbl_1_bss_7B1AC[0x13D8];
u8 lbl_1_bss_7C584[0x1FC];
f32 * ghostKeyTable[5];
u32 lbl_1_bss_7C584__fzgx_offset_210[45];
s32 ghostMode;
u32 lbl_1_bss_7C848__fzgx_offset_4;
u32 lbl_1_bss_7C850;
s32 ghostBonus;
u32 lbl_1_bss_7C850__fzgx_offset_8;
u8 lbl_1_bss_7C85C[0x71];
u8 lbl_1_bss_7C85C__fzgx_offset_71;
u8 ghostCount;
u8 lbl_1_bss_7C8CE__fzgx_offset_1;
u32 lbl_1_bss_7C8CE__fzgx_offset_2[2];
GVec ghostPos[5];
GCar * ghostCar[5];
void * ghostAlt[5];
s32 ghostTime;
u32 lbl_1_bss_7C914__fzgx_offset_2C[2];
s32 ghostShowTime;
u32 lbl_1_bss_7C94C[13];
u16 ghostFrame[5];
u16 lbl_1_bss_7C94C__fzgx_offset_3E;
u32 lbl_1_bss_7C94C__fzgx_offset_40[6];
u32 ghostKeyCount[5];
u32 lbl_1_bss_7C94C__fzgx_offset_EC[40];
GMtx ghostShadowMtx[5];
GObj ghostObj[5];
u8 lbl_1_bss_7E9E8[0x18];
u8 lbl_1_bss_7EA00[0x28];
u32 ghostTimer;
u32 lbl_1_bss_7EA00__fzgx_offset_2C[3];
u32 lbl_1_bss_7EA38[3];
GMtx ghostMtx[5];
GVec ghostPos2[5];
s32 ghostTimes[5];
u8 lbl_1_bss_7EA38__fzgx_offset_14C[0x12C];
s32 ghostDiff;

/* the retail TU .data ahead of the string literals */
u32 fzgx_pool_table_0[55] = {
    0x4F564552, 0x54414B45, 0x00000000, 0x4A554D50,
    0x00000000, 0x454E454D, 0x59484954, 0x00000000,
    0x57414C4C, 0x48495400, 0x53494445, 0x42595349,
    0x44450000, 0x53544152, 0x54000000, 0x474F414C,
    0x00000000, 0x4C415000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x67686F73, 0x7430302E,
    0x62696E00, 0x67686F73, 0x7430312E, 0x62696E00,
    0x67686F73, 0x7430322E, 0x62696E00, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000,
};
u32 fzgx_pool_funcs_DC[17] = { 0 };
u32 fzgx_pool_table_120[5] = { 0x4F726967, 0x696E616C, 0x204D6163, 0x68696E65, 0x00000000 };
u32 fzgx_pool_table_134[1] = { 0x00000000 };
u32 fzgx_pool_table_138[5] = { 0x8349838A, 0x83578369, 0x838B837D, 0x83568393, 0x00000000 };
u32 fzgx_pool_ptrs_14C[6] = { 0 };
u32 fzgx_pool_table_164[3] = { 0x53746166, 0x66204768, 0x6F737400 };
u32 fzgx_pool_table_170[5] = { 0x8358835E, 0x83628374, 0x8353815B, 0x83588367, 0x00000000 };
u32 fzgx_pool_ptrs_184[6] = { 0 };
u32 fzgx_pool_table_19C[78] = {
    0x53454C45, 0x43542047, 0x484F5354, 0x00000000,
    0x47484F53, 0x54205345, 0x4C454354, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0xFFFFFFFF, 0xFFFFFFFF,
    0xFFFF0000, 0xFFFFFFFF, 0x0000000C, 0x0000001D,
    0x0000000E, 0x00000017, 0x00000004, 0x00000000,
    0x00000016, 0x0000001D, 0x0000000C, 0x00000017,
    0x00000016, 0x00000000, 0x0000001D, 0x0000001B,
    0x00000004, 0x0000000F, 0x00000004, 0x00000000,
    0x0000001D, 0x00000011, 0x00000015, 0x0000000C,
    0x00000014, 0x00000000, 0x00000027, 0x00000005,
    0x0000001F, 0x00000004, 0x00000028, 0x0000001F,
    0x0003B3C4, 0x000382B3, 0x001382E7, 0x0013B38B,
    0x0020F129, 0x00000000, 0x0010714B, 0x002192B1,
    0x001230A9, 0x0021A322, 0x0011A225, 0x00000000,
    0x0022838D, 0x00218381, 0x0023B075, 0x00232128,
    0x00232328, 0x00000000, 0x0023A28A, 0x00209351,
    0x00206394, 0x0023B04C, 0x0020310C, 0x00000000,
    0x001062B2, 0x001260B2, 0x00206345, 0x00312110,
    0x003322E4, 0x0002E37D,
};
#pragma section code_type ".fzgxpool"
static void fzgx_bss_layout(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink */
    s = *(u8 *)&lbl_1_bss_7B180;
    s = *(u8 *)&ghostActive;
    s = *(u8 *)&lbl_1_bss_7B188__fzgx_offset_4;
    s = *(u8 *)&lbl_1_bss_7B190;
    s = *(u8 *)&lbl_1_bss_7B198;
    s = *(u8 *)&lbl_1_bss_7B19C;
    s = *(u8 *)&ghostLastFlag;
    s = *(u8 *)&lbl_1_bss_7B1A4;
    s = *(u8 *)&lbl_1_bss_7B1AC;
    s = *(u8 *)&lbl_1_bss_7C584;
    s = *(u8 *)&ghostKeyTable;
    s = *(u8 *)&lbl_1_bss_7C584__fzgx_offset_210;
    s = *(u8 *)&ghostMode;
    s = *(u8 *)&lbl_1_bss_7C848__fzgx_offset_4;
    s = *(u8 *)&lbl_1_bss_7C850;
    s = *(u8 *)&ghostBonus;
    s = *(u8 *)&lbl_1_bss_7C850__fzgx_offset_8;
    s = *(u8 *)&lbl_1_bss_7C85C;
    s = lbl_1_bss_7C85C__fzgx_offset_71;
    s = ghostCount;
    s = lbl_1_bss_7C8CE__fzgx_offset_1;
    s = *(u8 *)&lbl_1_bss_7C8CE__fzgx_offset_2;
    s = *(u8 *)&ghostPos;
    s = *(u8 *)&ghostCar;
    s = *(u8 *)&ghostAlt;
    s = *(u8 *)&ghostTime;
    s = *(u8 *)&lbl_1_bss_7C914__fzgx_offset_2C;
    s = *(u8 *)&ghostShowTime;
    s = *(u8 *)&lbl_1_bss_7C94C;
    s = *(u8 *)&ghostFrame;
    s = *(u8 *)&lbl_1_bss_7C94C__fzgx_offset_3E;
    s = *(u8 *)&lbl_1_bss_7C94C__fzgx_offset_40;
    s = *(u8 *)&ghostKeyCount;
    s = *(u8 *)&lbl_1_bss_7C94C__fzgx_offset_EC;
    s = *(u8 *)&ghostShadowMtx;
    s = *(u8 *)&ghostObj;
    s = *(u8 *)&lbl_1_bss_7E9E8;
    s = *(u8 *)&lbl_1_bss_7EA00;
    s = *(u8 *)&ghostTimer;
    s = *(u8 *)&lbl_1_bss_7EA00__fzgx_offset_2C;
    s = *(u8 *)&lbl_1_bss_7EA38;
    s = *(u8 *)&ghostMtx;
    s = *(u8 *)&ghostPos2;
    s = *(u8 *)&ghostTimes;
    s = *(u8 *)&lbl_1_bss_7EA38__fzgx_offset_14C;
    s = *(u8 *)&ghostDiff;
}
/* string literals in TU first-use order (-str reuse shares them with the body) */
static void fzgx_str_layout(void) {
    char *volatile s;  /* fzgx-allow: S2 layout primer sink */
    s = "ghost.c";
    s = "GhostCalc";
    s = "GhostDisp";
    s = "story_ghost/%s";
    s = "StoryGhost : %s  %d\n";
    s = "./staff_ghost/ghost%d.dat";
    s = "pcarobj[%d]\n";
    s = "carobj[%d]\n";
    s = "save_\?\?\?[%d]\n";
    s = "vehicle_parts/";
    s = "..";
    s = "vehicle/%s_e.arc.lz";
    s = "vehicle/%s_p.arc.lz";
    s = "vehicle/";
    s = "result_code: %d\n";
    s = "%02d:%02d:%03d";
    s = "%s";
    s = "ghost_data[%d]\n";
}
#pragma section code_type ".text"
extern u8 lbl_1_data_3E358[];
extern s16 lbl_1_bss_960;
extern u32 lbl_801A66A0;

extern const GVec lbl_1_rodata_6CBC;
extern const f32 lbl_1_rodata_6C90;
extern const f32 lbl_1_rodata_6B60;
extern const f32 lbl_1_rodata_6BD0;
extern const f32 lbl_1_rodata_6CF4;
extern const f32 lbl_1_rodata_6CEC;
extern const f32 lbl_1_rodata_6CF0;
extern const f32 lbl_1_rodata_6CF8;
extern const f32 lbl_1_rodata_6BBC;
extern const f32 lbl_1_rodata_6CFC;
extern const f32 lbl_1_rodata_6D00;
extern const f32 lbl_1_rodata_6C18;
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
extern void fn_1_984F0(void *);
extern void fn_1_F143C(void *, s32, const void *, const void *, void *);
extern void fn_1_F23E8(void);
extern void fn_1_98634(f32);
extern void fn_1_983CC(void *, void *);
extern void fn_1_56298(f32, f32, f32, f32);
extern void fn_1_5621C(f32, f32, f32, f32);
extern s32 fn_1_5910(void);
extern void fn_1_681C(u32, void *);
extern void fn_1_56000(u8, u8, u8);
extern void fn_1_55FF0(f32);
extern void fn_1_14E5E4(void *, s16, f32);
extern void fn_1_556B8(void *);
extern void fn_1_87610(void *, void *);
extern void fn_1_875B4(void *, void *, s8, f32);
extern void fn_1_875EC(void *, void *, s8, f32);
extern s32 fn_1_3F164(void);
extern void fn_1_49410(void);
extern void fn_1_495FC(void);
extern void fn_1_495C8(s32);
extern void fn_1_494DC(s32);
extern void fn_1_495B0(u32);
extern void fn_1_49514(void *);
extern u32 fn_1_58C4(void);
extern void fn_1_4955C(f32, f32);
extern f32 fn_1_51AC0(f32);
extern f32 fn_1_519FC(f32);
extern void fn_1_496FC(f32, f32);
extern void fn_1_4AE0C(const char *, ...);
extern void fn_1_495A0(f32);
extern void fn_80008BEC(void *, int, u32);
extern void lbl_8006DD14(void *, void *);
extern void lbl_8006D758(void);
extern void lbl_8006DB74(void *);
extern f32 lbl_8006D0B4(f32);
extern f32 lbl_8006D668(void *);
extern u32 lbl_8006DCA4(void);
extern void lbl_8006E0A4(void *);
extern void lbl_8006DFC4(void *);
extern void lbl_8006E14C(f32);
extern void fn_80072558(void);
extern u32 lbl_8006DAEC(void);
extern void lbl_8006DC20(void);
extern void fn_80074A60(u32, u32);
extern void OSPanic(const char *, int, const char *, ...);
extern void fn_80074A6C(void);

#define gclamp(x, lo, hi) ((x) < (lo) ? (lo) : ((x) > (hi) ? (hi) : (x)))
#define gfade(d) (lbl_1_rodata_6CEC * (gclamp((d) - lbl_1_rodata_6CF4, lbl_1_rodata_6B60, lbl_1_rodata_6CF0) / lbl_1_rodata_6CF8))
#define SCREEN_SCALE (fn_1_58C4() == 1 ? lbl_1_rodata_6BD0 : lbl_1_rodata_6D14)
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

    if (ghostActive == 0) {
        return;
    }
    if (fn_1_4C10() != 0) {
        s32 n;
        for (n = 0; n < ghostCount; n++) {
            fn_1_984F0(&ghostObj[n]);
        }
        return;
    }
    if (ghostCount <= 1) {
        lod = 0;
    } else if (ghostCount <= 3) {
        lod = 1;
    } else {
        lod = 2;
    }
    posTable = ghostPos;
    shadow = ghostShadowMtx;
    best = 0x80000001;  /* fzgx-allow: A1 sentinel (INT_MIN + 1), not an address */
    fade = 0.0f;  /* reset before the loop; every path sets fade again before reading it */
    for (i = 0; i < ghostCount; i++) {
        fn_80008BEC(shadow, 0, sizeof(GMtx));
        lbl_8006DD14(&ghostMtx[i], &mtx);
        pos = ghostPos2[i];
        {
            s32 t = ghostTimes[i];
            if (best < t) {
                best = t;
            }
        }
        if (ghostMode >= 0) {
            if (i == 0 && ghostFrame[0] <= 1) {
                GVec up = lbl_1_rodata_6CBC;
                lbl_8006D758();
                lbl_8006DB74(&mtx2);
                fn_1_F143C(&ghostObj[1], 0, &up, &up, &mtx2);
                fn_1_F23E8();
                fn_1_98634(lbl_1_rodata_6C90);
                fn_1_983CC(&ghostObj[1], ghostCar[0]);
                fn_1_98634(lbl_1_rodata_6B60);
            } else {
                fn_1_984F0(&ghostObj[1]);
            }
        }
        frames = ghostFrame[i];
        if (frames > 1 && !(ghostKeyTable[i][ghostKeyCount[i] - 1] <= frames)) {
            if (ghostKeyTable[i][ghostKeyCount[i] - 1] <= (frames + 1) && ghostBonus == 0) {
                ghostBonus = 1;
            }
            d = lbl_1_rodata_6B60;
            fn_1_56298(d, d, d, d);
            d = lbl_1_rodata_6BD0;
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
                fade = gclamp(gfade(dist), lbl_1_rodata_6B60, lbl_1_rodata_6BBC);
            }
            if (fade < lbl_1_rodata_6CFC) {
                goto next; /* skip the draw; the loop tail still advances the shadow pointer */
            }
            fn_1_681C((u8)fn_1_5910(), &cam);
            psvec_sub(&pos, &cam, &cam);
            d = cam.x * cam.x;
            d = cam.y * cam.y + d;
            d = cam.z * cam.z + d;
            len = lbl_8006D0B4(d);
            lbl_8006D668(&cam);
            psvec_scale(&cam, lbl_1_rodata_6CFC, &cam);
            psvec_add(&pos, &cam, &cam);
            fn_1_56000(1, 3, 1);
            lbl_8006DCA4();
            lbl_8006E0A4(&cam);
            lbl_8006DFC4(&mtx);
            lbl_8006E14C((lbl_1_rodata_6CFC + len) / len);
            fn_80072558();
            fn_1_55FF0(lbl_1_rodata_6D00);
            if (ghostLastFlag != 0 && i == ghostCount - 1) {
                d = lbl_1_rodata_6C18;
                fn_1_5621C(d, d, lbl_1_rodata_6BD0, lbl_1_rodata_6BD0);
            } else {
                d = lbl_1_rodata_6BD0;
                fn_1_5621C(d, d, lbl_1_rodata_6C18, d);
            }
            if (ghostAlt[i] != NULL) {
                fn_1_14E5E4(ghostAlt[i], ghostCar[i]->unk_3BA, lbl_1_rodata_6D00);
            } else if (ghostCar[i] != NULL) {
                fn_1_556B8(*ghostCar[i]->models[lod].model);
                lbl_8006DAEC();
                fn_1_87610(ghostCar[i], ghostCar[i]);
                { GCar *car = ghostCar[i]; fn_1_875B4(car, car, car->unk_3BA, lbl_1_rodata_6D00); }
                lbl_8006DC20();
            }
            d = lbl_1_rodata_6BD0;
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
                fade = gclamp(gfade(dist), lbl_1_rodata_6B60, lbl_1_rodata_6BBC);
            }
            lbl_8006DCA4();
            lbl_8006E0A4(&pos);
            lbl_8006DFC4(&mtx);
            lbl_8006DB74(shadow);
            fn_80072558();
            {
                s32 j;
                for (j = 0; j < i; j++) {
                    if (PPC_FABS(ghostPos[i].x - posTable[j].x) < lbl_1_rodata_6D08 &&
                        PPC_FABS(ghostPos[i].y - posTable[j].y) < lbl_1_rodata_6D08 &&
                        PPC_FABS(ghostPos[i].z - posTable[j].z) < lbl_1_rodata_6D08) {
                        if (lbl_801A66A0 / 60 % 5 == i) {
                            fn_80008BEC(&ghostShadowMtx[j], 0, sizeof(GMtx));
                        } else {
                            fn_80008BEC(shadow, 0, sizeof(GMtx));
                        }
                    }
                    break;
                }
            }
            if (ghostFrame[i] < 60) {
                fade *= ghostFrame[i] / lbl_1_rodata_6D10;
            }
            fn_1_55FF0(fade);
            fn_80074A60(4, 1);
            if (ghostLastFlag != 0 && i == ghostCount - 1) {
                d = lbl_1_rodata_6C18;
                fn_1_5621C(d, d, lbl_1_rodata_6BD0, lbl_1_rodata_6BD0);
            } else {
                d = lbl_1_rodata_6BD0;
                fn_1_5621C(d, d, lbl_1_rodata_6C18, d);
            }
            if (ghostCar[i] != NULL) {
                lbl_8006DB74(&mtx);
                if (ghostCar[i]->flags & 0x4000000) {
                    if (ghostCar[i]->unk_3A0 == NULL) {
                        return;
                    }
                    fn_1_14E5E4(ghostCar[i]->unk_3A0, lod, fade);
                } else {
                    if (ghostCar[i]->unk_328 >= 41) {
                        OSPanic("ghost.c", 2845, "type is invalid\n");
                    }
                    fn_1_556B8(*ghostCar[i]->models[lod].model);
                    lbl_8006DAEC();
                    fn_1_87610(ghostCar[i], ghostCar[i]);
                    fn_1_875EC(ghostCar[i], ghostCar[i], ghostCar[i]->unk_3BA, fade);
                    lbl_8006DC20();
                }
            }
            fn_80074A6C();
            d = lbl_1_rodata_6BD0;
            fn_1_5621C(d, d, d, d);
            fn_1_56000(1, 3, 1);
        }
next:
        shadow++;
    }

    if (ghostShowTime != 0 && (lbl_1_bss_960 == 2 || lbl_1_bss_960 == 9)) {
        if (ghostBonus != 0) {
            ghostTime = ghostBonus + best;
            if (fn_1_3F164() == 0) {
                ghostBonus += 16;
            }
        } else {
            ghostTime = best;
        }
        if (ghostCount != 0) {
            fn_1_49410();
            fn_1_495FC();
            fn_1_495C8(2);
            fn_1_494DC(10);
            fn_1_495B0(0x80000000);
            if (ghostBonus != 0) {
                if (ghostTime > 0) {
                    GColor color = lbl_1_rodata_6CC8;
                    fn_1_49514(&color);
                } else if (ghostTime == 0) {
                    GColor color = lbl_1_rodata_6CCC;
                    fn_1_49514(&color);
                } else {
                    GColor color = lbl_1_rodata_6CD0;
                    fn_1_49514(&color);
                }
            } else {
                if (ghostTime > 0) {
                    GColor color = lbl_1_rodata_6CD4;
                    fn_1_49514(&color);
                } else if (ghostTime == 0) {
                    GColor color = lbl_1_rodata_6CD8;
                    fn_1_49514(&color);
                } else {
                    GColor color = lbl_1_rodata_6CDC;
                    fn_1_49514(&color);
                }
            }
            fn_1_4955C(lbl_1_rodata_6BBC * SCREEN_SCALE, lbl_1_rodata_6BBC * SCREEN_SCALE);
            fn_1_496FC(fn_1_519FC(lbl_1_rodata_6D18), fn_1_51AC0(lbl_1_rodata_6D1C));
            fn_1_4AE0C("%c%02d<%02d=%03d", SIGN_CHAR(ghostTime),
                       PPC_ABS(ghostTime) / 60000, PPC_ABS(ghostTime) % 60000 / 1000, PPC_ABS(ghostTime) % 1000);
        }
    }
    if (ghostCount != 0 && ghostTimer != 0) {
        if (ghostTimer % 20 > 7) {
            fn_1_49410();
            fn_1_495FC();
            fn_1_495C8(9);
            if (ghostTimer > 165) {
                alpha = (180 - ghostTimer) / lbl_1_rodata_6CF4;
            } else if (ghostTimer < 15) {
                alpha = ghostTimer / lbl_1_rodata_6CF4;
            } else {
                alpha = lbl_1_rodata_6BD0;
            }
            fn_1_494DC(10);
            fn_1_495B0(0x80000000);
            if (ghostDiff > 0) {
                GColor color = lbl_1_rodata_6CE0;
                fn_1_49514(&color);
            } else if (ghostDiff == 0) {
                GColor color = lbl_1_rodata_6CE4;
                fn_1_49514(&color);
            } else {
                GColor color = lbl_1_rodata_6CE8;
                fn_1_49514(&color);
            }
            fn_1_4955C(alpha * SCREEN_SCALE, SCREEN_SCALE);
            fn_1_495A0(lbl_1_rodata_6BBC * alpha);
            fn_1_496FC(fn_1_519FC(lbl_1_rodata_6D20), fn_1_51AC0(lbl_1_rodata_6D24));
            fn_1_4AE0C("%c%02d<%02d=%03d", SIGN_CHAR(ghostDiff),
                       PPC_ABS(ghostDiff) / 60000, PPC_ABS(ghostDiff) % 60000 / 1000, PPC_ABS(ghostDiff) % 1000);
        }
        if (fn_1_3F164() == 0) {
            ghostTimer--;
        }
    }
}
#pragma opt_dead_assignments reset
/* fzgx:end fn_1_ED540 */

/* fzgx:begin fn_1_EE3F4 */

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
        fn_1_F0B5C(i, (V3 *)(void *)(unk_39b4));
        fn_1_F0E00(i, (s32 *)(void *)(unk_39f0));
        if (!fn_1_3F164()) {
            value = *unk_1800;
            converted = value;
            if (converted < (*unk_1600)[*unk_1824 - 1]) {
                *unk_1800 = value + 1;
            }
        }
        fn_1_F0D10(i, unk_3a04);
        fn_1_F0B5C(i, (V3 *)(void *)(unk_3af4));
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

/* fzgx:begin fn_1_EE530 noprologue */
#include "types.h"
#include "types.h"
#include "types.h"
#include "psvec.h"

#ifndef REL_MAIN_REL_GHOST_H
#define REL_MAIN_REL_GHOST_H
#ifndef REL_MAIN_REL_GLOBALS_H
#define REL_MAIN_REL_GLOBALS_H

// lbl_1_bss_7B180: .bss size 0x8, referenced by 29 functions, shape {'object': 873}
// the ghost .bss run from 0x7B180 as one view: retail addresses the TU's objects off this base (dtk sizes it 8; the objects at 7B188..7ED5C are separate symbols). Offsets from base-relative loads/stores in retail; mixed-width offsets are byte arrays.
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
} Obj_1_bss_7B180;
extern Obj_1_bss_7B180 lbl_1_bss_7B180;

#endif  // REL_MAIN_REL_GLOBALS_H

// lbl_1_data_3E62C: .data size 0x80, 5 refs from ghost.c (own data block)
extern u8 lbl_1_data_3E62C[0x80];

  // typedefs.json decl override

// lbl_1_data_3E73C: .data size 0x158, 1 refs from ghost.c (own data block)
extern u8 lbl_1_data_3E73C[0x158];

#endif  // REL_MAIN_REL_GHOST_H

/* end rel/main_rel/ghost.h */

typedef struct Sig_fn_1_87610_Fn187610Data {
 u8 pad_000[2]; s8 field_002; u8 pad_003[0x205]; u8 field_208[0x120];
} Sig_fn_1_87610_Fn187610Data;
typedef struct Sig_fn_1_87610_Fn187610Object {
 u8 pad_000[0x328]; s8 field_328; u8 pad_329[7]; void *field_330; u8 pad_334[0x86]; s16 field_3BA;
} Sig_fn_1_87610_Fn187610Object;
extern const f32 lbl_1_rodata_6B60, lbl_1_rodata_6BBC, lbl_1_rodata_6BD0, lbl_1_rodata_6C18;
extern const f32 lbl_1_rodata_6CEC, lbl_1_rodata_6CF0, lbl_1_rodata_6CF4, lbl_1_rodata_6CF8, lbl_1_rodata_6CFC, lbl_1_rodata_6D00;
extern f32 lbl_8006D0B4(f32);
extern f32 lbl_8006D668(void *);
extern s32 fn_1_5910(void);
extern void OSPanic(const char *, int, const char *, ...);
extern void fn_1_14E5E4(u32, u32, f32);
extern void fn_1_556B8(void *);
extern void fn_1_55FF0(f32);
extern void fn_1_56000(u8,u8,u8);
extern void fn_1_5621C(f32,f32,f32,f32);
extern void fn_1_56298(f32,f32,f32,f32);
extern void fn_1_681C(u32,u32 *);
extern void fn_1_875B4(void *,void *,void *,f32);
extern void fn_1_875EC(void *,void *,void *,f32);
extern void fn_1_87610(Sig_fn_1_87610_Fn187610Object *,Sig_fn_1_87610_Fn187610Data *);
extern void fn_80072558(void);
extern void fn_80074A60(u32,u32);
extern void fn_80074A6C(void);
extern void lbl_8006DB74(void *);
extern void lbl_8006DC20(void);
extern void lbl_8006DD14(void *,void *);
extern void lbl_8006DFC4(void *);
extern void lbl_8006E14C(f32);
extern u32 lbl_8006DAEC(void);
extern u32 lbl_8006DCA4(void);
extern void lbl_8006E0A4(void *);

typedef struct { f32 x,y,z; } EEVec;
typedef struct { void **model; u32 a,b; } EEModel;
typedef struct { u8 pad[0x334]; EEModel models[3]; } EEObject;
#define eeclamp(x,lo,hi) ((x)<(lo)?(lo):((x)>(hi)?(hi):(x)))
static inline f32 eefade(f32 value) { return lbl_1_rodata_6CEC*(eeclamp(value-lbl_1_rodata_6CF4,lbl_1_rodata_6B60,lbl_1_rodata_6CF0)/lbl_1_rodata_6CF8); }
#pragma opt_common_subs off
#pragma opt_lifetimes off
void fn_1_EE530(void) {
 Obj_1_bss_7B180 *p_lbl_1_bss_7B180;
 u8 *v2;
 f32 **v5;
 u32 *v6;
 u8 *v7, *v8; u32 v10; u8 *v4, *v3, *v1;
 u32 v0;
 s32 v9;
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
 p_lbl_1_bss_7B180 = &lbl_1_bss_7B180;
 if ((s32)p_lbl_1_bss_7B180->unk_8 != 0) {
 if (p_lbl_1_bss_7B180->unk_174E <= 1) v0=0;
 else if (p_lbl_1_bss_7B180->unk_174E <= 3) v0=1;
 else v0=2;

 v1=(u8 *)p_lbl_1_bss_7B180->arr_38C4;
 v2=(u8 *)&p_lbl_1_bss_7B180->unk_39B4;
 v3=(u8 *)&p_lbl_1_bss_7B180->unk_39F0;
 v4=(u8 *)&p_lbl_1_bss_7B180->unk_1800;
 v5=(f32 **)&p_lbl_1_bss_7B180->unk_1600;
 v6=&p_lbl_1_bss_7B180->unk_1824;
 v7=(u8 *)&p_lbl_1_bss_7B180->unk_17A8;
 v8=(u8 *)&p_lbl_1_bss_7B180->unk_1794;
 v9=-32767;
 for(v10=0;v10<p_lbl_1_bss_7B180->unk_174E;v10++) {
 lbl_8006DD14((void *)v1,loc_50);
 v13=*(s32 *)v3;
 *(EEVec *)loc_14=*(EEVec *)v2;
 if(v9<v13) v9=v13;
 if (*(u16 *)v4>1 &&
 !((*(f32 **)v5)[*v6-1] <= (f32)*(u16 *)v4)) {
 v12=lbl_1_rodata_6B60;
 fn_1_56298(v12,v12,v12,v12);
 v12=lbl_1_rodata_6BD0;
 fn_1_5621C(v12,v12,v12,v12);
 fn_1_681C((u8)fn_1_5910(),(u32 *)loc_8);
 psvec_sub(loc_14,loc_8,loc_8);
 v12=loc_8[0]*loc_8[0];
 v12=loc_8[1]*loc_8[1]+v12;
 v12=loc_8[2]*loc_8[2]+v12;
 v21=lbl_8006D0B4(v12);
 lbl_8006D668(loc_8);
 psvec_scale(loc_8,lbl_1_rodata_6CFC,loc_8);
 psvec_add(loc_14,loc_8,loc_8);
 fn_1_56000(1,3,1);
 lbl_8006DCA4();
 lbl_8006E0A4(loc_8);
 lbl_8006DFC4(loc_50);
 lbl_8006E14C((lbl_1_rodata_6CFC+v21)/v21);
 fn_80072558();
 fn_1_55FF0(lbl_1_rodata_6D00);
 if ((s32)p_lbl_1_bss_7B180->unk_20 != 0 && v10==p_lbl_1_bss_7B180->unk_174E-1) {
 v12=lbl_1_rodata_6C18; fn_1_5621C(v12,v12,lbl_1_rodata_6BD0,lbl_1_rodata_6BD0);
 } else {v12=lbl_1_rodata_6BD0; fn_1_5621C(v12,v12,lbl_1_rodata_6C18,v12);}
 v11=*(u32 *)v7;
 if(v11) {
 fn_1_14E5E4(v11,*(s16 *)((u8 *)*(u32 *)v8+954),lbl_1_rodata_6D00);
 } else {
 v11=*(u32 *)v8;
 if(v11) {
 fn_1_556B8(*((EEObject *)v11)->models[v0].model);
 lbl_8006DAEC();
 v11=*(u32 *)v8;
 fn_1_87610((Sig_fn_1_87610_Fn187610Object *)v11,(Sig_fn_1_87610_Fn187610Data *)v11);
 v11=*(u32 *)v8;
 fn_1_875B4((void *)v11,(void *)v11,(void *)(s8)*(s16 *)(v11+954),lbl_1_rodata_6D00);
 lbl_8006DC20();
 }}
 v12=lbl_1_rodata_6B60; fn_1_5621C(v12,v12,v12,v12);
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
 v33=eeclamp(eefade(v31),lbl_1_rodata_6B60,lbl_1_rodata_6BBC);
 lbl_8006DCA4();lbl_8006E0A4(loc_14);lbl_8006DFC4(loc_50);fn_80072558();fn_80074A60(4,1);
 if((s32)p_lbl_1_bss_7B180->unk_20!=0 && v10==p_lbl_1_bss_7B180->unk_174E-1) {
 v12=lbl_1_rodata_6C18;fn_1_5621C(v12,v12,lbl_1_rodata_6BD0,lbl_1_rodata_6BD0);
 }else {v12=lbl_1_rodata_6BD0;fn_1_5621C(v12,v12,lbl_1_rodata_6C18,v12);}
 v11=*(u32 *)v8;
 if(v11) {
 v37=(s8)*(s16 *)(v11+954);
 lbl_8006DB74(loc_20);
 v11=*(u32 *)v8;
 if((*(u32 *)(v11+912)&0x4000000)!=0) {
 v11=*(u32 *)(v11+928);
 if(!v11) return;
 fn_1_14E5E4(v11,v37,v33);
 } else {
 if((s8)*(u8 *)(v11+808)>=41) OSPanic((char *)lbl_1_data_3E62C,3173,(char *)lbl_1_data_3E73C);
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
 fn_1_875EC((void *)v11,(void *)v11,(void *)(s8)*(s16 *)(v11+954),v33);
 lbl_8006DC20();
 }}
 fn_80074A6C();
 v12=lbl_1_rodata_6BD0;fn_1_5621C(v12,v12,v12,v12);fn_1_56000(1,3,1);
 }
 v1+=48; v2+=12; v3+=4; v4+=2; v5++; v6++; v7+=4; v8+=4;
 }
 }
}
/* fzgx:end fn_1_EE530 */

/* fzgx:begin fn_1_EEB44 noprologue */
typedef signed short s16;
typedef signed long s32;


typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long u32;


typedef float f32;


typedef struct Vec3 {
f32 x;
f32 y;
f32 z;
} Vec3;


extern s16 lbl_1_bss_960;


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
} Obj_1_bss_7B180;
extern Obj_1_bss_7B180 lbl_1_bss_7B180;


extern u8 lbl_1_data_3E358[0xC];


typedef struct {
u8 pad0[0x24];
u8 min;
u8 sec;
u16 ms;
} GhostRecord;
typedef struct {
u8 pad0[0x1e0];
u8 min;
u8 sec;
u16 ms;
} GhostPlayer;
typedef struct {
u8 pad0[0x324];
s32 handle;
} GhostObject;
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
extern void *lbl_801A6410;
extern void fn_80008BEC(void *, int, u32);
extern GhostPlayer *fn_1_3F0D8(u32, f32 *, u8 *);
extern void fn_1_8645C(int, void *);
extern void lbl_8006DBAC(Vec3 *);
extern void fn_8006F5C4(s16 *, s16 *, s16 *);
extern s32 fn_1_F17B4(const void *);
extern void ghost_pack_bits(u32 *, const u32 *, const u32 *, const u32 *);
extern u8 fn_1_3F114(void);
extern s16 *fn_1_86254(int);
extern void fn_1_12A734(s32);
extern void fn_1_7F934(GhostObject *);
extern void fn_1_46B4(void *, void *, const char *, int);
extern int sprintf(char *, const char *, ...);
extern void fn_1_14DBCC(void *);
extern void fn_1_984F0(void *);
void fn_1_EEB44(void)
{
GhostStrings * str;
Obj_1_bss_7B180 * work;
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
GhostRecord *rec;
GhostRecord **recs;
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
str = (GhostStrings *)lbl_1_data_3E358;
work = &lbl_1_bss_7B180;
if ((s32)work->unk_8 != 0 && work->unk_38AC != 0 ) {
if ((s32)work->unk_3894 != 0) {
str->busy = 0;
} else {
i = 0;
cursor.slot = work->arr_18D8;
for (; i < 5; i++) {
fn_80008BEC(cursor.slot, 0, 0x30);
cursor.slot += 0x30;
}
if (lbl_1_bss_960 == 9) {
if ((s32)work->unk_16C8 >= 0 && (s32)work->unk_17CC == 0) {
player = fn_1_3F0D8(0, &speed, &misc);
ptime = ((player)->min * 60000 + (player)->sec * 1000 + (player)->ms) ;
rec = (GhostRecord *)work->unk_16B4;
if (ptime >= ((rec)->min * 60000 + (rec)->sec * 1000 + (rec)->ms) ) {
work->unk_174C = 3;
} else {
work->unk_174C = 1;
}
} else if ((s32)work->unk_17CC != 0) {
work->unk_174C = 0;
} else if (work->unk_174E == 0) {
work->unk_174C = 0;
}
} else {
if (work->unk_174E != 0 && (s32)work->unk_17CC == 0) {
player = fn_1_3F0D8(0, &speed, &misc);
ptime = ((player)->min * 60000 + (player)->sec * 1000 + (player)->ms) ;
count = work->unk_174E;
work->unk_174C = 1;
recs = (GhostRecord **)&work->unk_16B4;
for (j = 0; j < count; j++) {
rec = recs[j];
if (ptime >= ((rec)->min * 60000 + (rec)->sec * 1000 + (rec)->ms) ) {
work->unk_174C = 3;
}
}
} else if ((s32)work->unk_17CC != 0) {
work->unk_174C = 0;
} else if (work->unk_174E == 0) {
work->unk_174C = 0;
}
}
if (work->unk_16CC != 0xff) {
player = fn_1_3F0D8(0, &speed, &misc);
ptime = ((player)->min * 60000 + (player)->sec * 1000 + (player)->ms) ;
if ((s32)work->unk_20 != 0) {
recs = (GhostRecord **)&work->unk_16B4;
recs += work->unk_174E;
rec = recs[-2];
rtime = ((rec)->min * 60000 + (rec)->sec * 1000 + (rec)->ms) ;
} else {
recs = (GhostRecord **)&work->unk_16B4;
recs += work->unk_174E;
rec = recs[-1];
rtime = ((rec)->min * 60000 + (rec)->sec * 1000 + (rec)->ms) ;
}
if (rtime > ptime) {
work->unk_174D = 1;
} else {
work->unk_174D = 3;
}
} else {
work->unk_174D = 0;
}
work->unk_3894 = 1;
fn_1_8645C(0, mtx);
for (f = work->unk_0 - 3; f < work->unk_0; f++) {
if (f > 0 && f < 0x7080) {
lapFlags = (u8 *)work->unk_16E8;
lapFlags[f] = 1;
}
}
lbl_8006DBAC((Vec3 *)mtx);
fn_8006F5C4(&angX, &angY, &angZ);
((GhostFrame *)work->unk_38AC)->angleY = angZ >> 8;
((GhostFrame *)work->unk_38AC)->angleZ = angY;
((GhostFrame *)work->unk_38AC)->angleX = angX >> 8;
((GhostFrame *)work->unk_38AC)->lapDelta = work->unk_0 - work->unk_4;
packed0 = fn_1_F17B4(&mtx[0][3]);
packed1 = fn_1_F17B4(&mtx[1][3]);
packed2 = fn_1_F17B4(&mtx[2][3]);
ghost_pack_bits(&((GhostFrame *)work->unk_38AC)->packed, &packed0, &packed1, &packed2);
((GhostFrame *)work->unk_38AC)->flags = fn_1_3F114();
((GhostFrame *)work->unk_38AC)->pad = 0;
*(u8 *)work->unk_38B0 = 1;
work->unk_38AC += sizeof(GhostFrame);
work->unk_38B0++;
work->unk_1820++;
work->unk_4 = work->unk_0;
work->unk_0++;
work->unk_C = 1;
str->course = 0;
course = fn_1_86254(0);
if (course != ((void *)0) ) {
str->course = course[3];
}
cursor.objs = (GhostObject **)&work->unk_1794;
otherCursor.items = (void **)&work->unk_17A8;
{
for (i = 0; i < 5; i++) {
if (cursor.objs[i] != ((void *)0) ) {
if (cursor.objs[i]->handle != -1) {
fn_1_12A734(cursor.objs[i]->handle);
cursor.objs[i]->handle = -1;
}
fn_1_7F934(cursor.objs[i]);
fn_1_46B4(lbl_801A6410, cursor.objs[i], str->file, 0xd89);
sprintf(objName, str->fmtObj, i);
cursor.objs[i] = ((void *)0) ;
}
if (otherCursor.items[i] != ((void *)0) ) {
fn_1_14DBCC(otherCursor.items[i]);
fn_1_46B4(lbl_801A6410, otherCursor.items[i], str->file, 0xd93);
sprintf(itemName, str->fmtItem, i);
otherCursor.items[i] = ((void *)0) ;
}
}
}
otherCursor.ghost = work->arr_19C8;
for (ghostCounter.value = 0; ghostCounter.value < work->unk_174E; ghostCounter.value++) {
fn_1_984F0(otherCursor.ghost + ghostCounter.value * 0x620);
}
str->busy = 0;
}
}
return;
}
/* fzgx:end fn_1_EEB44 */

/* fzgx:begin fn_1_EF0A0 */
// fn_1_EF0A0: empty in retail (single blr).
void fn_1_EF0A0(void) {
}
/* fzgx:end fn_1_EF0A0 */

/* fzgx:begin fn_1_EF0A4 */
// fn_1_EF0A4: empty in retail (single blr).
void fn_1_EF0A4(void) {
}
/* fzgx:end fn_1_EF0A4 */

/* fzgx:begin fn_1_EF0A8 */

/* a 16-byte record of the buffer at lbl_1_bss_7C85C+0x8 */
typedef struct {
    u8 unk_0;
    u8 pad_1[0x3];
    u32 pad_4[0x3];
} Fn1EF0A8Record;

/* local view of lbl_1_bss_7ECB4 */
typedef struct {
    u8 pad_0[0x16];
    s16 unk_16;
    u8 pad_18[0x30];
} Fn1EF0A8Obj;

/* the retail TU's .bss objects this function uses, at their retail offsets, so MWCC addresses them off one
 * section base; the fzgx_pool_gap_ objects span the retail objects in between, which this function does not touch */
u32 fzgx_obj_lbl_1_bss_7B180[2];
u8 fzgx_pool_gap_7B188[0x8];
s32 fzgx_obj_lbl_1_bss_7B190;
u32 fzgx_pool_gap_7B194;
u32 fzgx_obj_lbl_1_bss_7B198;
u8 fzgx_pool_gap_7B19C[0x13E8];
u32 fzgx_obj_lbl_1_bss_7C584;
u8 fzgx_pool_gap_7C588[0x1F8];
f32 *lbl_1_bss_7C584__fzgx_offset_1FC[5];
u8 fzgx_pool_gap_7C794[0xC8];
u32 fzgx_obj_lbl_1_bss_7C85C;
u32 fzgx_pool_gap_7C860;
Fn1EF0A8Record *lbl_1_bss_7C85C__fzgx_offset_8;
u8 *lbl_1_bss_7C85C__fzgx_offset_C;
u8 fzgx_pool_gap_7C86C[0x62];
u8 fzgx_obj_lbl_1_bss_7C8CE;
u8 fzgx_pool_gap_7C8CF;
u8 fzgx_pool_gap_7C8D0[0x7C];
u32 fzgx_obj_lbl_1_bss_7C94C;
u8 fzgx_pool_gap_7C950[0x30];
u16 lbl_1_bss_7C94C__fzgx_offset_34[5];
u16 fzgx_pool_gap_7C98A;
u8 fzgx_pool_gap_7C98C[0x14];
u32 lbl_1_bss_7C94C__fzgx_offset_54;
u32 lbl_1_bss_7C94C__fzgx_offset_58[5];
u8 fzgx_pool_gap_7C9B8[0xA0];
u32 fzgx_obj_lbl_1_bss_7CA58;
u8 fzgx_pool_gap_7CA5C[0xEC];
u8 lbl_1_bss_7CA58__fzgx_offset_F0[5][0x620];
u8 fzgx_pool_gap_7E9E8[0x50];
u32 fzgx_obj_lbl_1_bss_7EA38;
u8 fzgx_pool_gap_7EA3C[0x8];
u8 lbl_1_bss_7EA38__fzgx_offset_C[5][0x30];
u8 lbl_1_bss_7EA38__fzgx_offset_FC[5][0xC];
u32 lbl_1_bss_7EA38__fzgx_offset_138[5];
u8 lbl_1_bss_7EA38__fzgx_offset_14C[5][0x30];
u8 lbl_1_bss_7EA38__fzgx_offset_23C[5][0xC];
u32 fzgx_pool_gap_7ECB0;
Fn1EF0A8Obj fzgx_obj_lbl_1_bss_7ECB4;

#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") static void fn_1_EF0A8_fzgx_bss_prime(void) {
    volatile u32 s;  /* fzgx-allow: S2 primer sink */
    s = fzgx_obj_lbl_1_bss_7B180[0];
    s = fzgx_pool_gap_7B188[0];
    s = fzgx_obj_lbl_1_bss_7B190;
    s = fzgx_pool_gap_7B194;
    s = fzgx_obj_lbl_1_bss_7B198;
    s = fzgx_pool_gap_7B19C[0];
    s = fzgx_obj_lbl_1_bss_7C584;
    s = fzgx_pool_gap_7C588[0];
    s = (u32)lbl_1_bss_7C584__fzgx_offset_1FC[0];
    s = fzgx_pool_gap_7C794[0];
    s = fzgx_obj_lbl_1_bss_7C85C;
    s = fzgx_pool_gap_7C860;
    s = (u32)lbl_1_bss_7C85C__fzgx_offset_8;
    s = (u32)lbl_1_bss_7C85C__fzgx_offset_C;
    s = fzgx_pool_gap_7C86C[0];
    s = fzgx_obj_lbl_1_bss_7C8CE;
    s = fzgx_pool_gap_7C8CF;
    s = fzgx_pool_gap_7C8D0[0];
    s = fzgx_obj_lbl_1_bss_7C94C;
    s = fzgx_pool_gap_7C950[0];
    s = lbl_1_bss_7C94C__fzgx_offset_34[0];
    s = fzgx_pool_gap_7C98A;
    s = fzgx_pool_gap_7C98C[0];
    s = lbl_1_bss_7C94C__fzgx_offset_54;
    s = lbl_1_bss_7C94C__fzgx_offset_58[0];
    s = fzgx_pool_gap_7C9B8[0];
    s = fzgx_obj_lbl_1_bss_7CA58;
    s = fzgx_pool_gap_7CA5C[0];
    s = lbl_1_bss_7CA58__fzgx_offset_F0[0][0];
    s = fzgx_pool_gap_7E9E8[0];
    s = fzgx_obj_lbl_1_bss_7EA38;
    s = fzgx_pool_gap_7EA3C[0];
    s = lbl_1_bss_7EA38__fzgx_offset_C[0][0];
    s = lbl_1_bss_7EA38__fzgx_offset_FC[0][0];
    s = lbl_1_bss_7EA38__fzgx_offset_138[0];
    s = lbl_1_bss_7EA38__fzgx_offset_14C[0][0];
    s = lbl_1_bss_7EA38__fzgx_offset_23C[0][0];
    s = fzgx_pool_gap_7ECB0;
    s = fzgx_obj_lbl_1_bss_7ECB4.pad_0[0];
}
#pragma section code_type ".text"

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

    for (i = 0; i < fzgx_obj_lbl_1_bss_7C8CE; i++) {
        fn_1_F0D10(i, lbl_1_bss_7EA38__fzgx_offset_C[i]);
        fn_1_F0B5C(i, (V3 *)(void *)(lbl_1_bss_7EA38__fzgx_offset_FC[i]));
        fn_1_F0E00(i, (s32 *)(void *)(&lbl_1_bss_7EA38__fzgx_offset_138[i]));
        if (fn_1_3F164() == 0) {
            if (lbl_1_bss_7C94C__fzgx_offset_34[i] <
                lbl_1_bss_7C584__fzgx_offset_1FC[i][lbl_1_bss_7C94C__fzgx_offset_58[i] - 1]) {
                lbl_1_bss_7C94C__fzgx_offset_34[i]++;
            }
        }
        fn_1_F0D10(i, lbl_1_bss_7EA38__fzgx_offset_14C[i]);
        fn_1_F0B5C(i, (V3 *)(void *)(lbl_1_bss_7EA38__fzgx_offset_23C[i]));
        fn_1_F143C( (FnObject *)(void *)(lbl_1_bss_7CA58__fzgx_offset_F0[i]), i, (const f32 *)(void *)(lbl_1_bss_7EA38__fzgx_offset_23C[i]), (const f32 *)(void *)(lbl_1_bss_7EA38__fzgx_offset_FC[i]), lbl_1_bss_7EA38__fzgx_offset_14C[i]);
    }
    fn_1_EE530();

    count = lbl_1_bss_7C94C__fzgx_offset_54;
    flags = lbl_1_bss_7C85C__fzgx_offset_C;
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
        fzgx_obj_lbl_1_bss_7B190 = 1;
    } else if (step != 1) {
        dst = lbl_1_bss_7C85C__fzgx_offset_8;
        sum = 0;
        kept = 0;
        for (i = 0; i < lbl_1_bss_7C94C__fzgx_offset_54; i++) {
            if (i % step == 0 || lbl_1_bss_7C85C__fzgx_offset_C[i] != 0) {
                kept++;
                *dst = lbl_1_bss_7C85C__fzgx_offset_8[i];
                dst->unk_0 = sum;
                sum = 0;
                dst++;
            }
            sum += lbl_1_bss_7C85C__fzgx_offset_8[i].unk_0;
        }
        for (i = 0; i < lbl_1_bss_7C94C__fzgx_offset_54; i++) {
            lbl_1_bss_7C85C__fzgx_offset_C[i] = 0;
        }
        lbl_1_bss_7C94C__fzgx_offset_54 = kept;
    }

    fzgx_obj_lbl_1_bss_7B198 = 0;
    if (fzgx_obj_lbl_1_bss_7B190 != 0) {
        lbl_1_data_3E52C = 9;
    } else {
        fn_80008BEC(&fzgx_obj_lbl_1_bss_7ECB4, 0, 0x48);
        fn_1_F190C(0);
        fn_1_F190C(1);
        fzgx_obj_lbl_1_bss_7ECB4.unk_16 = 0;
        lbl_1_data_3E52C = 0xC;
        if (lbl_1_bss_960 != 2) {
            fn_1_48418(2);
            fn_1_159440(2, 0);
        }
    }
}
/* fzgx:end fn_1_EF0A8 */

/* fzgx:begin fn_1_EF484 */
// fn_1_EF484: empty in retail (single blr).
void fn_1_EF484(void) {
}
/* fzgx:end fn_1_EF484 */

/* fzgx:begin fn_1_EF488 */
void fn_1_EF488(void) {
    fn_1_EE530();
    if (!fn_1_B7C00()) {
        fn_1_B9BE0();
        fn_1_B9DE8(&lbl_1_bss_7ECB4);
        lbl_1_bss_7ECB4.unk_0 = 4;
        lbl_1_bss_7ECB4.unk_4 = 9;
        lbl_1_bss_7EA00[0] = 0;
        lbl_1_data_3E52C = 13;
    }
}
/* fzgx:end fn_1_EF488 */

/* fzgx:begin fn_1_EF4F4 */
// fn_1_EF4F4: empty in retail (single blr).
void fn_1_EF4F4(void) {
}
/* fzgx:end fn_1_EF4F4 */

/* fzgx:begin fn_1_EF4F8 */
typedef struct {
    u8 pad_000[0x1D4];
    s32 state;
    u8 pad_1D8[0x08];
    s32 saved_state;
    u8 work[0x100];
} MainRelData;

typedef struct {
    u32 unk_0;
    u8 pad_4[0x2C0];
} fn_1_EF4F8_Obj_1_bss_7C584;



void fn_1_EF4F8(void) {
    struct { u32 * value; } entries;
    s32 i;
    MainRelData *data;
    u32 *global;
    s32 zero;
    s32 status;

    data = &(*(MainRelData *)&lbl_1_data_3E358);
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

    fn_1_BC29C(&(*(fn_1_EF4F8_Obj_1_bss_7ECB4 *)&lbl_1_bss_7ECB4));
    fn_1_B9C0C();
    entries.value = (u32 *)&(*(fn_1_EF4F8_Obj_1_bss_7C584 *)&lbl_1_bss_7C584);
    global = &(*(u32 *)&lbl_801A6410);
    i = 0;
    zero = 0;
    for (; i < 0x7F; i++) {
        if (*entries.value != 0) {
            fn_1_46B4(*global, *entries.value, (const char *)(void *)(&data->work[0xF0]), 0xEBA);
            *entries.value = zero;
        }
        entries.value++;
    }
    data->state = data->saved_state;
    fn_1_1596DC(2);
    fn_1_484CC(2);
}
/* fzgx:end fn_1_EF4F8 */

/* fzgx:begin fn_1_EF5DC */
// fn_1_EF5DC: empty in retail (single blr).
void fn_1_EF5DC(void) {
}
/* fzgx:end fn_1_EF5DC */

/* fzgx:begin fn_1_EF5E0 */

/* three words copied as one (retail loads two before storing them, MWCC's struct-copy order) */
typedef struct {
    u32 unk_0[3];
} Fn1EF5E0Words;

/* local view of a lbl_1_bss_7B1AC entry */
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

/* the retail TU's .data objects this function uses, at their retail offsets, so MWCC addresses them off one
 * section base; its .bss primer comes first, which gives the .bss base r30 and the .data base r29 as in retail */
u8 fzgx_obj_lbl_1_data_3E358[0xC] = {1};
u8 fzgx_pool_gap_3E364[0x1D4 - 0xC] = {1};
s32 fzgx_obj_lbl_1_data_3E52C = 1;
u32 fzgx_obj_lbl_1_data_3E530 = 1;
s16 lbl_1_data_3E530__fzgx_offset_4 = 1;
s16 fzgx_pool_gap_3E536 = 1;
u8 fzgx_pool_gap_3E538[0x2D4 - 0x1E0] = {1};
char fzgx_pool_data_3E62C[8] = "ghost.c";

/* the retail TU's .bss objects this function uses, at their retail offsets, so MWCC addresses them off one
 * section base */
u32 fzgx_obj_lbl_1_bss_7B180[2];
s32 fzgx_obj_lbl_1_bss_7B188;
s32 lbl_1_bss_7B188__fzgx_offset_4;
u8 fzgx_pool_gap_7B190[0x1C];
Fn1EF5E0Entry fzgx_obj_lbl_1_bss_7B1AC[127];
void *fzgx_obj_lbl_1_bss_7C584[177];
u8 fzgx_pool_gap_7C848[0x14];
u32 fzgx_obj_lbl_1_bss_7C85C;
u8 lbl_1_bss_7C85C__fzgx_offset_4;
u8 fzgx_pool_gap_7C861;
u8 fzgx_pool_gap_7C862;
u8 fzgx_pool_gap_7C863;
void *lbl_1_bss_7C85C__fzgx_offset_8;
u8 fzgx_pool_gap_7C868[0xE4];
u32 fzgx_obj_lbl_1_bss_7C94C[21];
s32 lbl_1_bss_7C94C__fzgx_offset_54;

#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") static void fn_1_EF5E0_fzgx_bss_prime(void) {
    volatile u32 s;  /* fzgx-allow: S2 primer sink */
    s = fzgx_obj_lbl_1_bss_7B180[0];
    s = fzgx_obj_lbl_1_bss_7B188;
    s = lbl_1_bss_7B188__fzgx_offset_4;
    s = fzgx_pool_gap_7B190[0];
    s = fzgx_obj_lbl_1_bss_7B1AC[0].unk_0;
    s = (u32)fzgx_obj_lbl_1_bss_7C584[0];
    s = fzgx_pool_gap_7C848[0];
    s = fzgx_obj_lbl_1_bss_7C85C;
    s = lbl_1_bss_7C85C__fzgx_offset_4;
    s = fzgx_pool_gap_7C861;
    s = fzgx_pool_gap_7C862;
    s = fzgx_pool_gap_7C863;
    s = (u32)lbl_1_bss_7C85C__fzgx_offset_8;
    s = fzgx_pool_gap_7C868[0];
    s = fzgx_obj_lbl_1_bss_7C94C[0];
    s = lbl_1_bss_7C94C__fzgx_offset_54;
    s = fzgx_obj_lbl_1_data_3E358[0];
    s = fzgx_pool_gap_3E364[0];
    s = fzgx_obj_lbl_1_data_3E52C;
    s = fzgx_obj_lbl_1_data_3E530;
    s = lbl_1_data_3E530__fzgx_offset_4;
    s = fzgx_pool_gap_3E536;
    s = fzgx_pool_gap_3E538[0];
    s = fzgx_pool_data_3E62C[0];
}
#pragma section code_type ".text"

void fn_1_EF5E0(void) {
    f32 a;
    u8 b;
    s16 value;
    u8 *record;
    u8 *records;
    void *buffer;

    if (fzgx_obj_lbl_1_bss_7B188 != 0 && lbl_1_bss_7B188__fzgx_offset_4 != 0) {
        fn_1_EE530();
        if (fzgx_obj_lbl_1_bss_7C584[0] != NULL) {
            fn_1_46B4(lbl_801A6410[0], (u32)(void *)(fzgx_obj_lbl_1_bss_7C584[0]), fzgx_pool_data_3E62C, 0xEDD);
        }
        buffer = ((void *)fn_1_4630(lbl_801A6410[0], 0x3E80, fzgx_pool_data_3E62C, 0xEE0));
        fn_80008BA8(buffer, lbl_1_bss_7C85C__fzgx_offset_8, 0x3E80);
        record = fn_1_3F0D8(0, &a, &b);
        value = lbl_1_data_3E530__fzgx_offset_4;
        fzgx_obj_lbl_1_bss_7B1AC[0].unk_0 = value;
        fzgx_obj_lbl_1_bss_7B1AC[0].unk_1 = lbl_1_bss_7C85C__fzgx_offset_4;
        fzgx_obj_lbl_1_bss_7B1AC[0].unk_18 = lbl_1_bss_7C94C__fzgx_offset_54;
        fzgx_obj_lbl_1_bss_7B1AC[0].unk_1C = *(Fn1EF5E0Words *)(record + 0x1D8);
        fzgx_obj_lbl_1_bss_7B1AC[0].unk_8 = 0x46;
        fzgx_obj_lbl_1_bss_7B1AC[0].unk_9 = 0x5A;
        fzgx_obj_lbl_1_bss_7B1AC[0].unk_A = 0;
        fzgx_obj_lbl_1_bss_7B1AC[0].unk_3 = 1;
        if (value >= 0x29 && value < 0x3A) {
            records = fn_1_36AD0();
            fzgx_obj_lbl_1_bss_7B1AC[0].unk_4 = 1;
            fzgx_obj_lbl_1_bss_7B1AC[0].unk_5 = records[0x81A4];
            fzgx_obj_lbl_1_bss_7B1AC[0].unk_6 = records[0x81AC];
            fzgx_obj_lbl_1_bss_7B1AC[0].unk_7 = records[0x81B4];
        } else {
            fzgx_obj_lbl_1_bss_7B1AC[0].unk_4 = 0;
        }
        fzgx_obj_lbl_1_bss_7B1AC[0].unk_2 = lbl_1_bss_8B3A0.unk_9F << 8;
        fzgx_obj_lbl_1_bss_7C584[0] = buffer;
        fzgx_obj_lbl_1_data_3E52C = 6;
    }
}
/* fzgx:end fn_1_EF5E0 */

/* fzgx:begin fn_1_EF764 */
// fn_1_EF764: empty in retail (single blr).
void fn_1_EF764(void) {
}
/* fzgx:end fn_1_EF764 */

/* fzgx:begin fn_1_EF768 noprologue */
#include "types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/ghost.h"

extern void fn_1_EE530(void);
extern u32 fn_1_4630(u32, u32, const void *, u32);
extern void fn_80008BA8(void *, const void *, u32);
extern void fn_1_C0510(void *);
extern void fn_1_46B4(u32, u32, void *, u32);
extern u32 lbl_801A6410[];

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

/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */
u32 fzgx_obj_lbl_1_bss_7B180[2];
u32 fzgx_obj_lbl_1_bss_7B188[2];
u32 lbl_1_bss_7B190[2];
u32 lbl_1_bss_7B198;
lbl_1_bss_7B19C_t lbl_1_bss_7B19C;
u32 fzgx_obj_lbl_1_bss_7B1A4[2];
lbl_1_bss_7B1AC_t fzgx_obj_lbl_1_bss_7B1AC;
lbl_1_bss_7C584_t fzgx_obj_lbl_1_bss_7C584;
u32 lbl_1_bss_7C848[2];
u32 lbl_1_bss_7C850[3];
u32 fzgx_obj_lbl_1_bss_7C85C[28];
u8 lbl_1_bss_7C85C__fzgx_offset_70;
u8 lbl_1_bss_7C85C__fzgx_offset_71;
u16 lbl_1_bss_7C85C__fzgx_offset_72;
u32 lbl_1_bss_7C8CE__fzgx_offset_2[17];
u32 lbl_1_bss_7C914[13];
u32 lbl_1_bss_7C948;
u32 lbl_1_bss_7C94C[67];
u32 lbl_1_bss_7CA58[2020];
u32 fzgx_obj_lbl_1_bss_7E9E8[6];
u32 lbl_1_bss_7EA00[14];
u32 lbl_1_bss_7EA38[159];
lbl_1_bss_7ECB4_t fzgx_obj_lbl_1_bss_7ECB4;

#pragma section code_type ".fzgxpool"
static void fzgx_bss_layout(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
    s = *(u8 *)&fzgx_obj_lbl_1_bss_7B180;
    s = *(u8 *)&fzgx_obj_lbl_1_bss_7B188;
    s = *(u8 *)&lbl_1_bss_7B190;
    s = *(u8 *)&lbl_1_bss_7B198;
    s = *(u8 *)&lbl_1_bss_7B19C;
    s = *(u8 *)&fzgx_obj_lbl_1_bss_7B1A4;
    s = *(u8 *)&fzgx_obj_lbl_1_bss_7B1AC;
    s = *(u8 *)&fzgx_obj_lbl_1_bss_7C584;
    s = *(u8 *)&lbl_1_bss_7C848;
    s = *(u8 *)&lbl_1_bss_7C850;
    s = *(u8 *)&fzgx_obj_lbl_1_bss_7C85C;
    s = lbl_1_bss_7C85C__fzgx_offset_70;
    s = lbl_1_bss_7C85C__fzgx_offset_71;
    s = *(u8 *)&lbl_1_bss_7C85C__fzgx_offset_72;
    s = *(u8 *)&lbl_1_bss_7C8CE__fzgx_offset_2;
    s = *(u8 *)&lbl_1_bss_7C914;
    s = *(u8 *)&lbl_1_bss_7C948;
    s = *(u8 *)&lbl_1_bss_7C94C;
    s = *(u8 *)&lbl_1_bss_7CA58;
    s = *(u8 *)&fzgx_obj_lbl_1_bss_7E9E8;
    s = *(u8 *)&lbl_1_bss_7EA00;
    s = *(u8 *)&lbl_1_bss_7EA38;
    s = *(u8 *)&fzgx_obj_lbl_1_bss_7ECB4;
}
#pragma section code_type ".text"

void fn_1_EF768(void) {
    u32 *p;
    u32 i;
    u32 v;
    u32 h;
    Obj_3B34 *o;

    
    fn_1_EE530();
    h = fn_1_4630(lbl_801A6410[0], 0x3ea8, lbl_1_data_3E62C, 0xf14);
    lbl_1_bss_7B19C.unk_1c = h;
    fn_80008BA8((void *)h, fzgx_obj_lbl_1_bss_7B1AC.unk_2c, 0x28);
    fn_80008BA8((void *)(lbl_1_bss_7B19C.unk_1c + 0x28), (const void *)fzgx_obj_lbl_1_bss_7C584.unk_1404[0], 0x3e80);
    o = &fzgx_obj_lbl_1_bss_7ECB4.unk_3b34;
    o->unk_8 = lbl_1_bss_7B19C.unk_1c;
    o->unk_c = 0x3ea8;
    o->unk_10 = 2;
    fn_1_C0510(o);
    p = fzgx_obj_lbl_1_bss_7C584.unk_1404;
    for (i = 0; i < 0x7f; i++) {
        v = p[i];
        if (v != 0) {
            fn_1_46B4(lbl_801A6410[0], v, lbl_1_data_3E62C, 0xf28);
            p[i] = 0;
        }
    }
    lbl_1_data_3E52C = 7;
}
/* fzgx:end fn_1_EF768 */

/* fzgx:begin fn_1_EF85C noprologue */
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

// fn_1_EF85C: empty in retail (single blr).
void fn_1_EF85C(void) {
}
/* fzgx:end fn_1_EF85C */

/* fzgx:begin fn_1_EF860 noprologue */
void fn_1_EF860(void) {
    u8 *base = lbl_1_data_3E358;
    u32 value;

    fn_1_EE530();
    if (!fn_1_B7C00()) {
        if (!fn_1_B7CD4()) {
            value = fn_1_B7C5C();
            OSReport((const char *)(base + 0x3ac), value);
        }
        if (lbl_1_bss_7B19C[0] != 0) {
            fn_1_46B4(lbl_801A6410[0], lbl_1_bss_7B19C[0],
                      (base + 0x2d4), 0xf44);
            lbl_1_bss_7B19C[0] = 0;
        }
        if (lbl_1_bss_7ECB4.unk_14 == (s8)8) {
            fn_1_C1394();
            *((u32 *)(base + 0x1d4)) = 0xd;
        } else {
            *((u32 *)(base + 0x1d4)) = 8;
        }
    }
}
/* fzgx:end fn_1_EF860 */

/* fzgx:begin fn_1_EF920 noprologue */
// fn_1_EF920: empty in retail (single blr).
void fn_1_EF920(void) {
}
/* fzgx:end fn_1_EF920 */

/* fzgx:begin fn_1_EF924 */



void fn_1_EF924(void) {
    fn_1_EE530();
    lbl_1_data_3E52C = lbl_1_data_3E538;
    fn_1_BC29C((((u8 *)&lbl_1_bss_7ECB4)));
    fn_1_B9C0C();
    fn_1_1596DC(2);
    fn_1_484CC(2);
}
/* fzgx:end fn_1_EF924 */

/* fzgx:begin fn_1_EF978 noprologue */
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

// fn_1_EF978: empty in retail (single blr).
void fn_1_EF978(void) {
}
/* fzgx:end fn_1_EF978 */

/* fzgx:begin fn_1_EF97C noprologue */
void fn_1_EF97C(void) {
    u8 *base = lbl_1_data_3E358;

    fn_1_EE530();

    if ((lbl_1_bss_9F8.unk_8 >> 8) & 1) {
        *(s32 *)(base + 0x1D4) = 10;
    }

    fn_1_49410();
    fn_1_495FC();
    fn_1_496FC(lbl_1_rodata_6D20, lbl_1_rodata_6D24);
    fn_1_495C8(9);

    if (lbl_1_bss_7B198) {
        fn_1_4AE0C(base + 0x40C);
    } else {
        fn_1_4AE0C(base + 0x458);
    }
}
/* fzgx:end fn_1_EF97C */

/* fzgx:begin fn_1_EFA18 noprologue */
// fn_1_EFA18: empty in retail (single blr).
void fn_1_EFA18(void) {
}
/* fzgx:end fn_1_EFA18 */

/* fzgx:begin fn_1_EFA1C noprologue */
#include "rel/main_rel/phys.h"

extern void lbl_8006DCA4(void *base, void *arg);
extern void fn_1_A71AC(void);
extern void fn_8006F828(void *base, f32 *out);
extern void fn_1_E4A38(void *base, s32 x, s32 y, void *arg);
extern f32 lbl_1_rodata_67A8;
extern u32 lbl_1_rodata_6A8C[3];
extern u32 strstr(const u8* left, const char* right);
extern u32 strlen(const char* string);
extern void fn_1_8CED0(void* object, s32 value0, s32 value1);
extern void fn_1_8D0A4(void* object);
extern void fn_800734A8(u32, u32, u32, u32);
extern void fn_80072EDC(u32, s32);
extern void fn_800745A4(u32, s32, s32, u32, s32, s32);
extern void fn_80073778(void *, u32);
extern void fn_80015C1C(void *, f32, f32, f32, f32, f32, f32, f32, f32, f32);
extern void lbl_8006DFFC(void *, void *, void *);
extern void GXLoadTexMtxImm(void *, u32, s32);
extern f32 lbl_1_rodata_6780[236];
extern f32 fn_1_A6FE8(void);
extern void fn_1_E8938(void);
extern void fn_1_8D1C8(void *object, void (*callback)(void), int arg);
extern u32 fn_1_3F8C0(void);
extern u32 fn_80008E84(u32 value);
extern u32 lbl_1_bss_7C94C[67];
extern void fn_1_BC29C(u8 *);


extern f32 lbl_1_rodata_67A8;
extern u32 lbl_1_rodata_6A8C[3];
extern void fn_1_9C724(void);
extern void fn_1_DD890(void *);
extern void fn_1_9CC40(void);

void fn_1_EFA1C(void) {
    fn_1_EE530();
    lbl_1_data_3E52C = lbl_1_data_3E538;
}
/* fzgx:end fn_1_EFA1C */

/* fzgx:begin fn_1_EFA4C noprologue */
// fn_1_EFA4C: empty in retail (single blr).
void fn_1_EFA4C(void) {
}
/* fzgx:end fn_1_EFA4C */

/* fzgx:begin ghost_reset noprologue */
void ghost_reset(void) {
    lbl_1_bss_7C85C__fzgx_offset_72[0] = 0;
    lbl_1_data_3E52C = -1;
    fn_1_F1D70();
}
/* fzgx:end ghost_reset */

/* fzgx:begin fn_1_EFA88 noprologue */
// fn_1_EFA88: empty in retail (single blr).
void fn_1_EFA88(void) {
}
/* fzgx:end fn_1_EFA88 */

/* fzgx:begin fn_1_EFA8C */




/* the retail TU's .bss objects this function uses, at their retail offsets, so MWCC addresses them off one
 * section base; the fzgx_pool_gap_ objects span the retail objects in between, which this function does not touch */
u32 fzgx_obj_lbl_1_bss_7B180[2];
u8 fzgx_pool_gap_7B188[0x13FC];
u32 fzgx_obj_lbl_1_bss_7C584[127];
f32 *lbl_1_bss_7C584__fzgx_offset_1FC[5];
f32 *lbl_1_bss_7C584__fzgx_offset_210[5];
f32 *lbl_1_bss_7C584__fzgx_offset_224[5];
f32 *lbl_1_bss_7C584__fzgx_offset_238[5];
u8 *lbl_1_bss_7C584__fzgx_offset_24C[5];
s16 *lbl_1_bss_7C584__fzgx_offset_260[5];
u8 *lbl_1_bss_7C584__fzgx_offset_274[5];
u8 *lbl_1_bss_7C584__fzgx_offset_288[5];
u16 *lbl_1_bss_7C584__fzgx_offset_29C[5];
GhostHeader *lbl_1_bss_7C584__fzgx_offset_2B0[5];
u32 fzgx_pool_gap_7C848[0x21];
u8 fzgx_pool_gap_7C8CC;
u8 fzgx_pool_gap_7C8CD;
u8 fzgx_obj_lbl_1_bss_7C8CE;
u8 fzgx_pool_gap_7C8CF;
u32 fzgx_pool_gap_7C8D0;
u8 lbl_1_bss_7C8CE__fzgx_offset_6;
u8 fzgx_pool_gap_7C8D5;
u8 fzgx_pool_gap_7C8D6;
u8 fzgx_pool_gap_7C8D7;
u32 fzgx_pool_gap_7C8D8[0x1D];
u32 fzgx_obj_lbl_1_bss_7C94C;
u32 fzgx_pool_gap_7C950[0xF];
u32 lbl_1_bss_7C94C__fzgx_offset_40[5];
u32 fzgx_pool_gap_7C9A0;
u32 lbl_1_bss_7C94C__fzgx_offset_58[5];

/* the retail TU's .data objects this function uses, at their retail offsets, so MWCC addresses them off one
 * section base */
u8 fzgx_obj_lbl_1_data_3E358[0xC] = {1};
u8 fzgx_pool_gap_3E364[0x1D4 - 0xC] = {1};
s32 fzgx_obj_lbl_1_data_3E52C = 1;
u8 fzgx_pool_gap_3E530[0x2D4 - 0x1D8] = {1};
char fzgx_pool_data_3E62C[8] = "ghost.c";
u8 fzgx_pool_gap_3E634[0x78] = {1};
char fzgx_pool_data_3E6AC[16] = "save_???[%d]\n";

#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") static void fn_1_EFA8C_fzgx_bss_prime(void) {
    volatile u32 s;  /* fzgx-allow: S2 primer sink */
    s = fzgx_obj_lbl_1_bss_7B180[0];
    s = fzgx_pool_gap_7B188[0];
    s = fzgx_obj_lbl_1_bss_7C584[0];
    s = (u32)lbl_1_bss_7C584__fzgx_offset_1FC[0];
    s = (u32)lbl_1_bss_7C584__fzgx_offset_210[0];
    s = (u32)lbl_1_bss_7C584__fzgx_offset_224[0];
    s = (u32)lbl_1_bss_7C584__fzgx_offset_238[0];
    s = (u32)lbl_1_bss_7C584__fzgx_offset_24C[0];
    s = (u32)lbl_1_bss_7C584__fzgx_offset_260[0];
    s = (u32)lbl_1_bss_7C584__fzgx_offset_274[0];
    s = (u32)lbl_1_bss_7C584__fzgx_offset_288[0];
    s = (u32)lbl_1_bss_7C584__fzgx_offset_29C[0];
    s = (u32)lbl_1_bss_7C584__fzgx_offset_2B0[0];
    s = fzgx_pool_gap_7C848[0];
    s = fzgx_pool_gap_7C8CC;
    s = fzgx_pool_gap_7C8CD;
    s = fzgx_obj_lbl_1_bss_7C8CE;
    s = fzgx_pool_gap_7C8CF;
    s = fzgx_pool_gap_7C8D0;
    s = lbl_1_bss_7C8CE__fzgx_offset_6;
    s = fzgx_pool_gap_7C8D5;
    s = fzgx_pool_gap_7C8D6;
    s = fzgx_pool_gap_7C8D7;
    s = fzgx_pool_gap_7C8D8[0];
    s = fzgx_obj_lbl_1_bss_7C94C;
    s = fzgx_pool_gap_7C950[0];
    s = lbl_1_bss_7C94C__fzgx_offset_40[0];
    s = fzgx_pool_gap_7C9A0;
    s = lbl_1_bss_7C94C__fzgx_offset_58[0];
    s = fzgx_obj_lbl_1_data_3E358[0];
    s = fzgx_pool_gap_3E364[0];
    s = fzgx_obj_lbl_1_data_3E52C;
    s = fzgx_pool_gap_3E530[0];
    s = fzgx_pool_data_3E62C[0];
    s = fzgx_pool_gap_3E634[0];
    s = fzgx_pool_data_3E6AC[0];
}
#pragma section code_type ".text"

static inline void fn_1_EFA8C_store_record(u32 idx, u32 i, GhostRec *rec, u32 *x, u32 *y, u32 *z) {
    fn_1_F18C0(rec->unk_8, x, y, z);
    lbl_1_bss_7C584__fzgx_offset_210[idx][i] = fn_1_F1650(x);
    lbl_1_bss_7C584__fzgx_offset_224[idx][i] = fn_1_F1650(y);
    lbl_1_bss_7C584__fzgx_offset_238[idx][i] = fn_1_F1650(z);
    lbl_1_bss_7C584__fzgx_offset_24C[idx][i] = rec->unk_2;
    lbl_1_bss_7C584__fzgx_offset_260[idx][i] = rec->unk_4;
    lbl_1_bss_7C584__fzgx_offset_274[idx][i] = rec->unk_3;
    lbl_1_bss_7C584__fzgx_offset_288[idx][i] = rec->unk_1;
    lbl_1_bss_7C584__fzgx_offset_29C[idx][i] = rec->unk_6;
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

    for (i = 0; i < lbl_1_bss_7C8CE__fzgx_offset_6; i++) {
        if (lbl_1_bss_7C584__fzgx_offset_1FC[i] != NULL) {
            fn_1_46B4( (u32)(void *)((*((void * *)&lbl_801A6410))), (u32)(void *)(lbl_1_bss_7C584__fzgx_offset_1FC[i]), fzgx_pool_data_3E62C, 0xFA4);
            lbl_1_bss_7C584__fzgx_offset_1FC[i] = NULL;
        }
        if (lbl_1_bss_7C584__fzgx_offset_210[i] != NULL) {
            fn_1_46B4( (u32)(void *)((*((void * *)&lbl_801A6410))), (u32)(void *)(lbl_1_bss_7C584__fzgx_offset_210[i]), fzgx_pool_data_3E62C, 0xFA5);
            lbl_1_bss_7C584__fzgx_offset_210[i] = NULL;
        }
        if (lbl_1_bss_7C584__fzgx_offset_224[i] != NULL) {
            fn_1_46B4( (u32)(void *)((*((void * *)&lbl_801A6410))), (u32)(void *)(lbl_1_bss_7C584__fzgx_offset_224[i]), fzgx_pool_data_3E62C, 0xFA6);
            lbl_1_bss_7C584__fzgx_offset_224[i] = NULL;
        }
        if (lbl_1_bss_7C584__fzgx_offset_238[i] != NULL) {
            fn_1_46B4( (u32)(void *)((*((void * *)&lbl_801A6410))), (u32)(void *)(lbl_1_bss_7C584__fzgx_offset_238[i]), fzgx_pool_data_3E62C, 0xFA7);
            lbl_1_bss_7C584__fzgx_offset_238[i] = NULL;
        }
        if (lbl_1_bss_7C584__fzgx_offset_24C[i] != NULL) {
            fn_1_46B4( (u32)(void *)((*((void * *)&lbl_801A6410))), (u32)(void *)(lbl_1_bss_7C584__fzgx_offset_24C[i]), fzgx_pool_data_3E62C, 0xFA8);
            lbl_1_bss_7C584__fzgx_offset_24C[i] = NULL;
        }
        if (lbl_1_bss_7C584__fzgx_offset_260[i] != NULL) {
            fn_1_46B4( (u32)(void *)((*((void * *)&lbl_801A6410))), (u32)(void *)(lbl_1_bss_7C584__fzgx_offset_260[i]), fzgx_pool_data_3E62C, 0xFA9);
            lbl_1_bss_7C584__fzgx_offset_260[i] = NULL;
        }
        if (lbl_1_bss_7C584__fzgx_offset_274[i] != NULL) {
            fn_1_46B4( (u32)(void *)((*((void * *)&lbl_801A6410))), (u32)(void *)(lbl_1_bss_7C584__fzgx_offset_274[i]), fzgx_pool_data_3E62C, 0xFAA);
            lbl_1_bss_7C584__fzgx_offset_274[i] = NULL;
        }
        if (lbl_1_bss_7C584__fzgx_offset_288[i] != NULL) {
            fn_1_46B4( (u32)(void *)((*((void * *)&lbl_801A6410))), (u32)(void *)(lbl_1_bss_7C584__fzgx_offset_288[i]), fzgx_pool_data_3E62C, 0xFAB);
            lbl_1_bss_7C584__fzgx_offset_288[i] = NULL;
        }
        if (lbl_1_bss_7C584__fzgx_offset_29C[i] != NULL) {
            fn_1_46B4( (u32)(void *)((*((void * *)&lbl_801A6410))), (u32)(void *)(lbl_1_bss_7C584__fzgx_offset_29C[i]), fzgx_pool_data_3E62C, 0xFAC);
            lbl_1_bss_7C584__fzgx_offset_29C[i] = NULL;
        }
        sprintf(msg, fzgx_pool_data_3E6AC, i);
    }

    for (idx = 0; idx < lbl_1_bss_7C8CE__fzgx_offset_6; idx++) {
        lbl_1_bss_7C94C__fzgx_offset_58[idx] = lbl_1_bss_7C584__fzgx_offset_2B0[idx]->unk_18;
        lbl_1_bss_7C584__fzgx_offset_210[idx] = ((void *)fn_1_4630((*((void * *)&lbl_801A6410)), lbl_1_bss_7C94C__fzgx_offset_58[idx] * 4, fzgx_pool_data_3E62C, 0xFB8));
        lbl_1_bss_7C584__fzgx_offset_224[idx] = ((void *)fn_1_4630((*((void * *)&lbl_801A6410)), lbl_1_bss_7C94C__fzgx_offset_58[idx] * 4, fzgx_pool_data_3E62C, 0xFB9));
        lbl_1_bss_7C584__fzgx_offset_238[idx] = ((void *)fn_1_4630((*((void * *)&lbl_801A6410)), lbl_1_bss_7C94C__fzgx_offset_58[idx] * 4, fzgx_pool_data_3E62C, 0xFBA));
        lbl_1_bss_7C584__fzgx_offset_1FC[idx] = ((void *)fn_1_4630((*((void * *)&lbl_801A6410)), lbl_1_bss_7C94C__fzgx_offset_58[idx] * 4, fzgx_pool_data_3E62C, 0xFBB));
        lbl_1_bss_7C584__fzgx_offset_24C[idx] = ((void *)fn_1_4630((*((void * *)&lbl_801A6410)), lbl_1_bss_7C94C__fzgx_offset_58[idx], fzgx_pool_data_3E62C, 0xFBC));
        lbl_1_bss_7C584__fzgx_offset_260[idx] = ((void *)fn_1_4630((*((void * *)&lbl_801A6410)), lbl_1_bss_7C94C__fzgx_offset_58[idx] * 2, fzgx_pool_data_3E62C, 0xFBD));
        lbl_1_bss_7C584__fzgx_offset_274[idx] = ((void *)fn_1_4630((*((void * *)&lbl_801A6410)), lbl_1_bss_7C94C__fzgx_offset_58[idx], fzgx_pool_data_3E62C, 0xFBE));
        lbl_1_bss_7C584__fzgx_offset_288[idx] = ((void *)fn_1_4630((*((void * *)&lbl_801A6410)), lbl_1_bss_7C94C__fzgx_offset_58[idx], fzgx_pool_data_3E62C, 0xFBF));
        lbl_1_bss_7C584__fzgx_offset_29C[idx] = ((void *)fn_1_4630((*((void * *)&lbl_801A6410)), lbl_1_bss_7C94C__fzgx_offset_58[idx] * 2, fzgx_pool_data_3E62C, 0xFC0));
        sprintf(msg2, fzgx_pool_data_3E6AC, idx);
    }

    for (idx = 0; idx < lbl_1_bss_7C8CE__fzgx_offset_6; idx++) {
        buf = (GhostRec *)(lbl_1_bss_7C584__fzgx_offset_2B0[idx] + 1);
        t = 0.0f;
        for (i = 0; i < lbl_1_bss_7C94C__fzgx_offset_58[idx] - 1; i++) {
            lbl_1_bss_7C584__fzgx_offset_1FC[idx][i] = t;
            fn_1_EFA8C_store_record(idx, i, &buf[i], &x, &y, &z);
            t += buf[i + 1].unk_0;
        }

        last = lbl_1_bss_7C94C__fzgx_offset_58[idx] - 1;
        lbl_1_bss_7C584__fzgx_offset_1FC[idx][last] = t;
        fn_1_EFA8C_store_record(idx, last, &buf[last], &x, &y, &z);

        hdr = lbl_1_bss_7C584__fzgx_offset_2B0[idx];
        lbl_1_bss_7C94C__fzgx_offset_40[idx] = hdr->unk_25 * 1000 + hdr->unk_24 * 60000 + hdr->unk_26;
    }
    fzgx_obj_lbl_1_data_3E52C = 0x10;
}
/* fzgx:end fn_1_EFA8C */

/* fzgx:begin fn_1_F0164 */
// fn_1_F0164: empty in retail (single blr).
void fn_1_F0164(void) {
}
/* fzgx:end fn_1_F0164 */

/* fzgx:begin fn_1_F0168 noprologue */
#include "dolphin/types.h"
#include "rel/main_rel/ghost.h"

typedef struct {
    u16 r;        /* 0x0 */
    u16 g;        /* 0x2 */
    u16 b;        /* 0x4 */
    u16 pad;
    u32 flags;    /* 0x8 */
    u32 pad2;
} GhostDisplayState;

typedef struct {
    u16 index;    /* 0x0 */
    s16 id;       /* 0x2 */
    u32 kind;     /* 0x4 */
    u8 pad[0x18];
} GhostEntry;

extern void *lbl_801A6410;

extern void fn_1_80058(s8, GhostEntry *);
extern void *fn_1_7F518(s16, char *, s32);
extern s32 fn_1_465D0(char *, s32);
extern void fn_1_14F46C(GhostDisplayState *, void *);
extern void fn_1_46B4(void *, void *, const char *, int);
extern void *fn_1_4630(void *, u32, const char *, int);
extern void fn_1_F4F08(u32, void *, u32, void *);
extern void fn_1_F1300(u32, void *, u32, u32, u32);
extern int sprintf(char *, const char *, ...);
extern void fn_80006E10(const char *);


/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */
u32 fzgx_obj_lbl_1_bss_7B180[2];
u32 fzgx_obj_lbl_1_bss_7B188[2];
u32 lbl_1_bss_7B190[2];
u32 lbl_1_bss_7B198;
u32 lbl_1_bss_7B19C[2];
u32 fzgx_obj_lbl_1_bss_7B1A4[2];
u32 fzgx_obj_lbl_1_bss_7B1AC[1270];
u32 fzgx_obj_lbl_1_bss_7C584[127];
u32 lbl_1_bss_7C584__fzgx_offset_1FC;
u32 lbl_1_bss_7C584__fzgx_offset_200[4];
u32 lbl_1_bss_7C584__fzgx_offset_210;
u32 lbl_1_bss_7C584__fzgx_offset_214[4];
u32 lbl_1_bss_7C584__fzgx_offset_224;
u32 lbl_1_bss_7C584__fzgx_offset_228[4];
u32 lbl_1_bss_7C584__fzgx_offset_238;
u32 lbl_1_bss_7C584__fzgx_offset_23C[4];
u32 lbl_1_bss_7C584__fzgx_offset_24C;
u32 lbl_1_bss_7C584__fzgx_offset_250[4];
u32 lbl_1_bss_7C584__fzgx_offset_260;
u32 lbl_1_bss_7C584__fzgx_offset_264[4];
u32 lbl_1_bss_7C584__fzgx_offset_274;
u32 lbl_1_bss_7C584__fzgx_offset_278[19];
u32 lbl_1_bss_7C848[2];
u32 lbl_1_bss_7C850[3];
u32 fzgx_obj_lbl_1_bss_7C85C[4];
u32 lbl_1_bss_7C85C__fzgx_offset_10;
u32 lbl_1_bss_7C85C__fzgx_offset_14[4];
u32 lbl_1_bss_7C85C__fzgx_offset_24;
u32 lbl_1_bss_7C85C__fzgx_offset_28[4];
u32 lbl_1_bss_7C85C__fzgx_offset_38;
u32 lbl_1_bss_7C85C__fzgx_offset_3C[4];
u32 lbl_1_bss_7C85C__fzgx_offset_4C;
u32 lbl_1_bss_7C85C__fzgx_offset_50[8];
u8 lbl_1_bss_7C85C__fzgx_offset_70;
u8 lbl_1_bss_7C85C__fzgx_offset_71;
u8 lbl_1_bss_7C85C__fzgx_offset_72;
u8 lbl_1_bss_7C8CE__fzgx_offset_1;
u32 lbl_1_bss_7C8CE__fzgx_offset_2[17];
u32 lbl_1_bss_7C914[11];
u32 lbl_1_bss_7C914__fzgx_offset_2C;
u32 lbl_1_bss_7C914__fzgx_offset_30;
u32 lbl_1_bss_7C948;
u32 lbl_1_bss_7C94C;
u16 lbl_1_bss_7C94C__fzgx_offset_4;
u16 lbl_1_bss_7C94C__fzgx_offset_6;
u32 lbl_1_bss_7C94C__fzgx_offset_8[2];
u32 lbl_1_bss_7C94C__fzgx_offset_10;
u32 lbl_1_bss_7C94C__fzgx_offset_14[4];
u8 lbl_1_bss_7C94C__fzgx_offset_24;
u8 lbl_1_bss_7C94C__fzgx_offset_25;
u16 lbl_1_bss_7C94C__fzgx_offset_26;
u32 lbl_1_bss_7C94C__fzgx_offset_28[3];
u16 lbl_1_bss_7C94C__fzgx_offset_34;
u16 lbl_1_bss_7C94C__fzgx_offset_36;
u32 lbl_1_bss_7C94C__fzgx_offset_38[8];
u32 lbl_1_bss_7C94C__fzgx_offset_58;
u32 lbl_1_bss_7C94C__fzgx_offset_5C[4];
u8 lbl_1_bss_7C94C__fzgx_offset_6C;
u16 lbl_1_bss_7C94C__fzgx_offset_6E;
u32 lbl_1_bss_7C94C__fzgx_offset_70[39];

#pragma section code_type ".fzgxpool"
static void fzgx_bss_layout(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
    s = *(u8 *)&fzgx_obj_lbl_1_bss_7B180;
    s = *(u8 *)&fzgx_obj_lbl_1_bss_7B188;
    s = *(u8 *)&lbl_1_bss_7B190;
    s = *(u8 *)&lbl_1_bss_7B198;
    s = *(u8 *)&lbl_1_bss_7B19C;
    s = *(u8 *)&fzgx_obj_lbl_1_bss_7B1A4;
    s = *(u8 *)&fzgx_obj_lbl_1_bss_7B1AC;
    s = *(u8 *)&fzgx_obj_lbl_1_bss_7C584;
    s = *(u8 *)&lbl_1_bss_7C584__fzgx_offset_1FC;
    s = *(u8 *)&lbl_1_bss_7C584__fzgx_offset_200;
    s = *(u8 *)&lbl_1_bss_7C584__fzgx_offset_210;
    s = *(u8 *)&lbl_1_bss_7C584__fzgx_offset_214;
    s = *(u8 *)&lbl_1_bss_7C584__fzgx_offset_224;
    s = *(u8 *)&lbl_1_bss_7C584__fzgx_offset_228;
    s = *(u8 *)&lbl_1_bss_7C584__fzgx_offset_238;
    s = *(u8 *)&lbl_1_bss_7C584__fzgx_offset_23C;
    s = *(u8 *)&lbl_1_bss_7C584__fzgx_offset_24C;
    s = *(u8 *)&lbl_1_bss_7C584__fzgx_offset_250;
    s = *(u8 *)&lbl_1_bss_7C584__fzgx_offset_260;
    s = *(u8 *)&lbl_1_bss_7C584__fzgx_offset_264;
    s = *(u8 *)&lbl_1_bss_7C584__fzgx_offset_274;
    s = *(u8 *)&lbl_1_bss_7C584__fzgx_offset_278;
    s = *(u8 *)&lbl_1_bss_7C848;
    s = *(u8 *)&lbl_1_bss_7C850;
    s = *(u8 *)&fzgx_obj_lbl_1_bss_7C85C;
    s = *(u8 *)&lbl_1_bss_7C85C__fzgx_offset_10;
    s = *(u8 *)&lbl_1_bss_7C85C__fzgx_offset_14;
    s = *(u8 *)&lbl_1_bss_7C85C__fzgx_offset_24;
    s = *(u8 *)&lbl_1_bss_7C85C__fzgx_offset_28;
    s = *(u8 *)&lbl_1_bss_7C85C__fzgx_offset_38;
    s = *(u8 *)&lbl_1_bss_7C85C__fzgx_offset_3C;
    s = *(u8 *)&lbl_1_bss_7C85C__fzgx_offset_4C;
    s = *(u8 *)&lbl_1_bss_7C85C__fzgx_offset_50;
    s = lbl_1_bss_7C85C__fzgx_offset_70;
    s = lbl_1_bss_7C85C__fzgx_offset_71;
    s = lbl_1_bss_7C85C__fzgx_offset_72;
    s = lbl_1_bss_7C8CE__fzgx_offset_1;
    s = *(u8 *)&lbl_1_bss_7C8CE__fzgx_offset_2;
    s = *(u8 *)&lbl_1_bss_7C914;
    s = *(u8 *)&lbl_1_bss_7C914__fzgx_offset_2C;
    s = *(u8 *)&lbl_1_bss_7C914__fzgx_offset_30;
    s = *(u8 *)&lbl_1_bss_7C948;
    s = *(u8 *)&lbl_1_bss_7C94C;
    s = *(u8 *)&lbl_1_bss_7C94C__fzgx_offset_4;
    s = *(u8 *)&lbl_1_bss_7C94C__fzgx_offset_6;
    s = *(u8 *)&lbl_1_bss_7C94C__fzgx_offset_8;
    s = *(u8 *)&lbl_1_bss_7C94C__fzgx_offset_10;
    s = *(u8 *)&lbl_1_bss_7C94C__fzgx_offset_14;
    s = lbl_1_bss_7C94C__fzgx_offset_24;
    s = lbl_1_bss_7C94C__fzgx_offset_25;
    s = *(u8 *)&lbl_1_bss_7C94C__fzgx_offset_26;
    s = *(u8 *)&lbl_1_bss_7C94C__fzgx_offset_28;
    s = *(u8 *)&lbl_1_bss_7C94C__fzgx_offset_34;
    s = *(u8 *)&lbl_1_bss_7C94C__fzgx_offset_36;
    s = *(u8 *)&lbl_1_bss_7C94C__fzgx_offset_38;
    s = *(u8 *)&lbl_1_bss_7C94C__fzgx_offset_58;
    s = *(u8 *)&lbl_1_bss_7C94C__fzgx_offset_5C;
    s = lbl_1_bss_7C94C__fzgx_offset_6C;
    s = *(u8 *)&lbl_1_bss_7C94C__fzgx_offset_6E;
    s = *(u8 *)&lbl_1_bss_7C94C__fzgx_offset_70;
}
#pragma section code_type ".text"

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
static u32 fzgx_pool_data_lbl_1_data_3E358[117] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0x4F564552, 0x54414B45, 0x0, 0x4A554D50, 0x0, 0x454E454D, 0x59484954, 0x0,
    0x57414C4C, 0x48495400, 0x53494445, 0x42595349, 0x44450000, 0x53544152, 0x54000000, 0x474F414C,
    0x0, 0x4C415000, (u32)lbl_1_data_3E358__fzgx_offset_0, (u32)lbl_1_data_3E364__fzgx_offset_0, (u32)lbl_1_data_3E36C__fzgx_offset_0, (u32)lbl_1_data_3E378__fzgx_offset_0, (u32)lbl_1_data_3E380__fzgx_offset_0, (u32)lbl_1_data_3E38C__fzgx_offset_0,
    (u32)lbl_1_data_3E394__fzgx_offset_0, (u32)lbl_1_data_3E39C__fzgx_offset_0, 0x67686F73, 0x7430302E, 0x62696E00, 0x67686F73, 0x7430312E, 0x62696E00,
    0x67686F73, 0x7430322E, 0x62696E00, (u32)lbl_1_data_3E3C0__fzgx_offset_0, (u32)lbl_1_data_3E3CC__fzgx_offset_0, (u32)lbl_1_data_3E3D8__fzgx_offset_0, (u32)fn_1_ECDFC__fzgx_offset_0, (u32)fn_1_ECE04__fzgx_offset_0,
    (u32)fn_1_ECF88__fzgx_offset_0, (u32)fn_1_EE3F4__fzgx_offset_0, (u32)fn_1_EEB44__fzgx_offset_0, (u32)fn_1_EF5DC__fzgx_offset_0, (u32)fn_1_EF764__fzgx_offset_0, (u32)fn_1_EF85C__fzgx_offset_0, (u32)fn_1_EF920__fzgx_offset_0, (u32)fn_1_EF978__fzgx_offset_0,
    (u32)fn_1_EFA18__fzgx_offset_0, (u32)fn_1_EF0A4__fzgx_offset_0, (u32)fn_1_EF484__fzgx_offset_0, (u32)fn_1_EF4F4__fzgx_offset_0, (u32)fn_1_EFA88__fzgx_offset_0, (u32)fn_1_EFA4C__fzgx_offset_0, (u32)fn_1_F0164__fzgx_offset_0, (u32)fn_1_ECE00__fzgx_offset_0,
    (u32)fn_1_ECF68__fzgx_offset_0, (u32)fn_1_ED540__fzgx_offset_0, (u32)fn_1_EE530__fzgx_offset_0, (u32)fn_1_EF0A0__fzgx_offset_0, (u32)fn_1_EF5E0__fzgx_offset_0, (u32)fn_1_EF768__fzgx_offset_0, (u32)fn_1_EF860__fzgx_offset_0, (u32)fn_1_EF924__fzgx_offset_0,
    (u32)fn_1_EF97C__fzgx_offset_0, (u32)fn_1_EFA1C__fzgx_offset_0, (u32)fn_1_EF0A8__fzgx_offset_0, (u32)fn_1_EF488__fzgx_offset_0, (u32)fn_1_EF4F8__fzgx_offset_0, (u32)fn_1_EFA8C__fzgx_offset_0, (u32)ghost_reset__fzgx_offset_0, (u32)fn_1_F0168__fzgx_offset_0,
    0x4F726967, 0x696E616C, 0x204D6163, 0x68696E65, 0x0, 0x0, 0x8349838A, 0x83578369,
    0x838B837D, 0x83568393, 0x0, (u32)lbl_1_data_3E478__fzgx_offset_0, (u32)lbl_1_data_3E48C__fzgx_offset_0, (u32)lbl_1_data_3E48C__fzgx_offset_0, (u32)lbl_1_data_3E48C__fzgx_offset_0, (u32)lbl_1_data_3E48C__fzgx_offset_0,
    (u32)lbl_1_data_3E490__fzgx_offset_0, 0x53746166, 0x66204768, 0x6F737400, 0x8358835E, 0x83628374, 0x8353815B, 0x83588367,
    0x0, (u32)lbl_1_data_3E4BC__fzgx_offset_0, (u32)lbl_1_data_3E48C__fzgx_offset_0, (u32)lbl_1_data_3E48C__fzgx_offset_0, (u32)lbl_1_data_3E48C__fzgx_offset_0, (u32)lbl_1_data_3E48C__fzgx_offset_0, (u32)lbl_1_data_3E4C8__fzgx_offset_0, 0x53454C45,
    0x43542047, 0x484F5354, 0x0, 0x47484F53, 0x54205345, 0x4C454354, 0x0, (u32)lbl_1_data_3E4F4__fzgx_offset_0,
    (u32)lbl_1_data_3E48C__fzgx_offset_0, (u32)lbl_1_data_3E48C__fzgx_offset_0, (u32)lbl_1_data_3E48C__fzgx_offset_0, (u32)lbl_1_data_3E48C__fzgx_offset_0, (u32)lbl_1_data_3E504__fzgx_offset_0
};
static u32 fzgx_pool_data_lbl_1_data_3E52C[1] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0xFFFFFFFF
};
static u32 fzgx_pool_data_lbl_1_data_3E530[63] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0xFFFFFFFF, 0xFFFF0000, 0xFFFFFFFF, 0xC, 0x1D, 0xE, 0x17, 0x4,
    0x0, 0x16, 0x1D, 0xC, 0x17, 0x16, 0x0, 0x1D,
    0x1B, 0x4, 0xF, 0x4, 0x0, 0x1D, 0x11, 0x15,
    0xC, 0x14, 0x0, 0x27, 0x5, 0x1F, 0x4, 0x28,
    0x1F, 0x3B3C4, 0x382B3, 0x1382E7, 0x13B38B, 0x20F129, 0x0, 0x10714B,
    0x2192B1, 0x1230A9, 0x21A322, 0x11A225, 0x0, 0x22838D, 0x218381, 0x23B075,
    0x232128, 0x232328, 0x0, 0x23A28A, 0x209351, 0x206394, 0x23B04C, 0x20310C,
    0x0, 0x1062B2, 0x1260B2, 0x206345, 0x312110, 0x3322E4, 0x2E37D
};
static u32 fzgx_pool_data_lbl_1_data_3E62C[32] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0x67686F73, 0x742E6300, 0x47686F73, 0x7443616C, 0x63000000, 0x47686F73, 0x74446973, 0x70000000,
    0x73746F72, 0x795F6768, 0x6F73742F, 0x25730000, 0x53746F72, 0x7947686F, 0x7374203A, 0x20257320,
    0x2025640A, 0x0, 0x2E2F7374, 0x6166665F, 0x67686F73, 0x742F6768, 0x6F737425, 0x642E6461,
    0x74000000, 0x70636172, 0x6F626A5B, 0x25645D0A, 0x0, 0x6361726F, 0x626A5B25, 0x645D0A00
};
static u32 fzgx_pool_data_lbl_1_data_3E6AC[4] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0x73617665, 0x5F3F3F3F, 0x5B25645D, 0xA000000
};
static u32 fzgx_pool_data_lbl_1_data_3E358_364[4] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0x76656869, 0x636C655F, 0x70617274, 0x732F0000
};
static u32 fzgx_pool_data_lbl_1_data_3E358_374[1] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0x2E2E0000
};
static u32 fzgx_pool_data_lbl_1_data_3E358_378[5] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0x76656869, 0x636C652F, 0x25735F65, 0x2E617263, 0x2E6C7A00
};
static u32 fzgx_pool_data_lbl_1_data_3E358_38C[8] = {  /* fzgx-allow: A1 retail data bytes and bindings */
    0x76656869, 0x636C652F, 0x25735F70, 0x2E617263, 0x2E6C7A00, 0x76656869, 0x636C652F, 0x0
};
#pragma section code_type ".fzgxpool"
static void fzgx_data_layout_lbl_1_data_3E358(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: keeps the retail .data objects in retail order */
    s = *(u8 *)fzgx_pool_data_lbl_1_data_3E358;
    s = *(u8 *)fzgx_pool_data_lbl_1_data_3E52C;
    s = *(u8 *)fzgx_pool_data_lbl_1_data_3E530;
    s = *(u8 *)fzgx_pool_data_lbl_1_data_3E62C;
    s = *(u8 *)fzgx_pool_data_lbl_1_data_3E6AC;
    s = *(u8 *)fzgx_pool_data_lbl_1_data_3E358_364;
    s = *(u8 *)fzgx_pool_data_lbl_1_data_3E358_374;
    s = *(u8 *)fzgx_pool_data_lbl_1_data_3E358_378;
    s = *(u8 *)fzgx_pool_data_lbl_1_data_3E358_38C;
}
#pragma section code_type ".text"

void fn_1_F0168(void)
{
    
    
    s32 *loaded = (s32 *)&lbl_1_bss_7C94C__fzgx_offset_10;
    s16 *ids = (s16 *)&lbl_1_bss_7C94C__fzgx_offset_4;
    u32 *sizeA = &lbl_1_bss_7C584__fzgx_offset_210;
    u32 *sizeB;
    GhostEntry *entry = (GhostEntry *)&lbl_1_bss_7C94C__fzgx_offset_6C;
    u8 (*colors)[3] = (u8 (*)[3])&lbl_1_bss_7C94C__fzgx_offset_24;
    void **outA = (void **)&lbl_1_bss_7C85C__fzgx_offset_10;
    u32 *frames = &lbl_1_bss_7C94C__fzgx_offset_58;
    void **bufA = (void **)&lbl_1_bss_7C584__fzgx_offset_1FC;
    void **outB = (void **)&lbl_1_bss_7C85C__fzgx_offset_24;
    void **outC;
    u32 *sizeC;
    void **outD;
    u32 *sizeF;
    u32 *sizeE;
    u32 *sizeD;
    u16 *flags;
    u32 i;
    u8 count;
    GhostDisplayState state;
    char name[0x20];
    char text[0x30];
    u8 buf[0xa20] __attribute__((aligned(32)));

    sizeB = &lbl_1_bss_7C584__fzgx_offset_224;
    outC = (void **)&lbl_1_bss_7C85C__fzgx_offset_38;
    sizeC = &lbl_1_bss_7C584__fzgx_offset_238;
    outD = (void **)&lbl_1_bss_7C85C__fzgx_offset_4C;
    sizeF = &lbl_1_bss_7C584__fzgx_offset_274;
    sizeE = &lbl_1_bss_7C584__fzgx_offset_260;
    sizeD = &lbl_1_bss_7C584__fzgx_offset_24C;
    flags = &lbl_1_bss_7C94C__fzgx_offset_34;

    for (i = 0; i < lbl_1_bss_7C85C__fzgx_offset_72; i++) {
        if (*loaded == 0) {
            fn_1_80058((s8)*ids, entry);
            count = lbl_1_bss_7C85C__fzgx_offset_72;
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
                sprintf(text, ((char *)fzgx_pool_data_lbl_1_data_3E358_378), name);
            } else {
                sprintf(text, ((char *)fzgx_pool_data_lbl_1_data_3E358_38C), name);
            }
            fn_1_465D0(text, 1);
            entry++;
        } else {
            if (lbl_1_bss_7C85C__fzgx_offset_72 <= 1) {
                state.flags = 1;
            } else if (lbl_1_bss_7C85C__fzgx_offset_72 <= 3) {
                state.flags = 2;
            } else {
                state.flags = 4;
            }
            state.r = (*colors)[0];
            state.g = (*colors)[1];
            state.b = (*colors)[2];
            fn_80006E10(((char *)fzgx_pool_data_lbl_1_data_3E358_364));
            fn_1_14F46C(&state, buf);
            fn_80006E10(((char *)fzgx_pool_data_lbl_1_data_3E358_374));
        }

        if (*outA != NULL) {
            fn_1_46B4(lbl_801A6410, *outA, ((char *)fzgx_pool_data_lbl_1_data_3E62C), 0x1039);
        }
        *outA = fn_1_4630(lbl_801A6410, *frames << 2, ((char *)fzgx_pool_data_lbl_1_data_3E62C), 0x103a);
        fn_1_F4F08(*frames, *bufA, *sizeA, *outA);

        if (*outB != NULL) {
            fn_1_46B4(lbl_801A6410, *outB, ((char *)fzgx_pool_data_lbl_1_data_3E62C), 0x103d);
        }
        *outB = fn_1_4630(lbl_801A6410, *frames << 2, ((char *)fzgx_pool_data_lbl_1_data_3E62C), 0x103e);
        fn_1_F4F08(*frames, *bufA, *sizeB, *outB);

        if (*outC != NULL) {
            fn_1_46B4(lbl_801A6410, *outC, ((char *)fzgx_pool_data_lbl_1_data_3E62C), 0x1041);
        }
        *outC = fn_1_4630(lbl_801A6410, *frames << 2, ((char *)fzgx_pool_data_lbl_1_data_3E62C), 0x1042);
        fn_1_F4F08(*frames, *bufA, *sizeC, *outC);

        if (*outD != NULL) {
            fn_1_46B4(lbl_801A6410, *outD, ((char *)fzgx_pool_data_lbl_1_data_3E62C), 0x1047);
        }
        *outD = fn_1_4630(lbl_801A6410, *frames << 4, ((char *)fzgx_pool_data_lbl_1_data_3E62C), 0x1048);
        fn_1_F1300(*frames, *outD, *sizeD, *sizeE, *sizeF);

        *flags = 0;
        loaded++;
        ids++;
        sizeA++;
        colors++;
        outA++;
        frames++;
        bufA++;
        outB++;
        sizeB++;
        outC++;
        sizeC++;
        outD++;
        sizeF++;
        sizeE++;
        sizeD++;
        flags++;
    }
    lbl_1_bss_7C914__fzgx_offset_2C = 0;
    *(s32 *)(((char *)fzgx_pool_data_lbl_1_data_3E52C)) = -1;
}
/* fzgx:end fn_1_F0168 */

/* fzgx:begin fn_1_F0508 */




/* the retail TU's .bss objects this function uses, at their retail offsets, so MWCC addresses them off one
 * section base; the fzgx_pool_gap_ objects span the retail objects in between, which this function does not touch */
u32 fzgx_obj_lbl_1_bss_7B180[2];
u8 fzgx_pool_gap_7B188[0x13FC];
u32 fzgx_obj_lbl_1_bss_7C584[127];
f32 *lbl_1_bss_7C584__fzgx_offset_1FC[5];
f32 *lbl_1_bss_7C584__fzgx_offset_210[5];
f32 *lbl_1_bss_7C584__fzgx_offset_224[5];
f32 *lbl_1_bss_7C584__fzgx_offset_238[5];
u8 *lbl_1_bss_7C584__fzgx_offset_24C[5];
s16 *lbl_1_bss_7C584__fzgx_offset_260[5];
u8 *lbl_1_bss_7C584__fzgx_offset_274[5];
u8 *lbl_1_bss_7C584__fzgx_offset_288[5];
u16 *lbl_1_bss_7C584__fzgx_offset_29C[5];
GhostHeader *lbl_1_bss_7C584__fzgx_offset_2B0[5];
u32 fzgx_pool_gap_7C848[0x21];
u8 fzgx_pool_gap_7C8CC;
u8 fzgx_pool_gap_7C8CD;
u8 fzgx_obj_lbl_1_bss_7C8CE;
u8 fzgx_pool_gap_7C8CF;
u8 *lbl_1_bss_7C8CE__fzgx_offset_2;
u32 fzgx_pool_gap_7C8D4[0x1E];
u32 fzgx_obj_lbl_1_bss_7C94C;
u16 lbl_1_bss_7C94C__fzgx_offset_4[5];
u16 fzgx_pool_gap_7C95A;
u32 fzgx_pool_gap_7C95C[0xC];
u32 lbl_1_bss_7C94C__fzgx_offset_40[5];
u32 fzgx_pool_gap_7C9A0;
u32 lbl_1_bss_7C94C__fzgx_offset_58[5];

#pragma section code_type ".fzgxpool"
static void fn_1_F0508_fzgx_bss_layout(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
    s = *(u8 *)&fzgx_obj_lbl_1_bss_7B180;
    s = *(u8 *)&fzgx_pool_gap_7B188;
    s = *(u8 *)&fzgx_obj_lbl_1_bss_7C584;
    s = *(u8 *)&lbl_1_bss_7C584__fzgx_offset_1FC;
    s = *(u8 *)&lbl_1_bss_7C584__fzgx_offset_210;
    s = *(u8 *)&lbl_1_bss_7C584__fzgx_offset_224;
    s = *(u8 *)&lbl_1_bss_7C584__fzgx_offset_238;
    s = *(u8 *)&lbl_1_bss_7C584__fzgx_offset_24C;
    s = *(u8 *)&lbl_1_bss_7C584__fzgx_offset_260;
    s = *(u8 *)&lbl_1_bss_7C584__fzgx_offset_274;
    s = *(u8 *)&lbl_1_bss_7C584__fzgx_offset_288;
    s = *(u8 *)&lbl_1_bss_7C584__fzgx_offset_29C;
    s = *(u8 *)&lbl_1_bss_7C584__fzgx_offset_2B0;
    s = *(u8 *)&fzgx_pool_gap_7C848;
    s = *(u8 *)&fzgx_pool_gap_7C8CC;
    s = *(u8 *)&fzgx_pool_gap_7C8CD;
    s = fzgx_obj_lbl_1_bss_7C8CE;
    s = *(u8 *)&fzgx_pool_gap_7C8CF;
    s = *(u8 *)&lbl_1_bss_7C8CE__fzgx_offset_2;
    s = *(u8 *)&fzgx_pool_gap_7C8D4;
    s = *(u8 *)&fzgx_obj_lbl_1_bss_7C94C;
    s = *(u8 *)&lbl_1_bss_7C94C__fzgx_offset_4;
    s = *(u8 *)&fzgx_pool_gap_7C95A;
    s = *(u8 *)&fzgx_pool_gap_7C95C;
    s = *(u8 *)&lbl_1_bss_7C94C__fzgx_offset_40;
    s = *(u8 *)&fzgx_pool_gap_7C9A0;
    s = *(u8 *)&lbl_1_bss_7C94C__fzgx_offset_58;
}
#pragma section code_type ".text"

static inline void fn_1_F0508_store_record(u32 idx, u32 i, GhostRec *rec) {
    u32 z;
    u32 y;
    u32 x;

    fn_1_F18C0(rec->unk_8, &x, &y, &z);
    lbl_1_bss_7C584__fzgx_offset_210[idx][i] = fn_1_F1650(&x);
    lbl_1_bss_7C584__fzgx_offset_224[idx][i] = fn_1_F1650(&y);
    lbl_1_bss_7C584__fzgx_offset_238[idx][i] = fn_1_F1650(&z);
    lbl_1_bss_7C584__fzgx_offset_24C[idx][i] = rec->unk_2;
    lbl_1_bss_7C584__fzgx_offset_260[idx][i] = rec->unk_4;
    lbl_1_bss_7C584__fzgx_offset_274[idx][i] = rec->unk_3;
    lbl_1_bss_7C584__fzgx_offset_288[idx][i] = rec->unk_1;
    lbl_1_bss_7C584__fzgx_offset_29C[idx][i] = rec->unk_6;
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

    idx = (lbl_1_bss_960 == 9) ? 0 : fzgx_obj_lbl_1_bss_7C8CE - 1;
    src = lbl_1_bss_7C8CE__fzgx_offset_2;
    fn_80008BA8(lbl_1_bss_7C584__fzgx_offset_2B0[idx], src, 0x28);
    buf = ((void *)fn_1_4630((*((void * *)&lbl_801A6410)), 0x3E80, (((char *)&lbl_1_data_3E62C)), 0x106E));
    fn_80008BA8(buf, src + 0x28, 0x3E80);
    lbl_1_bss_7C94C__fzgx_offset_4[idx] = lbl_1_bss_7C584__fzgx_offset_2B0[idx]->unk_0;

    if (lbl_1_bss_7C584__fzgx_offset_1FC[idx] != NULL) {
        fn_1_46B4( (u32)(void *)((*((void * *)&lbl_801A6410))), (u32)(void *)(lbl_1_bss_7C584__fzgx_offset_1FC[idx]), (((char *)&lbl_1_data_3E62C)), 0x1078);
        lbl_1_bss_7C584__fzgx_offset_1FC[idx] = NULL;
    }
    if (lbl_1_bss_7C584__fzgx_offset_210[idx] != NULL) {
        fn_1_46B4( (u32)(void *)((*((void * *)&lbl_801A6410))), (u32)(void *)(lbl_1_bss_7C584__fzgx_offset_210[idx]), (((char *)&lbl_1_data_3E62C)), 0x1079);
        lbl_1_bss_7C584__fzgx_offset_210[idx] = NULL;
    }
    if (lbl_1_bss_7C584__fzgx_offset_224[idx] != NULL) {
        fn_1_46B4( (u32)(void *)((*((void * *)&lbl_801A6410))), (u32)(void *)(lbl_1_bss_7C584__fzgx_offset_224[idx]), (((char *)&lbl_1_data_3E62C)), 0x107A);
        lbl_1_bss_7C584__fzgx_offset_224[idx] = NULL;
    }
    if (lbl_1_bss_7C584__fzgx_offset_238[idx] != NULL) {
        fn_1_46B4( (u32)(void *)((*((void * *)&lbl_801A6410))), (u32)(void *)(lbl_1_bss_7C584__fzgx_offset_238[idx]), (((char *)&lbl_1_data_3E62C)), 0x107B);
        lbl_1_bss_7C584__fzgx_offset_238[idx] = NULL;
    }
    if (lbl_1_bss_7C584__fzgx_offset_24C[idx] != NULL) {
        fn_1_46B4( (u32)(void *)((*((void * *)&lbl_801A6410))), (u32)(void *)(lbl_1_bss_7C584__fzgx_offset_24C[idx]), (((char *)&lbl_1_data_3E62C)), 0x107C);
        lbl_1_bss_7C584__fzgx_offset_24C[idx] = NULL;
    }
    if (lbl_1_bss_7C584__fzgx_offset_260[idx] != NULL) {
        fn_1_46B4( (u32)(void *)((*((void * *)&lbl_801A6410))), (u32)(void *)(lbl_1_bss_7C584__fzgx_offset_260[idx]), (((char *)&lbl_1_data_3E62C)), 0x107D);
        lbl_1_bss_7C584__fzgx_offset_260[idx] = NULL;
    }
    if (lbl_1_bss_7C584__fzgx_offset_274[idx] != NULL) {
        fn_1_46B4( (u32)(void *)((*((void * *)&lbl_801A6410))), (u32)(void *)(lbl_1_bss_7C584__fzgx_offset_274[idx]), (((char *)&lbl_1_data_3E62C)), 0x107E);
        lbl_1_bss_7C584__fzgx_offset_274[idx] = NULL;
    }
    if (lbl_1_bss_7C584__fzgx_offset_288[idx] != NULL) {
        fn_1_46B4( (u32)(void *)((*((void * *)&lbl_801A6410))), (u32)(void *)(lbl_1_bss_7C584__fzgx_offset_288[idx]), (((char *)&lbl_1_data_3E62C)), 0x107F);
        lbl_1_bss_7C584__fzgx_offset_288[idx] = NULL;
    }
    if (lbl_1_bss_7C584__fzgx_offset_29C[idx] != NULL) {
        fn_1_46B4( (u32)(void *)((*((void * *)&lbl_801A6410))), (u32)(void *)(lbl_1_bss_7C584__fzgx_offset_29C[idx]), (((char *)&lbl_1_data_3E62C)), 0x1080);
        lbl_1_bss_7C584__fzgx_offset_29C[idx] = NULL;
    }

    sprintf(msg, (((char *)&lbl_1_data_3E6AC)), idx);
    lbl_1_bss_7C94C__fzgx_offset_58[idx] = lbl_1_bss_7C584__fzgx_offset_2B0[idx]->unk_18;
    lbl_1_bss_7C584__fzgx_offset_210[idx] = ((void *)fn_1_4630((*((void * *)&lbl_801A6410)), lbl_1_bss_7C94C__fzgx_offset_58[idx] * 4, (((char *)&lbl_1_data_3E62C)), 0x108A));
    lbl_1_bss_7C584__fzgx_offset_224[idx] = ((void *)fn_1_4630((*((void * *)&lbl_801A6410)), lbl_1_bss_7C94C__fzgx_offset_58[idx] * 4, (((char *)&lbl_1_data_3E62C)), 0x108B));
    lbl_1_bss_7C584__fzgx_offset_238[idx] = ((void *)fn_1_4630((*((void * *)&lbl_801A6410)), lbl_1_bss_7C94C__fzgx_offset_58[idx] * 4, (((char *)&lbl_1_data_3E62C)), 0x108C));
    lbl_1_bss_7C584__fzgx_offset_1FC[idx] = ((void *)fn_1_4630((*((void * *)&lbl_801A6410)), lbl_1_bss_7C94C__fzgx_offset_58[idx] * 4, (((char *)&lbl_1_data_3E62C)), 0x108D));
    lbl_1_bss_7C584__fzgx_offset_24C[idx] = ((void *)fn_1_4630((*((void * *)&lbl_801A6410)), lbl_1_bss_7C94C__fzgx_offset_58[idx], (((char *)&lbl_1_data_3E62C)), 0x108E));
    lbl_1_bss_7C584__fzgx_offset_260[idx] = ((void *)fn_1_4630((*((void * *)&lbl_801A6410)), lbl_1_bss_7C94C__fzgx_offset_58[idx] * 2, (((char *)&lbl_1_data_3E62C)), 0x108F));
    lbl_1_bss_7C584__fzgx_offset_274[idx] = ((void *)fn_1_4630((*((void * *)&lbl_801A6410)), lbl_1_bss_7C94C__fzgx_offset_58[idx], (((char *)&lbl_1_data_3E62C)), 0x1090));
    lbl_1_bss_7C584__fzgx_offset_288[idx] = ((void *)fn_1_4630((*((void * *)&lbl_801A6410)), lbl_1_bss_7C94C__fzgx_offset_58[idx], (((char *)&lbl_1_data_3E62C)), 0x1091));
    lbl_1_bss_7C584__fzgx_offset_29C[idx] = ((void *)fn_1_4630((*((void * *)&lbl_801A6410)), lbl_1_bss_7C94C__fzgx_offset_58[idx] * 2, (((char *)&lbl_1_data_3E62C)), 0x1092));
    sprintf(msg2, (((char *)&lbl_1_data_3E6AC)), idx);

    t = 0.0f;
    for (i = 0; i < lbl_1_bss_7C94C__fzgx_offset_58[idx] - 1; i++) {
        lbl_1_bss_7C584__fzgx_offset_1FC[idx][i] = t;
        fn_1_F0508_store_record(idx, i, &buf[i]);
        t += buf[i + 1].unk_0;
    }

    last = lbl_1_bss_7C94C__fzgx_offset_58[idx] - 1;
    lbl_1_bss_7C584__fzgx_offset_1FC[idx][last] = t;
    fn_1_F0508_store_record(idx, last, &buf[last]);

    hdr = lbl_1_bss_7C584__fzgx_offset_2B0[idx];
    lbl_1_bss_7C94C__fzgx_offset_40[idx] = hdr->unk_25 * 1000 + hdr->unk_24 * 60000 + hdr->unk_26;
    fn_1_46B4( (u32)(void *)((*((void * *)&lbl_801A6410))), (u32)(void *)(buf), (((char *)&lbl_1_data_3E62C)), 0x10D7);
    fn_1_46B4( (u32)(void *)((*((void * *)&lbl_801A6410))), (u32)(void *)(lbl_1_bss_7C8CE__fzgx_offset_2), (((char *)&lbl_1_data_3E62C)), 0x10D8);
}
/* fzgx:end fn_1_F0508 */

/* fzgx:begin fn_1_F0B5C noprologue */
#include "types.h"

typedef struct { f32 x, y, z; } V3;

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

extern const f64 lbl_1_rodata_6B68;
extern V3 lbl_1_rodata_6D28;
extern f32 fn_1_F4E3C(s32, f32 *, f32 *, f32 *, f32);

/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */
u32 fzgx_obj_lbl_1_bss_7B180[2];
u32 fzgx_obj_lbl_1_bss_7B188[2];
u32 lbl_1_bss_7B190[2];
u32 lbl_1_bss_7B198;
u32 lbl_1_bss_7B19C[2];
u32 fzgx_obj_lbl_1_bss_7B1A4[2];
u32 fzgx_obj_lbl_1_bss_7B1AC[1270];
u32 fzgx_obj_lbl_1_bss_7C584[127];
f32 *lbl_1_bss_7C584__fzgx_offset_1FC[5];
f32 *lbl_1_bss_7C584__fzgx_offset_210[5];
f32 *lbl_1_bss_7C584__fzgx_offset_224[5];
f32 *lbl_1_bss_7C584__fzgx_offset_238[5];
u32 lbl_1_bss_7C584__fzgx_offset_24C[30];
u32 lbl_1_bss_7C848[2];
u32 lbl_1_bss_7C850[3];
u32 fzgx_obj_lbl_1_bss_7C85C[4];
f32 *lbl_1_bss_7C85C__fzgx_offset_10[5];
f32 *lbl_1_bss_7C85C__fzgx_offset_24[5];
f32 *lbl_1_bss_7C85C__fzgx_offset_38[5];
u32 lbl_1_bss_7C85C__fzgx_offset_4C[9];
u8 lbl_1_bss_7C85C__fzgx_offset_70;
u8 lbl_1_bss_7C85C__fzgx_offset_71;
u16 lbl_1_bss_7C85C__fzgx_offset_72;
u32 lbl_1_bss_7C8CE__fzgx_offset_2[2];
u8 lbl_1_bss_7C8CE__fzgx_offset_A;
u8 lbl_1_bss_7C8CE__fzgx_offset_B;
u16 lbl_1_bss_7C8CE__fzgx_offset_C;
u32 lbl_1_bss_7C8CE__fzgx_offset_E[14];
u32 lbl_1_bss_7C914[13];
u32 lbl_1_bss_7C948;
u32 lbl_1_bss_7C94C[13];
u16 lbl_1_bss_7C94C__fzgx_offset_34[18];
s32 lbl_1_bss_7C94C__fzgx_offset_58[5];
u32 lbl_1_bss_7C94C__fzgx_offset_6C[40];

#pragma section code_type ".fzgxpool"
static void fzgx_bss_layout(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
    s = *(u8 *)&fzgx_obj_lbl_1_bss_7B180;
    s = *(u8 *)&fzgx_obj_lbl_1_bss_7B188;
    s = *(u8 *)&lbl_1_bss_7B190;
    s = *(u8 *)&lbl_1_bss_7B198;
    s = *(u8 *)&lbl_1_bss_7B19C;
    s = *(u8 *)&fzgx_obj_lbl_1_bss_7B1A4;
    s = *(u8 *)&fzgx_obj_lbl_1_bss_7B1AC;
    s = *(u8 *)&fzgx_obj_lbl_1_bss_7C584;
    s = *(u8 *)&lbl_1_bss_7C584__fzgx_offset_1FC;
    s = *(u8 *)&lbl_1_bss_7C584__fzgx_offset_210;
    s = *(u8 *)&lbl_1_bss_7C584__fzgx_offset_224;
    s = *(u8 *)&lbl_1_bss_7C584__fzgx_offset_238;
    s = *(u8 *)&lbl_1_bss_7C584__fzgx_offset_24C;
    s = *(u8 *)&lbl_1_bss_7C848;
    s = *(u8 *)&lbl_1_bss_7C850;
    s = *(u8 *)&fzgx_obj_lbl_1_bss_7C85C;
    s = *(u8 *)&lbl_1_bss_7C85C__fzgx_offset_10;
    s = *(u8 *)&lbl_1_bss_7C85C__fzgx_offset_24;
    s = *(u8 *)&lbl_1_bss_7C85C__fzgx_offset_38;
    s = *(u8 *)&lbl_1_bss_7C85C__fzgx_offset_4C;
    s = lbl_1_bss_7C85C__fzgx_offset_70;
    s = lbl_1_bss_7C85C__fzgx_offset_71;
    s = *(u8 *)&lbl_1_bss_7C85C__fzgx_offset_72;
    s = *(u8 *)&lbl_1_bss_7C8CE__fzgx_offset_2;
    s = lbl_1_bss_7C8CE__fzgx_offset_A;
    s = lbl_1_bss_7C8CE__fzgx_offset_B;
    s = *(u8 *)&lbl_1_bss_7C8CE__fzgx_offset_C;
    s = *(u8 *)&lbl_1_bss_7C8CE__fzgx_offset_E;
    s = *(u8 *)&lbl_1_bss_7C914;
    s = *(u8 *)&lbl_1_bss_7C948;
    s = *(u8 *)&lbl_1_bss_7C94C;
    s = *(u8 *)&lbl_1_bss_7C94C__fzgx_offset_34;
    s = *(u8 *)&lbl_1_bss_7C94C__fzgx_offset_58;
    s = *(u8 *)&lbl_1_bss_7C94C__fzgx_offset_6C;
}
#pragma section code_type ".text"

#pragma opt_propagation off
s32 fn_1_F0B5C(s32 i, V3 *out) {
    u16 *frames;
    s32 *counts;
    V3 def = lbl_1_rodata_6D28;
    frames = lbl_1_bss_7C94C__fzgx_offset_34;
    out->x = fn_1_F4E3C((counts = lbl_1_bss_7C94C__fzgx_offset_58)[i], lbl_1_bss_7C584__fzgx_offset_1FC[i], lbl_1_bss_7C584__fzgx_offset_210[i], lbl_1_bss_7C85C__fzgx_offset_10[i], frames[i]);
    out->y = fn_1_F4E3C(counts[i], lbl_1_bss_7C584__fzgx_offset_1FC[i], lbl_1_bss_7C584__fzgx_offset_224[i], lbl_1_bss_7C85C__fzgx_offset_24[i], frames[i]);
    out->z = fn_1_F4E3C(counts[i], lbl_1_bss_7C584__fzgx_offset_1FC[i], lbl_1_bss_7C584__fzgx_offset_238[i], lbl_1_bss_7C85C__fzgx_offset_38[i], frames[i]);
    if (frames[i] >= lbl_1_bss_7C584__fzgx_offset_1FC[i][counts[i] - 1]) {
        *out = def;
        return 0;
    }
    (*(V3 (*)[14])&lbl_1_bss_7C8CE__fzgx_offset_A)[i] = *out;
    return 1;
}
/* fzgx:end fn_1_F0B5C */

/* fzgx:begin fn_1_F0D10 */


/* the retail TU's .bss objects this function uses, at their retail offsets, so MWCC addresses them off one
 * section base; the fzgx_pool_gap_ objects span the retail objects in between, which this function does not touch */
u32 fzgx_obj_lbl_1_bss_7B180[2];
u8 fzgx_pool_gap_7B188[0x13FC];
u32 fzgx_obj_lbl_1_bss_7C584[127];
f32 *lbl_1_bss_7C584__fzgx_offset_1FC[5];
u8 fzgx_pool_gap_7C794[0xC8];
u32 fzgx_obj_lbl_1_bss_7C85C[19];
void *lbl_1_bss_7C85C__fzgx_offset_4C[5];
u8 fzgx_pool_gap_7C8BC[0x90];
u32 fzgx_obj_lbl_1_bss_7C94C[13];
u16 lbl_1_bss_7C94C__fzgx_offset_34[18];
s32 lbl_1_bss_7C94C__fzgx_offset_58[5];

#pragma section code_type ".fzgxpool"
static void fn_1_F0D10_fzgx_bss_layout(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
    s = *(u8 *)&fzgx_obj_lbl_1_bss_7B180;
    s = *(u8 *)&fzgx_pool_gap_7B188;
    s = *(u8 *)&fzgx_obj_lbl_1_bss_7C584;
    s = *(u8 *)&lbl_1_bss_7C584__fzgx_offset_1FC;
    s = *(u8 *)&fzgx_pool_gap_7C794;
    s = *(u8 *)&fzgx_obj_lbl_1_bss_7C85C;
    s = *(u8 *)&lbl_1_bss_7C85C__fzgx_offset_4C;
    s = *(u8 *)&fzgx_pool_gap_7C8BC;
    s = *(u8 *)&fzgx_obj_lbl_1_bss_7C94C;
    s = *(u8 *)&lbl_1_bss_7C94C__fzgx_offset_34;
    s = *(u8 *)&lbl_1_bss_7C94C__fzgx_offset_58;
}
#pragma section code_type ".text"

s32 fn_1_F0D10(s32 i, void *mtx) {
    Quat q;

    fn_1_F5458( (GhostQuat *)(Quat *)(&q), lbl_1_bss_7C94C__fzgx_offset_58[i], (u32)(f32 *)(lbl_1_bss_7C584__fzgx_offset_1FC[i]), (u32)(void *)(lbl_1_bss_7C85C__fzgx_offset_4C[i]), lbl_1_bss_7C94C__fzgx_offset_34[i]);
    if (lbl_1_bss_7C94C__fzgx_offset_34[i] >=
        lbl_1_bss_7C584__fzgx_offset_1FC[i][lbl_1_bss_7C94C__fzgx_offset_58[i] - 1]) {
        fn_80008BEC(mtx, 0, 0x30);
        return 0;
    }
    mathutil_mtxA_from_quat(&q);
    lbl_8006DB74(mtx);
    return 1;
}
/* fzgx:end fn_1_F0D10 */

/* fzgx:begin fn_1_F0E00 noprologue */
#include "dolphin/types.h"

extern u8 fn_1_3F114(void);
extern const f64 lbl_1_rodata_6B68;
extern const f32 lbl_1_rodata_6BD0;
extern const f64 lbl_1_rodata_6C88;
extern const f32 lbl_1_rodata_6CB8;
extern const f32 lbl_1_rodata_6B60;
extern const f32 lbl_1_rodata_6D34;
extern const f32 lbl_1_rodata_6D10;

typedef struct {
    u8 b0;
    s8 b1;
    u8 pad2[4];
    u16 h6;
    u8 pad8[8];
} GhostKey;

/* File-scope objects in retail order. */
u8 lbl_1_bss_7B180[0x8];
u8 fzgx_pool_lbl_1_bss_7B188[0x24];
u8 lbl_1_bss_7B1AC[0x13D8];
void *lbl_1_bss_7C584[127];
f32 *lbl_1_bss_7C584__fzgx_offset_1FC[5];
u8 lbl_1_bss_7C584__fzgx_offset_210[0x78];
s8 *lbl_1_bss_7C584__fzgx_offset_288[5];
u16 *lbl_1_bss_7C584__fzgx_offset_29C[5];
u8 fzgx_pool_lbl_1_bss_7C584__fzgx_offset_2B0[0x30];
GhostKey *lbl_1_bss_7C85C__fzgx_offset_8;
u8 fzgx_pool_lbl_1_bss_7C85C__fzgx_offset_C[0x118];
u16 lbl_1_bss_7C94C__fzgx_offset_34[16];
u32 lbl_1_bss_7C94C__fzgx_offset_54;
u32 lbl_1_bss_7C94C__fzgx_offset_58[5];
u8 fzgx_pool_lbl_1_bss_7C94C__fzgx_offset_6C[0x2060];
u32 lbl_1_bss_7EA00__fzgx_offset_18;
f32 lbl_1_bss_7EA00__fzgx_offset_1C;
f32 lbl_1_bss_7EA00__fzgx_offset_20;
s8 lbl_1_bss_7EA00__fzgx_offset_24;

#pragma section code_type ".fzgxpool"
static void fzgx_bss_layout(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
    s = *(u8 *)&lbl_1_bss_7B180;
    s = *(u8 *)&fzgx_pool_lbl_1_bss_7B188;
    s = *(u8 *)&lbl_1_bss_7B1AC;
    s = *(u8 *)&lbl_1_bss_7C584;
    s = *(u8 *)&lbl_1_bss_7C584__fzgx_offset_1FC;
    s = *(u8 *)&lbl_1_bss_7C584__fzgx_offset_210;
    s = *(u8 *)&lbl_1_bss_7C584__fzgx_offset_288;
    s = *(u8 *)&lbl_1_bss_7C584__fzgx_offset_29C;
    s = *(u8 *)&fzgx_pool_lbl_1_bss_7C584__fzgx_offset_2B0;
    s = *(u8 *)&lbl_1_bss_7C85C__fzgx_offset_8;
    s = *(u8 *)&fzgx_pool_lbl_1_bss_7C85C__fzgx_offset_C;
    s = *(u8 *)&lbl_1_bss_7C94C__fzgx_offset_34;
    s = *(u8 *)&lbl_1_bss_7C94C__fzgx_offset_54;
    s = *(u8 *)&lbl_1_bss_7C94C__fzgx_offset_58;
    s = *(u8 *)&fzgx_pool_lbl_1_bss_7C94C__fzgx_offset_6C;
    s = *(u8 *)&lbl_1_bss_7EA00__fzgx_offset_18;
    s = *(u8 *)&lbl_1_bss_7EA00__fzgx_offset_1C;
    s = *(u8 *)&lbl_1_bss_7EA00__fzgx_offset_20;
    s = lbl_1_bss_7EA00__fzgx_offset_24;
}
#pragma section code_type ".text"



s32 fn_1_F0E00(s32 idx, s32 *out) {
    u32 cur;
    u32 target;
    s32 i;
    f32 *tbl;
    u16 v;

    if (lbl_1_bss_7EA00__fzgx_offset_18 == 0) {
        *out = 0;
        return 0;
    }
    v = lbl_1_bss_7C94C__fzgx_offset_34[idx];
#define tbl lbl_1_bss_7C584__fzgx_offset_1FC[idx]
    if (v >= tbl[lbl_1_bss_7C94C__fzgx_offset_58[idx] - 1]) {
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
        vals = lbl_1_bss_7C584__fzgx_offset_29C[idx];
        t0 = tbl[i];
        lo = vals[i];
        hi = vals[i + 1];
        a = a - t0;
        hiw = lbl_1_bss_7C584__fzgx_offset_288[idx];
        lo += hiw[i] * 0xFFFF;
        hi += hiw[i + 1] * 0xFFFF;
        b = tbl[i + 1] - t0;
        r = (f32)a / b;
        cur = (f32)(lo * (lbl_1_rodata_6BD0 - r)) + (f32)(hi * r);
    }
    target = lbl_1_rodata_6CB8 * (lbl_1_bss_7EA00__fzgx_offset_20 + lbl_1_bss_7EA00__fzgx_offset_24);
    if (target > cur) {
        GhostKey *keys = lbl_1_bss_7C85C__fzgx_offset_8;
        u32 n = lbl_1_bss_7C94C__fzgx_offset_54;
        f32 sum = lbl_1_rodata_6B60;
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
        *out = lbl_1_rodata_6D34 * -sum / lbl_1_rodata_6D10;
    } else {
        s8 *h;
        u16 *p;
        s8 *hiw = lbl_1_bss_7C584__fzgx_offset_288[idx];
        u16 *vals = lbl_1_bss_7C584__fzgx_offset_29C[idx];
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
        t = lbl_1_bss_7C584__fzgx_offset_1FC[idx];
        r = t[j] + (f32)(r * (t[j + 1] - t[j]));
        r = lbl_1_bss_7C94C__fzgx_offset_34[idx] - r;
        *out = lbl_1_rodata_6D34 * r / lbl_1_rodata_6D10;
    }
    return 1;
}
/* fzgx:end fn_1_F0E00 */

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

extern const f32 lbl_1_rodata_6B60;

extern void lbl_8006D758(void);
extern void mathutil_mtxA_rotate_z(s16 value);
extern void mathutil_mtxA_rotate_y(s16 value);
extern void mathutil_mtxA_rotate_x(s16 value);
extern void fn_8006E5FC(void *value);

typedef struct GhostVec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} GhostVec4;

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
typedef struct {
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

#pragma opt_common_subs off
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
    f32 place = lbl_1_rodata_6BBC;
    u32 mantissa = bits & 0x7fff;

    for (i = 0; i < 15; i++) {
        if (mantissa & (1 << (14 - i))) {
            fraction += place;
        }
        place *= lbl_1_rodata_6BBC;
    }

    fraction *= fn_80088598(lbl_1_rodata_6D48, (s32)exponent);

    if (sign != 0) {
        fraction *= lbl_1_rodata_6D50;
    }

    return fraction;
    }
}
#pragma opt_common_subs reset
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
extern void ARQPostRequest(void *arg0, u32 arg1, u32 arg2, u32 arg3,
                        void *arg4, void *arg5, u32 arg6,
                        void (*callback)(void));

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
    ARQPostRequest(temp, 1, 0, 1, arg1, arg0, arg2, fn_1_F1950);
    flag = &lbl_1_bss_7ECFC.unk_0;
    while ((s32)*flag == 0) {
    }
    fn_800206FC(result);
}
/* fzgx:end fn_1_F1960 */

/* fzgx:begin fn_1_F1A24 noprologue */
#include "rel/main_rel/ghost.h"

extern u32 lbl_801A6410;
extern u8 lbl_1_data_3E358[];
extern void fn_1_F1950(void);
extern void fn_1_46B4(u32, u32, u8 *, u32);
extern u32 fn_1_4630(u32, u32, u8 *, u32);
extern u32 fn_8002071C(void);
extern void fn_800206FC(u32);
extern u32 ARGetDMAStatus(void);
extern void DCInvalidateRange(void *, u32);
extern void ARQPostRequest(void *, u32, u32, u32, u32, void *, u32, void (*)(void));
extern void OSReport(const char *, ...);

static inline void fn_1_F1A24_read(u8 *bss, void *buf, u32 addr, u32 len) {
    s8 work[0x18];
    u32 old;

    old = fn_8002071C();
    fn_800206FC(len);
    *(u32 *)(bss + 0x3b7c) = 0;
    while (ARGetDMAStatus() != 0) {
    }
    DCInvalidateRange(buf, len);
    ARQPostRequest(work, 1, 1, 1, addr, buf, len, fn_1_F1950);
    // The completion flag is set asynchronously by fn_1_F1950.
    while (*(volatile s32 *)(bss + 0x3b7c) == 0) {
    }
    fn_800206FC(old);
}

void fn_1_F1A24(void) {
    u32 *entry;
    u32 size;
    u8 *bss;
    u8 *buffer;
    u8 *data;
    u32 i;

    data = lbl_1_data_3E358;
    bss = (u8 *)&lbl_1_bss_7B180;
    entry = (u32 *)(((0x16b4) + bss));
    size = 0xf24000;
    i = 0;
    while (i < bss[0x1754]) {
        if (((0) != (*entry))) {
            fn_1_46B4(lbl_801A6410, *entry, data + 0x2d4, 0x12a7);
        }
        *entry = fn_1_4630(lbl_801A6410, 0x3ec0, data + 0x2d4, 0x12a9);
        fn_1_F1A24_read(bss, (void *)*entry, size, 0x3ec0);
        buffer = (u8 *)(*entry);
        OSReport((const char *)(data + 0x4a0), *buffer);
        OSReport((const char *)(data + 0x4b0), buffer + 8);
        OSReport((const char *)(data + 0x4bc), *(u16 *)(buffer + 0x18));
        entry++;
        size += 0x3ec0;
        i++;
    }
}
/* fzgx:end fn_1_F1A24 */

/* fzgx:begin fn_1_F1B78 */
void fn_1_F1B78(u32 value) {
    lbl_1_bss_7C848[0] = value;
}
/* fzgx:end fn_1_F1B78 */

/* fzgx:begin fn_1_F1B84 */
u8 fn_1_F1B84(void) {
    return lbl_1_bss_7C85C__fzgx_offset_71;
}
/* fzgx:end fn_1_F1B84 */

/* fzgx:begin fn_1_F1B94 */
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

/* fzgx:begin fn_1_F1C54 noprologue */
#include "rel/main_rel/ghost.h"

extern int sprintf(char *, const char *, ...);
typedef struct {
    u8 pad_0[0x20];
    s32 unk_20;
    u8 pad_24[0x16cc - 0x24];
    u8 unk_16CC;
    u8 pad_16cd[0x174e - 0x16cd];
    u8 unk_174E;
    u8 pad_174f[0x3b80 - 0x174f];
    u8 unk_3B80[1][0x11];
} GhostState;
#pragma opt_propagation off
/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */
u32 fzgx_obj_lbl_1_bss_7B180[2];
u32 fzgx_obj_lbl_1_bss_7B188[2];
u32 lbl_1_bss_7B190[2];
u32 lbl_1_bss_7B198;
u32 lbl_1_bss_7B19C__fzgx_offset_0;
s32 lbl_1_bss_7B19C__fzgx_offset_4;
u32 fzgx_obj_lbl_1_bss_7B1A4[2];
u32 fzgx_obj_lbl_1_bss_7B1AC[1270];
u32 fzgx_obj_lbl_1_bss_7C584[177];
u32 lbl_1_bss_7C848__fzgx_offset_0;
u8 lbl_1_bss_7C848__fzgx_offset_4;
u8 lbl_1_bss_7C848__fzgx_offset_5;
u16 lbl_1_bss_7C848__fzgx_offset_6;
u32 lbl_1_bss_7C850[3];
u32 fzgx_obj_lbl_1_bss_7C85C[28];
u8 lbl_1_bss_7C85C__fzgx_offset_70;
u8 lbl_1_bss_7C85C__fzgx_offset_71;
u8 lbl_1_bss_7C85C__fzgx_offset_72;
u8 lbl_1_bss_7C8CE__fzgx_offset_1;
u32 lbl_1_bss_7C8CE__fzgx_offset_2[17];
u32 lbl_1_bss_7C914[13];
u32 lbl_1_bss_7C948;
u32 lbl_1_bss_7C94C[67];
u32 lbl_1_bss_7CA58[2020];
u32 fzgx_obj_lbl_1_bss_7E9E8[6];
u32 lbl_1_bss_7EA00[14];
u32 lbl_1_bss_7EA38[159];
u32 fzgx_obj_lbl_1_bss_7ECB4[18];
u32 lbl_1_bss_7ECFC__fzgx_offset_0;
u8 lbl_1_bss_7ECFC__fzgx_offset_4[1][0x11];
u8 lbl_1_bss_7ECFC__fzgx_offset_15;
u16 lbl_1_bss_7ECFC__fzgx_offset_16;
u32 lbl_1_bss_7ECFC__fzgx_offset_18[17];

#pragma section code_type ".fzgxpool"
static void fzgx_bss_layout(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
    s = *(u8 *)&fzgx_obj_lbl_1_bss_7B180;
    s = *(u8 *)&fzgx_obj_lbl_1_bss_7B188;
    s = *(u8 *)&lbl_1_bss_7B190;
    s = *(u8 *)&lbl_1_bss_7B198;
    s = *(u8 *)&lbl_1_bss_7B19C__fzgx_offset_0;
    s = *(u8 *)&lbl_1_bss_7B19C__fzgx_offset_4;
    s = *(u8 *)&fzgx_obj_lbl_1_bss_7B1A4;
    s = *(u8 *)&fzgx_obj_lbl_1_bss_7B1AC;
    s = *(u8 *)&fzgx_obj_lbl_1_bss_7C584;
    s = *(u8 *)&lbl_1_bss_7C848__fzgx_offset_0;
    s = lbl_1_bss_7C848__fzgx_offset_4;
    s = lbl_1_bss_7C848__fzgx_offset_5;
    s = *(u8 *)&lbl_1_bss_7C848__fzgx_offset_6;
    s = *(u8 *)&lbl_1_bss_7C850;
    s = *(u8 *)&fzgx_obj_lbl_1_bss_7C85C;
    s = lbl_1_bss_7C85C__fzgx_offset_70;
    s = lbl_1_bss_7C85C__fzgx_offset_71;
    s = lbl_1_bss_7C85C__fzgx_offset_72;
    s = lbl_1_bss_7C8CE__fzgx_offset_1;
    s = *(u8 *)&lbl_1_bss_7C8CE__fzgx_offset_2;
    s = *(u8 *)&lbl_1_bss_7C914;
    s = *(u8 *)&lbl_1_bss_7C948;
    s = *(u8 *)&lbl_1_bss_7C94C;
    s = *(u8 *)&lbl_1_bss_7CA58;
    s = *(u8 *)&fzgx_obj_lbl_1_bss_7E9E8;
    s = *(u8 *)&lbl_1_bss_7EA00;
    s = *(u8 *)&lbl_1_bss_7EA38;
    s = *(u8 *)&fzgx_obj_lbl_1_bss_7ECB4;
    s = *(u8 *)&lbl_1_bss_7ECFC__fzgx_offset_0;
    s = *(u8 *)&lbl_1_bss_7ECFC__fzgx_offset_4;
    s = lbl_1_bss_7ECFC__fzgx_offset_15;
    s = *(u8 *)&lbl_1_bss_7ECFC__fzgx_offset_16;
    s = *(u8 *)&lbl_1_bss_7ECFC__fzgx_offset_18;
}
#pragma section code_type ".text"

extern void OSReport(const char *, ...);
#pragma section code_type ".fzgxpool"
static void fzgx_string_layout(void) {
    /* fzgx-allow: S2 layout primer: MWCC emits string literals in first-use order; the section is dropped at integration */
    OSReport("STAFF");
    OSReport("G%d");
}
#pragma section code_type ".text"

u8 *fn_1_F1C54(s32 index) {
    
    u8 v = lbl_1_bss_7C848__fzgx_offset_4;
    const char *lab_t1;
    if (v != 0xff) {
        if ((index == lbl_1_bss_7C85C__fzgx_offset_72 - 1 && lbl_1_bss_7B19C__fzgx_offset_4 == 0) ||
            (index == lbl_1_bss_7C85C__fzgx_offset_72 - 2 && lbl_1_bss_7B19C__fzgx_offset_4 != 0)) {
            lab_t1 = (const char *)"STAFF";
            sprintf((char *)lbl_1_bss_7ECFC__fzgx_offset_4[index], lab_t1);
            goto done; /* Keep the verified branch to done. */
        }
    }
    if (v != 0xff && index == lbl_1_bss_7C85C__fzgx_offset_72 - 1 && lbl_1_bss_7B19C__fzgx_offset_4 != 0) {
        lab_t1 = (const char *)"G%d";
        sprintf((char *)lbl_1_bss_7ECFC__fzgx_offset_4[index], lab_t1, index);
    } else {
        lab_t1 = (const char *)"G%d";
        sprintf((char *)lbl_1_bss_7ECFC__fzgx_offset_4[index], lab_t1, index + 1);
    }
done:
    return lbl_1_bss_7ECFC__fzgx_offset_4[index];
}
#pragma opt_propagation reset
/* fzgx:end fn_1_F1C54 */

/* fzgx:begin fn_1_F1D60 */
u32 fn_1_F1D60(void) {
    return lbl_1_bss_7C948;
}
/* fzgx:end fn_1_F1D60 */

/* fzgx:begin fn_1_F1D70 */
void fn_1_F1D70(void) {
    lbl_1_bss_7E9E8.unk_0 = 0;
    lbl_1_bss_7E9E8.unk_4 = 0;
    lbl_1_bss_7E9E8.unk_8 = 0;
    lbl_1_bss_7E9E8.unk_C = 0;
}
/* fzgx:end fn_1_F1D70 */

/* fzgx:begin fn_1_F1D8C */
void fn_1_F1D8C(s32 index) {
    if (index < 0x20) {
        lbl_1_bss_7E9E8.unk_0 |= 1 << index;
        return;
    }
    if (index < 0x40) {
        lbl_1_bss_7E9E8.unk_4 |= 1 << (index - 0x20);
        return;
    }
    if (index < 0x60) {
        lbl_1_bss_7E9E8.unk_8 |= 1 << (index - 0x40);
        return;
    }
    lbl_1_bss_7E9E8.unk_C |= 1 << (index - 0x60);
}
/* fzgx:end fn_1_F1D8C */

/* fzgx:begin fn_1_F1E30 */
void fn_1_F1E30(s32 index) {
    if (index < 0x20) {
        lbl_1_bss_7E9E8.unk_0 &= ~(1 << index);
    } else if (index < 0x40) {
        lbl_1_bss_7E9E8.unk_4 &= ~(1 << (index - 0x20));
    } else if (index < 0x60) {
        lbl_1_bss_7E9E8.unk_8 &= ~(1 << (index - 0x40));
    } else {
        lbl_1_bss_7E9E8.unk_C &= ~(1 << (index - 0x60));
    }
}
/* fzgx:end fn_1_F1E30 */

/* fzgx:begin fn_1_F1ED0 */
void fn_1_F1ED0(s32 index) {
    if (index < 0x20) {
        lbl_1_bss_7E9E8.unk_0 ^= 1 << index;
        return;
    }
    if (index < 0x40) {
        lbl_1_bss_7E9E8.unk_4 ^= 1 << (index - 0x20);
        return;
    }
    if (index < 0x60) {
        lbl_1_bss_7E9E8.unk_8 ^= 1 << (index - 0x40);
        return;
    }
    lbl_1_bss_7E9E8.unk_C ^= 1 << (index - 0x60);
}
/* fzgx:end fn_1_F1ED0 */

/* fzgx:begin ghost_test_flag */
// Tests whether a ghost flag is set in the corresponding 32-bit flag word.
u32 ghost_test_flag(s32 index) {
    if (index < 0x20) {
        return lbl_1_bss_7E9E8.unk_0 & (1 << index);
    }
    if (index < 0x40) {
        return lbl_1_bss_7E9E8.unk_4 & (1 << (index - 0x20));
    }
    if (index < 0x60) {
        return lbl_1_bss_7E9E8.unk_8 & (1 << (index - 0x40));
    }
    return lbl_1_bss_7E9E8.unk_C & (1 << (index - 0x60));
}
/* fzgx:end ghost_test_flag */

/* fzgx:begin fn_1_F2008 */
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
/* fzgx:end fn_1_F2008 */

/* fzgx:begin ghost_test_record_flag0 */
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
/* fzgx:end ghost_test_record_flag0 */

/* fzgx:begin ghost_set_record_flag1 */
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
/* fzgx:end ghost_set_record_flag1 */

/* fzgx:begin fn_1_F210C */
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
/* fzgx:end fn_1_F210C */

/* fzgx:begin ghost_set_record_flag2 */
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
/* fzgx:end ghost_set_record_flag2 */

/* fzgx:begin fn_1_F21B8 */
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
/* fzgx:end fn_1_F21B8 */

/* fzgx:begin fn_1_F220C */
// Logs the resolved course coordinates and marks the corresponding course as visited.
void fn_1_F220C(s32 arg) {
    s16 a;
    s16 b;
    s32 index;

    fn_1_12EF80(arg, &a, &b);
    index = (a - 1) * 6 + b;
    OSReport((const char *)lbl_1_data_3E8A0, a, b, index);
    ((u8 *)&lbl_1_bss_7F0C0)[0x4938 + index] |= 8;
}
/* fzgx:end fn_1_F220C */

/* fzgx:begin fn_1_F2280 */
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
/* fzgx:end fn_1_F2280 */

/* fzgx:begin fn_1_F22D4 */
u32 fn_1_F22D4(void) {
    return lbl_1_bss_7B190[0];
}
/* fzgx:end fn_1_F22D4 */

/* fzgx:begin fn_1_F22E4 */



// Maps a course selection to its associated data value.
s16 fn_1_F22E4(s32 arg) {
    s16 group;
    s16 entry;
    s32 index;

    fn_1_12EF80(arg, &group, &entry);
    index = (group - 1) * 6 + entry;
    return ((s32 *)lbl_1_data_3E53C)[index];
}
/* fzgx:end fn_1_F22E4 */

/* fzgx:begin fn_1_F2338 */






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
/* fzgx:end fn_1_F2338 */

/* fzgx:begin fn_1_F23D8 */
void fn_1_F23D8(void) {
    lbl_1_bss_7ED58[0] = 0;
}
/* fzgx:end fn_1_F23D8 */

/* fzgx:begin fn_1_F23E8 noprologue */
#include "types.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} GhostVec;

typedef struct {
    u8 unk_00[0x328];
    s8 unk_328;
    u8 unk_329[0x0B];
    void ***unk_334;
} GhostEntry;

/* One per-player camera record, 0x620 bytes (stride used by fn_1_EE3F4). */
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

typedef struct {
    f32 x, y, z, w;
} GhostQuat;

extern s16 lbl_1_bss_960;

/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */
u32 fzgx_obj_lbl_1_bss_7B180[2];
u8 fzgx_pool_lbl_1_bss_7B180__fzgx_offset_8[0x1600 - 0x8];
u32 lbl_1_bss_7C584__fzgx_offset_1FC;
u8 fzgx_pool_lbl_1_bss_7B180__fzgx_offset_1604[0x10];
u32 lbl_1_bss_7C584__fzgx_offset_210;
u8 fzgx_pool_lbl_1_bss_7B180__fzgx_offset_1618[0x10];
u32 lbl_1_bss_7C584__fzgx_offset_224;
u8 fzgx_pool_lbl_1_bss_7B180__fzgx_offset_162C[0x10];
u32 lbl_1_bss_7C584__fzgx_offset_238;
u8 fzgx_pool_lbl_1_bss_7B180__fzgx_offset_1640[0x88];
s32 lbl_1_bss_7C848__fzgx_offset_0;
u8 fzgx_pool_lbl_1_bss_7B180__fzgx_offset_16CC[0x20];
u32 lbl_1_bss_7C85C__fzgx_offset_10;
u8 fzgx_pool_lbl_1_bss_7B180__fzgx_offset_16F0[0x10];
u32 lbl_1_bss_7C85C__fzgx_offset_24;
u8 fzgx_pool_lbl_1_bss_7B180__fzgx_offset_1704[0x10];
u32 lbl_1_bss_7C85C__fzgx_offset_38;
u8 fzgx_pool_lbl_1_bss_7B180__fzgx_offset_1718[0x10];
u32 lbl_1_bss_7C85C__fzgx_offset_4C;
u8 fzgx_pool_lbl_1_bss_7B180__fzgx_offset_172C[0x68];
GhostEntry *lbl_1_bss_7C914__fzgx_offset_0;
u8 fzgx_pool_lbl_1_bss_7B180__fzgx_offset_1798[0x8C];
s32 lbl_1_bss_7C94C__fzgx_offset_58;
u8 fzgx_pool_lbl_1_bss_7B180__fzgx_offset_1828[0x19C8 - 0x1828];
GhostCamera lbl_1_bss_7CA58__fzgx_offset_F0[4];
u8 fzgx_pool_lbl_1_bss_7B180__fzgx_offset_3248[0x3BD8 - 0x3248];
s32 lbl_1_bss_7ED58__fzgx_offset_0;

#pragma section code_type ".fzgxpool"
static void fzgx_bss_layout(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
    s = *(u8 *)&fzgx_obj_lbl_1_bss_7B180;
    s = *(u8 *)&fzgx_pool_lbl_1_bss_7B180__fzgx_offset_8;
    s = *(u8 *)&lbl_1_bss_7C584__fzgx_offset_1FC;
    s = *(u8 *)&fzgx_pool_lbl_1_bss_7B180__fzgx_offset_1604;
    s = *(u8 *)&lbl_1_bss_7C584__fzgx_offset_210;
    s = *(u8 *)&fzgx_pool_lbl_1_bss_7B180__fzgx_offset_1618;
    s = *(u8 *)&lbl_1_bss_7C584__fzgx_offset_224;
    s = *(u8 *)&fzgx_pool_lbl_1_bss_7B180__fzgx_offset_162C;
    s = *(u8 *)&lbl_1_bss_7C584__fzgx_offset_238;
    s = *(u8 *)&fzgx_pool_lbl_1_bss_7B180__fzgx_offset_1640;
    s = *(u8 *)&lbl_1_bss_7C848__fzgx_offset_0;
    s = *(u8 *)&fzgx_pool_lbl_1_bss_7B180__fzgx_offset_16CC;
    s = *(u8 *)&lbl_1_bss_7C85C__fzgx_offset_10;
    s = *(u8 *)&fzgx_pool_lbl_1_bss_7B180__fzgx_offset_16F0;
    s = *(u8 *)&lbl_1_bss_7C85C__fzgx_offset_24;
    s = *(u8 *)&fzgx_pool_lbl_1_bss_7B180__fzgx_offset_1704;
    s = *(u8 *)&lbl_1_bss_7C85C__fzgx_offset_38;
    s = *(u8 *)&fzgx_pool_lbl_1_bss_7B180__fzgx_offset_1718;
    s = *(u8 *)&lbl_1_bss_7C85C__fzgx_offset_4C;
    s = *(u8 *)&fzgx_pool_lbl_1_bss_7B180__fzgx_offset_172C;
    s = *(u8 *)&lbl_1_bss_7C914__fzgx_offset_0;
    s = *(u8 *)&fzgx_pool_lbl_1_bss_7B180__fzgx_offset_1798;
    s = *(u8 *)&lbl_1_bss_7C94C__fzgx_offset_58;
    s = *(u8 *)&fzgx_pool_lbl_1_bss_7B180__fzgx_offset_1828;
    s = *(u8 *)&lbl_1_bss_7CA58__fzgx_offset_F0;
    s = *(u8 *)&fzgx_pool_lbl_1_bss_7B180__fzgx_offset_3248;
    s = *(u8 *)&lbl_1_bss_7ED58__fzgx_offset_0;
}
#pragma section code_type ".text"

#define ghostCameras lbl_1_bss_7CA58__fzgx_offset_F0
#define ghostEntry lbl_1_bss_7C914__fzgx_offset_0
#define ghostFrame lbl_1_bss_7C94C__fzgx_offset_58
#define ghostTimer lbl_1_bss_7ED58__fzgx_offset_0

extern const f32 lbl_1_rodata_6B60;  /* 0.0f */
extern const f32 lbl_1_rodata_6BBC;  /* 0.5f */
extern const f32 lbl_1_rodata_6BD0;  /* 1.0f */
extern const f64 lbl_1_rodata_6C88;  /* 2^52 + 2^31 */
extern const f32 lbl_1_rodata_6C90;  /* 0.3f */
extern const f32 lbl_1_rodata_6D3C;  /* 5.0f */
extern const f32 lbl_1_rodata_6D40;  /* 2.5f */
extern const f32 lbl_1_rodata_6D54;  /* 120.0f */
extern const f32 lbl_1_rodata_6D58;  /* 0.34f */

extern u32 fn_1_F5458(GhostQuat *, s32, u32, u32, f32);
extern f32 fn_1_F4E3C(s32, u32, u32, u32, f32);
extern void fn_1_556B8(void *);
extern void fn_1_55FF0(f32);
extern void fn_1_5621C(f32, f32, f32, f32);
extern void fn_1_56298(f32, f32, f32, f32);
extern void fn_1_983CC(void *, GhostEntry *);
extern void fn_1_98634(f32);
extern void fn_80072558(void);
extern void fn_80074A60(u32, u32);
extern void fn_80074A6C(void);
extern void lbl_8006D758(void);
extern void lbl_8006D7DC(GhostVec *);
extern void lbl_8006DB74(void *);
extern u32 lbl_8006DCA4(void);
extern void lbl_8006DFC4(void *);
extern void lbl_8006E0A4(GhostVec *);
extern void lbl_8006E0B4(f32, f32, f32);
extern void mathutil_mtxA_from_quat(GhostQuat *);

#pragma opt_dead_assignments off
void fn_1_F23E8(void) {
    GhostMtx mtx;
    GhostQuat quat;
    GhostVec pos;
    f32 height;
    f32 scale;
    f32 lab_t4;
    f32 lab_t4_;

    if (lbl_1_bss_960 == 9 && lbl_1_bss_7C848__fzgx_offset_0 != -1) {
        lab_t4_ = lbl_1_rodata_6B60;
        fn_1_F5458(&quat, ghostFrame, lbl_1_bss_7C584__fzgx_offset_1FC, lbl_1_bss_7C85C__fzgx_offset_4C, lab_t4_);
        lab_t4 = lbl_1_rodata_6B60;
        pos.x = fn_1_F4E3C(ghostFrame, lbl_1_bss_7C584__fzgx_offset_1FC, lbl_1_bss_7C584__fzgx_offset_210, lbl_1_bss_7C85C__fzgx_offset_10, lab_t4);
        lab_t4 = lbl_1_rodata_6B60;
        pos.y = fn_1_F4E3C(ghostFrame, lbl_1_bss_7C584__fzgx_offset_1FC, lbl_1_bss_7C584__fzgx_offset_224, lbl_1_bss_7C85C__fzgx_offset_24, lab_t4);
        lab_t4 = lbl_1_rodata_6B60;
        pos.z = fn_1_F4E3C(ghostFrame, lbl_1_bss_7C584__fzgx_offset_1FC, lbl_1_bss_7C584__fzgx_offset_238, lbl_1_bss_7C85C__fzgx_offset_38, lab_t4);

        if (ghostTimer > 180 && ghostTimer < 300) {
            height = ghostTimer - 180;
            height /= lbl_1_rodata_6D54;
            scale = height * height;
            height = height * lbl_1_rodata_6D58;
        } else if (ghostTimer >= 300) {
            height = lbl_1_rodata_6D58;
            scale = lbl_1_rodata_6BD0;
        } else {
            height = lbl_1_rodata_6B60;
            scale = height;
        }

        fn_1_56298(lbl_1_rodata_6B60, lbl_1_rodata_6B60, lbl_1_rodata_6B60, lbl_1_rodata_6B60);
        fn_1_5621C(lbl_1_rodata_6BD0, lbl_1_rodata_6BD0, lbl_1_rodata_6BD0, lbl_1_rodata_6BD0);
        fn_80074A60(4, 1);
        mathutil_mtxA_from_quat(&quat);
        lbl_8006DB74(&mtx);

        ghostCameras[1].unk_7C = pos;
        ghostCameras[1].unk_7C.y += height;
        lbl_8006D7DC(&ghostCameras[1].unk_7C);
        lbl_8006DB74(ghostCameras[1].unk_14C);
        ghostCameras[1].unk_224 = lbl_1_rodata_6D3C * scale;
        ghostCameras[1].unk_200 = lbl_1_rodata_6D40 * scale;
        lbl_8006DCA4();
        lbl_8006E0A4(&pos);
        lbl_8006E0B4(lbl_1_rodata_6B60, height, lbl_1_rodata_6B60);
        lbl_8006DFC4(&mtx);
        fn_80072558();
        fn_1_55FF0(lbl_1_rodata_6BBC * scale);
        fn_1_556B8(*ghostEntry->unk_334);
        fn_1_55FF0(lbl_1_rodata_6BD0);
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
            ghostCameras[1].unk_224 = lbl_1_rodata_6D3C;
            ghostCameras[1].unk_200 = lbl_1_rodata_6D40;
            lbl_8006D7DC(&pos);
            lbl_8006DB74(ghostCameras[1].unk_14C);
            fn_1_98634(lbl_1_rodata_6C90);
            fn_1_983CC(&ghostCameras[1], ghostEntry);
            fn_1_98634(lbl_1_rodata_6B60);
        }
        ghostTimer++;
    }
}
#pragma opt_dead_assignments reset
/* fzgx:end fn_1_F23E8 */

/* fzgx:begin fn_1_F2740 */



u32 fn_1_F2740(u32 a, u32 b) {
    if (a >= 6) {
        return 0;
    }
    if (b >= 6) {
        return 0;
    }
    return ((u32 *)lbl_1_data_3E5B4)[(a - 1) * 6 + b];
}
/* fzgx:end fn_1_F2740 */
