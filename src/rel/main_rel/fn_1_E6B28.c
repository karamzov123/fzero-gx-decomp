#include "types.h"

/* Only the Japan disc links this file, between phys.c and ghost.c. Nothing on the disc calls the two
 * functions or writes the two variables. The variables stay external: they sit in a 0x20-byte stretch of
 * .bss that only Japan has, and nothing shows what the other 0x18 bytes are. */
extern u32 lbl_1_bss_7B140;
extern u32 lbl_1_bss_7B144;

u32 fn_1_E6B28(void) {
    return lbl_1_bss_7B140;
}

u32 fn_1_E6B38(void) {
    return lbl_1_bss_7B144;
}
