#include "game/rob_motion.h"
#include "game/machine_record.h"
#include "rel/main_rel/course_background.h"
#include "game/pad_state.h"
#include "game/name_tables.h"
#include "rel/main_rel/sound_se.h"
#include "rel/main_rel/heap.h"
#include "dol/mem_util.h"
#include "msl/string.h"
#include "dolphin/os/OSError.h"
#include "types.h"
#include "game/render_view.h"
#include "rel/main_rel/part_display.h"
#include "rel/main_rel/task_manager.h"
#include "ppc_intrinsics.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/sel_static.h"
#include "rel/profile/profile_state.h"
#include "psvec.h"
#include "dolphin/os/OSTime.h"

typedef struct {
    u16 state;
    u32 wait_frames;
    u8 waiting;
    u8 pad9[3];
    u32 wait_test;
    u32 wait_test_arg;
    u32 wait_done;
    u32 wait_done_arg;
} PlayerWaitClear;

#define SELS_CUP_COURSES { \
        { -1, -1, -1, -1, -1, -1 }, \
        { 1, 16, 26, 8, 5, -1 }, \
        { 14, 7, 11, 13, 3, -1 }, \
        { 15, 10, 29, 9, 27, -1 }, \
        { 24, 25, 17, 21, 28, -1 }, \
        { 31, 32, 33, 34, 35, 36 }, \
        { 36, 31, 32, 33, 34, 35 }, \
        { 82, 54, 55, 56, 57, 58 }, \
        { 81, 85, 86, 87, 88, 89 }, \
        { 1, 8, 7, 5, -1, -1 }, \
        { 16, -1, -1, -1, -1, -1 }, \
    }

typedef struct MiniStageTask {
    s32 value;
} MiniStageTask;

typedef struct {
    u8 pad_0[0x324];
    s32 archive_id;
    u8 pad_328[0x118];
} SelCarSlot;

typedef struct {
    s16 index;
    u8 pad_2[0x2];
    u32 lod_mask;
    u8 color_mask;
    u8 pad_9[0x17];
} CarLoadRequest;

typedef struct { s32 values[41]; } MachineMapping;


struct SelRobEndWait { u16 state; };

extern s32 sels_update_machine_config_players(Rob *robs, Rob (*partners)[2], RaceSelect *data, MachinePlayerState *states, intptr_t force);
#include "game/game_main.h"
extern void stage_load_select(u32 course);
extern void SelS_MiniStageDisp(u8 *course_ptr);
extern void stage_unload_select(void);
extern void sels_free_player_robs(Rob *objs, Rob (*subObjs)[2], u32 rob_lod_mask, void *owner, s32 *handles, s32 *subHandles, s32 tracked);
struct SelStaticEntry;
extern void sels_free_unused_car_textures(struct SelStaticEntry *entries);
extern s16 sels_get_car_chara_id(s16 car);
extern char sels_rob_arc_path[128];
extern u32 game_progress_is_course_owned(u8 value);
extern const u32 sel_car_color_sets[4];
extern MachineRecord *game_get_machine_records_ptr(void);
extern void sels_clear_player_state(PlayerWaitClear *wait);
extern u16 screen_get_fb_width(void);
extern void sels_load_car_models(SelCarSlot *cars, s16 first_color, s16 lod);
extern MachineRecord *sels_get_machine_records(void);
void sels_load_custom_car_models(MachineParts *parts, MachineRecord *records, s32 lod);
extern void sels_load_player_robs(Rob *, Rob (*)[2], u32, TaskManager *, s32 *, s32 (*)[2], s32, u32, s32, const char **, u32);
extern void sels_set_time_limit(s32);
extern void SelS_MachineConfigDisp(void *);
extern int car_get_own_player_index(void);
extern void sels_set_player_rob_motion(s16, s16, Rob *, Rob *, s32, const char **, u32);
extern void sels_set_player_decision(s16, u32, u32);
extern s32 load_is_busy(void);
extern void sound_counter_tick(u8 value, s16 index);
extern void sels_select_car_color(s16 idx, RaceSelect *obj, MachinePlayerState *slots);
extern s32 sels_is_time_over(void);
extern void sels_start_rob_decide_motion(s16, s16, Rob *, Rob *, void *);
#ifdef __MWERKS__
extern u8 link_is_off(void);
extern u8 link_stub_zero_b(void);
#else
extern int link_is_off(void);
extern int link_stub_zero_b(void);
#endif
extern void sels_save_screen_change_time(void);
extern void car_init_load_entry(s8 car_id, u8 *entry);
extern void car_load(void *entry, void *car);
extern void ArchiveSetCurrent(intptr_t value);
extern void archive_set_enabled(u32);
extern void archive_change_dir(void *path);
extern void *archive_load_tpl(void *path);
#include "game/scene_models.h"
extern void av_load_free_texture_list(void *list);
extern const MachineMapping sels_car_chara_ids;
extern void sels_rob_arc_alloc(s32, u32, Rob *);
extern void sels_load_partner_robs(s16 id, Rob *cars, u32 mask, u32 mask2, s32 tracked);
extern int strtable_find(StringTable *, const char *);
extern u8 sels_decide_robs[32];
extern u8 sels_is_rob_motion_over(void *wait, Rob *rob);
extern int sels_start_rob_end_motion(struct SelRobEndWait *, void *);
extern u8 game_progress_is_music_owned(s32 shift);

/* MWCC lays out these .bss objects in reverse definition order. */
u8 sel_half_size_views[0x18];
u16 sels_use_normal_car_map;
u8 sel_secret_course_music;
u16 sel_own_entry_x;
u16 sel_own_entry_y;

/* fzgx:begin sels_init_car_color_sets */
const u32 sel_car_color_sets[4] = {
    0x000000FFU, 0x8020C0FFU, 0xC08020FFU, 0x2080C0FFU
};

CarColorSets sels_car_color_sets;
RaceSelect race_select;
char sels_rob_arc_path[128];
RobArchiveTable load_rob;
u8 sels_decide_robs[32];
MachineRecord *sels_machine_records;
u8 sels_music_0_on;
u8 sels_music_1_on;

/* Shared with the selection and profile RELs, which load independently. */
struct ProfileState profile_state;
volatile u32 game_save_aram_cursors[8]; /* fzgx-allow: S2 handle slots written by queued callbacks (note in game.c) */

#define LD (game_get_machine_records_ptr()[i].parts[k].colors[l])

