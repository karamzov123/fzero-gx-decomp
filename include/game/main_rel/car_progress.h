#ifndef GAME_MAIN_REL_CAR_PROGRESS_H
#define GAME_MAIN_REL_CAR_PROGRESS_H

#include "types.h"
#include "game/vec3.h"

/* a lap time: frame count, fraction and the minutes / seconds / milliseconds it reads as */
typedef struct CarTime {
    u32 frames;
    f32 frac;
    u8 min;
    u8 sec;
    u16 ms;
} CarTime;

/* the race progress record a body's unk_49C points to (car_init_bodies allocates 0x1FC bytes) */
typedef struct CarProgress {
    u8 pad_0[0x30];
    f32 scale_x;
    f32 scale_y;
    u8 pad_38[0x4];
    f32 capsule_flat_width;
    f32 capsule_diameter;
    u8 pad_44[0xC];
    Vec3 road_forward;
    Vec3 road_up;
    f32 road_flat_width;
    f32 hcylin;
    u8 pad_70[0xC];
    u32 m_search;
    s32 needs_sect_search;
    f32 road_width;
    s32 branch_record_count;
    s32 branch;
    s32 *sects;
    f32 *sect_ratios;
    s32 sect_branch_count;
    s32 in_sect[4];
    Vec3 followed_pos;
    s32 followed_sects[4];
    f32 followed_ratios[4];
    s32 nearest_sects[4];
    f32 nearest_ratios[4];
    f32 race_distance;
    f32 course_length;
    f32 lap_distance;
    u16 yaw_on_road;
    u8 pad_106[0x2];
    f32 rel_xpos;
    s32 is_reverse;
    s32 reverse_changed;
    s8 reverse_timer;
    u8 rank;
    u8 uncalled_getter_byte;
    u8 best_lap_index;
    s32 lap;
    s32 line_cross_count;
    s32 restart_sects[4];
    f32 restart_ratios[4];
    s32 restart_sect;
    f32 restart_ratio;
    Vec3 restart_pos;
    s32 restart_lap;
    s32 restart_line_cross_count;
    u32 gate_mask;
    CarTime lap_times[9];
    CarTime best_lap_time;
    CarTime total_time;
    CarTime race_time;
    Vec3 prev_pos;
} CarProgress;

#endif
