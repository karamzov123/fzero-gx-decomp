#include "sofdec/svm.h"
#include "types.h"


/* --- dol/ADXCRS_Unlock.c --- */
/* --- dol/ADXCRS_Unlock.c --- */

void ADXCRS_Unlock(void) {
    SVM_Unlock();
}

/* --- dol/ADXCRS_Lock.c --- */

void ADXCRS_Lock(void) {
    SVM_Lock();
}

u32 adxcrs_level[2];

void ADXCRS_Init(void) {
    adxcrs_level[0] = 0;
}
