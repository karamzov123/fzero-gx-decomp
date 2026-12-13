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

#endif