void sels_init_car_color_sets(void) {
    u32 tbl[4];
    s16 g, r;
    u32 b;
    s16 a;
    s16 i, k, l, j;

    tbl[0] = sel_car_color_sets[0];
    tbl[1] = sel_car_color_sets[1];
    tbl[2] = sel_car_color_sets[2];
    tbl[3] = sel_car_color_sets[3];
    i = 0;
    for (; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            for (k = 0; k < 3; k++) {
                for (l = 0; l < 1; l++) {
                    a = LD & 0xFF;
                    r = (u8)((tbl[j] >> 24) + (LD >> 24));
                    g = (u8)(((tbl[j] >> 16) & 0xFF) + ((LD >> 16) & 0xFF));
                    b = ((tbl[j] >> 8) & 0xFF) + ((LD >> 8) & 0xFF);
                    *(&sels_car_color_sets.colors[i][j][k] + l) =
                        a | ((r << 24) | (g << 16) | ((b << 8) & 0xFF00));
                }
            }
        }
    }
}
/* fzgx:end sels_init_car_color_sets */

/* fzgx:begin sels_init_machine_config */
typedef struct {
    u16 state;
    u32 wait_frames;
    u8 waiting;
    u8 pad9[3];
    u32 wait_test;
    u32 wait_test_arg;
    u32 wait_done;
    u32 wait_done_arg;
} PlayerWaitState;

typedef struct {
    u8 pad_0[0x4];
    Rob *robs;
    Rob (*partner_robs)[2];
    SelCarSlot *cars;
    MachineParts *custom_cars;
    s16 lod;
    s16 first_color;
    u32 rob_lod_mask;
    PlayerWaitState *player_states;
    RenderView *car_views;
    RenderView *rob_views;
    u32 rob_level;
    u32 disp_level;
    u32 rob_color_mask;
    s32 use_rob_arc;
} SelStaticCtx;

typedef struct {
    s32 event_0;
    s32 event_1;
} PartnerEventPair;

void sels_init_machine_config(SelStaticCtx *ctx, TaskManager *main_manager, TaskManager *draw_manager, s32 *rob_events, void *partner_events, s32 *disp_event) {
    s32 *rob_event;
    s16 view_num;
    u32 height;
    void *partner_event;
    s32 state_offset;
    s16 i;

    rob_event = rob_events;
    partner_event = partner_events;
    i = 0;
    state_offset = 0;
    while (i < 4) {
        (*rob_event) = -1;
        (*(s32 *)(partner_event)) = -1;
        ((PartnerEventPair *)partner_event)->event_1 = -1;
        sels_clear_player_state((PlayerWaitClear *)((u8 *)ctx->player_states + state_offset));
        rob_event = (s32 *)((u8 *)(rob_event) + 4);
        partner_event = ((u8 *)(partner_event) + 8);
        state_offset += 0x1C;
        i += 1;
            }
    if (!(race_select.flags & 0x80000000)) {
        view_num = 4;
        if (race_select.flags & 0x20000000) {
            view_num = 1;
        } else if (race_select.flags & 0x40000) {
            view_num = 2;
        }
        if (race_select.flags & 0x40000000) {
            height = (480.0f / view_num);
            sels_init_views(ctx->car_views, view_num, (screen_get_fb_width() / view_num), height);
            sels_init_views(&ctx->car_views[1], 3, (screen_get_fb_width() >> 2U) & 0x3FFF, 0x78U);
        } else if (view_num == 4) {
            sels_init_views(ctx->car_views, view_num, 0xA0U, 0x78U);
        } else if (view_num == 2) {
            sels_init_views(ctx->car_views, view_num, 0x1A0U, 0xC0U);
        } else {
            sels_init_views(ctx->car_views, view_num, 0x230U, 0x190U);
        }
        if (view_num == 4) {
            sels_init_views(ctx->rob_views, view_num, 0xA0U, 0x8CU);
        } else if (view_num == 2) {
            sels_init_views(ctx->rob_views, view_num, 0x1A0U, 0xC0U);
        } else {
            sels_init_views(ctx->rob_views, view_num, 0x280U, 0x18CU);
        }
        sels_load_car_models(ctx->cars, ctx->first_color, ctx->lod);
        sels_load_custom_car_models(ctx->custom_cars, (sels_get_machine_records()), ctx->lod);
        sels_load_player_robs(ctx->robs, ctx->partner_robs, ctx->rob_lod_mask,
                    main_manager, rob_events, partner_events, ctx->rob_level, ctx->rob_color_mask,
                    ctx->use_rob_arc, sels_wait_motion_names, 3);
    }
    event_set_manager(draw_manager);
    *disp_event = event_set(sels_str_task_machine_config_disp, SelS_MachineConfigDisp, ctx, ctx->disp_level);
    sels_set_time_limit(0x1E0);
    race_select.show_button_guide = 1;
}
const MachineMapping sels_car_chara_ids = {{
    0, 1, 2, 3, 4, 5, 6, 7, 8, 9,
    10, 11, 12, 13, 14, 15, 16, 17, 18, 19,
    20, 21, 22, 23, 24, 25, 26, 27, 28, 29,
    30, 31, 32, 33, 34, 35, 36, 37, 38, 39,
    40
}};

/* fzgx:end sels_init_machine_config */

/* fzgx:begin sels_update_machine_config */
typedef struct {
    u8 pad_0[0x4];
    Rob *robs;
    Rob (*partner_robs)[2];
    u8 pad_C[0x10];
    void *player_states;
} FnObj;

s32 sels_update_machine_config(FnObj *ctx, void *main_manager, void *draw_manager, void *rob_events,
                 void *partner_events, void *disp_event, s32 ignore_loading) {
    return sels_update_machine_config_players(ctx->robs, ctx->partner_robs, &race_select,
                ctx->player_states, ignore_loading);
}
/* fzgx:end sels_update_machine_config */

/* fzgx:begin sels_exit_machine_config */
typedef struct SelExitCtx {
    u8 pad_00[0x4];
    Rob *robs; /* 0x04 */
    Rob (*partner_robs)[2]; /* 0x08 */
    void *cars;               /* 0x0C */
    u8 pad_10[0x8];
    u32 rob_lod_mask;                 /* 0x18 */
    u8 pad_1C[0x4];
    RenderView *car_views;               /* 0x20 */
    RenderView *rob_views;               /* 0x24 */
    u8 pad_28[0xC];
    u32 use_rob_arc;                 /* 0x34 */
} SelExitCtx;

