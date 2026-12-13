#include <dolphin/gx.h>
#include <dolphin/gx/GXPriv.h>
#include <dolphin/os/OSInterrupt.h>

typedef struct FifoBackup {
    struct __GXFifoObj fifo;
    GXData gx;
    u32 pad_51C;
} FifoBackup;

FifoBackup lbl_801783A0;
struct __GXFifoObj *lbl_801A6C28;

extern struct __GXFifoObj *GXGetCPUFifo(void);
extern void __GXSetDirtyState(void);
extern void *memcpy(void *dest, const void *src, u32 n);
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
        memcpy(&lbl_801783A0.gx, gx, sizeof(GXData));
    }
    InitFifoBase(&lbl_801783A0.fifo, start, size);
    gx->inDispList = 1;
    GXSaveCPUFifo(token);
    lbl_801A6C28 = token;
    GXSetCPUFifo(&lbl_801783A0.fifo);
}

u32 GXEndDisplayList(void) {
    u32 flag;
    s32 enabled;
    u32 saved;

    if (gx->dirtyState != 0) {
        __GXSetDirtyState();
    }
    flag = (GX_GET_PI_REG(5) >> 26) & 1;
    __GXSaveCPUFifoAux(&lbl_801783A0.fifo);
    GXSetCPUFifo(lbl_801A6C28);
    if (gx->dlSaveContext != 0) {
        enabled = OSDisableInterrupts();
        saved = gx->cpEnable;
        memcpy(gx, &lbl_801783A0.gx, sizeof(GXData));
        gx->cpEnable = saved;
        OSRestoreInterrupts(enabled);
    }
    gx->inDispList = 0;
    if (flag == 0) {
        return lbl_801783A0.fifo.count;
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
