#include "version.h"
#include "msl/string.h"
#include "ppc_intrinsics.h"
extern void __OSInterruptInit(void);
extern void EXIInit(void);
extern void SIInit(void);
extern void __OSThreadInit(void);
extern void EnableMetroTRKInterrupts(void);
#include <dolphin/os.h>
#include <dolphin/dvd.h>
#include <dolphin/os/OSCache.h>
#include <dolphin/os/OSContext.h>
#include <dolphin/os/OSError.h>
#include <dolphin/os/OSInterrupt.h>
#include <dolphin/os/OSTime.h>
#include <dolphin/types.h>
#include <dolphin/base/PPCArch.h>
#include "sdk_addresses.h"


typedef void (*__OSExceptionHandler)(__OSException exception, OSContext *context);

typedef struct OSBootInfo {
    DVDDiskID DVDDiskID;
    u32 magic;
    u32 version;
    u32 memorySize;
    u32 consoleType;
    void *arenaLo;
    void *arenaHi;
    void *FSTLocation;
    u32 FSTMaxLength;
} OSBootInfo;

typedef struct DVDDriveInfo {
    u16 revisionLevel;
    u16 deviceCode;
    u32 releaseDate;
    u8 padding[24];
} DVDDriveInfo;

typedef struct BI2Debug {
    s32 debugMonSize;
    s32 simMemSize;
    u32 argOffset;
    u32 debugFlag;
    int trackLocation;
    int trackSize;
    u32 countryCode;
    u8 unk[8];
    u32 padSpec;
} BI2Debug;

void *memcpy(void *dest, const void *src, size_t n);

void OSReport(const char *msg, ...);

void DBPrintf(char *format, ...);

void *OSGetArenaLo(void);

void OSSetArenaHi(void *newHi);

void OSSetArenaLo(void *newLo);

void OSRegisterVersion(const char *id);

void OSInitAlarm(void);

__OSInterruptHandler __OSSetInterruptHandler(__OSInterrupt interrupt, __OSInterruptHandler handler);

void DVDInit();

BOOL DVDInquiryAsync(DVDCommandBlock *block, DVDDriveInfo *info, DVDCBCallback callback);

extern BOOL __DBIsExceptionMarked(__OSException);

u32 PPCMfhid2(void);

void PPCMthid2(u32 val);

void __OSEVStart(void);

void __OSEVEnd(void);

void __OSEVSetNumber(void);

void __DBVECTOR(void);

void __OSDBINTSTART(void);

void __OSDBINTEND(void);

void __OSDBJUMPEND(void);

__OSExceptionHandler __OSSetExceptionHandler(__OSException exception, __OSExceptionHandler handler);

void OSDefaultExceptionHandler(register __OSException exception, register OSContext *context);

void OSExceptionInit(void);

void ClearArena(void);

void InquiryCallback(s32 result, DVDCommandBlock *block);

void ICFlashInvalidate(void);

void __OSUnhandledException(__OSException exception, OSContext *context, u32 dsisr, u32 dar);

/* Preserve __OSGetDIConfig's linker relocation to the DI bank. */
extern vu32 __DIRegs[16];

extern unsigned char OSDataPool[];











extern u8 __ArenaHi[];

extern u8 __ArenaLo[];

extern char _stack_addr[];

extern void __OSResetSWInterruptHandler();

extern u32 __DVDLongFileNameFlag;

extern u32 __PADSpec;

extern uintptr_t BOOT_REGION_START AT_ADDRESS(FZGX_ADDR_BOOT_REGION_START);

extern uintptr_t BOOT_REGION_END AT_ADDRESS(FZGX_ADDR_BOOT_REGION_END);

AT_EXTERN vu16 __OSDeviceCode AT_ADDRESS(FZGX_ADDR___OSDeviceCode);

static DVDDriveInfo DriveInfo __attribute__((aligned(32)));

static DVDCommandBlock __OSDriveBlock;

#if VERSION == VERSION_PAL
const char *__OSVersion = "<< Dolphin SDK - OS\trelease build: Jul 23 2003 11:27:16 (0x2301) >>";
#else
const char *__OSVersion = "<< Dolphin SDK - OS\trelease build: Mar 17 2003 04:20:41 (0x2301) >>";
#endif

