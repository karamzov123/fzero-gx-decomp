#include "rel/main_rel/globals.h"
#include "game/machine_parameters.h"
#include "rel/main_rel/course_background.h"
#include "game/scene_models.h"
#include "game/name_tables.h"
#include "game/rel_module.h"
#include "rel/main_rel/bitmap_api.h"
#include "rel/main_rel/sound_se.h"
#include "rel/main_rel/camera_view.h"
#include "dol/mathutil.h"
#include "dol/mem_util.h"
#include "msl/string.h"
#include "msl/stdio.h"
#include "rel/main_rel/heap.h"
#include "types.h"
#include "game/vec3.h"
#include "psvec_set_xyz.h"
#include "ppc_intrinsics.h"
#include "font.h"
#include "game/pad.h"
#include "scene_id.h"
#include "rel/main_rel/grand_prix_cup.h"
/* winning.c: the winning run and the award scene (fze.winning.rel, one translation unit) */




typedef struct LightObj {
    u8 data[0x40];
} LightObj;

typedef struct CameraState {
    u8 pad_0[0x1C];
    f32 pers;
    s16 roll;
} CameraState;

typedef struct LiveCamera {
    u8 pad_0[0x5C];
    s16 roll;
} LiveCamera;

#include "game/race_result.h"
#include "game/rob.h"

typedef struct WinCpuDriver {
    u32 flags;
    u8 pad_4[0x8];
    f32 accel;
    u8 pad_10[0x22];
    u8 mode;
} WinCpuDriver;

/* a race machine object, 0x620 bytes */
typedef struct WinCar {
    u32 flags;
    u8 pad_4[0x8];
    f32 grip_limit;
    u8 pad_10[0x6C];
    f32 pos_x;
    u8 pad_80[0x4];
    f32 pos_z;
    u8 pad_88[0xC];
    f32 momentum_x;
    f32 momentum_y;
    f32 momentum_z;
    u8 pad_A0[0x3C];
    f32 start_charge;
    u8 pad_E0[0x120];
    f32 accel;
    u8 pad_204[0x280];
    WinCpuDriver *cpu_driver;
    u8 pad_488[0x198];
} WinCar;

typedef struct RaceCar {
    u8 pad_0[0x390];
    u32 flags;
    u8 pad_394[0x26];
    s16 lod;
} RaceCar;

/* one machine entry for car_init_load_entry / car_init_bodies (0x20 bytes) */
typedef struct CarEntry {
    s16 index;
    s16 id;
    s32 lod_mask;
    u8 color;
    u8 pad_9[3];
    u32 flags;
    u16 parts[4];
    s32 parts_lod_mask;
    u8 pad_1C[4];
} CarEntry;


typedef struct PodiumObject {
    u8 pad_0[0xC];
    Vec3 pos;
} PodiumObject;

typedef struct StageInfo {
    u8 pad_0[0x10];
    u8 other_robs_pos[0xC];
    Vec3 first_place_pos;
    Vec3 second_place_pos;
    Vec3 third_place_pos;
    u8 pad_40[0xC];
    PodiumObject *place_objects[2];
    PodiumObject *third_place_object;
} StageInfo;

typedef struct WinningSubmode {
    char *name;
    void (*init)(void);
    void (*main)(void);
    void (*exit)(void);
} WinningSubmode;

typedef struct WinningTimeline {
    u32 unread_word;
    s32 thanks_frame;
    s32 unlock_notice_frame;
    s32 unlock_notice_shown_frame;
    s32 exit_at;
} WinningTimeline;

typedef struct ResultAnimation {
    f32 ease;
    f32 acceleration;
    f32 velocity;
    f32 x;
    f32 y;
    s16 unread_halfword;
    char label[VERSION_SELECT(20, 50, 20)];
    char value[50];
} ResultAnimation;

typedef struct ResultRow {
    u32 unread_word;
    ResultAnimation anim;
} ResultRow;

extern u32 game_rand_seed;
#include "game/game_main.h"
#include "game/pad_state.h"
#include "game/pad.h"
extern u8 game_menu_ports[4];
#include "game/sound_streams.h"
#include "game/mode.h"






#include "rel/main_rel/task_manager.h"
extern void event_exec(void);
extern void timer_set_main_events_done(void);
extern void event_exit(void);
extern s8 camera_set_type(s8, s32);
extern void camera_reset_viewport(s32);
extern void camera_manager_destroy(void);
extern void game_start_prize_message(TaskManager *, TaskManager *);
extern void game_get_race_state(RaceState *);
extern void scene_models_load_effects(void);
extern void scene_models_free_effects(void);
extern void load_cancel_all(void);
extern s32 load_is_busy(void);
extern void load_free_all_slots(void);
extern void load_mode_bitmaps(s16);
extern void load_free_mode_bitmaps(s16);
extern void font_set_color(GXColor value);
extern void sprite_draw_nine_slice_tiled(FontDrawPacket *, s32, s32, s32, s32);
extern void sprite_set_wide_anchor(u32);
extern void sprite_save_wide_anchor(void);
extern void sprite_restore_wide_anchor(void);
extern char *ordinal_get_suffix_for_language(s32, s32);
extern void effect_init(void);
extern void effect_exit(void);
extern void light_init_buf(void *);
extern u32 light_calc_buf_size(u16, u16, u16);
extern void LightMain(u8 *buf);
extern void light_load_obj(LightObj *, int);
extern void light_load_spec(Vec3 *);
extern void light_set_mask(int);
extern void StageCalc(void);
extern void StageDisp(void);
extern void stage_unload(void);
extern void stage_load(u32);
extern void FogMain(void);
extern void FogOff();
extern void car_init_load_entry(s8, CarEntry *);
extern void car_clear_all_start_hold(void);
extern void car_set_port_and_camera_slot(u8, s8, s8);
extern void car_init_models(TaskManager *, TaskManager *, CarEntry *, u32, u32);
extern WinCar *car_init_bodies(TaskManager *, TaskManager *, CarEntry *, u32);
extern void car_create_update_event(u32 *, TaskManager *, void *);
extern void car_exit(void);
extern void car_place_on_start_grid_at_speed(f32);
extern void car_reset_cpu_drivers(void);
extern void *car_get_body(u32);
extern RaceCar *car_get_data(s8);
extern s32 car_is_debug_enabled(void);
extern void burner_init(void);
extern void burner_exit(void);
extern void Burner(void);
extern void BurnerDisp(void);
extern void background_start(void);
extern void BackGroundCalc(void);
extern void background_call_view_hook(void);
extern void BackGroundDisp(void);
extern void sound_scene_begin(void);
extern void sound_scene_end(void);
extern void sound_bgm_play(void *, u8);
#ifdef __MWERKS__
extern void sound_stream_fade(s32, s16);
#else
extern void sound_stream_fade(u32, s32);
#endif
extern f32 get_perspective_tan(void);
extern void debug_text_printf(const char *, ...);
extern void debug_text_puts(const char *);
extern void debug_text_set_pos_in_cells(int, int);
extern void debug_text_set_color(u8);
extern u8 memcard_get_busy_slots(void);
extern void memcard_init_game_save(void);
extern s32 memcard_update_game_save(void);
extern void enemy_ctrl_init(void *);
extern void EnemyTotalControlMain(void *cars);
extern void enemy_ctrl_free(void);
extern void enemy_ctrl_set_enabled(u8);
extern void hud_draw_outlined_text(f32, f32, const char *, f32);
extern void fix_camera_set_pose(Vec3 *, Vec3 *, Vec3 *);
extern s32 game_progress_is_master_class_new(void);
extern void game_progress_clear_master_class_new(void);
extern s32 game_progress_is_diamond_cup_new(void);
extern void game_progress_clear_diamond_cup_new(void);
extern void get_line_update(void *);
extern void check_draw_marker_tag(void *, Vec3 *, u8 *, void *, u8, u8, u8, f32);
extern s16 sels_get_chara_car(s32);
extern s16 sels_get_stock_car(s16);
extern s16 sels_get_car_chara_id(s16);
extern s16 sels_get_partner_num(s16);
extern s16 sels_get_partner_chara_id(s16, s16);
extern s16 sels_get_cup_course(s16, s16);
extern void sels_disp_cup_glow_at_brightness(u8, s32, s32, s32, f32, f32);
extern void bg_win_gx_hide_all(void);
extern void bg_win_gx_show_ground(void);
extern void bg_win_gx_show_podium(void);
extern void bg_win_gx_hide_podium(void);
extern void bg_win_gx_hide_podium_spot(void);
extern void StaffRollMain(void);
extern void StaffRollInit(u32, u32, f32);
extern void StaffRollDisp(void);
extern void car_phys_set_params(WinCar *, MachineParameterRecord *);
extern void render_claim_clear_color(GXColor color);
extern void ADXT_SetOutVol(void *, s32);
extern struct ADXTHandle *ADXT_Create(s32, void *, s32);
extern void ADXT_AttachAHX(void *, void *, u32);
extern void SndSendSystemCommand(u16, u32, s16);
extern void SndSendCommand(u32);
extern void screen_fade_set_alpha(f32);
extern void av_material_set_ambient_color(f32, f32, f32);
extern void GXInitLightSpot(void *lt_obj, f32 cutoff, u32 spot_func);
extern void GXInitLightPos(LightObj *, f32, f32, f32);
extern void GXInitLightDir(LightObj *, f32, f32, f32);
extern void GXInitLightColor(LightObj *, GXColor);
extern void GXInitLightDistAttn(void *lt_obj, f32 ref_dist, f32 ref_br, u32 dist_func);
extern void ADXT_Pause(void *, s32);
extern void ADXT_Stop(void *);
extern void mathutil_mtxA_rotate_x(s32);
extern void mathutil_mtxA_rotate_y(s32);
extern s32 camera_is_free_active(void);
extern void free_camera_update(void);
extern void free_camera_enable_control(void);
extern void free_camera_disable_control(void);
extern void camera_set_wide_pers_level(u8);
extern void camera_set_view_state(u8, s16);
extern CameraState *free_camera_get(void);
extern BOOL free_camera_is_control_enabled(void);
extern LiveCamera *live_camera_get(void);

void winning_mode_main(void);
void winning_mode_draw(void);
void winning_submode_init(void);
void winning_menu_init(void);
void winning_menu_main(void);
void winning_menu_exit(void);
void winning_go_next(void);
void winning_begin_exit(void);
void winning_run_init(void);
void winning_run_update(void);
void winning_winning_init(void);
void winning_winning_main(void);
void winning_winning_exit(void);
void winning_init(TaskManager *calc_manager, TaskManager *disp_manager);
void WinningCalc(void);
void WinningDisp(void);
void winning_exit(TaskManager *calc_manager, TaskManager *disp_manager);
void winning_load_winner_rob(s16 id, s16 slot, s16 index, u32 lod_mask);
void winning_update_winner_rob(Rob *rob);
void set_winner_rank(Rob *rob);
void winning_load_winner_robs(void);
void winning_update_winner_robs(void);
void winning_free_winner_robs(void);
void winning_draw_player_tags(void);
void winning_preload_other_robs(void);
void winning_load_other_robs(void);
void set_other_rob_pos(Rob *rob);
void winning_load_other_rob(s32 racer);
void winning_free_other_robs(void);
void winning_activate_robs(void);
void winning_init_stage(void);
void winning_update_stage(void);
void winning_exit_stage(void);
void winning_run_load_cars(void);
void winning_run_update_enemy_ctrl(void);
void winning_run_draw_cars(void);
void winning_run_free_cars(void);
void winning_debug_control(void);
void winning_debug_draw(void);
void winning_reset_result_page(void);
void winning_draw_results(void);
void mot_light_calc(void);
void mot_light_disp(void);
void winning_draw_diamond_cup_unlocked(f32 alpha);
void winning_draw_master_class_unlocked(f32 alpha);

/* fzgx:begin _prolog */
/* Built with -fp_contract off (TU-wide build setting, MWCC's default; SMB1's game code from the same engine builds this way). */
char *winning_place_motion_names[4] = {"WIN_1ST", "WIN_2ND", "WIN_3RD", "WIN_4TH"};
char *winning_debug_color_names[4] = {"BLACK", "GRAY", "BLUE", "WHITE?"};
WinningSubmode winning_submodes[2] = {
    {"menu", winning_menu_init, winning_menu_main, winning_menu_exit},
    {"winning", winning_winning_init, winning_winning_main, winning_winning_exit},
};
WinningTimeline winning_timeline = {0, 4680, 4860, 4990, 6600};

u32 winning_unused_u32 = 0;
u8 winning_spade_count = 0;
void *winning_light_buffer = 0;
TaskManager *winning_calc_event_manager;
TaskManager *winning_disp_event_manager;
u32 winning_flags;
s32 winning_frame;
s32 winning_exit_delay;
u8 winning_input_enabled;
u8 winning_cars_active;
u8 winning_prize_message_started;
u8 winning_long_exit_fade;
TaskManager *winning_car_calc_event_manager;
TaskManager *winning_car_disp_event_manager;
RaceResult *winning_result;
int winning_debug_menu_cursor;
u8 winning_diamond_cup_unlocked;
u8 winning_master_class_unlocked;
u8 winning_unlock_message_pending;
s16 winning_winner_count;
s16 winning_car_count;
s16 winning_class;
u8 winning_has_custom_machine;
u16 winning_thanks_phase;
f32 winning_diamond_cup_notice_alpha;
f32 winning_master_class_notice_alpha;
WinCar *winning_run_cars;
s32 winning_highlight_place;
s32 winning_highlight_active;
s32 winning_winner_robs_visible;
u32 winning_unread_winner_robs_loaded;
f32 winning_thanks_light_scale;
u32 winning_cleared_u32;
s32 winning_debug_entry_index;
int winning_debug_cursor;
s32 winning_debug_color_index;
TaskManager *winning_scene_calc_event_manager;
TaskManager *winning_scene_disp_event_manager;
Vec3 winning_light_base_pos;
Vec3 winning_light_pos;
s16 winning_light_angle_x;
s16 winning_light_angle_y;
s16 winning_debug_bgm_index;
Rob *winning_winner_robs[12];
s16 winning_other_rob_index;
s16 winning_other_rob_place;
u8 winning_other_robs_have_trio;
Rob *winning_other_robs[30];
s16 winning_other_rob_count;
u32 *winning_car_event_params;
s16 winning_result_page;
ResultRow winning_result_rows[7];
LightObj winning_light_obj;
u8 winning_unused_72_bytes[0x48];

void _prolog(void) {
    winning_calc_event_manager = alloc_from_heap(__OSCurrHeap, TASK_MANAGER_SIZE(0x80), "winning.c", 0x158);
    winning_disp_event_manager = alloc_from_heap(__OSCurrHeap, TASK_MANAGER_SIZE(0x80), "winning.c", 0x159);
    event_init(winning_calc_event_manager, 0x80);
    event_init(winning_disp_event_manager, 0x80);
    load_mode_bitmaps(0xE);
    bitmap_load(0x8C);
    bitmap_load(0xBB);
    winning_flags = 0;
    winning_flags |= 0x40000000;
    winning_frame = 0;
    winning_exit_delay = 30;
    winning_input_enabled = 1;
    winning_cars_active = 0;
    winning_prize_message_started = 0;
    winning_long_exit_fade = 0;
    mode_next_submode = SCENE_ID(0xB7);
    fade_begin(1, 30, winning_disp_event_manager);
    memcard_init_game_save();
    rel_loader_mode_main = winning_mode_main;
    rel_loader_mode_draw = winning_mode_draw;
    rel_loader_submode_init = winning_submode_init;
}
/* fzgx:end _prolog */

