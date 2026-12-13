#ifndef DOL_AV_MODEL_ARCHIVE_H
#define DOL_AV_MODEL_ARCHIVE_H

#include "types.h"

struct AvModel;

typedef struct AvModelEntry {
    struct AvModel *model;
    char *name;
} AvModelEntry;

/* Loaded state, not the on-disc archive layout. */
typedef struct AvModelArchive {
    u32 count;
    u8 *models;
    AvModelEntry *entries;
    char *names;
    u32 flags;
    u8 *textureObjects;
} AvModelArchive;

/* The release routine leaves the archive header with the caller. */
#define AV_MODEL_ARCHIVE_CALLER_STORAGE 1u

struct AvModelFile;
struct AvTextureList {
    s32 count;
    void *entries;
    s32 *file;
    u32 flags;
};

#define AV_TEXTURE_LIST_CALLER_STORAGE 1u

struct AvTextureList *fn_80071484(const char *path);
struct AvTextureList *fn_80071678(s32 *file, struct AvTextureList *list);

AvModelArchive *fn_80070F44(const char *path, struct AvTextureList *textures);
AvModelArchive *fn_80071100(void *data, AvModelArchive *archive, struct AvTextureList *textures);
void fn_80078DA8(AvModelArchive *archive, struct AvModelFile *file, struct AvTextureList *textures);

#endif
