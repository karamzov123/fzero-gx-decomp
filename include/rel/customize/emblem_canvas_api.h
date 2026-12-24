#ifndef REL_CUSTOMIZE_EMBLEM_CANVAS_API_H
#define REL_CUSTOMIZE_EMBLEM_CANVAS_API_H

#include "types.h"
#include "dolphin/gx/GXStruct.h"

/* rel/customize/emblem_canvas.c */
void emblem_canvas_draw_hline_clipped(u8 *canvas, s16 x, s16 y, s16 n, GXColor color);
void emblem_canvas_init(u16 width, u16 height, u8 bits_per_pixel, u32 format);
void emblem_canvas_set_pixel(u8 *canvas, s16 x, s16 y, GXColor color);
GXColor emblem_canvas_get_pixel(u8 *canvas, s16 x, s16 y);
void emblem_canvas_swap_pixels(u8 *canvas, s16 x0, s16 y0, s16 x1, s16 y1);
void emblem_canvas_swap_hline(u8 *canvas, s16 x0, s16 y0, u16 n, s16 x1, s16 y1);
void emblem_canvas_fill_rect(u8 *canvas, s16 y0, s16 x0, s16 y1, s16 x1, GXColor color);

#endif
