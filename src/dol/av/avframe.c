/* Frame loop: GP sync and time-out, frame-buffer swap and the common vertex formats. */
#include "types.h"
#include "dolphin/gx/GXFunc.h"
#include "dolphin/vi.h"
#include "dol/gxutil.h"
#include "dolphin/os/OSError.h"
#include "dol/av_display.h"
#include "dolphin/hw_regs.h"
#include "dolphin/os/OSTime.h"
#include "dol/av_vertex_format.h"

extern u32 av_system_flags;
extern u32 av_system_fifo_size;

extern void VISetNextFrameBuffer(void *);
extern void GXSetDrawDone(void);
extern void GXGetFifoPtrs(void *, void **, void **);
extern void GXSetGPFifo(void *);
extern void GXSetCPUFifo(void *fifo);
extern void GXGetGPStatus(u8 *, u8 *, u8 *, u8 *, u8 *);
extern void GXClearVtxDesc(void);
extern void GXSetAlphaCompare(u32 comp0, u8 ref0, u32 op, u32 comp1, u8 ref1);
extern void *GXSetDrawDoneCallback(void (*)(void));
extern void *GXGetGPFifo(void);
extern void *GXGetCPUFifo(void);
extern void GXSaveCPUFifo(void *fifo);
extern void gx_cache_set_color_update(u8);
extern void GXCopyDisp(void* dest, u8 clear);
extern void GXSetDrawSync(u16 token);
extern void gx_cache_set_z_comp_loc(u8 beforeTexture);
extern void gxutil_reset_vtx_desc_cache(void);

void av_frame_set_default_z_alpha(void);
s32 av_frame_switch_cpu_fifo(void);
void av_frame_wait_gp_read_idle(void);
void av_frame_draw_done_callback(void);
void av_frame_set_default_vtx_fmt(void);

typedef void (*AvTimeoutCallback)(void);

void *av_frame_fifo_start_ptr;
u32 av_frame_fifo_used;
u32 av_frame_retrace_interval;
u32 av_frame_begin_retrace_count;
u32 av_frame_begin_tick;
u16 av_frame_draw_sync_received;
u16 av_frame_draw_sync_token;
u32 av_frame_longest_interval;
u16 av_frame_longest_object;
u32 av_frame_interval_start_tick;
u8 av_frame_draw_done;
AvTimeoutCallback av_frame_timeout_callback;

AvVertexAttrFormat av_frame_default_vtx_fmt[12] = {
    { 0x09, 1, 4, 0 }, { 0x0A, 0, 4, 0 }, { 0x0B, 1, 5, 0 }, { 0x0D, 1, 4, 0 },
    { 0x0E, 1, 4, 0 }, { 0x0F, 1, 4, 0 }, { 0x10, 1, 4, 0 }, { 0x11, 1, 4, 0 },
    { 0x12, 1, 4, 0 }, { 0x13, 1, 4, 0 }, { 0x14, 1, 4, 0 }, { 0xFF, 1, 4, 0 },
};
AvVertexAttrFormat avVertexAttrsPacked[12] = {
    { 0x09, 1, 3, 13 }, { 0x0A, 0, 3, 14 }, { 0x0B, 1, 5, 0 }, { 0x0D, 1, 3, 13 },
    { 0x0E, 1, 3, 13 }, { 0x0F, 1, 3, 13 }, { 0x10, 1, 4, 0 }, { 0x11, 1, 4, 0 },
    { 0x12, 1, 4, 0 }, { 0x13, 1, 4, 0 }, { 0x14, 1, 4, 0 }, { 0xFF, 1, 4, 0 },
};
AvVertexAttrFormat avVertexAttrsPositionTex0[3] = {
    { 0x09, 1, 4, 0 }, { 0x0D, 1, 4, 0 }, { 0xFF, 1, 4, 0 },
};

void av_frame_init(void) {
    VISetBlack(0);
    GXSetDrawDoneCallback(av_frame_draw_done_callback);
    av_frame_draw_done = 0;
    GXDrawDone();
    av_frame_retrace_interval = 1;
    av_frame_begin_retrace_count = -1;
    av_frame_draw_sync_received = 0;
    av_frame_draw_sync_token = 0;
    av_frame_set_default_vtx_fmt();
    av_frame_set_default_z_alpha();
    av_frame_fifo_used = 0;
}

void av_frame_begin(void) {
    void *fifo_read_ptr;
    void *fifo_write_ptr;

    av_frame_draw_done = 0;
    GXSetDrawDone();

    if ((av_system_flags & 0x04) != 0) {
        GXGetFifoPtrs(GXGetGPFifo(), &fifo_read_ptr, &fifo_write_ptr);
        GXSaveCPUFifo(GXGetCPUFifo());
        av_frame_wait_gp_read_idle();
        GXSetGPFifo(av_system_display->fifos[(u32)av_frame_switch_cpu_fifo()]);
    }

    GXGetFifoPtrs(GXGetCPUFifo(), &fifo_read_ptr, &fifo_write_ptr);
    av_frame_fifo_start_ptr = fifo_write_ptr;
    gx_cache_set_color_update(1);
    av_frame_set_default_z_alpha();
    GXCopyDisp(av_system_display->currentBuffer, 1);
    av_frame_set_default_vtx_fmt();
    av_frame_begin_retrace_count = VIGetRetraceCount();
    av_frame_begin_tick = OSGetTick();
    av_frame_draw_sync_received = 0;
    av_frame_draw_sync_token = 0;
    av_frame_interval_start_tick = OSGetTick();
    av_frame_longest_interval = 0;
    av_frame_longest_object = 0;
}

