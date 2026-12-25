#ifndef REL_MAIN_REL_BG_WIN_C_API_H
#define REL_MAIN_REL_BG_WIN_C_API_H

#include "types.h"
#include "game/main_rel/bg_win_c_types.h"
#include "rel/main_rel/task_types.h"

/* rel/main_rel/bg_win_c.c */
void GameResultDisp(void *context);
f32 game_result_get_lap_list_rows(u32 view);
void game_result_hide_messages(s32 index);
void game_result_reset(void);
void game_result_show_leader_gap(s32 index, u32 value, TaskManager *manager);
void game_result_set_lap_leader(s32 index, u32 value);
void game_result_request_second_gap(TaskManager *manager);
void game_result_show_second_gap(void);
void game_result_show_boost(s32 index, TaskManager *manager);
void game_result_show_final_lap(s32 index, TaskManager *manager);
void game_result_show_lap_time(s32 index, u32 lap_time, u8 laps_done, TaskManager *manager);
void game_result_show_time_extension(s32 index, TaskManager *manager);
GameResultView *game_result_get_player_ptr(s32 index);

#endif
