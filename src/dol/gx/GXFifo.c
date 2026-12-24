#include <types.h>
#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/os/OSContext.h>
#include <dolphin/os/OSInterrupt.h>
#include <dolphin/os/OSThread.h>
#include <dolphin/gx/GXPriv.h>


u32 gx_overflow_count;
GXBreakPtCallback gx_breakpoint_callback;
u32 gx_overflow_suspend_in_progress;
GXBool gx_cpu_gp_linked;
OSThread *gx_current_thread;
__GXFifoObj *gx_gp_fifo;
__GXFifoObj *gx_cpu_fifo;

s32 OSResumeThread(OSThread *thread);
s32 OSSuspendThread(OSThread *thread);
void PPCSync(void);
void GXFlush(void);
void __GXFifoReadEnable(void);
void __GXFifoReadDisable(void);
void __GXFifoLink(u8 en);
void __GXWriteFifoIntEnable(u8 hiWatermarkEn, u8 loWatermarkEn);
void __GXWriteFifoIntReset(u8 hiWatermarkClr, u8 loWatermarkClr);
void GXInitFifoPtrs(GXFifoObj *fifo, void *readPtr, void *writePtr);
void GXInitFifoLimits(GXFifoObj *fifo, u32 hiWatermark, u32 loWatermark);
void __GXSaveCPUFifoAux(__GXFifoObj *realFifo);
OSThread *OSGetCurrentThread(void);
__OSInterruptHandler __OSSetInterruptHandler(__OSInterrupt interrupt, __OSInterruptHandler handler);

static void GXOverflowHandler(s16 interrupt, OSContext* context) {

    gx_overflow_count++;
    __GXWriteFifoIntEnable(0, 1);
    __GXWriteFifoIntReset(1, 0);
    gx_overflow_suspend_in_progress = TRUE;

    OSSuspendThread(gx_current_thread);
}

static void GXUnderflowHandler(s16 interrupt, OSContext* context) {

    OSResumeThread(gx_current_thread);
    gx_overflow_suspend_in_progress = FALSE;
    __GXWriteFifoIntReset(1, 1);
    __GXWriteFifoIntEnable(1, 0);
}

static void GXBreakPointHandler(s16 interrupt, OSContext* context) {
    OSContext exceptionContext;

    SET_REG_FIELD(gx->cpEnable, 1, 5, 0);
    GX_SET_CP_REG(1, gx->cpEnable);
    if (gx_breakpoint_callback != NULL) {
        OSClearContext(&exceptionContext);
        OSSetCurrentContext(&exceptionContext);
        gx_breakpoint_callback();
        OSClearContext(&exceptionContext);
        OSSetCurrentContext(context);
    }
}

void GXCPInterruptHandler(s16 interrupt, OSContext* context) {
    gx->cpStatus = GX_GET_CP_REG(0);
    if (GET_REG_FIELD(gx->cpEnable, 1, 3) && GET_REG_FIELD(gx->cpStatus, 1, 1)) {
        GXUnderflowHandler(interrupt, context);
    }
    if (GET_REG_FIELD(gx->cpEnable, 1, 2) && GET_REG_FIELD(gx->cpStatus, 1, 0)) {
        GXOverflowHandler(interrupt, context);
    }
    if (GET_REG_FIELD(gx->cpEnable, 1, 5) && GET_REG_FIELD(gx->cpStatus, 1, 4)) {
        GXBreakPointHandler(interrupt, context);
    }
}

void GXInitFifoBase(GXFifoObj* fifo, void* base, u32 size) {
    __GXFifoObj* realFifo = (__GXFifoObj*)fifo;

    realFifo->base = base;
    realFifo->top = (u8*)base + size - 4;
    realFifo->size = size;
    realFifo->count = 0;
    GXInitFifoLimits(fifo, size - 0x4000, (size >> 1) & ~0x1F);
    GXInitFifoPtrs(fifo, base, base);
}

void GXInitFifoPtrs(GXFifoObj* fifo, void* readPtr, void* writePtr) {
    __GXFifoObj* realFifo = (__GXFifoObj *)fifo;
    BOOL enabled;

    enabled = OSDisableInterrupts();
    realFifo->rdPtr = readPtr;
    realFifo->wrPtr = writePtr;
    realFifo->count = (u8*)writePtr - (u8*)readPtr;
    if (realFifo->count < 0) {
        realFifo->count += realFifo->size;
    }
    OSRestoreInterrupts(enabled);
}

void GXInitFifoLimits(GXFifoObj* fifo, u32 hiWatermark, u32 loWatermark) {
    __GXFifoObj* realFifo = (__GXFifoObj*)fifo;

    realFifo->hiWatermark = hiWatermark;
    realFifo->loWatermark = loWatermark;
}

