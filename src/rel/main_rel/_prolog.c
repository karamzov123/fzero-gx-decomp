#include "types.h"
#include "game/accessory.h"
#include "game/hud_source.h"
#include "game/movie_display.h"
#include "game/movie_player_table.h"
#include "game/race_select.h"
#include "rel/main_rel/load_api.h"
#include "rel/main_rel/som_api.h"
#include "dolphin/os/OSArena.h"
#include "dolphin/os/OSTime.h"
#include "dolphin/os/OSCache.h"
#include "dol/mem_util.h"
#include "msl/string.h"
#include "dolphin/os/OSError.h"
#include "version.h"
#if VERSION == VERSION_PAL
#include "game/tv_mode.h"
#endif
#include "ppc_intrinsics.h"
#include "dolphin/hw_regs.h"
#include "game/story_progress.h"
typedef struct CardSlot {
    u8 gameName[4];
    u8 company0;
    u8 company1;
    u8 pad_6[0x1A];
} CardSlot;

struct ArenaData {
    uintptr_t *stream_buffer;
    u32 stream_buffer_size;
    uintptr_t *ord_tbl_buffer;
    u32 ord_tbl_buffer_size;
};




extern u8 ord_tbl_nodes[];
extern s32 memcard_enabled;
extern s32 screen_show_border_lines;
#include "game/mode.h"

extern u8 parts_name_codes[308];
extern u8 parts_name_cache[];
extern u32 game_rand_seed;
#include "game/game_main.h"











extern void CARDInit(void);
extern void GXClearGPMetric(void);
extern f32 get_aspect_ratio(void);
extern void set_perspective(f32, f32, f32, f32);
extern void mathutil_set_screen_size(f32, f32);
extern void retrace_init(void);
extern void disc_error_set_poll_callback(void (*)(void));
extern void disc_error_set_skip_callback(void (*)(void));
extern void (*disc_error_set_begin_callback(void (*callback)(void)))(void);
extern void (*disc_error_set_end_callback(void (*callback)(void)))(void);
extern void reset_exec(void);
extern void memcard_is_writing(void);
extern void memcard_init(void);
extern void sound_aram_init(void);
extern void pad_init(void);
extern void font_load_file_to_aram(void);
extern void font_init(void);
extern void load_init_bitmaps(void);
extern void sprite_init_objects(void);
extern void screen_effect_init(void);
extern void window_load(void);
extern void debug_text_set_color(u8);
extern void prog_init_question(void);
extern void mode_init(void);
extern void ord_tbl_init_buffer(void *, u32);
extern void ord_tbl_init(void *, u32, f32, f32, f32);
extern void objput_init(void);
extern void av_material_set_ambient_color(f32, f32, f32);
extern void load_init(void);
extern void peek_z_init(void);
extern void scene_models_load_common(void);
extern void *CARDGetDiskID(s32);
#ifdef __MWERKS__
extern s32 CARDSetDiskID(s32, CardSlot);
#else
extern s32 CARDSetDiskID(s32, const void *);
#define CARDSetDiskID(chan, slot) (CARDSetDiskID)((chan), &(slot))
#endif
extern void av_frame_show_buffer(void);
extern u32 retrace_get_count(void);
extern void av_frame_set_retrace_interval(s32);
extern void alloc_init(void);
extern void sound_system_init(void);
extern void game_reset_standings(void);
extern void ghost_init(void);
extern void av_frame_begin(void);
extern void window_call_hook_2(void);
extern void debug_print_flush_buffer(void);
extern void sprite_clear_buffer(void);
extern void ord_tbl_reset(void);
extern void disc_error_check(void);
extern void pad_update(void);
extern void memcard_update(void);
extern void pause_update_flags(void);
extern void load_update(void);
extern void mode_update(void);
extern void DrawOrdSys(void);
#ifdef __MWERKS__
extern u32 av_frame_set_draw_sync(void);
#else
extern u16 av_frame_set_draw_sync(void);
#endif
extern void sound_system_update(void);
extern void screen_effect_capture(s32);
extern void screen_effect_draw_all(void);
extern void memcard_draw(void);
extern s32 *bg_big_get_noops_enabled_ptr(void);
extern void bg_big_first_gated_noop(void);
extern void bg_big_second_gated_noop(void);
extern void stage_draw_course_map(void);
extern void sprite_update_objects(void);
extern void sprite_draw_objects(void);
extern void sprite_draw_buffer(void);
extern void screen_2d_setup_projection(void);
extern void screen_2d_draw(void);
extern void debug_print_draw_kind(s32);
extern void window_call_hook_0(void);
extern void window_call_hook_1(void);
extern void screen_draw_border_lines(void);
extern s32 efb_peek_is_enabled(void);
extern s32 av_frame_wait_draw_done(void);
extern void efb_peek_read(void);
extern void efb_peek_draw(void);
extern void render_reset_clear_color(s32);
extern void reset_force(void);
extern void alloc_update_delayed_frees(void);
extern void peek_z_exec(void);
extern void GXReadGPMetric(u32 *, u32 *);
extern u32 av_frame_get_fifo_used(void);
extern s32 game_is_paused2(void);
extern void parts_init_name_codes(void *data, s16 value);
extern void bg_win_set_string_table(void *obj);
extern void av_file_change_dir(void *);
extern void bitmap_reload_all(void);
extern void game_exit(void);
extern void mmu_map_range(u32 ea, uintptr_t pa, u32 size, u32 write_through, u32 cache_inhibit, u32 pp);
extern void mmu_set_write_protect(uintptr_t start_ea, u32 size, u32 protect);
extern s32 calc_mul_sub_add(s32 a, s32 b, s32 c, s32 d);
extern void sound_streams_pause(void);
extern void RumbleStopAll(void);
extern void force_effect_reset(s32 index);

