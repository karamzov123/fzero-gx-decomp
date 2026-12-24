#include "types.h"
#include "dolphin/os/OSInterrupt.h"
#include "msl/string.h"

/* read through a volatile lvalue so the access is not optimised away */
extern volatile uintptr_t lsc_build[];
/* The lock nesting level; volatile as in CRI's sj_crs.c (MK Deception decomp), so the test after the decrement
 * re-reads it. */
volatile s32 sjcrs_nest_level; /* fzgx-allow: S2 CRI declares the nesting level volatile */
s32 sjcrs_saved_interrupts;

void SJCRS_Unlock(void) {
    sjcrs_nest_level--;
    if (sjcrs_nest_level == 0) {
        OSRestoreInterrupts(sjcrs_saved_interrupts);
    }
}

void SJCRS_Lock(void) {
    if (sjcrs_nest_level == 0) {
        sjcrs_saved_interrupts = OSDisableInterrupts();
    }
    sjcrs_nest_level++;
}
