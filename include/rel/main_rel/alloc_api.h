#ifndef REL_MAIN_REL_ALLOC_API_H
#define REL_MAIN_REL_ALLOC_API_H

#include "types.h"
#include "dolphin/gx/GXStruct.h"

/* rel/main_rel/alloc.c */
s32 alloc_switch_to_main_heap(void);
void alloc_switch_to_system_heap(void);
void alloc_restore_heap(void);
int alloc_get_system_heap(void);
void alloc_init(void);
s32 alloc_recreate_main_heap(void);
void alloc_free_delayed(int heap, void *allocation, u32 frames, const char *file, int line);
void *alloc_from_extra_mem_top(uintptr_t size, u32 align);
void *alloc_from_extra_mem_bottom(u32 size, u32 align);
void alloc_update_delayed_frees(void);
void fade_set_color(GXColor value);
void fade_stop(void);
f32 fade_get_progress(void);
int fade_is_fade_in(void);
void fade_clear_active(void);
void debug_save_reset(void);
void pause_update_flags(void);
s32 debug_save_update_buffer(void);
void debug_save_apply_loaded(void);

extern u32 pause_flags;

#endif
