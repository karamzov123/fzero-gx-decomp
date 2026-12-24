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


typedef struct CarHitRecord {
    u8 pad0[0x390];
    u32 flags;
    u8 pad394[0x26];
    s16 lod;
} CarHitRecord;

typedef struct CarFlagsRecord {
    u8 pad0[0x390];
    u32 flags;
} CarFlagsRecord;


typedef struct ColipPhysObj {
    u8 pad0[0x138];
    u64 flags;
    u8 pad140[0x30];
    Vec3 car_momentum_after_hit;
} ColipPhysObj;




#include "game/game_main.h"
extern f32 car_get_speed(int index);
extern s32 camera_is_sphere_visible(void *, f32);
extern void effect_car_spawn_smoke(EffectObject *car, Vec3 *dir, f32 energy);
extern void effect_car_spawn_thunder03();
extern void car_get_ground_normal(int, void *);
extern u32 car_get_flags(int index);
extern u32 car_get_surface_flags(int index);
extern void *car_get_data(s8 index);
extern void effect_car_spawn_repair();
extern void effect_car_update_wreck(EffectObject *car, void *ground_normal);
extern void effect_car_spawn_story_explosion(void *car, void *ground_normal);
extern void effect_car_spawn_explosion(EffectObject *self, void *ground_normal);
extern void effect_car_spawn_ufo_effects(void *car, void *ground_normal, u16 restart_timer);
extern void car_get_pos(int value, void *result);
extern void car_get_body_mtx(int index, void *mtx);
extern void sound_play_car_low_energy_se(s32 car, s32 counter);
extern void effect_car_spawn_belt(EffectObject *car);
extern CarProgress *car_get_progress(s32 index);
extern u32 coli_get_trigger_area_flags(void *pos, u32 mask);
extern void effect_car_spawn_leaves(EffectObject *car, void *unused, u32 count);
extern void effect_car_spawn_water_jump_ptcl();
extern void effect_car_spawn_water_smoke(EffectObject *car, void *ground_normal);
extern void effect_car_spawn_dirt(EffectObject *car);
extern u16 effect_rand15(void);
extern void sound_play_car_boost_se(s32 car, s32 use_common_se);
extern s32 camera_is_view_driving(u8);
extern s16 effect_car_spawn_hboard_plane(void *, void *, u8, f32);
extern void effect_car_spawn_thunder01(EffectObject *car_addr, void *ground_normal);
extern void effect_car_spawn_drift_ptcl(EffectObject *car, Vec3 *normal);
extern void effect_car_spawn_jump_ptcl();
extern void effect_car_spawn_spin_atk(EffectObject *car);
extern void bg_noise_set_level(f32 level);
extern void *car_get_body(int index);
extern void car_get_prev_pos(int, void *);
#ifdef __MWERKS__
extern void mathutil_vec_set_len(f32, void *, void *);
#else
extern void mathutil_vec_set_len(const f32 *src, f32 *dst, f32 length);
#define mathutil_vec_set_len(scale, src, dst) (mathutil_vec_set_len)((const f32 *)(src), (f32 *)(dst), (scale))
#endif
extern void sound_play_car_hit_se(s32 car, f32 intensity);
extern void effect_car_spawn_sparks(EffectObject *source, Vec3 *dir, f32 strength, f32 spread);
extern s16 effect_spawn_for_car(const void *source);
extern s16 camera_get_view_preset_id(u32 index);
extern void effect_car_spawn_hitmark2(Vec3 *hit_pos, Vec3 *vel, f32 size);
extern void sound_play_se_at_pos(u32 sound_id, void *pos);
#include "game/story_progress.h"

extern void effect_car_spawn_thunder02(EffectObject *src, void *ground_normal, f32 strength);
extern void effect_car_spawn_break_ball_bomb(EffectObject *car, void *ground_normal, u32 frames);
extern void effect_car_spawn_orange_hitmark2(EffectObject *car, f32 *axis, u32 frames, f32 size);
extern void effect_car_spawn_break_smoke(EffectObject *car, Vec3 *dir, u32 random_skip, f32 base_scale, f32 target_scale);
extern void *phys_get_obj(s16 type, s16 index);
extern s16 phys_get_obj_count(s16 type);
extern void sound_play_car_wall_hit_se(s32, f32);
extern void car_get_effect_pos(u32 index, Vec3 *out);
extern u8 car_get_camera_slot(int index);
extern s16 effect_spawn_for_car_pool2(void *source);
extern void mathutil_mtxA_rotate_y(s32);
extern void mathutil_mtxA_rotate_x(s32);
extern void mathutil_mtxA_rigid_inv_tf_vec(void *, void *);
extern void mathutil_mtxA_from_view_look_at_up(void *eye, void *up_vec, void *target);
extern u32 game_rand_seed;
#include "game/sound_slot.h"
extern s16 effect_car_spawn_ufo();
extern void effect_car_spawn_ufo_thunder02();
extern void effect_car_spawn_bomb_fire(EffectObject *car, Vec3 *vel, u32 count, f32 scale);
extern void effect_car_spawn_bomb_missiles(EffectObject *car, Vec3 *dir);
extern void effect_car_spawn_break_ptcl(void *car, void *dir, s32 count, u8 use_pool2);
extern void mathutil_mtxA_from_look_dir(void *position, void *up, void *dir);
extern void effect_car_spawn_spark_burst(EffectObject *source, Vec3 *dir, f32 strength, f32 spread);
extern void game_camera_set_shake(s16 index, s16 mode, s32 value, const f32 *delta);

char effect_car_str_effect_car_c[] = "effect_car.c";
s8 effect_car_unread_view_rows[0x60];

void effect_car_init(EffectObject *effect) {
    u8 *p;
    EffectObject entry;
    u32 n;
    s32 i;

    effect->view_count_mask = 0xffff;
{
    u8 *base;
    base = effect->user_data;
    effect->model = alloc_zeroed_from_heap(__OSCurrHeap, 0x300, effect_car_str_effect_car_c, 0xc7);
    car_get_pos(effect->car_index, &effect->pos);
    memset(&entry, 0, sizeof(entry));
    entry.car_index = effect->car_index;
    entry.type = 4;
    p = base;
}
    for (i = 0; i < 4; i++) {
        entry.user_data = p + 0x3b4;
        effect_spawn(&entry);
        p += 0x30;
    }
    n = camera_get_view_count();
    for (i = 0; i < n; i++) {
        effect_car_unread_view_rows[i * 24] = -1;
    }
}

// Frees the model buffer of the effect.
void effect_car_exit(EffectObject *effect) {
    alloc_free_to_heap(__OSCurrHeap, effect->model, effect_car_str_effect_car_c, 0xe2);
}
/* Clamp x to [lo, hi]. */
static inline f32 effect_car_clamp(f32 lo, f32 hi, f32 x) {
    return (x < lo) ? lo : ((x > hi) ? hi : x);
}
#define F32_AT(p, o) (*(f32 *)((u8 *)(p) + (o)))
#define U32_AT(p, o) (*(u32 *)((u8 *)(p) + (o)))
#define S16_AT(p, o) (*(s16 *)((u8 *)(p) + (o)))
static inline f32 effect_distance(const Vec3 *a, const Vec3 *b) {
    f32 dx = a->x;
    f32 dy = a->y;
    f32 dz = a->z;

    dx -= b->x;
    dy -= b->y;
    dz -= b->z;

    return mathutil_sqrt(mathutil_sum_of_sq_3(dx, dy, dz));
}

/* Distance from pos to the nearest view. */
static inline f32 effect_car_nearest_view_dist(const Vec3 *pos) {
    Vec3 view_pos;
    u32 count;
    u32 i;
    f32 min;

    count = camera_get_view_count();
    camera_get_view_pos(0, &view_pos);
    min = effect_distance(pos, &view_pos);
    for (i = 1; i < count; i++) {
        camera_get_view_pos(i, &view_pos);
        min = (min < effect_distance(pos, &view_pos)) ? min : effect_distance(pos, &view_pos);
    }
    return min;
}

void effect_car_update(EffectObject *effect) {
    EffectObject *car = effect;
    u32 flags;
    void *state;
    s16 id;
    CarBody *data;
    s16 lod;
    s32 is_wrecked;
    f32 distance;
    f32 speed;
    f32 a;
    s32 divisor;
    u32 bits;
    u32 mask;
    f32 intensity;
    Vec3 car_pos;
    Vec3 prev_pos;
    Vec3 velocity;
    Vec3 ground_normal;
    Vec3 forward;
    f32 side[3];
    Vec3 backward;

    id = effect->car_index;
    data = effect->user_data;
    is_wrecked = 0;
    state = car_get_data(id);
    lod = S16_AT(state,0x3ba);
    car_get_pos(id, &car_pos);
    distance = effect_car_nearest_view_dist(&car_pos);
    prev_pos = car->pos;
    velocity.x = car_pos.x - prev_pos.x;
    velocity.y = car_pos.y - prev_pos.y;
    velocity.z = car_pos.z - prev_pos.z;
    flags = car_get_flags(id);
    speed = car_get_speed(id);
    car_get_body_mtx(id,effect->mtx);
    mathutil_mtxA_from_mtx(effect->mtx);
    mathutil_mtxA_tf_vec_xyz(&forward,0.0f,0.0f,-1.0f);
    car_get_ground_normal(effect->car_index,&ground_normal);
    mathutil_vec_cross_prod((Vec3 *)&forward, (Vec3 *)&ground_normal, (Vec3 *)side);
    mathutil_vec_normalize_len(side);
    car->pos = car_pos;
    car->vel = velocity;
    effect->drag = distance;
    a = data->energy;
    if (a < 25.0f) {
        divisor = 30;
        if (a < 15.0f) divisor = 15;
        sound_play_car_low_energy_se(data->index,game_frame_count % divisor);
    }
    if (data->restart_timer) {
#if VERSION == VERSION_JPN
        sound_play_se_at_pos(0xa9092e00, &effect->pos);
#else
        if (!(game_total_frame_count & 0xf)) sound_se_play(0xa9092e00);
#endif
        effect_car_spawn_ufo_effects(effect,&ground_normal,data->restart_timer);
        if (data->restart_timer < 180) return;
    }
    if (!camera_is_sphere_visible(&car_pos,8.0f) && data->camera_slot == -1) return;
    if (flags & 0x80) is_wrecked = 1;
    if (is_wrecked) {
        if (flags & 0x40000000) effect_car_spawn_explosion(effect,&ground_normal);
        if (data->flags2 & 0x100) effect_car_spawn_explosion(effect,&ground_normal);
        if (mode_current == 9) effect_car_spawn_story_explosion(effect,&ground_normal);
        if (effect->rot_vel.y) effect->rot_vel.y--;
        effect_car_update_wreck(effect,&ground_normal);
        return;
    }
    U32_AT(state,0x390) &= ~0x200000;
    U32_AT(state,0x390) &= ~0x1000000;
    effect->rot_vel.y = 0;
    effect->per_type_state = 0;
    if (lod >= 5 && data->camera_slot == -1) return;
    if (data->energy < 25.0f && !is_wrecked) effect_car_spawn_smoke(effect,&ground_normal,data->energy);
    if ((car_get_surface_flags(id) >> 27) & 1) {
        if ((effect->flags >> 18) & 1) {
            effect_car_spawn_repair(effect,data->energy);
            effect_car_spawn_thunder03(effect,&ground_normal,data->energy);
            effect->flags &= ~0x40000;
        }
    } else {
        effect->flags |= 0x40000;
    }
    if (lod >= 3 && !(flags & 0x20) && data->camera_slot == -1) return;
    mask = flags & 0x20;
    if (mask && !is_wrecked) effect_car_spawn_belt(effect);
    if (!(flags & 2)) {
        if (effect->per_type_int) effect->per_type_int--;
    } else if (effect->per_type_int < 150.0f) {
        if (game_frame_count & 1) effect->per_type_int++;
    }
    if (current_background.index == 10) {
        a = PPC_FABS(F32_AT(car_get_progress(id),0x108));
        intensity = effect_car_clamp(0.0f, 10.0f, (f32)((a / 2.0f)) - 8.0f);
        bits = coli_get_trigger_area_flags(&effect->pos,0x1f8);
        if (bits & 8) effect_car_spawn_leaves(effect, &ground_normal,16);
        else if (bits & 16) effect_car_spawn_leaves(effect, &ground_normal,8);
        else if (bits & 32) effect_car_spawn_leaves(effect, &ground_normal,4);
        else if (bits & 64) effect_car_spawn_leaves(effect, &ground_normal,(s32)intensity);
        else if (bits & 128) effect_car_spawn_leaves(effect, &ground_normal,(s32)intensity);
        else if (bits & 256) effect_car_spawn_leaves(effect, &ground_normal,(s32)intensity);
    }
    if (current_background.index == 4) {
        car_get_progress(id);
        if (coli_get_trigger_area_flags(&effect->pos,1) & 1) {
            effect_car_spawn_water_jump_ptcl(effect,side);
            if (id != camera_get_current_view_car() || camera_get_view_count() != 0) effect_car_spawn_water_smoke(effect,&ground_normal);
        }
    }
    if ((car_get_surface_flags(id) >> 29) & 1) effect_car_spawn_dirt(effect);
    if (lod >= 2 && (effect_rand15() % 2) && data->camera_slot == -1) return;
    if ((flags & 0x400000) && !is_wrecked) {
        effect->per_type_int = 150.0f * (0.125f + (f32)(0.125f * (effect_rand15() / 32767.0f)));
        sound_play_car_boost_se(id,1);
    }
    if ((flags & 0x40) && !is_wrecked) {
        effect->per_type_int = 150.0f * (0.125f + (f32)(0.125f * (effect_rand15() / 32767.0f)));
        sound_play_car_boost_se(id,0);
        backward.x = -forward.x;
        backward.y = -forward.y;
        backward.z = -forward.z;
        if (id == camera_get_current_view_car() && camera_get_view_count() == 1 && camera_is_view_driving(0))
            effect_car_spawn_hboard_plane(effect,&backward,0,0.0f);
    }
    if (mask && !is_wrecked && effect->per_type_int) effect_car_spawn_thunder01(effect,&ground_normal);
    if (!is_wrecked) effect_car_spawn_drift_ptcl(effect,(Vec3 *)side);
    if (flags & 0x10) {
        effect->rot_vel.x = effect_car_clamp(0.0f, 30.0f, (20.0f * speed) / 1200.0f);
    }
    if (effect->rot_vel.x > 0) {
        effect->rot_vel.x--;
        effect_car_spawn_jump_ptcl(effect,side);
    }
    if ((flags & 8) || (flags & 0x20000)) {
        if ((effect->flags >> 13) & 1) effect_car_spawn_spin_atk(effect);
        effect->flags &= ~0x2000;
    } else effect->flags |= 0x2000;
    if (flags & 0x800000) bg_noise_set_level(0.15f);
}
#undef F32_AT
#undef U32_AT
#undef S16_AT
#undef DISTANCE
#undef F32_AT
#undef U32_AT
#undef S16_AT
#undef DISTANCE
// Stub function that immediately returns.
void effect_car_draw(void *effect) {
}

#define CLAMP(x, lo, hi) ((x) < (lo) ? (lo) : (x) > (hi) ? (hi) : (x))

/* removes t's part along the normal n */
static inline void effect_car_vec_remove_normal_part(Vec3 *t, Vec3 *n) {
    f32 d = -mathutil_vec_dot_prod((Vec3 *)t, (Vec3 *)n);

    t->x = t->x + d * n->x;
    t->y = t->y + d * n->y;
    t->z = t->z + d * n->z;
}

