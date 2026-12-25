#ifndef REL_MAIN_REL_GHOST_API_H
#define REL_MAIN_REL_GHOST_API_H

#include "rel/main_rel/task_types.h"
#include "types.h"

void ghost_init(void);
void ghost_free(void);
void ghost_setup_race(s32 is_replay);
void ghost_set_run_failed(u32 value);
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
