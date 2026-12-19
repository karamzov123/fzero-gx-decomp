/* Built with -fp_contract off (TU-wide build setting, MWCC's default; SMB1's game code from the same engine builds this way). */
#include "types.h"
#include "game/scene_models.h"
#include "rel/main_rel/sound_se.h"
#include "rel/main_rel/camera_view.h"
#include "dol/mathutil.h"
#include "msl/string.h"
#include "rel/main_rel/heap.h"
#include "version.h"
#include "ppc_intrinsics.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/effect_car.h"
#include "game/vec3.h"
#include "rel/main_rel/car.h"
#include "dolphin/hw_regs.h"
#include "psvec.h"
#include "lc_mtx.h"
#include "rel/main_rel/effect.h"
#include "rel/main_rel/car_test.h"
#include "game/effect.h"
#include "mathutil_mtxA_set_translate.h"
#include "mathutil_lc.h"
#include "mathutil_vec_dot_prod.h"
#include "mathutil_vec_cross_prod.h"
#include "mathutil_dot_3.h"
#include "mathutil_cross_3.h"
#include "mathutil_vec_distance_sq.h"
#include "mathutil.h"
#include "game/rand.h"
#include "game/main_rel/car_types.h"


struct fn_1_6AF70_lbl_801A66A0 {
    u32 unk_0;
};


typedef struct Fn1_6C87CCar {
    u8 pad_00[0x18];
    s16 unk_18;
    u8 pad_1a[0x22];
    Vec3 unk_3c;
    Vec3 unk_48;
    u8 pad_54[0x64];
    u8 unk_b8[0x30];
} Fn1_6C87CCar;

struct fn_1_6D488_Arg0 { u8 pad_0[0x18]; s16 unk_18; u8 pad_1a[0x9e]; f32 mtx[3][4]; };



typedef struct Car68B6C {
    u8 pad0[0x390];
    u32 flags;
    u8 pad394[0x26];
    s16 state;
} Car68B6C;

typedef struct Car69BCC {
    u8 pad0[0x390];
    u32 flags;
} Car69BCC;


typedef struct {
    f32 x, y, z;
} fn_1_6F90C_Vec3f;


struct Fn1_6D6A8Car {
    u8 pad_00[0x18];
    s16 field_18;
};

struct EffectCarData {
    u32 flags;
    s16 field_4;
    u8 pad_6[0x475 - 6];
    s8 field_475;
};

struct fn_1_6F90C_EffectCar {
    u8 pad_00[0x38];
    struct EffectCarData *data;
    fn_1_6F90C_Vec3f pos;
    u8 pad_48[0x5c - 0x48];
    u16 field_5c;
    u8 pad_5e[0xb2 - 0x5e];
    u16 field_b2;
};



typedef struct Fn1_6DD68Car {
    u8 pad_00[0x18];
    s16 unk_18;
    u8 pad_1a[0x22];
    Vec3 unk_3c;
    Vec3 unk_48;
    u8 pad_54[0x64];
    u8 unk_b8[0x30];
} Fn1_6DD68Car;

struct fn_1_6ED40_Arg0 {
 u8 pad_0[0x18]; s16 unk_18;
 u8 pad_1A[0x22]; f32 unk_3C, unk_40, unk_44;
 u8 pad_48[0x70]; u8 unk_B8[1];
};

typedef struct {
    u8 pad_0[0x18];
    s16 id;
} fn_1_723E0_EffectCar;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} fn_1_6E320_EffVec;

typedef struct {
    u8 pad_0[0x18];
    s16 unk_18;
    u8 pad_1A[0x3C - 0x1A];
    fn_1_6E320_EffVec pos;
    u8 pad_48[0xB4 - 0x48];
    f32 unk_B4;
    u8 unk_B8[0x30];
} EffCar;

typedef struct Player68B6C {
    u8 pad0[0x475];
    s8 camera;
} Player68B6C;

typedef struct Player694A4 {
    u8 pad0[0x475];
    u8 camera;
} Player694A4;

typedef struct Player69BCC {
    u8 pad0[0x475];
    u8 camera;
} Player69BCC;

struct fn_1_6CF3C_Vec { f32 x, y, z; };

struct fn_1_6CF3C_Arg0 {
    u8 pad_0[0x18];
    s16 unk_18;
    u8 pad_1A[2];
    f32 unk_1C, unk_20, unk_24;
    u8 pad_28[0x14];
    struct fn_1_6CF3C_Vec unk_3C;
    struct fn_1_6CF3C_Vec unk_48;
    u8 pad_54[0x64];
    f32 unk_B8[12];
};


typedef struct MachineState_6D7BC {
    u8 pad_000[0x475];
    s8 unk_475;           /* 0x475 */
} MachineState_6D7BC;

typedef struct Source_6D7BC {
    u8 pad_00[0x18];
    s16 unk_18;         /* 0x18 */
    u8 pad_1a[0x1e];
    MachineState_6D7BC *unk_38; /* 0x38 */
    u8 pad_3c[0xc];
    Vec3 unk_48;    /* 0x48 */
    u8 pad_54[0x64];
    u8 unk_B8[0x30];        /* 0xb8 */
} Source_6D7BC;

typedef struct Fn6FFA0Car {
    u8 pad_00[0x18];
    s16 unk_18;
    u8 pad_1a[0x9e];
    u8 unk_b8[4];
} Fn6FFA0Car;


struct Fn1_714A8Car {
    u8 pad_00[0x38];
    u8 *field_38;
    f32 field_3c;
    f32 field_40;
    f32 field_44;
    Vec3 field_48;
};

struct fn_1_7099C_Arg0 {
 u8 pad_0[0x18]; s16 unk_18; u8 pad_1A[0x1E]; MachineState_6D7BC *unk_38;
 Vec3 pos; Vec3 vel; u8 pad_54[0x64]; u8 matrix[0x30];
};

typedef struct Obj69BCC {
    u8 pad0[0x138];
    u64 flags;
    u8 pad140[0x30];
    Vec3 normal;
} Obj69BCC;


struct fn_1_6AF70_lbl_1_bss_6F3A4 {
    f32 unk_0[30];
};

struct Sig_fn_1_867CC_fn_1_867CC_Arg1 { u32 unk_0; u32 unk_4; u32 unk_8; };

typedef struct Fn1_71D0CCar {
    u8 pad_00[0x18];
    s16 id;              /* 0x18 */
    u8 pad_1a[0x1e];
    u32 unk_38;          /* 0x38 */
    u8 pad_3c[0xc];
    Vec3 vel;    /* 0x48 */
    u8 pad_54[0x4];
    s16 unk_58;          /* 0x58 */
    u8 pad_5a[0x5e];
    u8 mtx[0x30];        /* 0xb8 */
} Fn1_71D0CCar;

typedef struct Fn1_71024Car {
    u8 pad_00[0x18];
    s16 unk_18;
    u8 pad_1a[0x1e];
    u8 *unk_38;
    Vec3 pos;
    Vec3 vel;
} Fn1_71024Car;

typedef struct {
    u32 a;
    u32 b;
} Struct_1_6FD58_pair48;

typedef struct {
    u8 pad_00[0x18];
    s16 field_18;
    u16 field_1a;
    f32 field_1c;
    f32 field_20;
    f32 field_24;
    u8 pad_28[0x14];
    f32 field_3c;
    f32 field_40;
    f32 field_44;
    Struct_1_6FD58_pair48 field_48;
    u32 field_50;
    u8 pad_54[0x64];
    u8 field_b8[0x30];
} Struct_1_6FD58;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Sig_fn_80008C20_fn_80008C20_Vec;

struct fn_1_72318_EffectCar {
    u8 pad_18[0x18];
    s16 field_18;
    u8 pad_1a[0x1e];
    u32 field_38;
    u8 pad_3c[0x7c];
    u8 field_b8;
};


struct EffectCar {
    u8 pad_00[0x18];
    s16 field_18;
    u8 pad_1a[0x1a];
    u32 field_34;
};
#include "game/game_main.h"
extern f32 fn_1_8652C(int index);
extern s32 fn_1_66B8(void *, f32);
extern void fn_1_6C87C(Fn1_6C87CCar *car, Vec3 *dir, f32 arg2);
extern void fn_1_6D488();
extern void fn_1_862A8(int, void *);
extern u32 fn_1_864E8(int index);
extern u32 fn_1_86514(int index);
extern void *fn_1_868C0(s8 index);
extern void fn_1_6D6A8();
extern void fn_1_6F404(void *arg0, void *arg1);
extern void fn_1_6F8D0(void *arg0, void *arg1);
extern void fn_1_6F90C(struct fn_1_6F90C_EffectCar *self, void *arg1);
extern void fn_1_71CA0(void *arg0, void *arg1, u16 arg2);
extern void fn_1_862D4(int value, void *result);
extern void fn_1_8636C(int index, void *arg);
extern void fn_1_A3C78(s32 arg0, s32 arg1);
extern void fn_1_6BFB8(u32 arg0);
extern u32 fn_1_8627C(s32 index);
extern u32 fn_1_1FB80(void *pos, u32 mask);
extern void fn_1_6DD68(Fn1_6DD68Car *car, void *unused, u32 count);
extern void fn_1_6E62C();
extern void fn_1_6ED40(struct fn_1_6ED40_Arg0 *arg0, void *arg1);
extern void fn_1_723E0(fn_1_723E0_EffectCar *car);
extern u16 fn_1_584AC(void);
extern void fn_1_A2E5C(s32 arg0, s32 arg1);
extern s32 fn_1_6EC0(u8);
extern s16 fn_1_6E320(void *, void *, u8, f32);
extern void fn_1_6A7A4(u32 arg0, void *arg1);
extern void fn_1_6AF70(u32 arg0, void * arg1);
extern void fn_1_6B8A4();
extern void fn_1_6F288(struct EffectCar *arg0);
extern void fn_1_106EA4(f32 arg0);
extern void *fn_1_86254(int index);
extern void fn_1_8658C(int, void *);
extern void lbl_8006D5F0(f32, void *, void *);
extern void fn_1_A33F0(s32 arg0, f32 arg1);
extern void fn_1_6CF3C(struct fn_1_6CF3C_Arg0 *arg0, struct fn_1_6CF3C_Vec *arg1, f32 arg2, f32 arg3);
extern s16 fn_1_58F50(const void *source);
extern s16 camera_get_entry_field_0xa4(u32 index);
extern void fn_1_6E140(Vec3 *arg0, Vec3 *arg1, f32 arg2);
extern void fn_1_A5594(u32 arg0, void *pos);
#include "game/story_progress.h"

extern void fn_1_6D7BC(Source_6D7BC *src, void *arg1, f32 strength);
extern void fn_1_6FFA0(Fn6FFA0Car *car, void *arg1, u32 arg2);
extern void fn_1_714A8(struct Fn1_714A8Car *car, f32 *axis, u32 arg2, f32 size);
extern void fn_1_7099C(struct fn_1_7099C_Arg0 *arg0, Vec3 *arg1, u32 arg2, f32 arg3, f32 arg4);
extern void *fn_1_E54A8(s16 type, s16 index);
extern s16 fn_1_E5430(s16 index);
extern void fn_1_A2FC8(s32, f32);
extern void fn_1_867CC(s16 arg0, void *arg1);
extern u8 fn_1_86634(int index);
extern s16 fn_1_59078(void *arg0);
extern void mathutil_mtxA_rotate_y(s16);
extern void mathutil_mtxA_rotate_x(s16);
extern void fn_8006E2B0(void *, void *);
extern void fn_8006F1F0(void *arg0, void *arg1, void *arg2);
extern u32 lbl_801A63C0;
extern struct fn_1_6AF70_lbl_1_bss_6F3A4 lbl_1_bss_6F3A4;
extern s16 fn_1_72318();
extern void fn_1_71D0C();
extern void fn_1_71024(Fn1_71024Car *car, Vec3 *vel, u32 count, f32 scale);
extern void fn_1_71768(u32 arg0, u32 arg1);
extern void fn_1_702A0(void *arg0, void *arg1, u8 count_arg, u8 arg3);
extern u32 fn_80008C20(void *, void *, void *);
extern void fn_1_6FD58(Struct_1_6FD58 *arg0, Sig_fn_80008C20_fn_80008C20_Vec *arg1, f32 arg2, f32 arg3);
extern void game_camera_set_shake(s16 index, s16 mode, s32 value, const f32 *delta);

char lbl_1_data_1D8A8[] = "effect_car.c";
s8 lbl_1_bss_6C878[0x60];

typedef struct Fn1_680F8Arg {
    u8 pad_00[0x18];
    s16 unk_18;
    u16 unk_1a;
    u8 pad_1c[0x18];
    u32 unk_34;
    u8 *unk_38;
    u8 unk_3c[4];
} Fn1_680F8Arg;


void fn_1_680F8(Fn1_680F8Arg *arg) {
    u8 *p;
    EffectObject entry;
    u32 n;
    s32 i;

    arg->unk_1a = 0xffff;
{
    u8 *base;
    base = arg->unk_38;
    arg->unk_34 = (u32)fn_1_4630(__OSCurrHeap, 0x300, lbl_1_data_1D8A8, 0xc7);
    fn_1_862D4(arg->unk_18, arg->unk_3c);
    memset( &entry, 0, 0xe8);
    entry.id = arg->unk_18;
    entry.type = 4;
    p = base;
}
    for (i = 0; i < 4; i++) {
        entry.unk_38 = p + 0x3b4;
        fn_1_58E3C(&entry);
        p += 0x30;
    }
    n = fn_1_58C4();
    for (i = 0; i < n; i++) {
        lbl_1_bss_6C878[i * 24] = -1;
    }
}
typedef struct Fn1_68248Arg {
    u8 pad0[0x34];
    void *unk_34;
} Fn1_68248Arg;

// Register the effect resource with the shared effect manager.
void fn_1_68248(Fn1_68248Arg *arg) {
    fn_1_46B4(__OSCurrHeap, (arg->unk_34), lbl_1_data_1D8A8, 0xe2);
}
/* Clamp x to [lo, hi]. */
static inline f32 fn_1_68284_clampf(f32 lo, f32 hi, f32 x) {
    return (x < lo) ? lo : ((x > hi) ? hi : x);
}
#define F32_AT(p, o) (*(f32 *)((u8 *)(p) + (o)))
#define U32_AT(p, o) (*(u32 *)((u8 *)(p) + (o)))
#define S32_AT(p, o) (*(s32 *)((u8 *)(p) + (o)))
#define S16_AT(p, o) (*(s16 *)((u8 *)(p) + (o)))
#define U16_AT(p, o) (*(u16 *)((u8 *)(p) + (o)))
#define S8_AT(p, o) (*(s8 *)((u8 *)(p) + (o)))
static inline f32 effect_distance(const Vec3 *a, const Vec3 *b) {
    f32 dx = a->x;
    f32 dy = a->y;
    f32 dz = a->z;

    dx -= b->x;
    dy -= b->y;
    dz -= b->z;

    return lbl_8006D0B4(mathutil_sum_of_sq_3(dx, dy, dz));
}

/* Distance from pos to the nearest player. */
static inline f32 effect_nearest_player_distance(const Vec3 *pos) {
    Vec3 player;
    u32 count;
    u32 i;
    f32 min;

    count = fn_1_58C4();
    fn_1_681C(0, &player);
    min = effect_distance(pos, &player);
    for (i = 1; i < count; i++) {
        fn_1_681C(i, &player);
        min = (min < effect_distance(pos, &player)) ? min : effect_distance(pos, &player);
    }
    return min;
}

static inline void fn_1_68284_cross(const Vec3f *a, const Vec3f *b, f32 *out) {
    mathutil_vec_cross_prod((Vec3 *)a, (Vec3 *)b, (Vec3 *)out);
}
void fn_1_68284(u32 arg0) {
    typedef struct {
        u8 pad_00[0x3C];
        union {
            Vec3f vec;
            Triple triple;
        } pos;
        Vec3f vel;
    } Fn1_68284Car;
    Fn1_68284Car *car = (Fn1_68284Car *)arg0;
    u32 flags;
    void *state;
    s16 id;
    u32 data;
    s16 level;
    s32 active;
    f32 distance;
    f32 speed;
    f32 a, c, b;
    s32 divisor;
    u32 bits;
    u32 mask;
    f32 intensity;
    Triple loc_5C;
    Vec3f loc_50;
    Vec3f loc_44;
    Vec3f loc_38;
    Vec3f loc_2C;
    f32 loc_20[3];
    Vec3f loc_14;

    id = S16_AT(arg0,0x18);
    data = U32_AT(arg0,0x38);
    active = 0;
    state = fn_1_868C0(id);
    level = S16_AT(state,0x3ba);
    fn_1_862D4(id, &loc_5C);
    distance = effect_nearest_player_distance((Vec3 *)&loc_5C);
    loc_50 = car->pos.vec;
    loc_44.x = F32_AT(&loc_5C,0) - loc_50.x;
    loc_44.y = F32_AT(&loc_5C,4) - loc_50.y;
    loc_44.z = F32_AT(&loc_5C,8) - loc_50.z;
    flags = fn_1_864E8(id);
    speed = fn_1_8652C(id);
    fn_1_8636C(id,(void *)(arg0+0xb8));
    lbl_8006DBAC((Vec3 *)(arg0+0xb8));
    lbl_8006E1F0(&loc_2C,0.0f,0.0f,-1.0f);
    fn_1_862A8(S16_AT(arg0,0x18),(Vec3 *)&loc_38);
    fn_1_68284_cross(&loc_2C, &loc_38, loc_20);
    lbl_8006D668(loc_20);
    car->pos.triple = loc_5C;
    car->vel = loc_44;
    F32_AT(arg0,0x88) = distance;
    a = F32_AT(data,0x184);
    if (a < 25.0f) {
        divisor = 30;
        if (a < 15.0f) divisor = 15;
        fn_1_A3C78(S16_AT(data,4),lbl_801A66A0 % divisor);
    }
    if (U16_AT(data,0x214)) {
#if VERSION == VERSION_JPN
        fn_1_A5594(0xa9092e00, (Vec3 *)(arg0 + 0x3c));
#else
        if (!(lbl_801A66C8 & 0xf)) sound_se_play(0xa9092e00);
#endif
        fn_1_71CA0((void *)arg0,&loc_38,U16_AT(data,0x214));
        if (U16_AT(data,0x214) < 180) return;
    }
    if (!fn_1_66B8(&loc_5C,8.0f) && S8_AT(data,0x475) == -1) return;
    if (flags & 0x80) active = 1;
    if (active) {
        if (flags & 0x40000000) fn_1_6F90C((struct fn_1_6F90C_EffectCar *)arg0,&loc_38);
        if (U32_AT(data,0x58c) & 0x100) fn_1_6F90C((struct fn_1_6F90C_EffectCar *)arg0,&loc_38);
        if (lbl_1_bss_960 == 9) fn_1_6F8D0((void *)arg0,&loc_38);
        if (S16_AT(arg0,0x5c)) S16_AT(arg0,0x5c)--;
        fn_1_6F404((void *)arg0,&loc_38);
        return;
    }
    U32_AT(state,0x390) &= ~0x200000;
    U32_AT(state,0x390) &= ~0x1000000;
    S16_AT(arg0,0x5c) = 0;
    S16_AT(arg0,0xb2) = 0;
    if (level >= 5 && S8_AT(data,0x475) == -1) return;
    if (F32_AT(data,0x184) < 25.0f && !active) fn_1_6C87C((Fn1_6C87CCar *)arg0,(Vec3 *)&loc_38,F32_AT(data,0x184));
    if ((fn_1_86514(id) >> 27) & 1) {
        if ((U32_AT(arg0,8) >> 18) & 1) {
            fn_1_6D6A8((struct Fn1_6D6A8Car *)arg0,F32_AT(data,0x184));
            fn_1_6D488(arg0,&loc_38,F32_AT(data,0x184));
            U32_AT(arg0,8) &= ~0x40000;
        }
    } else {
        U32_AT(arg0,8) |= 0x40000;
    }
    if (level >= 3 && !(flags & 0x20) && S8_AT(data,0x475) == -1) return;
    mask = flags & 0x20;
    if (mask && !active) fn_1_6BFB8(arg0);
    if (!(flags & 2)) {
        if (S32_AT(arg0,0x14)) S32_AT(arg0,0x14)--;
    } else if (S32_AT(arg0,0x14) < 150.0f) {
        if (lbl_801A66A0 & 1) S32_AT(arg0,0x14)++;
    }
    if (lbl_1_data_2A7E0.unk_0 == 10) {
        a = PPC_FABS(F32_AT(fn_1_8627C(id),0x108));
        intensity = fn_1_68284_clampf(0.0f, 10.0f, (f32)((a / 2.0f)) - 8.0f);
        bits = fn_1_1FB80((void *)(arg0+0x3c),0x1f8);
        if (bits & 8) fn_1_6DD68((Fn1_6DD68Car *)arg0, &loc_38,16);
        else if (bits & 16) fn_1_6DD68((Fn1_6DD68Car *)arg0, &loc_38,8);
        else if (bits & 32) fn_1_6DD68((Fn1_6DD68Car *)arg0, &loc_38,4);
        else if (bits & 64) fn_1_6DD68((Fn1_6DD68Car *)arg0, &loc_38,(s32)intensity);
        else if (bits & 128) fn_1_6DD68((Fn1_6DD68Car *)arg0, &loc_38,(s32)intensity);
        else if (bits & 256) fn_1_6DD68((Fn1_6DD68Car *)arg0, &loc_38,(s32)intensity);
    }
    if (lbl_1_data_2A7E0.unk_0 == 4) {
        fn_1_8627C(id);
        if (fn_1_1FB80((void *)(arg0+0x3c),1) & 1) {
            fn_1_6E62C(arg0,loc_20);
            if (id != camera_get_mode() || fn_1_58C4() != 0) fn_1_6ED40((struct fn_1_6ED40_Arg0 *)arg0,&loc_38);
        }
    }
    if ((fn_1_86514(id) >> 29) & 1) fn_1_723E0((fn_1_723E0_EffectCar *)arg0);
    if (level >= 2 && (fn_1_584AC() % 2) && S8_AT(data,0x475) == -1) return;
    if ((flags & 0x400000) && !active) {
        S32_AT(arg0,0x14) = 150.0f * (0.125f + (f32)(0.125f * (fn_1_584AC() / 32767.0f)));
        fn_1_A2E5C(id,1);
    }
    if ((flags & 0x40) && !active) {
        S32_AT(arg0,0x14) = 150.0f * (0.125f + (f32)(0.125f * (fn_1_584AC() / 32767.0f)));
        fn_1_A2E5C(id,0);
        loc_14.x = -loc_2C.x;
        loc_14.y = -loc_2C.y;
        loc_14.z = -loc_2C.z;
        if (id == camera_get_mode() && fn_1_58C4() == 1 && fn_1_6EC0(0))
            fn_1_6E320((void *)arg0,&loc_14,0,0.0f);
    }
    if (mask && !active && S32_AT(arg0,0x14)) fn_1_6A7A4(arg0,&loc_38);
    if (!active) fn_1_6AF70(arg0,loc_20);
    if (flags & 0x10) {
        S16_AT(arg0,0x5a) = fn_1_68284_clampf(0.0f, 30.0f, (20.0f * speed) / 1200.0f);
    }
    if (S16_AT(arg0,0x5a) > 0) {
        S16_AT(arg0,0x5a)--;
        fn_1_6B8A4(arg0,loc_20);
    }
    if ((flags & 8) || (flags & 0x20000)) {
        if ((U32_AT(arg0,8) >> 13) & 1) fn_1_6F288((struct EffectCar *)arg0);
        U32_AT(arg0,8) &= ~0x2000;
    } else U32_AT(arg0,8) |= 0x2000;
    if (flags & 0x800000) fn_1_106EA4(0.15f);
}
#undef F32_AT
#undef U32_AT
#undef S32_AT
#undef S16_AT
#undef U16_AT
#undef S8_AT
#undef DISTANCE
#undef F32_AT
#undef U32_AT
#undef S32_AT
#undef S16_AT
#undef U16_AT
#undef S8_AT
#undef DISTANCE
// Stub function that immediately returns.
void fn_1_68B68(void) {
}