/* is a longer than b? */
static inline s32 effect_car_vec_is_longer(Vec3 *a, Vec3 *b) {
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

void effect_car_spawn_car_hit(s8 a, s8 b) {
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
    CarBody *pa;
    CarBody *pb;
    CarHitRecord *carA;
    CarHitRecord *carB;
    f32 speed_sq;
    f32 intensity;
    f32 spread;
    f32 scale;
    f32 k;
    s32 effectType;
    s32 id;

    pa = car_get_body(a);
    pb = car_get_body(b);
    carA = car_get_data(a);
    carB = car_get_data(b);
    {
        s32 lod = carA->lod;
        if (carA->flags & 0x1000000) return;
        if (carB->flags & 0x1000000) return;
        if (lod >= 3 && pa->camera_slot == -1) return;
    }

    memset(&effect, 0, sizeof(effect));
    effect.view_count_mask = 0xffff;
    effect.color.x = 255.0f;
    effect.color.y = 102.0f;
    effect.color.z = 0.0f;
    car_get_pos(a, &posA);
    car_get_pos(b, &posB);
    car_get_prev_pos(a, &prevA);
    car_get_prev_pos(b, &prevB);
    car_get_body_mtx(a, matA);
    car_get_body_mtx(b, matB);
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
    mathutil_vec_normalize_len(&dir);
    car_get_ground_normal(a, &upA);
    car_get_ground_normal(b, &upB);
    upA.x += 0.8 * dir.x;
    upA.y += 0.8 * dir.y;
    upA.z += 0.8 * dir.z;
    upB.x -= 0.8 * dir.x;
    upB.y -= 0.8 * dir.y;
    upB.z -= 0.8 * dir.z;
    mathutil_vec_set_len(1.6f, &dir, &dir);
    speed_sq = mathutil_vec_dot_prod((Vec3 *)&rel, (Vec3 *)&rel);
    posA.x += dir.x;
    posA.y += dir.y;
    posA.z += dir.z;
    speed_sq = 3.0f * speed_sq;
    intensity = CLAMP(speed_sq, 0.01f, 0.6f);
    id = a;
    sound_play_car_hit_se(id, intensity);
    effect.pos = posA;
    effect.vel = velA;
    effect.car_index = a;
    mathutil_mtx_copy(matA, effect.mtx);
    effect_car_spawn_sparks((EffectObject *)&effect, (Vec3 *)&upA, 0.3 * intensity, 0.7f);
    posB.x -= dir.x;
    posB.y -= dir.y;
    posB.z -= dir.z;
    effect.pos = posB;
    effect.vel = velB;
    effect.car_index = b;
    mathutil_mtx_copy(matB, effect.mtx);
    effect_car_spawn_sparks((EffectObject *)&effect, (Vec3 *)&upB, 0.3 * intensity, 0.7f);
    if (intensity <= 0.2f) return;

    for (effectType = 1; effectType < 2; effectType++) {
        memset(&effect, 0, sizeof(effect));
        if (effect_car_vec_is_longer(&velA, &velB)) {
            id = a;
        } else {
            id = b;
        }
        effect.car_index = id;
        effect.type = 5;
        effect.view_count_mask = 1;
        if (effectType == 2) {
            effect.flags |= 0x8000;
        } else {
            effect.flags |= 0x10000;
        }
        effect.pos = posA;
        scale = 0.7f + 0.4f * (effect_rand15() / 32767.0f);
        effect.vel.x = velA.x * scale;
        effect.vel.y = velA.y * scale;
        effect.vel.z = velA.z * scale;
        spread = 0.1f * mathutil_sqrt(mathutil_sum_of_sq_3(velA.x, velA.y, velA.z));
        effect.vel.x += spread * (effect_rand15() / 32767.0f - 0.5f);
        effect.vel.y += spread * (effect_rand15() / 32767.0f - 0.5f);
        effect.vel.z += spread * (effect_rand15() / 32767.0f - 0.5f);
        effect_car_vec_remove_normal_part(&effect.vel, &upA);
        effect.per_type_vec_a = posB;
        effect.per_type_vec_b.x = 1.5f * velB.x;
        effect.per_type_vec_b.y = 1.5f * velB.y;
        effect.per_type_vec_b.z = 1.5f * velB.z;
        spread = 2.0 * mathutil_sqrt(mathutil_sum_of_sq_3(effect.per_type_vec_b.x, effect.per_type_vec_b.y, effect.per_type_vec_b.z));
        effect.per_type_vec_b.x += spread * (effect_rand15() / 32767.0f - 0.5f);
        effect.per_type_vec_b.y += spread * (effect_rand15() / 32767.0f - 0.5f);
        effect.per_type_vec_b.z += spread * (effect_rand15() / 32767.0f - 0.5f);
        {
            f32 shade = 0.8f + 0.2f * (effect_rand15() / 32767.0f);
            effect.color.x = (255.0f * (0.5f * (1.0f + shade))) / 255.0f;
            effect.color.y = (85.0f * shade) / 255.0f;
            effect.color.z = 0.0f;
        }
        effect.dir.x = upA.x + 0.4f * (effect_rand15() / 32767.0f - 0.5f);
        effect.dir.y = upA.y + 0.4f * (effect_rand15() / 32767.0f - 0.5f);
        effect.dir.z = upA.z + 0.4f * (effect_rand15() / 32767.0f - 0.5f);
        mathutil_vec_normalize_len(&effect.dir);
        effect.per_type_short_a = 24;
        effect_spawn_for_car(&effect);
    }
    if (speed_sq <= 0.5f) return;
    if (camera_get_view_preset_id((u8)pa->camera_slot) == 0) return;
    if (camera_get_view_preset_id((u8)pb->camera_slot) == 0) return;
    k = CLAMP(speed_sq / 4.0f, 0.1f, 1.0f);
    effect_car_spawn_hitmark2((Vec3 *)&posA, (Vec3 *)&velA, k);
    effect_car_spawn_hitmark2((Vec3 *)&posB, (Vec3 *)&velB, k);
}
#undef CLAMP

void effect_car_spawn_mine_hit(s32 id, Vec3 *pos, Vec3 *up, f32 scale) {
    static const Vec3 zero = { 0.0f, 0.0f, 0.0f };
    EffectObject effect;
    u32 mtx[12];
    Vec3 carPos;
    Vec3 prev;
    Vec3 vel;
    Vec3 normal;
    f32 spread;

    sound_play_se_at_pos(0xA9092F00, pos);
    memset(&effect, 0, sizeof(effect));
    car_get_body_mtx(id, mtx);
    car_get_pos(id, &carPos);
    car_get_ground_normal(id, &normal);
    car_get_prev_pos(id, &prev);
    psvec_sub(&carPos, &prev, &vel);
    effect.pos = *pos;
    effect.vel = vel;
    effect.user_data = car_get_body(id);
    effect.car_index = id;
    mathutil_mtx_copy(mtx, effect.mtx);
    effect.color.x = 255.0f;
    effect.color.y = 102.0f;
    effect.color.z = 0.0f;
    effect_car_spawn_sparks((EffectObject *)&effect, (Vec3 *)up, scale, 0.7f);
    effect_car_spawn_sparks((EffectObject *)&effect, (Vec3 *)up, scale, 0.7f);
    effect_car_spawn_sparks((EffectObject *)&effect, (Vec3 *)up, scale, 0.7f);
    effect_car_spawn_thunder02((EffectObject *)&effect, &normal, 100.0f);
    effect_car_spawn_thunder02((EffectObject *)&effect, &normal, 100.0f);
    effect_car_spawn_thunder02((EffectObject *)&effect, &normal, 100.0f);
    effect_car_spawn_thunder02((EffectObject *)&effect, &normal, 100.0f);
    effect.vel = zero;
    effect_car_spawn_break_ball_bomb((EffectObject *)&effect, &normal, 38);
    effect_car_spawn_orange_hitmark2((EffectObject *)&effect, (f32 *)&normal, 22, 3.5f);
    effect_car_spawn_orange_hitmark2((EffectObject *)&effect, (f32 *)&normal, 22, 3.5f);
    effect_car_spawn_break_smoke((EffectObject *)&effect, (Vec3 *)&normal, 0, 0.1f, 30.0f);

    memset(&effect, 0, sizeof(effect));
    effect.car_index = id;
    effect.type = 5;
    effect.view_count_mask = 1;
    effect.flags |= 0x10000;
    effect.pos = *pos;
    {
        f32 s = 0.7f + 0.4f * (effect_rand15() / 32767.0f);
        Vec3 *t = &effect.vel;
        t->x = vel.x * s;
        t->y = vel.y * s;
        t->z = vel.z * s;
    }
    spread = 0.1f * mathutil_sqrt(mathutil_sum_of_sq_3(vel.x, vel.y, vel.z));
    effect.vel.x += spread * (effect_rand15() / 32767.0f - 0.5f);
    effect.vel.y += spread * (effect_rand15() / 32767.0f - 0.5f);
    effect.vel.z += spread * (effect_rand15() / 32767.0f - 0.5f);
    {
        f32 d = mathutil_vec_dot_prod((Vec3 *)&effect.vel, (Vec3 *)&normal);
        d = 23.0f - d;
        effect.vel.x = effect.vel.x + d * normal.x;
        effect.vel.y = effect.vel.y + d * normal.y;
        effect.vel.z = effect.vel.z + d * normal.z;
    }
    effect.per_type_vec_a = carPos;
    effect.per_type_vec_b.x = 1.5f * vel.x;
    effect.per_type_vec_b.y = 1.5f * vel.y;
    effect.per_type_vec_b.z = 1.5f * vel.z;
    spread = 2.0 * mathutil_sqrt(mathutil_sum_of_sq_3(effect.per_type_vec_b.x, effect.per_type_vec_b.y, effect.per_type_vec_b.z));
    effect.per_type_vec_b.x += spread * (effect_rand15() / 32767.0f - 0.5f);
    effect.per_type_vec_b.y += spread * (effect_rand15() / 32767.0f - 0.5f);
    effect.per_type_vec_b.z += spread * (effect_rand15() / 32767.0f - 0.5f);
    {
        f32 shade = 0.8f + 0.2f * (effect_rand15() / 32767.0f);
        effect.color.x = (255.0f * (0.5f * (1.0f + shade))) / 255.0f;
        effect.color.y = (85.0f * shade) / 255.0f;
        effect.color.z = 0.0f;
    }
    effect.dir.x = normal.x + 0.4f * (effect_rand15() / 32767.0f - 0.5f);
    effect.dir.y = normal.y + 0.4f * (effect_rand15() / 32767.0f - 0.5f);
    effect.dir.z = normal.z + 0.4f * (effect_rand15() / 32767.0f - 0.5f);
    mathutil_vec_normalize_len(&effect.dir);
    effect.per_type_short_a = 24;
    effect_spawn_for_car(&effect);

    memset(&effect, 0, sizeof(effect));
    effect.car_index = id;
    effect.type = 38;
    effect.view_count_mask = 1;
    effect.timer = 60;
    mathutil_mtxA_set_3x3(mtx);
    {
        f32 z, y, x;
        x = carPos.x;
        y = carPos.y;
        z = carPos.z;
        mtx_set_translate((void *)LC_BASE, x, y, z);
    }
    mathutil_mtxA_rigid_inv_tf_point(pos, &effect.per_type_vec_a);
    effect.scale_target = scale;
    effect_spawn_for_car(&effect);

    if (scale <= 0.1f) {
        return;
    }
    {
        f32 k = effect_car_clamp(0.1f, 1.0f, scale);
        if (camera_get_view_preset_id((u8)((CarBody *)car_get_body(id))->camera_slot) != 0) {
            effect_car_spawn_hitmark2((Vec3 *)&carPos, (Vec3 *)&vel, k);
        }
    }
}
void effect_car_colip_init(EffectObject *effect) {
    effect->view_count_mask = 0xffff;
}
typedef struct ColipSource {
    u8 pad0[0x18];
    Vec3 pos;
    Vec3 normal;
} ColipSource;


static inline f32 effect_car_vec_dist(Vec3 *a, Vec3 *b) {
    return mathutil_sqrt(mathutil_vec_distance_sq((Vec3 *)a, (Vec3 *)b));
}

static inline f32 effect_car_colip_nearest_view_dist(Vec3 *pos) {
    Vec3 cam;
    u32 count;
    u32 i;
    f32 d;
    count = camera_get_view_count();
    camera_get_view_pos(0, &cam);
    d = effect_car_vec_dist(pos, &cam);
    for (i = 1; i < count; i++) {
        camera_get_view_pos(i, &cam);
        d = d < effect_car_vec_dist(pos, &cam) ? d : effect_car_vec_dist(pos, &cam);
    }
    return d;
}

void effect_car_colip_update(EffectObject *effect) {
    EffectObject thunder;
    EffectObject spark;
    EffectObject trail;
    Vec3 normal;
    Vec3 prev;
    Vec3 delta;
    Vec3 carPos;
    Vec3 up;
    ColipSource *source;
    f32 minDist;
    f32 speed;
    f32 power;
    f32 k;
    s32 n;

    source = effect->user_data;
    if (source == NULL) {
        return;
    }
    if (((CarFlagsRecord *)car_get_data(effect->car_index))->flags & 0x1000000) {
        return;
    }
    prev = effect->pos;
    effect->pos = source->pos;
    minDist = effect_car_colip_nearest_view_dist(&effect->pos);
    if (minDist > 60.0f) {
        return;
    }
    if (car_get_flags(effect->car_index) & 0x1000000) {
        return;
    }
    normal = source->normal;
    power = 4.0f * mathutil_vec_normalize_len(&normal);
    delta.x = effect->pos.x - prev.x;
    delta.y = effect->pos.y - prev.y;
    delta.z = effect->pos.z - prev.z;
    speed = mathutil_sqrt(mathutil_sum_of_sq_3(delta.x, delta.y, delta.z));

    if (effect->per_type_state & 1) {
        s32 stop = 0;
        if (effect->per_type_int != 0) {
            effect->per_type_int--;
            if (power <= 1.1920929e-07f) {
                stop = 1;
            }
        } else if (power < 0.1f || speed < 1.0f) {
            stop = 1;
        }
        if (stop) {
            effect->per_type_state &= ~3;
        }
    } else {
        if (effect->per_type_int != 0) {
            effect->per_type_int--;
        }
        if (power > 0.0f && speed > 0.0f && (car_get_flags(effect->car_index) & 0x800000)) {
            if (effect->per_type_int == 0) {
                effect->per_type_state |= 3;
            } else {
                effect->per_type_state |= 1;
            }
            effect->per_type_int = 30;
        } else if (speed > 0.0f) {
            s16 index;
            s16 type;
            for (type = 0; type < 6; type++) {
                for (index = 0; index < phys_get_obj_count(type); index++) {
                    if (((ColipPhysObj *)phys_get_obj(type, index))->flags & 0x40000000000ULL) {
                        normal = ((ColipPhysObj *)phys_get_obj(type, index))->car_momentum_after_hit;
                        power = 4.0f * mathutil_vec_normalize_len(&normal);
                        if (effect->per_type_int == 0) {
                            effect->per_type_state |= 3;
                        } else {
                            effect->per_type_state |= 1;
                        }
                        effect->per_type_int = 30;
                        ((ColipPhysObj *)phys_get_obj(type, index))->flags &= ~0x40000000000ULL;
                        break;
                    }
                }
            }
        }
    }

    if (effect->per_type_state & 1) {
        car_get_pos(effect->car_index, &carPos);
        memset(&thunder, 0, sizeof(thunder));
        thunder.car_index = effect->car_index;
        thunder.type = 5;
        thunder.view_count_mask = 1;
        thunder.flags |= 0x8000;
        if (effect->per_type_state & 2) {
            n = (effect_rand15() & 1) + 3;
            effect->per_type_state &= ~2;
        } else {
            n = 1;
        }
        for (; n > 0; n--) {
            f32 scale;
            f32 spread;
            thunder.pos = effect->pos;
            scale = 0.7f + 0.4f * (effect_rand15() / 32767.0f);
            thunder.vel.x = delta.x * scale;
            thunder.vel.y = delta.y * scale;
            thunder.vel.z = delta.z * scale;
            thunder.vel.x += 0.1f * speed * (effect_rand15() / 32767.0f - 0.5f);
            thunder.vel.y += 0.1f * speed * (effect_rand15() / 32767.0f - 0.5f);
            thunder.vel.z += 0.1f * speed * (effect_rand15() / 32767.0f - 0.5f);
            effect_car_vec_remove_normal_part(&thunder.vel, &normal);
            thunder.per_type_vec_a.x = 0.5f * (thunder.pos.x + carPos.x);
            thunder.per_type_vec_a.y = 0.5f * (thunder.pos.y + carPos.y);
            thunder.per_type_vec_a.z = 0.5f * (thunder.pos.z + carPos.z);
            thunder.per_type_vec_b.x = 1.5f * delta.x;
            thunder.per_type_vec_b.y = 1.5f * delta.y;
            thunder.per_type_vec_b.z = 1.5f * delta.z;
            spread = mathutil_sqrt(mathutil_sum_of_sq_3(thunder.per_type_vec_b.x, thunder.per_type_vec_b.y, thunder.per_type_vec_b.z));
            thunder.per_type_vec_b.x += spread * (effect_rand15() / 32767.0f - 0.5f);
            thunder.per_type_vec_b.y += spread * (effect_rand15() / 32767.0f - 0.5f);
            thunder.per_type_vec_b.z += spread * (effect_rand15() / 32767.0f - 0.5f);
            {
                f32 shade = 0.8f + 0.2f * (effect_rand15() / 32767.0f);
                thunder.color.x = (255.0f * (0.5f * (1.0f + shade))) / 255.0f;
                thunder.color.y = (85.0f * shade) / 255.0f;
                thunder.color.z = 0.0f;
            }
            thunder.dir.x = normal.x + 0.4f * (effect_rand15() / 32767.0f - 0.5f);
            thunder.dir.y = normal.y + 0.4f * (effect_rand15() / 32767.0f - 0.5f);
            thunder.dir.z = normal.z + 0.4f * (effect_rand15() / 32767.0f - 0.5f);
            mathutil_vec_normalize_len(&thunder.dir);
            thunder.per_type_short_a = 24;
            effect_spawn_for_car(&thunder);
        }
    }

    if (power > 0.0f && speed > 0.0f) {
        f32 push;
        f32 width;
        memset(&spark, 0, sizeof(spark));
        spark.view_count_mask = 0xffff;
        spark.car_index = effect->car_index;
        car_get_body_mtx(spark.car_index, spark.mtx);
        spark.color.x = 136.0f;
        spark.color.y = 136.0f;
        spark.color.z = 0.0f;
        k = 0.03f * (power * speed);
        spark.pos = effect->pos;
        spark.vel = delta;
        effect_car_vec_remove_normal_part(&spark.vel, &normal);
        push = k < 0.0f ? 0.0f : k > 0.5f ? 0.5f : k;
        spark.vel.x = spark.vel.x + push * normal.x;
        spark.vel.y = spark.vel.y + push * normal.y;
        spark.vel.z = spark.vel.z + push * normal.z;
        width = k < 0.01f ? 0.01f : k > 0.4f ? 0.4f : k;
        mathutil_mtxA_from_mtx(spark.mtx);
        mathutil_mtxA_tf_vec_xyz(&up, 0.0f, 1.0f, 0.0f);
        up.x += 0.5 * normal.x;
        up.y += 0.5 * normal.y;
        up.z += 0.5 * normal.z;
        effect_car_spawn_sparks((EffectObject *)&spark, (Vec3 *)&up, width, 0.7f);
    }

    if (power > 0.5f && speed > 0.5f && (car_get_flags(effect->car_index) & 0x800000)) {
        f32 s = power / 4.0f;
        s = s < 0.5f ? 0.5f : s > 1.0f ? 1.0f : s;
        if (camera_get_view_preset_id((u8)((CarBody *)car_get_body(effect->car_index))->camera_slot) != 0) {
            effect_car_spawn_hitmark2((Vec3 *)&effect->pos, (Vec3 *)&delta, s);
        }
    }

    if (car_get_flags(effect->car_index) & 0x800000) {
        sound_play_car_wall_hit_se(effect->car_index, power);
    }

    if (power > 0.3f && speed > 0.3f && (car_get_flags(effect->car_index) & 0x800000)) {
        memset(&trail, 0, sizeof(trail));
        trail.view_count_mask = 1;
        trail.car_index = effect->car_index;
        car_get_body_mtx(trail.car_index, trail.mtx);
        trail.pos = effect->pos;
        trail.vel = delta;
    }
}

void effect_car_spawn_thunder01(EffectObject *car_addr, void *ground_normal) {
    EffectObject *car = car_addr;
    CarBody *body;
    s32 view_count;
    CarCorner *wheel;
    s32 i;
    f32 brightness;
    s32 count;
    u32 car_index;
    u32 body_mtx[12];
    EffectObject effect;
    s32 camera_count;
    Vec3 *normal = (Vec3 *)ground_normal;
    f32 z, factor, clamp, speed;
    f32 dot;
    f32 tz, ty, tx;
    mathutil_mtx_copy(car->mtx, &body_mtx);
    body = (CarBody *)car->user_data;
    car_get_data((s8)car->car_index);
    camera_count = camera_get_view_count();
    view_count = camera_count;
    switch (camera_count) {
    case 1:
        if (body->camera_slot == -1) {
            if (game_frame_count % 3 != 0) return;
        } else {
            if (game_frame_count % 3 == 0) return;
        }
        break;
    case 2:
        if (game_frame_count & 1) return;
        break;
    case 3:
    case 4:
        count = 0;
        for (i = 0; (car_index = i) <= camera_get_view_count(); i++) {
            if (car_get_flags(car_index) & 0x20) count++;
        }
        switch (count) {
        case 4:
            if (game_frame_count % 15 != 0) return;
            break;
        case 3:
            if (game_frame_count % 10 != 0) return;
            break;
        case 2:
            if (game_frame_count % 5 != 0) return;
            break;
        default:
            if (game_frame_count % 5 != 0) return;
            break;
        }
        break;
    default:
        if (body->camera_slot == -1) {
            if (game_frame_count % 3 != 0) return;
        } else {
            if (game_frame_count % 3 == 0) return;
        }
        break;
    }
    wheel = (CarCorner *)((u8 *)body + 0x244);
    memset(&effect, 0, sizeof(effect));
    effect.car_index = car->car_index;
    effect.type = 5;
    effect.view_count_mask = 0xffff;
    effect.drag = car->drag;
    brightness = 0.8f + (0.2f * (effect_rand15() / 32767.0f));
    z = 0.5f * (1.0f + brightness);
    effect.color.x = (128.0f * brightness) / 255.0f;
    effect.color.y = (224.0f * brightness) / 255.0f;
    effect.color.z = (255.0f * z) / 255.0f;
    effect.dir.x = normal->x + (0.4f * (effect_rand15() / 32767.0f - 0.5f));
    effect.dir.y = normal->y + (0.4f * (effect_rand15() / 32767.0f - 0.5f));
    effect.dir.z = normal->z + (0.4f * (effect_rand15() / 32767.0f - 0.5f));
    mathutil_vec_normalize_len(&effect.dir);
    effect.per_type_short_a = 0x12;
    if (!camera_is_sphere_visible(&car->pos, 8.0f)) return;
    mathutil_mtxA_set_3x3(&body_mtx);
    mathutil_mtxA_set_translate(&car->pos);
    count = 4;
    do {
        if (!(wheel->flags & 2)) {
            effect.pos = wheel->contact;
            mathutil_mtxA_rigid_inv_tf_point(&effect.pos, &effect.pos);
            effect.pos.x *= 2.0;
            if (body->camera_slot != -1 &&
                camera_is_view_driving(body->camera_slot) &&
                camera_get_view_preset_id((u8)body->camera_slot) == 0) {
                effect.pos.x *= 1.5f;
                effect.pos.z -= 1.0f;
            }
            mathutil_mtxA_tf_point(&effect.pos, &effect.pos);
            factor = 0.7f + (0.4f * (effect_rand15() / 32767.0f));
            effect.vel.x = car->vel.x * factor;
            effect.vel.y = car->vel.y * factor;
            effect.vel.z = car->vel.z * factor;
            dot = effect.vel.x * normal->x;
            dot = PPC_FMADDS(effect.vel.y, normal->y, dot);
            dot = PPC_FMADDS(effect.vel.z, normal->z, dot);
            dot = -dot;
            effect.vel.x += (dot * normal->x);
            effect.vel.y += (dot * normal->y);
            effect.vel.z += (dot * normal->z);
            if (effect_rand15() % 3 == 0) {
                factor = 0.4f + (0.3f * (effect_rand15() / 32767.0f));
                speed = body->speed / 500.0f - 0.2f;
                clamp = speed < 0.0f ? 0.0f : speed > 1.0f ? 1.0f : speed;
                factor *= clamp;
                effect.vel.x += (factor * normal->x);
                effect.vel.y += (factor * normal->y);
                effect.vel.z += (factor * normal->z);
            }
            effect.pos.x -= effect.vel.x;
            effect.pos.y -= effect.vel.y;
            effect.pos.z -= effect.vel.z;
            effect.per_type_vec_a.x = 0.5f * (effect.pos.x + car->pos.x);
            effect.per_type_vec_a.y = 0.3f + (0.5f * (effect.pos.y + car->pos.y));
            effect.per_type_vec_a.z = 0.5f * (effect.pos.z + car->pos.z);
            tx = 1.5f * car->vel.x;
            effect.per_type_vec_b.x = tx;
            ty = 1.5f * car->vel.y;
            effect.per_type_vec_b.y = ty;
            tz = 1.5f * car->vel.z;
            effect.per_type_vec_b.z = tz;
            brightness = mathutil_sqrt(mathutil_sum_of_sq_3(tx, ty, tz));
            effect.per_type_vec_b.x += (brightness * (effect_rand15() / 32767.0f - 0.5f));
            effect.per_type_vec_b.y += (brightness * (effect_rand15() / 32767.0f - 0.5f));
            effect.per_type_vec_b.z += (brightness * (effect_rand15() / 32767.0f - 0.5f));
            effect_spawn_for_car(&effect);
        }
        wheel++;
    } while (--count > 0);
}
#undef CARF
#undef CARF
#define CLAMP(x, lo, hi) ((x) < (lo) ? (lo) : (x) > (hi) ? (hi) : (x))
/* Sparks along the side walls a machine scrapes: one burst per frame, spread along each corner's last movement.
 * F-Zero AX has the same function (main.dol 80043260, read as evidence only), statement for statement. */
void effect_car_spawn_drift_ptcl(EffectObject *car, Vec3 *normal) {
    s32 flip;
    CarBody *body;
    CarCorner *corner;
    s32 n;
    s32 i;
    s32 count;
    f32 length;
    f32 power;
    f32 rest;
    f32 t;
    f32 u;
    f32 k;
    u32 flags;
    register f32 dz;
    register f32 dy;
    register f32 dx;
    register f32 nx;
    register f32 nz;
    register f32 ny;
    register f32 dot;
    f32 color;
    f32 size;
    f32 spread = 0.8f;
    f32 step = 1.0f;
    f32 total;
    EffectObject effect;
    f32 mtx[3][4];
    Vec3 delta;
    Vec3 end;
    Vec3 start;
    Vec3 *d = &delta;

    total = 0.0f;
    mathutil_mtx_copy(car->mtx, mtx);
    body = car->user_data;
    effect.view_count_mask = 0;
    corner = &body->corners[0];
    if (camera_get_view_count() >= 2 || body->camera_slot == -1) {
        if (game_frame_count % 5 != 0) return;
    }
    for (n = 4; n > 0; n--, corner++) {
        flags = corner->flags;
        flip = 0;
        if ((flags & 2) != 0 || (flags & 4) == 0) continue;
        d->x = corner->contact.x - corner->prev_pos.x;
        d->y = corner->contact.y - corner->prev_pos.y;
        d->z = corner->contact.z - corner->prev_pos.z;
        dx = d->x;
        dy = d->y;
        dz = d->z;
        nx = normal->x;
        ny = normal->y;
        nz = normal->z;
        MATHUTIL_DOT_3(dot, dx, dy, dz, nx, ny, nz);
        power = dot;
        if (dot > 0.0f) {
            if (n == 3 || n == 1) continue;
        } else {
            if (n == 4 || n == 2) continue;
            flip = 1;
            power *= -1.0f;
        }
        power -= 1.0f;
        if (power < 0.0f) continue;
        if (power > 1.0f) power = 1.0f;
        total = total + power;
        if (effect.view_count_mask == 0) {
            memset(&effect, 0, sizeof(effect));
            effect.car_index = car->car_index;
            effect.type = 2;
            effect.view_count_mask = 3;
            effect.model = effect_models->entries[EFFECT_MODEL_29].model;
        }
        /* the corner's movement, slowed and without its part along the corner's own normal */
        effect.vel.x = 0.93f * d->x;
        effect.vel.y = 0.93f * d->y;
        effect.vel.z = 0.93f * d->z;
        dot = effect.vel.x * corner->hit_normal.x;
        dot = PPC_FMADDS(effect.vel.y, corner->hit_normal.y, dot);
        dot = PPC_FMADDS(effect.vel.z, corner->hit_normal.z, dot);
        effect.vel.x = effect.vel.x - dot * corner->hit_normal.x;
        effect.vel.y = effect.vel.y - dot * corner->hit_normal.y;
        effect.vel.z = effect.vel.z - dot * corner->hit_normal.z;
        effect.vel.x += spread * (effect_rand15() / 32767.0f - 0.5);
        effect.vel.y += spread * (effect_rand15() / 32767.0f - 0.5);
        effect.vel.z += spread * (effect_rand15() / 32767.0f - 0.5);
        k = spread * CLAMP(power, 0.3f, 1.0f);
        effect.vel.x = effect.vel.x + corner->hit_normal.x * k;
        effect.vel.y = effect.vel.y + corner->hit_normal.y * k;
        effect.vel.z = effect.vel.z + corner->hit_normal.z * k;
        if (flip) {
            k = -CLAMP(power, 0.3f, 1.0f);
            effect.vel.x = effect.vel.x + normal->x * k;
            effect.vel.y = effect.vel.y + normal->y * k;
            effect.vel.z = effect.vel.z + normal->z * k;
        } else {
            k = CLAMP(power, 0.3f, 1.0f);
            effect.vel.x = effect.vel.x + normal->x * k;
            effect.vel.y = effect.vel.y + normal->y * k;
            effect.vel.z = effect.vel.z + normal->z * k;
        }
        if (n == 3 || n == 4) {
            effect.flags |= 0x4000;
        }
        end = corner->contact;
        start = corner->prev_pos;
        length = CLAMP(mathutil_sqrt(mathutil_vec_distance_sq(&end, &start)), 0.0f, 5.0f);
        rest = length;
        if (length > 4.0f) {
            count = 3;
        } else if (length > 2.0f) {
            count = 2;
        } else {
            count = 1;
        }
        for (i = 0; i < count; i++) {
            t = rest / length;
            u = 1.0f - t;
            effect.timer = 60.0f * (0.05f + 0.08f * (power * (effect_rand15() / 32767.0f)));
            /* The interpolated position is overwritten by the copy of `end` right after it; retail (and AX) store
             * both. */
            effect.pos.x = end.x * t + start.x * u;
            effect.pos.y = end.y * t + start.y * u;
            effect.pos.z = end.z * t + start.z * u;
            effect.pos = end;
            effect.pos.x = effect.pos.x + 0.8f * (effect_rand15() / 32767.0f - 0.5f);
            effect.pos.y = effect.pos.y + 0.8f * (effect_rand15() / 32767.0f - 0.5f);
            effect.pos.z = effect.pos.z + 0.8f * (effect_rand15() / 32767.0f - 0.5f);
            effect.pos.x = effect.pos.x - effect.vel.x * step;
            effect.pos.y = effect.pos.y - effect.vel.y * step;
            effect.pos.z = effect.pos.z - effect.vel.z * step;
            size = 0.5f + 0.3f * (effect_rand15() / 32767.0f);
            size *= 0.5f;
            effect.scale_target = size;
            size = 0.4f + 0.2f * (power * (effect_rand15() / 32767.0f));
            size *= 0.5f;
            effect.scale = size;
            color = 0.5f + 0.3f * (effect_rand15() / 32767.0f);
            effect.color.x = 0.8f * color;
            effect.color.y = 0.5f * color;
            effect.color.z = 0.5f * color;
            effect_spawn_for_car(&effect);
            rest = rest - 2.0f;
        }
    }
    car_drift_amounts[body->index] = 0.5f * total;
}
#undef CLAMP
/* a power of at most 0.9 */
static void effect_car_jump_clamp_power(f32 *power) {
    if (*power > 0.9f) {
        *power = 0.9f;
    }
}

/* particle size */
static f64 effect_car_jump_size(f32 power) {
    return 0.3f + 0.2 * (power * (effect_rand15() / 32767.0f));
}

void effect_car_spawn_jump_ptcl(car, side)
EffectObject *car;
Vec3 *side;
{
    CarBody *body;
    intptr_t scratch_word;
    CarCorner *corner;
    s32 n;
    register f32 ftmp;
    f32 power;
    f32 mag;
    u32 conv_hi;
    f32 rest;
    register f32 nz;
    register f32 ny;
    register f32 nx;
    register f32 vel_z;
    register f32 vel_y;
    register f32 vel_x;
    register f32 dot;
    register f32 car_vel_x;
    register f32 car_vel_z;
    register f32 car_vel_y;
    register f32 car_speed_sq;
    s16 car_index;
    f32 side_scale;
    register f32 side_vel_x;
    register f32 side_vel_y;
    f32 scratch_x;
    f32 scratch_y;
    f32 scratch_z;
    f32 rnd;
    register f32 side_vel_z;
    f32 push;
    f32 tangent_x;
    f32 tangent_y;
    f32 tangent_z;
    register f32 dz;
    register f32 dy;
    register f32 dx;
    f32 ftmp2;
    f32 t;
    f32 t_inv;
    f32 timer;
    f32 time_rnd;
    f32 size;
    u32 color_rnd;
    EffectObject effect;
    u32 car_mtx_copy[12];
    u32 contact_z;
    u32 contact_y;
    u32 contact_x;
    u32 prev_z;
    u32 prev_y;
    u32 prev_x;
    u8 * cleared;
    f32 speed;
    u32 rand_x;
    u32 rand_y;
    u32 rand_z;
    u32 rand_time;
    u32 rand_target;
    u32 rand_pos_x;
    u32 rand_pos_y;
    u32 rand_pos_z;
    u32 rand_color;
    s16 effect_id;
    mathutil_mtx_copy( car->mtx, &car_mtx_copy);
    body = car->user_data;
    effect.view_count_mask = 0;
    corner = &body->corners[0];
    if (body->camera_slot == -1 && (game_frame_count % 5) != 0) {
    return;
    }
    if (camera_get_view_count() < 2) {
    {
    n = 4;
    do {
    if ((corner->flags & 0x2) == 0) {
    car_vel_x = car->vel.x;
    car_vel_y = car->vel.y;
    car_vel_z = car->vel.z;
    MATHUTIL_DOT_3(car_speed_sq, car_vel_x, car_vel_y, car_vel_z, car_vel_x, car_vel_y, car_vel_z);
    power = car_speed_sq;
    effect_car_jump_clamp_power(&power);
    {
    if (effect.view_count_mask == 0) {
    cleared = (memset(&effect, 0, sizeof(effect)));
    scratch_word = (intptr_t)(cleared);
    car_index = car->car_index;
    effect.car_index = car_index;
    effect.type = 24;
    effect.view_count_mask = 1;
    effect.model = effect_models->entries[EFFECT_MODEL_20].model;
    }
    ftmp = 0.8f;
    effect.vel.x = (car->vel.x * ftmp);
    effect.vel.y = (car->vel.y * ftmp);
    effect.vel.z = (car->vel.z * ftmp);
    side_scale = 0.3f;
    if (n == 3 || n == 1) {
    side_scale *= -1.0f;
    }
    ftmp = effect.vel.x;
    side_vel_x = (ftmp + (side->x * side_scale));
    effect.vel.x = side_vel_x;
    side_vel_y = (effect.vel.y + (side->y * side_scale));
    effect.vel.y = side_vel_y;
    side_vel_z = (effect.vel.z + (side->z * side_scale));
    MATHUTIL_DOT_3(ftmp, side_vel_x, side_vel_y, side_vel_z, side_vel_x, side_vel_y, side_vel_z);
    effect.vel.z = side_vel_z;
    speed = mathutil_sqrt(ftmp);
    ftmp = speed;
    mag = (0.01f * ftmp);
    rand_x = effect_rand15();
    scratch_word = rand_x;
    scratch_word = (scratch_word & 0xFFFF);
    ftmp = 0.5f;
    scratch_x = (u32)scratch_word;
    scratch_y = (scratch_x / 32767.0f);
    ftmp = (scratch_y - ftmp);
    ftmp = (mag * ftmp);
    effect.vel.x = (effect.vel.x + ftmp);
    rand_y = effect_rand15();
    scratch_word = rand_y;
    scratch_word = (scratch_word & 0xFFFF);
    ftmp = 0.5f;
    scratch_z = (u32)scratch_word;
    rnd = (scratch_z / 32767.0f);
    ftmp = (rnd - ftmp);
    ftmp = (mag * ftmp);
    effect.vel.y = (effect.vel.y + ftmp);
    rand_z = effect_rand15();
    scratch_word = rand_z;
    scratch_word = (scratch_word & 0xFFFF);
    vel_x = effect.vel.x;
    vel_y = effect.vel.y;
    push = 0.8f;
    /* own variable: sharing ftmp (also the mathutil_sqrt argument) pins this chain to the argument register, retail keeps it elsewhere */
    scratch_x = 0.5f;
    scratch_x = (((u32)scratch_word / 32767.0f) - scratch_x);
    scratch_x = (mag * scratch_x);
    vel_z = (effect.vel.z + scratch_x);
    effect.vel.z = vel_z;
    nx = corner->hit_normal.x;
    ny = corner->hit_normal.y;
    nz = corner->hit_normal.z;
    scratch_x = (nx * push);
    scratch_y = (ny * push);
    scratch_z = (nz * push);
    MATHUTIL_DOT_3(dot, vel_x, vel_y, vel_z, nx, ny, nz);
    tangent_x = (vel_x - (dot * nx));
    tangent_y = (vel_y - (dot * ny));
    tangent_z = (vel_z - (dot * nz));
    effect.vel.x = tangent_x;
    effect.vel.y = tangent_y;
    effect.vel.z = tangent_z;
    effect.vel.x = (tangent_x + scratch_x);
    effect.vel.y = (tangent_y + scratch_y);
    effect.vel.z = (tangent_z + scratch_z);
    scratch_word = *(u32 *)&corner->contact.x;
    contact_x = (u32)scratch_word;
    scratch_word = *(u32 *)&corner->contact.y;
    prev_x = *(u32 *)&corner->prev_pos.x;
    contact_y = (u32)scratch_word;
    scratch_word = *(u32 *)&corner->contact.z;
    prev_y = *(u32 *)&corner->prev_pos.y;
    contact_z = (u32)scratch_word;
    dx = *(f32 *)&contact_x;
    dx -= *(f32 *)&prev_x;
    prev_z = *(u32 *)&corner->prev_pos.z;
    dy = *(f32 *)&contact_y;
    dy -= *(f32 *)&prev_y;
    dz = *(f32 *)&contact_z;
    dz -= *(f32 *)&prev_z;
    MATHUTIL_DOT_3(ftmp, dx, dy, dz, dx, dy, dz);
    mag = mathutil_sqrt(ftmp);
    conv_hi = 0x43300000;
    rest = mag;
    while (rest > 0.0f) {
    t = (rest / mag);
    ftmp2 = 1.0f;
    t_inv = (ftmp2 - t);
    rand_time = effect_rand15();
    scratch_word = rand_time;
    timer = (u32)(scratch_word & 0xFFFF);
    time_rnd = timer / 32767.0f;
    timer = power * time_rnd;
    timer = 0.05f * timer;
    timer = 0.1f + timer;
    timer = 60.0f * timer;
    effect.timer = (s32)timer;
    effect.pos.x = ((f32)((*(f32 *)&contact_x) * t) + (f32)((*(f32 *)&prev_x) * t_inv));
    effect.pos.y = ((f32)((*(f32 *)&contact_y) * t) + (f32)((*(f32 *)&prev_y) * t_inv));
    effect.pos.z = ((f32)((*(f32 *)&contact_z) * t) + (f32)((*(f32 *)&prev_z) * t_inv));
    rand_target = effect_rand15();
    scratch_word = rand_target;
    ftmp2 = ((u32)(scratch_word & 0xFFFF));
    ftmp2 = ((ftmp2 / 32767.0f));
    ftmp2 = ((0.1f * ftmp2));
    ftmp2 = ((0.3f + ftmp2));
    effect.scale_target = ftmp2;
    size = effect_car_jump_size(power);
    effect.scale = size;
    effect.pos.x += (size * corner->hit_normal.x);
    effect.pos.y += (size * corner->hit_normal.y);
    effect.pos.z += (size * corner->hit_normal.z);
    effect.pos.x -= (0.8f * effect.vel.x);
    effect.pos.y -= (0.8f * effect.vel.y);
    effect.pos.z -= (0.8f * effect.vel.z);
    rand_pos_x = effect_rand15();
    scratch_word = rand_pos_x;
    ftmp = (u32)(scratch_word & 0xFFFF);
    ftmp = (ftmp / 32767.0f);
    ftmp = (ftmp - 0.5f);
    ftmp = (0.1f * ftmp);
    effect.pos.x += ftmp;
    rand_pos_y = effect_rand15();
    scratch_word = rand_pos_y;
    ftmp = (u32)(scratch_word & 0xFFFF);
    ftmp = (ftmp / 32767.0f);
    ftmp = (ftmp - 0.5f);
    ftmp = (0.1f * ftmp);
    effect.pos.y += ftmp;
    rand_pos_z = effect_rand15();
    scratch_word = rand_pos_z;
    ftmp = (u32)(scratch_word & 0xFFFF);
    ftmp = (ftmp / 32767.0f);
    ftmp = (ftmp - 0.5f);
    ftmp = (0.1f * ftmp);
    effect.pos.z += ftmp;
    rand_color = effect_rand15();
    scratch_word = rand_color;
    color_rnd = (scratch_word & 0xFFFF);
    ftmp2 = color_rnd;
    ftmp2 = ((ftmp2 / 32767.0f));
    ftmp2 = ((0.5f * ftmp2));
    ftmp2 = ((0.5f + ftmp2));
    ftmp2 = ((0.5f * ftmp2));
    effect.color.x = ftmp2;
    effect.color.y = ftmp2;
    effect.color.z = ftmp2;
    effect_id = effect_spawn_for_car(&effect);
    scratch_word = effect_id;
    ftmp2 = 2.0f;
    rest = (rest - ftmp2);
    ftmp2 = 0.0f;
    }
    }
    }
    n--;
    corner++;
    } while (n > 0);
    }
    }
    return;
}
 

#define RAND() ((f32)(u16)effect_rand15() / 32767.0f)

static inline f32 effect_car_vec_len(Vec3 *v) {
    f32 s, y, z;
    s = v->x * v->x;
    y = v->y;
    s = PPC_FMADDS(y, y, s);
    z = v->z;
    s = PPC_FMADDS(z, z, s);
    return mathutil_sqrt(s);
}

void effect_car_spawn_belt(EffectObject *car) {
    CarBody *body;
    u32 flags;
    u32 count;
    f32 scratch_value;
    f32 speed;
    f32 brightness;
    f32 red;
    f32 green;
    f32 blue;
    EffectObject belt;
    Vec3 *vel_ptr;
    Vec3 local_vel;

    body = car->user_data;
    flags = car_get_flags(car->car_index);
    car_get_data(car->car_index);
    if (!camera_is_sphere_visible(&car->pos, 4.0f)) return;
    if (camera_is_view_driving((u8)camera_get_current_view())) {
        scratch_value = effect_car_nearest_view_dist(&body->pos);
        if (scratch_value > 100.0f) return;
    }
    memset(&belt, 0, sizeof(belt));
    belt.car_index = car->car_index;
    belt.type = 12;
    belt.view_count_mask = 0xffff;
    belt.model = effect_models->entries[EFFECT_MODEL_26].model;
    scratch_value = 0.1f * effect_car_vec_len(&belt.vel);
    vel_ptr = &belt.vel;
    belt.vel.x = car->vel.x + (scratch_value * (RAND() - 0.5f));
    belt.vel.y = car->vel.y + (scratch_value * (RAND() - 0.5f));
    belt.vel.z = car->vel.z + (scratch_value * (RAND() - 0.5f));
    mathutil_mtxA_set_3x3(car->mtx);
    mathutil_mtxA_rigid_inv_tf_vec(vel_ptr, &local_vel);
    local_vel.x *= -0.3;
    local_vel.y *= -0.3;
    local_vel.z *= -1.0;
    belt.vel = local_vel;
    speed = car_get_speed(car->car_index);
    brightness = 0.3f + (0.2f * RAND());
    switch (body->kind) {
    case 2: case 10: case 23: case 28: case 35: case 36: case 38:
        red = 0.9f; green = 0.8f; blue = 0.5f; break;
    case 0: case 4: case 7: case 19: case 20: case 24: case 37: case 40:
        red = 0.9f; green = 0.6f; blue = 0.5f; break;
    case 5: case 14: case 16: case 17: case 26: case 39:
        red = 0.5f; green = 0.9f; blue = red; break;
    case 3: case 6: case 11: case 12: case 13: case 18: case 27: case 31: case 32:
        red = 0.4f; blue = 0.9f; green = red; break;
    case 8: case 21: case 22: case 25: case 29: case 30: case 33:
        red = 0.5f; green = 0.4f; blue = red; break;
    default:
        red = 0.9f; green = red; blue = red; break;
    }
    belt.color.x = red * brightness;
    belt.color.y = green * brightness;
    belt.color.z = blue * brightness;
    if ((flags & 0x40) && belt.vel.z > 0.0 && PPC_FABS(belt.vel.y) < 0.8) {
        car->per_type_short_a = 15;
        belt.per_type_state = 0;
        if (body->camera_slot != -1 && camera_is_view_driving((u8)body->camera_slot) && !camera_get_view_preset_id((u8)body->camera_slot)) return;
        belt.timer = 20.0f + (10.0f * RAND());
        belt.per_type_vec_a.x = 0.0f;
        belt.per_type_vec_a.y = 0.2f;
        belt.per_type_vec_a.z = -belt.vel.z;
        belt.scale_target = 5.0f + RAND();
        belt.scale = 30.0 + (f64)(3.0 * RAND());
        belt.drag = 0.001f * RAND();
        belt.drag_target = 0.001f + (0.002f * RAND());
        belt.intensity = 1.0f;
        effect_spawn_for_car_pool2(&belt);
    }
    if (car->per_type_short_a > 0) {
        car->per_type_short_a--;
        count = 0;
    } else {
        count = 1;
    }
    belt.per_type_state = 1;
    while ((u8)count) {
        belt.timer = 10.0f + (10.0f * RAND());
        belt.model = effect_models->entries[EFFECT_MODEL_14].model;
        belt.per_type_vec_a.x = 1.9f * (RAND() - 0.5f);
        belt.per_type_vec_a.y = 0.8f + (0.4f * RAND());
        belt.per_type_vec_a.z = 0.3f * (RAND() - 0.5f);
        if (body->camera_slot != -1 && camera_is_view_driving((u8)body->camera_slot) && !camera_get_view_preset_id((u8)body->camera_slot)) {
            if (belt.per_type_vec_a.x > 0.0f) {
                belt.per_type_vec_a.x += 1.0f;
            } else {
                belt.per_type_vec_a.x -= 1.0f;
            }
            belt.per_type_vec_a.y += 0.5f;
            belt.per_type_vec_a.z -= 5.0f;
        }
        belt.scale_target = 0.001f + ((speed / 10000.0f) * RAND());
        belt.scale = 0.01f + ((speed / 3000.0f) * RAND());
        belt.drag = 0.05f * RAND();
        belt.drag_target = 0.05f + (0.05f * RAND());
        belt.intensity = 0.5f;
        effect_spawn_for_car(&belt);
        count--;
    }
}
#undef RAND

/* LOST CODE (docs/LOST_CODE.md): the function that used these numbers is gone. Nothing shows what it did.
 * STRIPPED-FUNCTION STAND-IN, not original code. Stub for a function retail stripped: it creates the unread literals of .rodata 0x2EBC..0x2EE4 in retail order (strip_allow.txt). */
static void effect_car_stripped_angle_color_constants(f32 *f, f64 *d) {
    f[0] = 182.04445f;
    f[1] = 0.5647059f;
    f[2] = 0.6901961f;
    d[0] = 182.04444885253906;
    d[1] = 5.0;
    d[2] = 0.61;
    f[3] = 16384.0f;
}
#define RANDF() ((f32)effect_rand15() / 32767.0f)
#define CLAMP(v, lo, hi) ((v) < (lo) ? (lo) : (v) > (hi) ? (hi) : (v))

static inline f64 effect_car_smoke_jitter(f32 scale) {
    return scale * (RANDF() - 0.5);
}

// Spawns speed-dependent trail particles behind a car.
void effect_car_spawn_smoke(EffectObject *car, Vec3 *dir, f32 energy) {
    f32 speed;
    f32 z, y, x;
    EffectObject work;
    Vec3 pos;
    f32 spread;
    f32 t;
    f32 push;
    f32 bright;
    u8 n;

    speed = car_get_speed(car->car_index);
    if (effect_rand15() % 3 != 0) {
        return;
    }
    if ((camera_get_view_count() >= 2 || car->car_index != camera_get_current_view_car()) && (game_frame_count & 1)) {
        return;
    }
    if (speed < 100.0f) {
        if (effect_rand15() % 3 != 0) {
            return;
        }
    } else if (effect_rand15() % 4 == 0) {
        return;
    }

    memset(&work, 0, sizeof(work));
    work.car_index = car->car_index;
    work.type = 13;
    work.view_count_mask = 0xffff;
    work.model = effect_models->entries[EFFECT_MODEL_45].model;
    {
        Vec3 dir = {0.0f, 0.1f, 1.5f};

        pos = dir;
    }
    mathutil_mtxA_set_3x3(car->mtx);
    x = car->pos.x;
    y = car->pos.y;
    z = car->pos.z;
    mtx_set_translate((void *)LC_BASE, x, y, z);
    mathutil_mtxA_tf_point(&pos, &pos);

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
        work.vel = car->vel;
        work.timer = 60.0f * (0.2f + (f32)(2.0f * RANDF()));
        work.timer *= CLAMP(1.0 - speed / 1250.0f, 0.4, 1.0);
        spread = -(energy / 300.0f) + CLAMP(speed / 1250.0f, 0.2f, 0.8);
        work.vel.x += effect_car_smoke_jitter(spread);
        work.vel.z += effect_car_smoke_jitter(spread);
        push = speed / 2500.0f;
        work.vel.x += (f32)(dir->x * push);
        work.vel.y += (f32)(dir->y * push);
        work.vel.z += (f32)(dir->z * push);
        work.pos.x -= work.vel.x;
        work.pos.y -= work.vel.y;
        work.pos.z -= work.vel.z;
        work.scale = 0.1 + CLAMP(speed / 5000.0f, 0.0, 0.2);
        work.scale_target = (12.0 + (f64)(-0.16 * energy)) + (f64)(RANDF() * CLAMP(0.05 * speed, 5.0, 50.0));
        t = 0.8f + (f32)(0.2f * RANDF());
        bright = 119.0 - (f64)(2.5 * energy);
        work.color.x = (bright * (0.5f * (1.0f + t))) / 255.0f;
        work.color.y = (bright * t) / 255.0f;
        work.color.z = (bright * t) / 255.0f;
        work.drag = 0.0003 * RANDF();
        work.drag_target = 0.02 + speed / 1000.0f;
        work.per_type_short_a = 0x222;
        effect_spawn_for_car(&work);
        n--;
    }
}
#undef RANDF
#undef CLAMP

