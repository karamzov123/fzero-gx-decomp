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

extern ProfileRect lbl_16_bss_860C0;
extern ProfileBiographyBuffer lbl_16_bss_B0B8;
extern struct fn_1_3CF0_Mgr *lbl_16_bss_14C;
extern struct fn_1_3CF0_Mgr *lbl_16_bss_150;

#endif
