/* Previously matched Japan/PAL units of phys.c, retained until that TU matches those releases as one unit. */
#include "types.h"
#include "rel/main_rel/globals.h"
#include "game/pad.h"
#include "rel/main_rel/phys.h"
#include "psvec.h"
#include "rel/main_rel/bg_for.h"
#include "rel/main_rel/spline.h"
#include "mathutil_lc.h"
#include "ppc_intrinsics.h"
#include "rel/main_rel/car_test.h"
#include "game/vec3.h"
#include "game/main_rel/phys_types.h"
#include "mathutil_vec_dot_prod.h"
/* TU setting: retail inlines the DF6AC/DFBBC/E07B8 helpers and E3C38/E5CC4 callees, which needs an inline size limit above the default; blocks marked noprologue repeat it. */
#pragma inline_max_size(1000)







typedef float f32;

typedef signed short s16;


typedef unsigned char u8;

typedef unsigned long long u64;

typedef unsigned short u16;



struct fn_1_E35F0_lbl_801A6410 {
    u32 unk_0;
};

struct fn_1_E7E00_lbl_801A6410 {
    u32 unk_0;
};

typedef unsigned long size_t;

typedef struct Sig_fn_1_E86FC_StringValueEntry {
    u32 value;
    const u8* string;
} Sig_fn_1_E86FC_StringValueEntry;

typedef struct Sig_fn_1_E86FC_StringValueTable {
    s32 count;
    u32 unused;
    Sig_fn_1_E86FC_StringValueEntry* entries;
} Sig_fn_1_E86FC_StringValueTable;

struct fn_1_E252C_lbl_1_bss_384B4 {
    u32 unk_0;
};

struct fn_1_E252C_lbl_801A63C0 {
    u32 unk_0;
};













typedef struct E8938State { u8 pad0[0x90]; s32 *current; } E8938State;

typedef struct Sig_fn_1_24F10_Fn_1_24F10 {
int flags;
unsigned char pad04[0x2c];
f32 field30;
unsigned char pad34[0x150];
f32 field184;
unsigned char pad188[0x34];
Vec3 field1bc;
unsigned char pad1c8[0x4c];
u16 field214;
unsigned char pad216[0x0e];
f32 field224;
unsigned char pad228[0x24d];
u8 field475;
unsigned char pad476[0x26];
E8938State *field49c;
unsigned char pad4a0[0xc];
f32 field4ac;
unsigned char pad4b0[0xe3];
u8 field593;
unsigned char pad594[0x46];
u16 field5da;
} Sig_fn_1_24F10_Fn_1_24F10;






typedef struct { u8 r; u8 g; u8 b; u8 a; } E7F88Color;


typedef struct {
    u8 pad_0[0x8];
    f32 unk_8;
    f32 unk_C;
} Camera;




typedef struct {
    f32 x, y, z, w;
} DE4B0Quat;





typedef struct {
    f32 x;
    f32 y;
    f32 z;
} HitPoint;







extern const f32 lbl_1_rodata_6780[];
extern void fn_80008BA8(void *dst, void *src, u32 size);
extern void fn_1_57714(u8 zMode);
extern void lbl_8006D758(void);
extern void lbl_8006E1B0(void *, void *);
extern void fn_80072558(void);
extern void fn_1_57810(u32, void *, void *);
extern void lbl_8006D784(void *);
extern void lbl_8006DBAC(void *);
extern void lbl_8006DFE8(const void *);
extern void fn_1_DDF80(Vec3 *a, Vec3 *b, Vec3 *along, Vec3 *side, f32 along_scale, f32 side_scale);
extern void fn_1_56298(f32 r, f32 g, f32 b, f32 a);
extern f32 lbl_8006D0B4(f32 value);
extern void fn_8006EE70(const Vec3 *input, s16 *output);
extern void mathutil_mtxA_rotate_z(s32);
extern void mathutil_mtxA_rotate_y(s32);
extern void mathutil_mtxA_rotate_x(s32);
extern void lbl_8006E15C(f32,f32,f32);
extern void fn_1_556B8(void *value);
extern void fn_1_E57F4(void *base, f32 value);
extern void fn_1_DCFA4(u32);
extern void fn_1_55FF0(f32 scale);
extern void lbl_8006E0A4(void *);
extern void lbl_8006E14C(f32);
extern void lbl_8006D7DC(void *);
extern void lbl_8006DB74(void *);
extern void lbl_8006DAEC(void);
extern void lbl_8006DB30(void);
extern f32 fn_1_E5734(PhysObj *self);
extern u32 lbl_801A66A0;
extern void fn_1_9BBE4(void *arg0, u32 arg1, u32 arg2, Vec3 *arg3);
extern s32 fn_1_54F5C(void *arg0, f32 arg1, f32 arg2);
extern void fn_1_553C4(void *value, void *arg);
extern void fn_1_A8DD4(const char *format, ...);
extern void fn_1_E50F0(void *base, Cb arg);
extern void fn_1_E5164(void *arg0, Cb arg1);
extern void fn_1_E52F8(void *, void (*)(const char *, ...));
extern f32 lbl_8006D534(Vec3 *a, Vec3 *b);
extern void lbl_8006D5F0(Vec3 *a, Vec3 *out, f32 scale);
extern f32 lbl_8006D668(void *);
extern u32 lbl_801A63C0;
extern void fn_1_E5840(void *base, const void *value);
extern void lbl_8006E1C0(void *, void *);
extern void fn_8006E978(f32 *arg0, Vec3 *arg1, Vec3 *arg2);
extern void mathutil_mtxA_from_quat(void *);
extern void fzgx_pool_sink(const void *, f32);
extern f32 fn_1_9E14C(f32, u32, u32);
extern f32 fn_1_9E194(u32, void *, f32);
extern void fn_1_A5594(u32 arg0, Vec3 *pos);
extern void *fn_1_86254(int index);
extern void lbl_8006E0B4(f32, f32, f32);
extern void fn_8006E2B0(Vec3 *, Vec3 *);
extern void fn_8006E250(void *, void *);
extern f32 lbl_8006D0E8(f32);
extern void OSPanic(const char *file, int line, const char *msg, ...);
extern void lbl_8006DD14(void *, void *);
extern void fn_1_A7024(f32 fovy, f32 aspect, f32 near, f32 far);
extern void lbl_8006DCDC(void);
extern s32 fn_1_E1408(PhysObj *a, PhysObj *b);
extern void lbl_8006DC34(void *);
extern void lbl_8006DFC4(void *);
extern s32 fn_1_DEDC4(Vec3 *a, Vec3 *b, void *mtx, Vec3 *point, Vec3 *normal, Vec3 *hit, Vec3 *out, f32 radius);
extern void lbl_8006D5A4(Vec3 *a, Vec3 *b, Vec3 *out, f32 t);
extern void fn_1_A2D84(u32 arg0);
extern void fn_1_A3BD8(s32 index, u32 value);
extern void fn_1_DF6AC(Vec3 *a, Vec3 *b, Vec3 *c, Vec3 *out_b, Vec3 *out_c, f32 scale_b, f32 scale_c, f32 k0, f32 k1, f32 k2, f32 unused);
extern void fn_1_24F10(CarBody *, f32);
extern u8 * fn_1_14F04(void);
extern s32 fn_1_20A5C(Vec3 *pos, f32 *out_t);
extern s32 fn_1_15578(Vec3 *, Vec3 *, f32 *, HitPoint *, s32, s32 *, u32, s32, s32, s32);
extern s16 fn_1_DF2A4(Vec3 *pos, Vec3 *prev, void *mtx, Vec3 *point, Vec3 *normal, Vec3 *hit, Vec3 *out, f32 radius, f32 height);
extern void fn_1_E57FC(void *object, void *source);
extern void fn_1_E5884(void *base, void *value);
extern void fn_1_E58CC(void *base, const void *value);
extern void fn_1_E5970(void *base, f32 value);
extern void fn_1_E5978(void *base, f32 value);
extern void fn_1_E5980(void *base, f32 value);
extern void fn_1_E5988(void *base, void *value);
extern void fn_1_E5A0C(void *base, void *value);
extern void fn_1_E5A50(void *base, void *value);
extern void fn_1_E5A94(void *base, void *value);
extern void fn_1_E5AD8(void *, f32);
extern void fn_8006F1F0(Vec3 *arg0, Vec3 *arg1, Vec3 *arg2);
extern s16 fn_1_E5430(s16);
extern void * fn_1_E54A8(s16, s16);
extern void fn_1_E1A00(PhysObj *obj, u8 *str);
extern void fn_1_E2DCC(void);
extern void fn_1_E252C(s16 arg0, s16 arg1, PhysObj * arg2);
extern void fn_1_E2AE8(void);
extern s16 fn_1_7B054(void);
extern void fn_1_E5930(void *base, u64 mask);
extern Obj_1_bss_84428 *fn_1_FB0A8(void);
extern void fn_1_E1C10(void);
extern void fn_1_E87A4(f64, f64);
extern const f32 lbl_1_rodata_6994;
extern f32 lbl_1_rodata_6998[13];
extern u8 lbl_1_bss_9C;
extern u32 lbl_801A6410;
extern void fn_1_46B4(u32 arg0, u32 arg1, const char *arg2, int arg3);
extern void fn_1_8D168(Sig_fn_1_8D168_Fn1_8D168State *);
extern f32 fn_1_A71AC(void);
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
extern f32 fn_1_A6FE8(void);
extern s32 fn_1_E8938(u32 arg0, u32 arg1);
extern u32 fn_1_3F8C0(void);
extern int fn_80008E84(int heap);
extern u32 lbl_1_bss_7C94C[67];
extern void fn_1_EE530(void);
extern u8 lbl_1_bss_7ECB4[72];
extern void fn_1_BC29C(void);
extern void fn_1_B9C0C(void);
extern void fn_1_1596DC(int index);
extern void fn_1_484CC(s32 index);
extern void fn_1_12EF80(s16 value, s16 *row, s16 *column);
extern void fn_1_9C724(void);
extern void fn_1_DD890(PhysObj *);
extern void fn_1_9CC40(void);
extern const LocalStruct lbl_1_rodata_26F8;
extern s8 fn_1_A5DC4(void);
extern s32 fn_1_4E92C(s32 arg0, u32 arg1, s16 arg2, s16 arg3, u32 arg4);
extern void fn_1_DE9C4(PhysObj *arg0);
extern void fn_1_DE4B0(PhysObj *obj, Vec3 *dir);
extern void fn_1_E1934(PhysObj *obj, PhysObj *base, s16 limit);
extern u8 fn_1_86624(void);
extern s32 fn_1_DFBBC(CarBody *car, PhysObj *obj);
extern s32 fn_1_E07B8(PhysObj *obj);
extern void lbl_8006E13C(void *);
extern void fn_1_E3C38(PhysObj *objs, s16 count);
extern u8 lbl_1_rodata_69D0[188];
extern void fn_1_4AE0C(const char* format, ...);
extern const f64 lbl_1_rodata_6800;
extern void fn_1_496FC(f32 value1, f32 value2);
extern f32 lbl_1_rodata_69CC;
extern void fn_1_4955C(f32 value1, f32 value2);
extern void fn_1_A8EF8(s16 arg0, s16 arg1);
extern f32 __fabsf(f32);
extern void fn_1_49514(u32 *value);
extern u8 fn_1_E1A00__fzgx_offset_174[];
extern u8 fn_1_E1A00__fzgx_offset_184[];
extern u8 fn_1_E1A00__fzgx_offset_194[];
extern u8 fn_1_E1A00__fzgx_offset_1A4[];
extern u8 fn_1_E1A00__fzgx_offset_1B4[];
extern u8 fn_1_E1A00__fzgx_offset_1C4[];
extern u8 fn_1_E1A00__fzgx_offset_1D4[];
extern u8 fn_1_E1A00__fzgx_offset_1E4[];
extern u8 fn_1_E1A00__fzgx_offset_50[];
extern u8 fn_1_E1A00__fzgx_offset_60[];
extern u8 fn_1_E1A00__fzgx_offset_70[];
extern u8 fn_1_E1A00__fzgx_offset_80[];
extern u8 fn_1_E1A00__fzgx_offset_90[];
extern u8 fn_1_E1A00__fzgx_offset_A0[];
extern u8 fn_1_E1A00__fzgx_offset_B0[];
extern u8 fn_1_E1A00__fzgx_offset_C0[];
extern u8 lbl_1_data_3DC98__fzgx_offset_0[];
extern u8 lbl_1_data_3DCA0__fzgx_offset_0[];
extern u8 lbl_1_data_3DCA8__fzgx_offset_0[];
extern u8 lbl_1_data_3DCB0__fzgx_offset_0[];
extern u8 lbl_1_data_3DCB8__fzgx_offset_0[];
extern u8 lbl_1_data_3DCC0__fzgx_offset_0[];
extern void fn_1_E733C(u8 *obj, s16 count);
extern void fn_1_E5CC4(PhysObj *objs, s16 count);
extern f32 lbl_1_bss_BF0[32];
extern u32 fn_1_4630();
extern u32 lbl_1_bss_85288[2];
extern char *strcpy(char *dst, const char *src);
extern s32 fn_8006FC5C(void *, void *, u32);
extern u32 fn_1_7B064(void);
extern struct fn_1_E252C_lbl_1_bss_384B4 lbl_1_bss_384B4;
extern u32 fn_1_E86FC(StringValueTable* table, const char* string);
extern void fn_1_E1E9C(PhysObj *obj);
extern void fn_1_17920(s32 index, f32 t, void *arg1);
extern char *strcat(char *dest, const char *src);
extern f32 lbl_1_rodata_6808;
extern s16 fn_1_E5724(void *base);
extern s16 fn_1_E572C(void *base);
extern s16 fn_1_E573C(PhysObj *self);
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
extern u32 lbl_1_rodata_6A98[50];
extern f32 lbl_1_rodata_67B4[19];
extern void fn_1_5773C(Vec3 *a, Vec3 *b, u8 *c);
extern void fn_1_E5AE0(s16 a, s16 b, f32 w, f32 h);
extern void fn_80077E0C(void *);
extern void fn_80076134(void);
extern void fn_1_E7524(PhysDebugObj *obj);
extern void fn_1_5621C(f32 r, f32 g, f32 b, f32 a);
extern s32 fn_1_54E34(void *arg0, f32 arg1);
extern int sprintf(char *s, const char *format, ...);
extern void fn_80074918(u8 enable, s32 func, u8 update);
extern void fn_1_681C(u32 index, u32 *output);
extern void fn_800728A8(s32 type, s32 source, s32 dest, s32 op);
extern void fn_80072864(s32 mode);
extern void fn_80037E30(u8 numEdges);
extern u8 lbl_1_data_3DF68__fzgx_offset_0[];
extern u8 lbl_1_data_3DF70__fzgx_offset_0[];
extern u8 lbl_1_data_3DF78__fzgx_offset_0[];
extern u8 lbl_1_data_3DF80__fzgx_offset_0[];
extern u8 lbl_1_data_3DF8C__fzgx_offset_0[];
extern u8 lbl_1_data_3DF98__fzgx_offset_0[];
extern u8 lbl_1_data_3DFA4__fzgx_offset_0[];
extern u8 lbl_1_data_3DFB0__fzgx_offset_0[];
extern u8 lbl_1_data_3DFB8__fzgx_offset_0[];
extern u8 lbl_1_data_3DFC0__fzgx_offset_0[];
extern u8 lbl_1_data_3DFC8__fzgx_offset_0[];
extern u8 lbl_1_data_3DFD8__fzgx_offset_0[];
extern u8 lbl_1_data_3DFE4__fzgx_offset_0[];
extern u8 lbl_1_data_3DFF0__fzgx_offset_0[];
extern u8 lbl_1_data_3DFF8__fzgx_offset_0[];
extern u8 lbl_1_data_3E004__fzgx_offset_0[];
extern u8 lbl_1_data_3E00C__fzgx_offset_0[];
extern u8 lbl_1_data_3E01C__fzgx_offset_0[];
extern u8 lbl_1_data_3E02C__fzgx_offset_0[];
extern u8 lbl_1_data_3E034__fzgx_offset_0[];
extern u8 lbl_1_data_3E03C__fzgx_offset_0[];
extern u8 lbl_1_data_3E048__fzgx_offset_0[];
extern u8 lbl_1_data_3E058__fzgx_offset_0[];
extern u8 lbl_1_data_3E064__fzgx_offset_0[];
extern u8 lbl_1_data_3E070__fzgx_offset_0[];
extern u8 lbl_1_data_3E07C__fzgx_offset_0[];
extern u8 lbl_1_data_3E088__fzgx_offset_0[];
extern u8 lbl_1_data_3E094__fzgx_offset_0[];
extern u8 lbl_1_data_3E09C__fzgx_offset_0[];
extern u8 lbl_1_data_3E0A4__fzgx_offset_0[];
extern u8 lbl_1_data_3E0B0__fzgx_offset_0[];
extern u8 lbl_1_data_3E0B8__fzgx_offset_0[];
extern u8 lbl_1_data_3E0C0__fzgx_offset_0[];
extern u8 lbl_1_data_3E0CC__fzgx_offset_0[];
extern u8 lbl_1_data_3E0D8__fzgx_offset_0[];
extern u8 lbl_1_data_3E0E4__fzgx_offset_0[];
extern u8 lbl_1_data_3E0E8__fzgx_offset_0[];
extern u8 lbl_1_data_3E0F4__fzgx_offset_0[];
extern u8 lbl_1_data_3E100__fzgx_offset_0[];
extern u8 lbl_1_data_3E10C__fzgx_offset_0[];
extern u8 lbl_1_data_3E114__fzgx_offset_0[];
extern u8 lbl_1_data_3E120__fzgx_offset_0[];
extern u8 lbl_1_data_3E128__fzgx_offset_0[];
extern u8 lbl_1_data_3E130__fzgx_offset_0[];
extern u8 lbl_1_data_3E138__fzgx_offset_0[];
extern u8 lbl_1_data_3E140__fzgx_offset_0[];
extern u8 lbl_1_data_3E148__fzgx_offset_0[];
extern u8 lbl_1_data_3E198__fzgx_offset_0[];
extern u8 lbl_1_data_3E19C__fzgx_offset_0[];
extern u8 lbl_1_data_3E1A0__fzgx_offset_0[];
extern u8 lbl_1_data_3E1A4__fzgx_offset_0[];
extern u8 lbl_1_data_3E1A8__fzgx_offset_0[];
extern void *game_camera_get(void);

/* fzgx:begin fn_1_DCFA4 */
#include "dolphin/gx/GXStruct.h"

/* The retail .bss of this TU, 0x7AE88..0x7B180, defined once in address order: the six {table pointer, entry
 * count} pairs of the physics tables (explicit-zero scalars, emitted at their definition), then lbl_1_bss_7AEB8,
 * one 0x294-byte object (flag word + block: retail addresses the block as 7AEB8 + 0x210 etc.) and the 7B14C
 * counters. Both are tentatives: 7AEB8 is placed at its first use (fn_1_E1C10..E3324); 7B14C is unreferenced in this
 * unit and is emitted at the end. */
u32 lbl_1_bss_7AE88 = 0;
s16 lbl_1_bss_7AE8C = 0;
u32 lbl_1_bss_7AE90 = 0;
s16 lbl_1_bss_7AE94 = 0;
u32 lbl_1_bss_7AE98 = 0;
s16 lbl_1_bss_7AE9C = 0;
u32 lbl_1_bss_7AEA0 = 0;
s16 lbl_1_bss_7AEA4 = 0;
u32 lbl_1_bss_7AEA8 = 0;
s16 lbl_1_bss_7AEAC = 0;
u32 lbl_1_bss_7AEB0 = 0;
s16 lbl_1_bss_7AEB4 = 0;
u16 lbl_1_bss_7B14C[26];
PhysScreenState lbl_1_bss_7AEB8;
/* Plain static helpers defined ahead of every function of the TU: MWCC pools their literals (-1.0f and the
 * unit_sign limits) at the definition, which is where retail has them (pool 0x0..0x13). The calls are inlined and
 * the out-of-line copies are dead-stripped at link (strip_allow.txt). */
static void phys_vec_flip(Vec3 *v) {
    psvec_scale(v, -1.0f, v);
}

static inline f32 clamp_f32(f32 x, f32 lo, f32 hi) {
    return x < lo ? lo : x > hi ? hi : x;
}

/* 1 if c is +1, -1 if it is -1 (within one ulp), else 0 */
static s16 unit_sign(f32 c) {
    if (0.9999998807907104f <= c && 1.0000001192092896f >= c) {
        return 1;
    }
    if (-1.0000001192092896f <= c && -0.9999998807907104f >= c) {
        return -1;
    }
    return 0;
}

/* a direction vector shorter than this has no usable angles */
static BOOL phys_dir_tiny(f32 len) {
    return PPC_FABS(len) < 1.1920928955078125e-07;
}

/* draw scale of a direction vector: its length times 5, clamped to 0..5 */
static f32 phys_dir_scale(f32 len) {
    return clamp_f32(5.0f * len, 0.0f, 5.0f);
}

static void phys_draw_color(u32 first) {
    f32 a, b;
    if (first) {
        a = 1.0f;
        b = 0.0f;
        fn_1_56298(a,b,b,a);
    } else {
        a = 0.0f;
        b = 1.0f;
        fn_1_56298(a,b,a,b);
    }
}


/* begin game/main_rel/bg_for_types.h (deltawave784/fzgx, CC0) */
#ifndef GAME_MAIN_REL_BG_FOR_TYPES_H
#define GAME_MAIN_REL_BG_FOR_TYPES_H

// Types (and the externs that name them) of bg_for.c, hoisted out of its prologue so that
// a block can compile standalone and under the prologue. Hand-owned (librarian).




#endif  // GAME_MAIN_REL_BG_FOR_TYPES_H

/* end game/main_rel/bg_for_types.h */



typedef struct DCFA4Mtx { f32 m[3][4]; } DCFA4Mtx;
static inline void matrix_translation(DCFA4Mtx *m) {
    f32 x, y, z;
    u32 locked_cache_base = LC_BASE;
    /* WARNING: compiler-diff device, not original code: volatile locked-cache translation read; plain loads change 24 disassembly lines (no get-translate kernel) */
    x = *(volatile f32 *)(locked_cache_base + 0xC); /* volatile: locked-cache current matrix */
    /* WARNING: compiler-diff device, not original code: volatile locked-cache translation read; plain loads change 24 disassembly lines (no get-translate kernel) */
    y = *(f32 *)(locked_cache_base + 0x1C); /* volatile: locked-cache current matrix */
    /* WARNING: compiler-diff device, not original code: volatile locked-cache translation read; plain loads change 24 disassembly lines (no get-translate kernel) */
    z = *(f32 *)(locked_cache_base + 0x2C); /* volatile: locked-cache current matrix */
    m->m[0][3] = x;
    m->m[1][3] = y;
    m->m[2][3] = z;
}
static inline void draw_vec(Vec3 *v, s16 *angles) {
    f32 x;
    f32 y;
    f32 len;
    f32 z;
    f32 scale;
    x = v->x;
    y = v->y;
    len = x*x;
    z = v->z;
    len += y * y;
    len += z * z;
    len = lbl_8006D0B4(len);
    if (!phys_dir_tiny(len)) {
        fn_8006EE70(v, angles);
        mathutil_mtxA_rotate_z(angles[2]);
        mathutil_mtxA_rotate_y(angles[1]);
        mathutil_mtxA_rotate_x(angles[0]);
        scale = phys_dir_scale(len);
        lbl_8006E15C(1.0f, 1.0f, scale);
        fn_80072558();
        fn_1_556B8(*(void **)(lbl_1_bss_38454->unk_8 + 0x38));
    }
}

