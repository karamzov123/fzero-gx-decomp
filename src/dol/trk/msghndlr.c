/* Built with -use_lmw_stmw on (MetroTRK's library setting, on every C unit in src/dol/trk). */
#include "types.h"
#include "msl/string.h"
#include "version.h"

typedef int DSError;

typedef struct TRKBuffer {
    u32 mutex;
    BOOL isInUse;
    u32 length;
    u32 position;
    u8 data[0x880];
} TRKBuffer;

typedef struct TRKReplyBuffer {
    u32 length;
    u8 flag;
    u8 pad_5[3];
    u8 status;
    u8 pad_9[0x37];
} TRKReplyBuffer;

extern s32 TRKTargetStop(void);
extern s32 TRKWriteUARTN(const void *data, u32 size);
extern s32 TRKSetBufferPosition(TRKBuffer *, u32);
extern uintptr_t TRKResetBuffer(TRKBuffer *, u32);
extern s32 TRKMessageSend(TRKBuffer *);
extern s32 TRKTargetStopped(void);
extern s32 TRKTargetContinue(void);
extern u32 TRKTargetGetPC(void);
extern s32 TRKTargetSingleStep(u32, u32);
extern s32 TRKTargetStepOutOfRange(u32, u32, u32);
extern DSError TRKTargetAccessDefault(u32, u32, TRKBuffer *, size_t *, BOOL);
extern DSError TRKTargetAccessExtended1(u32, u32, TRKBuffer *, size_t *, BOOL);
extern s32 TRKTargetAccessFP(u32 arg0, u32 arg1, TRKBuffer *arg2, size_t *arg3, s32 arg4);
extern s32 TRKTargetAccessExtended2(u32 firstRegister, u32 lastRegister, TRKBuffer *buffer, size_t *bytesReadOrWritten, BOOL readRegisters);
extern DSError TRKAppendBuffer(TRKBuffer *, const void *, size_t);
extern DSError TRKAppendBuffer_ui8(TRKBuffer *, const u8 *, int);
extern DSError TRKReadBuffer(TRKBuffer *, void *, size_t);
extern s32 TRKTargetAccessMemory(uintptr_t arg0, u32 arg1, u32 *arg2, u32 arg3, s32 arg4);
extern void MWTRACE(u32, ...);
extern s32 usr_puts_serial(const char *message);
extern void SetUseSerialIO(u32 serialIO);

#if VERSION == VERSION_PAL
/* The PAL SDK's debugger also reads and writes audio RAM, which needs a 32-byte aligned buffer. */
extern DSError TRKTargetAccessARAM(uintptr_t data, u32 start, u32 *length, BOOL read);
#define MEMORY_BUFFER(name) u8 name[0x820] __attribute__((aligned(32)))
#else
#define MEMORY_BUFFER(name) u8 name[0x800]
#endif

DSError TRKDoSetOption(TRKBuffer *message) {
    TRKReplyBuffer reply;
    u8 enable = message->data[0x0C];

    if (message->data[0x08] == 1) {
        usr_puts_serial("\nMetroTRK Option : SerialIO - ");
        if (enable) {
            usr_puts_serial("Enable\n");
        } else {
            usr_puts_serial("Disable\n");
        }
        SetUseSerialIO(enable);
    }
    memset(&reply, 0, sizeof(reply));
    reply.flag = 0x80;
    reply.length = sizeof(reply);
    reply.status = 0;
    TRKWriteUARTN(&reply, sizeof(reply));
    return 0;
}

s32 TRKDoStop(TRKBuffer *message) {
    TRKReplyBuffer buffer;
    s32 type;

    type = TRKTargetStop();
    switch (type) {
    case 0:
        type = 0;
        break;
    case 0x704:
        type = 0x21;
        break;
    case 0x705:
        type = 0x22;
        break;
    case 0x706:
        type = 0x20;
        break;
    default:
        type = 1;
        break;
    }

    memset(&buffer, 0, 0x40);
    buffer.flag = 0x80;
    buffer.length = 0x40;
    buffer.status = type;
    TRKWriteUARTN(&buffer, 0x40);
    return 0;
}