void main_reserve_arena_buffers(void);
void main_init_race_select(void *data);
void main_init_car_names(void);
void main_load_string_table(void *raw_arg0);
#if VERSION == VERSION_PAL
extern u32 OSGetEuRgb60Mode(void);
extern u8 OSGetLanguage(void);
void main_load_language_string_table(void);
#endif
void main_load_car_data(void);
void main_pause_for_disc_error(void);
void main_resume_after_disc_error(void);

const u32 game_chapter_first_sub_heap_extra[10] = {
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0xFFF80000U, 0x00000000U, 0x00000000U,
};

const u32 game_chapter_race_heap_extra[10] = {
    0x00000000U, 0xFFF00000U, 0xFFF00000U, 0xFFF00000U, 0xFFF00000U,
    0xFFF00000U, 0xFFF00000U, 0xFFFC0000U, 0xFFF00000U, 0xFFF00000U,
};

u32 main_frame_retrace_count = 0;
u32 main_frame_wait_usec = 0;
static u32 s_bss_8 = 0;
#if VERSION == VERSION_PAL
static uintptr_t s_gmo_buffer = 0; /* the language's .gmo file: kept, because the language can change */
#endif
uintptr_t main_ord_tbl_buffer;
static CardSlot s_card_slot0;
static CardSlot s_card_slot1;
static u32 s_prev_tick;
u32 main_retrace_interval;
MovieDisplay movie_display;
/* These objects take reverse definition order. 0xA8..0x198 is the movie function table that
   movie_module's prolog fills. */
