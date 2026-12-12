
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

void fn_8002123C(void *sbuffer, void *buffer);

extern u16 __AXCompressorTable[3360];

void fn_80020E4C(u32 *address);

void fn_80020E80(u32 *address);

void fn_80020EA0(u32 *address);

void fn_80020EBC(u32 *address);

void fn_80020EDC(u32 *address);

void fn_80020EFC(u32 *address);

void fn_80020F1C(u32 *address);

void fn_80020F50(u32 *address);

void fn_80020F6C(u32 *address);

void fn_80020F88(u32 *address);

u32 fn_8002201C(void);

AXPB *fn_80022E5C(void);

void DCFlushRange(void *address, unsigned long length);


static u16 __AXCommandList[2][384];

static u32 __AXCommandListPosition;
static unsigned short *__AXClWrite;
static unsigned long __AXCommandListCycles;
static unsigned long __AXCompressor;
unsigned long __AXClMode;

u32 fn_800211F8(void) {
    return __AXCommandListCycles;
}

u8 *fn_80021200(void) {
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

void fn_8002123C(void *sbuffer, void *buffer) {
    unsigned long data;
    unsigned short *command_list;
    __AXCommandListCycles = 0x1A9;
    command_list = __AXClWrite;
    data = fn_8002201C();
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
    data = (unsigned long)fn_80022E5C();
    __AXWriteToCommandList(2);
    __AXWriteToCommandList((unsigned short)(data >> 16));
    __AXWriteToCommandList((unsigned short)data);
    __AXWriteToCommandList(3);
    if (__AXClMode == 2) {
        fn_80020E4C(&data);
        if (data != 0) {
            __AXWriteToCommandList(0x13);
            __AXWriteToCommandList(data >> 16);
            __AXWriteToCommandList((unsigned short)data);
            fn_80020E80(&data);
            __AXWriteToCommandList(data >> 16);
            __AXWriteToCommandList((unsigned short)data);
            fn_80020EA0(&data);
            __AXWriteToCommandList(data >> 16);
            __AXWriteToCommandList((unsigned short)data);
            fn_80020EBC(&data);
            __AXWriteToCommandList(data >> 16);
            __AXWriteToCommandList((unsigned short)data);
            fn_80020EDC(&data);
            __AXWriteToCommandList(data >> 16);
            __AXWriteToCommandList((unsigned short)data);
            fn_80020EFC(&data);
            __AXWriteToCommandList(data >> 16);
            __AXWriteToCommandList((unsigned short)data);
            __AXCommandListCycles += 0xDED;
        }
        __AXWriteToCommandList(0x10);
        fn_80020F6C(&data);
        __AXWriteToCommandList(data >> 16);
        __AXWriteToCommandList((unsigned short)data);
        fn_80020F88(&data);
        __AXWriteToCommandList(data >> 16);
        __AXWriteToCommandList((unsigned short)data);
        __AXCommandListCycles += 0xDED;
    } else {
        fn_80020E4C(&data);
        if (data != 0) {
            __AXWriteToCommandList(4);
            __AXWriteToCommandList((unsigned short)(data >> 16));
            __AXWriteToCommandList((unsigned short)data);
            fn_80020EA0(&data);
            __AXWriteToCommandList((unsigned short)(data >> 16));
            __AXWriteToCommandList((unsigned short)data);
            __AXCommandListCycles += 0xDED;
        }
        fn_80020F1C(&data);
        if (data != 0) {
            __AXWriteToCommandList(5);
            __AXCommandListCycles += 0xDED;
            __AXWriteToCommandList((unsigned short)(data >> 16));
            __AXWriteToCommandList((unsigned short)data);
            fn_80020F50(&data);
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

void fn_800218EC(void) {
    __AXClMode = 0;
    __AXCommandListPosition = 0;
    __AXClWrite = (unsigned short *)__AXCommandList;
    __AXCompressor = 1;
}

// fn_80021910: empty in retail (single blr).
void fn_80021910(void) {
}

void fn_80021914(u32 arg0) {
    if (__AXClMode == arg0) {
        return;
    }
    __AXClMode = arg0;
}

u32 fn_80021928(void) {
    return __AXClMode;
}
