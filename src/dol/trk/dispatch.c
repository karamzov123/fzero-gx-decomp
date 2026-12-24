#include "types.h"
#include "dolphin/os/OSError.h"

typedef struct TRKBuffer {
    u32 mutex;
    BOOL isInUse;
    u32 length;
    u32 position;
    u8 data[(0x800 + 0x80)];
} TRKBuffer;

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

extern TRKBuffer gTRKMsgBufs[3];
extern u32 gTRKFramingState[6];
static const char trk_str_dispatch_command[] __attribute__((aligned(16))) = "Dispatch command 0x%08x\n";
static const char trk_str_dispatch_complete[] __attribute__((aligned(4))) = "Dispatch complete err = %ld\n";

extern void MWTRACE(u32, ...);
extern void *TRKGetBuffer(s32 index);
extern s32 TRKPollUART(void);
extern u32 TRKGetFreeBuffer(u32 *id, TRKBuffer **buffer);
extern s32 TRKSetBufferPosition(void *value, u32 position);
extern s32 TRKReadUARTN(void *data, u32 size);
extern u32 TRKAppendBuffer_ui8(void *buffer, const u8 *data, int count);
extern uintptr_t TRKReleaseBuffer(u32 index);
extern u32 GetTRKConnected(void);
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
extern u32 TRKDoSetOption(void *message);

s32 TRKTestForPacket(void);

static inline void TRKSetBufferUsed(TRKBuffer *msg, BOOL state);
int TRKTerminateSerialHandler(void);
s32 TRKInitializeSerialHandler(void);
void TRKProcessInput(u32 value);
void TRKGetInput(void);
s32 TRKTestForPacket(void);
void usr_put_initialize(void);
s32 usr_puts_serial(const char *str);

s32 TRKDispatchMessage(TRKBuffer *buffer) {
    s32 result = 0x500;

    TRKSetBufferPosition(buffer, 0);
    MWTRACE(1, trk_str_dispatch_command, buffer->data[4]);
    switch (buffer->data[4]) {
    case kDSConnect:
        result = TRKDoConnect(buffer);
        break;
    case kDSDisconnect:
        result = TRKDoDisconnect(buffer);
        break;
    case kDSReset:
        result = TRKDoReset(buffer);
        break;
    case kDSOverride:
        result = TRKDoOverride(buffer);
        break;
    case kDSVersions:
        result = TRKDoVersions(buffer);
        break;
    case kDSSupportMask:
        result = TRKDoSupportMask(buffer);
        break;
    case kDSReadMemory:
        result = TRKDoReadMemory(buffer);
        break;
    case kDSWriteMemory:
        result = TRKDoWriteMemory(buffer);
        break;
    case kDSReadRegisters:
        result = TRKDoReadRegisters(buffer);
        break;
    case kDSWriteRegisters:
        result = TRKDoWriteRegisters(buffer);
        break;
    case kDSContinue:
        result = TRKDoContinue(buffer);
        break;
    case kDSStep:
        result = TRKDoStep(buffer);
        break;
    case kDSStop:
        result = TRKDoStop(buffer);
        break;
    case kDSSetOption:
        result = TRKDoSetOption(buffer);
        break;
    }
    MWTRACE(1, trk_str_dispatch_complete, result);
    return result;
}

int TRKInitializeDispatcher(void) {
    return 0;
}
