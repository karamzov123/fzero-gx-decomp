#ifndef GAME_MAIN_REL_BG_COMMON_TYPES_H
#define GAME_MAIN_REL_BG_COMMON_TYPES_H

#include "types.h"
#include "game/course_data.h"

typedef struct {
    CourseObject *frame_object;
    CourseObject *panel1_object;
    CourseObject *panel2_object;
    s16 countdown_frame;
} StartGateState;

#endif
