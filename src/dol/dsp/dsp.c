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

extern DSPTaskInfo *__DSP_curr_task;
extern DSPTaskInfo *__DSP_first_task;
extern DSPTaskInfo *__DSP_last_task;
extern DSPTaskInfo *dsp_cleared_task_pointer;
extern DSPTaskInfo *dsp_asserted_task;
extern u32 dsp_asserted_task_pending;

void __DSP_debug_printf(const char *fmt, ...);

BOOL __DSP_init_flag;

extern void __DSPHandler(__OSInterrupt, OSContext *);

void DSPInit(void) {
    BOOL old;
    u16 dsp_control;
    __DSP_debug_printf("DSPInit(): Build Date: %s %s\n", VERSION_SELECT("Sep  5 2002", "Apr 17 2003", "Sep  5 2002"),
                       VERSION_SELECT("05:35:13", "12:34:16", "05:35:13"));
    if (__DSP_init_flag == 1)
        return;
    OSRegisterVersion(__DSPVersion);
    old = OSDisableInterrupts();
    __OSSetInterruptHandler(7, __DSPHandler);
    __OSUnmaskInterrupts((0x80000000u >> (OS_INTR_DSP_DSP)));
    dsp_control = __DSPRegs[5];
    dsp_control = (dsp_control & ~0xA8) | 0x800;
    __DSPRegs[5] = dsp_control;
    dsp_control = __DSPRegs[5];
    __DSPRegs[5] = dsp_control = dsp_control & ~0xAC;
    __DSP_first_task = __DSP_last_task = __DSP_curr_task = dsp_cleared_task_pointer = ((void *)0);
    __DSP_init_flag = 1;
    OSRestoreInterrupts(old);
}

extern void __DSP_insert_task(DSPTaskInfo *);
extern void __DSP_boot_task(DSPTaskInfo *);

u32 DSPCheckInit(void) {
    return __DSP_init_flag;
}

DSPTaskInfo *DSPAddTask(DSPTaskInfo *task) {
    BOOL enabled = OSDisableInterrupts();
    __DSP_insert_task(task);
    task->state = 0;
    task->flags = 1;
    OSRestoreInterrupts(enabled);
    if (task == __DSP_first_task) {
        __DSP_boot_task(task);
    }
    return task;
}

DSPTaskInfo *DSPCancelTask(DSPTaskInfo *task) {
    BOOL enabled = OSDisableInterrupts();
    task->flags |= 2;
    OSRestoreInterrupts(enabled);
    return task;
}

DSPTaskInfo *DSPAssertTask(DSPTaskInfo *task) {
    BOOL enabled = OSDisableInterrupts();
    if (__DSP_curr_task == task) {
        dsp_asserted_task = task;
        dsp_asserted_task_pending = 1;
        OSRestoreInterrupts(enabled);
        return task;
    }
    if (task->priority < __DSP_curr_task->priority) {
        dsp_asserted_task = task;
        dsp_asserted_task_pending = 1;
        if (__DSP_curr_task->state == 1) {
            BOOL inner = OSDisableInterrupts();
            __DSPRegs[5] = (__DSPRegs[5] & ~0xA8) | 2;
            OSRestoreInterrupts(inner);
        }
        OSRestoreInterrupts(enabled);
        return task;
    }
    OSRestoreInterrupts(enabled);
    return 0;
}
