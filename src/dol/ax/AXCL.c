
#include "types.h"

typedef struct AXPBMIX {
    unsigned short vL, vDeltaL, vR, vDeltaR;
    unsigned short vAuxAL, vDeltaAuxAL, vAuxAR, vDeltaAuxAR;
    unsigned short vAuxBL, vDeltaAuxBL, vAuxBR, vDeltaAuxBR;
    unsigned short vAuxBS, vDeltaAuxBS, vS, vDeltaS;
    unsigned short vAuxAS, vDeltaAuxAS;
} AXPBMIX;

typedef struct AXPBITD {
    unsigned short flag, bufferHi, bufferLo, shiftL, shiftR;
    unsigned short targetShiftL, targetShiftR;
} AXPBITD;

typedef struct AXPBUPDATE {
    unsigned short updNum[5];
    unsigned short dataHi, dataLo;
} AXPBUPDATE;

typedef struct AXPBDPOP {
    short aL, aAuxAL, aAuxBL, aR, aAuxAR, aAuxBR, aS, aAuxAS, aAuxBS;
} AXPBDPOP;

typedef struct AXPBVE {
    unsigned short currentVolume;
    short currentDelta;
} AXPBVE;

typedef struct AXPBFIR {
    unsigned short numCoefs, coefsHi, coefsLo;
} AXPBFIR;

typedef struct AXPBADDR {
    unsigned short loopFlag, format;
    unsigned short loopAddressHi, loopAddressLo;
    unsigned short endAddressHi, endAddressLo;
    unsigned short currentAddressHi, currentAddressLo;
} AXPBADDR;

typedef struct AXPBADPCM {
    unsigned short a[8][2];
    unsigned short gain, pred_scale, yn1, yn2;
} AXPBADPCM;

typedef struct AXPBSRC {
    unsigned short ratioHi, ratioLo, currentAddressFrac;
    unsigned short last_samples[4];
} AXPBSRC;

typedef struct AXPBADPCMLOOP {
    unsigned short loop_pred_scale, loop_yn1, loop_yn2;
} AXPBADPCMLOOP;

typedef struct AXPBLPF {
    unsigned short on, yn1, a0, b0;
} AXPBLPF;

typedef struct AXPB {
    unsigned short nextHi, nextLo, currHi, currLo;
    unsigned short srcSelect, coefSelect, mixerCtrl, state, type;
    AXPBMIX mix;
    AXPBITD itd;
    AXPBUPDATE update;
    AXPBDPOP dpop;
    AXPBVE ve;
    AXPBFIR fir;
    AXPBADDR addr;
    AXPBADPCM adpcm;
    AXPBSRC src;
    AXPBADPCMLOOP adpcmLoop;
    AXPBLPF lpf;
    unsigned short pad[25];
} AXPB;

void __AXNextFrame(void *sbuffer, void *buffer);

extern u16 __AXCompressorTable[3360];

void __AXGetAuxAInput(uintptr_t *address);

void __AXGetAuxAInputDpl2(uintptr_t *address);

void __AXGetAuxAOutput(uintptr_t *address);

void __AXGetAuxAOutputDpl2R(uintptr_t *address);

void __AXGetAuxAOutputDpl2Ls(uintptr_t *address);

void __AXGetAuxAOutputDpl2Rs(uintptr_t *address);

void __AXGetAuxBInput(uintptr_t *address);

void __AXGetAuxBOutput(uintptr_t *address);

void __AXGetAuxBForDPL2(uintptr_t *address);

void __AXGetAuxBOutputDPL2(uintptr_t *address);

uintptr_t __AXGetStudio(void);

AXPB *__AXGetPBs(void);

void DCFlushRange(void *address, unsigned long length);


static u16 __AXCommandList[2][384];

static u32 __AXCommandListPosition;
static unsigned short *__AXClWrite;
static unsigned long __AXCommandListCycles;
static unsigned long __AXCompressor;
unsigned long __AXClMode;

u32 __AXGetCommandListCycles(void) {
    return __AXCommandListCycles;
}

u8 *__AXGetCommandListAddress(void) {
    u32 index = __AXCommandListPosition;
    u8 *base = (u8 *)__AXCommandList;
    u8 *old = base;

    __AXCommandListPosition = index + 1;
    old += index * 0x300;
    __AXCommandListPosition &= 1;
    __AXClWrite = (unsigned short *)(base + __AXCommandListPosition * 0x300);
    return old;
}

static inline void __AXWriteToCommandList(unsigned short data) {
    *__AXClWrite = data;
    __AXClWrite++;
}

