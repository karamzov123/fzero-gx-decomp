#ifndef REL_MAIN_REL_GHOST_API_H
#define REL_MAIN_REL_GHOST_API_H

#include "rel/main_rel/task_types.h"
#include "types.h"

void ghost_init(void);
void ghost_free(void);
void ghost_setup_race(s32 is_replay);
void ghost_set_run_failed(u32 value);
/* the states of the ghosts: the index of ghost_calc_state_funcs and ghost_disp_state_funcs, -1 for none */
#define GHOST_IDLE 0
#define GHOST_START 1
#define GHOST_RACE 2
#define GHOST_PLAY 3
#define GHOST_FINISH 4
#define GHOST_SAVE_FILL 5
#define GHOST_SAVE_REQUEST 6
#define GHOST_SAVE_WAIT 7
#define GHOST_SAVE_END 8
#define GHOST_SAVE_ERROR 9
#define GHOST_SAVE_ERROR_END 10
#define GHOST_SAVE_START 11
#define GHOST_SAVE_MENU_INIT 12
#define GHOST_SAVE_MENU 13
#define GHOST_DECODE_SELECTED 14
#define GHOST_RESET 15
#define GHOST_SETUP_PLAYBACK 16
void ghost_request_state(int mode);
u32 ghost_get_count(void);
void *ghost_get_pos(u32 i);
s32 ghost_is_loading(void);
s32 ghost_is_saving(void);
void ghost_clear_race_ghosts(void);
void ghost_start_list_load(void);
s32 ghost_update_list_load(void);
int ghost_count_for_course(void);
void ghost_update_select_menu(void);
s32 ghost_is_list_requested(void);
void ghost_store_selected(void);
void ghost_disp_race(void);
void ghost_set_story_ghost(u32 value);
s32 ghost_get_staff_result(void);
s32 ghost_get_result(void);
char *ghost_get_label(s32 index);
s32 ghost_is_shown(void);
void ghost_add_staff_ghost_to_shop(s32 course);
s32 ghost_is_staff_ghost_in_shop(s32 course);
void ghost_clear_staff_ghost_new(s32 course);
u32 ghost_is_staff_ghost_new_cleared(s32 course);
void ghost_set_staff_ghost_owned(s32 course);
s32 ghost_is_staff_ghost_owned(s32 course);
void ghost_set_staff_ghost_beaten(s32 course);
s32 ghost_is_staff_ghost_beaten(s32 course);
s32 ghost_is_too_big_to_save(void);
s16 ghost_get_staff_car_type(s32 course);
u32 ghost_is_staff_ghost_earned(s32 course, u32 time);
void ghost_reset_story_start_timer(void);
void StoryGhostStartDisp(void);
u32 ghost_get_staff_time(u32 cup, u32 index);
void ghost_load(TaskManager *calc_manager, TaskManager *draw_manager, u8 race_type, u8 course);

extern u32 ghost_title_exit_count;

#endif
