#include "version.h"
#include <types.h>
#include <dolphin/os/OSInterrupt.h>
#include <dolphin/types.h>
#include "dolphin/hw_regs.h"
#include "types.h"
#include <dolphin/os.h>
#include <dolphin/os/OSContext.h>
#include <dolphin/os/OSCache.h>


typedef void (*ARCallback)(void);

static ARCallback __AR_Callback;
static u32 __AR_Size;
static u32 __AR_InternalSize;
static u32 __AR_ExpansionSize;
static u32 __AR_StackPointer;
static u32 __AR_FreeBlocks;
static u32 *__AR_BlockLength;
static volatile BOOL __AR_init_flag; /* fzgx-allow: S2 SDK asynchronous state */

ARCallback ARRegisterDMACallback(ARCallback callback) {
    ARCallback old = __AR_Callback;
    BOOL enabled = OSDisableInterrupts();
    __AR_Callback = callback;
    OSRestoreInterrupts(enabled);
    return old;
}

u32 ARGetDMAStatus(void) {
    u32 status;
    u32 interrupt_state;
    interrupt_state = OSDisableInterrupts();
    status = __DSPRegs[5] & 0x200;
    OSRestoreInterrupts(interrupt_state);
    return status;
}

void ARStartDMA(u32 type, uintptr_t mainmem_addr, u32 aram_addr, u32 length) {
    BOOL enabled;
    enabled = OSDisableInterrupts();
    __DSPRegs[16] = (u16)(__DSPRegs[16] & ~0x3ff) | (u16)(mainmem_addr >> 16);
    __DSPRegs[17] = (u16)(__DSPRegs[17] & ~0xffe0) | (u16)(mainmem_addr & 0xffff);
    __DSPRegs[18] = (u16)(__DSPRegs[18] & ~0x3ff) | (u16)(aram_addr >> 16);
    __DSPRegs[19] = (u16)(__DSPRegs[19] & ~0xffe0) | (u16)(aram_addr & 0xffff);
    __DSPRegs[20] = (u16)((__DSPRegs[20] & ~0x8000) | (type << 15));
    __DSPRegs[20] = (u16)(__DSPRegs[20] & ~0x3ff) | (u16)(length >> 16);
    __DSPRegs[21] = (u16)(__DSPRegs[21] & ~0xffe0) | (u16)(length & 0xffff);
    OSRestoreInterrupts(enabled);
}


u32 ARAlloc(u32 value) {
    register u32 previous;
    u32 state;

    state = OSDisableInterrupts();
    previous = __AR_StackPointer;
    __AR_StackPointer += value;
    *__AR_BlockLength = value;
    __AR_BlockLength = (u32 *)((u8 *)__AR_BlockLength + 4);
    __AR_FreeBlocks = __AR_FreeBlocks - 1;
    OSRestoreInterrupts(state);
    return previous;
}

u32 ARFree(u32 *length) {
    u32 state = OSDisableInterrupts();
    __AR_BlockLength = (u32 *)((u8 *)__AR_BlockLength - 4);
    if (length != 0) {
        *length = *__AR_BlockLength;
    }
    {
        u32 value = *__AR_BlockLength;
        __AR_StackPointer = __AR_StackPointer - value;
        __AR_FreeBlocks = __AR_FreeBlocks + 1;
    }
    OSRestoreInterrupts(state);
    return __AR_StackPointer;
}


void OSRegisterVersion(const char *id);

__OSInterruptHandler __OSSetInterruptHandler(__OSInterrupt interrupt, __OSInterruptHandler handler);

#if VERSION == VERSION_PAL
const char *__ARVersion = "<< Dolphin SDK - AR\trelease build: Apr 17 2003 12:33:55 (0x2301) >>";
#else
const char *__ARVersion = "<< Dolphin SDK - AR\trelease build: Sep  5 2002 05:34:27 (0x2301) >>";
#endif


// Hardware or OS state can change asynchronously.

void __ARHandler(__OSInterrupt interrupt, OSContext *context);

void __ARChecksize(void);

