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

#endif