#define CLAMP(x, lo, hi) ((x) < (lo) ? (lo) : (x) > (hi) ? (hi) : (x))

/* removes t's part along the normal n */
static inline void project68B6C(Vec3 *t, Vec3 *n) {
    f32 d = -mathutil_vec_dot_prod((Vec3 *)t, (Vec3 *)n);

    t->x = t->x + d * n->x;
    t->y = t->y + d * n->y;
    t->z = t->z + d * n->z;
}

/* is a longer than b? */
static inline s32 is_longer68B6C(Vec3 *a, Vec3 *b) {
    register f32 lenB, lenA;
    register f32 bx, by, bz;
    register f32 ax, ay, az;

    ax = a->x;
    ay = a->y;
    az = a->z;
    bx = b->x;
    by = b->y;
    bz = b->z;
    MATHUTIL_DOT_3(lenA, ax, ay, az, ax, ay, az);
    MATHUTIL_DOT_3(lenB, bx, by, bz, bx, by, bz);
    return lenA >= lenB;
}

void fn_1_68B6C(s8 a, s8 b) {
    EffectObject effect;
    u32 matA[12];
    u32 matB[12];
    Vec3 posA;
    Vec3 posB;
    Vec3 prevA;
    Vec3 prevB;
    Vec3 velA;
    Vec3 velB;
    Vec3 upA;
    Vec3 upB;
    Vec3 dir;
    Vec3 rel;
    Player68B6C *pa;
    Player68B6C *pb;
    Car68B6C *carA;
    Car68B6C *carB;
    f32 speed;
    f32 intensity;
    f32 spread;
    f32 scale;
    f32 k;
    s32 effectType;
    s32 id;

    pa = fn_1_86254(a);
    pb = fn_1_86254(b);
    carA = fn_1_868C0(a);
    carB = fn_1_868C0(b);
    {
        s32 state = carA->state;
        if (carA->flags & 0x1000000) return;
        if (carB->flags & 0x1000000) return;
        if (state >= 3 && pa->camera == -1) return;
    }

    memset(&effect, 0, sizeof(effect));
    effect.view_mask = 0xffff;
    effect.color.x = 255.0f;
    effect.color.y = 102.0f;
    effect.color.z = 0.0f;
    fn_1_862D4(a, &posA);
    fn_1_862D4(b, &posB);
    fn_1_8658C(a, &prevA);
    fn_1_8658C(b, &prevB);
    fn_1_8636C(a, matA);
    fn_1_8636C(b, matB);
    velA.x = posA.x - prevA.x;
    velA.y = posA.y - prevA.y;
    velA.z = posA.z - prevA.z;
    velB.x = posB.x - prevB.x;
    velB.y = posB.y - prevB.y;
    velB.z = posB.z - prevB.z;
    rel.x = velB.x - velA.x;
    rel.y = velB.y - velA.y;
    rel.z = velB.z - velA.z;
    dir.x = posB.x - posA.x;
    dir.y = posB.y - posA.y;
    dir.z = posB.z - posA.z;
    lbl_8006D668(&dir);
    fn_1_862A8(a, &upA);
    fn_1_862A8(b, &upB);
    upA.x += 0.8 * dir.x;
    upA.y += 0.8 * dir.y;
    upA.z += 0.8 * dir.z;
    upB.x -= 0.8 * dir.x;
    upB.y -= 0.8 * dir.y;
    upB.z -= 0.8 * dir.z;
    lbl_8006D5F0(1.6f, &dir, &dir);
    speed = mathutil_vec_dot_prod((Vec3 *)&rel, (Vec3 *)&rel);
    posA.x += dir.x;
    posA.y += dir.y;
    posA.z += dir.z;
    speed = 3.0f * speed;
    intensity = CLAMP(speed, 0.01f, 0.6f);
    id = a;
    fn_1_A33F0(id, intensity);
    effect.pos = posA;
    effect.vel = velA;
    effect.id = a;
    lbl_8006DD14(matA, effect.mtx);
    fn_1_6CF3C((struct fn_1_6CF3C_Arg0 *)&effect, (struct fn_1_6CF3C_Vec *)&upA, 0.3 * intensity, 0.7f);
    posB.x -= dir.x;
    posB.y -= dir.y;
    posB.z -= dir.z;
    effect.pos = posB;
    effect.vel = velB;
    effect.id = b;
    lbl_8006DD14(matB, effect.mtx);
    fn_1_6CF3C((struct fn_1_6CF3C_Arg0 *)&effect, (struct fn_1_6CF3C_Vec *)&upB, 0.3 * intensity, 0.7f);
    if (intensity <= 0.2f) return;

    for (effectType = 1; effectType < 2; effectType++) {
        memset(&effect, 0, sizeof(effect));
        if (is_longer68B6C(&velA, &velB)) {
            id = a;
        } else {
            id = b;
        }
        effect.id = id;
        effect.type = 5;
        effect.view_mask = 1;
        if (effectType == 2) {
            effect.flags |= 0x8000;
        } else {
            effect.flags |= 0x10000;
        }
        effect.pos = posA;
        scale = 0.7f + 0.4f * (fn_1_584AC() / 32767.0f);
        effect.vel.x = velA.x * scale;
        effect.vel.y = velA.y * scale;
        effect.vel.z = velA.z * scale;
        spread = 0.1f * lbl_8006D0B4(mathutil_sum_of_sq_3(velA.x, velA.y, velA.z));
        effect.vel.x += spread * (fn_1_584AC() / 32767.0f - 0.5f);
        effect.vel.y += spread * (fn_1_584AC() / 32767.0f - 0.5f);
        effect.vel.z += spread * (fn_1_584AC() / 32767.0f - 0.5f);
        project68B6C(&effect.vel, &upA);
        effect.unk_94 = posB;
        effect.unk_A0.x = 1.5f * velB.x;
        effect.unk_A0.y = 1.5f * velB.y;
        effect.unk_A0.z = 1.5f * velB.z;
        spread = 2.0 * lbl_8006D0B4(mathutil_sum_of_sq_3(effect.unk_A0.x, effect.unk_A0.y, effect.unk_A0.z));
        effect.unk_A0.x += spread * (fn_1_584AC() / 32767.0f - 0.5f);
        effect.unk_A0.y += spread * (fn_1_584AC() / 32767.0f - 0.5f);
        effect.unk_A0.z += spread * (fn_1_584AC() / 32767.0f - 0.5f);
        {
            f32 shade = 0.8f + 0.2f * (fn_1_584AC() / 32767.0f);
            effect.color.x = (255.0f * (0.5f * (1.0f + shade))) / 255.0f;
            effect.color.y = (85.0f * shade) / 255.0f;
            effect.color.z = 0.0f;
        }
        effect.dir.x = upA.x + 0.4f * (fn_1_584AC() / 32767.0f - 0.5f);
        effect.dir.y = upA.y + 0.4f * (fn_1_584AC() / 32767.0f - 0.5f);
        effect.dir.z = upA.z + 0.4f * (fn_1_584AC() / 32767.0f - 0.5f);
        lbl_8006D668(&effect.dir);
        effect.unk_AC = 24;
        fn_1_58F50(&effect);
    }
    if (speed <= 0.5f) return;
    if (camera_get_entry_field_0xa4((u8)pa->camera) == 0) return;
    if (camera_get_entry_field_0xa4((u8)pb->camera) == 0) return;
    k = CLAMP(speed / 4.0f, 0.1f, 1.0f);
    fn_1_6E140((Vec3 *)&posA, (Vec3 *)&velA, k);
    fn_1_6E140((Vec3 *)&posB, (Vec3 *)&velB, k);
}
#undef CLAMP

static inline f32 clamp694A4(f32 x, f32 lo, f32 hi) {
    return x < lo ? lo : x > hi ? hi : x;
}

void fn_1_694A4(s32 id, Vec3 *pos, Vec3 *up, f32 scale) {
    static const Vec3 zero = { 0.0f, 0.0f, 0.0f };
    EffectObject effect;
    u32 mtx[12];
    Vec3 carPos;
    Vec3 prev;
    Vec3 vel;
    Vec3 normal;
    f32 spread;

    fn_1_A5594(0xA9092F00, pos);
    memset(&effect, 0, sizeof(effect));
    fn_1_8636C(id, mtx);
    fn_1_862D4(id, &carPos);
    fn_1_862A8(id, &normal);
    fn_1_8658C(id, &prev);
    psvec_sub(&carPos, &prev, &vel);
    effect.pos = *pos;
    effect.vel = vel;
    effect.unk_38 = fn_1_86254(id);
    effect.id = id;
    lbl_8006DD14(mtx, effect.mtx);
    effect.color.x = 255.0f;
    effect.color.y = 102.0f;
    effect.color.z = 0.0f;
    fn_1_6CF3C((struct fn_1_6CF3C_Arg0 *)&effect, (struct fn_1_6CF3C_Vec *)up, scale, 0.7f);
    fn_1_6CF3C((struct fn_1_6CF3C_Arg0 *)&effect, (struct fn_1_6CF3C_Vec *)up, scale, 0.7f);
    fn_1_6CF3C((struct fn_1_6CF3C_Arg0 *)&effect, (struct fn_1_6CF3C_Vec *)up, scale, 0.7f);
    fn_1_6D7BC((Source_6D7BC *)&effect, &normal, 100.0f);
    fn_1_6D7BC((Source_6D7BC *)&effect, &normal, 100.0f);
    fn_1_6D7BC((Source_6D7BC *)&effect, &normal, 100.0f);
    fn_1_6D7BC((Source_6D7BC *)&effect, &normal, 100.0f);
    effect.vel = zero;
    fn_1_6FFA0((Fn6FFA0Car *)&effect, &normal, 38);
    fn_1_714A8((struct Fn1_714A8Car *)&effect, (f32 *)&normal, 22, 3.5f);
    fn_1_714A8((struct Fn1_714A8Car *)&effect, (f32 *)&normal, 22, 3.5f);
    fn_1_7099C((struct fn_1_7099C_Arg0 *)&effect, (Vec3 *)&normal, 0, 0.1f, 30.0f);

    memset(&effect, 0, sizeof(effect));
    effect.id = id;
    effect.type = 5;
    effect.view_mask = 1;
    effect.flags |= 0x10000;
    effect.pos = *pos;
    {
        f32 s = 0.7f + 0.4f * (fn_1_584AC() / 32767.0f);
        Vec3 *t = &effect.vel;
        t->x = vel.x * s;
        t->y = vel.y * s;
        t->z = vel.z * s;
    }
    spread = 0.1f * lbl_8006D0B4(mathutil_sum_of_sq_3(vel.x, vel.y, vel.z));
    effect.vel.x += spread * (fn_1_584AC() / 32767.0f - 0.5f);
    effect.vel.y += spread * (fn_1_584AC() / 32767.0f - 0.5f);
    effect.vel.z += spread * (fn_1_584AC() / 32767.0f - 0.5f);
    {
        f32 d = mathutil_vec_dot_prod((Vec3 *)&effect.vel, (Vec3 *)&normal);
        d = 23.0f - d;
        effect.vel.x = effect.vel.x + d * normal.x;
        effect.vel.y = effect.vel.y + d * normal.y;
        effect.vel.z = effect.vel.z + d * normal.z;
    }
    effect.unk_94 = carPos;
    effect.unk_A0.x = 1.5f * vel.x;
    effect.unk_A0.y = 1.5f * vel.y;
    effect.unk_A0.z = 1.5f * vel.z;
    spread = 2.0 * lbl_8006D0B4(mathutil_sum_of_sq_3(effect.unk_A0.x, effect.unk_A0.y, effect.unk_A0.z));
    effect.unk_A0.x += spread * (fn_1_584AC() / 32767.0f - 0.5f);
    effect.unk_A0.y += spread * (fn_1_584AC() / 32767.0f - 0.5f);
    effect.unk_A0.z += spread * (fn_1_584AC() / 32767.0f - 0.5f);
    {
        f32 shade = 0.8f + 0.2f * (fn_1_584AC() / 32767.0f);
        effect.color.x = (255.0f * (0.5f * (1.0f + shade))) / 255.0f;
        effect.color.y = (85.0f * shade) / 255.0f;
        effect.color.z = 0.0f;
    }
    effect.dir.x = normal.x + 0.4f * (fn_1_584AC() / 32767.0f - 0.5f);
    effect.dir.y = normal.y + 0.4f * (fn_1_584AC() / 32767.0f - 0.5f);
    effect.dir.z = normal.z + 0.4f * (fn_1_584AC() / 32767.0f - 0.5f);
    lbl_8006D668(&effect.dir);
    effect.unk_AC = 24;
    fn_1_58F50(&effect);

    memset(&effect, 0, sizeof(effect));
    effect.id = id;
    effect.type = 38;
    effect.view_mask = 1;
    effect.timer = 60;
    lbl_8006DC6C(mtx);
    {
        f32 z, y, x;
        x = carPos.x;
        y = carPos.y;
        z = carPos.z;
        mtx_set_translate((void *)LC_BASE, x, y, z);
    }
    fn_8006E250(pos, &effect.unk_94);
    effect.scale_target = scale;
    fn_1_58F50(&effect);

    if (scale <= 0.1f) {
        return;
    }
    {
        f32 k = clamp694A4(scale, 0.1f, 1.0f);
        if (camera_get_entry_field_0xa4(((Player694A4 *)fn_1_86254(id))->camera) != 0) {
            fn_1_6E140((Vec3 *)&carPos, (Vec3 *)&vel, k);
        }
    }
}
typedef struct fn_1_69BBC_EffectCar {
    u8 pad_00[0x1a];
    u16 field_1a;
} fn_1_69BBC_EffectCar;

void fn_1_69BBC(fn_1_69BBC_EffectCar *car) {
    car->field_1a = 0xffff;
}
typedef struct Source69BCC {
    u8 pad0[0x18];
    Vec3 pos;
    Vec3 normal;
} Source69BCC;


static inline f32 dist69BCC(Vec3 *a, Vec3 *b) {
    return lbl_8006D0B4(mathutil_vec_distance_sq((Vec3 *)a, (Vec3 *)b));
}

static inline f32 camDist69BCC(Vec3 *pos) {
    Vec3 cam;
    u32 count;
    u32 i;
    f32 d;
    count = fn_1_58C4();
    fn_1_681C(0, &cam);
    d = dist69BCC(pos, &cam);
    for (i = 1; i < count; i++) {
        fn_1_681C(i, &cam);
        d = d < dist69BCC(pos, &cam) ? d : dist69BCC(pos, &cam);
    }
    return d;
}

static inline void reject69BCC(Vec3 *t, Vec3 *n) {
    f32 d = -mathutil_vec_dot_prod((Vec3 *)t, (Vec3 *)n);
    t->x = t->x + d * n->x;
    t->y = t->y + d * n->y;
    t->z = t->z + d * n->z;
}

static inline void rejectl69BCC(Vec3 *t, Vec3 *n) {
    f32 d = -mathutil_vec_dot_prod((Vec3 *)t, (Vec3 *)n);
    t->x = t->x + d * n->x;
    t->y = t->y + d * n->y;
    t->z = t->z + d * n->z;
}

