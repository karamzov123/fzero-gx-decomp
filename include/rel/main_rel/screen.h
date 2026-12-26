#ifndef REL_MAIN_REL_SCREEN_H
#define REL_MAIN_REL_SCREEN_H

#include "types.h"

/* screen_get_mode(), screen_set_mode() */
#define SCREEN_NORMAL 0
#define SCREEN_WIDE 1  /* a 16:9 television stretches it */
#define SCREEN_LETTERBOX 2  /* 16:9 in 360 lines of a 4:3 television */
#define SCREEN_NO_OVERSCAN 3
#define SCREEN_MODES 4

/* How much narrower sprites that keep their shape are drawn on a wide screen: 4:3 against 16:9. A port can define its own. */
#ifndef SPRITE_WIDE_SCALE
#define SPRITE_WIDE_SCALE 0.75f
#endif

/* Comes before each sprite is placed, with its width before scaling. On a wide screen this game stretches the sprites that have no
 * wide anchor; a port can give them one here. */
#ifndef SPRITE_PLACE
#define SPRITE_PLACE(packet, width)
#endif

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
