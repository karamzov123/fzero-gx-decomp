#include "dolphin/gx/GXEnum.h"
#include "game/inline_math.h"
#include "game/mtx34.h"
#include "dol/mathutil_angle.h"
#include "dol/av.h"
#include "rel/main_rel/_prolog_api.h"
#include "rel/main_rel/objput_api.h"
#include "rel/main_rel/background_api.h"
#include "rel/main_rel/background.h"
#include "minmax.h"
#include "dolphin/gx/GXStruct.h"
#include "game/main_rel/course_work.h"
#include "types.h"
#include "game/main_rel/sprites.h"
#include "layout_check.h"
#include "game/scene_models.h"
#include "rel/main_rel/frustum.h"
#include "rel/main_rel/camera_view.h"
#include "dolphin/gx/GXFunc.h"
#include "dol/gxutil.h"
#include "dol/mathutil.h"
#include "msl/string.h"
#include "version.h"
#include "mathutil.h"
#include "mathutil_vec_distance_sq.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/spline.h"
#include "dolphin/hw_regs.h"
#include "psvec.h"
#include "rel/main_rel/bg_cas.h"
#include "dol/av_model.h"
#include "game/main_rel/course_work.h"
#include "game/vec3.h"
#include "dolphin/gx.h"
#include "dolphin/GXVert.h"
#include "lc_mtx.h"



#include "game/scene_work.h"
#include "mathutil_data.h"
#include "dol/gx_state_cache.h"
#include "rel/main_rel/coli_api.h"
extern void bg_met_setup_sprite_tev(int, int);
#ifdef __MWERKS__
extern u32 effect_rand15(void);
#else
extern u16 effect_rand15(void);
#endif
extern void bg_met_init_comets(BgMetWork *);
extern void bg_met_update_comets(BgMetWork *);
extern void bg_met_draw_comets(BgMetWork *);
extern void bg_met_init_comet_particles(BgMetComet *);
extern void bg_met_update_comet_particles(BgMetComet *);
extern void bg_met_draw_comet_particles(BgMetComet *);
extern void bg_met_init_motes(BgMetMotes *);
extern void bg_met_update_motes(BgMetMotes *);
extern void bg_met_draw_motes(BgMetMotes *);


// bg_met_load: No-op return
void bg_met_load(void) {
    return;
}

void bg_met_init(void) {
    BgMetWork *obj;

    obj = current_background.work;
    background_init_common();
    bg_met_init_motes(&obj->motes);
    bg_met_init_comets(obj);
    obj->add_color_timer = 0;
    obj->comet_density = 0.0f;
}

void bg_met_start(void) {
}


/* REVIEW NOTE: inferred helper. The callee takes its color by value, and retail keeps this one below the copy it
 * passes; a color declared in bg_met_update itself is placed above it. */
static inline void bg_met_set_add_color(f32 fade) {
    GXColor color = {0, 0, 0, 0};

    color.r = 110.0f * fade;
    color.g = 60.0f * fade;
    color.b = 15.0f * fade;
    background_set_add_color(color);
}

void bg_met_update(void) {
    BgMetWork *obj;
    f32 fade;

    obj = current_background.work;
    background_update_common();
    if (obj->motes.active != 0) {
        bg_met_update_motes(&obj->motes);
    }
    bg_met_update_comets(obj);
    fade = 0.0f;
    if (obj->add_color_timer < 0x1E78) {
        obj->add_color_timer++;
    }
    if (obj->add_color_timer > 0x4B0) {
        fade = CLAMP_LOW_FIRST((s16)(obj->add_color_timer - 0x4B0) / 6600.0f, 0.0f, 1.0f);
    }
    bg_met_set_add_color(fade);
}

// bg_met_exit: Empty return
void bg_met_exit(void) {
}

// Draws the background, the motes with one view, and the comets.
void bg_met_draw(void) {
    BgMetWork *background_object = current_background.work;

    background_draw_common();
    if (background_object->motes.active != 0) {
        bg_met_draw_motes(&background_object->motes);
    }
    bg_met_draw_comets(background_object);
}

void bg_met_noop(void) {
}


/* uniform random value in [0, 1] */
#define RANDF() ((f32)(u16)effect_rand15() / 32767.0f)

/* Literal pool of the retail TU (bg_met_literal_pool): MWCC pools literals in
 * first-use order across the TU, so the earlier functions' literals come first. */


