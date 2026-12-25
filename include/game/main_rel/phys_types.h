#ifndef GAME_MAIN_REL_PHYS_TYPES_H
#define GAME_MAIN_REL_PHYS_TYPES_H

// Record layouts of phys.c that more than one of its blocks needs (the noprologue blocks cannot
// see the file prologue, so each used to carry an identical private copy). Hand-owned (librarian).

#include "types.h"
#include "dolphin/gx/GXTexObj.h"
#include "game/render_view.h"
#include "dolphin/gx/GXStruct.h"
#include "game/vec3.h"
#include "dol/av_model_archive.h"
#include "game/main_rel/car_types.h"
#include "rel/main_rel/background_curve.h"

/* Bits of a phys object's flags, named by the table phys_print_flags_at_obj prints. */
#define PHYS_NODISP (1ULL << 0)
#define PHYS_NOCALC (1ULL << 1)
#define PHYS_INFO (1ULL << 2)
#define PHYS_NOGRAVITY (1ULL << 3)
#define PHYS_NOCOLI_CAR (1ULL << 4)
#define PHYS_NOCOLI_STG (1ULL << 5)
#define PHYS_NOCOLI_PHYS (1ULL << 6)
#define PHYS_DISPVEC (1ULL << 7)
#define PHYS_NOAIR (1ULL << 8)
#define PHYS_INFCAR (1ULL << 9)
#define PHYS_CARHIT_VANISH (1ULL << 10)
#define PHYS_BY_COLIDATA (1ULL << 11)
#define PHYS_FLG_INFO (1ULL << 12)
#define PHYS_STOP (1ULL << 13)
#define PHYS_CHK_BYCOL (1ULL << 14)
#define PHYS_LAND (1ULL << 15)
#define PHYS_UPD_LOAD_NRM (1ULL << 16)
#define PHYS_ID_SECT_DISP (1ULL << 17)
#define PHYS_NOSENT (1ULL << 18)
#define PHYS_SENT (1ULL << 19)
#define PHYS_COLI_DISP (1ULL << 20)
#define PHYS_DISP_VELOCITY (1ULL << 21)
#define PHYS_DISP_NORMAL (1ULL << 22)
#define PHYS_NOCOLI_SENT (1ULL << 23)
#define PHYS_USE_TRNSL (1ULL << 24)
#define PHYS_OBEY_BG_OP (1ULL << 25)
#define PHYS_DIF_SECT_OK (1ULL << 26)
#define PHYS_STABLE (1ULL << 27)
#define PHYS_STAY (1ULL << 28)
#define PHYS_HIT_PHYS (1ULL << 29)
#define PHYS_HIT_STG (1ULL << 30)
#define PHYS_HIT_CAR (1ULL << 31)
#define PHYS_LAND2STAND (1ULL << 32)
#define PHYS_COLI_P_CAR (1ULL << 33)
#define PHYS_OUTOF_CLIP (1ULL << 34)
#define PHYS_GET (1ULL << 35)
#define PHYS_OBEY_STCOLI (1ULL << 36)
#define PHYS_USE_SHADOW (1ULL << 37)
#define PHYS_IGN_UPVEC (1ULL << 38)
#define PHYS_DMG_CAR (1ULL << 39)
#define PHYS_LATE_VANISH (1ULL << 40)
#define PHYS_RIVIVE (1ULL << 41)
#define PHYS_EFFECT (1ULL << 42)
#define PHYS_POST_BG (1ULL << 43)
#define PHYS_FLG2 (1ULL << 44)
#define PHYS_FLG1 (1ULL << 45)
#define PHYS_FLG0 (1ULL << 46)

/* A phys object's type, named by phys_type_names. */
enum {
    PHYS_TYPE_PYLON,
    PHYS_TYPE_FLAG0,
    PHYS_TYPE_ROCK,
    PHYS_TYPE_SROCK,
    PHYS_TYPE_COIN,
    PHYS_TYPE_ETANK,
};

/* PhysObj.shape, for collisions */
enum {
    PHYS_SHAPE_SPHERE,
    PHYS_SHAPE_CYLINDER,
};

