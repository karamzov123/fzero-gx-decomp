#include "types.h"
#include "dolphin/gx/GXFunc.h"
#include "sdk_addresses.h"

typedef struct PerfColor {
    u8 r, g, b, a;
} PerfColor;

typedef struct PerfLines {
    f32 unk_0[3];
    f32 unk_C;
    f32 unk_10[2];
    f32 unk_18;
    f32 unk_1C;
    f32 unk_20;
    f32 unk_24;
    f32 unk_28;
    f32 unk_2C;
    f32 unk_30;
    f32 unk_34;
    f32 unk_38;
    f32 unk_3C;
    f32 unk_40[3];
    f32 unk_4C;
    f32 unk_50[3];
    f32 unk_5C;
    f32 unk_60[9];
    f32 unk_84;
    f32 unk_88;
    f32 unk_8C;
} PerfLines;

typedef struct PerfDrawState {
    f32 mID[3][4];
    f32 mProj[4][4];
    f32 pSave[7];
    u8 pad_8C[0x4];
} PerfDrawState;

typedef struct PerfRecord {
    u8 id;
    u8 pad[3];
    u32 start;
    u32 end;
    u32 valueC;
    u32 value10;
    s32 flag;
    u32 value18;
    u32 value1C;
    u32 cacheMisses[4];
    u32 instructions[4];
    u32 cpReq[2];
    u32 tcReq[2];
    u32 cpuRdReq[2];
    u32 cpuWrReq[2];
    u32 dspReq[2];
    u32 ioReq[2];
    u32 viReq[2];
    u32 peReq[2];
    u32 rfReq[2];
    u32 fiReq[2];
    u32 xfWaitIn[2];
    u32 xfWaitOut[2];
    u32 rasBusy[2];
    u32 rasClocks[2];
} PerfRecord;

typedef struct PerfDescriptor {
    u32 unk0;
    s32 type;
    u32 unk8;
    PerfColor color;
} PerfDescriptor;

typedef struct PerfFrame {
    PerfRecord *records;
    u32 count;
    u32 ticks;
    u32 other;
} PerfFrame;

typedef union PerfWGPipe {
    u8 U8;
    u16 U16;
    u32 U32;
    f32 F32;
} PerfWGPipe;

PerfLines lbl_8012B658 = {
    {0.0f, 0.0f, 0.0f}, 10.0f,
    {0.0f, 0.0f}, 616.0f, 0.0f, 616.0f, 0.0f, 616.0f, 10.0f,
    0.0f, 10.0f, 616.0f, 10.0f,
    {205.333328f, 0.0f, 205.333328f}, 10.0f,
    {410.666656f, 0.0f, 410.666656f}, 10.0f,
    {616.0f, 0.0f, 616.0f, 10.0f, 0.0f, 0.0f, 616.0f, 0.0f, 0.0f},
    0.0f, 616.0f, 0.0f,
};
PerfDrawState lbl_80178C18;
u32 lbl_801A6590 = 3;
f32 lbl_801A6594 = 205.333328f;
PerfColor lbl_801A6598 = {200, 200, 200, 200};
PerfColor lbl_801A659C = {25, 25, 25, 200};
PerfColor lbl_801A65A0 = {255, 0, 255, 200};
PerfColor lbl_801A65A4 = {0, 100, 255, 200};
PerfColor lbl_801A65A8 = {0, 150, 0, 200};
PerfColor lbl_801A65AC = {0, 0, 0, 200};
PerfColor lbl_801A65B0 = {50, 50, 50, 200};
PerfColor lbl_801A65B4 = {0, 0, 90, 170};
PerfColor lbl_801A65B8 = {90, 0, 0, 170};
PerfColor lbl_801A65BC = {200, 100, 0, 170};
PerfColor lbl_801A65C0 = {200, 0, 200, 200};
PerfColor lbl_801A65C4 = {0, 200, 0, 200};
PerfColor lbl_801A65C8 = {255, 255, 0, 200};
PerfColor lbl_801A65CC = {0, 100, 100, 200};
PerfColor lbl_801A65D0 = {200, 0, 0, 200};
PerfColor lbl_801A65D4 = {150, 150, 50, 200};
PerfColor lbl_801A65D8 = {255, 255, 255, 200};
PerfColor lbl_801A65DC = {0, 0, 200, 200};
PerfColor lbl_801A65E0 = {0, 255, 255, 200};
PerfColor lbl_801A65E4 = {200, 100, 100, 200};
PerfColor lbl_801A65E8 = {0, 200, 0, 170};
PerfColor lbl_801A65EC = {200, 200, 0, 170};
u32 lbl_801A65F0 = 1;
s32 lbl_801A65F4 = 1;
s32 lbl_801A65F8 = 1;
s32 lbl_801A65FC = 1;
s32 lbl_801A6600[2] = {1, 0};
extern u32 lbl_801A6C44;
extern PerfDescriptor *lbl_801A6C48;
extern PerfFrame *lbl_801A6C4C;
extern u32 lbl_801A6C54;
void (*lbl_801A6C74)(void);
f32 lbl_801A6C70;
u32 lbl_801A6C6C;
u32 lbl_801A6C68;
f32 lbl_801A6C64;
u32 lbl_801A6C60;

