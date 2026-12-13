#include "dol/gcci.h"

/* gcci_sub.c: the mode word is set here and tested by GCCI's DVD reader. */
#pragma explicit_zero_data on
GcCiReadMode lbl_801322C8 = {0, 0};
#pragma explicit_zero_data reset

char lbl_80188870[256];

void gcCiSetRdMode(u32 unused0, u32 unused1, u32 unused2, s32 synchronous) {
    lbl_801322C8.synchronous = synchronous;
}
