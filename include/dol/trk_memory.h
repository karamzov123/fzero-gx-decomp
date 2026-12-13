#ifndef DOL_TRK_MEMORY_H
#define DOL_TRK_MEMORY_H

#include "types.h"

/* MetroTRK's .init memory wrappers (TRK_memset and TRK_memcpy). */
void *TRK_memset(void *dst, int value, size_t size);
void *TRK_memcpy(void *dst, const void *src, size_t size);
void TRK_fill_mem(void *dst, int value, size_t size);

#endif
