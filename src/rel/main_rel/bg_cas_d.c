/* Built with -fp_contract off (TU-wide build setting, MWCC's default; SMB1's game code from the same engine builds this way).
 * Retail fuses only the sums of squares of the math library's inline-asm kernels. */
#include "dolphin/gx/GXStruct.h"
#include "types.h"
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
#include "game/vec3.h"
#include "dolphin/gx.h"
#include "dolphin/GXVert.h"
#include "lc_mtx.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} BgMetVec;



#include "game/scene_work.h"
#include "mathutil_data.h"
extern void bg_met_setup_sprite_tev(int, int);
extern u32 coli_get_trigger_area_flags(void *pos, u32 mask);
extern void objput_draw_model(void *value);
extern void objput_set_cull_radius_scale(f32 scale);
extern void objput_set_alpha(f32 alpha);
#ifdef __MWERKS__
extern u32 effect_rand15(void);
#else
extern u16 effect_rand15(void);
#endif
extern u32 main_get_frame_wait_usec(void);
extern u32 main_get_frame_retrace_count(void);
extern void background_set_add_color(u32 *value);
extern void background_update_common(void);
extern void background_draw_common(void);
extern void bg_draw_quad(void *);
extern void mathutil_mtxA_rigid_inv_tf_origin(void *);
extern void mathutil_calc_look_at_pitch_yaw(Vec3 *from, Vec3 *target, s16 *pitch, s16 *yaw);
extern void mathutil_sin_cos_split(s32, f32 *, f32 *);
extern s32 mathutil_atan2(f32, f32);
extern void mathutil_mtxA_set_3x3_identity(void);
extern void mathutil_mtxA_from_scale_uniform(f32);
extern void mathutil_mtxA_from_rotate_y(s16 angle);
extern void mathutil_mtxA_rotate_x(s32);
extern void mathutil_mtxA_rotate_y(s32);
extern void mathutil_mtxA_rotate_z(s32);
extern void mathutil_mtxA_rotate_z_s_c(f32, f32);
extern void bg_met_init_comets(void *);
extern void bg_met_update_comets(void *);
extern void bg_met_draw_comets(void *);
extern void bg_met_init_comet_particles(void *);
extern void bg_met_update_comet_particles(void *);
extern void bg_met_draw_comet_particles(void *);
extern void bg_met_init_motes(void *);
extern void bg_met_update_motes(void *);
extern void bg_met_draw_motes(void *);
extern void gx_cache_set_tev_kcolor(s32 index, GXColor color);
extern void background_init_common();


// bg_met_load: No-op return
void bg_met_load(void) {
    return;
}

typedef struct {
    u8 pad_0[0x1B1E4];
    u16 add_color_timer;
} BgMetTimerWork;

void bg_met_init(void) {
    BackgroundWork *obj;

    obj = current_background.work;
    background_init_common(&current_background);
    bg_met_init_motes(obj);
    bg_met_init_comets(obj);
    ((BgMetTimerWork *)obj)->add_color_timer = 0;
    obj->comet_density = 0.0f;
}

// bg_met_start: empty in retail (single blr).
void bg_met_start(void) {
}

#define BG_MET_CLAMP(lo, hi, v) ((v) < (lo) ? (lo) : ((v) > (hi) ? (hi) : (v)))
typedef struct {
    u8 pad_0[0x1B1E4];
    s16 add_color_timer;
} BgMetUpdateWork;


void bg_met_update(void) {
    BgMetUpdateWork *ext;
    BackgroundWork *obj;
    GXColor out;
    f32 fade;

    obj = current_background.work;
    ext = (BgMetUpdateWork *)obj;
    background_update_common();
    if ((s32)obj->ship_count_or_motes_enabled != 0) {
        bg_met_update_motes(obj);
    }
    bg_met_update_comets(obj);
    fade = 0.0f;
    if (ext->add_color_timer < 0x1E78) {
        ext->add_color_timer++;
    }
    if (ext->add_color_timer > 0x4B0) {
        fade = BG_MET_CLAMP(0.0f, 1.0f, (s16)(ext->add_color_timer - 0x4B0) / 6600.0f);
    }
    {
        GXColor color = {0, 0, 0, 0};

        color.r = (110.0f * fade);
        color.g = (60.0f * fade);
        color.b = (15.0f * fade);
        out = color;
    }
    background_set_add_color((u32 *)&out);
}

// bg_met_exit: Empty return
void bg_met_exit(void) {
}

// Draws the background, the motes with one view, and the comets.
void bg_met_draw(void) {
    BackgroundWork *background_object = current_background.work;

    background_draw_common();
    if ((s32)background_object->ship_count_or_motes_enabled != 0) {
        bg_met_draw_motes(background_object);
    }
    bg_met_draw_comets(background_object);
}

// bg_met_noop: empty in retail (single blr).
void bg_met_noop(void) {
}


