#include "types.h"


/* --- dol/MWTRACE.c --- */
void MWTRACE(u32 arg0, ...);

/* --- dol/MWExitCriticalSection.c --- */
/* --- dol/MWExitCriticalSection.c --- */
extern u32 OSRestoreInterrupts(u32);

struct fn_8008E718_Arg0 {
    u32 unk_0;
};

void MWExitCriticalSection(struct fn_8008E718_Arg0 *arg0) {
    OSRestoreInterrupts(arg0->unk_0);
}

/* --- dol/MWEnterCriticalSection.c --- */
extern u32 OSDisableInterrupts(u32);

void MWEnterCriticalSection(u32 arg0) {
    u32 t0;
    t0 = OSDisableInterrupts(arg0);
    *(u32 *)((u8 *)arg0 + 0) = t0;
}

/* --- dol/MWInitializeCriticalSection.c --- */
// MWInitializeCriticalSection: empty in retail (single blr).
void MWInitializeCriticalSection(void) {
}