void fn_1_69BCC(EffectObject *effect) {
    EffectObject spark;
    EffectObject glow;
    EffectObject trail;
    Vec3 normal;
    Vec3 prev;
    Vec3 delta;
    Vec3 carPos;
    Vec3 up;
    Source69BCC *source;
    f32 minDist;
    f32 speed;
    f32 power;
    f32 k;
    s32 n;

    source = effect->unk_38;
    if (source == NULL) {
        return;
    }
    if (((Car69BCC *)fn_1_868C0(effect->id))->flags & 0x1000000) {
        return;
    }
    prev = effect->pos;
    effect->pos = source->pos;
    minDist = camDist69BCC(&effect->pos);
    if (minDist > 60.0f) {
        return;
    }
    if (fn_1_864E8(effect->id) & 0x1000000) {
        return;
    }
    normal = source->normal;
    power = 4.0f * lbl_8006D668(&normal);
    delta.x = effect->pos.x - prev.x;
    delta.y = effect->pos.y - prev.y;
    delta.z = effect->pos.z - prev.z;
    speed = lbl_8006D0B4(mathutil_sum_of_sq_3(delta.x, delta.y, delta.z));

    if (effect->unk_B2 & 1) {
        s32 stop = 0;
        if (effect->unk_14 != 0) {
            effect->unk_14--;
            if (power <= 1.1920929e-07f) {
                stop = 1;
            }
        } else if (power < 0.1f || speed < 1.0f) {
            stop = 1;
        }
        if (stop) {
            effect->unk_B2 &= ~3;
        }
    } else {
        if (effect->unk_14 != 0) {
            effect->unk_14--;
        }
        if (power > 0.0f && speed > 0.0f && (fn_1_864E8(effect->id) & 0x800000)) {
            if (effect->unk_14 == 0) {
                effect->unk_B2 |= 3;
            } else {
                effect->unk_B2 |= 1;
            }
            effect->unk_14 = 30;
        } else if (speed > 0.0f) {
            s16 index;
            s16 type;
            for (type = 0; type < 6; type++) {
                for (index = 0; index < fn_1_E5430(type); index++) {
                    if (((Obj69BCC *)fn_1_E54A8(type, index))->flags & 0x40000000000ULL) {
                        normal = ((Obj69BCC *)fn_1_E54A8(type, index))->normal;
                        power = 4.0f * lbl_8006D668(&normal);
                        if (effect->unk_14 == 0) {
                            effect->unk_B2 |= 3;
                        } else {
                            effect->unk_B2 |= 1;
                        }
                        effect->unk_14 = 30;
                        ((Obj69BCC *)fn_1_E54A8(type, index))->flags &= ~0x40000000000ULL;
                        break;
                    }
                }
            }
        }
    }

    if (effect->unk_B2 & 1) {
        fn_1_862D4(effect->id, &carPos);
        memset(&spark, 0, 0xe8);
        spark.id = effect->id;
        spark.type = 5;
        spark.view_mask = 1;
        spark.flags |= 0x8000;
        if (effect->unk_B2 & 2) {
            n = (fn_1_584AC() & 1) + 3;
            effect->unk_B2 &= ~2;
        } else {
            n = 1;
        }
        for (; n > 0; n--) {
            f32 scale;
            f32 spread;
            spark.pos = effect->pos;
            scale = 0.7f + 0.4f * (fn_1_584AC() / 32767.0f);
            spark.vel.x = delta.x * scale;
            spark.vel.y = delta.y * scale;
            spark.vel.z = delta.z * scale;
            spark.vel.x += 0.1f * speed * (fn_1_584AC() / 32767.0f - 0.5f);
            spark.vel.y += 0.1f * speed * (fn_1_584AC() / 32767.0f - 0.5f);
            spark.vel.z += 0.1f * speed * (fn_1_584AC() / 32767.0f - 0.5f);
            rejectl69BCC(&spark.vel, &normal);
            spark.unk_94.x = 0.5f * (spark.pos.x + carPos.x);
            spark.unk_94.y = 0.5f * (spark.pos.y + carPos.y);
            spark.unk_94.z = 0.5f * (spark.pos.z + carPos.z);
            spark.unk_A0.x = 1.5f * delta.x;
            spark.unk_A0.y = 1.5f * delta.y;
            spark.unk_A0.z = 1.5f * delta.z;
            spread = lbl_8006D0B4(mathutil_sum_of_sq_3(spark.unk_A0.x, spark.unk_A0.y, spark.unk_A0.z));
            spark.unk_A0.x += spread * (fn_1_584AC() / 32767.0f - 0.5f);
            spark.unk_A0.y += spread * (fn_1_584AC() / 32767.0f - 0.5f);
            spark.unk_A0.z += spread * (fn_1_584AC() / 32767.0f - 0.5f);
            {
                f32 shade = 0.8f + 0.2f * (fn_1_584AC() / 32767.0f);
                spark.color.x = (255.0f * (0.5f * (1.0f + shade))) / 255.0f;
                spark.color.y = (85.0f * shade) / 255.0f;
                spark.color.z = 0.0f;
            }
            spark.dir.x = normal.x + 0.4f * (fn_1_584AC() / 32767.0f - 0.5f);
            spark.dir.y = normal.y + 0.4f * (fn_1_584AC() / 32767.0f - 0.5f);
            spark.dir.z = normal.z + 0.4f * (fn_1_584AC() / 32767.0f - 0.5f);
            lbl_8006D668(&spark.dir);
            spark.unk_AC = 24;
            fn_1_58F50(&spark);
        }
    }

    if (power > 0.0f && speed > 0.0f) {
        f32 push;
        f32 width;
        memset(&glow, 0, 0xe8);
        glow.view_mask = 0xffff;
        glow.id = effect->id;
        fn_1_8636C(glow.id, glow.mtx);
        glow.color.x = 136.0f;
        glow.color.y = 136.0f;
        glow.color.z = 0.0f;
        k = 0.03f * (power * speed);
        glow.pos = effect->pos;
        glow.vel = delta;
        reject69BCC(&glow.vel, &normal);
        push = k < 0.0f ? 0.0f : k > 0.5f ? 0.5f : k;
        glow.vel.x = glow.vel.x + push * normal.x;
        glow.vel.y = glow.vel.y + push * normal.y;
        glow.vel.z = glow.vel.z + push * normal.z;
        width = k < 0.01f ? 0.01f : k > 0.4f ? 0.4f : k;
        lbl_8006DBAC(glow.mtx);
        lbl_8006E1F0(&up, 0.0f, 1.0f, 0.0f);
        up.x += 0.5 * normal.x;
        up.y += 0.5 * normal.y;
        up.z += 0.5 * normal.z;
        fn_1_6CF3C((struct fn_1_6CF3C_Arg0 *)&glow, (struct fn_1_6CF3C_Vec *)&up, width, 0.7f);
    }

    if (power > 0.5f && speed > 0.5f && (fn_1_864E8(effect->id) & 0x800000)) {
        f32 s = power / 4.0f;
        s = s < 0.5f ? 0.5f : s > 1.0f ? 1.0f : s;
        if (camera_get_entry_field_0xa4(((Player69BCC *)fn_1_86254(effect->id))->camera) != 0) {
            fn_1_6E140((Vec3 *)&effect->pos, (Vec3 *)&delta, s);
        }
    }

    if (fn_1_864E8(effect->id) & 0x800000) {
        fn_1_A2FC8(effect->id, power);
    }

    if (power > 0.3f && speed > 0.3f && (fn_1_864E8(effect->id) & 0x800000)) {
        memset(&trail, 0, 0xe8);
        trail.view_mask = 1;
        trail.id = effect->id;
        fn_1_8636C(trail.id, trail.mtx);
        trail.pos = effect->pos;
        trail.vel = delta;
    }
}

#define CARF(o) (*(f32 *)((u8 *)arg0 + (o)))
void fn_1_6A7A4(u32 arg0, void *arg1) {
    typedef struct {
        u32 flags;
        u8 pad_04[0x1C];
        Vec3 pos;
        u8 pad_2C[0x30];
    } Fn1_6A7A4Wheel;
    typedef struct {
        u8 pad_00[0x18];
        s16 id;
        u8 pad_1A[0x1E];
        u32 data;
        Vec3 pos;
        Vec3 vel;
        u8 pad_54[0x34];
        f32 drag;
        u8 pad_8C[0x2C];
        u8 mtx[0x30];
    } Fn1_6A7A4Car;
    Fn1_6A7A4Car *car = (Fn1_6A7A4Car *)arg0;
    CarBody *v0;
    s32 v1;
    Fn1_6A7A4Wheel *wheel;
    s32 v5;
    f32 v4;
    s32 v3;
    u32 v6;
    u32 loc_8[12];
    EffectObject effect;
    s32 t2;
    Vec3 *normal = (Vec3 *)arg1;
    f32 z, factor, clamp, speed;
    f32 dot;
    f32 tz, ty, tx;
    lbl_8006DD14(car->mtx, &loc_8);
    v0 = (CarBody *)car->data;
    fn_1_868C0((s8)car->id);
    t2 = fn_1_58C4();
    v1 = t2;
    switch (t2) {
    case 1:
        if ((s8)v0->unk_475 == -1) {
            if (lbl_801A66A0 % 3 != 0) return;
        } else {
            if (lbl_801A66A0 % 3 == 0) return;
        }
        break;
    case 2:
        if (lbl_801A66A0 & 1) return;
        break;
    case 3:
    case 4:
        v3 = 0;
        for (v5 = 0; (v6 = v5) <= fn_1_58C4(); v5++) {
            if (fn_1_864E8(v6) & 0x20) v3++;
        }
        switch (v3) {
        case 4:
            if (lbl_801A66A0 % 15 != 0) return;
            break;
        case 3:
            if (lbl_801A66A0 % 10 != 0) return;
            break;
        case 2:
            if (lbl_801A66A0 % 5 != 0) return;
            break;
        default:
            if (lbl_801A66A0 % 5 != 0) return;
            break;
        }
        break;
    default:
        if ((s8)v0->unk_475 == -1) {
            if (lbl_801A66A0 % 3 != 0) return;
        } else {
            if (lbl_801A66A0 % 3 == 0) return;
        }
        break;
    }
    wheel = (Fn1_6A7A4Wheel *)((u8 *)v0 + 0x244);
    memset(&effect, 0, 0xe8);
    effect.id = car->id;
    effect.type = 5;
    effect.view_mask = 0xffff;
    effect.drag = car->drag;
    v4 = 0.8f + (0.2f * (fn_1_584AC() / 32767.0f));
    z = 0.5f * (1.0f + v4);
    effect.color.x = (128.0f * v4) / 255.0f;
    effect.color.y = (224.0f * v4) / 255.0f;
    effect.color.z = (255.0f * z) / 255.0f;
    effect.dir.x = normal->x + (0.4f * (fn_1_584AC() / 32767.0f - 0.5f));
    effect.dir.y = normal->y + (0.4f * (fn_1_584AC() / 32767.0f - 0.5f));
    effect.dir.z = normal->z + (0.4f * (fn_1_584AC() / 32767.0f - 0.5f));
    lbl_8006D668(&effect.dir);
    effect.unk_AC = 0x12;
    if (!fn_1_66B8(&car->pos, 8.0f)) return;
    lbl_8006DC6C(&loc_8);
    mathutil_mtxA_set_translate(&car->pos);
    v3 = 4;
    do {
        if (!(wheel->flags & 2)) {
            effect.pos = wheel->pos;
            fn_8006E250(&effect.pos, &effect.pos);
            effect.pos.x *= 2.0;
            if ((s8)v0->unk_475 != -1 &&
                fn_1_6EC0(v0->unk_475) &&
                camera_get_entry_field_0xa4(v0->unk_475) == 0) {
                effect.pos.x *= 1.5f;
                effect.pos.z -= 1.0f;
            }
            lbl_8006E1B0(&effect.pos, &effect.pos);
            factor = 0.7f + (0.4f * (fn_1_584AC() / 32767.0f));
            effect.vel.x = car->vel.x * factor;
            effect.vel.y = car->vel.y * factor;
            effect.vel.z = car->vel.z * factor;
            dot = effect.vel.x * normal->x;
            dot = __fmadds(effect.vel.y, normal->y, dot);
            dot = __fmadds(effect.vel.z, normal->z, dot);
            dot = -dot;
            effect.vel.x += (dot * normal->x);
            effect.vel.y += (dot * normal->y);
            effect.vel.z += (dot * normal->z);
            if (fn_1_584AC() % 3 == 0) {
                factor = 0.4f + (0.3f * (fn_1_584AC() / 32767.0f));
                speed = v0->unk_17C / 500.0f - 0.2f;
                clamp = speed < 0.0f ? 0.0f : speed > 1.0f ? 1.0f : speed;
                factor *= clamp;
                effect.vel.x += (factor * normal->x);
                effect.vel.y += (factor * normal->y);
                effect.vel.z += (factor * normal->z);
            }
            effect.pos.x -= effect.vel.x;
            effect.pos.y -= effect.vel.y;
            effect.pos.z -= effect.vel.z;
            effect.unk_94.x = 0.5f * (effect.pos.x + car->pos.x);
            effect.unk_94.y = 0.3f + (0.5f * (effect.pos.y + car->pos.y));
            effect.unk_94.z = 0.5f * (effect.pos.z + car->pos.z);
            tx = 1.5f * car->vel.x;
            effect.unk_A0.x = tx;
            ty = 1.5f * car->vel.y;
            effect.unk_A0.y = ty;
            tz = 1.5f * car->vel.z;
            effect.unk_A0.z = tz;
            v4 = lbl_8006D0B4(mathutil_sum_of_sq_3(tx, ty, tz));
            effect.unk_A0.x += (v4 * (fn_1_584AC() / 32767.0f - 0.5f));
            effect.unk_A0.y += (v4 * (fn_1_584AC() / 32767.0f - 0.5f));
            effect.unk_A0.z += (v4 * (fn_1_584AC() / 32767.0f - 0.5f));
            fn_1_58F50(&effect);
        }
        wheel++;
    } while (--v3 > 0);
}
#undef CARF
#undef CARF
static inline f32 fn_1_6AF70_random(void) {
    return fn_1_584AC() / (32767.0f);
}

typedef struct fn_1_6AF70_Vec { f32 x, y, z; } fn_1_6AF70_Vec;
static inline void fn_1_6AF70_scale(fn_1_6AF70_Vec *dst, const fn_1_6AF70_Vec *src, f32 scale) {
    dst->x = scale * src->x;
    dst->y = scale * src->y;
    dst->z = scale * src->z;
}
static inline f32 fn_1_6AF70_dot(const fn_1_6AF70_Vec *a, const fn_1_6AF70_Vec *b) {
    register f32 r;
    register f32 x = a->x;
    register f32 y = a->y;
    register f32 z = a->z;
    register f32 bx = b->x;
    register f32 by = b->y;
    register f32 bz = b->z;
    MATHUTIL_DOT_3(r, x, y, z, bx, by, bz);
    return r;
}
static inline void fn_1_6AF70_add_scaled(fn_1_6AF70_Vec *dst, const fn_1_6AF70_Vec *src, f32 scale) {
    dst->x = dst->x + (src->x * scale);
    dst->y = dst->y + (src->y * scale);
    dst->z = dst->z + (src->z * scale);
}
static inline void fn_1_6AF70_sub_scaled(fn_1_6AF70_Vec *dst, const fn_1_6AF70_Vec *src, f32 scale) {
    dst->x = dst->x - (src->x * scale);
    dst->y = dst->y - (src->y * scale);
    dst->z = dst->z - (src->z * scale);
}
static inline void fn_1_6AF70_project_sub(fn_1_6AF70_Vec *dst, const fn_1_6AF70_Vec *src, f32 scale) {
    dst->x = dst->x - (f32)(scale * src->x);
    dst->y = dst->y - (f32)(scale * src->y);
    dst->z = dst->z - (f32)(scale * src->z);
}
static inline f32 fn_1_6AF70_distance(const fn_1_6AF70_Vec *a, const fn_1_6AF70_Vec *b) {
    f32 x = a->x;
    f32 y = a->y;
    f32 z = a->z;
    x -= b->x;
    y -= b->y;
    z -= b->z;
    return lbl_8006D0B4(mathutil_sum_of_sq_3(x, y, z));
}

/* keeps most of the side's movement and removes the part along its contact normal */
static void fn_1_6AF70_slide(fn_1_6AF70_Vec *dst, const fn_1_6AF70_Vec *move, const fn_1_6AF70_Vec *normal) {
    f32 dot;

    fn_1_6AF70_scale(dst, move, 0.93f);
    dot = fn_1_6AF70_dot(dst, normal);
    fn_1_6AF70_project_sub(dst, normal, dot);
}

/* distance of two points, at most 5 */
static f32 fn_1_6AF70_trail_length(const fn_1_6AF70_Vec *a, const fn_1_6AF70_Vec *b) {
    return fn_1_6AF70_distance(a, b) < 0.0f ? 0.0f : fn_1_6AF70_distance(a, b) > 5.0f ? 5.0f : fn_1_6AF70_distance(a, b);
}

/* number of particles along a trail */
static void fn_1_6AF70_trail_count(f32 length, s32 *count) {
    if (length > 4.0f) {
        *count = 3;
    } else if (length > 2.0f) {
        *count = 2;
    } else {
        *count = 1;
    }
}

/* particle life time in frames */
static s32 fn_1_6AF70_life(f32 power) {
    return 60.0f * (0.05f + 0.08f * (power * (fn_1_584AC() / 32767.0f)));
}

