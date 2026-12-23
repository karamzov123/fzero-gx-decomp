#include "types.h"


/* --- dol/LSC_UnlockCrs.c --- */
extern void SJCRS_Unlock(void);

void LSC_UnlockCrs(void *lock) {
    SJCRS_Unlock();
}

/* --- dol/LSC_LockCrs.c --- */
extern void SJCRS_Lock(void);

void LSC_LockCrs(void *lock) {
    SJCRS_Lock();
}
