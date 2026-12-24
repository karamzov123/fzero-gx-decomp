#include "dolphin/gx/GXStruct.h"
#include "types.h"
#include "dolphin/gx/GXFunc.h"
#include "sdk_addresses.h"


typedef struct PerfLines {
    f32 left_edge[3];
    f32 left_edge_y1;
    f32 base_edge_start[2];
    f32 base_edge_x1;
    f32 base_edge_y1;
    f32 right_edge_x0;
    f32 right_edge_y0;
    f32 right_edge_x1;
    f32 right_edge_y1;
    f32 top_edge_x0;
    f32 top_edge_y0;
    f32 top_edge_x1;
    f32 top_edge_y1;
    f32 frame_line1[3];
    f32 frame_line1_y1;
    f32 frame_line2[3];
    f32 frame_line2_y1;
    f32 unread_line_points[9];
    f32 unread_line_y0;
    f32 unread_line_x;
    f32 unread_line_y1;
} PerfLines;

typedef struct PerfDrawState {
    f32 mID[3][4];
    f32 mProj[4][4];
    f32 pSave[7];
    u8 pad_8C[0x4];
} PerfDrawState;

typedef struct PerfEntry {
    u8 id;
    u8 pad[3];
    u32 start;
    u32 end;
    u32 gpStart;
    u32 gpEnd;
    s32 split;
    u32 firstStart;
    u32 firstGpStart;
    u32 cacheMissCycles[4];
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
} PerfEntry;

#include "dolphin/perf_event.h"

typedef struct PerfFrame {
    PerfEntry *records;
    u32 count;
    u32 ticks;
    u32 cacheMissCycles;
} PerfFrame;

typedef union PerfWGPipe {
    u8 U8;
    u16 U16;
    u32 U32;
    f32 F32;
} PerfWGPipe;

PerfLines perf_draw_grid_lines = {
    {0.0f, 0.0f, 0.0f}, 10.0f,
    {0.0f, 0.0f}, 616.0f, 0.0f, 616.0f, 0.0f, 616.0f, 10.0f,
    0.0f, 10.0f, 616.0f, 10.0f,
    {205.333328f, 0.0f, 205.333328f}, 10.0f,
    {410.666656f, 0.0f, 410.666656f}, 10.0f,
    {616.0f, 0.0f, 616.0f, 10.0f, 0.0f, 0.0f, 616.0f, 0.0f, 0.0f},
    0.0f, 616.0f, 0.0f,
};
PerfDrawState perf_draw_state;
u32 perf_draw_num_video_frames = 3;
f32 perf_draw_pixels_per_frame = 205.333328f;
GXColor perf_draw_time_bg_color = {200, 200, 200, 200};
GXColor perf_draw_grid_color = {25, 25, 25, 200};
GXColor perf_draw_total_color = {255, 0, 255, 200};
GXColor perf_draw_gp_time_color = {0, 100, 255, 200};
GXColor perf_draw_cpu_time_color = {0, 150, 0, 200};
GXColor perf_draw_link_color = {0, 0, 0, 200};
GXColor perf_draw_bandwidth_bg_color = {50, 50, 50, 200};
GXColor perf_draw_ipc_bg_color = {0, 0, 90, 170};
GXColor perf_draw_wait_bg_color = {90, 0, 0, 170};
GXColor perf_draw_ipc_color = {200, 100, 0, 170};
GXColor perf_draw_cp_req_color = {200, 0, 200, 200};
GXColor perf_draw_tc_req_color = {0, 200, 0, 200};
GXColor perf_draw_cpu_rd_req_color = {255, 255, 0, 200};
GXColor perf_draw_cpu_wr_req_color = {0, 100, 100, 200};
GXColor perf_draw_dsp_req_color = {200, 0, 0, 200};
GXColor perf_draw_io_req_color = {150, 150, 50, 200};
GXColor perf_draw_vi_req_color = {255, 255, 255, 200};
GXColor perf_draw_pe_req_color = {0, 0, 200, 200};
GXColor perf_draw_rf_req_color = {0, 255, 255, 200};
GXColor perf_draw_fi_req_color = {200, 100, 100, 200};
GXColor perf_draw_xf_color = {0, 200, 0, 170};
GXColor perf_draw_ras_color = {200, 200, 0, 170};
u32 perf_draw_auto_scale = 1;
s32 perf_draw_show_bandwidth = 1;
s32 perf_draw_show_ipc = 1;
s32 perf_draw_show_xf = 1;
s32 perf_draw_show_ras[2] = {1, 0};
extern u32 perf_current_frame;
extern PerfFrame *perf_frames;
extern u32 perf_num_events;
void (*perf_draw_callback)(void);
f32 perf_draw_prev_bar_x;
u32 perf_draw_show_key;
u32 perf_draw_bandwidth_clocks;
f32 perf_draw_top_y;
u32 perf_draw_graph_ticks;