void fn_1_6AF70(u32 arg0, void * arg1) {
    s32 v7;
    u32 v0;
    u32 v1;
    s32 v75;
    s32 v11;
    s32 v10;
    f32 v8;
    f32 v6;
    f32 v9;
    f32 v64;
    f32 v65;
    f32 v4;
    u32 v5;
    /* side delta and direction */
    register f32 dz;
    register f32 dy;
    register f32 dx;
    register f32 nx;
    register f32 nz;
    register f32 ny;
    register f32 v32;
    s16 v33;
    u32 v34;
    u32 v43;
    f32 v44;
    f32 v45;
    f64 v46;
    u32 v47;
    f32 v48;
    f32 v49;
    f64 v50;
    f32 v51;
    f32 v53;
    f32 v54;
    f32 v55;
    u32 v56;
    f32 v57;
    f32 v71;
    f32 v73;
    f32 v74;
    f32 total;
    f32 loc_5C[58];
    u32 loc_2C[12];
    Vec3 delta;
    f32 damping = 0.800000012f;
#define loc_20 delta.x
#define loc_24 delta.y
#define loc_28 delta.z
    struct { u32 x, y, z; } end, start;
#define loc_14 end.x
#define loc_18 end.y
#define loc_1C end.z
#define loc_8 start.x
#define loc_C start.y
#define loc_10 start.z
    /* frame */
    u16 t3;
    u16 t4;
    u16 t5;
    u16 t10;
    u16 t11;
    u16 t12;
    u16 t13;
    u16 t14;
    u16 t15;
    /* 3 instruction(s) not lifted: see the ??? markers */
    total = (0.0f);
    lbl_8006DD14( (void *)((arg0 + 184)), &loc_2C);
    v0 = *(u32 *)(arg0 + 56);
    *(u16 *)((u8 *)&loc_5C + 26) = 0;
    v1 = (v0 + 580);
    if (fn_1_58C4() >= 2 || (s8)*(u8 *)(v0 + 1141) == -1) {
        if ((*((struct fn_1_6AF70_lbl_801A66A0 *)&lbl_801A66A0)).unk_0 % 5 != 0) goto done; /* Keep the verified branch to done. */
    }
    v75 = 4;
outer_loop:
    v5 = *(u32 *)(v1);
    v7 = 0;
    if ((v5 & 0x2) == 0 && (v5 & 0x4) != 0) {
    /* side delta first, then its components as the dot operands (the stores forward to the registers) */
    delta.x = *(f32 *)(v1 + 32) - *(f32 *)(v1 + 20);
    delta.y = *(f32 *)(v1 + 36) - *(f32 *)(v1 + 24);
    delta.z = *(f32 *)(v1 + 40) - *(f32 *)(v1 + 28);
    dx = delta.x;
    dy = delta.y;
    dz = delta.z;
    nx = *(f32 *)arg1;
    ny = *(f32 *)((u8 *)arg1 + 4);
    nz = *(f32 *)((u8 *)arg1 + 8);
    MATHUTIL_DOT_3(v32, dx, dy, dz, nx, ny, nz);
    v6 = v32;
    if (v32 > (0.0f)) {
        if (v75 == 3 || v75 == 1) goto next_side; /* Keep the verified branch to next_side. */
    } else {
        if (v75 == 4 || v75 == 2) goto next_side; /* Keep the verified branch to next_side. */
        v7 = 1;
        v6 *= (-1.0f);
    }
    v4 = (1.0f);
    v6 = v6 - v4;
    if (v6 < (0.0f)) goto next_side; /* Keep the verified branch to next_side. */
    {
    {
    {
    if (v6 > v4) {
    v6 = v4;
    }
    total = total + v6;
    if (*(u16 *)((u8 *)&loc_5C + 26) == 0) {
        memset( &loc_5C, 0, 232);
        v33 = *(s16 *)(arg0 + 24);
        *(u16 *)((u8 *)&loc_5C + 24) = v33;
        *(u16 *)((u8 *)&loc_5C + 12) = 2;
        *(u16 *)((u8 *)&loc_5C + 26) = 3;
        *(u32 *)((u8 *)&loc_5C + 52) = (u32)lbl_1_bss_38458->entries[EFFECT_MODEL_29].model;
    }
    fn_1_6AF70_slide((fn_1_6AF70_Vec *)&loc_5C[18], (const fn_1_6AF70_Vec *)&delta, (const fn_1_6AF70_Vec *)(v1 + 56));
    t3 = fn_1_584AC();
    v43 = t3;
    v44 = v43;
    v45 = v44 / (32767.0f);
    v46 = v45 - (0.5);
    v46 = (f64)damping * v46;
    loc_5C[18] = (loc_5C[18] + v46);
    t4 = fn_1_584AC();
    v47 = t4;
    v48 = v47;
    v49 = v48 / (32767.0f);
    v50 = v49 - (0.5);
    v50 = (f64)damping * v50;
    loc_5C[19] = (loc_5C[19] + v50);
    t5 = fn_1_584AC();
    v51 = t5;
    v57 = v51 / (32767.0f);
    v50 = v57;
    v50 = (f64)damping * (v50 - (0.5));
    loc_5C[20] = (loc_5C[20] + v50);
    v4 = v6 < (0.300000012f) ? (0.300000012f) : v6 > (1.0f) ? (1.0f) : v6;
    v53 = damping * v4;
    fn_1_6AF70_add_scaled((fn_1_6AF70_Vec *)&loc_5C[18], (const fn_1_6AF70_Vec *)(v1 + 56), v53);
    if (v7 != 0) {
        v4 = v6 < (0.300000012f) ? (0.300000012f) : v6 > (1.0f) ? (1.0f) : v6;
        v54 = -v4;
        fn_1_6AF70_add_scaled((fn_1_6AF70_Vec *)&loc_5C[18], (const fn_1_6AF70_Vec *)arg1, v54);
    } else {
        v55 = v6 < (0.300000012f) ? (0.300000012f) : v6 > (1.0f) ? (1.0f) : v6;
        fn_1_6AF70_add_scaled((fn_1_6AF70_Vec *)&loc_5C[18], (const fn_1_6AF70_Vec *)arg1, v55);
    }
    if (v75 == 3 || v75 == 4) {
    *(u32 *)((u8 *)&loc_5C + 8) = (*(u32 *)((u8 *)&loc_5C + 8) | 16384);
    }
    loc_14 = *(u32 *)(v1 + 32);
    loc_8 = *(u32 *)(v1 + 20);
    loc_18 = *(u32 *)(v1 + 36);
    v56 = *(u32 *)(v1 + 40);
    loc_C = *(u32 *)(v1 + 24);
    loc_1C = v56;
    loc_10 = *(u32 *)(v1 + 28);
    v8 = fn_1_6AF70_trail_length((const fn_1_6AF70_Vec *)&loc_14, (const fn_1_6AF70_Vec *)&loc_8);
    v9 = v8;
    fn_1_6AF70_trail_count(v8, &v10);
    v11 = 0;
    goto inner_test; /* Bottom-tested particle-count loop. */
inner_loop:
    v64 = v9 / v8;
    v65 = ((1.0f)) - v64;
    *(u32 *)((u8 *)&loc_5C + 16) = fn_1_6AF70_life(v6);
    loc_5C[15] = (*(f32 *)&loc_14 * v64) + (*(f32 *)&loc_8 * v65);
    loc_5C[16] = (*(f32 *)&loc_18 * v64) + (*(f32 *)&loc_C * v65);
    *(u32 *)((u8 *)&loc_5C + 60) = loc_14;
    *(u32 *)((u8 *)&loc_5C + 64) = loc_18;
    loc_5C[17] = (*(f32 *)&loc_1C * v64) + (*(f32 *)&loc_10 * v65);
    *(u32 *)((u8 *)&loc_5C + 68) = loc_1C;
    t10 = fn_1_584AC();
    v4 = t10;
    v4 = v4 / ((32767.0f));
    v4 = v4 - ((0.5f));
    v4 = ((0.800000012f)) * v4;
    loc_5C[15] = loc_5C[15] + v4;
    t11 = fn_1_584AC();
    v4 = t11;
    v4 = v4 / ((32767.0f));
    v4 = v4 - ((0.5f));
    v4 = ((0.800000012f)) * v4;
    loc_5C[16] = loc_5C[16] + v4;
    t12 = fn_1_584AC();
    v71 = t12;
    v73 = v71 / ((32767.0f));
    loc_5C[17] = loc_5C[17] + (((0.800000012f)) * (v73 - ((0.5f))));
    fn_1_6AF70_sub_scaled((fn_1_6AF70_Vec *)&loc_5C[15], (const fn_1_6AF70_Vec *)&loc_5C[18], (1.0f));
    t13 = fn_1_584AC();
    {
        f32 product = ((((0.5f)) + (((0.300000012f)) * (t13 / ((32767.0f))))));
        product *= ((0.5f));
        loc_5C[11] = product;
    }
    t14 = fn_1_584AC();
    v4 = v6 * (t14 / ((32767.0f)));
    v4 = ((0.200000003f)) * v4;
    {
        f32 product = ((((0.400000006f)) + v4));
        product *= ((0.5f));
        loc_5C[10] = product;
    }
    t15 = fn_1_584AC();
    v74 = ((0.5f)) + (((0.300000012f)) * (t15 / ((32767.0f))));
    v4 = ((0.5f)) * v74;
    loc_5C[8] = v4;
    loc_5C[7] = ((0.800000012f)) * v74;
    loc_5C[9] = v4;
    fn_1_58F50(&loc_5C);
    v11++;
    v9 = v9 - ((2.0f));
inner_test:
    if (v11 < v10) goto inner_loop; /* Particle-count loop back edge. */
    }
    }
    }
    }
next_side:
    v75--;
    v1 += 92;
    if (v75 > 0) goto outer_loop; /* Iterate four car sides. */
    v4 = (0.5f);
    lbl_1_bss_6F3A4.unk_0[*(s16 *)(v0 + 4)] = v4 * total;
done:
    return;
}
#undef loc_20
#undef loc_24
#undef loc_28
#undef loc_14
#undef loc_18
#undef loc_1C
#undef loc_8
#undef loc_C
#undef loc_10
#undef SIDE_DISTANCE
/* a power of at most 0.9 */
static void fn_1_6B8A4_limit(f32 *power) {
    if (*power > 0.9f) {
        *power = 0.9f;
    }
}

/* particle size */
static f64 fn_1_6B8A4_size(f32 power) {
    return 0.3f + 0.2 * (power * (fn_1_584AC() / 32767.0f));
}

void fn_1_6B8A4(arg0, arg1, arg2)
u32 arg0;
void * arg1;
f32 arg2;
{
    u32 v0;
    s32 v1;
    u32 v2;
    s32 v3;
    register f32 v4;
    f32 v5;
    f32 v6;
    u32 v8;
    f32 v9;
    register f32 v39;
    register f32 v38;
    register f32 v37;
    register f32 v12;
    register f32 v11;
    register f32 v10;
    register f32 v40;
    register f32 v21;
    register f32 v23;
    register f32 v22;
    register f32 v24;
    s16 v26;
    f32 v27;
    register f32 v28;
    register f32 v29;
    f32 v31;
    f32 v32;
    f32 v33;
    f32 v34;
    register f32 v30;
    f32 v35;
    f32 v41;
    f32 v42;
    f32 v43;
    register f32 v46;
    register f32 v45;
    register f32 v44;
    f32 v47;
    f32 v48;
    f32 v49;
    f32 v50;
    f32 v51;
    f32 v56;
    u32 v59;
    EffectObject loc_50;
    u32 loc_20[12];
    u32 loc_1C;
    u32 loc_18;
    u32 loc_14;
    u32 loc_10;
    u32 loc_C;
    u32 loc_8;
    u8 * t3;
    f32 t4;
    u32 t5;
    u32 t6;
    u32 t7;
    u32 t9;
    u32 t10;
    u32 t12;
    u32 t13;
    u32 t14;
    u32 t15;
    s16 t16;
    lbl_8006DD14( (void *)((arg0 + 184)), &loc_20);
    v0 = *(u32 *)(arg0 + 56);
    loc_50.view_mask = 0;
    v2 = (v0 + 580);
    if (*(s8 *)(v0 + 0x475) == -1 && (lbl_801A66A0 % 5) != 0) {
    return;
    }
    if (fn_1_58C4() < 2) {
    {
    v3 = 4;
    do {
    if ((*(u32 *)(v2) & 0x2) == 0) {
    v21 = *(f32 *)(arg0 + 72);
    v22 = *(f32 *)(arg0 + 76);
    v23 = *(f32 *)(arg0 + 80);
    MATHUTIL_DOT_3(v24, v21, v22, v23, v21, v22, v23);
    v5 = v24;
    fn_1_6B8A4_limit(&v5);
    {
    if (loc_50.view_mask == 0) {
    t3 = (memset( (void *)(&loc_50), 0, 232));
    v1 = (s32)(t3);
    v26 = *(s16 *)(arg0 + 24);
    loc_50.id = v26;
    loc_50.type = 24;
    loc_50.view_mask = 1;
    loc_50.model = lbl_1_bss_38458->entries[EFFECT_MODEL_20].model;
    }
    v4 = 0.8f;
    loc_50.vel.x = (*(f32 *)((u8 *)arg0 + 72) * v4);
    loc_50.vel.y = (*(f32 *)((u8 *)arg0 + 76) * v4);
    loc_50.vel.z = (*(f32 *)((u8 *)arg0 + 80) * v4);
    v27 = 0.3f;
    if (v3 == 3 || v3 == 1) {
    v27 *= -1.0f;
    }
    v4 = loc_50.vel.x;
    v28 = (v4 + (*(f32 *)(arg1) * v27));
    loc_50.vel.x = v28;
    v29 = (loc_50.vel.y + (*(f32 *)((u8 *)arg1 + 4) * v27));
    loc_50.vel.y = v29;
    v30 = (loc_50.vel.z + (*(f32 *)((u8 *)arg1 + 8) * v27));
    MATHUTIL_DOT_3(v4, v28, v29, v30, v28, v29, v30);
    loc_50.vel.z = v30;
    t4 = lbl_8006D0B4(v4);
    v4 = t4;
    v6 = (0.01f * v4);
    t5 = fn_1_584AC();
    v1 = t5;
    v1 = (v1 & 0xFFFF);
    v4 = 0.5f;
    v31 = (u32)v1;
    v32 = (v31 / 32767.0f);
    v4 = (v32 - v4);
    v4 = (v6 * v4);
    loc_50.vel.x = (loc_50.vel.x + v4);
    t6 = fn_1_584AC();
    v1 = t6;
    v1 = (v1 & 0xFFFF);
    v4 = 0.5f;
    v33 = (u32)v1;
    v34 = (v33 / 32767.0f);
    v4 = (v34 - v4);
    v4 = (v6 * v4);
    loc_50.vel.y = (loc_50.vel.y + v4);
    t7 = fn_1_584AC();
    v1 = t7;
    v1 = (v1 & 0xFFFF);
    v10 = loc_50.vel.x;
    v11 = loc_50.vel.y;
    v35 = 0.8f;
    /* own variable: sharing v4 (also the lbl_8006D0B4 argument) pins this chain to the argument register, retail keeps it elsewhere */
    v31 = 0.5f;
    v31 = (((u32)v1 / 32767.0f) - v31);
    v31 = (v6 * v31);
    v12 = (loc_50.vel.z + v31);
    loc_50.vel.z = v12;
    v37 = *(f32 *)(v2 + 56);
    v38 = *(f32 *)(v2 + 60);
    v39 = *(f32 *)(v2 + 64);
    v31 = (v37 * v35);
    v32 = (v38 * v35);
    v33 = (v39 * v35);
    MATHUTIL_DOT_3(v40, v10, v11, v12, v37, v38, v39);
    v41 = (v10 - (v40 * v37));
    v42 = (v11 - (v40 * v38));
    v43 = (v12 - (v40 * v39));
    loc_50.vel.x = v41;
    loc_50.vel.y = v42;
    loc_50.vel.z = v43;
    loc_50.vel.x = (v41 + v31);
    loc_50.vel.y = (v42 + v32);
    loc_50.vel.z = (v43 + v33);
    v1 = *(u32 *)(v2 + 32);
    loc_14 = v1;
    v1 = *(u32 *)(v2 + 36);
    loc_8 = *(u32 *)(v2 + 20);
    loc_18 = v1;
    v1 = *(u32 *)(v2 + 40);
    loc_C = *(u32 *)(v2 + 24);
    loc_1C = v1;
    v44 = *(f32 *)&loc_14;
    v44 -= *(f32 *)&loc_8;
    loc_10 = *(u32 *)(v2 + 28);
    v45 = *(f32 *)&loc_18;
    v45 -= *(f32 *)&loc_C;
    v46 = *(f32 *)&loc_1C;
    v46 -= *(f32 *)&loc_10;
    MATHUTIL_DOT_3(v4, v44, v45, v46, v44, v45, v46);
    v6 = lbl_8006D0B4(v4);
    v8 = 0x43300000;
    v9 = v6;
    while (v9 > 0.0f) {
    v48 = (v9 / v6);
    v47 = 1.0f;
    v49 = (v47 - v48);
    t9 = fn_1_584AC();
    v1 = t9;
    v50 = (u32)(v1 & 0xFFFF);
    v51 = v50 / 32767.0f;
    v50 = v5 * v51;
    v50 = 0.05f * v50;
    v50 = 0.1f + v50;
    v50 = 60.0f * v50;
    loc_50.timer = (s32)v50;
    loc_50.pos.x = ((f32)((*(f32 *)&loc_14) * v48) + (f32)((*(f32 *)&loc_8) * v49));
    loc_50.pos.y = ((f32)((*(f32 *)&loc_18) * v48) + (f32)((*(f32 *)&loc_C) * v49));
    loc_50.pos.z = ((f32)((*(f32 *)&loc_1C) * v48) + (f32)((*(f32 *)&loc_10) * v49));
    t10 = fn_1_584AC();
    v1 = t10;
    v47 = ((u32)(v1 & 0xFFFF));
    v47 = ((v47 / 32767.0f));
    v47 = ((0.1f * v47));
    v47 = ((0.3f + v47));
    loc_50.scale_target = v47;
    v56 = fn_1_6B8A4_size(v5);
    loc_50.scale = v56;
    loc_50.pos.x += (v56 * *(f32 *)((u8 *)v2 + 56));
    loc_50.pos.y += (v56 * *(f32 *)((u8 *)v2 + 60));
    loc_50.pos.z += (v56 * *(f32 *)((u8 *)v2 + 64));
    loc_50.pos.x -= (0.8f * loc_50.vel.x);
    loc_50.pos.y -= (0.8f * loc_50.vel.y);
    loc_50.pos.z -= (0.8f * loc_50.vel.z);
    t12 = fn_1_584AC();
    v1 = t12;
    v4 = (u32)(v1 & 0xFFFF);
    v4 = (v4 / 32767.0f);
    v4 = (v4 - 0.5f);
    v4 = (0.1f * v4);
    loc_50.pos.x += v4;
    t13 = fn_1_584AC();
    v1 = t13;
    v4 = (u32)(v1 & 0xFFFF);
    v4 = (v4 / 32767.0f);
    v4 = (v4 - 0.5f);
    v4 = (0.1f * v4);
    loc_50.pos.y += v4;
    t14 = fn_1_584AC();
    v1 = t14;
    v4 = (u32)(v1 & 0xFFFF);
    v4 = (v4 / 32767.0f);
    v4 = (v4 - 0.5f);
    v4 = (0.1f * v4);
    loc_50.pos.z += v4;
    t15 = fn_1_584AC();
    v1 = t15;
    v59 = (v1 & 0xFFFF);
    v47 = v59;
    v47 = ((v47 / 32767.0f));
    v47 = ((0.5f * v47));
    v47 = ((0.5f + v47));
    v47 = ((0.5f * v47));
    loc_50.color.x = v47;
    loc_50.color.y = v47;
    loc_50.color.z = v47;
    t16 = fn_1_58F50(&loc_50);
    v1 = t16;
    v47 = 2.0f;
    v9 = (v9 - v47);
    v47 = 0.0f;
    }
    }
    }
    v3--;
    v2 += 92;
    } while (v3 > 0);
    }
    }
    return;
}
 

#define FIELD(type, ptr, offset) (*(type *)((u8 *)(ptr) + (offset)))
#define RAND() ((f32)(u16)fn_1_584AC() / 32767.0f)

static inline f32 fn_1_6BFB8_mag(Vec3 *v) {
    f32 s, y, z;
    s = v->x * v->x;
    y = v->y;
    s = __fmadds(y, y, s);
    z = v->z;
    s = __fmadds(z, z, s);
    return lbl_8006D0B4(s);
}



void fn_1_6BFB8(u32 arg0) {
    u32 v0;
    u32 v9;
    u32 v2;
    f32 v4;
    f32 v5;
    f32 v40;
    f32 v3;
    f32 v41;
    f32 v42;
    EffectObject loc_20;
    Vec3 *loc_68;
    Vec3 loc_14;

    v0 = FIELD(u32,arg0,0x38);
    v9 = fn_1_864E8(FIELD(s16,arg0,0x18));
    fn_1_868C0(FIELD(s16,arg0,0x18));
    if (!fn_1_66B8((void *)(arg0 + 0x3c), 4.0f)) return;
    if (fn_1_6EC0((u8)fn_1_5910())) {
        v4 = effect_nearest_player_distance(&FIELD(Vec3, v0, 0x7c));
        if (v4 > 100.0f) return;
    }
    memset(&loc_20, 0, 0xe8);
    loc_20.id = FIELD(s16,arg0,0x18);
    loc_20.type = 12;
    loc_20.view_mask = 0xffff;
    loc_20.model = lbl_1_bss_38458->entries[EFFECT_MODEL_26].model;
    v4 = 0.1f * fn_1_6BFB8_mag(&loc_20.vel);
    loc_68 = &loc_20.vel;
    loc_20.vel.x = FIELD(f32,arg0,0x48) + (v4 * (RAND() - 0.5f));
    loc_20.vel.y = FIELD(f32,arg0,0x4c) + (v4 * (RAND() - 0.5f));
    loc_20.vel.z = FIELD(f32,arg0,0x50) + (v4 * (RAND() - 0.5f));
    lbl_8006DC6C((void *)(arg0 + 0xb8));
    fn_8006E2B0(loc_68, &loc_14);
    loc_14.x *= -0.3;
    loc_14.y *= -0.3;
    loc_14.z *= -1.0;
    loc_20.vel = loc_14;
    v5 = fn_1_8652C(FIELD(s16,arg0,0x18));
    v40 = 0.3f + (0.2f * RAND());
    switch (FIELD(s16,v0,6)) {
    case 2: case 10: case 23: case 28: case 35: case 36: case 38:
        v3 = 0.9f; v41 = 0.8f; v42 = 0.5f; break;
    case 0: case 4: case 7: case 19: case 20: case 24: case 37: case 40:
        v3 = 0.9f; v41 = 0.6f; v42 = 0.5f; break;
    case 5: case 14: case 16: case 17: case 26: case 39:
        v3 = 0.5f; v41 = 0.9f; v42 = v3; break;
    case 3: case 6: case 11: case 12: case 13: case 18: case 27: case 31: case 32:
        v3 = 0.4f; v42 = 0.9f; v41 = v3; break;
    case 8: case 21: case 22: case 25: case 29: case 30: case 33:
        v3 = 0.5f; v41 = 0.4f; v42 = v3; break;
    default:
        v3 = 0.9f; v41 = v3; v42 = v3; break;
    }
    loc_20.color.x = v3 * v40;
    loc_20.color.y = v41 * v40;
    loc_20.color.z = v42 * v40;
    if ((v9 & 0x40) && loc_20.vel.z > 0.0 && PPC_FABS(loc_20.vel.y) < 0.8) {
        FIELD(s16,arg0,0xac) = 15;
        loc_20.unk_B2 = 0;
        if ((s8)FIELD(u8,v0,0x475) != -1 && fn_1_6EC0(FIELD(u8,v0,0x475)) && !camera_get_entry_field_0xa4(FIELD(u8,v0,0x475))) return;
        loc_20.timer = 20.0f + (10.0f * RAND());
        loc_20.unk_94.x = 0.0f;
        loc_20.unk_94.y = 0.2f;
        loc_20.unk_94.z = -loc_20.vel.z;
        loc_20.scale_target = 5.0f + RAND();
        loc_20.scale = 30.0 + (f64)(3.0 * RAND());
        loc_20.drag = 0.001f * RAND();
        loc_20.drag_target = 0.001f + (0.002f * RAND());
        loc_20.unk_B4 = 1.0f;
        fn_1_59078(&loc_20);
    }
    if (FIELD(s16,arg0,0xac) > 0) {
        FIELD(s16,arg0,0xac)--;
        v2 = 0;
    } else {
        v2 = 1;
    }
    loc_20.unk_B2 = 1;
    while ((u8)v2) {
        loc_20.timer = 10.0f + (10.0f * RAND());
        loc_20.model = lbl_1_bss_38458->entries[EFFECT_MODEL_14].model;
        loc_20.unk_94.x = 1.9f * (RAND() - 0.5f);
        loc_20.unk_94.y = 0.8f + (0.4f * RAND());
        loc_20.unk_94.z = 0.3f * (RAND() - 0.5f);
        if ((s8)FIELD(u8,v0,0x475) != -1 && fn_1_6EC0(FIELD(u8,v0,0x475)) && !camera_get_entry_field_0xa4(FIELD(u8,v0,0x475))) {
            if (loc_20.unk_94.x > 0.0f) {
                loc_20.unk_94.x += 1.0f;
            } else {
                loc_20.unk_94.x -= 1.0f;
            }
            loc_20.unk_94.y += 0.5f;
            loc_20.unk_94.z -= 5.0f;
        }
        loc_20.scale_target = 0.001f + ((v5 / 10000.0f) * RAND());
        loc_20.scale = 0.01f + ((v5 / 3000.0f) * RAND());
        loc_20.drag = 0.05f * RAND();
        loc_20.drag_target = 0.05f + (0.05f * RAND());
        loc_20.unk_B4 = 0.5f;
        fn_1_58F50(&loc_20);
        v2--;
    }
}
#undef FIELD
#undef RAND

