#ifndef REL_MAIN_REL_BITMAP_RESOURCE_H
#define REL_MAIN_REL_BITMAP_RESOURCE_H

#include "types.h"

/* One of the three bitmap heaps, bitmap_heaps. heap is -1 until bitmap_create_heap creates it. */
typedef struct BitmapHeap {
    s32 heap;
    void *start;
    u32 size;
} BitmapHeap;

extern BitmapHeap bitmap_heaps[3];

/* Bitmap resource table bitmap_records[188], 0x28 bytes each.
 * Retail data gives each record seven archive paths selected by the language
 * index main_language. The loader bitmap_load_common records the heap index (an entry of
 * the three-heap table bitmap_heaps) and the image set: 0x10-byte texture
 * headers plus 0x20-byte texture objects initialized with GXInitTexObj. */
typedef struct BitmapImageInfo {
    u32 flags;
    u32 offset;
    u16 width;
    u16 height;
    u32 unread_word;
} BitmapImageInfo;

typedef struct BitmapImages {
    u32 count;
    BitmapImageInfo *info;
    u32 unused_word;
    u32 (*textures)[8];
} BitmapImages;

typedef struct BitmapResource {
    s32 loaded;
    char *paths[7];
    BitmapImages *images;
    u8 heap;
    u8 pad_25[3];
} BitmapResource;

extern BitmapResource bitmap_records[188];

#endif
