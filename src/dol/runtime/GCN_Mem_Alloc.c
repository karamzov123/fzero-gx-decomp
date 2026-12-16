/* Metrowerks runtime: the C library's system allocator on the Dolphin OS heap. The first call creates the
   default heap from the whole arena. */
#include "types.h"

extern volatile int lbl_801A6410; /* __OSCurrHeap, defined volatile in dol/os/heap.c */

extern void OSReport(const char *, ...);
extern void *OSGetArenaLo(void);
extern void *OSGetArenaHi(void);
extern void OSSetArenaLo(void *);
extern void *OSInitAlloc(void *, void *, int);
extern int OSCreateHeap(void *, void *);
extern int OSSetCurrentHeap(int);
extern void *OSAllocFromHeap(int, u32);
extern void OSFreeToHeap(int, void *);

static void InitDefaultHeap(void) {
    void *arenaLo;
    void *arenaHi;

    OSReport("GCN_Mem_Alloc.c : InitDefaultHeap. No Heap Available\n");
    OSReport("Metrowerks CW runtime library initializing default heap\n");
    arenaLo = OSGetArenaLo();
    arenaHi = OSGetArenaHi();
    arenaLo = OSInitAlloc(arenaLo, arenaHi, 1);
    OSSetArenaLo(arenaLo);
    arenaLo = (void *)(((u32)arenaLo + 0x1F) & ~0x1F);
    arenaHi = (void *)((u32)arenaHi & ~0x1F);
    OSSetCurrentHeap(OSCreateHeap(arenaLo, arenaHi));
    OSSetArenaLo(arenaLo = arenaHi);
}

void *__sys_alloc(u32 size) {
    if (lbl_801A6410 == -1) {
        InitDefaultHeap();
    }
    return OSAllocFromHeap(lbl_801A6410, size);
}

void __sys_free(void *block) {
    if (lbl_801A6410 == -1) {
        InitDefaultHeap();
    }
    OSFreeToHeap(lbl_801A6410, block);
}
