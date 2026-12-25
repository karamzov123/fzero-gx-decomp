#ifndef GAME_CAR_MAP_H
#define GAME_CAR_MAP_H

#include "types.h"

/* A cell of a machine selection grid: the 6 x 19 grid of the race select screens (sel_car_map) and the 7 x 7 grid of the
 * customize shop (customize_car_map_cells). bg_aur_b.c fills the grids and moves the cursors over them. */
typedef struct CarMapCell {
    s16 id; /* machine, -1 for an empty cell */
    u32 flags;
} CarMapCell; /* 0x8 */

/* CarMapCell.flags */
#define CELL_UNAVAILABLE 0x80000000
#define CELL_LOCKED 0x40000000        /* not drawn, the cursor skips it */
#define CELL_CUSTOM 0x20000000        /* shows a machine record, not a machine */
#define CELL_OWNED 0x8000000           /* the shop: already bought */
#define CELL_PLAYER_MACHINE 0x10000000 /* a machine that a player brought: half as large, drawn although it is locked */

#endif
