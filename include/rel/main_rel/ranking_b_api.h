#ifndef REL_MAIN_REL_RANKING_B_API_H
#define REL_MAIN_REL_RANKING_B_API_H

#include "types.h"

/* rel/main_rel/ranking_b.c */
f32 StaffRollInit(u32 style, u32 roll_index, f32 speed);
void StaffRollMain(void *context);
void StaffRollDisp(void *context);
s32 StaffRollIsActive(void);
s32 StaffRollIsFinished(void);
void StaffRollStop(void);

#endif
