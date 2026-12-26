/* Scenery functions of the group bg_cas. */
#include "game/course_data.h"
#include "game/screen_effect_mode.h"
#include "dolphin/gx/GXEnum.h"
#include "game/inline_math.h"
#include "rel/main_rel/phys_api.h"
#include "game/mtx34.h"
#include "dol/mtx.h"
#include "dol/mathutil_angle.h"
#include "dol/av.h"
#include "minmax.h"
#include "game/main_rel/phys_types.h"
#include "game/main_rel/course_work.h"
#include "types.h"
#include "game/mode.h"
#include "game/screen_capture_rect.h"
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

extern void bg_cas_init_coin_spawner(BgCasCoinSpawner *data);
extern void bg_cas_start_coin_spawner(int *value);
extern void bg_cas_update_coins(void);

#include "game/game_main.h"
#include "rel/main_rel/perspective.h"
#include "rel/main_rel/background_api.h"
#include "rel/main_rel/camera_api.h"
#include "rel/main_rel/game_api.h"
#include "rel/main_rel/screen_effect_api.h"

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
#include "game/vec3.h"
#include "mathutil_data.h"
#include "mathutil.h"
#include "dolphin/GXVert.h"
#include "game/rand.h"
extern u8 ScrefcSetMode(s32 mode, const ScreenCaptureRect *rect, s32 alloc_images);
extern void screen_effect_set_callback(u8 slot, void (*callback)(void *));
extern void bg_cas_draw_dice(void *context);

void bg_cas_load(void) {
    ScreenCaptureRect capture = {0, 0, 640, 480, 0, 0, 1};
    BgCasWork *work = current_background.work;

    work->dice.effect_slot = ScrefcSetMode(SCREEN_EFFECT_DICE, &capture, 0);
    screen_effect_set_image(work->dice.effect_slot, 0, boot_picture_image_ptr);
    screen_effect_set_callback(work->dice.effect_slot, bg_cas_draw_dice);
}

