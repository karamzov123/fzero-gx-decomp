/* Built with -fp_contract off (TU-wide build setting, MWCC's default; SMB1's game code from the same engine builds this way). */
#include "types.h"
#include "rel/main_rel/objput_api.h"
#include "rel/main_rel/frustum.h"
#include "rel/main_rel/camera_view.h"
#include "dolphin/gx/GXFunc.h"
#include "dol/gxutil.h"
#include "dol/mathutil.h"
#include "dol/mem_util.h"
#include "dolphin/os/OSError.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/spline.h"
#include "psvec.h"
#include "rel/main_rel/bg_cas.h"

extern void camera_reset_viewport(s32);
extern void background_init_common(void);
extern void background_draw_common(void);
extern void screen_effect_free_all(void);
extern void screen_effect_free_heap(void);
extern void bg_cas_init_coin_spawner(BgCasCoinSpawner *data);
extern void bg_cas_start_coin_spawner(int *value);
extern void background_update_common(void);
extern void bg_cas_update_coins(void);

#include "game/game_main.h"

typedef struct BgCasDiceViews {
    u8 pad0[0x104];
    u32 scissor_left;
    u8 pad1[0xC];
    u32 scissor_top;
    u8 pad2[0xC];
    u32 scissor_width;
    u8 pad3[0xC];
    u32 scissor_height;
    u8 pad4[0xC];
    u32 divided_width;
    u8 pad5[0xC];
    u32 divided_height;
    u8 pad6[0xC];
    f32 view_size_divisor;
} BgCasDiceViews;

typedef struct BgCasWork {
    u8 pad0[4];
    u8 dice_count;
    u8 pad5[0x163];
    f32 view_size_divisor;
} BgCasWork;

void bg_cas_init_dice_views(BgCasWork *work);

BgCasCoinSpawner bg_cas_coin_spawner;

CubeFace bg_cas_dice_faces[6] = {
    {{0, 1, 3, 2}, {1.0f, 0.0f, 0.0f}},
    {{0, 4, 5, 1}, {0.0f, 1.0f, 0.0f}},
    {{0, 2, 6, 4}, {0.0f, 0.0f, 1.0f}},
    {{4, 6, 7, 5}, {-1.0f, 0.0f, 0.0f}},
    {{2, 3, 7, 6}, {0.0f, -1.0f, 0.0f}},
    {{1, 5, 7, 3}, {0.0f, 0.0f, -1.0f}},
};

Vec3 bg_cas_dice_corners[8] = {
    {1.0f, 1.0f, 1.0f},
    {1.0f, 1.0f, -1.0f},
    {1.0f, -1.0f, 1.0f},
    {1.0f, -1.0f, -1.0f},
    {-1.0f, 1.0f, 1.0f},
    {-1.0f, 1.0f, -1.0f},
    {-1.0f, -1.0f, 1.0f},
    {-1.0f, -1.0f, -1.0f},
};

#include "dol/boot_picture.h"
extern u8 ScrefcSetMode(s32, void *, s32);
extern void screen_effect_set_image(u8, u8, void *);
extern void screen_effect_set_callback(u8, void *);
extern void bg_cas_draw_dice(void);

void bg_cas_load(void) {
    u32 local[4] = {0, 0x028001E0, 0, 1};
    BackgroundWork *obj = current_background.work;

    obj->effect_slot = (u8)ScrefcSetMode(35, local, 0);
    screen_effect_set_image((u8)obj->effect_slot, 0, boot_picture_image_ptr);
    screen_effect_set_callback((u8)obj->effect_slot, bg_cas_draw_dice);
}

extern void screen_effect_free_all(void);
extern void screen_effect_free_heap(void);
extern void background_init_common(void);
extern void bg_cas_init_coin_spawner(BgCasCoinSpawner *data);
extern void bg_cas_start_coin_spawner(int *value);

