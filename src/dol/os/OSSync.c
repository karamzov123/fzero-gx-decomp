#include "sdk_addresses.h"
#include <dolphin/os.h>
#include "types.h"
#include "ppc_intrinsics.h"

/* Dolphin SDK os/OSSync.c. SystemCallVector is a CodeWarrior asm function in the original
 * (HID0 access and rfi, no compiler frame); __OSInitSystemCall copies it to the system call
 * exception vector between its two entry labels. */

void *memcpy(void *dest, const void *src, size_t n);

void __OSSystemCallVectorStart(void);
void __OSSystemCallVectorEnd(void);

#ifdef __MWERKS__
asm void SystemCallVector(void) {
entry __OSSystemCallVectorStart
    nofralloc
    mfspr r9, HID0
    ori r10, r9, 0x8
    mtspr HID0, r10
    isync
    sync
    mtspr HID0, r9
    rfi
entry __OSSystemCallVectorEnd
    nop
}
#else
void SystemCallVector(void) {  }
#endif

void __OSInitSystemCall(void) {
    void *addr = (void *)FZGX_ADDR___OSSystemCallVectorAddress;
    memcpy(addr, __OSSystemCallVectorStart,
           (size_t)__OSSystemCallVectorEnd - (size_t)__OSSystemCallVectorStart);
    DCFlushRangeNoSync(addr, 0x100);
    PPC_SYNC();
    ICInvalidateRange(addr, 0x100);
}
