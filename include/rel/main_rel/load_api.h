#ifndef REL_MAIN_REL_LOAD_API_H
#define REL_MAIN_REL_LOAD_API_H

#include "types.h"

s32 load_open(const void *name, void *handle);
intptr_t load_close(void *handle);
intptr_t load_read(void *handle, void *addr, u32 length, u32 offset);
u32 load_get_size(void *handle);
s32 load_queue_file(const void *path, s32 kind);

#endif