void fn_1_DCFA4(u32 arg0) {
    u64 flags;
    u32 v0;
    DCFA4Mtx m1;
    DCFA4Mtx m2;
    Vec3 screen2;
    Vec3 screen1;
    Vec3 loc_74;
    Vec3 delta1;
    Vec3 delta2;
    Vec3 out2;
    Vec3 out1;
    Vec3 out4;
    Vec3 out3;
    s16 angles1[3];
    s16 angles2[3];
    s16 angles3[3];
    s16 angles4[3];

    if (*(u32 *)(arg0+324) != 0) {
        flags = *(u64 *)(arg0 + 312);
        if ((flags & 0x20000000ULL) != 0) {
            fn_80008BA8(&loc_74, (void *)(*(u32 *)(arg0+324) + 84), 12);
        } else if ((flags & 0x80000000ULL) != 0) {
            fn_80008BA8(&loc_74, (void *)(*(u32 *)(arg0+324) + 124), 12);
        } else {
            return;
        }
        fn_1_57714(20);
        lbl_8006D758();
        lbl_8006E1B0((void *)(arg0+0x54), &screen1);
        lbl_8006E1B0(&loc_74, &screen2);
        lbl_8006DCA4();
        fn_80072558();
        {
            GXColor color = {0, 255, 0, 255};
            fn_1_57810(2, &screen1, &color);
        }
        psvec_sub(&loc_74, (void *)(arg0+0x54), &delta1);
        lbl_8006D784(&m1);
        lbl_8006DBAC((void *)(arg0+0xc4));
        matrix_translation(&m1);
        lbl_8006DFE8(&m1);
        fn_1_DDF80( (((Vec3 *)(arg0+0x44))), ((Vec3 *)(&delta1)), ((Vec3 *)(&out1)), ((Vec3 *)(&out2)),
                   *(f32 *)(arg0+0x50), *(f32 *)(arg0+0x50));
        lbl_8006DAEC();
        phys_draw_color(1);
        draw_vec(&out1, angles1);
        lbl_8006DB30();
        phys_draw_color(0);
        draw_vec(&out2, angles2);
        fn_1_56298(0.0f, 0.0f, 0.0f, 0.0f);
        if ((*(u64 *)(arg0+312) & 0x80000000ULL) != 0) {
            v0 = *(u32 *)(arg0+0x144);
            psvec_sub(&loc_74, (void *)(arg0+0x54), &delta2);
            lbl_8006D784(&m2);
            lbl_8006DBAC((void *)(v0+0x14c));
            matrix_translation(&m2);
            lbl_8006DFE8(&m2);
            fn_1_DDF80( (((Vec3 *)(v0+0x94))), ((Vec3 *)(&delta2)), ((Vec3 *)(&out3)), ((Vec3 *)(&out4)), *(f32 *)(v0+0x17c), *(f32 *)(v0+0x17c));
            lbl_8006DAEC();
            phys_draw_color(1);
            draw_vec(&out3, angles3);
            lbl_8006DB30();
            phys_draw_color(0);
            draw_vec(&out4, angles4);
            fn_1_56298(0.0f, 0.0f, 0.0f, 0.0f);
        }
    }
}
/* fzgx:end fn_1_DCFA4 */

/* fzgx:begin fn_1_DD4DC */
typedef struct {
    u8 pad0[0x20];
    void *p20;
    u8 pad24[4];
    void *p28;
    u8 pad2C[0xC];
    void *p38;
} DDModels;

/* WARNING: compiler-diff device, not original code: opt_propagation off; removal changes 24 disassembly lines (bg_for/fn_1_DCBF4.c) */
#pragma opt_propagation off
void fn_1_DD4DC(PhysObj *obj) {
    DDMtx matrix;
    s16 angle1[3];
    s16 angle2[3];
    s16 angle3[3];
    f32 magnitude;
    f32 limit;
    fn_1_E57F4(obj, 0.0f);
    if (obj->unk_8 > 100) return;
    lbl_8006D784(&matrix);
    lbl_8006DBAC(&obj->unk_C4);
    {
        f32 z, y, x;
        x = mathutilData->mtxA[0][3];
        y = mathutilData->mtxA[1][3];
        z = mathutilData->mtxA[2][3];
        matrix.m[0][3] = x;
        matrix.m[1][3] = y;
        matrix.m[2][3] = z;
    }
    lbl_8006DFE8(&matrix);
    magnitude = obj->unk_50;
    if (!phys_dir_tiny(magnitude)) {
        fn_8006EE70(&obj->unk_44, angle1);
        mathutil_mtxA_rotate_z(angle1[2]);
        mathutil_mtxA_rotate_y(angle1[1]);
        mathutil_mtxA_rotate_x(angle1[0]);
        limit = phys_dir_scale(magnitude);
        lbl_8006E15C(1.0f, 1.0f, limit);
        fn_80072558();
        fn_1_556B8(((DDModels *)lbl_1_bss_38454->unk_8)->p38);
    }
    fn_1_56298(1.0f, 1.0f, 0.0f, 1.0f);
    lbl_8006DFE8(&matrix);
    {
        f32 sum;
        f32 z;
        f32 y;
        f32 x;
        x = obj->unk_2C.x;
        y = obj->unk_2C.y;
        z = obj->unk_2C.z;
        sum = x * x;
        sum += y * y;
        sum += z * z;
        magnitude = lbl_8006D0B4(sum);
    }
    if (!phys_dir_tiny(magnitude)) {
        fn_8006EE70(&obj->unk_2C, angle2);
        mathutil_mtxA_rotate_z(angle2[2]);
        mathutil_mtxA_rotate_y(angle2[1]);
        mathutil_mtxA_rotate_x(angle2[0]);
        limit = phys_dir_scale(magnitude);
        lbl_8006E15C(1.0f, 1.0f, limit);
        fn_80072558();
        fn_1_556B8(((DDModels *)lbl_1_bss_38454->unk_8)->p38);
    }
    fn_1_56298(0.0f, 0.0f, 0.0f, 0.0f);
    fn_1_DCFA4((u32)obj);
    lbl_8006D784(&matrix);
    lbl_8006DBAC(&obj->unk_C4);
    {
        f32 z, y, x;
        x = mathutilData->mtxA[0][3];
        y = mathutilData->mtxA[1][3];
        z = mathutilData->mtxA[2][3];
        matrix.m[0][3] = x;
        matrix.m[1][3] = y;
        matrix.m[2][3] = z;
    }
    lbl_8006DFE8(&matrix);
    fn_1_56298(0.0f, 1.0f, 0.0f, 0.0f);
    {
        f32 sum;
        f32 z;
        f32 y;
        f32 x;
        x = obj->unk_6C.x;
        y = obj->unk_6C.y;
        z = obj->unk_6C.z;
        sum = x * x;
        sum += y * y;
        sum += z * z;
        magnitude = lbl_8006D0B4(sum);
    }
    if (!phys_dir_tiny(magnitude)) {
        fn_8006EE70(&obj->unk_6C, angle3);
        mathutil_mtxA_rotate_z(angle3[2]);
        mathutil_mtxA_rotate_y(angle3[1]);
        mathutil_mtxA_rotate_x(angle3[0]);
        limit = phys_dir_scale(magnitude);
        lbl_8006E15C(1.0f, 1.0f, limit);
        fn_80072558();
        fn_1_556B8(((DDModels *)lbl_1_bss_38454->unk_8)->p38);
    }
    fn_1_56298(0.0f, 0.0f, 0.0f, 0.0f);
    lbl_8006DFE8(&obj->unk_C4);
    lbl_8006E0A4(&obj->unk_88);
    lbl_8006E14C(0.1f);
    fn_80072558();
    fn_1_55FF0(0.5f);
    fn_1_56298(1.0f, 0.0f, 0.0f, 0.0f);
    fn_1_556B8(((DDModels *)lbl_1_bss_38454->unk_8)->p20);
    fn_1_56298(0.0f, 0.0f, 0.0f, 0.0f);
    lbl_8006D784(&matrix);
    lbl_8006D7DC(&obj->unk_110);
    lbl_8006DB74(&matrix);
    lbl_8006DFE8(&matrix);
    mathutil_mtxA_rotate_x(0xC000);
    lbl_8006E14C(10.0f);
    fn_80072558();
    fn_1_556B8(((DDModels *)lbl_1_bss_38454->unk_8)->p28);
}
#pragma opt_propagation reset
/* fzgx:end fn_1_DD4DC */

/* fzgx:begin fn_1_DD890 */
/* begin game/vec3.h (deltawave784/fzgx, CC0) */
#ifndef GAME_VEC3_H
#define GAME_VEC3_H

// Three-float vector shared by the main_rel type headers (camera, car, font, ghost,
// live_camera each carried an identical private copy); Vec3f likewise (car, screen_effect,
// stcoli). Hand-owned (librarian).






#endif  // GAME_VEC3_H

/* end game/vec3.h */






#define FLAGS (*(u64 *)((u8 *)arg0 + 0x138))
#define F(off) (*(f32 *)((u8 *)arg0 + (off)))
#define S(off) (*(s16 *)((u8 *)arg0 + (off)))
#define MAX(a,b) ((a) > (b) ? (a) : (b))


static inline f32 fn_1_DD890_clamp(f32 value, f32 lower, f32 upper) {
    if (value < lower) return lower;
    if (value > upper) return upper;
    return value;
}

void fn_1_DD890(PhysObj *arg0) {
    u32 v0;
    f32 v1;
    f32 v7;
    f32 v11;
    f32 v14;
    u32 v17;
    s16 i;
    u32 v18;
    s32 v19;
    f32 v20;
    f32 t6;
    union { f64 value; u32 words[2]; } conversion;
    DDMtx mtx;
    DDMtx tempMtx;
    s16 angles[3];
    f32 z;
    f32 sum;
    f32 y;
    f32 x;
    f32 length;
    v0 = (u32)arg0;

    if (arg0 != 0) {
    if ((FLAGS & 1ULL) == 0) {
    if ((FLAGS & 128ULL) != 0) {
        fn_1_DD4DC((PhysObj *)v0);
    }
    if ((FLAGS & 16384ULL) != 0) {
        if ((FLAGS & 0x40000000ULL) != 0) {
            v1 = 0.0f;
            v7 = 1.0f;
            fn_1_56298(v1, v1, v7, v7);
        }
        if ((FLAGS & 0x8000000ULL) != 0) {
            v1 = 1.0f;
            fn_1_56298(v1, v1, 0.0f, v1);
        }
        if ((FLAGS & 0x8000ULL) != 0) {
            v1 = 0.0f;
            v11 = 1.0f;
            fn_1_56298(v1, v11, v1, v11);
        }
        if ((FLAGS & 0x100000000ULL) != 0) {
            v14 = 1.0f;
            v1 = 0.0f;
            fn_1_56298(v1, v14, v14, v14);
        }
    }
    lbl_8006DFE8(&arg0->unk_C4);
    if ((FLAGS & 0x2000000ULL) != 0) {
        v17 = lbl_1_bss_3BE0->unk_54;
        v18 = v17 + (S(14) << 6);
        *(u32 *)v18 &= 0x7FFFFFFF;
        t6 = fn_1_E5734(arg0);
        *(f32 *)(v18 + 44) = 1.0f - t6;
        lbl_8006DBAC((Vec3 *)&arg0->unk_C4);
        if (S(10) == 5 || S(10) == 1) {
            v19 = (lbl_801A66A0 * 6) % 360;
            v20 = 182.04444885253906f;
            mathutil_mtxA_rotate_y((v20 * (u32)v19));
        }
        lbl_8006DB74(&mtx);
        fn_1_9BBE4((void *)lbl_1_bss_3BE0->unk_54, S(14), S(14), (Vec3 *)&mtx);
        *(u32 *)v18 |= 0x80000000;
        for (i = 0; i < 4; i++) {
            if (*(s16 *)((u8 *)arg0 + i * 2 + 0x10) != -1) {
                v18 = lbl_1_bss_3BE0->unk_54 + (*(s16 *)((u8 *)arg0 + i * 2 + 0x10) << 6);
                *(u32 *)v18 &= 0x7FFFFFFF;
                t6 = fn_1_E5734(arg0);
                *(f32 *)(v18 + 44) = 1.0f - t6;
                lbl_8006DBAC((Vec3 *)&arg0->unk_C4);
                lbl_8006DB74(&mtx);
                fn_1_9BBE4((void *)lbl_1_bss_3BE0->unk_54, *(s16 *)((u8 *)arg0 + i * 2 + 0x10), *(s16 *)((u8 *)arg0 + i * 2 + 0x10), (Vec3 *)&mtx);
                *(u32 *)v18 |= 0x80000000;
            }
        }
    } else {
        FLAGS |= 0x400000000ULL;
        if (fn_1_54F5C((u8 *)*(u32 *)arg0 + 8, *(f32 *)(*(u32 *)arg0 + 0x14), MAX(MAX(F(0xF4), F(0xF8)), F(0xFC))) != 0) {
            if (fn_1_E5734(arg0) != 0.0f) {
                FLAGS &= ~0x400000000ULL;
                fn_80072558();
                fn_1_55FF0(F(4));
                if (*(u32 *)arg0 == 0) {
                    return;
                }
                if ((FLAGS & 0x1000000ULL) != 0) {
                    fn_1_553C4(*(void **)arg0, (void *)1);
                } else {
                    fn_1_556B8(*(void **)arg0);
                }
            }
        }
    }
    if ((FLAGS & 0x100000ULL) != 0) {
        lbl_8006DFE8((u8 *)arg0 + 196);
        switch (S(12)) {
        case 1:
            v1 = F(0x1a0);
            lbl_8006E15C(v1, F(0x1a4), v1);
            fn_80072558();
            fn_1_55FF0(0.5f);
            fn_1_556B8(*(void **)(lbl_1_bss_38454->unk_8 + 0x18));
            break;
        case 0:
        default:
            lbl_8006E14C(F(0x84));
            fn_80072558();
            fn_1_55FF0(0.5f);
            fn_1_556B8(*(void **)(lbl_1_bss_38454->unk_8 + 0x20));
            break;
        }
    }
    if ((FLAGS & 0x400000ULL) != 0) {
        lbl_8006D784(&tempMtx);
        lbl_8006DBAC((Vec3 *)((u8 *)arg0 + 196));
        /* Locked cache current matrix: the volatile first load preserves translation-column load order. */
        x = mathutilData->mtxA[0][3]; /* locked cache */
        y = mathutilData->mtxA[1][3]; /* locked cache */
        z = mathutilData->mtxA[2][3]; /* locked cache */
        tempMtx.m[0][3] = x;
        tempMtx.m[1][3] = y;
        tempMtx.m[2][3] = z;
        lbl_8006DFE8(&tempMtx);
        v14 = 1.0f;
        fn_1_56298(0.0f, v14, v14, v14);
        x = arg0->unk_128.x;
        y = arg0->unk_128.y;
        z = arg0->unk_128.z;
        sum = x * x;
        sum += y * y;
        sum += z * z;
        length = lbl_8006D0B4(sum);
        if (!(PPC_FABS(length) < 1.1920928955078125e-07)) {
            fn_8006EE70((const Vec3 *)&arg0->unk_128, angles);
            mathutil_mtxA_rotate_z(angles[2]);
            mathutil_mtxA_rotate_y(angles[1]);
            mathutil_mtxA_rotate_x(angles[0]);
            v1 = 5.0f * length;
            v14 = fn_1_DD890_clamp(v1, 0.0f, 5.0f);
            v1 = 1.0f;
            lbl_8006E15C(v1, v1, v14);
            fn_80072558();
            fn_1_556B8(*(void **)(lbl_1_bss_38454->unk_8 + 0x38));
        }
        v1 = 0.0f;
        fn_1_56298(v1, v1, v1, v1);
    }
    if ((FLAGS & 4ULL) != 0 || (FLAGS & 0x20000ULL) != 0) {
        fn_1_E50F0(arg0, fn_1_A8DD4);
    }
    if ((FLAGS & 0x1000ULL) != 0) {
        fn_1_E5164(arg0, fn_1_A8DD4);
    }
    if ((FLAGS & 0x200000ULL) != 0) {
        fn_1_E52F8(arg0, fn_1_A8DD4);
    }
    v1 = 0.0f;
    fn_1_56298(v1, v1, v1, v1);
    }
    }
}

/* WARNING: compiler-diff device, not original code: pool primer. Retail's pool word at 0x48 (-0.0027222224f, i.e.
 * -0.98f / 360) is created after fn_1_DD890's int-to-float constant and read by no function of the TU; nothing
 * natural here has been found that creates it. */
#pragma section code_type ".fzgxpool"
static void fzgx_phys_pool_primer_48(volatile f32 *f) {  /* fzgx-allow: S2 pool primer sink */
    *f = -0.0027222223579883575f;
}
#pragma section code_type ".text"
/* fzgx:end fn_1_DD890 */

/* fzgx:begin fn_1_DDF80 */
static inline void fn_1_DDF80_cross(Vec3 *a, Vec3 *b, Vec3 *out) {
    f32 ax;
    f32 ay;
    f32 az;
    f32 bx;
    f32 by;
    f32 bz;
    f32 x;
    f32 y;
    f32 z;

    ay = a->y;
    bz = b->z;
    az = a->z;
    bx = b->x;
    by = b->y;
    ax = a->x;

    x = ay * bz;
    x -= az * by;
    y = az * bx;
    y -= ax * bz;
    z = ax * by;
    z -= ay * bx;
    out->x = x;
    out->y = y;
    out->z = z;
}

static inline f32 fn_1_DDF80_dot(Vec3 *a, Vec3 *b) {
    f32 result;
    f32 ay;
    f32 az;
    f32 ax;
    f32 bx;
    f32 by;
    f32 bz;
    ax = a->x;
    bx = b->x;
    ay = a->y;
    by = b->y;
    az = a->z;
    bz = b->z;
    result = ax * bx;
    result += ay * by;
    result += az * bz;
    return result;
}

static inline f32 fn_1_DDF80_len_sq(Vec3 *v) {
    f32 result;
    f32 x;
    f32 y;
    f32 z;
    x = v->x;
    y = v->y;
    z = v->z;
    result = x * x;
    result += y * y;
    result += z * z;
    return result;
}

/* a helper of its own gives the -1.0 and the final scale retail's register order */
static inline void fn_1_DDF80_flip(Vec3 *v) {
    psvec_scale(v, -1.0f, v);
}

void fn_1_DDF80(Vec3 *a, Vec3 *b, Vec3 *along, Vec3 *side, f32 along_scale, f32 side_scale) {
    Vec3 pos;
    f32 c;
    f32 s;

    c = lbl_8006D534( (Vec3 *)(a), (Vec3 *)(b));
    s = lbl_8006D0B4(1.0f - (f32)(c * c));
    fn_80008BA8(along, b, sizeof(Vec3));
    lbl_8006D5F0( (Vec3 *)(along), (Vec3 *)(along), along_scale * c);
    fn_80008BA8(&pos, a, sizeof(Vec3));
    fn_1_DDF80_cross(&pos, b, side);
    fn_1_DDF80_cross(side, b, side);
    if (fn_1_DDF80_len_sq(side) > 0.0f) {
        lbl_8006D668( (void *)(Vec3 *)(side));
    }
    if (!(fn_1_DDF80_dot(&pos, side) > 0.0f)) {
        fn_1_DDF80_flip(side);
    }
    psvec_scale(side, side_scale * s, side);
}
/* fzgx:end fn_1_DDF80 */

/* fzgx:begin fn_1_DE180 */
typedef struct fn_1_DE180_Obj {
    u8 pad_0[0x18];
    f32 unk_18;
    u8 pad_1C[0x4];
    f32 unk_20;
    u8 pad_24[0x20];
    Vec3 pos;
    f32 unk_50;
    u8 pad_54[0x18];
    Vec3 vel;
    u8 pad_78[0xC0];
    u64 flags;
} fn_1_DE180_Obj;


static inline void fn_1_DE180_cross(Vec3 *a, Vec3 *b, Vec3 *out) {
    f32 ay = a->y;
    f32 az = a->z;
    f32 bx = b->x;
    f32 by;
    f32 bz = b->z;
    f32 ax = a->x;
    f32 x;
    f32 y;
    f32 z;
    by = b->y;
    y = az * bx;
    y -= ax * bz;
    z = ax * by;
    z -= ay * bx;
    x = ay * bz;
    x -= az * by;
    out->x = x;
    out->y = y;
    out->z = z;
}

static inline f32 fn_1_DE180_dot(Vec3 *a, Vec3 *b) {
    f32 result;
    f32 ay;
    f32 az;
    f32 ax;
    f32 bx;
    f32 by;
    f32 bz;
    ax = a->x;
    bx = b->x;
    ay = a->y;
    by = b->y;
    az = a->z;
    bz = b->z;
    result = ax * bx;
    result += ay * by;
    result += az * bz;
    return result;
}

static inline void fn_1_DE180_perp(Vec3 *a, Vec3 *b, Vec3 *out) {
    Vec3 *n = out;
    fn_1_DE180_cross(a, b, out);
    fn_1_DE180_cross(out, b, out);
    if (fn_1_DDF80_len_sq((Vec3 *)out) > 0.0f) {
        lbl_8006D668( (void *)((Vec3 *)(n)));
    }
}

static inline BOOL fn_1_DE180_clamp(Vec3 *v, f32 r) {
    Vec3 *p;
    if (r < 0.0f) {
        return FALSE;
    }
    p = v;
    if (fn_1_DDF80_len_sq((Vec3 *)v) <= r * r) {
        fn_80008BEC(p, 0, sizeof(Vec3));
        return TRUE;
    }
    return FALSE;
}