extern void PSMTXIdentity(void *);
extern u32 GXSetProjection(void *, u32);
extern void GXClearVtxDesc(void);
extern void GXSetTevOrder(u32 stage, u32 coord, u32 map, u32 color);
extern void GXSetTevOp(u32 stage, u32 mode);
extern void GXSetVtxDesc(u32 attr, u32 type);
extern void GXSetVtxAttrFmt(u32 vtxfmt, u32 attr, u32 cnt, u32 type, u8 frac);
extern void GXSetChanCtrl(u32 chan, u8 enable, u32 amb_src, u32 mat_src, u32 light_mask, u32 diff_fn, u32 attn_fn);
extern void GXSetNumTexGens(u32);
extern void GXSetNumChans(u8);
extern void GXSetNumTevStages(u32);
extern void GXSetBlendMode(s32, s32, s32, s32);
extern void GXSetZMode(u8, s32, u8);
extern void GXSetZCompLoc(u8 before_tex);
extern void GXSetChanMatColor();
extern void GXSetLineWidth(u8 width, u32 texOffsets);

#ifdef __MWERKS__
/* fzgx-allow: A1 SDK absolute-addressed OS clock globals */
u32 __OSBusClock AT_ADDRESS(0x80000000 + 0xF8);
u32 __OSCoreClock AT_ADDRESS(0x80000000 + 0xFC);
/* fzgx-allow: A1 SDK absolute-addressed GX write-gather pipe */
volatile PerfWGPipe __GXWGFifo AT_ADDRESS(FZGX_ADDR_GXFIFO);
#else
extern u32 __OSBusClock;
extern u32 __OSCoreClock;
extern volatile PerfWGPipe __GXWGFifo; /* fzgx-allow: S2 hardware GX write-gather pipe register */
#endif

void __PERFDrawInit(void (*arg0)(void)) {
    u32 counter;

    PSMTXIdentity(&lbl_80178C18);
    counter = lbl_801A6C54;
    lbl_801A6C74 = arg0;
    lbl_801A6C60 = __OSCoreClock / 60 * 3;
    lbl_801A6C64 = ((counter + 1) * 7);
    lbl_801A6C68 = __OSBusClock / 120;
    lbl_8012B658.unk_5C = lbl_801A6C64;
    lbl_8012B658.unk_4C = lbl_801A6C64;
    lbl_8012B658.unk_3C = lbl_801A6C64;
    lbl_8012B658.unk_34 = lbl_801A6C64;
    lbl_8012B658.unk_2C = lbl_801A6C64;
    lbl_8012B658.unk_C = lbl_801A6C64;
    lbl_8012B658.unk_38 = 616.0f;
    lbl_8012B658.unk_28 = 616.0f;
    lbl_8012B658.unk_20 = 616.0f;
    lbl_8012B658.unk_18 = 616.0f;
    lbl_8012B658.unk_84 = ((counter + 2) * 19);
    lbl_8012B658.unk_8C = lbl_8012B658.unk_84;
}