s32 TRKDoStep(TRKBuffer *arg0) {
    u8 v0;
    u8 v4;
    u32 v5;
    u32 v1;
    u32 v2;
    struct { u8 a[64]; } loc_108;
    struct { u8 a[64]; } loc_C8;
    struct { u8 a[64]; } loc_88;
    struct { u8 a[64]; } loc_48;
    struct { u8 a[64]; } loc_8;
    TRKSetBufferPosition(arg0, 0);
    v0 = arg0->data[8];
    v1 = *(u32 *)((u8 *)arg0 + 32);
    v2 = *(u32 *)((u8 *)arg0 + 36);
    switch (v0) {
    case 0:
    case 16:
        v4 = arg0->data[12];
        if (v4 < 1) {
            memset(&loc_108, 0, 64);
            loc_108.a[4] = 128;
            *(u32 *)&loc_108 = 64;
            loc_108.a[8] = 17;
            TRKWriteUARTN(&loc_108, 64);
            return 0;
        }
        break;
    case 1:
    case 17:
        v5 = TRKTargetGetPC();
        if (v5 < v1 || v5 > v2) {
            memset(&loc_C8, 0, 64);
            loc_C8.a[4] = 128;
            *(u32 *)&loc_C8 = 64;
            loc_C8.a[8] = 17;
            TRKWriteUARTN(&loc_C8, 64);
            return 0;
        }
        break;
    default:
        memset(&loc_88, 0, 64);
        loc_88.a[4] = 128;
        *(u32 *)&loc_88 = 64;
        loc_88.a[8] = 18;
        TRKWriteUARTN(&loc_88, 64);
        return 0;
    }
    if (!TRKTargetStopped()) {
        memset(&loc_48, 0, 64);
        loc_48.a[4] = 128;
        *(u32 *)&loc_48 = 64;
        loc_48.a[8] = 22;
        TRKWriteUARTN(&loc_48, 64);
        return 0;
    }
    memset(&loc_8, 0, 64);
    loc_8.a[4] = 128;
    *(u32 *)&loc_8 = 64;
    loc_8.a[8] = 0;
    TRKWriteUARTN(&loc_8, 64);
    v5 = 0;
    switch (v0) {
    case 0:
    case 16:
        v5 = TRKTargetSingleStep(v4, v0 == 16);
        break;
    case 1:
    case 17:
        v5 = TRKTargetStepOutOfRange(v1, v2, v0 == 17);
        break;
    }
    return v5;
}

s32 TRKDoContinue(TRKBuffer *message) {
    TRKReplyBuffer buffer0;
    TRKReplyBuffer buffer1;

    MWTRACE(1, "DoContinue\n");
    if (!TRKTargetStopped()) {
        memset(&buffer0, 0, 0x40);
        buffer0.flag = 0x80;
        buffer0.length = 0x40;
        buffer0.status = 0x16;
        TRKWriteUARTN(&buffer0, 0x40);
        return 0;
    }

    memset(&buffer1, 0, 0x40);
    buffer1.flag = 0x80;
    buffer1.length = 0x40;
    buffer1.status = 0;
    TRKWriteUARTN(&buffer1, 0x40);
    return TRKTargetContinue();
}

/* The link drops this handler. Its trace survives between DoContinue and SendACK. */
DSError TRKDoFlushCache(TRKBuffer *message) {
    MWTRACE(1, "DoFlushCache unimplemented!!!\n");
    return 0;
}

static inline s32 TRKStandardACK(TRKBuffer *buffer, u32 command, u32 replyError) {
    TRKReplyBuffer reply;

    memset(&reply, 0, sizeof(reply));
    reply.flag = command;
    reply.length = sizeof(reply);
    reply.status = replyError;
    TRKWriteUARTN(&reply, sizeof(reply));
    return 0;
}