void fn_1_DE180(fn_1_DE180_Obj *obj, Vec3 *dir, f32 radius) {
    f32 damping;
    f32 side_scale;
    /* WARNING: compiler-diff device, not original code: f32 constant carrier; passing -1.0f directly changes 18 disassembly lines */
    f32 fzgx_live;
    f32 scale;
    Vec3 push;
    Vec3 side;
    Vec3 pos;
    f32 s;
    f32 k;
    f32 dist;

    if ((obj->flags & 0x8000) != 0) {
        return;
    }
    dist = lbl_8006D534( ((Vec3 *)(&obj->pos)), ((Vec3 *)(dir)));
    if (dist > 0.0f) {
        return;
    }
    s = lbl_8006D0B4(1.0f - (f32)(dist * dist));
    k = obj->unk_50;
    scale = k * -obj->unk_18;
    fn_80008BA8(&push, dir, sizeof(Vec3));
    lbl_8006D5F0( ((Vec3 *)(&push)), ((Vec3 *)(&push)), scale * dist);
    fn_80008BA8(&pos, &obj->pos, sizeof(Vec3));

    fn_1_DE180_perp(&pos, dir, &side);
    if (!(fn_1_DE180_dot(&pos, &side) > 0.0f)) {
        fzgx_live = -1.0f;
        psvec_scale(&side, fzgx_live, &side);
    }
    side_scale = k * s;
    psvec_scale(&side, side_scale, &side);
    if (fn_1_DE180_clamp(&push, radius) == TRUE) {
        obj->flags |= 0x8000;
        if ((obj->flags & 0x8000000) == 0) {
            obj->flags |= 0x100000000ULL;
        }
    }
    psvec_add(&push, &side, &obj->pos);
    damping = 1.0f - obj->unk_20;
    psvec_scale(&obj->vel, damping, &obj->vel);
}
/* fzgx:end fn_1_DE180 */

/* fzgx:begin fn_1_DE4B0 */
#include "mathutil_vec_cross_prod.h"

/* a helper of its own gives the -1.0 and the final scale retail's register order (as in fn_1_DDF80) */
static inline void DE4B0_flip(Vec3 *v) {
    psvec_scale(v, -1.0f, v);
}

static inline s16 DE4B0_sign(f32 v) {
    if (v < -1.1920929e-07f) {
        return -1;
    } else if (v > 1.1920929e-07f) {
        return 1;
    }
    return 0;
}

void fn_1_DE4B0(PhysObj *obj, Vec3 *dir) {
    Vec3 out;
    Vec3 up = { 0.0f, 1.0f, 0.0f };

    if ((obj->unk_138 & 0x100000000ULL) == 0) {
        return;
    }
    switch (obj->unk_C) {
    case 1:
        if ((obj->unk_138 & 0x400000000ULL) != 0) {
            Vec3 axisA = { 0.0f, 1.0f, 0.0f };
            Vec3 axisB = { 1.0f, 0.0f, 0.0f };
            Vec3 rot;
            DE4B0Quat quat;
            BgForMatrixAngles angles;
            u32 seed;

            lbl_8006DBAC(obj->unk_C4);
            seed = lbl_801A63C0 * 0x676A4B6B + 0x33CB;
            lbl_801A63C0 = seed;
            if ((s32)((seed >> 16) & 0x7FFF) % 2 != 0) {
                lbl_8006E1C0(&axisA, &axisA);
                lbl_8006D668( (void *)((Vec3 *)(&axisA)));
                fn_80008BA8(&out, &axisA, sizeof(Vec3));
            } else {
                lbl_8006E1C0(&axisB, &axisB);
                lbl_8006D668( (void *)((Vec3 *)(&axisB)));
                fn_80008BA8(&out, &axisB, sizeof(Vec3));
            }
            fn_8006E978( (f32 *)(DE4B0Quat *)(&quat), (Vec3 *)(&out), (Vec3 *)(dir));
            mathutil_mtxA_from_quat( (void *)(DE4B0Quat *)(&quat));
            fn_8006F6A8(&angles);
            rot.x = 9.58738e-05f * angles.angle_y;
            rot.y = 9.58738e-05f * angles.angle_x;
            rot.z = 9.58738e-05f * angles.angle_z;
            fn_1_E5840(obj, &rot);
        } else {
            Vec3 side[1];
            Vec3 top[1];
            Vec3 base[1];
            Vec3 velDir[1];
            Vec3 normal[1];
            Vec3 rot;
            DE4B0Quat quat;
            BgForMatrixAngles angles;
            s32 same;
            f32 d;

            same = 0;
            top[0].y = 1.5f * obj->unk_88.y;
            top[0].x = top[0].z = 0.0f;
            if (obj->unk_88.x == 0.0f && obj->unk_88.y == 0.0f && obj->unk_88.z == 0.0f) {
                return;
            }
            lbl_8006DBAC(obj->unk_C4);
            lbl_8006E1B0(top, top);
            lbl_8006E1B0(&obj->unk_88, base);
            lbl_8006E1C0(&obj->unk_88, velDir);
            lbl_8006E1C0(&up, &up);
            lbl_8006D668( (void *)((Vec3 *)(&up)));
            mathutil_vec_cross_prod(velDir, dir, side);
            mathutil_vec_cross_prod(side, dir, normal);
            d = -mathutil_vec_dot_prod(normal, base);
            if (DE4B0_sign((d + mathutil_vec_dot_prod(normal, top)) * (d + mathutil_vec_dot_prod(normal, &obj->unk_54))) > 0) {
                same = 1;
            }
            if (same == 1) {
                fn_80008BA8(&out, &up, sizeof(Vec3));
            } else {
                mathutil_vec_cross_prod(side, &up, &out);
                lbl_8006D668( (void *)((Vec3 *)(&out)));
            }
            if (mathutil_vec_dot_prod(dir, &out) < 0.0f) {
                DE4B0_flip(&out);
            }
            fn_8006E978( (f32 *)(DE4B0Quat *)(&quat), (Vec3 *)(&out), (Vec3 *)(dir));
            mathutil_mtxA_from_quat( (void *)(DE4B0Quat *)(&quat));
            fn_8006F6A8(&angles);
            rot.x = 9.58738e-05f * angles.angle_y;
            rot.y = 9.58738e-05f * angles.angle_x;
            rot.z = 9.58738e-05f * angles.angle_z;
            psvec_scale(&rot, 0.1f, &obj->unk_6C);
        }
        break;
    }
}
/* fzgx:end fn_1_DE4B0 */

/* fzgx:begin fn_1_DE9C4 */
void fn_1_DE9C4(PhysObj *arg0) {
    s32 *v2 = arg0->unk_160;
    f32 v12;
    f32 v16;
    f32 v17;
    f32 v19;
    f32 v4 = arg0->unk_15C / 60.0f;
    f32 dx;
    f32 dz;
    f32 next;
    void *t19;
    BgForMatrixAngles loc_8;
    if (arg0->unk_15C < 0) v4 = 0.0f;
    lbl_8006DAEC();
    lbl_8006D7DC(arg0->unk_16C);
    mathutil_mtxA_rotate_z((182.04444885253906f * arg0->unk_168->z));
    mathutil_mtxA_rotate_y((182.04444885253906f * arg0->unk_168->y));
    mathutil_mtxA_rotate_x((182.04444885253906f * arg0->unk_168->x));
    lbl_8006E0B4(fn_1_9E14C(v4, v2[6], v2[7]), fn_1_9E14C(v4, v2[8], v2[9]), fn_1_9E14C(v4, v2[10], v2[11]));
    mathutil_mtxA_rotate_z((182.04444885253906f * fn_1_9E14C(v4, v2[4], v2[5])));
    mathutil_mtxA_rotate_y((182.04444885253906f * fn_1_9E14C(v4, v2[2], v2[3])));
    mathutil_mtxA_rotate_x((182.04444885253906f * fn_1_9E14C(v4, v2[0], v2[1])));
    psvec_set(&arg0->unk_54, mathutilData->mtxA[2][3], mathutilData->mtxA[1][3], mathutilData->mtxA[0][3]);
    fn_8006F6A8(&loc_8);
    arg0->unk_78.x = 9.58738019107841e-05f * loc_8.angle_y;
    arg0->unk_78.y = 9.58738019107841e-05f * loc_8.angle_x;
    arg0->unk_78.z = 9.58738019107841e-05f * loc_8.angle_z;
    lbl_8006DB30();
    if ((arg0->unk_138 & 8192) == 0) arg0->unk_15C++;
    if (lbl_1_bss_960 == 9 && arg0->unk_A == 2) {
        next = arg0->unk_15C / 60.0f;
        v16 = fn_1_9E194(v2[8], (void *)v2[9], v4);
        v17 = fn_1_9E194(v2[8], (void *)v2[9], next);
        if (v16 < v17) {
            t19 = fn_1_86254(0);
            dx = *(f32 *)((u8 *)t19 + 124);
            dx -= arg0->unk_54.x;
{
    f32 v18;
            v18 = *(f32 *)((u8 *)t19 + 128) - arg0->unk_54.y;
            dz = *(f32 *)((u8 *)t19 + 132) - arg0->unk_54.z;
            dx = dx * dx;
            dx = dx + v18 * v18;
            dx = dx + dz * dz;
            v19 = dx;
}
            if (v19 < 1000000.0f) {
                v12 = v17-v16;
                if (v12 > 5.0f && v19 < 250000.0f) {
                    if (arg0->unk_F4.x > 20.0f) fn_1_A5594(0xA90A0300, &arg0->unk_54);
                    else fn_1_A5594(0xA90A0100, &arg0->unk_54);
                } else {
                    if (v12 > 5.0f && arg0->unk_F4.x > 20.0f) fn_1_A5594(0xA90A0200, &arg0->unk_54);
                    else fn_1_A5594(0xA90A0000, &arg0->unk_54);
                }
            }
        }
    }
}
/* fzgx:end fn_1_DE9C4 */

/* fzgx:begin fn_1_DEDC4 */
/* bg_for.c's literal pool up to the first half of the 0x98 table, so this function's literals and its
 * {0, 1, 0} initializer land at retail's offsets (0xA4-0xBC) */



/* as in fn_1_DFBBC and fn_1_DF2A4: retail reloads every field at each use and keeps the
 * side test's component loads as named values */
/* WARNING: compiler-diff device, not original code: opt_common_subs off; removal changes 364 disassembly lines (bg_for/fn_1_DEDC4.c) */
#pragma opt_common_subs off
/* WARNING: compiler-diff device, not original code: opt_dead_assignments off; removal changes 44 disassembly lines (bg_for/fn_1_DEDC4.c) */
#pragma opt_dead_assignments off

/* WARNING: compiler-diff device, not original code: pool primer. Retail has a {0, 1, 0} vector initializer at pool
 * 0x98 that no function of this group reads (a vector this TU's code does not show); it sits before fn_1_DEDC4's
 * own up vector, which is read from 0xA4. */
#pragma section code_type ".fzgxpool"
static const u32 fzgx_phys_pool_gap_98[3] = {0x00000000, 0x3F800000, 0x00000000};
static void fzgx_phys_pool_keep_98(void) { const u32 *volatile cp; cp = fzgx_phys_pool_gap_98; }  /* fzgx-allow: S2 pool primer sink */
#pragma section code_type ".text"

/* signed distance of p from the plane through point */
static inline f32 plane_dist(Vec3 *p, Vec3 *point, Vec3 *normal) {
    Vec3 d;
    psvec_sub(p, point, &d);
    return mathutil_vec_dot_prod(&d, normal);
}

static inline f32 xz_sq(Vec3 *v) {
    f32 r;
    r = v->x * v->x;
    r += v->z * v->z;
    return r;
}

s32 fn_1_DEDC4(Vec3 *a, Vec3 *b, void *mtx, Vec3 *point, Vec3 *normal, Vec3 *hit, Vec3 *out, f32 radius) {
    Vec3 up = {0.0f, 1.0f, 0.0f};
    Vec3 nrm;
    Vec3 npt;
    Vec3 pos;
    f32 ofs;
    f32 side;
    f32 dist;
    f32 d;
    f32 reach;
    s16 sign;

    fn_80008BEC(out, 0, 12);
    {
        f32 nx;
        f32 ny;
        f32 nz;
        f32 ax;
        f32 ay;
        f32 az;
        f32 bx;
        f32 by;
        f32 bz;
        f32 dot_point;
        f32 dot_a;
        f32 dot_b;
        nx = normal->x;
        ax = a->x;
        bx = b->x;
        ny = normal->y;
        ay = a->y;
        by = b->y;
        nz = normal->z;
        az = a->z;
        bz = b->z;
        dot_point = nx * point->x;
        dot_point += ny * point->y;
        dot_point += nz * point->z;
        dot_a = nx * ax;
        dot_a += ny * ay;
        dot_a += nz * az;
        dot_b = nx * bx;
        dot_b += ny * by;
        dot_b += nz * bz;
        ofs = -dot_point;
        side = (ofs + dot_a) * (ofs + dot_b);
    }
    if (side < -0.01f) {
        sign = -1;
    } else if (side > 0.01f) {
        sign = 1;
    } else {
        sign = 0;
    }
    dist = plane_dist(b, point, normal);
    lbl_8006DBAC(mtx);
    fn_8006E2B0(normal, &nrm);
    if (unit_sign(lbl_8006D534( ((Vec3 *)(&nrm)), ((Vec3 *)(&up))))) {
        /* floor or ceiling */
        if (sign > 0) {
            return 0;
        }
        lbl_8006D5F0( ((Vec3 *)(normal)), ((Vec3 *)(hit)), -1.01f * dist);
        return 1;
    }
    fn_8006E250( (void *)((Vec3 *)(point)), (void *)((Vec3 *)(&npt)));
    if (sign >= 0) {
        if (dist > radius) {
            return 0;
        }
        d = -mathutil_vec_dot_prod(&nrm, &npt);
        reach = PPC_FABS(d) * lbl_8006D0E8(xz_sq(&nrm));
        if (reach > radius) {
            return 0;
        }
        nrm.y = 0.0f;
        lbl_8006D668( (void *)((Vec3 *)(&nrm)));
        psvec_scale(&nrm, radius, out);
        if (d * ((f32)(nrm.x * out->x) + (f32)(nrm.z * out->z) - d) > 0.0f) {
            phys_vec_flip(out);
        }
        lbl_8006E1C0( (void *)(Vec3 *)(out), (void *)(Vec3 *)(&pos));
        psvec_scale(normal, 0.0001f * plane_dist(&pos, point, normal), hit);
    } else {
        f32 cross_d;
        cross_d = -mathutil_vec_dot_prod(&nrm, &npt);
        reach = PPC_FABS(cross_d) * lbl_8006D0E8(xz_sq(&nrm));
        nrm.y = 0.0f;
        lbl_8006D668( (void *)((Vec3 *)(&nrm)));
        psvec_scale(&nrm, radius, out);
        if (reach <= radius) {
            if (cross_d * ((f32)(nrm.x * out->x) + (f32)(nrm.z * out->z) - cross_d) <= 0.0f) {
                phys_vec_flip(out);
            }
        } else {
            phys_vec_flip(out);
        }
        lbl_8006E1C0( (void *)(Vec3 *)(out), (void *)(Vec3 *)(&pos));
        psvec_scale(normal, 0.0001f * plane_dist(&pos, point, normal), hit);
    }
    return 3;
}

#pragma opt_dead_assignments reset
#pragma opt_common_subs reset
/* fzgx:end fn_1_DEDC4 */

/* fzgx:begin fn_1_DF2A4 */
extern struct fn_1_DCE60_lbl_1_rodata_6750 lbl_1_rodata_6750;


/* WARNING: compiler-diff device, not original code: opt_propagation off; removal changes 174 disassembly lines (bg_for/fn_1_DF2A4.c) */
#pragma opt_propagation off

typedef struct DF2A4Mtx { f32 m[3][4]; } DF2A4Mtx;


static inline void vec_dot(Vec3 *a, Vec3 *b, f32 *dot) {
    f32 result;
    f32 ax;
    f32 bx;
    f32 by;
    f32 ay;
    ax = a->x;
    bx = b->x;
    by = b->y;
    ay = a->y;
    bx = ax * bx;
    bx += ay * by;
    bx += a->z * b->z;
    *dot = bx;
}

static inline void vec_dot_plane(Vec3 *a, Vec3 *b, f32 *dot) {
    f32 result;
    f32 ay;
    f32 az;
    f32 ax;
    f32 bx;
    f32 by;
    f32 bz;
    bx = b->x;
    ax = a->x;
    by = b->y;
    ay = a->y;
    bz = b->z;
    az = a->z;
    result = ax * bx;
    result += ay * by;
    result += az * bz;
    *dot = result;
}

static inline void plane_distance(Vec3 *a, Vec3 *b, Vec3 *normal, f32 *dot) {
    Vec3 d;
    psvec_sub(a, b, &d);
    vec_dot(&d, normal, dot);
}

static inline void plane_distance_second(Vec3 *a, Vec3 *b, Vec3 *normal, Vec3 *hit, f32 scale) {
    f32 dist;
    Vec3 d;
    psvec_sub(a, b, &d);
    vec_dot_plane(&d, normal, &dist);
    lbl_8006D5F0(normal, hit, scale * dist);
}


static inline void fn_1_DF2A4_bound(f32 radius, f32 height, f32 *bound) {
    f32 result = radius * radius;
    result += height * height;
    *bound = result;
}
#define fn_1_DF2A4_operand(left, right) ((f32)((f32)(*(&(left))) * (f32)(right)))
static inline void fn_1_DF2A4_translation(Vec3 *out) {
    f32 x = mathutilData->mtxA[0][3];
    f32 y = mathutilData->mtxA[1][3];
    f32 z = mathutilData->mtxA[2][3];
    psvec_set(out, z, y, x);
}
s16 fn_1_DF2A4(Vec3 *pos, Vec3 *prev, void *mtx, Vec3 *point, Vec3 *normal,
               Vec3 *hit, Vec3 *out, f32 radius, f32 height) {
    DF2A4Mtx mtxB;
    DF2A4Mtx mtxA;
    Vec3 up = {0.0f, 1.0f, 0.0f};
    Vec3 nrm;
    Vec3 p68;
    Vec3 p5c;
    Vec3 off;
    Vec3 lpos;
    Vec3 lprev;
    Vec3 rot;
    Vec3 pt;
    f32 finalY, finalX;
    f32 dist;
    f32 boundSquared;
    f32 cosv;
    f32 firstY, firstX;
    f32 secondY, secondX;
    f32 dd;
    f32 side;
    s16 sign;
    s16 result;

    lbl_8006DBAC(mtx);
    {
    f32 dist;
    fn_1_DF2A4_bound(radius, height, &dist);
    plane_distance(prev, point, normal, &boundSquared);
    boundSquared *= boundSquared;
    if (boundSquared > dist) {
        fn_80008BEC(out, 0, 12);
        return 0;
    }
    }
    fn_8006E2B0(normal, &nrm);
    cosv = lbl_8006D534(&up, &nrm);
    if (PPC_FABS(cosv) < 1.1920928955078125e-07) {
        fn_80008BEC(out, 0, 12);
        lbl_8006D5F0(normal, &off, -radius);
        psvec_add(pos, &off, &p5c);
        psvec_add(prev, &off, &p68);
        {
        f32 px, py, pz;
        f32 nx, ny, nz;
        f32 sx, sy;
        f32 tx, ty;
        f32 dotPoint, dotPos, dotPrev;
        nx = normal->x;
        sx = p5c.x;
        tx = p68.x;
        ny = normal->y;
        sy = p5c.y;
        ty = p68.y;
        nz = normal->z;
        dotPoint = nx * point->x;
        dotPoint += ny * point->y;
        dotPoint += nz * point->z;
        dotPos = nx * sx;
        dotPos += ny * sy;
        dotPos += nz * p5c.z;
        dotPrev = nx * tx;
        dotPrev += ny * ty;
        dotPrev += nz * p68.z;
        dd = -dotPoint;
        side = (dd + dotPos) * (dd + dotPrev);
        }
        if (side < -1.1920928955078125e-07f) {
            sign = -1;
        } else if (side > 1.1920928955078125e-07f) {
            sign = 1;
        } else {
            sign = 0;
        }
        if (sign > 0) {
            return 0;
        }
        plane_distance_second(&p68, point, normal, hit, -1.0099999904632568f);
        fn_8006E250(&p68, out);
        return 2;
    }
    height = 0.5f * height;
    fn_8006E250(point, &pt);
    fn_80008BEC(&rot, 0, 12);
    rot.y = height;
    if (cosv > 0.0f) {
        mathutil_mtxA_rotate_x(-0x8000);
    }
    lbl_8006E0A4(&rot);
    lbl_8006DB74(&mtxB);
    psvec_set(&lpos, mathutilData->mtxA[2][3], mathutilData->mtxA[1][3], mathutilData->mtxA[0][3]);
    lbl_8006DC34(&mtxA);
    lbl_8006D7DC(pos);
    lbl_8006DFC4(&mtxA);
    lbl_8006E0A4(&rot);
    psvec_set(&lprev, mathutilData->mtxA[2][3], mathutilData->mtxA[1][3], mathutilData->mtxA[0][3]);
    result = fn_1_DEDC4(&lprev, &lpos, &mtxB, point, normal, hit, out, radius);
    if (result != 0) {
        lbl_8006D758();
        if (cosv > 0.0f) {
            mathutil_mtxA_rotate_x(-0x8000);
        }
        out->y = height;
        lbl_8006E0A4(out);
        fn_1_DF2A4_translation(out);
    }
    return result;
}
#pragma opt_propagation reset
/* fzgx:end fn_1_DF2A4 */

/* fzgx:begin fn_1_DF6AC */
/* as in fn_1_DDF80 and fn_1_DE180, whose code this repeats: retail reloads each field at every use */
/* WARNING: compiler-diff device, not original code: opt_common_subs off; removal changes 100 disassembly lines (bg_for/fn_1_DF6AC.c) */
#pragma opt_common_subs off
/* keeps the sqrt results as named values, which retail holds in f20/f21 below the parameters */
/* WARNING: compiler-diff device, not original code: opt_dead_assignments off; removal changes 114 disassembly lines (bg_for/fn_1_DF6AC.c) */
#pragma opt_dead_assignments off

static inline void fn_1_DF6AC_cross(Vec3 *a, Vec3 *b, Vec3 *out) {
    f32 ax;
    f32 ay;
    f32 az;
    f32 bx;
    f32 by;
    f32 bz;
    f32 x;
    f32 y;
    f32 z;

    ay = a->y;
    bz = b->z;
    az = a->z;
    bx = b->x;
    by = b->y;
    ax = a->x;

    y = az * bx;
    y -= ax * bz;
    z = ax * by;
    z -= ay * bx;
    x = ay * bz;
    x -= az * by;
    out->x = x;
    out->y = y;
    out->z = z;
}

static inline f32 fn_1_DF6AC_dot(Vec3 *a, Vec3 *b) {
    f32 result;
    f32 ay;
    f32 az;
    f32 ax;
    f32 bx;
    f32 by;
    f32 bz;
    ax = a->x;
    bx = b->x;
    ay = a->y;
    by = b->y;
    az = a->z;
    bz = b->z;
    result = ax * bx;
    result += ay * by;
    result += az * bz;
    return result;
}

/* as fn_1_DE180's fn_1_DF6AC_perp: retail sets up the normalise argument before the test */
static inline void fn_1_DF6AC_perp(Vec3 *a, Vec3 *b, Vec3 *out) {
    Vec3 *n = out;

    fn_1_DF6AC_cross(a, b, out);
    fn_1_DF6AC_cross(out, b, out);
    if (fn_1_DF6AC_dot(out, out) > 0.0f) {
        lbl_8006D668( (void *)(Vec3 *)(n));
    }
}

/* a helper of its own gives the -1.0 retail's register order (fn_1_DDF80) */
static inline void fn_1_DF6AC_flip(Vec3 *v) {
    psvec_scale(v, -1.0f, v);
}

