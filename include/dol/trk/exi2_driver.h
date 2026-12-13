#ifndef TRK_EXI2_DRIVER_H
#define TRK_EXI2_DRIVER_H

#include "types.h"
#include "dolphin/types.h"
#include "dolphin/os/OSInterrupt.h"

typedef void (*EXI2Callback)(s32 chan, void *context);

#define EXI_READ 0
#define EXI_WRITE 1

BOOL AmcEXIImm(void *buffer, s32 length, u32 mode, EXI2Callback callback);
void AmcEXISync(void);
EXI2Callback AmcEXISetExiCallback(EXI2Callback callback);
BOOL AmcEXISelect(u32 freq);
BOOL AmcEXIDeselect(void);
OSInterruptMask AmcEXIEnableInterrupts(void);
void AmcEXIInit(void);

#endif
