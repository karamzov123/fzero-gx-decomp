#include "types.h"

extern BOOL OSDisableInterrupts(void);
extern BOOL OSRestoreInterrupts(BOOL level);

u32 lbl_801A6B7C;
u32 lbl_801A6B78;
u32 lbl_801A6B74;
u32 lbl_801A6B70;

u32 __AXGetCurrentProfile(void) {
    u32 result;

    if (lbl_801A6B7C != 0) {
        result = lbl_801A6B70 + lbl_801A6B78++ * 56;
        lbl_801A6B78 %= lbl_801A6B74;
        return result;
    }
    return 0;
}

void AXInitProfile(u32 buffer, u32 count) {
    lbl_801A6B70 = buffer;
    lbl_801A6B74 = count;
    lbl_801A6B78 = 0;
    lbl_801A6B7C = 1;
}

u32 AXGetProfile(void) {
    BOOL level = OSDisableInterrupts();
    u32 count = lbl_801A6B78;

    if (lbl_801A6B78 != 0) {
        count--;
    }
    lbl_801A6B78 = 0;
    OSRestoreInterrupts(level);
    return count;
}