/* fn_1_DDF80's body; retail inlines it twice, which needs a larger inline size limit */
static inline void fn_1_DF6AC_split(Vec3 *a, Vec3 *b, Vec3 *along, Vec3 *side, f32 along_scale, f32 side_scale) {
    Vec3 pos;
    f32 c;
    f32 s;

    c = lbl_8006D534( (Vec3 *)(a), (Vec3 *)(b));
    s = lbl_8006D0B4(1.0f - (f32)(c * c));
    fn_80008BA8(along, b, sizeof(Vec3));
    lbl_8006D5F0( (Vec3 *)(along), (Vec3 *)(along), along_scale * c);
    fn_80008BA8(&pos, a, sizeof(Vec3));
    fn_1_DF6AC_perp(&pos, b, side);
    if (!(fn_1_DF6AC_dot(&pos, side) > 0.0f)) {
        fn_1_DF6AC_flip(side);
    }
    psvec_scale(side, side_scale * s, side);
}

void fn_1_DF6AC(Vec3 *a, Vec3 *b, Vec3 *c, Vec3 *out_b, Vec3 *out_c, f32 scale_b, f32 scale_c, f32 k0, f32 k1, f32 k2, f32 unused) {
    Vec3 along_b;
    Vec3 along_c;
    Vec3 side_b;
    Vec3 side_c;
    Vec3 dir;
    f32 len_b;
    f32 len_c;
    f32 u; /* declared before t: retail keeps u in f27 above t in f26 */
    f32 t;
    f32 weight;
    Vec3 *src;

    fn_1_DF6AC_split(b, a, &along_b, &side_b, scale_b, scale_b);
    fn_1_DF6AC_split(c, a, &along_c, &side_c, scale_c, scale_c);
    len_b = lbl_8006D0B4(fn_1_DF6AC_dot(&along_b, &along_b));
    len_c = lbl_8006D0B4(fn_1_DF6AC_dot(&along_c, &along_c));
    /* the (f32) casts keep each product a separate fmuls, as retail has no fmadds here */
    weight = 1.0f + k2;
    t = ((f32)(len_b * (weight * k0)) + (f32)(len_c * (k1 - (f32)(k0 * k2)))) / (k0 + k1);
    u = t + (f32)(-k2 * (len_b - len_c));
    src = &along_b;
    if (fn_1_DF6AC_dot(src, src) != 0.0f) {
        fn_80008BA8(&dir, src, sizeof(Vec3));
    } else {
        src = &along_c;
        if (fn_1_DF6AC_dot(src, src) != 0.0f) {
            fn_80008BA8(&dir, src, sizeof(Vec3));
        } else {
            fn_80008BEC(out_b, 0, sizeof(Vec3));
            fn_80008BEC(out_c, 0, sizeof(Vec3));
            return;
        }
    }
    lbl_8006D668( (void *)(Vec3 *)(&dir));
    psvec_scale(&dir, u, &along_b);
    psvec_scale(&dir, t, &along_c);
    psvec_add(&along_b, &side_b, out_b);
    psvec_add(&along_c, &side_c, out_c);
}

#pragma opt_dead_assignments reset
#pragma opt_common_subs reset
/* fzgx:end fn_1_DF6AC */

/* fzgx:begin fn_1_DFBBC */
/* local view of one physics object */

/* WARNING: compiler-diff device, not original code: opt_common_subs off; removal changes 64 disassembly lines (bg_for/fn_1_DFBBC.c) */
#pragma opt_common_subs off
/* WARNING: compiler-diff device, not original code: opt_dead_assignments off; removal changes 70 disassembly lines (bg_for/fn_1_DFBBC.c) */
#pragma opt_dead_assignments off

static inline void cross(Vec3 *a, Vec3 *b, Vec3 *out) {
    f32 ax;
    f32 ay;
    f32 az;
    f32 bx;
    f32 by;
    f32 bz;
    f32 x;
    f32 y;
    f32 z;

    ay = a->y;
    bz = b->z;
    az = a->z;
    bx = b->x;
    by = b->y;
    ax = a->x;

    y = az * bx;
    y -= ax * bz;
    z = ax * by;
    z -= ay * bx;
    x = ay * bz;
    x -= az * by;
    out->x = x;
    out->y = y;
    out->z = z;
}

static inline f32 dot(Vec3 *a, Vec3 *b) {
    f32 result;
    f32 ay;
    f32 az;
    f32 ax;
    f32 bx;
    f32 by;
    f32 bz;
    ax = a->x;
    bx = b->x;
    ay = a->y;
    by = b->y;
    az = a->z;
    bz = b->z;
    result = ax * bx;
    result += ay * by;
    result += az * bz;
    return result;
}

static inline void perp(Vec3 *a, Vec3 *b, Vec3 *out) {
    Vec3 *n = out;

    cross(a, b, out);
    cross(out, b, out);
    if (dot(out, out) > 0.0f) {
        lbl_8006D668( (void *)(Vec3 *)(n));
    }
}

static inline void flip(Vec3 *v) {
    psvec_scale(v, -1.0f, v);
}

static inline void split(Vec3 *a, Vec3 *b, Vec3 *along, Vec3 *side, f32 along_scale, f32 side_scale) {
    Vec3 pos;
    f32 c;
    f32 s;

    c = lbl_8006D534( (Vec3 *)(a), (Vec3 *)(b));
    s = lbl_8006D0B4(1.0f - (f32)(c * c));
    fn_80008BA8(along, b, sizeof(Vec3));
    lbl_8006D5F0( (Vec3 *)(along), (Vec3 *)(along), along_scale * c);
    fn_80008BA8(&pos, a, sizeof(Vec3));
    perp(&pos, b, side);
    if (!(dot(&pos, side) > 0.0f)) {
        flip(side);
    }
    psvec_scale(side, side_scale * s, side);
}

static inline f32 sqmag(Vec3 *v) {
    f32 r;
    f32 x = v->x;
    f32 y = v->y;
    f32 z = v->z;

    r = x * x;
    r += y * y;
    r += z * z;
    return r;
}

#define CLAMP(x, lo, hi) ((x) < (lo) ? (lo) : (x) > (hi) ? (hi) : (x))

static inline BOOL sweep(Vec3 *start, Vec3 *move, f32 radius, f32 *t) {
    f32 a;
    f32 b;
    f32 c;
    f32 disc;

    a = sqmag(move);
    if (a < 1.1920928955078125e-07f) {
        return FALSE;
    }
    c = sqmag(start) - (f32)(radius * radius);
    b = dot(start, move);
    disc = (f32)(b * b) - (f32)(a * c);
    if (disc < 0.0f) {
        return FALSE;
    }
    if (c <= 0.0f) {
        *t = 0.0f;
        return TRUE;
    }
    if (c + (b + (a + b)) > 0.0f) {
        if (b >= 0.0f) {
            return FALSE;
        }
        if (-b >= a) {
            return FALSE;
        }
    }
    *t = -(b + lbl_8006D0B4(disc)) / a;
    return TRUE;
}

/* to = from + dir * dist */
static inline void place(Vec3 *dir, Vec3 *from, Vec3 *to, f32 dist) {
    Vec3 ofs;
    lbl_8006D5F0( (Vec3 *)(dir), (Vec3 *)(&ofs), dist);
    psvec_add(from, &ofs, to);
}

/* moves a by dir * dist and b the opposite way */
static inline void separate(Vec3 *dir, Vec3 *a, Vec3 *b, f32 dist, f32 *back) {
    Vec3 ofs;
    lbl_8006D5F0( (Vec3 *)(dir), (Vec3 *)(&ofs), dist);
    psvec_add(a, &ofs, a);
    *back = -1.0f;
    psvec_scale(&ofs, *back, &ofs);
    psvec_add(b, &ofs, b);
}

/* Whether `me` may push `other` out of the way (the rule of bg_for.c's E1408_pushes). */
static inline void DFBBC_pushes(u64 me, u64 other, u32 *fixed) {
    if (((me & 0x80000) && !(other & 0x80000)) || (!(me & 0x40000) && (other & 0x40000))) {
        *fixed = 1;
    }
}

static inline void push_apart(CarBody *car, PhysObj *obj, Vec3 *d, Vec3 *obj_hit, Vec3 *car_hit, f32 radius) {
    f32 neg;
    u32 car_side;

    if ((obj->unk_138 & 0x40000) != 0) {
        car_side = ((u32)obj->unk_138 & 0x80000ULL) == 0 || ((u32)obj->unk_138 & 0x40000ULL) != 0;
        if (car_side == 1) {
            place(d, &obj->unk_54, &car->pos, 1.5f * radius);
        } else {
            separate(d, &obj->unk_54, &car->pos, -(0.01f * radius), &neg);
        }
        fn_80008BA8(d, d, sizeof(Vec3));
    } else if ((obj->unk_138 & 0x80000) != 0) {
        car_side = ((u32)obj->unk_138 & 0x80000ULL) != 0 || ((u32)obj->unk_138 & 0x40000ULL) == 0;
        if (car_side == 1) {
            place(d, &car->pos, &obj->unk_54, -(1.5f * radius));
        } else {
            separate(d, &obj->unk_54, &car->pos, -(0.01f * radius), &neg);
        }
        psvec_sub(&car->pos, &obj->unk_54, d);
    } else {
        fn_80008BA8(&obj->unk_54, obj_hit, sizeof(Vec3));
        fn_80008BA8(&car->pos, car_hit, sizeof(Vec3));
        {
            u64 lo3;
            u32 obj_fixed;
            u32 car_fixed;

            obj_fixed = 0;
            car_fixed = 0;
            lo3 = (u32)obj->unk_138;
            DFBBC_pushes(lo3, 0, &obj_fixed);
            DFBBC_pushes(0, lo3, &car_fixed);
            if (car_fixed == 1) {
                place(d, &obj->unk_54, &car->pos, 1.5f * radius);
            } else if (obj_fixed == 1) {
                place(d, &car->pos, &obj->unk_54, -(1.5f * radius));
            } else {
                separate(d, &obj->unk_54, &car->pos, -(0.01f * radius), &neg);
            }
        }
    }
}

static inline void push_out(CarBody *car, PhysObj *obj, Vec3 *d, Vec3 *obj_hit, Vec3 *car_hit, f32 radius) {
    if ((obj->unk_138 & 0x400) == 0) {
        push_apart(car, obj, d, obj_hit, car_hit, radius);
    }
}

s32 fn_1_DFBBC(CarBody *car, PhysObj *obj) {
    Vec3 out;
    Vec3 d;
    Vec3 car_hit;
    Vec3 obj_hit;
    Vec3 push;
    Vec3 along;
    Vec3 side;
    Vec3 rel_vel;
    Vec3 local;
    Vec3 move;
    Vec3 start;
    f32 t;
    f32 side_len;
    f32 len;
    f32 radius;
    f32 mass;
    f32 spin;
    s32 boost;
    u64 flags;
    u64 lo;

    mass = car->mass;
    flags = obj->unk_138;
    if ((flags & 0x10) != 0) {
        return 0;
    }
    if ((flags & 0x4000000) == 0) {
        s32 lap = obj->unk_100[0];
        if (*car->unk_49C->unk_90 > lap + 1 || *car->unk_49C->unk_90 < lap - 1) {
            return 0;
        }
    }
    boost = 0;
    if ((car->unk_0 & 8) && (flags & 0x400) != 0) {
        boost = 1;
    }
    radius = (f32)(0.99f * obj->unk_84 * obj->unk_F4.x) + (f32)(2.0f * (boost ? 2.0f : 1.0f));

    psvec_sub(&obj->unk_60, &car->unk_88, &start);
    psvec_sub(&obj->unk_54, &car->pos, &move);
    psvec_sub(&move, &start, &move);
    if (!sweep(&start, &move, radius, &t)) {
        return 0;
    }
    t = CLAMP(t, -0.0f, 1.0f);
    lbl_8006D5A4(&obj->unk_60, &obj->unk_54, &obj_hit, t);
    lbl_8006D5A4(&car->unk_88, &car->pos, &car_hit, t);
    psvec_sub(&car_hit, &obj_hit, &d);
    split(&d, (Vec3 *)&car->unk_1BC, &along, &side, radius, radius);
    len = lbl_8006D0B4(dot(&along, &along));
    side_len = lbl_8006D0B4(dot(&side, &side));
    psvec_scale(&side, (len + side_len) / side_len, &push);

    push_out(car, obj, &d, &obj_hit, &car_hit, radius);

    obj->unk_138 |= 0x80000000;
    obj->unk_144 = car;
    obj->unk_148 |= 1 << car->index;
    if ((obj->unk_138 & 0x400) != 0) {
        if ((car->unk_0 & 0x200) == 0) {
            obj->unk_138 |= 0x800000003ULL;
        }
        return 1;
    }
    if ((obj->unk_138 & 0x10000000000ULL) != 0) {
        obj->unk_C0 = lbl_801A66A0;
    } else {
        obj->unk_138 &= ~0x100000000ULL;
    }
    switch (obj->unk_A) {
    case 0:
        fn_1_A2D84(0xA9093200);
        break;
    case 3:
        if (car->unk_0 & 0x200) {
            fn_1_A3BD8(1, 0xA9090400);
        } else {
            fn_1_A3BD8(0, 0xA9090400);
        }
        break;
    case 2:
        if (car->unk_0 & 0x200) {
            fn_1_A3BD8(1, 0xA9093100);
        } else {
            fn_1_A3BD8(0, 0xA9093100);
        }
        break;
    }
    if ((obj->unk_138 & 0x800000) != 0) {
        return 0;
    }
    if ((obj->unk_138 & 0x4000000000ULL) != 0) {
        fn_1_DF6AC( (Vec3 *)(&push), (Vec3 *)(&obj->unk_44), (Vec3 *)(&car->vel), (Vec3 *)(&obj->unk_44), (Vec3 *)(&out), obj->unk_50, car->unk_17C / 216.0, obj->unk_1C,
                   mass, 1.0f, 0.0f);
    } else {
        fn_1_DF6AC( (Vec3 *)(&d), (Vec3 *)(&obj->unk_44), (Vec3 *)(&car->vel), (Vec3 *)(&obj->unk_44), (Vec3 *)(&out), obj->unk_50, car->unk_17C / 216.0, obj->unk_1C,
                   mass, 1.0f, 0.0f);
    }
    if ((obj->unk_138 & 0x200) != 0) {
        if ((obj->unk_138 & 0x8000000000ULL) != 0) {
            psvec_scale(&car->vel, 1.0f / mass, &rel_vel);
            psvec_sub(&rel_vel, &out, &rel_vel);
            fn_1_24F10(car, 5.0f * lbl_8006D0B4(sqmag(&rel_vel)));
        }
        psvec_scale(&out, mass, &car->vel);
        obj->unk_138 |= 0x40000000000ULL;
        fn_80008BA8(&obj->unk_170, &car->vel, sizeof(Vec3));
    } else {
        spin = 3.1415927410125732 * (4.0 * (car->unk_17C / 216.0)) / 60.0;
        lbl_8006DBAC(car->mtx);
        fn_8006E250( (void *)(Vec3 *)(&obj->unk_54), (void *)(Vec3 *)(&local));
        {
            f32 x = local.x;
            spin *= CLAMP(x, -1.0f, 1.0f);
        }
        obj->unk_6C.z = spin;
    }
    return 1;
}

#pragma opt_common_subs reset
#pragma opt_dead_assignments reset
/* fzgx:end fn_1_DFBBC */

/* fzgx:begin fn_1_E07B8 */
typedef struct {
    u32 unk_0;
    u8 pad_4[0x8];
} Entry;


/* WARNING: compiler-diff device, not original code: opt_propagation off; removal changes 122 disassembly lines (bg_for/fn_1_E07B8.c) */
#pragma opt_propagation off

static inline void fn_1_E07B8_cross(Vec3 *a, Vec3 *b, Vec3 *out) {
    f32 ax;
    f32 ay;
    f32 az;
    f32 bx;
    f32 by;
    f32 bz;
    f32 x;
    f32 y;
    f32 z;

    ay = a->y;
    bz = b->z;
    az = a->z;
    bx = b->x;
    by = b->y;
    ax = a->x;

    y = az * bx;
    y -= ax * bz;
    z = ax * by;
    z -= ay * bx;
    x = ay * bz;
    x -= az * by;
    out->x = x;
    out->y = y;
    out->z = z;
}

static inline f32 fn_1_E07B8_dot(Vec3 *a, Vec3 *b) {
    f32 result;
    f32 ay;
    f32 az;
    f32 ax;
    f32 bx;
    f32 by;
    f32 bz;
    ax = a->x;
    bx = b->x;
    ay = a->y;
    by = b->y;
    az = a->z;
    bz = b->z;
    result = ax * bx;
    result += ay * by;
    result += az * bz;
    return result;
}

static inline f32 fn_1_E07B8_len_sq(Vec3 *v) {
    f32 result;
    f32 x;
    f32 y;
    f32 z;
    x = v->x;
    y = v->y;
    z = v->z;
    result = x * x;
    result += y * y;
    result += z * z;
    return result;
}

static inline void fn_1_E07B8_perp(Vec3 *a, Vec3 *b, Vec3 *out) {
    Vec3 *n = out;
    fn_1_E07B8_cross(a, b, out);
    fn_1_E07B8_cross(out, b, out);
    if (fn_1_E07B8_len_sq(out) > 0.0f) {
        lbl_8006D668( (void *)(Vec3 *)(n));
    }
}

static inline BOOL clamp(Vec3 *v, f32 r) {
    Vec3 *p;
    if (r < 0.0f) {
        return FALSE;
    }
    p = v;
    if (fn_1_E07B8_len_sq(v) <= r * r) {
        fn_80008BEC(p, 0, sizeof(Vec3));
        return TRUE;
    }
    return FALSE;
}

/* a helper of its own for the -1.0 fn_1_E07B8_flip, as in fn_1_DDF80 / fn_1_DF6AC */
static inline void fn_1_E07B8_flip(Vec3 *v) {
    psvec_scale(v, -1.0f, v);
}

static inline void fn_1_E07B8_split(Vec3 *a, Vec3 *b, Vec3 *along, Vec3 *side, f32 along_scale, f32 side_scale, f32 c, f32 s) {
    Vec3 pos;

    fn_80008BA8(along, b, sizeof(Vec3));
    lbl_8006D5F0( (Vec3 *)(along), (Vec3 *)(along), along_scale * c);
    fn_80008BA8(&pos, a, sizeof(Vec3));
    fn_1_E07B8_perp(&pos, b, side);
    if (!(fn_1_E07B8_dot(&pos, side) > 0.0f)) {
        fn_1_E07B8_flip(side);
    }
    psvec_scale(side, side_scale * s, side);
}

/* fn_1_DE180's body, which retail inlines here three times; fn_1_E07B8_split is fn_1_DDF80's body (as in fn_1_DF6AC)
 * taking the precomputed fn_1_E07B8_dot and sqrt */
static inline void slide(PhysObj *obj, Vec3 *dir, f32 radius) {
    Vec3 push;
    Vec3 side;
    f32 s;
    f32 k;
    f32 dist;

    if ((obj->unk_138 & 0x8000) != 0) {
        return;
    }
    dist = lbl_8006D534( (Vec3 *)(&obj->unk_44), (Vec3 *)(dir));
    if (dist > 0.0f) {
        return;
    }
    s = lbl_8006D0B4(1.0f - (f32)(dist * dist));
    k = obj->unk_50;
    fn_1_E07B8_split(&obj->unk_44, dir, &push, &side, k * -obj->unk_18, k, dist, s);
    if (clamp(&push, radius) == TRUE) {
        obj->unk_138 |= 0x8000;
        if ((obj->unk_138 & 0x8000000) == 0) {
            obj->unk_138 |= 0x100000000ULL;
        }
    }
    psvec_add(&push, &side, &obj->unk_44);
    psvec_scale(&obj->unk_6C, 1.0f - obj->unk_20, &obj->unk_6C);
}

s32 fn_1_E07B8(PhysObj *obj) {
    Vec3 cur;
    Vec3 prev;
    Vec3 ofs;
    HitPoint hit;
    Vec3 push;
    f32 info;
    f32 t;
    f32 sc;
    f32 scale;
    void *p;
    s32 ret;
    s16 r;
    u32 now;
    u32 dt;

    ret = 0;
    if ((obj->unk_138 & 0x20) != 0) {
        return 0;
    }
    scale = 1.0099999904632568f * obj->unk_84;
    sc = scale * obj->unk_F4.y;
    fn_80008BA8(&cur, &obj->unk_54, sizeof(Vec3));
    fn_80008BA8(&prev, &obj->unk_60, sizeof(Vec3));
    fn_80008BA8(&ofs, &obj->unk_128, sizeof(Vec3));
    psvec_scale(&ofs, -sc, &ofs);
    psvec_add(&cur, &ofs, &cur);
    psvec_add(&prev, &ofs, &prev);
    p = ((void *)fn_1_14F04());
    obj->unk_100[0] = fn_1_20A5C( (Vec3 *)(&cur), &info);
    obj->unk_100[1] = obj->unk_100[2] = obj->unk_100[3] = obj->unk_100[0];
    switch (obj->unk_C) {
    case 1:
        if (obj->unk_100[0] >= 0 &&
            fn_1_15578(&cur, &prev, &t, &hit, 1, &obj->unk_100[0],
                       ((Entry *)lbl_1_bss_3BE0->unk_C)[obj->unk_100[0]].unk_0, 0, 0, 0) != 0) {
            fn_80008BA8(&obj->unk_11C, &hit, sizeof(Vec3));
            lbl_8006D668( (void *)(Vec3 *)(&obj->unk_11C));
            if ((obj->unk_138 & 0x10000) != 0) {
                fn_80008BA8(&obj->unk_128, &obj->unk_11C, sizeof(Vec3));
            }
            lbl_8006D5A4( (Vec3 *)(&prev), (Vec3 *)(&cur), (Vec3 *)(&obj->unk_110), t);
        }
        r = fn_1_DF2A4( (Vec3 *)(&obj->unk_60), (Vec3 *)(&obj->unk_54), (void *)(Vec3 *)(&obj->unk_C4), (Vec3 *)(&obj->unk_110), (Vec3 *)(&obj->unk_11C), (Vec3 *)(&push), (Vec3 *)(&obj->unk_88),
                       obj->unk_1A0 * obj->unk_F4.x, obj->unk_1A4 * obj->unk_F4.y);
        if (r != 0) {
            ret = 1;
            obj->unk_138 |= 0x40000000;
            if (r != 3) {
                obj->unk_138 |= 0x8000000;
            }
            psvec_add(&obj->unk_54, &push, &obj->unk_54);
            slide(obj, &obj->unk_11C, 0.05000000074505806f * obj->unk_18);
        }
        break;
    case 0:
    default:
        if (obj->unk_100[0] >= 0 &&
            fn_1_15578(&cur, &prev, &t, &hit, 5, &obj->unk_100[0],
                       ((Entry *)lbl_1_bss_3BE0->unk_C)[obj->unk_100[0]].unk_0, 0, 0, 0) != 0) {
            if ((*(u32 *)((u8 *)p + 0x118) & 4) != 0) {
                slide(obj, (Vec3 *)&hit, 0.05000000074505806f * obj->unk_18);
            }
            ret = 1;
            obj->unk_138 |= 0x40000000;
            fn_80008BA8(&obj->unk_11C, &hit, sizeof(Vec3));
            if ((obj->unk_138 & 0x10000) != 0) {
                fn_80008BA8(&obj->unk_128, &obj->unk_11C, sizeof(Vec3));
            }
            psvec_scale(&ofs, 1.0010000467300415f, &ofs);
            psvec_sub(&cur, &ofs, &cur);
            fn_80008BA8(&obj->unk_54, &cur, sizeof(Vec3));
            slide(obj, &obj->unk_11C, 0.05000000074505806f * obj->unk_18);
        }
        break;
    }
    if ((obj->unk_138 |= 0x10000000000ULL) != 0 && obj->unk_C0 != -1 && ret != 0) {
        now = lbl_801A66A0;
        dt = now - obj->unk_C0;
        if (dt < 360) {
            if (dt < 120) {
                obj->unk_C0 = now - (obj->unk_BC - 30);
            } else {
                obj->unk_C0 = now - (obj->unk_BC - 120);
            }
        }
    }
    /* Retail tests ret here (an unused cmpwi r30,0 before the return): the
     * original source had a final test of ret whose two paths compile to the
     * same code. */
    if (ret) {
        return ret;
    }
    return ret;
}

