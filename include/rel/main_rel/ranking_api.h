#ifndef REL_MAIN_REL_RANKING_API_H
#define REL_MAIN_REL_RANKING_API_H

#include "rel/main_rel/credit_line.h"
#include "game/game_progress.h"
#include "types.h"
#include "game/main_rel/force_effect.h"

void ranking_alloc(void);
void ranking_free(void);
s32 ranking_load_course(s32 value);
void ranking_filter_and_sort(u8 car_filter, u8 sort_key);
s32 ranking_has_new_record(void);
s32 ranking_get_new_record_index(void);
void ranking_set_has_new_record(u32 value);
void ranking_set_new_record_index(u32 value);
void ranking_set_new_record_name(char *name);
u16 memcard_calc_crc16(u8 *data, s32 len);
void ac_setup_init(void);
void ac_setup_main(void);
void ac_setup_draw(void);
void ac_setup_exit(void);
void ac_setup_motor_init(void);
void ac_setup_motor_main(void);
void ac_setup_motor_exit(void);
void ac_setup_com_init(void);
void ac_setup_com_main(void);
void ac_setup_com_exit(void);
void ac_setup_magcard_init(void);
void ac_setup_magcard_main(void);
void ac_setup_magcard_exit(void);
void ac_setup_dimmclear_init(void);
void ac_setup_dimmclear_main(void);
void ac_setup_dimmclear_exit(void);
void ac_setup_calibration_init(void);
void ac_setup_calibration_main(void);
void ac_setup_calibration_exit(void);
void force_effect_init(void);
void force_effect_init_wheel(LGHandle device, s32 index);
void force_effect_set_car_state(s32 index, const ForceEffectCarState *car);
void force_effect_remove_wheel(s32 index);
void force_effect_reset(s32 index);
void force_effect_update(s32 index);
void force_effect_play_test(s32 index);
void force_effect_start_spring(ForceEffectWheel *wheel);
void force_effect_stop_spring(ForceEffectWheel *wheel);
void force_effect_stop_all_but_spring(ForceEffectWheel *wheel);
void force_effect_stop_driving(ForceEffectWheel *wheel);
void force_effect_update_cornering(ForceEffectWheel *wheel);
void force_effect_update_engine(ForceEffectWheel *wheel);
void force_effect_update_boost(ForceEffectWheel *wheel);
void force_effect_update_landing(ForceEffectWheel *wheel);
void force_effect_update_hit(ForceEffectWheel *wheel);
void force_effect_update_dirt(ForceEffectWheel *wheel);
void force_effect_play_test_pulse(ForceEffectWheel *wheel);
void force_effect_update_crash(ForceEffectWheel *wheel);
void force_effect_update_explosion(ForceEffectWheel *wheel);
TimeRecord *ranking_get_top_record(u32 course_id);
s32 ranking_get_course_records(u32 id, TimeRecord *time, TimeRecord *max_speed, TimeRecord *best_lap);

extern u8 ac_setup_magcard_state[8];
extern CreditLine staff_credit_lines_gx[];
extern CreditLine staff_credit_lines_ax[];

#endif
