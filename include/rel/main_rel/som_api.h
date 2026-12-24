#ifndef REL_MAIN_REL_SOM_API_H
#define REL_MAIN_REL_SOM_API_H

#include "game/load_handle.h"
#include "types.h"

u32 som_decode_mem(void *src, void *dst);
u32 som_decode_file_sync(char *path, u8 *out, u8 *read_buffer);
u32 som_decode_file_async(const char *path, void *dst);
u32 som_decode_handle_async(const LoadHandle *handle, void *dst);
s32 som_is_thread_running(void);

#endif
