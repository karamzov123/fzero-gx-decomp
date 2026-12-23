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
    u8 unk_0[4];
    u8 unk_4;
    u8 unk_5;
    u8 pad_6[0x1A];
} CardSlot;

struct ArenaData {
    uintptr_t *arena_lo;
    u32 arena_lo_size;
    uintptr_t *aligned_lo;
    u32 aligned_lo_size;
};




extern u8 lbl_1_bss_64710[];
extern s32 lbl_1_bss_7180C;
extern s32 lbl_1_bss_6F600;
#include "game/mode.h"

extern u8 lbl_1_bss_8E6B0[308];
extern u8 lbl_1_bss_8E7E4[];
extern u32 lbl_801A63C0;
#include "game/game_main.h"











extern void CARDInit(void);
extern void GXClearGPMetric(void);
extern f32 get_aspect_ratio(void);
extern void set_perspective(f32, f32, f32, f32);
extern void fn_8006F774(f32, f32);
extern void fn_1_A8D84(void);
extern void fn_80006914(void (*)(void));
extern void fn_80006AEC(void (*)(void));
extern void (*fn_800068F4(void (*callback)(void)))(void);
extern void (*fn_80006904(void (*callback)(void)))(void);
extern void reset_exec(void);
extern void fn_1_B7E48(void);
extern void fn_1_AA590(void);
extern void sound_aram_init(void);
extern void pad_sync_rumble(void);
extern void fn_1_4B8DC(void);
extern void fn_1_487EC(void);
extern void fn_1_479B0(void);
extern void fn_1_4DDC0(void);
extern void fn_1_72848(void);
extern void window_load(void);
extern void fn_1_A8F40(u8);
extern void fn_1_A5DEC(void);
extern void mode_init(void);
extern void ord_tbl_init_buffer(void *, u32);
extern void ord_tbl_init(void *, u32, f32, f32, f32);
extern void fn_1_55118(void);
extern void fn_80074CF4(f32, f32, f32);
extern void fn_1_4502C(void);
extern void peek_z_init(void);
extern void game_b_init_resources(void);
extern void *CARDGetDiskID(s32);
extern s32 CARDSetDiskID(s32, CardSlot);
extern void fn_8006FEFC(void);
extern u32 fn_1_A8DC4(void);
extern void fn_8006FFC4(s32);
extern void fn_1_44B4(void);
extern void sound_system_init(void);
extern void fn_1_3FCF8(void);
extern void fn_1_E9680(void);
extern void fn_8006FD1C(void);
extern void window_call_hook_2(void);
extern void debug_print_flush_buffer(void);
extern void fn_1_4F724(void);
extern void ord_tbl_reset(void);
extern void fn_8000659C(void);
extern void pad_update_connections(void);
extern void fn_1_B4AC0(void);
extern void fn_1_4FFC(void);
extern void fn_1_451E4(void);
extern void mode_update(void);
extern void DrawOrdSys(void);
#ifdef __MWERKS__
extern u32 fn_8006FFDC(void);
#else
extern u16 fn_8006FFDC(void);
#endif
extern void sound_system_update(void);
extern void fn_1_76218(s32);
extern void fn_1_728B0(void);
extern void fn_1_B6B28(void);
extern s32 *bg_cas_get_flag(void);
extern void bg_cas_noop_a(void);
extern void bg_cas_noop_b(void);
extern void fn_1_79654(void);
extern void fn_1_4DE44(void);
extern void fn_1_4DEC0(void);
extern void fn_1_4FD64(void);
extern void fn_8006CD50(void);
extern void fn_8006CDA8(void);
extern void debug_print_set_color(s32);
extern void window_call_hook_0(void);
extern void window_call_hook_1(void);
extern void fn_1_A6E68(void);
extern s32 fn_1_D0D88(void);
extern s32 fn_8006FDEC(void);
extern void fn_1_D0E74(void);
extern void fn_1_D0F60(void);
extern void fn_80007C60(s32);
extern void reset_force(void);
extern void fn_1_4928(void);
extern void peek_z_exec(void);
extern void GXReadGPMetric(u32 *, u32 *);
extern u32 fn_8006FFBC(void);
extern s32 fn_1_3F164(void);
extern void fn_1_14FCE4(void *data, s16 value);
extern void bg_win_load_string_table(void *obj);
extern void fn_80006E10(void *);
extern void fn_1_48780(void);
extern void fn_1_37E98(void);
extern void fn_800074C4(u32 arg0, uintptr_t arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5);
extern void fn_800075AC(uintptr_t arg0, u32 arg1, u32 arg2);
extern s32 calc_linear_offset(s32 a, s32 b, s32 c, s32 d);
extern void sound_streams_pause(void);
extern void RumbleStopAll(void);
extern void fn_1_156754(s32 index);