void bg_met_spawn_comet(BgMetComet *comet, s32 on_path) {
    CourseSpawn *e;
    Vec3 d;

    e = stcoli_data->spawns;
    e += (u16)effect_rand15() % stcoli_data->spawn_count;
    comet->is_on_path = on_path;
    if (on_path != 0) {
        comet->life = 100.0f + 300.0f * RANDF();
        comet->pos = e->pos;
        comet->prev = comet->pos;
        d.x = e->scale.x - e->pos.x;
        d.y = e->scale.y - e->pos.y;
        d.z = e->scale.z - e->pos.z;
        {
            mathutil_vec_set_len((e->rot_y >> 7) * (15.0f + 4.0f * RANDF()) / 10.0f, &d, &comet->vel);
        }
        comet->size = 2.0f + 2.0f * RANDF();
        comet->size *= (e->rot_x >> 7) / 10.0f;
    } else {
        comet->life = 200.0f + 400.0f * RANDF();
        {
            Vec3 dir = {0.0f, 0.0f, -1.0f};

            d = dir;
        }
        mathutil_mtxA_from_rotate_y(effect_rand15());
        mathutil_mtxA_tf_vec(&d, &d);
        mathutil_vec_set_len(2500.0f + 1000.0f * RANDF(), &d, &comet->pos);
        comet->pos.y = 1400.0f + 300.0f * RANDF();
        comet->vel.x = RANDF() - 0.5 - 5.0;
        comet->vel.y = -(4.0f + 7.0f * RANDF());
        comet->vel.z = RANDF() - 0.5;
        comet->size = 2.0f + 2.5f * RANDF();
    }
    comet->rot_x = effect_rand15();
    comet->rot_y = effect_rand15();
    comet->spin_x = (s32)(768.0f * RANDF()) + 256;
    comet->spin_y = (s32)(768.0f * RANDF()) + 256;
    comet->alpha = 0.0f;
}

void bg_met_init_comets(BgMetWork *group) {
    s32 count;
    s32 index;
    BgMetComet *entry;

    entry = group->comets;
    memset(entry, 0, sizeof(group->comets));
    index = 0;
    while (index < (count = stcoli_data->spawn_count)) {
        bg_met_spawn_comet(entry, 1);
        bg_met_init_comet_particles(entry);
        index++;
        entry++;
    }
    while (count < 0x64) {
        bg_met_spawn_comet(entry, 0);
        bg_met_init_comet_particles(entry);
        count++;
        entry++;
    }
}

void bg_met_update_comets(BgMetWork *group) {
    Vec3 view_pos;
    s32 i;
    s32 active_count;
    BgMetComet *em;
    u32 wait_usec;
    f32 target_density;
    f32 max_density;
    f32 delta;
    f32 max_count;
    f32 density;

    em = group->comets;
    wait_usec = main_get_frame_wait_usec();
    if (wait_usec < 0xDACU) {
        target_density = 0.1f;
    } else if (wait_usec < 0x1388U) {
        target_density = 0.5f;
    } else {
        target_density = 1.0f;
    }
    if (main_get_frame_retrace_count() > 1U) {
        target_density = 0.0f;
    }
    camera_get_view_pos(0U, &view_pos);
    if (coli_get_trigger_area_flags(&view_pos, 1U) != 0U) {
        max_density = 0.0f;
    } else if (coli_get_trigger_area_flags(&view_pos, 2U) != 0U) {
        max_density = 0.25f;
    } else if (coli_get_trigger_area_flags(&view_pos, 4U) != 0U) {
        max_density = 0.5f;
    } else {
        max_density = 1.0f;
    }
    if (target_density > max_density) {
        target_density = max_density;
    }
    density = group->comet_density;
    i = 0;
    delta = 0.1f * (target_density - density);
    max_count = 100.0f;
    group->comet_density = density + delta;
    active_count = max_count * group->comet_density;
    do {
        s32 count = em->life;
        if (count != 0) {
            em->life = count - 1;
        }
        if (i <= active_count) {
            if (em->life <= 0) {
                bg_met_spawn_comet(em, em->is_on_path);
            }
        } else if (em->life > 0x1E) {
            em->life = 0x1E;
        }
        if (em->life > 0) {
            em->pos.x += em->vel.x;
            em->pos.y += em->vel.y;
            em->pos.z += em->vel.z;
            em->rot_x = em->rot_x + em->spin_x;
            em->rot_y = em->rot_y + em->spin_y;
            em->prev = em->pos;
            if (em->life >= 0x3C) {
                if (em->alpha < 1.0f) {
                    em->alpha += 0.05f;
                }
                if (em->alpha > 1.0f) {
                    em->alpha = 1.0f;
                }
                if (em->pos.y < -2000.0f) {
                    em->life = 0x1E;
                }
            }
            if (em->life < 0x3C) {
                if (em->is_on_path != 0) {
                    em->alpha *= (f32)em->life / 60.0f;
                } else {
                    if (em->life < 0x3C) {
                        em->size *= 1.02f;
                    }
                    if (em->life < 0x1E) {
                        em->alpha *= (f32)em->life / 30.0f;
                    }
                }
            }
            bg_met_update_comet_particles(em);
        }
        i += 1;
        em++;
    } while (i < 0x64);
}



