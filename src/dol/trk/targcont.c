#include "dol/odenotstub.h"
#include "dol/amcstubs.h"
#include "dol/trk.h"
#include "types.h"
#include <dolphin/os/OSThread.h>
#include "dolphin/os/OSError.h"


/* --- dol/InitMetroTRKCommTable.c --- */
extern u8 EndofProgramInstruction[];
extern u8 TRK_Use_BBA[];


/* --- dol/TRKEXICallBack.c --- */


/* --- dol/TRKTargetContinue.c --- */

s32 TRKTargetContinue(void) {
    TRKTargetSetStopped(0);
    UnreserveEXI2Port();
    TRKSwapAndGo();
    ReserveEXI2Port();
    return 0;
}
