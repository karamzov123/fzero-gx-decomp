#include "dol/av_model_archive.h"
#include "msl/string.h"
#include "dolphin/os/OSCache.h"
#include "msl/stdio.h"
#include "dolphin/os/OSError.h"
#include "types.h"

typedef struct GXTexObj {
    u32 dummy[8];
} GXTexObj;

typedef struct AvTexture {
    u32 flags;
    u16 index;
    s8 lodBias;
    u8 maxAniso;
    GXTexObj *object;
    u8 strength_and_blend[8];
    void *image;
} AvTexture;

typedef struct AvTextureFileEntry {
    u32 flags;
    u32 imageOffset;
    u16 width;
    u16 height;
    u16 maxLod;
} AvTextureFileEntry;

typedef struct AvLoadedTextureList {
    u32 count;
    u32 entries;
    u8 *file;
} AvLoadedTextureList;

struct DVDFileInfo *(*av_load_get_handle_func)(void);
s32 (*av_load_open_func)(const char *path, struct DVDFileInfo *file);
u32 (*av_load_get_size_func)(struct DVDFileInfo *file);
s32 (*av_load_read_func)(struct DVDFileInfo *file, void *buffer, s32 length, s32 offset);
s32 (*av_load_close_func)(struct DVDFileInfo *file);
void (*av_load_after_close_func)(struct DVDFileInfo *file);
AvAllocFn av_load_alloc_func;
AvFreeFn av_load_free_func;

extern u32 ARGetDMAStatus(void);
extern void ARStartDMA(u32 type, uintptr_t mainmem_addr, u32 aram_addr, u32 length);
extern void av_support_init_layer_texture(void *, void *);
extern void GXInitTexObj(void *obj, void* image_ptr, u16 width, u16 height, u32 format, u32 wrap_s, u32 wrap_t, u8 mipmap);
extern void GXInitTexObjLOD(void *obj, u32 min_filt, u32 mag_filt, f32 min_lod, f32 max_lod, f32 lod_bias, u8 bias_clamp, u8 do_edge_lod, u32 max_aniso);

void av_load_panic(const char *format, const char *name);
u32 av_load_calc_max_lod(u32 width, u32 height);
void av_load_init_tex_obj(AvTexture *layer, AvTextureFileEntry *tex, AvLoadedTextureList *list);

void av_load_set_file_funcs(AvFileCallbacks *callbacks) {
    av_load_get_handle_func = callbacks->getHandle;
    av_load_open_func = callbacks->open;
    av_load_get_size_func = callbacks->getSize;
    av_load_read_func = callbacks->read;
    av_load_close_func = callbacks->close;
    av_load_after_close_func = callbacks->release;
}

extern struct DVDFileInfo *av_support_default_get_handle(void);
extern s32 av_support_default_open(const char *path, struct DVDFileInfo *file);
extern u32 av_support_default_get_size(struct DVDFileInfo *file);
extern s32 av_support_default_read(struct DVDFileInfo *file, void *buffer, s32 length, s32 offset);
extern s32 av_support_default_close(struct DVDFileInfo *file);
extern void av_support_default_after_close(struct DVDFileInfo *file);

void av_load_reset_file_funcs(void) {
    av_load_get_handle_func = av_support_default_get_handle;
    av_load_open_func = av_support_default_open;
    av_load_get_size_func = av_support_default_get_size;
    av_load_read_func = av_support_default_read;
    av_load_close_func = av_support_default_close;
    av_load_after_close_func = av_support_default_after_close;
}

AvAllocFn av_load_set_alloc_func(AvAllocFn alloc) {
    AvAllocFn previous = av_load_alloc_func;
    av_load_alloc_func = alloc;
    return previous;
}

AvFreeFn av_load_set_free_func(AvFreeFn release) {
    AvFreeFn previous = av_load_free_func;
    av_load_free_func = release;
    return previous;
}

extern void *av_support_default_alloc(u32 size);
extern void av_support_default_free(void *ptr);