void bg_met_draw_comets(BgMetWork *owner) {
    s32 i;
    BgMetComet *comet;
    f32 width;
    f32 tail_frames;
    f32 dist;
    f32 flicker;
    f32 red;
    f32 green;
    f32 blue;
    BackgroundQuad sprite;
    Vec3 end;
    Vec3 tail;
    Vec3 head;
    Vec3 mid;
    s16 pitch;
    s16 yaw;

    comet = owner->comets;
    for (i = 0; i < 100; i++, comet++) {
        if (comet->life > 0) {
            mathutil_mtxA_from_mtxB();
            width = 22.0f * comet->size;
            if (comet->is_on_path) {
                tail_frames = 15.0f * comet->size / 4.0f;
            } else {
                tail_frames = 30.0f * comet->size / 4.0f;
            }
            end.x = comet->pos.x - comet->vel.x * tail_frames;
            end.y = comet->pos.y - comet->vel.y * tail_frames;
            end.z = comet->pos.z - comet->vel.z * tail_frames;
            tail = end;
            head = comet->pos;
            mid.x = 0.5f * (tail.x + head.x);
            mid.y = 0.5f * (tail.y + head.y);
            mid.z = 0.5f * (tail.z + head.z);
            dist = 0.9 * mathutil_sqrt(mathutil_vec_distance_sq(&tail, &head));
            if (test_sphere_in_frustum(&mid, dist)) {
                mathutil_mtxA_tf_point(&mid, &mid);
                mathutil_mtxA_tf_point(&tail, &tail);
                mathutil_mtxA_tf_point(&head, &head);
                mathutil_calc_look_at_pitch_yaw((Vec3 *)(void *)(&tail), (Vec3 *)(void *)(&head), &pitch, &yaw);
                mathutil_mtxA_from_translate(&mid);
                mathutil_mtxA_rotate_y(yaw);
                mathutil_mtxA_rotate_x(pitch);
                mathutil_mtxA_scale_xyz(1.0f, 1.0f, dist / width);
                mathutil_mtxA_rotate_x(0x4000);
                mathutil_mtxA_rigid_inv_tf_origin(&end);
                mathutil_mtxA_rotate_y(mathutil_atan2(end.x, end.z));
                memset(&sprite, 0, sizeof(sprite));
                mathutil_mtxA_to_mtx(sprite.mtx);
                {
                    flicker = 0.6f + 0.4f * ((u16)effect_rand15() / 32767.0f);
                    red = 255.0f * (0.5f * (1.0f + flicker));
                    green = 255.0f * (0.8f * flicker);
                    blue = 255.0f * (0.3f * flicker);
                    sprite.color.r = red * comet->alpha;
                    sprite.color.g = green * comet->alpha;
                    sprite.color.b = blue * comet->alpha;
                    sprite.color.a = 0xFF;
                    sprite.flags |= SPRITE3D_ALWAYS_DRAWN;
                }
                bg_met_setup_sprite_tev(0, 1);
                gx_cache_set_blend_mode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ONE, GX_LO_CLEAR);
                if (comet->is_on_path) {
                    sprite.cull_radius = width;
                    sprite.half_size = 1.3f * (0.70710677f * width);
                    mathutil_mtxA_from_identity();
                    gx_cache_load_tex_obj(owner->path_trail_model->textureObjects, GX_TEXMAP0);
                    bg_draw_quad(&sprite);
                } else {
                    sprite.cull_radius = width;
                    sprite.half_size = 0.6f * (0.70710677f * width);
                    mathutil_mtxA_from_identity();
                    gx_cache_load_tex_obj(owner->sky_trail_model->textureObjects, GX_TEXMAP0);
                    bg_draw_quad(&sprite);
                }
                mathutil_mtxA_from_mtxB();
                if (comet->is_on_path) {
                    mathutil_mtxA_from_mtxB_translate(&comet->pos);
                    mathutil_mtxA_scale_uniform(comet->size);
                    objput_set_cull_radius_scale(comet->size);
                    mathutil_mtxA_rotate_y(comet->rot_y);
                    mathutil_mtxA_rotate_x(comet->rot_x);
                    gxutil_load_pos_nrm_mtxA();
                    objput_set_alpha(comet->alpha);
                    objput_draw_model(owner->comet_model);
                    bg_met_draw_comet_particles(comet);
                }
            }
        }
    }
}

/* random fraction in [0, 1] */

/* velocity jittered by up to 10% */
#define JITTER(v) (0.9 * (v) + 0.1 * (v) * RANDF())

void bg_met_init_comet_particles(BgMetComet *em) {
    s32 i;
    BgMetCometParticle *particle;
    f32 v;

    particle = em->particles;
    memset(particle, 0, sizeof(em->particles));
    for (i = 0; i < 20; i++, particle++) {
        particle->life = 30.0f + 10.0f * RANDF();
        particle->pos = em->pos;
        particle->prev = em->pos;
        v = em->vel.x;
        particle->vel.x = JITTER(v);
        v = em->vel.y;
        particle->vel.y = JITTER(v);
        v = em->vel.z;
        particle->vel.z = JITTER(v);
        particle->rot = effect_rand15();
        particle->rotVel = (s32)(1280.0 * (RANDF() - 0.5)) + 512;
        particle->alpha = 1.0f;
        particle->size = 22.0f * em->size;
    }
}