void sels_exit_machine_config(void *ctx, void *main_manager, void *draw_manager, s32 *rob_events, s32 *partner_events, s32 *disp_event) {
    SelExitCtx *obj = (SelExitCtx *)ctx;
    s16 view_num;

    if ((*disp_event) != -1) {
        event_set_manager(draw_manager);
        event_remove((*disp_event));
        (*disp_event) = -1;
    }
    if (!(race_select.flags & 0x80000000)) {
        view_num = 4;
        sels_free_player_robs(obj->robs, obj->partner_robs, obj->rob_lod_mask, main_manager, rob_events, partner_events, obj->use_rob_arc);
        sels_free_unused_car_textures(obj->cars);
        if (race_select.flags & 0x20000000) {
            view_num = 1;
        } else if (race_select.flags & 0x40000) {
            view_num = 2;
        }
        if (race_select.flags & 0x40000000) {
            sels_free_views(obj->rob_views, 4);
        } else {
            sels_free_views(obj->rob_views, view_num);
        }
        sels_free_views(obj->car_views, view_num);
    }
}
/* fzgx:end sels_exit_machine_config */

/* fzgx:begin sels_set_default_part_colors */
void sels_set_default_part_colors(s16 player, s16 color_set) {
MachineRecord *p;
s16 i;
s16 j;
u8 k;
p = game_get_machine_records_ptr() + player;
k = color_set % 4;
for (i = 0; i < 3; i++) {
for (j = 0; j < 1; j++) {
p->parts[i].colors[j] = parts_get_default_color(p->parts[i].id, k + j);
}
}
}
/* fzgx:end sels_set_default_part_colors */

/* fzgx:begin sels_set_part_color_set */

void sels_set_part_color_set(s16 player, s16 color_set)
{
    MachineRecord *p;
    s16 i;
    s16 j;
    s16 k;

    p = game_get_machine_records_ptr() + player;
    k = color_set % 4;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 1; j++) {
            p->parts[i].colors[j] = sels_car_color_sets.colors[player][k][i];
        }
    }
}
/* fzgx:end sels_set_part_color_set */

/* fzgx:begin sels_select_car_color */
#include "game/pad.h"

#define WRAP(v) ((v) > 3 ? 0 : ((v) < 0 ? 3 : (v)))

void sels_select_car_color(s16 idx, RaceSelect *obj, MachinePlayerState *slots)
{
    u32 mask;
    s16 sel;
    s16 old;
    s16 i;
    s16 j;
    s16 k;
    s32 t;
    s32 n;

    if (obj->flags & 0x02000000) {
        return;
    }
    mask = 0;

    if (race_select.flags & 0x40000000) {
        for (i = 0; (t = i) <= 3; i++) {
            n = obj->players[idx].color_bit;
            if (n & (1 << t)) {
                sel = i;
            }
        }
        if (PAD_BIT(pad_buttons[idx].pressed.analog, 4)) {
            t = sel + 1;
            sel = WRAP(t);
            sound_se_play(0xA9010000);
        } else if (PAD_BIT(pad_buttons[idx].pressed.analog, 5)) {
            t = sel - 1;
            sel = WRAP(t);
            sound_se_play(0xA9010000);
        }
    } else {
        for (i = 0; (t = i) <= 3; i++) {
            n = obj->players[idx].color_bit;
            if (n & (1 << t)) {
                sel = i;
            }
        }
        old = sel;
        if (PAD_BIT(pad_buttons[idx].repeat.analog, 8)) {
            t = sel + 1;
            sel = WRAP(t);
        }
        if (PAD_BIT(pad_buttons[idx].repeat.analog, 9)) {
            t = sel - 1;
            sel = WRAP(t);
        }
        if (sel != old) {
            sound_se_play(0xA9010000);
        }
    }

    if (race_select.flags & 0x00800000) {
        for (j = 0; (t = j) <= 3; j++) {
            for (k = 0; k < 4; k++) {
                if (k != idx) {
                    if (slots[k].state == 2 || slots[k].state == 1) {
                        if (obj->players[k].car == obj->players[idx].car) {
                            n = obj->players[k].color_bit;
                            if (n == (1 << t)) {
                                mask |= (1 << t);
                            }
                        }
                    }
                }
            }
        }
        if (mask & (1 << sel)) {
            for (i = 0; (t = i) <= 3; i++) {
                if (!(mask & (1 << t))) {
                    sel = i;
                    break;
                }
            }
        }
    }

    if (obj->players[idx].car == 0x31) {
        sels_set_default_part_colors(car_get_own_player_index(), sel);
    } else if (obj->players[idx].car > 0x28) {
        if (obj->flags & 0x40000000) {
            sels_set_part_color_set(car_get_own_player_index(), sel);
        } else {
            sels_set_part_color_set(idx, sel);
        }
    }
    obj->players[idx].color_bit = 1 << sel;
}
/* fzgx:end sels_select_car_color */

/* fzgx:begin sels_update_machine_config_players */
char sels_str_sel_wait[] = "SEL_WAIT";
const char *sels_wait_motion_names[] = { sels_str_sel_wait, "SEL_WAIT_01", "SEL_WAIT_02" };

const char *sel_static_link_state_names[] = {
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
    "ERROR",
};

char sels_str_task_machine_config_disp[] = "SelS_MachineConfigDisp";
char vehicleDir[] = "vehicle/";
char commonTexture[] = "carcmntex.tpl";
char parentDir[] = "..";
char robExec[] = "RobExec";
char characterDir[] = "/chara/arc/";
char selectionSuffix[] = "_sel";
char suffix3000[] = "_3000";
char suffix1000[] = "_1000";
char suffix500[] = "_500";
char archiveSuffix[] = ".arc.lz";
char selectionFile[] = "sel_static.c";
char allocNull[] = "sels_rob_arc_alloc: Pointer is NULL.\n";
char allocFull[] = "sels_rob_arc_alloc: load_rob is full.\n";
char getIdNull[] = "sels_rob_arc_get_id: Pointer is NULL.\n";
char freeNull[] = "sels_rob_arc_free: Pointer is NULL.\n";
u32 sels_wait_motion_step[4] = { 0, 1, 2, 3 };
char sels_str_sel_end[] = "SEL_END";
char sels_str_sel_dec[] = "SEL_DEC";
char sels_str_task_mini_stage_disp[] = "SelS_MiniStageDisp";

#include "game/pad.h"


