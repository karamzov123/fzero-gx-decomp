/* Built with -use_lmw_stmw on (MetroTRK's library setting, on every C unit in src/dol/trk). */
#include "types.h"
#include "dol/trk_state.h"
#include "msl/string.h"
#include "version.h"

typedef enum {
    DS_NoError = 0x0,
    DS_StepError = 0x1,
    DS_ParameterError = 0x2,
    DS_EventQueueFull = 0x100,
    DS_NoMessageBufferAvailable = 0x300,
    DS_MessageBufferOverflow = 0x301,
    DS_MessageBufferReadError = 0x302,
    DS_DispatchError = 0x500,
    DS_InvalidMemory = 0x700,
    DS_InvalidRegister = 0x701,
    DS_CWDSException = 0x702,
    DS_UnsupportedError = 0x703,
    DS_InvalidProcessID = 0x704,
    DS_InvalidThreadID = 0x705,
    DS_OSError = 0x706,
    DS_Error800 = 0x800,
} DSError;

typedef enum {
    NUBEVENT_Null = 0,
    NUBEVENT_Shutdown = 1,
    NUBEVENT_Request = 2,
    NUBEVENT_Breakpoint = 3,
    NUBEVENT_Exception = 4,
    NUBEVENT_Support = 5,
} NubEventType;

typedef enum {
    VALIDMEM_Readable = 0,
    VALIDMEM_Writeable = 1,
} ValidMemoryOptions;

typedef int MessageBufferID;
typedef u32 NubEventID;

typedef struct TRKEvent {
    NubEventType eventType;
    NubEventID eventID;
    MessageBufferID msgBufID;
} TRKEvent;

typedef struct TRKBuffer {
    u32 mutex;
    BOOL isInUse;
    u32 length;
    u32 position;
    u8 data[0x880];
} TRKBuffer;

typedef struct StopInfo_PPC {
    u32 PC;
    u32 PCInstruction;
    u16 exceptionID;
} StopInfo_PPC;

typedef struct TRKExceptionStatus {
    StopInfo_PPC exceptionInfo;
    u8 inTRK;
    u8 exceptionDetected;
} TRKExceptionStatus;

typedef struct TRKStepStatus {
    s32 active;
    s32 type;
    u32 count;
    u32 rangeStart;
    u32 rangeEnd;
} TRKStepStatus;

typedef struct ASMTemplate {
    u32 code[10];
} ASMTemplate;

typedef struct memRange {
    u8 *start;
    u8 *end;
    BOOL readable;
    BOOL writeable;
} memRange;

u16 TRK_saved_exceptionID = 0;
TRKState gTRKState;
ProcessorState_PPC gTRKCPUState;
u8 gTRKRestoreFlags[9] = {0, 0, 0, 0, 0, 0, 0, 0, 0};
TRKExceptionStatus gTRKExceptionStatus = {{0, 0, 0}, TRUE, FALSE};
TRKStepStatus gTRKStepStatus = {FALSE, 0, 0, 0, 0};
u8 trk_stub_scratch[20];

const memRange gTRKMemMap[1] = {{NULL, (u8 *)-1, TRUE, TRUE}};
const ASMTemplate trk_spr_stub_template = {0x60000000, 0x60000000, 0x60000000, 0x60000000, 0x60000000, 0x60000000, 0x60000000, 0x60000000, 0x60000000, 0x60000000};
const ASMTemplate trk_ps_stub_template = {0x60000000, 0x60000000, 0x60000000, 0x60000000, 0x60000000, 0x60000000, 0x60000000, 0x60000000, 0x60000000, 0x60000000};
const ASMTemplate trk_fp_stub_template = {0x60000000, 0x60000000, 0x60000000, 0x60000000, 0x60000000, 0x60000000, 0x60000000, 0x60000000, 0x60000000, 0x60000000};

extern void TRKConstructEvent(TRKEvent *, NubEventType);
extern DSError TRKPostEvent(TRKEvent *);
extern u32 HandleOpenFileSupportRequest(const char *name, u8 type, u32 *handle, s32 *io_result);
extern s32 HandleCloseFileSupportRequest(void *request, u32 *io_result);
extern u32 HandlePositionFileSupportRequest(u32 handle, s32 *offset, u8 origin, s32 *io_result);
extern DSError TRKSuppAccessFile(u32 file_handle, u8 *data, u32 *count, void *io_result, BOOL need_reply, BOOL read);
extern void TRK_flush_cache(void *address, u32 size);
extern u32 MWTRACE(u32, ...);
extern DSError TRKAppendBuffer_ui8(TRKBuffer *buffer, const u8 *data, int count);
extern s32 TRKDoNotifyStopped(s32);
extern DSError TRKAppendBuffer1_ui64(TRKBuffer *buffer, const u64 data);
extern DSError TRKReadBuffer1_ui64(TRKBuffer *buffer, u64 *data);
extern DSError TRKAppendBuffer_ui32(TRKBuffer *buffer, const u32 *data, int count);
extern DSError TRKReadBuffer_ui32(TRKBuffer *buffer, u32 *data, int count);
extern u32 TRKTargetTranslate(u32);

