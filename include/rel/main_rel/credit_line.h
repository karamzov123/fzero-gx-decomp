#ifndef MAIN_REL_CREDIT_LINE_H
#define MAIN_REL_CREDIT_LINE_H

#include "types.h"
#include "dolphin/gx/GXStruct.h"

/* One line of a credit roll. StaffRollDispScroll and StaffRollDispPage read the rolls through
   staff_rolls (Obj_1_bss_8F574_At0 in ranking_b.c, same layout). */
typedef struct {
    s16 start_or_gap;
    s16 duration;
    s16 x;
    s16 y;
    u32 align;
    s16 char_width;
    s16 char_height;
    u32 style;
    GXColor color;
    char *text;
} CreditLine;

#endif
