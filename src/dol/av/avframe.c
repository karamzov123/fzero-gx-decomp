/* Frame loop: GP sync and time-out, frame-buffer swap and the common vertex formats. */
#include "types.h"
#include "dol/av_display.h"
#include "dolphin/hw_regs.h"
#include "dolphin/os/OSTime.h"
#include "dol/av_vertex_format.h"

extern u32 lbl_801A6CE0;
extern u32 lbl_801A6CE4;

extern u32 VISetBlack(u32);
extern void VISetNextFrameBuffer(u32);
extern void VIFlush(void);
extern void VIWaitForRetrace(void);
extern u32 GXDrawDone(void);
extern void GXSetDrawDone(void);
extern u32 GXGetFifoPtrs(u32, u32 *, u32 *);
extern void GXSetGPFifo(void *);
extern u32 GXSetCPUFifo(void *);
extern void GXGetGPStatus(u8 *, u8 *, u8 *, u8 *, u8 *);
extern void GXClearVtxDesc(void);
extern u32 GXSetAlphaCompare(u32, u32, u32, u32, u32);
extern u32 GXSetDrawDoneCallback(u32);
extern u32 GXGetGPFifo(void);
extern u32 GXGetCPUFifo(void);
extern void GXSaveCPUFifo(void);
extern void fn_80072B28(u32);
extern void GXCopyDisp(void *, u8);
extern u32 VIGetRetraceCount(void);
extern u32 OSGetTick(void);
extern OSTime OSGetTime(void);
extern void OSReport(const char *, ...);
extern s32 GXSetDrawSync(u16);
extern u32 fn_80072BD0(u32);
extern u32 fn_80074918(u32, u32, u32);
extern void fn_800723F8(void);

void fn_8007001C(void);
s32 fn_80070068(void);
void fn_800700B4(void);
void fn_800700F4(void);
void fn_80070100(void);

typedef void (*AvTimeoutCallback)(void);

u32 lbl_801A6CD8;
u32 lbl_801A6CD4;
u32 lbl_801A6CD0;
u32 lbl_801A6CCC;
u32 lbl_801A6CC8;
u16 lbl_801A6CC6;
u16 lbl_801A6CC4;
u32 lbl_801A6CC0;
u16 lbl_801A6CBC;
u32 lbl_801A6CB8;
u8 lbl_801A6CB4;
AvTimeoutCallback lbl_801A6CB0;

AvVertexAttrFormat lbl_8015A860[12] = {
    { 0x09, 1, 4, 0 }, { 0x0A, 0, 4, 0 }, { 0x0B, 1, 5, 0 }, { 0x0D, 1, 4, 0 },
    { 0x0E, 1, 4, 0 }, { 0x0F, 1, 4, 0 }, { 0x10, 1, 4, 0 }, { 0x11, 1, 4, 0 },
    { 0x12, 1, 4, 0 }, { 0x13, 1, 4, 0 }, { 0x14, 1, 4, 0 }, { 0xFF, 1, 4, 0 },
};
AvVertexAttrFormat avVertexAttrsPacked[12] = {
    { 0x09, 1, 3, 13 }, { 0x0A, 0, 3, 14 }, { 0x0B, 1, 5, 0 }, { 0x0D, 1, 3, 13 },
    { 0x0E, 1, 3, 13 }, { 0x0F, 1, 3, 13 }, { 0x10, 1, 4, 0 }, { 0x11, 1, 4, 0 },
    { 0x12, 1, 4, 0 }, { 0x13, 1, 4, 0 }, { 0x14, 1, 4, 0 }, { 0xFF, 1, 4, 0 },
};
AvVertexAttrFormat avVertexAttrsPositionNormal[3] = {
    { 0x09, 1, 4, 0 }, { 0x0D, 1, 4, 0 }, { 0xFF, 1, 4, 0 },
};

void fn_8006FCB4(void) {
    VISetBlack(0);
    GXSetDrawDoneCallback((u32)fn_800700F4);
    lbl_801A6CB4 = 0;
    GXDrawDone();
    lbl_801A6CD0 = 1;
    lbl_801A6CCC = -1;
    lbl_801A6CC6 = 0;
    lbl_801A6CC4 = 0;
    fn_80070100();
    fn_8007001C();
    lbl_801A6CD4 = 0;
}

