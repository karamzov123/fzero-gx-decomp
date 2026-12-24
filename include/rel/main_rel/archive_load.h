#ifndef REL_MAIN_REL_ARCHIVE_LOAD_H
#define REL_MAIN_REL_ARCHIVE_LOAD_H

#include "types.h"

/* The archive path copies size bytes. Direct disc reads use the aligned file size. */
s32 archive_copy_file(const char *path, void *dst, u32 size);
void *archive_load_gma(const char *path, void *texture);
void *archive_load_gma_copy(const char *path, void *texture, void **copy, u32 *size);

void *mdlload_model_archive(const char *path, void *texture);
void *mdlload_model_archive_from_memory(void *data, void *base, void *texture);

#endif