/* fzgx:begin _epilog */
void _epilog(void) {
    screen_fade_set_alpha(0.0f);
    sound_fade_flags &= ~0x28;
    event_set_manager(winning_calc_event_manager);
    event_exit();
    event_set_manager(winning_disp_event_manager);
    event_exit();
    load_free_mode_bitmaps(0xE);
    bitmap_free(0x8C);
    bitmap_free(0xBB);
    alloc_free_to_heap(__OSCurrHeap, winning_calc_event_manager, "winning.c", 0x192);
    alloc_free_to_heap(__OSCurrHeap, winning_disp_event_manager, "winning.c", 0x193);
}
/* fzgx:end _epilog */

/* fzgx:begin winning_mode_main */
/* retail .rodata 0x4: no code reads this table */
const GXColor winning_unused_green_grey_white_colors[3] = {
    {0x00, 0xFF, 0x00, 0xFF},
    {0x80, 0x80, 0x80, 0xFF},
    {0xFF, 0xFF, 0xFF, 0xFF},
};

void winning_mode_main(void) {
    if (winning_flags & 0x10000000) {
        if (winning_exit_delay != 0) {
            winning_exit_delay--;
        }
        if (winning_exit_delay == 0) {
            winning_flags &= ~0x10000000;
            winning_go_next();
        }
    }
}
/* fzgx:end winning_mode_main */

/* fzgx:begin winning_mode_draw */
void winning_mode_draw(void) {
    u32 count;
    s16 index;
    s32 i;

    if (winning_cars_active != 0) {
        event_set_manager(winning_car_calc_event_manager);
        event_exec();
    }
    event_set_manager(winning_calc_event_manager);
    event_exec();
    timer_set_main_events_done();
    if (car_is_debug_enabled() != 0) {
        get_line_update(car_get_body(0));
    }
    if (camera_is_free_active() != 0) {
        free_camera_update();
    }
    count = camera_get_view_count();
    for (i = 0; (s16)i < count; i++) {
        index = i;
        camera_setup_view(index);
        background_call_view_hook();
        if (winning_cars_active != 0) {
            event_set_manager(winning_car_disp_event_manager);
            event_exec();
        }
        event_set_manager(winning_disp_event_manager);
        event_exec();
        camera_reset_viewport(index);
    }
}
/* fzgx:end winning_mode_draw */

/* fzgx:begin winning_submode_init */
void winning_submode_init(void) {
    WinningSubmode *scene = winning_submodes;

    scene += mode_current_submode - SCENE_ID(0xB7);

    rel_loader_submode_main = scene->main;
    rel_loader_submode_exit = scene->exit;
    scene->init();
}
/* fzgx:end winning_submode_init */

/* fzgx:begin winning_menu_init */
void winning_menu_init(void) {
    u32 r;
    RaceResultEntry *slot;
    s16 i;
    u64 mask;
    RaceResult *result;
    s16 idx;

    winning_result = &game_race_result;
    result = winning_result;
    slot = result->entries;
    mask = 0;
    winning_debug_menu_cursor = 0;
    winning_input_enabled = 1;
    winning_long_exit_fade = 0;
    winning_spade_count = 0;
    winning_diamond_cup_unlocked = 0;
    winning_master_class_unlocked = 0;
    winning_unlock_message_pending = 0;
    winning_winner_count = 3;
    load_cancel_all();
    load_free_all_slots();
    if (mode_prev == 10) {
        memset(winning_result, 0, sizeof(RaceResult));
        winning_car_count = 3;
        winning_flags |= 0x20000000;
        winning_result->player_count = 3;
        winning_class = 0;
        winning_diamond_cup_unlocked = 1;
        winning_master_class_unlocked = 1;
        winning_unlock_message_pending = 1;
        for (i = 0; i < 4; i++, slot++) {
            slot->type = i;
            slot->car = i;
            slot->color = 0x10;
            idx = sels_get_stock_car(slot->car);
            mask |= (u64)1 << idx;
        }
        for (; i < 30; i++, slot++) {
            r = game_rand_seed;
            do {
                r = r * 0x676A4B6B + 0x33CB;
                idx = (s32)((r >> 16) & 0x7FFF) % 41;
            } while ((mask & ((u64)1 << idx)) != 0);
            game_rand_seed = r;
            mask |= (u64)1 << idx;
            slot->type = idx;
            slot->car = idx;
            slot->color = 0x10;
        }
    } else {
        winning_flags &= ~0xFE;
        winning_flags |= 1;
        winning_class = game_get_class();
        if (winning_result->flags & 2) {
            winning_flags |= 0x80;
            winning_winner_count = winning_result->player_count;
        } else {
            switch (result->player.rank) {
            case 0:
                winning_flags |= 0x8;
                break;
            case 1:
                winning_flags |= 0x10;
                break;
            case 2:
                winning_flags |= 0x20;
                break;
            default:
                winning_flags |= 0x40;
                break;
            }
        }
        winning_car_count = (winning_flags & 0x40) ? 1 : 3;
        mode_next_submode = SCENE_ID(0xB8);
    }
}
/* fzgx:end winning_menu_init */

/* fzgx:begin winning_menu_main */
#include "rel/main_rel/car_name.h"
void winning_menu_main(void) {
    RaceResult *entry;
    RaceResultEntry *racer;
    char name[36];
    s16 dir;
    s16 i;
    s16 id;
    char *character;

    if (!(winning_flags & 0x20000000)) {
        return;
    }
    entry = winning_result;
    if (PAD_BIT(pad_buttons[0].repeat.buttons, 3) || PAD_BIT(pad_buttons[0].repeat.analog, 3)) {
        dir = -1;
    } else if (PAD_BIT(pad_buttons[0].repeat.buttons, 2) || PAD_BIT(pad_buttons[0].repeat.analog, 2)) {
        dir = 1;
    } else {
        dir = 0;
    }
    winning_debug_menu_cursor = (winning_debug_menu_cursor + dir + 9) % 9;

    if (PAD_BIT(pad_buttons[0].repeat.buttons, 0) || PAD_BIT(pad_buttons[0].repeat.analog, 0)) {
        dir = -1;
    } else if (PAD_BIT(pad_buttons[0].repeat.buttons, 1) || PAD_BIT(pad_buttons[0].repeat.analog, 1)) {
        dir = 1;
    } else {
        dir = 0;
    }

    if (dir != 0) {
        if (winning_debug_menu_cursor >= 0 && winning_debug_menu_cursor < 4) {
            entry->entries[winning_debug_menu_cursor].type = (entry->entries[winning_debug_menu_cursor].type + dir + 41) % 41;
            entry->entries[winning_debug_menu_cursor].car = entry->entries[winning_debug_menu_cursor].type;
        } else {
            switch (winning_debug_menu_cursor - 4) {
            case 0:
                winning_flags ^= 0x80000000;
                break;
            case 1:
                break;
            case 2:
                winning_result->player_count += dir;
                if (winning_result->player_count == 0) {
                    winning_result->player_count = 4;
                }
                if (winning_result->player_count > 4) {
                    winning_result->player_count = 1;
                }
                break;
            }
        }
    }

    racer = winning_result->entries;
    debug_text_set_pos_in_cells(10, 19);
    debug_text_set_color(255);
    debug_text_puts("Push <A> to winning run mode!\n");
    for (i = 0; i < 4; i++) {
        if (i == winning_debug_menu_cursor) {
            debug_text_set_color(51);
        } else {
            debug_text_set_color(255);
        }
        id = racer->type;
        debug_text_printf("CAR:%2d, TYPE:%2d ", i, id);
        character = rob_test_chara_names[sels_get_car_chara_id(id)];
        car_get_name(sels_get_chara_car(id), 0, name);
        debug_text_printf(" %s(%s) \n", character, name);
        racer++;
    }
    for (; i < 9; i++) {
        if (i == winning_debug_menu_cursor) {
            debug_text_set_color(51);
        } else {
            debug_text_set_color(255);
        }
        switch (i - 4) {
        case 0:
            if (winning_flags & 0x80000000) {
                debug_text_puts("SEL: ON\n");
            } else {
                debug_text_puts("SEL: OFF\n");
            }
            break;
        case 1:
            debug_text_puts("SEQ: GC WINNING RUN\n");
            break;
        case 2:
            debug_text_printf("SEQ: GC VS : %1d\n", winning_result->player_count);
            break;
        case 3:
            debug_text_puts("SEQ: AC 1st\n");
            break;
        case 4:
            debug_text_puts("SEQ: AC END\n");
            break;
        }
    }
    debug_text_set_color(255);

    if (((pad_any_buttons.pressed.buttons >> 8) & 1) && !memcard_get_busy_slots()) {
        winning_flags &= 0xFFFFFF01;
        game_race_result.flags = 0;
        switch (winning_debug_menu_cursor - 4) {
        case 1:
            winning_flags |= 9;
            game_race_result.flags |= 1;
            mode_next_submode = SCENE_ID(0xB8);
            winning_input_enabled = 1;
            break;
        case 2:
            winning_flags |= 0x81;
            game_race_result.flags |= 2;
            winning_winner_count = winning_result->player_count;
            mode_next_submode = SCENE_ID(0xB8);
            winning_input_enabled = 1;
            for (i = 0; i < winning_winner_count; i++) {
                winning_result->order[i] = i;
            }
            break;
        case 3:
            winning_flags |= 5;
            mode_next_submode = SCENE_ID(0xB8);
            winning_input_enabled = 1;
            break;
        case 4:
            winning_flags |= 3;
            game_race_result.flags |= 1;
            mode_next_submode = SCENE_ID(0xB8);
            winning_input_enabled = 0;
            break;
        default:
            winning_flags &= ~1;
            winning_input_enabled = 1;
            break;
        }
        if ((winning_flags & 0x78) == 0) {
            fade_begin(1, 30, winning_disp_event_manager);
        } else {
            fade_begin(0, 0, winning_disp_event_manager);
        }
        mode_next_submode = SCENE_ID(0xB8);
    }
    if (((pad_any_buttons.pressed.buttons >> 12) & 1) && !memcard_get_busy_slots() && winning_input_enabled &&
        (winning_flags & 0x20000000) && mode_current_submode == SCENE_ID(0xB7)) {
        mode_next = 10;
    }
}
/* fzgx:end winning_menu_main */

/* fzgx:begin winning_menu_exit */
// winning_menu_exit: empty in retail (single blr).
void winning_menu_exit(void) {
}
/* fzgx:end winning_menu_exit */

/* fzgx:begin winning_go_next */
void winning_go_next(void) {
    GamePlayer result;

    sound_fade_flags &= ~0x28;
    if (!(winning_flags & 0x20000000)) {
        if (winning_flags & 0x80) {
            mode_next = winning_result->next_game_mode;
        } else {
            result = winning_result->player;
            if (result.rank == 0 && winning_has_custom_machine == 0) {
                mode_next = 0x10;
            } else if (winning_thanks_phase < 1) {
                winning_thanks_phase = 1;
                winning_frame = winning_timeline.thanks_frame;
                free_camera_disable_control();
                camera_set_type(3, 0);
                {
                    Vec3 pos = {-345.869f, 504.895f, 656.313f};
                    Vec3 look = {-346.419f, 508.693f, 656.996f};
                    Vec3 up = {0.0f, 1.0f, 0.0f};

                    fix_camera_set_pose(&pos, &look, &up);
                }
                fade_begin(1, 30, winning_disp_event_manager);
            } else {
                mode_next = winning_result->next_game_mode;
            }
        }
    } else if (winning_flags & 0x80) {
        mode_next_submode = SCENE_ID(0xB7);
    } else if (winning_thanks_phase < 1) {
        winning_thanks_phase = 1;
        winning_frame = winning_timeline.thanks_frame;
        free_camera_disable_control();
        camera_set_type(3, 0);
        {
            Vec3 pos = {-345.869f, 504.895f, 656.313f};
            Vec3 look = {-346.419f, 508.693f, 656.996f};
            Vec3 up = {0.0f, 1.0f, 0.0f};

            fix_camera_set_pose(&pos, &look, &up);
        }
        fade_begin(1, 30, winning_disp_event_manager);
    } else {
        mode_next_submode = SCENE_ID(0xB7);
    }
}
/* fzgx:end winning_go_next */

/* fzgx:begin winning_begin_exit */
void winning_begin_exit(void) {
    s32 time;
    GamePlayer result;

    if (fade_is_active() != 0) {
        return;
    }
    if ((winning_flags & 0x10000000) == 0 && ((winning_flags & 1) == 0 || winning_frame >= 60)) {
        if ((winning_diamond_cup_unlocked != 0 || winning_master_class_unlocked != 0) && winning_unlock_message_pending != 0 && winning_thanks_phase >= 1) {
            return;
        }
        result = winning_result->player;
        time = (winning_long_exit_fade != 0) ? 480 : 30;
        if ((result.rank == 0 && winning_has_custom_machine == 0) || winning_thanks_phase < 1 || (winning_flags & 0x80) != 0) {
            if ((winning_flags & 0x10000000) == 0) {
                winning_exit_delay = (s16)time;
                winning_flags |= 0x10000000;
            }
            sound_fade_flags |= 0xAC;
            sound_stream_fade(12, time);
            fade_begin(0, time, winning_disp_event_manager);
        } else {
            if (winning_prize_message_started == 0) {
                game_start_prize_message(winning_calc_event_manager, winning_disp_event_manager);
            }
            winning_prize_message_started = 1;
            if ((s32)game_prize_message.active == 0 && memcard_update_game_save() == 0 && memcard_get_busy_slots() == 0) {
                if ((winning_flags & 0x10000000) == 0) {
                    winning_exit_delay = (s16)time;
                    winning_flags |= 0x10000000;
                }
                winning_flags |= 0x10000000;
                sound_fade_flags |= 0xAC;
                sound_stream_fade(12, time);
                fade_begin(0, time, winning_disp_event_manager);
                winning_prize_message_started = 0;
            }
        }
    }
}
/* fzgx:end winning_begin_exit */

/* fzgx:begin winning_run_init */
void winning_run_init(void) {
    MachineParameterRecord param;
    s16 i;
    WinCar *car;
    WinCpuDriver *cpu_driver;

    winning_frame = 0;
    winning_thanks_phase = 0;
    winning_diamond_cup_notice_alpha = 0.0f;
    winning_master_class_notice_alpha = 0.0f;
    free_camera_enable_control();
    if (winning_flags & 6) {
        car = winning_run_cars;
        for (i = 0; i < winning_car_count; i++, car++) {
            mem_util_copy(&param, &machine_parameters.entries[6], sizeof(MachineParameterRecord));
            car_phys_set_params(car, &param);
            cpu_driver = car->cpu_driver;
            car->grip_limit = 200.0f;
            car->accel = 0.0f;
            cpu_driver->accel = 0.0f;
            car->start_charge = 0.0f;
            car->flags |= 0x100000 | 0x8001;
        }
    }
    if (winning_flags & 2) {
        StaffRollInit(1, 1, 1.0f);
        event_set_manager(winning_calc_event_manager);
        event_set("StaffRollMain", (TaskCallback)StaffRollMain, NULL, 2);
        event_set_manager(winning_disp_event_manager);
        event_set("StaffRollDisp", (TaskCallback)StaffRollDisp, NULL, 2);
    }
    winning_highlight_place = 0;
    winning_highlight_active = 0;
    winning_winner_robs_visible = 0;
    winning_unread_winner_robs_loaded = 0;
    if (winning_flags & 0x78) {
        winning_flags &= ~0x04000000;
        winning_flags |= 0x40000000;
        camera_set_type(0, 0);
    } else if (winning_flags & 0x80) {
        winning_flags |= 0x04000000;
        camera_set_type(4, 0);
    } else {
        winning_flags &= ~0x44000000;
        camera_set_type(0, 0);
    }
    winning_reset_result_page();
    bg_win_gx_hide_podium();
    ADXT_Pause(sound_streams->bgm, 0);
    SndSendCommand(0xA91A0000);
    SndSendCommand(0xA91A0200);
}
/* fzgx:end winning_run_init */

