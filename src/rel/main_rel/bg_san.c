#include "game/main_rel/sprites.h"
#include "game/screen_effect_mode.h"
#include "dolphin/gx/GXEnum.h"
#include "game/float_constants.h"
#include "game/inline_math.h"
#include "game/main_rel/model_vertex.h"
#include "rel/main_rel/alloc_api.h"
#include "dol/mathutil_angle.h"
#include "dol/av.h"
#include "rel/main_rel/camera_api.h"
#include "rel/main_rel/car_api.h"
#include "rel/main_rel/coli_api.h"
#include "minmax.h"
#include "rel/main_rel/ord_tbl_api.h"
#include "game/spot_light.h"
#include "version.h"
#include "game/scene_models.h"
#include "game/screen_capture_rect.h"
#include "rel/main_rel/frustum.h"
#include "rel/main_rel/camera_view.h"
#include "dol/gxutil.h"
#include "dol/mathutil.h"
#include "dol/mem_util.h"
#include "msl/string.h"
#include "dolphin/os/OSError.h"
#include "rel/main_rel/heap.h"
#include "types.h"
#include "dol/av_model.h"
#include "game/main_rel/course_work.h"
#include "ppc_intrinsics.h"
#include "game/vec3.h"
#include "mathutil.h"
#include "mathutil_vec_cross_prod.h"
#include "mathutil_vec_distance_sq.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/bg_san.h"
#include "rel/main_rel/phys_api.h"

void bg_san_init_dust(BgSanWork *work);
void bg_san_update_dust(BgSanWork *work);
void bg_san_draw_dust(BgSanWork *work);

void bg_san_init_flag(CourseFlag *flag, AvModel *model);
void bg_san_update_flag(CourseFlag *flag, AvModel *model, s32 index);
void bg_san_calc_flag_normals(CourseFlag *flag);
void bg_san_free_flag(CourseFlag *flag, AvModel *model);
extern void screen_effect_free_heap(void);

#include "rel/main_rel/bg_lig.h"

#include "dol/boot_picture.h"
#ifdef __MWERKS__
extern u32 ScrefcSetMode(s32, void *, s32);
#else
extern u8 ScrefcSetMode(s32, void *, s32);
#endif
#ifdef __MWERKS__
extern void screen_effect_set_image(u32, s32, void *);
#else
extern void screen_effect_set_image(u8, u8, void *);
#endif
extern void bg_san_init_sand_clouds(BgSanWork *obj, s32 unused);
extern void bg_san_update_sand_clouds(BgSanWork *obj, u32 index);

#include "game/game_main.h"
#include "rel/main_rel/perspective.h"
#include "rel/main_rel/background_api.h"
extern void screen_effect_free_all(void);

void bg_san_load(void) {
    ScreenCaptureRect capture = {0, 0, 640, 300, 0, 0, 1};
    u32 result;

    result = ScrefcSetMode(SCREEN_EFFECT_DISTORT, &capture, 0);
    screen_effect_set_image(result, 0, boot_picture_image_ptr);
}

#include "rel/main_rel/bg_lig.h"
#include "game/rand.h"

extern void bg_san_init_dust(BgSanWork *);
extern void screen_effect_set_distort_tex(void *obj);

void bg_san_init(void) {
    BgSanWork *obj;
    s32 i;
    s32 view_count;

    view_count = camera_get_view_count();
    obj = current_background.work;
    obj->spots.count = 0;
    background_init_common();
    obj->cloud_brightness = 0.0f;
    bg_san_init_dust(obj);

    if (obj->distort_texture != 0
        && (view_count == 1 || (view_count == 2 && camera_get_2p_split_type() == 1))) {
        screen_effect_set_distort_tex(obj->distort_texture);
    } else {
        screen_effect_free_all();
        screen_effect_free_heap();
    }

    bg_san_init_spot_lights(obj);
    alloc_switch_to_main_heap();

    if (bg_san_flags[0].nodes != NULL) {
        bg_san_free_flag(&bg_san_flags[0], obj->flag_model_a);
        mem_util_set(&bg_san_flags[0], 0, sizeof(CourseFlag));
    }

    if (bg_san_flags[1].nodes != NULL) {
        bg_san_free_flag(&bg_san_flags[1], obj->flag_model_b);
        mem_util_set(&bg_san_flags[1], 0, sizeof(CourseFlag));
    }

    if (obj->flag_model_a != 0) {
        mem_util_set(&bg_san_flags[0], 0, sizeof(CourseFlag));
        bg_san_init_flag(&bg_san_flags[0], obj->flag_model_a);
    }

    if (obj->flag_model_b) {
        mem_util_set(&bg_san_flags[1], 0, sizeof(CourseFlag));
        bg_san_init_flag(&bg_san_flags[1], obj->flag_model_b);
    }

    alloc_restore_heap();
    for (i = 0; i < 0x78; i++) {
        if (obj->flag_model_a != 0) {
            bg_san_update_flag(&bg_san_flags[0], obj->flag_model_a, 0);
            bg_san_calc_flag_normals(&bg_san_flags[0]);
        }
        if (obj->flag_model_b != 0) {
            bg_san_update_flag(&bg_san_flags[1], obj->flag_model_b, 1);
            bg_san_calc_flag_normals(&bg_san_flags[1]);
        }
    }
}

#include "dol/boot_picture.h"
#ifdef __MWERKS__
extern u32 ScrefcSetMode(s32, void *, s32);
#else
extern u8 ScrefcSetMode(s32, void *, s32);
#endif
#ifdef __MWERKS__
extern void screen_effect_set_image(u32, s32, void *);
#else
extern void screen_effect_set_image(u8, u8, void *);
#endif

// Places the sand clouds of every view.
void bg_san_start(void) {
    BgSanWork *obj;
    s32 count;
    s32 i;

    obj = current_background.work;
    count = camera_get_view_count();
    for (i = 0; i < count; i++) {
        camera_setup_view(i);
        bg_san_init_sand_clouds(obj, i);
        camera_reset_viewport(i);
    }
}