static inline DSError TRKSendACK(TRKBuffer *message) {
    DSError result;
    MWTRACE(1, "SendACK : Calling MessageSend\n");
    result = TRKMessageSend(message);
    MWTRACE(1, "MessageSend err : %ld\n", result);
    return result;
}

s32 TRKDoWriteRegisters(TRKBuffer *arg0) {
    TRKBuffer *self;
    TRKReplyBuffer buf1;
    TRKReplyBuffer buf0;
    TRKReplyBuffer buf2;
    size_t size;
    s32 result;
    u16 f1C;
    u16 f20;

    self = arg0;
    result = self->data[8];
    f1C = *(u16 *)((u8 *)self + 0x1C);
    f20 = *(u16 *)((u8 *)self + 0x20);

    TRKSetBufferPosition(self, 0);

    if (f1C > f20) {
        memset(&buf0, 0, 0x40);
        buf0.flag = 0x80;
        buf0.length = 0x40;
        buf0.status = 0x14;
        TRKWriteUARTN(&buf0, 0x40);
        return 0;
    }

    TRKSetBufferPosition(self, 0x40);

    switch (result) {
    case 0:
        result = TRKTargetAccessDefault(f1C, f20, self, &size, 0);
        break;
    case 1:
        result = TRKTargetAccessFP(f1C, f20, self, &size, 0);
        break;
    case 2:
        result = TRKTargetAccessExtended1(f1C, f20, self, &size, 0);
        break;
    case 3:
        result = TRKTargetAccessExtended2(f1C, f20, self, &size, 0);
        break;
    default:
        result = 0x703;
        break;
    }

    TRKResetBuffer(self, 0);

    if (result == 0) {
        memset(&buf1, 0, 0x40);
        buf1.length = 0x40;
        buf1.flag = 0x80;
        buf1.status = result;
        result = TRKAppendBuffer(self, &buf1, 0x40);
    }

    if (result != 0) {
        switch (result) {
        case 0x703:
            result = 0x12;
            break;
        case 0x701:
            result = 0x14;
            break;
        case 0x302:
            result = 2;
            break;
        case 0x702:
            result = 0x15;
            break;
        case 0x704:
            result = 0x21;
            break;
        case 0x705:
            result = 0x22;
            break;
        case 0x706:
            result = 0x20;
            break;
        default:
            result = 3;
            break;
        }

        memset(&buf2, 0, 0x40);
        buf2.flag = 0x80;
        buf2.length = 0x40;
        buf2.status = result;
        TRKWriteUARTN(&buf2, 0x40);
        return 0;
    }

    return TRKSendACK(self);
}

