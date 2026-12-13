#include "types.h"

/* Only the Japan disc links this file, between phys.c and ghost.c. Nothing on the disc calls the two
 * functions or writes the two variables. ghost.c's .bss is 32-byte aligned, so the 8 bytes here take
 * a 0x20-byte stretch. */
u32 rgn_lbl_1_bss_7B144;
u32 rgn_lbl_1_bss_7B140;

u32 fn_1_E6B28(void) {
    return rgn_lbl_1_bss_7B140;
}

u32 fn_1_E6B38(void) {
    return rgn_lbl_1_bss_7B144;
}
