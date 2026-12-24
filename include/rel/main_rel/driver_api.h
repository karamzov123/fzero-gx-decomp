#ifndef REL_MAIN_REL_DRIVER_API_H
#define REL_MAIN_REL_DRIVER_API_H

#include "game/main_rel/car_types.h"
#include "types.h"

void retrace_init(void);
u32 retrace_get_count(void);
void debug_text_puts(const char *text);
void debug_text_set_pos_in_cells(int col, int row);
void debug_text_set_pos(u16 x, u16 y);
void debug_text_set_color(u8 color_code);
void debug_text_clear(void);
void driver_load_for_cars(Car *cars, u32 count);
void driver_set_color_for_cars(Car *entries, u32 count);
void driver_set_color_for_car(Car *obj, s32 variant);
void driver_free_for_car(Car *car);
void driver_update_for_car(Car *car);
void driver_draw_for_car(Car *car, s32 enlarged);
void debug_text_printf(const char *format, ...);

#endif