u8 gTRKSaveState[148];
void TRKUARTInterruptHandler(void);
void TRKSaveExtended1Block(void);
void TRKRestoreExtended1Block(void);
void TRKPostInterruptEvent(void);
void TRKInterruptHandlerEnableInterrupts(void);
void TRKExceptionHandler(void);

/* MetroTRK Processor/ppc/Generic/targimpl.c: the MSR accessors, the MSR-switching byte copy,
 * the interrupt/exception entry points, TRKSwapAndGo and the trap stubs are CodeWarrior asm
 * functions in the original (mfmsr/mtmsr, SPRG and SRR access, rfi, tw traps, no compiler
 * frames); the target support routines are C. */
#ifdef __MWERKS__
asm u32 __TRK_get_MSR(void) {
    nofralloc
    mfmsr r3
    blr
}
#else
u32 __TRK_get_MSR(void) {  return 0; }
#endif

#ifdef __MWERKS__
asm void __TRK_set_MSR(register u32 msr) {
    nofralloc
    mtmsr r3
    blr
}
#else
void __TRK_set_MSR(u32 msr) { (void)msr; }
#endif

#ifdef __MWERKS__
asm void TRK_ppc_memcpy(register u32 dst, register u32 src, register u32 n, register u32 writeMsr, register u32 readMsr) {
    nofralloc
    mfmsr r8
    li r10, 0x0
copy_loop:
    cmpw r10, r5
    beq copy_done
    mtmsr r7
    sync
    lbzx r9, r10, r4
    mtmsr r6
    sync
    stbx r9, r10, r3
    addi r10, r10, 0x1
    b copy_loop
copy_done:
    mtmsr r8
    sync
    blr
}
#else
void TRK_ppc_memcpy(uintptr_t dst, uintptr_t src, u32 n, u32 writeMsr, u32 readMsr) { (void)dst; (void)src; (void)n; (void)writeMsr; (void)readMsr; }
#endif

#ifdef __MWERKS__
asm void TRKInterruptHandler(void) {
    nofralloc
    mtsrr0 r2
    mtsrr1 r4
    mfsprg r4, 3
    mfcr r2
    mtsprg 3, r2
    lis r2, gTRKState@h
    ori r2, r2, gTRKState@l
    lwz r2, 0x8c(r2)
    ori r2, r2, 0x8002
    xori r2, r2, 0x8002
    sync
    mtmsr r2
    sync
    lis r2, TRK_saved_exceptionID@h
    ori r2, r2, TRK_saved_exceptionID@l
    sth r3, 0x0(r2)
    cmpwi r3, 0x500
    bne handle_exception
    lis r2, gTRKCPUState@h
    ori r2, r2, gTRKCPUState@l
    mflr r3
    stw r3, 0x42c(r2)
    bl TRKUARTInterruptHandler
    lis r2, gTRKCPUState@h
    ori r2, r2, gTRKCPUState@l
    lwz r3, 0x42c(r2)
    mtlr r3
    lis r2, gTRKState@h
    ori r2, r2, gTRKState@l
    lwz r2, 0xa0(r2)
    lbz r2, 0x0(r2)
    cmpwi r2, 0x0
    beq return_from_interrupt
    lis r2, gTRKExceptionStatus@h
    ori r2, r2, gTRKExceptionStatus@l
    lbz r2, 0xc(r2)
    cmpwi r2, 0x1
    beq return_from_interrupt
    lis r2, gTRKState@h
    ori r2, r2, gTRKState@l
    li r3, 0x1
    stb r3, 0x9c(r2)
    b handle_exception
return_from_interrupt:
    lis r2, gTRKSaveState@h
    ori r2, r2, gTRKSaveState@l
    lwz r3, 0x88(r2)
    mtcrf 255, r3
    lwz r3, 0xc(r2)
    lwz r2, 0x8(r2)
    rfi
handle_exception:
    lis r2, TRK_saved_exceptionID@h
    ori r2, r2, TRK_saved_exceptionID@l
    lhz r3, 0x0(r2)
    lis r2, gTRKExceptionStatus@h
    ori r2, r2, gTRKExceptionStatus@l
    lbz r2, 0xc(r2)
    cmpwi r2, 0x0
    bne TRKExceptionHandler
    lis r2, gTRKCPUState@h
    ori r2, r2, gTRKCPUState@l
    stw r0, 0x0(r2)
    stw r1, 0x4(r2)
    mfsprg r0, 1
    stw r0, 0x8(r2)
    sth r3, 0x2f8(r2)
    sth r3, 0x2fa(r2)
    mfsprg r0, 2
    stw r0, 0xc(r2)
    stmw r4, 0x10(r2)
    mfsrr0 r27
    mflr r28
    mfsprg r29, 3
    mfctr r30
    mfxer r31
    stmw r27, 0x80(r2)
    bl TRKSaveExtended1Block
    lis r2, gTRKExceptionStatus@h
    ori r2, r2, gTRKExceptionStatus@l
    li r3, 0x1
    stb r3, 0xc(r2)
    lis r2, gTRKState@h
    ori r2, r2, gTRKState@l
    lwz r0, 0x8c(r2)
    sync
    mtmsr r0
    sync
    lwz r0, 0x80(r2)
    mtlr r0
    lwz r0, 0x84(r2)
    mtctr r0
    lwz r0, 0x88(r2)
    mtxer r0
    lwz r0, 0x94(r2)
    mtdsisr r0
    lwz r0, 0x90(r2)
    mtdar r0
    lmw r3, 0xc(r2)
    lwz r0, 0x0(r2)
    lwz r1, 0x4(r2)
    lwz r2, 0x8(r2)
    b TRKPostInterruptEvent
}
#else
void TRKInterruptHandler(void) {  }
#endif

