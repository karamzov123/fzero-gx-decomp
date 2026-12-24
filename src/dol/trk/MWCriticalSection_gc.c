#include "types.h"
#include "dolphin/os/OSInterrupt.h"

void MWTRACE(u32 level, ...);

struct MWCriticalSection {
    u32 interrupt_state;
};

// MWInitializeCriticalSection: empty in retail (single blr).
void MWInitializeCriticalSection(void *section) {
}

void MWEnterCriticalSection(struct MWCriticalSection *cs) {
    cs->interrupt_state = OSDisableInterrupts();
}

void MWExitCriticalSection(struct MWCriticalSection *cs) {
    OSRestoreInterrupts(cs->interrupt_state);
}
