#ifndef DOLPHIN_OS_OSALLOC_H
#define DOLPHIN_OS_OSALLOC_H

/* Dolphin SDK OS heap allocator. Names and types follow zeldaret/tp (CC0,
   libs/dolphin/include/dolphin/os/OSAlloc.h, state/sdkimports/licenses/tp.txt); defined in dol/os/heap.c. */
#include "types.h"

typedef int OSHeapHandle;

extern volatile OSHeapHandle __OSCurrHeap;

void *OSInitAlloc(void *arenaStart, void *arenaEnd, int maxHeaps);
OSHeapHandle OSCreateHeap(void *start, void *end);
void OSDestroyHeap(OSHeapHandle heap);
OSHeapHandle OSSetCurrentHeap(OSHeapHandle heap);
void *OSAllocFromHeap(OSHeapHandle heap, u32 size);
void OSFreeToHeap(OSHeapHandle heap, void *ptr);
long OSResizeAllocFileLine(void *ptr, u32 size, const char *file, int line);
long OSCheckHeap(OSHeapHandle heap);

#endif
