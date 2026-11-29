#ifndef PPC_LC_H
#define PPC_LC_H

#include "types.h"

#ifdef __MWERKS__

/* Locked-cache line zeroing (dcbz_l base, offset) as an inline-assembly helper; MWCC has
 * no intrinsic for it. Kept out of include/ppc_ops.h so that header's includers keep their
 * literal numbering. Validated 2026-11-09 on movie_module fn_12_CF2C: thirty-two iterations
 * of eight `dcbi rB, rO; dcbz_l rB, rO; addi rO, rO, 0x20` (with ppc_dcbi from ppc_ops.h). */
static inline void ppc_dcbz_l(register void *base, register s32 offset) {
    asm { dcbz_l base, offset }
}

#else

#include <stdint.h>

/* Other compilers (ports): dcbz_l zeroes the 32-byte locked-cache line at base + offset. */
static inline void ppc_dcbz_l(void *base, s32 offset) {
    u32 *p = (u32 *)(((uintptr_t)base + offset) & ~(uintptr_t)31);
    int i;
    for (i = 0; i < 8; i++) p[i] = 0;
}

#endif  /* __MWERKS__ */

#endif  // PPC_LC_H
