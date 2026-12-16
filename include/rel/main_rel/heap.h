#ifndef REL_MAIN_REL_HEAP_H
#define REL_MAIN_REL_HEAP_H

#include "types.h"
#include "dolphin/os/OSAlloc.h"

/* main.rel's checked allocator (alloc.c): OSAllocFromHeap/OSFreeToHeap with the caller's file and line for the
   failure report; fn_1_4630 also clears the block. */
void *fn_1_45D0(OSHeapHandle heap, u32 size, const char *file, int line);
void *fn_1_4630(OSHeapHandle heap, u32 size, const char *file, int line);
void fn_1_46B4(OSHeapHandle heap, void *allocation, const char *file, int line);
int fn_1_4C10(void);

#endif
