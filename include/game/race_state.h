#ifndef GAME_RACE_STATE_H
#define GAME_RACE_STATE_H

#include "game/main_rel/car_progress.h"
#include "types.h"
#include "version.h"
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

/* RaceState.flags, named by what game.c does with them. */
#define RACE_FLAG_SKIP_INTRO 0x1        /* no course view and no countdown */
#define RACE_FLAG_PAUSED 0x2            /* paused without the pause menu */
#define RACE_FLAG_SUSPENDED 0x4         /* the mode neither runs nor draws */
#define RACE_FLAG_HIDE_RESULTS 0x8
#define RACE_FLAG_BOOST_FROM_START 0x10 /* otherwise from the second lap on */
#define RACE_FLAG_NO_PROGRESS 0x20      /* laps, goals and retirements do not count */
#define RACE_FLAG_ENDLESS 0x40          /* the last lap does not finish the race */
#define RACE_FLAG_STOP_CARS 0x80        /* cars brake fully until they stand */
#define RACE_FLAG_ROLLING_START 0x100
#define RACE_FLAG_SKIP_COURSE_VIEW 0x200
#define RACE_FLAG_A_PAUSES 0x400 /* the A button pauses as well; nothing sets it */
#define RACE_FLAG_IS_REPLAY 0x800
#define RACE_FLAG_SHOW_RESULTS 0x1000
#define RACE_FLAG_FAILED 0x2000
#define RACE_FLAG_COUNTDOWN 0x4000 /* the countdown has begun */
#define RACE_FLAG_NO_RETIRE 0x8000
#define RACE_FLAG_ENDED_BY_GOAL 0x10000
#define RACE_FLAG_HANDICAP 0x20000 /* cars behind the leader get faster */
#define RACE_FLAG_TIME_LIMIT 0x40000
#define RACE_FLAG_SLOW_DOWN 0x80000 /* cars brake gently */
#define RACE_FLAG_SOUND 0x100000
#define RACE_FLAG_NO_RULES 0x200000 /* cars run, but nobody finishes or loses energy */
#define RACE_FLAG_RESULT_SAVED 0x400000
#define RACE_FLAG_RECORDED 0x800000 /* the race is recorded for a replay, or played from one */
#define RACE_FLAG_NO_EFFECTS 0x1000000
#define RACE_FLAG_NO_CAR_EFFECTS 0x2000000
#define RACE_FLAG_PRACTICE 0x4000000
#if VERSION != VERSION_JPN
#define RACE_FLAG_NO_PAUSE 0x8000000
#endif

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
