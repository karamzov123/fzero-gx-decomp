#ifndef REL_MAIN_REL_DRIVER_B_API_H
#define REL_MAIN_REL_DRIVER_B_API_H

#include "types.h"
#include "dolphin/gx/GXStruct.h"

/* rel/main_rel/driver_b.c */
void draw2d_begin(void);
void draw2d_line(s16 x0, s16 y0, s16 x1, s16 y1, GXColor color);
void draw2d_rect_outline(s16 x, s16 y, s16 w, s16 h, GXColor color);
void draw2d_rect_fill(s16 x, s16 y, s16 w, s16 h, GXColor color);
void draw2d_rect_grad(s16 x, s16 y, s16 w, s16 h, GXColor top_left, GXColor top_right, GXColor bottom_right, GXColor bottom_left);
void draw2d_points(s16 *x, s16 *y, u8 *color, u32 n);
void draw2d_end(void);

#endif