void fn_1_668(void);
void fn_1_6D4(void *data);
void fn_1_798(void);
void fn_1_814(void *arg0);
#if VERSION == VERSION_PAL
extern u32 OSGetEuRgb60Mode(void);
extern u8 OSGetLanguage(void);
void rgn_fn_1_888(void);
#endif
void fn_1_95C(void);
void fn_1_E34(void);
void fn_1_E78(void);

const u32 lbl_1_rodata_0[10] = {
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0xFFF80000U, 0x00000000U, 0x00000000U,
};

const u32 lbl_1_rodata_28[10] = {
    0x00000000U, 0xFFF00000U, 0xFFF00000U, 0xFFF00000U, 0xFFF00000U,
    0xFFF00000U, 0xFFF00000U, 0xFFFC0000U, 0xFFF00000U, 0xFFF00000U,
};

u32 lbl_1_bss_0 = 0;
u32 lbl_1_bss_4 = 0;
static u32 s_bss_8 = 0;
#if VERSION == VERSION_PAL
static uintptr_t s_gmo_buffer = 0; /* the language's .gmo file: kept, because the language can change */
#endif
uintptr_t lbl_1_bss_C;
static CardSlot s_card_slot0;
static CardSlot s_card_slot1;
static u32 s_prev_tick;
u32 lbl_1_bss_54;
MovieDisplay lbl_1_bss_58;
/* These objects take reverse definition order. 0xA8..0x198 is the movie function table that
   movie_module's prolog fills. */