void av_load_reset_mem_funcs(void) {
    av_load_alloc_func = av_support_default_alloc;
    av_load_free_func = av_support_default_free;
}

extern u8 *av_disp_init_model(void *model, struct AvTextureList *textures, u8 *objects, char *name);

void *av_load_single_model(const char *path, struct AvTextureList *textures) {
    void *model;
    u32 size;
    struct DVDFileInfo *handle;

    handle = av_load_get_handle_func();
    if (av_load_open_func(path, handle) == 0) {
        return NULL;
    }
    size = av_load_get_size_func(handle);
    model = av_load_alloc_func((size + 31) & ~0x1F);
    if (model == NULL) {
        av_load_panic("alloc: <%s> not enough memory.", path);
    }
    av_load_read_func(handle, model, size, 0);
    av_load_close_func(handle);
    av_load_after_close_func(handle);
    if (*(u32 *)model != 0x47434D46) {
        OSReport("invalid model format<%s>\n", path);
        return NULL;
    }
    av_disp_init_model(model, textures, NULL, "Single Load Model");
    return model;
}

AvModelArchive *av_load_model_archive(const char *path, struct AvTextureList *textures) {
    void *file;
    s32 size;
    AvModelArchive *archive;
    struct DVDFileInfo *handle;

    handle = av_load_get_handle_func();
    if (av_load_open_func(path, handle) == 0) {
        return NULL;
    }
    size = av_load_get_size_func(handle);
    archive = av_load_alloc_func(((size + 0x1F) & 0xFFFFFFE0) + 0x20);
    if (archive == NULL) {
        av_load_panic("alloc: <%s> not enough memory.", path);
    }
    file = ((u8 *)(archive) + 0x20);
    av_load_read_func(handle, file, size, 0);
    av_load_close_func(handle);
    av_load_after_close_func(handle);
    av_disp_init_model_archive(archive, file, textures);
    return archive;
}

void *av_load_model_archive_from_aram(u32 address, u32 size, struct AvTextureList *textures) {
    s32 rounded_size;
    void *buffer;
    void *data;

    rounded_size = (size + 0x1f) & ~0x1f;
    buffer = av_load_alloc_func(rounded_size + 0x20);
    if (buffer == 0) {
        av_load_panic("alloc: <%s> not enough memory.", "from ARAM");
    }
    data = (u8 *)buffer + 0x20;
    DCInvalidateRange(data, rounded_size);
    while (ARGetDMAStatus() != 0) {
    }
    ARStartDMA(1, (uintptr_t)data, address, size);
    while (ARGetDMAStatus() != 0) {
    }
    av_disp_init_model_archive(buffer, data, textures);
    return buffer;
}

AvModelArchive *av_load_model_archive_from_memory(void *data, AvModelArchive *archive, struct AvTextureList *textures) {
    s32 allocated = 0;

    if (archive == NULL) {
        archive = av_load_alloc_func(32);
        if (archive == NULL) {
            av_load_panic("alloc: <%s> not enough memory.", "from MEMORY");
        }
        allocated = 1;
    }
    av_disp_init_model_archive(archive, data, textures);
    if (!allocated) {
        archive->flags |= AV_MODEL_ARCHIVE_CALLER_STORAGE;
    }
    return archive;
}

struct AvFreeModel {
    u8 pad_00[0x24];
    void *textureObjects;
};

struct AvFreeArchive {
    s32 count;
    u8 pad_04[4];
    struct AvFreeModel **entries;
    u8 pad_0C[4];
    u32 flags;
    void *textureObjects;
};

void av_load_free_model_archive(struct AvFreeArchive *archive) {
    struct AvFreeModel *entry;
    s32 offset;
    s32 i;

    offset = 0;
    i = 0;
    while (i < archive->count) {
        entry = *(struct AvFreeModel **)((u8 *)archive->entries + offset);
        if (archive->textureObjects == 0 && entry != 0) {
            void *p = entry->textureObjects;
            if (p != 0) {
                av_load_free_func(p);
            }
        }
        offset += 8;
        i += 1;
    }
    if (archive->textureObjects != 0) {
        av_load_free_func(archive->textureObjects);
    }
    if (!(archive->flags & 1)) {
        av_load_free_func(archive);
    }
}

