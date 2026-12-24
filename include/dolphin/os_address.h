#ifndef DOLPHIN_OS_ADDRESS_H
#define DOLPHIN_OS_ADDRESS_H

#include "types.h"

/* Address helpers of the SDK's <dolphin/os.h>. DMA and the disc work in 32-byte blocks. */
#define OSRoundUp32B(x) (((uintptr_t)(x) + 32 - 1) & ~(32 - 1))

/* The console maps physical memory twice: through the cache at 0x80000000 and past it at 0xC0000000. */
#define OSPhysicalToCached(paddr) ((void *)((u32)(paddr) + (0x8000 << 16)))
#define OSPhysicalToUncached(paddr) ((void *)((u32)(paddr) + (0xC000 << 16)))

#endif
