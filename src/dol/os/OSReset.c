#include "version.h"
#include "msl/string.h"
#include "types.h"
#include <dolphin/os.h>
#include "dolphin/os/OSReset.h"
#include "dolphin/os/OSRtc.h"
#include "dolphin/os/OSThread.h"
#include "sdk_addresses.h"

typedef struct OSResetQueue {
    OSResetFunctionInfo *first;
    OSResetFunctionInfo *last;
} OSResetQueue;

static OSResetQueue ResetFunctionQueue;
#if VERSION == VERSION_PAL
static u32 bootThisDol;
#define KEEP_CALIBRATION(reset) ((reset) == 2 || ((reset) == 0 && bootThisDol))
#else
#define KEEP_CALIBRATION(reset) ((reset) == 2)
#endif

void OSRegisterResetFunction(OSResetFunctionInfo *func) {
    OSResetFunctionInfo *previous;
    OSResetFunctionInfo *iter;
    for (iter = ResetFunctionQueue.first; iter && iter->priority <= func->priority;
         iter = iter->next)
        ;
    if (iter == ((void *)0)) {
        previous = ResetFunctionQueue.last;
        if (previous == ((void *)0)) {
            ResetFunctionQueue.first = func;
        } else {
            previous->next = func;
        }
        func->prev = previous;
        func->next = ((void *)0);
        ResetFunctionQueue.last = func;
        return;
    }
    func->next = iter;
    previous = iter->prev;
    iter->prev = func;
    func->prev = previous;
    if (previous == ((void *)0)) {
        ResetFunctionQueue.first = func;
        return;
    }
    previous->next = func;
}

/* Dolphin SDK os/OSReset.c: Reset is a CodeWarrior asm function in the original. It sets
 * HID0[ICFI] and syncs, waits on the time base, then writes the reset code to the processor
 * interface reset register and spins; the forward branches pull each stage into the
 * instruction cache before it runs. No compiler frame. */
#ifdef __MWERKS__
static asm void Reset(register s32 resetCode) {
    nofralloc
    b prefetch_wait
flush:
    mfspr r8, HID0
    ori r8, r8, 0x8
    mtspr HID0, r8
    isync
    sync
    nop
    b wait
prefetch_wait:
    b prefetch_reset
wait:
    mftb r5, 268
wait_loop:
    mftb r6, 268
    subf r7, r5, r6
    cmplwi r7, 0x1124
    blt wait_loop
    nop
    b reset
prefetch_reset:
    b prefetch_spin
reset:
    lis r8, 0xcc00
    ori r8, r8, 0x3000
    li r4, 0x3
    stw r4, 0x24(r8)
    stw resetCode, 0x24(r8)
    nop
    b spin
prefetch_spin:
    b start
spin:
    nop
    b spin
start:
    b flush
}
#else
static void Reset(s32 resetCode) { (void)resetCode; }
#endif


/* Keep the reset path's linker relocation rather than the absolute declaration in hw_regs.h. */
extern vu16 __VIRegs[59];
extern void ICFlashInvalidate(void);

void __OSDoHotReset(s32 reset_code) {
    OSDisableInterrupts();
    __VIRegs[1] = 0;
    ICFlashInvalidate();
    Reset(reset_code << 3);
}

#define RESET_CACHED(offset) ((void *)(FZGX_ADDR_OS_THREAD_QUEUE - 0xdc + (offset)))

extern BOOL __PADDisableRecalibration(BOOL);
extern OSSram *__OSLockSram(void);
extern int OSEnableScheduler(void);
extern void LCDisable(void);
extern u32 OSDisableScheduler(void);
extern BOOL __OSSyncSram(void);
extern void OSCancelThread(OSThread *);
extern void __OSReboot(u32, u32);
extern void __OSStopAudioSystem(void);
extern void __OSUnlockSram(u32);
extern vu32 OS_CURRENT_CONTEXT[];
extern vu32 OS_THREAD_QUEUE[];
extern vu32 __OSBI2Pointer[];
extern vu32 __OSModuleInfoList[];

static inline BOOL CallResetFunctions(BOOL final) {
    OSResetFunctionInfo *info;
    s32 err;
    info = ResetFunctionQueue.first;
    err = 0;
    while (info != 0 && !err) {
        err |= !info->func(final);
        info = info->next;
    }
    err |= !__OSSyncSram();
    if (err) {
        return FALSE;
    }
    return TRUE;
}

static inline void KillThreads(void) {
    OSThread *thread;
    OSThread *next;
    thread = *(OSThread **)RESET_CACHED(0xdc);
    while (thread != 0) {
        next = *(OSThread **)((u8 *)thread + 764);
        switch (*(u16 *)((u8 *)thread + 712)) {
        case 1:
        case 4:
            OSCancelThread(thread);
            break;
        }
        thread = next;
    }
}

void OSResetSystem(int reset, u32 resetCode, int force_menu) {
    /* STRIPPED-FUNCTION STAND-IN, not original code: 16 unread bytes for an SDK construct that is not
     * recovered. The other SDK decomps pad this function the same way. */
    u8 resetWork[16];
    BOOL disableRecalibration;
    OSSram *sram;
    OSDisableScheduler();
    __OSStopAudioSystem();
    if (KEEP_CALIBRATION(reset)) {
        disableRecalibration = __PADDisableRecalibration(1);
    }
    while (!CallResetFunctions(0)) {}
    if (reset == 1 && force_menu != 0) {
        sram = __OSLockSram();
        sram->flags |= 64;
        __OSUnlockSram(1);
        while (!__OSSyncSram()) {}
    }
    OSDisableInterrupts();
    CallResetFunctions(1);
    LCDisable();
    if (reset == 1) {
        OSDisableInterrupts();
        __VIRegs[1] = 0;
        ICFlashInvalidate();
        Reset(resetCode << 3);
    } else if (reset == 0) {
#if VERSION == VERSION_PAL
        if ((*(u32 *)RESET_CACHED(0x30ec) = bootThisDol) != 0) {
            __PADDisableRecalibration(disableRecalibration);
        }
#endif
        KillThreads();
        OSEnableScheduler();
        __OSReboot(resetCode, force_menu);
    }
    KillThreads();
    memset(RESET_CACHED(0x40), 0, 140);
    memset(RESET_CACHED(0xd4), 0, 20);
    memset(RESET_CACHED(0xf4), 0, 4);
    memset(RESET_CACHED(0x3000), 0, 192);
    memset(RESET_CACHED(0x30c8), 0, 12);
    memset(RESET_CACHED(0x30e2), 0, 1);
    __PADDisableRecalibration(disableRecalibration);
}

typedef struct PIRegisters {
    u8 pad[0x24];
    u32 resetCode;
} PIRegisters;

// Hardware or OS state can change asynchronously.
AT_EXTERN volatile u8
    OSResetRebootFlag AT_ADDRESS(FZGX_ADDR_OSResetRebootFlag); // fzgx-allow: S2 SDK asynchronous state

// Hardware or OS state can change asynchronously.
AT_EXTERN volatile PIRegisters
    OSResetPIRegs AT_ADDRESS(FZGX_ADDR_OSResetPIRegs); // fzgx-allow: S2 SDK asynchronous state

u32 OSGetResetCode(void) {
    if (OSResetRebootFlag != 0) {
        return 0x80000000;
    }
    return ((OSResetPIRegs.resetCode & ~7) >> 3);
}
