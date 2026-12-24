#ifndef GAME_CUSTOMIZE_EMBLEM_TYPES_H
#define GAME_CUSTOMIZE_EMBLEM_TYPES_H

#include "types.h"
#include "dolphin/gx/GXStruct.h"

/* one saved canvas of the undo ring (emblem_maker_undo_entries) */
typedef struct EmblemEntry {
    u32 flags;
    u8 tool;
    u8 pad_5;
    u8 x;
    u8 y;
    GXColor color;
    u32 restore_skip_gate;
    u32 cleared_word;
    u8 *canvas;
} EmblemEntry;

#endif
