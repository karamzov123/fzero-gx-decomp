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
extern void fn_1_E52F8(PhysObj *, void (*)(const char *, ...));
extern f32 lbl_8006D534(Vec3 *a, Vec3 *b);
extern void lbl_8006D5F0(Vec3 *a, Vec3 *out, f32 scale);
extern f32 lbl_8006D668(void *);
extern u32 lbl_801A63C0;
extern void fn_1_E5840(void *base, const void *value);
extern void lbl_8006E1C0(void *, void *);
extern void fn_8006E978(f32 *arg0, Vec3 *arg1, Vec3 *arg2);
extern void mathutil_mtxA_from_quat(void *);
extern f32 fn_1_9E14C(f32, u32, u32);
extern f32 fn_1_9E194(u32, void *, f32);
extern void fn_1_A5594(u32 arg0, Vec3 *pos);
extern CarBody *fn_1_86254(s32 index);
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
extern void fn_1_E87A4(f32, f32);
extern u8 lbl_1_bss_9C;
extern u32 lbl_801A6410;
extern void fn_1_46B4(u32 arg0, u32 arg1, const char *arg2, int arg3);
extern void fn_1_8D168(Sig_fn_1_8D168_Fn1_8D168State *);
extern f32 fn_1_A71AC(void);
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
extern void fn_1_4E92C(LocalStruct *, u32, u16, u16, u32);
extern void fn_1_DE9C4(PhysObj *arg0);
extern void fn_1_DE4B0(PhysObj *obj, Vec3 *dir);
extern void fn_1_E1934(PhysObj *obj, PhysObj *base, s16 limit);
extern s8 fn_1_86624(void);
extern s32 fn_1_DFBBC(CarBody *car, PhysObj *obj);
extern s32 fn_1_E07B8(PhysObj *obj);
extern void lbl_8006E13C(void *);
extern void fn_1_E3C38(PhysObj *objs, s16 count);
extern void fn_1_4AE0C(const char* format, ...);
extern void fn_1_496FC(f32 value1, f32 value2);
extern void fn_1_4955C(f32 value1, f32 value2);
extern void fn_1_A8EF8(s16, s16);
extern f32 __fabsf(f32);
extern void fn_1_49514(void *color);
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
extern void *game_camera_get(void);

char *lbl_1_data_3DCC8[6] = {"PYLON", "FLAG0", "ROCK", "SROCK", "COIN", "ETANK"};

/* fzgx-tu: fn_1_DCFA4 */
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
s16 lbl_1_bss_7B14C;
s16 lbl_1_bss_7B14E;
Vec3 lbl_1_bss_7B150;
Vec3 lbl_1_bss_7B15C;
f32 lbl_1_bss_7B168;
Vec3 lbl_1_bss_7B16C;
s16 lbl_1_bss_7B178;
s16 lbl_1_bss_7B17A;
s16 lbl_1_bss_7B17C;
s16 lbl_1_bss_7B17E;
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

/* fzgx-tu: fn_1_DD4DC */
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

/* fzgx-tu: fn_1_DD890 */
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

/* WARNING: compiler-diff device, not original code: stripped-function stand-in. Retail's pool word after
 * fn_1_DD890's int-to-float constant is -0.98f / 360 (-0.0027222224f), read by no function of the TU: the
 * literal of a function the linker stripped. This stand-in creates it at that position and is stripped too. */
static f32 phys_stripped_DD890(f32 x) {
    return x * -0.0027222223579883575f;
}

/* fzgx-tu: fn_1_DDF80 */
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

/* fzgx-tu: fn_1_DE180 */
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

/* fzgx-tu: fn_1_DE4B0 */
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

/* fzgx-tu: fn_1_DE9C4 */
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

/* WARNING: compiler-diff device, not original code: stripped-function stand-in. Retail's pool holds a
 * {0, 1, 0} vector initializer ahead of fn_1_DEDC4's own up vector that no function of the TU reads: the
 * initializer image of a function the linker stripped. This stand-in creates it and is stripped too. */
static void phys_stripped_DE9C4(Vec3 *out) {
    Vec3 up = {0.0f, 1.0f, 0.0f};
    *out = up;
}

/* fzgx-tu: fn_1_DEDC4 */
/* bg_for.c's literal pool up to the first half of the 0x98 table, so this function's literals and its
 * {0, 1, 0} initializer land at retail's offsets (0xA4-0xBC) */


/* as in fn_1_DFBBC and fn_1_DF2A4: retail reloads every field at each use and keeps the
 * side test's component loads as named values */
/* WARNING: compiler-diff device, not original code: opt_common_subs off; removal changes 364 disassembly lines (bg_for/fn_1_DEDC4.c) */
#pragma opt_common_subs off
/* WARNING: compiler-diff device, not original code: opt_dead_assignments off; removal changes 44 disassembly lines (bg_for/fn_1_DEDC4.c) */
#pragma opt_dead_assignments off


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

/* fzgx-tu: fn_1_DF2A4 */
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

/* fzgx-tu: fn_1_DF6AC */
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

/* fzgx-tu: fn_1_DFBBC */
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

/* fzgx-tu: fn_1_E07B8 */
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

/* fzgx-tu: fn_1_E1408 */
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

/* fzgx-tu: fn_1_E1934 */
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

/* fzgx-tu: fn_1_E1A00 */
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

u8 lbl_1_data_3DDA8[0xC] = "FavpwrsnftT";

/* fzgx-tu: fn_1_E1C10 */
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
                                   "phys.c", 0x7b7);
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
                                   "phys.c", 0x7b7);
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
                                   "phys.c", 0x7b7);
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
                                   "phys.c", 0x7b7);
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
                                   "phys.c", 0x7b7);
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
                                   "phys.c", 0x7b7);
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

/* fzgx-tu: fn_1_E1E9C */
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
s16 result;
fn_1_E1E9C_Obj_1_data_2A7E0_At3C *state;
s32 i;
fn_1_E1E9C_PhysEntry *entry;
s16 j;
state = ((fn_1_E1E9C_Obj_1_data_2A7E0 *)&lbl_1_data_2A7E0)->unk_3C;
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
strcpy(buf, "LIGS_ENEBALL01");
for (i = 0; i < (s32)((fn_1_E1E9C_Obj_1_bss_3BE0_Target *)lbl_1_bss_3BE0)->unk_48; i++) { if (fn_8006FC5C((*(fn_1_E1E9C_PhysEntry **)(((fn_1_E1E9C_Obj_1_bss_3BE0_Target *)lbl_1_bss_3BE0)->unk_54 + i * 0x40 + 8))->info->name, buf, strlen(buf))) { result = i; break; } } ;
strcpy(buf, "LIGS_ENERING01_A_LOD");
for (i = 0; i < (s32)((fn_1_E1E9C_Obj_1_bss_3BE0_Target *)lbl_1_bss_3BE0)->unk_48; i++) { if (fn_8006FC5C((*(fn_1_E1E9C_PhysEntry **)(((fn_1_E1E9C_Obj_1_bss_3BE0_Target *)lbl_1_bss_3BE0)->unk_54 + i * 0x40 + 8))->info->name, buf, strlen(buf))) { obj->unk_10[0] = i; break; } } ;
strcpy(buf, "LIGS_ENERING02_A_LOD");
for (i = 0; i < (s32)((fn_1_E1E9C_Obj_1_bss_3BE0_Target *)lbl_1_bss_3BE0)->unk_48; i++) { if (fn_8006FC5C((*(fn_1_E1E9C_PhysEntry **)(((fn_1_E1E9C_Obj_1_bss_3BE0_Target *)lbl_1_bss_3BE0)->unk_54 + i * 0x40 + 8))->info->name, buf, strlen(buf))) { obj->unk_10[1] = i; break; } } ;
strcpy(buf, "LIGS_ENERING03_A_LOD");
for (i = 0; i < (s32)((fn_1_E1E9C_Obj_1_bss_3BE0_Target *)lbl_1_bss_3BE0)->unk_48; i++) { if (fn_8006FC5C((*(fn_1_E1E9C_PhysEntry **)(((fn_1_E1E9C_Obj_1_bss_3BE0_Target *)lbl_1_bss_3BE0)->unk_54 + i * 0x40 + 8))->info->name, buf, strlen(buf))) { obj->unk_10[2] = i; break; } } ;
break;
case 1:
strcpy(buf, "POD");
for (i = 0; i < (s32)((fn_1_E1E9C_Obj_1_bss_3BE0_Target *)lbl_1_bss_3BE0)->unk_48; i++) { if (fn_8006FC5C((*(fn_1_E1E9C_PhysEntry **)(((fn_1_E1E9C_Obj_1_bss_3BE0_Target *)lbl_1_bss_3BE0)->unk_54 + i * 0x40 + 8))->info->name, buf, strlen(buf))) { result = i; break; } } ;
strcpy(buf, "ENELING01");
for (i = 0; i < (s32)((fn_1_E1E9C_Obj_1_bss_3BE0_Target *)lbl_1_bss_3BE0)->unk_48; i++) { if (fn_8006FC5C((*(fn_1_E1E9C_PhysEntry **)(((fn_1_E1E9C_Obj_1_bss_3BE0_Target *)lbl_1_bss_3BE0)->unk_54 + i * 0x40 + 8))->info->name, buf, strlen(buf))) { obj->unk_10[0] = i; break; } } ;
strcpy(buf, "ENELING02");
for (i = 0; i < (s32)((fn_1_E1E9C_Obj_1_bss_3BE0_Target *)lbl_1_bss_3BE0)->unk_48; i++) { if (fn_8006FC5C((*(fn_1_E1E9C_PhysEntry **)(((fn_1_E1E9C_Obj_1_bss_3BE0_Target *)lbl_1_bss_3BE0)->unk_54 + i * 0x40 + 8))->info->name, buf, strlen(buf))) { obj->unk_10[1] = i; break; } } ;
strcpy(buf, "ENEFLASH01");
for (i = 0; i < (s32)((fn_1_E1E9C_Obj_1_bss_3BE0_Target *)lbl_1_bss_3BE0)->unk_48; i++) { if (fn_8006FC5C((*(fn_1_E1E9C_PhysEntry **)(((fn_1_E1E9C_Obj_1_bss_3BE0_Target *)lbl_1_bss_3BE0)->unk_54 + i * 0x40 + 8))->info->name, buf, strlen(buf))) { obj->unk_10[2] = i; break; } } ;
break;
case 4:
strcpy(buf, "COIN");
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

/* fzgx-tu: fn_1_E252C */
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
    t1 = fn_1_E86FC( (StringValueTable*)((Sig_fn_1_E86FC_StringValueTable *)t0), "IWA");
    arg2->unk_0 = t1;
    if (t1 == 0) {
    t2 = fn_1_E86FC( (StringValueTable*)((Sig_fn_1_E86FC_StringValueTable *)lbl_1_bss_384B4.unk_0), "IWA");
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
    t4 = fn_1_E86FC( (StringValueTable*)((Sig_fn_1_E86FC_StringValueTable *)t3), "IWA");
    arg2->unk_0 = t4;
    if (t4 == 0) {
    t5 = fn_1_E86FC( (StringValueTable*)((Sig_fn_1_E86FC_StringValueTable *)lbl_1_bss_384B4.unk_0), "IWA");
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

/* fzgx-tu: fn_1_E2AE8 */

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
    s16 n;
    fn_1_E2AE8_Obj *obj;
    s16 j;
    u8 *str;
    fn_1_E2AE8_Obj *list;
    s16 i;
    s16 *p;
    s16 k;
    f32 ftmp;
    s32 a;
    s32 b;
    s32 c;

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
            Vec3 lv = {0.0f, 1.0f, 0.0f};
            s16 arr[80] = {
            262, 2, 88, 166, 88, 166, 88, 166, 88, 166,
            88, 166, 88, 166, 88, 166, 88, 166, 254, 1,
            88, 166, 88, 166, 88, 167, 88, 167, 88, 167,
            88, 167, 88, 167, 88, 167, 90, 168, 92, 168,
            256, 2, 95, 168, 92, 168, 254, 0, 254, 0,
            254, 0, 254, 0, 254, 0, 254, 0, 254, 0,
            254, 0, 254, 0, 254, 0, 258, 2, 2, 259,
            254, 1, 254, 1, 254, 1, 254, 1, 254, 1
        };
            obj = list;
            p = arr;
            for (k = 0; k < n; k++) {
                obj->s_100 = *p;
                c = obj->s_100;
                obj->s_10c = c;
                obj->s_108 = c;
                obj->s_104 = c;
                if (obj->s_100 > 0x50 && obj->s_100 < 0xc8) {
                    f32 neg = -1.0f;
                    psvec_scale(&lv.x, neg, &obj->v_128.x);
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
                Vec3 vtmp;
                psvec_scale(&obj->v_128.x, 0.5f * obj->f_84, &vtmp.x);
                psvec_add(&obj->v_54.x, &vtmp.x, &obj->v_54.x);
                psvec_add(&obj->v_60.x, &vtmp.x, &obj->v_60.x);
            }
            fn_80008BA8(&obj->v_11c.x, &obj->v_128.x, 12);
            obj = (fn_1_E2AE8_Obj *)((u8 *)obj + 0x1a8);
        }
    }
}
#pragma opt_dead_assignments reset

/* fzgx-tu: fn_1_E2DCC */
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

/* WARNING: compiler-diff device, not original code: stripped-function stand-in. Retail's .rodata holds a
 * nine-float table {-3, 3, -3, 3, 10, 0.5, 0.5, 0.5, 0.5} ahead of fn_1_E3324's literals that no function of the
 * TU reads (a later -3.0f literal is not merged with it, so it is an object): the table of a function the linker
 * stripped. This stand-in creates it in place and is stripped too. */
