#ifndef MAIN_REL_CREDIT_LINE_H
#define MAIN_REL_CREDIT_LINE_H

#include "types.h"

/* One line of a credit roll. StaffRollDispScroll and StaffRollDispPage read the rolls through
   lbl_1_data_4C788 (Obj_1_bss_8F574_At0 in ranking_b.c, same layout). */
typedef struct {
    s16 unk_0;
    s16 unk_2;
    s16 unk_4;
    s16 unk_6;
    u32 unk_8;
    s16 unk_C;
    s16 unk_E;
    u32 unk_10;
    u32 color;
    char *text;
} CreditLine;

#endif
