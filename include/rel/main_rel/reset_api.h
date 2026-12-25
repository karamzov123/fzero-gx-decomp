#ifndef REL_MAIN_REL_RESET_API_H
#define REL_MAIN_REL_RESET_API_H

#include "types.h"
#include "dolphin/pad.h"

/* rel/main_rel/reset.c */
void reset_exec(void);
void reset_check(PADStatus *pads);
void reset_force(void);
s32 reset_is_requested(void);

extern u8 mdlload_model_count;

#endif
