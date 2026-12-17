#include "types.h"

extern void SVM_CallErr1(const char *message);

void SJERR_CallErr(const char *message) {
    SVM_CallErr1(message);
}