// Set up the stage again; the dice model is kept.
void bg_cas_init(void) {
    s32 view_count;
    BgCasWork *work;
    u8 *status;
    AvModel *dice_model;

    view_count = camera_get_view_count();
    work = current_background.work;
    status = &work->dice.count;
    dice_model = work->dice_model;
    mem_util_set(work, 0, sizeof(BgCasWork));
    work->dice_model = dice_model;

    if (work->dice_model != 0 && view_count <= 1) {
        bg_cas_init_dice_views(work);
    } else {
        screen_effect_free_all();
        screen_effect_free_heap();
        *status = 0;
    }

    work->coin_object = -1;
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

void bg_cas_init_dice_views(BgCasWork *work) {
    f32 unit;
    u32 x;
    u32 width;
    u32 y;
    u32 height;
    s32 i;
    BgCasDice *dice;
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
    dice = &work->dice;
    unit = 1.0f;
    dice->count = 0;
    dice->view_size_divisor = unit;
    for (i = 0; i < view_count; i++) {
        camera_setup_view(i);
        GXGetScissor(&dice->scissor_left[i], &dice->scissor_top[i], &dice->scissor_width[i], &dice->scissor_height[i]);
        scaled_width = dice->scissor_width[i] / dice->view_size_divisor;
        dice->divided_width[i] = scaled_width;
        scaled_height = dice->scissor_height[i] / dice->view_size_divisor;
        dice->divided_height[i] = scaled_height;
        width = dice->scissor_width[i];
        height = dice->scissor_height[i];
        x = dice->scissor_left[i];
        y = dice->scissor_top[i];
        center_x = x + (width >> 1);
        center_y = y + (height >> 1);
        x_ratio = (f32)(s16)x / center_x;
        y_f = (s16)y;
        left = x_ratio - unit;
        top = (y_f / center_y) - unit;
        get_perspective(&fovy, &aspect, &near_z, &far_z);
        ndc_height = (((f32)(s16)(y + height) / center_y) - unit) - top;
        ndc_width = (((f32)(s16)(x + width) / center_x) - unit) - left;
        C_MTXLightPerspective(dice->texture_mtx[i], fovy, aspect, (unit / ndc_width), (-1.0f / ndc_height), ((-left) / ndc_width),
            ((-top) / ndc_height));
        camera_reset_viewport(i);
    }
}

/* Draws the dice of the casino background with the captured screen as a texture. Capturing is switched off while
 * none is near a view. */
void bg_cas_draw_dice(void *context) {
    s32 view;
    Vec3 vertices[4];
    Mtx matrix;
    Vec3 pos;
    Vec3 transformed;
    Vec3 center;
    BgCasWork *work;
    u8 none_near;
    s32 count;
    BgCasDice *list;
    s32 j;
    CourseObject *record;
    CourseObject *draw_record;
    s32 dice_index;
    CubeFace *faces;
    Vec3 *points;
    /* Unsigned address induction, with the retail signed loop comparison. */
    u32 i;
    s32 k;

    work = current_background.work;
    list = &work->dice;
    camera_get_current_view();
    if (list->count == 0)
        return;
    if (game_get_submode() == SMD_GAME_OVER)
        return;
    none_near = 1;
    count = camera_get_view_count();
    for (view = 0; view < count; view++) {
        camera_setup_view(view);
        mathutil_mtxA_from_mtxB();
        camera_get_view_pos((u8)view, &pos);
        for (dice_index = 0; dice_index < list->count; dice_index++) {
            record = list->objects[dice_index];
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
    screen_effect_set_capture_disabled(work->dice.effect_slot, none_near);
    count = camera_get_view_count();
    for (i = 0; (s32)i < count; i++) {
        camera_setup_view(i);
        for (j = 0; j < list->count; j++) {
            draw_record = list->objects[j];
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
                mathutil_mtxA_scale_uniform(13.0f);
                mathutil_mtxA_scale(&draw_record->scale);
                gxutil_load_pos_nrm_mtxA();
                gxutil_draw_noop();
                gx_cache_load_tex_obj(screen_effect_get_tex_obj(list->effect_slot, 0), GX_TEXMAP0);
                gx_cache_set_cull_mode(GX_CULL_BACK);
                gx_cache_set_tex_coord_gen2(GX_TEXCOORD0, GX_TG_MTX3x4, GX_TG_POS, GX_TEXMTX0, 0, GX_PTIDENTITY);
                gx_cache_set_tev_order(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
                gx_cache_set_tev_op(GX_TEVSTAGE0, GX_REPLACE);
                gx_cache_set_tev_direct(GX_TEVSTAGE0);
                gx_cache_set_num_tev_stages(1);
                gx_cache_set_num_tex_gens(1);
                gx_cache_set_num_ind_stages(0);
                gx_cache_set_num_chans(0);
                gxutil_set_vtx_desc_direct(GX_VA_BIT(GX_VA_POS));
                gx_cache_set_z_mode(1, GX_LEQUAL, 0);
                gx_cache_set_blend_mode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ZERO, GX_LO_CLEAR);
                mathutil_mtxA_push();
                faces = bg_cas_dice_faces;
                points = bg_cas_dice_corners;
                for (k = 0; k < 6; k++) {
                    mathutil_mtxA_peek();
                    vertices[0] = points[faces[k].corner[0]];
                    vertices[1] = points[faces[k].corner[1]];
                    vertices[2] = points[faces[k].corner[2]];
                    vertices[3] = points[faces[k].corner[3]];
                    center.x = (vertices[0].x + vertices[2].x) / 2.0f;
                    center.y = (vertices[0].y + vertices[2].y) / 2.0f;
                    center.z = (vertices[0].z + vertices[2].z) / 2.0f;
                    mathutil_mtxA_project_to_ndc(&center, &transformed, get_perspective_tan());
                    mathutil_mtxA_push();
                    mathutil_mtxA_from_translate_xyz(50.0 * -transformed.x,
                        10.0 * -transformed.y,
                        0.0f);
                    mathutil_mtxA_to_mtx(matrix);
                    mathutil_mtxA_pop();
                    mathutil_mtxA_mult_left(matrix);
                    mathutil_mtxA_mult_left(list->texture_mtx[i]);
                    GXLoadTexMtxImm(av_system_mathutil_data->mtxA, GX_TEXMTX0, GX_MTX3x4);
                    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
                    GXPosition3f32(vertices[0].x, vertices[0].y, vertices[0].z);
                    GXPosition3f32(vertices[1].x, vertices[1].y, vertices[1].z);
                    GXPosition3f32(vertices[2].x, vertices[2].y, vertices[2].z);
                    GXPosition3f32(vertices[3].x, vertices[3].y, vertices[3].z);
                }
                mathutil_mtx_stack_drop();
                if (work->dice_model) {
                    gx_cache_set_z_mode(1, GX_LEQUAL, 1);
                    mathutil_mtxA_from_mtxB();
                    mathutil_mtxA_translate(&draw_record->pos);
                    mathutil_mtxA_rotate_z(draw_record->rot_z);
                    mathutil_mtxA_rotate_y(draw_record->rot_y);
                    mathutil_mtxA_rotate_x(draw_record->rot_x);
                    mathutil_mtxA_scale(&draw_record->scale);
                    gxutil_load_pos_nrm_mtxA();
                    objput_set_alpha(0.5f);
                    objput_draw_model_immediate(work->dice_model);
                    objput_set_alpha(1.0f);
                }
            }
        }
        camera_reset_viewport(i);
    }
}

BgCasCoinSpawner *bg_cas_get_coin_spawner(void) {
    return &bg_cas_coin_spawner;
}

void bg_cas_init_coin_spawner(BgCasCoinSpawner *data) {
    Vec3 first = {0.0f, 20.0f, 0.0f};
    Vec3 second = {20.0f, 0.0f, 0.0f};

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

/* retail evaluates the float argument before the object at both call sites */

/* Fade pass: age every object and fade it out over its last 30 frames. */
static inline void bg_cas_fade_coins(void) {
    s16 coin_idx;
    PhysObj *coin;
    s16 n;
    f32 limit;
    f32 rem;
    f32 t;

    n = phys_get_obj_count(PHYS_TYPE_COIN);
    for (coin_idx = 0; coin_idx < n; coin_idx++) {
        coin = phys_get_obj(PHYS_TYPE_COIN, coin_idx);
        if (!phys_has_obj_flags(coin, PHYS_NODISP | PHYS_NOCALC)) {
            coin->age++;
        }
        limit = (coin->id % 4 == 0) ? 240.0f : 120.0f;
        if (coin->age > limit) {
            coin->age = 0;
            phys_set_obj_flags(coin, PHYS_NODISP | PHYS_NOCALC);
        } else {
            rem = limit - coin->age;
            if (rem < 30.0f) {
                t = rem / 30.0f;
                phys_set_obj_alpha(clamp_unit(t), coin);
            }
        }
    }
}

/* Spawn scan over the n objects, starting at the running spawn count. */
static void bg_cas_set_coin_pos(PhysObj *coin, Vec3 *out, Vec3 *local_pos) {
    /* Unused preset table: retail keeps its initializer in the literal pool. */
    BgCasCoinSpawner presets[3] = {{1}, {1, 300, 5, 5, 200}, {1, 600, 3, 20, 500}};
    f32 dx;
    f32 dy;
    f32 dz;

    /* position: box center offset by a random point of the box */
    psvec_scale(&bg_cas_coin_spawner.box_size, -0.5f, local_pos);
    dx = bg_cas_coin_spawner.box_size.x * RAND01();
    dy = bg_cas_coin_spawner.box_size.y * RAND01();
    dz = bg_cas_coin_spawner.box_size.z * RAND01();
    local_pos->x += dx;
    local_pos->y += dy;
    local_pos->z += dz;
    psvec_add(&bg_cas_coin_spawner.box_center, local_pos, out);
    phys_set_obj_pos(coin, out);
}

static void bg_cas_set_coin_vel(PhysObj *coin, Vec3 *vel, Vec3 *ang_vel) {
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
    PhysObj *coin;

    count = 0;
    for (coin_index = count; coin_index < n; coin_index++) {
        coin = phys_get_obj(PHYS_TYPE_COIN, coin_index);
        if (phys_has_obj_flags(coin, PHYS_NODISP | PHYS_NOCALC) && count < bg_cas_coin_spawner.spawn_max &&
            phys_count_remaining_objs(PHYS_TYPE_COIN) < bg_cas_coin_spawner.coin_max) {
            Vec3 out;
            Vec3 coin_pos_offset;
            Vec3 vel;
            Vec3 ang_vel;

            phys_clear_obj_flags(coin, PHYS_NODISP | PHYS_NOCALC);
            phys_clear_obj_flags(coin, PHYS_LAND);
            phys_set_obj_alpha(1.0f, coin);
            coin->age = 0;
            bg_cas_set_coin_pos(coin, &out, &coin_pos_offset);
            bg_cas_set_coin_vel(coin, &vel, &ang_vel);
            count++;
        }
    }
}

void bg_cas_update_coins(void) {
    PhysObj *coin;
    s16 coin_index;
    s16 n;
    f32 v;
    f32 base;

    n = phys_get_obj_count(PHYS_TYPE_COIN);
    {
        Vec3 up = {0.0f, 1.0f, 0.0f};

        base = 0.0f;
        for (coin_index = 0; coin_index < n; coin_index++) {
            coin = phys_get_obj(PHYS_TYPE_COIN, coin_index);
            if (phys_has_obj_flags(coin, PHYS_NOCOLI_STG)) {
                v = 0.99f * coin->radius * coin->scale.x;
                if (coin->pos.y < base + v) {
                    coin->pos.y = base + v;
                    phys_bounce_obj(coin, &up, 0.05f * coin->restitution);
                    phys_set_obj_flags(coin, PHYS_HIT_STG);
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

        n = phys_get_obj_count(PHYS_TYPE_COIN);
        if (game_frame_count % bg_cas_coin_spawner.interval == 0) {
            bg_cas_spawn_coins(n);
        }
    }
}

/* the objects by name: indices into background_cas_model_rules (background.c) */
enum {
    CAS_MODEL_DICE
};

s32 bg_cas_register_model(s32 rule, AvModelEntry *model_entry) {
    BgCasWork *work = current_background.work;

    switch (rule) {
    case CAS_MODEL_DICE:
        work->dice_model = model_entry->model;
        break;
    default:
        break;
    }

    return 1;
    return 1;
}

/* the objects by name: indices into background_cas_entry_rules (background.c) */
enum {
    CAS_ENTRY_COIN,
    CAS_ENTRY_DICE
};

s32 bg_cas_register_entry(s32 rule, CourseObject *value) {
    BgCasWork *work = current_background.work;

    switch (rule) {
    case CAS_ENTRY_COIN: {
        CourseObject *cursor = stcoli_data->objects;
        work->coin_object = 0;
        while (cursor != value) {
            cursor++;
            work->coin_object++;
        }
        value->flags |= OBJECT_HIDDEN;
        break;
    }

    case CAS_ENTRY_DICE: {
        BgCasDice *dice = &work->dice;
        dice->objects[dice->count] = value;
        dice->count++;
        value->flags |= OBJECT_HIDDEN;
        if (dice->count >= 0x10) {
            OSPanic("bg_cas.c", 0x2f2, "DICE OVER!");
        }
        break;
    }
    }

    return 1;
}