typedef struct {
    s32 life;        /* 0x00 */
    Vec3 pos;      /* 0x04 */
    Vec3 prev;     /* 0x10 */
    Vec3 vel;      /* 0x1C */
    s16 rot;         /* 0x28 */
    s16 rotVel;      /* 0x2A */
    f32 alpha;       /* 0x2C */
    f32 size;        /* 0x30 */
} BgMetCometParticle;

typedef struct {
    s32 is_on_path;      /* 0x00 */
    s32 life;        /* 0x04 */
    Vec3 pos;   /* 0x08 */
    Vec3 prev;  /* 0x14 */
    Vec3 vel;   /* 0x20 */
    s16 rot_x;       /* 0x2C */
    s16 rot_y;       /* 0x2E */
    s16 spin_x;      /* 0x30 */
    s16 spin_y;      /* 0x32 */
    f32 alpha;
    f32 size;        /* 0x38 */    BgMetCometParticle particles[20]; /* 0x3C */
} BgMetComet;

typedef struct BgMetTexModel {
    u8 pad[0x24];
    void *texobj;
} BgMetTexModel;

typedef struct BgMetCometField {
    u8 pad_000[0x424];
    void *comet_model;
    BgMetTexModel *path_trail_model;
    BgMetTexModel *sky_trail_model;
    f32 density;
    BgMetComet entries[100];
} BgMetCometField;
/* uniform random value in [0, 1] */
#define RANDF() ((f32)(u16)effect_rand15() / 32767.0f)

/* Literal pool of the retail TU (bg_met_literal_pool): MWCC pools literals in
 * first-use order across the TU, so the earlier functions' literals come first. */

extern void mathutil_vec_set_len(void *, void *, f32);

void bg_met_spawn_comet(BgMetComet *p, s32 on_path) {
    CourseSpawn *e;
    Vec3 d;

    e = stcoli_data->spawns;
    e += (u16)effect_rand15() % stcoli_data->spawn_count;
    p->is_on_path = on_path;
    if (on_path != 0) {
        p->life = 100.0f + 300.0f * RANDF();
        p->pos = e->pos;
        p->prev = p->pos;
        d.x = e->scale.x - e->pos.x;
        d.y = e->scale.y - e->pos.y;
        d.z = e->scale.z - e->pos.z;
        {
            mathutil_vec_set_len(&d, &p->vel, (e->rot_y >> 7) * (15.0f + 4.0f * RANDF()) / 10.0f);
        }
        p->size = 2.0f + 2.0f * RANDF();
        p->size *= (e->rot_x >> 7) / 10.0f;
    } else {
        p->life = 200.0f + 400.0f * RANDF();
        {
            Vec3 dir = {0.0f, 0.0f, -1.0f};

            d = dir;
        }
        mathutil_mtxA_from_rotate_y(effect_rand15());
        mathutil_mtxA_tf_vec(&d, &d);
        mathutil_vec_set_len(&d, &p->pos, 2500.0f + 1000.0f * RANDF());
        p->pos.y = 1400.0f + 300.0f * RANDF();
        p->vel.x = RANDF() - 0.5 - 5.0;
        p->vel.y = -(4.0f + 7.0f * RANDF());
        p->vel.z = RANDF() - 0.5;
        p->size = 2.0f + 2.5f * RANDF();
    }
    p->rot_x = effect_rand15();
    p->rot_y = effect_rand15();
    p->spin_x = (s32)(768.0f * RANDF()) + 256;
    p->spin_y = (s32)(768.0f * RANDF()) + 256;
    p->alpha = 0.0f;
}

void bg_met_init_comets(void *object) {
    s32 count;
    s32 index;
    BgMetComet *entry;

    BgMetCometField *group = object;

    entry = group->entries;
    memset(entry, 0, sizeof(group->entries));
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

void bg_met_update_comets(void *work) {
    u8 view_pos[16];
    s32 i;
    s32 active_count;
    BgMetCometField *group = work;
    BgMetComet *em;
    u32 wait_usec;
    f32 target_density;
    f32 max_density;
    f32 delta;
    f32 max_count;
    f32 density;

    em = group->entries;
    wait_usec = main_get_frame_wait_usec();
    if (wait_usec < 0xDACU) {
        target_density = (0.100000001f);
    } else if (wait_usec < 0x1388U) {
        target_density = (0.5f);
    } else {
        target_density = (1.0f);
    }
    if (main_get_frame_retrace_count() > 1U) {
        target_density = (0.0f);
    }
    camera_get_view_pos(0U, (u32 *)(void *)(view_pos));
    if (coli_get_trigger_area_flags(view_pos, 1U) != 0U) {
        max_density = (0.0f);
    } else if (coli_get_trigger_area_flags(view_pos, 2U) != 0U) {
        max_density = (0.25f);
    } else if (coli_get_trigger_area_flags(view_pos, 4U) != 0U) {
        max_density = (0.5f);
    } else {
        max_density = (1.0f);
    }
    if (target_density > max_density) {
        target_density = max_density;
    }
    density = group->density;
    i = 0;
    delta = (0.100000001f) * (target_density - density);
    max_count = (100.0f);
    group->density = density + delta;
    active_count = (max_count * group->density);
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
            em->pos.x = em->pos.x + em->vel.x;
            em->pos.y = em->pos.y + em->vel.y;
            em->pos.z = em->pos.z + em->vel.z;
            em->rot_x = (s16)(em->rot_x + em->spin_x);
            em->rot_y = (s16)(em->rot_y + em->spin_y);
            em->prev = em->pos;
            if (em->life >= 0x3C) {
                if (em->alpha < (1.0f)) {
                    em->alpha += 0.05f;
                }
                if (em->alpha > (1.0f)) {
                    em->alpha = (1.0f);
                }
                if (em->pos.y < (-2000.0f)) {
                    em->life = 0x1E;
                }
            }
            if (em->life < 0x3C) {
                if (em->is_on_path != 0) {
                    em->alpha *= (f32)em->life / (60.0f);
                } else {
                    if (em->life < 0x3C) {
                        em->size *= (1.01999998f);
                    }
                    if (em->life < 0x1E) {
                        em->alpha *= (f32)em->life / (30.0f);
                    }
                }
            }
            bg_met_update_comet_particles(em);
        }
        i += 1;
        em++;
    } while (i < 0x64);
}