#pragma opt_propagation reset
/* fzgx:end fn_1_E07B8 */

/* fzgx:begin fn_1_E1408 */
#include "mathutil.h"
/* Earliest time t at which two moving spheres of combined radius r touch. */
/* WARNING: compiler-diff device, not original code: opt_lifetimes off; removal changes 38 disassembly lines (bg_for/fn_1_E1408.c) */
#pragma opt_lifetimes off
static inline s32 E1408_sweep(Vec3 *dp, Vec3 *dv, f32 r, f32 *t) {
    f32 B;
    f32 A;
    f32 C;
    f32 length;
    f32 u;
    f32 zero;
    f32 disc;
    f32 y = dp->y;
    f32 x = dp->x;
    f32 z = dp->z;

    A = x * x;
    A += y * y;
    A += z * z;
    if (A < 1.1920928955078125e-07f) {
        return 0;
    }

    {
        f32 v = dv->y;
        f32 w = dv->z;
        u = dv->x;
        length = mathutil_sum_of_sq_3(u, v, w);
        B = u * x;
        B += v * y;
        B += w * z;
        C = length - (f32)(r * r);
    }
    zero = 0.0f;
    disc = (f32)(B * B) - (f32)(A * C);
    if (disc < zero) {
        return 0;
    }
    if (C <= zero) {
        *t = zero;
        return 1;
    }
    if (C + (B + (A + B)) > zero) {
        if (B >= zero) {
            return 0;
        }
        if (-B >= A) {
            return 0;
        }
    }
    *t = -(B + lbl_8006D0B4(disc)) / A;
    return 1;
}

/* Whether `me` may push `other` out of the way. */

static inline u64 E1408_flags(u32 pb, u32 pa, u32 fb, u64 fa) {
    fa = (u32)fa;
    if (((fa & 0x80000) != 0 && ((u64)fb & 0x80000) == 0) || ((fa & 0x40000) == 0 && ((u64)fb & 0x40000) != 0)) {
        pa = 1;
    }
    if ((((u64)fb & 0x80000) != 0 && (fa & 0x80000) == 0) || (((u64)fb & 0x40000) == 0 && (fa & 0x40000) != 0)) {
        pb = 1;
    }
    return pb | ((u64)pa << 32);
}

static inline f32 fn_1_E1408_read_pointer(PhysObj * owner) { return owner->unk_F4.x; }
static inline void E1408_separate(Vec3 *a, Vec3 *b, Vec3 *delta, f32 scale) {
    psvec_add(a, delta, a);
    psvec_scale(delta, scale, delta);
    psvec_add(b, delta, b);
}
s32 fn_1_E1408(PhysObj *a, PhysObj *b) {
    Vec3 n;
    Vec3 dp;
    Vec3 dv;
    Vec3 t20;
    Vec3 t14;
    Vec3 t8;
    u32 pushA;
    u32 pushB;
    f32 r;
    f32 t;
    u64 fa;
    u64 fb;

    if ((a->unk_138 & 0x40) != 0 || (b->unk_138 & 0x40) != 0) {
        return 0;
    }
    if ((a->unk_140 & b->unk_140) == 0) {
        return 0;
    }

    psvec_sub(&a->unk_60, &b->unk_60, &dv);
    psvec_sub(&a->unk_54, &b->unk_54, &dp);
    psvec_sub(&dp, &dv, &dp);
    r = (f32)(0.99f * a->unk_84 * fn_1_E1408_read_pointer(a)) + (f32)(0.99f * b->unk_84 * fn_1_E1408_read_pointer(b));
    if (E1408_sweep(&dp, &dv, r, &t) == 0) {
        return 0;
    }

    lbl_8006D5A4( (Vec3 *)(void *)(&a->unk_60), (Vec3 *)(void *)(&a->unk_54), (Vec3 *)(void *)(&a->unk_54), t);
    lbl_8006D5A4( (Vec3 *)(void *)(&b->unk_60), (Vec3 *)(void *)(&b->unk_54), (Vec3 *)(void *)(&b->unk_54), t);
    psvec_sub(&b->unk_54, &a->unk_54, &n);

    fa = E1408_flags(0, 0, b->unk_138, (u64)(u32)a->unk_138);
    pushA = (fa >> 32);
    pushB = fa;

    if (pushB == 1) {
        lbl_8006D5F0( ((Vec3 *)(&n)), ((Vec3 *)(&t20)), 1.5f * r);
        psvec_add(&a->unk_54, &t20, &b->unk_54);
    } else if (pushA == 1) {
        lbl_8006D5F0( ((Vec3 *)(&n)), ((Vec3 *)(&t14)), -(1.5f * r));
        psvec_add(&b->unk_54, &t14, &a->unk_54);
    } else {
        lbl_8006D5F0( ((Vec3 *)(&n)), ((Vec3 *)(&t8)), -(0.01f * r));
        E1408_separate(&a->unk_54, &b->unk_54, &t8, -1.0f);
    }

    if ((a->unk_138 & 0x800000) != 0 || (b->unk_138 & 0x800000) != 0) {
        return 0;
    }
    fn_1_DF6AC( ((Vec3 *)(void *)(&n)), ((Vec3 *)(void *)(&a->unk_44)), ((Vec3 *)(void *)(&b->unk_44)), ((Vec3 *)(void *)(&a->unk_44)), ((Vec3 *)(void *)(&b->unk_44)), a->unk_50, b->unk_50, a->unk_1C,
               b->unk_1C, 0.5f * (a->unk_18 + b->unk_18), 0.0f);
    a->unk_138 |= 0x20000000;
    b->unk_138 |= 0x20000000;
    a->unk_144 = b;
    b->unk_144 = a;
    return 1;
}
#pragma opt_lifetimes reset
/* fzgx:end fn_1_E1408 */

/* fzgx:begin fn_1_E1934 */
struct PhysObj;


void fn_1_E1934(PhysObj *obj, PhysObj *base, s16 limit) {
    s16 index;

    if ((obj->unk_138 & 0x40) != 0) {
        return;
    }

    if (obj->unk_A != base->unk_A) {
        index = 0;
    } else {
        index = obj->unk_8 + 1;
    }

    while (index < limit) {
        fn_1_E1408( obj, &base[index]);
        index++;
    }
}
/* fzgx:end fn_1_E1934 */

/* fzgx:begin fn_1_E1A00 */
void fn_1_E1A00(PhysObj *obj, u8 *str) {
    while (*str != 0) {
        switch (*str) {
        case 0x65:
            fn_1_E5970(obj, (0.899999976f));
            break;
        case 0x6D:
            fn_1_E5978(obj, (1.0f));
            break;
        case 0x75:
            fn_1_E5980(obj, (0.5f));
            break;
        case 0x6B:
            fn_1_E5AD8(obj, (1.0f));
            break;
        case 0x46:
            fn_1_E5A0C(obj, 0);
            break;
        case 0x61:
            fn_1_E5A50(obj, 0);
            break;
        case 0x76:
            fn_1_E57FC(obj, 0);
            break;
        case 0x70:
            fn_1_E5988(obj, 0);
            if ((obj->unk_138 & 0x800) == 0 && (obj->unk_138 & 3) == 0) {
                f32 ten = (10.0f);

                obj->unk_54.y = ten;
                obj->unk_54.z = ten * obj->unk_8;
                obj->unk_54.x = (3.0f) * obj->unk_A;
                fn_80008BA8(&obj->unk_60, &obj->unk_54, 12);
            }
            break;
        case 0x77:
            fn_1_E5A94(obj, 0);
            break;
        case 0x72:
            fn_1_E5840(obj, 0);
            break;
        case 0x6E:
            fn_1_E58CC(obj, 0);
            break;
        case 0x66:
            obj->unk_138 = 0;
            break;
        case 0x73:
            fn_1_E5884(obj, 0);
            break;
        case 0x74:
            fn_1_E57F4(obj, (1.0f));
            break;
        case 0x54:
            obj->unk_154 = 0;
            obj->unk_158 = 0;
            obj->unk_15C = 0;
            break;
        }
        str++;
    }
}
/* fzgx:end fn_1_E1A00 */

/* fzgx:begin fn_1_E1C10 */
typedef struct {
    u8 pad_0[0x8];
    s16 unk_8;
    s16 unk_A;
    u8 pad_C[0x19C];
} Elem1A8;



void fn_1_E1C10(void) {
    s16 fzgx_value_;
    s16 kind;
    struct { s16 value; } i;
    s16 count;
    struct { Elem1A8 * value; } cursor;
    Elem1A8 *ptr;
    s16 *fzgx_value;

    count = lbl_1_bss_7AE8C;
    ptr = (Elem1A8 *)lbl_1_bss_7AE88;
    if ((count != 0) && (ptr == 0)) {
        ptr = (Elem1A8 *)fn_1_4630(lbl_801A6410, (count * 0x1A8),
                                   (((u8 *)&lbl_1_data_3DDB4)), 0x7b7);
        cursor.value = ptr;
        i.value = 0;
        kind = 0;
        while (i.value < count) {
            cursor.value->unk_A = kind;
            cursor.value->unk_8 = i.value;
            i.value++;
            cursor.value++;
        }
    }
    lbl_1_bss_7AE88 = (u32)ptr;

    count = lbl_1_bss_7AE94;
    ptr = (Elem1A8 *)lbl_1_bss_7AE90;
    if ((count != 0) && (ptr == 0)) {
        ptr = (Elem1A8 *)fn_1_4630(lbl_801A6410, (count * 0x1A8),
                                   (((u8 *)&lbl_1_data_3DDB4)), 0x7b7);
        cursor.value = ptr;
        i.value = 0;
        kind = 1;
        while (i.value < count) {
            cursor.value->unk_A = kind;
            fzgx_value_ = i.value;
            cursor.value->unk_8 = fzgx_value_;
            i.value++;
            cursor.value++;
        }
    }
    lbl_1_bss_7AE90 = (u32)ptr;

    count = lbl_1_bss_7AE9C;
    ptr = (Elem1A8 *)lbl_1_bss_7AE98;
    if ((count != 0) && (ptr == 0)) {
        ptr = (Elem1A8 *)fn_1_4630(lbl_801A6410, (count * 0x1A8),
                                   (((u8 *)&lbl_1_data_3DDB4)), 0x7b7);
        cursor.value = ptr;
        i.value = 0;
        kind = 2;
        while (i.value < count) {
            cursor.value->unk_A = kind;
            cursor.value->unk_8 = i.value;
            i.value++;
            cursor.value++;
        }
    }
    lbl_1_bss_7AE98 = (u32)ptr;

    count = lbl_1_bss_7AEA4;
    ptr = (Elem1A8 *)lbl_1_bss_7AEA0;
    if ((count != 0) && (ptr == 0)) {
        ptr = (Elem1A8 *)fn_1_4630(lbl_801A6410, (count * 0x1A8),
                                   (((u8 *)&lbl_1_data_3DDB4)), 0x7b7);
        cursor.value = ptr;
        i.value = 0;
        kind = 3;
        while (i.value < count) {
            fzgx_value = &(cursor.value->unk_A);
            *fzgx_value = kind;
            cursor.value->unk_8 = i.value;
            i.value++;
            cursor.value++;
        }
    }
    lbl_1_bss_7AEA0 = (u32)ptr;

    count = lbl_1_bss_7AEAC;
    ptr = (Elem1A8 *)lbl_1_bss_7AEA8;
    if ((count != 0) && (ptr == 0)) {
        ptr = (Elem1A8 *)fn_1_4630(lbl_801A6410, (count * 0x1A8),
                                   (((u8 *)&lbl_1_data_3DDB4)), 0x7b7);
        cursor.value = ptr;
        i.value = 0;
        kind = 4;
        while (i.value < count) {
            cursor.value->unk_A = kind;
            cursor.value->unk_8 = i.value;
            i.value++;
            cursor.value++;
        }
    }
    lbl_1_bss_7AEA8 = (u32)ptr;

    count = lbl_1_bss_7AEB4;
    ptr = (Elem1A8 *)lbl_1_bss_7AEB0;
    if ((count != 0) && (ptr == 0)) {
        ptr = (Elem1A8 *)fn_1_4630(lbl_801A6410, (count * 0x1A8),
                                   (((u8 *)&lbl_1_data_3DDB4)), 0x7b7);
        cursor.value = ptr;
        i.value = 0;
        kind = 5;
        while (i.value < count) {
            cursor.value->unk_A = kind;
            cursor.value->unk_8 = i.value;
            i.value++;
            cursor.value++;
        }
    }
    lbl_1_bss_7AEB0 = (u32)ptr;
}
/* fzgx:end fn_1_E1C10 */

/* fzgx:begin fn_1_E1E9C */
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
u32 unk_28;
u32 unk_2C;
u32 unk_30;
u32 unk_34;
u8 unk_38;
u8 unk_39;
u8 unk_3A;
u8 unk_3B;
u32 unk_3C;
u32 unk_40;
u32 unk_44;
u32 unk_48;
u32 unk_4C;
u32 unk_50;
u32 unk_54;
u16 unk_58;
u16 unk_5A;
u8 unk_5C;
u8 unk_5D;
u8 unk_5E;
u8 pad_5F[0x1];
u32 unk_60;
u8 pad_64[0x10];
u32 unk_74;
u8 pad_78[0xC];
u32 unk_84;
u32 unk_88;
u8 pad_8C[0x4];
u32 unk_90;
u8 pad_94[0x18];
u32 unk_AC;
u32 unk_B0;
u32 unk_B4;
u32 unk_B8;
u32 unk_BC;
u32 unk_C0;
u32 unk_C4;
u32 unk_C8;
u32 unk_CC;
u32 unk_D0;
u32 unk_D4;
u32 unk_D8;
u32 unk_DC;
u32 unk_E0;
u32 unk_E4;
u32 unk_E8;
u32 unk_EC;
u32 unk_F0;
u32 unk_F4;
u32 unk_F8;
u8 pad_FC[0x8];
u32 unk_104;
u8 pad_108[0xC];
u32 unk_114;
u32 unk_118;
u32 unk_11C;
u32 unk_120;
u32 unk_124;
u8 pad_128[0x24];
u32 unk_14C;
u32 unk_150;
u32 unk_154;
u32 unk_158;
u32 unk_15C;
u32 unk_160;
u32 unk_164;
u32 unk_168;
u32 unk_16C;
u32 unk_170;
u32 unk_174;
u32 unk_178;
u32 unk_17C;
u32 unk_180;
u32 unk_184;
u32 unk_188;
u32 unk_18C;
u32 unk_190;
u32 unk_194;
u32 unk_198;
u8 pad_19C[0x50];
u32 unk_1EC;
u32 unk_1F0;
u32 unk_1F4;
u32 unk_1F8;
u32 unk_1FC;
u32 unk_200;
u32 unk_204;
u32 unk_208;
u32 unk_20C;
u32 unk_210;
u32 unk_214;
u32 unk_218;
u32 unk_21C;
u32 unk_220;
u32 unk_224;
u32 unk_228;
u32 unk_22C;
u32 unk_230;
u32 unk_234;
u32 unk_238;
u8 pad_23C[0xC8];
f32 unk_304;
u8 pad_308[0xFC];
f32 unk_404;
u8 pad_408[0x1C];
u32 unk_424;
u32 unk_428;
u32 unk_42C;
f32 unk_430;
u8 pad_434[0x28C];
f32 unk_6C0;
u8 pad_6C4[0x8];
u32 unk_6CC;
u32 unk_6D0;
u32 unk_6D4;
u32 unk_6D8;
u8 pad_6DC[0x4];
u32 unk_6E0;
u8 pad_6E4[0x2BC];
u32 unk_9A0;
u32 unk_9A4;
u32 unk_9A8;
u32 unk_9AC;
u32 unk_9B0;
u32 unk_9B4;
u32 unk_9B8;
u32 unk_9BC;
u8 pad_9C0[0x130];
f32 unk_AF0;
u8 pad_AF4[0xE0];
u32 unk_BD4;
u32 unk_BD8;
u8 pad_BDC[0x528];
u32 unk_1104;
u32 unk_1108;
u8 pad_110C[0x4];
u32 unk_1110;
u8 pad_1114[0x470];
u32 unk_1584;
u32 unk_1588;
u8 pad_158C[0x320];
u32 unk_18AC;
u8 pad_18B0[0x3A8];
u32 unk_1C58;
u32 unk_1C5C;
u8 pad_1C60[0x5FC];
u32 unk_225C;
u32 unk_2260;
u8 pad_2264[0x4C0];
u32 unk_2724;
} fn_1_E1E9C_Obj_1_data_2A7E0_At3C;
typedef struct {
s16 unk_0;
u8 unk_2;
u8 pad_3[0x11];
u32 unk_14;
u8 pad_18[0x4];
f32 unk_1C;
u8 pad_20[0xC];
u32 unk_2C;
u8 pad_30[0x4];
u32 unk_34;
u32 unk_38;
fn_1_E1E9C_Obj_1_data_2A7E0_At3C *unk_3C;
u8 pad_40[0x8];
u32 unk_48;
u32 unk_4C;
u32 unk_50;
u32 unk_54;
u32 unk_58;
u32 unk_5C;
u32 unk_60;
u32 unk_64;
u32 unk_68;
u32 unk_6C;
u8 unk_70;
u8 pad_71[0x3];
u32 unk_74;
u32 unk_78;
u32 unk_7C;
u32 unk_80;
u8 pad_84[0x4];
u32 unk_88;
u32 unk_8C;
u8 pad_90[0xC];
f32 unk_9C;
u16 unk_A0;
u8 pad_A2[0x56];
} fn_1_E1E9C_Obj_1_data_2A7E0;


typedef struct {
u32 unk_0;
f32 unk_4;
u32 unk_8;
u32 unk_C;
u8 pad_10[0x4];
u32 unk_14;
u32 unk_18;
u32 unk_1C;
u8 pad_20[0x4];
u32 unk_24;
u8 pad_28[0x4];
u32 unk_2C;
u8 pad_30[0xC];
u32 unk_3C;
u8 pad_40[0x4];
u32 unk_44;
u32 unk_48;
u32 unk_4C;
u32 unk_50;
u32 unk_54;
u8 pad_58[0x4];
u32 unk_5C;
u32 unk_60;
u32 unk_64;
u32 unk_68;
u32 unk_6C;
u32 unk_70;
u32 unk_74;
u32 unk_78;
u8 pad_7C[0x1];
u8 unk_7D;
u8 pad_7E[0x2];
u32 unk_80;
u32 unk_84;
u32 unk_88;
u32 unk_8C;
u32 unk_90;
u32 unk_94;
u32 unk_98;
u32 unk_9C;
u32 unk_A0;
u32 unk_A4;
u32 unk_A8;
u32 unk_AC;
u32 unk_B0;
u32 unk_B4;
u32 unk_B8;
u32 unk_BC;
f32 unk_C0;
f32 unk_C4;
f32 unk_C8;
f32 unk_CC;
u32 unk_D0;
u32 unk_D4;
} fn_1_E1E9C_Obj_1_bss_3BE0_Target;






