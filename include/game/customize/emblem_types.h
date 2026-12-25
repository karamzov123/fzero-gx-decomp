#ifndef GAME_CUSTOMIZE_EMBLEM_TYPES_H
#define GAME_CUSTOMIZE_EMBLEM_TYPES_H

#include "types.h"
#include "dolphin/gx/GXStruct.h"

/* the requests of emblem_maker_undo_redo */
#define EMBLEM_REDO 0x40000000
#define EMBLEM_UNDO 0x80000000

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
