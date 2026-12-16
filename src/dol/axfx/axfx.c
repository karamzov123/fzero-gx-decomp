#include "types.h"
#include "dolphin/os/OSAlloc.h"

extern u32 OSAllocFromHeap(u32, u32);
extern void OSFreeToHeap(u32, u32);

static u32 __AXFXAllocFunction(u32 arg0) {
    return OSAllocFromHeap(__OSCurrHeap, arg0);
}

static void __AXFXFreeFunction(u32 arg) {
    OSFreeToHeap(__OSCurrHeap, arg);
}

u32 (*__AXFXAlloc)(u32) = __AXFXAllocFunction;
void (*__AXFXFree)(u32) = __AXFXFreeFunction;

void AXFXSetHooks(u32 (*arg0)(u32), void (*arg1)(u32)) {
    __AXFXAlloc = arg0;
    __AXFXFree = arg1;
}