/* The write pointer as a cache-line number; the PAL library lets the 21-bit field drop the segment bits. */
#if VERSION == VERSION_PAL
#define WRITE_PTR_LINE(ptr) ((u32)(ptr) >> 5)
#else
#define WRITE_PTR_LINE(ptr) (((u32)(ptr) & 0x3FFFFFFF) >> 5)
#endif

void GXSetCPUFifo(GXFifoObj* fifo) {
    __GXFifoObj* realFifo = (__GXFifoObj*)fifo;
    BOOL enabled = OSDisableInterrupts();

    gx_cpu_fifo = realFifo;
    if (gx_cpu_fifo == gx_gp_fifo) {
        u32 reg = 0;

        GX_SET_PI_REG(3, (u32)realFifo->base & 0x3FFFFFFF);
        GX_SET_PI_REG(4, (u32)realFifo->top & 0x3FFFFFFF);

        SET_REG_FIELD(reg, 21, 5, WRITE_PTR_LINE(realFifo->wrPtr));
        SET_REG_FIELD(reg, 1, 26, 0);
        GX_SET_PI_REG(5, reg);

        gx_cpu_gp_linked = TRUE;

        __GXWriteFifoIntReset(1, 1);
        __GXWriteFifoIntEnable(1, 0);
        __GXFifoLink(1);
    } else {
        u32 reg;

        if (gx_cpu_gp_linked) {
            __GXFifoLink(0);
            gx_cpu_gp_linked = FALSE;
        }

        __GXWriteFifoIntEnable(0, 0);
        reg = 0;
        GX_SET_PI_REG(3, (u32)realFifo->base & 0x3FFFFFFF);
        GX_SET_PI_REG(4, (u32)realFifo->top & 0x3FFFFFFF);
        SET_REG_FIELD(reg, 21, 5, WRITE_PTR_LINE(realFifo->wrPtr));
        SET_REG_FIELD(reg, 1, 26, 0);
        GX_SET_PI_REG(5, reg);
    }

    PPCSync();
    OSRestoreInterrupts(enabled);
}

void GXSetGPFifo(GXFifoObj* fifo) {
    __GXFifoObj* realFifo = (__GXFifoObj*)fifo;
    BOOL enabled = OSDisableInterrupts();

    __GXFifoReadDisable();
    __GXWriteFifoIntEnable(0, 0);
    gx_gp_fifo = realFifo;

    GX_SET_CP_REG(16, (u32)realFifo->base & 0xFFFF);
    GX_SET_CP_REG(18, (u32)realFifo->top & 0xFFFF);
    GX_SET_CP_REG(24, realFifo->count & 0xFFFF);
    GX_SET_CP_REG(26, (u32)realFifo->wrPtr & 0xFFFF);
    GX_SET_CP_REG(28, (u32)realFifo->rdPtr & 0xFFFF);
    GX_SET_CP_REG(20, (u32)realFifo->hiWatermark & 0xFFFF);
    GX_SET_CP_REG(22, (u32)realFifo->loWatermark & 0xFFFF);
    GX_SET_CP_REG(17, ((u32)realFifo->base & 0x3FFFFFFF) >> 16);
    GX_SET_CP_REG(19, ((u32)realFifo->top & 0x3FFFFFFF) >> 16);
    GX_SET_CP_REG(25, realFifo->count >> 16);
    GX_SET_CP_REG(27, ((u32)realFifo->wrPtr & 0x3FFFFFFF) >> 16);
    GX_SET_CP_REG(29, ((u32)realFifo->rdPtr & 0x3FFFFFFF) >> 16);
    GX_SET_CP_REG(21, (u32)realFifo->hiWatermark >> 16);
    GX_SET_CP_REG(23, (u32)realFifo->loWatermark >> 16);

    PPCSync();

    if (gx_cpu_fifo == gx_gp_fifo) {
        gx_cpu_gp_linked = TRUE;
        __GXWriteFifoIntEnable(1, 0);
        __GXFifoLink(1);
    } else {
        gx_cpu_gp_linked = FALSE;
        __GXWriteFifoIntEnable(0, 0);
        __GXFifoLink(0);
    }

    __GXWriteFifoIntReset(1, 1);
    __GXFifoReadEnable();
    OSRestoreInterrupts(enabled);
}

/* The fifo's read pointer and fill count, from the command processor. */
#define READ_CP_FIFO(fifo) \
    do { \
        u32 temp = GX_GET_CP_REG(29) << 16; \
        temp |= GX_GET_CP_REG(28); \
        (fifo)->rdPtr = OSPhysicalToCached(temp); \
    } while (0); \
    do { \
        u32 temp = GX_GET_CP_REG(25) << 16; \
        temp |= GX_GET_CP_REG(24); \
        (fifo)->count = temp; \
    } while (0)