s32 sels_update_machine_config_players(Rob *robs, Rob (*partners)[2], RaceSelect *data,
                MachinePlayerState *states, intptr_t ignore_loading) {
    s16 i;
    s16 id;
    s8 delta;
    s32 balance;
    s8 x;
    MachinePlayerState *st;
    Rob *rob;
    Rob *partner_rob;
    s16 count;

    count = 0;
    if (fade_is_active() != 0) {
        return 0;
    }
    for (i = 0; i < 4; i++) {
        st = &states[i];
        rob = &robs[i];
        partner_rob = partners[i];
        id = data->players[i].car;
        if (id == -1) {
            continue;
        }
        if (st->state == 0) {
            if (PPC_RLWNM(data->player_bits, (i + 1) & 31, 31, 31) &&
                PAD_BIT(pad_buttons[i].pressed.buttons, 9) &&
                (!(race_select.flags & 0x40000000) || (race_select.flags & 0x4000))) {
                if (mode_current == 1) {
                    sound_se_play(0xA9010200);
                }
                return -1;
            }
            sels_set_player_rob_motion(i, id, rob, partner_rob, 1, sels_wait_motion_names, 3);
        } else {
            race_select.show_button_guide = 0;
            if (PAD_BIT(pad_buttons[i].pressed.buttons, 9) &&
                (!(race_select.flags & 0x40000000) || (race_select.flags & 0x4000))) {
                sels_set_player_rob_motion(i, id, rob, partner_rob, 0, sels_wait_motion_names, 3);
                sels_clear_player_state((PlayerWaitClear *)st);
                sound_se_play(0xA9010200);
                sels_set_player_decision(i, 8, 0);
            } else if (st->state == 2) {
                if (ignore_loading != 0 || load_is_busy() == 0) {
                    count++;
                }
                continue;
            } else if (st->state == 1) {
                if (!(race_select.flags & 0x80000000)) {
                    if (PAD_BIT(pad_buttons[i].pressed.buttons, 8) &&
                        (ignore_loading != 0 || load_is_busy() == 0)) {
                        st->state = 2;
                    }
                } else if (PAD_BIT(pad_buttons[i].pressed.buttons, 8)) {
                    st->state = 2;
                }
                if (st->state == 2) {
                    count++;
                }
                continue;
            }
        }

        x = pad_axes[i].held.stickX;
        if (PPC_ABS(x) == 72) {
            delta = (x < 0) ? -3 : 3;
        } else if (PPC_ABS(x) > 60) {
            delta = (x < 0) ? -2 : 2;
        } else if (PPC_ABS(x) > 40) {
            delta = (x < 0) ? -1 : 1;
        } else if (PAD_BIT(pad_buttons[i].repeat.analog, 0)) {
            delta = -1;
        } else if (PAD_BIT(pad_buttons[i].repeat.analog, 1)) {
            delta = 1;
        } else {
            delta = 0;
        }
        balance = data->balance[i] + delta;
        race_select.balance[i] = (balance < 0) ? 0 : ((balance > 100) ? 100 : balance);
        if (PAD_BIT(pad_buttons[i].repeat.buttons, 0)) {
            balance = race_select.balance[i] - 1;
            race_select.balance[i] = (balance < 0) ? 0 : ((balance > 100) ? 100 : balance);
        }
        if (PAD_BIT(pad_buttons[i].repeat.buttons, 1)) {
            balance = race_select.balance[i] + 1;
            race_select.balance[i] = (balance < 0) ? 0 : ((balance > 100) ? 100 : balance);
        }
        sound_counter_tick(race_select.balance[i], i);
        sels_select_car_color(i, data, st);
        if (PAD_BIT(pad_buttons[i].pressed.buttons, 8) || sels_is_time_over() != 0) {
            if (st->state == 0) {
                sels_set_time_limit(0);
                st->state = 1;
                sels_start_rob_decide_motion(i, id, rob, partner_rob, st);
                sels_set_player_decision(i, 7, 1);
                if (link_is_off() || !link_stub_zero_b()) {
                    sound_se_play(0xA9010100);
                }
            }
        }
    }
    if (count >= data->player_num) {
        sels_save_screen_change_time();
        return 1;
    }
    return 0;
}
/* fzgx:end sels_update_machine_config_players */

/* fzgx:begin sels_init_views */

void sels_init_views(RenderView *views, s16 count, u32 width, u32 height) {
    RenderView *view;
    s16 i;

    if ((race_select.flags & 0x80000000) == 0) {
        view = views;
        i = 0;
        while (i < count) {
            render_view_init(view, width, height);
            render_view_alloc_image(view);
            view++;
            i++;
        }
    }
}
/* fzgx:end sels_init_views */

/* fzgx:begin sels_free_views */
void sels_free_views(RenderView *views, s16 count) {
    RenderView *view;
    s16 i;

    view = views;
    i = 0;
    while (i < count) {
        render_view_free_image(view);
        view++;
        i++;
    }
}
/* fzgx:end sels_free_views */

/* fzgx:begin sels_update_player_wait */
typedef struct PlayerWait PlayerWait;

struct PlayerWait {
    u16 state;
    u32 wait_frames;
    u8 waiting;
    u8 pad9[3];
    u8 (*wait_test)(struct PlayerWait *, u32);
    u32 wait_test_arg;
    s32 (*wait_done)(struct PlayerWait *, u32);
    u32 wait_done_arg;
};

s32 sels_update_player_wait(struct PlayerWait *wait) {
    if (wait->waiting == 0) {
        return 0;
    }
    if (wait->wait_test(wait, wait->wait_test_arg) == 1) {
        wait->waiting = 0;
        wait->wait_frames = 0;
        return wait->wait_done(wait, wait->wait_done_arg);
    }
    wait->wait_frames++;
    return 0;
}
/* fzgx:end sels_update_player_wait */

/* fzgx:begin sels_clear_player_state */

void sels_clear_player_state(PlayerWaitClear *wait) {
    wait->wait_done_arg = 0;
    wait->wait_done = 0;
    wait->wait_test_arg = 0;
    wait->wait_test = 0;
    wait->waiting = 0;
    wait->wait_frames = 0;
    wait->state = 0;
}
/* fzgx:end sels_clear_player_state */

