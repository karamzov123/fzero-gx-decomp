/* Built with -fp_contract off (TU-wide build setting, MWCC's default; SMB1's game code from the same engine builds this way). */
#include "version.h"
#include "game/scene_models.h"
#include "rel/main_rel/camera_view.h"
#include "dol/mathutil.h"
#include "msl/string.h"
#include "types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/bg_lig.h"
#include "mathutil_vec_distance_sq.h"
#include "game/rand.h"

/* bg_lig_b.c: stage particle spawners (main.rel, one translation unit) */

#include "game/effect.h"

#include "game/game_main.h"
extern u32 game_rand_seed;

extern s32 camera_is_sphere_visible(void *sphere_pos, f32 radius);
extern u16 effect_rand15(void);
/* one step of the executable's random generator, game_rand_seed */
/* a random number in 0..1 */
#define RAND() ((u16)effect_rand15() / 32767.0f)

/* distance from p to the nearest view (camera_get_view_count views, camera_get_view_pos positions) */
static inline f32 nearest_camera(Vec3 *p) {
    Vec3 cam;
    u32 n;
    u32 i;
    f32 best;

    n = camera_get_view_count();
    camera_get_view_pos(0, &cam);
    best = mathutil_sqrt(mathutil_vec_distance_sq(p, &cam));
    for (i = 1; i < n; i++) {
        camera_get_view_pos(i, &cam);
        best = best < mathutil_sqrt(mathutil_vec_distance_sq(p, &cam)) ? best : mathutil_sqrt(mathutil_vec_distance_sq(p, &cam));
    }
    return best;
}

void bg_lig_spawn_thunder(Vec3 *a, Vec3 *b, s16 kind) {
    EffectObject desc;
    f32 s;

    if (camera_is_sphere_visible(a, 4.0f) == 0 && camera_is_sphere_visible(b, 4.0f) == 0) {
        return;
    }
    if (nearest_camera(a) < 2000.0f || nearest_camera(b) < 2000.0f) {
        return;
    }
    memset(&desc, 0, sizeof(desc));
    desc.car_index = 0;
    desc.type = 0x13;
    desc.view_count_mask = 0xFFFF;
    desc.end = *a;
    desc.per_type_vec_a = *b;
    desc.pos = *b;
    {
        Vec3 zero = {0.0f, 0.0f, 0.0f};
        desc.vel = zero;
    }
    desc.scale = 1.0 + 0.2 * (rand15() / 32767.0f - 0.5);
    desc.roll_factor = 1.0 + 0.2 * (rand15() / 32767.0f - 0.5);
    desc.per_type_state = kind;
    s = 0.8f + 0.2f * RAND();
    desc.color.x = 255.0f * (0.5f * (1.0f + s)) / 255.0f;
    desc.color.y = 224.0f * s / 255.0f;
    desc.color.z = 176.0f * s / 255.0f;
    desc.dir.x = 0.8f * (RAND() - 0.5f);
    desc.dir.y = 0.8f * (RAND() - 0.5f);
    desc.dir.z = 0.8f * (RAND() - 0.5f);
    mathutil_vec_normalize_len(&desc.dir);
    desc.per_type_short_a = 20;
    effect_spawn(&desc);
}

/* LOST CODE (docs/LOST_CODE.md): a function that seems to spawn particles is gone. Only its vectors and numbers are
 * left.
 * STRIPPED-FUNCTION STAND-IN, not original code.
 * Retail .rodata 0x63C8..0x643B holds pooled aggregates and literals from dead-stripped
 * particle spawner(s) between bg_lig_spawn_thunder and bg_lig_spawn_smoke (800.0f, 60.0f and 182.04444885253906
 * are reused by bg_lig_spawn_smoke). The linker strips these functions (strip_allow.txt). */
void bg_lig_b_stripped_spawner_a(Vec3 *out_up, Vec3 *out_zero, f64 *out_d, f32 *out_f) {
    Vec3 up = {0.0f, 1.0f, 0.0f};
    Vec3 zero = {0.0f, 0.0f, 0.0f};

    *out_up = up;
    *out_zero = zero;
    out_f[0] = 800.0f;
    out_d[0] = 0.008;
    out_d[1] = 10.0;
    out_d[2] = 50.0;
    out_f[1] = 60.0f;
    out_f[2] = 2.5f;
    out_f[3] = 85.0f;
    out_f[4] = 21.0f;
    out_d[3] = 0.04;
    out_f[5] = 0.08f;
    out_d[4] = 182.04444885253906;
    out_d[5] = 1.5;
}

/* LOST CODE (docs/LOST_CODE.md): a second function of the same kind is gone. Only one vector is left.
 * STRIPPED-FUNCTION STAND-IN, not original code (see bg_lig_b_stripped_spawner_a).
 * Measured: an unused initialised vector in bg_lig_spawn_smoke leaves the same image. With bg_lig_spawn_smoke's zero vector it would
 * repeat the up and zero pair of bg_lig_b_stripped_spawner_a, but no function in retail shows such an unused vector. */
void bg_lig_b_stripped_spawner_b(Vec3 *out_up) {
    Vec3 up = {0.0f, 1.0f, 0.0f};

    *out_up = up;
}

static inline Vec3 zero_vec(void) {
    Vec3 v = {0.0f, 0.0f, 0.0f};
    return v;
}


void bg_lig_spawn_smoke(Vec3 *pos, f32 scale) {
    EffectObject desc;
    f32 pos_range = 10.0f;
    f32 vel_range = 0.02f;
    f32 speed;
    f32 tint;
    f64 rise;
    u8 n;

    if (game_frame_count % 20 == 0) {
        if (camera_is_sphere_visible(pos, 20.0f * scale) != 0) {
            if (nearest_camera(pos) > 800.0f) {
                return;
            }
            memset(&desc, 0, sizeof(desc));
            desc.car_index = 0;
            desc.type = 13;
            desc.view_count_mask = 0xFFFF;
            rise = 0.09;
            rise *= scale;
            speed = rise;
            desc.model = effect_models->entries[EFFECT_MODEL_45].model;
            n = 1;
            while (n != 0) {
                desc.pos = *pos;
                desc.pos.x += pos_range * (RAND() - 0.5);
                desc.pos.y += pos_range * (RAND() - 0.5);
                desc.pos.z += pos_range * (RAND() - 0.5);
                desc.vel = zero_vec();
                desc.timer = 60.0f * (1.5f + 0.5f * RAND());
                desc.vel.x += vel_range * (RAND() - 0.5);
                desc.vel.z += vel_range * (RAND() - 0.5);
                desc.vel.y += 0.1 + speed * RAND();
                desc.per_type_state = 14;
                desc.pos.x -= desc.vel.x;
                desc.pos.y -= desc.vel.y;
                desc.pos.z -= desc.vel.z;
                desc.scale = 1.0 * scale;
                desc.scale_target = 30.0 * scale;
                tint = 0.8f + 0.2f * RAND();
                desc.color.x = 221.0f * (0.5f * (1.0f + tint)) / 255.0f;
                desc.color.y = 221.0f * tint / 255.0f;
                desc.color.z = 255.0f * tint / 255.0f;
                desc.end.x = 0.05 + 0.02 * RAND();
                desc.end.y = 0.2f;
                desc.per_type_short_a = 182.04444885253906 * (RAND() - 0.5);
                effect_spawn(&desc);
                n--;
            }
        }
    }
}
