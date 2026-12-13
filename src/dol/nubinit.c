#include "types.h"

#pragma sdata2 off

typedef union {
    u32 word;
    u8 byte[4];
} EndianTest;

extern void TRK_board_display(const char *);
extern u32 TRKTerminateSerialHandler(void);
BOOL gTRKBigEndian __attribute__((aligned(8)));
extern void MWTRACE(u32, ...);
extern void usr_put_initialize(void);
extern s32 TRKInitializeEventQueue(void);
extern int TRKInitializeMessageBuffers(void);
extern int TRKInitializeDispatcher(void);
extern void InitializeProgramEndTrap(void);
extern s32 TRKInitializeSerialHandler(void);
extern s32 TRKInitializeTarget(void);
extern void *gTRKInputPendingPtr;
extern s32 TRKInitializeIntDrivenUART(u32, u32, u32, void **);
extern void TRKTargetSetInputPendingPtr(void *);

void TRKNubWelcome(void) {
#ifdef VERSION_GFZP01
    TRK_board_display("MetroTRK for GAMECUBE v2.6");
#else
    TRK_board_display("MetroTRK for GAMECUBE v2.0");
#endif
}

s32 TRKTerminateNub(void) {
    TRKTerminateSerialHandler();
    return 0;
}

static inline int TRKInitializeEndian(void) {
    EndianTest endian;
    int result = 0;
    gTRKBigEndian = 1;

    (endian.byte)[0] = 0x12;
    (endian.byte)[1] = 0x34;
    (endian.byte)[2] = 0x56;
    (endian.byte)[3] = 0x78;

    if (((0x12345678) == (endian.word))) {
        gTRKBigEndian = 1;
    } else if (endian.word == 0x78563412) {
        gTRKBigEndian = 0;
    } else {
        result = 1;
    }
    return result;
}

int TRKInitializeNub(void)
{
    int result;
    int resultTemp;

    result = TRKInitializeEndian();

    MWTRACE(1, "Initialize NUB\n");

    if (result == 0) {
        usr_put_initialize();
    }

    if (result == 0) {
        result = TRKInitializeEventQueue();
    }

    if (result == 0) {
        result = TRKInitializeMessageBuffers();
    }

    if (result == 0) {
        result = TRKInitializeDispatcher();
    }

    InitializeProgramEndTrap();

    if (result == 0) {
        result = TRKInitializeSerialHandler();
    }

    if (result == 0) {
        result = TRKInitializeTarget();
    }

    if (result == 0) {
        resultTemp = TRKInitializeIntDrivenUART(0xE100, 1, 0, &gTRKInputPendingPtr);
        TRKTargetSetInputPendingPtr(gTRKInputPendingPtr);
        if (resultTemp != 0) {
            result = resultTemp;
        }
    }

    return result;
}
