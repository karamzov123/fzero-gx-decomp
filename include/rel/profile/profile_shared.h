#ifndef REL_PROFILE_SHARED_H
#define REL_PROFILE_SHARED_H

#include "types.h"
#include "rel/main_rel/task_manager.h"

typedef struct ProfileRect {
    s16 x;
    s16 y;
    s16 width;
    s16 height;
} ProfileRect;

typedef struct {
    char biographies[41][6][2048];
} ProfileBiographyBuffer;

extern ProfileRect profile_scissor_rect;
extern ProfileBiographyBuffer profile_bio_buffer;
extern TaskManager *profile_calc_event_manager;
extern TaskManager *profile_disp_event_manager;

#endif
