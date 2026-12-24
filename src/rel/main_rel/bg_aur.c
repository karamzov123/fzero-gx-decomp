/* Built with -fp_contract off (TU-wide build setting, MWCC's default; SMB1's game code from the same engine builds this way). */
#include "dolphin/gx/GXStruct.h"
#include "types.h"
#include "game/spot_light.h"
#include "game/scene_models.h"
#include "rel/main_rel/frustum.h"
#include "rel/main_rel/camera_view.h"
#include "dolphin/gx/GXFunc.h"
#include "dol/gxutil.h"
#include "dol/mathutil.h"
#include "msl/string.h"
#include "dolphin/os/OSError.h"
#include "version.h"
#include "ppc_intrinsics.h"
#include "rel/main_rel/globals.h"
#include "mathutil.h"
#include "dolphin/gx.h"
#include "dolphin/GXVert.h"
#include "game/rand.h"

#include "game/vec3.h"

typedef Vec3 BgAurVec;



/* Elevator stop (bg_aur_register_entry types 4-8, "ELEV STOP OVER!"): a model object whose shaft
 * texture scrolls. */
typedef struct {
    f32 pos;
    f32 speed;
    f32 arrived;
    f32 base;
    f32 scroll[3];
    f32 scroll_speed[3];
    f32 scroll_speed0[3];
    CourseObject *obj;
    /* set by the registration type of bg_aur_register_entry */
    u8 is_top_or_colony;
    u8 is_tower_base;
    u8 is_cargo;
    u8 is_box;
} BgAurElev;

/* One of the glowing motes that drift around the camera. */
typedef struct {
    BgAurVec pos;
    BgAurVec prev;
    BgAurVec vel;
    f32 alpha;
    f32 size;
    f32 base_size;
    s32 life;
} BgAurMote;

typedef struct {
    void *texture;
    void *texture2;
    f32 camera_speed;
    f32 density;
    s32 active;
    BgAurMote motes[10];
} BgAurMotes;

typedef struct {
    s32 setup;
    s32 timer[32];
    SpotLightList spots;
    BgAurMotes motes;
    BgAurElev elevs[64];
    s32 elev_count;
    s32 started;
    s32 wait;
    f32 top_height_max;
    f32 top_height_min;
    f32 tower_base_height_max;
    f32 tower_base_height_min;
    f32 time;
    f32 duration;
} BgAurWork;


typedef struct {
    u8 pad_0[0x118];
    s32 lap;
} CarProgress;

#include "game/effect.h"

extern u32 game_rand_seed;
#include "game/game_main.h"
extern f32 mathutil_sin(s32 angle);
extern void mathutil_vec_set_len(BgAurVec *src, BgAurVec *dst, f32 scale);
extern void background_init_common(void);
extern void background_update_common(void);
extern void background_draw_common(void);
extern u32 background_get_view_count_mask(void);
extern s16 game_get_submode(void);
extern f32 get_perspective_tan(void);
extern void camera_reset_viewport();
extern void *car_get_progress(s32 index);
#include "game/scene_work.h"
#include "mathutil_data.h"
#ifdef __MWERKS__
extern s16 mathutil_atan2(f32 y, f32 x);
#else
extern s32 mathutil_atan2(f32 y, f32 x);
#endif
extern void mathutil_mtxA_rigid_inv_tf_origin(BgAurVec *pos);
#ifdef __MWERKS__
extern void mathutil_mtxA_rotate_z(s16 angle);
#else
extern void mathutil_mtxA_rotate_z(s32 angle);
#endif
extern void gx_cache_set_tev_kcolor(s32 index, GXColor color);
void bg_aur_init_spot_lights(BgAurWork *work);
void bg_aur_exit_spot_lights(BgAurWork *work);
void bg_aur_update_spot_lights(BgAurWork *work, u32 view_count_mask);
void bg_aur_draw_spot_lights(BgAurWork *work, u32 view_count_mask);
void bg_aur_init_elevators(BgAurWork *work);
void bg_aur_reset_elevator_motion(BgAurWork *work);
void bg_aur_update_elevators(BgAurWork *work);
void bg_aur_restore_elevator_objects(BgAurWork *work);
void bg_aur_update_sparks(void);
void bg_aur_spawn_sparks(BgAurVec *pos, BgAurVec *vel);

void bg_aur_load(void) {
    ((BgAurWork *)current_background.work)->setup = 0;
}

