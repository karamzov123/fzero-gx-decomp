#ifndef REL_MAIN_REL_RESET_API_H
#define REL_MAIN_REL_RESET_API_H

#include "types.h"

/* rel/main_rel/reset.c */
void reset_exec(void);
void reset_check(u16 *data);
void reset_force(void);
s32 reset_is_requested(void);

#endif