s32 TRKDoReadRegisters(TRKBuffer *arg0) {
    s32 v10;
    s32 replyError;
    TRKReplyBuffer loc_8C;
    TRKReplyBuffer loc_4C;
    TRKReplyBuffer loc_C;
    size_t loc_8;
    if (*(u16 *)((u8 *)arg0 + 28) > *(u16 *)((u8 *)arg0 + 32)) {
        memset(&loc_4C, 0, 64);
        loc_4C.flag = 128;
        loc_4C.length = 64;
        loc_4C.status = 20;
        TRKWriteUARTN(&loc_4C, 64);
        return 0;
    }
    loc_8C.flag = 128;
    *(u32 *)&loc_8C = 1128;
    TRKResetBuffer(arg0, 0);
    MWTRACE(4, "DoReadRegisters : Buffer length 0x%08x\n", arg0->length);
    TRKAppendBuffer_ui8(arg0, (const u8 *)&loc_8C, 64);
    MWTRACE(4, "DoReadRegisters : Buffer length 0x%08x\n", arg0->length);
    v10 = TRKTargetAccessDefault(0, 36, arg0, &loc_8, 1);
    MWTRACE(4, "DoReadRegisters : Error reading  default regs 0x%08x\n", v10);
    MWTRACE(4, "DoReadRegisters : Buffer length 0x%08x\n", arg0->length);
    if (!v10) v10 = TRKTargetAccessFP(0, 33, arg0, &loc_8, 1);
    MWTRACE(4, "DoReadRegisters : Error FP regs 0x%08x\n", v10);
    MWTRACE(4, "DoReadRegisters : Buffer length 0x%08x\n", arg0->length);
    if (!v10) v10 = TRKTargetAccessExtended1(0, 96, arg0, &loc_8, 1);
    MWTRACE(4, "DoReadRegisters : Error extended1 regs 0x%08x\n", v10);
    MWTRACE(4, "DoReadRegisters : Buffer length 0x%08x\n", arg0->length);
    if (!v10) v10 = TRKTargetAccessExtended2(0, 31, arg0, &loc_8, 1);
    MWTRACE(4, "DoReadRegisters : Error extended2 regs 0x%08x\n", v10);
    MWTRACE(4, "DoReadRegisters : Buffer length 0x%08x\n", arg0->length);
    if (v10) {
        switch (v10) {
        case 1795: replyError = 18; break;
        case 1793: replyError = 20; break;
        case 1794: replyError = 21; break;
        case 1796: replyError = 33; break;
        case 1797: replyError = 34; break;
        case 1798: replyError = 32; break;
        default: replyError = 3; break;
        }
        memset(&loc_C, 0, 64);
        loc_C.flag = 128;
        loc_C.length = 64;
        loc_C.status = replyError;
        TRKWriteUARTN(&loc_C, 64);
        return 0;
    }
    return TRKSendACK(arg0);
}

typedef struct TRKMemoryRequest {
    u32 length;
    u8 command;
    u8 reserved[3];
    u8 options;
    u8 padding[3];
    u16 count;
    u16 reserved2;
    u32 address;
} TRKMemoryRequest;

s32 TRKDoWriteMemory(TRKBuffer *buffer) {
    MEMORY_BUFFER(data);
    u32 transferred;
    s32 options;
    s32 result;
    s32 replyError;
    u32 length;
    u32 start;
    TRKMemoryRequest *request = (TRKMemoryRequest *)buffer->data;

    start = request->address;
    length = request->count;
    options = request->options;
    MWTRACE(1, "WriteMemory (0x%02x) : 0x%08x 0x%08x 0x%08x\n", request->command, start, length, options);

    if (options & 2) {
        return TRKStandardACK(buffer, 0x80, 0x12);
    }

    transferred = length;
    TRKSetBufferPosition(buffer, 0x40);
#if VERSION == VERSION_PAL
    if (options & 0x40) {
        TRKReadBuffer(buffer, data + (start & 0x1F), transferred);
        result = TRKTargetAccessARAM((uintptr_t)data, start, &transferred, 0);
    } else
#endif
    {
        TRKReadBuffer(buffer, data, transferred);
        result = TRKTargetAccessMemory((uintptr_t)data, start, &transferred, (options & 8) == 0, 0);
    }
    TRKResetBuffer(buffer, 0);

    if (result == 0) {
        TRKReplyBuffer reply;

        memset(&reply, 0, sizeof(reply));
        reply.length = sizeof(reply);
        reply.flag = 0x80;
        reply.status = result;
        result = TRKAppendBuffer(buffer, &reply, sizeof(reply));
    }

    if (result) {
        switch (result) {
        case 0x702:
            replyError = 0x15;
            break;
        case 0x700:
            replyError = 0x13;
            break;
        case 0x704:
            replyError = 0x21;
            break;
        case 0x705:
            replyError = 0x22;
            break;
        case 0x706:
            replyError = 0x20;
            break;
        default:
            replyError = 3;
            break;
        }
        return TRKStandardACK(buffer, 0x80, replyError);
    }
    return TRKSendACK(buffer);
}


