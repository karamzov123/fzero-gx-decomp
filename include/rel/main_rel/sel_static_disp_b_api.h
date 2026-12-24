#ifndef REL_MAIN_REL_SEL_STATIC_DISP_B_API_H
#define REL_MAIN_REL_SEL_STATIC_DISP_B_API_H

#include "types.h"

/* rel/main_rel/sel_static_disp_b.c */
void result_draw_list(s32 list_kind, u8 *course);
void result_draw_title(s32 list_kind, u32 index);
u32 result_get_rank(s32 index);

#endif