#ifdef __MWERKS__
asm void TRKExceptionHandler(void) {
    nofralloc
    lis r2, gTRKExceptionStatus@h
    ori r2, r2, gTRKExceptionStatus@l
    sth r3, 0x8(r2)
    mfsrr0 r3
    stw r3, 0x0(r2)
    lhz r3, 0x8(r2)
    cmpwi r3, 0x200
    beq skip_instruction
    cmpwi r3, 0x300
    beq skip_instruction
    cmpwi r3, 0x400
    beq skip_instruction
    cmpwi r3, 0x600
    beq skip_instruction
    cmpwi r3, 0x700
    beq skip_instruction
    cmpwi r3, 0x800
    beq skip_instruction
    cmpwi r3, 0x1000
    beq skip_instruction
    cmpwi r3, 0x1100
    beq skip_instruction
    cmpwi r3, 0x1200
    beq skip_instruction
    cmpwi r3, 0x1300
    beq skip_instruction
    b set_exception_flag
skip_instruction:
    mfsrr0 r3
    addi r3, r3, 0x4
    mtsrr0 r3
set_exception_flag:
    lis r2, gTRKExceptionStatus@h
    ori r2, r2, gTRKExceptionStatus@l
    li r3, 0x1
    stb r3, 0xd(r2)
    mfsprg r3, 3
    mtcrf 255, r3
    mfsprg r2, 1
    mfsprg r3, 2
    rfi
}
#else
void TRKExceptionHandler(void) {  }
#endif

#ifdef __MWERKS__
asm void TRKSwapAndGo(void) {
    nofralloc
    lis r3, gTRKState@h
    ori r3, r3, gTRKState@l
    stmw r0, 0x0(r3)
    mfmsr r0
    stw r0, 0x8c(r3)
    mflr r0
    stw r0, 0x80(r3)
    mfctr r0
    stw r0, 0x84(r3)
    mfxer r0
    stw r0, 0x88(r3)
    mfdsisr r0
    stw r0, 0x94(r3)
    mfdar r0
    stw r0, 0x90(r3)
    li r1, -0x7ffe
    nor r1, r1, r1
    mfmsr r3
    and r3, r3, r1
    mtmsr r3
    lis r2, gTRKState@h
    ori r2, r2, gTRKState@l
    lwz r2, 0xa0(r2)
    lbz r2, 0x0(r2)
    cmpwi r2, 0x0
    beq restore_target
    lis r2, gTRKState@h
    ori r2, r2, gTRKState@l
    li r3, 0x1
    stb r3, 0x9c(r2)
    b TRKInterruptHandlerEnableInterrupts
restore_target:
    lis r2, gTRKExceptionStatus@h
    ori r2, r2, gTRKExceptionStatus@l
    li r3, 0x0
    stb r3, 0xc(r2)
    bl TRKRestoreExtended1Block
    lis r2, gTRKCPUState@h
    ori r2, r2, gTRKCPUState@l
    lmw r27, 0x80(r2)
    mtsrr0 r27
    mtlr r28
    mtcrf 255, r29
    mtctr r30
    mtxer r31
    lmw r3, 0xc(r2)
    lwz r0, 0x0(r2)
    lwz r1, 0x4(r2)
    lwz r2, 0x8(r2)
    rfi
}
#else
void TRKSwapAndGo(void) {  }
#endif