void effect_car_spawn_sparks(EffectObject *source, Vec3 *dir, f32 strength, f32 spread) {
    s16 car_index;
    u32 mask;
    f64 dir_len;
    f32 max_speed;
    f64 scaled_strength;
    u8 count;
    f32 life_scale;
    f64 jitter_x;
    f64 jitter_y;
    f64 jitter_z;
    s16 clamped_lifetime;
    f32 rnd;
    EffectObject spark;
    f32 car_speed;
    f32 scratch_value;
    f32 vel_y;

    car_speed = car_get_speed(source->car_index);
    memset(&spark, 0, sizeof(spark));
    car_index = source->car_index;
    spark.car_index = car_index;
    mask = (0x10000 - 1);
    spark.type = 15;
    dir_len = 0.3 + (1.2f * strength);
    scaled_strength = 0.6 * strength;
    max_speed = 5.0f;
    spark.view_count_mask = mask;
    count = 2;
    while (count) {
        vel_y = source->vel.y;
        scratch_value = source->vel.x * source->vel.x;
        scratch_value = PPC_FMADDS(vel_y, vel_y, scratch_value);
        scratch_value = mathutil_sqrt(PPC_FMADDS(source->vel.z, source->vel.z, scratch_value));
        if (scratch_value > max_speed) {
            mathutil_vec_set_len(max_speed, &source->vel, &source->vel);
        }
        *(Vec3 *)(&spark.pos) = source->pos;
        *(Vec3 *)(&spark.vel) = source->vel;
        mathutil_mtx_copy(source->mtx, &spark.mtx);
        *(Vec3 *)(&spark.per_type_vec_a) = source->pos;
        life_scale = (strength < 0.3f ? 0.3f : (strength > 0.6f ? 0.6f : strength));
        scratch_value = (60.0f * (0.5f + (f32)(0.5f * (effect_rand15() / 32767.0f))));
        scratch_value *= life_scale;
        spark.timer = (s32)scratch_value;
        jitter_x = spread * ((effect_rand15() / 32767.0f) - 0.5);
        spark.vel.x = (f32)((f64)spark.vel.x + jitter_x);
        jitter_y = spread * ((effect_rand15() / 32767.0f) - 0.5);
        spark.vel.y = (f32)((f64)spark.vel.y + jitter_y);
        jitter_z = spread * ((effect_rand15() / 32767.0f) - 0.5);
        spark.vel.z = (f32)((f64)spark.vel.z + jitter_z);
        scratch_value = (dir_len < 0.2 ? 0.2 : (dir_len > 1.3 ? 1.3 : dir_len));
        mathutil_vec_set_len(scratch_value, dir, dir);
        spark.vel.x += dir->x;
        spark.vel.y += dir->y;
        spark.vel.z += dir->z;
        spark.pos.x -= source->vel.x;
        spark.pos.y -= source->vel.y;
        spark.pos.z -= source->vel.z;
        spark.per_type_vec_b.x = (f32)(scaled_strength < 0.2 ? 0.2 : (scaled_strength > 0.4 ? 0.4 : scaled_strength));
        clamped_lifetime = (s16)(44.0f * strength) < 6 ? 6 : ((s16)(44.0f * strength) > 18 ? 18 : (s16)(44.0f * strength));
        spark.per_type_short_a = clamped_lifetime;
        rnd = 0.8f + (f32)(0.2f * (effect_rand15() / 32767.0f));
        spark.color.x = (f32)(source->color.x * (f32)(0.5f * (f32)(1.0f + rnd))) / 255.0f;
        spark.color.y = (f32)(source->color.y * rnd) / 255.0f;
        spark.color.z = (f32)(source->color.z * rnd) / 255.0f;
        rnd = effect_rand15() / 32767.0f;
        spark.drag = 0.0005f * rnd;
        spark.drag_target = (f32)(0.003 + (f32)(car_speed / 20000.0f));
        effect_spawn_for_car(&spark);
        count--;
    }
}
/* LOST CODE (docs/LOST_CODE.md): the function that used these numbers is gone. Nothing shows what it did.
 * STRIPPED-FUNCTION STAND-IN, not original code. Stub for a function retail stripped: it creates the unread literals of .rodata 0x2FA4..0x2FBC in retail order (strip_allow.txt). */