// Set up the stage again; the dice model is kept.
void bg_cas_init(void) {
    s32 view_count;
    BackgroundWork *obj;
    u8 *status;
    void *dice_model;

    view_count = camera_get_view_count();
    obj = current_background.work;
    status = (u8 *)&obj->skeleton_lap_or_dice_count;
    dice_model = obj->dice_model;
    mem_util_set(obj, 0, 0x174);
    obj->dice_model = dice_model;

    if (obj->dice_model != 0 && view_count <= 1) {
        bg_cas_init_dice_views((BgCasWork *)obj);
    } else {
        screen_effect_free_all();
        screen_effect_free_heap();
        *status = 0;
    }

    obj->placed_object_index_or_cube_count = -1;
    background_init_common();
    bg_cas_init_coin_spawner(&bg_cas_coin_spawner);
    bg_cas_start_coin_spawner((int *)&bg_cas_coin_spawner);

    if (*status == 0) {
        screen_effect_free_all();
        screen_effect_free_heap();
        *status = 0;
    }
}

// Stage start: nothing to do.
void bg_cas_start(void) {
}

void bg_cas_update(void) {
    background_update_common();
    bg_cas_update_coins();
}

void bg_cas_exit(void) {
    screen_effect_free_all();
    screen_effect_free_heap();
}

void bg_cas_draw(void) {
    background_draw_common();
}

// Stage table slot 6: nothing to do.
void bg_cas_noop(void) {
}

extern void get_perspective(f32 *, f32 *, f32 *, f32 *);
extern void C_MTXLightPerspective(f32 *, f32, f32, f32, f32, f32, f32);
void bg_cas_init_dice_views(BgCasWork *work) {
    BgCasDiceViews *view;
    u8 *mtx_ptr;
    f32 unit;
    u32 x;
    u32 width;
    u32 y;
    u32 height;
    s32 i;
    BgCasDiceViews *views;
    s16 center_x;
    s16 center_y;
    f32 x_ratio;
    f32 y_f;
    f32 left;
    f32 top;
    f32 ndc_height;
    f32 ndc_width;
    f32 fovy;
    f32 aspect;
    f32 near_z;
    f32 far_z;
    int view_count;
    u32 scaled_width;
    u32 scaled_height;

    view_count = camera_get_view_count();
    views = (BgCasDiceViews *)((u8 *)work + 4);
    unit = 1.0f;
    work->dice_count = 0;
    work->view_size_divisor = unit;
    i = 0;
    view = views;
    mtx_ptr = (u8 *)views;
    while (i < view_count) {
        camera_setup_view(i);
        GXGetScissor(&view->scissor_left, &view->scissor_top, &view->scissor_width, &view->scissor_height);
        scaled_width = (view->scissor_width / views->view_size_divisor);
        view->divided_width = scaled_width;
        scaled_height = (view->scissor_height / views->view_size_divisor);
        view->divided_height = scaled_height;
        width = view->scissor_width;
        height = view->scissor_height;
        x = view->scissor_left;
        y = view->scissor_top;
        center_x = (x + (width >> 1));
        center_y = (y + (height >> 1));
        x_ratio = ((f32)(s16)x / center_x);
        y_f = (s16)y;
        left = (x_ratio - unit);
        top = ((y_f / center_y) - unit);
        get_perspective(&fovy, &aspect, &near_z, &far_z);
        ndc_height = ((((f32)(s16)(y + height) / center_y) - unit) - top);
        ndc_width = ((((f32)(s16)(x + width) / center_x) - unit) - left);
        C_MTXLightPerspective((f32 *)(((0x44) + mtx_ptr)), fovy, aspect, (unit / ndc_width), (-1.0f / ndc_height), ((-left) / ndc_width), ((-top) / ndc_height));
        camera_reset_viewport(i);
        view = (BgCasDiceViews *)((u8 *)view + 4);
        mtx_ptr += 0x30;
        i++;
    }
}

#include "game/vec3.h"

typedef struct {
    f32 x, y, z;
} NdcPos;

