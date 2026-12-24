#ifndef REL_MAIN_REL_SCREEN_H
#define REL_MAIN_REL_SCREEN_H

#include "types.h"

u16 screen_get_fb_width(void);
u16 screen_get_efb_height(void);
u16 screen_get_xfb_height(void);
s8 screen_is_wide(void);
void prog_init_question(void);
void prog_start_question(void);
void screen_cycle_mode(void);
void screen_set_mode(u8 value);
void screen_draw_border_lines(void);
u32 *screen_get_mode_ptr(void);
s32 screen_get_mode(void);
s32 prog_is_question_open(void);
s32 prog_is_question_restarting(void);
void prog_restart_question(void);
void tv_mode_start_question(void);
s16 tv_mode_update_question(void);

#endif
