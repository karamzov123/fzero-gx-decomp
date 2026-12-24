#ifndef DOLPHIN_OS_OSCONTEXT_H
#define DOLPHIN_OS_OSCONTEXT_H

#include "types.h"
#include <dolphin/types.h>

typedef struct OSContext {
    u32 gpr[32];
    u32 cr;
    u32 lr;
    u32 ctr;
    u32 xer;
    f64 fpr[32];
    u32 fpscr_pad;
    u32 fpscr;
    u32 srr0;
    u32 srr1;
    u16 mode;
    u16 state;
    u32 gqr[8];
    u32 psf_pad;
    f64 psf[32];
} OSContext;

void OSSetCurrentContext(OSContext* context);
/* dol/os/OSContext.c */
void OSSaveFPUContext(OSContext *fpuContext);
OSContext *OSGetCurrentContext(void);
u32 OSSaveContext(OSContext *context);
void OSLoadContext(OSContext *context);
u32 OSGetStackPointer(void);
void OSInitContext(OSContext *context, uintptr_t pc, uintptr_t newsp);

#endif
