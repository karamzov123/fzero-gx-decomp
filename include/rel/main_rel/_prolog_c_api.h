#ifndef REL_MAIN_REL__PROLOG_C_API_H
#define REL_MAIN_REL__PROLOG_C_API_H

#include "types.h"
#include "must_match.h"

/* rel/main_rel/_prolog_c.c */
void timer_slot_start(u32 timer_index);
u32 timer_slot_elapsed_us(MATCH_VOLATILE s32 timer_index);
void timer_clear_unread_flag(void);
void timer_set_main_done(void);
void timer_set_main_events_done(void);

#endif