// Per-frame update: sand clouds, dust, spot lights and flags.
void bg_san_update(void) {
    CourseFlag *second_flag;
    BgSanWork *obj;
    u32 view_count_mask;
    s32 count;
    s32 i;

    obj = current_background.work;
    view_count_mask = background_get_view_count_mask();
    background_update_common();
    count = camera_get_view_count();
    for (i = 0; i < count; i++) {
        camera_setup_view(i);
        bg_san_update_sand_clouds(obj, i);
        camera_reset_viewport(i);
    }

    bg_san_update_dust(obj);
    bg_san_update_spot_lights(obj, view_count_mask);
    if (obj->flag_model_a != 0) {
        bg_san_update_flag(&bg_san_flags[0], obj->flag_model_a, 0);
        bg_san_calc_flag_normals(&bg_san_flags[0]);
    }
    if (obj->flag_model_b != 0) {
        second_flag = &bg_san_flags[1];
        bg_san_update_flag(second_flag, obj->flag_model_b, 1);
        bg_san_calc_flag_normals(second_flag);
    }
    current_background.material_callbacks[0] = phys_append_shadow_tev_stage;
}

void bg_san_exit(void) {
    CourseFlag *flag;
    BgSanWork *work;
    AvModel *model_a;
    AvModel *model_b;

    work = current_background.work;
    alloc_switch_to_main_heap();
    model_a = work->flag_model_a;
    if (model_a != NULL) {
        bg_san_free_flag(&bg_san_flags[0], model_a);
        mem_util_set(&bg_san_flags[0], 0, sizeof(CourseFlag));
        work->flag_model_a = NULL;
    }
    model_b = work->flag_model_b;
    if (model_b != NULL) {
        flag = &bg_san_flags[1];
        bg_san_free_flag(flag, model_b);
        mem_util_set(flag, 0, sizeof(CourseFlag));
        work->flag_model_b = NULL;
    }
    alloc_restore_heap();
    screen_effect_free_all();
    screen_effect_free_heap();
    bg_san_exit_spot_lights(work);
}

void bg_san_draw(void) {
    BgSanWork *obj = current_background.work;
    u32 value = background_get_view_count_mask();
    bg_san_draw_sand_clouds(obj);
    bg_san_draw_dust(obj);
    bg_san_draw_spot_lights(obj, value);
    background_draw_common();
}

void bg_san_noop(void) {
}

// Copies a three-component float vector into the indexed light buffer entry.
void bg_san_set_creature_prev_pos(Vec3 *src, s16 index) {
    BgSanWork *work = current_background.work;

    work->creature_prev_pos[index].x = src->x;
    work->creature_prev_pos[index].y = src->y;
    work->creature_prev_pos[index].z = src->z;
}

// Copies the last position of creature `index` to `dst`.
void bg_san_get_creature_prev_pos(Vec3 *dst, s16 index) {
    BgSanWork *work = current_background.work;

    *dst = work->creature_prev_pos[index];
}


/* one step of the executable's random generator, game_rand_seed */
void bg_san_spawn_dust(Vec3 *pos, f32 scale) {
    f32 size = 100.0f * scale;
    f32 speed = 3.0f * scale;
    BgSanWork *work = current_background.work;
    BgSanDust *rec;
    s32 n = 0;
    s32 i = 0;
    f32 t;

    while (n < 5) {
        /* retail keeps the unreachable branch this if/else leaves (b; b) */
        if (i < 20) {
            rec = &work->dust[i];
        } else {
            return;
        }
        if (rec->life <= 0) {
            t = 0.7 + 0.3 * RAND01();
            rec->pos.x = pos->x;
            rec->pos.y = pos->y;
            rec->pos.z = pos->z;
            rec->color.x = 235.0f * t;
            rec->color.y = 80.0f * t;
            rec->color.z = 30.0f * t;
            rec->size = size;
            rec->angle = 0;
            rec->angular_speed = 512.0 * (RAND01() - 0.5);
            rec->life = scale * (300.0 * (0.7 + 0.3 * RAND01()));
            rec->vel.x = 0.0f;
            rec->vel.z = speed;
            rec->vel.y = scale * (17.0 * (0.3 + 0.7 * RAND01()));
            mathutil_mtxA_from_rotate_y(3276.8f * n);
            mathutil_mtxA_tf_vec(&rec->vel, &rec->vel);
            n++;
        }
        i++;
    }
}

void bg_san_init_dust(BgSanWork *obj) {
    memset(obj->dust, 0, sizeof(obj->dust));
}

void bg_san_update_dust(BgSanWork *obj) {
    s32 i;

    for (i = 0; i < 0x14; i++) {
        if (obj->dust[i].life > 0) {
            f64 t;

            obj->dust[i].vel.x *= 0.98;
            obj->dust[i].vel.y *= 0.98;
            obj->dust[i].vel.z *= 0.98;
            obj->dust[i].vel.y = obj->dust[i].vel.y - 0.08f;
            obj->dust[i].pos.x = obj->dust[i].pos.x + obj->dust[i].vel.x;
            obj->dust[i].pos.y = obj->dust[i].pos.y + obj->dust[i].vel.y;
            obj->dust[i].pos.z = obj->dust[i].pos.z + obj->dust[i].vel.z;
            obj->dust[i].angle = obj->dust[i].angle + obj->dust[i].angular_speed;
            obj->dust[i].angular_speed *= 0.99;
            t = 0.02 * (400.0f - obj->dust[i].size);
            obj->dust[i].size = obj->dust[i].size + t;
            if (obj->dust[i].life < 0x50) {
                f32 t = obj->dust[i].life / 80.0f;

                obj->dust[i].color.x = obj->dust[i].color.x * t;
                obj->dust[i].color.y = obj->dust[i].color.y * t;
                obj->dust[i].color.z = obj->dust[i].color.z * t;
            }
            if (obj->dust[i].life > 0) {
                obj->dust[i].life--;
            }
        }
    }
}

