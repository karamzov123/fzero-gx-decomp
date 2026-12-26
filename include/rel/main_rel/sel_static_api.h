#ifndef REL_MAIN_REL_SEL_STATIC_API_H
#define REL_MAIN_REL_SEL_STATIC_API_H

#include "game/sel_machine_config.h"
#include "rel/main_rel/task_types.h"
#include "game/machine_record.h"
#include "game/main_rel/car_types.h"
#include "game/main_rel/parts.h"
#include "game/player_wait.h"
#include "game/rob.h"
#include "types.h"

void sels_init_car_color_sets(void);
void sels_exit_machine_config(SelMachineConfig *ctx, TaskManager *main_manager, TaskManager *draw_manager, s32 *rob_events,
    s32 (*partner_events)[2], s32 *disp_event);
void sels_set_default_part_colors(s16 player, s16 color_set);
void sels_set_part_color_set(s16 player, s16 color_set);
s16 sels_get_chara_car(s32 chara_id);
s16 sels_get_stock_car(s16 car);
s16 sels_get_car_chara_id(s16 car);
s16 sels_get_partner_num(s16 car);
s16 sels_get_partner_chara_id(s16 car, s16 partner);
char *sels_get_rob_arc_path(s32 chara_id, s32 lod_mask);
s16 sels_get_cup_course(s16 cup, s16 index);
void sels_find_cup_course(s16 value, s16 *cup, s16 *index);
s16 sels_get_cup_course_num(s16 value);
void sels_save_cursor_move_time(s16 index);
void sels_set_player_decision(s16 index, u32 step, u32 ok);
void sels_save_screen_change_time(void);
void sels_clear_screen_times(void);
void sels_set_time_limit(s32 value);
s32 sels_is_time_over(void);
s32 sels_get_time_left(void);
void sels_init_mini_stage(TaskManager *manager, s32 *result, u32 level, u8 *course);
void sels_update_mini_stage(void);
void sels_update_course_music(s16 course);
void sels_clear_player_state(PlayerWait *wait);
void sels_clear_car_models(Car *entries);
void sels_free_custom_car_models(MachineParts *models);
void sels_set_player_rob_motion(s16 slot, s16 id, Rob *rob, Rob *others, s32 only_at_end, const char **names, u32 name_num);
void sels_start_rob_decide_motion(s16 player, s16 car, Rob *rob, Rob *partners, void *wait);
MachineRecord *sels_get_machine_records(void);

extern u16 sel_own_entry_y;
extern u16 sel_own_entry_x;

void sels_init_machine_config(SelMachineConfig *ctx, TaskManager *main_manager, TaskManager *draw_manager, s32 *rob_events,
    s32 (*partner_events)[2], s32 *disp_event);
s32 sels_update_player_wait(PlayerWait *wait);
void sels_set_machine_records(MachineRecord *value);
void sels_exit_mini_stage(TaskManager *manager, s32 *task);

extern s16 sels_use_normal_car_map;

s32 sels_update_machine_config(SelMachineConfig *ctx, TaskManager *main_manager, TaskManager *draw_manager, s32 *rob_events,
                               s32 (*partner_events)[2], s32 *disp_event, s32 ignore_loading);

#endif
