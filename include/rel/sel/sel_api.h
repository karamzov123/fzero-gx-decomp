#ifndef REL_SEL_SEL_API_H
#define REL_SEL_SEL_API_H

#include "game/car_map.h"
#include "game/machine_record.h"
#include "game/main_rel/parts.h"
#include "game/render_view.h"
#include "game/rob.h"
#include "rel/main_rel/task_types.h"
#include "types.h"
#include "game/race_select.h"

/* rel/sel/sel.c */
s16 sel_find_car_cell(s16 *first, s16 *second, s16 third, u32 fourth);
u8 sel_is_challenger_standby_done(void);
int sel_count_controllers(void);
s16 sel_get_screen_step(RaceSelect *self, s32 index);
s32 sel_is_game_data_loaded(void);
u8 sel_is_game_data_load_started(void);

extern s32 sel_disp_event;
extern CarMapCell sel_car_map[6][19];
extern s32 sel_next_screen;
extern MachineRecord sel_custom_car_records[9];
extern s16 sel_fade_frames;
extern u32 sel_screen_frame_counter;
extern s16 sel_car_map_col_num;
extern s16 sel_car_map_row_num;
extern MachineParts sel_custom_car_models[9];
extern u16 sel_course_decide_frames;
extern s8 sel_max_car_num;
extern char sel_str_file_sel[];
extern Rob sel_pilots[4];
extern Rob sel_partner_robs[4][2];
extern RenderView sel_rob_views[4];
extern s16 sel_config_car_lod;
extern u8 sel_is_slot_a_garage_loaded;
extern RenderView sel_car_views[4];
extern TaskManager *sel_main_event_manager;
extern u16 sel_course_enlarge_timer;
extern u8 sel_course_flash_timer;
extern s16 sel_default_cars[4];
extern s16 sel_default_car_ids[4];
extern s16 sel_car_color;
extern void *sel_cust_load_buffer;
extern u8 sel_game_data_load_started;
extern s16 sel_custom_car_lod;
extern u32 sel_game_data_loaded;
extern RenderView sel_car_map_view[1];
extern s16 sel_car_lod;
extern MachineParts sel_player_custom_car_models[4];
extern s32 sel_magcard_load_state;

#endif
