/* Small wrappers between the loader and the display code: texture binding, the heap and one DVD file. */
#include "types.h"
#include "dolphin/os/OSAlloc.h"

typedef struct AvTexture {
    u32 flags;
    u16 index;
    u16 pad06;
    u32 object;
} AvTexture;

typedef struct AvTextureList {
    u32 pad00;
    void *entries;
} AvTextureList;

/* SDK DVDFileInfo. */
typedef struct DVDFileInfo {
    u8 block[0x30];
    u32 startAddr;
    u32 length;
    void *callback;
} DVDFileInfo;

DVDFileInfo av_support_dvd_file;


extern void av_load_init_tex_obj(AvTexture *, void *, AvTextureList *);
extern BOOL DVDOpen(const char *path, DVDFileInfo *file);
extern s32 DVDReadPrio(DVDFileInfo *file, void *buffer, s32 length, s32 offset, s32 priority);
extern BOOL DVDClose(DVDFileInfo *file);

void av_support_init_layer_texture(AvTexture *layer, AvTextureList *list) {
    if (layer->flags & 0x00200000) {
        layer->object = 0;
    } else if (list == 0) {
        layer->object = 0;
    } else {
        av_load_init_tex_obj(layer, (u8 *)list->entries + layer->index * 16, list);
    }
}

void *av_support_default_alloc(u32 size) {
    return OSAllocFromHeap(__OSCurrHeap, size);
}

void av_support_default_free(void *ptr) {
    OSFreeToHeap(__OSCurrHeap, ptr);
}

DVDFileInfo *av_support_default_get_handle(void) {
    return &av_support_dvd_file;
}

BOOL av_support_default_open(const char *path, DVDFileInfo *file) {
    return DVDOpen(path, file);
}

u32 av_support_default_get_size(DVDFileInfo *file) {
    return file->length;
}

s32 av_support_default_read(DVDFileInfo *file, void *buffer, s32 length, s32 offset) {
    return DVDReadPrio(file, buffer, length, offset, 2);
}

BOOL av_support_default_close(DVDFileInfo *file) {
    return DVDClose(file);
}

void av_support_default_after_close(DVDFileInfo *file) {
}