static void effect_car_stripped_half_and_34_constants(f32 *f, f64 *d) {
    f32 v[4] = {0.0f, 1.0f, 0.5f, 34.0f};

    f[0] = v[0] + v[1] + v[2] + v[3];
    d[0] = 10.0;
}
void effect_car_spawn_thunder03(EffectObject *car) {
    u16 count;
    EffectObject thunder;
    Vec3 effect_pos;

    car_get_effect_pos(car->car_index, &effect_pos);
    memset(&thunder, 0, sizeof(thunder));
    thunder.car_index = car->car_index;
    thunder.type = 17;
    thunder.view_count_mask = 65535;
    thunder.flags |= 0x40000;
    if (camera_get_view_count() >= 2 || car->car_index != camera_get_current_view_car()) count = 1;
    else count = 3;
    while (count) {
        thunder.rot.x = effect_rand15();
        thunder.rot.y = effect_rand15();
        thunder.rot_vel.x = (s32)(768.0f + (f32)(768.0f * ((f32)(u16)effect_rand15() / 32767.0f)));
        thunder.rot_vel.y = (s32)(768.0f + (f32)(768.0f * ((f32)(u16)effect_rand15() / 32767.0f)));
        if (!camera_is_sphere_visible(&effect_pos, 4.0f)) break;
        mathutil_mtxA_set_3x3(car->mtx);
        mathutil_mtxA_set_translate(&effect_pos);
        mathutil_mtxA_rotate_y(thunder.rot.y);
        mathutil_mtxA_rotate_x(thunder.rot.x);
        {
            Vec3 offset = {0.0f, 0.0f, -2.0f};
            mathutil_mtxA_tf_point(&offset, &thunder.pos);
        }
        thunder.scale = 4.0f;
        if ((s8)car_get_camera_slot(car->car_index) != -1) effect_spawn_for_car_pool2(&thunder);
        else effect_spawn_for_car(&thunder);
        count--;
    }
}