typedef struct BgMetTrailQuad {
    f32 half_size;
    f32 cull_radius;
    u8 mtx[0x30];
    u32 flags;       /* 0x38 */
    u8 color[4];     /* 0x3C */
} BgMetTrailQuad;
/* Literal pool of the retail TU (bg_met_literal_pool): MWCC pools literals in
 * first-use order across the TU, so the earlier functions' literals come first. */

void bg_met_draw_comets(void *owner_raw) {
    BgMetCometField *owner = (BgMetCometField *)owner_raw;
    s32 i;
    BgMetComet *e;
    f32 width;
    f32 len;
    f32 dist;
    f32 k;
    f32 alpha;
    f32 cr;
    f32 cg;
    f32 cb;
    BgMetTrailQuad sprite;
    Vec3 end;
    Vec3 a;
    Vec3 b;
    Vec3 mid;
    s16 rx;
    s16 ry;

    e = owner->entries;
    for (i = 0; i < 100; i++, e++) {
        if (e->life > 0) {
            mathutil_mtxA_from_mtxB();
            width = 22.0f * e->size;
            if (e->is_on_path) {
                len = 15.0f * e->size / 4.0f;
            } else {
                len = 30.0f * e->size / 4.0f;
            }
            end.x = e->pos.x - e->vel.x * len;
            end.y = e->pos.y - e->vel.y * len;
            end.z = e->pos.z - e->vel.z * len;
            a = end;
            b = e->pos;
            mid.x = 0.5f * (a.x + b.x);
            mid.y = 0.5f * (a.y + b.y);
            mid.z = 0.5f * (a.z + b.z);
            dist = 0.9 * mathutil_sqrt(mathutil_vec_distance_sq((Vec3 *)&a, (Vec3 *)&b));
            if (test_sphere_in_frustum(&mid, dist)) {
                mathutil_mtxA_tf_point(&mid, &mid);
                mathutil_mtxA_tf_point(&a, &a);
                mathutil_mtxA_tf_point(&b, &b);
                mathutil_calc_look_at_pitch_yaw( (Vec3 *)(void *)(&a), (Vec3 *)(void *)(&b), &rx, &ry);
                mathutil_mtxA_from_translate(&mid);
                mathutil_mtxA_rotate_y(ry);
                mathutil_mtxA_rotate_x(rx);
                mathutil_mtxA_scale_xyz(1.0f, 1.0f, dist / width);
                mathutil_mtxA_rotate_x(0x4000);
                mathutil_mtxA_rigid_inv_tf_origin(&end);
                mathutil_mtxA_rotate_y(mathutil_atan2(end.x, end.z));
                memset(&sprite, 0, sizeof(sprite));
                mathutil_mtxA_to_mtx(sprite.mtx);
                {
                    k = 0.6f + 0.4f * ((u16)effect_rand15() / 32767.0f);
                    cr = 255.0f * (0.5f * (1.0f + k));
                    cg = 255.0f * (0.8f * k);
                    cb = 255.0f * (0.3f * k);
                    sprite.color[0] = (cr * e->alpha);
                    sprite.color[1] = (cg * e->alpha);
                    sprite.color[2] = (cb * e->alpha);
                    sprite.color[3] = 0xFF;
                    sprite.flags |= 4;
                }
                bg_met_setup_sprite_tev(0, 1);
                gx_cache_set_blend_mode(1, 4, 1, 0);
                if (e->is_on_path) {
                    sprite.cull_radius = width;
                    sprite.half_size = 1.3f * (0.70710677f * width);
                    mathutil_mtxA_from_identity();
                    gx_cache_load_tex_obj(owner->path_trail_model->texobj, 0);
                    bg_draw_quad(&sprite);
                } else {
                    sprite.cull_radius = width;
                    sprite.half_size = 0.6f * (0.70710677f * width);
                    mathutil_mtxA_from_identity();
                    gx_cache_load_tex_obj(owner->sky_trail_model->texobj, 0);
                    bg_draw_quad(&sprite);
                }
                mathutil_mtxA_from_mtxB();
                if (e->is_on_path) {
                    mathutil_mtxA_from_mtxB_translate(&e->pos);
                    mathutil_mtxA_scale_uniform(e->size);
                    objput_set_cull_radius_scale(e->size);
                    mathutil_mtxA_rotate_y(e->rot_y);
                    mathutil_mtxA_rotate_x(e->rot_x);
                    gxutil_load_pos_nrm_mtxA();
                    objput_set_alpha(e->alpha);
                    objput_draw_model(owner->comet_model);
                    bg_met_draw_comet_particles(e);
                }
            }
        }
    }
}