/* fzgx:begin sels_load_car_models */
void sels_load_car_models(SelCarSlot *cars, s16 first_color, s16 lod) {
    s16 found;
    s16 j;
    CarLoadRequest slot;
    SelCarSlot *car;
    RaceSelect *menu;
    s16 i;
    MachineRecord *recs;
    s16 k;
    s16 id;

    recs = sels_get_machine_records();
    for (i = 0; i < 41; i++) {
        found = -1;
        for (j = 0; j < 4; j++) {
            id = race_select.players[j].car;
            if (id == i) {
                found = i;
                break;
            }
        }
        if (found != -1) {
            car_init_load_entry(found, (u8 *)(CarLoadRequest *)(&slot));
            slot.color_mask = 0;
            slot.color_mask |= 1 << first_color;
            slot.lod_mask = 1 << lod;
            car = &cars[found];
            if (car->archive_id != -1) {
                ArchiveSetCurrent(car->archive_id);
                archive_set_enabled(1);
            }
            archive_change_dir(vehicleDir);
            if (car_common_textures == NULL) {
                car_common_textures = archive_load_tpl(commonTexture);
            }
            car_load(&slot, car);
            archive_change_dir(parentDir);
            archive_set_enabled(0);
        }
    }

    menu = &race_select;
    if (menu->flags & 0x02000000) {
        return;
    }
    for (i = 0; i < 41; i++) {
        found = -1;
        if (menu->flags & 0x40000000) {
            if (menu->players[0].car == i) {
                found = i;
            }
            if (menu->players[0].car > 40 && (recs[car_get_own_player_index()].flags & 0x80000000) &&
                !(recs[car_get_own_player_index()].flags & 0x40000000) && i == recs[car_get_own_player_index()].car) {
                found = i;
            }
            for (j = 1; j < 4; j++) {
                id = race_select.players[j].car;
                if (id == i || i == 4 || i == 5 || i == 6 || i == 2) {
                    found = i;
                    break;
                }
            }
        } else {
            for (j = 0; j < 4; j++) {
                id = race_select.players[j].car;
                if (id == i) {
                    found = i;
                    break;
                }
                if (id > 40 && (recs[j].flags & 0x80000000) &&
                    !(recs[j].flags & 0x40000000) && i == recs[j].car) {
                    found = i;
                    break;
                }
            }
        }
        if (found != -1) {
            car_init_load_entry(found, (u8 *)(CarLoadRequest *)(&slot));
            slot.color_mask = 0;
            for (k = 0; k < 4; k++) {
                slot.color_mask |= 1 << (first_color + k);
            }
            slot.lod_mask = 0;
            archive_change_dir(vehicleDir);
            car_load(&slot, &cars[found]);
            archive_change_dir(parentDir);
        }
    }
}
/* fzgx:end sels_load_car_models */

/* fzgx:begin sels_load_custom_car_models */
void sels_load_custom_car_models(MachineParts *parts, MachineRecord *records, s32 lod) {
    MachineRecord *entry;
    MachineParts *obj;
    u32 mask;
    s16 i;

    if ((race_select.flags & 0x02000000) != 0) {
        return;
    }
    entry = records;
    obj = parts;
    i = 0;
    mask = 1 << lod;
    while (i < 4) {
        if (((entry->flags & ((u32)1 << 31)) != 0) &&
            ((entry->flags & ((u32)1 << 30)) != 0)) {
            parts_load_custom_car(entry, *obj, mask);
        }
        entry++;
        obj++;
        i++;
    }
}
/* fzgx:end sels_load_custom_car_models */

/* fzgx:begin sels_free_unused_car_textures */

/* One 0x440-byte entry of the 41-entry table that sels_free_unused_car_textures walks. */
typedef struct SelStaticEntry {
    u8 pad0[0x328];
    s8 car;
    u8 pad329[0x37c - 0x329];
    void *textures[4];
    u8 pad38c[0x3b8 - 0x38c];
    s16 cv[4];
    u8 pad3c0[0x440 - 0x3c0];
} SelStaticEntry;

/* Releases every item of an entry except the one its first value selects. */
static inline void sels_free_unused_textures(SelStaticEntry *entry) {
    s16 j;

    j = 0;
    while (j < 4) {
        if (entry->cv[0] % 4 != j && entry->textures[j] != NULL) {
            av_load_free_texture_list(entry->textures[j]);
            entry->textures[j] = NULL;
        }
        j++;
    }
}

void sels_free_unused_car_textures(SelStaticEntry *entries) {
    s16 i;

    for (i = 0; i < 41; i++) {
        if (entries[i].car >= 0 && entries[i].car <= 40) {
            sels_free_unused_textures(&entries[i]);
        }
    }
}
/* fzgx:end sels_free_unused_car_textures */

/* fzgx:begin sels_clear_car_models */

void sels_clear_car_models(SelStaticEntry *entries) {
    sels_free_unused_car_textures(entries);
    mem_util_set(entries, 0, sizeof(SelStaticEntry) * 41);
}
/* fzgx:end sels_clear_car_models */

/* fzgx:begin sels_free_custom_car_models */
void sels_free_custom_car_models(MachineParts *models) {
    MachineParts *p;
    s16 i;

    p = models;
    i = 0;
    while (i < 9) {
        parts_free_car(*p);
        p++;
        i++;
    }
}
/* fzgx:end sels_free_custom_car_models */

/* fzgx:begin sels_get_chara_car */
s16 sels_get_chara_car(int chara_id) {
    s16 i;

    switch (chara_id) {
    case 0x15:
    case 0x29:
        return 0x15;
    case 0x21:
    case 0x2a:
    case 0x2b:
        return 0x21;
    }

    i = 0;
    while (i < 0x29) {
        if (chara_id == sels_get_car_chara_id(i)) {
            return i;
        }
        i++;
    }
    return -1;
}
/* fzgx:end sels_get_chara_car */

/* fzgx:begin sels_get_stock_car */
s16 sels_get_stock_car(s16 car) {
    MachineRecord *table;
    s16 i;

    if (car < 0x29) {
        return car;
    }

    table = sels_get_machine_records();
    if (table == 0) {
        return 6;
    }

    if (table != game_get_machine_records_ptr()) {
        for (i = 0; i < 9; i++) {
            if (table[i].entrant.car == car) {
                return table[i].car;
            }
        }
    } else if (car >= 0x32 && car <= 0x35) {
        return table[car - 0x32].car;
    } else if (car >= 0x36 && car <= 0x39) {
        return table[car - 0x36].car;
    } else {
        for (i = 0; i < 4; i++) {
            if (table[i].entrant.car == car) {
                return table[i].car;
            }
        }
    }

    return 6;
}
/* fzgx:end sels_get_stock_car */

/* fzgx:begin sels_get_car_chara_id */
s16 sels_get_car_chara_id(s16 car) {
    MachineMapping table = sels_car_chara_ids;
    if (car < 0) {
        return 1;
    }
    return table.values[sels_get_stock_car(car)];
}
/* fzgx:end sels_get_car_chara_id */

/* fzgx:begin sels_get_partner_num */
s16 sels_get_partner_num(s16 car) {
    switch (sels_get_stock_car(car)) {
    case 0x15:
        return 1;
    case 0x21:
        return 2;
    }

    return 0;
}
/* fzgx:end sels_get_partner_num */

/* fzgx:begin sels_get_partner_chara_id */
s16 sels_get_partner_chara_id(s16 car, s16 partner) {
    switch (sels_get_stock_car(car)) {
    case 0x15:
        switch (partner) {
        case 0:
            return 0x29;
        default:
            return -1;
        }
    case 0x21:
        switch (partner) {
        case 0:
            return 0x2a;
        case 1:
            return 0x2b;
        }
        return -1;
    }
    return -1;
}
/* fzgx:end sels_get_partner_chara_id */

