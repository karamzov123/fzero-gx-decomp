#ifndef DOL_MEM_UTIL_H
#define DOL_MEM_UTIL_H

/* Fast aligned memory copy/fill helpers defined in dol/render/render_util.c. */
#include "types.h"

void mem_util_copy(void *dst, const void *src, u32 size);
void mem_util_set(void *dest, int value, u32 size);

#endif
