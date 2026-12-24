#include "types.h"
#include "dolphin/os/OSInterrupt.h"


/* --- dol/MWTRACE.c --- */
void MWTRACE(u32 level, ...);

struct MWCriticalSection {
    u32 interrupt_state;
};

void MWExitCriticalSection(struct MWCriticalSection *cs) {
    OSRestoreInterrupts(cs->interrupt_state);
}

/* --- dol/MWEnterCriticalSection.c --- */
void MWEnterCriticalSection(struct MWCriticalSection *cs) {
    cs->interrupt_state = OSDisableInterrupts();
}

/* --- dol/MWInitializeCriticalSection.c --- */
// MWInitializeCriticalSection: empty in retail (single blr).
void MWInitializeCriticalSection(void *section) {
}