uintptr_t main_load_stream_buffer[2];
char movie_script_commands[31][64];
void (*movie_mwPlyInitSfdFx_func)(void *parameter);
void (*movie_mwPlyFinishSfdFx_func)(void);
int (*movie_mwPlyCalcWorkCprmSfd_func)(void *params);
void *(*movie_mwPlyCreateSofdec_func)(void *params);
void (*movie_mwPlyGetCurFrm_func)(void *object, void *frame_output);
void (*movie_mwPlyRelCurFrm_func)(void *player);
void (*movie_MWSFD_WaitVsync_func)(void);
void (*movie_mwPlySetAudioCh_func)(void *player, int channel);
void (*movie_mwPlySetAudioSw_func)(void *player, int enabled);
int (*movie_mwPlyGetMaxFrameCount_func)(void *player);
int (*movie_mwPlyIsNextFrmReady_func)(void *player);
int (*movie_mwPlyGetSyncMode_func)(void *player);
int (*movie_mwPlyGetFrmSync_func)(void *player);
int (*movie_mwPlyIsPaused_func)(void *player);
void (*movie_mwPlyGetPlyInf_func)(void *player, void *inf);
int (*movie_mwPlyGetNumDropFrm_func)(void *player);
int (*movie_mwPlyGetNumSkipDec_func)(void *player);
int (*movie_mwPlyGetNumSkipDisp_func)(void *player);
int (*movie_mwPlyGetNumSkipEmptyB_func)(void *player);
int (*movie_mwPlyGetNumTotalDec_func)(void *player);
int (*movie_mwPlyGetNumDecPool_func)(void *player);
int (*movie_MWSFSVR_IsMwsfdSvrIdle_func)(void);
void (*movie_mwPlyGetHdrInf_func)(const void *data, int size, void *output);
int (*movie_mwPlyGetNumAudioCh_func)(void *player);
int (*movie_mwPlyGetNumVideoCh_func)(void *player);
void (*movie_mwPlySetSyncMode_func)(void *player, int mode);
void (*movie_mwPlySetFrmSync_func)(void *player, int sync);
void (*movie_mwPlySetBpicSkip_func)(void *player, int enabled);
void (*movie_mwPlySetEmptyBpicSkip_func)(void *player, int enabled);
void (*movie_mwPlySetLimitTime_func)(void *player, int seconds);
void (*movie_mwPlySetVideoCh_func)(void *player, int channel);
void (*movie_mwPlyStartFnameLp_func)(void *player, const char *filename);
void (*movie_mwPlyReleaseLp_func)(void *player);
void (*movie_mwPlyStartAfsLp_func)(void *player, int partition, int file);
void (*movie_mwPlyEntryFname_func)(void *player, const char *filename);
void (*movie_mwPlyStartSeamless_func)(void *player);
void (*movie_mwPlyReleaseSeamless_func)(void *player);
void (*movie_mwPlySetLpFlg_func)(void *player, int loop);
void (*movie_mwPlyEntryAfs_func)(void *player, int partition, int file);
int (*movie_mwPlyGetNumSlFiles_func)(void *player);
const char *(*movie_mwPlyGetSlFname_func)(void *player, int index);
void (*movie_mwPlyStartAfs_func)(void *player, int partition, int file);
void (*movie_mwPlyFxCnvFrmARGB8888_func)(void *player, void *frame, void *output);
void (*movie_mwPlyFxCnvFrmYUV422_func)(void *player, void *frame, void *output);
void (*movie_mwPlyFxCnvFrmY84C44_func)(void *player, void *frame, void *luma, void *chroma);
void (*movie_mwPlyFxSetOutBufSize_func)(void *player, int width, int height);
void (*movie_mwPlyFxGetOutBufSize_func)(void *player, s32 *width, s32 *height);
void (*movie_mwPlyFxSetCompoMode_func)(void *player, int mode);
int (*movie_mwPlyFxGetCompoMode_func)(void *player);
void (*movie_MWSFSFX_SetLuminance_func)(void *player, int value_a, int value_b, int flag);
void (*movie_MWSFSFX_GetLuminance_func)(void *player, int *value_a, int *value_b, int *flag);
void (*movie_mwPlyFxCnvFrmZ16_func)(void *player, void *frame, void *output);
void (*movie_mwPlyFxCnvFrmZ32_func)(void *player, void *frame, void *output);
void (*movie_MWSFSFX_SetZclip_func)(void *player, f32 near_clip, f32 far_clip);
void (*movie_MWSFSFX_GetZclip_func)(void *player, f32 *near_clip, f32 *far_clip);
void (*movie_mwPlyCalcYccPlaneFromBuf_func)(void *buffer, int width, int height, void *output);
void *(*movie_mwPlyGetAdxtHn_func)(void *player);
void *(*movie_mwPlyGetInputSj_func)(void *player);
void *(*movie_mwPlyGetSfdHn_func)(void *player);
void (*movie_mwPlySetMallocFn_func)(void *(*malloc_fn)(void *, int), void (*free_fn)(void *, void *), void *object);
static u32 s_bss_78;
static u32 s_bss_7C;
StoryProgress story_progress;
HudSource hud_story_source;
#if VERSION == VERSION_PAL
static u32 s_pal_bss_88; /* Unknown retail object: only PAL has it and nothing reads it */
#endif
static u32 s_bss_80;

