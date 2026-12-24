#ifndef DOLPHIN_OS_OSCACHE_H
#define DOLPHIN_OS_OSCACHE_H
#include "types.h"
#include <dolphin/types.h>

void DCInvalidateRange(void* addr, u32 nBytes);
void DCFlushRange(void* addr, u32 nBytes);
void DCFlushRangeNoSync(void* addr, u32 nBytes);
void ICInvalidateRange(void* addr, u32 nBytes);
void LCLoadBlocks(void* dest, void* src, u32 nBlocks);
/* dol/os/OSCache.c */
void DCStoreRange(void *addr, u32 nBytes);
void ICFlashInvalidate(void);
void LCEnable(void);
void LCDisable(void);
void LCStoreBlocks(void *destAddr, void *srcTag, u32 numBlocks);

#endif
