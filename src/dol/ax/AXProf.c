#include "types.h"
#include "dolphin/os/OSInterrupt.h"

u32 __AXProfileInitialized;
u32 __AXCurrentProfile;
u32 __AXMaxProfiles;
uintptr_t __AXProfile;

uintptr_t __AXGetCurrentProfile(void) {
    uintptr_t result;

    if (__AXProfileInitialized != 0) {
        result = __AXProfile + __AXCurrentProfile++ * 56;
        __AXCurrentProfile %= __AXMaxProfiles;
        return result;
    }
    return 0;
}

void AXInitProfile(uintptr_t buffer, u32 count) {
    __AXProfile = buffer;
    __AXMaxProfiles = count;
    __AXCurrentProfile = 0;
    __AXProfileInitialized = 1;
}

u32 AXGetProfile(void) {
    BOOL level = OSDisableInterrupts();
    u32 count = __AXCurrentProfile;

    if (__AXCurrentProfile != 0) {
        count--;
    }
    __AXCurrentProfile = 0;
    OSRestoreInterrupts(level);
    return count;
}