/* LOST CODE (docs/LOST_CODE.md): the function that used these numbers is gone. Nothing shows what it did.
 * STRIPPED-FUNCTION STAND-IN, not original code. Stub for a function retail stripped: it creates the unread literals of .rodata 0x2EBC..0x2EE4 in retail order (strip_allow.txt). */
static void effect_car_stripped_0(f32 *f, f64 *d) {
    f[0] = 182.04445f;
    f[1] = 0.5647059f;
    f[2] = 0.6901961f;
    d[0] = 182.04444885253906;
    d[1] = 5.0;
    d[2] = 0.61;
    f[3] = 16384.0f;
}
#define RANDF() ((f32)fn_1_584AC() / 32767.0f)
#define CLAMP(v, lo, hi) ((v) < (lo) ? (lo) : (v) > (hi) ? (hi) : (v))

static inline f64 fn_1_6C87C_jitter(f32 scale) {
    return scale * (RANDF() - 0.5);
}

// Spawn speed-dependent trail particles behind a car.
void fn_1_6C87C(Fn1_6C87CCar *car, Vec3 *dir, f32 arg2) {
    f32 speed;
    f32 z, y, x;
    EffectObject work;
    Vec3 pos;
    f32 spread;
    f32 t;
    f32 push;
    f32 bright;
    u8 n;

    speed = fn_1_8652C(car->unk_18);
    if (fn_1_584AC() % 3 != 0) {
        return;
    }
    if ((fn_1_58C4() >= 2 || car->unk_18 != camera_get_mode()) && (lbl_801A66A0 & 1)) {
        return;
    }
    if (speed < 100.0f) {
        if (fn_1_584AC() % 3 != 0) {
            return;
        }
    } else if (fn_1_584AC() % 4 == 0) {
        return;
    }

    memset(&work, 0, sizeof(work));
    work.id = car->unk_18;
    work.type = 13;
    work.view_mask = 0xffff;
    work.model = lbl_1_bss_38458->entries[EFFECT_MODEL_45].model;
    {
        Vec3 dir = {0.0f, 0.1f, 1.5f};

        pos = dir;
    }
    lbl_8006DC6C(car->unk_b8);
    x = car->unk_3c.x;
    y = car->unk_3c.y;
    z = car->unk_3c.z;
    mtx_set_translate((void *)LC_BASE, x, y, z);
    lbl_8006E1B0(&pos, &pos);

    if (speed < 500.0f) {
        n = 1;
    }
    if (500.0f <= speed && speed < 800.0f) {
        n = 2;
    }
    if (800.0f <= speed && speed < 1000.0f) {
        n = 3;
    }
    if (1000.0f <= speed) {
        n = 5;
    }

    while (n != 0) {
        work.pos = pos;
        work.vel = car->unk_48;
        work.timer = 60.0f * (0.2f + (f32)(2.0f * RANDF()));
        work.timer *= CLAMP(1.0 - speed / 1250.0f, 0.4, 1.0);
        spread = -(arg2 / 300.0f) + CLAMP(speed / 1250.0f, 0.2f, 0.8);
        work.vel.x += fn_1_6C87C_jitter(spread);
        work.vel.z += fn_1_6C87C_jitter(spread);
        push = speed / 2500.0f;
        work.vel.x += (f32)(dir->x * push);
        work.vel.y += (f32)(dir->y * push);
        work.vel.z += (f32)(dir->z * push);
        work.pos.x -= work.vel.x;
        work.pos.y -= work.vel.y;
        work.pos.z -= work.vel.z;
        work.scale = 0.1 + CLAMP(speed / 5000.0f, 0.0, 0.2);
        work.scale_target = (12.0 + (f64)(-0.16 * arg2)) + (f64)(RANDF() * CLAMP(0.05 * speed, 5.0, 50.0));
        t = 0.8f + (f32)(0.2f * RANDF());
        bright = 119.0 - (f64)(2.5 * arg2);
        work.color.x = (bright * (0.5f * (1.0f + t))) / 255.0f;
        work.color.y = (bright * t) / 255.0f;
        work.color.z = (bright * t) / 255.0f;
        work.drag = 0.0003 * RANDF();
        work.drag_target = 0.02 + speed / 1000.0f;
        work.unk_AC = 0x222;
        fn_1_58F50(&work);
        n--;
    }
}
#undef RANDF
#undef CLAMP

void fn_1_6CF3C(struct fn_1_6CF3C_Arg0 *arg0, struct fn_1_6CF3C_Vec *arg1, f32 arg2, f32 arg3) {
    s16 v0;
    u32 v1;
    f64 v7;
    f32 v6;
    f64 v5;
    u8 v15;
    f32 v21;
    f64 v22;
    f64 v23;
    f64 v24;
    s16 v25;
    f32 v27;
    EffectObject loc_8;
    f32 t0;
    f32 t2;
    f32 v16;

    t0 = fn_1_8652C(arg0->unk_18);
    memset(&loc_8, 0, 232);
    v0 = arg0->unk_18;
    loc_8.id = v0;
    v1 = (0x10000 - 1);
    loc_8.type = 15;
    v7 = 0.3 + (1.2f * arg2);
    v5 = 0.6 * arg2;
    v6 = 5.0f;
    loc_8.view_mask = v1;
    v15 = 2;
    while (v15) {
        v16 = arg0->unk_48.y;
        t2 = arg0->unk_48.x * arg0->unk_48.x;
        t2 = __fmadds(v16, v16, t2);
        t2 = lbl_8006D0B4(__fmadds(arg0->unk_48.z, arg0->unk_48.z, t2));
        if (t2 > v6) {
            lbl_8006D5F0(v6, &arg0->unk_48, &arg0->unk_48);
        }
        *(struct fn_1_6CF3C_Vec *)(&loc_8.pos) = arg0->unk_3C;
        *(struct fn_1_6CF3C_Vec *)(&loc_8.vel) = arg0->unk_48;
        lbl_8006DD14(arg0->unk_B8, &loc_8.mtx);
        *(struct fn_1_6CF3C_Vec *)(&loc_8.unk_94) = arg0->unk_3C;
        v21 = (arg2 < 0.3f ? 0.3f : (arg2 > 0.6f ? 0.6f : arg2));
        t2 = (60.0f * (0.5f + (f32)(0.5f * (fn_1_584AC() / 32767.0f))));
        t2 *= v21;
        loc_8.timer = (s32)t2;
        v22 = arg3 * ((fn_1_584AC() / 32767.0f) - 0.5);
        loc_8.vel.x = (f32)((f64)loc_8.vel.x + v22);
        v23 = arg3 * ((fn_1_584AC() / 32767.0f) - 0.5);
        loc_8.vel.y = (f32)((f64)loc_8.vel.y + v23);
        v24 = arg3 * ((fn_1_584AC() / 32767.0f) - 0.5);
        loc_8.vel.z = (f32)((f64)loc_8.vel.z + v24);
        t2 = (v7 < 0.2 ? 0.2 : (v7 > 1.3 ? 1.3 : v7));
        lbl_8006D5F0(t2, arg1, arg1);
        loc_8.vel.x += arg1->x;
        loc_8.vel.y += arg1->y;
        loc_8.vel.z += arg1->z;
        loc_8.pos.x -= arg0->unk_48.x;
        loc_8.pos.y -= arg0->unk_48.y;
        loc_8.pos.z -= arg0->unk_48.z;
        loc_8.unk_A0.x = (f32)(v5 < 0.2 ? 0.2 : (v5 > 0.4 ? 0.4 : v5));
        v25 = (s16)(44.0f * arg2) < 6 ? 6 : ((s16)(44.0f * arg2) > 18 ? 18 : (s16)(44.0f * arg2));
        loc_8.unk_AC = v25;
        v27 = 0.8f + (f32)(0.2f * (fn_1_584AC() / 32767.0f));
        loc_8.color.x = (f32)(arg0->unk_1C * (f32)(0.5f * (f32)(1.0f + v27))) / 255.0f;
        loc_8.color.y = (f32)(arg0->unk_20 * v27) / 255.0f;
        loc_8.color.z = (f32)(arg0->unk_24 * v27) / 255.0f;
        v27 = fn_1_584AC() / 32767.0f;
        loc_8.drag = 0.0005f * v27;
        loc_8.drag_target = (f32)(0.003 + (f32)(t0 / 20000.0f));
        fn_1_58F50(&loc_8);
        v15--;
    }
}
/* LOST CODE (docs/LOST_CODE.md): the function that used these numbers is gone. Nothing shows what it did.
 * STRIPPED-FUNCTION STAND-IN, not original code. Stub for a function retail stripped: it creates the unread literals of .rodata 0x2FA4..0x2FBC in retail order (strip_allow.txt). */
static void effect_car_stripped_1(f32 *f, f64 *d) {
    f32 v[4] = {0.0f, 1.0f, 0.5f, 34.0f};

    f[0] = v[0] + v[1] + v[2] + v[3];
    d[0] = 10.0;
}
void fn_1_6D488(struct fn_1_6D488_Arg0 *arg0) {
    u16 count;
    EffectObject loc_20;
    struct Sig_fn_1_867CC_fn_1_867CC_Arg1 loc_14;

    fn_1_867CC(arg0->unk_18, (struct Sig_fn_1_867CC_fn_1_867CC_Arg1 *)(&loc_14));
    memset( &loc_20, 0, 232);
    loc_20.id = arg0->unk_18;
    loc_20.type = 17;
    loc_20.view_mask = 65535;
    loc_20.flags |= 0x40000;
    if (fn_1_58C4() >= 2 || arg0->unk_18 != camera_get_mode()) count = 1;
    else count = 3;
    while (count) {
        loc_20.rot.x = fn_1_584AC();
        loc_20.rot.y = fn_1_584AC();
        loc_20.rot_vel.x = (s32)(768.0f + (f32)(768.0f * ((f32)(u16)fn_1_584AC() / 32767.0f)));
        loc_20.rot_vel.y = (s32)(768.0f + (f32)(768.0f * ((f32)(u16)fn_1_584AC() / 32767.0f)));
        if (!fn_1_66B8(&loc_14, 4.0f)) break;
        lbl_8006DC6C(arg0->mtx);
        mathutil_mtxA_set_translate((Vec3 *)&loc_14);
        mathutil_mtxA_rotate_y(loc_20.rot.y);
        mathutil_mtxA_rotate_x(loc_20.rot.x);
        {
            Vec3 velocity = {0.0f, 0.0f, -2.0f};
            lbl_8006E1B0(&velocity, &loc_20.pos);
        }
        loc_20.scale = 4.0f;
        if ((s8)fn_1_86634(arg0->unk_18) != -1) fn_1_59078(&loc_20);
        else fn_1_58F50(&loc_20);
        count--;
    }
}

// Spawn the car effect with a randomised brightness.
void fn_1_6D6A8(struct Fn1_6D6A8Car *car) {
    EffectObject work;
    f32 ratio;
    f32 scale;

    memset(&work, 0, sizeof(work));
    work.id = car->field_18;
    work.type = 0xe;
    work.view_mask = 0xffff;
    work.model = lbl_1_bss_38458->entries[EFFECT_MODEL_17].model;
    work.flags |= 0x40000;
    fn_1_867CC(car->field_18, &work.pos.x);
    work.scale = 4.0f;
    work.unk_B0 = 0;

    ratio = fn_1_584AC() / 32767.0f;
    scale = 0.2f * ratio;
    scale = 0.8f + scale;
    work.color.x = (255.0f * (0.5f * (1.0f + scale))) / 255.0f;
    work.color.y = (85.0f * scale) / 255.0f;
    work.color.z = 0.0f;
    fn_1_59078(&work);
}
/* A machine's state block: +0x475 is its player (viewport) slot, -1 for none. */

/* The record the effect is spawned from (laid out like an effect record). */

/* An effect record (0xE8 bytes). */

/* Spawns one kind-16 effect at the machine's position, drawing from both random generators. */
void fn_1_6D7BC(Source_6D7BC *src, void *arg1, f32 strength) {
    EffectObject work;
    Vec3 pos;
    Vec3 dir;
    f32 side[3];
    f32 *side_p = side;        /* keeps side in memory, as retail does */
    u8 count;
    MachineState_6D7BC *state;
    f32 k;
    f32 t;

    state = src->unk_38;
    fn_1_862D4(src->unk_18, (Vec3 *)(&pos));
    memset(&work, 0, sizeof(work));
    work.id = src->unk_18;
    work.type = 16;
    work.unk_38 = src->unk_38;
    work.view_mask = 1;
    for (count = 1; count != 0; count--) {
        work.rot.x = fn_1_584AC();
        work.rot.y = fn_1_584AC();
        work.rot_vel.x = 16.0f + (4096.0f * (fn_1_584AC() / 32767.0f));
        work.rot_vel.y = 16.0f + (4096.0f * (fn_1_584AC() / 32767.0f));
        work.scale = 3.0f * (0.4f + (0.6f * (rand15() / 32767.0f)));
        work.scale_target = 6.0f * (0.8f + (0.2f * (rand15() / 32767.0f)));
        lbl_8006DC6C(src->unk_B8);
        mathutil_mtxA_set_translate((Vec3 *)&pos);
        mathutil_mtxA_rotate_y(work.rot.y);
        mathutil_mtxA_rotate_x(work.rot.x);
        {
            Vec3 d = {0.0f, 0.0f, 0.0f};
            d.z = -work.scale;
            dir = d;
        }
        lbl_8006E1B0( (Vec3 *)(&dir), (Vec3 *)(&work.pos));
        work.unk_94.x = 0.5f * (work.pos.x + pos.x);
        work.unk_94.y = 0.5f * (work.pos.y + pos.y);
        work.unk_94.z = 0.5f * (work.pos.z + pos.z);
        work.unk_A0.x = src->unk_48.x;
        work.unk_A0.y = src->unk_48.y;
        work.unk_A0.z = src->unk_48.z;
        work.unk_A0.x += (0.25f * (fn_1_584AC() / 32767.0f - 0.5f));
        work.unk_A0.y += (0.25f * (fn_1_584AC() / 32767.0f - 0.5f));
        work.unk_A0.z += (0.25f * (fn_1_584AC() / 32767.0f - 0.5f));
        k = strength / 100.0f;
        t = 0.8f + (0.2f * (fn_1_584AC() / 32767.0f));
        work.color.x = ((255.0f * (0.5f * (1.0f + t))) / 255.0f) * k;
        work.color.y = (85.0f * t) / 255.0f;
        work.color.z = work.color.y * (1.0f - k);
        mathutil_cross_3(&src->unk_48, &work.unk_A0, side);
        work.dir.x = side[0] + (0.4f * (fn_1_584AC() / 32767.0f - 0.5f));
        work.dir.y = side[1] + (0.4f * (fn_1_584AC() / 32767.0f - 0.5f));
        work.dir.z = side[2] + (0.4f * (fn_1_584AC() / 32767.0f - 0.5f));
        lbl_8006D668(&work.dir);
        work.unk_AC = 24;
        if (state->unk_475 != -1) {
            fn_1_59078(&work);
        } else {
            fn_1_58F50(&work);
        }
    }
}
/* LOST CODE (docs/LOST_CODE.md): the function that used these numbers is gone. Nothing shows what it did.
 * STRIPPED-FUNCTION STAND-IN, not original code. Stub for a function retail stripped: it creates the unread literals of .rodata 0x2FE8..0x2FF4 in retail order (strip_allow.txt). */
static void effect_car_stripped_2(f32 *f) {
    f[0] = 1820.4445f;
    f[1] = 119.0f;
    f[2] = 51.0f;
}

static inline f64 fn_1_6DD68_jitter(f32 scale) {
    return scale * (fn_1_584AC() / 32767.0f - 0.5);
}

static inline void vscale(Vec3 *src, Vec3 *dst, f32 s) {
    dst->x = src->x * s;
    dst->y = src->y * s;
    dst->z = src->z * s;
}

// Spawn exhaust/spark particles behind a car, more of them the farther the camera is.
void fn_1_6DD68(Fn1_6DD68Car *car, void *unused, u32 count) {
    EffectObject work;
    Vec3 pos;
    Obj_1_data_2A7E0_At3C *obj;
    f32 dist;
    f32 rise;
    f32 ratio;
    f32 spread;
    u8 n;

    obj = lbl_1_data_2A7E0.unk_3C;
    dist = fn_1_8652C(car->unk_18);
    if (0.0f == dist) {
        return;
    }
    if (dist < 100.0f) {
        if (fn_1_584AC() % 3 != 0) {
            return;
        }
    } else if (fn_1_584AC() % 4 == 0) {
        return;
    }
    if (!((fn_1_58C4() < 2 && car->unk_18 == camera_get_mode()) || !(lbl_801A66A0 & 1))) {
        return;
    }

    memset(&work, 0, sizeof(work));
    work.id = car->unk_18;
    work.type = 20;
    work.view_mask = 3;
    work.model = (void *)obj->unk_1584;
    ratio = fn_1_584AC() / 32767.0f;
    {
        Vec3 ofs = {0.0f, 0.1f, 0.0f};
        ofs.x = ratio - 0.5;
        pos = ofs;
    }
    lbl_8006DC6C(car->unk_b8);
    mathutil_mtxA_set_translate((Vec3 *)&car->unk_3c);
    lbl_8006E1B0(&pos, &pos);

    if (dist < 500.0f) {
        n = 1;
    }
    if (500.0f <= dist && dist < 800.0f) {
        n = 2;
    }
    if (800.0f <= dist) {
        n = count;
    }

    while (n != 0) {
        work.pos = pos;
        vscale(&car->unk_48, &work.vel, 1.2f);
        fn_8006E2B0(&work.vel, &work.vel);
        spread = (dist / 400.0f) < 0.2f ? 0.2f : (dist / 400.0f) > 2.5f ? 2.5f : (dist / 400.0f);
        work.vel.x += fn_1_6DD68_jitter(spread);
        rise = 0.1 + dist / 2000.0f;
        work.vel.z += fn_1_6DD68_jitter(spread);
        work.vel.y += rise;
        lbl_8006E1C0(&work.vel, &work.vel);
        work.pos.x = work.pos.x - work.vel.x;
        work.pos.y = work.pos.y - work.vel.y;
        work.pos.z = work.pos.z - work.vel.z;
        fn_1_58F50(&work);
        n--;
    }
}

