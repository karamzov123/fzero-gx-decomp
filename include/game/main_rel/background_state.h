#ifndef GAME_MAIN_REL_BACKGROUND_STATE_H
#define GAME_MAIN_REL_BACKGROUND_STATE_H

#include "dol/av_callback.h"
#include "types.h"
#include "game/mtx34.h"

struct OrdTblNode;

/* The course background that is loaded (background.c). */
typedef struct {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} BackgroundColor;

typedef struct {
    s32 keep_draw_areas;
    s32 use_lod_3p_4p;
    f32 near;
    f32 far;
} BackgroundViewLod;

typedef struct BackgroundState {
    s16 index;
    BackgroundColor add_color;
    u8 steps[4];
    u8 pad_A[0x2];
    u32 frames[4];
    f32 frames_f32[4];
    AvMaterialCallback material_callbacks[3];
    void *view_hook;
    void *work; /* the course's own memory, see game/main_rel/course_work.h */
    u32 rand_seed;
    u32 wobble_phase;
    u32 lap_mask;
    u32 view_count_mask;
    u32 draw_area_mask;
    u32 multi_view;
    u32 underwater;
    u32 car;
    u32 view;
    s32 ord_entries_halved;
    struct OrdTblNode *saved_ord_entries;
    u32 saved_ord_max;
    u8 grid_car_count;
    u8 pad_71[0x3];
    u32 start_board_active;
    Mtx *grid_mtxs;
    struct AvModel *grid_model;
    void *board_model;
    s32 force_4_views;
    u32 view_count;
    BackgroundViewLod view_lod;
    f32 anim_time_offset;
    u16 difficulty_mask;
    u8 pad_A2[0x2];
} BackgroundState;

#endif
