#include "dol/trk.h"
#include "types.h"
#include "dolphin/os/OSError.h"

#include "dol/trk/trk_buffer.h"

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

extern u32 TRKAppendBuffer_ui8(void *buffer, const u8 *data, int count);
extern u32 TRKDoSetOption(void *message);


static inline void TRKSetBufferUsed(TRKBuffer *msg, BOOL state);

int TRKInitializeDispatcher(void) {
    return 0;
}

BOOL TRKDispatchMessage(TRKBuffer *buffer) {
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
