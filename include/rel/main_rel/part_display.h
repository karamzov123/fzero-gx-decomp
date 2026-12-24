#ifndef REL_MAIN_REL_PART_DISPLAY_H
#define REL_MAIN_REL_PART_DISPLAY_H

#include "types.h"
#include "game/main_rel/parts.h"

/* The table number selects body, cockpit or booster parts. */
s16 ax_get_default_part_or_car(s16 table);
s16 car_get_random_non_default(void);
s16 parts_get_index_in_kind(s16 part, s16 kind);
s16 parts_get_flagged_part_of_kind(s16 index, s16 kind, u32 mask);

/* A stock colour of a part (bg_aur_b.c). The column is a colour variation (0 to 3) plus the index
 * of the colour inside the part. sels_set_default_part_colors, sel_magcard_data_init and pilotpoint's pilotpoint_init_offers pass that sum
 * for a random variation.
 * REVIEW NOTE: sites that take the first variation write PART_COLOR_FIRST + j. That sum is
 * inferred: retail extends the column at these calls as it does at the sums (extsh), and a plain
 * s16 j gives mr under this prototype (one row in each function). */
#define PART_COLOR_FIRST 0
u32 parts_get_default_color(s16 part, s16 column);

#endif
