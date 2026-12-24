#ifndef GAME_PART_INFO_H
#define GAME_PART_INFO_H

#include "types.h"

/* One custom machine part, as parts_get_info gives it. The sort functions of sel_static_disp_d.c and their names
 * (default, points, performance, weight) tell the fields. */
typedef struct PartInfo {
    s16 id;
    s16 kind;
    f32 weight; /* 0 in the tables; parts_get_info takes it from the part's figures */
    s16 grade;
    s16 cost;
    u32 flags;
} PartInfo;

void parts_get_info(s16 part, PartInfo *out);

#endif
