#ifndef REL_MAIN_REL_ARCHIVE_LOAD_H
#define REL_MAIN_REL_ARCHIVE_LOAD_H

#include "dol/av_model_archive.h"
#include "types.h"

/* The archive path copies size bytes. Direct disc reads use the aligned file size. */
s32 archive_copy_file(const char *path, void *dst, u32 size);
AvModelArchive *archive_load_gma(const char *path, struct AvTextureList *textures);
AvModelArchive *archive_load_gma_copy(const char *path, struct AvTextureList *textures, void **copy, u32 *size);

AvModelArchive *mdlload_model_archive(const char *path, struct AvTextureList *textures);
AvModelArchive *mdlload_model_archive_from_memory(void *data, AvModelArchive *archive, struct AvTextureList *textures);

#endif