void PERFPreDraw(void) {
    u32 i;
    u32 j;
    PerfDrawState *p = &lbl_80178C18;

    GXGetProjectionv(p->pSave);
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            p->mProj[i][j] = 0.0f;
        }
    }
    p->mProj[0][0] = 0.003125f;
    p->mProj[1][1] = 0.004166667f;
    p->mProj[2][2] = 1.0f;
    p->mProj[3][3] = 1.0f;
    p->mProj[0][3] = -0.95f;
    p->mProj[1][3] = -0.87500005f;
    GXSetProjection(p->mProj, 1);
    GXClearVtxDesc();
    GXInvalidateVtxCache();
    GXSetBlendMode(1, 4, 5, 0);
    GXSetZCompLoc(0);
    GXSetNumChans(1);
    GXSetChanCtrl(4, 0, 0, 0, 0, 0, 2);
    GXSetTevOrder(0, 0xff, 0xff, 4);
    GXSetTevOp(0, 4);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetZMode(0, 7, 0);
    GXSetVtxDesc(9, 1);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
}

static inline f32 fn_8003EC44_Height(u32 ticks, f32 scale) {
    return 140.0f * ((f32)ticks / ((f32)lbl_801A6C68 * scale));
}

static inline f32 fn_8003EC44_Coord(u32 ticks) {
    return 616.0f * ((f32)ticks / (f32)lbl_801A6C60);
}

static inline f32 fn_8003EC44_Fabs(f32 x) {
    (*(int *)&x) &= 0x7fffffff;
    return x;
}

#define PERF_DRAW_RECT(x1, x2, y1, y2, color) \
    do {                                      \
        GXSetChanMatColor(4, color);                \
        GXBegin(128, 0, 4);               \
        __GXWGFifo.F32 = (x1);                \
        __GXWGFifo.F32 = (y1);                \
        __GXWGFifo.F32 = -1.0f;        \
        __GXWGFifo.F32 = (x1);                \
        __GXWGFifo.F32 = (y2);                \
        __GXWGFifo.F32 = -1.0f;        \
        __GXWGFifo.F32 = (x2);                \
        __GXWGFifo.F32 = (y2);                \
        __GXWGFifo.F32 = -1.0f;        \
        __GXWGFifo.F32 = (x2);                \
        __GXWGFifo.F32 = (y1);                \
        __GXWGFifo.F32 = -1.0f;        \
    } while (0)

