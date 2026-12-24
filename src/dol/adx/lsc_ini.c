#include "sofdec/adx_lib.h"
#include "types.h"
#include "dolphin/os/OSInterrupt.h"
#include "msl/string.h"
#include "sofdec/lsc.h"

static u32 lsc_init_cnt;
LSCObject lsc_obj[16];
/* read through a volatile lvalue so the access is not optimised away */
const char *const volatile lsc_build = "\nLSC/GC Ver.2.11 Build:May  9 2003 17:09:53\n";
extern s32 sjcrs_saved_interrupts[];

extern void LSC_Destroy(void *);
extern void LSC_EntryErrFunc(void (*)(void *, const char *), void *);
void LSC_Finish(void) {
    u8 local[16];
    int i;

    LSC_LockCrs(local);
    if (--lsc_init_cnt == 0) {
        i = 0;
        do {
            if (lsc_obj[i].used == 1) {
                LSC_Destroy(&lsc_obj[i]);
            }
            i++;
        } while (i < 0x10);
        memset(lsc_obj, 0, sizeof(lsc_obj));
        LSC_EntryErrFunc(0, 0);
    }
    LSC_UnlockCrs(local);
}

void LSC_Init(void) {
    u32 critical_state;
    u32 value;

    (void)lsc_build;
    LSC_LockCrs(&critical_state);
    if ((s32)lsc_init_cnt == 0) {
        memset(lsc_obj, 0, sizeof(lsc_obj));
        LSC_EntryErrFunc(0, 0);
    }
    value = lsc_init_cnt;
    lsc_init_cnt = value + 1;
    LSC_UnlockCrs(&critical_state);
}
