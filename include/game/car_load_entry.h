#ifndef GAME_CAR_LOAD_ENTRY_H
#define GAME_CAR_LOAD_ENTRY_H

#include "types.h"
#include "game/main_rel/parts.h"

/* CarLoadEntry.flags: the player whose machine it is; none for a rival. The other bits are CAR_FLAG_*. */
#define CAR_LOAD_PORT(port) (0x80000000 >> (port))
#define CAR_LOAD_PORTS 0xF0000000

/* What car.c needs to load one car: which car, which levels of detail and colours, and the parts of a custom car.
 * car_init_load_entry fills it; the race, menu, story and ghost code keep arrays of it. */
/* CarLoadEntry.color_mask: the texture files <car>_cv0 to 3, and <car>_sv0 to 3 for rivals and split screens */
#define CAR_COLOR_CV(n) (1 << (n))
#define CAR_COLOR_SV(n) (0x10 << (n))

typedef struct CarLoadEntry {
    /* 0x00 */ s16 index;      /* the slot the car is loaded into */
    /* 0x02 */ s16 car;        /* car id */
    /* 0x04 */ u32 lod_mask;   /* one bit per level of detail */
    /* 0x08 */ u8 color_mask;  /* one bit per colour variation */
    /* 0x0C */ u32 flags;      /* CAR_FLAG_COMMON_FILES, 0x4000000: separate archive, CAR_LOAD_PORTS */
    /* 0x10 */ PartSelection parts;
} CarLoadEntry; /* 0x20 */

#endif