f32 main_float_min = 1.17549435e-38f;
f32 main_float_max = 3.40282347e+38f;

struct ArenaData main_reserved_arena_buffers = {
    main_load_stream_buffer,
    0x0001E000U,
    &main_ord_tbl_buffer,
    0x00018000U,
};

const char *main_link_state_names[45] = {
    "NON",
    "MASTER RECV",
    "MASTER SEND",
    "SLAVE SEND",
    "SLAVE RECV",
    "INIT",
    "TEST",
    "TESTEND",
    "SETUP",
    "SETUP_DONE",
    "SETUP_COUNTER",
    "SETUP_CNT_DONE",
    "UNLINK",
    "COIN",
    "ENTRY_WAIT",
    "CHALLENGER",
    "CHALLENGER_OK",
    "ENTRY",
    "ENTRY_OK",
    "SINGLECHECK",
    "SINGLECHECK_OK",
    "COURSE",
    "COURSE_OK",
    "COURSE_DATA",
    "COURSE_DATA_OK",
    "MACHINE",
    "MACHINE_OK",
    "CONFIG",
    "CONFIG_OK",
    "COUNTERADJUST",
    "LINKWAIT",
    "LINKWAITOK",
    "LINKSEL",
    "LINKDELIVERYSTART",
    "LINKDELIVERY",
    "LINKDELIVERYOK",
    "LINKSELOK",
    "COURSEVIEW",
    "COURSEVIEW_OK",
    "LINKREQ",
    "LINKSTANDBY",
    "LINKOK",
    "LINK",
    "PAUSE",
    "ERROR"
};

const char *movie_ending_codes[41] = {
    "DBN",
    "MTG",
    "JSM",
    "DSW",
    "BAB",
    "SGR",
    "PCO",
    "CFL",
    "OCT",
    "EAD",
    "JMC",
    "BLY",
    "KAL",
    "ZDA",
    "JLV",
    "BRX",
    "SKL",
    "AGS",
    "BST",
    "LEO",
    "SAR",
    "MAR",
    "GaS",
    "SNE",
    "MCH",
    "BFL",
    "JTK",
    "DRQ",
    "RBS",
    "DCL",
    "BSD",
    "DGE",
    "DBY",
    "DSG",
    "SPD",
    "DGR",
    "PRI",
    "LIL",
    "PJ",
    "QQQ",
    "PEX"
};

u16 story_seen_chapters = 0xFFFFU;
/* LOST CODE (docs/LOST_CODE.md): the code that used the string "main.c" is gone, perhaps a debug print. Retail keeps
 * only the string.
 * STRIPPED-FUNCTION STAND-IN, not original code */
static void prolog_stripped_file_name(void) {
    OSReport("main.c");
}