/* Literal pool of the retail TU (bg_met_literal_pool): MWCC pools literals in
 * first-use order across the TU, so the earlier functions' literals come first. */

/* random fraction in [0, 1] */
#define RAND_FRAC() ((f32)(u16)effect_rand15() / 32767.0f)

/* velocity jittered by up to 10% */
#define JITTER(v) (0.9 * (v) + 0.1 * (v) * RAND_FRAC())

void bg_met_init_comet_particles(void *em_raw) {
    BgMetComet *em = (BgMetComet *)em_raw;
    s32 i;
    BgMetCometParticle *p;
    f32 v;

    p = em->particles;
    memset(p, 0, sizeof(em->particles));
    for (i = 0; i < 20; i++, p++) {
        p->life = (30.0f + 10.0f * RAND_FRAC());
        p->pos = em->pos;
        p->prev = em->pos;
        v = em->vel.x;
        p->vel.x = JITTER(v);
        v = em->vel.y;
        p->vel.y = JITTER(v);
        v = em->vel.z;
        p->vel.z = JITTER(v);
        p->rot = effect_rand15();
        p->rotVel = (s32)(1280.0 * (RAND_FRAC() - 0.5)) + 512;
        p->alpha = 1.0f;
        p->size = 22.0f * em->size;
    }
}

void bg_met_update_comet_particles(void *em_raw) {
    BgMetComet *em = (BgMetComet *)em_raw;
    s32 i;
    BgMetCometParticle *p;
    f32 v;

    p = em->particles;
    for (i = 0; i < 20; i++, p++) {
        if (p->life != 0) {
            p->life--;
        }
        if (p->life <= 0 && em->life > 0) {
            p->life = (30.0f + 10.0f * RAND_FRAC());
            p->pos = em->pos;
            p->prev = em->pos;
            v = em->vel.x;
            p->vel.x = JITTER(v);
            v = em->vel.y;
            p->vel.y = JITTER(v);
            v = em->vel.z;
            p->vel.z = JITTER(v);
            p->rot = effect_rand15();
            p->rotVel = (s32)(1280.0 * (RAND_FRAC() - 0.5)) + 512;
            p->alpha = 1.0f;
            p->size = 22.0f * em->size;
        }
        p->vel.x *= 0.9f;
        p->vel.y *= 0.9f;
        p->vel.z *= 0.9f;
        p->pos.x += p->vel.x;
        p->pos.y += p->vel.y;
        p->pos.z += p->vel.z;
        p->prev = p->pos;
        p->rot += p->rotVel;
        p->size *= 0.98;
        if (p->life < 20) {
            p->alpha *= p->life / 20.0f;
        }
    }
}

typedef struct {
    f32 half_size;        /* 0x00 */
    f32 cull_radius;         /* 0x04 */
    f32 mtx[3][4];    /* 0x08 */
    u32 flags;        /* 0x38 */
    u8 r, g, b, a;    /* 0x3C */
} BgMetSprite;
#define set_comet_particle_color(P, S, A, Z) do { \
    f32 r, g, b; \
    S = 0.2f * S; \
    S = 0.8f + S; \
    r = 0.5f * (1.0f + S); \
    g = 0.8f * S; \
    b = 0.5f * S; \
    (P)->r = 255.0f * r * A; \
    (P)->g = 255.0f * g * A; \
    (P)->b = 255.0f * b * A; \
    (P)->a = 0xff; \
    (P)->flags |= 4; \
    (P)->cull_radius = Z; \
} while (0)

void bg_met_draw_comet_particles(void *em_raw) {
    BgMetComet *em = (BgMetComet *)em_raw;
    BgMetSprite params;
    f32 mtx[3][4];
    f32 vec[3];
    BgMetTexModel *obj;
    BgMetCometParticle *p;
    s32 i;
    f32 size;
    f32 dist;
    f32 shade;

    p = em->particles;
    obj = (BgMetTexModel *)effect_models->entries[EFFECT_MODEL_45].model;
    for (i = 0; i < 20; i++, p++) {
        if (p->life > 0) {
            size = p->size;
            mathutil_mtxA_from_mtxB();
            if (test_sphere_in_frustum(&p->pos, size)) {
                mathutil_mtxA_from_mtxB_translate(&p->pos);
                mathutil_mtxA_set_3x3_identity();
                mathutil_mtxA_rotate_z(p->rot);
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
                set_comet_particle_color(&params, shade, p->alpha, size);
                bg_met_setup_sprite_tev(0, 1);
                gx_cache_set_blend_mode(1, 4, 1, 0);
                mathutil_mtxA_from_identity();
                gx_cache_load_tex_obj(obj->texobj, 0);
                bg_draw_quad(&params);
            }
        }
    }
}

