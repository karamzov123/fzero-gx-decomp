/* Game entry: boot, module loading and the variables every module shares. */
#include "dolphin/gx/GXStruct.h"
#include "dol/avfile.h"
#include "game/game_main.h"
#include "types.h"
#include "dolphin/gx/GXFunc.h"
#include "dolphin/vi.h"
#include "dolphin/os/OSArena.h"
#include "dol/gxutil.h"
#include "dol/gx_tables.h"
#include "dolphin/os/OSTime.h"
#include "msl/string.h"
#include "dolphin/os/OSError.h"
#include "version.h"
#include "ppc_intrinsics.h"
#if VERSION == VERSION_PAL
#include "dol/av_display.h"
#endif
#include "game/scene_work.h"

typedef struct Module {
    u8 pad[0x34];
    void *(*entry)(void);
} Module;


#if VERSION == VERSION_JPN
extern u16 OSGetFontEncode(void);
#endif
extern u32 OSGetResetCode(void);
extern void DVDInit();
extern u32 OSGetProgressiveMode(void);
extern void OSInit(void);
extern void VIInit(void);
extern void mathutil_init(void);
extern void disc_error_init(void);
extern void mmu_init(void);
extern void screen_2d_init(void);
extern f32 screen_2d_set_height(f32);
extern void av_system_init_lc(s32 useLC);
extern void av_system_init_arena(void);
extern void av_system_set_render_mode(s32 progressive);
extern void av_system_init_gx(u32 use_second_fifo, u32 fifo_size, u32 use_dst_alpha);
extern void av_system_init_mtx_stack(u32 count, s32 locked);
extern s32 disc_read_sync(DVDFileInfo *, void *, s32, s32);
extern void av_frame_init(void);
extern void av_frame_set_buffer_hold(s32);
extern void av_system_set_single_frame_buffer(u32);
extern void gxutil_set_perspective(f32, f32, f32, f32);
extern void gx_cache_set_z_comp_loc(u8 beforeTexture);
extern void GXSetAlphaCompare(u32 comp0, u8 ref0, u32 op, u32 comp1, u8 ref1);
extern void GXSetDstAlpha(u8 enable, u8 alpha);
extern void render_clear_screen_black(void);
extern void screen_fade_set_color(GXColor);
extern void screen_fade_set_alpha(f32);
extern u8 *av_system_alloc_lc_blocks(u32 block_count);
extern void av_copy_init(void);
extern void OSGetSavedRegion(void *, void *);
extern s32 DVDOpen(char *, DVDFileInfo *);
extern void *OSAllocFromArenaHi(u32, u32);
extern void OSSetStringTable(const void *table);
extern s32 DVDClose(DVDFileInfo *);
extern u32 PADInit(void);
extern void PADSetAnalogMode(u32 mode);
extern void LGInit(void);
extern BOOL OSLink(void *newModule, void *bss);
extern s32 OSUnlink(void *);
extern void *av_copy_memset_lc(void *, u32, u32);
s32 boot_picture_busy_wait(void);

void game_main_init(void);
void game_main_init_render_state(void);
void game_main_init_scene_work(void);
void game_main_restore_saved_region(void);
void game_main_load_string_table(void);
u8 game_main_init_pad(void);
void game_main_run_sample_rel(void);
void boot_picture_show(void);

#if VERSION == VERSION_PAL

extern u32 OSGetEuRgb60Mode(void);
extern void OSSetEuRgb60Mode(u32);
extern u32 GXSetDispCopyYScale(f32);
extern void GXCopyDisp(void* dest, u8 clear);
extern void gx_cache_set_disp_copy_src(u32, u32, u32, u32);
extern void gx_cache_set_disp_copy_dst(s32, u32);

void game_main_init_render_mode(void);
void game_main_adjust_for_60hz(void);
void game_main_adjust_for_50hz(void);
#endif

u32 game_rand_seed = 1;

SceneWork *game_scene_work;
u32 game_total_frame_count;
u32 game_main_cleared_u32;
u32 game_mode_frame_count;
u32 game_language_to_apply;
u8 game_skip_draw;
u8 game_first_boot;
u8 game_data_initialized;
u8 game_prog_question_started;
s32 main_language;
#if VERSION == VERSION_PAL
u32 savedEuRgb60Mode; /* the console's setting, read before the game turns it off */
#endif
u8 game_reset_saved_data[4];
u8 game_pad_init_count;
u32 game_menu_frame_count;
u32 game_anim_frame_count;
u32 game_frame_count;

