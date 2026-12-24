#include "dol/gcci.h"

/* gcci_sub.c: the mode word is set here and tested by GCCI's DVD reader. */
GcCiReadMode gcci_read_mode = {0, 0};

char gcci_root_dir[256];

void gcCiSetRdMode(u32 unused0, u32 unused1, u32 unused2, s32 synchronous) {
    gcci_read_mode.synchronous = synchronous;
}
