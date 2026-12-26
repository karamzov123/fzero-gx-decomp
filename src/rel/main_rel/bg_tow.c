/* Scenery functions of the group bg_tow. */
#include "game/inline_math.h"
#include "game/mtx34.h"
#include "rel/main_rel/car_api.h"
#include "game/main_rel/live_camera_types.h"
#include "dol/mathutil_angle.h"
#include "dol/av.h"
#include "rel/main_rel/camera_api.h"
#include "types.h"
#include "rel/main_rel/camera_view.h"
#include "dol/gxutil.h"
#include "dol/mathutil.h"
#include "dol/mem_util.h"
#include "dolphin/os/OSError.h"
#include "mathutil.h"
#include "rel/main_rel/globals.h"
#include "game/main_rel/course_work.h"
#include "psvec.h"
#include "game/rand.h"

#include "mathutil_data.h"
#include "rel/main_rel/background_api.h"
#include "rel/main_rel/objput_api.h"
#include "mathutil_lc.h"

void bg_tow_init_windows(BgTowWork *work);
void bg_tow_update_windows(BgTowWork *work);
void bg_tow_draw_windows(BgTowWork *work);
void bg_tow_init_search(BgTowWork *work);
void bg_tow_update_search(BgTowWork *work);
void bg_tow_draw_search(BgTowWork *work);
void bg_tow_draw_search_parts(BgTowWork *work, const Vec3 *offset, void *rotation, s32 all);

void bg_tow_load(void) {
}

// Init handler: sets up the windows and the search lights.
void bg_tow_init(void) {
    BgTowWork *work = current_background.work;

    bg_tow_init_windows(work);
    bg_tow_init_search(work);
    background_init_common();
}

// Start handler: resets the camera viewport of each view.
void bg_tow_start(void) {
    int count = camera_get_view_count();
    int i;

    for (i = 0; i < count; i++) {
        camera_setup_view(i);
        camera_reset_viewport(i);
    }
}

void bg_tow_update(void) {
    BgTowWork *work;
    int count;
    int i;

    work = current_background.work;
    background_get_view_count_mask();
    background_update_common();
    count = camera_get_view_count();
    for (i = 0; i < count; i++) {
        camera_setup_view(i);
        bg_tow_update_search(work);
        camera_reset_viewport(i);
    }
    bg_tow_update_windows(work);
}

void bg_tow_exit(void) {
}

// Draw handler.
void bg_tow_draw(void) {
    BgTowWork *work = current_background.work;

    bg_tow_draw_windows(work);
    bg_tow_draw_search(work);
    background_draw_common();
}

void bg_tow_noop(void) {
}

// Empties the window list.
void bg_tow_init_windows(BgTowWork *work) {
    int i;

    work->windowCount = 0;
    for (i = 0; i < work->windowCount; i++) {
        work->windows[i] = NULL;
    }
}

void bg_tow_update_windows(BgTowWork *work) {
    s32 i;

    for (i = 0; i < work->windowCount; i++) {
        work->window_tex_s[i] -= 0.15f;
        if (work->window_tex_s[i] <= -0.95f) {
            work->tex_row[i]++;
            work->window_tex_s[i] = 0.031f;
        }

        work->window_tex_t[i] = 0.005f + -0.032f * work->tex_row[i];

        if (work->window_tex_t[i] <= -0.923f) {
            work->window_tex_s[i] = -0.95f;
            work->window_tex_t[i] = -0.923f;
            work->tex_row[i] = (work->window_tex_t[i] - 0.005f) / -0.032f;
        }

        if (work->window_tex_t[i] == -0.923f) {
            work->window_tex2_t[i] -= -0.032f;
            if (work->window_tex2_t[i] > 1.0f) {
                work->window_tex2_t[i] = 0.0f;
                work->window_tex_s[i] = 0.031f;
                work->window_tex_t[i] = 0.005f;
                work->tex_row[i] = (work->window_tex_t[i] - 0.005f) / -0.032f;
            }
        }
    }
}

void bg_tow_draw_windows(BgTowWork *work) {
    s32 i;
    CourseObject *object;
    Mtx window_tex_mtx;
    Mtx window_tex2_mtx;

    for (i = 0; i < work->windowCount; i++) {
        object = work->windows[i];
        if (object->draw_area_mask == 0xFFFFFFFF || (object->draw_area_mask & current_background.draw_area_mask) != 0) {
            mathutil_mtxA_from_mtxB_mult_right(work->windowMtx[i]);
            mathutil_mtxA_scale(&object->scale);
            mathutil_mtxA_translate(&work->model->center);
            gxutil_load_pos_nrm_mtxA();
            mathutil_mtx_from_identity(window_tex_mtx);
            window_tex_mtx[0][3] = work->window_tex_s[i];
            window_tex_mtx[1][3] = work->window_tex_t[i];
            objput_set_tex_mtx(0, window_tex_mtx);
            mathutil_mtx_from_identity(window_tex2_mtx);
            window_tex2_mtx[1][3] = work->window_tex2_t[i];
            objput_set_tex_mtx(1, window_tex2_mtx);
            objput_draw_model(work->model);
        }
    }
}