#include "mathutil_data.h"
extern s16 game_get_submode(void);
extern void screen_effect_set_capture_disabled(u8, u8);
extern void *screen_effect_get_tex_obj(u8, u8);
extern f32 get_perspective_tan(void);
extern void objput_set_alpha(f32);
extern void mathutil_mtxA_rotate_z(s32);
extern void mathutil_mtxA_rotate_y(s32);
extern void mathutil_mtxA_rotate_x(s32);
extern void mathutil_mtxA_project_to_ndc(Vec3 *, NdcPos *, f32);
extern void mathutil_mtxA_mult_left(void *);
#include "mathutil_vec_distance_sq.h"

typedef struct {
    u32 flags;
    u32 draw_area_mask;
    u32 unused_word;
    Vec3 pos;
    s16 rot_x, rot_y, rot_z;
    s16 pad1e;
    Vec3 scale;
} DrawRecord;

typedef struct {
    u8 count;
    u8 pad1[3];
    DrawRecord *records[16];
    f32 matrix[4][12];
    u8 pad104[0x64];
    u32 effect_slot;
} BgCasDiceList;

#include "dolphin/GXVert.h"
#include "game/rand.h"

void bg_cas_draw_dice(void) {
    s32 view;
    Vec3 vertices[4];
    f32 matrix[12];
    Vec3 pos;
    NdcPos transformed;
    Vec3 center;
    BackgroundWork *obj;
    u8 none_near;
    s32 count;
    BgCasDiceList *list;
    s32 j;
    DrawRecord *record;
    DrawRecord *draw_record;
    s32 dice_index;
    u8 *indices;
    Vec3 *points;
    /* Unsigned address induction, with the retail signed loop comparison. */
    u32 i;
    s32 k;

    obj = current_background.work;
    list = (BgCasDiceList *)((u8 *)obj + 4);
    camera_get_current_view();
    if (list->count == 0)
        return;
    if (game_get_submode() == 45)
        return;
    none_near = 1;
    count = camera_get_view_count();
    for (view = 0; view < count; view++) {
        camera_setup_view(view);
        mathutil_mtxA_from_mtxB();
        camera_get_view_pos((u8)view, &pos);
        for (dice_index = 0; dice_index < list->count; dice_index++) {
            record = list->records[dice_index];
            if ((record->draw_area_mask == -1U || (record->draw_area_mask & current_background.draw_area_mask)) &&
                (record->flags & current_background.view_count_mask)) {
                if (mathutil_vec_distance_sq(&pos, &record->pos) < 490000.0f && test_sphere_in_frustum(&record->pos, 20.0f)) {
                    none_near = 0;
                    goto done; /* goto: leaves both loops at the first near object */
                }
            }
        }
    }
done:
    screen_effect_set_capture_disabled(obj->effect_slot, none_near);
    count = camera_get_view_count();
    for (i = 0; (s32)i < count; i++) {
        camera_setup_view(i);
        for (j = 0; j < list->count; j++) {
            draw_record = list->records[j];
            if ((draw_record->draw_area_mask == -1U || (draw_record->draw_area_mask & current_background.draw_area_mask)) &&
                (draw_record->flags & current_background.view_count_mask)) {
                mathutil_mtxA_from_mtxB();
                mathutil_mtxA_translate(&draw_record->pos);
                mathutil_mtxA_rotate_z(draw_record->rot_z);
                mathutil_mtxA_rotate_y(draw_record->rot_y);
                mathutil_mtxA_rotate_x(draw_record->rot_x);
                mathutil_mtxA_rotate_z(0x1c71);
                mathutil_mtxA_rotate_y(0);
                mathutil_mtxA_rotate_x(0x2000);
                mathutil_mtxA_scale_uniform((13.0f));
                mathutil_mtxA_scale(&draw_record->scale);
                gxutil_load_pos_nrm_mtxA();
                gxutil_draw_noop();
                gx_cache_load_tex_obj(screen_effect_get_tex_obj(list->effect_slot, 0), 0);
                gx_cache_set_cull_mode(2);
                gx_cache_set_tex_coord_gen2(0, 0, 0, 30, 0, 125);
                gx_cache_set_tev_order(0, 0, 0, 255);
                gx_cache_set_tev_op(0, 3);
                gx_cache_set_tev_direct(0);
                gx_cache_set_num_tev_stages(1);
                gx_cache_set_num_tex_gens(1);
                gx_cache_set_num_ind_stages(0);
                gx_cache_set_num_chans(0);
                gxutil_set_vtx_desc_direct(512);
                gx_cache_set_z_mode(1, 3, 0);
                gx_cache_set_blend_mode(1, 4, 0, 0);
                mathutil_mtxA_push();
                indices = (u8 *)bg_cas_dice_faces;
                points = bg_cas_dice_corners;
                for (k = 0; k < 6; k++) {
                    mathutil_mtxA_peek();
                    vertices[0] = points[indices[k * 16]];
                    vertices[1] = points[indices[k * 16 + 1]];
                    vertices[2] = points[indices[k * 16 + 2]];
                    vertices[3] = points[indices[k * 16 + 3]];
                    center.x = (vertices[0].x + vertices[2].x) / 2.0f;
                    center.y = (vertices[0].y + vertices[2].y) / 2.0f;
                    center.z = (vertices[0].z + vertices[2].z) / 2.0f;
                    mathutil_mtxA_project_to_ndc(&center, &transformed, get_perspective_tan());
                    mathutil_mtxA_push();
                    mathutil_mtxA_from_translate_xyz(50.0 * -transformed.x,
                                10.0 * -transformed.y,
                                (0.0f));
                    mathutil_mtxA_to_mtx(matrix);
                    mathutil_mtxA_pop();
                    mathutil_mtxA_mult_left(matrix);
                    mathutil_mtxA_mult_left((list->matrix[i]));
                    GXLoadTexMtxImm(av_system_mathutil_data->mtxA, 30, 0);
                    GXBegin(128, 0, 4);
                    GXPosition3f32(vertices[0].x, vertices[0].y, vertices[0].z);
                    GXPosition3f32(vertices[1].x, vertices[1].y, vertices[1].z);
                    GXPosition3f32(vertices[2].x, vertices[2].y, vertices[2].z);
                    GXPosition3f32(vertices[3].x, vertices[3].y, vertices[3].z);
                }
                mathutil_mtx_stack_drop();
                if (obj->dice_model) {
                    gx_cache_set_z_mode(1, 3, 1);
                    mathutil_mtxA_from_mtxB();
                    mathutil_mtxA_translate(&draw_record->pos);
                    mathutil_mtxA_rotate_z(draw_record->rot_z);
                    mathutil_mtxA_rotate_y(draw_record->rot_y);
                    mathutil_mtxA_rotate_x(draw_record->rot_x);
                    mathutil_mtxA_scale(&draw_record->scale);
                    gxutil_load_pos_nrm_mtxA();
                    objput_set_alpha((0.5f));
                    objput_draw_model_immediate(obj->dice_model);
                    objput_set_alpha((1.0f));
                }
            }
        }
        camera_reset_viewport(i);
    }
}

