#include "types.h"

enum {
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
};

typedef int DSError;

typedef struct TRKBuffer {
    u32 mutex;
    BOOL isInUse;
    u32 length;
    u32 position;
    u8 data[(0x800 + 0x80)];
} TRKBuffer;

typedef struct InitData {
    u32 unk0;
    u32 unk4;
    s32 unk8;
} InitData;

enum {
    kDSConnect = 0x01,
    kDSDisconnect = 0x02,
    kDSReset = 0x03,
    kDSVersions = 0x04,
    kDSSupportMask = 0x05,
    kDSOverride = 0x07,
    kDSReadMemory = 0x10,
    kDSWriteMemory = 0x11,
    kDSReadRegisters = 0x12,
    kDSWriteRegisters = 0x13,
    kDSSetOption = 0x17,
    kDSContinue = 0x18,
    kDSStep = 0x19,
    kDSStop = 0x1A
};

extern TRKBuffer lbl_801A36E8[3];
extern u32 lbl_801A5098[6];
static const char lbl_80095850[] __attribute__((aligned(16))) = "Dispatch command 0x%08x\n";
static const char lbl_8009586C[] __attribute__((aligned(4))) = "Dispatch complete err = %ld\n";

extern DSError TRKInitializeMutex(void *);
extern DSError TRKAcquireMutex(void *);
extern DSError TRKReleaseMutex(void *);
extern void MWTRACE(u32, ...);
extern void TRKConstructEvent(InitData *data, int value);
extern void TRKPostEvent(InitData *data);
extern void TRKGetBuffer(void);
extern s32 TRKPollUART(void);
extern s32 TRKGetFreeBuffer(u32 *out_a, u32 *out_b);
extern s32 TRKSetBufferPosition(void *value, u32 arg1);
extern s32 TRKReadUARTN(void *dst, u32 size);
extern s32 TRKAppendBuffer_ui8(void *buffer, const void *data, u32 length);
extern void TRKReleaseBuffer(void *value);
extern u32 GetTRKConnected(void);
extern void OSReport(const char *);
extern void SetTRKConnected(u32);
extern s32 TRKDoConnect(TRKBuffer *);
extern s32 TRKDoDisconnect(TRKBuffer *);
extern s32 TRKDoReset(TRKBuffer *);
extern s32 TRKDoOverride(TRKBuffer *);
extern s32 TRKDoVersions(TRKBuffer *);
extern s32 TRKDoSupportMask(TRKBuffer *);
extern s32 TRKDoReadMemory(TRKBuffer *);
extern s32 TRKDoWriteMemory(TRKBuffer *);
extern s32 TRKDoReadRegisters(TRKBuffer *);
extern s32 TRKDoWriteRegisters(TRKBuffer *);
extern s32 TRKDoContinue(TRKBuffer *);
extern s32 TRKDoStep(TRKBuffer *);
extern s32 TRKDoStop(TRKBuffer *);
extern s32 TRKDoSetOption(TRKBuffer *);

s32 TRKTestForPacket(void);

static inline void TRKSetBufferUsed(TRKBuffer *msg, BOOL state);
DSError TRKInitializeMessageBuffers(void);
int TRKTerminateSerialHandler(void);
s32 TRKInitializeSerialHandler(void);
void TRKProcessInput(u32 value);
void TRKGetInput(void);
s32 TRKTestForPacket(void);
void usr_put_initialize(void);
s32 usr_puts_serial(const char *arg0);

s32 TRKDispatchMessage(TRKBuffer *arg0) {
    s32 result = 0x500;

    TRKSetBufferPosition(arg0, 0);
    MWTRACE(1, lbl_80095850, arg0->data[4]);
    switch (arg0->data[4]) {
    case kDSConnect:
        result = TRKDoConnect(arg0);
        break;
    case kDSDisconnect:
        result = TRKDoDisconnect(arg0);
        break;
    case kDSReset:
        result = TRKDoReset(arg0);
        break;
    case kDSOverride:
        result = TRKDoOverride(arg0);
        break;
    case kDSVersions:
        result = TRKDoVersions(arg0);
        break;
    case kDSSupportMask:
        result = TRKDoSupportMask(arg0);
        break;
    case kDSReadMemory:
        result = TRKDoReadMemory(arg0);
        break;
    case kDSWriteMemory:
        result = TRKDoWriteMemory(arg0);
        break;
    case kDSReadRegisters:
        result = TRKDoReadRegisters(arg0);
        break;
    case kDSWriteRegisters:
        result = TRKDoWriteRegisters(arg0);
        break;
    case kDSContinue:
        result = TRKDoContinue(arg0);
        break;
    case kDSStep:
        result = TRKDoStep(arg0);
        break;
    case kDSStop:
        result = TRKDoStop(arg0);
        break;
    case kDSSetOption:
        result = TRKDoSetOption(arg0);
        break;
    }
    MWTRACE(1, lbl_8009586C, result);
    return result;
}

int TRKInitializeDispatcher(void) {
    return 0;
}