// Clears the search state.
void bg_tow_init_search(BgTowWork *work) {
    mem_util_set(&work->search, 0, sizeof(BgTowSearch));
}

void bg_tow_update_search(BgTowWork *work) {
    BgTowSearch *search = &work->search;
    int count;
    int i;
    s32 car;
    Vec3 car_pos;
    Vec3 move;
    f32 follow_rate;
    f32 up_dist;
    f32 ahead_dist;
    f32 max_step;
    f32 len;
    f32 move_scale;
    f32 dx;
    f32 dy;
    f32 dz;

    if (search->main == NULL) {
        return;
    }
    count = camera_get_view_count();
    ahead_dist = 200.0f;
    up_dist = 50.0f;
    follow_rate = 0.1f;
    max_step = 5.0f;
    for (i = 0; i < count; i++) {
        camera_setup_view(i);
        car = camera_get_current_view_car();
        if (car == -1) {
            car_pos = (Vec3){0.0f, 0.0f, 0.0f};
            search->dir[i] = (Vec3){0.0f, 0.0f, 1.0f};
            search->up[i] = (Vec3){0.0f, 1.0f, 0.0f};
            search->road_forward[i] = (Vec3){0.0f, 0.0f, 1.0f};
            search->target[i] = (Vec3){0.0f, 0.0f, 0.0f};
            mathutil_mtx_from_identity(search->car_mtx[i]);
            mathutil_mtx_from_identity(search->look_mtx[i]);
        } else {
            mathutil_mtxA_push();
            car_get_pos(car, &car_pos);
            car_get_body_mtx(car, av_system_mathutil_data->mtxA);
            mathutilData->mtxA[0][3] = 0.0f;
            mathutilData->mtxA[1][3] = 0.0f;
            mathutilData->mtxA[2][3] = 0.0f;
            search->dir[i].x = -av_system_mathutil_data->mtxA[0][2];
            search->dir[i].y = -av_system_mathutil_data->mtxA[1][2];
            search->dir[i].z = -av_system_mathutil_data->mtxA[2][2];
            search->up[i].x = av_system_mathutil_data->mtxA[0][1];
            search->up[i].y = av_system_mathutil_data->mtxA[1][1];
            search->up[i].z = av_system_mathutil_data->mtxA[2][1];
            mathutil_mtxA_to_mtx(search->car_mtx[i]);
            car_get_road_forward(car, &search->road_forward[i]);
            mathutil_mtxA_from_view_look_at_up(&car_pos, &search->up[i], &search->pos[i]);
            mathutilData->mtxA[0][3] = 0.0f;
            mathutilData->mtxA[1][3] = 0.0f;
            mathutilData->mtxA[2][3] = 0.0f;
            mathutil_mtxA_invert();
            mathutil_mtxA_to_mtx(search->look_mtx[i]);
            mathutil_mtxA_pop();
        }
        search->target[i].x = car_pos.x + search->road_forward[i].x * ahead_dist + search->up[i].x * up_dist;
        search->target[i].y = car_pos.y + search->road_forward[i].y * ahead_dist + search->up[i].y * up_dist;
        search->target[i].z = car_pos.z + search->road_forward[i].z * ahead_dist + search->up[i].z * up_dist;
        dx = (search->target[i].x - search->pos[i].x) * follow_rate;
        move.x = dx;
        dy = (search->target[i].y - search->pos[i].y) * follow_rate;
        move.y = dy;
        dz = (search->target[i].z - search->pos[i].z) * follow_rate;
        move.z = dz;
        len = mathutil_sqrt(mathutil_sum_of_sq_3(dx, dy, dz));
        if (len > max_step) {
            move_scale = max_step / len;
            move.x *= move_scale;
            move.y *= move_scale;
            move.z *= move_scale;
        }
        psvec_add(&search->pos[i].x, &move.x, &search->pos[i].x);
    }
}

void bg_tow_draw_search(BgTowWork *work) {
    s32 i;
    BgTowSearch *search;

    search = &work->search;
    {
        s32 view;
        view = camera_get_current_view();
        bg_tow_draw_search_parts(work, &search->pos[view], search->look_mtx[view], 0);
    }

    for (i = 0; i < search->camPointCount; i++) {
        Vec3 zero = {0.0f, 0.0f, 0.0f};

        bg_tow_draw_search_parts(work, &zero, search->camPointMtx[i], 1);
    }
}