struct AvFindEntry {
    void *model;
    void *name;
};

struct AvFindArchive {
    s32 count;
    u8 pad_4[4];
    struct AvFindEntry *entries;
};

void *av_load_find_model(struct AvFindArchive *archive, const char *name) {
    u32 offset;
    s32 i;
    struct AvFindEntry *entry;

    i = 0;
    offset = 0;
    while (i < archive->count) {
        entry = (struct AvFindEntry *)((u8 *)archive->entries + offset);
        if (strstr((const char *)entry->name, name) != 0) {
            return entry->model;
        }
        offset += 8;
        i += 1;
    }
    return 0;
}

struct AvTextureRemap {
    u16 key;
    u16 value;
};

struct AvExternalLayer {
    u32 flags;
    u16 index;
    u16 pad_06;
    u32 object;
    u8 pad_0C[0x14];
};

struct AvExternalModel {
    u8 pad_00[0x18];
    u16 textureCount;
    u8 pad_1A[0xA];
    u32 textureObjects;
};

struct AvExternalArchive {
    s32 count;
    u8 pad_04[4];
    struct AvExternalModel **entries;
};

struct AvExternalTextureList {
    u8 pad_00[4];
    uintptr_t entries;
};

void av_load_init_external_textures(struct AvExternalArchive *archive, struct AvExternalTextureList *textures,
                 struct AvTextureRemap *remap) {
    struct AvExternalLayer *child;
    s32 inner;
    s32 offset;
    s32 i;
    s32 j;
    struct AvExternalModel *entry;
    struct AvTextureRemap *p;
    s32 idx;
    u16 v;

    i = 0;
    offset = 0;
    while (i < archive->count) {
        entry = *(struct AvExternalModel **)((u8 *)archive->entries + offset);
        if (entry != 0) {
            child = (struct AvExternalLayer *)((u8 *)entry + 0x40);
            j = 0;
            inner = 0;
            while (j < entry->textureCount) {
                if (child->flags & 0x200000) {
                    v = child->index;
                    p = remap;
                    idx = 0;
                    while (p->key != 0xFFFF) {
                        if (v == p->key) {
                            v = remap[idx].value;
                            break;
                        }
                        p++;
                        idx++;
                    }
                    child->object = entry->textureObjects + inner;
                    av_load_init_tex_obj((AvTexture *)child, (AvTextureFileEntry *)(textures->entries + (v << 4)),
                                (AvLoadedTextureList *)textures);
                }
                child++;
                inner += 0x20;
                j++;
            }
        }
        offset += 8;
        i++;
    }
}

struct AvLayerModel {
    u8 pad_0[0x18];
    u16 textureCount;
};

struct AvLayerArchive {
    s32 count;
    u8 pad_4[0x4];
    struct AvLayerModel **entries;
};

void av_load_init_archive_textures(struct AvLayerArchive *archive, void *textures) {
    u8 *child;
    s32 offset;
    s32 i;
    s32 j;
    struct AvLayerModel *entry;

    i = 0;
    offset = 0;
    while (i < archive->count) {
        entry = *(struct AvLayerModel **)((u8 *)archive->entries + offset);
        if (entry != 0) {
            child = (u8 *)entry + 0x40;
            j = 0;
            while (j < entry->textureCount) {
                av_support_init_layer_texture(child, textures);
                child += 0x20;
                j++;
            }
        }
        offset += 8;
        i++;
    }
}

struct AvTextureDataEntry { u32 imageOffset; u8 pad_4[0xC]; };
struct AvTextureDataFile {
    u8 pad_0[0x8];
    struct AvTextureDataEntry entries[1];
};

