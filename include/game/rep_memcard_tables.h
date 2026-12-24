#ifndef GAME_REP_MEMCARD_TABLES_H
#define GAME_REP_MEMCARD_TABLES_H

#include "types.h"

/* rep_memcard.c's tables, which the machine selection also reads. */
typedef struct RepMemcardWindow {
    u16 start_seconds;
    u16 unread_seconds[5];
    u16 lap_seconds;
    u16 gate1_seconds;
    u16 gate2_seconds;
    u16 gate3_seconds;
    u16 decrease_seconds;
} RepMemcardWindow;

typedef struct RepMemcardWindowSpec {
    RepMemcardWindow windows[5];
} RepMemcardWindowSpec;

typedef struct RepMemcardPair {
    u32 booster_point_min;
    u32 booster_point_step;
} RepMemcardPair;

extern const u8 sel_ax_course_lap_counts[6][6];
extern const RepMemcardWindowSpec sel_ax_course_window_specs[6];
extern const u32 sel_ax_course_target_times[6];
extern const RepMemcardPair sel_ax_course_booster_params[6];
extern const u16 sel_ax_course_speed_minimums[8];

#endif