u32 ARInit(u32 *stack_index_addr, u32 num_entries) {
    BOOL old;
    u16 refresh;
    if (__AR_init_flag == 1) {
        return 0x4000;
    }
    OSRegisterVersion(__ARVersion);
    old = OSDisableInterrupts();
    __AR_Callback = 0;
    __OSSetInterruptHandler(6, __ARHandler);
    __OSUnmaskInterrupts((0x80000000u >> (6)));
    __AR_StackPointer = 0x4000;
    __AR_FreeBlocks = num_entries;
    __AR_BlockLength = stack_index_addr;
    refresh = (u16)(__DSPRegs[13] & 0x000000ff);
    __DSPRegs[13] = (u16)((__DSPRegs[13] & ~0x000000ff) | (refresh & 0x000000ff));
    __ARChecksize();
    __AR_init_flag = 1;
    OSRestoreInterrupts(old);
    return __AR_StackPointer;
}

void __ARHandler(__OSInterrupt interrupt, OSContext *context) {
    OSContext exceptionContext;
    u16 dsp_control;
    dsp_control = __DSPRegs[5];
    dsp_control = (u16)((dsp_control & ~0x00000088) | 0x20);
    __DSPRegs[5] = dsp_control;
    OSClearContext(&exceptionContext);
    OSSetCurrentContext(&exceptionContext);
    if (__AR_Callback) {
        (*__AR_Callback)();
    }
    OSClearContext(&exceptionContext);
    OSSetCurrentContext(context);
}

#include "msl/string.h"
extern void PPCSync(void);

#if VERSION == VERSION_PAL
void __ARClearInterrupt(void);
#endif




#if VERSION == VERSION_PAL
/* PAL's SDK build keeps these two as ordinary functions between __ARHandler and __ARChecksize. */
void __ARClearInterrupt(void) {
    u16 dsp_control;
    dsp_control = __DSPRegs[5];
    dsp_control = (u16)((dsp_control & ~(0x00000080 | 0x00000008)) | 0x00000020);
    __DSPRegs[5] = dsp_control;
}

u16 __ARGetInterruptStatus(void) {
    return (u16)(__DSPRegs[5] & 0x00000020);
}
#else
static inline void __ARClearInterrupt(void) {
    u16 dsp_control;
    dsp_control = __DSPRegs[5];
    dsp_control = (u16)((dsp_control & ~(0x00000080 | 0x00000008)) | 0x00000020);
    __DSPRegs[5] = dsp_control;
}
#endif

static inline void __ARWaitForDMA(void) {
    while (__DSPRegs[5] & 0x0200) {
    }
}

static inline void __ARWriteDMA(uintptr_t mmem_addr, u32 aram_addr, u32 length) {
    __DSPRegs[16] = (u16)((__DSPRegs[16] & ~0x03ff) | (u16)(mmem_addr >> 16));
    __DSPRegs[16 + 1] = (u16)((__DSPRegs[16 + 1] & ~0xffe0) | (u16)(mmem_addr & 0xffff));
    __DSPRegs[18] = (u16)((__DSPRegs[18] & ~0x03ff) | (u16)(aram_addr >> 16));
    __DSPRegs[18 + 1] = (u16)((__DSPRegs[18 + 1] & ~0xffe0) | (u16)(aram_addr & 0xffff));
    __DSPRegs[20] = (u16)(__DSPRegs[20] & ~0x8000);
    __DSPRegs[20] = (u16)((__DSPRegs[20] & ~0x03ff) | (u16)(length >> 16));
    __DSPRegs[20 + 1] = (u16)((__DSPRegs[20 + 1] & ~0xffe0) | (u16)(length & 0xffff));
    __ARWaitForDMA();
    __ARClearInterrupt();
}

static inline void __ARReadDMA(uintptr_t mmem_addr, u32 aram_addr, u32 length) {
    __DSPRegs[16] = (u16)((__DSPRegs[16] & ~0x03ff) | (u16)(mmem_addr >> 16));
    __DSPRegs[16 + 1] = (u16)((__DSPRegs[16 + 1] & ~0xffe0) | (u16)(mmem_addr & 0xffff));
    __DSPRegs[18] = (u16)((__DSPRegs[18] & ~0x03ff) | (u16)(aram_addr >> 16));
    __DSPRegs[18 + 1] = (u16)((__DSPRegs[18 + 1] & ~0xffe0) | (u16)(aram_addr & 0xffff));
    __DSPRegs[20] = (u16)(__DSPRegs[20] | 0x8000);
    __DSPRegs[20] = (u16)((__DSPRegs[20] & ~0x03ff) | (u16)(length >> 16));
    __DSPRegs[20 + 1] = (u16)((__DSPRegs[20 + 1] & ~0xffe0) | (u16)(length & 0xffff));
    __ARWaitForDMA();
    __ARClearInterrupt();
}