s32 TRKDoReadMemory(TRKBuffer *buffer) {
    MEMORY_BUFFER(data);
    u32 transferred;
    s32 result;
    s32 replyError;
    s32 options;
    u32 length;
    u32 start;
    TRKMemoryRequest *request = (TRKMemoryRequest *)buffer->data;

    start = request->address;
    length = request->count;
    options = request->options;
    MWTRACE(1, "ReadMemory (0x%02x) : 0x%08x 0x%08x 0x%08x\n", request->command, start, length, options);

    if (options & 2) {
        return TRKStandardACK(buffer, 0x80, 0x12);
    }

    transferred = length;
#if VERSION == VERSION_PAL
    if (options & 0x40) {
        result = TRKTargetAccessARAM((uintptr_t)data, start, &transferred, 1);
    } else
#endif
    {
        result = TRKTargetAccessMemory((uintptr_t)data, start, &transferred, (options & 8) == 0, 1);
    }
    TRKResetBuffer(buffer, 0);

    if (result == 0) {
        TRKReplyBuffer reply;

        memset(&reply, 0, sizeof(reply));
        reply.status = result;
        reply.length = transferred + sizeof(reply);
        reply.flag = 0x80;
        TRKAppendBuffer(buffer, &reply, sizeof(reply));
#if VERSION == VERSION_PAL
        if (options & 0x40) {
            result = TRKAppendBuffer(buffer, data + (start & 0x1F), transferred);
        } else
#endif
        {
            result = TRKAppendBuffer(buffer, data, transferred);
        }
    }

    if (result) {
        switch (result) {
        case 0x702:
            replyError = 0x15;
            break;
        case 0x700:
            replyError = 0x13;
            break;
        case 0x704:
            replyError = 0x21;
            break;
        case 0x705:
            replyError = 0x22;
            break;
        case 0x706:
            replyError = 0x20;
            break;
        default:
            replyError = 3;
            break;
        }
        return TRKStandardACK(buffer, 0x80, replyError);
    }
    return TRKSendACK(buffer);
}


extern void __TRK_copy_vectors(void);
extern void __TRK_reset(void);
extern void TRKConstructEvent(void *event, u32 type);
extern void TRKPostEvent(void *value);

static u32 trkConnected;

s32 TRKDoSupportMask(TRKBuffer *message) {
    return 0;
}

s32 TRKDoVersions(TRKBuffer *message) {
    return 0;
}

static inline void TRKReplyOK(void) {
    TRKReplyBuffer reply;

    memset(&reply, 0, sizeof(reply));
    reply.flag = 0x80;
    reply.length = sizeof(reply);
    reply.status = 0;
    TRKWriteUARTN(&reply, sizeof(reply));
}

s32 TRKDoOverride(TRKBuffer *message) {
    TRKReplyOK();
    __TRK_copy_vectors();
    return 0;
}

s32 TRKDoReset(TRKBuffer *message) {
    TRKReplyOK();
    __TRK_reset();
    return 0;
}

s32 TRKDoDisconnect(TRKBuffer *message) {
    u32 event[3];

    trkConnected = 0;
    TRKReplyOK();
    TRKConstructEvent(event, 1);
    TRKPostEvent(event);
    return 0;
}

s32 TRKDoConnect(TRKBuffer *message) {
    trkConnected = 1;
    TRKReplyOK();
    return 0;
}

void SetTRKConnected(u32 connected) {
    trkConnected = connected;
}

u32 GetTRKConnected(void) {
    return trkConnected;
}

static const char trkByteFormat[] = "%02x ";
static const char trkNewline[] = "\n";

void OutputData(const u8 *data, u32 length) {
    s32 i;

    for (i = 0; i < (s32)length; i++) {
        MWTRACE(8, trkByteFormat, data[i]);
        if (i % 16 == 15) {
            MWTRACE(8, trkNewline);
        }
    }
    MWTRACE(8, trkNewline);
}
