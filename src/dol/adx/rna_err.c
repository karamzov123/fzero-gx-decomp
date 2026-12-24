#include "types.h"
#include "msl/string.h"

/* The error callback, its object and the last message (CRI AX RNA). */
typedef void (*RNAErrCallback)(void *object, const char *message);

RNAErrCallback rna_error_callback = 0;
void *rna_error_object = 0;
char rnaerr_msg[256];

void RNAERR_CallErrFunc(const char *message) {
    strncpy(rnaerr_msg, message, 255);
    if (rna_error_callback != 0) {
        rna_error_callback(rna_error_object, rnaerr_msg);
    }
}

void RNAERR_EntryErrFunc(RNAErrCallback callback, void *object) {
    rna_error_callback = callback;
    rna_error_object = object;
}
