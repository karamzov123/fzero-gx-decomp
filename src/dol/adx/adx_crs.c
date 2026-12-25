#include "sofdec/svm.h"
#include "types.h"


void ADXCRS_Unlock(void) {
    SVM_Unlock();
}

void ADXCRS_Lock(void) {
    SVM_Lock();
}

u32 adxcrs_level[2];

void ADXCRS_Init(void) {
    adxcrs_level[0] = 0;
}
