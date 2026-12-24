#include "sofdec/adx_lib.h"
#include "sofdec/mwply.h"

/* mwsfdrsc.c (CRI MWPLY): resource saving, empty in the GX version. */


void MWSFD_WaitVsync(void) {
    ADXM_WaitVsync();
}

void mwPlySaveRsc(void) {
}

void mwPlyRestoreRsc(void) {
}