typedef struct {
u32 flags;
void *name;
} PhysEntryInfo;
typedef struct {
u32 flags;
u8 pad_4[0x4];
PhysEntryInfo *info;
} fn_1_E1E9C_PhysEntry;
void fn_1_E1E9C(PhysObj *obj) {
char buf[0x20];
const char * strtab;
s16 result;
fn_1_E1E9C_Obj_1_data_2A7E0_At3C *state;
s32 i;
fn_1_E1E9C_PhysEntry *entry;
s16 j;
state = ((fn_1_E1E9C_Obj_1_data_2A7E0 *)&lbl_1_data_2A7E0)->unk_3C;
strtab = (const char *)&lbl_1_data_3DC98;
if ((obj->unk_138 & 0x2000000ULL) != 0) {
switch ((((u8 *)&lbl_1_data_2B0D4))[fn_1_7B054()]) {
case 1:
switch (obj->unk_A) {
case 1:
result = state->unk_0;
break;
default:
result = -1;
break;
}
break;
case 13:
switch (obj->unk_A) {
case 4:
result = state->unk_0;
break;
default:
result = -1;
break;
}
break;
case 6:
switch (obj->unk_A) {
case 5:
result = (s16)*(u32 *)((u8 *)state + 0xFD64);
break;
default:
result = -1;
break;
}
break;
default:
result = -1;
break;
}
if (result == -1) {
switch (obj->unk_A) {
case 1:
result = lbl_1_bss_85288[0];
break;
case 5:
result = lbl_1_bss_85288[1];
break;
default:
result = -1;
break;
}
}
if (result == -1) {
obj->unk_10[0] = -1;
obj->unk_10[1] = -1;
obj->unk_10[2] = -1;
obj->unk_10[3] = -1;
switch (obj->unk_A) {
case 5:
strcpy(buf, strtab + 0x124);
for (i = 0; i < (s32)((fn_1_E1E9C_Obj_1_bss_3BE0_Target *)lbl_1_bss_3BE0)->unk_48; i++) { if (fn_8006FC5C((*(fn_1_E1E9C_PhysEntry **)(((fn_1_E1E9C_Obj_1_bss_3BE0_Target *)lbl_1_bss_3BE0)->unk_54 + i * 0x40 + 8))->info->name, buf, strlen(buf))) { result = i; break; } } ;
strcpy(buf, strtab + 0x134);
for (i = 0; i < (s32)((fn_1_E1E9C_Obj_1_bss_3BE0_Target *)lbl_1_bss_3BE0)->unk_48; i++) { if (fn_8006FC5C((*(fn_1_E1E9C_PhysEntry **)(((fn_1_E1E9C_Obj_1_bss_3BE0_Target *)lbl_1_bss_3BE0)->unk_54 + i * 0x40 + 8))->info->name, buf, strlen(buf))) { obj->unk_10[0] = i; break; } } ;
strcpy(buf, strtab + 0x14C);
for (i = 0; i < (s32)((fn_1_E1E9C_Obj_1_bss_3BE0_Target *)lbl_1_bss_3BE0)->unk_48; i++) { if (fn_8006FC5C((*(fn_1_E1E9C_PhysEntry **)(((fn_1_E1E9C_Obj_1_bss_3BE0_Target *)lbl_1_bss_3BE0)->unk_54 + i * 0x40 + 8))->info->name, buf, strlen(buf))) { obj->unk_10[1] = i; break; } } ;
strcpy(buf, strtab + 0x164);
for (i = 0; i < (s32)((fn_1_E1E9C_Obj_1_bss_3BE0_Target *)lbl_1_bss_3BE0)->unk_48; i++) { if (fn_8006FC5C((*(fn_1_E1E9C_PhysEntry **)(((fn_1_E1E9C_Obj_1_bss_3BE0_Target *)lbl_1_bss_3BE0)->unk_54 + i * 0x40 + 8))->info->name, buf, strlen(buf))) { obj->unk_10[2] = i; break; } } ;
break;
case 1:
strcpy(buf, strtab + 0x17C);
for (i = 0; i < (s32)((fn_1_E1E9C_Obj_1_bss_3BE0_Target *)lbl_1_bss_3BE0)->unk_48; i++) { if (fn_8006FC5C((*(fn_1_E1E9C_PhysEntry **)(((fn_1_E1E9C_Obj_1_bss_3BE0_Target *)lbl_1_bss_3BE0)->unk_54 + i * 0x40 + 8))->info->name, buf, strlen(buf))) { result = i; break; } } ;
strcpy(buf, strtab + 0x180);
for (i = 0; i < (s32)((fn_1_E1E9C_Obj_1_bss_3BE0_Target *)lbl_1_bss_3BE0)->unk_48; i++) { if (fn_8006FC5C((*(fn_1_E1E9C_PhysEntry **)(((fn_1_E1E9C_Obj_1_bss_3BE0_Target *)lbl_1_bss_3BE0)->unk_54 + i * 0x40 + 8))->info->name, buf, strlen(buf))) { obj->unk_10[0] = i; break; } } ;
strcpy(buf, strtab + 0x18C);
for (i = 0; i < (s32)((fn_1_E1E9C_Obj_1_bss_3BE0_Target *)lbl_1_bss_3BE0)->unk_48; i++) { if (fn_8006FC5C((*(fn_1_E1E9C_PhysEntry **)(((fn_1_E1E9C_Obj_1_bss_3BE0_Target *)lbl_1_bss_3BE0)->unk_54 + i * 0x40 + 8))->info->name, buf, strlen(buf))) { obj->unk_10[1] = i; break; } } ;
strcpy(buf, strtab + 0x198);
for (i = 0; i < (s32)((fn_1_E1E9C_Obj_1_bss_3BE0_Target *)lbl_1_bss_3BE0)->unk_48; i++) { if (fn_8006FC5C((*(fn_1_E1E9C_PhysEntry **)(((fn_1_E1E9C_Obj_1_bss_3BE0_Target *)lbl_1_bss_3BE0)->unk_54 + i * 0x40 + 8))->info->name, buf, strlen(buf))) { obj->unk_10[2] = i; break; } } ;
break;
case 4:
strcpy(buf, strtab + 0x20);
for (i = 0; i < (s32)((fn_1_E1E9C_Obj_1_bss_3BE0_Target *)lbl_1_bss_3BE0)->unk_48; i++) { if (fn_8006FC5C((*(fn_1_E1E9C_PhysEntry **)(((fn_1_E1E9C_Obj_1_bss_3BE0_Target *)lbl_1_bss_3BE0)->unk_54 + i * 0x40 + 8))->info->name, buf, strlen(buf))) { result = i; break; } } ;
break;
}
}
if (result == -1) {
obj->unk_138 &= ~0x2000000ULL;
} else {
obj->unk_E = result;
entry = (fn_1_E1E9C_PhysEntry *)(((fn_1_E1E9C_Obj_1_bss_3BE0_Target *)lbl_1_bss_3BE0)->unk_54 + (obj->unk_E << 6));
switch (obj->unk_A) {
case 4:
entry->info->flags |= 0x20;
break;
}
entry->flags |= 0x80000000;
for (j = 0; j < 4; j++) {
if (obj->unk_10[j] != -1) {
*(u32 *)(((fn_1_E1E9C_Obj_1_bss_3BE0_Target *)lbl_1_bss_3BE0)->unk_54 + (obj->unk_10[j] << 6)) |= 0x80000000;
}
}
}
}
}
/* fzgx:end fn_1_E1E9C */

/* fzgx:begin fn_1_E252C */
void fn_1_E252C(s16 arg0, s16 arg1, PhysObj * arg2) {
    s16 v0;
    f32 unk_1;
    f32 v21;
    f32 v22;
    f32 v23;
    f32 v24;
    f32 v25;
    f32 v29;
    f32 v30;
    f32 v31;
    f32 v32;
    f32 v33;
    u32 v36;
    u32 v38;
    s32 v40;
    f32 v42;
    f32 v48;
    f32 v49;
    f32 v50;
    f32 v51;
    struct { u32 a[6]; } loc_8 = {{0x3FE00000, 0x40F00000, 0x3F800000, 0x3F800000, 0x3F800000, 0x40A00000}};
    /* frame */
    Sig_fn_1_E86FC_StringValueTable * t0;
    u32 t1;
    u32 t2;
    Sig_fn_1_E86FC_StringValueTable * t3;
    u32 t4;
    u32 t5;
    /* 2 instruction(s) not lifted: see the ??? markers */
    v0 = arg0;
    unk_1 = ((f32 *)loc_8.a)[arg2->unk_A];
    arg2->unk_84 = unk_1;
    arg2->unk_140 = (1 << arg2->unk_A);
    switch (v0) {
    case 0: {
    arg2->unk_C = 0;
    arg2->unk_1A0 = arg2->unk_84;
    arg2->unk_1A4 = 2.0f * arg2->unk_84;
    arg2->unk_18 = 0.5f;
    arg2->unk_1C = 1.0f;
    arg2->unk_20 = 0.9f;
    arg2->unk_24 = 0.8f;
    arg2->unk_28 = 0.0016666667f;
    arg2->unk_0 = 0;
    arg2->unk_138 |= 0x10000;
    arg2->unk_138 |= 0x80000;
    arg2->unk_138 |= 64;
    arg2->unk_138 |= 0x20000000000ULL;
    arg2->unk_138 |= 0x10000000000ULL;
    arg2->unk_BC = 600;
    arg2->unk_C0 = -1;
    break; }
    case 1: {
    arg2->unk_C = 0;
    arg2->unk_18 = 0.3f;
    arg2->unk_1C = 1.0f;
    arg2->unk_20 = 0.5f;
    arg2->unk_24 = 0.5f;
    arg2->unk_28 = 0.016666668f;
    arg2->unk_0 = 0;
    arg2->unk_138 |= 1024;
    arg2->unk_138 |= 8;
    arg2->unk_138 |= 64;
    arg2->unk_138 |= 32;
    arg2->unk_138 |= 16777216;
    arg2->unk_138 |= 33554432;
    arg2->unk_138 |= 256;
    break; }
    case 2: {
    v21 = 0.1f;
    arg2->unk_C = 0;
    v22 = 10000000.0f;
    arg2->unk_18 = v21;
    v23 = 0.9f;
    arg2->unk_1C = v22;
    v24 = 0.8f;
    arg2->unk_20 = v23;
    v25 = 0.0016666667f;
    arg2->unk_24 = v24;
    arg2->unk_28 = v25;
    t0 = (Sig_fn_1_E86FC_StringValueTable *)(((Sig_fn_1_E86FC_StringValueTable *)fn_1_7B064()));
    t1 = fn_1_E86FC( (StringValueTable*)((Sig_fn_1_E86FC_StringValueTable *)t0), (const char *)&lbl_1_data_3DE3C);
    arg2->unk_0 = t1;
    if (t1 == 0) {
    t2 = fn_1_E86FC( (StringValueTable*)((Sig_fn_1_E86FC_StringValueTable *)lbl_1_bss_384B4.unk_0), (const char *)&lbl_1_data_3DE3C);
    arg2->unk_0 = t2;
    if (t2 == 0) {
    arg2->unk_0 = 0;
    }
    }
    psvec_scale(&arg2->unk_F4, 1.0f, &arg2->unk_F4);
    arg2->unk_138 |= 0x10000;
    arg2->unk_138 |= 512;
    arg2->unk_138 |= 0x40000;
    arg2->unk_138 |= 8;
    arg2->unk_138 |= 64;
    arg2->unk_138 |= 32;
    arg2->unk_138 |= 8192;
    arg2->unk_138 |= 16ULL << 32;
    arg2->unk_138 |= 64ULL << 32;
    arg2->unk_138 |= 128ULL << 32;
    arg2->unk_138 |= 2048ULL << 32;
    arg2->unk_138 |= 32ULL << 32;
    break; }
    case 3: {
    v29 = 0.1f;
    arg2->unk_C = 0;
    v30 = 5000000.0f;
    arg2->unk_18 = v29;
    v31 = 0.9f;
    arg2->unk_1C = v30;
    v32 = 0.8f;
    arg2->unk_20 = v31;
    v33 = 0.0016666667f;
    arg2->unk_24 = v32;
    arg2->unk_28 = v33;
    t3 = (Sig_fn_1_E86FC_StringValueTable *)(((Sig_fn_1_E86FC_StringValueTable *)fn_1_7B064()));
    t4 = fn_1_E86FC( (StringValueTable*)((Sig_fn_1_E86FC_StringValueTable *)t3), (const char *)&lbl_1_data_3DE3C);
    arg2->unk_0 = t4;
    if (t4 == 0) {
    t5 = fn_1_E86FC( (StringValueTable*)((Sig_fn_1_E86FC_StringValueTable *)lbl_1_bss_384B4.unk_0), (const char *)&lbl_1_data_3DE3C);
    arg2->unk_0 = t5;
    if (t5 == 0) {
    arg2->unk_0 = 0;
    }
    }
    psvec_scale(&arg2->unk_F4, 1.0f, &arg2->unk_F4);
    arg2->unk_138 |= 65536;
    arg2->unk_138 |= 512;
    arg2->unk_138 |= 262144;
    arg2->unk_138 |= 8;
    arg2->unk_138 |= 64;
    arg2->unk_138 |= 32;
    arg2->unk_138 |= 8192;
    arg2->unk_138 |= 16ULL << 32;
    arg2->unk_138 |= 2048ULL << 32;
    break; }
    case 4: {
    arg2->unk_C = 0;

    v36 = (*((struct fn_1_E252C_lbl_801A63C0 *)&lbl_801A63C0)).unk_0 * 0x676A4B6B + 13259;
    v38 = (v36 >> 16) & 0x7FFF;
    (*((struct fn_1_E252C_lbl_801A63C0 *)&lbl_801A63C0)).unk_0 = v36;
    v40 = (s32)v38 % 6;
    v42 = v40;
    arg2->unk_18 = 0.5f + v42 / 10.0f;
    arg2->unk_1C = 100.0f;
    arg2->unk_20 = 0.9f;
    arg2->unk_24 = 0.8f;
    arg2->unk_28 = 0.0016666667f;
    arg2->unk_0 = 0;
    arg2->unk_138 |= 524288;
    arg2->unk_138 |= 64;
    arg2->unk_138 |= 32;
    arg2->unk_138 |= 33554432;
    arg2->unk_138 |= 67108864;
    arg2->unk_138 |= 2ULL << 32;
    break; }
    case 5: {
    v48 = 0.3f;
    arg2->unk_C = 0;
    v49 = 1.0f;
    arg2->unk_18 = v48;
    v50 = 0.5f;
    arg2->unk_1C = v49;
    v51 = 0.016666668f;
    arg2->unk_20 = v50;
    arg2->unk_24 = v50;
    arg2->unk_28 = v51;
    arg2->unk_0 = 0;
    arg2->unk_138 |= 1024;
    arg2->unk_138 |= 8;
    arg2->unk_138 |= 64;
    arg2->unk_138 |= 32;
    arg2->unk_138 |= 33554432;
    arg2->unk_138 |= 256;
    }
    }
    fn_1_E1E9C(arg2);
}
/* fzgx:end fn_1_E252C */

/* fzgx:begin fn_1_E2AE8 */
/* WARNING: compiler-diff device, not original code: pool primer. fn_1_E2AE8 copies a {0, 1, 0} vector and an 80-entry s16
 * table out of the literal pool at 0x140..0x1EB through lbl_1_rodata_6780; no aggregate in this TU creates them yet
 * (a block-scope initializer in the loop reproduces the bytes but changes the FPR assignment of two callee-saved values). */
#pragma section code_type ".fzgxpool"
static const u32 fzgx_phys_pool_table_140[43] = {0x00000000, 0x3F800000, 0x00000000, 0x01060002, 0x005800A6, 0x005800A6, 0x005800A6, 0x005800A6, 0x005800A6, 0x005800A6, 0x005800A6, 0x005800A6, 0x00FE0001, 0x005800A6, 0x005800A6, 0x005800A7, 0x005800A7, 0x005800A7, 0x005800A7, 0x005800A7, 0x005800A7, 0x005A00A8, 0x005C00A8, 0x01000002, 0x005F00A8, 0x005C00A8, 0x00FE0000, 0x00FE0000, 0x00FE0000, 0x00FE0000, 0x00FE0000, 0x00FE0000, 0x00FE0000, 0x00FE0000, 0x00FE0000, 0x00FE0000, 0x01020002, 0x00020103, 0x00FE0001, 0x00FE0001, 0x00FE0001, 0x00FE0001, 0x00FE0001};  /* fzgx-allow: A1 retail pool bytes */
static void fzgx_phys_pool_keep_140(void) { const u32 *volatile cp; cp = fzgx_phys_pool_table_140; }  /* fzgx-allow: S2 pool primer sink */
#pragma section code_type ".text"

typedef struct {
    u8 pad_00[0x54];
    Vec3 v_54;
    Vec3 v_60;
    u8 pad_6c[0x18];
    f32 f_84;
    u8 pad_88[0x18];
    Vec3 v_a0;
    u32 u_ac;
    u32 u_b0;
    u32 u_b4;
    u32 u_b8;
    u8 pad_bc[0x44];
    s32 s_100;
    s32 s_104;
    s32 s_108;
    s32 s_10c;
    u8 pad_110[0xC];
    Vec3 v_11c;
    Vec3 v_128;
    u8 pad_134[4];
    u64 flags;
    u32 u_140;
    u8 pad_144[0x64];
} fn_1_E2AE8_Obj;

typedef struct {
    s16 a[80];
} Arr80;

typedef struct {
    f32 f0;
    u8 pad_04[0x30];
    f32 f34;
    u8 pad_38[0x108];
    Vec3 pv;
    Arr80 pa;
} PoolType;


static inline f32 fn_1_E2AE8_read_pointer(PoolType * owner) { return owner->f0; }
#pragma opt_dead_assignments off
static inline void fn_1_E2AE8_call_fn_1_17920(u32 a0, u32 a1, f32 a2) { fn_1_17920(a0, a2, (void *)(u32)(a1)); }
void fn_1_E2AE8(void) {
    PoolType *pool;
    s16 n;
    fn_1_E2AE8_Obj *obj;
    Arr80 arr;
    s16 j;
    u8 *str;
    fn_1_E2AE8_Obj *list;
    s16 i;
    Vec3 lv;
    s16 *p;
    s16 k;
    Vec3 vtmp;
    f32 ftmp;
    s32 a;
    s32 b;
    s32 c;

    pool = (PoolType *)((f32 *)&lbl_1_rodata_6780);
    for (i = 0; i < 6; i++) {
        n = fn_1_E5430(i);
        list = (fn_1_E2AE8_Obj *)fn_1_E54A8(i, 0);
        str = fn_1_14F04() + 0x45c;
        obj = list;
        for (j = 0; j < n; ) {
            a = ((u32)fn_1_20A5C( (Vec3 *)(void *)(&obj->v_54.x), (f32 *)(void *)(&ftmp)));
            obj->s_100 = a;
            obj->u_ac = a;
            b = obj->u_ac;
            obj->u_b8 = b;
            obj->u_b4 = b;
            obj->u_b0 = b;
            c = obj->s_100;
            obj->s_10c = c;
            obj->s_108 = c;
            obj->s_104 = c;
            if ((obj->flags & 0x10000ULL) != 0) {
                fn_1_E2AE8_call_fn_1_17920(obj->s_100, 0, ftmp);
                fn_80008BA8(&obj->v_128.x, str, 12);
                lbl_8006D668(&obj->v_128.x);
                fn_80008BA8(&obj->v_a0.x, &obj->v_128.x, 12);
            }
            j++;
            obj = (fn_1_E2AE8_Obj *)((u8 *)obj + 0x1a8);
        }
        if (i == 0 && fn_1_7B054() == 6) {
            lv = pool->pv;
            arr = pool->pa;
            obj = list;
            p = arr.a;
            for (k = 0; k < n; k++) {
                obj->s_100 = *p;
                c = obj->s_100;
                obj->s_10c = c;
                obj->s_108 = c;
                obj->s_104 = c;
                if (obj->s_100 > 0x50 && obj->s_100 < 0xc8) {
                    psvec_scale(&lv.x, fn_1_E2AE8_read_pointer(pool), &obj->v_128.x);
                    obj->u_140 = 1;
                } else {
                    fn_80008BA8(&obj->v_128.x, &lv.x, 12);
                    obj->u_140 = 2;
                }
                obj = (fn_1_E2AE8_Obj *)((u8 *)obj + 0x1a8);
                p++;
            }
        }
        obj = list;
        for (j = 0; j < n; j++) {
            if ((obj->flags & 8ULL) == 0) {
                psvec_scale(&obj->v_128.x, pool->f34 * obj->f_84, &vtmp.x);
                psvec_add(&obj->v_54.x, &vtmp.x, &obj->v_54.x);
                psvec_add(&obj->v_60.x, &vtmp.x, &obj->v_60.x);
            }
            fn_80008BA8(&obj->v_11c.x, &obj->v_128.x, 12);
            obj = (fn_1_E2AE8_Obj *)((u8 *)obj + 0x1a8);
        }
    }
}
#pragma opt_dead_assignments reset
/* fzgx:end fn_1_E2AE8 */

/* fzgx:begin fn_1_E2DCC */
/* a 0x24-byte record of the course header's list at +0xA8 */
typedef struct {
    Vec3 unk_0;
    s16 unk_C;
    s16 unk_E;
    s16 unk_10;
    u8 pad_12[0x2];
    Vec3 unk_14;
    u32 unk_20;
} Record24;

/* a 0x38-byte record of the course header's list at +0xB8 */
typedef struct {
    u8 pad_0[0x2];
    u8 unk_2;
    u8 unk_3;
    Vec3 unk_4;
    s32 *unk_10;
    Vec3 unk_14;
    Vec3 unk_20;
    Vec3 unk_2C;
} Record38;


/* retail evaluates the float argument first; the definition passes it through unnamed */

/* opt_propagation off keeps cp and mtx as locals: retail colours &counts, group and 0xE0000000 below the pool base */
#pragma opt_propagation off
void fn_1_E2DCC(void) {
    f32 *mtx;
    s16 *cp;
    u8 group;
    s16 j;
    s16 angles[3];
    s16 k;
    s16 i;
    s16 type;
    Record24 *rec;
    Record38 *story;
    PhysObj *obj;
    s32 *curves;
    s16 n;
    s16 counts[6];

    n = lbl_1_bss_3BE0->unk_A4;
    fn_80008BEC(counts, 0, sizeof(counts));
    rec = (Record24 *)lbl_1_bss_3BE0->unk_A8;
    for (i = 0; i < n; i++, rec++) {
        if (rec->unk_20 & 0x40000000) {
            type = 1;
        } else if (rec->unk_20 & 0x80000000) {
            type = 5;
        } else {
            continue;
        }
        cp = counts;
        obj = ((PhysObj *)fn_1_E54A8(type, cp[type]));
        fn_80008BA8(&obj->unk_54, &rec->unk_0, 12);
        fn_80008BA8(&obj->unk_60, &rec->unk_0, 12);
        fn_80008BA8(&obj->unk_F4, &rec->unk_14, 12);
        fn_80008BA8(&obj->unk_94, &rec->unk_0, 12);
        obj->unk_78.x = 9.58738019107841e-05f * rec->unk_C;
        obj->unk_78.y = 9.58738019107841e-05f * rec->unk_E;
        obj->unk_78.z = 9.58738019107841e-05f * rec->unk_10;
        obj->unk_138 |= 0x800;
        cp[type]++;
    }

    if ((s32)lbl_1_bss_3BE0->unk_B4 > 0) {
        story = (Record38 *)lbl_1_bss_3BE0->unk_B8;
        if (fn_1_7B054() == 37) {
            group = (lbl_1_bss_960 == 9) ? (&lbl_1_bss_9C)[1] : 0;
            for (j = 0; j < (s32)lbl_1_bss_3BE0->unk_B4; j++, story++) {
                if ((story->unk_3 & 0xFU) == group) {
                    obj = ((PhysObj *)fn_1_E54A8(1, counts[1]));
                    fn_80008BA8(&obj->unk_54, &story->unk_2C, 12);
                    fn_80008BA8(&obj->unk_60, &story->unk_2C, 12);
                    fn_80008BA8(&obj->unk_F4, &story->unk_14, 12);
                    obj->unk_78.x = 0.01745329238474369f * story->unk_20.x;
                    obj->unk_78.y = 0.01745329238474369f * story->unk_20.y;
                    obj->unk_78.z = 0.01745329238474369f * story->unk_20.z;
                    obj->unk_138 |= 0x800;
                    counts[1]++;
                }
            }
        } else {
            lbl_8006DAEC();
            for (k = 0; k < (s32)lbl_1_bss_3BE0->unk_B4; k++, story++) {
                obj = ((PhysObj *)fn_1_E54A8(2, k));
                curves = story->unk_10;
                obj->unk_E = story->unk_3;
                obj->unk_15C = -story->unk_2 * 20;
                obj->unk_160 = curves;
                obj->unk_164 = &story->unk_14;
                obj->unk_168 = &story->unk_20;
                obj->unk_16C = &story->unk_2C;
                lbl_8006D7DC( (void *)(Vec3 *)(&story->unk_2C));
                mathutil_mtxA_rotate_z(182.04444885253906f * story->unk_20.z);
                mathutil_mtxA_rotate_y(182.04444885253906f * story->unk_20.y);
                mathutil_mtxA_rotate_x(182.04444885253906f * story->unk_20.x);
                lbl_8006E0B4(fn_1_9E14C(0.0f, curves[6], curves[7]), fn_1_9E14C(0.0f, curves[8], curves[9]),
                             fn_1_9E14C(0.0f, curves[10], curves[11]));
                mathutil_mtxA_rotate_z(182.04444885253906f * fn_1_9E14C(0.0f, curves[4], curves[5]));
                mathutil_mtxA_rotate_y(182.04444885253906f * fn_1_9E14C(0.0f, curves[2], curves[3]));
                mathutil_mtxA_rotate_x(182.04444885253906f * fn_1_9E14C(0.0f, curves[0], curves[1]));
                obj->unk_F4.x = story->unk_14.x * story->unk_4.x;
                obj->unk_F4.y = story->unk_14.y * story->unk_4.y;
                obj->unk_F4.z = story->unk_14.z * story->unk_4.z;
                /* Locked cache: the current matrix at 0xE0000000 is not a data symbol. */
                mtx = &mathutilData->mtxA[0][0];
                psvec_set(&obj->unk_54, mtx[11], mtx[7], mtx[3]);
                obj->unk_60 = obj->unk_54;
                fn_8006F6A8( (BgForMatrixAngles *)(s16 *)(angles));
                obj->unk_78.x = 9.58738019107841e-05f * angles[0];
                obj->unk_78.y = 9.58738019107841e-05f * angles[1];
                obj->unk_78.z = 9.58738019107841e-05f * angles[2];
            }
            lbl_8006DB30();
        }
    }
}
#pragma opt_propagation reset
/* fzgx:end fn_1_E2DCC */

