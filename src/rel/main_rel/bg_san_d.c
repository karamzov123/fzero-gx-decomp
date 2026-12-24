#include "types.h"
#include "game/main_rel/course_work.h"
#include "rel/main_rel/objput_api.h"
#include "rel/main_rel/camera_view.h"
#include "dolphin/gx/GXFunc.h"
#include "dol/gxutil.h"
#include "dol/mathutil.h"
#include "ppc_intrinsics.h"
#include "game/vec3.h"
#include "mathutil_mtxA_translate_col.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/bg_san.h"

extern void bg_for_queue_green_light(void *context);
extern void bg_for_draw_spot_lights(BgForWork *, u32);
extern void background_update_common(void);
extern void background_draw_common(void);
extern void background_init_common(void);
extern u32 background_get_view_count_mask(void);
extern void screen_effect_free_heap(void);
extern void *ord_tbl_get_entry(s32);
extern void *ord_tbl_alloc_node(s32);
extern void bg_for_draw_green_light();
extern void ord_tbl_insert_node(void *, void *);

// bg_for_load: empty in retail (single blr).
void bg_for_load(void) {
}

#include "rel/main_rel/bg_san.h"

extern void bg_for_init_spot_lights();

void bg_for_init(void) {
    BgForWork *obj = (BgForWork *)current_background.work;

    obj->spots.count = 0;
    background_init_common();
    sun_flare_init(&obj->flare, 0.5f, 0x14);
    bg_for_init_spot_lights(obj);
}

// bg_for_start: empty in retail (single blr).
void bg_for_start(void) {
}

void background_update_common(void);

void bg_for_spawn_smoke(void);
void bg_for_update_spot_lights();
void bg_for_update_green_light_fade();
void camera_reset_viewport(s32);

// Update handler: smoke, spot lights and the green light fade.
void bg_for_update(void) {
    BgForWork *work;
    s32 entry_index;
    intptr_t view_info;

    work = (BgForWork *)current_background.work;
    background_update_common();
    view_info = background_get_view_count_mask();
    bg_for_spawn_smoke();
    bg_for_update_spot_lights(work, view_info);

    view_info = camera_get_view_count();
    for (entry_index = 0; entry_index < view_info; entry_index++) {
        camera_setup_view(entry_index);
        bg_for_update_green_light_fade(work);
        camera_reset_viewport(entry_index);
    }
}

#include "rel/main_rel/bg_san.h"

extern void bg_for_exit_spot_lights();

void bg_for_exit(void) {
    BgForWork *obj;

    obj = (BgForWork *)current_background.work;
    screen_effect_free_heap();
    bg_for_exit_spot_lights(obj);
    sun_flare_exit(&obj->flare);
}

// Draw handler: sun flare, green light and spot lights.
void bg_for_draw(void) {
    BgForWork *background;
    u32 view_count_mask;

    background = (BgForWork *)current_background.work;
    view_count_mask = background_get_view_count_mask();
    sun_flare_draw(&background->flare);
    bg_for_queue_green_light(background);
    bg_for_draw_spot_lights(background, view_count_mask);
    background_draw_common();
}

// bg_for_noop: empty in retail (single blr).
void bg_for_noop(void) {
}



// Sets up the depth peek of every spot light.
void bg_for_init_spot_lights(BgForWork *container) {
    s32 count;
    SpotLight *entry;

    count = container->spots.count;
    entry = container->spots.lights;
    while (count > 0) {
        entry->point_count = 1;
        spot_light_init_peek(entry);
        count--;
        entry++;
    }
}

// Releases every spot light.


void bg_for_exit_spot_lights(BgForWork *container) {
    s32 count;
    SpotLight *entry;

    count = container->spots.count;
    entry = container->spots.lights;
    while (count > 0) {
        spot_light_exit(entry);
        count--;
        entry++;
    }
}

#include "game/game_main.h"
extern f32 mathutil_sin(s32);



