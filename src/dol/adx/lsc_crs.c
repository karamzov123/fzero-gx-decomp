#include "types.h"


/* --- dol/LSC_EntryErrFunc.c --- */
extern u32 lbl_80188970[];
extern u32 lbl_80188974[65];

void LSC_EntryErrFunc(u32 arg0, u32 arg1);

/* --- dol/LSC_UnlockCrs.c --- */
extern void SJCRS_Unlock(void);

void LSC_UnlockCrs(void) {
    SJCRS_Unlock();
}

/* --- dol/LSC_LockCrs.c --- */
extern void SJCRS_Lock(void);

void LSC_LockCrs(void) {
    SJCRS_Lock();
}
