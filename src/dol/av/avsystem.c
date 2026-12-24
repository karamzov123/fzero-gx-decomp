/* AV system: locked-cache blocks, arenas, render mode and GX start-up. */
#include "dolphin/gx/GXStruct.h"
#include "types.h"
#include "dolphin/gx/GXFunc.h"
#include "dolphin/vi.h"
#include "dolphin/os/OSArena.h"
#include "dol/gxutil.h"
#include "dol/gx_tables.h"
#include "dolphin/os/OSCache.h"
#include "dol/mathutil.h"
#include "dolphin/os/OSError.h"
#include "dol/av_display.h"
#include "dolphin/os/OSTime.h"
#include "dol/av_vertex_format.h"
#include "dol/globals.h"

#include "mathutil_data.h"















typedef enum AvSysPixelFmt {
    AVSYS_GX_PF_RGB8_Z24,
    AVSYS_GX_PF_RGBA6_Z24,
    AVSYS_GX_PF_RGB565_Z16,
    AVSYS_GX_PF_Z24,
    AVSYS_GX_PF_Y8,
    AVSYS_GX_PF_U8,
    AVSYS_GX_PF_V8,
    AVSYS_GX_PF_YUV420,
} AvSysPixelFmt;

typedef enum AvSysZFmt16 {
    AVSYS_GX_ZC_LINEAR,
    AVSYS_GX_ZC_NEAR,
    AVSYS_GX_ZC_MID,
    AVSYS_GX_ZC_FAR,
} AvSysZFmt16;


extern void VISetNextFrameBuffer(void *);
extern void *GXInit(void *, u32);
extern u32 GXSetDispCopyYScale(f32);
extern void GXInitFifoBase(void *, void *, u32);
extern void GXInitFifoPtrs(void *, void *, void *);
extern void GXSetDispCopyGamma(u32 gamma);
extern void GXCopyDisp(void* dest, u8 clear);
extern void LCEnable(void);
extern u32 OSGetConsoleSimulatedMemSize(void);
extern u32 OSGetPhysicalMemSize(void);
extern void GXSetDstAlpha(u8 enable, u8 alpha);
extern void gxutil_init(void);
extern void gx_cache_set_disp_copy_src(u16, u16, u16, u16);
extern void gx_cache_set_disp_copy_dst(u16, u16);

extern void gx_cache_set_copy_clear(GXColor color, u32 z);
extern void GXSetPixelFmt(u32 pix_fmt, u32 z_fmt);
extern void GXSetDither(u8);
void av_system_init_math_constants(void);
void *av_system_alloc_from_arena(u32 size);

u8 av_system_alloc_from_top = 1;
u8 av_system_unread_arena_init_flag = 1;

MathutilData *av_system_mathutil_data;
uintptr_t av_system_extra_mem_bottom;
uintptr_t av_system_extra_mem_top;
GXRenderModeObj *av_system_render_mode_ptr;
uintptr_t av_system_lc_base;
u32 av_system_lc_used;
u8 av_system_deflicker;
u8 av_system_force_24mb;
u8 av_system_keep_full_arena;
u32 av_system_fifo_size;
u32 av_system_flags;

u8 av_system_lc_block_table[16];
GXRenderModeObj av_system_render_mode;
u8 av_system_second_fifo[0x80]; /* GXFifoObj */

static inline uintptr_t av_system_reserve_lc(u32 size) {
    uintptr_t p = av_system_lc_base + av_system_lc_used;

    av_system_lc_used += size;
    return p;
}

void av_system_init_lc(s32 useLC) {
    s32 i;

    if (useLC) {
        LCEnable();
        av_system_lc_base = LC_BASE;
        av_system_flags |= 2;
    } else {
        av_system_lc_base = (uintptr_t)av_system_alloc_from_arena(0x4000);
    }
    av_system_lc_used = 0;
    av_system_mathutil_data = (MathutilData *)av_system_reserve_lc(sizeof(MathutilData));
    av_system_display = (AvDisplay *)av_system_reserve_lc(sizeof(AvDisplay));
    av_system_lc_used = (((av_system_lc_used - 1) >> 5) + 1) << 5;
    gx_cache = (struct GXStateCache *)av_system_reserve_lc(0xCA0);
    av_system_lc_used = (av_system_lc_used + 0x3FF) & ~0x3FF;
    for (i = 0; i < 16; i++) {
        u8 value;
        if (i < 14) {
            if (i * 0x400 <= av_system_lc_used) value = 0xFF;
            else value = 0;
        } else value = 1;
        av_system_lc_block_table[i] = value;
    }
}

