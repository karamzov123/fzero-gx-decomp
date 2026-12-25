#include "dolphin/gx/GXInternal.h"
#include "dolphin/os/OSInternal.h"
#include "dol/av.h"
#include "types.h"
#include "game/load_handle.h"
#include "rel/main_rel/load_api.h"
#include "rel/main_rel/som_api.h"
#include "dolphin/gx/GXFunc.h"
#include "dolphin/os/OSArena.h"
#include "dolphin/os/OSCache.h"
#include "msl/string.h"
#include "dolphin/os/OSError.h"
#include "rel/main_rel/heap.h"
#include "version.h"
#include "ppc_intrinsics.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/bitmap.h"

#include "game/game_main.h"
#include "rel/main_rel/sprite_api.h"
extern u8 bitmap_lz_header[32];
uintptr_t bitmap_stored_images;
u8 bitmap_image_name_buf[52];
extern char bitmap_str_lz[4];
extern const char **bitmap_image_names[188];
extern u16 *bitmap_image_ids[188];

s32 bitmap_load_common(BitmapResource *record, s32 heap_id, s32 to_arena, s32 allocate);
void bitmap_free_common(s32 index, s32 keep_heap);
void bitmap_create_heap(int index);
void bitmap_destroy_heap(s32 index);
void *bitmap_get_image_info(u32 value);
void bitmap_post_load_noop(void);

u8 bitmap_lz_header[32] __attribute__((aligned(32)));

u8 bitmap_str_bitmap_c[0x9] = "bitmap.c";
u8 bitmap_str_ctgr_is_wrong[0x19] = "Error! : ctgr is wrong.\n";
u8 bitmap_str_heap_id_is_wrong[0x1A] = "Error : heap_id is wrong.";
char bitmap_str_none[5] = "none";

/* Source line of the messages after bitmap_load_common: the PAL file is six lines longer there
   (four for the fallback lookup, two for the allocate guard in bitmap_load_common). */
#define BITMAP_LINE(usa) ((usa) + VERSION_SELECT(0, 6, 0))

