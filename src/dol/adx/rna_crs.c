#include "types.h"

typedef void (*fn_8005A5BC_Fn0)(u32, u32);

extern u32 lbl_80190B70[];
extern void strncpy(void *, void *, int);

void RNAERR_CallErrFunc(u32 arg0);

extern u32 lbl_80190B74[];

void RNAERR_EntryErrFunc(u32 arg0, u32 arg1);

extern void SJCRS_Unlock(void);

void GCRNA_UnlockCs(void) {
    SJCRS_Unlock();
}

extern u32 SJCRS_Lock(void);

void GCRNA_LockCs(void) {
    SJCRS_Lock();
}