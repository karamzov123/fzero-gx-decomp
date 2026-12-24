#include <dolphin/gx.h>
#include <dolphin/gx/GXPriv.h>
#include "types.h"
#include "sdk_addresses.h"
#include "dolphin/hw_regs.h"
#include <dolphin/os/OSInterrupt.h>
#include <types.h>
#include <dolphin/types.h>
#include <dolphin/os/OSContext.h>
#include <dolphin/os.h>

OSThreadQueue gx_finish_queue;
GXBool gx_draw_done_flag;
GXDrawDoneCallback gx_draw_done_callback;
GXDrawSyncCallback gx_draw_sync_callback;

void OSSleepThread(OSThreadQueue *queue);
void OSWakeupThread(OSThreadQueue *queue);
void OSInitThreadQueue(OSThreadQueue *queue);
__OSInterruptHandler __OSSetInterruptHandler(__OSInterrupt interrupt, __OSInterruptHandler handler);
void GXTokenInterruptHandler(s16 interrupt, OSContext *context);
void GXFinishInterruptHandler(s16 interrupt, OSContext *context);
void GXFlush(void);


void GXSetMisc(GXMiscToken token, u32 val) {
    switch (token) {
    case GX_MT_XF_FLUSH:
        gx->vNum = val;
        gx->vNumNot = !gx->vNum;
        gx->bpSentNot = 1;

        if (gx->vNum != 0) {
            gx->dirtyState |= 8;
        }
        break;
    case GX_MT_DL_SAVE_CONTEXT:
        gx->dlSaveContext = (val != 0);
        break;
    case GX_MT_ABORT_WAIT_COPYOUT:
        gx->abtWaitPECopy = (val != 0);
        break;
    case GX_MT_NULL:
        break;
    default:
        break;
    }
}

extern void PPCSync(void);
extern void __GXSetDirtyState(void);

void GXFlush(void) {
    if (gx->dirtyState) {
        __GXSetDirtyState();
    }
    
    GX_WRITE_U32(0);
    GX_WRITE_U32(0);
    GX_WRITE_U32(0);
    GX_WRITE_U32(0);
    GX_WRITE_U32(0);
    GX_WRITE_U32(0);
    GX_WRITE_U32(0);
    GX_WRITE_U32(0);

    PPCSync();
}

extern u32 PPCMfwpar(void);
extern void PPCMtwpar(u32);

void GXResetWriteGatherPipe(void) {
    u32 status;

    do {
        status = PPCMfwpar();
    } while ((status & 1u) != 0);

    PPCMtwpar(0x0C008000); // fzgx-allow: A1 fixed PPC hardware address
}

typedef signed long long OSTime;

void __GXAbort(void);

GXFifoObj *GXGetGPFifo(void);

OSTime OSGetTime(void);


static inline u32 __GXReadMEMCounterU32(u32 low, u32 high) {
// Hardware or OS state can change asynchronously.
    u32 high0 = GX_GET_MEM_REG(high);
    u32 high1;
    u32 lowValue;
    do {
        high1 = high0;
// Hardware or OS state can change asynchronously.
        lowValue = GX_GET_MEM_REG(low);
// Hardware or OS state can change asynchronously.
        high0 = GX_GET_MEM_REG(high);
    } while (high0 != high1);
    return (high0 << 16) | lowValue;
}

// Hardware or OS state can change asynchronously.

static inline void __GXAbortWait(u32 clocks) {
    OSTime time0;
    OSTime time1;
    time0 = OSGetTime();
    do {
        time1 = OSGetTime();
    } while (time1 - time0 <= (clocks / 4));
}

static inline void __GXAbortWaitPECopyDone(void) {
    u32 peCnt0;
    u32 peCnt1;
    peCnt0 = __GXReadMEMCounterU32(0x28, 0x27);
    do {
        peCnt1 = peCnt0;
        __GXAbortWait(32);
        peCnt0 = __GXReadMEMCounterU32(0x28, 0x27);
    } while (peCnt0 != peCnt1);
}

