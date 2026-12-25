#ifndef REL_MAIN_REL_MOTASGLIST_API_H
#define REL_MAIN_REL_MOTASGLIST_API_H

#include "game/motion_list.h"
#include "types.h"

typedef struct MotaFile {
    u8 unused_00[4];
    u16 motion_count;
    u8 group_count;
    u8 unused_byte;
    u32 motions;
    u32 key_ranges;
    u16 key_count;
    u16 unused_12;
    u32 keys;
    u32 copied_18;
    u32 names;
    u8 character;
    u8 slot_count;
    u16 flags;
    u32 groups;
} MotaFile;

MotaList *motasglist_create(MotaFile *file);

#endif
