#ifndef REL_MAIN_REL_BITMAP_API_H
#define REL_MAIN_REL_BITMAP_API_H

#include "types.h"

void bitmap_load(s32 index);
void bitmap_free(int index);
u16 bitmap_get_image_width(u32 image);
void bitmap_load_to_arena(s32 index);
void bitmap_load_to_heap(s32 index, s32 heap_id);
void bitmap_free_keep_heap(int index);
void bitmap_free_all_in_heap(int value);
void bitmap_free_and_reset_sprites(int index);
void bitmap_create_heap(int index);
s32 bitmap_is_loaded(s32 index);
void bitmap_store_images_ptr(u32 index);
void bitmap_reload_all(void);

void bitmap_preload(s32 index);
u16 bitmap_get_image_height(u32 value);

void bitmap_destroy_heap(s32 index);

s32 bitmap_get_image_format(u32 value);

#endif
