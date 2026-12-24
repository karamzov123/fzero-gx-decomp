#ifndef REL_CUSTOMIZE_EDITOR_B_API_H
#define REL_CUSTOMIZE_EDITOR_B_API_H

#include "types.h"
#include "dolphin/gx/GXStruct.h"

/* rel/customize/editor_b.c */
void color_picker_init(void);
void color_picker_update(void);
void color_picker_set_color(GXColor color);
GXColor color_picker_get_color(void);
void color_picker_use_custom_color(void);
void color_picker_draw(s16 time);

#endif
