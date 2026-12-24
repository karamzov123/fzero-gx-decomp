#ifndef REL_MAIN_REL_BITMAP_API_H
#define REL_MAIN_REL_BITMAP_API_H

#include "types.h"

void bitmap_load(s32 index);
void bitmap_free(int index);
u16 bitmap_get_image_width(u32 image);

#endif