void fn_8006FD1C(void) {
    u32 value_c;
    u32 value_8;

    lbl_801A6CB4 = 0;
    GXSetDrawDone();

    if ((lbl_801A6CE0 & 0x04) != 0) {
        GXGetFifoPtrs(GXGetGPFifo(), &value_c, &value_8);
        GXGetCPUFifo();
        GXSaveCPUFifo();
        fn_800700B4();
        GXSetGPFifo(lbl_801A6D30->fifos[(u32)fn_80070068()]);
    }

    GXGetFifoPtrs(GXGetCPUFifo(), &value_c, &value_8);
    lbl_801A6CD8 = value_8;
    fn_80072B28(1);
    fn_8007001C();
    GXCopyDisp((void *)lbl_801A6D30->currentBuffer, 1);
    fn_80070100();
    lbl_801A6CCC = VIGetRetraceCount();
    lbl_801A6CC8 = OSGetTick();
    lbl_801A6CC6 = 0;
    lbl_801A6CC4 = 0;
    lbl_801A6CB8 = OSGetTick();
    lbl_801A6CC0 = 0;
    lbl_801A6CBC = 0;
}

s32 fn_8006FDEC(void) {
    u32 value_c;
    u32 value_8;
    s32 ret;
    OSTime t0;

    ret = 0;
    t0 = OSGetTime();

    while (lbl_801A6CB4 == 0) {
        if (OSGetTime() - t0 > (OSTime)OS_TIMER_CLOCK) {
            OSReport("\t[warning]\tGP WAIT Timeout... (sending object %d/%d)\n"
                 "\tlong interval object No.%d = %d micro sec.\n", lbl_801A6CC6, lbl_801A6CC4, lbl_801A6CBC,
                     (lbl_801A6CC0 << 3) / (OS_TIMER_CLOCK / 125000));
            if (lbl_801A6CB0 != 0) {
                lbl_801A6CB0();
            }
            ret = 1;
            break;
        }
    }

    GXGetFifoPtrs(GXGetCPUFifo(), &value_c, &value_8);

    if (lbl_801A6CD8 > value_8) {
        lbl_801A6CD4 = lbl_801A6CE4 + value_8 - lbl_801A6CD8;
    } else {
        lbl_801A6CD4 = value_8 - lbl_801A6CD8;
    }

    return ret;
}

void fn_8006FEFC(void) {
    while (VIGetRetraceCount() - lbl_801A6CCC < lbl_801A6CD0 - 1) {
    }

    VISetNextFrameBuffer(lbl_801A6D30->currentBuffer);
    VIFlush();
    VIWaitForRetrace();

    if ((lbl_801A6CE0 & 0x20) == 0) {
        lbl_801A6D30->currentBuffer = lbl_801A6D30->frameBuffers[lbl_801A6D30->nextBuffer];
        lbl_801A6D30->nextBuffer ^= 1;
    }

    lbl_801A6D30->frameCount++;
}

void fn_8006FF8C(s32 value) {
    if (value != 0 || ((value = lbl_801A6CE0) & 0x10) != 0) {
        lbl_801A6CE0 |= 0x20;
    } else {
        lbl_801A6CE0 = value & ~0x20;
    }
}

u32 fn_8006FFBC(void) {
    return lbl_801A6CD4;
}

void fn_8006FFC4(u32 arg0) {
    lbl_801A6CD0 = arg0;
}

AvTimeoutCallback fn_8006FFCC(AvTimeoutCallback callback) {
    AvTimeoutCallback previous = lbl_801A6CB0;

    lbl_801A6CB0 = callback;
    return previous;
}

u16 fn_8006FFDC(void) {
    u16 temp_r31;

    temp_r31 = lbl_801A6CC4;
    GXSetDrawSync(lbl_801A6CC4);
    (lbl_801A6CC4) += 1;
    return temp_r31;
}

void fn_8007001C(void) {
    fn_80074918(1, 3, 1);
    GXSetAlphaCompare(7, 0, 0, 7, 0);
    fn_80072BD0(1);
}

s32 fn_80070068(void) {
    void *v0;
    void *t0;
    t0 = (void *)GXGetCPUFifo();
    v0 = lbl_801A6D30->fifos[0];
    if (t0 != v0) {
        GXSetCPUFifo(v0);
        return 1;
    } else {
        GXSetCPUFifo(lbl_801A6D30->fifos[1]);
        return 0;
    }
}

void fn_800700B4(void) {
    u8 v3;
    u8 v2;
    u8 v1;
    u8 v0;

    do {
        GXGetGPStatus(&v3, &v3, &v2, &v1, &v0);
    } while (v2 != 1);
}

void fn_800700F4(void) {
    lbl_801A6CB4 = 1;
}

void fn_80070100(void) {
    GXClearVtxDesc();
    fn_800723F8();
    fn_800726C0(0, lbl_8015A860);
    fn_800726C0(1, avVertexAttrsPacked);
    fn_800726C0(7, avVertexAttrsPositionNormal);
}
