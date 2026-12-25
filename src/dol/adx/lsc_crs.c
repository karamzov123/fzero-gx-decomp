#include "sofdec/sj.h"
#include "types.h"


void LSC_UnlockCrs(void *lock) {
    SJCRS_Unlock();
}


void LSC_LockCrs(void *lock) {
    SJCRS_Lock();
}