void __AXNextFrame(void *sbuffer, void *buffer) {
    uintptr_t data;
    unsigned short *command_list;
    __AXCommandListCycles = 0x1A9;
    command_list = __AXClWrite;
    data = __AXGetStudio();
    __AXWriteToCommandList(0);
    __AXWriteToCommandList((unsigned short)(data >> 16));
    __AXWriteToCommandList((unsigned short)data);
    __AXCommandListCycles += 0x2E44;
    switch (__AXClMode) {
    case 0:
        __AXWriteToCommandList(7);
        __AXWriteToCommandList((unsigned short)((unsigned long)sbuffer >> 16));
        __AXWriteToCommandList((unsigned long)sbuffer);
        __AXCommandListCycles += 0x546;
        break;
    case 1:
        __AXWriteToCommandList(0x11);
        __AXWriteToCommandList((unsigned short)((unsigned long)sbuffer >> 16));
        __AXWriteToCommandList((unsigned long)sbuffer);
        __AXCommandListCycles += 0x5E6;
        break;
    case 2:
        break;
    }
    data = (uintptr_t)__AXGetPBs();
    __AXWriteToCommandList(2);
    __AXWriteToCommandList((unsigned short)(data >> 16));
    __AXWriteToCommandList((unsigned short)data);
    __AXWriteToCommandList(3);
    if (__AXClMode == 2) {
        __AXGetAuxAInput(&data);
        if (data != 0) {
            __AXWriteToCommandList(0x13);
            __AXWriteToCommandList(data >> 16);
            __AXWriteToCommandList((unsigned short)data);
            __AXGetAuxAInputDpl2(&data);
            __AXWriteToCommandList(data >> 16);
            __AXWriteToCommandList((unsigned short)data);
            __AXGetAuxAOutput(&data);
            __AXWriteToCommandList(data >> 16);
            __AXWriteToCommandList((unsigned short)data);
            __AXGetAuxAOutputDpl2R(&data);
            __AXWriteToCommandList(data >> 16);
            __AXWriteToCommandList((unsigned short)data);
            __AXGetAuxAOutputDpl2Ls(&data);
            __AXWriteToCommandList(data >> 16);
            __AXWriteToCommandList((unsigned short)data);
            __AXGetAuxAOutputDpl2Rs(&data);
            __AXWriteToCommandList(data >> 16);
            __AXWriteToCommandList((unsigned short)data);
            __AXCommandListCycles += 0xDED;
        }
        __AXWriteToCommandList(0x10);
        __AXGetAuxBForDPL2(&data);
        __AXWriteToCommandList(data >> 16);
        __AXWriteToCommandList((unsigned short)data);
        __AXGetAuxBOutputDPL2(&data);
        __AXWriteToCommandList(data >> 16);
        __AXWriteToCommandList((unsigned short)data);
        __AXCommandListCycles += 0xDED;
    } else {
        __AXGetAuxAInput(&data);
        if (data != 0) {
            __AXWriteToCommandList(4);
            __AXWriteToCommandList((unsigned short)(data >> 16));
            __AXWriteToCommandList((unsigned short)data);
            __AXGetAuxAOutput(&data);
            __AXWriteToCommandList((unsigned short)(data >> 16));
            __AXWriteToCommandList((unsigned short)data);
            __AXCommandListCycles += 0xDED;
        }
        __AXGetAuxBInput(&data);
        if (data != 0) {
            __AXWriteToCommandList(5);
            __AXCommandListCycles += 0xDED;
            __AXWriteToCommandList((unsigned short)(data >> 16));
            __AXWriteToCommandList((unsigned short)data);
            __AXGetAuxBOutput(&data);
            __AXWriteToCommandList((unsigned short)(data >> 16));
            __AXWriteToCommandList((unsigned short)data);
        }
    }
    if (__AXCompressor) {
        __AXWriteToCommandList(0x12);
        __AXWriteToCommandList(0x8000);
        __AXWriteToCommandList(0xA);
        __AXWriteToCommandList((unsigned long)__AXCompressorTable >> 16);
        __AXWriteToCommandList((unsigned long)__AXCompressorTable);
        __AXCommandListCycles += 0xBB8;
    }
    __AXWriteToCommandList(0xE);
    __AXWriteToCommandList((unsigned short)((unsigned long)sbuffer >> 16));
    __AXWriteToCommandList((unsigned long)sbuffer);
    __AXWriteToCommandList((unsigned short)((unsigned long)buffer >> 16));
    __AXWriteToCommandList((unsigned long)buffer);
    __AXCommandListCycles += 0x2710;
    __AXWriteToCommandList(0xF);
    __AXCommandListCycles += 2;
    DCFlushRange(command_list, 0x300);
}

void __AXClInit(void) {
    __AXClMode = 0;
    __AXCommandListPosition = 0;
    __AXClWrite = (unsigned short *)__AXCommandList;
    __AXCompressor = 1;
}

// __AXClQuit: empty in retail (single blr).
void __AXClQuit(void) {
}

void AXSetMode(u32 arg0) {
    if (__AXClMode == arg0) {
        return;
    }
    __AXClMode = arg0;
}

u32 AXGetMode(void) {
    return __AXClMode;
}