void bg_aur_init(void) {
    BgAurWork *work = (BgAurWork *)current_background.work;

    work->spots.count = 0;
    work->elev_count = 0;
    background_init_common();
    bg_aur_init_spot_lights(work);
    bg_aur_init_elevators(work);
    work->setup = 1;
}

void bg_aur_start(void) {
}

void bg_aur_exit(void) {
    BgAurWork *work = (BgAurWork *)current_background.work;

    bg_aur_exit_spot_lights(work);
    bg_aur_restore_elevator_objects(work);
}

void bg_aur_update(void) {
    BgAurWork *work;
    u32 result;

    work = (BgAurWork *)current_background.work;
    background_update_common();
    result = background_get_view_count_mask();
    bg_aur_update_spot_lights(work, result);
    bg_aur_update_sparks();
    bg_aur_update_elevators(work);
}

void bg_aur_draw(void) {
    BgAurWork *work;
    u32 result;

    work = (BgAurWork *)current_background.work;
    background_draw_common();
    result = background_get_view_count_mask();
    bg_aur_draw_spot_lights(work, result);
}

void bg_aur_noop(void) {
}

void bg_aur_update_sparks(void) {
    s32 i;
    CourseSpawn *point;
    BgAurWork *work;
    s32 x;

    work = (BgAurWork *)current_background.work;
    if (game_get_submode() == 40) {
        return;
    }

    point = stcoli_data->spawns;
    i = 0;
    while (i < stcoli_data->spawn_count) {
        u32 n = game_rand_seed * 0x676A4B6B + 0x33CB;

        game_rand_seed = n;
        x = (n >> 16) & 0x7FFF;
        if (x % 70 == 0) {
            u32 m = n * 0x676A4B6B + 0x33CB;

            game_rand_seed = m;
            x = (m >> 16) & 0x7FFF;
            work->timer[i] = (s16)(20.0f + (10.0f * (x / 32767.0f)));
        }
        if (work->timer[i] != 0) {
            work->timer[i] = work->timer[i] - 1;
            {
                BgAurVec down = {0.0f, -1.0f, 0.0f};

                bg_aur_spawn_sparks(&point->pos, &down);
            }
        }
        i = i + 1;
        point++;
    }
}

static inline f32 bg_aur_randf(void) {
    return rand15() / 32767.0f;
}

static inline f32 bg_aur_random_range(f32 base, f32 range) {
    return base + range * bg_aur_randf();
}

static inline void bg_aur_copy_vec(const BgAurVec *src, BgAurVec *dst) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

void bg_aur_spawn_sparks(BgAurVec *pos, BgAurVec *vel) {
    BgAurVec view;
    EffectObject p;
    f32 size;
    f32 t;
    f32 spread;
    u8 i;

    spread = 7.0f;

    mathutil_mtxA_from_mtxB();
    if (test_sphere_in_frustum(pos, 10.0f) == 0) {
        return;
    }
    mathutil_mtxA_tf_point(pos, &view);
    if (view.z > -1.1920929e-07f) {
        return;
    }
    size = 2400.0f / (-view.z * get_perspective_tan());
    if (size < 10.0f) {
        if (game_frame_count % 3 != 0) {
            return;
        }
    } else if (size < 50.0f) {
        if (game_frame_count & 1) {
            return;
        }
    }

    memset(&p, 0, sizeof(p));
    p.type = 15;
    p.view_count_mask = 0xFFFF;
    p.flags |= 0x1000;
    for (i = 2; i != 0; i--) {
        bg_aur_copy_vec(pos, &p.pos);
        p.timer = 0.5f * (60.0f * bg_aur_random_range(0.2f, 0.8f));
        p.prev_pos = p.pos;
        t = 10.0f * bg_aur_random_range(0.7f, 0.3f);
        mathutil_vec_set_len(vel, vel, t);
        p.vel.x = vel->x;
        p.vel.y = vel->y;
        p.vel.z = vel->z;
        p.vel.x += spread * (bg_aur_randf() - 0.5);
        p.vel.y += spread * (bg_aur_randf() - 0.5);
        p.vel.z += spread * (bg_aur_randf() - 0.5);
        p.pos.x -= p.vel.x;
        p.pos.y -= p.vel.y;
        p.pos.z -= p.vel.z;
        t = 0.8f + 0.2f * bg_aur_randf();
        p.color.x = (255.0f * (0.5f * (1.0f + t))) / 255.0f;
        p.color.y = (102.0f * t) / 255.0f;
        p.color.z = 0.0f;
        p.drag = 0.0005f * bg_aur_randf();
        p.drag_target = 0.003f;
        effect_spawn(&p);
    }
}

