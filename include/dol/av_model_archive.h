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
    s32 count;
    struct AvModel *models;
    AvModelEntry *entries;
    char *names;
    u32 flags;
    u8 *textureObjects;
} AvModelArchive;

/* What the header takes in front of a file read into the same buffer. */
#define AV_ARCHIVE_HEADER_SIZE ((sizeof(AvModelArchive) + 31) & ~31)

/* The release routine leaves the archive header with the caller. */
#define AV_MODEL_ARCHIVE_CALLER_STORAGE 1u

struct AvModelFile;
/* A texture as stored in a .tpl file. */
typedef struct AvTextureFileEntry {
    u32 flags;
    u32 imageOffset;
    u16 width;
    u16 height;
    u16 maxLod;
    u16 unused_half;
} AvTextureFileEntry;

/* A .tpl file as loaded; the image offsets count from its start. */
typedef struct AvTextureFile {
    s32 count;
    AvTextureFileEntry entries[1];
} AvTextureFile;

struct AvTextureList {
    s32 count;
    AvTextureFileEntry *entries;
    AvTextureFile *file;
    u32 flags;
};

#define AV_TEXTURE_LIST_CALLER_STORAGE 1u

struct DVDFileInfo;

/* How avload.c reads a file: the game installs its own set over the plain DVD one. */
typedef struct AvFileCallbacks {
    struct DVDFileInfo *(*getHandle)(void);
    BOOL (*open)(const char *path, struct DVDFileInfo *file);
    u32 (*getSize)(struct DVDFileInfo *file);
    s32 (*read)(struct DVDFileInfo *file, void *buffer, s32 length, s32 offset);
    BOOL (*close)(struct DVDFileInfo *file);
    void (*release)(struct DVDFileInfo *file);
} AvFileCallbacks;

typedef void *(*AvAllocFn)(u32 size);
typedef void (*AvFreeFn)(void *ptr);

void av_load_set_file_funcs(AvFileCallbacks *callbacks);
AvAllocFn av_load_set_alloc_func(AvAllocFn alloc);
AvFreeFn av_load_set_free_func(AvFreeFn release);

uintptr_t av_load_get_texture_data(AvTextureFile *file, u32 index);
struct AvTextureList *av_load_texture_list(const char *path);
struct AvTextureList *av_load_texture_list_from_memory(AvTextureFile *file, struct AvTextureList *list);

AvModelArchive *av_load_model_archive(const char *path, struct AvTextureList *textures);
AvModelArchive *av_load_model_archive_from_memory(void *data, AvModelArchive *archive, struct AvTextureList *textures);
void av_disp_init_model_archive(AvModelArchive *archive, struct AvModelFile *file, struct AvTextureList *textures);

#endif
