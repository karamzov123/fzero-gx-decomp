#ifndef GAME_MAIN_REL_BG_WIN_C_TYPES_H
#define GAME_MAIN_REL_BG_WIN_C_TYPES_H

#include "types.h"

/* Per-player window state, 0x34 bytes. */
typedef struct {
    u8 flags;
    u8 boost_timer;
    u8 final_lap_timer;
    u8 lap_time_timer;
    u32 lap_time;
    u8 laps_done;
    u8 time_gap_timer;
    u8 time_extension_timer;
    u8 retire_shown;
    u32 lap_end_total_time;
    u32 lap_times[8];
    f32 lap_list_rows;
} GameResultView;

#endif