typedef struct {
    OrdTblNode node;
    BgSanDust *dust;
} BgSanDustNode;

void bg_san_draw_dust_particle(OrdTblNode *node);

void bg_san_draw_dust(BgSanWork *work) {
    OrdTblNode *data;
    BgSanDust *entry;
    s32 i;
    BgSanDustNode *event;

    mathutil_mtxA_from_mtxB();

    for (i = 0; i < 0x14; i++) {
        entry = &work->dust[i];
        if (entry->life > 0 &&
            test_sphere_in_frustum(&entry->pos, 0.70710677f * entry->size)) {
            data = ord_tbl_get_entry_for_pos(&entry->pos);
            event = ord_tbl_alloc_node(sizeof(BgSanDustNode));
            if (event != 0) {
                event->node.drawFunc = bg_san_draw_dust_particle;
                event->dust = entry;
                ord_tbl_insert_node(data, &event->node);
            }
        }
    }
}

#include "rel/main_rel/background.h"

/* Retail emits this conversion inline at each of its three call sites: bg_san_draw_dust_particle's
   172 instructions contain no call to a scaling helper, and the symbol does not exist in
   symbols.txt. A plain `static` would emit it out of line and add 28 bytes of .text,
   which is what failed the 16-target link. */
static inline u8 scale_to_byte(f32 value, f32 scale) {
	return value * scale;
}

