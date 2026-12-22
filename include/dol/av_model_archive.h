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

struct DVDFileInfo;

/* How avload.c reads a file: the game installs its own set over the plain DVD one. */
typedef struct AvFileCallbacks {
    struct DVDFileInfo *(*getHandle)(void);
    s32 (*open)(const char *path, struct DVDFileInfo *file);
    u32 (*getSize)(struct DVDFileInfo *file);
    s32 (*read)(struct DVDFileInfo *file, void *buffer, s32 length, s32 offset);
    s32 (*close)(struct DVDFileInfo *file);
    void (*release)(struct DVDFileInfo *file);
} AvFileCallbacks;

typedef void *(*AvAllocFn)(u32 size);
typedef void (*AvFreeFn)(void *ptr);

void fn_80070D60(AvFileCallbacks *callbacks);
AvAllocFn fn_80070DE0(AvAllocFn alloc);
AvFreeFn fn_80070DF0(AvFreeFn release);

struct AvTextureList *fn_80071484(const char *path);
struct AvTextureList *fn_80071678(s32 *file, struct AvTextureList *list);

AvModelArchive *fn_80070F44(const char *path, struct AvTextureList *textures);
AvModelArchive *fn_80071100(void *data, AvModelArchive *archive, struct AvTextureList *textures);
void fn_80078DA8(AvModelArchive *archive, struct AvModelFile *file, struct AvTextureList *textures);

#endif