uintptr_t av_load_get_texture_data(struct AvTextureDataFile *file, u32 index) {
    return ((uintptr_t)file + file->entries[index].imageOffset);
}

struct AvTextureList *av_load_texture_list(const char *path) {
    s32 size;
    struct AvTextureList *list;
    s32 *file;
    struct DVDFileInfo *handle;

    handle = av_load_get_handle_func();
    if (av_load_open_func(path, handle) == 0) {
        return NULL;
    }
    size = av_load_get_size_func(handle);
    list = av_load_alloc_func(((size + 0x1F) & 0xFFFFFFE0) + 0x20);
    if (list == NULL) {
        av_load_panic("alloc: tex:<%s> not enough memory.", path);
    }
    file = (void *)(((uintptr_t)list + 0x3F) & ~(uintptr_t)0x1F);
    av_load_read_func(handle, file, size, 0);
    av_load_close_func(handle);
    av_load_after_close_func(handle);
    list->count = *file;
    list->entries = file + 1;
    list->file = file;
    list->flags = 0;
    return list;
}

struct AvTextureList *av_load_texture_list_from_aram(u32 address, u32 size) {
    u32 rounded = (size + 31) & ~31;
    struct AvTextureList *list;
    s32 *file;

    list = av_load_alloc_func(rounded + 32);
    if (list == NULL) {
        av_load_panic("alloc: tex:<%s> not enough memory.", "from ARAM");
    }
    file = (s32 *)(((uintptr_t)list + 63) & ~31);
    DCInvalidateRange(file, rounded);
    while (ARGetDMAStatus() != 0) {
    }
    ARStartDMA(1, (uintptr_t)file, address, size);
    while (ARGetDMAStatus() != 0) {
    }
    list->count = *file;
    list->entries = file + 1;
    list->file = file;
    list->flags = 0;
    return list;
}

struct AvTextureList *av_load_texture_list_from_memory(s32 *file, struct AvTextureList *list) {
    s32 allocated = 0;

    if (list == NULL) {
        list = av_load_alloc_func(0x20);
        if (list == NULL) {
            av_load_panic("alloc: tex:<%s> not enough memory.", "from MEMORY");
        }
        allocated = 1;
    }
    list->count = *file;
    list->entries = file + 1;
    list->file = file;
    if (!allocated) {
        list->flags = AV_TEXTURE_LIST_CALLER_STORAGE;
    } else {
        list->flags = 0;
    }
    return list;
}

/* LOST CODE (docs/LOST_CODE.md): STRIPPED-FUNCTION STAND-IN, not original code. It keeps 0.0f and the unsigned
 * conversion constant first in the literal pool. */
GXTexObj *av_load_create_tex_objs(struct AvTextureList *list) {
    AvTextureFileEntry *tex = list->entries;
    GXTexObj *objs = av_load_alloc_func(list->count * sizeof(GXTexObj));
    u8 max_lod;
    s32 i;

    for (i = 0; i < list->count; i++, tex++) {
        max_lod = av_load_calc_max_lod(tex->width, tex->height);
        if (max_lod == 0xFF) {
            max_lod = 0;
        }
        GXInitTexObj(&objs[i], (u8 *)list->file + tex->imageOffset, tex->width, tex->height, tex->flags & 0x1F, 1, 1,
                     max_lod != 0);
        GXInitTexObjLOD(&objs[i], max_lod != 0 ? 5 : 3, 1, 0.0f, max_lod, 0.0f, 0, 1, 0);
    }
    return objs;
}

void av_load_free_texture_list(struct AvTextureList *list) {
    if ((list->flags & AV_TEXTURE_LIST_CALLER_STORAGE) == 0) {
        av_load_free_func(list);
    }
}

void av_load_panic(const char *format, const char *name) {
    char buf[1024];
    sprintf(buf, format, name);
    OSPanic("avload.c", 498, buf);
}

void *av_load_alloc(u32 size) {
    return av_load_alloc_func(size);
}

