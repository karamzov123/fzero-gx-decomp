#ifndef GAME_CAR_COLOR_LIST_H
#define GAME_CAR_COLOR_LIST_H

#include "types.h"

/* One color of a machine's color list. An entry with the id -1 ends the list. */
typedef struct ColorEntry {
    s16 id;
    s16 unread_halfword;
    u32 unread_word;
    u32 color; /* 0xRRGGBBAA */
} ColorEntry;

/* Two lists per machine: entry `car` and entry `car + 41`. car.c defines them. */
extern ColorEntry *car_color_lists[82];

#endif