void DrawBWBar(PerfRecord *s) {
    u32 delta;
    u32 interval;
    f32 bwscale;
    f32 lastY;
    f32 x1;
    f32 x2;
    f32 height;
    u32 rasclocks;
    u32 rasBusy;
    u32 xfI;
    u32 xfO;
    u32 instructions;
    f32 ipc;
    f32 ipcscale;
    u32 misses;

    interval = s->value10 - s->valueC;
    bwscale = (f32)interval / (__OSCoreClock / 60);
    lastY = 7.0f + lbl_801A6C64;
    x1 = fn_8003EC44_Coord(s->valueC);
    x2 = fn_8003EC44_Coord(s->value10);
    if (fn_8003EC44_Fabs(lbl_801A6C70 - x1) < 1.0f) {
        x1 = lbl_801A6C70;
    }
    lbl_801A6C70 = x2;

    if (lbl_801A65F4) {
        delta = s->cpReq[1] - s->cpReq[0];
        height = fn_8003EC44_Height(delta, bwscale);
        if (height > 1.0f) {
            PERF_DRAW_RECT(x1, x2, lastY, lastY + height, lbl_801A65C0);
            lastY += height;
        }
        delta = s->tcReq[1] - s->tcReq[0];
        height = fn_8003EC44_Height(delta, bwscale);
        if (height > 1.0f) {
            PERF_DRAW_RECT(x1, x2, lastY, lastY + height, lbl_801A65C4);
            lastY += height;
        }
        delta = s->cpuRdReq[1] - s->cpuRdReq[0];
        height = fn_8003EC44_Height(delta, bwscale);
        if (height > 1.0f) {
            PERF_DRAW_RECT(x1, x2, lastY, lastY + height, lbl_801A65C8);
            lastY += height;
        }
        delta = s->cpuWrReq[1] - s->cpuWrReq[0];
        height = fn_8003EC44_Height(delta, bwscale);
        if (height > 1.0f) {
            PERF_DRAW_RECT(x1, x2, lastY, lastY + height, lbl_801A65CC);
            lastY += height;
        }
        delta = s->dspReq[1] - s->dspReq[0];
        height = fn_8003EC44_Height(delta, bwscale);
        if (height > 1.0f) {
            PERF_DRAW_RECT(x1, x2, lastY, lastY + height, lbl_801A65D0);
            lastY += height;
        }
        delta = s->ioReq[1] - s->ioReq[0];
        height = fn_8003EC44_Height(delta, bwscale);
        if (height > 1.0f) {
            PERF_DRAW_RECT(x1, x2, lastY, lastY + height, lbl_801A65D4);
            lastY += height;
        }
        delta = s->viReq[1] - s->viReq[0];
        height = fn_8003EC44_Height(delta, bwscale);
        if (height > 1.0f) {
            PERF_DRAW_RECT(x1, x2, lastY, lastY + height, lbl_801A65D8);
            lastY += height;
        }
        delta = s->peReq[1] - s->peReq[0];
        height = fn_8003EC44_Height(delta, bwscale);
        if (height > 1.0f) {
            PERF_DRAW_RECT(x1, x2, lastY, lastY + height, lbl_801A65DC);
            lastY += height;
        }
        delta = s->rfReq[1] - s->rfReq[0];
        height = fn_8003EC44_Height(delta, bwscale);
        if (height > 1.0f) {
            PERF_DRAW_RECT(x1, x2, lastY, lastY + height, lbl_801A65E0);
            lastY += height;
        }
        s->fiReq[0] /= 2;
        s->fiReq[1] /= 2;
        delta = s->fiReq[1] - s->fiReq[0];
        height = fn_8003EC44_Height(delta, bwscale);
        if (height > 1.0f) {
            PERF_DRAW_RECT(x1, x2, lastY, lastY + height, lbl_801A65E4);
        }
    }

    if (lbl_801A65F8) {
        instructions = s->instructions[1] - s->instructions[0];
        ipc = (f32)instructions / (f32)interval;
        ipcscale = ipc / 2.0f;
        misses = s->cacheMisses[1] - s->cacheMisses[0];
        lastY = 7.0f + (140.0f + (7.0f + lbl_801A6C64));
        height = ipcscale * 50.0f;
        if (height > 1.0f) {
            PERF_DRAW_RECT(x1, x2, lastY, lastY + height, lbl_801A65BC);
        }
        GXSetChanMatColor(4, lbl_801A65A8);
        GXBegin(128, 0, 4);
        height = (50.0f * (f32)misses) / (f32)interval;
        __GXWGFifo.F32 = x1;
        __GXWGFifo.F32 = (50.0f + lastY) - height;
        __GXWGFifo.F32 = -1.0f;
        __GXWGFifo.F32 = x1;
        __GXWGFifo.F32 = 50.0f + lastY;
        __GXWGFifo.F32 = -1.0f;
        __GXWGFifo.F32 = x2;
        __GXWGFifo.F32 = 50.0f + lastY;
        __GXWGFifo.F32 = -1.0f;
        __GXWGFifo.F32 = x2;
        __GXWGFifo.F32 = (50.0f + lastY) - height;
        __GXWGFifo.F32 = -1.0f;
    }

    rasclocks = s->rasClocks[1] - s->rasClocks[0];

    if (lbl_801A65FC) {
        lastY = 14.0f + (50.0f + (140.0f + (7.0f + lbl_801A6C64)));
        xfI = s->xfWaitIn[1] - s->xfWaitIn[0];
        xfO = s->xfWaitOut[1] - s->xfWaitOut[0];
        if (rasclocks >= (u32)(xfO + xfI)) {
            xfI = rasclocks - (xfO + xfI);
            height = (50.0f * xfI) / rasclocks;
            if (height > 1.0f) {
                PERF_DRAW_RECT(x1, x2, lastY, lastY + height, lbl_801A65E8);
            }
        }
    }

    if (lbl_801A6600[0]) {
        lastY = 50.0f + (21.0f + (50.0f + (140.0f + (7.0f + lbl_801A6C64))));
        rasBusy = s->rasBusy[1] - s->rasBusy[0];
        height = (50.0f * (f32)rasBusy) / rasclocks;
        if (height > 1.0f) {
            PERF_DRAW_RECT(x1, x2, lastY, lastY + height, lbl_801A65EC);
        }
    }
}


