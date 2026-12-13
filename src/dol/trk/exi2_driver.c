#include "dol/trk/exi2_driver.h"
#include "sdk_addresses.h"
#include "dolphin/hw_regs.h"

/* MetroTRK's EXI channel 2 driver. */
typedef struct EXI2Control {
    EXI2Callback exiCallback;
    EXI2Callback tcCallback;
    EXI2Callback extCallback;
    vu32 state;
    int immLen;
    u8 *immBuf;
} EXI2Control;

#define EXI_STATE_DMA 0x01
#define EXI_STATE_IMM 0x02
#define EXI_STATE_BUSY (EXI_STATE_DMA | EXI_STATE_IMM)
#define EXI_STATE_SELECTED 0x04

extern OSInterruptMask __OSMaskInterrupts(OSInterruptMask mask);
extern OSInterruptMask __OSUnmaskInterrupts(OSInterruptMask mask);
extern __OSInterruptHandler __OSSetInterruptHandler(__OSInterrupt interrupt, __OSInterruptHandler handler);
extern void *memset(void *dst, int value, u32 size);

static EXI2Control exi2Control;
static EXI2Control *exi2Channel = &exi2Control;

void AmcEXIClearInterrupts(s32 pi, s32 exi);

BOOL AmcEXIImm(void *buffer, s32 length, u32 mode, EXI2Callback callback) {
    s32 chan = 2;
    BOOL old;
    vu32 *state;

    old = OSDisableInterrupts();
    state = &exi2Channel->state;
    if ((*state & EXI_STATE_BUSY) || !(*state & EXI_STATE_SELECTED)) {
        OSRestoreInterrupts(old);
        return 0;
    }
    exi2Channel->tcCallback = callback;
    if (exi2Channel->tcCallback != 0) {
        AmcEXIClearInterrupts(0, 1);
        __OSUnmaskInterrupts(0x200000u >> (chan * 3));
    }
    exi2Channel->state |= EXI_STATE_IMM;
    if (mode != EXI_READ) {
        u32 data;
        int i;
        data = 0;
        for (i = 0; i < length; i++) {
            data |= (u32)((u8 *)buffer)[i] << ((3 - i) * 8);
        }
        __EXIRegs[14] = data;
    }
    exi2Channel->immBuf = buffer;
    exi2Channel->immLen = mode != EXI_WRITE ? length : 0;
    __EXIRegs[13] = (mode << 2) | 1 | ((length - 1) << 4);
    OSRestoreInterrupts(old);
    return 1;
}

void AmcEXISync(void) {
    BOOL enabled;
    s32 len;
    s32 i;
    u32 data;
    u8 *buf;

    while (exi2Channel->state & EXI_STATE_SELECTED) {
        if (__EXIRegs[13] & 1) {
            continue;
        }
        enabled = OSDisableInterrupts();
        if (exi2Channel->state & EXI_STATE_BUSY) {
            if (exi2Channel->state & EXI_STATE_IMM) {
                len = exi2Channel->immLen;
                if (len != 0) {
                    buf = exi2Channel->immBuf;
                    data = __EXIRegs[14];
                    for (i = 0; i < len; i++) {
                        *buf++ = data >> ((3 - i) * 8);
                    }
                }
            }
            exi2Channel->state &= ~EXI_STATE_BUSY;
        }
        OSRestoreInterrupts(enabled);
        break;
    }
}

void AmcEXIClearInterrupts(s32 pi, s32 exi) {
    if (pi) {
        __PIRegs[0] = (__PIRegs[0] & 0x1000) | 0x1000;
    }
    if (exi) {
        __EXIRegs[10] = (__EXIRegs[10] & 0x7F5) | 0x8;
    }
}

EXI2Callback AmcEXISetExiCallback(EXI2Callback callback) {
    BOOL enabled;
    EXI2Callback prev;

    enabled = OSDisableInterrupts();
    if (callback) {
        __OSUnmaskInterrupts(64);
    } else {
        __OSMaskInterrupts(64);
    }
    prev = exi2Channel->exiCallback;
    exi2Channel->exiCallback = callback;
    OSRestoreInterrupts(enabled);
    return prev;
}

BOOL AmcEXISelect(u32 freq) {
    BOOL enabled;
    u32 cpr;

    enabled = OSDisableInterrupts();
    if (exi2Channel->state & EXI_STATE_SELECTED) {
        OSRestoreInterrupts(enabled);
        return FALSE;
    }
    exi2Channel->state |= EXI_STATE_SELECTED;
    cpr = __EXIRegs[10];
    cpr &= 0x405;
    cpr |= (freq << 4) | 0x80;
    __EXIRegs[10] = cpr;
    OSRestoreInterrupts(enabled);
    return TRUE;
}

BOOL AmcEXIDeselect(void) {
    BOOL enabled;
    u32 cpr;

    enabled = OSDisableInterrupts();
    if (!(exi2Channel->state & EXI_STATE_SELECTED)) {
        OSRestoreInterrupts(enabled);
        return FALSE;
    }
    exi2Channel->state &= ~EXI_STATE_SELECTED;
    cpr = __EXIRegs[10];
    __EXIRegs[10] = cpr & 0x405;
    OSRestoreInterrupts(enabled);
    return TRUE;
}

void AmcDebugIntHandler(__OSInterrupt interrupt, OSContext *context) {
    EXI2Callback callback;

    __PIRegs[0] = (__PIRegs[0] & 0x1000) | 0x1000;
    callback = exi2Channel->exiCallback;
    if (callback != 0) {
        callback(2, context);
    }
}

OSInterruptMask AmcEXIEnableInterrupts(void) {
    __OSMaskInterrupts(0x8000);
    __OSSetInterruptHandler(25, AmcDebugIntHandler);
    return __OSUnmaskInterrupts(64);
}

void AmcEXIInit(void) {
    memset(&exi2Control, 0, sizeof(EXI2Control));
    __EXIRegs[10] = 0;
    __SIRegs[15] = 0;
}
