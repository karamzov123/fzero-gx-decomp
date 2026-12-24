#ifndef REL_MAIN_REL_DRIVER_API_H
#define REL_MAIN_REL_DRIVER_API_H

#include "types.h"

void retrace_init(void);
u32 retrace_get_count(void);
void debug_text_puts(const char *text);
void debug_text_set_pos_in_cells(int col, int row);
void debug_text_set_pos(u16 x, u16 y);
void debug_text_set_color(u8 color_code);
void debug_text_clear(void);

#endif
