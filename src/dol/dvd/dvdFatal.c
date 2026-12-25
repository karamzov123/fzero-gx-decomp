#include "dolphin/dvd.h"
#include "dolphin/card/CARDPriv.h"
#include "msl/string.h"
#include "types.h"
#include <types.h>
#include <dolphin/dvd.h>
#include "dolphin/os/OSRtc.h"


/* --- dol/__DVDStoreErrorCode.c --- */


/* --- dol/dvdidutils.c --- */
extern BOOL DVDCompareDiskID(DVDDiskID *id1, DVDDiskID *id2);


extern BOOL DVDCompareDiskID(DVDDiskID *id1, DVDDiskID *id2);

/* --- dol/__DVDPrintFatalMessage.c --- */
u32 dvd_fatal_func;

void __DVDPrintFatalMessage(void) {
    if (dvd_fatal_func != 0) {
        ((void (*)(void))dvd_fatal_func)();
    }
}
