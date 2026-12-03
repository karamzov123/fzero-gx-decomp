#ifndef REL_PROFILE_DISPLAY_TASKS_H
#define REL_PROFILE_DISPLAY_TASKS_H

#include "types.h"

typedef struct {
    s32 display;
    s32 machine;
    s32 child[2];
} ProfileTaskIds;

extern ProfileTaskIds lbl_16_data_82B00;

#endif
