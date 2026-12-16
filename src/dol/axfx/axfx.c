#include "types.h"
#include "dolphin/os/OSAlloc.h"

static void *__AXFXAllocFunction(u32 size) {
    return OSAllocFromHeap(__OSCurrHeap, size);
}

static void __AXFXFreeFunction(void *ptr) {
    OSFreeToHeap(__OSCurrHeap, ptr);
}

void *(*__AXFXAlloc)(u32) = __AXFXAllocFunction;
void (*__AXFXFree)(void *) = __AXFXFreeFunction;

void AXFXSetHooks(void *(*alloc)(u32), void (*free)(void *)) {
    __AXFXAlloc = alloc;
    __AXFXFree = free;
}