typedef struct { u32 flags; u32 offset; u16 width; u16 height; } BitmapImageView;
s32 bitmap_load_common(BitmapResource *record, s32 heap_id, s32 to_arena, s32 allocate) {
    BitmapImageInfo *entry;
    LoadHandle info;
    BitmapImages *dst;
    u8 *hdr;
    void *arena;
    const char *name;
    u32 sizeA;
    u32 sizeB;
    u32 sizeC;
    u32 handle;
    u32 i;
    void *compressed_buffer;
    s32 len;
    intptr_t closed;
    av_frame_wait_draw_done();
    name = record->paths[main_language];
#if VERSION == VERSION_PAL
    /* PAL falls back to the first language's file when the selected one is missing. */
    if (load_open(name, &info) == 0) {
        name = record->paths[0];
        if (load_open(name, &info) == 0)
            return 0;
    }
#else
    if (load_open(name, &info) == 0)
        return 0;
#endif
    if (heap_id == 0)
        bitmap_heaps[heap_id].heap = __OSCurrHeap;
    handle = bitmap_heaps[heap_id].heap;
    len = strlen(name);
    if (len >= 3 && strncmp(&name[len - 3], bitmap_str_lz, 3) == 0) {
        if (load_read(&info, bitmap_lz_header, 0x20, 0) < 0)
            return 0;
        sizeA = (PPC_LWBRX(bitmap_lz_header, 0) + 0x27) & ~0x1F;
        sizeB = (PPC_LWBRX(bitmap_lz_header, 4) + 0x1F) & ~0x1F;
        if (allocate != 0) {
            if (to_arena != 0) {
                arena = OSGetArenaHi();
                dst = OSAllocFromArenaLo(sizeB + sizeof(*dst), 0x20);
                compressed_buffer = OSAllocFromArenaHi(sizeA, 0x20);
            } else
                dst = alloc_from_heap(handle, sizeB + sizeof(*dst), (const char *)bitmap_str_bitmap_c,
                                      VERSION_SELECT(0x12F, 307, 0x12F));
        } else
            dst = record->images;
        hdr = (u8 *)(((uintptr_t)(dst + 1) + 0x1F) & ~(uintptr_t)0x1F);
        if (to_arena != 0) {
            if (load_read(&info, compressed_buffer, sizeA, 0) < 0)
                return 0;
            closed = load_close(&info);
            if (closed == 0)
                return 0;
            som_decode_mem(compressed_buffer, hdr);
        } else if (som_decode_file_async(name, hdr) == 0)
            return 0;
        DCFlushRange(hdr, sizeB);
        if (to_arena != 0)
            OSSetArenaHi(arena);
    } else {
        sizeC = (load_get_size(&info) + 0x1F) & ~0x1F;
        if (allocate != 0) {
            if (to_arena != 0)
                dst = OSAllocFromArenaLo(sizeC + 0x20, 0x20);
            else
                dst = alloc_from_heap(handle, sizeC + 0x20, (const char *)bitmap_str_bitmap_c,
                                      VERSION_SELECT(0x156, 346, 0x156));
        } else
            dst = record->images;
        hdr = (u8 *)(((uintptr_t)(dst + 1) + 0x1F) & ~(uintptr_t)0x1F);
        load_read(&info, hdr, sizeC, 0);
        load_close(&info);
    }
#if VERSION == VERSION_PAL
    /* PAL rebuilds the texture header only when it allocated a new buffer. */
    if (allocate != 0) {
        dst->count = *(u32 *)hdr;
        dst->info = (BitmapImageInfo *)(hdr + 4);
        if (to_arena != 0)
            dst->textures = OSAllocFromArenaLo(dst->count << 5, 0x20);
        else
            dst->textures = alloc_from_heap(handle, dst->count << 5, (const char *)bitmap_str_bitmap_c, 365);
    }
#else
    dst->count = *(u32 *)hdr;
    dst->info = (BitmapImageInfo *)(hdr + 4);
    if (to_arena != 0)
        dst->textures = OSAllocFromArenaLo(dst->count << 5, 0x20);
    else
        dst->textures = alloc_from_heap(handle, dst->count << 5, (const char *)bitmap_str_bitmap_c, 0x168);
#endif
    for (i = 0; i < dst->count; i++) {
        u32 flags;
        u8 *data;
        entry = &dst->info[i];
        flags = entry->flags;
        data = hdr + entry->offset;
        if ((flags & 0x100) == 0 && entry->width != 0 && entry->height != 0)
            GXInitTexObj((GXTexObj *)dst->textures[i], data, entry->width, entry->height, (GXTexFmt)(flags & 0x1F),
                         GX_CLAMP, GX_CLAMP, 0);
    }
    GXInvalidateTexAll();
    record->heap = heap_id;
    record->loaded = 1;
    record->images = dst;
    bitmap_post_load_noop();
    return 1;
}

void bitmap_preload(s32 index) {
    s32 valid;

    if (index > 0xbb) {
        valid = 0;
    } else {
        valid = index >= 0;
    }
    if (valid == 0) {
        OSPanic((const char *)bitmap_str_bitmap_c, BITMAP_LINE(0x18c), (const char *)bitmap_str_ctgr_is_wrong);
    }
    load_queue_file(bitmap_records[index].paths[main_language], 1);
}

void bitmap_load_to_arena(s32 index) {
    BitmapResource *object;
    s32 valid;

    object = &bitmap_records[index];
    if (index > 0xbb) {
        valid = 0;
    } else {
        valid = index >= 0;
    }
    if (valid == 0) {
        OSPanic((const char *)bitmap_str_bitmap_c, BITMAP_LINE(0x1a8), (const char *)bitmap_str_ctgr_is_wrong);
    }
    if (object->loaded == 0) {
        bitmap_load_common(object, 0, 1, 1);
    }
}

void bitmap_load(s32 index) {
    BitmapResource *object;
    s32 valid;

    object = &bitmap_records[index];
    if (index > 0xbb) {
        valid = 0;
    } else {
        valid = index >= 0;
    }
    if (valid == 0) {
        OSPanic((const char *)bitmap_str_bitmap_c, BITMAP_LINE(0x1b5), (const char *)bitmap_str_ctgr_is_wrong);
    }
    if (object->loaded == 0) {
        bitmap_load_common(object, 0, 0, 1);
    }
}