#ifdef __MWERKS__
asm void TRKInterruptHandlerEnableInterrupts(void) {
    nofralloc
    lis r2, gTRKState@h
    ori r2, r2, gTRKState@l
    lwz r0, 0x8c(r2)
    sync
    mtmsr r0
    sync
    lwz r0, 0x80(r2)
    mtlr r0
    lwz r0, 0x84(r2)
    mtctr r0
    lwz r0, 0x88(r2)
    mtxer r0
    lwz r0, 0x94(r2)
    mtdsisr r0
    lwz r0, 0x90(r2)
    mtdar r0
    lmw r3, 0xc(r2)
    lwz r0, 0x0(r2)
    lwz r1, 0x4(r2)
    lwz r2, 0x8(r2)
    b TRKPostInterruptEvent
}
#else
void TRKInterruptHandlerEnableInterrupts(void) {  }
#endif

DSError TRKTargetReadInstruction(void *data, u32 start);
s32 TRKTargetAccessMemory(uintptr_t buffer, u32 start, u32 *lengthPtr, u32 unused_value, s32 read);
DSError TRKValidMemory32(const void *addr, size_t length, ValidMemoryOptions readWriteable);

#if VERSION != VERSION_USA
/* FPSCR through f31, which stays saved as a double and as a paired single. Both are asm
 * functions in MetroTRK's targimpl.c (zeldaret/tp, CC0, dcb97bed); the USA library lacks them. */
#ifdef __MWERKS__
asm void ReadFPSCR(register f64 *value) {
    nofralloc
    stwu r1, -0x40(r1)
    stfd f31, 0x10(r1)
    psq_st f31, 0x20(r1), 0, 0
    mffs f31
    stfd f31, 0x0(r3)
    psq_l f31, 0x20(r1), 0, 0
    lfd f31, 0x10(r1)
    addi r1, r1, 0x40
    blr
}
#else
void ReadFPSCR(f64 *value) { (void)value; }
#endif

#ifdef __MWERKS__
asm void WriteFPSCR(register f64 *value) {
    nofralloc
    stwu r1, -0x40(r1)
    stfd f31, 0x10(r1)
    psq_st f31, 0x20(r1), 0, 0
    lfd f31, 0x0(r3)
    mtfsf 0xff, f31
    psq_l f31, 0x20(r1), 0, 0
    lfd f31, 0x10(r1)
    addi r1, r1, 0x40
    blr
}
#else
void WriteFPSCR(f64 *value) { (void)value; }
#endif
#endif

#if VERSION == VERSION_PAL
extern void TRK__read_aram(register intptr_t c, register u32 start, u32 *length);
extern void TRK__write_aram(register intptr_t c, register u32 start, u32 *length);

DSError TRKTargetAccessARAM(uintptr_t data, u32 start, u32 *length, BOOL read) {
    DSError error = 0;
    TRKExceptionStatus status = gTRKExceptionStatus;

    gTRKExceptionStatus.exceptionDetected = 0;
    if (read) {
        TRK__read_aram(data, start, length);
    } else {
        TRK__write_aram(data, start, length);
    }
    if (gTRKExceptionStatus.exceptionDetected) {
        *length = 0;
        error = 0x702;
    }
    gTRKExceptionStatus = status;
    return error;
}
#endif

void TRKTargetSetInputPendingPtr(void *ptr) {
    gTRKState.inputPendingPtr = ptr;
}

s32 TRKTargetStop(void) {
    gTRKState.isStopped = 1;
    return 0;
}

void TRKTargetSetStopped(u32 stopped) {
    gTRKState.isStopped = stopped;
}

u32 TRKTargetStopped(void) {
    return gTRKState.isStopped;
}

s32 TRKTargetSupportRequest(void) {
    s32 io_result;
    s32 position_copy;
    TRKEvent event;
    u32 *length_ptr;
    s32 state;
    s32 result;

    state = gTRKCPUState.Default.GPR[3];
    if (state != 0xD1 && state != 0xD0 && state != 0xD2 && state != 0xD3 && state != 0xD4) {
        TRKConstructEvent(&event, NUBEVENT_Exception);
        TRKPostEvent(&event);
        return 0;
    }

    if (state == 0xD2) {
        result = HandleOpenFileSupportRequest((const char *)gTRKCPUState.Default.GPR[4], gTRKCPUState.Default.GPR[5], (u32 *)gTRKCPUState.Default.GPR[6], &io_result);
        if (io_result == 0 && result != 0) {
            io_result = 1;
        }
        gTRKCPUState.Default.GPR[3] = io_result;
    } else if (state == 0xD3) {
        result = HandleCloseFileSupportRequest((void *)gTRKCPUState.Default.GPR[4], (void *)&io_result);
        if (io_result == 0 && result != 0) {
            io_result = 1;
        }
        gTRKCPUState.Default.GPR[3] = io_result;
    } else if (state == 0xD4) {
        position_copy = *(s32 *)gTRKCPUState.Default.GPR[5];
        result = HandlePositionFileSupportRequest(gTRKCPUState.Default.GPR[4], &position_copy, gTRKCPUState.Default.GPR[6], &io_result);
        if (io_result == 0 && result != 0) {
            io_result = 1;
        }
        gTRKCPUState.Default.GPR[3] = io_result;
        *(s32 *)gTRKCPUState.Default.GPR[5] = position_copy;
    } else {
        length_ptr = (u32 *)gTRKCPUState.Default.GPR[5];
        result = TRKSuppAccessFile(gTRKCPUState.Default.GPR[4], (void *)gTRKCPUState.Default.GPR[6], length_ptr, &io_result, 1, state == 0xD1 ? 1 : 0);
        if (io_result == 0 && result != 0) {
            io_result = 1;
        }
        gTRKCPUState.Default.GPR[3] = io_result;
        if (state == 0xD1) {
            TRK_flush_cache((void *)gTRKCPUState.Default.GPR[6], *length_ptr);
        }
    }

    gTRKCPUState.Default.PC += 4;
    return result;
}