s32 av_frame_wait_draw_done(void) {
    void *fifo_read_ptr;
    void *fifo_write_ptr;
    s32 ret;
    OSTime start_time;

    ret = 0;
    start_time = OSGetTime();

    while (av_frame_draw_done == 0) {
        if (OSGetTime() - start_time > (OSTime)OS_TIMER_CLOCK) {
            OSReport("\t[warning]\tGP WAIT Timeout... (sending object %d/%d)\n"
                 "\tlong interval object No.%d = %d micro sec.\n", av_frame_draw_sync_received, av_frame_draw_sync_token, av_frame_longest_object,
                     (av_frame_longest_interval << 3) / (OS_TIMER_CLOCK / 125000));
            if (av_frame_timeout_callback != 0) {
                av_frame_timeout_callback();
            }
            ret = 1;
            break;
        }
    }

    GXGetFifoPtrs(GXGetCPUFifo(), &fifo_read_ptr, &fifo_write_ptr);

    if ((uintptr_t)av_frame_fifo_start_ptr > (uintptr_t)fifo_write_ptr) {
        av_frame_fifo_used = (u32)(av_system_fifo_size + (uintptr_t)fifo_write_ptr - (uintptr_t)av_frame_fifo_start_ptr);
    } else {
        av_frame_fifo_used = (u32)((uintptr_t)fifo_write_ptr - (uintptr_t)av_frame_fifo_start_ptr);
    }

    return ret;
}

void av_frame_show_buffer(void) {
    while (VIGetRetraceCount() - av_frame_begin_retrace_count < av_frame_retrace_interval - 1) {
    }

    VISetNextFrameBuffer(av_system_display->currentBuffer);
    VIFlush();
    VIWaitForRetrace();

    if ((av_system_flags & 0x20) == 0) {
        av_system_display->currentBuffer = av_system_display->frameBuffers[av_system_display->nextBuffer];
        av_system_display->nextBuffer ^= 1;
    }

    av_system_display->frameCount++;
}

void av_frame_set_buffer_hold(s32 value) {
    if (value != 0 || ((value = av_system_flags) & 0x10) != 0) {
        av_system_flags |= 0x20;
    } else {
        av_system_flags = value & ~0x20;
    }
}

u32 av_frame_get_fifo_used(void) {
    return av_frame_fifo_used;
}

void av_frame_set_retrace_interval(u32 interval) {
    av_frame_retrace_interval = interval;
}

AvTimeoutCallback av_frame_set_timeout_callback(AvTimeoutCallback callback) {
    AvTimeoutCallback previous = av_frame_timeout_callback;

    av_frame_timeout_callback = callback;
    return previous;
}

u16 av_frame_set_draw_sync(void) {
    u16 token;

    token = av_frame_draw_sync_token;
    GXSetDrawSync(av_frame_draw_sync_token);
    (av_frame_draw_sync_token) += 1;
    return token;
}

void av_frame_set_default_z_alpha(void) {
    gx_cache_set_z_mode(1, 3, 1);
    GXSetAlphaCompare(7, 0, 0, 7, 0);
    gx_cache_set_z_comp_loc(1);
}

s32 av_frame_switch_cpu_fifo(void) {
    void *fifo;
    void *cpu_fifo;
    cpu_fifo = GXGetCPUFifo();
    fifo = av_system_display->fifos[0];
    if (cpu_fifo != fifo) {
        GXSetCPUFifo(fifo);
        return 1;
    } else {
        GXSetCPUFifo(av_system_display->fifos[1]);
        return 0;
    }
}

void av_frame_wait_gp_read_idle(void) {
    u8 water_mark_status;
    u8 read_idle;
    u8 command_idle;
    u8 breakpoint;

    do {
        GXGetGPStatus(&water_mark_status, &water_mark_status, &read_idle, &command_idle, &breakpoint);
    } while (read_idle != 1);
}

void av_frame_draw_done_callback(void) {
    av_frame_draw_done = 1;
}

void av_frame_set_default_vtx_fmt(void) {
    GXClearVtxDesc();
    gxutil_reset_vtx_desc_cache();
    gxutil_set_vtx_attr_fmt_list(0, av_frame_default_vtx_fmt);
    gxutil_set_vtx_attr_fmt_list(1, avVertexAttrsPacked);
    gxutil_set_vtx_attr_fmt_list(7, avVertexAttrsPositionTex0);
}