void DrawKey(void) {
    u32 delta;
    u32 foo[2];
    f32 bwscale;
    f32 lastY;
    f32 x1;
    f32 x2;
    f32 height;

    x1 = 595.4667f;
    x2 = 616.0f;
    lastY = 7.0f + lbl_801A6C64;
    bwscale = 1.0f;
    foo[0] = 0;
    foo[1] = lbl_801A6C68 / 10;

    delta = (foo[1] - foo[0]);
    height = fn_8003EC44_Height(delta, bwscale);
    if (height > 1.0f) {
        PERF_DRAW_RECT(x1, x2, lastY, lastY + height, lbl_801A65C0);
        lastY += height;
    }

    delta = (foo[1] - foo[0]);
    height = fn_8003EC44_Height(delta, bwscale);
    if (height > 1.0f) {
        PERF_DRAW_RECT(x1, x2, lastY, lastY + height, lbl_801A65C4);
        lastY += height;
    }

    delta = (foo[1] - foo[0]);
    height = fn_8003EC44_Height(delta, bwscale);
    if (height > 1.0f) {
        PERF_DRAW_RECT(x1, x2, lastY, lastY + height, lbl_801A65C8);
        lastY += height;
    }

    delta = (foo[1] - foo[0]);
    height = fn_8003EC44_Height(delta, bwscale);
    if (height > 1.0f) {
        PERF_DRAW_RECT(x1, x2, lastY, lastY + height, lbl_801A65CC);
        lastY += height;
    }

    delta = (foo[1] - foo[0]);
    height = fn_8003EC44_Height(delta, bwscale);
    if (height > 1.0f) {
        PERF_DRAW_RECT(x1, x2, lastY, lastY + height, lbl_801A65D0);
        lastY += height;
    }

    delta = (foo[1] - foo[0]);
    height = fn_8003EC44_Height(delta, bwscale);
    if (height > 1.0f) {
        PERF_DRAW_RECT(x1, x2, lastY, lastY + height, lbl_801A65D4);
        lastY += height;
    }

    delta = (foo[1] - foo[0]);
    height = fn_8003EC44_Height(delta, bwscale);
    if (height > 1.0f) {
        PERF_DRAW_RECT(x1, x2, lastY, lastY + height, lbl_801A65D8);
        lastY += height;
    }

    delta = (foo[1] - foo[0]);
    height = fn_8003EC44_Height(delta, bwscale);
    if (height > 1.0f) {
        PERF_DRAW_RECT(x1, x2, lastY, lastY + height, lbl_801A65DC);
        lastY += height;
    }

    delta = (foo[1] - foo[0]);
    height = fn_8003EC44_Height(delta, bwscale);
    if (height > 1.0f) {
        PERF_DRAW_RECT(x1, x2, lastY, lastY + height, lbl_801A65E0);
        lastY += height;
    }

    delta = (foo[1] - foo[0]);
    height = fn_8003EC44_Height(delta, bwscale);
    if (height > 1.0f) {
        PERF_DRAW_RECT(x1, x2, lastY, lastY + height, lbl_801A65E4);
        lastY += height;
    }
}