void _prolog(void) {
    u16 ord_sync_id;
    u16 sync_2d_id;
    u16 last_sync_id;
    u32 start;
    u32 now;

    set_perspective(55.0f, get_aspect_ratio(), 0.1f, 90000.0f);
    mathutil_set_screen_size(640.0f, 480.0f);
#if VERSION == VERSION_PAL
    tv_mode_question.euRgb60 = OSGetEuRgb60Mode();
    switch (OSGetLanguage()) {
    case 0:
        main_language = 0;
        break;
    case 1:
        main_language = 1;
        break;
    case 2:
        main_language = 2;
        break;
    case 3:
        main_language = 3;
        break;
    case 4:
        main_language = 4;
        break;
    case 5:
    default:
        main_language = 0;
        break;
    }
#endif
    main_reserve_arena_buffers();
    retrace_init();
    disc_error_set_poll_callback(reset_exec);
    disc_error_set_skip_callback(memcard_is_writing);
    disc_error_set_begin_callback(main_pause_for_disc_error);
    disc_error_set_end_callback(main_resume_after_disc_error);
    memcard_init();
    game_rand_seed = 1;
    game_frame_count = 0;
    game_anim_frame_count = 0;
    game_rand_seed = OSGetTick() ^ 0xCAE87FB5;
    sound_aram_init();
    pad_init();
    font_load_file_to_aram();
    font_init();
    load_init_bitmaps();
    sprite_init_objects();
    screen_effect_init();
    window_load();
    debug_text_set_color(0xFF);
    prog_init_question();
    game_mode_frame_count = 0;
    game_main_cleared_u32 = 0;
    game_menu_frame_count = 0;
    game_anim_frame_count = 0;
    game_frame_count = 0;
    game_total_frame_count = 0;
    mode_init();
    mode_next = 10;
    main_init_race_select(&race_select);
    main_init_car_names();
    ord_tbl_init_buffer((void *)main_ord_tbl_buffer, 0x18000);
    ord_tbl_init(ord_tbl_nodes, 0x1000, 0.0f, 0.0f, 400.0f);
    objput_init();
    av_material_set_ambient_color(0.4f, 0.4f, 0.4f);
    load_init();
    peek_z_init();
    scene_models_load_common();
    game_total_frame_count++;
    game_frame_count++;
    game_anim_frame_count++;
    game_menu_frame_count++;
    game_mode_frame_count++;
    main_load_car_data();
    if (memcard_enabled != 0) {
        CARDInit();
    }
    if (memcard_enabled != 0) {
        mem_util_copy(&s_card_slot0, CARDGetDiskID(0), 0x20);
        s_card_slot0.company0 = 0x38;
        s_card_slot0.company1 = 0x50;
        CARDSetDiskID(0, s_card_slot0);
        mem_util_copy(&s_card_slot1, CARDGetDiskID(1), 0x20);
        s_card_slot1.company0 = 0x38;
        s_card_slot1.company1 = 0x50;
        CARDSetDiskID(1, s_card_slot1);
    }
    av_frame_show_buffer();
    s_prev_tick = retrace_get_count();
    game_skip_draw = 0;
    game_first_boot = 1;
    game_data_initialized = 0;
    game_prog_question_started = 0;
    main_retrace_interval = 1;
    av_frame_set_retrace_interval(1);
#if VERSION == VERSION_PAL
    main_load_language_string_table();
#else
    switch (main_language) {
    case 0:
        main_load_string_table("en");
        break;
    case 5:
    default:
        main_load_string_table("ja");
        break;
    }
#endif
    mem_util_set(&movie_display, 0, sizeof(movie_display));
    alloc_init();
    sound_system_init();
    game_reset_standings();
    ghost_init();
    accessory_init();
    for (;;) {
        GXClearGPMetric();
        av_frame_begin();
        window_call_hook_2();
        debug_print_flush_buffer();
        sprite_clear_buffer();
        ord_tbl_reset();
        disc_error_check();
        pad_update();
        if (memcard_enabled != 0) {
            memcard_update();
        }
        reset_exec();
        pause_update_flags();
        load_update();
        game_skip_draw = 0;
        mode_update();
        DrawOrdSys();
        ord_sync_id = av_frame_set_draw_sync();
        sound_system_update();
        if (game_skip_draw == 0) {
            screen_effect_capture(0);
            screen_effect_draw_all();
            screen_effect_capture(1);
        }
        if (game_skip_draw == 0 && memcard_enabled != 0) {
            memcard_draw();
        }
        if (*bg_big_get_noops_enabled_ptr() != 0) {
            bg_big_first_gated_noop();
            bg_big_second_gated_noop();
        }
        if (game_skip_draw == 0) {
            stage_draw_course_map();
        }
        sprite_update_objects();
        if (game_skip_draw == 0) {
            sprite_draw_objects();
        }
        sprite_draw_buffer();
        screen_2d_setup_projection();
        screen_2d_draw();
        sync_2d_id = av_frame_set_draw_sync();
        debug_print_draw_kind(0);
        sprite_draw_buffer();
        window_call_hook_0();
        window_call_hook_1();
        if (screen_show_border_lines != 0) {
            screen_draw_border_lines();
        }
        if (efb_peek_is_enabled() != 0) {
            av_frame_wait_draw_done();
            efb_peek_read();
            efb_peek_draw();
        }
        render_reset_clear_color(mode_next != -1 || mode_next_submode != -1);
        last_sync_id = av_frame_set_draw_sync();
        if (av_frame_wait_draw_done() != 0) {
            OSReport("Ord ID: %d\n2D ID: %d\nLast ID: %d\n", ord_sync_id, sync_2d_id, last_sync_id);
            reset_force();
        }
        alloc_update_delayed_frees();
        peek_z_exec();
        start = OSGetTick();
        av_frame_show_buffer();
        GXReadGPMetric(&s_bss_78, &s_bss_7C);
        main_frame_wait_usec = ((OSGetTick() - start) * 8) / (OS_TIMER_CLOCK / 125000);
        s_bss_8 = 0xC0000 - av_frame_get_fifo_used();
        now = retrace_get_count();
        main_frame_retrace_count = now - s_prev_tick;
        s_prev_tick = now;
        if (game_skip_draw == 0) {
            game_total_frame_count++;
            if (game_is_paused2() == 0) {
                game_frame_count++;
                game_anim_frame_count++;
                game_menu_frame_count++;
            }
            game_mode_frame_count++;
        }
    }
}

