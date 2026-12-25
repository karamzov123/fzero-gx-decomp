#ifndef DOL_ODEMUEXI2_H
#define DOL_ODEMUEXI2_H

#include "types.h"

/* dol/odemuexi2/DebuggerDriver.c */
void DBClose(void);
void DBOpen(void);
s32 DBWrite(const void *src, int size);
s32 DBRead(void *buffer, u32 count);
s32 DBQueryData(void);
u32 DBInitInterrupts(void);
void DBInitComm(u32 *inputFlagPtr, u32 mtrCallback);
void MWCallback(void);
BOOL DBGReadStatus(u32 *value);
BOOL DBGWrite(u32 offset, const void *buffer, s32 size);
BOOL DBGRead(u32 offset, u32 *buffer, s32 size);
BOOL DBGReadMailbox(u32 *value);
BOOL DBGEXIImm(void *buf, s32 len, u32 type);

/* dol/odemuexi2/DebuggerDriver.c */
extern u32 db_exi2_mtr_callback;
extern u8 db_exi2_input_pending;

#endif
