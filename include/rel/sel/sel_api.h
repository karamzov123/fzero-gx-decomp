#ifndef REL_SEL_SEL_API_H
#define REL_SEL_SEL_API_H

#include "types.h"
#include "game/race_select.h"

/* rel/sel/sel.c */
s16 sel_find_car_cell(s16 *first, s16 *second, s16 third, u32 fourth);
u8 sel_is_challenger_standby_done(void);
int sel_count_controllers(void);
s16 sel_get_screen_step(RaceSelect *self, s32 index);
s32 sel_is_game_data_loaded(void);
u8 sel_is_game_data_load_started(void);

#endif