void *main_apply_retrace_interval(void) {
    av_frame_set_retrace_interval(main_retrace_interval);
    return &main_retrace_interval;
}

void main_reserve_arena_buffers(void) {
    uintptr_t arena_lo;
    uintptr_t aligned_lo;

    arena_lo = (uintptr_t)OSGetArenaLo();
    OSGetArenaHi();
    *main_reserved_arena_buffers.stream_buffer = arena_lo;
    aligned_lo = (arena_lo + main_reserved_arena_buffers.stream_buffer_size + 0x1f) & ~0x1f;
    *main_reserved_arena_buffers.ord_tbl_buffer = aligned_lo;
    aligned_lo = (aligned_lo + main_reserved_arena_buffers.ord_tbl_buffer_size + 0x1f) & ~0x1f;
    OSSetArenaLo((void *)aligned_lo);
}

struct RaceSelectInitView {
    s16 mode;
    s16 prev_mode;
    u16 player_num;
    u16 car_num;
    u16 class_id;
    s16 chosen_class_id;
    u8 players[2];
    s16 player0_car;
    u8 pad_10[0x1e];
    s16 player1_car;
    u8 pad_30[0x1e];
    s16 player2_car;
    u8 pad_50[0x1e];
    s16 player3_car;
    u8 pad_70[0x22];
    u16 setting_cursor;
    u8 pad_94[0xb];
    u8 player0_balance;
    u8 player1_balance;
    u8 player2_balance;
    u8 player3_balance;
    u8 pad_A3;
    u32 screen_states;
    u8 pad_A8[0x84];
    u16 cpu_num;
    u16 layout_3p;
    u16 cpu_on;
    u16 handicap_on;
    u16 split_type;
    u16 practice_restore_on;
    u16 vs_restore_on;
    u16 practice_lap_num;
    u16 vs_lap_num;
};

void main_init_race_select(void *race_setup) {
    struct RaceSelectInitView *data = (struct RaceSelectInitView *)race_setup;
    mem_util_set(data, 0, 0x14c);
    data->screen_states = 0;
    mem_util_set(data->players, 0, 0x80);
    data->player0_car = (u16)-1;
    data->player0_balance = 0;
    data->player1_car = (u16)-1;
    data->player1_balance = 0;
    data->player2_car = (u16)-1;
    data->player2_balance = 0;
    data->player3_car = (u16)-1;
    data->player3_balance = 0;
    data->mode = (u16)-1;
    data->prev_mode = (u16)-1;
    data->player_num = 1;
    data->car_num = 0x1e;
    data->class_id = 0;
    data->chosen_class_id = (u16)-1;
    data->setting_cursor = 8;
    data->cpu_num = 0;
    data->layout_3p = 0;
    data->cpu_on = 0;
    data->handicap_on = 1;
    data->split_type = 1;
    data->practice_restore_on = 1;
    data->vs_restore_on = 1;
    data->vs_lap_num = 3;
    data->practice_lap_num = 0;
}