OSTime __OSStartTime;
BOOL __OSInIPL;
void *__OSSavedRegionStart;
void *__OSSavedRegionEnd;
__OSExceptionHandler *OSExceptionTable;
BOOL AreWeInitialized;
f32 ZeroPS[2];
f64 ZeroF;
BOOL __OSIsGcam;
u32 *BI2DebugFlagHolder;
u32 *BI2DebugFlag;
OSBootInfo *BootInfo_801A6748;

/* Assembly in the original: the SDK's os.c writes __OSFPRInit as a CodeWarrior asm
 * function (MSR/HID2 access, paired-single and FPSCR initialisation, no compiler frame). */
#ifdef __MWERKS__
asm void __OSFPRInit(void) {
    nofralloc
    mfmsr r3
    ori r3, r3, 0x2000
    mtmsr r3
    mfspr r3, HID2
    rlwinm. r3, r3, 3, 31, 31
    beq no_paired_singles
    lis r3, ZeroPS@ha
    addi r3, r3, ZeroPS@l
    psq_l f0, 0x0(r3), 0, 0
    ps_mr f1, f0
    ps_mr f2, f0
    ps_mr f3, f0
    ps_mr f4, f0
    ps_mr f5, f0
    ps_mr f6, f0
    ps_mr f7, f0
    ps_mr f8, f0
    ps_mr f9, f0
    ps_mr f10, f0
    ps_mr f11, f0
    ps_mr f12, f0
    ps_mr f13, f0
    ps_mr f14, f0
    ps_mr f15, f0
    ps_mr f16, f0
    ps_mr f17, f0
    ps_mr f18, f0
    ps_mr f19, f0
    ps_mr f20, f0
    ps_mr f21, f0
    ps_mr f22, f0
    ps_mr f23, f0
    ps_mr f24, f0
    ps_mr f25, f0
    ps_mr f26, f0
    ps_mr f27, f0
    ps_mr f28, f0
    ps_mr f29, f0
    ps_mr f30, f0
    ps_mr f31, f0
no_paired_singles:
    lfd f0, ZeroF
    fmr f1, f0
    fmr f2, f0
    fmr f3, f0
    fmr f4, f0
    fmr f5, f0
    fmr f6, f0
    fmr f7, f0
    fmr f8, f0
    fmr f9, f0
    fmr f10, f0
    fmr f11, f0
    fmr f12, f0
    fmr f13, f0
    fmr f14, f0
    fmr f15, f0
    fmr f16, f0
    fmr f17, f0
    fmr f18, f0
    fmr f19, f0
    fmr f20, f0
    fmr f21, f0
    fmr f22, f0
    fmr f23, f0
    fmr f24, f0
    fmr f25, f0
    fmr f26, f0
    fmr f27, f0
    fmr f28, f0
    fmr f29, f0
    fmr f30, f0
    fmr f31, f0
    mtfsf 0xff, f0
    blr
}
#else
void __OSFPRInit(void) {  }
#endif

u32 OSGetConsoleType() {
    if (BootInfo_801A6748 == ((void *)0) || BootInfo_801A6748->consoleType == 0) {
        return 0x10000002;
    }
    return BootInfo_801A6748->consoleType;
}

void ClearArena(void) {
    if ((u32)(OSGetResetCode() + 0x80000000) != 0U) {
        __OSSavedRegionStart = 0U;
        __OSSavedRegionEnd = 0U;
        memset(OSGetArenaLo(), 0U, (u32)OSGetArenaHi() - (u32)OSGetArenaLo());
        return;
    }
    __OSSavedRegionStart = (void *)BOOT_REGION_START;
    __OSSavedRegionEnd = (void *)BOOT_REGION_END;
    if (BOOT_REGION_START == 0U) {
        memset(OSGetArenaLo(), 0U, (u32)OSGetArenaHi() - (u32)OSGetArenaLo());
        return;
    }
    if ((uintptr_t)OSGetArenaLo() < (uintptr_t)__OSSavedRegionStart) {
        if ((uintptr_t)OSGetArenaHi() <= (uintptr_t)__OSSavedRegionStart) {
            memset((void *)OSGetArenaLo(), 0U, (u32)OSGetArenaHi() - (u32)OSGetArenaLo());
            return;
        }
        memset(OSGetArenaLo(), 0U, (u32)__OSSavedRegionStart - (u32)OSGetArenaLo());
        if ((uintptr_t)OSGetArenaHi() > (uintptr_t)__OSSavedRegionEnd) {
            memset((void *)__OSSavedRegionEnd, 0, (u32)OSGetArenaHi() - (u32)__OSSavedRegionEnd);
        }
    }
}