u32 TRKTargetGetPC(void) {
    return gTRKCPUState.Default.PC;
}

s32 TRKTargetStepOutOfRange(u32 rangeStart, u32 rangeEnd, u32 stepOver) {
    struct { u32 active, type, count, rangeStart, rangeEnd; } *p;
    u32 scratch_word;
    u32 stepType;
    u32 trace_result;

    scratch_word = rangeStart;
    if ((s32)stepOver != 0) {
        scratch_word = 1795;
    } else {
        p = (void *)&gTRKStepStatus;
        p->rangeStart = scratch_word;
        scratch_word = 1;
        p->rangeEnd = rangeEnd;
        p->type = 1;
        p->active = 1;
        trace_result = MWTRACE(scratch_word, (u32)"TargetDoStep()\n");
        scratch_word = trace_result;
        stepType = p->type;
        gTRKCPUState.Extended1.MSR = gTRKCPUState.Extended1.MSR | 1024;
        if ((s32)stepType == 0 || (s32)stepType == 16) {
            struct { u32 active, type, count, rangeStart, rangeEnd; } *step_status = (void *)&gTRKStepStatus;
            scratch_word = step_status->count;
            step_status->count = scratch_word - 1;
        }
        gTRKState.isStopped = 0;
        scratch_word = 0;
    }
    return scratch_word;
}

s32 TRKTargetSingleStep(u32 count, u32 stepOver) {
    TRKStepStatus *p;
    u32 scratch_word;
    u32 stepType;
    u32 trace_result;

    scratch_word = count;
    if ((s32)stepOver != 0) {
        scratch_word = 1795;
    } else {
        p = &gTRKStepStatus;
        p->count = scratch_word;
        scratch_word = 1;
        p->type = 0;
        p->active = 1;
        trace_result = MWTRACE(scratch_word, (u32)"TargetDoStep()\n");
        scratch_word = trace_result;
        stepType = p->type;
        gTRKCPUState.Extended1.MSR = gTRKCPUState.Extended1.MSR | 1024;
        if (p->type == 0 || (s32)stepType == 16) {
            scratch_word = p->count;
            p->count = scratch_word - 1;
        }
        scratch_word = 0;
        gTRKState.isStopped = 0;
    }
    return scratch_word;
}

void TRKTargetAddExceptionInfo(TRKBuffer *buffer) {
    struct { u32 instruction; } header;
    struct {
        u32 length;
        u8 type;
        u8 pad_5[3];
        u32 status;
        u32 header;
        u32 exception;
        u8 rest[0x2c];
    } data;
    u32 status;
    TRKBuffer *saved_arg;

    saved_arg = buffer;
    memset(&data, 0, 0x40);
    data.length = 0x40;
    data.type = 0x91;
    status = gTRKExceptionStatus.exceptionInfo.PC;
    data.status = status;
    TRKTargetReadInstruction(&header, status);
    data.header = header.instruction;
    data.exception = gTRKExceptionStatus.exceptionInfo.exceptionID;
    TRKAppendBuffer_ui8(saved_arg, (void *)&data, 0x40);
}

void TRKTargetAddStopInfo(TRKBuffer *buffer) {
    struct {
        u32 length;
        u8 type;
        u8 pad_5[3];
        u32 state;
        u32 header;
        u32 cpu;
        u8 rest[0x30];
    } data;
    u32 header;

    memset(&data, 0, 0x40);
    data.length = 0x40;
    data.type = 0x90;
    data.state = gTRKCPUState.Default.PC;
    TRKTargetReadInstruction(&header, gTRKCPUState.Default.PC);
    data.header = header;
    data.cpu = gTRKCPUState.Extended1.exceptionID & 0xffff;
    TRKAppendBuffer_ui8(buffer, (void *)&data, 0x40);
}

