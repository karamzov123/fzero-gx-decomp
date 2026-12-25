#ifndef REL_MAIN_REL_GAME_API_H
#define REL_MAIN_REL_GAME_API_H

#include "game/main_rel/car_progress.h"
#include "game/machine_record.h"
#include "game/race_state.h"
#include "rel/main_rel/task_types.h"
#include "types.h"

void game_open_result_menu(void);
void game_preload_car_archives(void);
void game_init(void);
void game_set_machine_record(u8 index, MachineRecord *record);
void game_clear_machine_records(void);
void game_mode_main(void);
void game_mode_draw(void);
void game_exit(void);
void game_course_intro_init(void);
void game_course_intro_main(void);
void game_course_intro_exit(void);
void game_customize_init(void);
void game_customize_main(void);
void game_customize_exit(void);
void game_course_view_init(void);
void game_course_view_main(void);
void game_course_view_exit(void);
void game_race_start_init(void);
void game_race_start_main(void);
void game_race_start_exit(void);
void game_race_init(void);
void game_race_main(void);
void game_race_exit(void);
void game_race_result_init(void);
void game_race_result_main(void);
void game_race_result_exit(void);
void game_fail_result_init(void);
void game_fail_result_main(void);
void game_fail_result_exit(void);
void game_over_init(void);
void game_over_main(void);
void game_over_exit(void);
void game_pilotpoint_init(void);
void game_pilotpoint_main(void);
void game_pilotpoint_exit(void);
void game_ticket_init(void);
void game_ticket_main(void);
void game_ticket_exit(void);
void game_set_rival_cars(u8 count, u8 *cars, u8 *colors, u32 *load_flags);
void game_set_player_cars(u8 count, u8 *cars, u8 *colors, u32 *load_flags);
void game_set_demo_player_car_count(u8 value);
void game_set_race_mode(u8 value);
s32 game_is_paused(void);
int game_run_frame(void);
s16 game_get_submode(void);
u8 game_get_lap_count(void);
u32 game_get_race_mode(void);
s32 game_is_paused2(void);
s32 game_is_pause_flag_set(void);
s32 game_get_machine_stock(void);
u8 game_get_course_id(void);
u8 game_get_racer_car(u8 index);
u8 game_get_racer_color(u8 index);
u8 game_get_racer_balance(u8 index);
void game_calc_standings(void);
s32 game_get_player_at_rank(u8 index);
void game_set_time_limits(s32 start_seconds, s32 lap_seconds, s32 gate1_seconds, s32 gate2_seconds, s32 gate3_seconds, u8 decrease_seconds);
u32 game_get_submode_timer(void);
u32 game_get_surviving_racer_count(void);
void game_set_target_time(u32 value);
void game_set_booster_point_params(u8 value, u32 input);
void game_set_pilot_point_rate_level(u8 value);
void game_set_max_speed_point_min(u16 value);
u32 game_get_player_count(void);
s32 game_is_sound_enabled(void);
void game_request_immediate_exit(void);
u32 game_get_race_heap(void);
void game_set_pause_flag(u32 paused);
s32 game_get_countdown_timer(void);
s32 game_is_replay_enabled(void);
int game_is_initialized(void);
s32 game_is_rolling_start(void);
u32 game_are_effects_disabled(void);
void game_set_car_effects_enabled(s32 enabled);
u32 game_are_car_effects_disabled(void);
void game_set_start_flags(s32 value);
void game_clear_start_flags(u32 mask);
void game_reset_standings(void);
void game_start_prize_message_in_game(void);
/* the first byte of game_get_mission_display_state_ptr(): the mission text over a paused story race */
#define MISSION_TEXT_NONE 0
#define MISSION_TEXT_OPEN 1
#define MISSION_TEXT_SHOWN 2
#define MISSION_TEXT_CLOSES 3
u8 *game_get_mission_display_state_ptr(void);
s32 game_get_rival_car_index(void);
s32 game_is_menu_open(void);
u8 game_get_capture_count(void);
u32 game_get_submode_frames(void);
int game_is_restart_pending(void);
MachineRecord *game_get_machine_records_ptr(void);
void game_request_start(void (*setup)(RaceState *), u8 hosted);
void game_set_exit_callback(void (*callback)(RaceState *gs));
void game_start_prize_message(TaskManager *calc_manager, TaskManager *disp_manager);

extern f32 game_goal_record_max_speeds[4];
extern u8 game_goal_record_destroy_counts[4];
CarProgress *game_get_goal_record(u8 index, f32 *max_speed, u8 *destroy_count);
void game_get_race_state(RaceState *out);
void game_request_start(void (*setup)(RaceState *), u8 hosted);

void game_request_start(void (*setup)(RaceState *), u8 hosted);

void game_request_start(void (*setup)(RaceState *), u8 hosted);

void game_request_start(void (*setup)(RaceState *), u8 hosted);

void game_request_start(void (*setup)(RaceState *), u8 hosted);

void game_request_start(void (*setup)(RaceState *), u8 hosted);

#endif