// Spawns the car effect with a randomised brightness.
void effect_car_spawn_repair(EffectObject *car) {
    EffectObject work;
    f32 ratio;
    f32 scale;

    memset(&work, 0, sizeof(work));
    work.car_index = car->car_index;
    work.type = 0xe;
    work.view_count_mask = 0xffff;
    work.model = effect_models->entries[EFFECT_MODEL_17].model;
    work.flags |= 0x40000;
    car_get_effect_pos(car->car_index, &work.pos);
    work.scale = 4.0f;
    work.per_type_short_c = 0;

    ratio = effect_rand15() / 32767.0f;
    scale = 0.2f * ratio;
    scale = 0.8f + scale;
    work.color.x = (255.0f * (0.5f * (1.0f + scale))) / 255.0f;
    work.color.y = (85.0f * scale) / 255.0f;
    work.color.z = 0.0f;
    effect_spawn_for_car_pool2(&work);
}
/* A machine's state block: +0x475 is its view slot, -1 for none. */

/* The record the effect is spawned from (laid out like an effect record). */

/* An effect record (0xE8 bytes). */

/* Spawns one kind-16 effect at the machine's position, drawing from both random generators. */
void effect_car_spawn_thunder02(EffectObject *src, void *ground_normal, f32 strength) {
    EffectObject work;
    Vec3 pos;
    Vec3 dir;
    f32 side[3];
    f32 *side_p = side;        /* keeps side in memory, as retail does */
    u8 count;
    CarBody *state;
    f32 k;
    f32 t;

    state = src->user_data;
    car_get_pos(src->car_index, (Vec3 *)(&pos));
    memset(&work, 0, sizeof(work));
    work.car_index = src->car_index;
    work.type = 16;
    work.user_data = src->user_data;
    work.view_count_mask = 1;
    for (count = 1; count != 0; count--) {
        work.rot.x = effect_rand15();
        work.rot.y = effect_rand15();
        work.rot_vel.x = 16.0f + (4096.0f * (effect_rand15() / 32767.0f));
        work.rot_vel.y = 16.0f + (4096.0f * (effect_rand15() / 32767.0f));
        work.scale = 3.0f * (0.4f + (0.6f * (rand15() / 32767.0f)));
        work.scale_target = 6.0f * (0.8f + (0.2f * (rand15() / 32767.0f)));
        mathutil_mtxA_set_3x3(src->mtx);
        mathutil_mtxA_set_translate((Vec3 *)&pos);
        mathutil_mtxA_rotate_y(work.rot.y);
        mathutil_mtxA_rotate_x(work.rot.x);
        dir = (Vec3){0.0f, 0.0f, -work.scale};
        mathutil_mtxA_tf_point( (Vec3 *)(&dir), (Vec3 *)(&work.pos));
        work.per_type_vec_a.x = 0.5f * (work.pos.x + pos.x);
        work.per_type_vec_a.y = 0.5f * (work.pos.y + pos.y);
        work.per_type_vec_a.z = 0.5f * (work.pos.z + pos.z);
        work.per_type_vec_b.x = src->vel.x;
        work.per_type_vec_b.y = src->vel.y;
        work.per_type_vec_b.z = src->vel.z;
        work.per_type_vec_b.x += (0.25f * (effect_rand15() / 32767.0f - 0.5f));
        work.per_type_vec_b.y += (0.25f * (effect_rand15() / 32767.0f - 0.5f));
        work.per_type_vec_b.z += (0.25f * (effect_rand15() / 32767.0f - 0.5f));
        k = strength / 100.0f;
        t = 0.8f + (0.2f * (effect_rand15() / 32767.0f));
        work.color.x = ((255.0f * (0.5f * (1.0f + t))) / 255.0f) * k;
        work.color.y = (85.0f * t) / 255.0f;
        work.color.z = work.color.y * (1.0f - k);
        mathutil_cross_3(&src->vel, &work.per_type_vec_b, side);
        work.dir.x = side[0] + (0.4f * (effect_rand15() / 32767.0f - 0.5f));
        work.dir.y = side[1] + (0.4f * (effect_rand15() / 32767.0f - 0.5f));
        work.dir.z = side[2] + (0.4f * (effect_rand15() / 32767.0f - 0.5f));
        mathutil_vec_normalize_len(&work.dir);
        work.per_type_short_a = 24;
        if (state->camera_slot != -1) {
            effect_spawn_for_car_pool2(&work);
        } else {
            effect_spawn_for_car(&work);
        }
    }
}
/* LOST CODE (docs/LOST_CODE.md): the function that used these numbers is gone. Nothing shows what it did.
 * STRIPPED-FUNCTION STAND-IN, not original code. Stub for a function retail stripped: it creates the unread literals of .rodata 0x2FE8..0x2FF4 in retail order (strip_allow.txt). */
static void effect_car_stripped_angle_scale_constants(f32 *f) {
    f[0] = 1820.4445f;
    f[1] = 119.0f;
    f[2] = 51.0f;
}

static inline f64 effect_car_leaf_jitter(f32 scale) {
    return scale * (effect_rand15() / 32767.0f - 0.5);
}

static inline void vscale(Vec3 *src, Vec3 *dst, f32 s) {
    dst->x = src->x * s;
    dst->y = src->y * s;
    dst->z = src->z * s;
}

// Spawns exhaust/thunder particles behind a car, more of them the farther the camera_slot is.
void effect_car_spawn_leaves(EffectObject *car, void *unused, u32 count) {
    EffectObject work;
    Vec3 pos;
    BackgroundWork *obj;
    f32 speed;
    f32 rise;
    f32 ratio;
    f32 spread;
    u8 n;

    obj = current_background.work;
    speed = car_get_speed(car->car_index);
    if (0.0f == speed) {
        return;
    }
    if (speed < 100.0f) {
        if (effect_rand15() % 3 != 0) {
            return;
        }
    } else if (effect_rand15() % 4 == 0) {
        return;
    }
    if (!((camera_get_view_count() < 2 && car->car_index == camera_get_current_view_car()) || !(game_frame_count & 1))) {
        return;
    }

    memset(&work, 0, sizeof(work));
    work.car_index = car->car_index;
    work.type = 20;
    work.view_count_mask = 3;
    work.model = obj->leaf_model;
    ratio = effect_rand15() / 32767.0f;
    pos = (Vec3){ratio - 0.5, 0.1f, 0.0f};
    mathutil_mtxA_set_3x3(car->mtx);
    mathutil_mtxA_set_translate(&car->pos);
    mathutil_mtxA_tf_point(&pos, &pos);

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
        vscale(&car->vel, &work.vel, 1.2f);
        mathutil_mtxA_rigid_inv_tf_vec(&work.vel, &work.vel);
        spread = (speed / 400.0f) < 0.2f ? 0.2f : (speed / 400.0f) > 2.5f ? 2.5f : (speed / 400.0f);
        work.vel.x += effect_car_leaf_jitter(spread);
        rise = 0.1 + speed / 2000.0f;
        work.vel.z += effect_car_leaf_jitter(spread);
        work.vel.y += rise;
        mathutil_mtxA_tf_vec(&work.vel, &work.vel);
        work.pos.x = work.pos.x - work.vel.x;
        work.pos.y = work.pos.y - work.vel.y;
        work.pos.z = work.pos.z - work.vel.z;
        effect_spawn_for_car(&work);
        n--;
    }
}

void effect_car_spawn_hitmark2(Vec3 *hit_pos, Vec3 *vel, f32 size) {
    f32 u;
    f32 t;
    f32 v;

    if (camera_get_view_count() >= 3) {
        return;
    }
{
    EffectObject x;
    memset(&x, 0, sizeof(x));
    x.view_count_mask = 3;
    x.type = 22;
    x.model = effect_models->entries[EFFECT_MODEL_29].model;
    x.pos = *hit_pos;
    x.vel = *vel;
    x.pos.x = x.pos.x - x.vel.x;
    x.pos.y = x.pos.y - x.vel.y;
    x.pos.z = x.pos.z - x.vel.z;
    t = 0.2f * ((u32)(effect_rand15() & 0xFFFF) / 32767.0f);
    u = 0.8f + t;
    v = size * u;
    x.scale_target = 5.0f * v;
    x.scale = 3.0f * v;
    t = 0.2f * ((u32)(effect_rand15() & 0xFFFF) / 32767.0f);
    u = 0.8f + t;
    x.color.x = (255.0f * (0.5f * (1.0f + u))) / 255.0f;
    x.color.y = (224.0f * u) / 255.0f;
    x.color.z = (176.0f * u) / 255.0f;
    x.rot.z = effect_rand15();
    x.timer = 22;
    effect_spawn_for_car(&x);
}
}
/* LOST CODE (docs/LOST_CODE.md): the function that used these numbers is gone. Nothing shows what it did.
 * STRIPPED-FUNCTION STAND-IN, not original code. Stub for a function retail stripped: it creates the unread literals of .rodata 0x3010..0x301C in retail order (strip_allow.txt).
 * Measured: an unused initialised vector in effect_car_spawn_hboard_plane leaves the same image, but no sibling function has one, so nothing
 * shows that the vector was there. */