/* fzgx:begin fn_1_E3324 */
static inline void fn_1_E3324_loop2(void) {
    s16 j;
    s16 n;
    void *p;
    s16 i;
    for (i = 0; i < 6; i++) {
        n = fn_1_E5430(i);
        p = fn_1_E54A8(i, 0);
        for (j = 0; j < n; j++, p = ((u8 *)p + 0x1a8)) {
            fn_1_E252C(i, j, p);
        }
    }
}

/* course header +0xA4/+0xA8: the miscellaneous trigger list (0x24 each); counts the entries whose +0x20 top bit is set */
static inline void fn_1_E3324_count_flagged_misc_triggers(void) {
    s16 i;
    u8 *trigger;
    s16 n;

    n = lbl_1_bss_3BE0->unk_A4;
    lbl_1_bss_7AEB4 = i = 0;
    trigger = (u8 *)lbl_1_bss_3BE0->unk_A8;
    for (; i < n; i++, trigger += 0x24) {
        if (*(u32 *)(trigger + 0x20) & 0x80000000) {
            lbl_1_bss_7AEB4++;
        }
    }
}

/* course header +0xB4/+0xB8: the story object triggers (0x38 each); counts those whose byte +3 low nibble is the
   story selector (.bss 0x9C+1 in story mode, else 0) */
static inline s32 fn_1_E3324_count_story_triggers(void) {
    u8 *trigger;
    struct { s32 value; } total;
    u8 sel;
    s32 count;
    struct { s16 value; } i;

    trigger = (u8 *)lbl_1_bss_3BE0->unk_B8;
    sel = lbl_1_bss_960 == 9 ? (&lbl_1_bss_9C)[1] : 0;
    count = 0;
    total.value = lbl_1_bss_3BE0->unk_B4;
    for (i.value = 0; i.value < total.value; i.value++, trigger += 0x38) {
        if ((u32)(trigger[3] & 0xF) == sel) {
            count++;
        }
    }
    return count;
}

void fn_1_E3324(void) {
    s16 n;
    void *p;
    s16 i;
    struct { u8 *value; } name;
    s16 j;

    switch (lbl_1_data_2B0D4.pad_0[(s16)fn_1_7B054()]) {
    case 13:
        lbl_1_bss_7AEAC = fn_1_FB0A8()->unk_A;
        break;
    }
    fn_1_E3324_count_flagged_misc_triggers();
    if ((s16)fn_1_7B054() == 37) {
        lbl_1_bss_7AE94 = fn_1_E3324_count_story_triggers();
        lbl_1_bss_7AE9C = 0;
    } else {
        lbl_1_bss_7AE94 = 0;
        lbl_1_bss_7AE9C = lbl_1_bss_3BE0->unk_B4;
    }
    fn_1_E1C10();
    name.value = lbl_1_data_3DDA8;
    for (i = 0; i < 6; i++) {
        n = fn_1_E5430(i);
        p = fn_1_E54A8(i, 0);
        for (j = 0; j < n; j++, p = ((u8 *)p + 0x1a8)) {
            fn_1_E1A00(p, name.value);
        }
    }
    fn_1_E2DCC();
    fn_1_E3324_loop2();
    fn_1_E2AE8();
    switch (lbl_1_data_2B0D4.pad_0[(s16)fn_1_7B054()]) {
    case 13:
        for (i = 0; i < fn_1_E5430(4); i++) {
            fn_1_E5930(fn_1_E54A8(4, i), 3);
        }
        break;
    }
    if (fn_1_E5430(2) != 0) {
        fn_1_E87A4(lbl_1_rodata_6994, lbl_1_rodata_6998[0]);
        lbl_1_bss_7AEB8.flags |= 0x80000000;
    } else {
        lbl_1_bss_7AEB8.flags &= ~0x80000000;
    }
}
/* fzgx:end fn_1_E3324 */

/* fzgx:begin fn_1_E35F0 */
void fn_1_E35F0(void) {
    u32 v0;
    u32 v1;
    u32 v2;
    u32 v3;
    u32 v4;
    u32 v5;
    
    if ((lbl_1_bss_7AEB8.flags & ~0x7FFFFFFF) != 0) {
    fn_1_8D168((Sig_fn_1_8D168_Fn1_8D168State *)lbl_1_bss_7AEB8.block.unk_20C);
    lbl_1_bss_7AEB8.flags = (lbl_1_bss_7AEB8.flags & 0x7FFFFFFF);
    }
    v0 = lbl_1_bss_7AE88;
    if (v0 != 0) {
    fn_1_46B4(lbl_801A6410, v0, (const char *)lbl_1_data_3DDB4, 2647);
    lbl_1_bss_7AE88 = 0;
    lbl_1_bss_7AE8C = 0;
    }
    v1 = lbl_1_bss_7AE90;
    if (v1 != 0) {
    fn_1_46B4(lbl_801A6410, v1, (const char *)lbl_1_data_3DDB4, 2648);
    lbl_1_bss_7AE90 = 0;
    lbl_1_bss_7AE94 = 0;
    }
    v2 = lbl_1_bss_7AE98;
    if (v2 != 0) {
    fn_1_46B4(lbl_801A6410, v2, (const char *)lbl_1_data_3DDB4, 2649);
    lbl_1_bss_7AE98 = 0;
    lbl_1_bss_7AE9C = 0;
    }
    v3 = lbl_1_bss_7AEA0;
    if (v3 != 0) {
    fn_1_46B4(lbl_801A6410, v3, (const char *)lbl_1_data_3DDB4, 2650);
    lbl_1_bss_7AEA0 = 0;
    lbl_1_bss_7AEA4 = 0;
    }
    v4 = lbl_1_bss_7AEA8;
    if (v4 != 0) {
    fn_1_46B4(lbl_801A6410, v4, (const char *)lbl_1_data_3DDB4, 2651);
    lbl_1_bss_7AEA8 = 0;
    lbl_1_bss_7AEAC = 0;
    }
    v5 = lbl_1_bss_7AEB0;
    if (v5 != 0) {
    fn_1_46B4(lbl_801A6410, v5, (const char *)lbl_1_data_3DDB4, 2652);
    lbl_1_bss_7AEB0 = 0;
    lbl_1_bss_7AEB4 = 0;
    }
}
/* fzgx:end fn_1_E35F0 */

/* fzgx:begin fn_1_E3778 noprologue */
#include "game/main_rel/phys_types.h"
extern PhysScreenState lbl_1_bss_7AEB8;
#include "types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/bg_for.h"
extern void OSPanic(const char *, int, const char *, ...);
extern struct fn_1_DCE60_lbl_1_rodata_6750 lbl_1_rodata_6750;
extern void lbl_8006DAEC(void);
extern void lbl_8006DD14(void *, void *);
extern void fn_1_A7024(f32, f32, f32, f32);
extern void fn_8006F1F0(void *, void *, void *);
extern void lbl_8006DB74(void *);
extern void lbl_8006DCDC(void);
extern void lbl_8006DB30(void);
extern void fn_1_E1408(void *, void *);

extern s16 fn_1_E5430(s16);
extern void *fn_1_E54A8(s16, s16);
extern void fn_1_E1A00(void *, void *);
extern void fn_1_E2DCC(void);
extern void fn_1_E252C(s16, s16, void *);
extern void fn_1_E2AE8(void);
extern s32 fn_1_7B054(void);
extern void fn_1_E5930(void *, s64);


static inline void fn_1_E3778_loop2(void) {
    s16 j;
    s16 n;
    void *p;
    s16 i;
    for (i = 0; i < 6; i++) {
        n = fn_1_E5430(i);
        p = fn_1_E54A8(i, 0);
        for (j = 0; j < n; j++, p = ((u8 *)p + 0x1a8)) {
            fn_1_E252C(i, j, p);
        }
    }
}

void fn_1_E3778(void) {
    s16 n;
    struct { u8 *value; } name;
    void *p;
    s16 i;
    s16 j;

    name.value = lbl_1_data_3DDA8;
    for (i = 0; i < 6; i++) {
        n = fn_1_E5430(i);
        p = fn_1_E54A8(i, 0);
        for (j = 0; j < n; j++, p = ((u8 *)p + 0x1a8)) {
            fn_1_E1A00(p, name.value);
        }
    }
    fn_1_E2DCC();
    fn_1_E3778_loop2();
    fn_1_E2AE8();
    switch (lbl_1_data_2B0D4.pad_0[(s16)fn_1_7B054()]) {
    case 13:
        for (j = 0; j < fn_1_E5430(4); j++) {
            fn_1_E5930(fn_1_E54A8(4, j), 3);
        }
        break;
    }
}
/* fzgx:end fn_1_E3778 */

/* fzgx:begin fn_1_E38D4 noprologue */
#include "types.h"
#include "game/pad.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/phys.h"

extern void fn_1_A71AC(void);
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

extern void fn_80008BA8(void *dst, void *value, u32 size);

extern f32 lbl_1_rodata_67A8;
extern u32 lbl_1_rodata_6A8C[3];
extern void fn_80008BA8(void *dst, void *value, u32 size);
extern void fn_1_12EF80(s16 arg, s16 *out_group, s16 *out_entry);
extern void fn_1_9C724(void);
extern void fn_1_DD890(void *);
extern void fn_1_9CC40(void);

extern s16 fn_1_E5430(s16);
extern void *fn_1_E54A8(s16, s16);

typedef struct {
    u8 pad_0[0xA];
    s16 unk_A;
    u8 pad_C[0x2];
    s16 unk_E;
    u8 pad_10[0x128];
    u64 flags_138;
    u8 pad_140[0x68];
} PhysEntry;

void fn_1_E38D4(void) {
    PhysEntry *entry;
    s16 group;
    s16 count;
    s16 i;

    fn_1_9C724();
    for (group = 0; group < 6; group++) {
        count = fn_1_E5430(group);
        entry = (PhysEntry *)fn_1_E54A8(group, 0);
        if (entry != 0 && entry->unk_A == 4 &&
            (entry->flags_138 & 0x80000000000ULL) == 0) {
            fn_80077E0C(*(void **)((u8 *)*(void **)((u8 *)*(void **)(lbl_1_bss_3BE0->unk_54 +
                (entry->unk_E << 6) + 8) + 8) + 8));
            fn_80076134();
        }
        for (i = 0; i < count; i++, entry++) {
            if ((entry->flags_138 & 0x80000000000ULL) == 0) {
                fn_1_DD890(entry);
            }
        }
    }
    fn_1_9CC40();
}
/* fzgx:end fn_1_E38D4 */