void InquiryCallback(s32 result, DVDCommandBlock *block) {
    switch (block->state) {
    case 0:
        __OSDeviceCode = (u16)(0x8000 | DriveInfo.deviceCode);
        break;
    default:
        __OSDeviceCode = 1;
        break;
    }
}

void OSInit(void) {
    BI2Debug *DebugInfo;
    void *debugArenaLo;
    u32 inputConsoleType;
    u32 tdev;
    if ((BOOL)AreWeInitialized == 0) {
        AreWeInitialized = 1;
        __OSStartTime = __OSGetSystemTime();
        OSDisableInterrupts();
        PPCMtmmcr0(0);
        PPCMtmmcr1(0);
        PPCMtpmc1(0);
        PPCMtpmc2(0);
        PPCMtpmc3(0);
        PPCMtpmc4(0);
        PPCDisableSpeculation();
        PPCSetFpNonIEEEMode();
        BI2DebugFlag = 0;
        BootInfo_801A6748 = (OSBootInfo *)(0x8000 << 16);
        __DVDLongFileNameFlag = (u32)0;
        DebugInfo = (BI2Debug *)*((u32 *)FZGX_ADDR___OSBI2Pointer);
        if (DebugInfo != ((void *)0)) {
            BI2DebugFlag = &DebugInfo->debugFlag;
            __PADSpec = (u32)DebugInfo->padSpec;
            *((u8 *)FZGX_ADDR___OSBI2DebugFlag) = (u8)*BI2DebugFlag;
            *((u8 *)FZGX_ADDR___OSPadSpecByte) = (u8)__PADSpec;
        } else if (BootInfo_801A6748->arenaHi) {
            BI2DebugFlagHolder = (u32 *)*((u8 *)FZGX_ADDR___OSBI2DebugFlag);
            BI2DebugFlag = (u32 *)&BI2DebugFlagHolder;
            __PADSpec = (u32) * ((u8 *)FZGX_ADDR___OSPadSpecByte);
        }
        __DVDLongFileNameFlag = 1;
        OSSetArenaLo((BootInfo_801A6748->arenaLo == ((void *)0)) ? __ArenaLo
                                                                 : BootInfo_801A6748->arenaLo);
        if ((BootInfo_801A6748->arenaLo == ((void *)0)) && (BI2DebugFlag != 0) &&
            (*BI2DebugFlag < 2)) {
            debugArenaLo = (char *)(((uintptr_t)_stack_addr + 0x1f) & ~0x1f);
            OSSetArenaLo(debugArenaLo);
        }
        OSSetArenaHi((BootInfo_801A6748->arenaHi == ((void *)0)) ? __ArenaHi
                                                                 : BootInfo_801A6748->arenaHi);
        OSExceptionInit();
        __OSInitSystemCall();
        OSInitAlarm();
        __OSModuleInit();
        __OSInterruptInit();
        __OSSetInterruptHandler(22, (void *)__OSResetSWInterruptHandler);
        __OSContextInit();
        __OSCacheInit();
        EXIInit();
        SIInit();
        __OSInitSram();
        __OSThreadInit();
        __OSInitAudioSystem();
        PPCMthid2(PPCMfhid2() & 0xBFFFFFFF);
        if ((BOOL)__OSInIPL == 0) {
            __OSInitMemoryProtection();
        }
        OSReport("\nDolphin OS\n");
        OSReport("Kernel built : %s %s\n", VERSION_SELECT("Mar 17 2003", "Jul 23 2003", "Mar 17 2003"),
                 VERSION_SELECT("04:20:41", "11:27:16", "04:20:41"));
        OSReport("Console Type : ");
        if (BootInfo_801A6748 == ((void *)0) ||
            (inputConsoleType = BootInfo_801A6748->consoleType) == 0) {
            inputConsoleType = 0x10000002;
        } else {
            inputConsoleType = BootInfo_801A6748->consoleType;
        }
        switch (inputConsoleType & 0xF0000000) {
        case 0x00000000:
            OSReport("Retail %d\n", inputConsoleType);
            break;
        case 0x10000000:
        case 0x20000000:
            switch (inputConsoleType & 0x0FFFFFFF) {
            case 0x10000000:
                OSReport("Mac Emulator\n");
                break;
            case 0x10000001:
                OSReport("PC Emulator\n");
                break;
            case 0x10000002:
                OSReport("EPPC Arthur\n");
                break;
            case 0x10000003:
                OSReport("EPPC Minnow\n");
                break;
            default:
                tdev = (u32)inputConsoleType & 0x0FFFFFFF;
                OSReport("Development HW%d (%08x)\n", tdev - 3, inputConsoleType);
                break;
            }
            break;
        default:
            OSReport("%08x\n", inputConsoleType);
            break;
        }
        OSReport("Memory %d MB\n", (u32)BootInfo_801A6748->memorySize >> 0x14U);
        OSReport("Arena : 0x%x - 0x%x\n", OSGetArenaLo(), OSGetArenaHi());
        OSRegisterVersion(__OSVersion);
        if (BI2DebugFlag && ((*BI2DebugFlag) >= 2)) {
            EnableMetroTRKInterrupts();
        }
        ClearArena();
        OSEnableInterrupts();
        if ((BOOL)__OSInIPL == 0) {
            DVDInit();
            if ((BOOL)__OSIsGcam) {
                __OSDeviceCode = 0x9000;
                return;
            }
            DCInvalidateRange(&DriveInfo, sizeof(DriveInfo));
            DVDInquiryAsync(&__OSDriveBlock, &DriveInfo, InquiryCallback);
        }
    }
}