/* fzgx:begin winning_run_update */
static inline f32 winning_clamp(f32 value, f32 low, f32 high) {
    if (value < low) {
        return low;
    } else if (value > high) {
        return high;
    } else {
        return value;
    }
}

void winning_run_update(void) {
    WinCar *car;
    s16 index;
    s32 first_index;
    WinCar *first_car;
    FontDrawPacket packet;
    GamePlayer result;
    f32 fade;
    s32 message_shown;

    if (winning_flags & 0x78) {
        camera_set_view_state(0, 2);
    } else {
        camera_set_view_state(0, 2);
    }
    if (winning_flags & 0x78) {
        winning_draw_results();
    }
    if (winning_flags & 0x10000000) {
        return;
    }

    if (winning_flags & 4) {
        for (first_car = winning_run_cars, first_index = 0; (s16)first_index < winning_car_count; ++first_index, ++first_car) {
            first_car->flags |= 0x100000;
            if (winning_frame <= 350) {
                first_car->accel = 0.0f;
                first_car->start_charge = 0.0f;
            }
        }
        if (winning_frame == 1) {
            for (car = winning_run_cars, index = 0; index < winning_winner_count; ++index, ++car) {
                car->flags |= 0x400;
            }
            winning_input_enabled = 1;
        }
        if (winning_frame == 350) {
            for (car = winning_run_cars, index = 0; index < winning_car_count; ++index, ++car) {
                car->flags &= ~0x8000;
            }
            winning_flags |= 0x40000000;
        }
        if (winning_frame == 1029) {
            fade_begin(0, 12, winning_disp_event_manager);
        }
        if (winning_frame == 1041) {
            winning_run_free_cars();
            camera_set_type(4, 0);
        }
        if (winning_frame == 1044) {
            if (load_is_busy() == 0) {
                winning_load_other_robs();
            }
            camera_set_type(4, 0);
            fade_begin(1, 15, winning_disp_event_manager);
            winning_activate_robs();
            bg_win_gx_hide_all();
            bg_win_gx_show_podium();
            bg_win_gx_show_ground();
            winning_winner_robs_visible = 1;
        }
        if (winning_frame == 2280) {
            fade_begin(0, 120, winning_disp_event_manager);
            sound_fade_flags |= 0xAC;
            sound_stream_fade(12, 120);
        }
        if (winning_frame == 2400) {
            winning_go_next();
        }
        if (winning_frame == 1219) winning_highlight_active = 1;
        if (winning_frame == 1393) winning_highlight_place = 1;
        if (winning_frame == 1586) winning_highlight_place = 2;
        if (winning_frame == 1739) winning_highlight_active = 0;
        if (winning_frame == 2087) {
            winning_highlight_active = 1;
            winning_highlight_place = 0;
        }
    } else if (winning_flags & 2) {
        for (car = winning_run_cars, index = 0; index < winning_car_count; ++index, ++car) {
            car->flags |= 0x100000;
            if (winning_frame <= 350) {
                car->accel = 0.0f;
                car->start_charge = 0.0f;
            }
        }
        if (winning_frame == 1) {
            for (car = winning_run_cars, index = 0; index < winning_winner_count; ++index, ++car) {
                car->flags |= 0x400;
            }
        }
        if (winning_frame == 350) {
            for (car = winning_run_cars, index = 0; index < winning_car_count; ++index, ++car) {
                car->flags &= ~0x8000;
            }
            winning_flags |= 0x40000000;
        }
        if (winning_frame == 523) winning_input_enabled = 1;
        if (winning_frame == 3292) fade_begin(0, 12, winning_disp_event_manager);
        if (winning_frame == 3304) {
            winning_run_free_cars();
            camera_set_type(4, 0);
        }
        if (winning_frame == 3307) {
            if (load_is_busy() == 0) winning_load_other_robs();
            camera_set_type(4, 0);
            fade_begin(1, 15, winning_disp_event_manager);
            winning_activate_robs();
            bg_win_gx_hide_all();
            bg_win_gx_show_podium();
            bg_win_gx_show_ground();
            winning_winner_robs_visible = 1;
        }
        if (winning_frame == 4680) bg_win_gx_hide_podium_spot();
        if (winning_frame == winning_timeline.thanks_frame) winning_begin_exit();
        if (winning_frame == 3662) winning_highlight_active = 1;
        if (winning_frame == 4011) winning_highlight_active = 0;
    } else if (winning_flags & 0x78) {
        winning_input_enabled = 1;
        if (winning_frame == 15) fade_begin(1, 244, winning_disp_event_manager);
        if (winning_frame == 3292) fade_begin(0, 12, winning_disp_event_manager);
        if (winning_frame == 3304 && !(winning_flags & 0x40)) {
            winning_run_free_cars();
            camera_set_type(4, 0);
        }
        if (winning_frame == 3307) {
            if (winning_flags & 0x40) {
                winning_go_next();
                return;
            }
            if (load_is_busy() == 0 && !(winning_flags & 0x40)) winning_load_other_robs();
            camera_set_type(4, 0);
            fade_begin(1, 15, winning_disp_event_manager);
            winning_activate_robs();
            bg_win_gx_hide_all();
            bg_win_gx_show_podium();
            bg_win_gx_show_ground();
            winning_winner_robs_visible = 1;
        }
        if (winning_frame == 4680) bg_win_gx_hide_podium_spot();
        if (winning_frame == winning_timeline.thanks_frame) {
            result = winning_result->player;
            if (result.rank == 0 && winning_has_custom_machine == 0 && !(winning_flags & 0x20000000)) {
                winning_long_exit_fade = 1;
                winning_begin_exit();
            } else {
                winning_thanks_phase = 1;
            }
        }
        if (winning_thanks_phase >= 1) {
            /* Retail reads this phase counter as signed with lha. */
            free_camera_get()->roll += 2;
            if (free_camera_is_control_enabled()) {
                live_camera_get()->roll += 2;
            }
                fade = winning_clamp(1.0f - (winning_timeline.thanks_frame + 30 - winning_frame) / 30.0f, 0.0f, 1.0f);
            if (winning_frame >= winning_timeline.unlock_notice_frame && (winning_diamond_cup_unlocked || winning_master_class_unlocked)) {
                fade = winning_clamp((winning_timeline.unlock_notice_frame + 30 - winning_frame) / 30.0f, 0.0f, 1.0f);
            }
            winning_thanks_light_scale += 0.01 * (2.0f - winning_thanks_light_scale);
            packet = sprite_default_packet;
            packet.x = 320.0f;
            packet.y = 240.0f;
            packet.z = 20.0f;
            packet.image = 0x8C04;
            packet.flags = 0xA;
            packet.alpha = fade;
            SprToBuf(&packet);

            packet.image = 0x8C06;
            packet.z = 10.0f;
            if (winning_frame > winning_timeline.thanks_frame + 20) {
                packet.scale_x = 2.0f * winning_thanks_light_scale;
                packet.scale_y = packet.scale_x;
                if (packet.scale_y > 2.0f) {
                    packet.scale_y = winning_clamp(2.0f - (packet.scale_x - 2.0f), 0.0f, 2.0f);
                }
            } else {
                packet.scale_x = 0.0f;
                packet.scale_y = 0.0f;
            }
            packet.alpha = packet.scale_y / 2.0f;
            SprToBuf(&packet);

            packet.z = 30.0f;
            packet.image = 0x8C06;
            {
                static const GXColor gold = {0xFF, 0xC8, 0x00, 0xFF};
                packet.color = gold;
            }
            if (winning_frame > winning_timeline.thanks_frame + 20) {
                packet.scale_x = 3.0f * winning_thanks_light_scale;
                packet.scale_y = packet.scale_x;
                if (packet.scale_y > 3.0f) {
                    packet.scale_y = winning_clamp(3.0f - (packet.scale_x - 3.0f), 0.0f, 3.0f);
                }
            } else {
                packet.scale_x = 0.0f;
                packet.scale_y = 0.0f;
            }
            packet.alpha = packet.scale_y / 3.0f;
            SprToBuf(&packet);
            if (winning_frame == winning_timeline.thanks_frame + 60) {
                ADXT_SetOutVol(sound_streams->voice, 0);
                SndSendSystemCommand(VERSION_SELECT(3, 1, 3), 0xA0100000, 0x7F);
                sound_se_play(0xA91A0600);
            }
        } else {
            winning_thanks_light_scale = 0.0f;
        }
        if (winning_frame == winning_timeline.unlock_notice_frame + 40 && (winning_diamond_cup_unlocked || winning_master_class_unlocked)) {
            sound_se_play(0xA91A0700);
        }
        if (winning_frame >= winning_timeline.unlock_notice_frame && winning_diamond_cup_unlocked) {
            message_shown = game_prize_message.active;
            if (winning_frame >= winning_timeline.unlock_notice_shown_frame) {
                winning_unlock_message_pending = 0;
            } else {
                winning_diamond_cup_notice_alpha = winning_clamp(1.0f - (winning_timeline.unlock_notice_frame + 30 - winning_frame) / 30.0f, 0.0f, 1.0f);
            }
            if (message_shown) {
                winning_diamond_cup_notice_alpha = winning_clamp(winning_diamond_cup_notice_alpha - 0.04f, 0.0f, 1.0f);
            }
            winning_draw_diamond_cup_unlocked(winning_diamond_cup_notice_alpha);
        }
        if (winning_frame >= winning_timeline.unlock_notice_frame && winning_master_class_unlocked && !winning_diamond_cup_unlocked) {
            message_shown = game_prize_message.active;
            if (winning_frame >= winning_timeline.unlock_notice_shown_frame) {
                winning_unlock_message_pending = 0;
            } else {
                winning_master_class_notice_alpha = winning_clamp(1.0f - (winning_timeline.unlock_notice_frame + 30 - winning_frame) / 30.0f, 0.0f, 1.0f);
            }
            if (message_shown) {
                winning_master_class_notice_alpha = winning_clamp(winning_master_class_notice_alpha - 0.04f, 0.0f, 1.0f);
            }
            winning_draw_master_class_unlocked(winning_master_class_notice_alpha);
        }
        if (winning_frame == winning_timeline.exit_at) {
            winning_thanks_phase = 4;
            winning_long_exit_fade = 1;
            winning_begin_exit();
        }
        if (winning_frame == 3517) winning_highlight_active = 1;
        if (winning_frame == 3866) winning_highlight_active = 0;
    } else if (winning_flags & 0x80) {
        bg_win_gx_hide_all();
        bg_win_gx_show_podium();
        bg_win_gx_show_ground();
        winning_activate_robs();
        winning_winner_robs_visible = 1;
    }
    if (winning_frame < 18000) {
        ++winning_frame;
    }
}
/* fzgx:end winning_run_update */

/* fzgx:begin winning_winning_init */
void winning_winning_init(void) {
    if ((winning_flags & 0x78) == 0) {
        fade_begin(1, 30, winning_disp_event_manager);
    } else {
        fade_begin(0, 0, winning_disp_event_manager);
    }
    winning_init(winning_calc_event_manager, winning_disp_event_manager);
    if (winning_flags & 1) {
        winning_run_init();
    }
}
/* fzgx:end winning_winning_init */

/* fzgx:begin winning_winning_main */
void winning_winning_main(void) {
    s32 message_shown;
    s32 pressed;

    if (winning_flags & 1) {
        winning_run_update();
    }
    if ((((pad_buttons[game_menu_ports[0]].pressed.buttons >> 8) & 1) || ((pad_buttons[game_menu_ports[0]].pressed.buttons >> 12) & 1)) &&
        memcard_get_busy_slots() == 0 && winning_input_enabled != 0 || winning_prize_message_started != 0) {
        winning_begin_exit();
    }
    message_shown = game_prize_message.active;
    if (message_shown != 0) {
        pressed = (pad_buttons[game_menu_ports[0]].pressed.buttons >> 8) & 1;
        if (game_prize_message.active != 0 && pressed != 0 &&
            game_prize_message.timer >= 15 && game_prize_message.timer <= 120) {
            game_prize_message.timer = 120;
        }
    }
}
/* fzgx:end winning_winning_main */

/* fzgx:begin winning_winning_exit */
void winning_winning_exit(void) {
    winning_exit(winning_calc_event_manager, winning_disp_event_manager);
    if (winning_flags & 1) {
        free_camera_enable_control();
    }
}
/* fzgx:end winning_winning_exit */

/* fzgx:begin winning_init */
void winning_init(TaskManager *calc_manager, TaskManager *disp_manager) {
    winning_cleared_u32 = 0;
    winning_debug_entry_index = 0;
    winning_debug_cursor = 0;
    winning_debug_color_index = 0;
    winning_has_custom_machine = 0;
    sound_scene_begin();
    scene_models_load_effects();
    winning_scene_calc_event_manager = calc_manager;
    winning_scene_disp_event_manager = disp_manager;
    winning_load_winner_robs();
    if (!(winning_flags & 0x80)) {
        winning_preload_other_robs();
    }
    winning_light_buffer = alloc_from_heap(__OSCurrHeap, light_calc_buf_size(0x20, 0x20, 0x40), "winning.c", 0x647);
    event_set_manager(calc_manager);
    event_set("WinningCalc", (TaskCallback)WinningCalc, NULL, 5);
    event_set_manager(disp_manager);
    light_init_buf(winning_light_buffer);
    event_set("LightMain", (TaskCallback)LightMain, winning_light_buffer, 3);
    event_set("mot_light_calc", (TaskCallback)mot_light_calc, NULL, 5);
    event_set("WinningDisp", (TaskCallback)WinningDisp, NULL, 10);
    event_set("mot_light_disp", (TaskCallback)mot_light_disp, NULL, 11);
    winning_init_stage();
    {
        Vec3 dir = {0.0f, 0.0f, 200.0f};

        winning_light_base_pos = winning_light_pos = dir;
    }
    winning_light_angle_x = -0x2000;
    winning_light_angle_y = 0x2000;
    mathutil_mtxA_from_identity();
    mathutil_mtxA_rotate_y(winning_light_angle_y);
    mathutil_mtxA_rotate_x(winning_light_angle_x);
    mathutil_mtxA_tf_point(&winning_light_base_pos, &winning_light_pos);
    av_material_set_ambient_color(0.6f, 0.6f, 0.6f);
    if (sound_streams->bgm == NULL) {
        sound_streams->bgm = ADXT_Create(2, sound_streams->bgm_work, sizeof(sound_streams->bgm_work));
    }
    if (sound_streams->voice == NULL) {
        sound_streams->voice = ADXT_Create(2, sound_streams->voice_work, sizeof(sound_streams->voice_work));
    }
    ADXT_AttachAHX(sound_streams->voice, sound_streams->ahx_work, sizeof(sound_streams->ahx_work));
    sound_bgm_play(sound_streams->bgm, 0x35);
    ADXT_Pause(sound_streams->bgm, 1);
    winning_debug_bgm_index = 0;
    ADXT_SetOutVol(sound_streams->bgm, -0x50);
    ADXT_SetOutVol(sound_streams->voice, -0x50);
    camera_set_wide_pers_level(1);
    camera_manager_create(calc_manager, disp_manager);
    if (!(winning_flags & 1)) {
        camera_set_type(4, 0);
    }
    background_start();
    if (!(winning_flags & 0x80)) {
        winning_run_load_cars();
    }
}
/* fzgx:end winning_init */

