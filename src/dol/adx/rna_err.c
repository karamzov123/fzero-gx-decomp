#include "types.h"
#include "msl/string.h"

/* The error callback, its object and the last message (CRI AX RNA). */
typedef void (*RNAErrCallback)(void *object, const char *message);

RNAErrCallback lbl_80190B70 = 0;
void *lbl_80190B74 = 0;
char rnaerr_msg[256];

void RNAERR_CallErrFunc(const char *message) {
    strncpy(rnaerr_msg, message, 255);
    if (lbl_80190B70 != 0) {
        lbl_80190B70(lbl_80190B74, rnaerr_msg);
    }
}

void RNAERR_EntryErrFunc(RNAErrCallback callback, void *object) {
    lbl_80190B70 = callback;
    lbl_80190B74 = object;
}