void bg_met_update_comet_particles(BgMetComet *em) {
    s32 i;
    BgMetCometParticle *particle;
    f32 v;

    particle = em->particles;
    for (i = 0; i < 20; i++, particle++) {
        if (particle->life != 0) {
            particle->life--;
        }
        if (particle->life <= 0 && em->life > 0) {
            particle->life = 30.0f + 10.0f * RANDF();
            particle->pos = em->pos;
            particle->prev = em->pos;
            v = em->vel.x;
            particle->vel.x = JITTER(v);
            v = em->vel.y;
            particle->vel.y = JITTER(v);
            v = em->vel.z;
            particle->vel.z = JITTER(v);
            particle->rot = effect_rand15();
            particle->rotVel = (s32)(1280.0 * (RANDF() - 0.5)) + 512;
            particle->alpha = 1.0f;
            particle->size = 22.0f * em->size;
        }
        particle->vel.x *= 0.9f;
        particle->vel.y *= 0.9f;
        particle->vel.z *= 0.9f;
        particle->pos.x += particle->vel.x;
        particle->pos.y += particle->vel.y;
        particle->pos.z += particle->vel.z;
        particle->prev = particle->pos;
        particle->rot += particle->rotVel;
        particle->size *= 0.98;
        if (particle->life < 20) {
            particle->alpha *= particle->life / 20.0f;
        }
    }
}

#define set_comet_particle_color(P, S, A, Z) do { \
    f32 r, g, b; \
    S = 0.2f * S; \
    S = 0.8f + S; \
    r = 0.5f * (1.0f + S); \
    g = 0.8f * S; \
    b = 0.5f * S; \
    (P)->color.r = 255.0f * r * A; \
    (P)->color.g = 255.0f * g * A; \
    (P)->color.b = 255.0f * b * A; \
    (P)->color.a = 0xff; \
    (P)->flags |= SPRITE3D_ALWAYS_DRAWN; \
    (P)->cull_radius = Z; \
} while (0)

void bg_met_draw_comet_particles(BgMetComet *em_raw) {
    BgMetComet *em = em_raw;
    BackgroundQuad params;
    f32 mtx[3][4];
    f32 vec[3];
    AvModel *obj;
    BgMetCometParticle *particle;
    s32 i;
    f32 size;
    f32 dist;
    f32 shade;

    particle = em->particles;
    obj = effect_models->entries[EFFECT_MODEL_45].model;
    for (i = 0; i < 20; i++, particle++) {
        if (particle->life > 0) {
            size = particle->size;
            mathutil_mtxA_from_mtxB();
            if (test_sphere_in_frustum(&particle->pos, size)) {
                mathutil_mtxA_from_mtxB_translate(&particle->pos);
                mathutil_mtxA_set_3x3_identity();
                mathutil_mtxA_rotate_z(particle->rot);
                psvec_set(vec, mathutilData->mtxA[2][3], mathutilData->mtxA[1][3], mathutilData->mtxA[0][3]);
                dist = mathutil_sqrt(mathutil_sum_of_sq_3(vec[0], vec[1], mathutilData->mtxA[2][3]));
                if (dist > 0.1f + size) {
                    mathutil_mtxA_to_mtx(mtx);
                    mathutil_mtxA_from_scale_uniform((dist - size) / dist);
                    mathutil_mtxA_mult_right(mtx);
                }
                memset(&params, 0, sizeof(params));
                mathutil_mtxA_to_mtx(params.mtx);
                params.half_size = 0.70710677f * size;
                shade = (u16)effect_rand15() / 32767.0f;
                set_comet_particle_color(&params, shade, particle->alpha, size);
                bg_met_setup_sprite_tev(0, 1);
                gx_cache_set_blend_mode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ONE, GX_LO_CLEAR);
                mathutil_mtxA_from_identity();
                gx_cache_load_tex_obj(obj->textureObjects, GX_TEXMAP0);
                bg_draw_quad(&params);
            }
        }
    }
}

CHECK_OFFSET(BgMetWork, comets, 0x434);
CHECK_SIZE(BgMetComet, 0x44C);

void bg_met_init_motes(BgMetMotes *mote_field) {
    s32 remaining;
    Mote *particle;
    f32 rand_max;
    f32 box_size;
    MoteModel *model;
    f32 unit;
    f32 min_size;
    f32 max_life;
    f32 zero;
    u32 rand_value;
    if (camera_get_view_count() < 2) {
        mote_field->active = 1;
    } else {
        mote_field->active = 0;
        return;
    }
    zero = 0.0f;
    mote_field->density = zero;
    particle = mote_field->motes;
    rand_max = 32767.0f;
    box_size = 6.0f;
    model = (MoteModel *)effect_models->entries[EFFECT_MODEL_20].model;
    unit = 1.0f;
    min_size = 0.02f;
    max_life = 15.0f;
    mote_field->texture = model->texture;
    mote_field->texture2 = model->texture;
    remaining = 20;
    do {
        particle->pos.x = box_size * ((f32)(u32)((effect_rand15()) & 0xFFFF) / rand_max);
        particle->pos.y = box_size * ((f32)(u32)(effect_rand15() & 0xFFFF) / rand_max);
        particle->pos.z = box_size * ((f32)(u32)(effect_rand15() & 0xFFFF) / rand_max);
        particle->prev = particle->pos;
        particle->vel.x = zero;
        particle->vel.y = zero;
        particle->vel.z = zero;
        particle->alpha = zero;
        particle->base_size = min_size * (unit + (f32)(u32)(effect_rand15() & 0xFFFF) / rand_max);
        particle->size = particle->base_size;
        rand_value = effect_rand15();
        --remaining;
        particle->life = (s32)(max_life * ((f32)(u32)(rand_value & 0xFFFF) / rand_max));
        particle++;
    } while (remaining > 0);
}

