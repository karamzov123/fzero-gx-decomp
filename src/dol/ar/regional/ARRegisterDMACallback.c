#include <dolphin/os/OSInterrupt.h>

typedef void (*ARCallback)(void);

extern ARCallback lbl_801A69E0;

ARCallback ARRegisterDMACallback(ARCallback callback) {
    ARCallback old = lbl_801A69E0;
    BOOL enabled = OSDisableInterrupts();
    lbl_801A69E0 = callback;
    OSRestoreInterrupts(enabled);
    return old;
}
