#ifndef DOLPHIN_OS_OSALLOC_H
#define DOLPHIN_OS_OSALLOC_H

/* Dolphin SDK OS heap allocator. Names and types follow zeldaret/tp (CC0,
   libs/dolphin/include/dolphin/os/OSAlloc.h, state/sdkimports/licenses/tp.txt); defined in dol/os/heap.c. */
#include "types.h"

typedef int OSHeapHandle;

extern volatile OSHeapHandle __OSCurrHeap;

#endif