/* fzgx:begin WinningCalc */
void WinningCalc(void) {
    if (winning_flags & 0x80000000) {
        winning_debug_control();
    }
    winning_update_winner_robs();
    winning_update_stage();
    if (winning_cars_active != 0) {
        winning_run_update_enemy_ctrl();
    }
}
/* fzgx:end WinningCalc */

/* fzgx:begin WinningDisp */
void WinningDisp(void) {
    if (winning_flags & 0x80000000) {
        winning_debug_draw();
    }
    switch (winning_debug_color_index) {
    case 0: {
        GXColor color = {0x00, 0x00, 0x00, 0xFF};
        render_claim_clear_color(color);
        break;
    }
    case 1: {
        GXColor color = {0x40, 0x40, 0x40, 0xFF};
        render_claim_clear_color(color);
        break;
    }
    case 2: {
        GXColor color = {0x40, 0x40, 0x88, 0xFF};
        render_claim_clear_color(color);
        break;
    }
    case 3: {
        GXColor color = {0xAA, 0xAA, 0xAA, 0xFF};
        render_claim_clear_color(color);
        break;
    }
    default: {
        GXColor color = {0xFF, 0x00, 0x00, 0xFF};
        render_claim_clear_color(color);
        break;
    }
    }
    if (winning_cars_active != 0) {
        winning_run_draw_cars();
    }
    if (winning_flags & 0x80) {
        winning_draw_player_tags();
    }
}
/* fzgx:end WinningDisp */

/* fzgx:begin winning_exit */
void winning_exit(TaskManager *calc_manager, TaskManager *disp_manager) {
    load_cancel_all();
    ADXT_Stop(sound_streams->bgm);
    ADXT_Stop(sound_streams->voice);
    sound_scene_end();
    winning_free_winner_robs();
    if (!(winning_flags & 0x80)) {
        winning_free_other_robs();
    }
    winning_exit_stage();
    if (winning_cars_active != 0) {
        winning_run_free_cars();
    }
    if (winning_light_buffer != 0) {
        alloc_free_to_heap(__OSCurrHeap, winning_light_buffer, "winning.c", 0x6E8);
        winning_light_buffer = 0;
    }
    event_set_manager(calc_manager);
    event_exit();
    event_set_manager(disp_manager);
    event_exit();
    scene_models_free_effects();
    camera_manager_destroy();
}
/* fzgx:end winning_exit */

/* fzgx:begin winning_load_winner_rob */
void winning_load_winner_rob(s16 id, s16 slot, s16 index, u32 lod_mask) {
    u32 color;
    Rob *rob;
    s32 bit;

    bit = 31 - PPC_CNTLZW(winning_result->entries[index].color);
    switch (bit & 3) {
    case 0:
        color = 0x80000000;
        break;
    case 1:
        color = 0x40000000;
        break;
    case 2:
        color = 0x20000000;
        break;
    case 3:
        color = 0x10000000;
        break;
    default:
        color = 0x80000000;
        break;
    }
    winning_winner_robs[slot] = alloc_zeroed_from_heap(__OSCurrHeap, sizeof(Rob), "winning.c", 0x719);
    rob = winning_winner_robs[slot];
    if (lod_mask == 0x30000000 || lod_mask == 0x30000000) {
        if (winning_flags & 0x80) {
            rob_load_without_arc(rob, id, lod_mask, color);
        } else {
            rob_load(rob, id, lod_mask, color);
        }
    } else {
        rob_load(rob, id, lod_mask, color);
    }
    rob_set_motion_by_name(rob, &rob->slots[ROB_BODY], winning_place_motion_names[index]);
    rob->flags |= 0xC0000000U;
    rob->winner = index;
    event_set_manager(winning_scene_calc_event_manager);
    event_set("RobExec", (TaskCallback)RobExec, rob, 10);
    event_set("set_winner_rank", (TaskCallback)set_winner_rank, rob, 11);
    event_set_manager(winning_scene_disp_event_manager);
    event_set("RobDispClip", (TaskCallback)RobDispClip, rob, 10);
}
/* fzgx:end winning_load_winner_rob */

/* fzgx:begin winning_update_winner_rob */
void winning_update_winner_rob(Rob *rob) {
    u32 color;
    s32 bit;

    switch (rob->character) {
    case 33:
    case 42:
    case 43:
        if (winning_highlight_active != 0 && rob->winner == winning_highlight_place) {
            rob->lod = 2;
        } else {
            rob->lod = 3;
        }
        break;
    case 21:
    case 41:
        if (winning_highlight_active != 0 && rob->winner == winning_highlight_place) {
            rob->lod = 2;
        } else {
            rob->lod = 3;
        }
        break;
    default:
        if ((winning_flags & 0x04000000) && !(winning_flags & 0x80)) {
            if (winning_highlight_active != 0 && rob->winner == winning_highlight_place) {
                rob->lod = 1;
            } else {
                rob->lod = 2;
            }
        } else {
            rob->lod = 1;
        }
        break;
    }
    if (winning_winner_robs_visible != 0) {
        rob->flags &= ~0x20000000;
    } else {
        rob->flags |= 0x20000000;
    }
    bit = 31 - PPC_CNTLZW(winning_result->entries[rob->winner].color);
    switch (bit & 3) {
    case 0:
        color = 0;
        break;
    case 1:
        color = 1;
        break;
    case 2:
        color = 2;
        break;
    case 3:
        color = 3;
        break;
    default:
        color = 0;
        break;
    }
    if (rob->color != color) {
        rob_set_color(rob, color);
    }
}
/* fzgx:end winning_update_winner_rob */

/* fzgx:begin set_winner_rank */
void set_winner_rank(Rob *rob) {
    StageInfo *info = (StageInfo *)current_background.work;

    switch (rob->winner) {
    case 0:
        rob->pos = info->first_place_pos;
        break;
    case 1:
        rob->pos = info->second_place_pos;
        break;
    case 2:
        rob->pos = info->third_place_pos;
        break;
    default:
        rob->pos = info->third_place_pos;
        rob->pos.x -= 1.0f;
        rob->pos.y -= 0.5f;
        break;
    }
    if (winning_flags & 0x80) {
        switch (winning_result->player_count) {
        case 4:
            switch (rob->winner) {
            case 0:
                rob->pos.x = 1.0f + info->first_place_pos.x;
                rob->pos.y = 0.5f + info->first_place_pos.y;
                rob->pos.z = 1.5f + info->first_place_pos.z;
                break;
            case 1:
                rob->pos.x = 1.0f + info->second_place_pos.x;
                rob->pos.y = 0.5f + info->second_place_pos.y;
                rob->pos.z = 1.5f + info->second_place_pos.z;
                break;
            case 2:
                rob->pos.x = 1.0f + info->third_place_pos.x;
                rob->pos.y = 0.5f + info->third_place_pos.y;
                rob->pos.z = 1.5f + info->third_place_pos.z;
                break;
            default:
                rob->pos.x = -0.9f + info->third_place_pos.x;
                rob->pos.y = info->third_place_pos.y;
                rob->pos.z = 1.5f + info->third_place_pos.z;
                break;
            }
            break;
        case 3:
            rob->pos.z += 1.5f;
            break;
        case 2:

            switch (rob->winner) {
            case 0:
                rob->pos.x = 1.0f + info->first_place_pos.x;
                rob->pos.y = info->first_place_pos.y;
                rob->pos.z = 1.5f + info->first_place_pos.z;
                break;
            case 1:
                rob->pos.x = 1.0f + info->third_place_pos.x;
                rob->pos.y = info->third_place_pos.y;
                rob->pos.z = 1.5f + info->third_place_pos.z;
                break;
            }
            info->third_place_object->pos = (Vec3){0.0f, 0.0f, 0.0f};
            break;
        }
        info->place_objects[rob->winner]->pos = rob->pos;
    }
    rob->scale = 1.0f;
    winning_update_winner_rob(rob);
    if (rob->character == 1) {
        rob->flags |= 0x20000000;
    }
}
/* fzgx:end set_winner_rank */

/* fzgx:begin winning_load_winner_robs */
void winning_load_winner_robs(void) {
    RaceResultEntry *racers;
    s16 i;
    s16 k;

    winning_winner_robs_visible = 1;
    winning_highlight_active = 1;
    winning_unread_winner_robs_loaded = 1;
    winning_spade_count = 0;
    racers = winning_result->entries;
    for (i = 0; i < 12; i++) {
        winning_winner_robs[i] = NULL;
    }
    for (i = 0; i < winning_winner_count; i++) {
        s16 c = racers[i].type;

        if (c >= 41) {
            // Wide codes collapse to one representative byte.
            c = racers[i].machine->car;
        }
        if (c == 34) {
            winning_spade_count++;
        }
    }
    for (i = 0; i < winning_winner_count; i++) {
        s16 c = racers[i].type;

        if (c >= 41) {
            c = racers[i].machine->car;
        }
        switch (sels_get_partner_num(c)) {
        case 2:
            k = winning_winner_count + i * 2;
            winning_load_winner_rob(c, i, i, 0x30000000);
            winning_load_winner_rob(sels_get_partner_chara_id(c, 0), k, i, 0x30000000);
            winning_load_winner_rob(sels_get_partner_chara_id(c, 1), k + 1, i, 0x30000000);
            break;
        case 1:
            k = winning_winner_count + i * 2;
            winning_load_winner_rob(c, i, i, 0x30000000);
            winning_load_winner_rob(sels_get_partner_chara_id(c, 0), k, i, 0x30000000);
            break;
        case 0:
            winning_load_winner_rob(c, i, i, 0x60000000);
            break;
        }
    }
}
/* fzgx:end winning_load_winner_robs */

/* fzgx:begin winning_update_winner_robs */
// winning_update_winner_robs: empty in retail (single blr).
void winning_update_winner_robs(void) {
}
/* fzgx:end winning_update_winner_robs */

/* fzgx:begin winning_free_winner_robs */
void winning_free_winner_robs(void) {
    s32 i;

    for (i = 0; i < 12; i++) {
        if (winning_winner_robs[i] != NULL) {
            rob_free(winning_winner_robs[i]);
            alloc_free_to_heap(__OSCurrHeap, winning_winner_robs[i], "winning.c", 0x8CF);
            winning_winner_robs[i] = NULL;
        }
    }
}
/* fzgx:end winning_free_winner_robs */

/* fzgx:begin winning_draw_player_tags */
void winning_draw_player_tags(void) {
#if VERSION == VERSION_JPN
    s16 table[4] = {0x33, 0x34, 0x35, 0x36};
#else
    s16 table[4] = {0, 3, 4, 6};
#endif
    Vec3 pos = {0.0f, 1.0f, 0.0f};
    f32 mtx[3][4];
    f32 scale;
    s16 i;
    SkeletonJoint *joints;

    scale = get_perspective_tan();
    for (i = 0; i < winning_winner_count; i++) {
        joints = winning_winner_robs[i]->slots[ROB_BODY].skeleton->joints;
        mathutil_mtxA_from_translate(&winning_winner_robs[i]->pos);
        mathutil_mtxA_mult_right(joints[1].mtx);
        mathutil_mtxA_to_mtx(mtx);
        check_draw_marker_tag(mtx, &pos, 0, effect_models->entries[table[winning_result->order[i]]].model, 0, 0, 1, scale);
    }
}
/* fzgx:end winning_draw_player_tags */

/* fzgx:begin winning_preload_other_robs */
void winning_preload_other_robs(void) {
    RaceResultEntry *racers;
    s16 c;
    s16 i;
    u8 bonus;
    s16 j;

    winning_other_rob_index = winning_other_rob_place = 0;
    racers = winning_result->entries;
    winning_other_robs_have_trio = 0;
    for (i = 0; i < 29; i++) {
        winning_other_robs[i] = NULL;
    }
    bonus = 0;
    for (i = 0; i < winning_winner_count; i++) {
        switch (racers[i].car) {
        case 19:
            bonus += 3;
            break;
        case 30:
            bonus += 1;
            break;
        case 34:
            if (i == 0) {
                bonus += 6;
            } else {
                bonus += 3;
            }
            break;
        case 40:
            bonus += 1;
            break;
        case 16:
            bonus += 2;
            break;
        }
    }
    winning_other_rob_count = 26 - bonus;
    for (j = 0; j < winning_other_rob_count; j++) {
        c = racers[j + winning_winner_count].car;
        if (c >= 41) {
            c = racers[j + winning_winner_count].machine->car;
        }
        switch (sels_get_partner_num(c)) {
        case 2:
            winning_other_robs_have_trio = 1;
            rob_preload(c, 0x10000000, 0x80000000);
            rob_preload(sels_get_partner_chara_id(c, 0), 0x10000000, 0x80000000);
            rob_preload(sels_get_partner_chara_id(c, 1), 0x10000000, 0x80000000);
            break;
        case 1:
            rob_preload(c, 0x10000000, 0x80000000);
            rob_preload(sels_get_partner_chara_id(c, 0), 0x10000000, 0x80000000);
            break;
        case 0:
            rob_preload(c, 0x10000000, 0x80000000);
            break;
        }
    }
}
/* fzgx:end winning_preload_other_robs */

/* fzgx:begin winning_load_other_robs */
void winning_load_other_robs(void) {
    RaceResultEntry *racers;
    s32 i;
    s16 id;

    racers = winning_result->entries;
    for (i = 0; i < winning_other_rob_count; i++) {
        id = racers[i + winning_winner_count].car;
        if (id >= 41) {
            id = racers[i + winning_winner_count].machine->car;
        }
        winning_load_other_rob(id);
    }
}
/* fzgx:end winning_load_other_robs */

/* fzgx:begin set_other_rob_pos */
/* Places a pilot in one of four rows by its number, with two exceptions, then turns the place by the stage's matrix.
 * F-Zero AX (disc GFZJ8P Rev C, fzD.winning.rel, address 90002d00) sets each place with a call of vec_set_xyz, and
 * GX has the same constants. */
void set_other_rob_pos(Rob *rob) {
    s16 n = rob->winner;
    StageInfo *info = (StageInfo *)current_background.work;

    if (n < 8) {
        vec_set_xyz(&rob->pos, -1.5f + 0.5f * n, 0.0f, 0.0f);
    } else if (n < 17) {
        vec_set_xyz(&rob->pos, -2.25f + 0.5f * (n - 8), 0.0f, 0.5f);
    } else if (n < 26) {
        vec_set_xyz(&rob->pos, -2.0f + 0.5f * (n - 17), 0.0f, 1.0f);
    } else {
        vec_set_xyz(&rob->pos, -2.25f + 0.5f * (n - 26), 0.2f, 1.5f);
    }
    if (rob->character == 33 || rob->character == 42 || rob->character == 43) {
        vec_set_xyz(&rob->pos, -2.2f, 0.0f, -0.2f);
    }
    if (n == 26 && winning_other_robs_have_trio == 0) {
        vec_set_xyz(&rob->pos, -2.0f, 0.0f, 0.0f);
    }
    mathutil_mtxA_from_translate(info->other_robs_pos);
    mathutil_mtxA_tf_point(&rob->pos, &rob->pos);
    rob->scale = 1.0f;
}
/* fzgx:end set_other_rob_pos */

/* fzgx:begin winning_load_other_rob */
static inline void winning_rob_create(s16 id) {
    Rob *rob;

    winning_other_robs[winning_other_rob_index] = alloc_zeroed_from_heap(__OSCurrHeap, sizeof(Rob), "winning.c", 0x993);
    rob = winning_other_robs[winning_other_rob_index];
    rob_load_without_arc(rob, id, 0x10000000, 0x80000000);
    rob_set_motion_by_name(rob, &rob->slots[ROB_BODY], "WIN_WAIT");
    rob->flags |= 0xC0000000U;
    rob->winner = winning_other_rob_place;
    event_set_manager(winning_scene_calc_event_manager);
    event_set("RobExec", (TaskCallback)RobExec, rob, 10);
    event_set("set_other_rob_pos", (TaskCallback)set_other_rob_pos, rob, 11);
    event_set_manager(winning_scene_disp_event_manager);
    event_set("RobDispClip", (TaskCallback)RobDispClip, rob, 10);
}

