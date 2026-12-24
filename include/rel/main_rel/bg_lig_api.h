#ifndef REL_MAIN_REL_BG_LIG_API_H
#define REL_MAIN_REL_BG_LIG_API_H

#include "types.h"
#include "game/course_data.h"

/* rel/main_rel/bg_lig.c */
s32 bg_lig_register_entry(u32 rule, CourseObject *object);
int link_stub_zero_a(void);
u8 link_stub_one(void);
int link_stub_zero_b(void);
int link_is_off(void);
int link_is_state(void);
int link_stub_zero_c(void);
u8 link_get_own_index(void);
u8 link_get_record_index(u8 value);
u8 link_get_player_name(u8 unused, void *name);
void link_stub_noop(void);
void link_get_player_car(u8 player, u8 *car, s8 *car_color);
u8 link_is_player_present(u8 index);

#endif
