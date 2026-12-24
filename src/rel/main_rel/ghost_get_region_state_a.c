#include "types.h"

/* Only the Japan disc links this file, between phys.c and ghost.c. Nothing on the disc calls the two
 * functions or writes the two variables. ghost.c's .bss is 32-byte aligned, so the 8 bytes here take
 * a 0x20-byte stretch. */
u32 ghost_region_state_b;
u32 ghost_region_state_a;

u32 ghost_get_region_state_a(void) {
    return ghost_region_state_a;
}

u32 ghost_get_region_state_b(void) {
    return ghost_region_state_b;
}
