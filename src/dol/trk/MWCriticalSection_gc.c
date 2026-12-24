#include "types.h"
#include "dolphin/os/OSInterrupt.h"


/* --- dol/MWTRACE.c --- */
void MWTRACE(u32 level, ...);

/* --- dol/MWExitCriticalSection.c --- */
/* --- dol/MWExitCriticalSection.c --- */
struct MWCriticalSection {
    u32 interrupt_state;
};

void MWExitCriticalSection(struct MWCriticalSection *cs) {
    OSRestoreInterrupts(cs->interrupt_state);
}

/* --- dol/MWEnterCriticalSection.c --- */
void MWEnterCriticalSection(void *cs) {
    u32 interrupt_state;
    interrupt_state = OSDisableInterrupts();
    *(u32 *)((u8 *)cs + 0) = interrupt_state;
}

/* --- dol/MWInitializeCriticalSection.c --- */
// MWInitializeCriticalSection: empty in retail (single blr).
void MWInitializeCriticalSection(void *section) {
}