void __ARChecksize(void) {
    u8 test_data_pad[0x20 + 31];
    u8 dummy_data_pad[0x20 + 31];
    u8 buffer_pad[0x20 + 31];
    u8 save_pad_1[0x20 + 31];
    u8 save_pad_2[0x20 + 31];
    u8 save_pad_3[0x20 + 31];
    u8 save_pad_4[0x20 + 31];
    u8 save_pad_5[0x20 + 31];
    u32 *test_data;
    u32 *dummy_data;
    u32 *buffer;
    u32 *save1;
    u32 *save2;
    u32 *save3;
    u32 *save4;
    u32 *save5;
    u16 ARAM_mode = 0;
    u32 ARAM_size = 0;
    u32 i;
    while (!(__DSPRegs[11] & 1))
        ;
    ARAM_mode = 3;
    ARAM_size = __AR_InternalSize = 0x1000000;
    __DSPRegs[9] = (u16)((__DSPRegs[9] & ~(0x00000007 | 0x00000038)) | 0x20 | 2 | 1);
    test_data = (u32 *)((((uintptr_t)((uintptr_t)(test_data_pad)) + 32 - 1) & ~(32 - 1)));
    dummy_data = (u32 *)((((uintptr_t)((uintptr_t)(dummy_data_pad)) + 32 - 1) & ~(32 - 1)));
    buffer = (u32 *)((((uintptr_t)((uintptr_t)(buffer_pad)) + 32 - 1) & ~(32 - 1)));
    save1 = (u32 *)((((uintptr_t)((uintptr_t)(save_pad_1)) + 32 - 1) & ~(32 - 1)));
    save2 = (u32 *)((((uintptr_t)((uintptr_t)(save_pad_2)) + 32 - 1) & ~(32 - 1)));
    save3 = (u32 *)((((uintptr_t)((uintptr_t)(save_pad_3)) + 32 - 1) & ~(32 - 1)));
    save4 = (u32 *)((((uintptr_t)((uintptr_t)(save_pad_4)) + 32 - 1) & ~(32 - 1)));
    save5 = (u32 *)((((uintptr_t)((uintptr_t)(save_pad_5)) + 32 - 1) & ~(32 - 1)));
    for (i = 0; i < 8; i++) {
        *(test_data + i) = 0xdeadbeef;
        *(dummy_data + i) = 0xbad0bad0;
    }
    DCFlushRange((void *)test_data, 0x20);
    DCFlushRange((void *)dummy_data, 0x20);
    __AR_ExpansionSize = 0;
    DCInvalidateRange((void *)save1, 0x20);
    __ARReadDMA((uintptr_t)save1, ARAM_size + 0, 0x20);
    PPCSync();
    __ARWriteDMA((uintptr_t)test_data, ARAM_size + 0x0000000, 0x20);
    memset((void *)buffer, 0, 0x20);
    DCFlushRange((void *)buffer, 0x20);
    __ARReadDMA((uintptr_t)buffer, ARAM_size + 0x0000000, 0x20);
    PPCSync();
    if (buffer[0] == test_data[0]) {
        DCInvalidateRange((void *)save2, 0x20);
        __ARReadDMA((uintptr_t)save2, ARAM_size + 0x0200000, 0x20);
        PPCSync();
        DCInvalidateRange((void *)save3, 0x20);
        __ARReadDMA((uintptr_t)save3, ARAM_size + 0x1000000, 0x20);
        PPCSync();
        DCInvalidateRange((void *)save4, 0x20);
        __ARReadDMA((uintptr_t)save4, ARAM_size + 0x0000200, 0x20);
        PPCSync();
        DCInvalidateRange((void *)save5, 0x20);
        __ARReadDMA((uintptr_t)save5, ARAM_size + 0x0400000, 0x20);
        PPCSync();
        __ARWriteDMA((uintptr_t)dummy_data, ARAM_size + 0x0200000, 0x20);
        __ARWriteDMA((uintptr_t)test_data, ARAM_size + 0x0000000, 0x20);
        memset((void *)buffer, 0, 0x20);
        DCFlushRange((void *)buffer, 0x20);
        __ARReadDMA((uintptr_t)buffer, ARAM_size + 0x0200000, 0x20);
        PPCSync();
        if (buffer[0] == test_data[0]) {
            __ARWriteDMA((uintptr_t)save1, ARAM_size + 0x0000000, 0x20);
            ARAM_mode |= 0 << 1;
            ARAM_size += 0x0200000;
            __AR_ExpansionSize = 0x0200000;
        } else {
            __ARWriteDMA((uintptr_t)dummy_data, ARAM_size + 0x1000000, 0x20);
            __ARWriteDMA((uintptr_t)test_data, ARAM_size + 0x0000000, 0x20);
            memset((void *)buffer, 0, 0x20);
            DCFlushRange((void *)buffer, 0x20);
            __ARReadDMA((uintptr_t)buffer, ARAM_size + 0x1000000, 0x20);
            PPCSync();
            if (buffer[0] == test_data[0]) {
                __ARWriteDMA((uintptr_t)save1, ARAM_size + 0x0000000, 0x20);
                __ARWriteDMA((uintptr_t)save2, ARAM_size + 0x0200000, 0x20);
                ARAM_mode |= 4 << 1;
                ARAM_size += 0x0400000;
                __AR_ExpansionSize = 0x0400000;
            } else {
                __ARWriteDMA((uintptr_t)dummy_data, ARAM_size + 0x0000200, 0x20);
                __ARWriteDMA((uintptr_t)test_data, ARAM_size + 0x0000000, 0x20);
                memset((void *)buffer, 0, 0x20);
                DCFlushRange((void *)buffer, 0x20);
                __ARReadDMA((uintptr_t)buffer, ARAM_size + 0x0000200, 0x20);
                PPCSync();
                if (buffer[0] == test_data[0]) {
                    __ARWriteDMA((uintptr_t)save1, ARAM_size + 0x0000000, 0x20);
                    __ARWriteDMA((uintptr_t)save2, ARAM_size + 0x0200000, 0x20);
                    __ARWriteDMA((uintptr_t)save3, ARAM_size + 0x1000000, 0x20);
                    ARAM_mode |= 8 << 1;
                    ARAM_size += 0x0800000;
                    __AR_ExpansionSize = 0x0800000;
                } else {
                    __ARWriteDMA((uintptr_t)dummy_data, ARAM_size + 0x0400000, 0x20);
                    __ARWriteDMA((uintptr_t)test_data, ARAM_size + 0x0000000, 0x20);
                    memset((void *)buffer, 0, 0x20);
                    DCFlushRange((void *)buffer, 0x20);
                    __ARReadDMA((uintptr_t)buffer, ARAM_size + 0x0400000, 0x20);
                    PPCSync();
                    if (buffer[0] == test_data[0]) {
                        __ARWriteDMA((uintptr_t)save1, ARAM_size + 0x0000000, 0x20);
                        __ARWriteDMA((uintptr_t)save2, ARAM_size + 0x0200000, 0x20);
                        __ARWriteDMA((uintptr_t)save3, ARAM_size + 0x1000000, 0x20);
                        __ARWriteDMA((uintptr_t)save4, ARAM_size + 0x0000200, 0x20);
                        ARAM_mode |= 12 << 1;
                        ARAM_size += 0x1000000;
                        __AR_ExpansionSize = 0x1000000;
                    } else {
                        __ARWriteDMA((uintptr_t)save1, ARAM_size + 0x0000000, 0x20);
                        __ARWriteDMA((uintptr_t)save2, ARAM_size + 0x0200000, 0x20);
                        __ARWriteDMA((uintptr_t)save3, ARAM_size + 0x1000000, 0x20);
                        __ARWriteDMA((uintptr_t)save4, ARAM_size + 0x0000200, 0x20);
                        __ARWriteDMA((uintptr_t)save5, ARAM_size + 0x0400000, 0x20);
                        ARAM_mode |= 16 << 1;
                        ARAM_size += 0x2000000;
                        __AR_ExpansionSize = 0x2000000;
                    }
                }
            }
        }
        __DSPRegs[9] = (u16)((__DSPRegs[9] & ~(0x07 | 0x38)) | ARAM_mode);
    }
    *(u32 *)((void *)((u32)(0x00D0) + (0xC000 << 16))) = ARAM_size;
    __AR_Size = ARAM_size;
}
