#include "dol/gcci.h"

/* gcci_sub.c: the mode word is set here and tested by GCCI's DVD reader. */
GcCiReadMode lbl_801322C8 = {0, 0};

char lbl_80188870[256];

void gcCiSetRdMode(u32 unused0, u32 unused1, u32 unused2, s32 synchronous) {
    lbl_801322C8.synchronous = synchronous;
}
