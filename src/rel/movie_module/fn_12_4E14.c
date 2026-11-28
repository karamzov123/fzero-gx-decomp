#include "types.h"

/* --- rel/movie_module/fn_12_4E14.c --- */
void *lbl_12_bss_BA0[2] __attribute__((aligned(32)));
extern u32 lbl_12_rodata_5B8;

void * fn_12_4E14(void) {
    lbl_12_bss_BA0[0] = &lbl_12_rodata_5B8;
    return &lbl_12_rodata_5B8;
}
