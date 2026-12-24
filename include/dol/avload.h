#ifndef DOL_AVLOAD_H
#define DOL_AVLOAD_H

#include "types.h"

void av_load_reset_file_funcs(void);
void av_load_reset_mem_funcs(void);
void *av_load_alloc(u32 size);
u32 av_load_calc_max_lod(u32 width, u32 height);

#endif