void fn_1_6E140(Vec3 *arg0, Vec3 *arg1, f32 arg2) {
    f32 u;
    f32 t;
    f32 v;

    if (fn_1_58C4() >= 3) {
        return;
    }
{
    EffectObject x;
    memset( &x, 0, 0xE8);
    x.view_mask = 3;
    x.type = 22;
    x.model = lbl_1_bss_38458->entries[EFFECT_MODEL_29].model;
    x.pos = *arg0;
    x.vel = *arg1;
    x.pos.x = x.pos.x - x.vel.x;
    x.pos.y = x.pos.y - x.vel.y;
    x.pos.z = x.pos.z - x.vel.z;
    t = 0.2f * ((u32)(fn_1_584AC() & 0xFFFF) / 32767.0f);
    u = 0.8f + t;
    v = arg2 * u;
    x.scale_target = 5.0f * v;
    x.scale = 3.0f * v;
    t = 0.2f * ((u32)(fn_1_584AC() & 0xFFFF) / 32767.0f);
    u = 0.8f + t;
    x.color.x = (255.0f * (0.5f * (1.0f + u))) / 255.0f;
    x.color.y = (224.0f * u) / 255.0f;
    x.color.z = (176.0f * u) / 255.0f;
    x.rot.z = fn_1_584AC();
    x.timer = 22;
    fn_1_58F50(&x);
}
}
/* LOST CODE (docs/LOST_CODE.md): the function that used these numbers is gone. Nothing shows what it did.
 * STRIPPED-FUNCTION STAND-IN, not original code. Stub for a function retail stripped: it creates the unread literals of .rodata 0x3010..0x301C in retail order (strip_allow.txt).
 * Measured: an unused initialised vector in fn_1_6E320 leaves the same image, but no sibling function has one, so nothing
 * shows that the vector was there. */
static void effect_car_stripped_3(f32 *f) {
    f32 v[3] = {0.0f, 0.1f, 2.0f};

    f[0] = v[0] + v[1] + v[2];
}

static inline f32 CLAMP(f32 x, f32 lo, f32 hi) {
    return x < lo ? lo : (x > hi ? hi : x);
}

static inline f32 CLAMP2(f32 x, f32 lo, f32 hi) {
    if (x < lo) {
        return lo;
    }
    if (x > hi) {
        return hi;
    }
    return x;
}

s16 fn_1_6E320(void *car_arg, void *offset_arg, u8 mode, f32 unused) {
    EffCar *car = (EffCar *)car_arg;
    Vec3 *offset = (Vec3 *)offset_arg;
    EffectObject part;
    Vec3 pos;
    f32 speed;
    f32 ratio;
    f32 scale;
    f32 diff;
    f64 rnd;
    f32 fade;

    speed = fn_1_8652C(car->unk_18);
    memset(&part, 0, sizeof(part));
    part.view_mask = 1;
    part.type = 25;
    part.id = car->unk_18;
    diff = 1.8f - speed / 800.0f;
    part.timer = (60.0f * (0.5f + fn_1_584AC() / 32767.0f) / 2.0f * CLAMP(diff, 0.2f, 1.8f));
    pos.x = car->pos.x + offset->x;
    pos.y = car->pos.y + offset->y;
    pos.z = car->pos.z + offset->z;
    if (mode == 1) {
        Vec3 up = {0.0f, 1.0f, 0.0f};
        fn_8006F1F0(&car->pos, &up, &pos);
        lbl_8006DB74(part.mtx);
    } else {
        part.vel.z = 0.05f;
        lbl_8006DD14(car->unk_B8, part.mtx);
        if (fn_1_6EC0(0) != 0 && camera_get_entry_field_0xa4(0) == 0) {
            part.unk_94.z -= 5.0f;
            part.vel.z = 0.0f;
        }
    }
    part.pos.x -= part.vel.x;
    part.pos.y -= part.vel.y;
    part.pos.z -= part.vel.z;
    part.scale = 2.0f;
    ratio = speed / 800.0f;
    scale = CLAMP(ratio, 0.4f, 1.8f);
    rnd = 0.33333334f * (0.8f + (f64)(0.2 * (fn_1_584AC() / 32767.0f)));
    part.scale_target = rnd * scale;
    fade = speed / 1200.0f;
    car->unk_B4 = 0.5 * CLAMP2(fade, 0.0f, 1.0f);
    if (car->unk_18 == camera_get_mode() && fn_1_58C4() == 1) {
        return fn_1_59078(&part);
    }
    return fn_1_58F50(&part);
}

/* Throws spinning debris (effect kind 26) from behind the player's own car at speed, in the way fn_1_6DD68 throws
 * kind 20.
 * REVIEW NOTE: inferred. Nothing in GX calls it and the linker strips it. GX keeps two traces: the start position
 * {0, -0.5, 1.3}, -1.2f and 1500.0f at .rodata 0x3040, in this order, and the handlers of kind 26 in effect.c
 * (fn_1_62C84, fn_1_62E9C), which no other code starts. They read the life, colour, model, position and velocity
 * set here. The steps shared with fn_1_6DD68 are that function's.
 * F-Zero AX (disc GFZJ8P Rev C, sys/main.dol, address 80040374) still has and calls this function in the same place. It
 * showed the kind, the speed limits, the two sides and which number goes where; all the numbers used are in this
 * file's own .rodata. Two values that AX has and GX shows no trace of are left out: a small outward turn of the
 * velocity, and a larger count between the two speed limits (fn_1_6DD68's count is used). */
static void effect_car_throw_debris(Fn1_6DD68Car *car, void *unused, u32 count) {
    EffectObject work;
    Vec3 pos;
    f32 speed;
    f32 side;
    f32 rise;
    f32 spread;
    u8 n;

    speed = fn_1_8652C(car->unk_18);
    if (speed < 300.0f) {
        return;
    }
    if (fn_1_58C4() >= 2 || car->unk_18 != camera_get_mode()) {
        return;
    }

    memset(&work, 0, sizeof(work));
    work.id = car->unk_18;
    work.type = 26;
    work.view_mask = 1;
    work.model = lbl_1_bss_38458->entries[EFFECT_MODEL_20].model;
    work.timer = 10.0f + speed / 100.0f * (fn_1_584AC() / 32767.0f);
    side = fn_1_584AC() % 2 ? -1.2f : 1.2f;
    side += fn_1_6DD68_jitter(0.5f);
    {
        Vec3 ofs = {0.0f, -0.5f, 1.3f};
        ofs.x = side;
        pos = ofs;
    }
    lbl_8006DC6C(car->unk_b8);
    mathutil_mtxA_set_translate((Vec3 *)&car->unk_3c);
    lbl_8006E1B0(&pos, &pos);

    if (speed < 500.0f) {
        n = 1;
    }
    if (500.0f <= speed && speed < 800.0f) {
        n = 2;
    }
    if (800.0f <= speed) {
        n = count;
    }

    while (n != 0) {
        work.pos = pos;
        vscale(&car->unk_48, &work.vel, 0.8f);
        fn_8006E2B0(&work.vel, &work.vel);
        spread = (speed / 400.0f) < 0.5f ? 0.5f : (speed / 400.0f) > 2.5f ? 2.5f : (speed / 400.0f);
        work.vel.x += fn_1_6DD68_jitter(spread);
        rise = 0.3 + speed / 1500.0f;
        work.vel.z += fn_1_6DD68_jitter(spread);
        work.vel.y += rise;
        lbl_8006E1C0(&work.vel, &work.vel);
        work.pos.x = work.pos.x - work.vel.x;
        work.pos.y = work.pos.y - work.vel.y;
        work.pos.z = work.pos.z - work.vel.z;
        work.color.x = 1.0f;
        work.color.y = 1.0f;
        work.color.z = 1.0f;
        fn_1_58F50(&work);
        n--;
    }
}

void fn_1_6E62C(arg0, arg1, arg2)
u32 arg0;
void * arg1;
f32 arg2;
{
    u32 v0;
    s32 v1;
    u32 v2;
    s32 v3;
    register f32 v4;
    f32 v5;
    f32 v6;
    u32 v8;
    f32 v9;
    register f32 v39;
    register f32 v38;
    register f32 v37;
    register f32 v12;
    register f32 v11;
    register f32 v10;
    register f32 v40;
    f32 v54;
    register f32 v21;
    register f32 v23;
    register f32 v22;
    register f32 v24;
    f32 v25;
    s16 v26;
    f32 v27;
    register f32 v28;
    register f32 v29;
    f32 v31;
    f32 v32;
    f32 v33;
    f32 v34;
    register f32 v30;
    f32 v35;
    f32 v41;
    f32 v42;
    f32 v43;
    register f32 v46;
    register f32 v45;
    register f32 v44;
    f32 v47;
    f32 v48;
    f32 v49;
    f32 v50;
    f32 v51;
    f64 v55;
    f32 v56;
    u32 v59;
    EffectObject loc_50;
    u32 loc_20[12];
    u32 loc_1C;
    u32 loc_18;
    u32 loc_14;
    u32 loc_10;
    u32 loc_C;
    u32 loc_8;
    s32 t1;
    s16 t2;

    f32 t4;
    u32 t5;
    u32 t6;
    u32 t7;
    u32 t9;
    u32 t10;
    u32 t11;
    u32 t12;
    u32 t13;
    u32 t14;
    u32 t15;

    lbl_8006DD14( (void *)((arg0 + 184)), &loc_20);
    v0 = *(u32 *)(arg0 + 56);
    loc_50.view_mask = 0;
    t1 = fn_1_58C4();
    v1 = t1;
    v4 = arg2;
    if ((u32)t1 < 2) {
    t2 = camera_get_mode();
    v1 = t2;
    v1 = (s16)v1;
    if (*(s16 *)((u8 *)arg0 + 24) == v1 || (lbl_801A66A0 & 0x1) == 0) {
    v2 = (v0 + 580);
    v3 = 4;
    v8 = v0;
    do {
    if ((*(u32 *)(v2) & 0x2) == 0) {
    v21 = *(f32 *)((u8 *)arg0 + 72);
    v22 = *(f32 *)((u8 *)arg0 + 76);
    v23 = *(f32 *)((u8 *)arg0 + 80);
    MATHUTIL_DOT_3(v24, v21, v22, v23, v21, v22, v23);
    v4 = 3.0f;
    v5 = (v24 / v4);
    if (0.0f != v5) {
    v25 = 0.9f;
    if (v5 > v25) {
    v5 = v25;
    }
    if (loc_50.view_mask == 0) {
    memset(&loc_50, 0, 232);
    v26 = *(s16 *)((u8 *)arg0 + 24);
    loc_50.id = v26;
    loc_50.type = 24;
    loc_50.view_mask = 1;
    loc_50.model = lbl_1_bss_38458->entries[EFFECT_MODEL_20].model;
    }
    v4 = 0.9f;
    loc_50.vel.x = (*(f32 *)((u8 *)arg0 + 72) * v4);
    loc_50.vel.y = (*(f32 *)((u8 *)arg0 + 76) * v4);
    loc_50.vel.z = (*(f32 *)((u8 *)arg0 + 80) * v4);
    v27 = 0.3f;
    if (v3 == 3 || v3 == 1) {
    v27 *= -1.0f;
    }
    v4 = loc_50.vel.x;
    v28 = (v4 + (*(f32 *)(arg1) * v27));
    loc_50.vel.x = v28;
    v29 = (loc_50.vel.y + (*(f32 *)((u8 *)arg1 + 4) * v27));
    loc_50.vel.y = v29;
    v30 = (loc_50.vel.z + (*(f32 *)((u8 *)arg1 + 8) * v27));
    MATHUTIL_DOT_3(v4, v28, v29, v30, v28, v29, v30);
    loc_50.vel.z = v30;
    t4 = lbl_8006D0B4(v4);
    v4 = t4;
    v6 = (0.03f * v4);
    t5 = fn_1_584AC();
    v1 = t5;
    v1 = (v1 & 0xFFFF);
    v4 = 0.5f;
    v31 = (u32)v1;
    v32 = (v31 / 32767.0f);
    v4 = (v32 - v4);
    v4 = (v6 * v4);
    loc_50.vel.x = (loc_50.vel.x + v4);
    t6 = fn_1_584AC();
    v1 = t6;
    v1 = (v1 & 0xFFFF);
    v4 = 0.5f;
    v33 = (u32)v1;
    v34 = (v33 / 32767.0f);
    v4 = (v34 - v4);
    v4 = (v6 * v4);
    loc_50.vel.y = (loc_50.vel.y + v4);
    t7 = fn_1_584AC();
    v1 = t7;
    v1 = (v1 & 0xFFFF);
    v10 = loc_50.vel.x;
    v11 = loc_50.vel.y;
    v35 = (0.8f * v5);
    v4 = 0.5f;
    v4 = (((u32)v1 / 32767.0f) - v4);
    v4 = (v6 * v4);
    v12 = (loc_50.vel.z + v4);
    loc_50.vel.z = v12;
    v37 = *(f32 *)((u8 *)v2 + 56);
    v38 = *(f32 *)((u8 *)v2 + 60);
    v39 = *(f32 *)((u8 *)v2 + 64);
    v31 = (v37 * v35);
    v32 = (v38 * v35);
    v33 = (v39 * v35);
    MATHUTIL_DOT_3(v40, v10, v11, v12, v37, v38, v39);
    v41 = (v10 - (v40 * v37));
    v42 = (v11 - (v40 * v38));
    v43 = (v12 - (v40 * v39));
    loc_50.vel.x = v41;
    loc_50.vel.y = v42;
    loc_50.vel.z = v43;
    loc_50.vel.x = (v41 + v31);
    loc_50.vel.y = (v42 + v32);
    loc_50.vel.z = (v43 + v33);
    v1 = *(u32 *)(v2 + 32);
    loc_14 = v1;
    v1 = *(u32 *)(v2 + 36);
    loc_8 = *(u32 *)(v2 + 20);
    loc_18 = v1;
    v1 = *(u32 *)(v2 + 40);
    loc_C = *(u32 *)(v2 + 24);
    loc_1C = v1;
    v44 = *(f32 *)&loc_14;
    v44 -= *(f32 *)&loc_8;
    loc_10 = *(u32 *)(v2 + 28);
    v45 = *(f32 *)&loc_18;
    v45 -= *(f32 *)&loc_C;
    v46 = *(f32 *)&loc_1C;
    v46 -= *(f32 *)&loc_10;
    MATHUTIL_DOT_3(v4, v44, v45, v46, v44, v45, v46);
    v6 = lbl_8006D0B4(v4);
    v8 = 0x43300000;
    v9 = v6;
    while (v9 > 0.0f) {
    v48 = (v9 / v6);
    v47 = 1.0f;
    v49 = (v47 - v48);
    t9 = fn_1_584AC();
    v1 = t9;
    v50 = (u32)(v1 & 0xFFFF);
    v51 = v50 / 32767.0f;
    v50 = v5 * v51;
    v50 = 0.05f * v50;
    v50 = 0.1f + v50;
    v50 = 60.0f * v50;
    loc_50.timer = (s32)v50;
    loc_50.pos.x = ((f32)((*(f32 *)&loc_14) * v48) + (f32)((*(f32 *)&loc_8) * v49));
    loc_50.pos.y = ((f32)((*(f32 *)&loc_18) * v48) + (f32)((*(f32 *)&loc_C) * v49));
    loc_50.pos.z = ((f32)((*(f32 *)&loc_1C) * v48) + (f32)((*(f32 *)&loc_10) * v49));
    t10 = fn_1_584AC();
    v1 = t10;
    v47 = ((u32)(v1 & 0xFFFF));
    v47 = ((v47 / 32767.0f));
    v47 = ((0.1f * v47));
    v47 = ((0.8f + v47));
    loc_50.scale_target = v47;
    t11 = fn_1_584AC();
    v1 = t11;
    v54 = (u32)(v1 & 0xFFFF);
    v54 /= 32767.0f;
    v54 = v5 * v54;
    v55 = 0.8 * v54;
    v55 = 0.4000000059604645 + v55;
    v56 = v55;
    loc_50.scale = v56;
    loc_50.pos.x += (v56 * *(f32 *)((u8 *)v2 + 56));
    loc_50.pos.y += (v56 * *(f32 *)((u8 *)v2 + 60));
    loc_50.pos.z += (v56 * *(f32 *)((u8 *)v2 + 64));
    loc_50.pos.x -= (0.8f * loc_50.vel.x);
    loc_50.pos.y -= (0.8f * loc_50.vel.y);
    loc_50.pos.z -= (0.8f * loc_50.vel.z);
    t12 = fn_1_584AC();
    v1 = t12;
    v4 = (u32)(v1 & 0xFFFF);
    v4 = (v4 / 32767.0f);
    v4 = (v4 - 0.5f);
    v4 = (0.3f * v4);
    loc_50.pos.x += v4;
    t13 = fn_1_584AC();
    v1 = t13;
    v4 = (u32)(v1 & 0xFFFF);
    v4 = (v4 / 32767.0f);
    v4 = (v4 - 0.5f);
    v4 = (0.3f * v4);
    loc_50.pos.y += v4;
    t14 = fn_1_584AC();
    v1 = t14;
    v4 = (u32)(v1 & 0xFFFF);
    v4 = (v4 / 32767.0f);
    v4 = (v4 - 0.5f);
    v4 = (0.3f * v4);
    loc_50.pos.z += v4;
    t15 = fn_1_584AC();
    v1 = t15;
    v59 = (v1 & 0xFFFF);
    v47 = v59;
    v47 = ((v47 / 32767.0f));
    v47 = ((0.5f * v47));
    v47 = ((0.5f + v47));
    v47 = ((0.5f * v47));
    loc_50.color.x = v47;
    loc_50.color.y = v47;
    loc_50.color.z = v47;
    fn_1_58F50(&loc_50);
    v47 = 2.0f;
    v9 = (v9 - v47);
    v47 = 0.0f;
    }
    }
    }
    v3--;
    v2 += 92;
    } while (v3 > 0);
    }
    }
    return;
}
 

static inline f32 rand_unit(void) {
 return fn_1_584AC()/32767.0f;
}

#define CLAMP(x, lo, hi) ((x) < (lo) ? (lo) : (x) > (hi) ? (hi) : (x))

void fn_1_6ED40(struct fn_1_6ED40_Arg0 *arg0, void *arg1) {
 f32 speed, accel, color, spread;
 u8 count;
 EffectObject packet;
 Vec3 pos;
 f32 *dir = arg1;

 speed=fn_1_8652C(arg0->unk_18);
 if (speed < 300.0f) return;
 memset(&packet,0,232);
 packet.id=arg0->unk_18;
 packet.type=27;
 packet.view_mask=1;
 packet.model=lbl_1_bss_38458->entries[EFFECT_MODEL_22].model;
 {
  static const Vec3 init = {0.0f, 0.1f, 1.5f};
  pos = init;
 }
 lbl_8006DC6C(arg0->unk_B8);
 mathutil_mtxA_set_translate((Vec3 *)&arg0->unk_3C);
 lbl_8006E1B0(&pos, &pos);
 count=1;
 while(count) {
  packet.pos=pos;
  packet.timer=60.0f*(0.2f+(fn_1_584AC()/32767.0f));
  packet.timer*=CLAMP(speed/1000.0f, 0.0, 1.0);
  spread=CLAMP(speed/1250.0f, 0.2f, 0.8);
  packet.vel.x+=spread*((fn_1_584AC()/32767.0f)-0.5);
  packet.vel.z+=spread*((fn_1_584AC()/32767.0f)-0.5);
  accel=0.1f+speed/1000.0f;
  packet.vel.x+=dir[0]*accel;
  packet.vel.y+=dir[1]*accel;
  packet.vel.z+=dir[2]*accel;
  packet.pos.x-=packet.vel.x;
  packet.pos.y-=packet.vel.y;
  packet.pos.z-=packet.vel.z;
  packet.scale=0.1+CLAMP(speed/5000.0f, 0.0, 0.2);
  packet.scale_target=30.0+rand_unit()*CLAMP(speed/25.0f, 10.0, 40.0);
  color=0.8f+0.2f*(fn_1_584AC()/32767.0f);
  packet.color.x=(136.0f*(0.5f*(1.0f+color)))/255.0f;
  packet.color.y=(136.0f*color)/255.0f;
  packet.color.z=(136.0f*color)/255.0f;
  packet.drag=0.0003*(fn_1_584AC()/32767.0f);
  packet.drag_target=0.02+speed/1000.0f;
  packet.unk_AC=182;
  fn_1_58F50(&packet);
  count--;
 }
}
struct EffectData {
    u8 pad_00[0x08];
    u32 field_1c;
    u16 field_20;
    u8 pad_22[0x0a];
    s16 field_2c;
    u16 field_2e;
    u8 pad_30[0x1c];
    u32 field_4c;
    u8 pad_50[0x20];
    s16 field_70;
    u8 pad_72[0x3e];
    f32 field_b0;
    u8 pad_b4[0x48];
};