void winning_load_other_rob(s32 car) {
    s16 id = car;

    switch (sels_get_partner_num(id)) {
    case 2:
        winning_rob_create(id);
        winning_other_rob_index++;
        winning_rob_create(sels_get_partner_chara_id(id, 0));
        winning_other_rob_index++;
        winning_rob_create(sels_get_partner_chara_id(id, 1));
        winning_other_rob_index++;
        break;
    case 1:
        winning_rob_create(id);
        winning_other_rob_index++;
        winning_rob_create(sels_get_partner_chara_id(id, 0));
        winning_other_rob_index++;
        winning_other_rob_place++;
        break;
    case 0:
        winning_rob_create(id);
        winning_other_rob_index++;
        winning_other_rob_place++;
        break;
    }
}
/* fzgx:end winning_load_other_rob */

/* fzgx:begin winning_free_other_robs */
void winning_free_other_robs(void) {
    s16 i;

    load_cancel_all();
    for (i = 0; i < 29; i++) {
        if (winning_other_robs[i] != NULL) {
            rob_free(winning_other_robs[i]);
            alloc_free_to_heap(__OSCurrHeap, winning_other_robs[i], "winning.c", 0x9DA);
            winning_other_robs[i] = NULL;
        }
    }
}
/* fzgx:end winning_free_other_robs */

/* fzgx:begin winning_activate_robs */
void winning_activate_robs(void) {
    Rob **p;
    Rob *rob;
    s16 i;

    winning_flags |= 0x04000000;
    p = winning_winner_robs;
    for (i = 0; i < 12; i++) {
        rob = *p;
        if (rob != NULL) {
            rob->flags &= 0x3FFFFFFF;
        }
        p++;
    }
    p = winning_other_robs;
    for (i = 0; i < 29; i++) {
        rob = *p;
        if (rob != NULL) {
            rob->flags &= 0x3FFFFFFF;
        }
        p++;
    }
}
/* fzgx:end winning_activate_robs */

/* fzgx:begin winning_init_stage */
void winning_init_stage(void) {
    event_set_manager(winning_scene_calc_event_manager);
    event_set("StageCalc", (TaskCallback)StageCalc, NULL, 21);
    event_set("BackGroundCalc", (TaskCallback)BackGroundCalc, NULL, 23);
    event_set_manager(winning_scene_disp_event_manager);
    event_set("FogMain", (TaskCallback)FogMain, NULL, 4);
    event_set("FogOff", (TaskCallback)FogOff, NULL, 29);
    event_set("StageDisp", (TaskCallback)StageDisp, NULL, 7);
    event_set("BackGroundDisp", (TaskCallback)BackGroundDisp, NULL, 10);
    FogOff();
    stage_load(50);
}
/* fzgx:end winning_init_stage */

/* fzgx:begin winning_update_stage */
// winning_update_stage: empty in retail (single blr).
void winning_update_stage(void) {
}
/* fzgx:end winning_update_stage */

/* fzgx:begin winning_exit_stage */
void winning_exit_stage(void) {
    stage_unload();
    FogOff();
}
/* fzgx:end winning_exit_stage */

/* fzgx:begin winning_run_load_cars */
/* LOST CODE (docs/LOST_CODE.md): the function that used 9.0 and 1.04 is gone. Nothing shows what it did.
   STRIPPED-FUNCTION STAND-IN, not original code (replaces the earlier layout primer
   fzgx_pool_prime_suffix). Retail has 9.0f at .rodata 0xFC and 1.04f at 0x100 here, before the
   literals of winning_run_load_cars. No retail code reads 9.0f, and winning_draw_results reads 1.04f again (a
   deduplicated literal). No function with a retail inlined copy makes these two words.
   Dead-stripped by the link (config/GFZE01/winning/strip_allow.txt). */
static void winning_stripped_suffix(f32 *f) {
    f[0] = 9.0f;
    f[1] = 1.04f;
}

/* REVIEW NOTE: the three vec_set_xyz calls are inferred. AX's version of this function (fzD.winning.rel, address
 * 90003534) does not set this vector. In GX they are what keeps the zero in its own register in each case; with
 * three plain stores 38 rows differ. The first two locals are set in one statement because, set one after the other,
 * two loads at the start change places (6 rows). */
void winning_run_load_cars(void) {
    CarEntry *entry;
    RaceResultEntry *racer;
    RaceResult *win;
    RaceResultEntry *racers;
    s16 i;
    WinCpuDriver *cpu_driver;
    RaceCar *rcar;
    WinCar *car;
    s16 j;
    MachineParameterRecord *preset;
    s16 slot;
    s32 bit;
    MachineRecord *machine;
    CarEntry entries[3];
    MachineParameterRecord param;

    racers = (win = winning_result)->entries;
    winning_cars_active = 1;
    winning_car_calc_event_manager = alloc_from_heap(__OSCurrHeap, TASK_MANAGER_SIZE(0x80), "winning.c", 0xA4E);
    winning_car_disp_event_manager = alloc_from_heap(__OSCurrHeap, TASK_MANAGER_SIZE(0x80), "winning.c", 0xA4F);
    event_init(winning_car_calc_event_manager, 128);
    event_init(winning_car_disp_event_manager, 128);
    burner_init();
    event_set_manager(winning_car_calc_event_manager);
    event_set("Burner", (TaskCallback)Burner, NULL, 10);
    event_set_manager(winning_car_disp_event_manager);
    event_set("BurnerDisp", (TaskCallback)BurnerDisp, NULL, 21);
    effect_init();
    winning_car_event_params = alloc_zeroed_from_heap(__OSCurrHeap, 0x14B8, "winning.c", 0xA66);
    *winning_car_event_params |= 0x20C040;

    racer = racers;
    entry = entries;
    for (i = 0; i < winning_car_count; i++) {
        car_init_load_entry(racer->car, entry);
        if (winning_flags & 0x40) {
            slot = win->player.rank;
        } else {
            slot = i;
        }
        entry->index = i;
        entry->id = racers[slot].car;
        entry->color = racers[slot].color;
        bit = 31 - PPC_CNTLZW(entry->color);
        switch (bit & 3) {
        case 0:
            entry->color = 0x10;
            break;
        case 1:
            entry->color = 0x20;
            break;
        case 2:
            entry->color = 0x40;
            break;
        case 3:
            entry->color = 0x80;
            break;
        default:
            entry->color = 0x10;
            break;
        }
        entry->lod_mask = 2;
        if (entry->id >= 41) {
            machine = racers[slot].machine;
            if (machine != NULL && (machine->flags & 0x80000000)) {
                mem_util_set(entry->parts, 0, 16);
                if (machine->flags & 0x40000000) {
                    winning_has_custom_machine = 1;
                    if (slot == 0) {
                        if (game_progress_is_diamond_cup_new()) {
                            winning_diamond_cup_unlocked = 1;
                            winning_unlock_message_pending = 1;
                            game_progress_clear_diamond_cup_new();
                        }
                        if (game_progress_is_master_class_new()) {
                            winning_master_class_unlocked = 1;
                            winning_unlock_message_pending = 1;
                            game_progress_clear_master_class_new();
                        }
                    }
                    entry->flags |= 0x4000000;
                    entry->parts[0] = machine->parts[0].id;
                    entry->parts[1] = machine->parts[1].id;
                    entry->parts[2] = machine->parts[2].id;
                } else {
                    entry->id = machine->car;
                }
                entry->parts_lod_mask = entry->lod_mask;
            }
        }
        entry++;
        racer++;
    }

    car_set_port_and_camera_slot(0, -1, 0);
    winning_run_cars = car_init_bodies(winning_car_calc_event_manager, winning_car_disp_event_manager, entries, winning_car_count);
    car_init_models(winning_car_calc_event_manager, winning_car_disp_event_manager, entries, winning_car_count, 1);
    car_create_update_event(winning_car_event_params, winning_car_calc_event_manager, NULL);
    if (!(winning_flags & 1)) {
        car_place_on_start_grid_at_speed(1000.0f);
    } else if (winning_flags & 0x78) {
        car_place_on_start_grid_at_speed(0.0f);
    } else {
        car_place_on_start_grid_at_speed(0.0f);
        car_clear_all_start_hold();
    }
    enemy_ctrl_init(car_get_body(0));
    event_set_manager(winning_car_calc_event_manager);
    event_set("EnemyTotalControlMain", EnemyTotalControlMain, car_get_body(0), 2);
    event_set_level_skip_mask(0);
    car_reset_cpu_drivers();
    if (winning_flags & 0x40000000) {
        enemy_ctrl_set_enabled(1);
    }

    preset = &machine_parameters.entries[6];
    for (car = winning_run_cars, j = 0; j < winning_car_count; j++, car++) {
        cpu_driver = car->cpu_driver;
        rcar = car_get_data(j);
        rcar->lod = 1;
        if (!(winning_flags & 0x78)) {
            cpu_driver->accel = 0.0f;
        }
        rcar->flags |= 0x40000;
        cpu_driver->flags |= 2;
        switch (j) {
        case 0:
            cpu_driver->mode = 0x22;
            car->pos_x = 0.0f;
            car->pos_z = 1.0f;
            vec_set_xyz(&car->momentum_x, 0.0f, 0.0f, 0.0f);
            break;
        case 1:
            cpu_driver->mode = 0x23;
            car->pos_x = 4.0f;
            car->pos_z = 5.0f;
            vec_set_xyz(&car->momentum_x, 0.0f, 0.0f, 0.0f);
            break;
        case 2:
            cpu_driver->mode = 0x24;
            car->pos_x = -4.0f;
            car->pos_z = 5.0f;
            vec_set_xyz(&car->momentum_x, 0.0f, 0.0f, 0.0f);
            break;
        }
        mem_util_copy(&param, preset, sizeof(MachineParameterRecord));
        car_phys_set_params(car, &param);
        car->grip_limit = 200.0f;
    }
}
/* fzgx:end winning_run_load_cars */

/* fzgx:begin winning_run_update_enemy_ctrl */
void winning_run_update_enemy_ctrl(void) {
    if (winning_flags & 0x40000000) {
        enemy_ctrl_set_enabled(1);
    } else {
        enemy_ctrl_set_enabled(0);
    }
}
/* fzgx:end winning_run_update_enemy_ctrl */

/* fzgx:begin winning_run_draw_cars */
// winning_run_draw_cars: empty in retail (single blr).
void winning_run_draw_cars(void) {
}
/* fzgx:end winning_run_draw_cars */

/* fzgx:begin winning_run_free_cars */
void winning_run_free_cars(void) {
    car_exit();
    burner_exit();
    effect_exit();
    enemy_ctrl_free();
    enemy_ctrl_set_enabled(0);
    alloc_free_to_heap(__OSCurrHeap, winning_car_event_params, "winning.c", 0xB21);
    event_set_manager(winning_car_calc_event_manager);
    event_exit();
    event_set_manager(winning_car_disp_event_manager);
    event_exit();
    alloc_free_to_heap(__OSCurrHeap, winning_car_calc_event_manager, "winning.c", 0xB26);
    alloc_free_to_heap(__OSCurrHeap, winning_car_disp_event_manager, "winning.c", 0xB27);
    winning_cars_active = 0;
}
/* fzgx:end winning_run_free_cars */

/* fzgx:begin winning_debug_control */
void winning_debug_control(void) {
    CameraState *camera;
    s32 dir;

    camera = free_camera_get();

    if (PAD_BIT(pad_any_buttons.repeat.buttons, 3)) {
        dir = -1;
    } else if (PAD_BIT(pad_any_buttons.repeat.buttons, 2)) {
        dir = 1;
    } else {
        dir = 0;
    }

    winning_debug_cursor = (winning_debug_cursor + dir + (winning_winner_count + 3)) % (winning_winner_count + 3);
    winning_debug_entry_index = winning_debug_cursor < 0 ? 0 : (winning_debug_cursor > winning_winner_count - 1 ? winning_winner_count - 1 : winning_debug_cursor);

    if (!PAD_BIT(pad_any_buttons.held.buttons, 11)) {
        if (PAD_BIT(pad_any_buttons.repeat.buttons, 0)) {
            dir = -1;
        } else if (PAD_BIT(pad_any_buttons.repeat.buttons, 1)) {
            dir = 1;
        } else {
            dir = 0;
        }
    } else {
        dir = 0;
    }

    if (dir != 0) {
        switch (winning_debug_cursor - winning_winner_count) {
        case 0:
            winning_debug_color_index = (winning_debug_color_index + dir + 4) % 4;
            break;
        case 1:
            camera->pers += dir;
            if (camera->pers > 55.0f) {
                camera->pers = 55.0f;
            }
            if (camera->pers < 30.0f) {
                camera->pers = 30.0f;
            }
            break;
        case 2:
            winning_debug_bgm_index += dir;
            switch (winning_debug_bgm_index % 3) {
            case 0:
                sound_bgm_play(sound_streams->bgm, 0x11);
                break;
            case 1:
                sound_bgm_play(sound_streams->bgm, 0x35);
                break;
            default:
                sound_bgm_play(sound_streams->bgm, 0x42);
                break;
            }
            break;
        }
    }
}
/* fzgx:end winning_debug_control */

/* fzgx:begin winning_debug_draw */
#include "rel/main_rel/car_name.h"
void winning_debug_draw(void) {
    char name[32];
    GXColor colors[3] = {
        {0x00, 0xFF, 0x00, 0xFF},
        {0x80, 0x80, 0x80, 0xFF},
        {0xFF, 0xFF, 0xFF, 0xFF},
    };
    GXColor current;
    GXColor color;
    CameraState *camera;
    s32 i;

    camera = free_camera_get();
    font_reset();
    font_set_z(2.0f);
    font_set_scale(0.5f, 0.5f);
    font_enable_shadow();
    font_set_pos(10.0f, 40.0f);
    for (i = 0; i < winning_winner_count + 3; i++) {
        if (i == winning_debug_cursor) {
            current = colors[0];
            font_set_color(current);
        } else {
            color = colors[2];
            font_set_color(color);
        }

        if (i < winning_winner_count) {
            Rob *rob = winning_winner_robs[i];
            char *character = rob_test_chara_names[sels_get_car_chara_id(rob->character)];

            car_get_name(sels_get_chara_car(rob->character), 5, name);
            font_printf("%1d\x88\xCA : %s(%s) \n", i + 1, character, name);
        } else {
            switch (i - winning_winner_count) {
            case 0:
                font_printf("\x94w\x8Ci \x81" "F %s \n", winning_debug_color_names[winning_debug_color_index]);
                break;
            case 1:
                font_printf("\x83p\x81[\x83X: %5.2f\n", camera->pers);
                break;
            case 2:
                switch (winning_debug_bgm_index % 3) {
                case 0:
                    font_print("BGM: \x81\xF4\x95\\\x8F\xB2" "AC");
                    break;
                case 1:
                    font_print("BGM: \x81\xF4\x95\\\x8F\xB2GC \x83" "E\x83" "C\x83j\x83\x93\x83O\x83\x89\x83\x93");
                    break;
                default:
                    font_print("BGM: \x81\xF4\x83t\x83@\x83\x8B\x83R\x83\x93\x82\xCC\x83" "e\x81[\x83}\x81iAC\x83G\x83\x93\x83" "f\x83" "B\x83\x93\x83O\x81j");
                    break;
                }
                break;
            default:
                font_printf("DUMMY\n");
                break;
            }
        }
    }
}
/* fzgx:end winning_debug_draw */