void bg_aur_init_spot_lights(BgAurWork *work) {
    s32 count;
    SpotLight *light;

    count = work->spots.count;
    light = work->spots.lights;
    while (count > 0) {
        light->point_count = 1;
        spot_light_init_peek(light);
        count -= 1;
        light += 1;
    }
}

void bg_aur_exit_spot_lights(BgAurWork *work) {
    s32 count;
    SpotLight *light;

    count = work->spots.count;
    light = work->spots.lights;
    while (count > 0) {
        spot_light_exit(light);
        count -= 1;
        light += 1;
    }
}

void bg_aur_update_spot_lights(BgAurWork *work, u32 view_count_mask) {
    s32 count;
    SpotLight *light;

    count = work->spots.count;
    light = work->spots.lights;
    while (count > 0) {
        if (((light->flags >> 28) & 1) != 0) {
            light->color.x = 0.65f;
            light->color.y = 0.75f;
            light->color.z = 1.0f;
        } else if (((light->flags >> 29) & 1) != 0) {
            light->color.x = 1.0f;
            light->color.y = 0.0f;
            light->color.z = 0.0f;
        } else {
            light->color.x = PPC_FABS(mathutil_sin(182.044449f * game_frame_count));
            light->color.y = PPC_FABS(mathutil_sin(182.044449f * game_frame_count * 0.5));
            light->color.z = PPC_FABS(mathutil_sin(182.044449f * game_frame_count * 2.0));
        }
        spot_light_update_rot(light, view_count_mask);
        count -= 1;
        light += 1;
    }
}

#define BG_AUR_CLAMP(value, min, max) ((value) < (min) ? (min) : (value) > (max) ? (max) : (value))
#define BG_AUR_MOTE_CUBE 6.0f /* the motes fill cubes of this size, repeated around the camera */

/* REVIEW NOTE: the next three functions are reconstructed. Nothing calls them and the linker strips them
 * (strip_allow.txt).
 * Evidence: retail .rodata keeps 22 constants here (0xCFC8..0xD028) that no code reads. The start, update and draw
 * functions of the motes in spline_b.c (bg_fir_init_motes, bg_fir_update_motes, bg_fir_draw_motes) and bg_cas_d.c (bg_met_init_motes, bg_met_update_motes,
 * bg_met_draw_motes) read the same constants in the same order, apart from those that this file had already pooled. Their work
 * area is five words and an array of 0x34-byte motes: with ten motes it is 0x21C bytes, the size of the part of
 * BgAurWork that nothing else uses.
 * Inferred: the code itself, which is that of the two siblings with this file's constants, and the names. A value that
 * was already pooled leaves no trace, so the 0.05f drift, the 0.0005f pull, the 15 frames of fade and the texture are the
 * siblings' or the nearest pooled value. */
static void bg_aur_init_motes(BgAurMotes *motes) {
    struct BgAurMoteModel {
        u8 pad_00[0x24];
        void *texture;
    };
    s32 i;
    BgAurMote *mote;
    void *texture;

    if (camera_get_view_count() < 2) {
        motes->active = 1;
    } else {
        motes->active = 0;
        return;
    }

    motes->density = 0.0f;
    texture = ((struct BgAurMoteModel *)effect_models->entries[EFFECT_MODEL_20].model)->texture;
    motes->texture = texture;
    motes->texture2 = texture;

    for (i = 0, mote = motes->motes; i < 10; i++, mote++) {
        mote->pos.x = BG_AUR_MOTE_CUBE * bg_aur_randf();
        mote->pos.y = BG_AUR_MOTE_CUBE * bg_aur_randf();
        mote->pos.z = BG_AUR_MOTE_CUBE * bg_aur_randf();
        mote->prev = mote->pos;
        mote->vel.x = 0.0f;
        mote->vel.y = 0.0f;
        mote->vel.z = 0.0f;
        mote->alpha = 0.0f;
        mote->base_size = 0.05f * (1.0f + bg_aur_randf());
        mote->size = mote->base_size;
        mote->life = 15.0f * bg_aur_randf();
    }
}

static inline void bg_aur_mote_wrap(f32 *value) {
    while (*value < 0.0f) {
        *value += BG_AUR_MOTE_CUBE;
    }
    while (*value > BG_AUR_MOTE_CUBE) {
        *value -= BG_AUR_MOTE_CUBE;
    }
}

