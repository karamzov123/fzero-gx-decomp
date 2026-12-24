#ifndef GAME_MAIN_REL_PHYS_TYPES_H
#define GAME_MAIN_REL_PHYS_TYPES_H

// Record layouts of phys.c that more than one of its blocks needs (the noprologue blocks cannot
// see the file prologue, so each used to carry an identical private copy). Hand-owned (librarian).

#include "types.h"
#include "game/render_view.h"
#include "dolphin/gx/GXStruct.h"
#include "game/vec3.h"
#include "dol/av_model_archive.h"
#include "game/main_rel/car_types.h"
#include "rel/main_rel/background_curve.h"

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
extern void phys_print_info(PhysObj *base, s16 x, s16 y, Cb cb);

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
    f32 mtx[10][12];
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
    u8 tex_obj[0x20];
} PhysShadowBlock;

/* phys_shadow: the flag word and the block, one retail object. */
typedef struct PhysShadowState {
    u32 flags;
    PhysShadowBlock block;
} PhysShadowState;

#endif  // GAME_MAIN_REL_PHYS_TYPES_H