void bg_for_update_spot_lights(BgForWork *container, u32 view_count_mask) {
    u32 saved_arg;
    s32 count;
    SpotLight *entry;

    saved_arg = view_count_mask;
    entry = container->spots.lights;
    count = container->spots.count;
    while (count > 0) {
        if (((1) & ((entry->flags >> 28)))) {
            entry->color.x = 0.6499999761581421f;
            entry->color.y = 0.75f;
            entry->color.z = 1.0f;
        } else if ((entry->flags >> 29) & 1) {
            entry->color.x = 1.0f;
            entry->color.y = 0.0f;
            entry->color.z = 0.0f;
        } else {
            entry->color.x = PPC_FABS(mathutil_sin(
                (182.04444885253906f * game_frame_count)));
            entry->color.y = PPC_FABS(mathutil_sin(
                ((((game_frame_count) * (182.04444885253906f)) * (0.5)))));
            entry->color.z = PPC_FABS(mathutil_sin(
                (2.0 * (182.04444885253906f * game_frame_count))));
        }
        spot_light_update_rot(entry, saved_arg);
        count--;
        entry++;
    }
}



// Apply the supplied argument to each active entry in the container.
void bg_for_draw_spot_lights(BgForWork *container, u32 view_count_mask) {
    s32 count;
    SpotLight *entry;

    entry = container->spots.lights;
    count = container->spots.count;
    while (count > 0) {
        spot_light_draw(entry, view_count_mask);
        count--;
        entry++;
    }
}

extern s32 coli_get_trigger_area_flags(u8 *, s32);

void bg_for_update_green_light_fade(void *object) {
    u32 index;
    u32 area_flags;
    u32 offset;
    u8 local;
    s32 value;

    index = camera_get_current_view();
    camera_get_view_pos(index, &local);
    area_flags = coli_get_trigger_area_flags(&local, 1);
    offset = (index << 1) + 0x2264;
    if ((area_flags & 1) != 0) {
        value = *(s16 *)((u8 *)object + offset);
        value += 1;
        *(s16 *)((u8 *)object + offset) = (value < 0) ? 0 : ((value > 30) ? 30 : value);
    } else {
        value = *(s16 *)((u8 *)object + offset);
        value -= 1;
        *(s16 *)((u8 *)object + offset) = (value < 0) ? 0 : ((value > 30) ? 30 : value);
    }
}

typedef struct BgForGreenLightNode {
    u8 next[4];
    void (*drawFunc)(void);
    void *work;
} BgForGreenLightNode;

// Queues the draw of the green light.
void bg_for_queue_green_light(void *context) {
    void *value;
    BgForGreenLightNode *handler;

    value = ord_tbl_get_entry(0);
    handler = ord_tbl_alloc_node(sizeof(BgForGreenLightNode));
    if (handler != 0) {
        handler->drawFunc = bg_for_draw_green_light;
        handler->work = context;
        ord_tbl_insert_node(value, handler);
    }
}


/* .rodata 0x66D0: the literals bg_for_init and bg_for_update_spot_lights pool before this function's own */
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} SanVec;


typedef struct {
    u8 pad_0[0x108];
    f32 rel_xpos;
} CarProgress;


extern void car_get_road_forward(s32, SanVec *);
extern void car_get_ground_normal(s32, SanVec *);
extern CarProgress *car_get_progress(s32);
extern void camera_get_view_interest(u8, SanVec *);
extern f32 mathutil_sin(s32);

extern void C_MTXOrtho(f32 (*)[4], f32, f32, f32, f32, f32, f32);
extern void gx_cache_set_projection(f32 (*)[4], s32);
extern void objput_set_mul_color(f32, f32, f32, f32);
extern void av_material_set_blend_override(s32, s32);
extern void mathutil_mtxA_from_scale_xyz(f32, f32, f32);
extern void gx_cache_set_alpha_update(u8);
extern void objput_set_z_mode(u8 compareEnable, u8 compareFunc, u8 updateEnable);
extern void objput_set_tex_mtx(s32, f32 (*)[4]);
extern void av_material_reset_blend_override(void);
extern void gxutil_set_projectionv(f32 *);

static inline void bg_for_vec_cross(const SanVec *a, const SanVec *b, SanVec *out) {
    f32 ax, ay, az, bx, bz, by;
    f32 x, y, z;

    ay = a->y;
    bz = b->z;
    az = a->z;
    bx = b->x;
    by = b->y;
    ax = a->x;
    x = ay * bz;
    y = az * bx;
    z = ax * by;
    x = x - az * by;
    y = y - ax * bz;
    z = z - ay * bx;
    out->x = x;
    out->y = y;
    out->z = z;
}

