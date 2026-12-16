#ifndef DOL_MEM_UTIL_H
#define DOL_MEM_UTIL_H

/* Fast aligned memory copy/fill helpers defined in dol/render/render_util.c. */
#include "types.h"

void fn_80008BA8(void *dst, const void *src, u32 size);
void fn_80008BEC(void *dest, int value, u32 size);

#endif