static f32 phys_stripped_table(s32 i, f32 x) {
    static const f32 table[9] = {-3.0f, 3.0f, -3.0f, 3.0f, 10.0f, 0.5f, 0.5f, 0.5f, 0.5f};
    return table[i] * x;
}

/* fzgx-tu: fn_1_E3324 */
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
        fn_1_E87A4(320.0f, 224.0f);
        lbl_1_bss_7AEB8.flags |= 0x80000000;
    } else {
        lbl_1_bss_7AEB8.flags &= ~0x80000000;
    }
}

/* fzgx-tu: fn_1_E35F0 */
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
    fn_1_46B4(lbl_801A6410, v0, "phys.c", 2647);
    lbl_1_bss_7AE88 = 0;
    lbl_1_bss_7AE8C = 0;
    }
    v1 = lbl_1_bss_7AE90;
    if (v1 != 0) {
    fn_1_46B4(lbl_801A6410, v1, "phys.c", 2648);
    lbl_1_bss_7AE90 = 0;
    lbl_1_bss_7AE94 = 0;
    }
    v2 = lbl_1_bss_7AE98;
    if (v2 != 0) {
    fn_1_46B4(lbl_801A6410, v2, "phys.c", 2649);
    lbl_1_bss_7AE98 = 0;
    lbl_1_bss_7AE9C = 0;
    }
    v3 = lbl_1_bss_7AEA0;
    if (v3 != 0) {
    fn_1_46B4(lbl_801A6410, v3, "phys.c", 2650);
    lbl_1_bss_7AEA0 = 0;
    lbl_1_bss_7AEA4 = 0;
    }
    v4 = lbl_1_bss_7AEA8;
    if (v4 != 0) {
    fn_1_46B4(lbl_801A6410, v4, "phys.c", 2651);
    lbl_1_bss_7AEA8 = 0;
    lbl_1_bss_7AEAC = 0;
    }
    v5 = lbl_1_bss_7AEB0;
    if (v5 != 0) {
    fn_1_46B4(lbl_801A6410, v5, "phys.c", 2652);
    lbl_1_bss_7AEB0 = 0;
    lbl_1_bss_7AEB4 = 0;
    }
}

/* fzgx-tu: fn_1_E3778 */
#include "game/main_rel/phys_types.h"
#include "types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/bg_for.h"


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

/* fzgx-tu: fn_1_E38D4 */
#include "types.h"
#include "game/pad.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/phys.h"

extern void fn_1_8D1C8(void *object, void (*callback)(void), int arg);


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
                fn_1_DD890((PhysObj *)entry);
            }
        }
    }
    fn_1_9CC40();
}

/* fzgx-tu: fn_1_E39F0 */
#include "game/main_rel/phys_types.h"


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
        *(GXColor *)&sp8.unk_38 = (GXColor){0, 0, 0, 0};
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
                        fn_1_DD890((PhysObj *)obj);
                    }
                }
            }
        }
    }
    fn_1_9CC40();
}

/* fzgx-tu: fn_1_E3C38 */
#include "mathutil_vec_dot_prod.h"
#include "game/main_rel/phys_types.h"
#include "game/vec3.h"
#include "ppc_intrinsics.h"
#include "types.h"
#include "game/pad.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/phys.h"


#include "psvec.h"


/* local view of one physics object (0x1A8 bytes) */

/* local view of a machine */


static inline f32 fn_1_E3C38_len2(Vec3 *v) {
    f32 x = v->x;
    f32 sq = x * x;
    f32 y = v->y;
    f32 z = v->z;

    sq = y * y + sq;
    sq = z * z + sq;
    return sq;
}

static inline f32 fn_1_E3C38_dot(Vec3 *a, Vec3 *b) {
    return mathutil_vec_dot_prod(a, b);
}