/* fzgx:begin sels_load_partner_robs */
/* Loads the the one the two machines that id with machine `id` (sels_get_partner_chara_id). */
void sels_load_partner_robs(s16 id, Rob *robs, u32 mask, u32 mask2, s32 tracked) {
    s16 i;
    s32 chara_id;

    for (i = 0; i < sels_get_partner_num(id); i++) {
        chara_id = sels_get_partner_chara_id(id, i);
        if (chara_id != -1) {
            if (tracked) {
                sels_rob_arc_alloc(chara_id, mask, &robs[i]);
                rob_load(&robs[i], chara_id, mask, mask2);
            } else {
                rob_load_without_arc(&robs[i], chara_id, mask, mask2);
            }
        }
    }
}
/* fzgx:end sels_load_partner_robs */

/* fzgx:begin sels_get_rob_arc_path */
char *sels_get_rob_arc_path(s32 chara_id, s32 lod_mask) {
    const char *value;

    value = rob_chara_file_names[chara_id];
    strcpy(sels_rob_arc_path, characterDir);
    strcat(sels_rob_arc_path, value);
    strcat(sels_rob_arc_path, selectionSuffix);

    switch (lod_mask) {
    case 0x40000000:
        strcat(sels_rob_arc_path, suffix3000);
        break;
    case 0x20000000:
        strcat(sels_rob_arc_path, suffix1000);
        break;
    case 0x10000000:
        strcat(sels_rob_arc_path, suffix500);
        break;
    }

    strcat(sels_rob_arc_path, archiveSuffix);
    return sels_rob_arc_path;
}
/* fzgx:end sels_get_rob_arc_path */

/* fzgx:begin sels_rob_arc_alloc */
// Registers an object in the first available archive slot and reports overflow.
void sels_rob_arc_alloc(s32 machine, u32 mask, Rob *rob) {
    u32 slot;

    if (rob == 0) {
        OSPanic(selectionFile, 0x388, allocNull);
    }

    for (slot = 0; slot < 12; slot++) {
        if (load_rob.entries[slot].rob == 0) {
            load_rob.entries[slot].rob = rob;
            load_rob.entries[slot].id = 0;
            return;
        }
    }

    OSPanic(selectionFile, 0x394, allocFull);
}
/* fzgx:end sels_rob_arc_alloc */

/* fzgx:begin sels_load_player_robs */
static inline void sels_set_partner_rob_events(s16 id, Rob *robs, s32 *handles, u32 priority, TaskManager *manager) {
    s16 j;

    for (j = 0; j < sels_get_partner_num(id); j++) {
        if (sels_get_partner_chara_id(id, j) != -1) {
            event_set_manager(manager);
            handles[j] = event_set(robExec, (TaskCallback)RobExec, &robs[j], priority);
        }
    }
}

void sels_load_player_robs(Rob *robs, Rob (*partners)[2], u32 mask, TaskManager *manager,
                 s32 *events, s32 (*childHandles)[2], s32 priority, u32 mask2,
                 s32 tracked, const char **names, u32 count) {
    s32 slotOffset;
    Rob *rob;
    s32 *event;
    Rob (*partner_rob)[2];
    s32 (*partner_event)[2];
    u32 level;
    u32 player_lod_mask;
    s16 player;
    s16 id;
    s32 chara_id;
    slotOffset = 0;
    rob = robs;
    event = events;
    partner_rob = partners;
    partner_event = childHandles;
    level = priority;

    player = 0;

    while (player < 4) {
        id = ((MachineMenuSlot *)((u8 *)&race_select + slotOffset))->car;
        player_lod_mask = mask;
        if (id != -1) {
            if (id == 33 && mask > 0x10000000) {
                if (mode_current == 2 || mask != 0x80000000) player_lod_mask >>= 1;
            }
            if (id == 21 && player_lod_mask > 0x10000000) {
                if (mode_current == 2 || player_lod_mask != 0x80000000) player_lod_mask >>= 1;
            }
            chara_id = sels_get_car_chara_id(id);
            if (tracked) {
                sels_rob_arc_alloc(chara_id, player_lod_mask, rob);
                rob_load(rob, chara_id, player_lod_mask, mask2);
            } else {
                rob_load_without_arc((rob), chara_id, player_lod_mask, mask2);
            }
            event_set_manager(manager);
            *event = event_set(robExec, (TaskCallback)RobExec, rob, level);
            sels_load_partner_robs(id, *partner_rob, player_lod_mask, mask2, tracked);
            sels_set_partner_rob_events(id, *partner_rob, *partner_event, level, manager);
            sels_set_player_rob_motion(player, id, rob, *partner_rob, 0, names, 1);
        }

        slotOffset += sizeof(MachineMenuSlot);
        rob++;
        event++;
        partner_rob++;
        partner_event++;
        player++;
    }
}
/* fzgx:end sels_load_player_robs */

/* fzgx:begin sels_free_player_robs */
static inline s32 sels_rob_arc_get_id(void *key) {
    int i;

    if (key == NULL) {
        OSPanic(selectionFile, 0x39D, getIdNull);
    }
    for (i = 0; i < 12; i++) {
        if (load_rob.entries[i].rob == key) {
            return load_rob.entries[i].id;
        }
    }
    return -1;
}

static inline void sels_rob_arc_free(void *key) {
    int i;

    if (key == NULL) {
        OSPanic(selectionFile, 0x3B2, freeNull);
    }
    for (i = 0; i < 12; i++) {
        if (load_rob.entries[i].rob == key) {
            load_rob.entries[i].rob = NULL;
            load_rob.entries[i].id = -1;
            return;
        }
    }
}

static inline void sels_free_rob(Rob *obj, s32 tracked) {
    if (tracked) {
        if (sels_rob_arc_get_id(obj) != -1) {
            rob_free(obj);
            sels_rob_arc_free(obj);
        }
    } else {
        rob_free(obj);
    }
}

static inline void sels_remove_rob_event(void *owner, s32 *handle) {
    if (*handle != -1) {
        event_set_manager(owner);
        event_remove(*handle);
        *handle = -1;
    }
}

static inline void sels_free_robs(Rob *objs, s16 n, s32 tracked) {
    s16 j;

    for (j = 0; j < n; j++) {
        sels_free_rob(&objs[j], tracked);
    }
}

/* REVIEW NOTE: sels_remove_rob_events is inferred, the counterpart of sels_free_robs (retail inlines it). */
static inline void sels_remove_rob_events(void *owner, s32 *handles, s16 n) {
    s16 j;

    for (j = 0; j < n; j++) {
        sels_remove_rob_event(owner, &handles[j]);
    }
}

