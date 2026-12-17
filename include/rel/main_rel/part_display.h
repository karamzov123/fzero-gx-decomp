#ifndef REL_MAIN_REL_PART_DISPLAY_H
#define REL_MAIN_REL_PART_DISPLAY_H

#include "types.h"

/* The body supplies the cockpit and booster attachment points. */
void fn_1_14DE80(void *parts, void **cockpit, void **booster, s16 index, f32 alpha);
void fn_1_14DEA4(void *parts, void **cockpit, void **booster, s16 index, f32 alpha);
void fn_1_14E054(void *parts, void *origin, s16 index, f32 alpha);
void fn_1_14E078(void *parts, void *origin, s16 index, f32 alpha);
void fn_1_14E198(void *parts, void *origin, s16 index, f32 alpha);
void fn_1_14E1BC(void *parts, void *origin, s16 index, f32 alpha);

/* The table number selects body, cockpit or booster parts. */
s16 fn_1_128B00(s16 table);
s16 fn_1_14D670(void);
s16 fn_1_14F118(s16 value, s16 table);
s16 fn_1_14F270(s16 wanted, s16 table, u32 mask);

/* A stock colour of a part (bg_aur_b.c). The column is a colour variation (0 to 3) plus the index
 * of the colour inside the part. fn_1_12B4EC, fn_10_75D4 and pilotpoint's fn_14_2590 pass that sum
 * for a random variation.
 * REVIEW NOTE: sites that take the first variation write PART_COLOR_FIRST + j. That sum is
 * inferred: retail extends the column at these calls as it does at the sums (extsh), and a plain
 * s16 j gives mr under this prototype (one row in each function). */
#define PART_COLOR_FIRST 0
u32 fn_1_151BE8(s16 part, s16 column);

#endif