extern void PSMTXIdentity(void *);
extern u32 GXSetProjection(void *, u32);
extern void GXClearVtxDesc(void);
extern void GXSetTevOrder(u32 stage, u32 coord, u32 map, u32 color);
extern void GXSetTevOp(u32 stage, u32 mode);
extern void GXSetVtxDesc(u32 attr, u32 type);
extern void GXSetVtxAttrFmt(u32 vtxfmt, u32 attr, u32 cnt, u32 type, u8 frac);
extern void GXSetChanCtrl(u32 chan, u8 enable, u32 amb_src, u32 mat_src, u32 lod_mask, u32 diff_fn, u32 attn_fn);
extern void GXSetNumTexGens(u8);
extern void GXSetNumChans(u8);
extern void GXSetNumTevStages(u8);
extern void GXSetBlendMode(s32, s32, s32, s32);
extern void GXSetZMode(u8, s32, u8);
extern void GXSetZCompLoc(u8 before_tex);
extern void GXSetChanMatColor(s32 chan, GXColor color);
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

void __PERFDrawInit(void (*callback)(void)) {
    u32 counter;

    PSMTXIdentity(&perf_draw_state);
    counter = perf_num_events;
    perf_draw_callback = callback;
    perf_draw_graph_ticks = __OSCoreClock / 60 * 3;
    perf_draw_top_y = ((counter + 1) * 7);
    perf_draw_bandwidth_clocks = __OSBusClock / 120;
    perf_draw_grid_lines.frame_line2_y1 = perf_draw_top_y;
    perf_draw_grid_lines.frame_line1_y1 = perf_draw_top_y;
    perf_draw_grid_lines.top_edge_y1 = perf_draw_top_y;
    perf_draw_grid_lines.top_edge_y0 = perf_draw_top_y;
    perf_draw_grid_lines.right_edge_y1 = perf_draw_top_y;
    perf_draw_grid_lines.left_edge_y1 = perf_draw_top_y;
    perf_draw_grid_lines.top_edge_x1 = 616.0f;
    perf_draw_grid_lines.right_edge_x1 = 616.0f;
    perf_draw_grid_lines.right_edge_x0 = 616.0f;
    perf_draw_grid_lines.base_edge_x1 = 616.0f;
    perf_draw_grid_lines.unread_line_y0 = ((counter + 2) * 19);
    perf_draw_grid_lines.unread_line_y1 = perf_draw_grid_lines.unread_line_y0;
}