/* retail translates mtxA in place (each fmadds result in its column-0 load register), as in skl_solve_ik */
void bg_for_draw_green_light(BgForGreenLightNode *handler) {
    BgForWork *obj = handler->work;
    void *model = obj->green_light_model;
    s32 view;
    s16 car;
    SanVec from;
    SanVec to;
    SanVec dir;
    SanVec fwd;
    SanVec up;
    SanVec side;
    f32 proj[7];
    f32 ortho[4][4];
    f32 mtx[3][4];
    f32 lateral;
    f32 d;
    f32 side_cos;
    f32 size;
    f32 scale;
    f32 base;
    f32 wave;
    f32 x;
    f32 t;
    s8 sign;

    view = camera_get_current_view();
    car = camera_get_current_view_car();
    if (car == -1) {
        return;
    }
    if (obj->green_light_fade[view] <= 0) {
        return;
    }
    car_get_road_forward(car, &fwd);
    car_get_ground_normal(car, &up);
    bg_for_vec_cross(&fwd, &up, &side);
    lateral = car_get_progress(car)->rel_xpos;
    camera_get_view_pos(view, &from);
    camera_get_view_interest(view, &to);
    dir.x = to.x - from.x;
    dir.y = to.y - from.y;
    dir.z = to.z - from.z;
    d = mathutil_vec_cos_between_unchecked(&fwd, &dir);
    if (d > 0.0f) {
        sign = 1;
    } else {
        sign = -1;
    }
    side_cos = mathutil_vec_cos_between_unchecked(&side, &dir);
    wave = 0.85f + (f32)(0.15f * mathutil_sin(65536.0f * (game_frame_count % 60) / 60.0f));
    base = 0.0f;
    size = base + (f64)(wave / 2.0f * PPC_FABS(d));
    scale = size * obj->green_light_fade[view] / 30.0f;
    GXGetProjectionv(proj);
    C_MTXOrtho(ortho, 5.0f, -5.0f, -5.0f, 5.0f, 0.1f, 90000.0f);
    gx_cache_set_projection(ortho, 1);
    mathutil_mtxA_from_translate_xyz(0.0f, 0.0f, -0.1f);
    gxutil_load_pos_nrm_mtxA();
    objput_set_mul_color(scale, scale, scale, 1.0f);
    av_material_set_blend_override(1, 1);
    x = -(sign * (side_cos + lateral / 60.0f));
    mathutil_mtxA_from_scale_xyz(1.0 / (1.0 + (f64)(3.0 * PPC_FABS(x))), 1.0f, 1.0f);
    t = (x > 0.0f) ? 0.0f : -(3.0f * x);
    mathutil_mtxA_translate_x(t);
    gx_cache_set_alpha_update(0);
    objput_set_z_mode(1, 3, 0);
    mathutil_mtxA_to_mtx(mtx);
    objput_set_tex_mtx(0, mtx);
    objput_draw_model_immediate(model);
    gx_cache_set_alpha_update(1);
    objput_set_z_mode(1, 3, 1);
    objput_set_mul_color(1.0f, 1.0f, 1.0f, 1.0f);
    av_material_reset_blend_override();
    gxutil_set_projectionv(proj);
}

#include "rel/main_rel/bg_lig.h"
#include "rel/main_rel/bg_san.h"



void bg_for_spawn_smoke(void) {
    CourseFile **global;
    s32 i;
    CourseSpawn *entry;

    global = &stcoli_data;
    i = 0;
    entry = (*global)->spawns;
    while (i < (*global)->spawn_count) {
        if (entry->flags & 2) {
            bg_lig_spawn_smoke(&entry->pos, 6.0f);
        }
        i++;
        entry++;
    }
}

#include "rel/main_rel/bg_san.h"

s32 bg_for_register_model(s32 value, void **data) {
    BgForWork *obj;

    obj = (BgForWork *)current_background.work;
    switch (value) {
    case 0:
        obj->leaf_model = *data;
        break;
    case 1:
        obj->flare.model = *data;
        break;
    case 2:
        obj->green_light_model = *data;
        break;
    }
    return 1;
}
