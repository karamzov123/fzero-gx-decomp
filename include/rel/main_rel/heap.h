#ifndef REL_MAIN_REL_HEAP_H
#define REL_MAIN_REL_HEAP_H

#include "types.h"
#include "dolphin/os/OSAlloc.h"

/* main.rel's checked allocator (alloc.c): OSAllocFromHeap/OSFreeToHeap with the caller's file and line for the
   failure report; alloc_zeroed_from_heap also clears the block. */
void *alloc_from_heap(OSHeapHandle heap, u32 size, const char *file, int line);
void *alloc_zeroed_from_heap(OSHeapHandle heap, u32 size, const char *file, int line);
void alloc_free_to_heap(OSHeapHandle heap, void *allocation, const char *file, int line);
int fade_is_active(void);

#endif