/* One 0x1A8-byte entry of the six physics tables at phys_pylon_objs. Every phys.c view of it (the
 * collision, landing, hit and debug blocks) is this record. */
typedef struct PhysObj {
    struct AvModel *model;
    f32 alpha;
    s16 id;
    s16 type;
    s16 shape;
    s16 placed_object_index;
    s16 extra_placed_object_indices[4];
    f32 restitution;
    f32 mass;
    f32 static_friction;
    f32 kinetic_friction;
    f32 air_drag;
    Vec3 force;
    Vec3 accel;
    Vec3 vel;
    f32 speed;
    Vec3 pos;
    Vec3 prev_pos;
    Vec3 ang_vel;
    Vec3 rot;
    f32 radius;
    Vec3 local_hit_point;
    Vec3 home_pos;
    Vec3 home_normal;
    s32 home_sects[4];
    u32 vanish_delay;
    u32 vanish_start_time;
    f32 mtx[3][4];
    Vec3 scale;
    s32 sects[4];
    Vec3 stage_hit_pos;
    Vec3 stage_hit_normal;
    Vec3 normal;
    u8 pad_134[0x4];
    u64 flags;
    u32 coli_group_mask;
    void *hit_partner;
    u32 hit_car_mask;
    u32 stage_hit_time;
    u32 land_time;
    u32 age;
    u32 cleared_word;
    s32 curve_frame;
    BackgroundCurve *curves;
    Vec3 *curve_base_scale;
    Vec3 *curve_base_rot;
    Vec3 *curve_base_pos;
    Vec3 car_momentum_after_hit;
    u8 pad_17C[0x24];
    f32 cylinder_radius;
    f32 cylinder_height;
} PhysObj;

typedef struct {
    u8 pad[0x138];
    u64 flags;
} Obj;

typedef struct {
    u8 pad_0[0xA];
    s16 type;
    u8 pad_C[0xC];
    f32 restitution;
    f32 mass;
    f32 static_friction;
    f32 kinetic_friction;
    f32 air_drag;
} PhysDebugObj;


typedef struct {
    f32 x;
    f32 y;
    f32 z;
} PhysScreenPos;

/* Callees whose retail definitions live outside phys.c; one declaration for every block. */
typedef void (*Cb)(const char *, ...);
#include "dol/mem_util.h"
/* mathutil_mtxA_project_to_screen_culled takes (point, out, f32 scale) but phys.c's callers leave f1 alone, and mathutil_mtxA_from_mtxB (an
 * asm kernel reading the locked cache) takes nothing while its callers still pass r3/r4: both stay
 * unprototyped, as retail calls them. */
extern void mathutil_mtxA_project_to_screen_culled();
extern void mathutil_mtxA_from_mtxB();
extern void phys_print_info(PhysObj *obj, s16 x, s16 y, Cb print);

/* Retail holds the physics tables as separate scalars (phys_pylon_objs .. phys_etank_count: six {object array
 * pointer u32, entry count s16} pairs, then the 0x294-byte phys_shadow object) addressed off one base
 * register. The units that are not yet merged into the TU reach them through
 * these aggregate types. */
typedef struct PhysTableSlot {
    u32 objs;
    s16 count;
    u8 pad_6[0x2];
} PhysTableSlot;

typedef struct PhysTables {
    PhysTableSlot slot[6];
} PhysTables;

/* The 0x290-byte block behind the phys_shadow flag word. */
typedef struct PhysShadowBlock {
    Mtx mtx[10];
    s16 count;
    u8 pad_1E2[0x6];
    f32 light_top;
    f32 light_bottom;
    f32 light_left;
    f32 light_right;
    f32 light_near;
    f32 light_scale_s;
    f32 light_scale_t;
    f32 light_trans_s;
    f32 light_trans_t;
    RenderView view;
    GXTexObj tex_obj;
} PhysShadowBlock;

/* phys_shadow: the flag word and the block, one retail object. */
typedef struct PhysShadowState {
    u32 flags;
    PhysShadowBlock block;
} PhysShadowState;

#endif  // GAME_MAIN_REL_PHYS_TYPES_H
