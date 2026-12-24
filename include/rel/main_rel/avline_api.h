#ifndef REL_MAIN_REL_AVLINE_API_H
#define REL_MAIN_REL_AVLINE_API_H

#include "game/main_rel/avline_types.h"
#include "types.h"

void avline_set_line_width(u8 line_width);
void avline_set_blend(s32 type, s32 src, s32 dst, s32 op);
void avline_init_pool(void);
void avline_free_pool(void);
void avline_reset_pool(void);
void avline_flush_buffered(void);
void avline_queue_seg_list(u16 n, AvVertex *src);

#endif