void GXSaveCPUFifo(GXFifoObj* fifo) {
    __GXFifoObj* realFifo = (__GXFifoObj*)fifo;
    __GXSaveCPUFifoAux(realFifo);
}

void __GXSaveCPUFifoAux(__GXFifoObj *realFifo) {
    BOOL enabled = OSDisableInterrupts();

    GXFlush();
    realFifo->base = OSPhysicalToCached(GX_GET_PI_REG(3));
    realFifo->top = OSPhysicalToCached(GX_GET_PI_REG(4));
    realFifo->wrPtr = OSPhysicalToCached(GX_GET_PI_REG(5) & 0xFBFFFFFF);
    if (gx_cpu_gp_linked) {
        READ_CP_FIFO(realFifo);
    } else {
        realFifo->count = (u8 *)realFifo->wrPtr - (u8 *)realFifo->rdPtr;
        if (realFifo->count < 0) {
            realFifo->count += realFifo->size;
        }
    }
    OSRestoreInterrupts(enabled);
}

void GXGetGPStatus(GXBool* overhi, GXBool* underlow, GXBool* readIdle, GXBool* cmdIdle, GXBool* brkpt) {
    gx->cpStatus = GX_GET_CP_REG(0);
    *overhi   = GET_REG_FIELD(gx->cpStatus, 1, 0);
    *underlow = (int)GET_REG_FIELD(gx->cpStatus, 1, 1);
    *readIdle = (int)GET_REG_FIELD(gx->cpStatus, 1, 2);
    *cmdIdle  = (int)GET_REG_FIELD(gx->cpStatus, 1, 3);
    *brkpt    = (int)GET_REG_FIELD(gx->cpStatus, 1, 4);
}

void GXGetFifoPtrs(GXFifoObj* fifo, void** readPtr, void** writePtr) {
    __GXFifoObj* realFifo = (__GXFifoObj*)fifo;

    if (realFifo == gx_cpu_fifo) {
        realFifo->wrPtr = OSPhysicalToCached(GX_GET_PI_REG(5) & 0xFBFFFFFF);
    }

    if (realFifo == gx_gp_fifo) {
        READ_CP_FIFO(realFifo);
    } else {
        realFifo->count = (u8*)realFifo->wrPtr - (u8*)realFifo->rdPtr;
        if (realFifo->count < 0) {
            realFifo->count += realFifo->size;
        }
    }

    *readPtr = realFifo->rdPtr;
    *writePtr = realFifo->wrPtr;
}

GXBreakPtCallback GXSetBreakPtCallback(GXBreakPtCallback callback) {
    GXBreakPtCallback old = gx_breakpoint_callback;
    BOOL enabled = OSDisableInterrupts();

    gx_breakpoint_callback = callback;
    OSRestoreInterrupts(enabled);
    return old;
}

void __GXFifoInit(void) {
    __OSSetInterruptHandler(17, GXCPInterruptHandler);
    __OSUnmaskInterrupts(0x4000);
    gx_current_thread = OSGetCurrentThread();
    gx_overflow_suspend_in_progress = 0;
    gx_cpu_fifo = 0;
    gx_gp_fifo = 0;
}

void __GXFifoReadEnable(void) {
    SET_REG_FIELD(gx->cpEnable, 1, 0, 1);
    GX_SET_CP_REG(1, gx->cpEnable);
}

void __GXFifoReadDisable(void) {
    SET_REG_FIELD(gx->cpEnable, 1, 0, 0);
    GX_SET_CP_REG(1, gx->cpEnable);
}

void __GXFifoLink(u8 en) {
    SET_REG_FIELD(gx->cpEnable, 1, 4, (en != 0) ? 1 : 0);
    GX_SET_CP_REG(1, gx->cpEnable);
}

void __GXWriteFifoIntEnable(u8 hiWatermarkEn, u8 loWatermarkEn) {
    SET_REG_FIELD(gx->cpEnable, 1, 2, hiWatermarkEn);
    SET_REG_FIELD(gx->cpEnable, 1, 3, loWatermarkEn);
    GX_SET_CP_REG(1, gx->cpEnable);
}

void __GXWriteFifoIntReset(u8 hiWatermarkClr, u8 loWatermarkClr) {
    SET_REG_FIELD(gx->cpClr, 1, 0, hiWatermarkClr);
    SET_REG_FIELD(gx->cpClr, 1, 1, loWatermarkClr);
    GX_SET_CP_REG(2, gx->cpClr);
}

GXFifoObj* GXGetCPUFifo(void) {
    return (GXFifoObj*)gx_cpu_fifo;
}

GXFifoObj* GXGetGPFifo(void) {
    return (GXFifoObj*)gx_gp_fifo;
}
