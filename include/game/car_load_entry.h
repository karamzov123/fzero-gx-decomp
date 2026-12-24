#ifndef GAME_CAR_LOAD_ENTRY_H
#define GAME_CAR_LOAD_ENTRY_H

#include "types.h"
#include "game/main_rel/parts.h"

/* What car.c needs to load one car: which car, which levels of detail and colours, and the parts of a custom car.
 * car_init_load_entry fills it; the race, menu, story and ghost code keep arrays of it. */
typedef struct CarLoadEntry {
    /* 0x00 */ s16 index;      /* the slot the car is loaded into */
    /* 0x02 */ s16 car;        /* car id */
    /* 0x04 */ u32 lod_mask;   /* one bit per level of detail */
    /* 0x08 */ u8 color_mask;  /* one bit per colour variation */
    /* 0x0C */ u32 flags;      /* 0x100000 custom car, 0x4000000 separate archive, 0xF0000000 player ports */
    /* 0x10 */ PartSelection parts;
} CarLoadEntry; /* 0x20 */

#endif