static u32 __OSExceptionLocations[] = {
    0x00000100, 0x00000200, 0x00000300, 0x00000400, 0x00000500, 0x00000600, 0x00000700, 0x00000800,
    0x00000900, 0x00000C00, 0x00000D00, 0x00000F00, 0x00001300, 0x00001400, 0x00001700,
};

void OSExceptionInit(void) {
    __OSException exception;
    void *destAddr;
    u32 *opCodeAddr;
    u32 oldOpCode;
    u8 *handlerStart;
    u32 handlerSize;
    opCodeAddr = (u32 *)__OSEVSetNumber;
    oldOpCode = *opCodeAddr;
    handlerStart = (u8 *)__OSEVStart;
    handlerSize = (u32)((u8 *)__OSEVEnd - (u8 *)__OSEVStart);
    destAddr = (void *)((void *)((u32)(0x60) + (0x8000 << 16)));
    if (*(u32 *)destAddr == 0) {
        DBPrintf("Installing OSDBIntegrator\n");
        memcpy(destAddr, (void *)__OSDBINTSTART, (u32)__OSDBINTEND - (u32)__OSDBINTSTART);
        DCFlushRangeNoSync(destAddr, (u32)__OSDBINTEND - (u32)__OSDBINTSTART);
        PPC_SYNC();
        ICInvalidateRange(destAddr, (u32)__OSDBINTEND - (u32)__OSDBINTSTART);
    }
    for (exception = 0; exception < (14 + 1); exception++) {
        if (BI2DebugFlag && (*BI2DebugFlag >= 2) &&
            __DBIsExceptionMarked(exception)) {
            DBPrintf(">>> OSINIT: exception %d commandeered by TRK\n", exception);
            continue;
        }
        *opCodeAddr = oldOpCode | exception;
        if (__DBIsExceptionMarked(exception)) {
            DBPrintf(">>> OSINIT: exception %d vectored to debugger\n", exception);
            memcpy((void *)__DBVECTOR, (void *)__OSDBINTEND,
                   (u32)__OSDBJUMPEND - (u32)__OSDBINTEND);
        } else {
            u32 *ops = (u32 *)__DBVECTOR;
            int cb;
            for (cb = 0; cb < (u32)__OSDBJUMPEND - (u32)__OSDBINTEND; cb += sizeof(u32)) {
                *ops++ = 0x60000000;
            }
        }
        destAddr =
            (void *)((void *)((u32)(__OSExceptionLocations[(u32)exception]) + (0x8000 << 16)));
        memcpy(destAddr, handlerStart, handlerSize);
        DCFlushRangeNoSync(destAddr, handlerSize);
        PPC_SYNC();
        ICInvalidateRange(destAddr, handlerSize);
    }
    OSExceptionTable = ((void *)((u32)(0x3000) + (0x8000 << 16)));
    for (exception = 0; exception < (14 + 1); exception++) {
        __OSSetExceptionHandler(exception, OSDefaultExceptionHandler);
    }
    *opCodeAddr = oldOpCode;
    DBPrintf("Exceptions initialized...\n");
}