void PERFPreDraw(void) {
    u32 i;
    u32 j;
    PerfDrawState *p = &perf_draw_state;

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

static inline f32 BarHeight(u32 ticks, f32 scale) {
    return 140.0f * ((f32)ticks / ((f32)perf_draw_bandwidth_clocks * scale));
}

static inline f32 TicksToX(u32 ticks) {
    return 616.0f * ((f32)ticks / (f32)perf_draw_graph_ticks);
}

static inline f32 FabsInline(f32 x) {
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

void DrawBWBar(PerfEntry *s) {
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
    u32 missCycles;

    interval = s->gpEnd - s->gpStart;
    bwscale = (f32)interval / (__OSCoreClock / 60);
    lastY = 7.0f + perf_draw_top_y;
    x1 = TicksToX(s->gpStart);
    x2 = TicksToX(s->gpEnd);
    if (FabsInline(perf_draw_prev_bar_x - x1) < 1.0f) {
        x1 = perf_draw_prev_bar_x;
    }
    perf_draw_prev_bar_x = x2;

    if (perf_draw_show_bandwidth) {
        delta = s->cpReq[1] - s->cpReq[0];
        height = BarHeight(delta, bwscale);
        if (height > 1.0f) {
            PERF_DRAW_RECT(x1, x2, lastY, lastY + height, perf_draw_cp_req_color);
            lastY += height;
        }
        delta = s->tcReq[1] - s->tcReq[0];
        height = BarHeight(delta, bwscale);
        if (height > 1.0f) {
            PERF_DRAW_RECT(x1, x2, lastY, lastY + height, perf_draw_tc_req_color);
            lastY += height;
        }
        delta = s->cpuRdReq[1] - s->cpuRdReq[0];
        height = BarHeight(delta, bwscale);
        if (height > 1.0f) {
            PERF_DRAW_RECT(x1, x2, lastY, lastY + height, perf_draw_cpu_rd_req_color);
            lastY += height;
        }
        delta = s->cpuWrReq[1] - s->cpuWrReq[0];
        height = BarHeight(delta, bwscale);
        if (height > 1.0f) {
            PERF_DRAW_RECT(x1, x2, lastY, lastY + height, perf_draw_cpu_wr_req_color);
            lastY += height;
        }
        delta = s->dspReq[1] - s->dspReq[0];
        height = BarHeight(delta, bwscale);
        if (height > 1.0f) {
            PERF_DRAW_RECT(x1, x2, lastY, lastY + height, perf_draw_dsp_req_color);
            lastY += height;
        }
        delta = s->ioReq[1] - s->ioReq[0];
        height = BarHeight(delta, bwscale);
        if (height > 1.0f) {
            PERF_DRAW_RECT(x1, x2, lastY, lastY + height, perf_draw_io_req_color);
            lastY += height;
        }
        delta = s->viReq[1] - s->viReq[0];
        height = BarHeight(delta, bwscale);
        if (height > 1.0f) {
            PERF_DRAW_RECT(x1, x2, lastY, lastY + height, perf_draw_vi_req_color);
            lastY += height;
        }
        delta = s->peReq[1] - s->peReq[0];
        height = BarHeight(delta, bwscale);
        if (height > 1.0f) {
            PERF_DRAW_RECT(x1, x2, lastY, lastY + height, perf_draw_pe_req_color);
            lastY += height;
        }
        delta = s->rfReq[1] - s->rfReq[0];
        height = BarHeight(delta, bwscale);
        if (height > 1.0f) {
            PERF_DRAW_RECT(x1, x2, lastY, lastY + height, perf_draw_rf_req_color);
            lastY += height;
        }
        s->fiReq[0] /= 2;
        s->fiReq[1] /= 2;
        delta = s->fiReq[1] - s->fiReq[0];
        height = BarHeight(delta, bwscale);
        if (height > 1.0f) {
            PERF_DRAW_RECT(x1, x2, lastY, lastY + height, perf_draw_fi_req_color);
        }
    }

    if (perf_draw_show_ipc) {
        instructions = s->instructions[1] - s->instructions[0];
        ipc = (f32)instructions / (f32)interval;
        ipcscale = ipc / 2.0f;
        missCycles = s->cacheMissCycles[1] - s->cacheMissCycles[0];
        lastY = 7.0f + (140.0f + (7.0f + perf_draw_top_y));
        height = ipcscale * 50.0f;
        if (height > 1.0f) {
            PERF_DRAW_RECT(x1, x2, lastY, lastY + height, perf_draw_ipc_color);
        }
        GXSetChanMatColor(4, perf_draw_cpu_time_color);
        GXBegin(128, 0, 4);
        height = (50.0f * (f32)missCycles) / (f32)interval;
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

    if (perf_draw_show_xf) {
        lastY = 14.0f + (50.0f + (140.0f + (7.0f + perf_draw_top_y)));
        xfI = s->xfWaitIn[1] - s->xfWaitIn[0];
        xfO = s->xfWaitOut[1] - s->xfWaitOut[0];
        if (rasclocks >= (u32)(xfO + xfI)) {
            xfI = rasclocks - (xfO + xfI);
            height = (50.0f * xfI) / rasclocks;
            if (height > 1.0f) {
                PERF_DRAW_RECT(x1, x2, lastY, lastY + height, perf_draw_xf_color);
            }
        }
    }

    if (perf_draw_show_ras[0]) {
        lastY = 50.0f + (21.0f + (50.0f + (140.0f + (7.0f + perf_draw_top_y))));
        rasBusy = s->rasBusy[1] - s->rasBusy[0];
        height = (50.0f * (f32)rasBusy) / rasclocks;
        if (height > 1.0f) {
            PERF_DRAW_RECT(x1, x2, lastY, lastY + height, perf_draw_ras_color);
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
    lastY = 7.0f + perf_draw_top_y;
    bwscale = 1.0f;
    foo[0] = 0;
    foo[1] = perf_draw_bandwidth_clocks / 10;

    delta = (foo[1] - foo[0]);
    height = BarHeight(delta, bwscale);
    if (height > 1.0f) {
        PERF_DRAW_RECT(x1, x2, lastY, lastY + height, perf_draw_cp_req_color);
        lastY += height;
    }

    delta = (foo[1] - foo[0]);
    height = BarHeight(delta, bwscale);
    if (height > 1.0f) {
        PERF_DRAW_RECT(x1, x2, lastY, lastY + height, perf_draw_tc_req_color);
        lastY += height;
    }

    delta = (foo[1] - foo[0]);
    height = BarHeight(delta, bwscale);
    if (height > 1.0f) {
        PERF_DRAW_RECT(x1, x2, lastY, lastY + height, perf_draw_cpu_rd_req_color);
        lastY += height;
    }

    delta = (foo[1] - foo[0]);
    height = BarHeight(delta, bwscale);
    if (height > 1.0f) {
        PERF_DRAW_RECT(x1, x2, lastY, lastY + height, perf_draw_cpu_wr_req_color);
        lastY += height;
    }

    delta = (foo[1] - foo[0]);
    height = BarHeight(delta, bwscale);
    if (height > 1.0f) {
        PERF_DRAW_RECT(x1, x2, lastY, lastY + height, perf_draw_dsp_req_color);
        lastY += height;
    }

    delta = (foo[1] - foo[0]);
    height = BarHeight(delta, bwscale);
    if (height > 1.0f) {
        PERF_DRAW_RECT(x1, x2, lastY, lastY + height, perf_draw_io_req_color);
        lastY += height;
    }

    delta = (foo[1] - foo[0]);
    height = BarHeight(delta, bwscale);
    if (height > 1.0f) {
        PERF_DRAW_RECT(x1, x2, lastY, lastY + height, perf_draw_vi_req_color);
        lastY += height;
    }

    delta = (foo[1] - foo[0]);
    height = BarHeight(delta, bwscale);
    if (height > 1.0f) {
        PERF_DRAW_RECT(x1, x2, lastY, lastY + height, perf_draw_pe_req_color);
        lastY += height;
    }

    delta = (foo[1] - foo[0]);
    height = BarHeight(delta, bwscale);
    if (height > 1.0f) {
        PERF_DRAW_RECT(x1, x2, lastY, lastY + height, perf_draw_rf_req_color);
        lastY += height;
    }

    delta = (foo[1] - foo[0]);
    height = BarHeight(delta, bwscale);
    if (height > 1.0f) {
        PERF_DRAW_RECT(x1, x2, lastY, lastY + height, perf_draw_fi_req_color);
        lastY += height;
    }
}

static inline void position(f32 x, f32 y, f32 z) {
    __GXWGFifo.F32 = x;
    __GXWGFifo.F32 = y;
    __GXWGFifo.F32 = z;
}

#define DATA(n) (*(f32 *)(grid_data + (n)))

void PERFDumpScreen(void) {
    u8 *grid_data;
    PerfEntry *records;
    PerfEntry *record;
    PerfEvent *desc;
    u32 i;
    u32 j;
    u32 id;
    u32 y;
    u32 delta;
    u32 e;
    f32 total;
    f32 panel_y;
    f32 x;

    grid_data = (u8 *)&perf_draw_grid_lines;
    if (perf_draw_callback != 0) {
        records = perf_frames[perf_current_frame].records;
        if ((s32)perf_draw_auto_scale != 0) {
            perf_draw_num_video_frames = perf_frames[perf_current_frame].ticks / (__OSCoreClock / 60) + 1;
        }
        perf_draw_graph_ticks = (__OSCoreClock / 60) * perf_draw_num_video_frames;
        perf_draw_pixels_per_frame = 616.0f / perf_draw_num_video_frames;
        total = TicksToX(perf_frames[perf_current_frame].ticks);
        GXLoadPosMtxImm(&perf_draw_state, 0);
        GXSetChanMatColor(4, perf_draw_time_bg_color);
        GXBegin(0x80, 0, 4);
        position(0.0f, 0.0f, -1.0f);
        position(0.0f, perf_draw_top_y, -1.0f);
        position(616.0f, perf_draw_top_y, -1.0f);
        position(616.0f, 0.0f, -1.0f);
        GXSetChanMatColor(4, perf_draw_grid_color);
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
        if (perf_draw_num_video_frames > 1) {
            GXBegin(0xA8, 0, (u16)((perf_draw_num_video_frames - 1) * 2));
            for (j = 1; j < perf_draw_num_video_frames; j++) {
                x = TicksToX(j * (__OSCoreClock / 60));
                position(x, DATA(0x44), -1.0f);
                position(x, DATA(0x4C), -1.0f);
            }
        }
        GXSetChanMatColor(4, perf_draw_total_color);
        GXSetLineWidth(32, 0);
        GXBegin(0xA8, 0, 2);
        position(0.0f, 0.0f, -1.0f);
        position(total, 0.0f, -1.0f);
        GXSetChanMatColor(4, perf_draw_cpu_time_color);
        GXBegin(0xA8, 0, 2);
        position(0.0f, 0.0f, -1.0f);
        position(TicksToX(perf_frames[perf_current_frame].cacheMissCycles), 0.0f, -1.0f);
        if ((s32)perf_draw_show_bandwidth != 0) {
            panel_y = 7.0f + perf_draw_top_y;
            GXSetChanMatColor(4, perf_draw_bandwidth_bg_color);
            GXBegin(0x80, 0, 4);
            position(0.0f, panel_y, -1.0f);
            position(0.0f, 140.0f + panel_y, -1.0f);
            position(total, 140.0f + panel_y, -1.0f);
            position(total, panel_y, -1.0f);
        }
        if ((s32)perf_draw_show_ipc != 0) {
            panel_y = 7.0f + (140.0f + (7.0f + perf_draw_top_y));
            GXSetChanMatColor(4, perf_draw_ipc_bg_color);
            GXBegin(0x80, 0, 4);
            position(0.0f, panel_y, -1.0f);
            position(0.0f, 50.0f + panel_y, -1.0f);
            position(total, 50.0f + panel_y, -1.0f);
            position(total, panel_y, -1.0f);
            GXSetChanMatColor(4, perf_draw_link_color);
            GXSetLineWidth(6, 0);
            GXBegin(0xA8, 0, 2);
            position(0.0f, 25.0f + panel_y, -1.0f);
            position(total, 25.0f + panel_y, -1.0f);
        }
        if ((s32)perf_draw_show_xf != 0) {
            panel_y = 14.0f + (50.0f + (140.0f + (7.0f + perf_draw_top_y)));
            GXSetChanMatColor(4, perf_draw_wait_bg_color);
            GXBegin(0x80, 0, 4);
            position(0.0f, panel_y, -1.0f);
            position(0.0f, 50.0f + panel_y, -1.0f);
            position(total, 50.0f + panel_y, -1.0f);
            position(total, panel_y, -1.0f);
        }
        if ((s32)perf_draw_show_ras[0] != 0) {
            panel_y = 50.0f + (21.0f + (50.0f + (140.0f + (7.0f + perf_draw_top_y))));
            GXSetChanMatColor(4, perf_draw_wait_bg_color);
            GXBegin(0x80, 0, 4);
            position(0.0f, panel_y, -1.0f);
            position(0.0f, 50.0f + panel_y, -1.0f);
            position(total, 50.0f + panel_y, -1.0f);
            position(total, panel_y, -1.0f);
        }

        for (i = 0; i < perf_frames[perf_current_frame].count; i++) {
            record = &records[i];
            id = record->id;
            if (id == 0xFF) {
                DrawBWBar(record);
            } else {
                desc = &perf_events[id];
                switch (desc->type) {
                case 1:
                    GXSetChanMatColor(4, desc->color);
                    GXSetLineWidth(32, 0);
                    GXBegin(0xA8, 0, 2);
                    y = (id + 1) * 7;
                    position(TicksToX(record->start), y, -1.0f);
                    position(TicksToX(record->end), y, -1.0f);
                    delta = record->cacheMissCycles[3] - record->cacheMissCycles[2];
                    if (delta != 0) {
                        e = delta + record->start;
                        x = TicksToX(e);
                        GXSetChanMatColor(4, perf_draw_cpu_time_color);
                        GXBegin(0xA8, 0, 2);
                        position(TicksToX(record->start), y, -1.0f);
                        position(x, y, -1.0f);
                    }
                    if (record->gpEnd != 0) {
                        if (record->split == 0) {
                            GXSetChanMatColor(4, perf_draw_gp_time_color);
                            GXSetLineWidth(32, 0);
                            GXBegin(0xA8, 0, 2);
                            position(TicksToX(record->gpStart), perf_draw_top_y, -1.0f);
                            position(TicksToX(record->gpEnd), perf_draw_top_y, -1.0f);
                            DrawBWBar(record);
                            GXSetChanMatColor(4, perf_draw_link_color);
                            GXSetLineWidth(6, 0);
                            GXBegin(0xA8, 0, 4);
                            position(TicksToX(record->gpStart), perf_draw_top_y, -1.0f);
                            position(TicksToX(record->start), y, -1.0f);
                            position(TicksToX(record->gpEnd), perf_draw_top_y, -1.0f);
                            position(TicksToX(record->end), y, -1.0f);
                        } else {
                            GXSetChanMatColor(4, perf_draw_gp_time_color);
                            GXSetLineWidth(32, 0);
                            GXBegin(0xA8, 0, 2);
                            position(TicksToX(record->firstGpStart), perf_draw_top_y, -1.0f);
                            position(TicksToX(record->gpEnd), perf_draw_top_y, -1.0f);
                            DrawBWBar(record);
                            GXSetChanMatColor(4, perf_draw_link_color);
                            GXSetLineWidth(6, 0);
                            GXBegin(0xA8, 0, 4);
                            position(TicksToX(record->firstGpStart), perf_draw_top_y, -1.0f);
                            position(TicksToX(record->firstStart), y, -1.0f);
                            position(TicksToX(record->gpEnd), perf_draw_top_y, -1.0f);
                            position(TicksToX(record->end), y, -1.0f);
                        }
                    }
                    break;
                case 0:
                    GXSetChanMatColor(4, desc->color);
                    GXSetLineWidth(32, 0);
                    GXBegin(0xA8, 0, 2);
                    y = (id + 1) * 7;
                    position(TicksToX(record->start), y, -1.0f);
                    position(TicksToX(record->end), y, -1.0f);
                    delta = record->cacheMissCycles[3] - record->cacheMissCycles[2];
                    if (delta != 0) {
                        e = delta + record->start;
                        x = TicksToX(e);
                        GXSetChanMatColor(4, perf_draw_cpu_time_color);
                        GXBegin(0xA8, 0, 2);
                        position(TicksToX(record->start), y, -1.0f);
                        position(x, y, -1.0f);
                    }
                    break;
                case 2:
                    if (record->split == 0) {
                        GXSetChanMatColor(4, perf_draw_gp_time_color);
                        GXSetLineWidth(32, 0);
                        GXBegin(0xA8, 0, 2);
                        position(TicksToX(record->gpStart), perf_draw_top_y, -1.0f);
                        position(TicksToX(record->gpEnd), perf_draw_top_y, -1.0f);
                        DrawBWBar(record);
                    } else {
                        GXSetChanMatColor(4, perf_draw_gp_time_color);
                        GXSetLineWidth(32, 0);
                        GXBegin(0xA8, 0, 2);
                        position(TicksToX(record->firstGpStart), perf_draw_top_y, -1.0f);
                        position(TicksToX(record->gpEnd), perf_draw_top_y, -1.0f);
                        DrawBWBar(record);
                    }
                    break;
                }
            }
        }
        if ((s32)perf_draw_show_key != 0) {
            DrawKey();
        }
    }
}

void PERFPostDraw(void) {
    PerfDrawState *p = &perf_draw_state;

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
    perf_draw_callback();
}

void PERFSetDrawBWBarKey(u32 show_key) {
    perf_draw_show_key = show_key;
}
