#include "types.h"

extern u32 fn_80008E34(u32, u32);
extern void fn_80008E5C(u32, u32);
extern u32 lbl_801A6410;

static u32 __AXFXAllocFunction(u32 arg0) {
    return fn_80008E34(lbl_801A6410, arg0);
}

static void __AXFXFreeFunction(u32 arg) {
    fn_80008E5C(lbl_801A6410, arg);
}

u32 (*__AXFXAlloc)(u32) = __AXFXAllocFunction;
void (*__AXFXFree)(u32) = __AXFXFreeFunction;

void AXFXSetHooks(u32 (*arg0)(u32), void (*arg1)(u32)) {
    __AXFXAlloc = arg0;
    __AXFXFree = arg1;
}