/* Assembly in the original: the SDK's os.c writes this routine as a CodeWarrior asm
 * function. Evidence (docs/ASM_POLICY.md section 1): mflr/mtlr through a fixed low-memory
 * save slot and mtmsr (privileged), no MWCC prologue or epilogue (nofralloc).
 * OSExceptionInit copies it to 0x60 between the __OSDBINTSTART/__OSDBINTEND labels, so it
 * is position-independent code, not a C function. */
#ifdef __MWERKS__
static asm void __OSDBIntegrator(void) {
    nofralloc
entry __OSDBINTSTART
    li      r5, 0x40
    mflr    r3
    stw     r3, 0xC(r5)
    lwz     r3, 0x8(r5)
    oris    r3, r3, 0x8000
    mtlr    r3
    li      r3, 0x30
    mtmsr   r3
    blr
entry __OSDBINTEND
}
#else
static void __OSDBIntegrator(void) {  }
#endif

/* __OSDBJump. Assembly in the original: `bla 0x60` is an absolute branch that MWCC never
 * emits from C. It is a one-word trampoline that OSExceptionInit copies into the exception
 * vectors between __OSDBINTEND and __OSDBJUMPEND. */
#ifdef __MWERKS__
asm void __OSDBJump(void) {
    nofralloc
    bla     0x60
entry __OSDBJUMPEND
}
#else
void __OSDBJump(void) {  }
#endif

__OSExceptionHandler __OSSetExceptionHandler(__OSException exception, __OSExceptionHandler handler) {
    __OSExceptionHandler oldHandler;
    oldHandler = OSExceptionTable[exception];
    OSExceptionTable[exception] = handler;
    return oldHandler;
}

__OSExceptionHandler __OSGetExceptionHandler(__OSException exception) {
    return OSExceptionTable[exception];
}

/* Assembly in the original: the SDK's os.c writes this routine as a CodeWarrior asm
 * function. Evidence (docs/ASM_POLICY.md section 1): mtsprg/mfsprg, mfsrr0/mfsrr1,
 * mtsrr0/mtsrr1 and rfi (privileged; MWCC never emits them from C), no MWCC prologue or
 * epilogue. OSExceptionInit copies it to every exception vector between the
 * __OSEVStart/__OSEVEnd labels and patches the word at __OSEVSetNumber. */