/* fzgx:begin winning_reset_result_page */
void winning_reset_result_page(void) {
    winning_result_page = 0;
}
/* fzgx:end winning_reset_result_page */

/* fzgx:begin winning_draw_results */
#if VERSION == VERSION_JPN
/* Japan has one language, so its tables have no language index. */
#define WINNING_TEXT(table) (table)
ResultRow winning_course_result_rows[7] = {
    {0x006400C8, {0.1f, 0.07f, 0.0f, 700.0f, 0.0f, -1, "MUTECITY", ""}},
    {0xFFFFFFFF, {0.09f, 0.08f, 0.0f, 700.0f, 60.0f, -1, "RANK", "1"}},
    {0xFFFFFFFF, {0.08f, 0.09f, 0.0f, 700.0f, 90.0f, -1, "TIME", "01'59\"980"}},
    {0xFFFFFFFF, {0.075f, 0.1f, 0.0f, 700.0f, 120.0f, -1, "BEST LAP", "00'12\"882"}},
    {0xFFFFFFFF, {0.07f, 0.11f, 0.0f, 700.0f, 150.0f, -1, "MAX SPEED", "1024"}},
    {0xFFFFFFFF, {0.065f, 0.13f, 0.0f, 700.0f, 180.0f, -1, "POINT", "98"}},
    {0xFFFFFFFF, {0.06f, 0.16f, 0.0f, 700.0f, 210.0f, -1, "ATTACK", "NONE"}},
};
ResultRow winning_total_result_rows[4] = {
    {0x006400C8, {0.1f, 0.07f, 0.0f, 700.0f, 0.0f, -1, "RUBY CUP", ""}},
    {0xFFFFFFFF, {0.09f, 0.08f, 0.0f, 700.0f, 60.0f, -1, "TOTAL RANK", "1"}},
    {0xFFFFFFFF, {0.08f, 0.09f, 0.0f, 700.0f, 90.0f, -1, "TOTAL POINT", "230"}},
    {0xFFFFFFFF, {0.06f, 0.16f, 0.0f, 700.0f, 120.0f, -1, "TOTAL ATTACK", "NONE"}},
};
s16 winning_result_page_frames[6] = {700, 1100, 1500, 1900, 2300, 2700};
char *winning_cup_names[6] = {"ALL CUP", "RUBY CUP", "SAPPHIRE CUP", "EMERALD CUP", "DIAMOND CUP", "AX CUP"};
char *winning_class_names[4] = {"NOVICE CLASS", "STANDARD CLASS", "EXPERT CLASS", "MASTER CLASS"};
#else
#define WINNING_TEXT(table) ((table)[main_language])
#if VERSION == VERSION_PAL
ResultRow winning_course_result_rows[6][7] = {
    {
        {0x006400C8, {0.1f, 0.07f, 0.0f, 700.0f, 0.0f, -1, "MUTECITY", ""}},
        {0xFFFFFFFF, {0.09f, 0.08f, 0.0f, 700.0f, 60.0f, -1, "RANK", "1"}},
        {0xFFFFFFFF, {0.08f, 0.09f, 0.0f, 700.0f, 90.0f, -1, "TIME", "01'59\"980"}},
        {0xFFFFFFFF, {0.075f, 0.1f, 0.0f, 700.0f, 120.0f, -1, "BEST LAP", "00'12\"882"}},
        {0xFFFFFFFF, {0.07f, 0.11f, 0.0f, 700.0f, 150.0f, -1, "MAX SPEED", "1024"}},
        {0xFFFFFFFF, {0.065f, 0.13f, 0.0f, 700.0f, 180.0f, -1, "POINTS", "98"}},
        {0xFFFFFFFF, {0.06f, 0.16f, 0.0f, 700.0f, 210.0f, -1, "ATTACK", "NONE"}},
    },
    {
        {0x006400C8, {0.1f, 0.07f, 0.0f, 700.0f, 0.0f, -1, "MUTECITY", ""}},
        {0xFFFFFFFF, {0.09f, 0.08f, 0.0f, 700.0f, 60.0f, -1, "PLATZ", "1"}},
        {0xFFFFFFFF, {0.08f, 0.09f, 0.0f, 700.0f, 90.0f, -1, "ZEIT", "01'59\"980"}},
        {0xFFFFFFFF, {0.075f, 0.1f, 0.0f, 700.0f, 120.0f, -1, "BESTE RUNDE", "00'12\"882"}},
        {0xFFFFFFFF, {0.07f, 0.11f, 0.0f, 700.0f, 150.0f, -1, "MAX. TEMPO", "1024"}},
        {0xFFFFFFFF, {0.065f, 0.13f, 0.0f, 700.0f, 180.0f, -1, "PUNKTE", "98"}},
        {0xFFFFFFFF, {0.06f, 0.16f, 0.0f, 700.0f, 210.0f, -1, "ATTACKEN", "NONE"}},
    },
    {
        {0x006400C8, {0.1f, 0.07f, 0.0f, 700.0f, 0.0f, -1, "MUTECITY", ""}},
        {0xFFFFFFFF, {0.09f, 0.08f, 0.0f, 700.0f, 60.0f, -1, "POSITION", "1"}},
        {0xFFFFFFFF, {0.08f, 0.09f, 0.0f, 700.0f, 90.0f, -1, "TEMPS", "01'59\"980"}},
        {0xFFFFFFFF, {0.075f, 0.1f, 0.0f, 700.0f, 120.0f, -1, "MEILLEUR TOUR", "00'12\"882"}},
        {0xFFFFFFFF, {0.07f, 0.11f, 0.0f, 700.0f, 150.0f, -1, "VITESSE MAX.", "1024"}},
        {0xFFFFFFFF, {0.065f, 0.13f, 0.0f, 700.0f, 180.0f, -1, "POINTS", "98"}},
        {0xFFFFFFFF, {0.06f, 0.16f, 0.0f, 700.0f, 210.0f, -1, "ATTAQUE", "NONE"}},
    },
    {
        {0x006400C8, {0.1f, 0.07f, 0.0f, 700.0f, 0.0f, -1, "MUTECITY", ""}},
        {0xFFFFFFFF, {0.09f, 0.08f, 0.0f, 700.0f, 60.0f, -1, "PUESTO", "1"}},
        {0xFFFFFFFF, {0.08f, 0.09f, 0.0f, 700.0f, 90.0f, -1, "TIEMPO", "01'59\"980"}},
        {0xFFFFFFFF, {0.075f, 0.1f, 0.0f, 700.0f, 120.0f, -1, "MEJOR VUELTA", "00'12\"882"}},
        {0xFFFFFFFF, {0.07f, 0.11f, 0.0f, 700.0f, 150.0f, -1, "VELOCIDAD M\xC1X", "1024"}},
        {0xFFFFFFFF, {0.065f, 0.13f, 0.0f, 700.0f, 180.0f, -1, "PUNTOS", "98"}},
        {0xFFFFFFFF, {0.06f, 0.16f, 0.0f, 700.0f, 210.0f, -1, "ATAQUES", "NONE"}},
    },
    {
        {0x006400C8, {0.1f, 0.07f, 0.0f, 700.0f, 0.0f, -1, "MUTECITY", ""}},
        {0xFFFFFFFF, {0.09f, 0.08f, 0.0f, 700.0f, 60.0f, -1, "POSIZIONE", "1"}},
        {0xFFFFFFFF, {0.08f, 0.09f, 0.0f, 700.0f, 90.0f, -1, "TEMPO", "01'59\"980"}},
        {0xFFFFFFFF, {0.075f, 0.1f, 0.0f, 700.0f, 120.0f, -1, "MIGLIOR GIRO", "00'12\"882"}},
        {0xFFFFFFFF, {0.07f, 0.11f, 0.0f, 700.0f, 150.0f, -1, "VELOCIT\xC0 MAX", "1024"}},
        {0xFFFFFFFF, {0.065f, 0.13f, 0.0f, 700.0f, 180.0f, -1, "PUNTI", "98"}},
        {0xFFFFFFFF, {0.06f, 0.16f, 0.0f, 700.0f, 210.0f, -1, "ATTACCHI", "NONE"}},
    },
    {
        {0x006400C8, {0.1f, 0.07f, 0.0f, 700.0f, 0.0f, -1, "MUTECITY", ""}},
        {0xFFFFFFFF, {0.09f, 0.08f, 0.0f, 700.0f, 60.0f, -1, "RANK", "1"}},
        {0xFFFFFFFF, {0.08f, 0.09f, 0.0f, 700.0f, 90.0f, -1, "TIME", "01'59\"980"}},
        {0xFFFFFFFF, {0.075f, 0.1f, 0.0f, 700.0f, 120.0f, -1, "BEST LAP", "00'12\"882"}},
        {0xFFFFFFFF, {0.07f, 0.11f, 0.0f, 700.0f, 150.0f, -1, "MAX SPEED", "1024"}},
        {0xFFFFFFFF, {0.065f, 0.13f, 0.0f, 700.0f, 180.0f, -1, "POINTS", "98"}},
        {0xFFFFFFFF, {0.06f, 0.16f, 0.0f, 700.0f, 210.0f, -1, "ATTACK", "NONE"}},
    },
};
#else
ResultRow winning_course_result_rows[6][7] = {
    {
        {0x006400C8, {0.1f, 0.07f, 0.0f, 700.0f, 0.0f, -1, "MUTECITY", ""}},
        {0xFFFFFFFF, {0.09f, 0.08f, 0.0f, 700.0f, 60.0f, -1, "RANK", "1"}},
        {0xFFFFFFFF, {0.08f, 0.09f, 0.0f, 700.0f, 90.0f, -1, "TIME", "01'59\"980"}},
        {0xFFFFFFFF, {0.075f, 0.1f, 0.0f, 700.0f, 120.0f, -1, "BEST LAP", "00'12\"882"}},
        {0xFFFFFFFF, {0.07f, 0.11f, 0.0f, 700.0f, 150.0f, -1, "MAX SPEED", "1024"}},
        {0xFFFFFFFF, {0.065f, 0.13f, 0.0f, 700.0f, 180.0f, -1, "POINTS", "98"}},
        {0xFFFFFFFF, {0.06f, 0.16f, 0.0f, 700.0f, 210.0f, -1, "ATTACK", "NONE"}},
    },
    {
        {0x006400C8, {0.1f, 0.07f, 0.0f, 700.0f, 0.0f, -1, "MUTECITY", ""}},
        {0xFFFFFFFF, {0.09f, 0.08f, 0.0f, 700.0f, 60.0f, -1, "RANK", "1"}},
        {0xFFFFFFFF, {0.08f, 0.09f, 0.0f, 700.0f, 90.0f, -1, "TIME", "01'59\"980"}},
        {0xFFFFFFFF, {0.075f, 0.1f, 0.0f, 700.0f, 120.0f, -1, "BEST LAP", "00'12\"882"}},
        {0xFFFFFFFF, {0.07f, 0.11f, 0.0f, 700.0f, 150.0f, -1, "MAX SPEED", "1024"}},
        {0xFFFFFFFF, {0.065f, 0.13f, 0.0f, 700.0f, 180.0f, -1, "POINTS", "98"}},
        {0xFFFFFFFF, {0.06f, 0.16f, 0.0f, 700.0f, 210.0f, -1, "ATTACK", "NONE"}},
    },
    {
        {0x006400C8, {0.1f, 0.07f, 0.0f, 700.0f, 0.0f, -1, "MUTECITY", ""}},
        {0xFFFFFFFF, {0.09f, 0.08f, 0.0f, 700.0f, 60.0f, -1, "RANK", "1"}},
        {0xFFFFFFFF, {0.08f, 0.09f, 0.0f, 700.0f, 90.0f, -1, "TIME", "01'59\"980"}},
        {0xFFFFFFFF, {0.075f, 0.1f, 0.0f, 700.0f, 120.0f, -1, "BEST LAP", "00'12\"882"}},
        {0xFFFFFFFF, {0.07f, 0.11f, 0.0f, 700.0f, 150.0f, -1, "MAX SPEED", "1024"}},
        {0xFFFFFFFF, {0.065f, 0.13f, 0.0f, 700.0f, 180.0f, -1, "POINTS", "98"}},
        {0xFFFFFFFF, {0.06f, 0.16f, 0.0f, 700.0f, 210.0f, -1, "ATTACK", "NONE"}},
    },
    {
        {0x006400C8, {0.1f, 0.07f, 0.0f, 700.0f, 0.0f, -1, "MUTECITY", ""}},
        {0xFFFFFFFF, {0.09f, 0.08f, 0.0f, 700.0f, 60.0f, -1, "RANK", "1"}},
        {0xFFFFFFFF, {0.08f, 0.09f, 0.0f, 700.0f, 90.0f, -1, "TIME", "01'59\"980"}},
        {0xFFFFFFFF, {0.075f, 0.1f, 0.0f, 700.0f, 120.0f, -1, "BEST LAP", "00'12\"882"}},
        {0xFFFFFFFF, {0.07f, 0.11f, 0.0f, 700.0f, 150.0f, -1, "MAX SPEED", "1024"}},
        {0xFFFFFFFF, {0.065f, 0.13f, 0.0f, 700.0f, 180.0f, -1, "POINTS", "98"}},
        {0xFFFFFFFF, {0.06f, 0.16f, 0.0f, 700.0f, 210.0f, -1, "ATTACK", "NONE"}},
    },
    {
        {0x006400C8, {0.1f, 0.07f, 0.0f, 700.0f, 0.0f, -1, "MUTECITY", ""}},
        {0xFFFFFFFF, {0.09f, 0.08f, 0.0f, 700.0f, 60.0f, -1, "RANK", "1"}},
        {0xFFFFFFFF, {0.08f, 0.09f, 0.0f, 700.0f, 90.0f, -1, "TIME", "01'59\"980"}},
        {0xFFFFFFFF, {0.075f, 0.1f, 0.0f, 700.0f, 120.0f, -1, "BEST LAP", "00'12\"882"}},
        {0xFFFFFFFF, {0.07f, 0.11f, 0.0f, 700.0f, 150.0f, -1, "MAX SPEED", "1024"}},
        {0xFFFFFFFF, {0.065f, 0.13f, 0.0f, 700.0f, 180.0f, -1, "POINTS", "98"}},
        {0xFFFFFFFF, {0.06f, 0.16f, 0.0f, 700.0f, 210.0f, -1, "ATTACK", "NONE"}},
    },
    {
        {0x006400C8, {0.1f, 0.07f, 0.0f, 700.0f, 0.0f, -1, "MUTECITY", ""}},
        {0xFFFFFFFF, {0.09f, 0.08f, 0.0f, 700.0f, 60.0f, -1, "RANK", "1"}},
        {0xFFFFFFFF, {0.08f, 0.09f, 0.0f, 700.0f, 90.0f, -1, "TIME", "01'59\"980"}},
        {0xFFFFFFFF, {0.075f, 0.1f, 0.0f, 700.0f, 120.0f, -1, "BEST LAP", "00'12\"882"}},
        {0xFFFFFFFF, {0.07f, 0.11f, 0.0f, 700.0f, 150.0f, -1, "MAX SPEED", "1024"}},
        {0xFFFFFFFF, {0.065f, 0.13f, 0.0f, 700.0f, 180.0f, -1, "POINTS", "98"}},
        {0xFFFFFFFF, {0.06f, 0.16f, 0.0f, 700.0f, 210.0f, -1, "ATTACK", "NONE"}},
    },
};
#endif
#if VERSION == VERSION_PAL
ResultRow winning_total_result_rows[6][4] = {
    {
        {0x006400C8, {0.1f, 0.07f, 0.0f, 700.0f, 0.0f, -1, "RUBY CUP", ""}},
        {0xFFFFFFFF, {0.09f, 0.08f, 0.0f, 700.0f, 60.0f, -1, "TOTAL RANK", "1"}},
        {0xFFFFFFFF, {0.08f, 0.09f, 0.0f, 700.0f, 90.0f, -1, "TOTAL POINTS", "230"}},
        {0xFFFFFFFF, {0.06f, 0.16f, 0.0f, 700.0f, 120.0f, -1, "TOTAL ATTACK", "NONE"}},
    },
    {
        {0x006400C8, {0.1f, 0.07f, 0.0f, 700.0f, 0.0f, -1, "RUBY CUP", ""}},
        {0xFFFFFFFF, {0.09f, 0.08f, 0.0f, 700.0f, 60.0f, -1, "GES.-RESULTAT", "1"}},
        {0xFFFFFFFF, {0.08f, 0.09f, 0.0f, 700.0f, 90.0f, -1, "GESAMTPUNKTE", "230"}},
        {0xFFFFFFFF, {0.06f, 0.16f, 0.0f, 700.0f, 120.0f, -1, "ATTACKEN-ANZ.", "NONE"}},
    },
    {
        {0x006400C8, {0.1f, 0.07f, 0.0f, 700.0f, 0.0f, -1, "RUBY CUP", ""}},
        {0xFFFFFFFF, {0.09f, 0.08f, 0.0f, 700.0f, 60.0f, -1, "CLASSEMENT", "1"}},
        {0xFFFFFFFF, {0.08f, 0.09f, 0.0f, 700.0f, 90.0f, -1, "TOTAL DES POINTS", "230"}},
        {0xFFFFFFFF, {0.06f, 0.16f, 0.0f, 700.0f, 120.0f, -1, "ATT. TOTALE", "NONE"}},
    },
    {
        {0x006400C8, {0.1f, 0.07f, 0.0f, 700.0f, 0.0f, -1, "RUBY CUP", ""}},
        {0xFFFFFFFF, {0.09f, 0.08f, 0.0f, 700.0f, 60.0f, -1, "PUESTO FINAL", "1"}},
        {0xFFFFFFFF, {0.08f, 0.09f, 0.0f, 700.0f, 90.0f, -1, "TOTAL PUNTOS", "230"}},
        {0xFFFFFFFF, {0.06f, 0.16f, 0.0f, 700.0f, 120.0f, -1, "TOTAL ATAQUES", "NONE"}},
    },
    {
        {0x006400C8, {0.1f, 0.07f, 0.0f, 700.0f, 0.0f, -1, "RUBY CUP", ""}},
        {0xFFFFFFFF, {0.09f, 0.08f, 0.0f, 700.0f, 60.0f, -1, "CLASSIFICA GP", "1"}},
        {0xFFFFFFFF, {0.08f, 0.09f, 0.0f, 700.0f, 90.0f, -1, "PUNTI TOTALI", "230"}},
        {0xFFFFFFFF, {0.06f, 0.16f, 0.0f, 700.0f, 120.0f, -1, "ATTACCHI TOTALI", "NONE"}},
    },
    {
        {0x006400C8, {0.1f, 0.07f, 0.0f, 700.0f, 0.0f, -1, "RUBY CUP", ""}},
        {0xFFFFFFFF, {0.09f, 0.08f, 0.0f, 700.0f, 60.0f, -1, "TOTAL RANK", "1"}},
        {0xFFFFFFFF, {0.08f, 0.09f, 0.0f, 700.0f, 90.0f, -1, "TOTAL POINTS", "230"}},
        {0xFFFFFFFF, {0.06f, 0.16f, 0.0f, 700.0f, 120.0f, -1, "TOTAL ATTACK", "NONE"}},
    },
};
#else
ResultRow winning_total_result_rows[6][4] = {
    {
        {0x006400C8, {0.1f, 0.07f, 0.0f, 700.0f, 0.0f, -1, "RUBY CUP", ""}},
        {0xFFFFFFFF, {0.09f, 0.08f, 0.0f, 700.0f, 60.0f, -1, "TOTAL RANK", "1"}},
        {0xFFFFFFFF, {0.08f, 0.09f, 0.0f, 700.0f, 90.0f, -1, "TOTAL POINTS", "230"}},
        {0xFFFFFFFF, {0.06f, 0.16f, 0.0f, 700.0f, 120.0f, -1, "TOTAL ATTACK", "NONE"}},
    },
    {
        {0x006400C8, {0.1f, 0.07f, 0.0f, 700.0f, 0.0f, -1, "RUBY CUP", ""}},
        {0xFFFFFFFF, {0.09f, 0.08f, 0.0f, 700.0f, 60.0f, -1, "TOTAL RANK", "1"}},
        {0xFFFFFFFF, {0.08f, 0.09f, 0.0f, 700.0f, 90.0f, -1, "TOTAL POINTS", "230"}},
        {0xFFFFFFFF, {0.06f, 0.16f, 0.0f, 700.0f, 120.0f, -1, "TOTAL ATTACK", "NONE"}},
    },
    {
        {0x006400C8, {0.1f, 0.07f, 0.0f, 700.0f, 0.0f, -1, "RUBY CUP", ""}},
        {0xFFFFFFFF, {0.09f, 0.08f, 0.0f, 700.0f, 60.0f, -1, "TOTAL RANK", "1"}},
        {0xFFFFFFFF, {0.08f, 0.09f, 0.0f, 700.0f, 90.0f, -1, "TOTAL POINTS", "230"}},
        {0xFFFFFFFF, {0.06f, 0.16f, 0.0f, 700.0f, 120.0f, -1, "TOTAL ATTACK", "NONE"}},
    },
    {
        {0x006400C8, {0.1f, 0.07f, 0.0f, 700.0f, 0.0f, -1, "RUBY CUP", ""}},
        {0xFFFFFFFF, {0.09f, 0.08f, 0.0f, 700.0f, 60.0f, -1, "TOTAL RANK", "1"}},
        {0xFFFFFFFF, {0.08f, 0.09f, 0.0f, 700.0f, 90.0f, -1, "TOTAL POINTS", "230"}},
        {0xFFFFFFFF, {0.06f, 0.16f, 0.0f, 700.0f, 120.0f, -1, "TOTAL ATTACK", "NONE"}},
    },
    {
        {0x006400C8, {0.1f, 0.07f, 0.0f, 700.0f, 0.0f, -1, "RUBY CUP", ""}},
        {0xFFFFFFFF, {0.09f, 0.08f, 0.0f, 700.0f, 60.0f, -1, "TOTAL RANK", "1"}},
        {0xFFFFFFFF, {0.08f, 0.09f, 0.0f, 700.0f, 90.0f, -1, "TOTAL POINTS", "230"}},
        {0xFFFFFFFF, {0.06f, 0.16f, 0.0f, 700.0f, 120.0f, -1, "TOTAL ATTACK", "NONE"}},
    },
    {
        {0x006400C8, {0.1f, 0.07f, 0.0f, 700.0f, 0.0f, -1, "RUBY CUP", ""}},
        {0xFFFFFFFF, {0.09f, 0.08f, 0.0f, 700.0f, 60.0f, -1, "TOTAL RANK", "1"}},
        {0xFFFFFFFF, {0.08f, 0.09f, 0.0f, 700.0f, 90.0f, -1, "TOTAL POINTS", "230"}},
        {0xFFFFFFFF, {0.06f, 0.16f, 0.0f, 700.0f, 120.0f, -1, "TOTAL ATTACK", "NONE"}},
    },
};
#endif
#if VERSION == VERSION_PAL
char *winning_cup_names[6][6] = {
    {"ALL CUP", "RUBY CUP", "SAPPHIRE CUP", "EMERALD CUP", "DIAMOND CUP", "AX CUP"},
    {"ALL CUP GER", "Rubin-Cup", "Saphir-Cup", "Smaragd-Cup", "Diamant-Cup", "AX-Cup"},
    {"ALL CUP FRA", "Coupe Rubis", "Coupe Saphir", "Coupe Emeraude", "Coupe Diamant", "Coupe AX"},
    {"ALL CUP SPA", "Copa Rub\xED", "Copa Zafiro", "Copa Esmeralda", "Copa Diamante", "Copa AX"},
    {"ALL CUP ITA", "Coppa Rubino", "Coppa Zaffiro", "Coppa Smeraldo", "Coppa Diamante", "Coppa AX"},
    {"ALL CUP", "RUBY CUP", "SAPPHIRE CUP", "EMERALD CUP", "DIAMOND CUP", "AX CUP"},
};
#else
char *winning_cup_names[6][6] = {
    {"ALL CUP", "RUBY CUP", "SAPPHIRE CUP", "EMERALD CUP", "DIAMOND CUP", "AX CUP"},
    {"GER", "GER", "GER", "GER", "GER", NULL},
    {"FRA", "FRA", "FRA", "FRA", "FRA", NULL},
    {"SPA", "SPA", "SPA", "SPA", "SPA", NULL},
    {"ITA", "ITA", "ITA", "ITA", "ITA", NULL},
    {"ALL CUP", "RUBY CUP", "SAPPHIRE CUP", "EMERALD CUP", "DIAMOND CUP", "AX CUP"},
};
#endif
#if VERSION == VERSION_PAL
char *winning_class_names[6][4] = {
    {"NOVICE", "STANDARD", "EXPERT", "MASTER"},
    {"Einsteiger", "Fortgeschrittener", "Profi", "Experte"},
    {"D\xE9" "butant", "Standard", "Expert", "Ma\xEEtre"},
    {"Principiante", "Normal", "Experto", "Campe\xF3n"},
    {"Principiante", "Standard", "Esperto", "Campione"},
    {"NOVICE", "STANDARD", "EXPERT", "MASTER"},
};
#else
char *winning_class_names[6][4] = {
    {"NOVICE CLASS", "STANDARD CLASS", "EXPERT CLASS", "MASTER CLASS"},
    {"GER", "GER", "GER", "GER"},
    {"FRA", "FRA", "FRA", "FRA"},
    {"SPA", "SPA", "SPA", "SPA"},
    {"ITA", "ITA", "ITA", "ITA"},
    {"NOVICE CLASS", "STANDARD CLASS", "EXPERT CLASS", "MASTER CLASS"},
};
#endif
#if VERSION == VERSION_PAL
char *winning_points_unit_texts[6] = {"PTS", "PKT.", "PTS", "PUNTOS", "PT.", "PTS"};
#else
char *winning_points_unit_texts[6] = {"PTS", "PTS", "PTS", "PTS", "PTS", "PTS"};
#endif
#if VERSION == VERSION_PAL
char *winning_speed_unit_texts[6] = {"KM/H", "KM/H", "KM/H", "KM/H", "KM/H", "KM/H"};
#else
char *winning_speed_unit_texts[6] = {"KM/H", "KM/H", "KM/H", "KM/H", "KM/H", "KM/H"};
#endif
s16 winning_result_page_frames[6] = {700, 1100, 1500, 1900, 2300, 2700};
#if VERSION == VERSION_PAL
char *winning_congratulations_texts[6] = {"CONGRATULATIONS!!", "GL\xDC" "CKWUNSCH!", "F\xE9licitations!!", "\xA1\xA1" "FELICIDADES!!", "CONGRATULAZIONI!", "CONGRATULATIONS!!"};
#else
char *winning_congratulations_texts[6] = {"CONGRATULATIONS!!", "CONGRATULATIONS!!(GER)", "CONGRATULATIONS!!(FRA)", "CONGRATULATIONS!!(SPA)", "CONGRATULATIONS!!(ITA)", "CONGRATULATIONS!!"};
#endif
#if VERSION == VERSION_PAL
char *winning_you_got_texts[6] = {"YOU GOT", "", "VOUS AVEZ TERMINE LA CATEGORIE", "\xA1TIENES LA CATEGOR\xCD" "A", "OTTENUTA CATEGORIA", "YOU GOT"};
char *winning_class_suffix_texts[6] = {" CLASS!", "-KLASSE\nFREIGESCHALTET!", "!", "!", "!", " CLASS!"};

