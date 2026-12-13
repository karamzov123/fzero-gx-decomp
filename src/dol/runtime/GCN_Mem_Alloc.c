#include "types.h"

extern s32 lbl_801A6410;

extern void OSReport(const char *, ...);
extern u32 OSGetArenaLo(void);
extern u32 OSGetArenaHi(void);
extern u32 OSInitAlloc(u32, u32, u32);
extern void OSSetArenaLo(u32);
extern void OSCreateHeap(u32, u32);
extern void OSSetCurrentHeap(void);
extern void OSFreeToHeap(u32, u32);

extern u32 OSAllocFromHeap(u32, u32);

void fn_80079EF0(u32 arg);
void fn_80079FA8(u32 arg0);

void fn_80079FA8(u32 arg0) {
    s32 status;
    u32 v0;
    struct { u32 value; } v1;
    u32 v2;

    status = lbl_801A6410;
    if (status == -1) {
        OSReport("GCN_Mem_Alloc.c : InitDefaultHeap. No Heap Available\n");
        OSReport("Metrowerks CW runtime library initializing default heap\n");
        v0 = OSGetArenaLo();
        v1.value = OSGetArenaHi();
        v0 = OSInitAlloc(v0, v1.value, 1);
        OSSetArenaLo(v0);
        v2 = v1.value & ~0x1F;
        v0 = (v0 + 0x1F) & ~0x1F;
        OSCreateHeap(v0, v2);
        OSSetCurrentHeap();
        OSSetArenaLo(v2);
    }
    OSAllocFromHeap(lbl_801A6410, arg0);
}

void fn_80079EF0(u32 arg) {
    u32 lo;
    struct { u32 value; } hi;
    u32 masked;

    if (lbl_801A6410 == -1) {
        OSReport("GCN_Mem_Alloc.c : InitDefaultHeap. No Heap Available\n");
        OSReport("Metrowerks CW runtime library initializing default heap\n");
        lo = OSGetArenaLo();
        hi.value = OSGetArenaHi();
        lo = OSInitAlloc(lo, hi.value, 1);
        OSSetArenaLo(lo);
        lo = (lo + 0x1f) & ~0x1fu;
        masked = hi.value & ~0x1fu;
        OSCreateHeap(lo, masked);
        OSSetCurrentHeap();
        OSSetArenaLo(masked);
    }
    OSFreeToHeap(lbl_801A6410, arg);
}
