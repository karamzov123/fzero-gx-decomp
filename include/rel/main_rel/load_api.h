#ifndef REL_MAIN_REL_LOAD_API_H
#define REL_MAIN_REL_LOAD_API_H

#include "types.h"
#include "game/load_handle.h"

int load_open(const char *name, LoadHandle *handle);
intptr_t load_close(LoadHandle *handle);
/* load.c defines the length as s32; every caller was compiled against an unsigned one. */
intptr_t load_read(LoadHandle *handle, void *addr, u32 length, u32 offset);
u32 load_get_size(LoadHandle *handle);
s32 load_queue_file(const void *path, s32 kind);
void load_init(void);
void load_update(void);
s32 load_is_busy(void);
s32 load_cancel(u32 index);
void load_cancel_all(void);
void load_queue_reset_aram_cursor(void);
u32 load_queue_call(void *callback, volatile void *callback_arg);
u32 load_get_aram_cursor(void);
void load_set_lock_new_slots(u32 value);
u32 load_get_aram_end(void);
void load_free_unlocked_slots(void);
void load_free_all_slots(void);
void load_init_bitmaps(void);
void load_mode_bitmaps(s16 index);
void load_free_mode_bitmaps(s16 index);

s32 load_unlock_file(const char *path);
u32 load_queue_set_aram_cursor(u32 value);
s32 load_get_file_addr(const char *path);
u32 load_free_slot_at(u32 addr, s32 free_locked);
void *load_get_start_addr(LoadHandle *handle);
s32 load_queue_reset_stream_buffer(void);

u32 load_queue_set_stream_buffer(uintptr_t buffer, s32 size);

#endif
