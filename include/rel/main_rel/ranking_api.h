#ifndef REL_MAIN_REL_RANKING_API_H
#define REL_MAIN_REL_RANKING_API_H

#include "types.h"

void ranking_alloc(void);
void ranking_free(void);
s32 ranking_load_course(s32 value);
void ranking_filter_and_sort(u8 car_filter, u8 sort_key);
u32 ranking_has_new_record(void);
u32 ranking_get_new_record_index(void);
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
void force_effect_init_wheel(s32 id, s32 index);
void force_effect_set_car_state(s32 index, void *status);
void force_effect_remove_wheel(s32 index);
void force_effect_reset(s32 index);
void force_effect_update(s32 index);
void force_effect_play_test(s32 index);
void force_effect_start_spring(void *wheel);
void force_effect_stop_spring(void *wheel);
void force_effect_stop_all_but_spring(void *entry);
void force_effect_stop_driving(void *wheel);
void force_effect_update_cornering(void *arg0_p);
void force_effect_update_engine(void *slot_p);

#endif