BgCasCoinSpawner *bg_cas_get_coin_spawner(void) {
    return &bg_cas_coin_spawner;
}

typedef struct {
    f32 x, y, z;
} SplineVec;

void bg_cas_init_coin_spawner(BgCasCoinSpawner *data) {
    SplineVec first = {0.0f, 20.0f, 0.0f};
    SplineVec second = {20.0f, 0.0f, 0.0f};

    data->active = 0;
    data->timer = -1;
    bg_cas_coin_spawner.interval = 3;
    bg_cas_coin_spawner.spawn_max = 20;
    bg_cas_coin_spawner.coin_max = 0;
    bg_cas_coin_spawner.unread_fixed_30 = 30;

    mem_util_copy(&bg_cas_coin_spawner.box_center, &first, 0xc);
    mem_util_copy(&bg_cas_coin_spawner.box_size, &second, 0xc);
}

// Start the coin spawner.
void bg_cas_start_coin_spawner(int *value) {
    *value = 1;
}

typedef struct {
    u8 pad_0[0x8];
    s16 id;
    u8 pad_A[0xE];
    f32 restitution;
    u8 pad_1C[0x3C];
    f32 pos_y;
    u8 pad_5C[0x28];
    f32 radius;
    u8 pad_88[0x6C];
    f32 scale_x;
    u8 pad_F8[0x5C];
    u32 age;
} BgCasCoin;

