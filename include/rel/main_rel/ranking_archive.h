#ifndef REL_MAIN_REL_RANKING_ARCHIVE_H
#define REL_MAIN_REL_RANKING_ARCHIVE_H

#include "types.h"

/* Bitmap archives that ranking.c loads on demand: bitmap_caches[4], 0x3C each.
 * Data relocations give entries 1..3 an archive path ("/bmp/bmp_cardt.arc", ...)
 * and a -1-terminated id table. bitmap_cache_setup opens the archive and clears the id
 * ring; bitmap_cache_load, bitmap_cache_close and bitmap_cache_touch keep up to `limit` ids between
 * head and tail, both wrapping at 15. Words 0x30..0x38 keep observed roles only. */
typedef struct BitmapCache {
    char *path;
    s16 *ids;
    s16 queue[16];
    s16 head;
    s16 tail;
    u8 limit;
    u8 pad_2D[3];
    u32 default_heap_id;
    u32 heap_id;
    s32 locks_files;
} BitmapCache;

extern BitmapCache bitmap_caches[4];

#endif
