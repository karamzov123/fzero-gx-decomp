#ifndef DOL_NUBINIT_H
#define DOL_NUBINIT_H

#include "types.h"

/* dol/nubinit.c */
int TRKInitializeNub(void);
s32 TRKTerminateNub(void);
void TRKNubWelcome(void);

/* dol/nubinit.c */
extern BOOL gTRKBigEndian;

#endif