/* Keeps a number of motes alive that falls with the camera's speed, and moves them. */
static void bg_aur_update_motes(BgAurMotes *motes) {
    BgAurVec camera;
    BgAurVec last_camera;
    BgAurMote *mote;
    s32 count;
    s32 i;
    f32 speed;

    mathutil_mtxA_from_mtx(game_scene_work->prev_view_mtx);
    mathutil_mtxA_rigid_inv_tf_origin(&last_camera);
    mathutil_mtxA_from_mtx(av_system_mathutil_data->mtxB);
    mathutil_mtxA_rigid_inv_tf_origin(&camera);
    motes->camera_speed = mathutil_sqrt(mathutil_sum_of_sq_3(camera.x - last_camera.x, camera.y - last_camera.y,
                                                            camera.z - last_camera.z));
    motes->density += 0.1f * (1.0f - motes->density);
    count = 10.0f * motes->density;
    if (motes->camera_speed > 0.5) {
        count = count * (1.0f / BG_AUR_CLAMP(motes->camera_speed - 2.0f, 1.5f, 2.0f));
    }

    for (i = 10, mote = motes->motes; i > 0; i--, mote++) {
        if (count > i && mote->life == 0) {
            mote->pos.x = BG_AUR_MOTE_CUBE * bg_aur_randf();
            mote->pos.y = BG_AUR_MOTE_CUBE * bg_aur_randf();
            mote->pos.z = BG_AUR_MOTE_CUBE * bg_aur_randf();
            mote->prev = mote->pos;
            mote->vel.x = 0.4f * (bg_aur_randf() - 0.5f);
            mote->vel.y = -0.1f + 0.4f * (bg_aur_randf() - 0.5f);
            mote->vel.z = 0.4f * (bg_aur_randf() - 0.5f);
            mote->alpha = 0.0f;
            mote->base_size = 0.05f * (1.0f + bg_aur_randf());
            mote->size = mote->base_size;
            mote->life = 30.0f + 180.0f * bg_aur_randf();
        }
        if (mote->life > 0) {
            speed = mathutil_sqrt(mathutil_sum_of_sq_3(mote->vel.x, mote->vel.y, mote->vel.z));
            mote->size = mote->base_size * (1.0f - 1.0f / (1.0f + 2.5f * speed) * bg_aur_randf());
            mote->vel.x += 0.08f * (speed * (bg_aur_randf() - 0.5f));
            mote->vel.y += 0.08f * (speed * (bg_aur_randf() - 0.5f));
            mote->vel.z += 0.08f * (speed * (bg_aur_randf() - 0.5f));
            mote->vel.y -= 0.0005f;
            mote->vel.x += 0.08f * (0.0f - mote->vel.x);
            mote->vel.y += 0.08f * (-0.2f - mote->vel.y);
            mote->vel.z += 0.08f * (0.0f - mote->vel.z);
            mote->prev = mote->pos;
            mote->pos.x += mote->vel.x + 0.05f * (bg_aur_randf() - 0.5f);
            mote->pos.y += mote->vel.y + 0.05f * (bg_aur_randf() - 0.5f);
            mote->pos.z += mote->vel.z + 0.05f * (bg_aur_randf() - 0.5f);
            bg_aur_mote_wrap(&mote->pos.x);
            bg_aur_mote_wrap(&mote->pos.y);
            bg_aur_mote_wrap(&mote->pos.z);
            mote->life--;
            if (mote->life < 15.0f) {
                mote->alpha *= (f32)mote->life / (mote->life + 1);
            } else {
                mote->alpha += 0.2f * (1.0f - mote->alpha);
            }
            if (mote->life <= 0) {
                mote->alpha = 0.0f;
                mote->life = 0;
            }
        }
    }
}

/* Eight off-screen vertices, drawn after each change of the colour register. */
static inline void bg_aur_motes_flush(void) {
    s32 i;

    GXBegin(0x90, 0, 8);
    for (i = 0; i < 8; i++) {
        GXPosition3f32(0.0f, 0.0f, -10.0f);
        GXTexCoord2f32(0.0f, 0.0f);
    }
}

/* the near corner of the cube that holds a coordinate */
static inline f32 bg_aur_mote_snap(f32 value) {
    if (value < 0.0f) {
        value -= BG_AUR_MOTE_CUBE;
    }
    return BG_AUR_MOTE_CUBE * (s32)(0.16666667f * value);
}

static inline void bg_aur_mote_vertex(BgAurVec *pos, f32 s, f32 t) {
    GXPosition3f32(pos->x, pos->y, pos->z);
    GXTexCoord2f32(s, t);
}