extern u32 game_rand_seed;


extern s16 phys_get_obj_count(s16);
extern BgCasCoin *phys_get_obj(s16, s16);
extern s32 phys_has_obj_flags(BgCasCoin *, u64);
extern void phys_set_obj_flags(BgCasCoin *, u64);
extern void phys_clear_obj_flags(BgCasCoin *, u64);
extern s16 phys_count_remaining_objs(s16);
extern void phys_bounce_obj(BgCasCoin *, SplineVec *, f32);
/* retail evaluates the float argument before the object at both call sites */
#ifdef __MWERKS__
extern void phys_set_obj_alpha(f32, BgCasCoin *);
#else
extern void phys_set_obj_alpha(void *base, f32 value);
#define phys_set_obj_alpha(value, obj) (phys_set_obj_alpha)((obj), (value))
#endif
extern void phys_set_obj_pos(BgCasCoin *, SplineVec *);
extern void phys_set_obj_ang_vel(BgCasCoin *, SplineVec *);
extern void phys_set_obj_vel(BgCasCoin *, SplineVec *);


static inline f32 bg_cas_clamp01(f32 x) {
    return (x < 0.0f) ? 0.0f : ((x > 1.0f) ? 1.0f : x);
}

/* Fade pass: age every object and fade it out over its last 30 frames. */
static inline void bg_cas_fade_coins(void) {
    s16 coin_idx;
    BgCasCoin *coin;
    s16 n;
    f32 limit;
    f32 rem;
    f32 t;

    n = phys_get_obj_count(4);
    for (coin_idx = 0; coin_idx < n; coin_idx++) {
        coin = phys_get_obj(4, coin_idx);
        if (!phys_has_obj_flags(coin, 3)) {
            coin->age++;
        }
        limit = (coin->id % 4 == 0) ? 240.0f : 120.0f;
        if (coin->age > limit) {
            coin->age = 0;
            phys_set_obj_flags(coin, 3);
        } else {
            rem = limit - coin->age;
            if (rem < 30.0f) {
                t = rem / 30.0f;
                phys_set_obj_alpha(bg_cas_clamp01(t), coin);
            }
        }
    }
}

/* Spawn scan over the n objects, starting at the running spawn count. */
static void bg_cas_set_coin_pos(BgCasCoin *coin, SplineVec *out, SplineVec *local_pos) {
    /* Unused preset table: retail keeps its initializer in the literal pool. */
    BgCasCoinSpawner presets[3] = {{1}, {1, 300, 5, 5, 200}, {1, 600, 3, 20, 500}};
    f32 dx;
    f32 dy;
    f32 dz;

    /* position: box center offset by a random point of the box */
    psvec_scale(&bg_cas_coin_spawner.box_size, -0.5f, local_pos);
    dx = bg_cas_coin_spawner.box_size.x * (rand15() / 32767.0f);
    dy = bg_cas_coin_spawner.box_size.y * (rand15() / 32767.0f);
    dz = bg_cas_coin_spawner.box_size.z * (rand15() / 32767.0f);
    local_pos->x += dx;
    local_pos->y += dy;
    local_pos->z += dz;
    psvec_add(&bg_cas_coin_spawner.box_center, local_pos, out);
    phys_set_obj_pos(coin, out);
}