void bg_san_draw_dust_particle(OrdTblNode *node) {
    BackgroundQuad obj;
    Vec3 pos;
    void *handle;
    BgSanDust *src;
    AvModel *model;

    src = ((BgSanDustNode *)node)->dust;
    model = effect_models->entries[EFFECT_MODEL_SMOKE_HI_CONT_B].model;
    mathutil_mtxA_from_mtxB();
    mathutil_mtxA_tf_point(&src->pos, &pos);
    mathutil_mtxA_from_translate(&pos);
    mathutil_mtxA_rotate_z(src->angle);
    memset(&obj, 0, 0x40);
    mathutil_mtxA_to_mtx(obj.mtx);
    obj.half_size = 0.70710677f * src->size;
    obj.color.r = scale_to_byte((u8)src->color.x, 1.0f);
    obj.color.g = scale_to_byte((u8)src->color.y, 1.0f);
    obj.color.b = scale_to_byte((u8)src->color.z, 1.0f);
    obj.color.a = 0xFF;
    obj.flags |= SPRITE3D_RADIUS_IS_HEIGHT;
    obj.cull_radius = 2.0 * obj.half_size;
    handle = model->textureObjects;
    gx_cache_set_num_chans(0);
    gx_cache_set_cull_mode(GX_CULL_FRONT);
    gx_cache_load_tex_obj(handle, GX_TEXMAP0);
    gx_cache_set_tex_coord_gen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, 0, GX_PTIDENTITY);
    gx_cache_set_tev_order(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    gx_cache_set_tev_swap_mode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP0);
    gx_cache_set_tev_kcolor_sel(GX_TEVSTAGE0, GX_TEV_KCSEL_K0);
    gx_cache_set_tev_kalpha_sel(GX_TEVSTAGE0, GX_TEV_KASEL_K0_A);
    gx_cache_set_tev_direct(GX_TEVSTAGE0);
    gx_cache_set_tev_color_in(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_KONST, GX_CC_TEXC, GX_CC_ZERO);
    gx_cache_set_tev_color_op(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
    gx_cache_set_tev_alpha_in(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_KONST, GX_CA_TEXA, GX_CA_ZERO);
    gx_cache_set_tev_alpha_op(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
    gx_cache_set_num_tev_stages(1);
    gx_cache_set_num_tex_gens(1);
    gx_cache_set_z_mode(1, GX_ALWAYS, 0);
    gxutil_set_fog_enable(0);
    gx_cache_set_blend_mode(GX_BM_BLEND, GX_BL_INVDSTCLR, GX_BL_ONE, GX_LO_OR);
    gx_cache_set_z_mode(1, GX_LEQUAL, 0);
    mathutil_mtxA_from_identity();
    bg_draw_quad(&obj);
}

#include "rel/main_rel/bg_lig.h"

#include "mathutil_data.h"
/* SMB1 mathutil_mtxA_tf_vec / mathutil_vec_normalize_len (DOL mathutil asm) */

// A rand15() value as a float in [-0.5, 0.5].
static inline f32 centered_randf(s32 r) {
    return r / 32767.0f - 0.5f;
}

// out = base + dir * len
static inline void vec3_add_scaled(Vec3 *out, Vec3 *base, Vec3 *dir, f32 len) {
    out->x = base->x + dir->x * len;
    out->y = base->y + dir->y * len;
    out->z = base->z + dir->z * len;
}

// max scaled down by t
static inline f32 lerp_to_zero(f32 t, f32 max) {
    return max - t * max;
}

// Respawns a sand cloud at a random point in front of the camera.
void bg_san_spawn_sand_cloud(BgSanSandCloud *cloud, u32 index) {
    Vec3 eye;
    Vec3 prev_eye;
    Vec3 target;
    Vec3 dir;
    Vec3 up;
    Vec3 side;
    Vec3 pos;
    f32 fovy;
    f32 aspect;
    f32 near;
    f32 far;
    s32 car;
    f32 speed;
    f32 base;
    f32 dist;
    f32 depth;
    f32 offset;
    f32 brightness;
    s32 random;

    camera_get_view_pos(index, &eye);
    camera_get_view_prev_pos(index, &prev_eye);
    camera_get_view_interest(index, &target);
    camera_get_view_up(index, &up);
    car = camera_get_current_view_car();
    if (car < 0) {
        return;
    }
    speed = car_get_speed(car);
    {
        Vec3 zero = {0.0f, 0.0f, 0.0f};
        pos = zero;
    }
    {
        Vec3 down = {0.0f, 0.0f, -1.0f};
        dir = down;
    }
    car_get_body_mtx(car, av_system_mathutil_data->mtxA);
    mathutil_mtxA_tf_vec(&dir, &dir);
    mathutil_vec_normalize_len(&dir);
    get_perspective(&fovy, &aspect, &near, &far);
    pos = eye;
    depth = 1.5f * RAND01() - 0.5f;
    base = speed / 10.0f;
    random = rand15();
    dist = base + (near + depth * (100.0f - near));
    vec3_add_scaled(&pos, &pos, &dir, dist);
    offset = (dist / 10.0f) * get_perspective_tan() * centered_randf(random);
    random = rand15();
    vec3_add_scaled(&pos, &pos, &up, offset);
    mathutil_vec_cross_prod(&dir, &up, &side);
    offset = aspect * (dist * get_perspective_tan()) * centered_randf(random);
    vec3_add_scaled(&pos, &pos, &side, offset);
    pos.x += 5.0f;
    cloud->pos = pos;
    brightness = CLAMP_LOW_FIRST(lerp_to_zero(depth, 1.0f), 0.0f, 0.6f);
    cloud->color.x = 170.0f * brightness;
    cloud->color.y = 120.0f * brightness;
    cloud->color.z = 32.0f * brightness;
    cloud->size = (90.0f + base) * (0.6f + 0.4f * RAND01());
    cloud->angle = rand15();
    cloud->angular_speed = 768.0f * centered_randf(rand15());
    cloud->fade = 15;
}

// Spawns the sand clouds when there is a single view.
void bg_san_init_sand_clouds(BgSanWork *obj, s32 unused) {
    s32 i;

    if (camera_get_view_count() < 2) {
        for (i = 0; i < 15; i++) {
            bg_san_spawn_sand_cloud(&obj->clouds[i], 0);
        }
    }
}

#include "rel/main_rel/bg_lig.h"
#include "rel/main_rel/bg_lig.h"

/* distance from a point to the nearest view */
static inline f32 bg_san_nearest_view_dist(Vec3 *pos, Vec3 *cam) {
    f32 dist;
    u32 i;
    u32 count = camera_get_view_count();

    camera_get_view_pos(0, cam);
    dist = vec3_distance(pos, cam);
    for (i = 1; i < count; i++) {
        camera_get_view_pos(i, cam);
        dist = MIN(dist, vec3_distance(pos, cam));
    }
    return dist;
}

// Updates the sand clouds and their target for the current view.
void bg_san_update_sand_clouds(BgSanWork *obj, u32 index) {
    Vec3 cam;
    Vec3 prev_eye;
    Vec3 from;
    Vec3 to;
    Vec3 dir;
    Vec3 probe;
    s32 i;
    s32 car;
    u32 flags;
    f32 best;
    f32 drift_z;
    f32 drift_x;
    f32 speed;

    camera_get_view_pos(index, &cam);
    camera_get_view_prev_pos(index, &prev_eye);
    car = camera_get_current_view_car();
    if (car < 0) {
        return;
    }
    if (camera_get_view_count() >= 2) {
        return;
    }
    speed = car_get_speed(car);
    flags = coli_get_trigger_area_flags(&cam, 3);
    if (flags & 1) {
        obj->cloud_brightness = obj->cloud_brightness + 0.05 * (1.0f - obj->cloud_brightness);
    } else if (flags & 2) {
        obj->cloud_brightness = obj->cloud_brightness + 0.05 * (0.5f - obj->cloud_brightness);
    } else {
        obj->cloud_brightness = obj->cloud_brightness + 0.05 * -obj->cloud_brightness;
    }

    drift_x = 2.5f;
    drift_z = 0.1f;
    for (i = 0; i < 14; i++) {
        obj->clouds[i].pos.x += drift_x;
        obj->clouds[i].pos.z += drift_z;
        obj->clouds[i].angle += obj->clouds[i].angular_speed;
        best = bg_san_nearest_view_dist(&obj->clouds[i].pos, &probe);
        if (camera_is_sphere_visible(&obj->clouds[i], obj->clouds[i].size) == 0) {
            obj->clouds[i].fade++;
        } else if (best > 50.0f + speed / 10.0f) {
            obj->clouds[i].fade++;
        } else if (obj->clouds[i].fade > 0) {
            obj->clouds[i].fade--;
        }
        if (obj->clouds[i].fade > 15) {
            bg_san_spawn_sand_cloud(&obj->clouds[i], index);
        }
    }

    if (obj->clouds[14].fade > 0) {
        obj->clouds[14].fade--;
    }
    camera_get_view_pos(index, &from);
    camera_get_view_interest(index, &to);
    dir.x = to.x - from.x;
    dir.y = to.y - from.y;
    dir.z = to.z - from.z;
    mathutil_vec_normalize_len(&dir);
    vec3_add_scaled(&obj->clouds[14].pos, &from, &dir, 20.0f);
    obj->clouds[14].size = 70.0f;
    obj->clouds[14].color.x = 170.0f;
    obj->clouds[14].color.y = 120.0f;
    obj->clouds[14].color.z = 33.0f;
}

BgSanSandCloud;
void bg_san_draw_sand_cloud(OrdTblNode *node);

typedef struct {
    OrdTblNode node;
    BgSanSandCloud *cloud;
} BgSanSandCloudNode;

// Queues the draw nodes of the sand clouds in view.
void bg_san_draw_sand_clouds(BgSanWork *obj) {
    OrdTblNode *owner;
    u8 i;
    f32 factor;
    BgSanSandCloudNode *node;

    if (camera_get_view_count() >= 2) {
        return;
    }
    if (obj->cloud_brightness < 0.1f) {
        return;
    }

    factor = 0.70710677f;
    for (i = 0; i < 15; i++) {
        mathutil_mtxA_from_mtxB();
        if (test_sphere_in_frustum(&obj->clouds[i], factor * obj->clouds[i].size) != 0) {
            owner = ord_tbl_get_entry(0);
            node = ord_tbl_alloc_node(sizeof(BgSanSandCloudNode));
            if (node != 0) {
                node->node.drawFunc = bg_san_draw_sand_cloud;
                node->cloud = &obj->clouds[i];
                ord_tbl_insert_node(owner, &node->node);
            }
        }
    }
}

#include "rel/main_rel/background.h"

/* Draws one sand cloud. */
void bg_san_draw_sand_cloud(OrdTblNode *node) {
    Vec3 view_pos;
    Vec3 cam;
    BackgroundQuad packet;
    AvModel *scene;
    BgSanSandCloud *src;
    void *view;
    BgSanWork *env;
    f32 dist;
    f32 size;
    f32 bright;
    f32 scale;
    s16 fade;

    env = current_background.work;
    scene = effect_models->entries[EFFECT_MODEL_SMOKE_HI_CONT_B].model;
    src = ((BgSanSandCloudNode *)node)->cloud;

    mathutil_mtxA_from_mtxB();
    mathutil_mtxA_tf_point(&src->pos, &view_pos);
    mathutil_mtxA_from_translate(&view_pos);
    mathutil_mtxA_rotate_z((s16)src->angle);

    dist = bg_san_nearest_view_dist(&src->pos, &cam);

    if (dist < 20.0f) {
        dist = dist / 20.0f;
    } else {
        dist = 1.0f;
    }

    fade = src->fade;
    if (fade > 0) {
        dist *= 1.0f - fade / 15.0f;
    }

    memset(&packet, 0, sizeof(packet));
    mathutil_mtxA_to_mtx(packet.mtx);

    size = src->size;
    scale = CLAMP_LOW_FIRST(dist, 0.0f, 1.0f);
    bright = env->cloud_brightness;
    packet.half_size = 0.70710677f * size;
    packet.color.r = bright * ((u8)src->color.x * scale);
    packet.color.g = bright * ((u8)src->color.y * scale);
    packet.color.b = bright * ((u8)src->color.z * scale);
    packet.color.a = 0xFF;

    if (scale * bright < 0.1f) {
        return;
    }

    packet.flags |= SPRITE3D_RADIUS_IS_HEIGHT;
    packet.cull_radius = 2.0 * packet.half_size;
    view = scene->textureObjects;
    gx_cache_set_num_chans(0);
    gx_cache_set_cull_mode(GX_CULL_FRONT);
    gx_cache_load_tex_obj(view, GX_TEXMAP0);
    gx_cache_set_tex_coord_gen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, 0, GX_PTIDENTITY);
    gx_cache_set_tev_order(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    gx_cache_set_tev_swap_mode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP0);
    gx_cache_set_tev_kcolor_sel(GX_TEVSTAGE0, GX_TEV_KCSEL_K0);
    gx_cache_set_tev_kalpha_sel(GX_TEVSTAGE0, GX_TEV_KASEL_K0_A);
    gx_cache_set_tev_direct(GX_TEVSTAGE0);
    gx_cache_set_tev_color_in(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_KONST, GX_CC_TEXC, GX_CC_ZERO);
    gx_cache_set_tev_color_op(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
    gx_cache_set_tev_alpha_in(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_KONST, GX_CA_TEXA, GX_CA_ZERO);
    gx_cache_set_tev_alpha_op(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
    gx_cache_set_num_tev_stages(1);
    gx_cache_set_num_tex_gens(1);
    gx_cache_set_z_mode(1, GX_ALWAYS, 0);
    gxutil_set_fog_enable(0);
    gx_cache_set_blend_mode(GX_BM_BLEND, GX_BL_INVDSTCLR, GX_BL_ONE, GX_LO_OR);
    mathutil_mtxA_from_identity();
    bg_draw_quad(&packet);
}

void bg_san_init_spot_lights(BgSanWork *work) {
    s32 count = work->spots.count;
    SpotLight *light = work->spots.lights;

    while (count > 0) {
        light->point_count = 1;
        spot_light_init_peek(light);
        count--;
        light++;
    }
}

void bg_san_exit_spot_lights(BgSanWork *work) {
    s32 count = work->spots.count;
    SpotLight *light = work->spots.lights;

    while (count > 0) {
        spot_light_exit(light);
        count--;
        light++;
    }
}

#include "rel/main_rel/bg_lig.h"

void bg_san_update_spot_lights(BgSanWork *work, u32 view_count_mask) {
    s32 count = work->spots.count;
    SpotLight *light = work->spots.lights;

    while (count > 0) {
        u32 flags = light->flags;

        if ((flags / SPOT_BLUE) & 1) {
            f32 x = 0.65f;
            f32 y = 0.75f;
            light->color.x = x;
            light->color.y = y;
            light->color.z = 1.0f;
        } else if ((flags / SPOT_RED) & 1) {
            f32 y = 0.0f;
            f32 x = 1.0f;
            light->color.x = x;
            light->color.y = y;
            light->color.z = y;
        } else {
            light->color.x = PPC_FABS(mathutil_sin(
                (game_frame_count * ANGLE_PER_DEGREE)));
            light->color.y = PPC_FABS(mathutil_sin(
                (game_frame_count * ANGLE_PER_DEGREE * 0.5)));
            light->color.z = PPC_FABS(mathutil_sin(
                (game_frame_count * ANGLE_PER_DEGREE * 2.0)));
        }

        spot_light_update_rot(light, view_count_mask);
        count--;
        light++;
    }
}

// Applies the operation to each entry in the object.
void bg_san_draw_spot_lights(BgSanWork *work, u32 view_count_mask) {
    s32 count = work->spots.count;
    SpotLight *light = work->spots.lights;

    while (count > 0) {
        spot_light_draw(light, view_count_mask);
        count--;
        light++;
    }
}

/* the objects by name: indices into background_san_model_rules (background.c) */
enum {
    SAN_MODEL_SAN_WAVE_PAT_M,
    SAN_MODEL_SAN_WAVE_PAT_S,
    SAN_MODEL_GOROFRAG_VTX,
    SAN_MODEL_GOROFRAG2_VTX
};

s32 bg_san_register_model(s32 index, AvModelEntry *entry) {
    AvModel *data = entry->model;
    BgSanWork *state = current_background.work;
    void *value = data->textureObjects;

    switch (index) {
    case SAN_MODEL_SAN_WAVE_PAT_M:
        state->distort_texture = value;
        break;
    case SAN_MODEL_SAN_WAVE_PAT_S:
        state->unread_texture = value;
        break;
    case SAN_MODEL_GOROFRAG_VTX:
        if (state->flag_model_a == 0) {
            state->flag_model_a = data;
        }
        break;
    case SAN_MODEL_GOROFRAG2_VTX:
        if (state->flag_model_b == 0) {
            state->flag_model_b = data;
        }
        break;
    }

    return 1;
}

/* the objects by name: indices into background_san_entry_rules (background.c) */
enum {
    SAN_ENTRY_PATLAMP_A,
    SAN_ENTRY_PATLAMP_B,
    SAN_ENTRY_PATLAMP_C,
    SAN_ENTRY_PATLAMP_D
};

s32 bg_san_register_entry(s32 rule, CourseObject *object) {
    BgSanWork *base = current_background.work;

    switch (rule) {
    case SAN_ENTRY_PATLAMP_A:
        base->spots.lights[base->spots.count].flags |= SPOT_ON_OBJECT;
        base->spots.lights[base->spots.count].flags |= SPOT_BLUE;
        base->spots.lights[base->spots.count].object = object;
        base->spots.count += 1;
        if (base->spots.count >= 0x20) {
            OSPanic("bg_san.c", 0x4E7, "SPOT LIGHT OVER!");
        }
        break;
    case SAN_ENTRY_PATLAMP_B:
        base->spots.lights[base->spots.count].flags |= SPOT_ON_OBJECT;
        base->spots.lights[base->spots.count].flags |= SPOT_RED;
        base->spots.lights[base->spots.count].object = object;
        base->spots.count += 1;
        if (base->spots.count >= 0x20) {
            OSPanic("bg_san.c", 0x4EE, "SPOT LIGHT OVER!");
        }
        break;
    case SAN_ENTRY_PATLAMP_C:
        base->spots.lights[base->spots.count].flags |= SPOT_ON_OBJECT;
        base->spots.lights[base->spots.count].flags |= SPOT_BLUE;
        base->spots.lights[base->spots.count].flags |= SPOT_NO_FADE;
        base->spots.lights[base->spots.count].object = object;
        base->spots.count += 1;
        if (base->spots.count >= 0x20) {
            OSPanic("bg_san.c", 0x4F6, "SPOT LIGHT OVER!");
        }
        break;
    case SAN_ENTRY_PATLAMP_D:
        base->spots.lights[base->spots.count].flags |= SPOT_ON_OBJECT;
        base->spots.lights[base->spots.count].flags |= SPOT_RED;
        base->spots.lights[base->spots.count].flags |= SPOT_NO_FADE;
        base->spots.lights[base->spots.count].object = object;
        base->spots.count += 1;
        if (base->spots.count >= 0x20) {
            OSPanic("bg_san.c", 0x4FE, "SPOT LIGHT OVER!");
        }
        break;
    }
    return 1;
}

void bg_san_init_flag(CourseFlag *flag, AvModel *model) {
    u32 *count;
    ModelVertex *verts;
    u32 i;
    u32 j;
    u32 column;
    u32 link_index;
    CourseFlagNode *node;
    CourseFlagNode *other;
    CourseFlagNode *fixed_node;
    CourseFlagNode *first;
    CourseFlagNode *best;
    f32 best_dist;
    f32 dist;
    f32 sag;
    Vec3 ref;
    CourseFlagNode fixed_swap_node;
    CourseFlagNode rotated_node;
    CourseFlagNode node32_swap;
    CourseFlagNode node31_swap;
    CourseFlagNode column_swap_node;
    CourseFlagNode first_column_swap_node;
    CourseFlagNode x_swap_node;

    if (model != NULL) {
        flag->node_count = 0;
        flag->link_count = 0;
        count = av_disp_get_effective_header(model);
        verts = av_disp_get_effective_vertices(model);
        flag->nodes = alloc_zeroed_from_heap(__OSCurrHeap, *count * sizeof(CourseFlagNode), "bg_san.c", 0x516);
        flag->positions = alloc_zeroed_from_heap(__OSCurrHeap, *count * sizeof(Vec3), "bg_san.c", 0x517);
        for (i = 0; i < *count; i++) {
            flag->positions[i] = verts->pos;
            verts++;
        }

        verts = av_disp_get_effective_vertices(model);
        flag->node_count = 0;
        for (i = 0; i < *count; i++, verts++) {
            CourseFlagNode *nodes = flag->nodes;
            u32 found = -1;
            u32 known_count = flag->node_count;
            CourseFlagNode *known = nodes;

            for (j = 0; j < known_count; j++, known++) {
                if (mathutil_vec_distance_sq(&known->pos, (Vec3 *)&verts->pos) < 1e-5) {
                    found = j;
                    break;
                }
            }

            if (found != -1) {
                known = &nodes[found];
                known->vtx_indices[known->vtx_count] = i;
                flag->nodes[found].vtx_count++;
            } else {
                known = &nodes[flag->node_count];
                known->rest_pos = verts->pos;
                known->prev_pos = known->rest_pos;
                known->pos = known->prev_pos;
                {
                    Vec3 zero = {0.0f, 0.0f, 0.0f};
                    known->vel = zero;
                }
                known->fixed = verts->flags;
                mem_util_set(known->vtx_indices, 0xFF, sizeof(known->vtx_indices));
                known->vtx_count = 1;
                known->vtx_indices[0] = i;
                known->cleared_byte = 0;
                flag->node_count++;
            }
        }

        fixed_node = flag->nodes;
        for (i = 0; i < flag->node_count; i++, fixed_node++) {
            if (fixed_node->fixed & 1) {
                fixed_node->weight = -1.0f;
                fixed_node->fixed = 0;
            } else {
                fixed_node->weight = 0.0f;
                fixed_node->fixed = 1;
            }
        }

        node = flag->nodes;
        for (i = 0; i < flag->node_count - 1; i++, node++) {
            other = &flag->nodes[i] + 1;
            for (j = i + 1; j < flag->node_count; j++, other++) {
                if (!(node->fixed & 1) && (other->fixed & 1)) {
                    fixed_swap_node = *node;
                    *node = *other;
                    *other = fixed_swap_node;
                }
            }
        }

        node = flag->nodes;
        for (i = 0; i < flag->node_count - 1; i++, node++) {
            other = &flag->nodes[i] + 1;
            for (j = i + 1; j < flag->node_count; j++, other++) {
                if (!(node->fixed & 1) && !(other->fixed & 1) && node->pos.x > other->pos.x) {
                    x_swap_node = *node;
                    *node = *other;
                    *other = x_swap_node;
                }
            }
        }

        node = flag->nodes;
        for (i = 0; i < flag->node_count; i++, node++) {
            if (!(node->fixed & 1)) {
                break;
            }
        }

        first = node;
        for (i = 0; i < 8; i++, node++) {
            for (j = i + 1, other = node + 1; j < 9; j++, other++) {
                if (node->pos.y < other->pos.y) {
                    first_column_swap_node = *node;
                    *node = *other;
                    *other = first_column_swap_node;
                }
            }
        }

        for (column = 0, first += 9; column < 10; column++, first += 11) {
            for (i = 0, node = first; i < 10; i++, node++) {
                for (j = i + 1, other = node + 1; j < 11; j++, other++) {
                    if (node->pos.y < other->pos.y) {
                        column_swap_node = *node;
                        *node = *other;
                        *other = column_swap_node;
                    }
                }
            }
        }

        best = flag->nodes;
        best_dist = 100000.0f;
        ref.x = best[33].pos.x;
        ref.y = best[42].pos.y;
        for (i = 0, node = best; i < flag->node_count - 1; i++, node++) {
            if (node->fixed & 1) {
                /* Planar distance through the 3D kernel: z is a literal 0.0f, which retail squares. */
                dist = mathutil_sqrt(mathutil_sum_of_sq_3(node->pos.x - ref.x, node->pos.y - ref.y, 0.0f));
                if (best_dist > dist) {
                    best_dist = dist;
                    best = node;
                }
            }
        }
        node31_swap = flag->nodes[31];
        flag->nodes[31] = *best;
        *best = node31_swap;

        best = flag->nodes;
        best_dist = 100000.0f;
        ref.x = best[41].pos.x;
        ref.y = best[52].pos.y;
        for (i = 0, node = best; i < flag->node_count; i++, node++) {
            if (node->fixed & 1) {
                dist = mathutil_sqrt(mathutil_sum_of_sq_3(node->pos.x - ref.x, node->pos.y - ref.y, 0.0f));
                if (best_dist > dist) {
                    best_dist = dist;
                    best = node;
                }
            }
        }
        node32_swap = flag->nodes[32];
        flag->nodes[32] = *best;
        *best = node32_swap;

        rotated_node = flag->nodes[32];
        for (i = 33, node = &flag->nodes[33]; i < 42; i++, node++) {
            node[-1] = node[0];
        }
        flag->nodes[41] = rotated_node;

        for (i = 0, node = &flag->nodes[31]; i < flag->node_count - 31; i++, node++) {
            sag = ((s32)i / 11 + 1) / 12.0f;
            node->weight = -CLAMP_LOW_FIRST(sag, 0.0f, 1.0f);
            if (i == 0 || i == 10) {
                node->weight = 0.0f;
            }
        }

        flag->link_count = 220;
        flag->links = alloc_zeroed_from_heap(__OSCurrHeap, flag->link_count * sizeof(CourseFlagLink), "bg_san.c", 0x5C7);

        link_index = 0;
        for (i = 0, node = &flag->nodes[31]; i < flag->node_count - 32; i++, node++) {
            if ((i + 1) % 11 != 0) {
                flag->links[link_index].a = node;
                flag->links[link_index].b = node + 1;
                flag->links[link_index].rest_len_sq = mathutil_sum_of_sq_3(node->pos.x - (node + 1)->pos.x, node->pos.y - (node + 1)->pos.y, node->pos.z - (node + 1)->pos.z);
                link_index++;
            }
        }
        for (i = 0, node = &flag->nodes[31]; i < flag->node_count - 42; i++, node++) {
            flag->links[link_index].a = node;
            flag->links[link_index].b = node + 11;
            flag->links[link_index].rest_len_sq = mathutil_sum_of_sq_3(node->pos.x - (node + 11)->pos.x, node->pos.y - (node + 11)->pos.y, node->pos.z - (node + 11)->pos.z);
            link_index++;
        }
    }
}

/* one step of the executable's random generator, game_rand_seed, scaled to [0, 1]; returned as f64 so the
 * callers' scale and offset are applied in double precision, as retail does */
static inline f64 course_flag_randf(void) {
    return RAND01();
}

/* random push added to a node's velocity */
static inline void course_flag_jitter_node(CourseFlagNode *node) {
    node->vel.x += 0.02f * course_flag_randf() - 0.005f;
    node->vel.y += 0.004f * (f32)course_flag_randf();
    node->vel.z += 0.02f * 10.0 * course_flag_randf() - 0.02f * 5.0;
}
/* Steps the node and link arrays of `flag`: moves free nodes by their velocity, relaxes the links four
 * times, damps the velocities and adds a random push, then copies each node's position into the model's
 * vertices listed in the node. */
void bg_san_update_flag(CourseFlag *flag, AvModel *model, s32 index) {
    ModelVertex *verts;
    u32 j;
    u32 pass;
    CourseFlagLink *link;
    CourseFlagNode *a;
    CourseFlagNode *b;
    u32 i;
    CourseFlagNode *node;
    f32 len;
    Vec3 delta;
    Vec3 *delta_ptr = &delta;
    f32 inv;
    f32 rest_len;
    f32 weight_a;
    f32 weight_b;
    f32 share_a;
    f32 share_b;

    if (flag != NULL && model != NULL) {
        verts = av_disp_get_effective_vertices(model);

        for (i = 0, node = flag->nodes; i < flag->node_count; i++, node++) {
            if (!(node->fixed & 1)) {
                node->prev_pos = node->pos;
                node->pos.x += node->vel.x;
                node->pos.y += node->vel.y;
                node->pos.z += node->vel.z;
                node->pos.y -= 0.0013611111376020642;
                node->vel.y -= 0.0027222224f;
            }
        }

        for (pass = 0; pass < 4; pass++) {
            for (j = 0, link = flag->links; j < flag->link_count; j++, link++) {
                a = link->a;
                b = link->b;
                if (a != NULL && b != NULL) {
                    delta_ptr->x = a->pos.x - b->pos.x;
                    delta_ptr->y = a->pos.y - b->pos.y;
                    delta_ptr->z = a->pos.z - b->pos.z;
                    len = mathutil_sum_of_sq_3(delta_ptr->x, delta_ptr->y, delta_ptr->z);
                    if (len - 0.0001f > link->rest_len_sq) {
                        inv = mathutil_rsqrt_and_sqrt(len, &len);
                        rest_len = mathutil_sqrt(link->rest_len_sq);
                        len = inv * (len - rest_len);
                        delta_ptr->x *= len;
                        delta_ptr->y *= len;
                        delta_ptr->z *= len;
                        weight_a = a->weight;
                        weight_b = b->weight;
                        rest_len = 1.0f / (weight_a + weight_b);
                        share_a = weight_a * rest_len;
                        share_b = weight_b * rest_len;
                        a->pos.x -= delta_ptr->x * share_a;
                        a->pos.y -= delta_ptr->y * share_a;
                        a->pos.z -= delta_ptr->z * share_a;
                        b->pos.x += delta_ptr->x * share_b;
                        b->pos.y += delta_ptr->y * share_b;
                        b->pos.z += delta_ptr->z * share_b;
                    }
                }
            }
        }

        for (i = 0, node = flag->nodes; i < flag->node_count; i++, node++) {
            node->vel.x *= 0.9;
            node->vel.y *= 0.9;
            node->vel.z *= 0.9;
            node->vel.x += 0.1 * (node->pos.x - node->prev_pos.x);
            node->vel.y += 0.1 * (node->pos.y - node->prev_pos.y);
            node->vel.z += 0.1 * (node->pos.z - node->prev_pos.z);
            /* retail repeats the same push on both paths of index (the loop is compiled twice) */
            if (index == 0) {
                course_flag_jitter_node(node);
            } else {
                course_flag_jitter_node(node);
            }
        }

        for (i = 0, node = flag->nodes; i < flag->node_count; i++, node++) {
            for (j = 0; j < node->vtx_count; j++) {
                verts[node->vtx_indices[j]].pos = node->pos;
            }
        }
    }
}

#include "psvec.h"
#include "rel/main_rel/bg_lig.h"

/* Recomputes the normals of the flag's 11-wide grid (nodes 31 and up) and stores them in the model's vertices. */
void bg_san_calc_flag_normals(CourseFlag *flag) {
    void *model;
    ModelVertex *vertices;
    u32 i;
    CourseFlagNode *node;
    u32 j;
    Vec3 a;
    Vec3 b;
    Vec3 normal;

    if (flag != NULL) {
        model = flag->model;
        if (model != NULL) {
            vertices = av_disp_get_effective_vertices(model);
            node = &flag->nodes[31];
            for (i = 0; i < flag->node_count - 31; i++, node++) {
                if (i > flag->node_count - 12) {
                    if (i + 1 == 11) {
                        psvec_sub(&node[-1].pos, &node->pos, &a);
                        psvec_sub(&node[-11].pos, &node->pos, &b);
                        mathutil_vec_normalize_len(&a);
                        mathutil_vec_normalize_len(&b);
                        mathutil_vec_cross_prod(&a, &b, &normal);
                    } else {
                        psvec_sub(&node[-11].pos, &node->pos, &a);
                        psvec_sub(&node[1].pos, &node->pos, &b);
                        mathutil_vec_normalize_len(&a);
                        mathutil_vec_normalize_len(&b);
                        mathutil_vec_cross_prod(&a, &b, &normal);
                    }
                } else {
                    if (i + 1 == 11) {
                        psvec_sub(&node[11].pos, &node->pos, &a);
                        psvec_sub(&node[-1].pos, &node->pos, &b);
                        mathutil_vec_normalize_len(&a);
                        mathutil_vec_normalize_len(&b);
                        mathutil_vec_cross_prod(&a, &b, &normal);
                    } else {
                        psvec_sub(&node[1].pos, &node->pos, &a);
                        psvec_sub(&node[11].pos, &node->pos, &b);
                        mathutil_vec_normalize_len(&a);
                        mathutil_vec_normalize_len(&b);
                        mathutil_vec_cross_prod(&a, &b, &normal);
                    }
                }
                for (j = 0; j < node->vtx_count; j++) {
                    vertices[node->vtx_indices[j]].normal = normal;
                }
            }
        }
    }
}

void bg_san_free_flag(CourseFlag *flag, AvModel *model) {
    u32 *count;
    ModelVertex *vertex;
    u32 i;

    if (flag != NULL) {
        count = av_disp_get_effective_header(model);
        vertex = av_disp_get_effective_vertices(model);
        for (i = 0; i < *count; i++) {
            vertex->pos = flag->positions[i];
            vertex++;
        }
        if (flag->nodes != NULL) {
            alloc_free_to_heap(__OSCurrHeap, flag->nodes, "bg_san.c", 0x6B6);
        }
        if (flag->links != NULL) {
            alloc_free_to_heap(__OSCurrHeap, flag->links, "bg_san.c", 0x6B9);
        }
        if (flag->positions != NULL) {
            alloc_free_to_heap(__OSCurrHeap, flag->positions, "bg_san.c", 0x6BC);
        }
    }
}

CourseFlag bg_san_flags[2];