/* Draws the motes in the 27 cubes around the camera, stretched along the path they took on the screen. */
static void bg_aur_draw_motes(BgAurMotes *motes) {
    BgAurVec quad[4];
    f32 base[3][4];
    f32 last_base[3][4];
    f32 mtx[3][4];
    f32 last_mtx[3][4];
    BgAurVec pos;
    BgAurVec last;
    BgAurVec corner;
    BgAurVec offset;
    BgAurVec path;
    GXColor color;
    GXColor new_color;
    BgAurMote *mote;
    f32 fade;
    f32 alpha;
    f32 size;
    f32 dist;
    f32 length;
    s16 angle;
    s32 i;
    s32 j;
    s32 k;
    s32 n;

    fade = 1.0f - (motes->camera_speed - 1.0f) * 0.049999997f;
    fade = BG_AUR_CLAMP(fade, 0.8f, 1.0f);

    gx_cache_load_tex_obj(motes->texture, 0);
    gx_cache_set_blend_mode(1, 1, 1, 0);
    gx_cache_set_z_mode(1, 3, 0);
    gxutil_set_fog_enable(0);
    gx_cache_set_cull_mode(0);
    gx_cache_set_tev_direct(0);
    gx_cache_set_tex_coord_gen2(0, 1, 4, 60, 0, 125);
    gx_cache_set_tev_order(0, 0, 0, 255);
    gx_cache_set_tev_kcolor_sel(0, 12);
    gx_cache_set_tev_kalpha_sel(0, 28);
    gx_cache_set_tev_color_in(0, 15, 8, 14, 15);
    gx_cache_set_tev_color_op(0, 0, 0, 0, 1, 0);
    gx_cache_set_tev_alpha_in(0, 7, 4, 6, 7);
    gx_cache_set_tev_alpha_op(0, 0, 0, 0, 1, 0);
    gx_cache_set_num_tev_stages(1);
    gx_cache_set_num_tex_gens(1);
    gx_cache_set_num_ind_stages(0);
    gx_cache_set_num_chans(0);
    gxutil_draw_noop();
    gxutil_set_vtx_desc_direct(0x2200);
    mathutil_mtxA_from_identity();
    GXLoadPosMtxImm(av_system_mathutil_data->mtxA, 0);

    color.r = 0;
    color.g = 0;
    color.b = 0;
    color.a = 255;
    gx_cache_set_tev_kcolor(0, color);
    bg_aur_motes_flush();

    mathutil_mtxA_from_mtx(av_system_mathutil_data->mtxB);
    mathutil_mtxA_rigid_inv_tf_origin(&corner);
    corner.x = bg_aur_mote_snap(corner.x);
    corner.y = bg_aur_mote_snap(corner.y);
    corner.z = bg_aur_mote_snap(corner.z);
    mathutil_mtxA_translate(&corner);
    mathutil_mtxA_to_mtx(base);
    mathutil_mtxA_from_mtx(game_scene_work->prev_view_mtx);
    mathutil_mtxA_translate(&corner);
    mathutil_mtxA_to_mtx(last_base);

    for (i = -1; i <= 1; i++) {
        offset.z = BG_AUR_MOTE_CUBE * i;
        for (j = -1; j <= 1; j++) {
            offset.y = BG_AUR_MOTE_CUBE * j;
            for (k = -1; k <= 1; k++) {
                offset.x = BG_AUR_MOTE_CUBE * k;
                mathutil_mtxA_from_mtx(base);
                mathutil_mtxA_translate(&offset);
                mathutil_mtxA_to_mtx(mtx);
                mathutil_mtxA_from_mtx(last_base);
                mathutil_mtxA_translate(&offset);
                mathutil_mtxA_to_mtx(last_mtx);

                for (n = 10, mote = motes->motes; n > 0; n--, mote++) {
                    alpha = mote->alpha * fade;
                    if (alpha <= 0.0f) {
                        continue;
                    }
                    size = 2.0f * mote->size;
                    mathutil_mtxA_from_mtx(mtx);
                    if (test_sphere_in_frustum(&mote->pos,
                                   size * BG_AUR_CLAMP(3.8f * motes->camera_speed + 1.0f, 1.0f, 20.0f)) == 0) {
                        continue;
                    }
                    mathutil_mtxA_tf_point(&mote->pos, &pos);
                    if (pos.z >= -0.1) {
                        continue;
                    }
                    dist = mathutil_sqrt(mathutil_sum_of_sq_3(pos.x, pos.y, pos.z));
                    if (dist > 10.0f) {
                        continue;
                    }
                    if (dist > 9.0f) {
                        alpha *= 10.0f - dist;
                    } else if (dist < 1.0f) {
                        alpha *= dist;
                    }
                    mathutil_mtxA_from_mtx(last_mtx);
                    last.x = mote->pos.x - mote->vel.x;
                    last.y = mote->pos.y - mote->vel.y;
                    last.z = mote->pos.z - mote->vel.z;
                    mathutil_mtxA_tf_point(&last, &last);
                    if (last.z >= -0.1) {
                        continue;
                    }

                    quad[0].x = quad[3].x = pos.x - size;
                    quad[1].x = quad[2].x = pos.x + size;
                    quad[0].y = quad[1].y = pos.y - size;
                    quad[2].y = quad[3].y = pos.y + size;
                    quad[0].z = quad[1].z = quad[2].z = quad[3].z = pos.z;
                    path.x = last.x * (pos.z / last.z) - pos.x;
                    path.y = last.y * (pos.z / last.z) - pos.y;
                    if (path.x != 0.0f || path.y != 0.0f) {
                        path.z = 0.0f;
                        length = mathutil_vec_normalize_len(&path) + 2.0f * size;
                        pos.x -= size * path.x;
                        pos.y -= size * path.y;
                        angle = mathutil_atan2(path.y, path.x);
                        mathutil_mtxA_from_translate(&pos);
                        mathutil_mtxA_rotate_z(angle);
                        mathutil_mtxA_scale_xyz(length / (2.0f * size), 1.0f, 1.0f);
                        mathutil_mtxA_rotate_z(-angle);
                        mathutil_mtxA_translate_neg(&pos);
                        mathutil_mtxA_tf_point(&quad[0], &quad[0]);
                        mathutil_mtxA_tf_point(&quad[1], &quad[1]);
                        mathutil_mtxA_tf_point(&quad[2], &quad[2]);
                        mathutil_mtxA_tf_point(&quad[3], &quad[3]);
                    }

                    new_color.r = 51.0f * alpha;
                    new_color.g = 127.5f * alpha;
                    new_color.b = 191.25f * alpha;
                    if (color.r != new_color.r || color.g != new_color.g || color.b != new_color.b) {
                        new_color.a = 255;
                        color = new_color;
                        gx_cache_set_tev_kcolor(0, color);
                        bg_aur_motes_flush();
                    }
                    GXBegin(0x80, 0, 4);
                    bg_aur_mote_vertex(&quad[0], 0.0f, 0.0f);
                    bg_aur_mote_vertex(&quad[1], 1.0f, 0.0f);
                    bg_aur_mote_vertex(&quad[2], 1.0f, 1.0f);
                    bg_aur_mote_vertex(&quad[3], 0.0f, 1.0f);
                }
            }
        }
    }
}