typedef struct {
    Vec3 pos;
    Vec3 prev;
    Vec3 vel;
    f32 alpha;
    f32 size;
    f32 base_size;
    s32 life;
} BgMetMote;

typedef struct {
    u32 tex_obj;
    u32 unread_tex_obj;
    f32 camera_speed;
    f32 density;
    u32 motes_enabled;
    BgMetMote particles[20];
} BgMetMoteField;

CHECK_SIZE(BgMetMote, 0x34);
CHECK_OFFSET(BgMetMoteField, particles, 0x14);
CHECK_OFFSET(BgMetCometField, entries, 0x434);
CHECK_SIZE(BgMetComet, 0x44C);

void bg_met_init_motes(void *work) {
    s32 remaining;
    BgMetMoteField *mote_field = work;
    BgMetMote *particle;
    f32 rand_max;
    f32 box_size;
    typedef struct {
        u8 pad_00[0x24];
        u32 textureObjects;
    } CasEffectModel;
    CasEffectModel *model;
    f32 unit;
    f32 min_size;
    f32 max_life;
    f32 zero;
    u32 rand_y;
    s32 rand_z;
    u32 rand_value;
    if ((u32)camera_get_view_count() < 2) {
        mote_field->motes_enabled = 1;
    } else {
        mote_field->motes_enabled = 0;
        return;
    }
    zero = 0.0f;
    mote_field->density = zero;
    particle = mote_field->particles;
    rand_max = 32767.0f;
    box_size = 6.0f;
    model = (CasEffectModel *)effect_models->entries[EFFECT_MODEL_20].model;
    unit = 1.0f;
    min_size = 0.02f;
    max_life = 15.0f;
    mote_field->tex_obj = model->textureObjects;
    mote_field->unread_tex_obj = model->textureObjects;
    remaining = 20;
    do {
        particle->pos.x = box_size * ((f32)(u32)((effect_rand15()) & 0xFFFF) / rand_max);
        rand_y = effect_rand15();
        particle->pos.y = box_size * ((f32)(u32)(rand_y & 0xFFFF) / rand_max);
        rand_z = effect_rand15();
        particle->pos.z = box_size * ((f32)(u32)(rand_z & 0xFFFF) / rand_max);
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
#define GAME_MAIN_REL_BURNER_TYPES_H

#endif  // GAME_MAIN_REL_BURNER_TYPES_H
#ifndef GAME_MAIN_REL_CAMERA_TYPES_H
#define GAME_MAIN_REL_CAMERA_TYPES_H

// stcoli). Hand-owned (librarian).

#endif  // GAME_VEC3_H


static inline f32 bg_met_clamp(f32 value, f32 minimum, f32 maximum) {
    if (value < minimum) return minimum;
    if (value > maximum) return maximum;
    return value;
}

/* squared length of a vector */
static inline f32 vec3_len_sq(const void *v) {
    f32 x = ((const Vec3 *)v)->x;
    f32 y = ((const Vec3 *)v)->y;
    f32 z = ((const Vec3 *)v)->z;

    return mathutil_sum_of_sq_3(x, y, z);
}

/* moves a value towards a target by a fraction of the distance */
static inline void approach(f32 *value, f32 target, f32 rate) {
    *value += rate * (target - *value);
}

void bg_met_update_motes(void *work) {
    f32 density;
    f64 min_distance;
    f32 max_count;
    f32 distance;
    f32 scratch_value;
    u32 area_flags;
    f32 max_scale;
    f32 excess;
    f64 int_bias;
    f32 inv_scale;
    s32 i;
    BgMetMoteField *mote_field = work;
    BgMetMote *particle;
    s32 mote_count;
    f32 zero;
    f32 fade_rate;
    f32 speed;
    f32 box_size;
    f32 box_min;
    u32 life;
    f32 alpha;
    BgMetVec eye;
    BgMetVec prev_eye;
    u32 view_pos[3];
    /* frame */
    f32 camera_speed;
    u32 trigger_flags;

    mathutil_mtxA_from_mtx((Vec3 *)game_scene_work->prev_view_mtx);
    mathutil_mtxA_rigid_inv_tf_origin((BgMetVec *)&prev_eye);
    mathutil_mtxA_from_mtx((Vec3 *)(av_system_mathutil_data->mtxB));
    mathutil_mtxA_rigid_inv_tf_origin(&eye);
    camera_speed = mathutil_sqrt(mathutil_vec_distance_sq((Vec3 *)&eye, (Vec3 *)&prev_eye));
    mote_field->camera_speed = camera_speed;
    camera_get_view_pos(0, (u32 *)(void *)(view_pos));
    trigger_flags = coli_get_trigger_area_flags(view_pos, 4096);
    if (trigger_flags != 0) {
        scratch_value = 0.0;
    } else {
        scratch_value = 1.0f;
    }
    density = mote_field->density;
    min_distance = 0.5;
    max_count = 20.0f;
    mote_field->density = density + 0.15f * (scratch_value - density);
    distance = mote_field->camera_speed;
    area_flags = trigger_flags;
    mote_count = (max_count * mote_field->density);
    if (distance > min_distance) {
        max_scale = 2.0f;
        scratch_value = 1.5f;
        excess = (distance - max_scale);
        scratch_value = bg_met_clamp(excess, scratch_value, max_scale);
        int_bias = 4503601774854144.0;
        inv_scale = (1.0f / scratch_value);
        scratch_value = mote_count;
        mote_count = (scratch_value * inv_scale);
    }
    particle = mote_field->particles;
    for (i = 20; i > 0; i--) {
        if (mote_count > i && particle->life == 0) {
            particle->pos.x = 6.0f * ((f32)(effect_rand15() & 0xFFFF) / 32767.0f);
            particle->pos.y = 6.0f * ((f32)(effect_rand15() & 0xFFFF) / 32767.0f);
            particle->pos.z = 6.0f * ((f32)(effect_rand15() & 0xFFFF) / 32767.0f);
            particle->prev = particle->pos;
            particle->vel.x = -0.075f + 0.4f * ((f32)(effect_rand15() & 0xFFFF) / 32767.0f - 0.5f);
            particle->vel.y = -0.1f + 0.4f * ((f32)(effect_rand15() & 0xFFFF) / 32767.0f - 0.5f);
            zero = 0.0f;
            particle->vel.z = zero + 0.4f * ((f32)(effect_rand15() & 0xFFFF) / 32767.0f - 0.5f);
            particle->alpha = zero;
            particle->size = 0.02f * (1.0f + (f32)(effect_rand15() & 0xFFFF) / 32767.0f);
            particle->base_size = 0.02f * (1.0f + (f32)(effect_rand15() & 0xFFFF) / 32767.0f);
            particle->size = particle->base_size;
            particle->life = (s32)(30.0f + 180.0f * ((f32)(effect_rand15() & 0xFFFF) / 32767.0f));
        }
        if (particle->life > 0) {
            speed = mathutil_sqrt(vec3_len_sq(&particle->vel));
            particle->size = particle->base_size * (1.0f - (1.0f / (1.0f + 2.5f * speed)) * ((f32)(effect_rand15() & 0xFFFF) / 32767.0f));
            particle->vel.x += 0.04f * (speed * ((f32)(effect_rand15() & 0xFFFF) / 32767.0f - 0.5f));
            particle->vel.y += 0.04f * (speed * ((f32)(effect_rand15() & 0xFFFF) / 32767.0f - 0.5f));
            particle->vel.z += 0.04f * (speed * ((f32)(effect_rand15() & 0xFFFF) / 32767.0f - 0.5f));
            particle->vel.y -= 0.0005f;
            approach(&particle->vel.x, -0.15f, 0.04f);
            approach(&particle->vel.y, -0.2f, 0.04f);
            approach(&particle->vel.z, 0.0f, 0.04f);
            particle->prev = particle->pos;
            particle->pos.x += particle->vel.x + 0.05f * ((f32)(effect_rand15() & 0xFFFF) / 32767.0f - 0.5f);
            particle->pos.y += particle->vel.y + 0.05f * ((f32)(effect_rand15() & 0xFFFF) / 32767.0f - 0.5f);
            particle->pos.z += particle->vel.z + 0.05f * ((f32)(effect_rand15() & 0xFFFF) / 32767.0f - 0.5f);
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
                fade_rate = (0.2f);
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
#define GAME_MAIN_REL_BURNER_TYPES_H

#endif  // GAME_MAIN_REL_BURNER_TYPES_H
#ifndef GAME_MAIN_REL_CAMERA_TYPES_H
#define GAME_MAIN_REL_CAMERA_TYPES_H


#endif  // GAME_MAIN_REL_CAMERA_TYPES_H

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} BgMetPoint;


typedef struct F65Vec { f32 x, y, z; } F65Vec;

typedef struct BgMetMoteNode {
    F65Vec pos;     /* 0x00 */
    F65Vec prev;   /* 0x0C */
    F65Vec vel;    /* 0x18 */
    f32 alpha;      /* 0x24 */
    f32 size;       /* 0x28 */
    f32 base_size;
    s32 life;
} BgMetMoteNode; /* 0x34 */

struct BgMetMoteDraw {
    void *tex_obj;
    u8 pad_4[4];
    f32 camera_speed;
    u8 pad_C[8];
    BgMetMoteNode nodes[20]; /* 0x14 */
};

typedef struct F65Mtx { f32 m[3][4]; } F65Mtx;

/* Eight dummy vertices that flush the previous draw state. */
#define F65_DUMMY_QUADS()                                                   \
    do {                                                                    \
        F65_DUMMY_VTX(); F65_DUMMY_VTX(); F65_DUMMY_VTX(); F65_DUMMY_VTX(); \
        F65_DUMMY_VTX(); F65_DUMMY_VTX(); F65_DUMMY_VTX(); F65_DUMMY_VTX(); \
    } while (0)
#define F65_DUMMY_VTX()                                                     \
    GXPosition3f32(0.0f, 0.0f, -10.0f);                                     \
    GXTexCoord2f32(0.0f, 0.0f)

#define F65_CLAMP(x, lo, hi) ((x) < (lo) ? (lo) : (x) > (hi) ? (hi) : (x))

/* Byte view of the current colour: indexed access keeps &cur.g/&cur.b live. */
#define CUR(i) (((u8 *)&cur)[i])

/* fades from 1 by `rate` a frame once `distance` passes 1, down to `low` */
static inline f32 clamped_linear_falloff(f32 distance, f32 rate, f32 low) {
    return F65_CLAMP(1.0f - (distance - 1.0f) * rate, low, 1.0f);
}

void bg_met_draw_motes(void *obj_raw) {
    struct BgMetMoteDraw *obj = (struct BgMetMoteDraw *)obj_raw;
    F65Vec quad[4];
    F65Mtx mtxA;
    F65Mtx mtxB;
    F65Mtx mtxC;
    F65Mtx mtxD;
    F65Vec pos;
    F65Vec dir;
    f32 snap[3];
    f32 offset[3];
    GXColor cur;
    GXColor newColor;
    f32 sn;
    f32 cs;
    s32 n;
    BgMetMoteNode *node;
    s32 k;
    f32 scale;
    f32 alpha;
    f32 size;
    f32 grow;
    f32 dist;
    f32 ratio;
    f32 width;
    f32 len;
    struct BgMetMoteDraw *effect;
    s32 j;
    s32 i;

    effect = obj;
    scale = clamped_linear_falloff(effect->camera_speed, 0.049999997f, 0.8f);

    gx_cache_load_tex_obj(effect->tex_obj, 0);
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

    CUR(0) = 216;
    CUR(1) = 122;
    CUR(2) = 76;
    CUR(3) = 255;
    gx_cache_set_tev_kcolor(0, cur);
    GXBegin(0x90, 0, 8);
    F65_DUMMY_QUADS();

    mathutil_mtxA_from_mtx((Vec3 *)(av_system_mathutil_data->mtxB));
    mathutil_mtxA_rigid_inv_tf_origin((BgMetVec *)snap);
    if (snap[0] < 0.0f) {
        snap[0] -= 6.0f;
    }
    if (snap[1] < 0.0f) {
        snap[1] -= 6.0f;
    }
    if (snap[2] < 0.0f) {
        snap[2] -= 6.0f;
    }
    snap[0] = 6.0f * (s32)(0.16666667f * snap[0]);
    snap[1] = 6.0f * (s32)(0.16666667f * snap[1]);
    snap[2] = 6.0f * (s32)(0.16666667f * snap[2]);
    mathutil_mtxA_translate(snap);
    mathutil_mtxA_to_mtx(&mtxA);
    mathutil_mtxA_from_mtx((Vec3 *)game_scene_work->prev_view_mtx);
    mathutil_mtxA_translate(snap);
    mathutil_mtxA_to_mtx(&mtxB);

    for (i = -1; i <= 1; i++) {
        offset[2] = 6.0f * i;
        for (j = -1; j <= 1; j++) {
            offset[1] = 6.0f * j;
            for (k = -1; k <= 1; k++) {
                offset[0] = 6.0f * k;
                mathutil_mtxA_from_mtx((Vec3 *)&mtxA);
                mathutil_mtxA_translate(offset);
                mathutil_mtxA_to_mtx(&mtxC);
                mathutil_mtxA_from_mtx((Vec3 *)&mtxB);
                mathutil_mtxA_translate(offset);
                mathutil_mtxA_to_mtx(&mtxD);

                for (node = effect->nodes, n = 20; n > 0; n--, node++) {
                    alpha = node->alpha * scale;
                    if (alpha <= 0.0f) {
                        continue;
                    }
                    size = 2.0f * node->size;
                    ratio = 3.8f * effect->camera_speed + 1.0f;
                    grow = ratio < 1.0f ? 1.0f : ratio > 20.0f ? 20.0f : ratio;
                    mathutil_mtxA_from_mtx((Vec3 *)&mtxC);
                    if (test_sphere_in_frustum(node, size * grow) == 0) {
                        continue;
                    }
                    mathutil_mtxA_tf_point((BgMetPoint *)node, (BgMetPoint *)&pos);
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
                    mathutil_mtxA_from_mtx((Vec3 *)&mtxD);
                    dir.x = node->pos.x - node->vel.x;
                    dir.y = node->pos.y - node->vel.y;
                    dir.z = node->pos.z - node->vel.z;
                    mathutil_mtxA_tf_point((BgMetPoint *)&dir, (BgMetPoint *)&dir);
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
                        snap[0] = dir.x - pos.x;
                        snap[1] = dir.y - pos.y;
                    }
                    if (0.0f != snap[0] || 0.0f != snap[1]) {
                        snap[2] = 0.0f;
                        len = mathutil_vec_normalize_len(snap);
                        pos.x -= size * snap[0];
                        pos.y -= size * snap[1];
                        dir.x += size * snap[0];
                        dir.y += size * snap[1];
                        width = 2.0f * size;
                        len += width;
                        mathutil_mtxA_from_translate(&pos);
                        mathutil_sin_cos_split(mathutil_atan2(snap[1], snap[0]), &sn, &cs);
                        mathutil_mtxA_rotate_z_s_c(sn, cs);
                        mathutil_mtxA_scale_xyz(len / width, 1.0f, 1.0f);
                        mathutil_mtxA_rotate_z_s_c(-sn, cs);
                        mathutil_mtxA_translate_neg(&pos);
                        mathutil_mtxA_tf_point((BgMetPoint *)&quad[0], (BgMetPoint *)&quad[0]);
                        mathutil_mtxA_tf_point((BgMetPoint *)&quad[1], (BgMetPoint *)&quad[1]);
                        mathutil_mtxA_tf_point((BgMetPoint *)&quad[2], (BgMetPoint *)&quad[2]);
                        mathutil_mtxA_tf_point((BgMetPoint *)&quad[3], (BgMetPoint *)&quad[3]);
                    }
                    newColor.r = 255.0f * alpha;
                    newColor.g = 127.5f * alpha;
                    newColor.b = 25.5f * alpha;
                    if (CUR(0) != newColor.r || CUR(1) != newColor.g || CUR(2) != newColor.b) {
                        newColor.a = 255;
                        cur = newColor;
                        gx_cache_set_tev_kcolor(0, cur);
                        GXBegin(0x90, 0, 8);
                        F65_DUMMY_QUADS();
                    }
                    GXBegin(0x80, 0, 4);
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
    gx_cache_set_cull_mode(0);
    gx_cache_set_tex_coord_gen2(0, 1, 4, 0x3c, 0, 0x7d);
    gx_cache_set_tev_order(0, 0, 0, 0xff);
    gx_cache_set_tev_swap_mode(0, 0, 0);
    gx_cache_set_tev_kcolor_sel(0, 0xc);
    gx_cache_set_tev_kalpha_sel(0, 0x1c);
    gx_cache_set_tev_direct(0);
    if (use_texture_color != 0) {
        gx_cache_set_tev_color_in(0, 0xf, 0xe, 8, 0xf);
    } else {
        gx_cache_set_tev_color_in(0, 0xf, 0xf, 0xf, 0xe);
    }
    gx_cache_set_tev_color_op(0, 0, 0, 0, 1, 0);
    if (use_texture_alpha != 0) {
        gx_cache_set_tev_alpha_in(0, 7, 6, 4, 7);
    } else {
        gx_cache_set_tev_alpha_in(0, 7, 7, 7, 6);
    }
    gx_cache_set_tev_alpha_op(0, 0, 0, 0, 1, 0);
    gx_cache_set_num_tev_stages(1);
    gx_cache_set_num_tex_gens(1);
    gx_cache_set_z_mode(1, 3, 0);
    gxutil_set_fog_enable(0);
}


int bg_met_register_model(int index, u32 *value) {
    BackgroundWork *obj = current_background.work;

    switch (index) {
    case 0:
        obj->comet_model = *value;
        break;
    case 1:
        obj->path_trail_model = *value;
        break;
    case 2:
        obj->sky_trail_model = *value;
        break;
    default:
        break;
    }

    return 1;
}


s32 bg_met_register_entry(s32 rule, CourseObject *object) {
    switch (rule) {
    case 0:
        object->flags |= 0x1000000;
        break;
    }

    return 1;
}


// bg_mut_load: empty in retail (single blr).
void bg_mut_load(void) {
}


void bg_mut_init(void) {
    BackgroundWork *ptr = current_background.work;
    background_init_common(&current_background);
    ptr->placed_object_index_or_cube_count = -1;
}


// bg_mut_start: empty in retail (single blr).
void bg_mut_start(void) {
}


void bg_mut_update(void) {
    background_update_common();
}


// bg_mut_exit: empty in retail (single blr).
void bg_mut_exit(void) {
}


void bg_mut_draw(void) {
    background_draw_common();
}


// bg_mut_noop: Empty function (blr only)
void bg_mut_noop(void) {
}


// bg_mut_register_model: returns a constant.
s32 bg_mut_register_model(u32 kind, void *model) {
    return 0;
}


int bg_mut_register_entry(int rule, CourseObject *object) {
    BackgroundWork *entry;
    CourseObject *cursor;

    entry = current_background.work;
    switch (rule) {
    case 0:
        cursor = stcoli_data->objects;
        entry->placed_object_index_or_cube_count = 0;
        while (cursor != object) {
            entry->placed_object_index_or_cube_count += 1;
            cursor++;
        }
        object->flags |= 1u << 31;
        break;
    default:
        break;
    }
    return 1;
}