u8 *av_system_alloc_lc_blocks(u32 block_count) {
    s32 k;
    s32 i;
    s32 j;
    u32 n;
    uintptr_t result;

    result = 0;
    for (i = 0; i < 16; i++) {
        if (av_system_lc_block_table[i] == 0) {
            n = block_count - 1;
            j = i + 1;
            while (n != 0 && j < 16) {
                if (av_system_lc_block_table[j] != 0) {
                    break;
                }
                n--;
                j++;
            }
            if (n == 0) {
                result = av_system_lc_base + (i << 10);
                for (k = 0; k < block_count; k++) {
                    av_system_lc_block_table[i + k] = block_count - k;
                }
                break;
            }
        }
    }
    if (result == 0) {
        OSPanic("avsystem.c", 158, "\n\n... Not enough Locked Cache.\n");
    }
    return (u8 *)result;
}

/* Messages of functions the linker removed. */
char av_system_str_arena_direction_no_effect[] = "ArenaAllocateDirection: no effect this call.\n";
char av_system_str_simulate_24mb_no_effect[] = "SetSimulate24MB: no effect this call.\n";
char av_system_str_absolute_24mb_no_effect[] = "SetAbsolute24MB: no effect this call.\n";

s32 av_system_count_free_lc_blocks(void) {
    s32 i;
    s32 count;

    count = 0;
    for (i = 0; i < 16; i++) {
        if (av_system_lc_block_table[i] != 0) {
            count++;
        }
    }
    return 16 - count;
}

void av_system_init_arena(void) {
    u32 flags;
    u32 physical_size;
    u32 simulated_size;
    void *arena_lo;
    uintptr_t arena_hi;

    arena_lo = OSGetArenaLo();
    arena_hi = (uintptr_t)OSGetArenaHi();
    av_system_extra_mem_top = 0;
    av_system_extra_mem_bottom = 0;
    simulated_size = OSGetConsoleSimulatedMemSize();
    if (((av_system_force_24mb) != 0) || (simulated_size <= 0x01800000U)) {
        physical_size = 0x01800000;
    } else {
        physical_size = OSGetPhysicalMemSize();
    }
    if (physical_size > 0x01800000U) {
        flags = av_system_flags | 8;
        av_system_flags = flags;
        if (av_system_keep_full_arena == 0) {
            av_system_extra_mem_top = arena_hi;
            av_system_flags = flags | 1;
            arena_hi -= simulated_size + 0xFE800000;
            av_system_extra_mem_bottom = arena_hi;
        } else {
            av_system_extra_mem_bottom = arena_hi;
            av_system_extra_mem_top = arena_hi + (physical_size - simulated_size);
        }
    }
    av_system_unread_arena_init_flag = 0;
    OSSetArenaLo(arena_lo);
    OSSetArenaHi((void *)arena_hi);
    av_system_init_math_constants();
}

#ifdef VERSION_GFZP01
extern u32 OSGetEuRgb60Mode(void);
#endif

