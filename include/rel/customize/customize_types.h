#ifndef REL_CUSTOMIZE_CUSTOMIZE_TYPES_H
#define REL_CUSTOMIZE_CUSTOMIZE_TYPES_H

/* Types shared by customize.c and toolkit_b.c. Hand-owned. */
#include "types.h"
#include "game/machine_record.h"

typedef struct {
    s16 count;
    s16 items[26];
} CustomizeChoices;

/* the part selection panel */
typedef struct {
    MachinePart parts[3];
    s16 category;
    s16 variants[3];
    CustomizeChoices choices[3];
    s16 index;
    s16 scroll;
    s16 sel[3];
    s16 channel;
    s16 car;
} CustomizePanel;

/* one item shop entry of any kind, filled by game_progress_get_item */
typedef struct {
    s16 id;
    s16 kind;
    s16 cost;
    s16 content_id;
    s16 ghost_course_id;
} CustomizeShopItem;

/* one cell of the 7x7 machine select grid */
typedef struct {
    s16 id;
    u16 pad_2;
    u32 flags;
} CustomizeGridCell;

#endif
