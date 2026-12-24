#ifndef REL_MAIN_REL_GET_LINE_API_H
#define REL_MAIN_REL_GET_LINE_API_H

#include "types.h"

/* rel/main_rel/get_line.c */
void get_line_clear(void);
u32 get_line_get_cur_frame(void *out_pos, void *out_up, u32 *out_forward, void *out_half_height);

#endif