#ifndef GAME_MAIN_REL_BURNER_TYPES_H

#endif  // GAME_MAIN_REL_BURNER_TYPES_H
#ifndef GAME_MAIN_REL_CAMERA_TYPES_H

// stcoli). Hand-owned (librarian).

#endif  // GAME_VEC3_H


/* moves a value towards a target by a fraction of the distance */
static inline void approach(f32 *value, f32 target, f32 rate) {
    *value += rate * (target - *value);
}

void bg_met_update_motes(BgMetMotes *mote_field) {
    f32 density;
    f64 min_distance;
    f32 max_count;
    f32 distance;
    f32 target_density;
    f32 max_scale;
    f32 excess;
    f32 inv_scale;
    s32 i;
    Mote *particle;
    s32 mote_count;
    f32 zero;
    f32 fade_rate;
    f32 speed;
    f32 box_size;
    f32 box_min;
    u32 life;
    f32 alpha;
    Vec3 eye;
    Vec3 prev_eye;
    Vec3 view_pos;
    f32 camera_speed;
    u32 trigger_flags;

    mathutil_mtxA_from_mtx(game_scene_work->prev_view_mtx);
    mathutil_mtxA_rigid_inv_tf_origin(&prev_eye);
    mathutil_mtxA_from_mtx(av_system_mathutil_data->mtxB);
    mathutil_mtxA_rigid_inv_tf_origin(&eye);
    camera_speed = mathutil_sqrt(mathutil_vec_distance_sq(&eye, &prev_eye));
    mote_field->camera_speed = camera_speed;
    camera_get_view_pos(0, &view_pos);
    trigger_flags = coli_get_trigger_area_flags(&view_pos, VOLUME_NO_MOTES);
    if (trigger_flags != 0) {
        target_density = 0.0;
    } else {
        target_density = 1.0f;
    }
    density = mote_field->density;
    min_distance = 0.5;
    max_count = 20.0f;
    mote_field->density = density + 0.15f * (target_density - density);
    distance = mote_field->camera_speed;
    mote_count = max_count * mote_field->density;
    if (distance > min_distance) {
        max_scale = 2.0f;
        excess = distance - max_scale;
        inv_scale = 1.0f / clampf(excess, 1.5f, max_scale);
        mote_count *= inv_scale;
    }
    particle = mote_field->motes;
    for (i = 20; i > 0; i--) {
        if (mote_count > i && particle->life == 0) {
            particle->pos.x = 6.0f * ((effect_rand15() & 0xFFFF) / 32767.0f);
            particle->pos.y = 6.0f * ((effect_rand15() & 0xFFFF) / 32767.0f);
            particle->pos.z = 6.0f * ((effect_rand15() & 0xFFFF) / 32767.0f);
            particle->prev = particle->pos;
            particle->vel.x = -0.075f + 0.4f * ((effect_rand15() & 0xFFFF) / 32767.0f - 0.5f);
            particle->vel.y = -0.1f + 0.4f * ((effect_rand15() & 0xFFFF) / 32767.0f - 0.5f);
            zero = 0.0f;
            particle->vel.z = zero + 0.4f * ((effect_rand15() & 0xFFFF) / 32767.0f - 0.5f);
            particle->alpha = zero;
            particle->size = 0.02f * (1.0f + (effect_rand15() & 0xFFFF) / 32767.0f);
            particle->base_size = 0.02f * (1.0f + (effect_rand15() & 0xFFFF) / 32767.0f);
            particle->size = particle->base_size;
            particle->life = (s32)(30.0f + 180.0f * ((effect_rand15() & 0xFFFF) / 32767.0f));
        }
        if (particle->life > 0) {
            speed = mathutil_sqrt(vec3_len_sq(&particle->vel));
            particle->size = particle->base_size * (1.0f - (1.0f / (1.0f + 2.5f * speed)) * ((effect_rand15() & 0xFFFF) / 32767.0f));
            particle->vel.x += 0.04f * (speed * ((effect_rand15() & 0xFFFF) / 32767.0f - 0.5f));
            particle->vel.y += 0.04f * (speed * ((effect_rand15() & 0xFFFF) / 32767.0f - 0.5f));
            particle->vel.z += 0.04f * (speed * ((effect_rand15() & 0xFFFF) / 32767.0f - 0.5f));
            particle->vel.y -= 0.0005f;
            approach(&particle->vel.x, -0.15f, 0.04f);
            approach(&particle->vel.y, -0.2f, 0.04f);
            approach(&particle->vel.z, 0.0f, 0.04f);
            particle->prev = particle->pos;
            particle->pos.x += particle->vel.x + 0.05f * ((effect_rand15() & 0xFFFF) / 32767.0f - 0.5f);
            particle->pos.y += particle->vel.y + 0.05f * ((effect_rand15() & 0xFFFF) / 32767.0f - 0.5f);
            particle->pos.z += particle->vel.z + 0.05f * ((effect_rand15() & 0xFFFF) / 32767.0f - 0.5f);
            box_size = 6.0f;
            box_min = 0.0f;
            while (particle->pos.x < box_min) {
                particle->pos.x += box_size;
            }
            while (particle->pos.x > 6.0f) {
                particle->pos.x -= 6.0f;
            }
            while (particle->pos.y < 0.0f) {
                particle->pos.y += 6.0f;
            }
            while (particle->pos.y > 6.0f) {
                particle->pos.y -= 6.0f;
            }
            while (particle->pos.z < 0.0f) {
                particle->pos.z += 6.0f;
            }
            while (particle->pos.z > 6.0f) {
                particle->pos.z -= 6.0f;
            }
            particle->life--;
            life = particle->life;
            if ((s32)life < 15.0f) {
                particle->alpha *= (f32)(s32)life / (f32)(s32)(life + 1);
            } else {
                alpha = particle->alpha;
                fade_rate = 0.2f;
                particle->alpha = alpha + fade_rate * (1.0f - alpha);
            }
            if (particle->life <= 0) {
                particle->alpha = 0.0f;
                particle->life = 0;
            }
        }
        particle++;
    }
    return;
}