/* out = a x b, all inputs read before the stores; read order as fn_1_DE180_cross (bg_for.c), b->y last */
static inline void fn_1_E3C38_cross(Vec3 *a, Vec3 *b, Vec3 *out) {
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

/* acc += v * s, through tmp */
static inline void fn_1_E3C38_scale_add(Vec3 *acc, Vec3 *v, f32 s, Vec3 *tmp) {
    psvec_scale(v, s, tmp);
    psvec_add(acc, tmp, acc);
}

static inline f32 fn_1_E3C38_min1(f32 x) {
    if (x < 1.0f) {
        return x;
    }
    return 1.0f;
}

static inline f32 fn_1_E3C38_max0(f32 x) {
    if (x > 0.0f) {
        return x;
    }
    return 0.0f;
}

/* fn_1_DFBBC for each machine against this object; in its own inline, retail's counter zero doubles as the
 * 64-bit mask zero (li r29,0) */
static inline void fn_1_E3C38_hit_cars(PhysObj *obj) {
    CarBody *car;
    s16 j;
    s16 n;

    n = fn_1_86624();
    if ((obj->unk_138 & 0x10) != 0) {
        return;
    }
    for (j = 0; j < n; j++) {
        car = fn_1_86254(j);
        if ((obj->unk_138 & 0x200000000ULL) == 0 || car->unk_474 != -1) {
            fn_1_DFBBC(car, obj);
        }
    }
}

/* out = (a x b) x b, normalised; the same steps as fn_1_DE180_perp (bg_for.c) */
static inline void fn_1_E3C38_perp(Vec3 *a, Vec3 *b, Vec3 *out) {
    Vec3 *n = out;

    fn_1_E3C38_cross(a, b, out);
    fn_1_E3C38_cross(out, b, out);
    if (fn_1_E3C38_len2(out) > 0.0f) {
        lbl_8006D668(n);
    }
}

static inline void fn_1_E3C38_flip(Vec3 *v) {
    psvec_scale(v, -1.0f, v);
}

static inline void fn_1_E3C38_bounce(PhysObj *obj, Vec3 *v, Vec3 *c, f32 len, f32 side) {
    fn_80008BA8(v, &obj->unk_2C, 12);
    fn_1_E3C38_perp(v, &obj->unk_11C, c);
    if (!(fn_1_E3C38_dot(v, c) > 0.0f)) {
        fn_1_E3C38_flip(c);
    }
    psvec_scale(c, len * side, c);
    fn_80008BA8(&obj->unk_2C, c, 12);
}

/* the second pass's per-object step; inlined below a raised size limit, as retail inlines it (its scale
 * factors expand after the respawn scale, which gives retail's saved-FPR order) */
#pragma inline_max_size(2000)
static inline void fn_1_E3C38_move(PhysObj *obj) {
    f32 len;
    f32 dot;
    f32 push;
    f32 side;
    f32 k;
    Vec3 v;
    Vec3 tmp;
    Vec3 c;
    Vec3 f;
    Vec3 s;
    Vec3 g;

    if ((obj->unk_138 & 0x1000000000ULL) != 0) {
        fn_1_DE9C4(obj);
    } else if (obj->unk_54.y < -10000.0f) {
        obj->unk_138 |= 3;
    } else {
        if ((obj->unk_138 & 8) == 0) {
            fn_1_E3C38_scale_add(&obj->unk_2C, &obj->unk_128, -0.0027222223579883575f * obj->unk_1C, &g);
        }
        if (0.0f != obj->unk_28 && (obj->unk_138 & 0x100) == 0) {
            fn_1_E3C38_scale_add(&obj->unk_2C, &obj->unk_44, -obj->unk_28, &f);
            fn_1_E3C38_scale_add(&obj->unk_6C, &obj->unk_6C, -fn_1_E3C38_min1(obj->unk_28 / obj->unk_1C), &s);
        }
        fn_1_DE4B0(obj, &obj->unk_11C);
        if ((obj->unk_138 & 0x8000) != 0) {
            len = lbl_8006D0B4(fn_1_E3C38_len2(&obj->unk_2C));
            if ((obj->unk_138 & 0x10000000) == 0 || 0.0f != len) {
                dot = lbl_8006D534(&obj->unk_2C, &obj->unk_11C);
                if (!(dot > 0.0f)) {
                    k = -(((obj->unk_138 & 0x10000000) != 0) ? obj->unk_20 : obj->unk_24);
                    push = dot * (k * len);
                    side = lbl_8006D0B4(1.0f - (f32)(dot * dot));
                    fn_1_E3C38_bounce(obj, &v, &c, len, side);
                    if ((obj->unk_138 & 0x10000000) != 0) {
                        lbl_8006D5F0(&obj->unk_2C, &tmp, -push);
                    } else {
                        lbl_8006D5F0(&obj->unk_44, &tmp, -push);
                    }
                    psvec_add(&tmp, &obj->unk_2C, &obj->unk_2C);
                }
            }
        }
        if ((obj->unk_138 & 0x2000) == 0) {
            fn_1_E3C38_scale_add(&obj->unk_44, &obj->unk_2C, 1.0f / obj->unk_1C, &obj->unk_38);
        }
    }
}

void fn_1_E3C38(PhysObj *objs, s16 count) {
    PhysObj *cur;
    PhysObj *p;
    PhysObj *obj;
    CarBody *car;
    s16 i2;
    s16 i;
    s16 j;
    s32 found;
    Vec3 d;
    Vec3 h;
    Vec3 up;

    if (count <= 0) {
        return;
    }

    for (cur = objs, i = 0; i < count; cur++, i++) {
        cur->unk_148 = 0;
        if ((cur->unk_138 & 2) == 0) {
            if ((cur->unk_138 & 0x40000000) != 0) {
                cur->unk_14C = lbl_801A66A0;
            }
            if (lbl_801A66A0 - cur->unk_14C > 4) {
                cur->unk_138 &= ~0x8000ULL;
                cur->unk_138 &= ~0x8000000ULL;
            }
            if ((cur->unk_138 & 0x8000) != 0) {
                cur->unk_150 = lbl_801A66A0;
            }
            if (lbl_801A66A0 - cur->unk_150 > 4) {
                cur->unk_138 &= ~0x100000000ULL;
            }
            if ((cur->unk_138 & 0x100000000ULL) == 0) {
                cur->unk_158 = 0;
            }
            cur->unk_138 &= ~0xE0000000ULL;
            cur->unk_144 = 0;
            fn_80008BEC(&cur->unk_2C, 0, 12);
        }
        if ((cur->unk_138 & 2) == 0) {
            cur->unk_138 &= ~0x80ULL;
            cur->unk_138 &= ~0x400000ULL;
            cur->unk_138 &= ~0x100000ULL;
        }
    }

    for (cur = objs, j = 0; j < count; cur++, j++) {
        if ((cur->unk_138 & 2) != 0) {
            continue;
        }
        fn_1_E3C38_move(cur);
    }

    for (cur = objs, i = 0; i < count; cur++, i++) {
        if ((cur->unk_138 & 2) == 0) {
            /* WARNING: compiler-diff device, not original code: retail calls fn_1_E1934 here although it is an
             * auto-inline candidate (its own block layout is the saved-for-inlining one); calling it through a
             * block-scope redeclaration keeps the bl without inlining. Cause unknown (docs/TU_COLLAPSE.md, phys.c). */
            extern void fn_1_E1934(PhysObj *, PhysObj *, s16);
            fn_1_E1934(cur, objs, count);
        }
    }

    for (p = objs, i2 = 0; i2 < count; p++, i2++) {
        if ((p->unk_138 & 2) != 0) {
            continue;
        }
        fn_1_E3C38_hit_cars(p);
    }

    for (cur = objs, i2 = 0; i2 < count; cur++, i2++) {
        if ((cur->unk_138 & 2) == 0) {
            fn_1_E07B8(cur);
        }
    }

    for (obj = objs, i2 = 0; i2 < count; obj++, i2++) {
        if ((obj->unk_138 & 2) != 0) {
            continue;
        }
        if ((obj->unk_138 & 0x2000) == 0) {
            fn_80008BA8(&obj->unk_60, &obj->unk_54, 12);
            obj->unk_50 = lbl_8006D0B4(fn_1_E3C38_len2(&obj->unk_44));
            if (PPC_FABS(obj->unk_50) < 1.1920928955078125e-07) {
                obj->unk_138 |= 0x10000000;
                fn_1_E57FC(obj, 0);
            } else {
                obj->unk_138 &= ~0x10000000ULL;
                psvec_add(&obj->unk_54, &obj->unk_44, &obj->unk_54);
            }
            psvec_add(&obj->unk_78, &obj->unk_6C, &obj->unk_78);
        }
        if ((obj->unk_138 & 0x10000000000ULL) != 0) {
            if (obj->unk_C0 != -1) {
                if (lbl_801A66A0 - obj->unk_C0 > obj->unk_BC) {
                    obj->unk_4 = fn_1_E3C38_max0(obj->unk_4 - 0.05000000074505806f);
                }
                if (obj->unk_4 <= 0.0f) {
                    obj->unk_138 |= 0x10;
                    found = 1;
                    for (j = 0; j < fn_1_86624(); j++) {
                        car = fn_1_86254(j);
                        psvec_sub(&car->pos, &obj->unk_94, &d);
                        if (fn_1_E3C38_len2(&d) < 22500.0f) {
                            found = 0;
                            break;
                        }
                    }
                    if ((obj->unk_138 & 0x20000000000ULL) != 0) {
                        if (found == 1) {
                            obj->unk_C0 = -1;
                            obj->unk_BC = 600;
                            if ((obj->unk_138 & 0x800) != 0) {
                                fn_1_E5988(obj, &obj->unk_94);
                                fn_1_E58CC(obj, &obj->unk_A0);
                            } else {
                                fn_1_E5988(obj, 0);
                                up = (Vec3){0.0f, 1.0f, 0.0f};
                                fn_1_E58CC(obj, &up);
                            }
                            fn_80008BA8(obj->unk_100, obj->unk_AC, 16);
                            fn_1_E1A00(obj, (u8 *)"Favwr");
                            if ((obj->unk_138 & 8) == 0) {
                                psvec_scale(&obj->unk_128, 0.5f * obj->unk_84, &h);
                                psvec_add(&obj->unk_54, &h, &obj->unk_54);
                                psvec_add(&obj->unk_60, &h, &obj->unk_60);
                            }
                        }
                    } else {
                        obj->unk_138 |= 3;
                    }
                }
            } else {
                obj->unk_4 = fn_1_E3C38_min1(0.05000000074505806f + obj->unk_4);
                if (obj->unk_4 >= 1.0f && (obj->unk_138 & 0x10) != 0) {
                    obj->unk_138 &= ~0x10ULL;
                }
            }
        }
        lbl_8006D7DC(&obj->unk_54);
        mathutil_mtxA_rotate_z((10430.3779296875f * obj->unk_78.z));
        mathutil_mtxA_rotate_y((10430.3779296875f * obj->unk_78.y));
        mathutil_mtxA_rotate_x((10430.3779296875f * obj->unk_78.x));
        lbl_8006E13C(&obj->unk_F4);
        lbl_8006DB74(obj->unk_C4);
    }
}

/* fzgx-tu: fn_1_E49D4 */
#include "types.h"
#include "game/pad.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/phys.h"


void fn_1_E49D4(void) {
    s16 i;

    for (i = 0; i < 6; i++) {
        fn_1_E3C38(fn_1_E54A8(i, 0), fn_1_E5430(i));
    }
}

/* fzgx-tu: fn_1_E4A38 */


#pragma opt_propagation off
void fn_1_E4A38(PhysObj *arg0, s16 arg1, s16 arg2, Cb arg3) {
    u32 v0;
    u32 v1;
    u32 v2;
    s32 v3;
    s16 v4;
    u32 t24;
    f32 *fv;
    char loc_8[0x20];

    if ((u32)arg3 == (u32)fn_1_4AE0C) {
        fn_1_496FC((s16)arg1, (s16)arg2);
        fn_1_4955C(0.4f, 0.4f);
    } else {
        if ((u32)arg3 == (u32)fn_1_A8DD4) {
            fn_1_A8EF8(arg1, arg2);
        }
    }
    v0 = ((u32 *)&arg0->unk_138)[1];
    if ((arg0->unk_138 & 0x20000) != 0) {
        arg3("%2d\n", fn_1_E5724(arg0));
        arg3("%2d\n", fn_1_E573C(arg0));
    } else {
        arg3("id  : %2d\n", fn_1_E5724(arg0));
        arg3("type: %s\n", lbl_1_data_3DCC8[fn_1_E572C(arg0)]);
        arg3("e   : %5.3f\n", fn_1_E57A4(arg0));
        arg3("m   : %5.3f\n", fn_1_E57AC(arg0));
        arg3("u   : %5.3f\n", fn_1_E57B4(arg0));
        arg3("mu  : %5.3f\n", fn_1_E57BC(arg0));
        arg3("k   : %5.3f\n", 60.0f * fn_1_E57EC(arg0));
        fv = fn_1_E57CC(arg0);
        arg3("F   : ");
        arg3("%5.3f ", fv[0]);
        arg3("%5.3f ", fv[1]);
        arg3("%5.3f\n", fv[2]);
        fv = fn_1_E57D4(arg0);
        arg3("a   : ");
        arg3("%5.3f ", fv[0]);
        arg3("%5.3f ", fv[1]);
        arg3("%5.3f\n", fv[2]);
        fv = ((void *)fn_1_E5750( (u8 *)(arg0)));
        arg3("v   : ");
        arg3("%5.3f ", fv[0]);
        arg3("%5.3f ", fv[1]);
        arg3("%5.3f\n", fv[2]);
        arg3("magv: %5.3f\n", fn_1_E5758( (u8 *)(arg0)));
        fv = ((void *)fn_1_E5748( (u8 *)(arg0)));
        arg3("pos : ");
        arg3("%5.3f ", fv[0]);
        arg3("%5.3f ", fv[1]);
        arg3("%5.3f\n", fv[2]);
        fv = fn_1_E57DC(arg0);
        arg3("w   : ");
        arg3("%5.3f ", fv[0]);
        arg3("%5.3f ", fv[1]);
        arg3("%5.3f\n", fv[2]);
        fv = ((void *)fn_1_E5760( (u8 *)(arg0)));
        arg3("rot : ");
        arg3("%5.3f ", fv[0]);
        arg3("%5.3f ", ((1)[fv]));
        arg3("%5.3f\n", ((2)[fv]));
        arg3("r   : %5.3f\n", fn_1_E57E4(arg0));
        fv = ((void *)fn_1_E5768( (u8 *)(arg0)));
        arg3("scl : ");
        arg3("%5.3f ", fv[0]);
        arg3("%5.3f ", fv[1]);
        arg3("%5.3f\n", fv[2]);
        arg3("sect: %3d\n", arg0->unk_100[0]);
        arg3("norm: ");
        arg3("%5.3f ", arg0->unk_128.x);
        arg3("%5.3f ", arg0->unk_128.y);
        arg3("%5.3f\n", arg0->unk_128.z);
        loc_8[0] = 0;
        v1 = ((u32 *)&arg0->unk_138)[1];
        if ((arg0->unk_138 & 0x80000000) != 0) {
            strcpy(loc_8, "Car ");
        }
        v2 = ((u32 *)&arg0->unk_138)[1];
        if ((arg0->unk_138 & 0x40000000) != 0) {
            strcat(loc_8, "Stg ");
        }
        v0 = ((u32 *)&arg0->unk_138)[1];
        if ((arg0->unk_138 & 0x20000000) != 0) {
            strcat(loc_8, "Phys ");
        }
        arg3("HIT : %s\n", loc_8);
        arg3("car :");
        v3 = 0;
        while ((s16)v3 < 32) {
            t24 = fn_1_E57C4(arg0);
            v4 = v3;
            if (((1 << v4) & t24) != 0) {
                arg3("%d ", v4);
            }
            v3++;
        }
        arg3("\n");
    }
}

#pragma opt_propagation reset

/* fzgx-tu: fn_1_E50F0 */
#include "game/main_rel/phys_types.h"
#include "types.h"
#include "game/pad.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/phys.h"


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

/* fzgx-tu: fn_1_E5164 */
#include "game/main_rel/phys_types.h"
typedef struct {
    f32 v0;
    f32 v1;
    f32 v2;
} Out;


void fn_1_E5164(void *arg0, Cb arg1) {
    Out out;
    struct { s16 value; } i;
    s16 v1;
    s16 v0;

    lbl_8006DCA4(arg0, arg1);
    fn_1_A71AC();
    fn_8006F828((u8 *)arg0 + 0x54, &out.v0);
    v1 = out.v1;
    v0 = out.v0;
    {
        const char *tab[47] = {"NODISP", "NOCALC", "INFO", "NOGRAVITY", "NOCOLI_CAR", "NOCOLI_STG", "NOCOLI_PHYS", "DISPVEC", "NOAIR", "INFCAR", "CARHIT_VANISH", "BY_COLIDATA", "FLG_INFO", "STOP", "CHK_BYCOL", "LAND", "UPD_LOAD_NRM", "ID_SECT_DISP", "NOSENT", "SENT", "COLI_DISP", "DISP_VELOCITY", "DISP_NORMAL", "NOCOLI_SENT", "USE_TRNSL", "OBEY_BG_OP", "DIF_SECT_OK", "STABLE", "STAY", "HIT_PHYS", "HIT_STG", "HIT_CAR", "LAND2STAND", "COLI_P_CAR", "OUTOF_CLIP", "GET", "OBEY_STCOLI", "USE_SHADOW", "IGN_UPVEC", "DMG_CAR", "LATE_VANISH", "RIVIVE", "EFFECT", "POST_BG", "FLG2", "FLG1", "FLG0"};

        if (arg1 == fn_1_4AE0C) {
            fn_1_496FC((s16)v0, (s16)v1);
            fn_1_4955C(0.4f, 0.4f);
        } else if (arg1 == fn_1_A8DD4) {
            fn_1_A8EF8(v0, v1);
        }
        for (i.value = 0; i.value < 0x40; i.value++) {
            if (((Obj *)arg0)->flags & (1 << i.value)) {
                arg1("%s\n", tab[i.value]);
            }
        }
    }
}

/* fzgx-tu: fn_1_E52F8 */
#include "game/main_rel/phys_types.h"
#include "types.h"
#include "rel/main_rel/phys.h"


typedef struct {
    u8 unk_00[0x50];
    f32 unk_50;
    u8 unk_54[0x10];
} Sig_fn_1_E52F8_Arg;


void fn_1_E52F8(PhysObj *arg0, void (*fmt)(const char *, ...))
{
    Sig_fn_8006F828_Fn8006F828Data v;
    s16 b;
    s16 a;

    lbl_8006DCA4(arg0, fmt);
    fn_1_A71AC();
    fn_8006F828(&arg0->unk_54, &v);
    b = v.value1;
    a = v.value0;
    if (fmt == fn_1_4AE0C) {
        fn_1_496FC(a, b);
        fn_1_4955C(0.4f, 0.4f);
    } else if (fmt == fn_1_A8DD4) {
        fn_1_A8EF8(a, b);
    }
    if (__fabsf(arg0->unk_50) < 1.1920928955078125e-07) {
        return;
    }
    fmt("%2.2f Km/H\n", 216.0 * arg0->unk_50);
    fmt("%2.2f m/f\n", arg0->unk_50);
}

/* WARNING: compiler-diff device, not original code: retail .data keeps the strings of a vector printer the
 * linker stripped between fn_1_E52F8's and fn_1_E5CC4's; this stand-in emits them in place and is stripped. */
static void phys_stripped_print_vec(const char *name, f32 *v, void (*fmt)(const char *, ...)) {
    fmt("%s : ", name);
    fmt("%2.2f ", v[0]);
    fmt("%2.2f ", v[1]);
    fmt("%2.2f\n", v[2]);
}

/* fzgx-tu: fn_1_E5430 */
#include "game/main_rel/phys_types.h"
s16 fn_1_E5430(s16 index) {

    switch (index) {
    case 0:
        return lbl_1_bss_7AE8C;
    case 1:
        return lbl_1_bss_7AE94;
    case 2:
        return lbl_1_bss_7AE9C;
    case 3:
        return lbl_1_bss_7AEA4;
    case 4:
        return lbl_1_bss_7AEAC;
    case 5:
        return lbl_1_bss_7AEB4;
    default:
        return -1;
    }
}

/* fzgx-tu: fn_1_E54A8 */
void * fn_1_E54A8(s16 type, s16 index) {

    switch (type) {
    case 0:
        return (void *)(lbl_1_bss_7AE88 + index * 0x1a8);
    case 1:
        return (void *)(lbl_1_bss_7AE90 + index * 0x1a8);
    case 2:
        return ((char *)lbl_1_bss_7AE98 + index * 0x1a8);
    case 3:
        return (void *)(lbl_1_bss_7AEA0 + index * 0x1a8);
    case 4:
        return (void *)(lbl_1_bss_7AEA8 + index * 0x1a8);
    case 5:
        return (void *)(lbl_1_bss_7AEB0 + index * 0x1a8);
    default:
        return (void *)0;
    }
}

/* fzgx-tu: fn_1_E5568 */
extern void fn_1_8D1C8(void *object, void (*callback)(void), int arg);


typedef struct { u8 pad[0x138]; u64 flags; u8 tail[0x68]; } E5568Entry;
static inline s16 E5568Count(s16 id) {
 switch(id) {
 case 0: return lbl_1_bss_7AE8C;
 case 1: return lbl_1_bss_7AE94;
 case 2: return lbl_1_bss_7AE9C;
 case 3: return lbl_1_bss_7AEA4;
 case 4: return lbl_1_bss_7AEAC;
 case 5: return lbl_1_bss_7AEB4;
 default: return -1;
 }
}
static inline E5568Entry *E5568Base(s16 id) {
 switch(id) {
 case 0: return (E5568Entry *)lbl_1_bss_7AE88;
 case 1: return (E5568Entry *)lbl_1_bss_7AE90;
 case 2: return (E5568Entry *)lbl_1_bss_7AE98;
 case 3: return (E5568Entry *)lbl_1_bss_7AEA0;
 case 4: return (E5568Entry *)lbl_1_bss_7AEA8;
 case 5: return (E5568Entry *)lbl_1_bss_7AEB0;
 default: return 0;
 }
}
static inline s16 E5568FlagCount(s16 id, u64 mask, u64 zero) {
 s32 i;
 s16 count = 0;
 s16 n = E5568Count(id);
 E5568Entry *base = E5568Base(id);
 for(i = 0; (s16)i < n; i++, base++) {
  if((base->flags & mask) != zero) count++;
 }
 return count;
}
s16 fn_1_E5568(s16 id) {
 s16 total = E5568Count(id);
 s16 count = E5568FlagCount(id, 0x800000000ULL, 0);
 return count == -1 ? count : (s16)(total - count);
}

/* fzgx-tu: fn_1_E5724 */
s16 fn_1_E5724(void *base) {
    return *(s16 *)((char *)base + 0x8);
}

/* fzgx-tu: fn_1_E572C */
s16 fn_1_E572C(void *base) {
    return *(s16 *)((char *)base + 0xA);
}

/* fzgx-tu: fn_1_E5734 */
// Returns the float at offset 4 of the object.
f32 fn_1_E5734(PhysObj *self) {
    return self->unk_4;
}

/* fzgx-tu: fn_1_E573C */
s16 fn_1_E573C(PhysObj *self) {
    return self->unk_100[0];
}

/* fzgx-tu: fn_1_E5748 */
// Returns a pointer to the member at offset 0x54.
u8 *fn_1_E5748(u8 *self) {
    return self + 0x54;
}

/* fzgx-tu: fn_1_E5750 */
// Returns a pointer to the member at offset 0x44.
u8 *fn_1_E5750(u8 *self) {
    return self + 0x44;
}

/* fzgx-tu: fn_1_E5758 */
f32 fn_1_E5758(u8 *self) {
    return *(f32 *)(self + 0x50);
}

/* fzgx-tu: fn_1_E5760 */
u8 *fn_1_E5760(u8 *self) {
    return self + 0x78;
}

/* fzgx-tu: fn_1_E5768 */
u8 *fn_1_E5768(u8 *self) {
    return self + 0xF4;
}

/* fzgx-tu: fn_1_E5770 */
struct fn_1_E5770_Arg0 {
    u8 pad_0[0x138];
    u64 unk_138;
};

s32 fn_1_E5770(struct fn_1_E5770_Arg0 *arg0, u32 arg1, u64 mask) {
    return (arg0->unk_138 & mask) ? 1 : 0;
}

/* fzgx-tu: fn_1_E57A4 */
f32 fn_1_E57A4(void *base) {
    return *(f32 *)((char *)base + 0x18);
}

/* fzgx-tu: fn_1_E57AC */
f32 fn_1_E57AC(void *base) {
    return *(f32 *)((char *)base + 0x1c);
}

/* fzgx-tu: fn_1_E57B4 */
f32 fn_1_E57B4(void *base) {
    return *(f32 *)((char *)base + 0x20);
}

/* fzgx-tu: fn_1_E57BC */
f32 fn_1_E57BC(void *base) {
    return *(f32 *)((char *)base + 0x24);
}

/* fzgx-tu: fn_1_E57C4 */
u32 fn_1_E57C4(void *base) {
    return *(u32 *)((char *)base + 0x148);
}

/* fzgx-tu: fn_1_E57CC */
void * fn_1_E57CC(void *base) {
    return (char *)base + 0x2c;
}

/* fzgx-tu: fn_1_E57D4 */
void * fn_1_E57D4(void *base) {
    return (char *)base + 0x38;
}

/* fzgx-tu: fn_1_E57DC */
void * fn_1_E57DC(void *base) {
    return (char *)base + 0x6c;
}

/* fzgx-tu: fn_1_E57E4 */
f32 fn_1_E57E4(void *base) {
    return *(f32 *)((char *)base + 0x84);
}

/* fzgx-tu: fn_1_E57EC */
f32 fn_1_E57EC(void *base) {
    return *(f32 *)((char *)base + 0x28);
}

/* fzgx-tu: fn_1_E57F4 */
void fn_1_E57F4(void *base, f32 value) {
    *(f32 *)((char *)base + 0x4) = value;
}

/* fzgx-tu: fn_1_E57FC */
// Initializes the object's 12-byte value, clearing it or copying from the source.
void fn_1_E57FC(void *object, void *source) {
    if (source == 0) {
        fn_80008BEC((u8 *)object + 0x44, 0, 0xc);
    } else {
        fn_80008BA8((u8 *)object + 0x44, source, 0xc);
    }
}

/* fzgx-tu: fn_1_E5840 */
// Clears or copies the object's 12-byte value at offset 0x78.
void fn_1_E5840(void *base, const void *value) {
    if (value == 0) {
        fn_80008BEC((char *)base + 0x78, 0, 0xc);
    } else {
        fn_80008BA8((char *)base + 0x78, (void *)value, 0xc);
    }
}

/* fzgx-tu: fn_1_E5884 */
// Resets the object's three-component value or copies a replacement into it.
void fn_1_E5884(void *base, void *value) {
    if (value == 0) {
        f32 reset_value = 1.0f;

        *(f32 *)((char *)base + 0xfc) = reset_value;
        *(f32 *)((char *)base + 0xf8) = reset_value;
        *(f32 *)((char *)base + 0xf4) = reset_value;
    } else {
        fn_80008BA8((char *)base + 0xf4, value, 0xc);
    }
}

/* fzgx-tu: fn_1_E58CC */
// Copies the supplied three-word value, or the shared default when no value is provided.
void fn_1_E58CC(void *base, const void *value) {
    if (value == 0) {
        Vec3 up = {0.0f, 1.0f, 0.0f};
        fn_80008BA8((char *)base + 0x128, &up, 0xc);
    } else {
        fn_80008BA8((char *)base + 0x128, (void *)value, 0xc);
    }
}

/* fzgx-tu: fn_1_E5930 */
void fn_1_E5930(void *base, u64 mask) {
    u32 value13c = *(u32 *)((char *)base + 0x13c);
    u32 value138 = *(u32 *)((char *)base + 0x138);
    *(u32 *)((char *)base + 0x13c) = value13c | (u32)mask;
    *(u32 *)((char *)base + 0x138) = value138 | (u32)(mask >> 32);
}

/* fzgx-tu: fn_1_E594C */
struct fn_1_E594C_Arg0 {
    u8 pad_0[0x138];
    u64 flags;
};

void fn_1_E594C(struct fn_1_E594C_Arg0 *obj, u64 mask) {
    obj->flags &= ~mask;
}

/* fzgx-tu: fn_1_E5970 */
void fn_1_E5970(void *base, f32 value) {
    *(f32 *)((char *)base + 0x18) = value;
}

/* fzgx-tu: fn_1_E5978 */
void fn_1_E5978(void *base, f32 value) {
    *(f32 *)((char *)base + 0x1c) = value;
}

/* fzgx-tu: fn_1_E5980 */
// fn_1_E5980: Store float value at offset 0x20 in base pointer
void fn_1_E5980(void *base, f32 value) {
    *(f32 *)((char *)base + 0x20) = value;
}

/* fzgx-tu: fn_1_E5988 */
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

/* fzgx-tu: fn_1_E5A0C */
void fn_1_E5A0C(void *base, void *value) {
    if (value == NULL) {
        fn_80008BEC(((char *)base + 0x2C), 0, 0xC);
    } else {
        fn_80008BA8(((char *)base + 0x2C), value, 0xC);
    }
}

/* fzgx-tu: fn_1_E5A50 */
void fn_1_E5A50(void *base, void *value) {
    if (value == NULL) {
        fn_80008BEC(((char *)base + 0x38), 0, 0xC);
    } else {
        fn_80008BA8(((char *)base + 0x38), value, 0xC);
    }
}

/* fzgx-tu: fn_1_E5A94 */
void fn_1_E5A94(void *base, void *value) {
    if (value == NULL) {
        fn_80008BEC(((char *)base + 0x6C), 0, 0xC);
    } else {
        fn_80008BA8(((char *)base + 0x6C), value, 0xC);
    }
}

/* fzgx-tu: fn_1_E5AD8 */
void fn_1_E5AD8(void *base, f32 value) {
    *(f32 *)((char *)base + 0x28) = value;
}

/* fzgx-tu: fn_1_E5AE0 */
typedef struct { u8 r, g, b, a; } PhysColor;

void fn_1_E5AE0(s16 a, s16 b, f32 w, f32 h) {
    PhysColor color = {0xFF, 0xFF, 0xFF, 0xFF};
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
        fn_1_5773C(&o1, &o2, (u8 *)&color);
        cur += stepx;
    }
    for (i = 0; i < b + 1; i++) {
        fn_80008BEC(&o1, 0, 0xC);
        fn_80008BEC(&o2, 0, 0xC);
        o2.z = zpos;
        o1.z = zpos;
        o1.x = xpos;
        o2.x = -xpos;
        fn_1_5773C(&o1, &o2, (u8 *)&color);
        zpos += stepz;
    }
}