uintptr_t lbl_1_bss_958[2];
char lbl_1_bss_198[31][64];
void (*lbl_1_bss_194)(void *parameter);
void (*lbl_1_bss_190)(void);
int (*lbl_1_bss_18C)(void *params);
void *(*lbl_1_bss_188)(void *params);
void (*lbl_1_bss_184)(void *object, void *frame_output);
void (*lbl_1_bss_180)(void *player);
void (*lbl_1_bss_17C)(void);
void (*lbl_1_bss_178)(void *player, int channel);
void (*lbl_1_bss_174)(void *player, int enabled);
int (*lbl_1_bss_170)(void *player);
int (*lbl_1_bss_16C)(void *player);
int (*lbl_1_bss_168)(void *player);
int (*lbl_1_bss_164)(void *player);
int (*lbl_1_bss_160)(void *player);
void (*lbl_1_bss_15C)(void *player, void *inf);
int (*lbl_1_bss_158)(void *player);
int (*lbl_1_bss_154)(void *player);
int (*lbl_1_bss_150)(void *player);
int (*lbl_1_bss_14C)(void *player);
int (*lbl_1_bss_148)(void *player);
int (*lbl_1_bss_144)(void *player);
int (*lbl_1_bss_140)(void);
void (*lbl_1_bss_13C)(const void *data, int size, void *output);
int (*lbl_1_bss_138)(void *player);
int (*lbl_1_bss_134)(void *player);
void (*lbl_1_bss_130)(void *player, int mode);
void (*lbl_1_bss_12C)(void *player, int sync);
void (*lbl_1_bss_128)(void *player, int enabled);
void (*lbl_1_bss_124)(void *player, int enabled);
void (*lbl_1_bss_120)(void *player, int seconds);
void (*lbl_1_bss_11C)(void *player, int channel);
void (*lbl_1_bss_118)(void *player, const char *filename);
void (*lbl_1_bss_114)(void *player);
void (*lbl_1_bss_110)(void *player, int partition, int file);
void (*lbl_1_bss_10C)(void *player, const char *filename);
void (*lbl_1_bss_108)(void *player);
void (*lbl_1_bss_104)(void *player);
void (*lbl_1_bss_100)(void *player, int loop);
void (*lbl_1_bss_FC)(void *player, int partition, int file);
int (*lbl_1_bss_F8)(void *player);
const char *(*lbl_1_bss_F4)(void *player, int index);
void (*lbl_1_bss_F0)(void *player, int partition, int file);
void (*lbl_1_bss_EC)(void *player, void *frame, void *output);
void (*lbl_1_bss_E8)(void *player, void *frame, void *output);
void (*lbl_1_bss_E4)(void *player, void *frame, void *luma, void *chroma);
void (*lbl_1_bss_E0)(void *player, int width, int height);
void (*lbl_1_bss_DC)(void *player, s32 *width, s32 *height);
void (*lbl_1_bss_D8)(void *player, int mode);
int (*lbl_1_bss_D4)(void *player);
void (*lbl_1_bss_D0)(void *player, int value_a, int value_b, int flag);
void (*lbl_1_bss_CC)(void *player, int *value_a, int *value_b, int *flag);
void (*lbl_1_bss_C8)(void *player, void *frame, void *output);
void (*lbl_1_bss_C4)(void *player, void *frame, void *output);
void (*lbl_1_bss_C0)(void *player, f32 near_clip, f32 far_clip);
void (*lbl_1_bss_BC)(void *player, f32 *near_clip, f32 *far_clip);
void (*lbl_1_bss_B8)(void *buffer, int width, int height, void *output);
void *(*lbl_1_bss_B4)(void *player);
void *(*lbl_1_bss_B0)(void *player);
void *(*lbl_1_bss_AC)(void *player);
void (*lbl_1_bss_A8)(void *(*malloc_fn)(void *, int), void (*free_fn)(void *, void *), void *object);
static u32 s_bss_78;
static u32 s_bss_7C;
StoryProgress lbl_1_bss_9C;
HudSource lbl_1_bss_84;
#if VERSION == VERSION_PAL
static u32 s_pal_bss_88; /* Unknown retail object: only PAL has it and nothing reads it */
#endif
static u32 s_bss_80;

f32 lbl_1_data_0 = 1.17549435e-38f;
f32 lbl_1_data_4 = 3.40282347e+38f;

struct ArenaData lbl_1_data_8 = {
    lbl_1_bss_958,
    0x0001E000U,
    &lbl_1_bss_C,
    0x00018000U,
};