#ifndef GAME_MAIN_REL_BURNER_TYPES_H

#endif  // GAME_MAIN_REL_BURNER_TYPES_H
#ifndef GAME_MAIN_REL_CAMERA_TYPES_H


#endif  // GAME_MAIN_REL_CAMERA_TYPES_H





/* Eight dummy vertices that flush the previous draw state. */
#define F65_DUMMY_QUADS()                                                   \
    do {                                                                    \
        F65_DUMMY_VTX(); F65_DUMMY_VTX(); F65_DUMMY_VTX(); F65_DUMMY_VTX(); \
        F65_DUMMY_VTX(); F65_DUMMY_VTX(); F65_DUMMY_VTX(); F65_DUMMY_VTX(); \
    } while (0)
#define F65_DUMMY_VTX()                                                     \
    GXPosition3f32(0.0f, 0.0f, -10.0f);                                     \
    GXTexCoord2f32(0.0f, 0.0f)

/* Byte view of the current colour: indexed access keeps &cur.g/&cur.b live. */
#define CUR(i) (((u8 *)&cur)[i])

/* fades from 1 by `rate` a frame once `distance` passes 1, down to `low` */
static inline f32 clamped_linear_falloff(f32 distance, f32 rate, f32 low) {
    return CLAMP_LOW_FIRST(1.0f - (distance - 1.0f) * rate, low, 1.0f);
}