s32 TRKTargetInterrupt(TRKEvent *event) {
    ProcessorState_PPC *p_cpu;
    s32 result;
    s32 done;
    s32 stepType;

    result = 0;
    switch (event->eventType) {
    case NUBEVENT_Breakpoint:
    case NUBEVENT_Exception:
        if (gTRKStepStatus.active != 0) {
            p_cpu = &gTRKCPUState;
            p_cpu->Extended1.MSR = p_cpu->Extended1.MSR & ~0x400;
            done = 1;
            if (gTRKStepStatus.active != 0 && (p_cpu->Extended1.exceptionID & 0xFFFF) == 0xD00) {
                switch (gTRKStepStatus.type) {
                case 0:
                    if (gTRKStepStatus.count != 0) {
                        done = 0;
                    }
                    break;
                case 1:
                    if (p_cpu->Default.PC >= gTRKStepStatus.rangeStart &&
                        p_cpu->Default.PC <= gTRKStepStatus.rangeEnd) {
                        done = 0;
                    }
                    break;
                }
            }
            if (done != 0) {
                gTRKStepStatus.active = 0;
            } else {
                gTRKStepStatus.active = 1;
                MWTRACE(1, (u32)"TargetDoStep()\n");
                stepType = gTRKStepStatus.type;
                p_cpu->Extended1.MSR = p_cpu->Extended1.MSR | 0x400;
                if (stepType == 0 || stepType == 16) {
                    gTRKStepStatus.count--;
                }
                gTRKState.isStopped = 0;
            }
        }
        if (gTRKStepStatus.active == 0) {
            gTRKState.isStopped = 1;
            result = TRKDoNotifyStopped(0x90);
        }
        break;
    }
    return result;
}

void TRKPostInterruptEvent(void) {
    NubEventType eventType;
    TRKEvent event;
    u32 inst;
    if (gTRKState.inputActivated) {
        gTRKState.inputActivated = 0;
    } else {
        switch (gTRKCPUState.Extended1.exceptionID & 0xFFFF) {
        case 0xd00:
        case 0x700:
            TRKTargetReadInstruction(&inst, gTRKCPUState.Default.PC);
            if (inst == 0xfe00000) {
                eventType = NUBEVENT_Support;
            } else {
                eventType = NUBEVENT_Breakpoint;
            }
            break;
        default:
            eventType = NUBEVENT_Exception;
            break;
        }
        TRKConstructEvent(&event, eventType);
        TRKPostEvent(&event);
    }
}

s32 TRKTargetAccessExtended2(u32 firstRegister, u32 lastRegister, TRKBuffer *buffer, size_t *bytesReadOrWritten, BOOL readRegisters) {
    TRKExceptionStatus *status;
    u32 sprVal;
    u32 val[2];
    TRKExceptionStatus save;
    ASMTemplate read_hid2_stub;
    ASMTemplate write_hid2_stub;
    ASMTemplate write_gqr_stub;
    ASMTemplate buf_write;
    ASMTemplate buf_read;
    u32 reg;
    s32 err;

    if (lastRegister > 31) {
        return 0x701;
    }

    status = &gTRKExceptionStatus;
    save = *status;
    status->exceptionDetected = 0;

    read_hid2_stub = trk_spr_stub_template;
    read_hid2_stub.code[0] = 0x7C98E2A6;
    read_hid2_stub.code[1] = 0x90830000;
    read_hid2_stub.code[9] = 0x4E800020;
    TRK_flush_cache((void *)(uintptr_t)&read_hid2_stub, 0x28);
    ((void (*)(void *, void *))&read_hid2_stub)(&sprVal, trk_stub_scratch);

    sprVal |= 0xA0000000;

    write_hid2_stub = trk_spr_stub_template;
    write_hid2_stub.code[0] = (0x8083U << 16);
    write_hid2_stub.code[1] = 0x7C98E3A6;
    write_hid2_stub.code[9] = 0x4E800020;
    TRK_flush_cache((void *)(uintptr_t)&write_hid2_stub, 0x28);
    ((void (*)(void *, void *))&write_hid2_stub)(&sprVal, trk_stub_scratch);

    sprVal = 0;

    write_gqr_stub = trk_spr_stub_template;
    write_gqr_stub.code[0] = (0x8083U << 16);
    write_gqr_stub.code[1] = 0x7C90E3A6;
    write_gqr_stub.code[9] = 0x4E800020;
    TRK_flush_cache((void *)(uintptr_t)&write_gqr_stub, 0x28);
    ((void (*)(void *, void *))&write_gqr_stub)(&sprVal, trk_stub_scratch);

    *bytesReadOrWritten = 0;
    err = 0;
    for (reg = firstRegister; reg <= lastRegister && err == 0; reg++, *bytesReadOrWritten += 8) {
        if (readRegisters) {
            buf_write = trk_ps_stub_template;
            buf_write.code[0] = readRegisters ? ((reg << 21) | 0xF0030000) : ((reg << 21) | 0xE0030000);
            buf_write.code[9] = 0x4E800020;
            TRK_flush_cache((void *)(uintptr_t)&buf_write, 0x28);
            ((void (*)(void *, void *))&buf_write)(val, trk_stub_scratch);
            err = TRKAppendBuffer1_ui64(buffer, *(u64 *)val);
        } else {
            TRKReadBuffer1_ui64(buffer, (u64 *)val);
            buf_read = trk_ps_stub_template;
            buf_read.code[0] = readRegisters ? ((reg << 21) | 0xF0030000) : ((reg << 21) | 0xE0030000);
            buf_read.code[9] = 0x4E800020;
            TRK_flush_cache((void *)(uintptr_t)&buf_read, 0x28);
            ((void (*)(void *, void *))&buf_read)(val, trk_stub_scratch);
            err = 0;
        }
    }

    if (status->exceptionDetected != 0) {
        err = 0x702;
        *bytesReadOrWritten = 0;
    }

    gTRKExceptionStatus = save;
    return err;
}