void main(int argc, char **argv) {
    u32 reset_code;
    u32 reset_match;
    u32 *base;
    u32 value;

    reset_code = OSGetResetCode();
    reset_match = (u32)PPC_CNTLZW(((u32)1 << 31) - reset_code) >> 5;
    if (reset_match) {
        game_main_restore_saved_region();
    }

    value = 0x4C000064;
    base = (u32 *)((u32)0x40000000 << 1);
    base[0x200 / 4] = value;
    base[0x300 / 4] = value;
    base[0x400 / 4] = value;
    base[0x600 / 4] = value;
    base[0x700 / 4] = value;
    base[0xC00 / 4] = value;
    base[0xD00 / 4] = value;
    base[0x1000 / 4] = value;
    base[0x1100 / 4] = value;
    base[0x1200 / 4] = value;
    base[0x1300 / 4] = value;
#if VERSION == VERSION_JPN
    main_language = OSGetFontEncode() == 0 ? 0 : 5;
#else
    main_language = 0;
#endif
    game_main_init();
    game_main_run_sample_rel();
}

void game_main_init(void) {
    u32 reset_code;
    u32 reset_match;
    u32 progressive;
    u32 unset_progressive_on, unset_progressive_off;

    OSInit();
    DVDInit();
    av_file_init();
    av_file_set_read_func(disc_read_sync);
    VIInit();
    mathutil_init();
    av_system_init_lc(1);
    av_system_set_single_frame_buffer(1);
    av_frame_set_buffer_hold(1);
    av_system_init_arena();
    mmu_init();
    reset_code = OSGetResetCode();
    reset_match = (u32)PPC_CNTLZW(((u32)1 << 31) - reset_code) >> 5;
    if (reset_match && OSGetProgressiveMode() != 0) {
        progressive = 1;
        av_system_set_render_mode(progressive);
        progressive = unset_progressive_on;
    } else {
        progressive = 0;
        av_system_set_render_mode(progressive);
        progressive = unset_progressive_off;
    }
    av_system_init_gx(1, 0xC0000, 1);
    av_frame_init();
    screen_2d_init();
    screen_2d_set_height(480.0f);
    av_system_init_mtx_stack(32, 1);
    game_main_init_render_state();
    game_main_init_scene_work();
    game_main_init_pad();
    disc_error_init();
    boot_picture_show();
    game_main_load_string_table();
}

void game_main_init_render_state(void) {
    GXColor color = {0, 0, 0, 0};

    gxutil_set_perspective(55.0f, (4.0f / 3.0f), 0.1f, 90000.0f);
    gx_cache_set_z_comp_loc(1);
    gx_cache_set_blend_mode(1, 4, 5, 0);
    GXSetAlphaCompare(4, 0, 0, 4, 0);
    GXSetDstAlpha(0, 0);
    render_clear_screen_black();
    screen_fade_set_color(color);
    screen_fade_set_alpha(0.0f);
#if VERSION == VERSION_PAL
    savedEuRgb60Mode = OSGetEuRgb60Mode();
    OSSetEuRgb60Mode(0);
    game_main_init_render_mode();
#endif
}

void game_main_init_scene_work(void) {
    game_scene_work = (SceneWork *)av_system_alloc_lc_blocks(3);
    av_copy_init();
}

void game_main_restore_saved_region(void) {
    void *start;
    void *end;

    OSGetSavedRegion(&start, &end);
    if (start == 0 || end == 0) {
        memset(game_reset_saved_data, 0, 4);
    } else {
        memcpy(game_reset_saved_data, start, 4);
    }
}

void game_main_load_string_table(void) {
    DVDFileInfo info;
    void *buffer;
    u32 size;

    if (DVDOpen(VERSION_SELECT("fze.str", "fzp.str", "fz.str"), &info)) {
        size = (info.length + 0x1f) & ~0x1f;
        buffer = OSAllocFromArenaHi(size, 0x20);
        if (disc_read_sync(&info, buffer, size, 0)) {
            OSSetStringTable(buffer);
        }
        DVDClose(&info);
    }
}

