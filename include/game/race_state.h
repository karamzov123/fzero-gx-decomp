#ifndef GAME_RACE_STATE_H
#define GAME_RACE_STATE_H

#include "game/main_rel/car_progress.h"
#include "types.h"
#include "layout_check.h"
#include "game/vec3.h"
#include "game/race_result.h"
#include "game/game_progress.h"

/* The running race (game_race_state, main_rel .bss, owned by game.c): the rules the mode chose, the racers' order and
 * records, and the steps the mode installs. game_request_start registers the function that installs them; game_get_race_state copies
 * the whole state out. It holds pointers, so a copy or view must use this type. */

struct CarBody;
typedef struct RaceState RaceState;
typedef s32 (*GameStepFn)(RaceState *race);
typedef s32 (*GameModeFn)(RaceState *race);

struct RaceState {
    u32 flags;
    u8 lap_count;
    u8 mode;
    u8 course_id;
    u8 next_game_mode;
    u8 player_count;
    u8 racer_count;
    u8 surviving_racer_count;
    u8 goal_racer_count;
    u8 goal_player_count;
    u8 active_player_count;
    u8 rank_order[30];
    CarProgress *records[30];
    u16 time_limit_frames;
    u8 cup;
    u8 race_index;
    GameStepFn race_update;
    GameStepFn race_start_init;
    GameStepFn race_start_main;
    GameStepFn race_main;
    GameStepFn race_result_main;
    GameStepFn fail_result_main;
    s32 (*race_exit)(); /* the pause menu calls it without an argument */
    s32 (*race_update_paused)(void);
    GameStepFn race_setup;
    GameModeFn check_race_end;
    void (*control_racer)(struct RaceState *, struct CarBody *);
    GamePlayer players[30];
    u8 standings[32];
    u32 leader_lap_end_times[8];
    u32 second_lap_end_times[8];
    u8 leader_laps_done;
    u8 second_laps_done;
    u8 machine_stock;
    u8 pad_13F7[0x1];
    u16 time_limit_table[5];
    u8 time_extension_decrease;
    u8 time_extension_gate_count;
    u8 time_limit_laps;
    u8 course_map_mark_mask;
    u8 pad_1406[0x2];
    Vec3 course_map_marks[5];
    TimeRecord new_record;
    u32 target_time;
    u8 port_laps[4];
    u8 booster_point_min;
    u8 booster_point_step;
    u16 max_speed_point_min;
    u8 pilot_point_rate_level;
    u8 pilot_point_player;
    u8 pilot_point_use_first_player;
    u8 destroy_bonus_stocks;
    u32 race_frames;
    u16 vs_win_counts[4];
    u32 vs_points[4];
    s64 start_time;
    s64 paused_ticks;
    s64 last_tick_time;
    u32 dummy_frame_count;
    u8 pad_14AC[0xC];
};

CHECK_OFFSET(RaceState, race_update, 0xA8);
CHECK_OFFSET(RaceState, players, 0xD4);
CHECK_SIZE(RaceState, 0x14B8);

#endif