static inline void position(f32 x, f32 y, f32 z) {
    __GXWGFifo.F32 = x;
    __GXWGFifo.F32 = y;
    __GXWGFifo.F32 = z;
}

#define DATA(n) (*(f32 *)(p_lbl_8012B658 + (n)))

void PERFDumpScreen(void) {
    u8 *p_lbl_8012B658;
    PerfRecord *records;
    PerfRecord *record;
    PerfDescriptor *desc;
    u32 i;
    u32 j;
    u32 id;
    u32 y;
    u32 delta;
    u32 e;
    f32 total;
    f32 height;
    f32 x;

    p_lbl_8012B658 = (u8 *)&lbl_8012B658;
    if (lbl_801A6C74 != 0) {
        records = lbl_801A6C4C[lbl_801A6C44].records;
        if ((s32)lbl_801A65F0 != 0) {
            lbl_801A6590 = lbl_801A6C4C[lbl_801A6C44].ticks / (__OSCoreClock / 60) + 1;
        }
        lbl_801A6C60 = (__OSCoreClock / 60) * lbl_801A6590;
        lbl_801A6594 = 616.0f / lbl_801A6590;
        total = fn_8003EC44_Coord(lbl_801A6C4C[lbl_801A6C44].ticks);
        GXLoadPosMtxImm(&lbl_80178C18, 0);
        GXSetChanMatColor(4, lbl_801A6598);
        GXBegin(0x80, 0, 4);
        position(0.0f, 0.0f, -1.0f);
        position(0.0f, lbl_801A6C64, -1.0f);
        position(616.0f, lbl_801A6C64, -1.0f);
        position(616.0f, 0.0f, -1.0f);
        GXSetChanMatColor(4, lbl_801A659C);
        GXSetLineWidth(12, 0);
        GXBegin(0xA8, 0, 8);
        position(DATA(0), DATA(4), -1.0f);
        position(DATA(8), DATA(12), -1.0f);
        position(DATA(16), DATA(20), -1.0f);
        position(DATA(24), DATA(28), -1.0f);
        position(DATA(32), DATA(36), -1.0f);
        position(DATA(40), DATA(44), -1.0f);
        position(DATA(48), DATA(52), -1.0f);
        position(DATA(56), DATA(60), -1.0f);
        if (lbl_801A6590 > 1) {
            GXBegin(0xA8, 0, (u16)((lbl_801A6590 - 1) * 2));
            for (j = 1; j < lbl_801A6590; j++) {
                x = fn_8003EC44_Coord(j * (__OSCoreClock / 60));
                position(x, DATA(0x44), -1.0f);
                position(x, DATA(0x4C), -1.0f);
            }
        }
        GXSetChanMatColor(4, lbl_801A65A0);
        GXSetLineWidth(32, 0);
        GXBegin(0xA8, 0, 2);
        position(0.0f, 0.0f, -1.0f);
        position(total, 0.0f, -1.0f);
        GXSetChanMatColor(4, lbl_801A65A8);
        GXBegin(0xA8, 0, 2);
        position(0.0f, 0.0f, -1.0f);
        position(fn_8003EC44_Coord(lbl_801A6C4C[lbl_801A6C44].other), 0.0f, -1.0f);
        if ((s32)lbl_801A65F4 != 0) {
            height = 7.0f + lbl_801A6C64;
            GXSetChanMatColor(4, lbl_801A65B0);
            GXBegin(0x80, 0, 4);
            position(0.0f, height, -1.0f);
            position(0.0f, 140.0f + height, -1.0f);
            position(total, 140.0f + height, -1.0f);
            position(total, height, -1.0f);
        }
        if ((s32)lbl_801A65F8 != 0) {
            height = 7.0f + (140.0f + (7.0f + lbl_801A6C64));
            GXSetChanMatColor(4, lbl_801A65B4);
            GXBegin(0x80, 0, 4);
            position(0.0f, height, -1.0f);
            position(0.0f, 50.0f + height, -1.0f);
            position(total, 50.0f + height, -1.0f);
            position(total, height, -1.0f);
            GXSetChanMatColor(4, lbl_801A65AC);
            GXSetLineWidth(6, 0);
            GXBegin(0xA8, 0, 2);
            position(0.0f, 25.0f + height, -1.0f);
            position(total, 25.0f + height, -1.0f);
        }
        if ((s32)lbl_801A65FC != 0) {
            height = 14.0f + (50.0f + (140.0f + (7.0f + lbl_801A6C64)));
            GXSetChanMatColor(4, lbl_801A65B8);
            GXBegin(0x80, 0, 4);
            position(0.0f, height, -1.0f);
            position(0.0f, 50.0f + height, -1.0f);
            position(total, 50.0f + height, -1.0f);
            position(total, height, -1.0f);
        }
        if ((s32)lbl_801A6600[0] != 0) {
            height = 50.0f + (21.0f + (50.0f + (140.0f + (7.0f + lbl_801A6C64))));
            GXSetChanMatColor(4, lbl_801A65B8);
            GXBegin(0x80, 0, 4);
            position(0.0f, height, -1.0f);
            position(0.0f, 50.0f + height, -1.0f);
            position(total, 50.0f + height, -1.0f);
            position(total, height, -1.0f);
        }

        for (i = 0; i < lbl_801A6C4C[lbl_801A6C44].count; i++) {
            record = &records[i];
            id = record->id;
            if (id == 0xFF) {
                DrawBWBar(record);
            } else {
                desc = &lbl_801A6C48[id];
                switch (desc->type) {
                case 1:
                    GXSetChanMatColor(4, desc->color);
                    GXSetLineWidth(32, 0);
                    GXBegin(0xA8, 0, 2);
                    y = (id + 1) * 7;
                    position(fn_8003EC44_Coord(record->start), y, -1.0f);
                    position(fn_8003EC44_Coord(record->end), y, -1.0f);
                    delta = record->cacheMisses[3] - record->cacheMisses[2];
                    if (delta != 0) {
                        e = delta + record->start;
                        x = fn_8003EC44_Coord(e);
                        GXSetChanMatColor(4, lbl_801A65A8);
                        GXBegin(0xA8, 0, 2);
                        position(fn_8003EC44_Coord(record->start), y, -1.0f);
                        position(x, y, -1.0f);
                    }
                    if (record->value10 != 0) {
                        if (record->flag == 0) {
                            GXSetChanMatColor(4, lbl_801A65A4);
                            GXSetLineWidth(32, 0);
                            GXBegin(0xA8, 0, 2);
                            position(fn_8003EC44_Coord(record->valueC), lbl_801A6C64, -1.0f);
                            position(fn_8003EC44_Coord(record->value10), lbl_801A6C64, -1.0f);
                            DrawBWBar(record);
                            GXSetChanMatColor(4, lbl_801A65AC);
                            GXSetLineWidth(6, 0);
                            GXBegin(0xA8, 0, 4);
                            position(fn_8003EC44_Coord(record->valueC), lbl_801A6C64, -1.0f);
                            position(fn_8003EC44_Coord(record->start), y, -1.0f);
                            position(fn_8003EC44_Coord(record->value10), lbl_801A6C64, -1.0f);
                            position(fn_8003EC44_Coord(record->end), y, -1.0f);
                        } else {
                            GXSetChanMatColor(4, lbl_801A65A4);
                            GXSetLineWidth(32, 0);
                            GXBegin(0xA8, 0, 2);
                            position(fn_8003EC44_Coord(record->value1C), lbl_801A6C64, -1.0f);
                            position(fn_8003EC44_Coord(record->value10), lbl_801A6C64, -1.0f);
                            DrawBWBar(record);
                            GXSetChanMatColor(4, lbl_801A65AC);
                            GXSetLineWidth(6, 0);
                            GXBegin(0xA8, 0, 4);
                            position(fn_8003EC44_Coord(record->value1C), lbl_801A6C64, -1.0f);
                            position(fn_8003EC44_Coord(record->value18), y, -1.0f);
                            position(fn_8003EC44_Coord(record->value10), lbl_801A6C64, -1.0f);
                            position(fn_8003EC44_Coord(record->end), y, -1.0f);
                        }
                    }
                    break;
                case 0:
                    GXSetChanMatColor(4, desc->color);
                    GXSetLineWidth(32, 0);
                    GXBegin(0xA8, 0, 2);
                    y = (id + 1) * 7;
                    position(fn_8003EC44_Coord(record->start), y, -1.0f);
                    position(fn_8003EC44_Coord(record->end), y, -1.0f);
                    delta = record->cacheMisses[3] - record->cacheMisses[2];
                    if (delta != 0) {
                        e = delta + record->start;
                        x = fn_8003EC44_Coord(e);
                        GXSetChanMatColor(4, lbl_801A65A8);
                        GXBegin(0xA8, 0, 2);
                        position(fn_8003EC44_Coord(record->start), y, -1.0f);
                        position(x, y, -1.0f);
                    }
                    break;
                case 2:
                    if (record->flag == 0) {
                        GXSetChanMatColor(4, lbl_801A65A4);
                        GXSetLineWidth(32, 0);
                        GXBegin(0xA8, 0, 2);
                        position(fn_8003EC44_Coord(record->valueC), lbl_801A6C64, -1.0f);
                        position(fn_8003EC44_Coord(record->value10), lbl_801A6C64, -1.0f);
                        DrawBWBar(record);
                    } else {
                        GXSetChanMatColor(4, lbl_801A65A4);
                        GXSetLineWidth(32, 0);
                        GXBegin(0xA8, 0, 2);
                        position(fn_8003EC44_Coord(record->value1C), lbl_801A6C64, -1.0f);
                        position(fn_8003EC44_Coord(record->value10), lbl_801A6C64, -1.0f);
                        DrawBWBar(record);
                    }
                    break;
                }
            }
        }
        if ((s32)lbl_801A6C6C != 0) {
            DrawKey();
        }
    }
}