void bg_aur_draw_spot_lights(BgAurWork *work, u32 view_count_mask) {
    s32 count;
    SpotLight *light;

    count = work->spots.count;
    light = work->spots.lights;
    while (count > 0) {
        spot_light_draw(light, view_count_mask);
        count -= 1;
        light += 1;
    }
}

void bg_aur_init_elevators(BgAurWork *work) {
    work->started = 0;
    work->wait = -1;
    bg_aur_reset_elevator_motion(work);
    bg_aur_restore_elevator_objects(work);
}

void bg_aur_reset_elevator_motion(BgAurWork *work) {
    BgAurElev *elev;
    u32 *flags;
    s32 i;

    work->top_height_max = 12250.0f;
    work->top_height_min = 0.0f;
    work->tower_base_height_max = 0.0f;
    work->tower_base_height_min = -12250.0f;
    work->duration = 300.0f;

    for (i = 0; i < 64; i++) {
        elev = &work->elevs[i];
        flags = &elev->obj->flags;
        if (elev->is_top_or_colony != 0) {
            elev->pos = work->top_height_max;
            elev->speed = 0.0f;
            elev->arrived = 0.0f;
            *flags |= ((u32)1 << 31);
        }
        if (elev->is_tower_base != 0) {
            elev->pos = 0.0f;
            elev->speed = 0.0f;
            elev->arrived = 0.0f;
            elev->base = 0.0f;
        }
        if (elev->is_tower_base != 0 || elev->is_cargo != 0) {
            elev->scroll[0] = 0.0f;
            elev->scroll_speed[0] = 0.0f;
            elev->scroll[1] = 0.0f;
            elev->scroll_speed[1] = 0.0f;
            elev->scroll[2] = 0.0f;
            elev->scroll_speed[2] = 0.0f;
        }
        if (elev->is_box != 0) {
            *flags &= 0x7FFFFFFF;
        }
    }
}

