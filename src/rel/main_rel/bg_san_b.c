#include "game/course_data.h"
#include "rel/main_rel/bg_cas_b_api.h"
#include "dol/mathutil_angle.h"
#include "dol/av.h"
#include "dol/av_model.h"
#include "game/main_rel/course_work.h"
#include "types.h"
#include "game/spot_light.h"
#include "rel/main_rel/camera_view.h"
#include "dol/mathutil.h"
#include "game/vec3.h"
#include "rel/main_rel/globals.h"
#include "game/main_rel/course_work.h"
#include "rel/main_rel/bg_san.h"

struct MaterialCallbackArg;

#include "rel/main_rel/bg_san.h"
#include "rel/main_rel/background_api.h"

extern void bg_big_load_dummy(BgBigWork *work);

// Big Blue's load handler.
void bg_big_load(void) {
    bg_big_load_dummy(current_background.work);
}



void bg_big_init(void) {
    BgBigWork *obj;
    u32 saved_view_words[4];
    s32 n;
    s32 i;

    obj = current_background.work;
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
    current_background.material_callbacks[0] = bg_big_setup_water_tev;
    sun_flare_init(&obj->flare, 0.6f, 10);
}

#include "rel/main_rel/bg_san.h"

extern void bg_big_start_dummy(BgBigWork *background);

// Big Blue's start handler.
void bg_big_start(void) {
    BgBigWork *background_state = current_background.work;

    if (camera_get_view_count() == 1) {
        bg_big_start_dummy(background_state);
    }
}

void bg_big_update(void) {
    background_update_common();
    bg_big_update_waters();
}

#include "rel/main_rel/bg_san.h"

extern void bg_big_exit_dummy(BgBigWork *work);

// Big Blue's exit handler: turns the waters off and ends the sun flare.
void bg_big_exit(void) {
    BgBigWork *state = current_background.work;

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
#include "minmax.h"

void bg_big_draw(void) {
    sun_flare_draw(&((BgBigWork *)current_background.work)->flare);
    background_draw_common();
}

void bg_big_noop(void) {
}

// Only asks for the view count.
void bg_big_load_dummy(BgBigWork *work) {
    camera_get_view_count();
}

// Only asks for the view count.
void bg_big_start_dummy(BgBigWork *background) {
    camera_get_view_count();
}

// Only asks for the view count.
void bg_big_exit_dummy(BgBigWork *work) {
    camera_get_view_count();
}

/* the objects by name: indices into background_big_model_rules (background.c) */
enum {
    BIG_MODEL_OCE_LIGHTMAP_A,
    BIG_MODEL_OCE_WAVE_PAT_B,
    BIG_MODEL_OCE_NAMI,
    BIG_MODEL_OCN_POOL,
    BIG_MODEL_BIGBLUE_RENZ_FREA01
};

s32 bg_big_register_model(s32 mode, AvModelEntry *entry) {
    BgBigWork *dest;
    AvModel *obj;
    void *val;

    obj = entry->model;
    dest = current_background.work;
    val = obj->textureObjects;
    switch (mode) {
    case BIG_MODEL_OCE_WAVE_PAT_B:
        dest->water_tex = val;
        break;
    case BIG_MODEL_OCN_POOL:
        dest->unread_radius = obj->radius;
        break;
    case BIG_MODEL_BIGBLUE_RENZ_FREA01:
        dest->flare.model = obj;
        break;
    }
    return 1;
}






/* the objects by name: indices into background_big_entry_rules (background.c) */
enum {
    BIG_ENTRY_LTMP,
    BIG_ENTRY_LTMP2,
    BIG_ENTRY_OCE_CASCADE,
    BIG_ENTRY_OCE_C27_CASCADE,
    BIG_ENTRY_OCN_POOL,
    BIG_ENTRY_CUBE_GATE_A_LOD,
    BIG_ENTRY_CUBE_B_A_LOD,
    BIG_ENTRY_CUBE_D_A_LOD,
    BIG_ENTRY_BIGBLUE_SUN01
};

s32 bg_big_register_entry(s32 mode, CourseObject *object) {
    BgBigWork *manager;

    manager = current_background.work;
    switch (mode) {
    case BIG_ENTRY_LTMP:
        object->flags |= OBJECT_LIGHT(0);
        break;
    case BIG_ENTRY_LTMP2:
        object->flags |= OBJECT_LIGHT(0);
        break;
    case BIG_ENTRY_OCE_CASCADE:
    case BIG_ENTRY_OCE_C27_CASCADE:
        object->flags |= OBJECT_LIGHT(0);
        break;
    case BIG_ENTRY_OCN_POOL:
        object->flags |= OBJECT_LIGHT(1);
        if (manager->count < 0x1e) {
            BgBigPool *entry = &manager->entries[manager->count];
            Vec3 values = {0.0f, 1.0f, 0.0f};
            entry->object = object;
            entry->pos.x = object->pos.x;
            entry->pos.y = object->pos.y;
            entry->pos.z = object->pos.z;
            mathutil_mtxA_from_rotate_z(object->rot_z);
            mathutil_mtxA_rotate_y(object->rot_y);
            mathutil_mtxA_rotate_x(object->rot_x);
            mathutil_mtxA_tf_vec(&values, &entry->up);
            mathutil_mtxA_from_translate(&object->pos);
            mathutil_mtxA_rotate_z(object->rot_z);
            mathutil_mtxA_rotate_y(object->rot_y);
            mathutil_mtxA_rotate_x(object->rot_x);
            mathutil_mtxA_scale(&object->scale);
            mathutil_mtxA_to_mtx(entry->mtx);
            manager->count++;
            entry->max_scale = MAX(object->scale.x, MAX(object->scale.y, object->scale.z));
        }
        break;
    case BIG_ENTRY_BIGBLUE_SUN01:
        manager->flare.object = object;
        break;
    }
    return 1;
}