#else
char *winning_you_got_texts[6] = {"YOU GOT", "YOU GOT(GER)", "YOU GOT(FRA)", "YOU GOT(SPA)", "YOU GOT(ITA)", "YOU GOT"};
#endif
#endif
void winning_draw_results(void) {
    FontDrawPacket packet;
    FontDrawPacket course_packet;
    RaceState snapshot;
    s16 count;
    s16 timeline_i;
    s16 fade_start;
    GamePlayer *player;
    s32 cup_image;
    GamePlayer *result;
    s32 image;
    s16 i;
    s16 cup;
    s32 icon; /* Valid course IDs map to switch cases; retail has no default store. */
    s32 rank;
    s16 end;
    struct ResultAnimation *anim;
    f32 width;
    GamePlayer *total;
    f32 coord;
    f32 y;
    f32 alpha;
    f32 row_x;
    f32 panel_height;
    u32 time;
    f32 panel_y_offset;
    f32 ease;
    f32 title_x;

    if (!(winning_flags & 0x78)) return;
    if (winning_flags & 0x20000000) {
        cup = 1;
    } else {
        game_get_race_state(&snapshot);
        cup = snapshot.cup;
    }
    if (winning_frame >= 300 && winning_frame < 600) {
        if (winning_frame > 540.0f) {
            alpha = winning_clamp(1.0f - (winning_frame - 540.0f) / 60.0f, 0.0f, 1.0f);
        } else {
            alpha = winning_clamp((winning_frame - 300) / 60.0f, 0.0f, 1.0f);
        }
        switch (cup) {
        case 1: image = 0xA102; break;
        case 2: image = 0xA103; break;
        case 3: image = 0xA104; break;
        case 4: image = 0xA105; break;
        default: image = 0xA106; break;
        }
        sprite_save_wide_anchor();
        sprite_set_wide_anchor(320);
        packet = sprite_default_packet;
        packet.image = image;
        packet.x = 320.0f;
        packet.y = 234.0f;
        packet.z = 11.0f;
        packet.flags = 10;
        packet.alpha = alpha;
        SprToBuf(&packet);
        sels_disp_cup_glow_at_brightness(cup, packet.x, packet.y, 10, 1.0f, alpha);
        sprite_restore_wide_anchor();
        font_reset();
        font_set_type(6);
        font_enable_flags(0xC0000000U); 
        font_set_align(1);
        font_set_space_scale(0.5f);
        font_set_scale(1.5f, 1.5f);
        font_set_pos(320.0f, 142.0f);
        font_set_alpha(alpha);
        font_print("F-ZERO GRAND PRIX\n");
        font_set_pos(320.0f, 296.0f);
        font_set_scale(1.5f, 1.5f);
#if VERSION == VERSION_PAL
        font_enable_uppercase();
#endif
        font_printf("%s\n", WINNING_TEXT(winning_cup_names)[cup]);
        font_set_pos(320.0f, 324.0f);
        font_set_scale(0.8f, 0.8f);
        font_printf("%s", WINNING_TEXT(winning_class_names)[winning_class]);
#if VERSION == VERSION_PAL
        font_disable_uppercase();
#endif
        packet = sprite_default_packet;
        packet.x = 320.0f;
        packet.y = 240.0f;
        packet.z = 20.0f;
        packet.flags = 10;
        packet.image = 2;
        packet.alpha = alpha;
        sprite_draw_nine_slice_tiled(&packet, 18, 45, 940, 234);
    }
    font_reset();
    font_set_space_scale(0.5f);
    for (timeline_i = 0; timeline_i < 6; timeline_i++) {
        if (winning_frame == winning_result_page_frames[timeline_i]) winning_result_page = timeline_i;
    }
    if (winning_result_page_frames[winning_result_page] > winning_frame) return;
    if (winning_frame >= winning_result_page_frames[winning_result_page] + 400) return;
    end = winning_result_page_frames[winning_result_page];
    end += 400;
    count = 7;
    fade_start = end - 60.0f;
    if (winning_result_page == 5) count = 4;
    if (winning_frame == winning_result_page_frames[winning_result_page]) {
        if (winning_result_page == 5) {
            memcpy(winning_result_rows, WINNING_TEXT(winning_total_result_rows), count * sizeof(ResultRow));
            sprintf(winning_result_rows[0].anim.label, "%s", WINNING_TEXT(winning_cup_names)[cup]);
            if (!(winning_flags & 0x20000000)) {
                total = &winning_result->player;
                sprintf(winning_result_rows[1].anim.value, "%d", total->rank + 1);
                sprintf(winning_result_rows[2].anim.value, "%d", total->total_points);
                sprintf(winning_result_rows[3].anim.value, "%d", total->total_destroy_count);
            }
        } else {
            memcpy(winning_result_rows, WINNING_TEXT(winning_course_result_rows), count * sizeof(ResultRow));
            sprintf(winning_result_rows[0].anim.label, "%s", background_course_names_by_language[sels_get_cup_course(cup,winning_result_page)][main_language]);
            if (!(winning_flags & 0x20000000)) {
                player = &winning_result->player;
                sprintf(winning_result_rows[1].anim.value, "%d", player->race_places[winning_result_page] + 1);
                time = player->race_times[winning_result_page];
                sprintf(winning_result_rows[2].anim.value, "%02d'%02d\"%03d", (time>>20)&255, (time>>12)&255, time&0xFFF);
                time = player->best_lap_times[winning_result_page];
                sprintf(winning_result_rows[3].anim.value, "%02d'%02d\"%03d", (time>>20)&255, (time>>12)&255, time&0xFFF);
                sprintf(winning_result_rows[4].anim.value, "%d", player->max_speeds[winning_result_page]);
                sprintf(winning_result_rows[5].anim.value, "%d", player->race_points[winning_result_page]);
                sprintf(winning_result_rows[6].anim.value, "%d", player->race_destroy_counts[winning_result_page]);
            }
        }
    }
    width = 940.0f;
    for (i = 0; i < count; i++) {
        anim = &winning_result_rows[i].anim;
        if (winning_frame < fade_start) {
            ease = anim->ease;
            if (i == 0 || winning_result_page == 5) {
                anim->x += (320.0f - anim->x) * ease;
            } else {
                anim->x += (296.0f - anim->x) * ease;
            }
        } else {
            anim->velocity += 10.0f * anim->acceleration;
            anim->x -= anim->velocity;
        }
        if (i == 0) {
            coord = 103.0f + (y = anim->y);
            row_x = anim->x;
            if (winning_result_page == 5) {
                font_reset();
#if VERSION == VERSION_PAL
                font_enable_uppercase();
#endif
                font_set_type(6);
                font_enable_flags(0xC0000000U); 
                font_set_align(9);
                font_set_space_scale(0.5f);
                font_set_scale(1.44f, 1.44f);
                font_set_pos(row_x, 160.0f + y);
                font_set_alpha(1.0f);
                font_print("F-ZERO GRAND PRIX\n");
                font_printf("%s", WINNING_TEXT(winning_cup_names)[cup]);
                title_x = anim->x;
                coord = 211.0f + anim->y;
                font_set_scale(0.84f, 0.84f);
                font_set_pos(title_x,coord);
                font_printf("%s", WINNING_TEXT(winning_class_names)[winning_class]);
#if VERSION == VERSION_PAL
                font_disable_uppercase();
#endif
            } else {
                switch (background_index_by_course[sels_get_cup_course(cup,winning_result_page)]) {
                case 1: case 17: case 18: icon = 0; break;
                case 2: case 3: icon = 1; break;
                case 4: case 5: icon = 2; break;
                case 6: case 7: icon = 3; break;
                case 8: case 9: icon = 4; break;
                case 10: icon = 5; break;
                case 11: case 12: icon = 6; break;
                case 13: icon = 7; break;
                case 14: icon = 8; break;
                case 15: icon = 9; break;
                case 16: icon = 10; break;
                case 19: icon = 11; break;
                }
                course_packet = sprite_default_packet;
                course_packet.image = 0xBB00;
                sprite_set_image_rect(&course_packet, course_packet.image, 0, icon * 36, bitmap_get_image_width(0xBB00), 36);
                course_packet.x = row_x;
                course_packet.y = coord;
                course_packet.flags = 6;
                SprToBuf(&course_packet);
                hud_draw_outlined_text(anim->x, 141.0f + anim->y, anim->label, 1.0f);
            }
        } else {
            coord = anim->x;
            if (winning_result_page == 5) {
                y = 180.0f + anim->y;
                panel_y_offset = 0.0f;
                coord = 27.0f + coord;
                panel_height = 224.0f;
            } else {
                y = 117.0f + anim->y;
                panel_height = 200.0f;
                panel_y_offset = 23.0f;
            }
            font_reset();
            font_enable_flags(0xC0000000U); 
            font_set_type(6);
            font_set_scale(1.3f,1.3f);
            y = 23.0f + y;
            font_set_pos(coord,y);
            font_set_align(18);
            font_set_color((GXColor){0x00, 0xFF, 0xFF, 0xFF});
            font_printf("%s", anim->label);
            font_set_space_scale(0.5f);
            font_set_pos(coord,y);
            font_set_align(16);
            font_set_color((GXColor){0xFF, 0xFF, 0xFF, 0xFF});
            font_printf(" : %s", anim->value);
            if (i == 1) {
                result = &winning_result->player;
                font_enable_uppercase();
                font_set_scale(1.04f, 1.04f);
                if (winning_result_page == 5) {
                    rank = result->rank + 1;
#if VERSION == VERSION_JPN
                    font_printf(" %s", ordinal_get_suffix_for_language(rank, 0));
#else
                    font_printf(" %s", main_language == 5 ? ordinal_get_suffix_for_language(rank, 0) : ordinal_get_suffix_for_language(rank, main_language));
#endif
                } else {
                    rank = result->race_places[winning_result_page] + 1;
#if VERSION == VERSION_JPN
                    font_printf(" %s", ordinal_get_suffix_for_language(rank, 0));
#else
                    font_printf(" %s", main_language == 5 ? ordinal_get_suffix_for_language(rank, 0) : ordinal_get_suffix_for_language(rank, main_language));
#endif
                }
            }
            if (i == 2 && winning_result_page == 5) {
                font_set_scale(1.04f, 1.04f);
#if VERSION == VERSION_JPN
                font_print(" PTS");
#else
                font_printf(" %s", WINNING_TEXT(winning_points_unit_texts));
#endif
            }
            if (i == 4) {
                font_set_scale(1.04f, 1.04f);
#if VERSION == VERSION_JPN
                font_print(" KM/H");
#else
                font_printf(" %s", WINNING_TEXT(winning_speed_unit_texts));
#endif
            }
            if (i == 5) {
                font_set_scale(1.04f, 1.04f);
#if VERSION == VERSION_JPN
                font_print(" PTS");
#else
                font_printf(" %s", WINNING_TEXT(winning_points_unit_texts));
#endif
            }
            if (i == 1) {
                packet = sprite_default_packet;
                packet.x = 320.0f;
                packet.y = 240.0f + panel_y_offset;
                packet.z = 20.0f;
                packet.flags = 10;
                packet.image = 2;
                alpha = PPC_FABS(winning_result_rows[0].anim.x - 320.0f) / 320.0;
                alpha = winning_clamp(1.0f - alpha, 0.0f, 1.0f);
                packet.alpha = alpha;
                sprite_draw_nine_slice_tiled(&packet,18,45,width,panel_height * alpha);
            }
            if (winning_result_page == 5 && i == 1) {
                switch (cup) {
                case 1: cup_image = 0xA102; break;
                case 2: cup_image = 0xA103; break;
                case 3: cup_image = 0xA104; break;
                case 4: cup_image = 0xA105; break;
                default: cup_image = 0xA106; break;
                }
                sprite_save_wide_anchor();
                sprite_set_wide_anchor(320);
                packet = sprite_default_packet;
                packet.image = cup_image;
                packet.x = 320.0f;
                packet.y = 250.0f;
                packet.z = 11.0f;
                packet.scale_x = 1.56f * alpha;
                packet.scale_y = 1.56f * alpha;
                packet.alpha = alpha = 0.4f * alpha;
                packet.flags = 10;
                SprToBuf(&packet);
                sels_disp_cup_glow_at_brightness(cup, packet.x, packet.y, 10, 1.56f, alpha);
                sprite_restore_wide_anchor();
            }
        }
    }
}
/* fzgx:end winning_draw_results */

