#include "types.h"


/* --- dol/ADXCRS_Unlock.c --- */
/* --- dol/ADXCRS_Unlock.c --- */
extern u32 SVM_Unlock(void);

void ADXCRS_Unlock(void) {
    SVM_Unlock();
}

/* --- dol/ADXCRS_Lock.c --- */
extern u32 SVM_Lock(void);

void ADXCRS_Lock(void) {
    SVM_Lock();
}

/* --- dol/ADXCRS_Init.c --- */
u32 lbl_8017B020[2];

void ADXCRS_Init(void) {
    lbl_8017B020[0] = 0;
}
