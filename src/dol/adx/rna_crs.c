#include "sofdec/sj.h"
#include "types.h"


void GCRNA_UnlockCs(void) {
    SJCRS_Unlock();
}


void GCRNA_LockCs(void) {
    SJCRS_Lock();
}