struct NameCacheInitView {
    u8 bytes_before_code[8];
    s32 code;
    u8 name[0x3C];
};


void main_init_car_names(void) {
    s32 value;
    s16 index;

    parts_init_name_codes(parts_name_codes, 0x4d);
    mem_util_set(parts_name_cache, 0, 0x5a4);
    value = -1;
    for (index = 0; index < 0x14; index++) {
        ((struct NameCacheInitView *)&parts_name_cache)[index].code = value;
    }
}


#if VERSION == VERSION_PAL
/* Loads the .gmo file of the selected language. */
void main_load_language_string_table(void) {
    switch (main_language) {
    case 0:
    default:
        main_load_string_table("en");
        break;
    case 5:
        main_load_string_table("ja");
        break;
    case 1:
        main_load_string_table("gr");
        break;
    case 2:
        main_load_string_table("fr");
        break;
    case 3:
        main_load_string_table("sp");
        break;
    case 4:
        main_load_string_table("it");
        break;
    }
}
#endif

struct LanguageCode {
    u8 code0;
    u8 code1;
};

void main_load_string_table(void *raw_arg0) {
    struct LanguageCode *language_code = (struct LanguageCode *)raw_arg0;
    u32 size;
    u32 padded_size;
    uintptr_t buffer;
    struct { u32 a[24]; } file;
    uintptr_t arena_hi;
    struct LanguageCode *path;
    struct LanguageCode *w;

    path = (struct LanguageCode *)("ja.gmo");
    w = path;
    w->code0 = language_code->code0;
    w->code1 = language_code->code1;
    av_file_change_dir(("game"));
    if (!load_open((const char *)path, &file)) {
        buffer = 0;
    } else {
        size = load_get_size(&file);
        padded_size = size + 0x1f;
        size = padded_size & ~0x1F;
#if VERSION == VERSION_PAL
        if (s_gmo_buffer == 0) {
            buffer = (uintptr_t)OSGetArenaHi() - 0x2800;
            OSSetArenaHi((void *)buffer);
            s_gmo_buffer = buffer;
        } else {
            buffer = s_gmo_buffer;
        }
        load_read(&file, (void *)buffer, size, 0);
        load_close(&file);
#else
        arena_hi = (uintptr_t)OSGetArenaHi();
        buffer = arena_hi - size;
        load_read(&file, (void *)buffer, size, 0);
        load_close(&file);
        OSSetArenaHi((void *)buffer);
#endif
    }
    bg_win_set_string_table((void *)buffer);
    av_file_change_dir((".."));
}

#if VERSION == VERSION_PAL
/* Changes the language. */
void main_set_language(s32 language) {
    main_language = language;
    bitmap_reload_all();
    main_load_language_string_table();
}

void main_apply_language(void) {
    main_set_language(game_language_to_apply);
}
#else
void main_apply_language(void) {
    main_language = game_language_to_apply;
    bitmap_reload_all();
}
#endif


u32 main_get_frame_wait_usec(void) {
    return main_frame_wait_usec;
}

u32 main_get_frame_retrace_count(void) {
    return main_frame_retrace_count;
}

void error_disp_init(void) {
    mode_next_submode = 36;
    game_exit();
}


// error_disp_main: empty in retail (single blr).
void error_disp_main(void) {
}


// error_disp_exit: empty in retail (single blr).
void error_disp_exit(void) {
}


// error_disp_draw: empty in retail (single blr).
void error_disp_draw(void) {
}



/*
 * Loads game/cardata.lz once before the first frame into 0x6000 bytes below the arena top, turns every
 * word of each 0xB4-byte block high byte first except the four bytes at 0x48, puts each block's name
 * address in its word 0, and maps the table at 0x23800000. calc_mul_sub_add(a, b, c, d) is a * b - c + d:
 * every constant goes through it.
 */