const char *lbl_1_data_218[45] = {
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

const char *lbl_1_data_370[41] = {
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

u16 lbl_1_data_414 = 0xFFFFU;
/* LOST CODE (docs/LOST_CODE.md): the code that used the string "main.c" is gone, perhaps a debug print. Retail keeps
 * only the string.
 * STRIPPED-FUNCTION STAND-IN, not original code */
static void prolog_stripped_file_name(void) {
    OSReport("main.c");
}

void _prolog(void) {
    u16 t1;
    u16 t2;
    u16 t3;
    u32 start;
    u32 now;

    set_perspective(55.0f, get_aspect_ratio(), 0.1f, 90000.0f);
    fn_8006F774(640.0f, 480.0f);
#if VERSION == VERSION_PAL
    rgn_lbl_1_bss_7031C.euRgb60 = OSGetEuRgb60Mode();
    switch (OSGetLanguage()) {
    case 0:
        lbl_801A66B4 = 0;
        break;
    case 1:
        lbl_801A66B4 = 1;
        break;
    case 2:
        lbl_801A66B4 = 2;
        break;
    case 3:
        lbl_801A66B4 = 3;
        break;
    case 4:
        lbl_801A66B4 = 4;
        break;
    case 5:
    default:
        lbl_801A66B4 = 0;
        break;
    }
#endif
    fn_1_668();
    fn_1_A8D84();
    fn_80006914(reset_exec);
    fn_80006AEC(fn_1_B7E48);
    fn_800068F4(fn_1_E34);
    fn_80006904(fn_1_E78);
    fn_1_AA590();
    lbl_801A63C0 = 1;
    lbl_801A66A0 = 0;
    lbl_801A66A4 = 0;
    lbl_801A63C0 = OSGetTick() ^ 0xCAE87FB5;
    sound_aram_init();
    pad_sync_rumble();
    fn_1_4B8DC();
    fn_1_487EC();
    fn_1_479B0();
    fn_1_4DDC0();
    fn_1_72848();
    window_load();
    fn_1_A8F40(0xFF);
    fn_1_A5DEC();
    lbl_801A66C0 = 0;
    lbl_801A66C4 = 0;
    lbl_801A66A8 = 0;
    lbl_801A66A4 = 0;
    lbl_801A66A0 = 0;
    lbl_801A66C8 = 0;
    mode_init();
    lbl_1_bss_968 = 10;
    fn_1_6D4(&lbl_1_bss_8B3A0);
    fn_1_798();
    ord_tbl_init_buffer((void *)lbl_1_bss_C, 0x18000);
    ord_tbl_init(lbl_1_bss_64710, 0x1000, 0.0f, 0.0f, 400.0f);
    fn_1_55118();
    fn_80074CF4(0.4f, 0.4f, 0.4f);
    fn_1_4502C();
    peek_z_init();
    game_b_init_resources();
    lbl_801A66C8++;
    lbl_801A66A0++;
    lbl_801A66A4++;
    lbl_801A66A8++;
    lbl_801A66C0++;
    fn_1_95C();
    if (lbl_1_bss_7180C != 0) {
        CARDInit();
    }
    if (lbl_1_bss_7180C != 0) {
        fn_80008BA8(&s_card_slot0, CARDGetDiskID(0), 0x20);
        s_card_slot0.unk_4 = 0x38;
        s_card_slot0.unk_5 = 0x50;
        CARDSetDiskID(0, s_card_slot0);
        fn_80008BA8(&s_card_slot1, CARDGetDiskID(1), 0x20);
        s_card_slot1.unk_4 = 0x38;
        s_card_slot1.unk_5 = 0x50;
        CARDSetDiskID(1, s_card_slot1);
    }
    fn_8006FEFC();
    s_prev_tick = fn_1_A8DC4();
    lbl_801A66BB = 0;
    lbl_801A66BA = 1;
    lbl_801A66B9 = 0;
    lbl_801A66B8 = 0;
    lbl_1_bss_54 = 1;
    fn_8006FFC4(1);
#if VERSION == VERSION_PAL
    rgn_fn_1_888();
#else
    switch (lbl_801A66B4) {
    case 0:
        fn_1_814("en");
        break;
    case 5:
    default:
        fn_1_814("ja");
        break;
    }
#endif
    fn_80008BEC(&lbl_1_bss_58, 0, sizeof(lbl_1_bss_58));
    fn_1_44B4();
    sound_system_init();
    fn_1_3FCF8();
    fn_1_E9680();
    fn_1_107900();
    for (;;) {
        GXClearGPMetric();
        fn_8006FD1C();
        window_call_hook_2();
        debug_print_flush_buffer();
        fn_1_4F724();
        ord_tbl_reset();
        fn_8000659C();
        pad_update_connections();
        if (lbl_1_bss_7180C != 0) {
            fn_1_B4AC0();
        }
        reset_exec();
        fn_1_4FFC();
        fn_1_451E4();
        lbl_801A66BB = 0;
        mode_update();
        DrawOrdSys();
        t1 = fn_8006FFDC();
        sound_system_update();
        if (lbl_801A66BB == 0) {
            fn_1_76218(0);
            fn_1_728B0();
            fn_1_76218(1);
        }
        if (lbl_801A66BB == 0 && lbl_1_bss_7180C != 0) {
            fn_1_B6B28();
        }
        if (*bg_cas_get_flag() != 0) {
            bg_cas_noop_a();
            bg_cas_noop_b();
        }
        if (lbl_801A66BB == 0) {
            fn_1_79654();
        }
        fn_1_4DE44();
        if (lbl_801A66BB == 0) {
            fn_1_4DEC0();
        }
        fn_1_4FD64();
        fn_8006CD50();
        fn_8006CDA8();
        t2 = fn_8006FFDC();
        debug_print_set_color(0);
        fn_1_4FD64();
        window_call_hook_0();
        window_call_hook_1();
        if (lbl_1_bss_6F600 != 0) {
            fn_1_A6E68();
        }
        if (fn_1_D0D88() != 0) {
            fn_8006FDEC();
            fn_1_D0E74();
            fn_1_D0F60();
        }
        fn_80007C60(lbl_1_bss_968 != -1 || lbl_1_bss_96A != -1);
        t3 = fn_8006FFDC();
        if (fn_8006FDEC() != 0) {
            OSReport("Ord ID: %d\n2D ID: %d\nLast ID: %d\n", t1, t2, t3);
            reset_force();
        }
        fn_1_4928();
        peek_z_exec();
        start = OSGetTick();
        fn_8006FEFC();
        GXReadGPMetric(&s_bss_78, &s_bss_7C);
        lbl_1_bss_4 = ((OSGetTick() - start) * 8) / (OS_TIMER_CLOCK / 125000);
        s_bss_8 = 0xC0000 - fn_8006FFBC();
        now = fn_1_A8DC4();
        lbl_1_bss_0 = now - s_prev_tick;
        s_prev_tick = now;
        if (lbl_801A66BB == 0) {
            lbl_801A66C8++;
            if (fn_1_3F164() == 0) {
                lbl_801A66A0++;
                lbl_801A66A4++;
                lbl_801A66A8++;
            }
            lbl_801A66C0++;
        }
    }
}

void *fn_1_634(void) {
    fn_8006FFC4(lbl_1_bss_54);
    return &lbl_1_bss_54;
}

void fn_1_668(void) {
    uintptr_t arena_lo;
    uintptr_t aligned_lo;

    arena_lo = (uintptr_t)OSGetArenaLo();
    OSGetArenaHi();
    *lbl_1_data_8.arena_lo = arena_lo;
    aligned_lo = (arena_lo + lbl_1_data_8.arena_lo_size + 0x1f) & ~0x1f;
    *lbl_1_data_8.aligned_lo = aligned_lo;
    aligned_lo = (aligned_lo + lbl_1_data_8.aligned_lo_size + 0x1f) & ~0x1f;
    OSSetArenaLo((void *)aligned_lo);
}

struct fn_1_6D4_Data {
    s16 unk_0;
    s16 unk_2;
    u16 unk_4;
    u16 unk_6;
    u16 unk_8;
    s16 unk_A;
    u8 unk_C[2];
    s16 unk_E;
    u8 pad_10[0x1e];
    s16 unk_2E;
    u8 pad_30[0x1e];
    s16 unk_4E;
    u8 pad_50[0x1e];
    s16 unk_6E;
    u8 pad_70[0x22];
    u16 unk_92;
    u8 pad_94[0xb];
    u8 unk_9F;
    u8 unk_A0;
    u8 unk_A1;
    u8 unk_A2;
    u8 pad_A3;
    u32 unk_A4;
    u8 pad_A8[0x84];
    u16 unk_12C;
    u16 unk_12E;
    u16 unk_130;
    u16 unk_132;
    u16 unk_134;
    u16 unk_136;
    u16 unk_138;
    u16 unk_13A;
    u16 unk_13C;
};

void fn_1_6D4(void *arg0) {
    struct fn_1_6D4_Data *data = (struct fn_1_6D4_Data *)arg0;
    fn_80008BEC(data, 0, 0x14c);
    data->unk_A4 = 0;
    fn_80008BEC(data->unk_C, 0, 0x80);
    data->unk_E = (u16)-1;
    data->unk_9F = 0;
    data->unk_2E = (u16)-1;
    data->unk_A0 = 0;
    data->unk_4E = (u16)-1;
    data->unk_A1 = 0;
    data->unk_6E = (u16)-1;
    data->unk_A2 = 0;
    data->unk_0 = (u16)-1;
    data->unk_2 = (u16)-1;
    data->unk_4 = 1;
    data->unk_6 = 0x1e;
    data->unk_8 = 0;
    data->unk_A = (u16)-1;
    data->unk_92 = 8;
    data->unk_12C = 0;
    data->unk_12E = 0;
    data->unk_130 = 0;
    data->unk_132 = 1;
    data->unk_134 = 1;
    data->unk_136 = 1;
    data->unk_138 = 1;
    data->unk_13C = 3;
    data->unk_13A = 0;
}


struct fn_1_798_slot {
    u8 unk_0[8];
    s32 value_8;
    u8 unk_C[0x3C];
};


void fn_1_798(void) {
    s32 value;
    s16 index;

    fn_1_14FCE4(lbl_1_bss_8E6B0, 0x4d);
    fn_80008BEC(lbl_1_bss_8E7E4, 0, 0x5a4);
    value = -1;
    for (index = 0; index < 0x14; index++) {
        ((struct fn_1_798_slot *)&lbl_1_bss_8E7E4)[index].value_8 = value;
    }
}


#if VERSION == VERSION_PAL
/* Loads the .gmo file of the selected language. */
void rgn_fn_1_888(void) {
    switch (lbl_801A66B4) {
    case 0:
    default:
        fn_1_814("en");
        break;
    case 5:
        fn_1_814("ja");
        break;
    case 1:
        fn_1_814("gr");
        break;
    case 2:
        fn_1_814("fr");
        break;
    case 3:
        fn_1_814("sp");
        break;
    case 4:
        fn_1_814("it");
        break;
    }
}
#endif

struct fn_1_814_Arg0 {
    u8 unk_0;
    u8 unk_1;
};

void fn_1_814(void *raw_arg0) {
    struct fn_1_814_Arg0 *arg0 = (struct fn_1_814_Arg0 *)raw_arg0;
    u32 v2;
    u32 unk_4;
    uintptr_t v3;
    struct { u32 a[24]; } loc_8;
    uintptr_t t3;
    struct fn_1_814_Arg0 *v0;
    struct fn_1_814_Arg0 *w;

    v0 = (struct fn_1_814_Arg0 *)("ja.gmo");
    w = v0;
    w->unk_0 = arg0->unk_0;
    w->unk_1 = arg0->unk_1;
    fn_80006E10(("game"));
    if (!fn_1_45730((const char *)v0, &loc_8)) {
        v3 = 0;
    } else {
        v2 = fn_1_45B2C(&loc_8);
        unk_4 = v2 + 0x1f;
        v2 = unk_4 & ~0x1F;
#if VERSION == VERSION_PAL
        if (s_gmo_buffer == 0) {
            v3 = (uintptr_t)OSGetArenaHi() - 0x2800;
            OSSetArenaHi((void *)v3);
            s_gmo_buffer = v3;
        } else {
            v3 = s_gmo_buffer;
        }
        fn_1_458A0(&loc_8, (void *)v3, v2, 0);
        fn_1_45850(&loc_8);
#else
        t3 = (uintptr_t)OSGetArenaHi();
        v3 = t3 - v2;
        fn_1_458A0(&loc_8, (void *)v3, v2, 0);
        fn_1_45850(&loc_8);
        OSSetArenaHi((void *)v3);
#endif
    }
    bg_win_load_string_table((void *)v3);
    fn_80006E10((".."));
}

#if VERSION == VERSION_PAL
/* Changes the language. */
void rgn_fn_1_A08(s32 language) {
    lbl_801A66B4 = language;
    fn_1_48780();
    rgn_fn_1_888();
}

void fn_1_8D4(void) {
    rgn_fn_1_A08(lbl_801A66BC);
}
#else
void fn_1_8D4(void) {
    lbl_801A66B4 = lbl_801A66BC;
    fn_1_48780();
}
#endif


u32 fn_1_904(void) {
    return lbl_1_bss_4;
}

u32 fn_1_914(void) {
    return lbl_1_bss_0;
}

void fn_1_924(void) {
    lbl_1_bss_96A = 36;
    fn_1_37E98();
}


// fn_1_950: empty in retail (single blr).
void fn_1_950(void) {
}


// fn_1_954: empty in retail (single blr).
void fn_1_954(void) {
}


// fn_1_958: empty in retail (single blr).
void fn_1_958(void) {
}



/*
 * Loads game/cardata.lz once before the first frame into 0x6000 bytes below the arena top, turns every
 * word of each 0xB4-byte block high byte first except the four bytes at 0x48, puts each block's name
 * address in its word 0, and maps the table at 0x23800000. calc_linear_offset(a, b, c, d) is a * b - c + d:
 * every constant goes through it.
 */
void fn_1_95C(void) {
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
    fn_80008BEC(&path[1], 'a', 10);
    path[2] += 12;
    path[4] = 0;
    path[3] += 4;
    fn_80006E10(path);
    path[0] -= 4;
    path[2] += 5;
    path[3] -= 1;
    path[4] += 'a';
    path[5] += 0x13;
    path[7] -= 0x33;
    path[8] += 0xB;
    path[9] += 0x19;
    path[10] = 0;

    size = calc_linear_offset(60, 400, 0, 576); /* 0x6000 */
    data = (u8 *)(((uintptr_t)OSGetArenaHi() - size) & ~(uintptr_t)0xFFF);
    if (som_decode_file_sync(path, data, data - 0x2000) != 0) {
        OSSetArenaHi(data);
        fn_80008BEC(path, 0, 12);
        /* 0x23800000, 0x6000 */
        fn_800074C4(calc_linear_offset(224, 0x280000, 0xFF953892, 0x153892), (uintptr_t)data, calc_linear_offset(60, 400, 0, 576), 0, 0, 3);

        /* the 41 machines, last id first, each taking the next name from 0x23801CE0 */
        name = (char *)(calc_linear_offset(458, 0x140000, 0x645892, 0x1C5892) + 0x1CE0);
        for (i = 0; i < calc_linear_offset(10, 8, 54, 15); i++) {
            machine = (u32 *)(data + calc_linear_offset(3, 8, 4, 20) * 0xB4 - i * 0xB4);
            for (w = 0, dst = machine; w < 45; dst++, w++) {
                if (w != 18) {
                    *dst = PPC_LWBRX(machine, w * 4);
                }
            }
            machine[0] = (u32)name;
            name += strlen(name) + 1;
        }

        /* the custom parts from 0x1F04: 25 bodies, 25 cockpits, 25 boosters, all named 0x238053C0 */
        name = (char *)(calc_linear_offset(458, 0x140000, 0x645892, 0x1C5892) + 0x53C0);
        size = (uintptr_t)data + 0x1F04; /* size is free again: it holds the parts base (retail register order) */
        for (j = 0; j < 3; j++) {
            group = (u8 *)size + j * calc_linear_offset(6, 2, j + 7, j + 20) * 0xB4;
            for (i = 0; i < calc_linear_offset(2, 6, 7, 20); i++) {
                part = (u32 *)(group + calc_linear_offset(10, 3, 8, 2) * 0xB4 - i * 0xB4);
                for (w = 0, dst = part; w < 45; dst++, w++) {
                    if (w != 18) {
                        *dst = PPC_LWBRX(part, w * 4);
                    }
                }
                part[0] = (u32)name;
            }
        }

        DCFlushRange(data, calc_linear_offset(60, 400, 0, 576));
        fn_800075AC((uintptr_t)data, calc_linear_offset(60, 400, 0, 576), 1);
    }
    fn_80006E10("..");
}


void fn_1_E34(void) {
    s32 v0;
    sound_streams_pause();
    RumbleStopAll();
    v0 = 0;
    do {
    fn_1_156754(v0);
    v0++;
    } while (v0 < 4);
}


extern void pad_reset_rumble_flag(void);
extern void sound_streams_resume(void);

void fn_1_E78(void) {
    sound_streams_resume();
    pad_reset_rumble_flag();
}


#if VERSION == VERSION_PAL
/* Unknown retail objects: the names of the PAL disc's languages and a format string; nothing reads them. */
char *language_names[6] = {"ENGLISH", "GERMAN", "FRENCH", "SPANISH", "ITALIAN", "JAPANESE"};
char language_name_format[] = "%s";
#endif