static void bg_cas_set_coin_vel(BgCasCoin *coin, SplineVec *vel, SplineVec *ang_vel) {
    ang_vel->x = 0.05235988f * (rand15() % 2 + 2);
    ang_vel->y = 0.05235988f * (rand15() % 2 + 2);
    ang_vel->z = 0.05235988f * (rand15() % 2 + 2);
    phys_set_obj_ang_vel(coin, ang_vel);

    mem_util_set(vel, 0, sizeof(*vel));
    vel->z = (rand15() % 180 + 30) / 216.0;
    phys_set_obj_vel(coin, vel);
}

static inline void bg_cas_spawn_coins(s16 n) {
    s16 coin_index;
    s16 count;
    BgCasCoin *coin;

    count = 0;
    for (coin_index = count; coin_index < n; coin_index++) {
        coin = phys_get_obj(4, coin_index);
        if (phys_has_obj_flags(coin, 3) && count < bg_cas_coin_spawner.spawn_max && phys_count_remaining_objs(4) < bg_cas_coin_spawner.coin_max) {
            SplineVec out;
            SplineVec coin_pos_offset;
            SplineVec vel;
            SplineVec ang_vel;

            phys_clear_obj_flags(coin, 3);
            phys_clear_obj_flags(coin, 0x8000);
            phys_set_obj_alpha(1.0f, coin);
            coin->age = 0;
            bg_cas_set_coin_pos(coin, &out, &coin_pos_offset);
            bg_cas_set_coin_vel(coin, &vel, &ang_vel);
            count++;
        }
    }
}

void bg_cas_update_coins(void) {
    BgCasCoin *coin;
    s16 coin_index;
    s16 n;
    f32 v;
    f32 base;

    n = phys_get_obj_count(4);
    {
        SplineVec up = {0.0f, 1.0f, 0.0f};

        base = 0.0f;
        for (coin_index = 0; coin_index < n; coin_index++) {
            coin = phys_get_obj(4, coin_index);
            if (phys_has_obj_flags(coin, 0x20)) {
                v = 0.99f * coin->radius * coin->scale_x;
                if (coin->pos_y < base + v) {
                    coin->pos_y = base + v;
                    phys_bounce_obj(coin, &up, 0.05f * coin->restitution);
                    phys_set_obj_flags(coin, 0x40000000);
                }
            }
        }
    }

    bg_cas_fade_coins();

    if ((s32)bg_cas_coin_spawner.active == 1) {
        if (bg_cas_coin_spawner.timer != -1) {
            bg_cas_coin_spawner.timer = (bg_cas_coin_spawner.timer-- > 0) ? bg_cas_coin_spawner.timer-- : 0;
        }
        if (bg_cas_coin_spawner.timer == 0) {
            bg_cas_coin_spawner.active = 0;
        }

        n = phys_get_obj_count(4);
        if (game_frame_count % bg_cas_coin_spawner.interval == 0) {
            bg_cas_spawn_coins(n);
        }
    }
}

int bg_cas_register_model(int rule, void **value) {
    BackgroundWork *object = current_background.work;

    switch (rule) {
    case 0:
        object->dice_model = *value;
        break;
    default:
        break;
    }

    return 1;
    return 1;
}

int bg_cas_register_entry(int rule, CourseObject *value) {
    BackgroundWork *entry = current_background.work;

    switch (rule) {
    case 0: {
        CourseObject *cursor = stcoli_data->objects;
        entry->placed_object_index_or_cube_count = 0;
        while (cursor != value) {
            u32 count = entry->placed_object_index_or_cube_count;
            cursor++;
            entry->placed_object_index_or_cube_count = count + 1;
        }
        value->flags |= 0x80000000;
        break;
    }

    case 1: {
        u8 *p = (u8 *)entry + 4;
        ((CourseObject **)(p + 4))[*p] = value;
        *(u8 *)p = *(u8 *)p + 1;
        value->flags |= 0x80000000;
        if (*p >= 0x10) {
            OSPanic("bg_cas.c", 0x2f2, "DICE OVER!");
        }
        break;
    }
    }

    return 1;
}