Obj_1_data_3E184 lbl_1_data_3E184 = {{0, 0, 0, 0, 0xC1, 0xA0, 0, 0}, 0.0f};

/* WARNING: compiler-diff device, not original code: stripped-function stand-in. MWCC lays out uninitialised
 * .bss in first-use order; retail has the test-mode state 7B14C..7B17E in address order although fn_1_E5CC4 uses
 * 7B14E first and fn_1_E733C (later) is the first to use 7B14C. A function the linker stripped (a reset of this
 * state) must have touched them in this order first; this stand-in does so and is stripped too. */
static void phys_stripped_test_reset(void) {
    lbl_1_bss_7B14C = 0;
    lbl_1_bss_7B14E = 0;
    lbl_1_bss_7B150.x = 0.0f;
    lbl_1_bss_7B15C.x = 0.0f;
    lbl_1_bss_7B168 = 0.0f;
    lbl_1_bss_7B16C.x = 0.0f;
    lbl_1_bss_7B178 = 0;
    lbl_1_bss_7B17A = 0;
    lbl_1_bss_7B17C = 0;
    lbl_1_bss_7B17E = 0;
}

/* fzgx-tu: fn_1_E5CC4 */
#include "game/main_rel/phys_types.h"
#include "game/vec3.h"
#include "ppc_intrinsics.h"
#include "types.h"
#include "psvec.h"


/* local view of one physics object (0x1A8 bytes) */

#include "game/pad.h"


#pragma opt_propagation off

static inline s32 E5CC4_rand(void) {
    lbl_801A63C0 = lbl_801A63C0 * 0x676A4B6B + 0x33CB;
    return (lbl_801A63C0 >> 16) & 0x7FFF;
}

static inline void E5CC4_place(PhysObj *e, f32 scale, s32 n) {
    e->unk_54.x = (f32)(scale * (e->unk_8 % n)) - 0.5f * scale * n;
    e->unk_54.y = scale * (e->unk_8 / (n * n));
    e->unk_54.z = (f32)(scale * ((e->unk_8 % (n * n)) / n)) - 0.5f * scale * n;
    fn_80008BA8(&e->unk_60, &e->unk_54, 0xC);
}

static inline f32 E5CC4_len2(Vec3 *v) {
    f32 x = v->x;
    f32 sq = x * x;
    f32 y = v->y;
    f32 z = v->z;

    sq = y * y + sq;
    sq = z * z + sq;
    return sq;
}

