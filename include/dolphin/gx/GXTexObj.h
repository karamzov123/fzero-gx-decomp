#ifndef DOLPHIN_GX_GXTEXOBJ_H
#define DOLPHIN_GX_GXTEXOBJ_H

#include "types.h"

/* A texture object. Callers allocate it; GXTexture.c gives the words their meaning. */
typedef struct _GXTexObj {
    u32 texture_filter;
    u32 texture_lod;
    u32 texture_size;
    u32 texture_address;
    u32 user_data;
    u32 texture_format;
    u32 tlut_name;
    u16 texture_tile_count;
    u8 texture_tile_type;
    u8 texture_flags;
} GXTexObj;

#endif
