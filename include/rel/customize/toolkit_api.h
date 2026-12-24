#ifndef REL_CUSTOMIZE_TOOLKIT_API_H
#define REL_CUSTOMIZE_TOOLKIT_API_H

#include "types.h"
#include "dolphin/gx/GXStruct.h"

/* rel/customize/toolkit.c */
void toolkit_init(void);
void toolkit_update(void);
void toolkit_draw(s16 time);
void toolkit_exit(void);
u8 toolkit_get_tool(void);
void toolkit_set_selecting(void);
void toolkit_set_selecting2(void);
u8 toolkit_is_selecting(void);
void toolkit_cycle_pen_size(void);
GXColor toolkit_get_pixel(u8 *canvas, s16 x, s16 y);

#endif
