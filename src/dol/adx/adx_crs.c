#include "types.h"


/* --- dol/ADXCRS_Unlock.c --- */
/* --- dol/ADXCRS_Unlock.c --- */
extern void SVM_Unlock(void);

void ADXCRS_Unlock(void) {
    SVM_Unlock();
}

/* --- dol/ADXCRS_Lock.c --- */
extern void SVM_Lock(void);

void ADXCRS_Lock(void) {
    SVM_Lock();
}

u32 adxcrs_level[2];

void ADXCRS_Init(void) {
    adxcrs_level[0] = 0;
}