static void effect_car_stripped_tenth_and_two_constants(f32 *f) {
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

s16 effect_car_spawn_hboard_plane(void *car_arg, void *offset_arg, u8 mode, f32 unused) {
    EffectObject *car = (EffectObject *)car_arg;
    Vec3 *offset = (Vec3 *)offset_arg;
    EffectObject part;
    Vec3 pos;
    f32 speed;
    f32 ratio;
    f32 scale;
    f32 diff;
    f64 rnd;
    f32 fade;

    speed = car_get_speed(car->car_index);
    memset(&part, 0, sizeof(part));
    part.view_count_mask = 1;
    part.type = 25;
    part.car_index = car->car_index;
    diff = 1.8f - speed / 800.0f;
    part.timer = (60.0f * (0.5f + effect_rand15() / 32767.0f) / 2.0f * CLAMP(diff, 0.2f, 1.8f));
    pos.x = car->pos.x + offset->x;
    pos.y = car->pos.y + offset->y;
    pos.z = car->pos.z + offset->z;
    if (mode == 1) {
        Vec3 up = {0.0f, 1.0f, 0.0f};
        mathutil_mtxA_from_view_look_at_up(&car->pos, &up, &pos);
        mathutil_mtxA_to_mtx(part.mtx);
    } else {
        part.vel.z = 0.05f;
        mathutil_mtx_copy(car->mtx, part.mtx);
        if (camera_is_view_driving(0) != 0 && camera_get_view_preset_id(0) == 0) {
            part.per_type_vec_a.z -= 5.0f;
            part.vel.z = 0.0f;
        }
    }
    part.pos.x -= part.vel.x;
    part.pos.y -= part.vel.y;
    part.pos.z -= part.vel.z;
    part.scale = 2.0f;
    ratio = speed / 800.0f;
    scale = CLAMP(ratio, 0.4f, 1.8f);
    rnd = 0.33333334f * (0.8f + (f64)(0.2 * (effect_rand15() / 32767.0f)));
    part.scale_target = rnd * scale;
    fade = speed / 1200.0f;
    car->intensity = 0.5 * CLAMP2(fade, 0.0f, 1.0f);
    if (car->car_index == camera_get_current_view_car() && camera_get_view_count() == 1) {
        return effect_spawn_for_car_pool2(&part);
    }
    return effect_spawn_for_car(&part);
}

/* Throws spinning water (effect type 26) from behind the player's own car at speed, in the way effect_car_spawn_leaves throws
 * type 20.
 * REVIEW NOTE: inferred. Nothing in GX calls it and the linker strips it. GX keeps two traces: the start position
 * {0, -0.5, 1.3}, -1.2f and 1500.0f at .rodata 0x3040, in this order, and the handlers of kind 26 in effect.c
 * (effect_update_car_water, effect_draw_car_water), which no other code starts. They read the life, colour, model, position and velocity
 * set here. The steps shared with effect_car_spawn_leaves are that function's.
 * F-Zero AX (disc GFZJ8P Rev C, sys/main.dol, address 80040374) still has and calls this function in the same place. It
 * showed the kind, the speed limits, the two sides and which number goes where; all the numbers used are in this
 * file's own .rodata. Two values that AX has and GX shows no trace of are left out: a small outward turn of the
 * velocity, and a larger count between the two speed limits (effect_car_spawn_leaves's count is used). */
static void effect_car_spawn_water(EffectObject *car, void *unused, u32 count) {
    EffectObject work;
    Vec3 pos;
    f32 speed;
    f32 side;
    f32 rise;
    f32 spread;
    u8 n;

    speed = car_get_speed(car->car_index);
    if (speed < 300.0f) {
        return;
    }
    if (camera_get_view_count() >= 2 || car->car_index != camera_get_current_view_car()) {
        return;
    }

    memset(&work, 0, sizeof(work));
    work.car_index = car->car_index;
    work.type = 26;
    work.view_count_mask = 1;
    work.model = effect_models->entries[EFFECT_MODEL_20].model;
    work.timer = 10.0f + speed / 100.0f * (effect_rand15() / 32767.0f);
    side = effect_rand15() % 2 ? -1.2f : 1.2f;
    side += effect_car_leaf_jitter(0.5f);
    pos = (Vec3){side, -0.5f, 1.3f};
    mathutil_mtxA_set_3x3(car->mtx);
    mathutil_mtxA_set_translate(&car->pos);
    mathutil_mtxA_tf_point(&pos, &pos);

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
        vscale(&car->vel, &work.vel, 0.8f);
        mathutil_mtxA_rigid_inv_tf_vec(&work.vel, &work.vel);
        spread = (speed / 400.0f) < 0.5f ? 0.5f : (speed / 400.0f) > 2.5f ? 2.5f : (speed / 400.0f);
        work.vel.x += effect_car_leaf_jitter(spread);
        rise = 0.3 + speed / 1500.0f;
        work.vel.z += effect_car_leaf_jitter(spread);
        work.vel.y += rise;
        mathutil_mtxA_tf_vec(&work.vel, &work.vel);
        work.pos.x = work.pos.x - work.vel.x;
        work.pos.y = work.pos.y - work.vel.y;
        work.pos.z = work.pos.z - work.vel.z;
        work.color.x = 1.0f;
        work.color.y = 1.0f;
        work.color.z = 1.0f;
        effect_spawn_for_car(&work);
        n--;
    }
}

void effect_car_spawn_water_jump_ptcl(car, side)
EffectObject *car;
Vec3 *side;
{
    CarBody *body;
    s32 scratch_word;
    CarCorner *corner;
    s32 n;
    register f32 ftmp;
    f32 power;
    f32 mag;
    uintptr_t unread_word;
    f32 rest;
    register f32 nz;
    register f32 ny;
    register f32 nx;
    register f32 vel_z;
    register f32 vel_y;
    register f32 vel_x;
    register f32 dot;
    f32 size_rnd;
    register f32 car_vel_x;
    register f32 car_vel_z;
    register f32 car_vel_y;
    register f32 car_speed_sq;
    f32 max_power;
    s16 car_index;
    f32 side_scale;
    register f32 side_vel_x;
    register f32 side_vel_y;
    f32 scratch_x;
    f32 scratch_y;
    f32 scratch_z;
    f32 rnd;
    register f32 side_vel_z;
    f32 push;
    f32 tangent_x;
    f32 tangent_y;
    f32 tangent_z;
    register f32 dz;
    register f32 dy;
    register f32 dx;
    f32 ftmp2;
    f32 t;
    f32 t_inv;
    f32 timer;
    f32 time_rnd;
    f64 size_sum;
    f32 size;
    u32 color_rnd;
    EffectObject effect;
    u32 car_mtx_copy[12];
    u32 contact_z;
    u32 contact_y;
    u32 contact_x;
    u32 prev_z;
    u32 prev_y;
    u32 prev_x;
    s32 view_count;
    s16 view_car;

    f32 speed;
    u32 rand_x;
    u32 rand_y;
    u32 rand_z;
    u32 rand_time;
    u32 rand_target;
    u32 rand_size;
    u32 rand_pos_x;
    u32 rand_pos_y;
    u32 rand_pos_z;
    u32 rand_color;

    mathutil_mtx_copy( car->mtx, &car_mtx_copy);
    body = car->user_data;
    effect.view_count_mask = 0;
    view_count = camera_get_view_count();
    scratch_word = view_count;
    if ((u32)view_count < 2) {
    view_car = camera_get_current_view_car();
    scratch_word = view_car;
    scratch_word = (s16)scratch_word;
    if (car->car_index == scratch_word || (game_frame_count & 0x1) == 0) {
    corner = &body->corners[0];
    n = 4;
    unread_word = (uintptr_t)body;
    do {
    if ((corner->flags & 0x2) == 0) {
    car_vel_x = car->vel.x;
    car_vel_y = car->vel.y;
    car_vel_z = car->vel.z;
    MATHUTIL_DOT_3(car_speed_sq, car_vel_x, car_vel_y, car_vel_z, car_vel_x, car_vel_y, car_vel_z);
    ftmp = 3.0f;
    power = (car_speed_sq / ftmp);
    if (0.0f != power) {
    max_power = 0.9f;
    if (power > max_power) {
    power = max_power;
    }
    if (effect.view_count_mask == 0) {
    memset(&effect, 0, sizeof(effect));
    car_index = car->car_index;
    effect.car_index = car_index;
    effect.type = 24;
    effect.view_count_mask = 1;
    effect.model = effect_models->entries[EFFECT_MODEL_20].model;
    }
    ftmp = 0.9f;
    effect.vel.x = (car->vel.x * ftmp);
    effect.vel.y = (car->vel.y * ftmp);
    effect.vel.z = (car->vel.z * ftmp);
    side_scale = 0.3f;
    if (n == 3 || n == 1) {
    side_scale *= -1.0f;
    }
    ftmp = effect.vel.x;
    side_vel_x = (ftmp + (side->x * side_scale));
    effect.vel.x = side_vel_x;
    side_vel_y = (effect.vel.y + (side->y * side_scale));
    effect.vel.y = side_vel_y;
    side_vel_z = (effect.vel.z + (side->z * side_scale));
    MATHUTIL_DOT_3(ftmp, side_vel_x, side_vel_y, side_vel_z, side_vel_x, side_vel_y, side_vel_z);
    effect.vel.z = side_vel_z;
    speed = mathutil_sqrt(ftmp);
    ftmp = speed;
    mag = (0.03f * ftmp);
    rand_x = effect_rand15();
    scratch_word = rand_x;
    scratch_word = (scratch_word & 0xFFFF);
    ftmp = 0.5f;
    scratch_x = (u32)scratch_word;
    scratch_y = (scratch_x / 32767.0f);
    ftmp = (scratch_y - ftmp);
    ftmp = (mag * ftmp);
    effect.vel.x = (effect.vel.x + ftmp);
    rand_y = effect_rand15();
    scratch_word = rand_y;
    scratch_word = (scratch_word & 0xFFFF);
    ftmp = 0.5f;
    scratch_z = (u32)scratch_word;
    rnd = (scratch_z / 32767.0f);
    ftmp = (rnd - ftmp);
    ftmp = (mag * ftmp);
    effect.vel.y = (effect.vel.y + ftmp);
    rand_z = effect_rand15();
    scratch_word = rand_z;
    scratch_word = (scratch_word & 0xFFFF);
    vel_x = effect.vel.x;
    vel_y = effect.vel.y;
    push = (0.8f * power);
    ftmp = 0.5f;
    ftmp = (((u32)scratch_word / 32767.0f) - ftmp);
    ftmp = (mag * ftmp);
    vel_z = (effect.vel.z + ftmp);
    effect.vel.z = vel_z;
    nx = corner->hit_normal.x;
    ny = corner->hit_normal.y;
    nz = corner->hit_normal.z;
    scratch_x = (nx * push);
    scratch_y = (ny * push);
    scratch_z = (nz * push);
    MATHUTIL_DOT_3(dot, vel_x, vel_y, vel_z, nx, ny, nz);
    tangent_x = (vel_x - (dot * nx));
    tangent_y = (vel_y - (dot * ny));
    tangent_z = (vel_z - (dot * nz));
    effect.vel.x = tangent_x;
    effect.vel.y = tangent_y;
    effect.vel.z = tangent_z;
    effect.vel.x = (tangent_x + scratch_x);
    effect.vel.y = (tangent_y + scratch_y);
    effect.vel.z = (tangent_z + scratch_z);
    scratch_word = *(u32 *)&corner->contact.x;
    contact_x = (u32)scratch_word;
    scratch_word = *(u32 *)&corner->contact.y;
    prev_x = *(u32 *)&corner->prev_pos.x;
    contact_y = (u32)scratch_word;
    scratch_word = *(u32 *)&corner->contact.z;
    prev_y = *(u32 *)&corner->prev_pos.y;
    contact_z = (u32)scratch_word;
    dx = *(f32 *)&contact_x;
    dx -= *(f32 *)&prev_x;
    prev_z = *(u32 *)&corner->prev_pos.z;
    dy = *(f32 *)&contact_y;
    dy -= *(f32 *)&prev_y;
    dz = *(f32 *)&contact_z;
    dz -= *(f32 *)&prev_z;
    MATHUTIL_DOT_3(ftmp, dx, dy, dz, dx, dy, dz);
    mag = mathutil_sqrt(ftmp);
    unread_word = 0x43300000;
    rest = mag;
    while (rest > 0.0f) {
    t = (rest / mag);
    ftmp2 = 1.0f;
    t_inv = (ftmp2 - t);
    rand_time = effect_rand15();
    scratch_word = rand_time;
    timer = (u32)(scratch_word & 0xFFFF);
    time_rnd = timer / 32767.0f;
    timer = power * time_rnd;
    timer = 0.05f * timer;
    timer = 0.1f + timer;
    timer = 60.0f * timer;
    effect.timer = (s32)timer;
    effect.pos.x = ((f32)((*(f32 *)&contact_x) * t) + (f32)((*(f32 *)&prev_x) * t_inv));
    effect.pos.y = ((f32)((*(f32 *)&contact_y) * t) + (f32)((*(f32 *)&prev_y) * t_inv));
    effect.pos.z = ((f32)((*(f32 *)&contact_z) * t) + (f32)((*(f32 *)&prev_z) * t_inv));
    rand_target = effect_rand15();
    scratch_word = rand_target;
    ftmp2 = ((u32)(scratch_word & 0xFFFF));
    ftmp2 = ((ftmp2 / 32767.0f));
    ftmp2 = ((0.1f * ftmp2));
    ftmp2 = ((0.8f + ftmp2));
    effect.scale_target = ftmp2;
    rand_size = effect_rand15();
    scratch_word = rand_size;
    size_rnd = (u32)(scratch_word & 0xFFFF);
    size_rnd /= 32767.0f;
    size_rnd = power * size_rnd;
    size_sum = 0.8 * size_rnd;
    size_sum = 0.4000000059604645 + size_sum;
    size = size_sum;
    effect.scale = size;
    effect.pos.x += (size * corner->hit_normal.x);
    effect.pos.y += (size * corner->hit_normal.y);
    effect.pos.z += (size * corner->hit_normal.z);
    effect.pos.x -= (0.8f * effect.vel.x);
    effect.pos.y -= (0.8f * effect.vel.y);
    effect.pos.z -= (0.8f * effect.vel.z);
    rand_pos_x = effect_rand15();
    scratch_word = rand_pos_x;
    ftmp = (u32)(scratch_word & 0xFFFF);
    ftmp = (ftmp / 32767.0f);
    ftmp = (ftmp - 0.5f);
    ftmp = (0.3f * ftmp);
    effect.pos.x += ftmp;
    rand_pos_y = effect_rand15();
    scratch_word = rand_pos_y;
    ftmp = (u32)(scratch_word & 0xFFFF);
    ftmp = (ftmp / 32767.0f);
    ftmp = (ftmp - 0.5f);
    ftmp = (0.3f * ftmp);
    effect.pos.y += ftmp;
    rand_pos_z = effect_rand15();
    scratch_word = rand_pos_z;
    ftmp = (u32)(scratch_word & 0xFFFF);
    ftmp = (ftmp / 32767.0f);
    ftmp = (ftmp - 0.5f);
    ftmp = (0.3f * ftmp);
    effect.pos.z += ftmp;
    rand_color = effect_rand15();
    scratch_word = rand_color;
    color_rnd = (scratch_word & 0xFFFF);
    ftmp2 = color_rnd;
    ftmp2 = ((ftmp2 / 32767.0f));
    ftmp2 = ((0.5f * ftmp2));
    ftmp2 = ((0.5f + ftmp2));
    ftmp2 = ((0.5f * ftmp2));
    effect.color.x = ftmp2;
    effect.color.y = ftmp2;
    effect.color.z = ftmp2;
    effect_spawn_for_car(&effect);
    ftmp2 = 2.0f;
    rest = (rest - ftmp2);
    ftmp2 = 0.0f;
    }
    }
    }
    n--;
    corner++;
    } while (n > 0);
    }
    }
    return;
}
 

static inline f32 rand_unit(void) {
 return effect_rand15()/32767.0f;
}

#define CLAMP(x, lo, hi) ((x) < (lo) ? (lo) : (x) > (hi) ? (hi) : (x))