void bg_tow_draw_search_parts(BgTowWork *work, const Vec3 *offset, void *rotation, s32 all) {
    Vec3 *pos;
    CourseObject *part;
    s32 i;
    BgTowSearch *list;
    Mtx mtx;
    CourseObject parts[17];

    list = &work->search;
    if (list->main == NULL) {
        return;
    }

    parts[0] = *list->main;
    parts[0].flags &= ~OBJECT_HIDDEN;
    psvec_add(&parts[0].pos.x, offset, &parts[0].pos.x);
    mathutil_mtxA_from_translate(&parts[0].pos);
    mathutil_mtxA_mult_right(rotation);
    mathutil_mtxA_scale(&parts[0].scale);
    mathutil_mtxA_to_mtx(mtx);
    background_draw_object_range(&parts[0], 0, 0, mtx);

    for (i = 0; i < list->partCount; i++) {
        if (all == 0 && list->isFlash[i] != 0) {
            continue;
        }
        part = &parts[i + 1];
        pos = &part->pos;
        parts[i + 1] = *list->parts[i];
        parts[i + 1].flags &= ~OBJECT_HIDDEN;
        psvec_add(pos, offset, pos);
        mathutil_mtxA_from_translate(&parts[0].pos);
        mathutil_mtxA_mult_right(rotation);
        mathutil_mtxA_translate_neg(&parts[0].pos);
        mathutil_mtxA_translate(pos);
        mathutil_mtxA_rotate_z(parts[i + 1].rot_z);
        mathutil_mtxA_rotate_y(parts[i + 1].rot_y);
        mathutil_mtxA_rotate_x(parts[i + 1].rot_x);
        mathutil_mtxA_scale(&part->scale);
        mathutil_mtxA_to_mtx(mtx);
        background_draw_object_range(part, 0, 0, mtx);
    }
}

/* the objects by name: indices into background_tow_model_rules (background.c) */
enum {
    TOW_MODEL_WINDOW01
};

s32 bg_tow_register_model(s32 kind, AvModelEntry *model_entry) {
    BgTowWork *work = current_background.work;

    switch (kind) {
    case TOW_MODEL_WINDOW01:
        work->model = model_entry->model;
        break;
    default:
        break;
    }

    return 1;
}

/* the objects by name: indices into background_tow_entry_rules (background.c) */
enum {
    TOW_ENTRY_WINDOW01,
    TOW_ENTRY_SEARCH01,
    TOW_ENTRY_SEARCH_ARM01,
    TOW_ENTRY_SEARCH_ARM02,
    TOW_ENTRY_SCAMPOINT01,
    TOW_ENTRY_FLASH01
};

s32 bg_tow_register_entry(s32 kind, CourseObject *object) {
    BgTowWork *work = current_background.work;
    BgTowSearch *search;

    switch (kind) {
    case TOW_ENTRY_WINDOW01:
        object->flags |= OBJECT_HIDDEN;
        work->windows[work->windowCount] = object;
        work->window_tex_s[work->windowCount] = -0.95f + 0.981f * rand_unit();
        work->window_tex_t[work->windowCount] = 0.005f + -0.928f * rand_unit();
        work->tex_row[work->windowCount] = (work->window_tex_t[work->windowCount] - 0.005f) / -0.032f;
        work->window_tex2_t[work->windowCount] = 0.0f;
        mathutil_mtxA_from_translate(&object->pos);
        mathutil_mtxA_rotate_z(object->rot_z);
        mathutil_mtxA_rotate_y(object->rot_y);
        mathutil_mtxA_rotate_x(object->rot_x);
        mathutil_mtxA_to_mtx(work->windowMtx[work->windowCount]);
        work->windowCount++;
        if (work->windowCount >= 64) {
            OSPanic("bg_tow.c", 482, "WINDOW NUM OVER!");
        }
        break;
    case TOW_ENTRY_SEARCH01:
        object->flags |= OBJECT_HIDDEN;
        work->search.main = object;
        break;
    case TOW_ENTRY_SEARCH_ARM01:
    case TOW_ENTRY_SEARCH_ARM02:
    case TOW_ENTRY_FLASH01:
        search = &work->search;
        object->flags |= OBJECT_HIDDEN;
        search->parts[search->partCount] = object;
        if (kind == TOW_ENTRY_FLASH01) {
            search->isFlash[search->partCount] = 1;
        } else {
            search->isFlash[search->partCount] = 0;
        }
        search->partCount++;
        if (search->partCount >= 16) {
            OSPanic("bg_tow.c", 510, "BG_TOW_SEARCH OTHER NUM OVER\n");
        }
        break;
    case TOW_ENTRY_SCAMPOINT01:
        search = &work->search;
        mathutil_mtxA_from_translate(&object->pos);
        mathutil_mtxA_rotate_z(object->rot_z);
        mathutil_mtxA_rotate_y(object->rot_y);
        mathutil_mtxA_rotate_x(object->rot_x);
        mathutil_mtxA_to_mtx(search->camPointMtx[search->camPointCount]);
        search->camPointCount++;
        if (search->camPointCount >= 16) {
            OSPanic("bg_tow.c", 527, "BG_TOW_SCAMPOINT01 NUM OVER!");
        }
        break;
    default:
        break;
    }
    return 1;
}