/* fzgx:begin fn_1_E39F0 noprologue */
#include "game/main_rel/phys_types.h"
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") static void fn_1_E39F0_fzgx_pool_prime1(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = -1.0f;
    s = 0.9999998807907104f;
    s = 1.0000001192092896f;
    s = -1.0000001192092896f;
    s = -0.9999998807907104f;
    s = 0.0f;
    d = 1.1920928955078125e-07;
}
static const u32 fn_1_E39F0_fzgx_pool_table2[1] = {0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_E39F0_fzgx_pool_keep2(void) { const u32 *volatile cp; cp = fn_1_E39F0_fzgx_pool_table2; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_1_E39F0_fzgx_pool_prime3(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 5.0f;
    s = 1.0f;
}
static const u32 fn_1_E39F0_fzgx_pool_table4[1] = {0x00FF00FF};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_E39F0_fzgx_pool_keep4(void) { const u32 *volatile cp; cp = fn_1_E39F0_fzgx_pool_table4; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_1_E39F0_fzgx_pool_prime5(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.10000000149011612f;
    s = 0.5f;
    s = 10.0f;
    s = 182.04444885253906f;
    d = 4503599627370496.0;
    s = -0.0027222223579883575f;
}
static const u32 fn_1_E39F0_fzgx_pool_table6[9] = {0x00000000, 0x3F800000, 0x00000000, 0x00000000, 0x3F800000, 0x00000000, 0x3F800000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_E39F0_fzgx_pool_keep6(void) { const u32 *volatile cp; cp = fn_1_E39F0_fzgx_pool_table6; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_1_E39F0_fzgx_pool_prime7(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 9.58738019107841e-05f;
    s = 1.5f;
    s = -1.1920928955078125e-07f;
    s = 1.1920928955078125e-07f;
    d = 4503601774854144.0;
    s = 60.0f;
    s = 1000000.0f;
    s = 250000.0f;
    s = 20.0f;
}
static const u32 fn_1_E39F0_fzgx_pool_table8[6] = {0x00000000, 0x3F800000, 0x00000000, 0x00000000, 0x3F800000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_E39F0_fzgx_pool_keep8(void) { const u32 *volatile cp; cp = fn_1_E39F0_fzgx_pool_table8; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_1_E39F0_fzgx_pool_prime9(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = -0.009999999776482582f;
    s = 0.009999999776482582f;
    s = -1.0099999904632568f;
    s = 9.999999747378752e-05f;
}
static const u32 fn_1_E39F0_fzgx_pool_table10[3] = {0x00000000, 0x3F800000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_E39F0_fzgx_pool_keep10(void) { const u32 *volatile cp; cp = fn_1_E39F0_fzgx_pool_table10; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_1_E39F0_fzgx_pool_prime11(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.9900000095367432f;
    s = 2.0f;
    s = -0.0f;
    d = 216.0;
    d = 3.1415927410125732;
    d = 4.0;
    d = 60.0;
    s = 1.0099999904632568f;
    s = 0.05000000074505806f;
    s = 1.0010000467300415f;
    s = 0.8999999761581421f;
    s = 3.0f;
}
static const u32 fn_1_E39F0_fzgx_pool_table12[6] = {0x3FE00000, 0x40F00000, 0x3F800000, 0x3F800000, 0x3F800000, 0x40A00000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_E39F0_fzgx_pool_keep12(void) { const u32 *volatile cp; cp = fn_1_E39F0_fzgx_pool_table12; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_1_E39F0_fzgx_pool_prime13(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.800000011920929f;
    s = 0.0016666667070239782f;
    s = 0.30000001192092896f;
    s = 0.01666666753590107f;
    s = 10000000.0f;
    s = 5000000.0f;
    s = 100.0f;
}
static const u32 fn_1_E39F0_fzgx_pool_table14[43] = {0x00000000, 0x3F800000, 0x00000000, 0x01060002, 0x005800A6, 0x005800A6, 0x005800A6, 0x005800A6, 0x005800A6, 0x005800A6, 0x005800A6, 0x005800A6, 0x00FE0001, 0x005800A6, 0x005800A6, 0x005800A7, 0x005800A7, 0x005800A7, 0x005800A7, 0x005800A7, 0x005800A7, 0x005A00A8, 0x005C00A8, 0x01000002, 0x005F00A8, 0x005C00A8, 0x00FE0000, 0x00FE0000, 0x00FE0000, 0x00FE0000, 0x00FE0000, 0x00FE0000, 0x00FE0000, 0x00FE0000, 0x00FE0000, 0x00FE0000, 0x01020002, 0x00020103, 0x00FE0001, 0x00FE0001, 0x00FE0001, 0x00FE0001, 0x00FE0001};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fn_1_E39F0_fzgx_pool_keep14(void) { const u32 *volatile cp; cp = fn_1_E39F0_fzgx_pool_table14; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fn_1_E39F0_fzgx_pool_prime15(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.01745329238474369f;
    s = -3.0f;
}
static const u32 fzgx_pool_table16[8] = {0x40400000, 0xC0400000, 0x40400000, 0x41200000, 0x3F000000, 0x3F000000, 0x3F000000, 0x3F000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep16(void) { const u32 *volatile cp; cp = fzgx_pool_table16; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime17(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 320.0f;
    s = 224.0f;
}
static const u32 fzgx_pool_table18[1] = {0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep18(void) { const u32 *volatile cp; cp = fzgx_pool_table18; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime19(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 240.0f;
    s = 255.0f;
    s = 640.0f;
    s = 480.0f;
    s = 1.2705882787704468f;
}
static const u32 fzgx_pool_table20[1] = {0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep20(void) { const u32 *volatile cp; cp = fzgx_pool_table20; }  /* fzgx-allow: S2 pool primer sink */
#pragma section code_type ".text"


typedef struct RoData_6780 {
    u8 pad_0[0x34];
    f32 unk_34;
    u8 pad_38[0x8];
    f64 unk_40;
    u8 pad_48[0x1CC];
    f32 unk_214;
    u8 pad_218[0x4];
    u32 unk_21C;
    f32 unk_220;
    f32 unk_224;
    f32 unk_228;
    f32 unk_22C;
    f32 unk_230;
} RoData_6780;

typedef struct Node_80077E0C {
    u8 pad[8];
    struct Node_80077E0C *child;
} Node_80077E0C;

typedef struct Elem_3BE0 {
    u8 pad[8];
    Node_80077E0C *node;
    u8 pad2[0x40 - 12];
} Elem_3BE0;

typedef struct Obj_1A8 {
    u8 pad_0[0xA];
    s16 unk_A;
    u8 pad_C[2];
    s16 unk_E;
    u8 pad_10[0x128];
    u64 unk_138;
    u8 pad_140[0x1A8 - 0x140];
} Obj_1A8;

extern const LocalStruct lbl_1_rodata_26F8;
extern s8 fn_1_A5DC4(void);
extern void fn_1_4E92C(LocalStruct *, u32, u16, u16, u32);
extern s16 fn_1_E5430(s16);

void fn_1_E39F0(void) {

    if (lbl_1_bss_7AEB8.flags & (1U << 31)) {
        LocalStruct sp8 = lbl_1_rodata_26F8;
        sp8.unk_4 = (320.0f);
        sp8.unk_8 = (240.0f);
        sp8.unk_C = (255.0f);
        sp8.unk_10 *= ((640.0f) / lbl_1_bss_7AEB8.block.unk_23C);
        sp8.unk_14 *= ((480.0f) / lbl_1_bss_7AEB8.block.unk_23E);
        if (fn_1_A5DC4()) {
            sp8.unk_10 *= (1.27058828f);
            sp8.unk_14 *= (1.27058828f);
        }
        sp8.unk_38 = fzgx_pool_table18[0];
        sp8.unk_2C = (0.5f);
        sp8.unk_30 = 10;
        fn_1_4E92C(&sp8, lbl_1_bss_7AEB8.block.unk_240,
                   lbl_1_bss_7AEB8.block.unk_23C, lbl_1_bss_7AEB8.block.unk_23E,
                   lbl_1_bss_7AEB8.block.unk_26C);
    }

    fn_1_9C724();
    {
        s16 i;
        for (i = 0; i < 6; i++) {
            s16 count = fn_1_E5430(i);
            Obj_1A8 *obj = fn_1_E54A8(i, 0);
            if (obj != NULL && obj->unk_A == 4 &&
                (obj->unk_138 & (0x800ULL << 32))) {
                Elem_3BE0 *arr = (Elem_3BE0 *)lbl_1_bss_3BE0->unk_54;
                fn_80077E0C(arr[obj->unk_E].node->child->child);
                fn_80076134();
            }
            obj = fn_1_E54A8(i, 0);
            {
                s16 j;
                for (j = 0; j < count; j++, obj++) {
                    if (obj->unk_138 & (0x800ULL << 32)) {
                        fn_1_DD890(obj);
                    }
                }
            }
        }
    }
    fn_1_9CC40();
}
/* fzgx:end fn_1_E39F0 */

/* fzgx:begin fn_1_E49D4 noprologue */
#include "types.h"
#include "game/pad.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/phys.h"

extern void fn_1_A71AC(void);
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

extern void fn_80008BA8(void *dst, void *value, u32 size);

extern f32 lbl_1_rodata_67A8;
extern u32 lbl_1_rodata_6A8C[3];
extern void fn_80008BA8(void *dst, void *value, u32 size);
extern void fn_1_12EF80(s16 arg, s16 *out_group, s16 *out_entry);
extern void fn_1_9C724(void);
extern void fn_1_DD890(void *);
extern void fn_1_9CC40(void);

extern u32 fn_1_E3C38(u32, u32);
extern u32 fn_1_E5430(u32);
extern u32 fn_1_E54A8(u32, u32);

void fn_1_E49D4(void) {
    s32 v0;
    u32 t0, t1;
    v0 = 0;
    while ((s16)v0 < 6) {
    fn_1_E3C38((fn_1_E54A8(v0, 0)), (fn_1_E5430(v0)));
    v0++;
    }
}
/* fzgx:end fn_1_E49D4 */

/* fzgx:begin fn_1_E4A38 */
struct D {
    u8 pad0[0x30];
    u32 unk_30[1];
    u8 pad1[0x1b0 - 0x34];
    char s1b0[8];
    char s1b8[8];
    char s1c0[4];
    char s1c4[0xc];
    char s1d0[0x10];
    char s1e0[0x10];
    char s1f0[0x10];
    char s200[0x10];
    char s210[0x10];
    char s220[8];
    char s228[8];
    char s230[8];
    char s238[8];
    char s240[8];
    char s248[0x10];
    char s258[8];
    char s260[8];
    char s268[8];
    char s270[0x10];
    char s280[8];
    char s288[0xc];
    char s294[8];
    char s29c[8];
    char s2a4[8];
    char s2ac[8];
    char s2b4[0xc];
    char s2c0[8];
    char s2c8[4];
    char s2cc[4];
};


#pragma opt_propagation off
static inline u32 fn_1_E4A38_array_read_(u32 *array, s32 index) { return array[index]; }
static inline u32 * fn_1_E4A38_read_pointer(struct D * owner) { return owner->unk_30; }
void fn_1_E4A38(PhysObj *arg0, s16 arg1, s16 arg2, Cb arg3) {
    struct D *p_lbl_1_data_3DC98;
    u32 v0;
    u32 v1;
    u32 v2;
    s32 v3;
    s16 v4;
    u32 t24;
    f32 *fv;
    char loc_8[0x20];

    p_lbl_1_data_3DC98 = (struct D *)&(*((struct D *)&lbl_1_data_3DC98));
    if ((u32)arg3 == (u32)fn_1_4AE0C) {
        fn_1_496FC((s16)arg1, (s16)arg2);
        fn_1_4955C(lbl_1_rodata_69CC, lbl_1_rodata_69CC);
    } else {
        if ((u32)arg3 == (u32)fn_1_A8DD4) {
            fn_1_A8EF8(arg1, arg2);
        }
    }
    v0 = ((u32 *)&arg0->unk_138)[1];
    if ((arg0->unk_138 & 0x20000) != 0) {
        arg3(p_lbl_1_data_3DC98->s1b0, fn_1_E5724(arg0));
        arg3(p_lbl_1_data_3DC98->s1b0, fn_1_E573C(arg0));
    } else {
        arg3(p_lbl_1_data_3DC98->s1b8, fn_1_E5724(arg0));
        arg3(p_lbl_1_data_3DC98->s1c4, fn_1_E4A38_array_read_(fn_1_E4A38_read_pointer(p_lbl_1_data_3DC98), fn_1_E572C(arg0)));
        arg3(p_lbl_1_data_3DC98->s1d0, fn_1_E57A4(arg0));
        arg3(p_lbl_1_data_3DC98->s1e0, fn_1_E57AC(arg0));
        arg3(p_lbl_1_data_3DC98->s1f0, fn_1_E57B4(arg0));
        arg3(p_lbl_1_data_3DC98->s200, fn_1_E57BC(arg0));
        arg3(p_lbl_1_data_3DC98->s210, lbl_1_rodata_6808 * fn_1_E57EC(arg0));
        fv = fn_1_E57CC(arg0);
        arg3(p_lbl_1_data_3DC98->s220);
        arg3(p_lbl_1_data_3DC98->s228, fv[0]);
        arg3(p_lbl_1_data_3DC98->s228, fv[1]);
        arg3(p_lbl_1_data_3DC98->s230, fv[2]);
        fv = fn_1_E57D4(arg0);
        arg3(p_lbl_1_data_3DC98->s238);
        arg3(p_lbl_1_data_3DC98->s228, fv[0]);
        arg3(p_lbl_1_data_3DC98->s228, fv[1]);
        arg3(p_lbl_1_data_3DC98->s230, fv[2]);
        fv = ((void *)fn_1_E5750( (u8 *)(arg0)));
        arg3(p_lbl_1_data_3DC98->s240);
        arg3(p_lbl_1_data_3DC98->s228, fv[0]);
        arg3(p_lbl_1_data_3DC98->s228, fv[1]);
        arg3(p_lbl_1_data_3DC98->s230, fv[2]);
        arg3(p_lbl_1_data_3DC98->s248, fn_1_E5758( (u8 *)(arg0)));
        fv = ((void *)fn_1_E5748( (u8 *)(arg0)));
        arg3(p_lbl_1_data_3DC98->s258);
        arg3(p_lbl_1_data_3DC98->s228, fv[0]);
        arg3(p_lbl_1_data_3DC98->s228, fv[1]);
        arg3(p_lbl_1_data_3DC98->s230, fv[2]);
        fv = fn_1_E57DC(arg0);
        arg3(p_lbl_1_data_3DC98->s260);
        arg3(p_lbl_1_data_3DC98->s228, fv[0]);
        arg3(p_lbl_1_data_3DC98->s228, fv[1]);
        arg3(p_lbl_1_data_3DC98->s230, fv[2]);
        fv = ((void *)fn_1_E5760( (u8 *)(arg0)));
        arg3(p_lbl_1_data_3DC98->s268);
        arg3(p_lbl_1_data_3DC98->s228, fv[0]);
        arg3(p_lbl_1_data_3DC98->s228, ((1)[fv]));
        arg3(p_lbl_1_data_3DC98->s230, ((2)[fv]));
        arg3(p_lbl_1_data_3DC98->s270, fn_1_E57E4(arg0));
        fv = ((void *)fn_1_E5768( (u8 *)(arg0)));
        arg3(p_lbl_1_data_3DC98->s280);
        arg3(p_lbl_1_data_3DC98->s228, fv[0]);
        arg3(p_lbl_1_data_3DC98->s228, fv[1]);
        arg3(p_lbl_1_data_3DC98->s230, fv[2]);
        arg3(p_lbl_1_data_3DC98->s288, arg0->unk_100[0]);
        arg3(p_lbl_1_data_3DC98->s294);
        arg3(p_lbl_1_data_3DC98->s228, arg0->unk_128.x);
        arg3(p_lbl_1_data_3DC98->s228, arg0->unk_128.y);
        arg3(p_lbl_1_data_3DC98->s230, arg0->unk_128.z);
        loc_8[0] = 0;
        v1 = ((u32 *)&arg0->unk_138)[1];
        if ((arg0->unk_138 & 0x80000000) != 0) {
            strcpy(loc_8, (const char *)p_lbl_1_data_3DC98->s29c);
        }
        v2 = ((u32 *)&arg0->unk_138)[1];
        if ((arg0->unk_138 & 0x40000000) != 0) {
            strcat(loc_8, (const char *)p_lbl_1_data_3DC98->s2a4);
        }
        v0 = ((u32 *)&arg0->unk_138)[1];
        if ((arg0->unk_138 & 0x20000000) != 0) {
            strcat(loc_8, (const char *)(p_lbl_1_data_3DC98->s2ac));
        }
        arg3(p_lbl_1_data_3DC98->s2b4, loc_8);
        arg3(p_lbl_1_data_3DC98->s2c0);
        v3 = 0;
        while ((s16)v3 < 32) {
            t24 = fn_1_E57C4(arg0);
            v4 = v3;
            if (((1 << v4) & t24) != 0) {
                arg3(p_lbl_1_data_3DC98->s2c8, v4);
            }
            v3++;
        }
        arg3(p_lbl_1_data_3DC98->s2cc);
    }
}

#pragma opt_propagation reset
/* fzgx:end fn_1_E4A38 */

/* fzgx:begin fn_1_E50F0 noprologue */
#include "game/main_rel/phys_types.h"
#include "types.h"
#include "game/pad.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/phys.h"

extern void fn_1_A71AC(void);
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

extern void fn_80008BA8(void *dst, void *value, u32 size);

extern f32 lbl_1_rodata_67A8;
extern u32 lbl_1_rodata_6A8C[3];
extern void fn_80008BA8(void *dst, void *value, u32 size);
extern void fn_1_12EF80(s16 arg, s16 *out_group, s16 *out_entry);
extern void fn_1_9C724(void);
extern void fn_1_DD890(void *);
extern void fn_1_9CC40(void);

void fn_1_E50F0(void *base, Cb arg) {
    struct {
        f32 values[2];
        u32 pad[2];
    } locals;

    lbl_8006DCA4(base, arg);
    fn_1_A71AC();
    fn_8006F828((char *)base + 0x54, locals.values);
    fn_1_E4A38(base, locals.values[0], locals.values[1], arg);
}
/* fzgx:end fn_1_E50F0 */

/* fzgx:begin fn_1_E5164 noprologue */
#include "game/main_rel/phys_types.h"
typedef struct {
    f32 v0;
    f32 v1;
    f32 v2;
} Out;

typedef struct {
    u32 v[47];
} Tab;


extern void fn_1_A71AC(void);
extern u8 lbl_1_rodata_69D0[188];
extern void fn_1_4AE0C(const char *, ...);
extern const f64 lbl_1_rodata_6800;
extern void fn_1_496FC(f32, f32);
extern const f32 lbl_1_rodata_69CC;
extern void fn_1_4955C(f32, f32);
extern void fn_1_A8DD4(const char *, ...);
extern void fn_1_A8EF8(s32, s32);

void fn_1_E5164(void *arg0, Cb arg1) {
    Out out;
    struct { s16 value; } i;
    Tab tab;
    s32 v1;
    s32 v0;

    lbl_8006DCA4(arg0, arg1);
    fn_1_A71AC();
    fn_8006F828((u8 *)arg0 + 0x54, &out.v0);
    v1 = out.v1;
    v0 = out.v0;
    tab = *(Tab *)&lbl_1_rodata_69D0;

    if (arg1 == fn_1_4AE0C) {
        fn_1_496FC((s16)v0, (s16)v1);
        fn_1_4955C(lbl_1_rodata_69CC, lbl_1_rodata_69CC);
    } else if (arg1 == fn_1_A8DD4) {
        fn_1_A8EF8(v0, v1);
    }

    for (i.value = 0; i.value < 0x40; i.value++) {
        if (((Obj *)arg0)->flags & (1 << i.value)) {
            arg1((const char *)&lbl_1_data_3E150, tab.v[i.value]);
        }
    }
}
/* fzgx:end fn_1_E5164 */

/* fzgx:begin fn_1_E5430 */
#include "game/main_rel/phys_types.h"
/* Data-ownership blocker: this unit is scheduled against the declared aggregate (Obj_1_bss_*), which the other units in the file see as separate scalars; the TU collapse removes this redeclaration. */
extern PhysTables lbl_1_bss_7AE88;
s16 fn_1_E5430(s16 index) {
    PhysTables *obj = &lbl_1_bss_7AE88;

    switch (index) {
    case 0:
        return obj->slot[0].count;
    case 1:
        return obj->slot[1].count;
    case 2:
        return obj->slot[2].count;
    case 3:
        return obj->slot[3].count;
    case 4:
        return obj->slot[4].count;
    case 5:
        return obj->slot[5].count;
    default:
        return -1;
    }
}
/* fzgx:end fn_1_E5430 */

/* fzgx:begin fn_1_E54A8 */
void * fn_1_E54A8(s16 type, s16 index) {
    PhysTables *base = &lbl_1_bss_7AE88;

    switch (type) {
    case 0:
        return (void *)(base->slot[0].objs + index * 0x1a8);
    case 1:
        return (void *)(base->slot[1].objs + index * 0x1a8);
    case 2:
        return ((char *)base->slot[2].objs + index * 0x1a8);
    case 3:
        return (void *)(base->slot[3].objs + index * 0x1a8);
    case 4:
        return (void *)(base->slot[4].objs + index * 0x1a8);
    case 5:
        return (void *)(base->slot[5].objs + index * 0x1a8);
    default:
        return (void *)0;
    }
}
/* fzgx:end fn_1_E54A8 */

/* fzgx:begin fn_1_E5568 */
extern void fn_1_8D1C8(void *object, void (*callback)(void), int arg);



typedef struct { u8 pad[0x138]; u64 flags; u8 tail[0x68]; } E5568Entry;
static inline s16 E5568Count(s16 id, PhysTables *p) {
 switch(id) {
 case 0: return p->slot[0].count;
 case 1: return p->slot[1].count;
 case 2: return p->slot[2].count;
 case 3: return p->slot[3].count;
 case 4: return p->slot[4].count;
 case 5: return p->slot[5].count;
 default: return -1;
 }
}
static inline E5568Entry *E5568Base(s16 id, PhysTables *p) {
 switch(id) {
 case 0: return (E5568Entry *)p->slot[0].objs;
 case 1: return (E5568Entry *)p->slot[1].objs;
 case 2: return (E5568Entry *)p->slot[2].objs;
 case 3: return (E5568Entry *)p->slot[3].objs;
 case 4: return (E5568Entry *)p->slot[4].objs;
 case 5: return (E5568Entry *)p->slot[5].objs;
 default: return 0;
 }
}
static inline s16 E5568FlagCount(s16 id, PhysTables *p, u64 mask, u64 zero) {
 s32 i;
 s16 count = 0;
 s16 n = E5568Count(id, p);
 E5568Entry *base = E5568Base(id, p);
 for(i = 0; (s16)i < n; i++, base++) {
  if((base->flags & mask) != zero) count++;
 }
 return count;
}
s16 fn_1_E5568(s16 id) {
 PhysTables *p = &lbl_1_bss_7AE88;
 s16 total = E5568Count(id, p);
 s16 count = E5568FlagCount(id, p, 0x800000000ULL, 0);
 return count == -1 ? count : (s16)(total - count);
}
/* fzgx:end fn_1_E5568 */

/* fzgx:begin fn_1_E5724 */
s16 fn_1_E5724(void *base) {
    return *(s16 *)((char *)base + 0x8);
}
/* fzgx:end fn_1_E5724 */

/* fzgx:begin fn_1_E572C */
s16 fn_1_E572C(void *base) {
    return *(s16 *)((char *)base + 0xA);
}
/* fzgx:end fn_1_E572C */

/* fzgx:begin fn_1_E5734 */
// Returns the float at offset 4 of the object.
f32 fn_1_E5734(PhysObj *self) {
    return self->unk_4;
}
/* fzgx:end fn_1_E5734 */

/* fzgx:begin fn_1_E573C */
s16 fn_1_E573C(PhysObj *self) {
    return self->unk_100[0];
}
/* fzgx:end fn_1_E573C */

/* fzgx:begin fn_1_E5748 */
// Returns a pointer to the member at offset 0x54.
u8 *fn_1_E5748(u8 *self) {
    return self + 0x54;
}
/* fzgx:end fn_1_E5748 */

/* fzgx:begin fn_1_E5750 */
// Returns a pointer to the member at offset 0x44.
u8 *fn_1_E5750(u8 *self) {
    return self + 0x44;
}
/* fzgx:end fn_1_E5750 */

/* fzgx:begin fn_1_E5758 */
f32 fn_1_E5758(u8 *self) {
    return *(f32 *)(self + 0x50);
}
/* fzgx:end fn_1_E5758 */

/* fzgx:begin fn_1_E5760 */
u8 *fn_1_E5760(u8 *self) {
    return self + 0x78;
}
/* fzgx:end fn_1_E5760 */

/* fzgx:begin fn_1_E5768 */
u8 *fn_1_E5768(u8 *self) {
    return self + 0xF4;
}
/* fzgx:end fn_1_E5768 */

/* fzgx:begin fn_1_E5770 */
struct fn_1_E5770_Arg0 {
    u8 pad_0[0x138];
    u64 unk_138;
};

s32 fn_1_E5770(struct fn_1_E5770_Arg0 *arg0, u32 arg1, u64 mask) {
    return (arg0->unk_138 & mask) ? 1 : 0;
}
/* fzgx:end fn_1_E5770 */

/* fzgx:begin fn_1_E57A4 */
f32 fn_1_E57A4(void *base) {
    return *(f32 *)((char *)base + 0x18);
}
/* fzgx:end fn_1_E57A4 */

/* fzgx:begin fn_1_E57AC */
f32 fn_1_E57AC(void *base) {
    return *(f32 *)((char *)base + 0x1c);
}
/* fzgx:end fn_1_E57AC */

/* fzgx:begin fn_1_E57B4 */
f32 fn_1_E57B4(void *base) {
    return *(f32 *)((char *)base + 0x20);
}
/* fzgx:end fn_1_E57B4 */

/* fzgx:begin fn_1_E57BC */
f32 fn_1_E57BC(void *base) {
    return *(f32 *)((char *)base + 0x24);
}
/* fzgx:end fn_1_E57BC */

/* fzgx:begin fn_1_E57C4 */
u32 fn_1_E57C4(void *base) {
    return *(u32 *)((char *)base + 0x148);
}
/* fzgx:end fn_1_E57C4 */

/* fzgx:begin fn_1_E57CC */
void * fn_1_E57CC(void *base) {
    return (char *)base + 0x2c;
}
/* fzgx:end fn_1_E57CC */

/* fzgx:begin fn_1_E57D4 */
void * fn_1_E57D4(void *base) {
    return (char *)base + 0x38;
}
/* fzgx:end fn_1_E57D4 */

/* fzgx:begin fn_1_E57DC */
void * fn_1_E57DC(void *base) {
    return (char *)base + 0x6c;
}
/* fzgx:end fn_1_E57DC */

/* fzgx:begin fn_1_E57E4 */
f32 fn_1_E57E4(void *base) {
    return *(f32 *)((char *)base + 0x84);
}
/* fzgx:end fn_1_E57E4 */

/* fzgx:begin fn_1_E57EC */
f32 fn_1_E57EC(void *base) {
    return *(f32 *)((char *)base + 0x28);
}
/* fzgx:end fn_1_E57EC */

/* fzgx:begin fn_1_E57F4 */
void fn_1_E57F4(void *base, f32 value) {
    *(f32 *)((char *)base + 0x4) = value;
}
/* fzgx:end fn_1_E57F4 */

/* fzgx:begin fn_1_E57FC */
// Initializes the object's 12-byte value, clearing it or copying from the source.
void fn_1_E57FC(void *object, void *source) {
    if (source == 0) {
        fn_80008BEC((u8 *)object + 0x44, 0, 0xc);
    } else {
        fn_80008BA8((u8 *)object + 0x44, source, 0xc);
    }
}
/* fzgx:end fn_1_E57FC */

/* fzgx:begin fn_1_E5840 */
// Clears or copies the object's 12-byte value at offset 0x78.
void fn_1_E5840(void *base, const void *value) {
    if (value == 0) {
        fn_80008BEC((char *)base + 0x78, 0, 0xc);
    } else {
        fn_80008BA8((char *)base + 0x78, (void *)value, 0xc);
    }
}
/* fzgx:end fn_1_E5840 */

/* fzgx:begin fn_1_E5884 */
// Resets the object's three-component value or copies a replacement into it.
void fn_1_E5884(void *base, void *value) {
    if (value == 0) {
        f32 reset_value = lbl_1_rodata_67A8;

        *(f32 *)((char *)base + 0xfc) = reset_value;
        *(f32 *)((char *)base + 0xf8) = reset_value;
        *(f32 *)((char *)base + 0xf4) = reset_value;
    } else {
        fn_80008BA8((char *)base + 0xf4, value, 0xc);
    }
}
/* fzgx:end fn_1_E5884 */

/* fzgx:begin fn_1_E58CC */
// Copies the supplied three-word value, or the shared default when no value is provided.
void fn_1_E58CC(void *base, const void *value) {
    if (value == 0) {
        u32 default_value[3];

        default_value[0] = lbl_1_rodata_6A8C[0];
        default_value[1] = lbl_1_rodata_6A8C[1];
        default_value[2] = lbl_1_rodata_6A8C[2];
        fn_80008BA8((char *)base + 0x128, default_value, 0xc);
    } else {
        fn_80008BA8((char *)base + 0x128, (void *)value, 0xc);
    }
}
/* fzgx:end fn_1_E58CC */

/* fzgx:begin fn_1_E5930 */
void fn_1_E5930(void *base, u64 mask) {
    u32 value13c = *(u32 *)((char *)base + 0x13c);
    u32 value138 = *(u32 *)((char *)base + 0x138);
    *(u32 *)((char *)base + 0x13c) = value13c | (u32)mask;
    *(u32 *)((char *)base + 0x138) = value138 | (u32)(mask >> 32);
}
/* fzgx:end fn_1_E5930 */

/* fzgx:begin fn_1_E594C */
struct fn_1_E594C_Arg0 {
    u8 pad_0[0x138];
    u64 flags;
};

void fn_1_E594C(struct fn_1_E594C_Arg0 *obj, u64 mask) {
    obj->flags &= ~mask;
}
/* fzgx:end fn_1_E594C */

/* fzgx:begin fn_1_E5970 */
void fn_1_E5970(void *base, f32 value) {
    *(f32 *)((char *)base + 0x18) = value;
}
/* fzgx:end fn_1_E5970 */

/* fzgx:begin fn_1_E5978 */
void fn_1_E5978(void *base, f32 value) {
    *(f32 *)((char *)base + 0x1c) = value;
}
/* fzgx:end fn_1_E5978 */

/* fzgx:begin fn_1_E5980 */
// fn_1_E5980: Store float value at offset 0x20 in base pointer
void fn_1_E5980(void *base, f32 value) {
    *(f32 *)((char *)base + 0x20) = value;
}
/* fzgx:end fn_1_E5980 */

/* fzgx:begin fn_1_E5988 */
void fn_1_E5988(void *base, void *value) {
    if (value == NULL) {
        fn_80008BEC(((char *)base + 0x54), 0, 0xC);
    } else {
        fn_80008BA8(((char *)base + 0x54), value, 0xC);
    }

    if (value == NULL) {
        fn_80008BEC(((char *)base + 0x60), 0, 0xC);
    } else {
        fn_80008BA8(((char *)base + 0x60), value, 0xC);
    }
}
/* fzgx:end fn_1_E5988 */

/* fzgx:begin fn_1_E5A0C */
void fn_1_E5A0C(void *base, void *value) {
    if (value == NULL) {
        fn_80008BEC(((char *)base + 0x2C), 0, 0xC);
    } else {
        fn_80008BA8(((char *)base + 0x2C), value, 0xC);
    }
}
/* fzgx:end fn_1_E5A0C */

/* fzgx:begin fn_1_E5A50 */
void fn_1_E5A50(void *base, void *value) {
    if (value == NULL) {
        fn_80008BEC(((char *)base + 0x38), 0, 0xC);
    } else {
        fn_80008BA8(((char *)base + 0x38), value, 0xC);
    }
}
/* fzgx:end fn_1_E5A50 */

/* fzgx:begin fn_1_E5A94 */
void fn_1_E5A94(void *base, void *value) {
    if (value == NULL) {
        fn_80008BEC(((char *)base + 0x6C), 0, 0xC);
    } else {
        fn_80008BA8(((char *)base + 0x6C), value, 0xC);
    }
}
/* fzgx:end fn_1_E5A94 */

/* fzgx:begin fn_1_E5AD8 */
void fn_1_E5AD8(void *base, f32 value) {
    *(f32 *)((char *)base + 0x28) = value;
}
/* fzgx:end fn_1_E5AD8 */

/* fzgx:begin fn_1_E5AE0 */
void fn_1_E5AE0(s16 a, s16 b, f32 w, f32 h) {
    u32 flag = ((lbl_1_rodata_6A98)[0]);
    Vec3 o1;
    Vec3 o2;
    s16 i;
    f32 xpos;
    f32 zpos;
    f32 stepx;
    f32 stepz;
    f32 cur;

    fn_1_57714(6);
    stepx = w / a;
    stepz = h / b;
    xpos = 0.5f * -w;
    zpos = 0.5f * -h;
    cur = xpos;
    for (i = 0; i < a + 1; i++) {
        fn_80008BEC(&o1, 0, 0xC);
        fn_80008BEC(&o2, 0, 0xC);
        o2.x = cur;
        o1.x = cur;
        o1.z = zpos;
        o2.z = -zpos;
        fn_1_5773C(&o1, &o2, (u8 *)&flag);
        cur += stepx;
    }
    for (i = 0; i < b + 1; i++) {
        fn_80008BEC(&o1, 0, 0xC);
        fn_80008BEC(&o2, 0, 0xC);
        o2.z = zpos;
        o1.z = zpos;
        o1.x = xpos;
        o2.x = -xpos;
        fn_1_5773C(&o1, &o2, (u8 *)&flag);
        zpos += stepz;
    }
}
/* fzgx:end fn_1_E5AE0 */