void bitmap_load_to_heap(s32 index, s32 heap_id) {
    BitmapResource *entry;
    s32 valid;

    entry = &bitmap_records[index];
    if (index > 0xbb) {
        valid = 0;
    } else {
        valid = index >= 0;
    }
    if (valid == 0) {
        OSPanic((const char *)bitmap_str_bitmap_c, BITMAP_LINE(0x1c5), (const char *)bitmap_str_ctgr_is_wrong);
    }
    if (entry->loaded == 0) {
        if (heap_id == 0) {
            if (index > 0xbb) {
                valid = 0;
            } else {
                valid = index >= 0;
            }
            if (valid == 0) {
                OSPanic((const char *)bitmap_str_bitmap_c, BITMAP_LINE(0x1b5), (const char *)bitmap_str_ctgr_is_wrong);
            }
            if (entry->loaded == 0) {
                bitmap_load_common(entry, 0, 0, 1);
            }
        } else {
            bitmap_create_heap(heap_id);
            bitmap_load_common(entry, heap_id, 0, 1);
        }
    }
}

// Frees a bitmap, its heap stays.
void bitmap_free_keep_heap(int index) {
    bitmap_free_common(index, 1);
}

// Frees a bitmap and its heap.
void bitmap_free(int index) {
    bitmap_free_common(index, 0);
}

// Frees every bitmap that lies in the heap.
void bitmap_free_all_in_heap(int value) {
    s16 index;
    BitmapResource *entry;

    index = 1;
    entry = &bitmap_records[1];
    for (; index < 0xbc; index++, entry++) {
        if (entry->loaded != 0 && entry->heap == value) {
            bitmap_free_common(index, 1);
        }
    }
}

// Frees a bitmap and resets the sprites.
void bitmap_free_and_reset_sprites(int index) {
    bitmap_free_common(index, 0);
    sprite_init_objects();
    sprite_clear_buffer();
}

// Iterates texture records in a range, tearing down bitmap references and
// releasing dependent texture state.
void bitmap_free_common(s32 index, s32 keep_heap) {
    int found;
    s32 n;
    s16 i;
    s16 end;
    BitmapResource *record;

    av_frame_wait_draw_done();

    if (index == 0xbc) {
        i = 1;
        end = 0xbc;
    } else {
        s32 low;
        if (index >= 1) {
            low = index;
        } else {
            low = 1;
        }
        i = low;
        end = (index + 1);
    }

    record = &bitmap_records[i];

    while (i < end) {
        if (record->loaded != 0) {
            if (record->heap == 0) {
                alloc_free_to_heap(__OSCurrHeap, record->images->textures,
                          (char *)bitmap_str_bitmap_c, BITMAP_LINE(0x21e));
                alloc_free_to_heap(__OSCurrHeap, record->images,
                          (char *)bitmap_str_bitmap_c, BITMAP_LINE(0x21f));
                record->loaded = 0;
            } else {
                BitmapHeap *bitmap = &bitmap_heaps[record->heap];

                alloc_free_to_heap(bitmap->heap, record->images->textures,
                          (char *)bitmap_str_bitmap_c, BITMAP_LINE(0x223));
                alloc_free_to_heap(bitmap->heap, record->images,
                          (char *)bitmap_str_bitmap_c, BITMAP_LINE(0x224));
                record->loaded = 0;
                if (keep_heap == 0) {
                    found = 0;
                    for (n = 0; n < 0xbc; n++) {
                        BitmapResource *scan;
                        u8 sc;
                        u8 rc;

                        scan = &bitmap_records[n];
                        if (scan->loaded != 0) {
                            sc = scan->heap;
                            rc = record->heap;
                            if (sc == rc) {
                                found = 1;
                            }
                        }
                    }
                    if (found == 0) {
                        bitmap_destroy_heap(record->heap);
                    }
                }
            }
        }
        i++;
        record++;
    }
}