void fn_1_6F288(struct EffectCar *arg0) {
    s32 result;
    u8 temp[0xc];
    struct EffectData data;
    f32 scale;

    result = fn_1_864E8(arg0->field_18);
    fn_1_867CC(arg0->field_18, temp);
    memset(&data, 0, 0xe8);
    data.field_2c = arg0->field_18;
    data.field_20 = 0x1c;
    data.field_2e = 0xffff;
    data.field_1c |= 0x2000;

    if (result & 8) {
        data.field_4c = arg0->field_34;
        data.field_b0 = 2.5f;
        fn_1_58F50(&data);
        data.field_b0 = -2.5f;
        fn_1_58F50(&data);
    } else {
        data.field_4c = arg0->field_34;
        data.field_b0 = 2.5f;
        scale = 1280.0f * (fn_1_584AC() / 32767.0f);
        data.field_70 = 4096.0f + scale;
        fn_1_58F50(&data);
        data.field_b0 = -2.5f;
        scale = 1280.0f * (fn_1_584AC() / 32767.0f);
        data.field_70 = 4096.0f + scale;
        fn_1_58F50(&data);
    }
}
void fn_1_6F404(void *arg0, void *arg1) {
    Vec3 sp;
    u16 rnd;
    f32 var_f31;
    f32 temp_f0;
    f32 temp_f1;
    void *temp_r30;
    void *temp_r27;
    void *unused;

    unused = arg1;
    temp_r30 = (*(void **)((u8 *)(arg0) + 56));
    temp_r27 = (fn_1_868C0(((*(s16 *)((u8 *)(arg0) + 24)))));
    if ((*(s16 *)((u8 *)(arg0) + 92)) == 0xA) {
        fn_1_71024( (Fn1_71024Car *)(arg0), (Vec3 *)(arg1), (0x37U), 2.7f);
        fn_1_7099C( (struct fn_1_7099C_Arg0 *)(arg0), (Vec3 *)(arg1), (0U), 10.0f, 50.0f);
    }
    if ((*(s16 *)((u8 *)(arg0) + 92)) == 5) {
        fn_1_71024( (Fn1_71024Car *)(arg0), (Vec3 *)(arg1), (0x37U), 2.7f);
        fn_1_7099C( (struct fn_1_7099C_Arg0 *)(arg0), (Vec3 *)(arg1), (0U), 10.0f, 50.0f);
        fn_1_71768( (u32)(arg0), (u32)(arg1));
        fn_1_702A0(arg0, arg1, (0x14U), (1U));
    }
    if (!((*(s32 *)((u8 *)(temp_r27) + 912)) & 0x01000000) && !((*(s32 *)((u8 *)(temp_r30) + 1420)) & 0x10)) {
        if (!((*(s32 *)(temp_r30)) & 2)) {
            temp_f1 = *(f32 *)((u8 *)(temp_r30) + 380);
            if (temp_f1 > 50.0f) {
                temp_f0 = temp_f1 / 2000.0f;
                {
                    Vec3 dir = {0.0f, 0.4f, 1.0f};

                    sp = dir;
                }
                var_f31 = (temp_f0 < 0.0f) ? 0.0f : (temp_f0 > 0.2f) ? 0.2f : temp_f0;
                fn_80008C20(((u8 *)(temp_r30) + 0x7C), arg1, ((u8 *)(arg0) + 0x48));
                lbl_8006E1C0(&sp, &sp);
                rnd = fn_1_584AC();
                if ((rnd % 6) == 0) {
                    fn_1_6FD58( (Struct_1_6FD58 *)(arg0), (Sig_fn_80008C20_fn_80008C20_Vec *)&sp, var_f31, 0.5f);
                }
                fn_1_A33F0(((*(s16 *)((u8 *)(temp_r30) + 4))), (0.5f * var_f31));
                if (((*(u16 *)((u8 *)(temp_r30) + 1248)) < 0x32U)) {
                    rnd = fn_1_584AC();
                    if ((rnd % 10) == 0) {
                        fn_1_702A0(arg0, &sp, (1U), (0U));
                    }
                }
            }
        }
        if ((*(s32 *)((u8 *)(temp_r30) + 1420)) & 0x80) {
            rnd = fn_1_584AC();
            if ((rnd % 5) == 0) {
                fn_1_7099C( (struct fn_1_7099C_Arg0 *)(arg0), (Vec3 *)(arg1), (1U), 0.1f, 30.0f);
            }
            rnd = fn_1_584AC();
            if ((rnd % 80) == 0) {
                fn_1_6D7BC( (Source_6D7BC *)(arg0), arg1, 100.0f);
                fn_1_6D7BC( (Source_6D7BC *)(arg0), arg1, 100.0f);
                fn_1_7099C( (struct fn_1_7099C_Arg0 *)(arg0), (Vec3 *)(arg1), (1U), 0.1f, 30.0f);
                fn_1_6FD58( (Struct_1_6FD58 *)(arg0), (Sig_fn_80008C20_fn_80008C20_Vec *)(arg1), 0.3f, 0.8f);
                if ((s8) (*((u8 *)(temp_r30) + 1141)) >= 0) {
                    fn_1_A5594((0xA9092A00U), (Vec3 *)(((u8 *)(arg0) + 0x3C)));
                }
            }
        } else if ((s8) (*((u8 *)(temp_r30) + 1141)) != -1) {
            rnd = fn_1_584AC();
            if ((rnd % 5) == 0) {
                if ((s8) (*((u8 *)(temp_r30) + 1141)) >= 0) {
                    fn_1_A5594((0xA9092A00U), (Vec3 *)(((u8 *)(arg0) + 0x3C)));
                }
                fn_1_6D7BC( (Source_6D7BC *)(arg0), arg1, 100.0f);
            }
            rnd = fn_1_584AC();
            if ((rnd % 5) == 0) {
                fn_1_7099C( (struct fn_1_7099C_Arg0 *)(arg0), (Vec3 *)(arg1), (1U), 0.1f, 30.0f);
            }
            rnd = fn_1_584AC();
            if ((rnd % 5) == 0) {
                fn_1_714A8( (struct Fn1_714A8Car *)(arg0), arg1, (0x16U), 3.5f);
            }
        } else {
            rnd = fn_1_584AC();
            if ((rnd % 10) == 0) {
                fn_1_6D7BC( (Source_6D7BC *)(arg0), arg1, 100.0f);
                fn_1_7099C( (struct fn_1_7099C_Arg0 *)(arg0), (Vec3 *)(arg1), (1U), 0.1f, 30.0f);
            }
            rnd = fn_1_584AC();
            if ((rnd % 5) == 0) {
                fn_1_7099C( (struct fn_1_7099C_Arg0 *)(arg0), (Vec3 *)(arg1), (1U), 0.1f, 30.0f);
            }
            rnd = fn_1_584AC();
            if ((rnd % 20) == 0) {
                fn_1_6FD58( (Struct_1_6FD58 *)(arg0), (Sig_fn_80008C20_fn_80008C20_Vec *)(arg1), 0.3f, 0.8f);
            }
        }
    }
}
void fn_1_6F8D0(void *arg0, void *arg1) {
    struct EffectData {
        u8 pad_000[0x58c];
        u32 field_58c;
    };
    struct EffectCar {
        u8 pad_00[0x38];
        struct EffectData *field_38;
        u8 pad_3c[0x76];
        u16 field_b2;
    };
    struct EffectCar *self = (struct EffectCar *)arg0;
    struct EffectData *data = self->field_38;

    if (
#if VERSION == VERSION_JPN
        (s32)(u8)lbl_1_bss_9C.chapter == 6 &&
#endif
        (data->field_58c & 0x10) != 0 && self->field_b2 == 0) {
        fn_1_6F90C( (struct fn_1_6F90C_EffectCar *)(arg0), arg1);
    }
}


static inline f32 effect_clamp(f32 v, f32 lo, f32 hi) {
    f32 r;
    if (v < lo) {
        r = lo;
    } else if (v > hi) {
        r = hi;
    } else {
        r = v;
    }
    return r;
}


void fn_1_6F90C(struct fn_1_6F90C_EffectCar *self, void *arg1) {
    struct EffectCarData *data = self->data;
    fn_1_6F90C_Vec3f shake;
    f32 scale;
    f32 min;
    f32 t;
    f32 a;
    f32 b;

    if (data->flags & 1) {
        return;
    }
    self->field_5c = 15;
    self->field_b2 = 1;
    if (data->field_475 >= 0) {
        fn_1_6F90C_Vec3f dir = {0.0f, 0.0f, 0.0f};
        dir.x = rand15() / 32767.0f;
        dir.y = rand15() / 32767.0f;
        dir.z = rand15() / 32767.0f;
        shake = dir;
        lbl_8006D5F0(3.0f, &shake, &shake);
        game_camera_set_shake(data->field_475, data->field_4,
                              72.0f * (1.0f + rand15() / 32767.0f), (const f32 *)(const fn_1_6F90C_Vec3f *)(&shake));
        sound_se_play(0xA9093000);
    } else {
        fn_1_A5594(0xA9092F00, (Vec3 *)(&self->pos));
    }
    fn_1_71024( (Fn1_71024Car *)(self), (Vec3 *)(arg1), 0x37, 5.7f);
    fn_1_702A0(self, arg1, (0x14), (1));
    if (data->field_475 != -1) {
        min = effect_nearest_player_distance((Vec3 *)&self->pos);
        t = 50.0f * (min / 800.0f);
        scale = effect_clamp(t, 1.0f, 50.0f);
    } else {
        scale = 1.0f;
    }
    if (data->flags & 0x40000000) {
        fn_1_71024( (Fn1_71024Car *)(self), (Vec3 *)(arg1), 0x37, 2.7f);
        fn_1_7099C( (struct fn_1_7099C_Arg0 *)(self), (Vec3 *)(arg1), 0, 10.0f, 50.0f);
        fn_1_71768( (u32)(self), (u32)(arg1));
        fn_1_702A0(self, arg1, (0x14), (1));
    }
    a = 5.0f * scale;
    b = 50.0f * scale;
    fn_1_7099C( (struct fn_1_7099C_Arg0 *)(self), (Vec3 *)(arg1), 0, a, b);
    fn_1_7099C( (struct fn_1_7099C_Arg0 *)(self), (Vec3 *)(arg1), 0, a, b);
    fn_1_7099C( (struct fn_1_7099C_Arg0 *)(self), (Vec3 *)(arg1), 0, a, b);
    fn_1_6FD58( (Struct_1_6FD58 *)(self), (Sig_fn_80008C20_fn_80008C20_Vec *)(arg1), 1.0f, 1.0f);
    fn_1_6FD58( (Struct_1_6FD58 *)(self), (Sig_fn_80008C20_fn_80008C20_Vec *)(arg1), 1.0f, 1.0f);
    fn_1_6FD58( (Struct_1_6FD58 *)(self), (Sig_fn_80008C20_fn_80008C20_Vec *)(arg1), 1.0f, 1.0f);
}
#undef EFFECT_RAND

void fn_1_6FD58(Struct_1_6FD58 *arg0, Sig_fn_80008C20_fn_80008C20_Vec *arg1, f32 arg2, f32 arg3) {
    Struct_1_6FD58 s;
    s32 i;
    f32 scale;
    f64 m;

    memset( &s, 0, sizeof(s));
    s.field_18 = arg0->field_18;
    s.field_1a = 0xFFFF;
    s.field_1c = 136.0f;
    s.field_20 = 136.0f;
    s.field_24 = 0.0f;
    s.field_48 = arg0->field_48;
    s.field_50 = arg0->field_50;
    lbl_8006DD14( (((u8 *)arg0 + 0xb8)), &s.field_b8);
    for (i = 0; i < 2; i++) {
        s.field_3c = arg0->field_3c + (fn_1_584AC() / 32767.0f - 0.5);
        s.field_40 = arg0->field_40 + (fn_1_584AC() / 32767.0f - 0.5);
        s.field_44 = arg0->field_44 + (fn_1_584AC() / 32767.0f - 0.5);
        m = 0.5 * (fn_1_584AC() / 32767.0f);
        scale = arg2 * (0.1f * (m + 0.5));
        m = 0.5 * (fn_1_584AC() / 32767.0f);
        fn_1_6CF3C( (struct fn_1_6CF3C_Arg0 *)(&s), (struct fn_1_6CF3C_Vec *)(Sig_fn_80008C20_fn_80008C20_Vec *)(arg1), scale, arg3 * (1.4f * (m + 0.5)));
    }
}

/* Set the translation column of the current matrix (locked cache). */

void fn_1_6FFA0(Fn6FFA0Car *car, void *arg1, u32 arg2) {
    Vec3 pos;
    Vec3 dir;
    EffectObject work;
    Vec3 tmp;
    f32 *matrix;
    Vec3 *velocity;
    u16 n;
    u32 random;

    fn_1_867CC(car->unk_18, &pos);
    memset(&work, 0, sizeof(work));
    work.id = car->unk_18;
    work.type = 0x21;
    work.view_mask = 0xffff;
    work.timer = arg2;
    if (fn_1_58C4() >= 2 || car->unk_18 != camera_get_mode()) {
        n = 2;
    } else {
        n = 3;
    }
    goto setup; /* fzgx-allow: S1 shared loop-entry setup is laid out after the loop in retail */
loop:
    for (; n != 0; n--) {
        work.scale = 0.2f;
        random = lbl_801A63C0 * 0x676A4B6B + 0x33CB;
        lbl_801A63C0 = random;
        work.scale_target = 1.2f * (0.5f + (f32)(0.5f * ((s32)((random >> 16) & 0x7fff) / 32767.0f)));
        work.rot.x = fn_1_584AC();
        work.rot.y = fn_1_584AC();
        work.rot_vel.x = 256.0f + (f32)(1024.0f * (fn_1_584AC() / 32767.0f));
        work.rot_vel.y = 256.0f + (f32)(1024.0f * (fn_1_584AC() / 32767.0f));
        if (fn_1_66B8(&pos, 4.0f) == 0) {
            return;
        }
        lbl_8006DC6C(car->unk_b8);
        mathutil_mtxA_set_translate((Vec3 *)&pos);
        mathutil_mtxA_rotate_y(work.rot.y);
        mathutil_mtxA_rotate_x(work.rot.x);
        {
            Vec3 tmp = {0.0f, 0.0f, 0.0f};

            tmp.z = 3.0f * -(rand15() / 32767.0f);
            dir = tmp;
        }
        lbl_8006E1B0(&dir, velocity);
        fn_1_59078(&work);
    }
    return;
setup:
    velocity = &work.pos;
    goto loop; /* fzgx-allow: S1 return from shared loop-entry setup */
}
#undef FN6FFA0_RAND
/* LOST CODE (docs/LOST_CODE.md): the function that used these numbers is gone. Nothing shows what it did.
 * STRIPPED-FUNCTION STAND-IN, not original code. Stub for a function retail stripped: it creates the unread literals of .rodata 0x30CC..0x30D8 in retail order (strip_allow.txt).
 * Measured: an unused initialised vector in fn_1_702A0 leaves the same image; see effect_car_stripped_3. */
static void effect_car_stripped_5(f32 *f) {
    f32 v[3] = {0.0f, 0.0f, 0.0f};

    f[0] = v[0] + v[1] + v[2];
}

struct CarData702A0 { u32 flags; u8 pad4[0x471]; s8 unk475; };
struct Car702A0 {
    u8 pad0[0x18]; s16 unk18; u8 pad1a[0x1e];
    struct CarData702A0 *unk38;
    Vec3 unk3c, unk48;
};
static inline s32 rand702A0(u32 *unused) {
    u32 *p = &lbl_801A63C0;
    *p = *p * 0x676A4B6B + 0x33CB;
    return (*p >> 16) & 0x7fff;
}
#define u702(x,bias) ((f32)(u32)(x))
#define s702(x,bias) ((f32)(s32)(x))
void fn_1_702A0(void *arg0, void *arg1, u8 count_arg, u8 arg3) {
    u32 *p_lbl_801A63C0;
    struct Car702A0 *self = arg0;
    struct CarData702A0 *v0 = self->unk38;
    u8 arg2 = count_arg;
    EffectObject loc_8;
    f32 v21;
    f32 v20;
    f32 v19;
    f32 v18;
    f32 v17;
    f32 v16;
    f64 v15;
    f32 v14;
    f64 v13;
    f32 v12;
    f64 v11;
    f32 v10;
    f32 v8;
    f32 v6;
    f32 v4;
    f64 v40;
    f32 v22;
    f32 f0;
    if ((v0->flags & 1) == 0) {
        memset(&loc_8, 0, 232);
        loc_8.id = self->unk18;
        loc_8.type = 31;
        loc_8.view_mask = 0xffff;
        switch (rand702A0(&lbl_801A63C0) % 5) {
        case 0: loc_8.model = lbl_1_bss_38458->entries[EFFECT_MODEL_57].model; break;
        case 1: loc_8.model = lbl_1_bss_38458->entries[EFFECT_MODEL_58].model; break;
        case 2: loc_8.model = lbl_1_bss_38458->entries[EFFECT_MODEL_59].model; break;
        case 3: loc_8.model = lbl_1_bss_38458->entries[EFFECT_MODEL_60].model; break;
        case 4: loc_8.model = lbl_1_bss_38458->entries[EFFECT_MODEL_61].model; break;
        }
        arg2 = (u8)arg2;
        v4 = 32767.0f;
        p_lbl_801A63C0 = &lbl_801A63C0;
        v6 = 0.5f;
        v8 = 2.0f;
        v10 = 60.0f;
        v11 = 0.5;
        v12 = 0.4f;
        v14 = 0.06f;
        v15 = 0.03;
        v16 = 0.2f;
        v17 = 0.8f;
        v18 = 51.0f;
        v19 = 1.0f;
        v20 = 255.0f;
        v21 = 0.0005f;
        v22 = 0.003f;
        while (arg2) {
            loc_8.pos = self->unk3c;
            loc_8.vel = self->unk48;
            loc_8.timer = (v10 * (v8 + (f32)(v6 * (u702((fn_1_584AC()), v40) / v4))));
            loc_8.vel.x += (f64)(v12 * (u702((fn_1_584AC()), v40) / v4 - v11));
            loc_8.vel.y += (f64)(v12 * (u702((fn_1_584AC()), v40) / v4 - v11));
            loc_8.vel.z += (f64)(v12 * (u702((fn_1_584AC()), v40) / v4 - v11));
            lbl_8006D5F0(0.7f, arg1, arg1);
            loc_8.vel.x += ((Vec3 *)arg1)->x;
            loc_8.vel.y += ((Vec3 *)arg1)->y;
            loc_8.vel.z += ((Vec3 *)arg1)->z;
            loc_8.pos.x -= self->unk48.x;
            loc_8.pos.y -= self->unk48.y;
            loc_8.pos.z -= self->unk48.z;
            loc_8.rot_vel.x = (v6 * (s702(rand702A0(p_lbl_801A63C0), v13) * (s702(rand702A0(p_lbl_801A63C0), v13) / v4)));
            loc_8.rot_vel.y = (v6 * (s702(rand702A0(p_lbl_801A63C0), v13) * (s702(rand702A0(p_lbl_801A63C0), v13) / v4)));
            loc_8.rot_vel.z = (v6 * (s702(rand702A0(p_lbl_801A63C0), v13) * (s702(rand702A0(p_lbl_801A63C0), v13) / v4)));
            f0 = v14 * (s702(rand702A0(p_lbl_801A63C0), v13) / v4);
            loc_8.scale = f0 < v15 ? v15 : v14 * (s702(rand702A0(p_lbl_801A63C0), v13) / v4) > v14 ? v14 : v14 * (s702(rand702A0(p_lbl_801A63C0), v13) / v4);
            f0 = v17 + (f32)(v16 * (u702((fn_1_584AC()), v40) / v4));
            loc_8.color.x = (v6 * (v19 + f0)) * v18 / v20;
            loc_8.color.y = v18 * f0 / v20;
            loc_8.color.z = v20 * f0 / v20;
            loc_8.drag = v21 * (u702((fn_1_584AC()), v40) / v4);
            loc_8.drag_target = v22;
            if (v0->unk475 != -1 && arg3) fn_1_59078(&loc_8);
            else fn_1_58F50(&loc_8);
            arg2--;
        }
    }
}
#undef u702
#undef s702
/* LOST CODE (docs/LOST_CODE.md): the function that used these numbers is gone. Nothing shows what it did.
 * STRIPPED-FUNCTION STAND-IN, not original code. Stub for a function retail stripped: it creates the unread literals of .rodata 0x30EC..0x30FC in retail order (strip_allow.txt). */