void sels_free_player_robs(Rob *objs, Rob (*subObjs)[2], u32 rob_lod_mask, void *owner, s32 *handles, s32 *subHandles, s32 tracked) {
    s16 i;
    s16 id;
    s16 n;

    for (i = 0; i < 4; i++) {
        id = race_select.players[i].car;
        if (id != -1) {
            sels_remove_rob_event(owner, &handles[i]);
            sels_free_rob(&objs[i], tracked);

            n = sels_get_partner_num(id);
            sels_remove_rob_events(owner, &subHandles[i * 2], n);

            n = sels_get_partner_num(id);
            sels_free_robs(subObjs[i], n, tracked);
        }
    }
}

/* fzgx:end sels_free_player_robs */

/* fzgx:begin sels_set_player_rob_motion */
typedef unsigned short u16;

static inline u32 sels_pick_rob_motion(s16 slot, Rob *car, const char **names, u32 index, RaceSelect *mgr) {
u8 table8[8] = { 0, 0, 0, 1, 0, 0, 0, 2 };
u8 table3[3] = { 1, 0, 2 };
u32 cnt;
if ((u8)index == 1) {
index = strtable_find(&car->slots[ROB_BODY].skeleton->motions->names, names[0]);
} else {
do {
if (mgr->flags & 0x40000000) {
index = strtable_find(&car->slots[ROB_BODY].skeleton->motions->names, names[table3[sels_wait_motion_step[slot] % 3]]);
cnt = sels_wait_motion_step[slot] + 1;
sels_wait_motion_step[slot] = (cnt > 3) ? 0 : cnt;
} else {
index = strtable_find(&car->slots[ROB_BODY].skeleton->motions->names, names[table8[sels_wait_motion_step[slot] % 8]]);
cnt = sels_wait_motion_step[slot] + 1;
sels_wait_motion_step[slot] = (cnt > 8) ? 0 : cnt;
}
} while (index == 0xFFFFFFFF);
}
return index;
}
void sels_set_player_rob_motion(s16 slot, s16 id, Rob *rob, Rob *others, s32 only_at_end, const char **names, u32 name_num) {
RaceSelect *mgr;
s16 i;
if (id == -1 || rob == ((void *)0) ) {
return;
}
mgr = &race_select;
if (mgr->flags & 0x80000000) {
return;
}
if (only_at_end == 1) {
if (rob_is_motion_at_end(&rob->slots[ROB_BODY]) == 0) {
return;
}
}
name_num = sels_pick_rob_motion(slot, rob, names, name_num, mgr);
rob_set_motion(rob, &rob->slots[ROB_BODY], name_num);
rob->flags &= 0x7FFFFFFF;
for (i = 0; i < sels_get_partner_num(id); i++) {
rob_set_motion(&others[i], &others[i].slots[ROB_BODY], name_num);
others[i].flags &= 0x7FFFFFFF;
}
}
/* fzgx:end sels_set_player_rob_motion */

/* fzgx:begin sels_is_rob_motion_over */
// Reports whether the archive state is active, otherwise querying the supplied entry.
u8 sels_is_rob_motion_over(void *wait, Rob *rob) {
    if (race_select.flags & (1u << 31)) {
        return 1;
    }
    return rob_is_motion_at_end(&rob->slots[ROB_BODY]);
}
/* fzgx:end sels_is_rob_motion_over */

/* fzgx:begin sels_start_rob_end_motion */


/* a character and the ones that id with it */
typedef struct DecideRobs { Rob *first; Rob *partner_robs; } DecideRobs;

int sels_start_rob_end_motion(struct SelRobEndWait *wait, void *rob_pair) {
    DecideRobs *robs = rob_pair;
    s16 i;
    int motion;
    if ((race_select.flags & ~0x7FFFFFFF) == 0) {
        wait->state = 2;
        if (mode_current == 2) {
            robs->first->flags |= 0x80000000;
            for (i=0; i<sels_get_partner_num(sels_get_chara_car(robs->first->character)); i++) {
                robs->partner_robs[i].flags |= 0x80000000;
            }
        } else {
            motion = strtable_find(&robs->first->slots[ROB_BODY].skeleton->motions->names, sels_str_sel_end);
            rob_set_motion(robs->first, &robs->first->slots[ROB_BODY], motion);
            for (i=0; i<sels_get_partner_num(sels_get_chara_car(robs->first->character)); i++) {
                rob_set_motion(&robs->partner_robs[i], &robs->partner_robs[i].slots[ROB_BODY], motion);
            }
        }
    } else wait->state = 2;
    return 0;
}
/* fzgx:end sels_start_rob_end_motion */

/* fzgx:begin sels_start_rob_decide_motion */
struct SelRobEndWait;

typedef struct PlayerDecideWait {
    u8 pad_00[0x4];
    u32 wait_frames;
    u8 waiting;
    u8 pad_09[0x3];
    void *wait_test;
    void *rob;
    void *wait_done;
    void *wait_done_arg;
} PlayerDecideWait;

void sels_start_rob_decide_motion(s16 player, s16 car, Rob *rob, Rob *partners, void *wait) {
    s16 index;
    void *motion_name;
    s16 i;
    void *p;
    Skeleton *skeleton;
    s32 flags;

    motion_name = sels_str_sel_dec;

    flags = race_select.flags;

    if ((flags & 0x80000000) == 0) {
        rob_set_motion_by_name(rob, &rob->slots[ROB_BODY], motion_name);
        index = car;
        skeleton = rob->slots[ROB_BODY].skeleton;
        skeleton->motion.flags |= 1;
        for (i = 0; i < sels_get_partner_num(index); i++) {
            Rob *scan = &partners[i];

            rob_set_motion_by_name(scan, &scan->slots[ROB_BODY], motion_name);
            skeleton = scan->slots[ROB_BODY].skeleton;
            skeleton->motion.flags |= 1;
        }
    }

    p = sels_decide_robs + (player << 3);
    ((DecideRobs *)p)->first = rob;
    ((DecideRobs *)p)->partner_robs = partners;
    ((PlayerDecideWait *)wait)->wait_test = (void *)sels_is_rob_motion_over;
    ((PlayerDecideWait *)wait)->rob = rob;
    ((PlayerDecideWait *)wait)->wait_done = (void *)sels_start_rob_end_motion;
    ((PlayerDecideWait *)wait)->wait_done_arg = p;
    ((PlayerDecideWait *)wait)->waiting = 1;
    ((PlayerDecideWait *)wait)->wait_frames = 0;
}
/* fzgx:end sels_start_rob_decide_motion */

/* fzgx:begin sels_get_cup_course */

s16 sels_get_cup_course(s16 cup, s16 index) {
    s16 table[11][6] = SELS_CUP_COURSES;
    return table[cup][index];
}
/* fzgx:end sels_get_cup_course */