#ifdef __MWERKS__
static asm void OSExceptionVector(void) {
    nofralloc
entry __OSEVStart
    mtsprg  0, r4
    lwz     r4, 0xC0(r0)       /* OS_CURRENTCONTEXT_PADDR */
    stw     r3, 0xC(r4)        /* context->gpr[3] */
    mfsprg  r3, 0
    stw     r3, 0x10(r4)       /* context->gpr[4] */
    stw     r5, 0x14(r4)       /* context->gpr[5] */
    lhz     r3, 0x1A2(r4)      /* context->state */
    ori     r3, r3, 0x2        /* OS_CONTEXT_STATE_EXC */
    sth     r3, 0x1A2(r4)
    mfcr    r3
    stw     r3, 0x80(r4)       /* context->cr */
    mflr    r3
    stw     r3, 0x84(r4)       /* context->lr */
    mfctr   r3
    stw     r3, 0x88(r4)       /* context->ctr */
    mfxer   r3
    stw     r3, 0x8C(r4)       /* context->xer */
    mfsrr0  r3
    stw     r3, 0x198(r4)      /* context->srr0 */
    mfsrr1  r3
    stw     r3, 0x19C(r4)      /* context->srr1 */
    mr      r5, r3
entry __DBVECTOR
    nop
    mfmsr   r3
    ori     r3, r3, 0x30       /* MSR_IR | MSR_DR */
    mtsrr1  r3
entry __OSEVSetNumber
    li      r3, 0
    lwz     r4, 0xD4(r0)       /* OS_CURRENTCONTEXT */
    rlwinm. r5, r5, 0, 30, 30  /* MSR_RI */
    bne     recoverable
    lis     r5, OSDefaultExceptionHandler@ha
    addi    r5, r5, OSDefaultExceptionHandler@l
    mtsrr0  r5
    rfi
recoverable:
    rlwinm  r5, r3, 2, 22, 29
    lwz     r5, 0x3000(r5)     /* OSExceptionTable[exception] */
    mtsrr0  r5
    rfi
entry __OSEVEnd
    nop
}
#else
static void OSExceptionVector(void) {  }
#endif

/* Assembly in the original: the SDK's os.c writes this routine as a CodeWarrior asm
 * function. Evidence (docs/ASM_POLICY.md section 1): mfspr GQR1-GQR7, mfdsisr/mfdar
 * (special-purpose registers MWCC never emits from C), stores into the context from the
 * incoming registers with no MWCC prologue (nofralloc), and a hand-made stwu frame before
 * the tail branch to __OSUnhandledException. */
#ifdef __MWERKS__
asm void OSDefaultExceptionHandler(register __OSException exception, register OSContext *context) {
    nofralloc
    stw     r0, 0x0(context)
    stw     r1, 0x4(context)
    stw     r2, 0x8(context)
    stmw    r6, 0x18(context)
    mfspr   r0, 913            /* GQR1 */
    stw     r0, 0x1A8(context)
    mfspr   r0, 914            /* GQR2 */
    stw     r0, 0x1AC(context)
    mfspr   r0, 915            /* GQR3 */
    stw     r0, 0x1B0(context)
    mfspr   r0, 916            /* GQR4 */
    stw     r0, 0x1B4(context)
    mfspr   r0, 917            /* GQR5 */
    stw     r0, 0x1B8(context)
    mfspr   r0, 918            /* GQR6 */
    stw     r0, 0x1BC(context)
    mfspr   r0, 919            /* GQR7 */
    stw     r0, 0x1C0(context)
    mfdsisr r5
    mfdar   r6
    stwu    r1, -8(r1)
    b       __OSUnhandledException
}
#else
void OSDefaultExceptionHandler(__OSException exception, OSContext *context) { (void)exception; (void)context; }
#endif

/* The SDK writes this function in C with an asm block. Evidence for the block
 * (docs/ASM_POLICY.md section 1): mtspr GQR0-GQR7, special-purpose register writes that
 * MWCC never emits from C. */
void __OSPSInit(void) {
    PPCMthid2(PPCMfhid2() | 0xA0000000);
    ICFlashInvalidate();
    PPC_SYNC();
#ifdef __MWERKS__
    asm {
        li      r3, 0
        mtspr   912, r3        /* GQR0 */
        mtspr   913, r3        /* GQR1 */
        mtspr   914, r3        /* GQR2 */
        mtspr   915, r3        /* GQR3 */
        mtspr   916, r3        /* GQR4 */
        mtspr   917, r3        /* GQR5 */
        mtspr   918, r3        /* GQR6 */
        mtspr   919, r3        /* GQR7 */
    }
#endif
}

u32 __OSGetDIConfig(void) {
    return __DIRegs[9] & 0xff;
}

void OSRegisterVersion(const char *id) { OSReport("%s\n", id); }
