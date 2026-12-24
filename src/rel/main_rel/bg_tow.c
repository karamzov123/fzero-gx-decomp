/* Built with -fp_contract off (TU-wide build setting, MWCC's default; SMB1's game code from the same engine builds this way).
 * Retail fuses only the sum of squares of the math library's inline-asm kernels. */
#include "types.h"
#include "rel/main_rel/camera_view.h"
#include "dol/gxutil.h"
#include "dol/mathutil.h"
#include "dol/mem_util.h"
#include "dolphin/os/OSError.h"
#include "mathutil.h"
#include "rel/main_rel/globals.h"
#include "psvec.h"
#include "game/rand.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} BgTowVec;


/* The search lights: the main object, the other parts and one camera setup per view. */
typedef struct {
    s32 partCount;
    s32 camPointCount;
    CourseObject *main;
    CourseObject *parts[16];
    s32 isFlash[16];
    BgTowVec pos[4];
    BgTowVec dir[4];
    BgTowVec up[4];
    f32 car_mtx[4][12];
    BgTowVec target[4];
    BgTowVec road_forward[4];
    f32 look_mtx[4][12];
    f32 camPointMtx[16][12];
} BgTowSearch;

/* The background work of the tower stage (current_background.work). */
typedef struct {
    s32 windowCount;
    CourseObject *windows[64];
    s32 tex_row[64];
    f32 window_tex_s[64];
    f32 window_tex_t[64];
    f32 window_tex2_t[64];
    f32 windowMtx[64][12];
    void *model;
    BgTowSearch search;
} BgTowWork;

extern u32 game_rand_seed;
#include "mathutil_data.h"
extern void mathutil_mtxA_invert(void);
extern void mathutil_mtxA_from_view_look_at_up(BgTowVec *eye, BgTowVec *up_vec, BgTowVec *target);
extern void mathutil_mtxA_rotate_z(s32 angle);
extern void mathutil_mtxA_rotate_y(s32 angle);
extern void mathutil_mtxA_rotate_x(s32 angle);
extern void camera_reset_viewport(int index);
extern void objput_draw_model(void *model);
extern void objput_set_tex_mtx(s32 index, void *mtx);
extern void car_get_pos(s32 car, BgTowVec *out);
extern void car_get_body_mtx(int index, void *mtx);
extern void car_get_road_forward(s32 car, BgTowVec *out);
extern void background_init_common(void);
extern void background_update_common(void);
extern void background_draw_common(void);
extern void background_draw_object_range(void *objects, u32 first, u32 last, void *mtx);
extern void background_get_view_count_mask(void);

void bg_tow_init_windows(BgTowWork *work);
void bg_tow_update_windows(BgTowWork *work);
void bg_tow_draw_windows(BgTowWork *work);
void bg_tow_init_search(BgTowWork *work);
void bg_tow_update_search(BgTowWork *work);
void bg_tow_draw_search(BgTowWork *work);
void bg_tow_draw_search_parts(BgTowWork *work, const BgTowVec *offset, void *rotation, s32 all);

static inline f32 bg_tow_randf(void) {
    return (f32)rand15() / 32767.0f;
}

// bg_tow_load: empty in retail (single blr).
void bg_tow_load(void) {
}

// Init handler: sets up the windows and the search lights.
void bg_tow_init(void) {
    BgTowWork *work = (BgTowWork *)current_background.work;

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

    work = (BgTowWork *)current_background.work;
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

// bg_tow_exit: empty in retail (single blr).
void bg_tow_exit(void) {
}

// Draw handler.
void bg_tow_draw(void) {
    BgTowWork *work = (BgTowWork *)current_background.work;

    bg_tow_draw_windows(work);
    bg_tow_draw_search(work);
    background_draw_common();
}

// bg_tow_noop: empty in retail (single blr).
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
            work->tex_row[i] = ((work->window_tex_t[i] - 0.005f) / -0.032f);
        }

        if (work->window_tex_t[i] == -0.923f) {
            work->window_tex2_t[i] -= -0.032f;
            if (work->window_tex2_t[i] > 1.0f) {
                work->window_tex2_t[i] = 0.0f;
                work->window_tex_s[i] = 0.031f;
                work->window_tex_t[i] = 0.005f;
                work->tex_row[i] = ((work->window_tex_t[i] - 0.005f) / -0.032f);
            }
        }
    }
}

void bg_tow_draw_windows(BgTowWork *work) {
    s32 i;
    CourseObject *obj;
    f32 window_tex_mtx[12];
    f32 window_tex2_mtx[12];

    for (i = 0; i < work->windowCount; i++) {
        obj = work->windows[i];
        if (obj->draw_area_mask == 0xFFFFFFFF || (obj->draw_area_mask & current_background.draw_area_mask) != 0) {
            mathutil_mtxA_from_mtxB_mult_right(work->windowMtx[i]);
            mathutil_mtxA_scale(&obj->scale);
            mathutil_mtxA_translate((u8 *)work->model + 8);
            gxutil_load_pos_nrm_mtxA();
            mathutil_mtx_from_identity(window_tex_mtx);
            window_tex_mtx[3] = work->window_tex_s[i];
            window_tex_mtx[7] = work->window_tex_t[i];
            objput_set_tex_mtx(0, window_tex_mtx);
            mathutil_mtx_from_identity(window_tex2_mtx);
            window_tex2_mtx[7] = work->window_tex2_t[i];
            objput_set_tex_mtx(1, window_tex2_mtx);
            objput_draw_model(work->model);
        }
    }
}