void main_load_car_data(void) {
    char path[16];
    u32 *part;
    u32 w;
    u32 *dst;
    u8 *data;
    u32 *machine;
    u32 j;
    char *name;
    u32 i;
    uintptr_t size;
    u8 *group;

    /* "game" (the directory), then "cardata.lz" */
    path[0] = 'g';
    mem_util_set(&path[1], 'a', 10);
    path[2] += 12;
    path[4] = 0;
    path[3] += 4;
    av_file_change_dir(path);
    path[0] -= 4;
    path[2] += 5;
    path[3] -= 1;
    path[4] += 'a';
    path[5] += 0x13;
    path[7] -= 0x33;
    path[8] += 0xB;
    path[9] += 0x19;
    path[10] = 0;

    size = calc_mul_sub_add(60, 400, 0, 576); /* 0x6000 */
    data = (u8 *)(((uintptr_t)OSGetArenaHi() - size) & ~(uintptr_t)0xFFF);
    if (som_decode_file_sync(path, data, data - 0x2000) != 0) {
        OSSetArenaHi(data);
        mem_util_set(path, 0, 12);
        /* 0x23800000, 0x6000 */
        mmu_map_range(calc_mul_sub_add(224, 0x280000, 0xFF953892, 0x153892), (uintptr_t)data, calc_mul_sub_add(60, 400, 0, 576), 0, 0, 3);

        /* the 41 machines, last id first, each taking the next name from 0x23801CE0 */
        name = (char *)(calc_mul_sub_add(458, 0x140000, 0x645892, 0x1C5892) + 0x1CE0);
        for (i = 0; i < calc_mul_sub_add(10, 8, 54, 15); i++) {
            machine = (u32 *)(data + calc_mul_sub_add(3, 8, 4, 20) * 0xB4 - i * 0xB4);
            for (w = 0, dst = machine; w < 45; dst++, w++) {
                if (w != 18) {
                    *dst = PPC_LWBRX(machine, w * 4);
                }
            }
            machine[0] = (u32)name;
            name += strlen(name) + 1;
        }

        /* the custom parts from 0x1F04: 25 bodies, 25 cockpits, 25 boosters, all named 0x238053C0 */
        name = (char *)(calc_mul_sub_add(458, 0x140000, 0x645892, 0x1C5892) + 0x53C0);
        size = (uintptr_t)data + 0x1F04; /* size is free again: it holds the parts base (retail register order) */
        for (j = 0; j < 3; j++) {
            group = (u8 *)size + j * calc_mul_sub_add(6, 2, j + 7, j + 20) * 0xB4;
            for (i = 0; i < calc_mul_sub_add(2, 6, 7, 20); i++) {
                part = (u32 *)(group + calc_mul_sub_add(10, 3, 8, 2) * 0xB4 - i * 0xB4);
                for (w = 0, dst = part; w < 45; dst++, w++) {
                    if (w != 18) {
                        *dst = PPC_LWBRX(part, w * 4);
                    }
                }
                part[0] = (u32)name;
            }
        }

        DCFlushRange(data, calc_mul_sub_add(60, 400, 0, 576));
        mmu_set_write_protect((uintptr_t)data, calc_mul_sub_add(60, 400, 0, 576), 1);
    }
    av_file_change_dir("..");
}


void main_pause_for_disc_error(void) {
    s32 i;
    sound_streams_pause();
    RumbleStopAll();
    i = 0;
    do {
    force_effect_reset(i);
    i++;
    } while (i < 4);
}


extern void pad_clear_pending_buttons(void);
extern void sound_streams_resume(void);

void main_resume_after_disc_error(void) {
    sound_streams_resume();
    pad_clear_pending_buttons();
}


#if VERSION == VERSION_PAL
/* Unknown retail objects: the names of the PAL disc's languages and a format string; nothing reads them. */
char *language_names[6] = {"ENGLISH", "GERMAN", "FRENCH", "SPANISH", "ITALIAN", "JAPANESE"};
char language_name_format[] = "%s";
#endif
