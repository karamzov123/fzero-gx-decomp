#ifndef REL_MAIN_REL_SEL_STATIC_DISP_C_API_H
#define REL_MAIN_REL_SEL_STATIC_DISP_C_API_H

#include "types.h"

/* rel/main_rel/sel_static_disp_c.c */
void result_init(void);
void GameResultCtrl(void *context);
void result_list_reset_scroll(void);
void result_list_set_page_rows(u8 mode);
void result_none_init(void);
void result_none_main(void);
void result_none_exit(void);
void result_time_init(void);
void result_time_main(void);
void result_time_exit(void);
void result_list_update_scroll(u8 count, s32 ease_scroll, u32 start_delay, u32 end_frame, s32 final_return_flag, s32 is_total);
void result_gp_rank_init(void);
void result_gp_rank_main(void);
void result_gp_rank_exit(void);
void result_gp_total_init(void);
void result_gp_total_main(void);
void result_gp_total_exit(void);
void result_vs_rank_init(void);
void result_vs_rank_main(void);
void result_vs_rank_exit(void);
void result_vs_total_init(void);
void result_vs_total_main(void);
void result_vs_total_exit(void);
void result_ranking_init(void);
void result_ranking_update(u8 *sel, s16 port);
void result_ranking_update_course(u8 *sel, s16 port);
void result_ranking_exit(void);
void result_ranking_reload(const u8 *course);
void result_tm_rank_init(void);
void result_tm_rank_main(void);
void result_tm_rank_exit(void);
void result_ranking_update_input(s16 port, u8 *sel, s32 allow_sort);
void result_tm_input_init(void);
void result_tm_input_main(void);
void result_tm_input_exit(void);
void result_practice_init(void);
void result_practice_main(void);
void result_practice_exit(void);
void result_to_menu_init(void);
void result_to_menu_main(void);
void result_to_menu_exit(void);
void result_mission_init(void);
void result_mission_main(void);
void result_mission_exit(void);
void result_list_speed_up_scroll(void);
void result_update_name_entry(void);
s32 name_entry_censor_name(u8 *name);

extern f32 result_list_race_scroll;
extern f32 result_list_total_scroll;
extern s32 result_list_race_target;
extern s32 result_list_total_target;
extern u32 result_list_scroll_end;
extern s32 result_name_entry_page;
extern u8 result_name_entry_full;
extern u32 result_ranking_left_time;
extern u32 result_ranking_right_time;

#endif
