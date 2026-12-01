#include "sofdec/mwply.h"

/* mwsfdrsc.c (CRI MWPLY): resource saving, empty in the GX version. */

extern void fn_8004EC14(void); /* ADXM_WaitVsync */

void fn_12_341C4(void) {
    fn_8004EC14();
}

/* mwPlySaveRsc */
void fn_12_341C0(void) {
}

/* mwPlyRestoreRsc */
void fn_12_341BC(void) {
}