DSError TRKTargetAccessExtended1(u32 firstRegister, u32 lastRegister, TRKBuffer *b, size_t *registersLengthPtr,
                    BOOL read) {
    TRKExceptionStatus tempExceptionStatus;
    int error;
    u32 *data;
    int count;
    if (lastRegister > 0x60) {
        return DS_InvalidRegister;
    }
    tempExceptionStatus = gTRKExceptionStatus;
    gTRKExceptionStatus.exceptionDetected = 0;
    *registersLengthPtr = 0;
    if (firstRegister <= lastRegister) {
        data = (u32 *)&gTRKCPUState.Extended1 + firstRegister;
        count = lastRegister - firstRegister + 1;
        *registersLengthPtr += count * sizeof(u32);
        if (read) {
            error = TRKAppendBuffer_ui32(b, data, count);
        } else {
            if (data <= &gTRKCPUState.Extended1.TBU &&
                (data + count - 1) >= &gTRKCPUState.Extended1.TBL) {
                gTRKRestoreFlags[0] = 1;
            }
            if (data <= &gTRKCPUState.Extended1.DEC &&
                (data + count - 1) >= &gTRKCPUState.Extended1.DEC) {
                *((u8 *)&gTRKRestoreFlags + 1) = 1;
            }
            error = TRKReadBuffer_ui32(b, data, count);
        }
    }
    if (gTRKExceptionStatus.exceptionDetected) {
        *registersLengthPtr = 0;
        error = DS_CWDSException;
    }
    gTRKExceptionStatus = tempExceptionStatus;
    return error;
}

static inline s32 ExecuteInstructions(u64 *value, ASMTemplate *instructions) {
    instructions->code[9] = 0x4E800020;
    TRK_flush_cache((void *)(uintptr_t)instructions, 40);
    ((void (*)(u64 *, void *))instructions)(value, trk_stub_scratch);
    return 0;
}

static inline s32 AccessFPSCR(u64 *value, s32 read) {
    ASMTemplate instructions = trk_spr_stub_template;
    if (read) {
        instructions.code[0] = 0x7C9EFAA6;
        instructions.code[1] = 0x90830000;
    } else {
        instructions.code[0] = (32u << 26) | (4u << 21) | (3u << 16);
        instructions.code[1] = 0x7C9EFBA6;
    }
    return ExecuteInstructions(value, &instructions);
}

static inline s32 AccessFP(u32 reg, u64 *value, s32 read) {
    s32 result = 0;
    ASMTemplate instructions = trk_fp_stub_template;
    if (reg < 32) {
        u32 instruction = (reg << 21) | 0xC8030000;
        if (read) instruction = (reg << 21) | 0xD8030000;
        instructions.code[0] = instruction;
        result = ExecuteInstructions(value, &instructions);
    } else if (reg == 32) {
#if VERSION != VERSION_USA
        if (read) {
            ReadFPSCR((f64 *)value);
        } else {
            WriteFPSCR((f64 *)value);
        }
#endif
        *value &= 0xFFFFFFFFULL;
    } else if (reg == 33) {
        if (!read) *(u32 *)value = ((u32 *)value)[1];
        result = AccessFPSCR(value, read);
        if (read) *value = (u64)*(u32 *)value & 0xFFFFFFFFULL;
    }
    return result;
}