static inline f32 E5CC4_dot(Vec3 *a, Vec3 *b) {
    f32 result;
    f32 ax;
    f32 bx;
    f32 ay;
    f32 by;
    f32 az;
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

/* out = a x b, all inputs read before the stores */
static inline void E5CC4_cross(Vec3 *a, Vec3 *b, Vec3 *out) {
    Vec3 *v = b;
    f32 ay = a->y;
    f32 az = a->z;
    f32 bx = v->x;
    f32 by;
    f32 bz = v->z;
    f32 ax = a->x;
    f32 x;
    f32 y;
    f32 z;

    by = v->y;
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

static inline f32 E5CC4_min1(f32 x) {
    if (x < 1.0f) {
        return x;
    }
    return 1.0f;
}

/* out = (a x b) x b, normalised */
static inline void E5CC4_perp(Vec3 *a, Vec3 *b, Vec3 *out) {
    Vec3 *n = out;

    E5CC4_cross(a, b, out);
    E5CC4_cross(out, b, out);
    if (E5CC4_len2(out) > 0.0f) {
        lbl_8006D668(n);
    }
}

/* c = the part of src along the surface, pointing the way src goes, scaled to len */
static inline void E5CC4_flip(Vec3 *v) {
    psvec_scale(v, -1.0f, v);
}

static inline void E5CC4_deflect(Vec3 *src, Vec3 *up, Vec3 *c, f32 len, f32 side) {
    Vec3 v;

    fn_80008BA8(&v, src, 12);
    E5CC4_perp(&v, up, c);
    if (!(E5CC4_dot(&v, c) > 0.0f)) {
        E5CC4_flip(c);
    }
    psvec_scale(c, len * side, c);
}

static inline s32 E5CC4_stop(Vec3 *v, f32 lim) {
    Vec3 *p;

    if (lim < 0.0f) {
        return 0;
    }
    p = v;
    if (E5CC4_len2(v) <= lim * lim) {
        fn_80008BEC(p, 0, 12);
        return 1;
    }
    return 0;
}

/* signed distance of p above the plane through o with normal n */
static inline void E5CC4_plane_dist(Vec3 *p, Vec3 *o, Vec3 *n, f32 *dist) {
    Vec3 d;

    psvec_sub(p, o, &d);
    *dist = E5CC4_dot(&d, n);
}

/* height of the object above the floor plane */
static inline void E5CC4_floor_dist(PhysObj *e, Vec3 *n, f32 *dist) {
    E5CC4_plane_dist(&e->unk_54, (Vec3 *)&lbl_1_data_3E184, n, dist);
}

#pragma inline_max_size(2000)
static inline void E5CC4_land(PhysObj *e, Vec3 *up, Vec3 *push) {
    f32 lim;
    f32 dot;
    f32 side;
    f32 k;
    f32 len;
    Vec3 n;
    Vec3 c;

    psvec_add(&e->unk_54, push, &e->unk_54);
    lim = 0.05f * e->unk_18;
    if ((e->unk_138 & 0x8000) == 0) {
        dot = lbl_8006D534(&e->unk_44, up);
        if (!(dot > 0.0f)) {
            side = lbl_8006D0B4(1.0f - (f32)(dot * dot));
            len = e->unk_50;
            k = len * -e->unk_18;
            fn_80008BA8(&n, up, 12);
            lbl_8006D5F0(&n, &n, k * dot);
            E5CC4_deflect(&e->unk_44, up, &c, len, side);
            if (E5CC4_stop(&n, lim) == 1) {
                e->unk_138 |= 0x8000;
                if ((e->unk_138 & 0x8000000) == 0) {
                    e->unk_138 |= 0x100000000ULL;
                }
            }
            psvec_add(&n, &c, &e->unk_44);
            psvec_scale(&e->unk_6C, 1.0f - e->unk_20, &e->unk_6C);
        }
    }
}

#pragma inline_max_size(2000)
static inline void E5CC4_move(PhysObj *e) {
    f32 len;
    f32 dot;
    f32 push;
    f32 side;
    f32 k;
    Vec3 tmp;
    Vec3 c;
    Vec3 f;
    Vec3 s;
    Vec3 g;

    if ((e->unk_138 & 8) == 0) {
        psvec_scale(&e->unk_128, -0.0027222223579883575f * e->unk_1C, &g);
        psvec_add(&e->unk_2C, &g, &e->unk_2C);
    }
    if (0.0f != e->unk_28 && (e->unk_138 & 0x100) == 0) {
        psvec_scale(&e->unk_44, -e->unk_28, &f);
        psvec_add(&e->unk_2C, &f, &e->unk_2C);
        psvec_scale(&e->unk_6C, -E5CC4_min1(e->unk_28 / e->unk_1C), &s);
        psvec_add(&e->unk_6C, &s, &e->unk_6C);
    }
    fn_1_DE4B0(e, &lbl_1_bss_7B150);
    if ((e->unk_138 & 0x8000) != 0) {
        len = lbl_8006D0B4(E5CC4_len2(&e->unk_2C));
        if ((e->unk_138 & 0x10000000) == 0 || 0.0f != len) {
            dot = lbl_8006D534(&e->unk_2C, &lbl_1_bss_7B150);
            if (!(dot > 0.0f)) {
                k = -(((e->unk_138 & 0x10000000) != 0) ? e->unk_20 : e->unk_24);
                push = dot * (k * len);
                side = lbl_8006D0B4(1.0f - (f32)(dot * dot));
                E5CC4_deflect(&e->unk_2C, &lbl_1_bss_7B150, &c, len, side);
                fn_80008BA8(&e->unk_2C, &c, 12);
                if ((e->unk_138 & 0x10000000) != 0) {
                    lbl_8006D5F0(&e->unk_2C, &tmp, -push);
                } else {
                    lbl_8006D5F0(&e->unk_44, &tmp, -push);
                }
                psvec_add(&tmp, &e->unk_2C, &e->unk_2C);
            }
        }
    }
    if ((e->unk_138 & 0x2000) == 0) {
        psvec_scale(&e->unk_2C, 1.0f / e->unk_1C, &e->unk_38);
        psvec_add(&e->unk_44, &e->unk_38, &e->unk_44);
    }
}

void fn_1_E5CC4(PhysObj *objs, s16 count) {
    Vec3 up = {0.0f, 1.0f, 0.0f}; /* unused; retail keeps its image */
    PhysObj *p;
    PhysObj *mover;
    PhysObj *collider;
    PhysObj *lander;
    PhysObj *q;
    PhysObj *e;
    s16 j;
    s16 i;
    Vec3 hit2;
    Vec3 hit;
    f32 mtx[3][4];
    s16 res;
    f32 dist;
    f32 r;
    Vec3 *n;
    s32 touch;

    if (count <= 0) {
        return;
    }

    for (p = objs, i = 0; i < count; p++, i++) {
        p->unk_148 = 0;
        if ((p->unk_138 & 2) == 0) {
            if ((p->unk_138 & 0x40000000) != 0) {
                p->unk_14C = lbl_801A66A0;
            }
            if (lbl_801A66A0 - p->unk_14C > 4) {
                p->unk_138 &= ~0x8000ULL;
                p->unk_138 &= ~0x8000000ULL;
            }
            if ((p->unk_138 & 0x8000) != 0) {
                p->unk_150 = lbl_801A66A0;
            }
            if (lbl_801A66A0 - p->unk_150 > 4) {
                p->unk_138 &= ~0x100000000ULL;
            }
            if ((p->unk_138 & 0x100000000ULL) == 0) {
                p->unk_158 = 0;
            }
            p->unk_138 &= ~0xE0000000ULL;
            p->unk_144 = 0;
            fn_80008BEC(&p->unk_2C, 0, 12);
        }
        if ((p->unk_138 & 2) == 0) {
            p->unk_138 &= ~0x80ULL;
            p->unk_138 &= ~0x400000ULL;
            p->unk_138 &= ~0x100000ULL;
        }
    }

    for (e = objs, j = 0; j < count; e++, j++) {
        if ((e->unk_138 & 2) == 0) {
            if ((lbl_1_bss_9F8[0].held.analog >> 8) & 1) {
                fn_1_E1A00(e, (u8 *)"Favpwr");
                E5CC4_place(e, 3.0f * (e->unk_84 * e->unk_F4.x), 5);
                e->unk_44.z = (E5CC4_rand() % 10) / 50.0f;
                e->unk_44.y = (E5CC4_rand() % 10) / 50.0f;
                e->unk_44.x = (E5CC4_rand() % 10) / 50.0f;
                e->unk_138 &= ~8ULL;
                e->unk_6C.x = 0.01745329238474369f * (E5CC4_rand() % 20 + 1);
                e->unk_6C.y = 0.01745329238474369f * (E5CC4_rand() % 20 + 1);
                e->unk_6C.z = 0.01745329238474369f * (E5CC4_rand() % 20 + 1);
            } else if ((lbl_1_bss_9F8[1].held.buttons >> 11) & 1) {
                fn_1_E1A00(e, (u8 *)"Favpwr");
                e->unk_138 |= 8;
                E5CC4_place(e, 3.0f * (e->unk_84 * e->unk_F4.x), 5);
                if (lbl_1_bss_7B14E != 0) {
                    lbl_1_bss_7B14E = 0;
                }
            }
        }
    }

    for (mover = objs, i = 0; i < count; mover++, i++) {
        if ((mover->unk_138 & 2) != 0) {
            continue;
        }
        E5CC4_move(mover);
    }

    if (lbl_1_bss_7B14E == 0) {
        fn_1_E57FC(objs, 0);
        fn_1_E5988(objs, &lbl_1_bss_7B15C);
    } else if (lbl_1_bss_7B14E == 1) {
        lbl_8006D5F0(&lbl_1_bss_7B15C, &lbl_1_bss_7B16C,
                     -lbl_1_bss_7B168);
        fn_1_E57FC(objs, &lbl_1_bss_7B16C);
        lbl_1_bss_7B14E = 2;
    }

    for (collider = objs, i = 0; i < count; collider++, i++) {
        if ((collider->unk_138 & 2) == 0) {
            /* WARNING: compiler-diff device, not original code: see fn_1_E3C38's call; the block-scope
             * redeclaration keeps retail's bl to fn_1_E1934 instead of the auto-inlined body. */
            extern void fn_1_E1934(PhysObj *, PhysObj *, s16);
            fn_1_E1934(collider, objs, count);
        }
    }

    for (lander = objs, i = 0; i < count; lander++, i++) {
        if ((lander->unk_138 & 2) != 0) {
            continue;
        }
        if ((lander->unk_138 & 0x10000) != 0) {
            fn_1_E58CC(lander, &lbl_1_bss_7B150);
        }
        if (lander->unk_C != 1) {
            lbl_8006D7DC(&lbl_1_data_3E184);
            mathutil_mtxA_rotate_z(182.04444885253906f * lbl_1_bss_7B178);
            lbl_8006DB74(mtx);
            n = &lbl_1_bss_7B150;
            r = lander->unk_84 * lander->unk_F4.x;
            E5CC4_floor_dist(lander, n, &dist);
            if (dist > r) {
                touch = 0;
            } else {
                psvec_scale(n, r - dist, &hit2);
                touch = 1;
            }
            if (touch == 1) {
                E5CC4_land(lander, &lbl_1_bss_7B150, &hit2);
                lander->unk_138 |= 0x40000000;
            }
        } else {
            res = fn_1_DF2A4(&lander->unk_60, &lander->unk_54, lander->unk_C4, (Vec3 *)&lbl_1_data_3E184, &lbl_1_bss_7B150,
                             &hit, &lander->unk_88, lander->unk_1A0 * lander->unk_F4.x, lander->unk_1A4 * lander->unk_F4.y);
            if (res != 0) {
                lander->unk_138 |= 0x40000000;
                if (res != 3) {
                    lander->unk_138 |= 0x8000000;
                }
                E5CC4_land(lander, &lbl_1_bss_7B150, &hit);
            }
        }
    }

    for (q = objs, i = 0; i < count; q++, i++) {
        if ((q->unk_138 & 2) != 0) {
            continue;
        }
        if ((q->unk_138 & 0x2000) == 0) {
            fn_80008BA8(&q->unk_60, &q->unk_54, 12);
            q->unk_50 = lbl_8006D0B4(E5CC4_len2(&q->unk_44));
            if (PPC_FABS(q->unk_50) < 1.1920928955078125e-07) {
                q->unk_138 |= 0x10000000;
                fn_1_E57FC(q, 0);
            } else {
                q->unk_138 &= ~0x10000000ULL;
                psvec_add(&q->unk_54, &q->unk_44, &q->unk_54);
            }
            psvec_add(&q->unk_78, &q->unk_6C, &q->unk_78);
        }
        lbl_8006D7DC(&q->unk_54);
        mathutil_mtxA_rotate_z((10430.3779296875f * q->unk_78.z));
        mathutil_mtxA_rotate_y((10430.3779296875f * q->unk_78.y));
        mathutil_mtxA_rotate_x((10430.3779296875f * q->unk_78.x));
        lbl_8006E13C(&q->unk_F4);
        lbl_8006DB74(q->unk_C4);
    }
}
#pragma opt_propagation reset

/* fzgx-tu: fn_1_E733C */
#include "game/main_rel/phys_types.h"
/* Data-ownership blocker: this unit is scheduled against the declared aggregate (Obj_1_bss_*), which the other units in the file see as separate scalars; the TU collapse removes this redeclaration. */
#include "types.h"
#include "game/pad.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/phys.h"


static inline f32 fn_1_E733C_operand(f32 right, f32 left) { return left * right; }

void fn_1_E733C(u8 *obj, s16 count) {
    f32 f;
    s32 v;
    s32 t;
    s16 i;
    f = 0.0f;
    if (count == 0) {
        return;
    }
    if (PAD_BIT(lbl_1_bss_9F8[0].repeat.buttons, 3) || PAD_BIT((&lbl_1_bss_9F8[0].repeat.buttons)[10], 3)) {
        lbl_1_bss_7B14C = lbl_1_bss_7B14C - 1;
    }
    if (PAD_BIT(lbl_1_bss_9F8[0].repeat.buttons, 2) || PAD_BIT((&lbl_1_bss_9F8[0].repeat.buttons)[10], 2)) {
        lbl_1_bss_7B14C = lbl_1_bss_7B14C + 1;
    }
    if (PAD_BIT(lbl_1_bss_9F8[0].repeat.buttons, 0) || PAD_BIT((&lbl_1_bss_9F8[0].repeat.buttons)[10], 0)) {
        f = -0.1f;
    }
    if (PAD_BIT(lbl_1_bss_9F8[0].repeat.buttons, 1) || PAD_BIT((&lbl_1_bss_9F8[0].repeat.buttons)[10], 1)) {
        f = 0.1f;
    }
    if (PAD_BIT(lbl_1_bss_9F8[0].held.buttons, 8) || PAD_BIT((&lbl_1_bss_9F8[0].held.buttons)[10], 8)) {
        f = fn_1_E733C_operand(10.0f, f);
    }
    if (PAD_BIT(lbl_1_bss_9F8[0].held.buttons, 9) || PAD_BIT((&lbl_1_bss_9F8[0].held.buttons)[10], 9)) {
        f = f / 10.0f;
    }
    v = lbl_1_bss_7B14C;
    if (v > 4) {
        t = 0;
    } else {
        t = 4;
        if ((s16)v >= 0) {
            t = v;
        }
    }
    lbl_1_bss_7B14C = t;
    for (i = 0; i < count;) {
        switch (lbl_1_bss_7B14C) {
        case 0:
            *(f32 *)(obj + 0x18) = *(f32 *)(obj + 0x18) + f;
            break;
        case 1:
            *(f32 *)(obj + 0x1C) = *(f32 *)(obj + 0x1C) + f;
            break;
        case 2:
            *(f32 *)(obj + 0x20) = *(f32 *)(obj + 0x20) + f;
            break;
        case 3:
            *(f32 *)(obj + 0x24) = *(f32 *)(obj + 0x24) + f;
            break;
        case 4:
            *(f32 *)(obj + 0x28) = *(f32 *)(obj + 0x28) + f / 60.0f;
            break;
        }
        i++;
        obj += 0x1A8;
    }
}

/* fzgx-tu: fn_1_E7524 */
#include "game/main_rel/phys_types.h"
#include "psvec.h"

#ifndef GAME_MAIN_REL_PHYS_TYPES_H
#define GAME_MAIN_REL_PHYS_TYPES_H

#endif  // GAME_MAIN_REL_PHYS_TYPES_H


typedef struct {
    u8 pad_0[0x2C4];
    s16 unk_2C4;
    u8 pad_2C6[0x1A];
    f32 unk_2E0;
    u8 pad_2E4[0xC];
    s16 unk_2F0;
} PhysDebugState;

#pragma opt_common_subs off
void fn_1_E7524(PhysDebugObj *obj) {
    const char *words[5] = {"e", "m", "u", "mu", "k"};
    s16 i;

    fn_1_4955C(0.5f, 0.5f);
    fn_1_496FC(10.0f, 10.0f);
    fn_1_4AE0C("[\x82\xd4\x82\xc2\x82\xe8\x82\xc4\x82\xb7\x82\xc6]\n");
    fn_1_4AE0C("L(0)     : \x83I\x83u\x83W\x83" "F\x82\xe8\x82\xb9\x82\xc1\x82\xc6" "2\x82\xde\x81[\x82\xd4\n");
    fn_1_4AE0C("Y(1)     : \x83I\x83u\x83W\x83" "F\x82\xe8\x82\xb9\x82\xc1\x82\xc6(\x82\xcc\x81[\x82\xae\x82\xe7\x82\xd1\x82\xc4\x82\xa1)\n");
    fn_1_4AE0C("Y(0)     : \x83J\x83\x81\x83\x89\x82\xe8\x82\xb9\x82\xc1\x82\xc6\n");
    fn_1_4AE0C("+(0|1)   : \x83p\x83\x89\x83\x81\x81[\x83^\x82\xa2\x82\xc0\x82\xe8\n");
    fn_1_4AE0C("STICK(1) : \x82\xe4\x82\xa9(Ang : %3d)\n", lbl_1_bss_7B178);
    fn_1_4AE0C("Z(1)     : \x82\xe4\x82\xa9\x82\xe8\x82\xb9\x82\xc1\x82\xc6\n");
    fn_1_4AE0C("C(1)     : \x82\xd9\x82\xa4\x82\xbe\x82\xa2\x82\xd9\x82\xa4\x82\xb1\x82\xa4\n");
    fn_1_4AE0C("LR(1)    : \x82\xcd\x82\xc1\x82\xb5\x82\xe1\x82\xbb\x82\xad\x82\xc7(%2.2fKm/H)\n", 216.0 * lbl_1_bss_7B168);
    fn_1_4AE0C("A(1)     : \x82\xcd\x82\xc1\x82\xb5\x82\xe1-!(B(1)\x82\xe8\x82\xb9\x82\xc1\x82\xc6)\n");
    fn_1_496FC(450.0f, 5.0f);
    fn_1_4AE0C("[%s\x83p\x83\x89\x83\x81\x81[\x83^]\n", lbl_1_data_3DCC8[obj->unk_A]);

    for (i = 0; i < 5; i++) {
        if (i == lbl_1_bss_7B14C) {
            PhysColor green = {0x00, 0xFF, 0x00, 0x00};
            fn_1_49514(&green);
        }
        fn_1_4AE0C("%3s: ", words[i]);
        switch (i) {
        case 0:
            fn_1_4AE0C("%5.3f\n", obj->unk_18);
            break;
        case 1:
            fn_1_4AE0C("%5.3f\n", obj->unk_1C);
            break;
        case 2:
            fn_1_4AE0C("%5.3f\n", obj->unk_20);
            break;
        case 3:
            fn_1_4AE0C("%5.3f\n", obj->unk_24);
            break;
        case 4:
            fn_1_4AE0C("%5.3f\n", 60.0f * obj->unk_28);
            break;
        default:
            fn_1_4AE0C("\n");
            break;
        }
        {
            PhysColor white = {0xFF, 0xFF, 0xFF, 0x00};
            fn_1_49514(&white);
        }
    }
}
#pragma opt_common_subs reset

/* fzgx-tu: fn_1_E7764 */
#include "game/pad.h"


/* local view of one 0x1A8-byte entry of the six tables at lbl_1_bss_7AE88 */
typedef struct {
    u8 pad_0[0x8];
    s16 unk_8;
    u8 pad_A[0x2];
    s16 unk_C;
    u8 pad_E[0x46];
    f32 unk_54;
    f32 unk_58;
    f32 unk_5C;
    f32 unk_60[3];
    u8 pad_6C[0x18];
    f32 unk_84;
    u8 pad_88[0x6C];
    f32 unk_F4;
    u8 pad_F8[0x40];
    u64 unk_138;
    u8 pad_140[0x68];
} E7764Entry;


static inline s16 E7764Count(s16 id) {
    switch (id) {
    case 0: return lbl_1_bss_7AE8C;
    case 1: return lbl_1_bss_7AE94;
    case 2: return lbl_1_bss_7AE9C;
    case 3: return lbl_1_bss_7AEA4;
    case 4: return lbl_1_bss_7AEAC;
    case 5: return lbl_1_bss_7AEB4;
    default: return -1;
    }
}

static inline E7764Entry *E7764Base(s16 id) {
    switch (id) {
    case 0: return (void *)lbl_1_bss_7AE88;
    case 1: return (void *)lbl_1_bss_7AE90;
    case 2: return (void *)lbl_1_bss_7AE98;
    case 3: return (void *)lbl_1_bss_7AEA0;
    case 4: return (void *)lbl_1_bss_7AEA8;
    case 5: return (void *)lbl_1_bss_7AEB0;
    default: return 0;
    }
}

static inline void E7764Place(E7764Entry *e, f32 scale) {
    f32 k = 5.0f;

    e->unk_54 = (f32)(scale * (e->unk_8 % 5)) - 0.5f * scale * k;
    e->unk_58 = scale * (e->unk_8 / 25);
    e->unk_5C = (f32)(scale * ((e->unk_8 % 25) / 5)) - 0.5f * scale * k;
    fn_80008BA8(e->unk_60, &e->unk_54, 0xC);
}

static inline void E7764Loop1(void) {
    s16 count;
    s16 j;
    u8 *name = lbl_1_data_3DDA8;
    s16 group;
    E7764Entry *e;

    for (group = 0; group < 6; group++) {
        count = E7764Count(group);
        e = E7764Base(group);
        for (j = 0; j < count; j++, e++) {
            fn_1_E1A00((PhysObj *)e, name);
        }
    }
}

void fn_1_E7764(void) {
    PhysColor magenta = {0x00, 0xFF, 0x00, 0xFF}; /* unused; retail keeps its image */
    s16 mode;
    s16 v;
    s16 i;
    s16 j;
    s16 n;
    E7764Entry *e;

    mode = 2;
    if (PAD_BIT(lbl_1_bss_9F8[0].held.analog, 7)) {
        mode = 0;
    }
    if (PAD_BIT(lbl_1_bss_9F8[0].held.analog, 5)) {
        mode = 1;
    }
    if (PAD_BIT(lbl_1_bss_9F8[0].held.analog, 4)) {
        mode = 2;
    }
    if (PAD_BIT(lbl_1_bss_9F8[0].held.analog, 6)) {
        mode = 4;
    }
    if (PAD_BIT(lbl_1_bss_9F8[0].held.buttons, 11)) {
        mode = 3;
        if (PAD_BIT(lbl_1_bss_9F8[0].held.analog, 7)) {
            mode = 5;
        }
        if (PAD_BIT(lbl_1_bss_9F8[0].held.analog, 4)) {
            mode = 3;
        }
    }
    lbl_1_bss_7B17A = 5;
    if (PAD_BIT((&lbl_1_bss_9F8[0].held.analog)[10], 7)) {
        lbl_1_bss_7B17A = 100;
    }
    if (PAD_BIT((&lbl_1_bss_9F8[0].held.analog)[10], 6)) {
        lbl_1_bss_7B17A = 1;
    }
    if (PAD_BIT((&lbl_1_bss_9F8[0].held.analog)[10], 4) || PAD_BIT((&lbl_1_bss_9F8[0].held.analog)[10], 5)) {
        lbl_1_bss_7B17A = 25;
    }
    lbl_1_bss_7B178 = 0;
    v = lbl_1_bss_7B17A;
    switch (mode) {
    case 0: lbl_1_bss_7AE8C = v; break;
    case 1: lbl_1_bss_7AE94 = v; break;
    case 2: lbl_1_bss_7AE9C = v; break;
    case 3: lbl_1_bss_7AEA4 = v; break;
    case 4: lbl_1_bss_7AEAC = v; break;
    case 5: lbl_1_bss_7AEB4 = v; break;
    }
    fn_1_E1C10();
    E7764Loop1();
    for (i = 0; i < 6; i++) {
        n = E7764Count(i);
        switch (i) {
        case 0: e = (void *)lbl_1_bss_7AE88; break;
        case 1: e = (void *)lbl_1_bss_7AE90; break;
        case 2: e = (void *)lbl_1_bss_7AE98; break;
        case 3: e = (void *)lbl_1_bss_7AEA0; break;
        case 4: e = (void *)lbl_1_bss_7AEA8; break;
        case 5: e = (void *)lbl_1_bss_7AEB0; break;
        default: e = 0; break;
        }
        for (j = 0; j < n; j++, e++) {
            fn_1_E252C(i, j, (PhysObj *)e);
        }
    }
    for (n = 0; n < 6; n++) {
        j = E7764Count(n);
        e = E7764Base(n);
        for (i = 0; i < j; i++, e++) {
            e->unk_138 |= 0x8;
            e->unk_138 &= ~0x40ULL;
            if (e->unk_C == 1) {
                e->unk_138 |= 0x40;
            }
            e->unk_138 &= ~0x10000ULL;
            e->unk_138 &= ~0x2000000ULL;
            E7764Place(e, 3.0f * (e->unk_84 * e->unk_F4));
        }
    }
}

/* fzgx-tu: fn_1_E7E00 */
void fn_1_E7E00(void) {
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
    fn_1_46B4(lbl_801A6410, v0, "phys.c", 2647);
    lbl_1_bss_7AE88 = 0;
    lbl_1_bss_7AE8C = 0;
    }
    v1 = lbl_1_bss_7AE90;
    if (v1 != 0) {
    fn_1_46B4(lbl_801A6410, v1, "phys.c", 2648);
    lbl_1_bss_7AE90 = 0;
    lbl_1_bss_7AE94 = 0;
    }
    v2 = lbl_1_bss_7AE98;
    if (v2 != 0) {
    fn_1_46B4(lbl_801A6410, v2, "phys.c", 2649);
    lbl_1_bss_7AE98 = 0;
    lbl_1_bss_7AE9C = 0;
    }
    v3 = lbl_1_bss_7AEA0;
    if (v3 != 0) {
    fn_1_46B4(lbl_801A6410, v3, "phys.c", 2650);
    lbl_1_bss_7AEA0 = 0;
    lbl_1_bss_7AEA4 = 0;
    }
    v4 = lbl_1_bss_7AEA8;
    if (v4 != 0) {
    fn_1_46B4(lbl_801A6410, v4, "phys.c", 2651);
    lbl_1_bss_7AEA8 = 0;
    lbl_1_bss_7AEAC = 0;
    }
    v5 = lbl_1_bss_7AEB0;
    if (v5 != 0) {
    fn_1_46B4(lbl_801A6410, v5, "phys.c", 2652);
    lbl_1_bss_7AEB0 = 0;
    lbl_1_bss_7AEB4 = 0;
    }
}

/* fzgx-tu: fn_1_E7F88 */

typedef struct {
    u8 pad_0[0xA];
    s16 unk_A;
    u8 pad_C[0x2];
    s16 unk_E;
    u8 pad_10[0x128];
    u64 unk_138;
    u8 pad_140[0x68];
} E7F88Entry;
static inline s16 E7F88Count(s16 id) {
    switch (id) {
    case 0: return lbl_1_bss_7AE8C;
    case 1: return lbl_1_bss_7AE94;
    case 2: return lbl_1_bss_7AE9C;
    case 3: return lbl_1_bss_7AEA4;
    case 4: return lbl_1_bss_7AEAC;
    case 5: return lbl_1_bss_7AEB4;
    default: return -1;
    }
}

static inline E7F88Entry *E7F88Base(s16 id) {
    switch (id) {
    case 0: return (E7F88Entry *)lbl_1_bss_7AE88;
    case 1: return (E7F88Entry *)lbl_1_bss_7AE90;
    case 2: return (E7F88Entry *)lbl_1_bss_7AE98;
    case 3: return (E7F88Entry *)lbl_1_bss_7AEA0;
    case 4: return (E7F88Entry *)lbl_1_bss_7AEA8;
    case 5: return (E7F88Entry *)lbl_1_bss_7AEB0;
    default: return 0;
    }
}

static inline void E7F88Objects(void) {
    s16 i;
    s16 group;
    E7F88Entry *entry;
    s16 count;

    fn_1_9C724();
    for (group = 0; group < 6; group++) {
        count = E7F88Count(group);
        entry = E7F88Base(group);
        if (entry != 0 && entry->unk_A == 4 && (entry->unk_138 & 0x80000000000ULL) == 0) {
            fn_80077E0C(*(void **)((u8 *)*(void **)((u8 *)*(void **)(lbl_1_bss_3BE0->unk_54 +
                (entry->unk_E << 6) + 8) + 8) + 8));
            fn_80076134();
        }
        for (i = 0; i < count; i++, entry++) {
            if ((entry->unk_138 & 0x80000000000ULL) == 0) {
                fn_1_DD890((PhysObj *)entry);
            }
        }
    }
    fn_1_9CC40();
}

void fn_1_E7F88(void) {
    void *obj;

    lbl_8006DCA4();
    lbl_8006E0A4(&lbl_1_data_3E184);
    mathutil_mtxA_rotate_z(182.04444885253906f * lbl_1_bss_7B178);
    fn_80072558();
    fn_1_E5AE0(100, 100, 1000.0f, 1000.0f);
    {
        E7F88Color c1 = {0x00, 0xFF, 0xFF, 0x00};
        E7F88Color c2 = {0xFF, 0x00, 0x00, 0x00};
        E7F88Color *color;
        lbl_8006DCA4();
        color = &c2;
        if (lbl_1_bss_7B14E == 2) {
            color = &c1;
        }
        {
            Vec3 origin = {0.0f, 0.0f, 0.0f};
            fn_1_5773C( (Vec3 *)(&origin), (Vec3 *)(&lbl_1_bss_7B15C), (u8 *)(E7F88Color *)(color));
        }
    }
    E7F88Objects();
    if (lbl_1_bss_7AE8C != 0) {
        obj = (void *)lbl_1_bss_7AE88;
    }
    if (lbl_1_bss_7AE94 != 0) {
        obj = (void *)lbl_1_bss_7AE90;
    }
    if (lbl_1_bss_7AE9C != 0) {
        obj = (void *)lbl_1_bss_7AE98;
    }
    if (lbl_1_bss_7AEA4 != 0) {
        obj = (void *)lbl_1_bss_7AEA0;
    }
    if (lbl_1_bss_7AEAC != 0) {
        obj = (void *)lbl_1_bss_7AEA8;
    }
    if (lbl_1_bss_7AEB4 != 0) {
        obj = (void *)lbl_1_bss_7AEB0;
    }
    fn_1_E7524( (PhysDebugObj *)(void *)(obj));
}

/* fzgx-tu: fn_1_E828C */
#include "game/main_rel/phys_types.h"
#include "game/vec3.h"
#include "types.h"
#include "game/pad.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/phys.h"


/* local view of lbl_1_bss_9F8 */
typedef struct {
    u8 pad_0[0x14];
    u16 unk_14;
    u16 unk_16;
    u8 pad_18[0x4];
    u16 unk_1C;
    u8 pad_1E[0x32];
} E828CButtons;
static inline s16 E828CCount(s16 id) {
    switch (id) {
    case 0: return lbl_1_bss_7AE8C;
    case 1: return lbl_1_bss_7AE94;
    case 2: return lbl_1_bss_7AE9C;
    case 3: return lbl_1_bss_7AEA4;
    case 4: return lbl_1_bss_7AEAC;
    case 5: return lbl_1_bss_7AEB4;
    default: return -1;
    }
}

static inline u8 *E828CBase(s16 id) {
    switch (id) {
    case 0: return (void *)lbl_1_bss_7AE88;
    case 1: return (void *)lbl_1_bss_7AE90;
    case 2: return (void *)lbl_1_bss_7AE98;
    case 3: return (void *)lbl_1_bss_7AEA0;
    case 4: return (void *)lbl_1_bss_7AEA8;
    case 5: return (void *)lbl_1_bss_7AEB0;
    default: return 0;
    }
}

#define BUTTONS ((E828CButtons *)&lbl_1_bss_9F8)

void fn_1_E828C(void) {
    Vec3 up = {0.0f, 1.0f, 0.0f};
    f32 mtx[3][4];
    s16 group;

    lbl_1_bss_7B178 += (f32)(5.0f * lbl_1_bss_BF0[8]);
    lbl_1_bss_7B178 = (lbl_1_bss_7B178 + 360) % 360;
    lbl_8006D7DC(&lbl_1_data_3E184);
    mathutil_mtxA_rotate_z(182.04444885253906f * lbl_1_bss_7B178);
    lbl_8006DB74(mtx);
    lbl_8006DBAC(mtx);
    lbl_8006E1C0(&up, &lbl_1_bss_7B150);
    if ((BUTTONS->unk_14 >> 4) & 1) {
        lbl_1_bss_7B178 = 0;
    }
    for (group = 0; group < 6; group++) {
        fn_1_E733C(E828CBase(group), E828CCount(group));
    }
    {
        Vec3 offset = {50.0f, 0.0f, 0.0f};
        if ((BUTTONS->unk_16 >> 7) & 1) {
            lbl_1_bss_7B17C += 0xB6;
        }
        if ((BUTTONS->unk_16 >> 6) & 1) {
            lbl_1_bss_7B17C -= 0xB6;
        }
        lbl_1_bss_7B17C %= 0x10000;
        if ((BUTTONS->unk_16 >> 5) & 1) {
            lbl_1_bss_7B17E -= 0xB6;
        }
        if ((BUTTONS->unk_16 >> 4) & 1) {
            lbl_1_bss_7B17E += 0xB6;
        }
        lbl_1_bss_7B17E %= 0x10000;
        lbl_8006D758();
        mathutil_mtxA_rotate_y(lbl_1_bss_7B17E);
        mathutil_mtxA_rotate_z(lbl_1_bss_7B17C);
        lbl_8006E1B0(&offset, &lbl_1_bss_7B15C);
    }
    if ((BUTTONS->unk_1C >> 8) & 1) {
        lbl_1_bss_7B14E = 1;
    }
    if ((BUTTONS->unk_1C >> 9) & 1) {
        lbl_1_bss_7B14E = 0;
    }
    if ((BUTTONS->unk_16 >> 9) & 1) {
        lbl_1_bss_7B168 += 0.1f;
    }
    if ((BUTTONS->unk_16 >> 8) & 1) {
        lbl_1_bss_7B168 -= 0.1f;
    }
    for (group = 0; group < 6; group++) {
        fn_1_E5CC4((PhysObj *)E828CBase(group), E828CCount(group));
    }
}

/* fzgx-tu: fn_1_E86FC */
#include "game/main_rel/phys_types.h"


u32 fn_1_E86FC(StringValueTable* table, const char* string) {
    StringValueEntry* entry;
    u32 best_value;
    s32 best_length;
    s32 count;

    if (table == 0) {
        return 0;
    }

    entry = table->entries;
    count = table->count;
    best_length = 0;
    best_value = 0;

    while (count > 0) {
        u32 length;

        if (strstr((u8 *)entry->string, (const u8 *)string) != 0) {
            length = strlen(string);
            if (entry->string[length] == 0) {
                length++;
            }
            if ((s32)length > best_length) {
                best_value = entry->value;
                best_length = length;
            }
        }

        count--;
        entry++;
    }

    return best_value;
}

/* fzgx-tu: fn_1_E87A4 */
void fn_1_E87A4(f32 value0, f32 value1) {
    s32 converted0;
    s32 converted1;
    void* object;

    converted0 = value0;
    converted1 = value1;
    object = lbl_1_bss_7AEB8.block.unk_20C;
    fn_1_8CED0(object, converted0, converted1);
    fn_1_8D0A4(object);
}

/* fzgx-tu: fn_1_E87FC */
typedef struct {
    u8 pad_0[0xC];
    u32 unk_C;
    u32 unk_10;
    u32 unk_14;
    u32 unk_18;
} E87FCObj;

void fn_1_E87FC(E87FCObj *obj) {
    s16 i;
    u8 work[0x30];

    fn_800734A8(obj->unk_C, obj->unk_10, obj->unk_18, 4);
    fn_80072EDC(obj->unk_C, 1);
    fn_800745A4(obj->unk_10, 0, 0, obj->unk_14, 0, 0x7d);
    fn_80073778(lbl_1_bss_7AEB8.block.unk_270, obj->unk_18);
    i = 0;
    while (i < lbl_1_bss_7AEB8.block.count) {
        fn_80015C1C((f32 *)work, lbl_1_bss_7AEB8.block.unk_1E8, lbl_1_bss_7AEB8.block.unk_1EC,
                    lbl_1_bss_7AEB8.block.unk_1F0, lbl_1_bss_7AEB8.block.unk_1F4, lbl_1_bss_7AEB8.block.unk_1F8,
                    lbl_1_bss_7AEB8.block.unk_1FC, lbl_1_bss_7AEB8.block.unk_200, lbl_1_bss_7AEB8.block.unk_204, lbl_1_bss_7AEB8.block.unk_208);
        lbl_8006DFFC(work, lbl_1_bss_7AEB8.block.mtx[i], work);
        GXLoadTexMtxImm(work, obj->unk_14, 0);
        i++;
    }

    obj->unk_C++;
    obj->unk_18++;
    obj->unk_14++;
    obj->unk_10++;
}

/* fzgx-tu: fn_1_E8938 */
#include "game/main_rel/phys_types.h"
extern PhysScreenState lbl_1_bss_7AEB8;
/* (*((fn_1_E8938_Obj_1_bss_8B3A0 *)&lbl_1_bss_8B3A0)): .bss size 0x14C, referenced by 87 functions, shape {'object': 253} */
/* object reached through ((fn_1_E8938_Obj_1_bss_8B3A0 *)&lbl_1_bss_8B3A0)->unk_A4 */
typedef struct {
u8 pad_0[0x19];
u8 unk_19; /* 1 loads, 0 stores */
} fn_1_E8938_Obj_1_bss_8B3A0_AtA4;
typedef struct {
s16 unk_0; /* 12 loads, 2 stores */
u8 pad_2[0x2];
s16 unk_4; /* 13 loads, 0 stores */
u8 pad_6[0x2];
s16 unk_8; /* 7 loads, 2 stores */
u8 pad_A[0x4];
s16 unk_E; /* 24 loads, 0 stores */
u8 pad_10[0x4];
u8 unk_14; /* 7 loads, 2 stores */
u8 pad_15[0x19];
s16 unk_2E; /* 1 loads, 0 stores */
u8 pad_30[0x5C];
s16 unk_8C; /* 2 loads, 0 stores */
u8 pad_8E[0x2];
s16 unk_90; /* 15 loads, 0 stores */
s16 unk_92; /* 1 loads, 0 stores */
u32 unk_94; /* 60 loads, 3 stores */
u8 pad_98[0x6];
u8 unk_9E; /* 7 loads, 0 stores */
u8 unk_9F; /* 8 loads, 3 stores */
u8 pad_A0[0x4];
fn_1_E8938_Obj_1_bss_8B3A0_AtA4 *unk_A4; /* 4 loads, 0 stores */
u8 pad_A8[0x8];
s16 unk_B0; /* 1 loads, 1 stores */
s16 unk_B2; /* 1 loads, 1 stores */
u8 pad_B4[0xC];
s16 unk_C0; /* 2 loads, 4 stores */
s16 unk_C2; /* 2 loads, 4 stores */
u8 pad_C4[0xC];
s16 unk_D0; /* 1 loads, 2 stores */
s16 unk_D2; /* 1 loads, 2 stores */
u8 pad_D4[0xC];
u32 unk_E0; /* 0 loads, 2 stores */
u32 unk_E4; /* 0 loads, 1 stores */
u32 unk_E8; /* 0 loads, 1 stores */
u32 unk_EC; /* 0 loads, 1 stores */
u32 unk_F0; /* 2 loads, 2 stores */
u32 unk_F4; /* 0 loads, 1 stores */
u32 unk_F8; /* 0 loads, 1 stores */
u32 unk_FC; /* 0 loads, 1 stores */
u32 unk_100; /* 2 loads, 2 stores */
u32 unk_104; /* 0 loads, 1 stores */
u32 unk_108; /* 0 loads, 1 stores */
u32 unk_10C; /* 0 loads, 1 stores */
u32 unk_110; /* 2 loads, 2 stores */
u32 unk_114; /* 0 loads, 1 stores */
u32 unk_118; /* 0 loads, 1 stores */
u32 unk_11C; /* 0 loads, 1 stores */
u32 unk_120; /* 0 loads, 2 stores */
u32 unk_124; /* 1 loads, 2 stores */
u8 unk_128; /* 0 loads, 1 stores */
u8 unk_129; /* 1 loads, 2 stores */
u8 pad_12A[0x2];
s16 unk_12C; /* 4 loads, 0 stores */
s16 unk_12E; /* 1 loads, 0 stores */
s16 unk_130; /* 1 loads, 0 stores */
s16 unk_132; /* 1 loads, 0 stores */
s16 unk_134; /* 1 loads, 0 stores */
s16 unk_136; /* 1 loads, 0 stores */
s16 unk_138; /* 1 loads, 0 stores */
s16 unk_13A; /* 1 loads, 0 stores */
s16 unk_13C; /* 1 loads, 0 stores */
u8 pad_13E[0x2];
u32 unk_140; /* 3 loads, 0 stores */
u8 pad_144[0x2];
s16 unk_146; /* 4 loads, 0 stores */
s16 unk_148; /* 2 loads, 0 stores */
u8 pad_14A[0x2];
} fn_1_E8938_Obj_1_bss_8B3A0;
/* ((fn_1_E8938_Obj_1_bss_3BE0_Target *)lbl_1_bss_3BE0): .bss size 0x4, referenced by 77 functions, shape {'object': 259, 'pointer': 61} */
typedef struct {
u32 unk_0; /* 7 loads, 0 stores */
f32 unk_4; /* 1 loads, 0 stores */
u32 unk_8; /* 28 loads, 0 stores */
u32 unk_C; /* 40 loads, 0 stores */
u8 pad_10[0x4];
u32 unk_14; /* 2 loads, 1 stores */
u32 unk_18; /* 9 loads, 0 stores */
u32 unk_1C; /* 11 loads, 1 stores */
u8 pad_20[0x4];
u32 unk_24; /* 2 loads, 1 stores */
u8 pad_28[0x4];
u32 unk_2C; /* 1 loads, 1 stores */
u8 pad_30[0xC];
u32 unk_3C; /* 1 loads, 1 stores */
u8 pad_40[0x4];
u32 unk_44; /* 1 loads, 1 stores */
u32 unk_48; /* 22 loads, 0 stores */
u32 unk_4C; /* 1 loads, 0 stores */
u32 unk_50; /* 1 loads, 0 stores */
u32 unk_54; /* 40 loads, 1 stores */
u8 pad_58[0x4];
u32 unk_5C; /* 1 loads, 0 stores */
u32 unk_60; /* 1 loads, 1 stores */
u32 unk_64; /* 3 loads, 0 stores */
u32 unk_68; /* 6 loads, 1 stores */
u32 unk_6C; /* 1 loads, 0 stores */
u32 unk_70; /* 2 loads, 1 stores */
u32 unk_74; /* 1 loads, 0 stores */
u32 unk_78; /* 1 loads, 1 stores */
u8 pad_7C[0x1];
u8 unk_7D; /* 11 loads, 0 stores */
u8 pad_7E[0x2];
u32 unk_80; /* 5 loads, 1 stores */
u32 unk_84; /* 2 loads, 1 stores */
u32 unk_88; /* 1 loads, 0 stores */
u32 unk_8C; /* 1 loads, 1 stores */
u32 unk_90; /* 10 loads, 1 stores */
u32 unk_94; /* 1 loads, 0 stores */
u32 unk_98; /* 2 loads, 1 stores */
u32 unk_9C; /* 1 loads, 0 stores */
u32 unk_A0; /* 2 loads, 1 stores */
u32 unk_A4; /* 7 loads, 0 stores */
u32 unk_A8; /* 7 loads, 1 stores */
u32 unk_AC; /* 1 loads, 0 stores */
u32 unk_B0; /* 2 loads, 1 stores */
u32 unk_B4; /* 6 loads, 0 stores */
u32 unk_B8; /* 4 loads, 1 stores */
u32 unk_BC; /* 5 loads, 1 stores */
f32 unk_C0; /* 1 loads, 0 stores */
f32 unk_C4; /* 1 loads, 0 stores */
f32 unk_C8; /* 1 loads, 0 stores */
f32 unk_CC; /* 1 loads, 0 stores */
u32 unk_D0; /* 3 loads, 0 stores */
u32 unk_D4; /* 2 loads, 0 stores */
} fn_1_E8938_Obj_1_bss_3BE0_Target;

/* Generated by `fzgx headers --module main_rel --tu phys.c`: globals of phys.c (referenced by its */
/* functions or living in its .data block), layouts recovered from every access in the module. */


/* Paired-single vector kernels recovered from retail code (2026-09-15).
 *
 * Retail's x/y lanes are handled by psq_l/psq_st with a displacement and the
 * z lane by lfs/stfs. MWCC's __vec2x32float__ type only ever emits the indexed
 * psq_lx/psq_stx forms, so the displacement form can come only from inline
 * assembly inlined into the caller; the compiler then allocates the registers
 * and schedules these instructions together with the surrounding code, which
 * is what the retail streams show. Pointers are untyped so every per-block Vec
 * typedef can be passed without a cast. */
/* ab = a - b */
typedef struct E8938Render {
u8 pad0[8]; Vec3 center; f32 radius;
u8 pad18[0xc]; void *field24;
} E8938Render;
typedef struct E8938Frame { u32 field0; char *name; E8938Render *object; u32 fieldc; } E8938Frame;
typedef struct E8938Model { u32 field0; s32 count; E8938Frame *frames; } E8938Model;
typedef struct E8938Entry { u8 pad0[8]; E8938Model *model; u8 padc[0x34]; } E8938Entry;
typedef struct E8938Phys {
E8938Render *render; u32 field4; s16 id; u8 pada[0x4a];
Vec3 pos; u8 pad60[0x24]; f32 scale;
u8 pad88[0x3c]; f32 matrix[12];
f32 sx, sy, sz; s32 sector;
u8 pad104[0x34]; u64 flags; u8 pad140[0x68];
} E8938Phys;
typedef struct E8938Angles { s16 x,y,z; } E8938Angles;
typedef struct E8938Mtx { f32 m[12]; } E8938Mtx;
static inline E8938Entry *E8938_find(char *name) {
s16 i;
for (i=0; i < (s32)((fn_1_E8938_Obj_1_bss_3BE0_Target *)lbl_1_bss_3BE0)->unk_48; i++) {
if (fn_8006FC5C(((E8938Entry *)((fn_1_E8938_Obj_1_bss_3BE0_Target *)lbl_1_bss_3BE0)->unk_54)[i].model->frames->name,
name,((u32)strlen(name))))
return &((E8938Entry *)((fn_1_E8938_Obj_1_bss_3BE0_Target *)lbl_1_bss_3BE0)->unk_54)[i];
}
return 0;
}
static inline E8938Phys *E8938_get_impl(PhysTables *groups,s16 group,s16 index) {
switch(group) {
case 0: return &((E8938Phys *)lbl_1_bss_7AE88)[index];
case 1: return &((E8938Phys *)lbl_1_bss_7AE90)[index];
case 2: return &((E8938Phys *)lbl_1_bss_7AE98)[index];
case 3: return &((E8938Phys *)lbl_1_bss_7AEA0)[index];
case 4: return &((E8938Phys *)lbl_1_bss_7AEA8)[index];
case 5: return &((E8938Phys *)lbl_1_bss_7AEB0)[index];
}
return 0;
}
static inline s16 E8938_count_impl(PhysTables *groups,s16 group) {
switch(group) {
case 0: return lbl_1_bss_7AE8C;
case 1: return lbl_1_bss_7AE94;
case 2: return lbl_1_bss_7AE9C;
case 3: return lbl_1_bss_7AEA4;
case 4: return lbl_1_bss_7AEAC;
case 5: return lbl_1_bss_7AEB4;
}
return -1;
}
static inline f32 E8938_lensq(Vec3 *v) {
f32 mag;
f32 x;
f32 y;
f32 z;
x=v->x;
y=v->y;
z=v->z;
mag=x*x;
mag+=y*y;
mag+=z*z;
return mag;
}
static inline s32 E8938_overlap(E8938Phys *a, E8938Phys *b) {
Vec3 d;
f32 r;
psvec_sub(&a->pos, &b->pos, &d);
d.y=0.0f;
r=a->scale*a->sx;
if ((r+(f32)(b->scale*b->sx))*(r+(f32)(b->scale*b->sx)) >= E8938_lensq(&d)) return 1;
return 0;
}
s32 fn_1_E8938(u32 arg0, u32 arg1) {
PhysTables *p_lbl_1_bss_7AE88;
s32 v0;
s32 v1;
Sig_fn_1_24F10_Fn_1_24F10 *v2;
Sig_fn_1_24F10_Fn_1_24F10 *t0;
E8938Mtx matrix;
char name[32];
Vec3 delta;
Vec3 base;
Vec3 facing;
f32 quat[4];
Vec3 origin;
E8938Angles angles;
E8938Entry *entry;
E8938Render *render;
E8938Phys *p;
s16 j;
s16 sector;
s16 i;
s16 k;
s32 visible;
s32 near;
s32 middle;
s16 distance;
s32 difference;
s32 mode;
f32 factor1;
f32 factor2;
f32 size;
f32 depth;
f32 f;
p_lbl_1_bss_7AE88=(PhysTables *)&lbl_1_bss_7AE88;

t0=((Sig_fn_1_24F10_Fn_1_24F10 *)fn_1_86254(((fn_1_E8938_Obj_1_bss_8B3A0 *)&lbl_1_bss_8B3A0)->unk_9E));
v0=0;
v1=0;
v2=t0;
entry=E8938_find("BIGROCK01");
render=entry->model->frames->object;
fn_80073778(render->field24,0);
fn_80073778(render->field24,1);
origin=(Vec3){0.0f, 0.0f, 0.0f};
lbl_8006D7DC(&origin);
lbl_8006DB74(&matrix);
lbl_8006DFE8(&matrix);
fn_80072558();
f=0.0f;
fn_1_5621C(f,f,f,f);
for (sector=2;sector<=34;sector++) {
if (*v2->field49c->current+3 < sector || *v2->field49c->current-2 > sector) continue;
sprintf(name,"BIGROCK%02d",sector);
if (sector==11) sprintf(name,"BIGROCK011");
entry=E8938_find(name);
render=entry->model->frames[entry->model->count-1].object;
if (fn_1_54E34(&render->center,render->radius)) fn_1_556B8(render);
}
for (j=1;j<=5;j++) {
sprintf(name,"C38_ROAD%02d",j);
entry=E8938_find(name);
render=entry->model->frames[entry->model->count-1].object;
if (fn_1_54E34(&render->center,render->radius)) fn_1_556B8(render);
}
f=1.0f;
fn_1_5621C(f,f,f,f);
fn_80074918(1,1,0);
for(i=0;i<6;i++) {
for(k=0;k<E8938_count_impl(p_lbl_1_bss_7AE88,i) ;k++) {
visible=0; near=0; middle=0;
p=E8938_get_impl(p_lbl_1_bss_7AE88,i,k) ;
lbl_8006DFE8(&p->matrix);
if(fn_1_54F5C(&p->render->center,p->render->radius,(((p->sx>p->sy?p->sx:p->sy))>p->sz?((p->sx>p->sy?p->sx:p->sy)):p->sz) )) visible=1;
difference=p->sector-*v2->field49c->current;
distance=difference < 0 ? -difference : difference;
if(distance<2) near=1;
else if(distance<4) middle=1;
else continue;
if (!(p->flags & 0x2000000000ULL)) continue;
if(visible!=1 && near!=1) continue;
mode=5;
if(near==1) mode=16;
else if(middle==1) mode=6;
base=(Vec3){0.0f, 0.0f, 1.0f};
size=p->sx*p->scale;
depth=2.0f*size;
fn_1_681C(v2->field475, (u32 *)(void *)(&delta));
psvec_sub(&p->pos,&delta,&delta);
delta.y=0.0f;
mathutil_mtxA_rotate_x(0x4000);
f=E8938_lensq(&delta);
if((2.0f+size)*(2.0f+size)>=f) {
if(*(s16 *)((u8 *)game_camera_get()+0xa4)==0) continue;
fn_80008BA8(&facing,&v2->field1bc,12);
fn_8006E978( (f32 *)(void *)(quat), (Vec3 *)(void *)(&base), (Vec3 *)(void *)(&facing));
mathutil_mtxA_from_quat(quat);
fn_8006F6A8( (BgForMatrixAngles *)(void *)(&angles));
factor1=-3.0f*size;
psvec_scale(&facing,factor1,&facing);
} else {
facing.x=0.0f; facing.y=1.0f; facing.z=0.0f;
fn_8006E978( (f32 *)(void *)(quat), (Vec3 *)(void *)(&base), (Vec3 *)(void *)(&facing));
mathutil_mtxA_from_quat(quat);
fn_8006F6A8( (BgForMatrixAngles *)(void *)(&angles));
factor2=-2.0f*size;
psvec_scale(&facing,factor2,&facing);
}
lbl_8006D7DC(&p->pos);
lbl_8006E0A4(&facing);
mathutil_mtxA_rotate_z(angles.z);
mathutil_mtxA_rotate_y(angles.y);
mathutil_mtxA_rotate_x(angles.x);
lbl_8006E15C(size,size,depth);
lbl_8006DB74(&matrix);
lbl_8006DFE8(&matrix);
fn_80072558();
if(p->id==4 && E8938_overlap(p,&((E8938Phys *)lbl_1_bss_7AE98)[3]) ) continue;
if(p->id==15 && E8938_overlap(p,&((E8938Phys *)lbl_1_bss_7AE98)[16]) ) continue;
if(p->id==22 && E8938_overlap(p,&((E8938Phys *)lbl_1_bss_7AE98)[23]) ) continue;
if(p->id==63 && E8938_overlap(p,&((E8938Phys *)lbl_1_bss_7AE98)[72]) ) continue;
if(p->id==69 && E8938_overlap(p,&((E8938Phys *)lbl_1_bss_7AE98)[72]) ) continue;
if(p->id==103 && E8938_overlap(p,&((E8938Phys *)lbl_1_bss_7AE98)[117]) ) continue;
if(p->id==104 && E8938_overlap(p,&((E8938Phys *)lbl_1_bss_7AE98)[118]) ) continue;
if(p->id==115 && E8938_overlap(p,&((E8938Phys *)lbl_1_bss_7AE98)[116]) ) continue;
fn_80074918(1,1,0);
fn_800728A8(2,1,0,10);
fn_80072864(1);
fn_80037E30(mode);
fn_800728A8(2,1,0,10);
fn_80072864(2);
fn_80037E30(mode);
}
}
fn_80072864(2);
fn_800728A8(0,1,0,10);
fn_80074918(1,1,1);
return 0;
}

/* WARNING: compiler-diff device, not original code: retail .data ends with two model names that no
 * remaining function reads (a stripped variant of fn_1_E8938); this stand-in emits them and is stripped. */
static void phys_stripped_model_names(char *name) {
    strcpy(name, "BIGROCK02");
    strcpy(name, "C38_ROAD02");
}

/* fzgx-tu: fn_1_E95B4 */
void fn_1_E95B4(void) {
    Camera *camera;
    f32 camera_y;

    if ((lbl_1_bss_7AEB8.flags & (0xFFFFFFFFu << 31)) == 0) {
        return;
    }

    camera = ((Camera *)game_camera_get());
    lbl_1_bss_7AEB8.block.unk_250 = camera->unk_8;
    camera = ((Camera *)game_camera_get());
    camera_y = lbl_1_bss_7AEB8.block.unk_250;
    lbl_1_bss_7AEB8.block.unk_254 = camera->unk_C;

    if (camera_y < 1.0f || camera_y > 179.0f) {
        lbl_1_bss_7AEB8.block.unk_250 = 55.0f;
        lbl_1_bss_7AEB8.block.unk_254 = fn_1_A6FE8();
    }

    lbl_1_bss_7AEB8.block.unk_258 = 0.1f;
    lbl_1_bss_7AEB8.block.unk_25C = 90000.0f;
    fn_1_8D1C8(lbl_1_bss_7AEB8.block.unk_20C, (void (*)(void))fn_1_E8938, 0);
}

/* WARNING: compiler-diff device, not original code: stripped-function stand-ins. Retail's .rodata ends with a
 * {0, 0, 1} vector, six green colours, 200.0f and a yellow colour that no function of the TU reads: the locals of
 * functions the linker stripped after fn_1_E95B4. These stand-ins create them in place and are stripped too. */
static void phys_stripped_axis(Vec3 *axis, PhysColor *colors, f32 *size) {
    Vec3 z = {0.0f, 0.0f, 1.0f};
    PhysColor green[6] = {{0x00, 0xFF, 0x00, 0x00}, {0x00, 0xFF, 0x00, 0x00}, {0x00, 0xFF, 0x00, 0x00},
                          {0x00, 0xFF, 0x00, 0x00}, {0x00, 0xFF, 0x00, 0x00}, {0x00, 0xFF, 0x00, 0x00}};
    s32 i;

    *axis = z;
    for (i = 0; i < 6; i++) {
        colors[i] = green[i];
    }
    *size = 200.0f;
}

static void phys_stripped_yellow(PhysColor *color) {
    PhysColor yellow = {0xFF, 0xFF, 0x00, 0x00};
    *color = yellow;
}