void __GXAbort(void) {
    if (gx->abtWaitPECopy && GXGetGPFifo() != ((void *)0)) {
        __GXAbortWaitPECopyDone();
    }
    __PIRegs[0x18 / 4] = 1;
    __GXAbortWait(200);
    __PIRegs[0x18 / 4] = 0;
    __GXAbortWait(20);
}


void GXSetDrawSync(u16 token) {
    BOOL enabled;
    u32 reg;

    enabled = OSDisableInterrupts();
    reg = token | 0x48000000;
    GX_WRITE_RAS_REG(reg);
    SET_REG_FIELD(reg, 16, 0, token);
    SET_REG_FIELD(reg, 8, 24, 0x47);
    GX_WRITE_RAS_REG(reg);
    GXFlush();
    OSRestoreInterrupts(enabled);
    gx->bpSentNot = 0;
}


void GXSetDrawDone(void) {
    u32 reg;
    BOOL enabled;

    enabled = OSDisableInterrupts();
    reg = 0x45000002;
    GX_WRITE_RAS_REG(reg);
    GXFlush();
    gx_draw_done_flag = 0;
    OSRestoreInterrupts(enabled);
}


static inline void GXWaitDrawDone(void) {
    BOOL enabled = OSDisableInterrupts();

    while (gx_draw_done_flag == 0) {
        OSSleepThread(&gx_finish_queue);
    }
    OSRestoreInterrupts(enabled);
}

void GXDrawDone(void) {
    GXSetDrawDone();
    GXWaitDrawDone();
}

void GXPokeAlphaMode(GXCompare func, u8 threshold) {
    u32 reg;

    reg = (func << 8) | threshold;
    GX_SET_PE_REG(3, reg);
}

void GXPokeAlphaRead(GXAlphaReadMode mode) {
    u32 reg;

    reg = 0;
    SET_REG_FIELD(reg, 2, 0, mode);
    SET_REG_FIELD(reg, 1, 2, 1);
    GX_SET_PE_REG(4, reg);
}

void GXPokeAlphaUpdate(GXBool update_enable) {
    u32 reg;

    reg = GX_GET_PE_REG(1);
    SET_REG_FIELD(reg, 1, 4, update_enable);
    GX_SET_PE_REG(1, reg);
}

void GXPokeBlendMode(GXBlendMode type, GXBlendFactor src_factor, GXBlendFactor dst_factor, GXLogicOp op) {
    u32 reg;

    reg = GX_GET_PE_REG(1);
    SET_REG_FIELD(reg, 1, 0, (type == GX_BM_BLEND) || (type == GX_BM_SUBTRACT));
    SET_REG_FIELD(reg, 1, 11, (type == GX_BM_SUBTRACT));
    SET_REG_FIELD(reg, 1, 1, (type == GX_BM_LOGIC));
    SET_REG_FIELD(reg, 4, 12, op);
    SET_REG_FIELD(reg, 3, 8, src_factor);
    SET_REG_FIELD(reg, 3, 5, dst_factor);
    SET_REG_FIELD(reg, 8, 24, 0x41);
    GX_SET_PE_REG(1, reg);
}

void GXPokeColorUpdate(GXBool update_enable) {
    u32 reg;

    reg = GX_GET_PE_REG(1);
    SET_REG_FIELD(reg, 1, 3, update_enable);
    GX_SET_PE_REG(1, reg);
}

void GXPokeDstAlpha(GXBool enable, u8 alpha) {
    u32 reg = 0;

    SET_REG_FIELD(reg, 8, 0, alpha);
    SET_REG_FIELD(reg, 1, 8, enable);
    GX_SET_PE_REG(2, reg);
}

void GXPokeDither(GXBool dither) {
    u32 reg;

    reg = GX_GET_PE_REG(1);
    SET_REG_FIELD(reg, 1, 2, dither);
    GX_SET_PE_REG(1, reg);
}