/* fzgx:begin mot_light_calc */
void mot_light_calc(void) {
    static const GXColor color = {0xFF, 0xFF, 0xFF, 0xFF};

    light_load_spec(&winning_light_pos);
    GXInitLightPos(&winning_light_obj, winning_light_pos.x, winning_light_pos.y, winning_light_pos.z);
    GXInitLightDir(&winning_light_obj, winning_light_pos.x, winning_light_pos.y, winning_light_pos.z);
    GXInitLightSpot(&winning_light_obj, 0.0f, 0);
    GXInitLightColor(&winning_light_obj, color);
    GXInitLightDistAttn(&winning_light_obj, 0.0f, 0.0f, 0);
    light_load_obj(&winning_light_obj, 1);
    light_set_mask(1);
}
/* fzgx:end mot_light_calc */

/* fzgx:begin mot_light_disp */
// mot_light_disp: empty in retail (single blr).
void mot_light_disp(void) {
}
/* fzgx:end mot_light_disp */

/* fzgx:begin winning_draw_diamond_cup_unlocked */
/* retail .rodata 0x1A0: no code reads these */
const Vec3 winning_unused_y_vector_pair[2] = {
    {0.0f, 1.7f, 0.0f},
    {0.0f, 1.2f, 0.0f},
};
const f32 winning_unused_f32_six = 6.0f;

void winning_draw_diamond_cup_unlocked(f32 alpha) {
    FontDrawPacket packet;
    f32 offset;

    if (winning_master_class_unlocked) {
        offset = -22.0f;
    } else {
        offset = 0.0f;
    }
    sprite_save_wide_anchor();
    sprite_set_wide_anchor(320);
    packet = sprite_default_packet;
    packet.image = 0xA105;
    packet.x = 320.0f;
    packet.y = 238.0f + offset;
    packet.z = 3.0f;
    packet.scale_x = 1.0f;
    packet.scale_y = 1.0f;
    packet.alpha = alpha;
    packet.flags = 10;
    SprToBuf(&packet);
    sels_disp_cup_glow_at_brightness(4, packet.x, packet.y, 2, 1.0f, alpha);
    sprite_restore_wide_anchor();
    font_reset();
#if VERSION == VERSION_PAL
    font_enable_uppercase();
#endif
    font_set_type(6);
    font_enable_flags(0xC0000000U);
    font_set_align(1);
    font_set_space_scale(0.5f);
    font_set_scale(1.4f, 1.4f);
    font_set_pos(320.0f, 146.0f + offset);
    font_set_alpha(alpha);
#if VERSION == VERSION_JPN
    font_print("CONGRATULATIONS!!\n");
#else
    font_printf("%s", WINNING_TEXT(winning_congratulations_texts));
#endif
    offset = 303.0f + offset;
    font_set_pos(320.0f, offset);
    font_set_scale(1.2f, 1.2f);
#if VERSION == VERSION_JPN
    font_print("YOU GOT\n");
#else
    font_printf("%s", WINNING_TEXT(winning_you_got_texts));
#endif
    font_set_pos(320.0f, offset);
    font_set_scale(1.2f, 1.2f);
    if (winning_master_class_unlocked) {
#if VERSION == VERSION_PAL
        font_set_pos(320.0f, main_language == 1 ? 285.0f : 308.0f);
        font_set_scale(1.5f, 1.5f);
        font_printf("%s%s", WINNING_TEXT(winning_class_names)[3], WINNING_TEXT(winning_class_suffix_texts));
        font_set_pos(320.0f, 340.0f);
        font_set_scale(1.5f, 1.5f);
        if (main_language == 3) {
            font_printf("\xA1\xA1%s!!\n", WINNING_TEXT(winning_cup_names)[4]);
        } else {
            font_printf("%s!!\n", WINNING_TEXT(winning_cup_names)[4]);
        }
#elif VERSION == VERSION_JPN
        font_set_pos(320.0f, 308.0f);
        font_set_scale(1.5f, 1.5f);
        font_print("DIAMOND CUP!!");
        font_set_pos(320.0f, 340.0f);
        font_set_scale(1.5f, 1.5f);
        font_print("MASTER CLASS!!");
#else
        font_set_pos(320.0f, 308.0f);
        font_set_scale(1.5f, 1.5f);
        font_printf("%s!!\n", WINNING_TEXT(winning_cup_names)[4]);
        font_set_pos(320.0f, 340.0f);
        font_set_scale(1.5f, 1.5f);
        font_printf("%s!!", WINNING_TEXT(winning_class_names)[3]);
#endif
    } else {
        font_set_pos(320.0f, 330.0f);
        font_set_scale(1.5f, 1.5f);
#if VERSION == VERSION_PAL
        if (main_language == 3) {
            font_printf("\xA1\xA1%s!!\n", WINNING_TEXT(winning_cup_names)[4]);
        } else {
            font_printf("%s!!\n", WINNING_TEXT(winning_cup_names)[4]);
        }
#elif VERSION == VERSION_JPN
        font_print("DIAMOND CUP!!\n");
#else
        font_printf("%s!!\n", WINNING_TEXT(winning_cup_names)[4]);
#endif
    }
#if VERSION == VERSION_PAL
    font_disable_uppercase();
#endif
}
/* fzgx:end winning_draw_diamond_cup_unlocked */

/* fzgx:begin winning_draw_master_class_unlocked */
void winning_draw_master_class_unlocked(f32 alpha) {
    font_reset();
    font_set_type(6);
    font_enable_flags(0xC0000000U);
    font_set_align(1);
#if VERSION == VERSION_PAL
    font_enable_uppercase();
#endif
    font_set_space_scale(0.5f);
    font_set_scale(1.4f, 1.4f);
    font_set_pos(320.0f, 185.0f);
    font_set_alpha(alpha);
#if VERSION == VERSION_JPN
    font_print("CONGRATULATIONS!!\n");
#else
    font_printf("%s", WINNING_TEXT(winning_congratulations_texts));
#endif
    font_set_pos(320.0f, 242.0f);
    font_set_scale(1.2f, 1.2f);
#if VERSION == VERSION_JPN
    font_print("YOU GOT\n");
#else
    font_printf("%s", WINNING_TEXT(winning_you_got_texts));
#endif
    font_set_pos(320.0f, 270.0f);
    font_set_scale(1.5f, 1.5f);
#if VERSION == VERSION_PAL
    font_printf("%s%s", WINNING_TEXT(winning_class_names)[3], WINNING_TEXT(winning_class_suffix_texts));
    font_disable_uppercase();
#elif VERSION == VERSION_JPN
    font_print("MASTER CLASS!!\n");
#else
    font_printf("%s!!", WINNING_TEXT(winning_class_names)[3]);
#endif
}
/* fzgx:end winning_draw_master_class_unlocked */

/* fzgx:begin winning_get_spade_count */
s32 winning_get_spade_count(void) {
    return (mode_current == 14) ? winning_spade_count : 0;
}
/* fzgx:end winning_get_spade_count */