void av_system_set_render_mode(s32 progressive) {
    s32 tv_format;

    tv_format = VIGetTvFormat();
    switch (tv_format) {
    case 0:
        if (progressive != 0) {
            av_system_render_mode_ptr = &GXNtsc480Prog;
        } else {
            av_system_render_mode_ptr = &GXNtsc480IntDf;
        }
        break;
    case 1:
#ifdef VERSION_GFZP01
    case 5:
        if (OSGetEuRgb60Mode() == 1) {
            av_system_render_mode_ptr = &GXEurgb60Hz480IntDf;
        } else {
            av_system_render_mode_ptr = &GXPal528IntDf;
        }
#else
        av_system_render_mode_ptr = &GXPal528IntDf;
#endif
        break;
    case 2:
        av_system_render_mode_ptr = &GXMpal480IntDf;
        break;
    default:
#ifdef VERSION_GFZP01
        OSPanic("avsystem.c", 0x15D, "init_system: invalid TV format\n");
#else
        OSPanic("avsystem.c", 0x157, "init_system: invalid TV format\n");
#endif
        break;
    }
    GXAdjustForOverscan(av_system_render_mode_ptr, &av_system_render_mode, 0, 0x10);
    av_system_render_mode_ptr = &av_system_render_mode;
    VIConfigure(&av_system_render_mode);
    av_system_deflicker = 1;
}

void av_system_set_deflicker(s32 enable) {
    GXRenderModeObj *mode;

    if (enable == av_system_deflicker) {
        return;
    }
    av_system_deflicker = enable;
    if ((enable & 0xff) != 0) {
        mode = &GXNtsc480IntDf;
    } else {
        mode = &GXNtsc480Int;
    }
    GXSetCopyFilter(mode->aa, mode->sample_pattern, 1, mode->vfilter);
}

void av_system_set_single_frame_buffer(u32 enable) {
    if ((s32)enable == 0) {
        return;
    }
    av_system_flags = (av_system_flags | 48);
}

void av_system_init_gx(u32 use_second_fifo, u32 fifo_size, u32 use_dst_alpha) {
    void *fifo_obj;
    void *fifo_mem;
    void *front_buffer;
    void *back_buffer;
    s32 flush_size;
    u32 frame_buffer_size;

    frame_buffer_size = (((((av_system_render_mode_ptr->fbWidth + 15) & 0xFFF0) * 528) << 1));
    front_buffer = av_system_alloc_from_arena(frame_buffer_size);
    flush_size = ((frame_buffer_size + 31) & ~0x1F);
    DCFlushRange(front_buffer, flush_size);
    if ((av_system_flags & 0x10) == 0) {
        back_buffer = av_system_alloc_from_arena(frame_buffer_size);
        DCFlushRange(back_buffer, flush_size);
    }
    fifo_mem = av_system_alloc_from_arena(fifo_size);
    av_system_fifo_size = fifo_size;
    fifo_obj = GXInit(fifo_mem, fifo_size);
    av_system_display->fifos[0] = fifo_obj;
    if ((s32)use_second_fifo != 0) {
        av_system_flags = (av_system_flags | 4);
        av_system_display->fifos[1] = av_system_second_fifo;
        fifo_mem = av_system_alloc_from_arena(fifo_size);
        GXInitFifoBase(av_system_second_fifo, fifo_mem, fifo_size);
        GXInitFifoPtrs(av_system_second_fifo, fifo_mem, fifo_mem);
    }
    av_system_display->frameBuffers[0] = front_buffer;
    if ((av_system_flags & 0x10) != 0) {
        av_system_display->frameBuffers[1] = front_buffer;
    } else {
        av_system_display->frameBuffers[1] = back_buffer;
    }
    av_system_display->currentBuffer = av_system_display->frameBuffers[1];
    av_system_display->frameCount = 0;
    av_system_display->nextBuffer = 0;
    gxutil_init();
    GXSetViewport(0.0f, 0.0f, av_system_render_mode_ptr->fbWidth, av_system_render_mode_ptr->efbHeight, 0.0f, 1.0f);
    gx_cache_set_scissor(0, 0, av_system_render_mode_ptr->fbWidth, av_system_render_mode_ptr->efbHeight);
    gx_cache_set_disp_copy_src(0, 0, av_system_render_mode_ptr->fbWidth, av_system_render_mode_ptr->efbHeight);
    gx_cache_set_disp_copy_dst(av_system_render_mode_ptr->fbWidth, av_system_render_mode_ptr->xfbHeight);
    GXSetDispCopyYScale((f32)av_system_render_mode_ptr->xfbHeight / av_system_render_mode_ptr->efbHeight);
    GXSetCopyFilter(av_system_render_mode_ptr->aa, av_system_render_mode_ptr->sample_pattern, 1, av_system_render_mode_ptr->vfilter);
    if ((s32)use_dst_alpha != 0) {
        GXSetPixelFmt(AVSYS_GX_PF_RGBA6_Z24, AVSYS_GX_ZC_LINEAR);
        GXSetDither(1);
        GXSetDstAlpha(1, 0);
    } else {
        GXSetPixelFmt(AVSYS_GX_PF_RGB8_Z24, AVSYS_GX_ZC_LINEAR);
        GXSetDither(0);
    }
    gx_cache_set_copy_clear((GXColor){0, 0, 0, 0}, 0xFFFFFF);
    GXCopyDisp(av_system_display->frameBuffers[0], 1);
    GXCopyDisp(av_system_display->frameBuffers[1], 0);
    GXCopyDisp(av_system_display->frameBuffers[0], 0);
    GXSetDispCopyGamma(0);
    VIConfigure(av_system_render_mode_ptr);
    VISetNextFrameBuffer(front_buffer);
    VIFlush();
    VIWaitForRetrace();
    if ((av_system_render_mode_ptr->viTVmode & 0x1) != 0) {
        VIWaitForRetrace();
    }
}

