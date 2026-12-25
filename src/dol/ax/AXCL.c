
#include "dol/sound_mode.h"
#include "dolphin/ax.h"
#include "dolphin/os/OSCache.h"
#include "types.h"













void __AXNextFrame(void *sbuffer, void *buffer);
















static u16 __AXCommandList[2][384];

static u32 __AXCommandListPosition;
static unsigned short *__AXClWrite;
static unsigned long __AXCommandListCycles;
static unsigned long __AXCompressor;
u32 __AXClMode;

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
    case AX_MODE_STEREO:
        __AXWriteToCommandList(7);
        __AXWriteToCommandList((unsigned short)((unsigned long)sbuffer >> 16));
        __AXWriteToCommandList((unsigned long)sbuffer);
        __AXCommandListCycles += 0x546;
        break;
    case AX_MODE_SURROUND:
        __AXWriteToCommandList(0x11);
        __AXWriteToCommandList((unsigned short)((unsigned long)sbuffer >> 16));
        __AXWriteToCommandList((unsigned long)sbuffer);
        __AXCommandListCycles += 0x5E6;
        break;
    case AX_MODE_DPL2:
        break;
    }
    data = (uintptr_t)__AXGetPBs();
    __AXWriteToCommandList(2);
    __AXWriteToCommandList((unsigned short)(data >> 16));
    __AXWriteToCommandList((unsigned short)data);
    __AXWriteToCommandList(3);
    if (__AXClMode == AX_MODE_DPL2) {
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
    __AXClMode = AX_MODE_STEREO;
    __AXCommandListPosition = 0;
    __AXClWrite = (unsigned short *)__AXCommandList;
    __AXCompressor = 1;
}

// __AXClQuit: empty in retail (single blr).
void __AXClQuit(void) {
}

void AXSetMode(u32 mode) {
    if (__AXClMode == mode) {
        return;
    }
    __AXClMode = mode;
}

u32 AXGetMode(void) {
    return __AXClMode;
}