s32 TRKTargetAccessFP(u32 firstRegister, u32 lastRegister, TRKBuffer *buffer, size_t *registersLengthPtr, s32 read) {
    TRKExceptionStatus *p_status;
    TRKExceptionStatus save;
    u64 value;
    u32 reg;
    s32 result;
    if (lastRegister > 33) return 0x701;
    p_status = &gTRKExceptionStatus;
    save = *p_status;
    p_status->exceptionDetected = 0;
    __TRK_set_MSR(__TRK_get_MSR() | 0x2000);
    *registersLengthPtr = 0;
    reg = firstRegister;
    result = 0;
    while (reg <= lastRegister && result == 0) {
        if (read) {
            AccessFP(reg, &value, read);
            result = TRKAppendBuffer1_ui64(buffer, value);
        } else {
            TRKReadBuffer1_ui64(buffer, &value);
            result = AccessFP(reg, &value, read);
        }
        *registersLengthPtr += 8;
        reg++;
    }
    if (p_status->exceptionDetected != 0) {
        *registersLengthPtr = 0;
        result = 0x702;
    }
    gTRKExceptionStatus = save;
    return result;
}

DSError TRKTargetAccessDefault(u32 firstRegister, u32 lastRegister, TRKBuffer *b, size_t *registersLengthPtr,
                               BOOL read) {
    DSError error;
    u32 count;
    u32 *data;
    TRKExceptionStatus tempExceptionStatus;
    if (lastRegister > 0x24) {
        return DS_InvalidRegister;
    }
    tempExceptionStatus = gTRKExceptionStatus;
    gTRKExceptionStatus.exceptionDetected = 0;
    data = gTRKCPUState.Default.GPR + firstRegister;
    count = (lastRegister - firstRegister) + 1;
    *registersLengthPtr = count * sizeof(u32);
    if (read) {
        error = TRKAppendBuffer_ui32(b, data, count);
    } else {
        error = TRKReadBuffer_ui32(b, data, count);
    }
    if (gTRKExceptionStatus.exceptionDetected) {
        *registersLengthPtr = 0;
        error = DS_CWDSException;
    }
    gTRKExceptionStatus = tempExceptionStatus;
    return error;
}

DSError TRKTargetReadInstruction(void *data, u32 start) {
    u32 error;
    u32 length[2];
    u32 access_result;
    length[0] = 4;
    access_result = TRKTargetAccessMemory((uintptr_t)data, start, length, 0, 1);
    error = access_result;
    if ((s32)access_result == 0) {
        if (length[0] != 4) {
            error = 1792;
        }
    }
    return (DSError)error;
}

s32 TRKTargetAccessMemory(uintptr_t buffer, u32 start, u32 *lengthPtr, u32 unused_value, s32 read) {
    TRKExceptionStatus *status;
    TRKExceptionStatus save;
    u32 address;
    u32 error;

    status = &gTRKExceptionStatus;
    save = *status;
    status->exceptionDetected = 0;

    address = TRKTargetTranslate(start);
    error = TRKValidMemory32((const void *)address, *lengthPtr, (ValidMemoryOptions)(read == 0));
    if (error != 0) {
        *lengthPtr = 0;
    } else {
        u32 trkMSR;
        u32 f;
        trkMSR = __TRK_get_MSR();
        f = trkMSR | (gTRKCPUState.Extended1.MSR & 0x10);
        if (read != 0) {
            TRK_ppc_memcpy(buffer, address, *lengthPtr, trkMSR, f);
        } else {
            TRK_ppc_memcpy(address, buffer, *lengthPtr, f, trkMSR);
            TRK_flush_cache((void *)address, *lengthPtr);
            if (start != address) {
                TRK_flush_cache((void *)start, *lengthPtr);
            }
        }
    }
    if (status->exceptionDetected != 0) {
        *lengthPtr = 0;
        error = 0x702;
    }
    gTRKExceptionStatus = save;
    return error;
}

DSError TRKValidMemory32(const void *addr, size_t length, ValidMemoryOptions readWriteable) {
    DSError err = DS_InvalidMemory;
    const u8 *start;
    const u8 *end;
    int i;
    start = addr;
    end = ((const u8 *)addr + (length - 1));
    if (end < start)
        return DS_InvalidMemory;
    for (i = 0; (i < (sizeof(gTRKMemMap) / sizeof(memRange))); i++) {
        if ((start <= gTRKMemMap[i].end) &&
            (end >= gTRKMemMap[i].start)) {
            if (((readWriteable == VALIDMEM_Readable) && !gTRKMemMap[i].readable) ||
                ((readWriteable == VALIDMEM_Writeable) && !gTRKMemMap[i].writeable)) {
                err = DS_InvalidMemory;
            } else {
                err = DS_NoError;
                if (start < gTRKMemMap[i].start)
                    err = TRKValidMemory32(start, (gTRKMemMap[i].start - start),
                                      readWriteable);
                if ((err == DS_NoError) && (end > gTRKMemMap[i].end))
                    err = TRKValidMemory32(gTRKMemMap[i].end,
                                      (end - gTRKMemMap[i].end), readWriteable);
            }
            break;
        }
    }
    return err;
}
