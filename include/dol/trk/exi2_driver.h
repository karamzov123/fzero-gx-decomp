#ifndef TRK_EXI2_DRIVER_H
#define TRK_EXI2_DRIVER_H

#include "types.h"
#include "dolphin/types.h"
#include "dolphin/os/OSInterrupt.h"

typedef void (*EXI2Callback)(s32 chan, void *context);

#define EXI_READ 0
#define EXI_WRITE 1

BOOL fn_8008E770(void *buffer, s32 length, u32 mode, EXI2Callback callback);
void fn_8008E9B4(void);
EXI2Callback fn_8008EB8C(EXI2Callback callback);
BOOL fn_8008EBF8(u32 freq);
BOOL fn_8008EC78(void);
OSInterruptMask fn_8008ED30(void);
void fn_8008ED70(void);

#endif
