#include "types.h"

/* MetroTRK Os/dolphin/flush_cache.c. TRK_flush_cache is CodeWarrior asm in the original:
 * dcbst/dcbf/sync/icbi over the 8-byte-aligned range, then isync, with no compiler frame.
 * The loop is the same as the runtime's __flush_cache with an added dcbf. */
#ifdef __MWERKS__
asm void TRK_flush_cache(register void *address, register u32 size) {
    nofralloc
    lis r5, 0xffff
    ori r5, r5, 0xfff1
    and r5, r5, r3
    subf r3, r5, r3
    add r4, r4, r3
flush_line:
    dcbst r0, r5
    dcbf r0, r5
    sync
    icbi r0, r5
    addic r5, r5, 0x8
    subic. r4, r4, 0x8
    bge flush_line
    isync
    blr
}
#else
void TRK_flush_cache(void *address, u32 size) { (void)address; (void)size; }
#endif
