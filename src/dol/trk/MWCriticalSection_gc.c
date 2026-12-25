#include "dol/trk.h"
#include "types.h"
#include "dolphin/os/OSInterrupt.h"



// MWInitializeCriticalSection: empty in retail (single blr).
void MWInitializeCriticalSection(void *section) {
}

void MWEnterCriticalSection(struct MWCriticalSection *cs) {
    cs->interrupt_state = OSDisableInterrupts();
}

void MWExitCriticalSection(struct MWCriticalSection *cs) {
    OSRestoreInterrupts(cs->interrupt_state);
}
