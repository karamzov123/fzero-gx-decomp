#include "types.h"
#include "game/spot_light.h"
#include "rel/main_rel/camera_view.h"
#include "dol/mathutil.h"
#include "game/vec3.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/bg_san.h"

extern void background_update_common(void);
extern void bg_big_update_waters(void);
extern void background_draw_common(void);
extern void background_init_common(void);
extern void bg_big_init_waters(void **, u8);
extern u32 bg_big_setup_water_tev();
extern void bg_big_activate_water(u8);

#include "rel/main_rel/bg_san.h"

extern void bg_big_load_dummy();

// Big Blue's load handler.
void bg_big_load(void) {
    bg_big_load_dummy(current_background.work);
}



typedef struct {
    void *object;
    f32 pos_x;
    f32 pos_y;
    f32 pos_z;
    u8 pad_10[0xC];
    u32 mtx;
    u8 pad_20[0x2C];
    f32 max_scale;
} BgBigPool;

/* the work memory of the bg_big course */
typedef struct BgBigWork {
    u8 pad_000[0x10];
    s32 count;
    BgBigPool entries[30];
    u8 pad_974[0x2C];
    u32 per_view_words[84];
    f32 unread_radius;
    u8 pad_AF4[0xE0];
    void *water_tex;
    CourseFlare flare;
} BgBigWork;

void bg_big_init(void) {
    BgBigWork *obj;
    u32 saved_view_words[4];
    s32 n;
    s32 i;

    obj = (BgBigWork *)current_background.work;
    n = camera_get_view_count();
    for (i = 0; i < n; i++) {
        saved_view_words[i] = obj->per_view_words[i];
    }
    background_init_common();
    n = camera_get_view_count();
    for (i = 0; i < n; i++) {
        obj->per_view_words[i] = saved_view_words[i];
    }
    if (obj->water_tex != 0) {
        bg_big_init_waters(&obj->water_tex, 1);
        bg_big_activate_water(0);
        bg_big_activate_water(1);
        bg_big_activate_water(2);
        bg_big_activate_water(4);
    }
    current_background.material_callbacks[0] = (void *)bg_big_setup_water_tev;
    sun_flare_init(&obj->flare, 0.6f, 10);
}

#include "rel/main_rel/bg_san.h"

extern void bg_big_start_dummy();

// Big Blue's start handler.
void bg_big_start(void) {
    BackgroundWork *background_state = current_background.work;

    if (camera_get_view_count() == 1) {
        bg_big_start_dummy(background_state);
    }
}

void bg_big_update(void) {
    background_update_common();
    bg_big_update_waters();
}

#include "rel/main_rel/bg_san.h"

extern void bg_big_deactivate_water(u8 value);
extern void bg_big_exit_dummy();

// Big Blue's exit handler: turns the waters off and ends the sun flare.
void bg_big_exit(void) {
    BgBigWork *state = (BgBigWork *)current_background.work;

    if (state->water_tex != 0) {
        bg_big_deactivate_water(0);
        bg_big_deactivate_water(1);
        bg_big_deactivate_water(2);
        bg_big_deactivate_water(4);
    }

    sun_flare_exit(&state->flare);
    bg_big_exit_dummy(state);
}

#include "rel/main_rel/bg_san.h"

void bg_big_draw(void) {
    sun_flare_draw(&((BgBigWork *)current_background.work)->flare);
    background_draw_common();
}

// bg_big_noop: empty in retail (single blr).
void bg_big_noop(void) {
}

// Only asks for the view count.
void bg_big_load_dummy(void) {
    camera_get_view_count();
}

// Only asks for the view count.
void bg_big_start_dummy(void) {
    camera_get_view_count();
}

// Only asks for the view count.
void bg_big_exit_dummy(void) {
    camera_get_view_count();
}

typedef struct {
    u8 pad_0[0x14];
    f32 radius;
    u8 pad_18[0xC];
    void *textureObjects;
} BgBigModel;

s32 bg_big_register_model(s32 mode, BgBigModel **model) {
    BgBigWork *dest;
    BgBigModel *obj;
    void *val;

    obj = *model;
    dest = (BgBigWork *)current_background.work;
    val = obj->textureObjects;
    switch (mode) {
    case 1:
        dest->water_tex = val;
        break;
    case 3:
        dest->unread_radius = obj->radius;
        break;
    case 4:
        dest->flare.model = (struct AvModel *)obj;
        break;
    }
    return 1;
}

typedef struct {
    f32 x, y, z;
} BgBigVec;


extern void mathutil_mtxA_from_rotate_z(s16);
extern void mathutil_mtxA_rotate_y(s32);
extern void mathutil_mtxA_rotate_x(s32);
extern void mathutil_mtxA_rotate_z(s32);



#define MAX(a, b) (((a) > (b)) ? (a) : (b))

u32 bg_big_register_entry(s32 mode, CourseObject *object) {
    BgBigWork *manager;

    manager = (BgBigWork *)current_background.work;
    switch (mode) {
    case 0:
        object->flags |= 0x02000000;
        break;
    case 1:
        object->flags |= 0x02000000;
        break;
    case 2:
    case 3:
        object->flags |= 0x02000000;
        break;
    case 4:
        object->flags |= 0x04000000;
        if (manager->count < 0x1e) {
            BgBigPool *entry = &manager->entries[manager->count];
            BgBigVec values = {0.0f, 1.0f, 0.0f};
            entry->object = object;
            entry->pos_x = object->pos.x;
            entry->pos_y = object->pos.y;
            entry->pos_z = object->pos.z;
            mathutil_mtxA_from_rotate_z(object->rot_z);
            mathutil_mtxA_rotate_y(object->rot_y);
            mathutil_mtxA_rotate_x(object->rot_x);
            mathutil_mtxA_tf_vec(&values, (u8 *)entry + 0x10);
            mathutil_mtxA_from_translate(&object->pos);
            mathutil_mtxA_rotate_z(object->rot_z);
            mathutil_mtxA_rotate_y(object->rot_y);
            mathutil_mtxA_rotate_x(object->rot_x);
            mathutil_mtxA_scale(&object->scale);
            mathutil_mtxA_to_mtx((u8 *)entry + 0x1C);
            manager->count++;
            entry->max_scale = MAX(object->scale.x, MAX(object->scale.y, object->scale.z));
        }
        break;
    case 8:
        manager->flare.object = object;
        break;
    }
    return 1;
}