void bg_aur_update_elevators(BgAurWork *work) {
    s32 i;
    s32 count;
    CarProgress *progress;

    if (work->started == 0 && work->wait == -1) {
        count = camera_get_view_count();
        if (count == 1) {
            for (i = 0; i < count; i++) {
                camera_setup_view(i);
                {
                    s32 car = camera_get_current_view_car();
                    if (car >= 0) {
                        progress = (CarProgress *)car_get_progress(car);
                        if (progress != 0 && progress->lap + 1 == 3) {
                            work->wait = 0;
                            break;
                        }
                    }
                }
                camera_reset_viewport(i);
            }
        }
    }
    if (work->started == 0 && work->wait != -1) {
        work->wait++;
        if (work->wait > 1000) {
            work->started = 1;
            work->wait = -1;
        }
    }
    if (work->started != 0) {
        work->time = BG_AUR_CLAMP(1.0f + work->time, 0.0f, 1000.0f);
    }
    if (work->started != 0) {
        for (i = 0; i < work->elev_count; i++) {
            BgAurElev *elev = &work->elevs[i];
            CourseObject *obj = elev->obj;
            if (elev->is_top_or_colony || elev->is_tower_base) {
                f32 duration;
                f32 elapsed;
                elapsed = work->time;
                duration = work->duration;
                if (elapsed < duration) {
                    elev->speed = -30.0f * elapsed / duration;
                } else {
                    f32 speed = (-30.0f * elapsed / duration) +
                        (15.0f * (elapsed - duration) / duration);
                    f32 limit = 0.0f;
                    if (elev->is_top_or_colony) {
                        limit = 0.01f * (work->top_height_min - elev->pos);
                    } else if (elev->is_tower_base) {
                        limit = 0.01f * (work->tower_base_height_min - elev->pos);
                    }
                    elev->speed = speed > limit ? speed : limit;
                }
                if (elev->speed > 0.0f || elev->arrived) {
                    elev->speed = 0.0f;
                }
                if (elev->is_top_or_colony) {
                    elev->pos = BG_AUR_CLAMP(elev->speed + elev->pos, work->top_height_min, work->top_height_max);
                    if (elev->pos == work->top_height_min) {
                        elev->arrived = 1.0f;
                    }
                } else if (elev->is_tower_base) {
                    elev->pos = BG_AUR_CLAMP(elev->speed + elev->pos, work->tower_base_height_min, work->tower_base_height_max);
                    if (elev->pos == work->tower_base_height_min) {
                        elev->arrived = 1.0f;
                    }
                }
            }
            if (elev->is_tower_base || elev->is_cargo) {
                if (elev->is_tower_base) {
                    s32 layer;
                    f32 zero;
                    zero = 0.0f;
                    for (layer = 0; layer < 3; layer++) {
                        f32 elapsed = work->time;
                        f32 duration = work->duration;
                        if (elapsed < duration) {
                            f32 initial = elev->scroll_speed0[layer];
                            elapsed = initial * elapsed;
                            elapsed /= duration;
                            elapsed = initial - elapsed;
                            elev->scroll_speed[layer] = elapsed;
                        } else {
                            elev->scroll_speed[layer] = zero;
                        }
                    }
                }
                if (elev->is_cargo) {
                    s32 layer;
                    f32 zero;
                    f32 factor = 0.9f;
                    zero = 0.0f;
                    for (layer = 0; layer < 3; layer++) {
                        f32 duration = work->duration;
                        if (factor * work->time < duration) {
                            elev->scroll_speed[layer] = elev->scroll_speed0[layer];
                        } else {
                            f32 initial = elev->scroll_speed0[layer];
                            f32 value = initial - initial * (factor * work->time - duration) / duration;
                            elev->scroll_speed[layer] = (zero > value) ? zero : value;
                        }
                    }
                }
                {
                    s32 layer;
                    f32 scale = 60.0f;
                    elev->scroll[0] += elev->scroll_speed[0];
                    elev->scroll[1] += elev->scroll_speed[1];
                    elev->scroll[2] += elev->scroll_speed[2];
                    for (layer = 0; layer < 3; layer++) {
                        if (obj->motion != NULL && obj->motion->uv_scroll[layer] != NULL) {
                            obj->motion->uv_scroll[layer][1] = scale * elev->scroll[layer] / current_background.frames_f32[0];
                        }
                    }
                }
            }
            if (elev->is_top_or_colony) {
                obj->flags &= 0x7FFFFFFF;
            }
            if (elev->is_box) {
                obj->flags |= 0x80000000;
            }
        }
    }
    for (i = 0; i < work->elev_count; i++) {}
    for (i = 0; i < work->elev_count; i++) {
        BgAurElev *elev = &work->elevs[i];
        CourseObject *obj = elev->obj;
        if (elev->is_top_or_colony || elev->is_tower_base) {
            obj->pos.y = elev->base + elev->pos;
        }
    }
}