void bitmap_create_heap(int index) {
    BitmapHeap *obj = bitmap_heaps + index;
    int valid;
    if (index > 2) {
        valid = 0;
    } else {
        valid = index >= 0;
    }
    if (valid == 0) {
        OSPanic((const char *)bitmap_str_bitmap_c, BITMAP_LINE(0x248), (const char *)bitmap_str_heap_id_is_wrong);
    }
    if (obj->heap == -1) {
        obj->start = alloc_from_heap(__OSCurrHeap, obj->size, (const char *)bitmap_str_bitmap_c, BITMAP_LINE(0x250));
        obj->heap = OSCreateSubHeap(obj->start, (u8 *)obj->start + obj->size);
    }
}

// Releases a bitmap and invalidates dependent texture records.
void bitmap_destroy_heap(s32 index) {
    BitmapResource *texture_record;
    s16 texture_index;
    BitmapHeap *bitmap_heap;

    bitmap_heap = &bitmap_heaps[index];
    if (bitmap_heap->heap == -1) {
        return;
    }

    av_frame_wait_draw_done();
    texture_record = &bitmap_records[1];
    for (texture_index = 1; texture_index < 188; texture_index++, texture_record++) {
        if (texture_record->loaded != 0 && texture_record->heap == index) {
            bitmap_free_common(texture_index, 1);
        }
    }

    OSDestroyHeap(bitmap_heap->heap);
    alloc_free_to_heap(__OSCurrHeap, bitmap_heap->start,
              (char *)bitmap_str_bitmap_c, BITMAP_LINE(0x265));
    bitmap_heap->heap = -1;
}

s32 bitmap_is_loaded(s32 index) {
    return bitmap_records[index].loaded != 0;
}

void bitmap_store_images_ptr(u32 index) {
    bitmap_stored_images = (uintptr_t)bitmap_records[index].images;
}

// Copies the name of an image into a buffer, "none" when unknown.
void *bitmap_get_image_name(s32 index, s32 value) {
    s32 entry = 0;

    while (((s16 **)bitmap_image_ids)[index][entry] != -1) {
        if (((s16 **)bitmap_image_ids)[index][entry] == value) {
            strcpy((char *)bitmap_image_name_buf,
                        bitmap_image_names[index][entry]);
            return bitmap_image_name_buf;
        }
        entry++;
    }

    strcpy((char *)bitmap_image_name_buf, bitmap_str_none);
    return bitmap_image_name_buf;
}

// Return the width of an image, 8 when it is not loaded.
u16 bitmap_get_image_width(u32 image) {
    BitmapImageView *bitmap = bitmap_get_image_info(image);

    if (bitmap != 0) {
        return bitmap->width;
    }

    return 8;
}

// Return the height of an image, 8 when it is not loaded.
u16 bitmap_get_image_height(u32 value) {
    BitmapImageView *bitmap = bitmap_get_image_info(value);

    if (bitmap != 0) {
        return bitmap->height;
    }
    return 8;
}

// Return the bitmap entry flags for the slot identified by value.
s32 bitmap_get_image_format(u32 value) {
    u32 *bitmap = bitmap_get_image_info(value);

    if (bitmap != 0) {
        return *(u32 *)bitmap & 0x1F;
    }
    return 0;
}

// Look up the bitmap data for the table and slot encoded in value.
void *bitmap_get_image_info(u32 value) {
    u32 table_index = (value >> 8) & 0xffff;
    u32 slot_index = value & 0xff;
    BitmapResource *entry = &bitmap_records[table_index];

    if (entry != 0 && entry->loaded == 1 && entry->images != 0) {
        return &entry->images->info[(u8)slot_index];
    }
    return 0;
}

void bitmap_post_load_noop(void) {
}

void bitmap_reload_all(void) {
    BitmapResource *obj;
    int i;

    obj = &bitmap_records[1];
    for (i = 1; i < 0xBC; i++) {
        if (obj->loaded != 0) {
            bitmap_load_common(obj, obj->heap, 0, 0);
        }
        obj++;
    }
}
