/* Small wrappers between the loader and the display code: texture binding, the heap and one DVD file. */
#include "types.h"
#include "dolphin/os/OSAlloc.h"
#include "dolphin/dvd.h"
#include "dol/av_model.h"
#include "dol/av_model_archive.h"
#include "dol/av.h"

DVDFileInfo av_support_dvd_file;

extern BOOL DVDOpen(const char *fileName, DVDFileInfo *fileInfo);

void av_support_init_layer_texture(AvTexture *layer, struct AvTextureList *textures) {
    if (layer->flags & AV_TEX_EXTERNAL) {
        layer->object = NULL;
    } else if (textures == NULL) {
        layer->object = NULL;
#ifndef __MWERKS__
    } else if (layer->index >= textures->count) {
        /* A changed model can name a texture its list doesn't have: the original takes what follows the list for one. */
        layer->object = NULL;
#endif
    } else {
        av_load_init_tex_obj(layer, &textures->entries[layer->index], textures);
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