u8 game_main_init_pad(void) {
    u32 scratch_word;
    u32 pad_init_result, unset_word_a, unset_word_b;
    if (game_pad_init_count == 0) {
        pad_init_result = PADInit();
        scratch_word = pad_init_result;
        scratch_word = 3;
        PADSetAnalogMode(scratch_word);
        scratch_word = unset_word_a;
        LGInit();
        scratch_word = unset_word_b;
        scratch_word = game_pad_init_count;
        game_pad_init_count = (scratch_word + 1);
    }
    return scratch_word;
}

void game_main_run_sample_rel(void) {
    u32 total;
    DVDFileInfo file_info;
    void *module;
    u32 padding;
    void *arena_hi;
    u32 size;
    void *(*entry)(void);

    arena_hi = OSGetArenaHi();
    padding = ((OSGetTick() & 0x1Fu) + 1) << 5;
    DVDOpen(VERSION_SELECT("fze.sample.rel", "fzp.sample.rel", "fz.sample.rel"), &file_info);
    size = (file_info.length + 0x1F) & ~0x1Fu;
    total = size + padding;
    module = OSAllocFromArenaHi(total, 0x20);
    disc_read_sync(&file_info, module, size, 0);
    DVDClose(&file_info);
    OSLink(module, 0);
    entry = ((Module *)module)->entry();
    OSUnlink(module);
    av_copy_memset_lc(module, total & 0xFF, 0);
    OSSetArenaHi(arena_hi);
    entry();
}

#if VERSION == VERSION_PAL
void game_main_init_render_mode(void) {
    switch (VIGetTvFormat()) {
    case 0:
        av_system_render_mode_ptr = OSGetProgressiveMode() ? &GXNtsc480Prog : &GXNtsc480IntDf;
        game_main_adjust_for_60hz();
        break;
    case 2:
        av_system_render_mode_ptr = &GXMpal480IntDf;
        game_main_adjust_for_60hz();
        break;
    case 1:
    case 5:
        if (OSGetEuRgb60Mode() == 1) {
            av_system_render_mode_ptr = &GXEurgb60Hz480IntDf;
            game_main_adjust_for_60hz();
        } else {
            av_system_render_mode_ptr = &GXPal528IntDf;
            game_main_adjust_for_50hz();
        }
        break;
    default:
        OSPanic("mainmain.c", 414, "init_system: invalid TV format\n");
        break;
    }

    av_system_render_mode_ptr = &av_system_render_mode;
    gx_cache_set_disp_copy_src(0, 0, av_system_render_mode_ptr->fbWidth, av_system_render_mode_ptr->efbHeight);
    gx_cache_set_disp_copy_dst(av_system_render_mode_ptr->fbWidth, av_system_render_mode_ptr->xfbHeight);
    GXSetDispCopyYScale(GXGetYScaleFactor(av_system_render_mode_ptr->efbHeight, av_system_render_mode_ptr->xfbHeight));
    GXCopyDisp(av_system_display->frameBuffers[0], 1);
    GXCopyDisp(av_system_display->frameBuffers[1], 0);
    GXCopyDisp(av_system_display->frameBuffers[0], 0);
    VIConfigure(av_system_render_mode_ptr);
    VIWaitForRetrace();
    VIWaitForRetrace();
    VIFlush();
    GXSetViewport(0.0f, 0.0f, av_system_render_mode_ptr->fbWidth, av_system_render_mode_ptr->efbHeight, 0.0f, 1.0f);
    gx_cache_set_scissor(0, 0, av_system_render_mode_ptr->fbWidth, av_system_render_mode_ptr->efbHeight);
    GXSetCopyFilter(av_system_render_mode_ptr->aa, av_system_render_mode_ptr->sample_pattern, 1, av_system_render_mode_ptr->vfilter);
}

void game_main_adjust_for_60hz(void) {
    GXAdjustForOverscan(av_system_render_mode_ptr, &av_system_render_mode, 0, 16);
}

void game_main_adjust_for_50hz(void) {
    GXAdjustForOverscan(av_system_render_mode_ptr, &av_system_render_mode, 0, 0);
    av_system_render_mode.efbHeight = 448;
}
#endif
