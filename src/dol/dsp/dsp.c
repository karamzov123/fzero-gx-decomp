#include "version.h"
#include "types.h"
#include <types.h>
#include <dolphin/types.h>
#include "dolphin/hw_regs.h"
#include <dolphin/dsp.h>
#include <dolphin/os.h>
#include <dolphin/os/OSContext.h>
#include <dolphin/os/OSInterrupt.h>


u32 DSPCheckMailToDSP(void) {
    return (__DSPRegs[0] >> 15) & 1;
}

u32 DSPCheckMailFromDSP(void) {
    return (__DSPRegs[2] >> 15) & 1;
}

u32 DSPReadMailFromDSP() {
    u16 reg1;
    u16 reg2;
    reg1 = __DSPRegs[2];
    reg2 = __DSPRegs[3];
    return reg1 << 16 | reg2;
}

void DSPSendMailToDSP(u32 mail) {
    __DSPRegs[0] = mail >> 16;
    __DSPRegs[1] = mail;
}

typedef enum {
    OS_INTR_MEM_0,
    OS_INTR_MEM_1,
    OS_INTR_MEM_2,
    OS_INTR_MEM_3,
    OS_INTR_MEM_ADDRESS,
    OS_INTR_DSP_AI,
    OS_INTR_DSP_ARAM,
    OS_INTR_DSP_DSP,
    OS_INTR_AI_AI,
    OS_INTR_EXI_0_EXI,
    OS_INTR_EXI_0_TC,
    OS_INTR_EXI_0_EXT,
    OS_INTR_EXI_1_EXI,
    OS_INTR_EXI_1_TC,
    OS_INTR_EXI_1_EXT,
    OS_INTR_EXI_2_EXI,
    OS_INTR_EXI_2_TC,
    OS_INTR_PI_CP,
    OS_INTR_PI_PE_TOKEN,
    OS_INTR_PI_PE_FINISH,
    OS_INTR_PI_SI,
    OS_INTR_PI_DI,
    OS_INTR_PI_RSW,
    OS_INTR_PI_ERROR,
    OS_INTR_PI_VI,
    OS_INTR_PI_DEBUG,
    OS_INTR_PI_HSP,
    OS_INTR_PI_ACR,
    OS_INTR_28,
    OS_INTR_29,
    OS_INTR_30,
    OS_INTR_31,
    OS_INTR_MAX
} OSInterruptType;

#if VERSION == VERSION_PAL
const char *__DSPVersion = "<< Dolphin SDK - DSP\trelease build: Apr 17 2003 12:34:16 (0x2301) >>";
#else
const char *__DSPVersion = "<< Dolphin SDK - DSP\trelease build: Sep  5 2002 05:35:13 (0x2301) >>";
#endif

__OSInterruptHandler __OSSetInterruptHandler(__OSInterrupt interrupt, __OSInterruptHandler handler);

void OSRegisterVersion(const char *version);

extern DSPTaskInfo *lbl_801A6BBC;
extern DSPTaskInfo *lbl_801A6BB8;
extern DSPTaskInfo *lbl_801A6BB4;
extern DSPTaskInfo *lbl_801A6BB0;
extern DSPTaskInfo *lbl_801A6BAC;
extern u32 lbl_801A6BA8;

void __DSP_debug_printf(const char *fmt, ...);

BOOL lbl_801A6BA0;

extern void __DSPHandler(__OSInterrupt, OSContext *);

void DSPInit(void) {
    BOOL old;
    u16 tmp;
    __DSP_debug_printf("DSPInit(): Build Date: %s %s\n", VERSION_SELECT("Sep  5 2002", "Apr 17 2003", "Sep  5 2002"),
                       VERSION_SELECT("05:35:13", "12:34:16", "05:35:13"));
    if (lbl_801A6BA0 == 1)
        return;
    OSRegisterVersion(__DSPVersion);
    old = OSDisableInterrupts();
    __OSSetInterruptHandler(7, __DSPHandler);
    __OSUnmaskInterrupts((0x80000000u >> (OS_INTR_DSP_DSP)));
    tmp = __DSPRegs[5];
    tmp = (tmp & ~0xA8) | 0x800;
    __DSPRegs[5] = tmp;
    tmp = __DSPRegs[5];
    __DSPRegs[5] = tmp = tmp & ~0xAC;
    lbl_801A6BB8 = lbl_801A6BB4 = lbl_801A6BBC = lbl_801A6BB0 = ((void *)0);
    lbl_801A6BA0 = 1;
    OSRestoreInterrupts(old);
}

extern void __DSP_insert_task(DSPTaskInfo *);
extern void __DSP_boot_task(DSPTaskInfo *);

u32 DSPCheckInit(void) {
    return lbl_801A6BA0;
}

DSPTaskInfo *DSPAddTask(DSPTaskInfo *__AXDSPTask) {
    BOOL enabled = OSDisableInterrupts();
    __DSP_insert_task(__AXDSPTask);
    __AXDSPTask->state = 0;
    __AXDSPTask->flags = 1;
    OSRestoreInterrupts(enabled);
    if (__AXDSPTask == lbl_801A6BB8) {
        __DSP_boot_task(__AXDSPTask);
    }
    return __AXDSPTask;
}

DSPTaskInfo *DSPCancelTask(DSPTaskInfo *__AXDSPTask) {
    BOOL enabled = OSDisableInterrupts();
    __AXDSPTask->flags |= 2;
    OSRestoreInterrupts(enabled);
    return __AXDSPTask;
}

DSPTaskInfo *DSPAssertTask(DSPTaskInfo *__AXDSPTask) {
    BOOL enabled = OSDisableInterrupts();
    if (lbl_801A6BBC == __AXDSPTask) {
        lbl_801A6BAC = __AXDSPTask;
        lbl_801A6BA8 = 1;
        OSRestoreInterrupts(enabled);
        return __AXDSPTask;
    }
    if (__AXDSPTask->priority < lbl_801A6BBC->priority) {
        lbl_801A6BAC = __AXDSPTask;
        lbl_801A6BA8 = 1;
        if (lbl_801A6BBC->state == 1) {
            BOOL inner = OSDisableInterrupts();
            __DSPRegs[5] = (__DSPRegs[5] & ~0xA8) | 2;
            OSRestoreInterrupts(inner);
        }
        OSRestoreInterrupts(enabled);
        return __AXDSPTask;
    }
    OSRestoreInterrupts(enabled);
    return 0;
}