void bg_aur_restore_elevator_objects(BgAurWork *work) {
    s32 i;
    s32 j;

    work->started = 0;
    work->wait = -1;
    for (i = 0; i < work->elev_count; i++) {
        BgAurElev *elev = &work->elevs[i];
        CourseObject *obj = elev->obj;

        if (elev->is_top_or_colony != 0) {
            obj->pos.y = elev->base;
            obj->flags |= (u32)1 << 31;
        }
        if (elev->is_tower_base != 0 || elev->is_cargo != 0) {
            f32 scale = 60.0f;
            for (j = 0; j < 3; j++) {
                if (obj->motion != NULL && obj->motion->uv_scroll[j] != NULL) {
                    obj->motion->uv_scroll[j][1] = scale * elev->scroll_speed0[j];
                }
            }
        }
        if (elev->is_box != 0) {
            obj->flags &= ~((u32)1 << 31);
        }
    }
}

s32 bg_aur_register_model(u32 kind, void *model) {
    return 1;
}

s32 bg_aur_register_entry(s32 type, CourseObject *obj) {
    BgAurWork *work;
    BgAurElev *elev;

    if (obj == NULL) {
        return 1;
    }
    work = (BgAurWork *)current_background.work;
    switch (type) {
    case 0:
        work->spots.lights[work->spots.count].flags |= 0x40000000;
        work->spots.lights[work->spots.count].flags |= 0x10000000;
        work->spots.lights[work->spots.count].object = obj;
        work->spots.count++;
        if (work->spots.count >= 32) {
            OSPanic("bg_aur.c", 0x542, "SPOT LIGHT OVER!");
        }
        break;
    case 1:
        work->spots.lights[work->spots.count].flags |= 0x40000000;
        work->spots.lights[work->spots.count].flags |= 0x20000000;
        work->spots.lights[work->spots.count].object = obj;
        work->spots.count++;
        if (work->spots.count >= 32) {
            OSPanic("bg_aur.c", 0x549, "SPOT LIGHT OVER!");
        }
        break;
    case 2:
        work->spots.lights[work->spots.count].flags |= 0x40000000;
        work->spots.lights[work->spots.count].flags |= 0x10000000;
        work->spots.lights[work->spots.count].flags |= 0x08000000;
        work->spots.lights[work->spots.count].object = obj;
        work->spots.count++;
        if (work->spots.count >= 32) {
            OSPanic("bg_aur.c", 0x551, "SPOT LIGHT OVER!");
        }
        break;
    case 3:
        work->spots.lights[work->spots.count].flags |= 0x40000000;
        work->spots.lights[work->spots.count].flags |= 0x20000000;
        work->spots.lights[work->spots.count].flags |= 0x08000000;
        work->spots.lights[work->spots.count].object = obj;
        work->spots.count++;
        if (work->spots.count >= 32) {
            OSPanic("bg_aur.c", 0x559, "SPOT LIGHT OVER!");
        }
        break;
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
        elev = &work->elevs[work->elev_count];
        obj->matrix = 0;
        elev->obj = obj;
        if (type == 4 || type == 5) {
            elev->is_top_or_colony = 1;
        } else if (type == 6) {
            elev->is_tower_base = 1;
        } else if (type == 7) {
            elev->is_cargo = 1;
        } else if (type == 8) {
            elev->is_box = 1;
        }
        if (work->setup == 0) {
            s32 i;
            elev->base = obj->pos.y;
            /* frame counts -> seconds */
            for (i = 0; i < 3; i++) {
                if (obj->motion != NULL && obj->motion->uv_scroll[i] != NULL) {
                    elev->scroll_speed0[i] = obj->motion->uv_scroll[i][1] / 60.0f;
                }
            }
        }
        work->elev_count++;
        if (work->elev_count >= 64) {
            OSPanic("bg_aur.c", 0x57F, "ELEV STOP OVER! in bg_aur.c");
        }
        break;
    }
    return 1;
}
