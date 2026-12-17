#include "types.h"

extern void SJCRS_Unlock(void);

void GCRNA_UnlockCs(void) {
    SJCRS_Unlock();
}

extern void SJCRS_Lock(void);

void GCRNA_LockCs(void) {
    SJCRS_Lock();
}