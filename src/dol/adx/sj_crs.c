#include "types.h"
#include "dolphin/os/OSInterrupt.h"
#include "msl/string.h"

/* read through a volatile lvalue so the access is not optimised away */
extern volatile uintptr_t lbl_800922C0[];
/* The lock nesting level; volatile as in CRI's sj_crs.c (MK Deception decomp), so the test after the decrement
 * re-reads it. */
volatile s32 lbl_8018AE10; /* fzgx-allow: S2 CRI declares the nesting level volatile */
s32 lbl_8018AE14;

void SJCRS_Unlock(void) {
    lbl_8018AE10--;
    if (lbl_8018AE10 == 0) {
        OSRestoreInterrupts(lbl_8018AE14);
    }
}

void SJCRS_Lock(void) {
    if (lbl_8018AE10 == 0) {
        lbl_8018AE14 = OSDisableInterrupts();
    }
    lbl_8018AE10++;
}