void GXPokeZMode(GXBool compare_enable, GXCompare func, GXBool update_enable) {
    u32 reg = 0;

    SET_REG_FIELD(reg, 1, 0, compare_enable);
    SET_REG_FIELD(reg, 3, 1, func);
    SET_REG_FIELD(reg, 1, 4, update_enable);
    GX_SET_PE_REG(0, reg);
}

void GXPeekARGB(u16 x, u16 y, u32* color) {
    u32 addr = (u32)OSPhysicalToUncached(0x08000000);

    SET_REG_FIELD(addr, 10, 2, x);
    SET_REG_FIELD(addr, 10, 12, y);
    SET_REG_FIELD(addr, 2, 22, 0);
    *color = *(u32*)addr;
}

void GXPeekZ(u16 x, u16 y, u32* z) {
    u32 addr = (u32)OSPhysicalToUncached(0x08000000);

    SET_REG_FIELD(addr, 10, 2, x);
    SET_REG_FIELD(addr, 10, 12, y);
    SET_REG_FIELD(addr, 2, 22, 1);
    *z = *(u32*)addr;
}


GXDrawSyncCallback GXSetDrawSyncCallback(GXDrawSyncCallback callback) {
    GXDrawSyncCallback old = gx_draw_sync_callback;
    BOOL enabled = OSDisableInterrupts();

    gx_draw_sync_callback = callback;
    OSRestoreInterrupts(enabled);
    return old;
}

void GXTokenInterruptHandler(s16 interrupt, OSContext* context) {
    u16 token;
    OSContext exceptionContext;
    u32 reg;

    token = GX_GET_PE_REG(7);
    if (gx_draw_sync_callback != NULL) {
        OSClearContext(&exceptionContext);
        OSSetCurrentContext(&exceptionContext);
        gx_draw_sync_callback(token);
        OSClearContext(&exceptionContext);
        OSSetCurrentContext(context);
    }
    reg = GX_GET_PE_REG(5);
    SET_REG_FIELD(reg, 1, 2, 1);
    GX_SET_PE_REG(5, reg);
}


GXDrawDoneCallback GXSetDrawDoneCallback(GXDrawDoneCallback callback) {
    GXDrawDoneCallback old = gx_draw_done_callback;
    BOOL enabled = OSDisableInterrupts();

    gx_draw_done_callback = callback;
    OSRestoreInterrupts(enabled);
    return old;
}

void GXFinishInterruptHandler(s16 interrupt, OSContext* context) {
    OSContext exceptionContext;
    u32 reg;

    reg = GX_GET_PE_REG(5);
    SET_REG_FIELD(reg, 1, 3, 1);
    GX_SET_PE_REG(5, reg);
    gx_draw_done_flag = 1;
    if (gx_draw_done_callback != NULL) {
        OSClearContext(&exceptionContext);
        OSSetCurrentContext(&exceptionContext);
        gx_draw_done_callback();
        OSClearContext(&exceptionContext);
        OSSetCurrentContext(context);
    }
    OSWakeupThread(&gx_finish_queue);
}

void __GXPEInit(void) {
    u32 reg;
    __OSSetInterruptHandler(0x12, GXTokenInterruptHandler);
    __OSSetInterruptHandler(0x13, GXFinishInterruptHandler);
    OSInitThreadQueue(&gx_finish_queue);
    __OSUnmaskInterrupts(0x2000);
    __OSUnmaskInterrupts(0x1000);
    reg = GX_GET_PE_REG(5);
    SET_REG_FIELD(reg, 1, 2, 1);
    SET_REG_FIELD(reg, 1, 3, 1);
    SET_REG_FIELD(reg, 1, 0, 1);
    SET_REG_FIELD(reg, 1, 1, 1);
    GX_SET_PE_REG(5, reg);
}