void PERFPostDraw(void) {
    PerfDrawState *p = &lbl_80178C18;

    p->mProj[0][0] = 0.0f;
    p->mProj[0][1] = 0.0f;
    p->mProj[0][2] = 0.0f;
    p->mProj[0][3] = 0.0f;
    p->mProj[1][0] = 0.0f;
    p->mProj[1][1] = 0.0f;
    p->mProj[1][2] = 0.0f;
    p->mProj[1][3] = 0.0f;
    p->mProj[2][0] = 0.0f;
    p->mProj[2][1] = 0.0f;
    p->mProj[2][2] = 0.0f;
    p->mProj[2][3] = 0.0f;
    p->mProj[3][0] = 0.0f;
    p->mProj[3][1] = 0.0f;
    p->mProj[3][2] = 0.0f;
    p->mProj[3][3] = 0.0f;
    p->mProj[0][0] = p->pSave[1];
    p->mProj[0][2] = p->pSave[2];
    p->mProj[1][1] = p->pSave[3];
    p->mProj[1][2] = p->pSave[4];
    p->mProj[2][2] = p->pSave[5];
    p->mProj[2][3] = p->pSave[6];
    p->mProj[3][2] = -1.0f;
    GXSetProjection(p->mProj, 0);
    lbl_801A6C74();
}

void PERFSetDrawBWBarKey(u32 arg0) {
    lbl_801A6C6C = arg0;
}