void effect_car_spawn_water_smoke(EffectObject *car, void *ground_normal) {
 f32 speed, accel, color, spread;
 u8 count;
 EffectObject packet;
 Vec3 pos;
 f32 *dir = ground_normal;

 speed=car_get_speed(car->car_index);
 if (speed < 300.0f) return;
 memset(&packet, 0, sizeof(packet));
 packet.car_index=car->car_index;
 packet.type=27;
 packet.view_count_mask=1;
 packet.model=effect_models->entries[EFFECT_MODEL_22].model;
 {
  static const Vec3 init = {0.0f, 0.1f, 1.5f};
  pos = init;
 }
 mathutil_mtxA_set_3x3(car->mtx);
 mathutil_mtxA_set_translate((Vec3 *)&car->pos.x);
 mathutil_mtxA_tf_point(&pos, &pos);
 count=1;
 while(count) {
  packet.pos=pos;
  packet.timer=60.0f*(0.2f+(effect_rand15()/32767.0f));
  packet.timer*=CLAMP(speed/1000.0f, 0.0, 1.0);
  spread=CLAMP(speed/1250.0f, 0.2f, 0.8);
  packet.vel.x+=spread*((effect_rand15()/32767.0f)-0.5);
  packet.vel.z+=spread*((effect_rand15()/32767.0f)-0.5);
  accel=0.1f+speed/1000.0f;
  packet.vel.x+=dir[0]*accel;
  packet.vel.y+=dir[1]*accel;
  packet.vel.z+=dir[2]*accel;
  packet.pos.x-=packet.vel.x;
  packet.pos.y-=packet.vel.y;
  packet.pos.z-=packet.vel.z;
  packet.scale=0.1+CLAMP(speed/5000.0f, 0.0, 0.2);
  packet.scale_target=30.0+rand_unit()*CLAMP(speed/25.0f, 10.0, 40.0);
  color=0.8f+0.2f*(effect_rand15()/32767.0f);
  packet.color.x=(136.0f*(0.5f*(1.0f+color)))/255.0f;
  packet.color.y=(136.0f*color)/255.0f;
  packet.color.z=(136.0f*color)/255.0f;
  packet.drag=0.0003*(effect_rand15()/32767.0f);
  packet.drag_target=0.02+speed/1000.0f;
  packet.per_type_short_a=182;
  effect_spawn_for_car(&packet);
  count--;
 }
}
void effect_car_spawn_spin_atk(EffectObject *car) {
    s32 result;
    Vec3 effect_pos;
    EffectObject data;
    f32 extra_spin;

    result = car_get_flags(car->car_index);
    car_get_effect_pos(car->car_index, &effect_pos);
    memset(&data, 0, sizeof(data));
    data.car_index = car->car_index;
    data.type = 0x1c;
    data.view_count_mask = 0xffff;
    data.flags |= 0x2000;

    if (result & 8) {
        data.user_data = car->model;
        data.per_type_vec_a.z = 2.5f;
        effect_spawn_for_car(&data);
        data.per_type_vec_a.z = -2.5f;
        effect_spawn_for_car(&data);
    } else {
        data.user_data = car->model;
        data.per_type_vec_a.z = 2.5f;
        extra_spin = 1280.0f * (effect_rand15() / 32767.0f);
        data.rot_vel.y = 4096.0f + extra_spin;
        effect_spawn_for_car(&data);
        data.per_type_vec_a.z = -2.5f;
        extra_spin = 1280.0f * (effect_rand15() / 32767.0f);
        data.rot_vel.y = 4096.0f + extra_spin;
        effect_spawn_for_car(&data);
    }
}
void effect_car_update_wreck(EffectObject *car, void *ground_normal) {
    Vec3 sp;
    u16 rnd;
    f32 strength;
    f32 ratio;
    f32 speed;
    CarBody *body;
    CarFlagsRecord *record;
    void *unused;

    unused = ground_normal;
    body = car->user_data;
    record = (CarFlagsRecord *)car_get_data(car->car_index);
    if (car->rot_vel.y == 0xA) {
        effect_car_spawn_bomb_fire( car, (Vec3 *)(ground_normal), (0x37U), 2.7f);
        effect_car_spawn_break_smoke( car, (Vec3 *)(ground_normal), (0U), 10.0f, 50.0f);
    }
    if (car->rot_vel.y == 5) {
        effect_car_spawn_bomb_fire( car, (Vec3 *)(ground_normal), (0x37U), 2.7f);
        effect_car_spawn_break_smoke( car, (Vec3 *)(ground_normal), (0U), 10.0f, 50.0f);
        effect_car_spawn_bomb_missiles(car, (Vec3 *)(ground_normal));
        effect_car_spawn_break_ptcl(car, ground_normal, (0x14U), (1U));
    }
    if (!(record->flags & 0x01000000) && !(body->flags2 & 0x10)) {
        if (!(body->flags & 2)) {
            speed = body->speed;
            if (speed > 50.0f) {
                ratio = speed / 2000.0f;
                {
                    Vec3 dir = {0.0f, 0.4f, 1.0f};

                    sp = dir;
                }
                strength = (ratio < 0.0f) ? 0.0f : (ratio > 0.2f) ? 0.2f : ratio;
                mathutil_mtxA_from_look_dir(&body->pos, ground_normal, &car->vel);
                mathutil_mtxA_tf_vec(&sp, &sp);
                rnd = effect_rand15();
                if ((rnd % 6) == 0) {
                    effect_car_spawn_spark_burst( car, (Vec3 *)&sp, strength, 0.5f);
                }
                sound_play_car_hit_se(body->index, (0.5f * strength));
                if (body->wreck_timer < 0x32U) {
                    rnd = effect_rand15();
                    if ((rnd % 10) == 0) {
                        effect_car_spawn_break_ptcl(car, &sp, (1U), (0U));
                    }
                }
            }
        }
        if (body->flags2 & 0x80) {
            rnd = effect_rand15();
            if ((rnd % 5) == 0) {
                effect_car_spawn_break_smoke( car, (Vec3 *)(ground_normal), (1U), 0.1f, 30.0f);
            }
            rnd = effect_rand15();
            if ((rnd % 80) == 0) {
                effect_car_spawn_thunder02( car, ground_normal, 100.0f);
                effect_car_spawn_thunder02( car, ground_normal, 100.0f);
                effect_car_spawn_break_smoke( car, (Vec3 *)(ground_normal), (1U), 0.1f, 30.0f);
                effect_car_spawn_spark_burst( car, (Vec3 *)(ground_normal), 0.3f, 0.8f);
                if (body->camera_slot >= 0) {
                    sound_play_se_at_pos((0xA9092A00U), &car->pos);
                }
            }
        } else if (body->camera_slot != -1) {
            rnd = effect_rand15();
            if ((rnd % 5) == 0) {
                if (body->camera_slot >= 0) {
                    sound_play_se_at_pos((0xA9092A00U), &car->pos);
                }
                effect_car_spawn_thunder02( car, ground_normal, 100.0f);
            }
            rnd = effect_rand15();
            if ((rnd % 5) == 0) {
                effect_car_spawn_break_smoke( car, (Vec3 *)(ground_normal), (1U), 0.1f, 30.0f);
            }
            rnd = effect_rand15();
            if ((rnd % 5) == 0) {
                effect_car_spawn_orange_hitmark2( car, ground_normal, (0x16U), 3.5f);
            }
        } else {
            rnd = effect_rand15();
            if ((rnd % 10) == 0) {
                effect_car_spawn_thunder02( car, ground_normal, 100.0f);
                effect_car_spawn_break_smoke( car, (Vec3 *)(ground_normal), (1U), 0.1f, 30.0f);
            }
            rnd = effect_rand15();
            if ((rnd % 5) == 0) {
                effect_car_spawn_break_smoke( car, (Vec3 *)(ground_normal), (1U), 0.1f, 30.0f);
            }
            rnd = effect_rand15();
            if ((rnd % 20) == 0) {
                effect_car_spawn_spark_burst( car, (Vec3 *)(ground_normal), 0.3f, 0.8f);
            }
        }
    }
}
void effect_car_spawn_story_explosion(void *car, void *ground_normal) {
    EffectObject *self = (EffectObject *)car;
    CarBody *data = self->user_data;

    if (
#if VERSION == VERSION_JPN
        (s32)(u8)story_progress.chapter == 6 &&
#endif
        (data->flags2 & 0x10) != 0 && self->per_type_state == 0) {
        effect_car_spawn_explosion( (EffectObject *)(car), ground_normal);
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


void effect_car_spawn_explosion(EffectObject *self, void *ground_normal) {
    CarBody *data = self->user_data;
    Vec3 shake;
    f32 scale;
    f32 min;
    f32 t;
    f32 a;
    f32 b;

    if (data->flags & 1) {
        return;
    }
    self->rot_vel.y = 15;
    self->per_type_state = 1;
    if (data->camera_slot >= 0) {
        Vec3 dir = {0.0f, 0.0f, 0.0f};
        dir.x = rand15() / 32767.0f;
        dir.y = rand15() / 32767.0f;
        dir.z = rand15() / 32767.0f;
        shake = dir;
        mathutil_vec_set_len(3.0f, &shake, &shake);
        game_camera_set_shake(data->camera_slot, data->index,
                              72.0f * (1.0f + rand15() / 32767.0f), (const f32 *)(const Vec3 *)(&shake));
        sound_se_play(0xA9093000);
    } else {
        sound_play_se_at_pos(0xA9092F00, (Vec3 *)(&self->pos));
    }
    effect_car_spawn_bomb_fire( self, (Vec3 *)(ground_normal), 0x37, 5.7f);
    effect_car_spawn_break_ptcl(self, ground_normal, (0x14), (1));
    if (data->camera_slot != -1) {
        min = effect_car_nearest_view_dist((Vec3 *)&self->pos);
        t = 50.0f * (min / 800.0f);
        scale = effect_clamp(t, 1.0f, 50.0f);
    } else {
        scale = 1.0f;
    }
    if (data->flags & 0x40000000) {
        effect_car_spawn_bomb_fire( self, (Vec3 *)(ground_normal), 0x37, 2.7f);
        effect_car_spawn_break_smoke( self, (Vec3 *)(ground_normal), 0, 10.0f, 50.0f);
        effect_car_spawn_bomb_missiles(self, (Vec3 *)(ground_normal));
        effect_car_spawn_break_ptcl(self, ground_normal, (0x14), (1));
    }
    a = 5.0f * scale;
    b = 50.0f * scale;
    effect_car_spawn_break_smoke( self, (Vec3 *)(ground_normal), 0, a, b);
    effect_car_spawn_break_smoke( self, (Vec3 *)(ground_normal), 0, a, b);
    effect_car_spawn_break_smoke( self, (Vec3 *)(ground_normal), 0, a, b);
    effect_car_spawn_spark_burst( self, (Vec3 *)(ground_normal), 1.0f, 1.0f);
    effect_car_spawn_spark_burst( self, (Vec3 *)(ground_normal), 1.0f, 1.0f);
    effect_car_spawn_spark_burst( self, (Vec3 *)(ground_normal), 1.0f, 1.0f);
}
#undef EFFECT_RAND

void effect_car_spawn_spark_burst(EffectObject *source, Vec3 *dir, f32 strength, f32 spread) {
    EffectObject s;
    s32 i;
    f32 scale;
    f64 m;

    memset( &s, 0, sizeof(s));
    s.car_index = source->car_index;
    s.view_count_mask = 0xFFFF;
    s.color.x = 136.0f;
    s.color.y = 136.0f;
    s.color.z = 0.0f;
    s.vel = source->vel;
    mathutil_mtx_copy( source->mtx, &s.mtx);
    for (i = 0; i < 2; i++) {
        s.pos.x = source->pos.x + (effect_rand15() / 32767.0f - 0.5);
        s.pos.y = source->pos.y + (effect_rand15() / 32767.0f - 0.5);
        s.pos.z = source->pos.z + (effect_rand15() / 32767.0f - 0.5);
        m = 0.5 * (effect_rand15() / 32767.0f);
        scale = strength * (0.1f * (m + 0.5));
        m = 0.5 * (effect_rand15() / 32767.0f);
        effect_car_spawn_sparks( (EffectObject *)(&s), (Vec3 *)(dir), scale, spread * (1.4f * (m + 0.5)));
    }
}

/* Set the translation column of the current matrix (locked cache). */

void effect_car_spawn_break_ball_bomb(EffectObject *car, void *ground_normal, u32 frames) {
    Vec3 pos;
    Vec3 dir;
    EffectObject work;
    u16 n;

    car_get_effect_pos(car->car_index, &pos);
    memset(&work, 0, sizeof(work));
    work.car_index = car->car_index;
    work.type = 0x21;
    work.view_count_mask = 0xffff;
    work.timer = frames;
    if (camera_get_view_count() >= 2 || car->car_index != camera_get_current_view_car()) {
        n = 2;
    } else {
        n = 3;
    }
    for (; n != 0; n--) {
        work.scale = 0.2f;
        work.scale_target = 1.2f * (0.5f + (f32)(0.5f * (rand15() / 32767.0f)));
        work.rot.x = effect_rand15();
        work.rot.y = effect_rand15();
        work.rot_vel.x = 256.0f + (f32)(1024.0f * (effect_rand15() / 32767.0f));
        work.rot_vel.y = 256.0f + (f32)(1024.0f * (effect_rand15() / 32767.0f));
        if (camera_is_sphere_visible(&pos, 4.0f) == 0) {
            return;
        }
        mathutil_mtxA_set_3x3(car->mtx);
        mathutil_mtxA_set_translate((Vec3 *)&pos);
        mathutil_mtxA_rotate_y(work.rot.y);
        mathutil_mtxA_rotate_x(work.rot.x);
        dir = (Vec3){0.0f, 0.0f, 3.0f * -(rand15() / 32767.0f)};
        mathutil_mtxA_tf_point(&dir, &work.pos);
        effect_spawn_for_car_pool2(&work);
    }
}
/* LOST CODE (docs/LOST_CODE.md): the function that used these numbers is gone. Nothing shows what it did.
 * STRIPPED-FUNCTION STAND-IN, not original code. Stub for a function retail stripped: it creates the unread literals of .rodata 0x30CC..0x30D8 in retail order (strip_allow.txt).
 * Measured: an unused initialised vector in effect_car_spawn_break_ptcl leaves the same image; see effect_car_stripped_tenth_and_two_constants. */
static void effect_car_stripped_zero_constants(f32 *f) {
    f32 v[3] = {0.0f, 0.0f, 0.0f};

    f[0] = v[0] + v[1] + v[2];
}

void effect_car_spawn_break_ptcl(void *car, void *dir, s32 count, u8 use_pool2) {
    EffectObject *self = car;
    CarBody *body = self->user_data;
    EffectObject debris;
    f32 shade;
    u8 i;

    if ((body->flags & 1) == 0) {
        memset(&debris, 0, sizeof(debris));
        debris.car_index = self->car_index;
        debris.type = 31;
        debris.view_count_mask = 0xffff;
        switch (rand15() % 5) {
        case 0: debris.model = effect_models->entries[EFFECT_MODEL_57].model; break;
        case 1: debris.model = effect_models->entries[EFFECT_MODEL_58].model; break;
        case 2: debris.model = effect_models->entries[EFFECT_MODEL_59].model; break;
        case 3: debris.model = effect_models->entries[EFFECT_MODEL_60].model; break;
        case 4: debris.model = effect_models->entries[EFFECT_MODEL_61].model; break;
        }
        for (i = count; i > 0; i--) {
            f32 spread = 0.4f;
            debris.pos = self->pos;
            debris.vel = self->vel;
            debris.timer = 60.0f * (2.0f + (f32)(0.5f * (effect_rand15() / 32767.0f)));
            debris.vel.x += (f64)(spread * (effect_rand15() / 32767.0f - 0.5));
            debris.vel.y += (f64)(spread * (effect_rand15() / 32767.0f - 0.5));
            debris.vel.z += (f64)(spread * (effect_rand15() / 32767.0f - 0.5));
            mathutil_vec_set_len(0.7f, dir, dir);
            debris.vel.x += ((Vec3 *)dir)->x;
            debris.vel.y += ((Vec3 *)dir)->y;
            debris.vel.z += ((Vec3 *)dir)->z;
            debris.pos.x -= self->vel.x;
            debris.pos.y -= self->vel.y;
            debris.pos.z -= self->vel.z;
            debris.rot_vel.x = 0.5f * (rand15() * (rand15() / 32767.0f));
            debris.rot_vel.y = 0.5f * (rand15() * (rand15() / 32767.0f));
            debris.rot_vel.z = 0.5f * (rand15() * (rand15() / 32767.0f));
            debris.scale = CLAMP(0.06f * (rand15() / 32767.0f), 0.03, 0.06f);
            shade = 0.8f + (f32)(0.2f * (effect_rand15() / 32767.0f));
            debris.color.x = (51.0f * (0.5f * (1.0f + shade))) / 255.0f;
            debris.color.y = (51.0f * shade) / 255.0f;
            debris.color.z = (255.0f * shade) / 255.0f;
            debris.drag = 0.0005f * (effect_rand15() / 32767.0f);
            debris.drag_target = 0.003f;
            if (body->camera_slot != -1 && use_pool2) effect_spawn_for_car_pool2(&debris);
            else effect_spawn_for_car(&debris);
        }
    }
}
/* LOST CODE (docs/LOST_CODE.md): the function that used these numbers is gone. Nothing shows what it did.
 * STRIPPED-FUNCTION STAND-IN, not original code. Stub for a function retail stripped: it creates the unread literals of .rodata 0x30EC..0x30FC in retail order (strip_allow.txt). */
static void effect_car_stripped_tenth_and_nine_constants(f32 *f) {
    f32 v[4] = {0.0f, 0.1f, 0.0f, 9.0f};

    f[0] = v[0] + v[1] + v[2] + v[3];
}
void effect_car_spawn_break_smoke(EffectObject *car, Vec3 *dir, u32 random_skip, f32 base_scale, f32 target_scale) {
 u8 count;
 CarBody *body;
 f32 speed, push, extra_scale, jitter;
 EffectObject smoke;
 Vec3 smoke_pos;
 f32 z,y,x, r, c;
 f64 clamp;
 AvModelArchive **slot;
 body=car->user_data;
 speed=car_get_speed(car->car_index);
 if ((s32)random_skip != 0) {
  if(speed < 100.0f) {
   if((effect_rand15() & 0xffff) % 3 != 0) return;
  } else {
   if((effect_rand15() & 0xffff) % 4 == 0) return;
  }
 }
 memset(&smoke, 0, sizeof(smoke));
 slot=&effect_models;
 smoke.car_index=car->car_index;
 smoke.type=29;
 smoke.view_count_mask=0xffff;
 /* Read the resource manager pointer once for this effect. */
 smoke.model=(*slot)->entries[EFFECT_MODEL_41].model;
 {
  Vec3 init = {0.0f, 0.1f, 1.5f};
  smoke_pos = init;
 }
 mathutil_mtxA_set_3x3(car->mtx);
 mathutil_mtxA_set_translate((Vec3 *)&car->pos);
 mathutil_mtxA_tf_point( (Vec3 *)(&smoke_pos), (Vec3 *)(&smoke_pos));
 if(speed < 500.0f) count=1;
 if(500.0f <= speed && speed < 800.0f) count=2;
 if(800.0f <= speed && speed < 1000.0f) count=3;
 if(1000.0f <= speed) count=5;
 push=speed/2500.0f;
 extra_scale=speed/5000.0f;
 jitter=0.4f;
 while(count) {
  smoke.pos=smoke_pos;
  smoke.vel=car->vel;
  if(target_scale > 50.0f) {
   r=effect_rand15()/32767.0f;
   r=0.6f*r;
   c=0.9f+r;
   c=60.0f*c;
   c=3.0f*c;
   smoke.timer=(s32)c;
  } else {
   r=effect_rand15()/32767.0f;
   r=0.6f*r;
   c=0.9f+r;
   c=60.0f*c;
   smoke.timer=(s32)c;
  }
  smoke.vel.x=smoke.vel.x+(f64)(jitter*(effect_rand15()/32767.0f-0.5));
  smoke.vel.z=smoke.vel.z+(f64)(jitter*(effect_rand15()/32767.0f-0.5));
  smoke.vel.x=smoke.vel.x+(f32)(dir->x*push);
  smoke.vel.y=smoke.vel.y+(f32)(dir->y*push);
  smoke.vel.z=smoke.vel.z+(f32)(dir->z*push);
  smoke.pos.x=smoke.pos.x-smoke.vel.x; smoke.pos.y=smoke.pos.y-smoke.vel.y; smoke.pos.z=smoke.pos.z-smoke.vel.z;
  if(extra_scale < 0.0) clamp=0.0;
  else if(extra_scale > 0.2) clamp=0.2;
  else clamp=extra_scale;
  smoke.scale=base_scale+clamp;
  if(base_scale < 1.0f) smoke.scale_target=30.0+(f64)(5.0*(effect_rand15()/32767.0f));
  else smoke.scale_target=target_scale+(f64)(10.0*(effect_rand15()/32767.0f));
  if(base_scale < 1.0f) {
   r=effect_rand15()/32767.0f;
   r=0.2f*r;
   c=0.8f+r;
   smoke.color.x=(255.0f*(0.5f*(1.0f+c)))/255.0f;
   smoke.color.y=(224.0f*c)/255.0f;
   smoke.color.z=(176.0f*c)/255.0f;
  } else {
   r=effect_rand15()/32767.0f;
   r=0.2f*r;
   c=0.8f+r;
   c=0.5f*c;
   smoke.color.x=(255.0f*(0.5f*(1.0f+c)))/255.0f;
   smoke.color.y=(224.0f*c)/255.0f;
   smoke.color.z=(176.0f*c)/255.0f;
  }
  smoke.drag=0.0003*(effect_rand15()/32767.0f);
  smoke.drag_target=0.02+speed/1000.0f;
  smoke.per_type_short_a=0x16c;
  if(body->camera_slot != -1) effect_spawn_for_car_pool2(&smoke);
  else effect_spawn_for_car(&smoke);
  count--;
 }
}

/* Random offset in [-1, 1]. */
static inline f64 effect_car_bomb_fire_jitter(void) {
    return 2.0 * (effect_rand15() / 32767.0f - 0.5);
}

#define EFFECT_CAR_BOMB_FIRE_SCALE(d) (10.0f * ((d) / 800.0f))


void effect_car_spawn_bomb_fire(EffectObject *car, Vec3 *dir, u32 frames, f32 scale) {
    EffectObject work;
    u8 *owner;
    f32 ratio;
    f32 s;
    f32 r;
    f32 min;

    owner = car->user_data;
    memset(&work, 0, sizeof(work));
    work.view_count_mask = 0xffff;
    work.car_index = car->car_index;
    work.type = 0x22;
    if (effect_rand15() % 2) {
        work.model = effect_models->entries[EFFECT_MODEL_10].model;
    } else {
        work.model = effect_models->entries[EFFECT_MODEL_11].model;
    }
    work.pos.x = car->pos.x + effect_car_bomb_fire_jitter();
    work.pos.y = car->pos.y + effect_car_bomb_fire_jitter();
    work.pos.z = car->pos.z + effect_car_bomb_fire_jitter();
    work.vel = car->vel;
    work.vel.x += (0.5f * dir->x);
    work.vel.y += (0.5f * dir->y);
    work.vel.z += (0.5f * dir->z);
    work.pos.x -= work.vel.x;
    work.pos.y -= work.vel.y;
    work.pos.z -= work.vel.z;

    ratio = effect_rand15() / 32767.0f;
    s = 0.2f * ratio;
    s = 0.8f + s;
    work.scale_target = scale * s;
    work.scale = 0.2f * s;

    ratio = effect_rand15() / 32767.0f;
    s = 0.2f * ratio;
    s = 0.8f + s;
    work.color.x = (255.0f * (0.5f * (1.0f + s))) / 255.0f;
    work.color.y = (136.0f * s) / 255.0f;
    work.color.z = 0.0f;

    work.rot.z = effect_rand15();
    ratio = effect_rand15() / 32767.0f;
    s = 0.2f * ratio;
    s = 0.8f + s;
    work.timer = (s16)(s * frames);

    if ((s8)owner[0x475] != -1) {
        min = effect_car_nearest_view_dist((Vec3 *)&car->pos);
        /* clamp 10 * min / 800 to [1, 10] */
        r = 1.0f;
        r = (EFFECT_CAR_BOMB_FIRE_SCALE(min) < r) ? r
          : (EFFECT_CAR_BOMB_FIRE_SCALE(min) > 10.0f) ? 10.0f
          : EFFECT_CAR_BOMB_FIRE_SCALE(min);
        work.intensity = r;
    } else {
        work.intensity = 1.0f;
    }
    effect_spawn_for_car_pool2(&work);
}

#undef EFFECT_CAR_BOMB_FIRE_SCALE
 


// Spawns an orange hit mark: random position offset, velocity pushed along the
// supplied axis, randomised size and colour.
void effect_car_spawn_orange_hitmark2(EffectObject *car, f32 *axis, u32 frames, f32 size) {
    u8 *state;
    EffectObject work;
    f32 ratio;
    f32 scale;

    state = car->user_data;
    memset(&work, 0, sizeof(work));
    work.view_count_mask = 0xffff;
    work.type = 0x16;
    work.model = effect_models->entries[EFFECT_MODEL_45].model;

    work.pos.x = car->pos.x + (f64)(2.0 * ((effect_rand15() / 32767.0f) - 0.5));
    work.pos.y = car->pos.y + (f64)(2.0 * ((effect_rand15() / 32767.0f) - 0.5));
    work.pos.z = car->pos.z + (f64)(2.0 * ((effect_rand15() / 32767.0f) - 0.5));

    work.vel = car->vel;
    work.vel.x += (f32)(0.2f * axis[0]);
    work.vel.x += (f32)(0.2f * axis[0]);
    work.vel.x += (f32)(0.2f * axis[0]);
    work.pos.x -= work.vel.x;
    work.pos.y -= work.vel.y;
    work.pos.z -= work.vel.z;

    ratio = effect_rand15() / 32767.0f;
    scale = 0.2f * ratio;
    scale = 0.8f + scale;
    work.scale_target = size * scale;
    work.scale = 0.5f * scale;

    ratio = effect_rand15() / 32767.0f;
    scale = 0.2f * ratio;
    scale = 0.8f + scale;
    work.color.x = (255.0f * (0.5f * (1.0f + scale))) / 255.0f;
    work.color.y = (136.0f * scale) / 255.0f;
    work.color.z = 0.0f;

    work.rot.z = effect_rand15();
    work.timer = frames;
    if ((s8)state[0x475] != -1) {
        effect_spawn_for_car_pool2(&work);
    } else {
        effect_spawn_for_car(&work);
    }
}


void effect_car_spawn_bomb_missiles(EffectObject *car, Vec3 *dir) {
    CarBody *body;
    u8 count;
    s16 car_index;
    s32 type;
    f32 max_ratio;
    f32 view_dist;
    f32 size_ratio;
    f32 spread;
    f64 jitter_x;
    f64 jitter_y;
    f64 jitter_z;
    f32 dir_len;
    f32 rnd;
    f32 red_shade;
    f32 green_blue;
    EffectObject missile;
    /* frame */
    u32 rand_value;
    u32 drag_rand;
    u32 brightness_rand;

    body = car->user_data;
    memset(&missile, 0, sizeof(missile));
    car_index = car->car_index;
    type = 35;
    missile.car_index = car_index;
    missile.type = type;
    count = 3;
    missile.view_count_mask = (0x10000 - 1);
    if (body->camera_slot != -1) {
    view_dist = effect_car_nearest_view_dist(&car->pos);
    missile.scale = CLAMP(30.0f * (view_dist / 800.0f), 1.0f, 30.0f);
    } else {
    missile.scale = 1.0f;
    }
    while (count) {
    missile.pos = car->pos;
    missile.vel = car->vel;
    rand_value = effect_rand15();
    spread = 1.4f;
    rnd = (rand_value & 0xFFFF) / 32767.0f;
    rnd = 3.0f + rnd;
    missile.timer = (s32)(60.0f * rnd);
    size_ratio = (missile.scale / 3.0f);
    spread = (spread * (size_ratio < 1.0f ? 1.0f : (size_ratio > (max_ratio = 5.0f) ? max_ratio : size_ratio)));
    jitter_x = ((spread) * (((((u32)((effect_rand15()) & 0xFFFF) / 32767.0f)) - (0.5))));
    missile.vel.x = (f64)((f64)(missile.vel.x) + (f64)(jitter_x));
    jitter_y = ((spread) * (((((u32)(effect_rand15() & 0xFFFF) / 32767.0f)) - (0.5))));
    missile.vel.y = (f64)((f64)(missile.vel.y) + (f64)(jitter_y));
    jitter_z = ((spread) * (((((u32)(effect_rand15() & 0xFFFF) / 32767.0f)) - (0.5))));
    missile.vel.z = (f64)((f64)(missile.vel.z) + (f64)(jitter_z));
    dir_len = 1.0f;
    dir_len *= CLAMP(missile.scale / 3.0f, 1.0f, 5.0f);
    mathutil_vec_set_len(dir_len, (void *)(dir), (void *)(dir));
    missile.vel.x = (missile.vel.x + dir->x);
    missile.vel.y = (missile.vel.y + dir->y);
    missile.vel.z = (missile.vel.z + dir->z);
    missile.pos.x = (missile.pos.x - car->vel.x);
    missile.pos.y = (missile.pos.y - car->vel.y);
    missile.pos.z = (missile.pos.z - car->vel.z);
    drag_rand = effect_rand15();
    missile.drag = (0.0005f * (f32)((f32)(u32)(drag_rand & 0xFFFF) / 32767.0f));
    missile.drag_target = 0.01f;
    brightness_rand = effect_rand15();
    rnd = 0.2f * ((brightness_rand & 0xFFFF) / 32767.0f);
    rnd = 0.8f + rnd;
    red_shade = 1.0f + rnd;
    rnd = (136.0f * rnd);
    red_shade = 0.5f * red_shade;
    green_blue = rnd / 255.0f;
    missile.color.y = green_blue;
    missile.color.z = green_blue;
    missile.color.x = ((f32)(136.0f * red_shade) / 255.0f);
    if (body->camera_slot != -1) {
    effect_spawn_for_car_pool2(&missile);
    } else {
    effect_spawn_for_car(&missile);
    }
    count--;
    }
    return;
}
void effect_car_spawn_ufo_effects(void *car, void *ground_normal, u16 restart_timer) {
    if (restart_timer == 0xb4) {
        ((struct {
            u8 pad[0x58];
            s16 ufo_effect;
        } *)car)->ufo_effect = effect_car_spawn_ufo(car);
    }
    if (restart_timer == 0xaa) {
        effect_car_spawn_ufo_thunder02(car, ground_normal);
    }
}
/* LOST CODE (docs/LOST_CODE.md): the function that used these numbers is gone. Nothing shows what it did.
 * STRIPPED-FUNCTION STAND-IN, not original code. Stub for a function retail stripped: it creates the unread literals of .rodata 0x310C..0x311C in retail order (strip_allow.txt). */
static void effect_car_stripped_two_hundred_range_constants(f32 *f) {
    f32 v[4] = {200.0f, 220.0f, 215.0f, 240.0f};

    f[0] = v[0] + v[1] + v[2] + v[3];
}


/* Matrix A lives in the locked cache: row-major 3x4, translation in column 3. */
#define MTXA_ROW(r) ((f32 *)(LC_BASE + 0x10 * (r)))

void effect_car_spawn_ufo_thunder02(EffectObject *car) {
    EffectObject work;
    Vec3 pos;
    /* side shares a home with dir, whose address escapes to mathutil_mtxA_tf_point */
    Vec3 dir;
    f32 side[3];
    f32 *side_p = side;
    s32 count;
    f32 t;

    car_get_pos(car->car_index, (Vec3 *)(&pos));
    memset(&work, 0, sizeof(work));
    work.car_index = car->car_index;
    work.type = 16;
    work.user_data = (void *)car->user_data;
    work.view_count_mask = 0xffff;
    work.rot.z = car->rot.z;
    count = 9;
    if (camera_get_view_count() >= 2 || car->car_index != camera_get_current_view_car()) {
        count = 3;
    }
    for (; (u8)count != 0; count--) {
        work.per_type_int = (u8)count - ((u8)count / 3) * 3;
        work.per_type_state = 1;
        mathutil_mtxA_set_3x3(car->mtx);
        mathutil_mtxA_set_translate((Vec3 *)&pos);
        switch (work.per_type_int) {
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
        mathutil_mtxA_tf_point( (Vec3 *)(&dir), (Vec3 *)(&work.end));
        work.rot.x = effect_rand15();
        work.rot.y = effect_rand15();
        work.rot_vel.x = 16.0f + (f32)(4096.0f * (effect_rand15() / 32767.0f));
        work.rot_vel.y = 16.0f + (f32)(4096.0f * (effect_rand15() / 32767.0f));
        work.scale = 2.0f * (0.4f + (f32)(0.6f * (rand15() / 32767.0f)));
        work.scale_target = 1.5f;
        mathutil_mtxA_rotate_y(work.rot.y);
        mathutil_mtxA_rotate_x(work.rot.x);
        dir = (Vec3){0.0f, 0.0f, -work.scale};
        mathutil_mtxA_tf_point( (Vec3 *)(&dir), (Vec3 *)(&work.pos));
        work.per_type_vec_a.x = 0.5f * (work.pos.x + pos.x);
        work.per_type_vec_a.y = 0.5f * (work.pos.y + pos.y);
        work.per_type_vec_a.z = 0.5f * (work.pos.z + pos.z);
        work.per_type_vec_b.x = car->vel.x;
        work.per_type_vec_b.y = car->vel.y;
        work.per_type_vec_b.z = car->vel.z;
        work.per_type_vec_b.x += (f32)(0.25f * (effect_rand15() / 32767.0f - 0.5f));
        work.per_type_vec_b.y += (f32)(0.25f * (effect_rand15() / 32767.0f - 0.5f));
        work.per_type_vec_b.z += (f32)(0.25f * (effect_rand15() / 32767.0f - 0.5f));
        t = 0.5f + (f32)(0.2f * (effect_rand15() / 32767.0f));
        work.color.x = (128.0f * t) / 255.0f;
        work.color.y = (224.0f * t) / 255.0f;
        work.color.z = (255.0f * (0.5f * (1.0f + t))) / 255.0f;
        mathutil_cross_3(&car->vel, &work.per_type_vec_b, side);
        work.dir.x = side[0] + (f32)(0.4f * (effect_rand15() / 32767.0f - 0.5f));
        work.dir.y = side[1] + (f32)(0.4f * (effect_rand15() / 32767.0f - 0.5f));
        work.dir.z = side[2] + (f32)(0.4f * (effect_rand15() / 32767.0f - 0.5f));
        mathutil_vec_normalize_len(&work.dir);
        work.per_type_short_a = 24;
        effect_spawn_for_car_pool2(&work);
    }
}
#undef MTXA_ROW
s16 effect_car_spawn_ufo(car)
EffectObject *car;
{
    Vec3 vec;
    EffectObject data;
    f32 unused_float_a, unused_float_b, unused_float_c;

    car_get_effect_pos(car->car_index, &vec);
    memset(&data, 0, sizeof(data));

    data.car_index = car->car_index;
    data.type = 0x25;
    data.user_data = car->user_data;
    data.view_count_mask = 0xffff;
    mathutil_mtxA_set_3x3(&car->mtx);

    mathutil_mtxA_set_translate(&vec);

    {
        Vec3 offset = {0.0f, 5.0f, 0.0f};

        data.pos = offset;
    }
    mathutil_mtxA_tf_point(&data.pos, &data.pos);

    data.rot_vel.y = 0x100;
    return effect_spawn_for_car_pool2(&data);
}
 


void effect_car_spawn_dirt(EffectObject *car)
{
    Vec3 pos;
    EffectObject param;
    u16 count;
    f32 v;

    if (game_frame_count % 5 != 0) {
        return;
    }
    car_get_pos( car->car_index, &pos);
    memset(&param, 0, sizeof(param));
    param.car_index = car->car_index;
    param.type = 0x27;
    param.view_count_mask = 0xFFFF;
    if (camera_get_view_count() >= 2 || car->car_index != camera_get_current_view_car()) {
        count = 1;
    } else {
        count = 1;
    }
    while (count) {
        Vec3 a = {0.0f, 1.0f, 0.0f};
        Vec3 b = {0.0f, -0.07f, 0.0f};

        param.per_type_vec_a = a;
        param.vel = b;
        param.scale = 0.0f;
        param.scale_target = 13.0f;
        v = 0.8f + (f32)(0.2f * (effect_rand15() / 32767.0f));
        param.color.x = 140.0f * v / 255.0f;
        param.color.y = 70.0f * v / 255.0f;
        param.color.z = 20.0f * (0.5f * (1.0f + v)) / 255.0f;
        effect_spawn_for_car(&param);
        count--;
    }
}
