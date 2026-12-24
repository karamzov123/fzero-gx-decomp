#ifndef REL_MAIN_REL_MODE_API_H
#define REL_MAIN_REL_MODE_API_H

#include "types.h"

void mode_init(void);
void mode_update(void);
void mode_set_draw_before_exit(u32 enable);
void mode_submode_error_init(void);
void mode_submode_noop_main(void);
void mode_submode_noop_exit(void);

#endif