void bg_met_draw_motes(BgMetMotes *obj) {
    Vec3 quad[4];
    Mtx34 mtxA;
    Mtx34 mtxB;
    Mtx34 mtxC;
    Mtx34 mtxD;
    Vec3 pos;
    Vec3 dir;
    Vec3 snap;
    Vec3 offset;
    GXColor cur;
    GXColor newColor;
    f32 sn;
    f32 cs;
    s32 n;
    Mote *node;
    s32 k;
    f32 scale;
    f32 alpha;
    f32 size;
    f32 grow;
    f32 dist;
    f32 ratio;
    f32 width;
    f32 len;
    BgMetMotes *effect;
    s32 j;
    s32 i;

    effect = obj;
    scale = clamped_linear_falloff(effect->camera_speed, 0.049999997f, 0.8f);

    gx_cache_load_tex_obj(effect->texture, GX_TEXMAP0);
    gx_cache_set_blend_mode(GX_BM_BLEND, GX_BL_ONE, GX_BL_ONE, GX_LO_CLEAR);
    gx_cache_set_z_mode(1, GX_LEQUAL, 0);
    gxutil_set_fog_enable(0);
    gx_cache_set_cull_mode(GX_CULL_NONE);
    gx_cache_set_tev_direct(GX_TEVSTAGE0);
    gx_cache_set_tex_coord_gen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, 0, GX_PTIDENTITY);
    gx_cache_set_tev_order(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    gx_cache_set_tev_kcolor_sel(GX_TEVSTAGE0, GX_TEV_KCSEL_K0);
    gx_cache_set_tev_kalpha_sel(GX_TEVSTAGE0, GX_TEV_KASEL_K0_A);
    gx_cache_set_tev_color_in(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_TEXC, GX_CC_KONST, GX_CC_ZERO);
    gx_cache_set_tev_color_op(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
    gx_cache_set_tev_alpha_in(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_TEXA, GX_CA_KONST, GX_CA_ZERO);
    gx_cache_set_tev_alpha_op(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
    gx_cache_set_num_tev_stages(1);
    gx_cache_set_num_tex_gens(1);
    gx_cache_set_num_ind_stages(0);
    gx_cache_set_num_chans(0);
    gxutil_draw_noop();
    gxutil_set_vtx_desc_direct(GX_VA_BIT(GX_VA_POS) | GX_VA_BIT(GX_VA_TEX0));
    mathutil_mtxA_from_identity();
    GXLoadPosMtxImm(av_system_mathutil_data->mtxA, GX_PNMTX0);

    CUR(0) = 216;
    CUR(1) = 122;
    CUR(2) = 76;
    CUR(3) = 255;
    gx_cache_set_tev_kcolor(GX_KCOLOR0, cur);
    GXBegin(GX_TRIANGLES, GX_VTXFMT0, 8);
    F65_DUMMY_QUADS();

    mathutil_mtxA_from_mtx(av_system_mathutil_data->mtxB);
    mathutil_mtxA_rigid_inv_tf_origin(&snap);
    if (snap.x < 0.0f) {
        snap.x -= 6.0f;
    }
    if (snap.y < 0.0f) {
        snap.y -= 6.0f;
    }
    if (snap.z < 0.0f) {
        snap.z -= 6.0f;
    }
    snap.x = 6.0f * (s32)(0.16666667f * snap.x);
    snap.y = 6.0f * (s32)(0.16666667f * snap.y);
    snap.z = 6.0f * (s32)(0.16666667f * snap.z);
    mathutil_mtxA_translate(&snap);
    mathutil_mtxA_to_mtx(mtxA.m);
    mathutil_mtxA_from_mtx(game_scene_work->prev_view_mtx);
    mathutil_mtxA_translate(&snap);
    mathutil_mtxA_to_mtx(mtxB.m);

    for (i = -1; i <= 1; i++) {
        offset.z = 6.0f * i;
        for (j = -1; j <= 1; j++) {
            offset.y = 6.0f * j;
            for (k = -1; k <= 1; k++) {
                offset.x = 6.0f * k;
                mathutil_mtxA_from_mtx(mtxA.m);
                mathutil_mtxA_translate(&offset);
                mathutil_mtxA_to_mtx(mtxC.m);
                mathutil_mtxA_from_mtx(mtxB.m);
                mathutil_mtxA_translate(&offset);
                mathutil_mtxA_to_mtx(mtxD.m);

                for (node = effect->motes, n = 20; n > 0; n--, node++) {
                    alpha = node->alpha * scale;
                    if (alpha <= 0.0f) {
                        continue;
                    }
                    size = 2.0f * node->size;
                    ratio = 3.8f * effect->camera_speed + 1.0f;
                    grow = CLAMP_LOW_FIRST(ratio, 1.0f, 20.0f);
                    mathutil_mtxA_from_mtx(mtxC.m);
                    if (test_sphere_in_frustum(&node->pos, size * grow) == 0) {
                        continue;
                    }
                    mathutil_mtxA_tf_point(&node->pos, &pos);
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
                    mathutil_mtxA_from_mtx(mtxD.m);
                    dir.x = node->pos.x - node->vel.x;
                    dir.y = node->pos.y - node->vel.y;
                    dir.z = node->pos.z - node->vel.z;
                    mathutil_mtxA_tf_point(&dir, &dir);
                    if (dir.z >= -0.1) {
                        continue;
                    }
                    if (dir.z >= -0.1) {
                        continue;
                    }
                    {
                        f32 left = pos.x - size;
                        f32 bottom = pos.y - size;
                        f32 right = pos.x + size;
                        f32 top = pos.y + size;
                        quad[0].z = pos.z;
                        quad[1].z = pos.z;
                        quad[2].z = pos.z;
                        quad[3].z = pos.z;
                        quad[0].x = left;
                        quad[0].y = bottom;
                        quad[1].x = right;
                        quad[1].y = bottom;
                        quad[2].x = right;
                        quad[2].y = top;
                        quad[3].x = left;
                        quad[3].y = top;
                        dir.x = dir.x * (pos.z / dir.z);
                        dir.y = dir.y * (pos.z / dir.z);
                        dir.z = pos.z;
                        snap.x = dir.x - pos.x;
                        snap.y = dir.y - pos.y;
                    }
                    if (0.0f != snap.x || 0.0f != snap.y) {
                        snap.z = 0.0f;
                        len = mathutil_vec_normalize_len(&snap);
                        pos.x -= size * snap.x;
                        pos.y -= size * snap.y;
                        dir.x += size * snap.x;
                        dir.y += size * snap.y;
                        width = 2.0f * size;
                        len += width;
                        mathutil_mtxA_from_translate(&pos);
                        mathutil_sin_cos_split(mathutil_atan2(snap.y, snap.x), &sn, &cs);
                        mathutil_mtxA_rotate_z_s_c(sn, cs);
                        mathutil_mtxA_scale_xyz(len / width, 1.0f, 1.0f);
                        mathutil_mtxA_rotate_z_s_c(-sn, cs);
                        mathutil_mtxA_translate_neg(&pos);
                        mathutil_mtxA_tf_point(&quad[0], &quad[0]);
                        mathutil_mtxA_tf_point(&quad[1], &quad[1]);
                        mathutil_mtxA_tf_point(&quad[2], &quad[2]);
                        mathutil_mtxA_tf_point(&quad[3], &quad[3]);
                    }
                    newColor.r = 255.0f * alpha;
                    newColor.g = 127.5f * alpha;
                    newColor.b = 25.5f * alpha;
                    if (CUR(0) != newColor.r || CUR(1) != newColor.g || CUR(2) != newColor.b) {
                        newColor.a = 255;
                        cur = newColor;
                        gx_cache_set_tev_kcolor(GX_KCOLOR0, cur);
                        GXBegin(GX_TRIANGLES, GX_VTXFMT0, 8);
                        F65_DUMMY_QUADS();
                    }
                    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
                    GXPosition3f32(quad[0].x, quad[0].y, quad[0].z);
                    GXTexCoord2f32(0.0f, 0.0f);
                    GXPosition3f32(quad[1].x, quad[1].y, quad[1].z);
                    GXTexCoord2f32(1.0f, 0.0f);
                    GXPosition3f32(quad[2].x, quad[2].y, quad[2].z);
                    GXTexCoord2f32(1.0f, 1.0f);
                    GXPosition3f32(quad[3].x, quad[3].y, quad[3].z);
                    GXTexCoord2f32(0.0f, 1.0f);
                }
            }
        }
    }
}


void bg_met_setup_sprite_tev(int use_texture_color, int use_texture_alpha) {
    gx_cache_set_num_chans(0);
    gx_cache_set_cull_mode(GX_CULL_NONE);
    gx_cache_set_tex_coord_gen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, 0, GX_PTIDENTITY);
    gx_cache_set_tev_order(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    gx_cache_set_tev_swap_mode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP0);
    gx_cache_set_tev_kcolor_sel(GX_TEVSTAGE0, GX_TEV_KCSEL_K0);
    gx_cache_set_tev_kalpha_sel(GX_TEVSTAGE0, GX_TEV_KASEL_K0_A);
    gx_cache_set_tev_direct(GX_TEVSTAGE0);
    if (use_texture_color != 0) {
        gx_cache_set_tev_color_in(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_KONST, GX_CC_TEXC, GX_CC_ZERO);
    } else {
        gx_cache_set_tev_color_in(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_KONST);
    }
    gx_cache_set_tev_color_op(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
    if (use_texture_alpha != 0) {
        gx_cache_set_tev_alpha_in(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_KONST, GX_CA_TEXA, GX_CA_ZERO);
    } else {
        gx_cache_set_tev_alpha_in(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_KONST);
    }
    gx_cache_set_tev_alpha_op(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
    gx_cache_set_num_tev_stages(1);
    gx_cache_set_num_tex_gens(1);
    gx_cache_set_z_mode(1, GX_LEQUAL, 0);
    gxutil_set_fog_enable(0);
}


/* the objects by name: indices into background_met_model_rules (background.c) */
enum {
    MET_MODEL_MET_COMET02,
    MET_MODEL_EFF_ROCKFIRE_A_R2S1,
    MET_MODEL_EFF_ROCKFIRE_B_R2S1
};

s32 bg_met_register_model(s32 index, AvModelEntry *entry) {
    BgMetWork *obj = current_background.work;

    switch (index) {
    case MET_MODEL_MET_COMET02:
        obj->comet_model = entry->model;
        break;
    case MET_MODEL_EFF_ROCKFIRE_A_R2S1:
        obj->path_trail_model = entry->model;
        break;
    case MET_MODEL_EFF_ROCKFIRE_B_R2S1:
        obj->sky_trail_model = entry->model;
        break;
    default:
        break;
    }

    return 1;
}


/* the objects by name: indices into background_met_entry_rules (background.c) */
enum {
    MET_ENTRY_MET_BIGSTAR01
};

s32 bg_met_register_entry(s32 rule, CourseObject *object) {
    switch (rule) {
    case MET_ENTRY_MET_BIGSTAR01:
        object->flags |= OBJECT_ADD_COLOR;
        break;
    }

    return 1;
}


void bg_mut_load(void) {
}


void bg_mut_init(void) {
    BgMutWork *ptr = current_background.work;
    background_init_common();
    ptr->pod_object = -1;
}


void bg_mut_start(void) {
}


void bg_mut_update(void) {
    background_update_common();
}


void bg_mut_exit(void) {
}


void bg_mut_draw(void) {
    background_draw_common();
}


// bg_mut_noop: Empty function (blr only)
void bg_mut_noop(void) {
}


s32 bg_mut_register_model(s32 kind, AvModelEntry *entry) {
    return 0;
}


/* the objects by name: index into background_flag_entry_rules (background.c) */
enum {
    MUT_ENTRY_FLAG
};

s32 bg_mut_register_entry(s32 rule, CourseObject *object) {
    BgMutWork *entry;
    CourseObject *cursor;

    entry = current_background.work;
    switch (rule) {
    case MUT_ENTRY_FLAG:
        cursor = stcoli_data->objects;
        entry->pod_object = 0;
        while (cursor != object) {
            entry->pod_object += 1;
            cursor++;
        }
        object->flags |= OBJECT_HIDDEN;
        break;
    default:
        break;
    }
    return 1;
}

