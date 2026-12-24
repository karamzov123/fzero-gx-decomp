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

#endif