static void effect_car_stripped_6(f32 *f) {
    f32 v[4] = {0.0f, 0.1f, 0.0f, 9.0f};

    f[0] = v[0] + v[1] + v[2] + v[3];
}
void fn_1_7099C(struct fn_1_7099C_Arg0 *arg0, Vec3 *arg1, u32 arg2, f32 arg3, f32 arg4) {
 u8 count;
 MachineState_6D7BC *v0;
 f32 speed, scale, spread, jitter;
 EffectObject loc_14;
 Vec3 loc_8;
 f32 z,y,x, r, c;
 f64 clamp;
 AvModelArchive **slot;
 v0=arg0->unk_38;
 speed=fn_1_8652C(arg0->unk_18);
 if ((s32)arg2 != 0) {
  if(speed < 100.0f) {
   if((fn_1_584AC() & 0xffff) % 3 != 0) return;
  } else {
   if((fn_1_584AC() & 0xffff) % 4 == 0) return;
  }
 }
 memset( &loc_14,0,232);
 slot=&lbl_1_bss_38458;
 loc_14.id=arg0->unk_18;
 loc_14.type=29;
 loc_14.view_mask=0xffff;
 /* Read the resource manager pointer once for this effect. */
 loc_14.model=(*slot)->entries[EFFECT_MODEL_41].model;
 {
  Vec3 init = {0.0f, 0.1f, 1.5f};
  loc_8 = init;
 }
 lbl_8006DC6C(arg0->matrix);
 mathutil_mtxA_set_translate((Vec3 *)&arg0->pos);
 lbl_8006E1B0( (Vec3 *)(&loc_8), (Vec3 *)(&loc_8));
 if(speed < 500.0f) count=1;
 if(500.0f <= speed && speed < 800.0f) count=2;
 if(800.0f <= speed && speed < 1000.0f) count=3;
 if(1000.0f <= speed) count=5;
 scale=speed/2500.0f;
 spread=speed/5000.0f;
 jitter=0.4f;
 while(count) {
  loc_14.pos=loc_8;
  loc_14.vel=arg0->vel;
  if(arg4 > 50.0f) {
   r=fn_1_584AC()/32767.0f;
   r=0.6f*r;
   c=0.9f+r;
   c=60.0f*c;
   c=3.0f*c;
   loc_14.timer=(s32)c;
  } else {
   r=fn_1_584AC()/32767.0f;
   r=0.6f*r;
   c=0.9f+r;
   c=60.0f*c;
   loc_14.timer=(s32)c;
  }
  loc_14.vel.x=loc_14.vel.x+(f64)(jitter*(fn_1_584AC()/32767.0f-0.5));
  loc_14.vel.z=loc_14.vel.z+(f64)(jitter*(fn_1_584AC()/32767.0f-0.5));
  loc_14.vel.x=loc_14.vel.x+(f32)(arg1->x*scale);
  loc_14.vel.y=loc_14.vel.y+(f32)(arg1->y*scale);
  loc_14.vel.z=loc_14.vel.z+(f32)(arg1->z*scale);
  loc_14.pos.x=loc_14.pos.x-loc_14.vel.x; loc_14.pos.y=loc_14.pos.y-loc_14.vel.y; loc_14.pos.z=loc_14.pos.z-loc_14.vel.z;
  if(spread < 0.0) clamp=0.0;
  else if(spread > 0.2) clamp=0.2;
  else clamp=spread;
  loc_14.scale=arg3+clamp;
  if(arg3 < 1.0f) loc_14.scale_target=30.0+(f64)(5.0*(fn_1_584AC()/32767.0f));
  else loc_14.scale_target=arg4+(f64)(10.0*(fn_1_584AC()/32767.0f));
  if(arg3 < 1.0f) {
   r=fn_1_584AC()/32767.0f;
   r=0.2f*r;
   c=0.8f+r;
   loc_14.color.x=(255.0f*(0.5f*(1.0f+c)))/255.0f;
   loc_14.color.y=(224.0f*c)/255.0f;
   loc_14.color.z=(176.0f*c)/255.0f;
  } else {
   r=fn_1_584AC()/32767.0f;
   r=0.2f*r;
   c=0.8f+r;
   c=0.5f*c;
   loc_14.color.x=(255.0f*(0.5f*(1.0f+c)))/255.0f;
   loc_14.color.y=(224.0f*c)/255.0f;
   loc_14.color.z=(176.0f*c)/255.0f;
  }
  loc_14.drag=0.0003*(fn_1_584AC()/32767.0f);
  loc_14.drag_target=0.02+speed/1000.0f;
  loc_14.unk_AC=0x16c;
  if(v0->unk_475 != -1) fn_1_59078(&loc_14);
  else fn_1_58F50(&loc_14);
  count--;
 }
}



/* Random offset in [-1, 1]. */
static inline f64 fn_1_71024_jitter(void) {
    return 2.0 * (fn_1_584AC() / 32767.0f - 0.5);
}

#define FN_1_71024_SCALE(d) (10.0f * ((d) / 800.0f))


void fn_1_71024(Fn1_71024Car *car, Vec3 *vel, u32 count, f32 scale) {
    EffectObject work;
    u8 *owner;
    f32 ratio;
    f32 s;
    f32 r;
    f32 min;

    owner = car->unk_38;
    memset(&work, 0, sizeof(work));
    work.view_mask = 0xffff;
    work.id = car->unk_18;
    work.type = 0x22;
    if (fn_1_584AC() % 2) {
        work.model = lbl_1_bss_38458->entries[EFFECT_MODEL_10].model;
    } else {
        work.model = lbl_1_bss_38458->entries[EFFECT_MODEL_11].model;
    }
    work.pos.x = car->pos.x + fn_1_71024_jitter();
    work.pos.y = car->pos.y + fn_1_71024_jitter();
    work.pos.z = car->pos.z + fn_1_71024_jitter();
    work.vel = car->vel;
    work.vel.x += (0.5f * vel->x);
    work.vel.y += (0.5f * vel->y);
    work.vel.z += (0.5f * vel->z);
    work.pos.x -= work.vel.x;
    work.pos.y -= work.vel.y;
    work.pos.z -= work.vel.z;

    ratio = fn_1_584AC() / 32767.0f;
    s = 0.2f * ratio;
    s = 0.8f + s;
    work.scale_target = scale * s;
    work.scale = 0.2f * s;

    ratio = fn_1_584AC() / 32767.0f;
    s = 0.2f * ratio;
    s = 0.8f + s;
    work.color.x = (255.0f * (0.5f * (1.0f + s))) / 255.0f;
    work.color.y = (136.0f * s) / 255.0f;
    work.color.z = 0.0f;

    work.rot.z = fn_1_584AC();
    ratio = fn_1_584AC() / 32767.0f;
    s = 0.2f * ratio;
    s = 0.8f + s;
    work.timer = (s16)(s * count);

    if ((s8)owner[0x475] != -1) {
        min = effect_nearest_player_distance((Vec3 *)&car->pos);
        /* clamp 10 * min / 800 to [1, 10] */
        r = 1.0f;
        r = (FN_1_71024_SCALE(min) < r) ? r
          : (FN_1_71024_SCALE(min) > 10.0f) ? 10.0f
          : FN_1_71024_SCALE(min);
        work.unk_B4 = r;
    } else {
        work.unk_B4 = 1.0f;
    }
    fn_1_59078(&work);
}

#undef FN_1_71024_SCALE
 


// Spawn a jittered car effect: random position offset, velocity pushed along the
// supplied axis, randomised size and colour.
void fn_1_714A8(struct Fn1_714A8Car *car, f32 *axis, u32 arg2, f32 size) {
    u8 *state;
    EffectObject work;
    f32 ratio;
    f32 scale;

    state = car->field_38;
    memset(&work, 0, sizeof(work));
    work.view_mask = 0xffff;
    work.type = 0x16;
    work.model = lbl_1_bss_38458->entries[EFFECT_MODEL_45].model;

    work.pos.x = car->field_3c + (f64)(2.0 * ((fn_1_584AC() / 32767.0f) - 0.5));
    work.pos.y = car->field_40 + (f64)(2.0 * ((fn_1_584AC() / 32767.0f) - 0.5));
    work.pos.z = car->field_44 + (f64)(2.0 * ((fn_1_584AC() / 32767.0f) - 0.5));

    work.vel = car->field_48;
    work.vel.x += (f32)(0.2f * axis[0]);
    work.vel.x += (f32)(0.2f * axis[0]);
    work.vel.x += (f32)(0.2f * axis[0]);
    work.pos.x -= work.vel.x;
    work.pos.y -= work.vel.y;
    work.pos.z -= work.vel.z;

    ratio = fn_1_584AC() / 32767.0f;
    scale = 0.2f * ratio;
    scale = 0.8f + scale;
    work.scale_target = size * scale;
    work.scale = 0.5f * scale;

    ratio = fn_1_584AC() / 32767.0f;
    scale = 0.2f * ratio;
    scale = 0.8f + scale;
    work.color.x = (255.0f * (0.5f * (1.0f + scale))) / 255.0f;
    work.color.y = (136.0f * scale) / 255.0f;
    work.color.z = 0.0f;

    work.rot.z = fn_1_584AC();
    work.timer = arg2;
    if ((s8)state[0x475] != -1) {
        fn_1_59078(&work);
    } else {
        fn_1_58F50(&work);
    }
}


void fn_1_71768(u32 arg0, u32 arg1) {
    u32 v0;
    u8 v22;
    s16 v1;
    s32 v2;
    f32 v5;
    f32 v7;
    f32 v25;
    f32 v26;
    f64 v27;
    f64 v28;
    f64 v31;
    f32 v30;
    f32 v32;
    f32 v33;
    f32 v34;
    EffectObject loc_14;
    /* frame */
    u32 t7;
    u32 t12;
    u32 t13;

    v0 = *(u32 *)(arg0 + 56);
    memset( &loc_14, 0, 232);
    v1 = *(s16 *)(arg0 + 24);
    v2 = 35;
    loc_14.id = v1;
    loc_14.type = v2;
    v22 = 3;
    loc_14.view_mask = (0x10000 - 1);
    if ((s8)*(u8 *)(v0 + 1141) != -1) {
    v7 = effect_nearest_player_distance((Vec3 *)(arg0 + 60));
    loc_14.scale = CLAMP(30.0f * (v7 / 800.0f), 1.0f, 30.0f);
    } else {
    loc_14.scale = 1.0f;
    }
    while (v22) {
    loc_14.pos = *(Vec3 *)((u8 *)arg0 + 60);
    loc_14.vel = *(Vec3 *)((u8 *)arg0 + 72);
    t7 = fn_1_584AC();
    v26 = 1.4f;
    v32 = (t7 & 0xFFFF) / 32767.0f;
    v32 = 3.0f + v32;
    loc_14.timer = (s32)(60.0f * v32);
    v25 = (loc_14.scale / 3.0f);
    v26 = (v26 * (v25 < 1.0f ? 1.0f : (v25 > (v5 = 5.0f) ? v5 : v25)));
    v27 = ((v26) * (((((u32)((fn_1_584AC()) & 0xFFFF) / 32767.0f)) - (0.5))));
    loc_14.vel.x = (f64)((f64)(loc_14.vel.x) + (f64)(v27));
    v28 = ((v26) * (((((u32)(fn_1_584AC() & 0xFFFF) / 32767.0f)) - (0.5))));
    loc_14.vel.y = (f64)((f64)(loc_14.vel.y) + (f64)(v28));
    v31 = ((v26) * (((((u32)(fn_1_584AC() & 0xFFFF) / 32767.0f)) - (0.5))));
    loc_14.vel.z = (f64)((f64)(loc_14.vel.z) + (f64)(v31));
    v30 = 1.0f;
    v30 *= CLAMP(loc_14.scale / 3.0f, 1.0f, 5.0f);
    lbl_8006D5F0(v30, (void *)(arg1), (void *)(arg1));
    loc_14.vel.x = (loc_14.vel.x + *(f32 *)((u8 *)arg1 + 0));
    loc_14.vel.y = (loc_14.vel.y + *(f32 *)((u8 *)arg1 + 4));
    loc_14.vel.z = (loc_14.vel.z + *(f32 *)((u8 *)arg1 + 8));
    loc_14.pos.x = (loc_14.pos.x - *(f32 *)((u8 *)arg0 + 72));
    loc_14.pos.y = (loc_14.pos.y - *(f32 *)((u8 *)arg0 + 76));
    loc_14.pos.z = (loc_14.pos.z - *(f32 *)((u8 *)arg0 + 80));
    t12 = fn_1_584AC();
    loc_14.drag = (0.0005f * (f32)((f32)(u32)(t12 & 0xFFFF) / 32767.0f));
    loc_14.drag_target = 0.01f;
    t13 = fn_1_584AC();
    v32 = 0.2f * ((t13 & 0xFFFF) / 32767.0f);
    v32 = 0.8f + v32;
    v33 = 1.0f + v32;
    v32 = (136.0f * v32);
    v33 = 0.5f * v33;
    v34 = v32 / 255.0f;
    loc_14.color.y = v34;
    loc_14.color.z = v34;
    loc_14.color.x = ((f32)(136.0f * v33) / 255.0f);
    if ((s8)*(u8 *)(v0 + 1141) != -1) {
    fn_1_59078(&loc_14);
    } else {
    fn_1_58F50(&loc_14);
    }
    v22--;
    }
    return;
}
void fn_1_71CA0(void *arg0, void *arg1, u16 arg2) {
    if (arg2 == 0xb4) {
        ((struct {
            u8 pad[0x58];
            s16 field_58;
        } *)arg0)->field_58 = fn_1_72318();
    }
    if (arg2 == 0xaa) {
        fn_1_71D0C(arg0, arg1);
    }
}
/* LOST CODE (docs/LOST_CODE.md): the function that used these numbers is gone. Nothing shows what it did.
 * STRIPPED-FUNCTION STAND-IN, not original code. Stub for a function retail stripped: it creates the unread literals of .rodata 0x310C..0x311C in retail order (strip_allow.txt). */
static void effect_car_stripped_7(f32 *f) {
    f32 v[4] = {200.0f, 220.0f, 215.0f, 240.0f};

    f[0] = v[0] + v[1] + v[2] + v[3];
}


/* Matrix A lives in the locked cache: row-major 3x4, translation in column 3. */
#define MTXA_ROW(r) ((f32 *)(LC_BASE + 0x10 * (r)))

void fn_1_71D0C(Fn1_71D0CCar *car) {
    EffectObject work;
    Vec3 pos;
    /* side shares a home with dir, whose address escapes to lbl_8006E1B0 */
    Vec3 dir;
    f32 side[3];
    f32 *side_p = side;
    s32 count;
    f32 t;

    fn_1_862D4(car->id, (Vec3 *)(&pos));
    memset(&work, 0, sizeof(work));
    work.id = car->id;
    work.type = 16;
    work.unk_38 = (void *)car->unk_38;
    work.view_mask = 0xffff;
    work.rot.z = car->unk_58;
    count = 9;
    if (fn_1_58C4() >= 2 || car->id != camera_get_mode()) {
        count = 3;
    }
    for (; (u8)count != 0; count--) {
        work.unk_14 = (u8)count - ((u8)count / 3) * 3;
        work.unk_B2 = 1;
        lbl_8006DC6C(car->mtx);
        mathutil_mtxA_set_translate((Vec3 *)&pos);
        switch (work.unk_14) {
        case 0: {
            static const Vec3 v = {1.3f, 3.8f, 0.5f};
            dir = v;
            break;
        }
        case 1: {
            static const Vec3 v = {-1.3f, 3.8f, 0.5f};
            dir = v;
            break;
        }
        case 2: {
            static const Vec3 v = {0.0f, 3.8f, -1.0f};
            dir = v;
            break;
        }
        }
        lbl_8006E1B0( (Vec3 *)(&dir), (Vec3 *)(&work.end));
        work.rot.x = fn_1_584AC();
        work.rot.y = fn_1_584AC();
        work.rot_vel.x = 16.0f + (f32)(4096.0f * (fn_1_584AC() / 32767.0f));
        work.rot_vel.y = 16.0f + (f32)(4096.0f * (fn_1_584AC() / 32767.0f));
        work.scale = 2.0f * (0.4f + (f32)(0.6f * (rand15() / 32767.0f)));
        work.scale_target = 1.5f;
        mathutil_mtxA_rotate_y(work.rot.y);
        mathutil_mtxA_rotate_x(work.rot.x);
        {
            Vec3 d = {0.0f, 0.0f, 0.0f};
            d.z = -work.scale;
            dir = d;
        }
        lbl_8006E1B0( (Vec3 *)(&dir), (Vec3 *)(&work.pos));
        work.unk_94.x = 0.5f * (work.pos.x + pos.x);
        work.unk_94.y = 0.5f * (work.pos.y + pos.y);
        work.unk_94.z = 0.5f * (work.pos.z + pos.z);
        work.unk_A0.x = car->vel.x;
        work.unk_A0.y = car->vel.y;
        work.unk_A0.z = car->vel.z;
        work.unk_A0.x += (f32)(0.25f * (fn_1_584AC() / 32767.0f - 0.5f));
        work.unk_A0.y += (f32)(0.25f * (fn_1_584AC() / 32767.0f - 0.5f));
        work.unk_A0.z += (f32)(0.25f * (fn_1_584AC() / 32767.0f - 0.5f));
        t = 0.5f + (f32)(0.2f * (fn_1_584AC() / 32767.0f));
        work.color.x = (128.0f * t) / 255.0f;
        work.color.y = (224.0f * t) / 255.0f;
        work.color.z = (255.0f * (0.5f * (1.0f + t))) / 255.0f;
        mathutil_cross_3(&car->vel, &work.unk_A0, side);
        work.dir.x = side[0] + (f32)(0.4f * (fn_1_584AC() / 32767.0f - 0.5f));
        work.dir.y = side[1] + (f32)(0.4f * (fn_1_584AC() / 32767.0f - 0.5f));
        work.dir.z = side[2] + (f32)(0.4f * (fn_1_584AC() / 32767.0f - 0.5f));
        lbl_8006D668(&work.dir);
        work.unk_AC = 24;
        fn_1_59078(&work);
    }
}
#undef MTXA_ROW
typedef struct {
    f32 x, y, z;
} EffectWorkVec;

struct EffectWorkData {
    u8 pad_00[0xc];
    s16 field_0c;
    u8 pad_0e[0xa];
    s16 field_18;
    u16 field_1a;
    u8 pad_1c[0x1c];
    u32 field_38;
    EffectWorkVec field_3c;
    u8 pad_48[0x14];
    s16 field_5c;
    u8 pad_5e[0x8a];
};
s16 fn_1_72318(arg0)
struct fn_1_72318_EffectCar *arg0;
{
    f32 vec[3];
    struct EffectWorkData data;
    f32 v0, v1, v2;

    fn_1_867CC(arg0->field_18, vec);
    memset(&data, 0, sizeof(data));

    data.field_18 = arg0->field_18;
    data.field_0c = 0x25;
    data.field_38 = arg0->field_38;
    data.field_1a = 0xffff;
    lbl_8006DC6C(&arg0->field_b8);

    mathutil_mtxA_set_translate((Vec3 *)vec);

    {
        EffectWorkVec offset = {0.0f, 5.0f, 0.0f};

        data.field_3c = offset;
    }
    lbl_8006E1B0(&data.field_3c, &data.field_3c);

    data.field_5c = 0x100;
    return fn_1_59078(&data);
}
 


void fn_1_723E0(fn_1_723E0_EffectCar *car)
{
    Triple pos;
    EffectObject param;
    u16 count;
    f32 v;

    if (lbl_801A66A0 % 5 != 0) {
        return;
    }
    fn_1_862D4( car->id, (Triple *)(&pos));
    memset(&param, 0, sizeof(param));
    param.id = car->id;
    param.type = 0x27;
    param.view_mask = 0xFFFF;
    if (fn_1_58C4() >= 2 || car->id != camera_get_mode()) {
        count = 1;
    } else {
        count = 1;
    }
    while (count) {
        Vec3 a = {0.0f, 1.0f, 0.0f};
        Vec3 b = {0.0f, -0.07f, 0.0f};

        param.unk_94 = a;
        param.vel = b;
        param.scale = 0.0f;
        param.scale_target = 13.0f;
        v = 0.8f + (f32)(0.2f * (fn_1_584AC() / 32767.0f));
        param.color.x = 140.0f * v / 255.0f;
        param.color.y = 70.0f * v / 255.0f;
        param.color.z = 20.0f * (0.5f * (1.0f + v)) / 255.0f;
        fn_1_58F50(&param);
        count--;
    }
}
