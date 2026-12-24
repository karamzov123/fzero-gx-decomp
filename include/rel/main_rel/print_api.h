#ifndef REL_MAIN_REL_PRINT_API_H
#define REL_MAIN_REL_PRINT_API_H

#include "types.h"

/* rel/main_rel/print.c */
void debug_print_flush_buffer(void);
void debug_print_draw_kind(int kind);
void debug_print_set_kind(u8 value);
void debug_print_set_color_code(u8 value);
void debug_print_set_pos_in_cells(u32 col, u32 row);
void debug_print_set_pos(u16 x, u16 y);
int debug_print_puts(const char *str);
void debug_print_init(void);
void debug_print_enable(void);
void debug_print_disable(void);

#endif
