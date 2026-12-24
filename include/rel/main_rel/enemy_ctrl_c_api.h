#ifndef REL_MAIN_REL_ENEMY_CTRL_C_API_H
#define REL_MAIN_REL_ENEMY_CTRL_C_API_H

#include "types.h"
#include "game/main_rel/efb_peek.h"

/* rel/main_rel/enemy_ctrl_c.c */
s32 efb_peek_is_enabled(void);
u16* efb_peek_get_x_ptr(void);
u16* efb_peek_get_y_ptr(void);
u16* efb_peek_get_screen_y_ptr(void);
u32* efb_peek_get_depth_ptr(void);
u16* efb_peek_get_cols_ptr(void);
u16* efb_peek_get_rows_ptr(void);
u16* efb_peek_get_cell_size_ptr(void);
u16* efb_peek_get_draw_x_ptr(void);
u16* efb_peek_get_draw_y_ptr(void);
EfbPeekState* efb_peek_get_state(void);
u8* efb_peek_get_alpha_ptr(void);
u8* efb_peek_get_red_ptr(void);
u8* efb_peek_get_green_ptr(void);
u8* efb_peek_get_blue_ptr(void);
void efb_peek_read(void);
void efb_peek_draw(void);

#endif