void av_system_init_math_constants(void) {
    av_system_mathutil_data->const_zero = 0.0f;
    av_system_mathutil_data->const_one = 1.0f;
    av_system_mathutil_data->const_half = 0.5f;
    av_system_mathutil_data->const_three_halves = 1.5f;
    av_system_mathutil_data->unread_word = -1;
    av_system_mathutil_data->pair_zero_one_x = 0;
    av_system_mathutil_data->pair_zero_one_y = 1;
    av_system_mathutil_data->pair_one_zero_x = 1;
    av_system_mathutil_data->pair_one_zero_y = 0;
}

/* the body of av_system_alloc_lc_blocks (same TU), which retail inlines here with the block count computed from a byte size */
static inline uintptr_t alloc_blocks(u32 size) {
    u32 count;
    s32 i;
    u32 n;
    uintptr_t result;
    s32 j;

    result = 0;
    for (i = 0; i < 16; i++) {
        if (av_system_lc_block_table[i] == 0) {
            count = (size + 0x3FF) >> 10;
            n = count - 1;
            j = i + 1;
            while (n != 0 && j < 16) {
                if (av_system_lc_block_table[j] != 0) {
                    break;
                }
                n--;
                j++;
            }
            if (n == 0) {
                result = av_system_lc_base + (i << 10);
                for (j = 0; j < count; j++) {
                    av_system_lc_block_table[i + j] = count - j;
                }
                break;
            }
        }
    }
    if (result == 0) {
        OSPanic("avsystem.c", 158, "\n\n... Not enough Locked Cache.\n");
    }
    return result;
}

void av_system_init_mtx_stack(u32 count, s32 locked) {
    if (count == 0) {
#ifdef VERSION_GFZP01
        OSPanic("avsystem.c", 520, "Matrix Stack is 0.\nnot support system.\n");
#else
        OSPanic("avsystem.c", 514, "Matrix Stack is 0.\nnot support system.\n");
#endif
    }
    mathutil_mtxA_from_identity();
    mathutil_mtxA_to_mtxB();
    if (locked != 0 && !(av_system_flags & 2)) {
        locked = 0;
    }
    if (locked != 0) {
        av_system_mathutil_data->mtx_stack_base = alloc_blocks(count * 0x30);
    } else {
        av_system_mathutil_data->mtx_stack_base = (uintptr_t)av_system_alloc_from_arena(count * 0x30);
    }
    av_system_mathutil_data->mtx_stack_ptr = av_system_mathutil_data->mtx_stack_base + count * 0x30;
}

void *av_system_alloc_from_arena(u32 size) {
    u8 *memory;

    size = (size + 31) & ~31u;
    if (av_system_alloc_from_top != 0) {
        memory = OSGetArenaHi();
        memory -= size;
        OSSetArenaHi(memory);
    } else {
        memory = OSGetArenaLo();
        OSSetArenaLo(memory + size);
    }
    return memory;
}
