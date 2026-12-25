#ifndef DOLPHIN_OS_OSERROR_H
#define DOLPHIN_OS_OSERROR_H
#include "dolphin/os/OSContext.h"
#include "types.h"
#include <dolphin/os/OSContext.h>

typedef u8 __OSException;
typedef void (*__OSExceptionHandler)(__OSException exception, OSContext *context);

typedef u16 OSError;

typedef void (*OSErrorHandler)(OSError error, OSContext *context, ...);

void OSReport(const char *msg, ...);
void OSPanic(const char *file, int line, const char *msg, ...);
/* dol/os/OSError.c */
OSErrorHandler OSSetErrorHandler(OSError error, OSErrorHandler handler);
void __OSUnhandledException(__OSException exception, OSContext *context, u32 dsisr, u32 dar);

/* dol/os/OSError.c */
extern u32 __OSFpscrEnableBits;
extern OSErrorHandler __OSErrorTable[(16 + 1)];

#endif