u32 av_load_calc_max_lod(u32 width, u32 height) {
    s32 i;
    s32 width_bit_count;
    s32 height_bit_count;
    s32 v;
    s32 n;
    height_bit_count = 0;
    width_bit_count = 0;
    for (i = 0; i < 10; i++) {
        if ((width & (1u << i)) != 0) {
            width_bit_count++;
        }
        if ((height & (1u << i)) != 0) {
            height_bit_count++;
        }
    }
    v = width;
    if (width_bit_count > 1 || height_bit_count > 1) {
        return -1;
    }
    if (v > (s32)height) {
        v = height;
    }
    n = 0;
    while (v > 4) {
        v = (v >> 1);
        n++;
    }
    return n;
}

/* av_load_calc_max_lod: MWCC inlines it here; -1 when a side is not a power of two */
static inline u32 mip_count(int w, int h) {
    s32 i;
    s32 width_bit_count;
    s32 height_bit_count;
    s32 n;

    width_bit_count = height_bit_count = 0;
    for (i = 0; i < 10; i++) {
        if ((w & (1 << i)) != 0) {
            width_bit_count++;
        }
        if ((h & (1 << i)) != 0) {
            height_bit_count++;
        }
    }
    if (width_bit_count > 1 || height_bit_count > 1) {
        return -1;
    }
    if (w > h) {
        w = h;
    }
    n = 0;
    while (w > 4) {
        w >>= 1;
        n++;
    }
    return n;
}

void av_load_init_tex_obj(AvTexture *layer, AvTextureFileEntry *tex, AvLoadedTextureList *list) {
    u8 max_lod;
    u8 *image;
    s32 wrap_s;
    s32 wrap_t;
    u8 lod;
    s32 format;
    s32 min_filter;
    s32 mag_filter;

    image = list->file + tex->imageOffset;
    if (tex->flags & 0x100) {
        OSReport("invalid texture!\n");
        layer->object = NULL;
        return;
    }
    switch ((layer->flags >> 2) & 3) {
    case 2:
        wrap_s = 2;
        break;
    case 1:
        wrap_s = 1;
        break;
    default:
        wrap_s = 0;
        break;
    }
    switch ((layer->flags >> 4) & 3) {
    case 2:
        wrap_t = 2;
        break;
    case 1:
        wrap_t = 1;
        break;
    default:
        wrap_t = 0;
        break;
    }
    max_lod = (layer->flags >> 7) & 0xF;
    lod = mip_count(tex->width, tex->height);
    if (lod == 0xFF) {
        if (wrap_t != 0 || wrap_s != 0) {
            OSReport("Warning: texture init : %dx%d texture not support repeat or mirror.\n", tex->width, tex->height);
        }
        wrap_s = 0;
        wrap_t = 0;
        max_lod = 0;
    } else if (max_lod == 15 || lod < max_lod) {
        max_lod = lod;
    }
    /* retail compares the zero-extended u16 with -1 (lhz; cmpwi), as written here */
    if (tex->maxLod != -1 && tex->maxLod < max_lod) {
        max_lod = tex->maxLod;
    }
    format = tex->flags & 0x1F;
    switch (format) {
    case 0:
    case 14:
        if (max_lod != 0) {
            max_lod--;
        }
        break;
    }
    GXInitTexObj(layer->object, image, tex->width, tex->height, format, wrap_s, wrap_t, max_lod != 0);
    layer->image = image;
    if (layer->flags & 0x800) {
        mag_filter = 0;
        if (max_lod != 0) {
            min_filter = 4;
        } else {
            min_filter = 2;
        }
    } else {
        mag_filter = 1;
        if (max_lod != 0) {
            min_filter = 5;
        } else {
            min_filter = 3;
        }
    }
    GXInitTexObjLOD(layer->object, min_filter, mag_filter, 0.0f, max_lod, layer->lodBias / 10.0f, 0,
                    (layer->flags >> 6) & 1, layer->maxAniso);
}
