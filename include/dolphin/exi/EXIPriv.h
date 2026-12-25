#ifndef DOLPHIN_EXI_EXIPRIV_H
#define DOLPHIN_EXI_EXIPRIV_H
#include <dolphin/exi.h>
#include <dolphin/os.h>

/* state of a channel */
#define EXI_STATE_DMA 0x1
#define EXI_STATE_IMM 0x2
#define EXI_STATE_LOCKED 0x4
#define EXI_STATE_SELECTED 0x8
#define EXI_STATE_ATTACHED 0x10
#define EXI_STATE_BUSY (EXI_STATE_DMA | EXI_STATE_IMM)

typedef struct EXIControl {
    EXICallback exiCallback;
    EXICallback tcCallback;
    EXICallback extCallback;
    vu32 state;
    int immLen;
    u8 *immBuf;
    u32 dev;
    u32 id;
    s32 idTime;
    int items;
    struct {
        u32 dev;
        EXICallback callback;
    } queue[3];
} EXIControl;
#endif