// Clears the search state.
void bg_tow_init_search(BgTowWork *work) {
    mem_util_set(&work->search, 0, sizeof(BgTowSearch));
}

#include "mathutil_lc.h"
void bg_tow_update_search(BgTowWork *work) {
    BgTowSearch *search = &work->search;
    int count;
    int i;
    s32 car;
    BgTowVec v;
    BgTowVec d;
    f32 follow_rate;
    f32 up_dist;
    f32 ahead_dist;
    f32 max_step;
    f32 len;
    f32 s;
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
            v = (BgTowVec){0.0f, 0.0f, 0.0f};
            search->dir[i] = (BgTowVec){0.0f, 0.0f, 1.0f};
            search->up[i] = (BgTowVec){0.0f, 1.0f, 0.0f};
            search->road_forward[i] = (BgTowVec){0.0f, 0.0f, 1.0f};
            search->target[i] = (BgTowVec){0.0f, 0.0f, 0.0f};
            mathutil_mtx_from_identity(search->car_mtx[i]);
            mathutil_mtx_from_identity(search->look_mtx[i]);
        } else {
            mathutil_mtxA_push();
            car_get_pos(car, &v);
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
            mathutil_mtxA_from_view_look_at_up(&v, &search->up[i], &search->pos[i]);
            mathutilData->mtxA[0][3] = 0.0f;
            mathutilData->mtxA[1][3] = 0.0f;
            mathutilData->mtxA[2][3] = 0.0f;
            mathutil_mtxA_invert();
            mathutil_mtxA_to_mtx(search->look_mtx[i]);
            mathutil_mtxA_pop();
        }
        search->target[i].x = v.x + search->road_forward[i].x * ahead_dist + search->up[i].x * up_dist;
        search->target[i].y = v.y + search->road_forward[i].y * ahead_dist + search->up[i].y * up_dist;
        search->target[i].z = v.z + search->road_forward[i].z * ahead_dist + search->up[i].z * up_dist;
        dx = (search->target[i].x - search->pos[i].x) * follow_rate;
        d.x = dx;
        dy = (search->target[i].y - search->pos[i].y) * follow_rate;
        d.y = dy;
        dz = (search->target[i].z - search->pos[i].z) * follow_rate;
        d.z = dz;
        len = mathutil_sqrt(mathutil_sum_of_sq_3(dx, dy, dz));
        if (len > max_step) {
            s = max_step / len;
            d.x = d.x * s;
            d.y = d.y * s;
            d.z = d.z * s;
        }
        psvec_add(&search->pos[i].x, &d.x, &search->pos[i].x);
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
        BgTowVec zero = {0.0f, 0.0f, 0.0f};

        bg_tow_draw_search_parts(work, &zero, search->camPointMtx[i], 1);
    }
}

void bg_tow_draw_search_parts(BgTowWork *work, const BgTowVec *offset, void *rotation, s32 all) {
    f32 *pos;
    CourseObject *part;
    s32 i;
    BgTowSearch *list;
    f32 mtx[12];
    CourseObject parts[17];

    list = &work->search;
    if (list->main == NULL) {
        return;
    }

    parts[0] = *list->main;
    parts[0].flags &= 0x7FFFFFFF;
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
        pos = &part->pos.x;
        parts[i + 1] = *list->parts[i];
        parts[i + 1].flags &= 0x7FFFFFFF;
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

u32 bg_tow_register_model(s32 kind, void **source) {
    BgTowWork *work = (BgTowWork *)current_background.work;

    switch (kind) {
    case 0:
        work->model = *source;
        break;
    default:
        break;
    }

    return 1;
}

s32 bg_tow_register_entry(s32 kind, CourseObject *obj) {
    BgTowWork *work = (BgTowWork *)current_background.work;
    BgTowSearch *search;

    switch (kind) {
    case 0:
        obj->flags |= 0x80000000;
        work->windows[work->windowCount] = obj;
        work->window_tex_s[work->windowCount] = -0.95f + 0.981f * bg_tow_randf();
        work->window_tex_t[work->windowCount] = 0.005f + -0.928f * bg_tow_randf();
        work->tex_row[work->windowCount] = ((work->window_tex_t[work->windowCount] - 0.005f) / -0.032f);
        work->window_tex2_t[work->windowCount] = 0.0f;
        mathutil_mtxA_from_translate(&obj->pos);
        mathutil_mtxA_rotate_z(obj->rot_z);
        mathutil_mtxA_rotate_y(obj->rot_y);
        mathutil_mtxA_rotate_x(obj->rot_x);
        mathutil_mtxA_to_mtx(work->windowMtx[work->windowCount]);
        work->windowCount++;
        if (work->windowCount >= 64) {
            OSPanic("bg_tow.c", 482, "WINDOW NUM OVER!");
        }
        break;
    case 1:
        obj->flags |= 0x80000000;
        work->search.main = obj;
        break;
    case 2:
    case 3:
    case 5:
        search = &work->search;
        obj->flags |= 0x80000000;
        search->parts[search->partCount] = obj;
        if (kind == 5) {
            search->isFlash[search->partCount] = 1;
        } else {
            search->isFlash[search->partCount] = 0;
        }
        search->partCount++;
        if (search->partCount >= 16) {
            OSPanic("bg_tow.c", 510, "BG_TOW_SEARCH OTHER NUM OVER\n");
        }
        break;
    case 4:
        search = &work->search;
        mathutil_mtxA_from_translate(&obj->pos);
        mathutil_mtxA_rotate_z(obj->rot_z);
        mathutil_mtxA_rotate_y(obj->rot_y);
        mathutil_mtxA_rotate_x(obj->rot_x);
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
