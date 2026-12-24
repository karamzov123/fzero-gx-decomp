#include <dolphin/gx.h>
#include "msl/string.h"
#include <dolphin/gx/GXPriv.h>
#include <dolphin/os/OSInterrupt.h>

typedef struct FifoBackup {
    struct __GXFifoObj fifo;
    GXData gx;
    u32 pad_51C;
} FifoBackup;

FifoBackup gx_display_list_saved_state;
struct __GXFifoObj *gx_display_list_old_cpu_fifo;

extern struct __GXFifoObj *GXGetCPUFifo(void);
extern void __GXSetDirtyState(void);
extern void GXSaveCPUFifo(struct __GXFifoObj *);
extern void __GXSaveCPUFifoAux(struct __GXFifoObj *);
extern void GXSetCPUFifo(struct __GXFifoObj *);
extern void __GXSendFlushPrim(void);

static inline void InitFifoBase(struct __GXFifoObj *fifo, void *base, u32 size) {
    fifo->base = base;
    fifo->top = (u8 *)base + size - 4;
    fifo->size = size;
    fifo->count = 0;
    fifo->rdPtr = base;
    fifo->wrPtr = base;
}

void GXBeginDisplayList(void *start, u32 size) {
    struct __GXFifoObj *token;
    token = GXGetCPUFifo();
    if (gx->dirtyState != 0) {
        __GXSetDirtyState();
    }
    if (gx->dlSaveContext != 0) {
        memcpy(&gx_display_list_saved_state.gx, gx, sizeof(GXData));
    }
    InitFifoBase(&gx_display_list_saved_state.fifo, start, size);
    gx->inDispList = 1;
    GXSaveCPUFifo(token);
    gx_display_list_old_cpu_fifo = token;
    GXSetCPUFifo(&gx_display_list_saved_state.fifo);
}

u32 GXEndDisplayList(void) {
    u32 flag;
    s32 enabled;
    u32 saved;

    if (gx->dirtyState != 0) {
        __GXSetDirtyState();
    }
    flag = (GX_GET_PI_REG(5) >> 26) & 1;
    __GXSaveCPUFifoAux(&gx_display_list_saved_state.fifo);
    GXSetCPUFifo(gx_display_list_old_cpu_fifo);
    if (gx->dlSaveContext != 0) {
        enabled = OSDisableInterrupts();
        saved = gx->cpEnable;
        memcpy(gx, &gx_display_list_saved_state.gx, sizeof(GXData));
        gx->cpEnable = saved;
        OSRestoreInterrupts(enabled);
    }
    gx->inDispList = 0;
    if (flag == 0) {
        return gx_display_list_saved_state.fifo.count;
    }
    return 0;
}

void GXCallDisplayList(void* list, u32 nbytes) {

    if (gx->dirtyState != 0) {
        __GXSetDirtyState();
    }

    if (*(u32*)&gx->vNumNot == 0) {  // checks both vNum and bpSent
        __GXSendFlushPrim();
    }

    GX_WRITE_U8(GX_CMD_CALL_DL);
    GX_WRITE_U32(list);
    GX_WRITE_U32(nbytes);
}