/* fzgx:begin sels_find_cup_course */
void sels_find_cup_course(s16 value, s16 *cup, s16 *index)
{
    s16 table[11][6] = SELS_CUP_COURSES;
    s16 i;
    s16 j;

    *cup = -1;
    *index = -1;
    for (i = 0; i < 11; i++) {
        for (j = 0; j < 6; j++) {
            if (value == table[i][j]) {
                *cup = i;
                *index = j;
                return;
            }
        }
    }
}
/* fzgx:end sels_find_cup_course */

/* fzgx:begin sels_get_cup_course_num */
s16 sels_get_cup_course_num(s16 value) {
    s16 table[11][6] = SELS_CUP_COURSES;
    s16 count;
    s16 i;

    count = 0;
    if (value == 5) {
        i = 0;
        while (i < 6) {
            if ((s32)game_progress_is_course_owned(i) != 0) {
                count++;
            }
            i++;
        }
    } else {
        i = 0;
        while (i < 6) {
            if (table[value][i] != -1) {
                count++;
            }
            i++;
        }
    }
    return count;
}
/* fzgx:end sels_get_cup_course_num */

/* fzgx:begin sels_set_machine_records */
void sels_set_machine_records(MachineRecord *value) {
    sels_machine_records = value;
}
/* fzgx:end sels_set_machine_records */

/* fzgx:begin sels_get_machine_records */
MachineRecord *sels_get_machine_records(void) {
    return sels_machine_records;
}
/* fzgx:end sels_get_machine_records */

/* fzgx:begin sels_save_cursor_move_time */
// Stores the current global value in the indexed selection slot.
void sels_save_cursor_move_time(s16 index) {
    race_select.cursor_move_time[index] = game_frame_count;
}
/* fzgx:end sels_save_cursor_move_time */

/* fzgx:begin sels_set_player_decision */
// Store the timestamp and two values for one selection entry.
void sels_set_player_decision(s16 index, u32 step, u32 ok) {
    race_select.decision_time[index] = game_frame_count;
    race_select.decision_step[index] = step;
    race_select.decision_ok[index] = ok;
}
/* fzgx:end sels_set_player_decision */

/* fzgx:begin sels_save_screen_change_time */
void sels_save_screen_change_time(void) {
    race_select.screen_change_time = game_frame_count;
}
/* fzgx:end sels_save_screen_change_time */

/* fzgx:begin sels_clear_screen_times */
// Reset the selection state counters and values.
void sels_clear_screen_times(void) {
    race_select.screen_change_time = 0;
    race_select.decision_time[0] = 0;
    race_select.decision_step[0] = 0;
    race_select.decision_ok[0] = 0;
    race_select.cursor_move_time[0] = 0;
    race_select.decision_time[1] = 0;
    race_select.decision_step[1] = 0;
    race_select.decision_ok[1] = 0;
    race_select.cursor_move_time[1] = 0;
    race_select.decision_time[2] = 0;
    race_select.decision_step[2] = 0;
    race_select.decision_ok[2] = 0;
    race_select.cursor_move_time[2] = 0;
    race_select.decision_time[3] = 0;
    race_select.decision_step[3] = 0;
    race_select.decision_ok[3] = 0;
    race_select.cursor_move_time[3] = 0;
}
/* fzgx:end sels_clear_screen_times */

/* fzgx:begin sels_set_time_limit */

void sels_set_time_limit(s32 value) {
    if ((race_select.flags & 0x40000000) == 0) {
        return;
    }

    if (value == 0) {
        race_select.time_left = -1;
    } else {
        race_select.time_left = value;
    }
    race_select.time_stopped = 0;
}
/* fzgx:end sels_set_time_limit */

/* fzgx:begin sels_is_time_over */
s32 sels_is_time_over(void) {
    if ((race_select.flags & 0x40000000) == 0) {
        return 0;
    }
    return race_select.time_left == -1;
}
/* fzgx:end sels_is_time_over */

/* fzgx:begin sels_get_time_left */
s32 sels_get_time_left(void) {
    s32 value = race_select.time_left;

    if ((race_select.flags & 0x40000000) == 0) {
        return -1;
    }
    if (value < 0) {
        return -1;
    }
    return value;
}
/* fzgx:end sels_get_time_left */

/* fzgx:begin sels_init_mini_stage */
void sels_init_mini_stage(void *manager, s32 *result, u32 level, u8 *course) {
    stage_load_select(*course);
    event_set_manager(manager);
    *result = event_set(sels_str_task_mini_stage_disp, (TaskCallback)SelS_MiniStageDisp, course, level);
}
/* fzgx:end sels_init_mini_stage */

/* fzgx:begin sels_update_mini_stage */
// sels_update_mini_stage: empty in retail (single blr).
void sels_update_mini_stage(void) {
}
/* fzgx:end sels_update_mini_stage */

/* fzgx:begin sels_exit_mini_stage */
void sels_exit_mini_stage(void *manager, MiniStageTask *state) {
    if (state->value != -1) {
        event_set_manager(manager);
        event_remove(state->value);
        state->value = -1;
    }
    stage_unload_select();
}
/* fzgx:end sels_exit_mini_stage */

/* fzgx:begin sels_update_course_music */

static inline u32 sels_is_z_pressed(RaceSelect *state) {
    GamePad *inputs = pad_buttons;
    u32 index = state->port;
    return (inputs[index].pressed.buttons >> 4) & 1;
}

void sels_update_course_music(u16 course) {
    u8 *background_indices;
    s32 course_id;
    s32 lab_t0;
    course_id = (s16)course;
    background_indices = background_index_by_course;
    if ((background_indices[course_id] == 1 || background_indices[course_id] == 17) && game_progress_is_music_owned(0)) {
        if (sels_is_z_pressed(&race_select)) {
            if ((sels_music_0_on = (sels_music_0_on != 1))) {
                lab_t0 = 0xA9010100;
                sound_se_play(lab_t0);
            } else {
                lab_t0 = 0xA9010000;
                sound_se_play(lab_t0);
            }
        }
    } else {
        sels_music_0_on = 0;
    }
    if (background_indices[course_id] == 4 && game_progress_is_music_owned(1)) {
        if (sels_is_z_pressed(&race_select)) {
            if ((sels_music_1_on = (sels_music_1_on != 1))) {
                lab_t0 = 0xA9010100;
                sound_se_play(lab_t0);
            } else {
                lab_t0 = 0xA9010000;
                sound_se_play(lab_t0);
            }
        }
    } else {
        sels_music_1_on = 0;
    }
    return;
}
/* fzgx:end sels_update_course_music */
