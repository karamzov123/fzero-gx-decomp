/* operation.c: the title REL's operation guide (attract-mode "how to play" demo, the replay
 * loader and the license-card information pages). */
#include "dolphin/gx/GXStruct.h"
#include "game/main_rel/car_types.h"
#include "game/machine_record.h"
#include "types.h"
#include "game/race_state.h"
#include "game/pad_state.h"
#include "game/light.h"
#include "game/scene_models.h"
#include "game/race_select.h"
#include "game/replay_state.h"
#include "rel/main_rel/load_api.h"
#include "rel/main_rel/bitmap_api.h"
#include "rel/main_rel/objput_api.h"
#include "rel/main_rel/sound_se.h"
#include "dolphin/gx/GXFunc.h"
#include "dol/gxutil.h"
#include "dolphin/os/OSCache.h"
#include "font.h"
#include "dol/mathutil.h"
#include "dol/mem_util.h"
#include "msl/stdio.h"
#include "rel/main_rel/heap.h"
#include "game/main_rel/parts.h"
#include "rel/main_rel/part_display.h"
#include "rel/main_rel/background_curve.h"
#include "version.h"
#include "ppc_intrinsics.h"
#include "dolphin/gx.h"
#include "game/rand.h"
#include "dol/avfile.h"
#include "font_color.h"
#include "rel/main_rel/perspective.h"
#include "rel/main_rel/sound_api.h"
#include "rel/main_rel/driver_api.h"
#include "game/language.h"


/* A 2D sprite of the card pages: angle, scale and position. */
typedef struct {
    s16 angle;
    f32 scale;
    f32 cleared_float;
    f32 x;
    f32 y;
    f32 z;
    u8 pad_18[0x24];
} LicenseCardModel;


/* Help page cue of the guide's replay: the page starts at `frame` and runs `duration` frames. */
typedef struct {
    s32 frame;
    s32 duration;
    s32 pause;
    s32 timer;
} OpCue;

/* A recorded replay of the guide (operation/op_rep_<name>.bin) and the frame it starts at. */
typedef struct {
    char *name;
    s32 frame;
} OpReplay;

typedef struct {
    f32 m[3][4];
} OpMtx;

typedef struct {
    f32 x, y, z;
} OpVec;




#include "game/game_main.h"

extern u32 game_rand_seed;  /* random seed */
extern u32 hud_flags[4];
#include "game/sound_streams.h"
#include "rel/main_rel/pad_analog.h"

#include "game/mode.h"
#include "game/system_cursor.h"
extern void (*game_replay_event_reader)(void);

extern void car_phys_clear_course_state(void *);
extern void pad_update(void);
extern MachineRecord *game_get_machine_records_ptr(void);
#ifdef __MWERKS__
extern void game_set_player_cars(s32, void *, void *, u32 *);
extern void game_set_player_entrants(s32, void *);
#else
extern void game_set_player_cars(u8, void *, void *, u32 *);
extern void game_set_player_entrants(u8, void *);
#endif
extern void game_init_race_state(void *, u8, u8, u8, u8, u8, u32);
extern void game_set_demo_player_car_count(u8);
extern void game_get_race_state(RaceState *);
extern void game_set_race_mode(u8);
extern void game_request_start(void *, u8);
extern void game_set_exit_callback(void *);
extern int game_run_frame(void);
extern void game_request_immediate_exit(void);
extern u32 game_get_race_heap(void);
extern void game_set_pause_flag(u32);
extern void scene_models_load(u32 index);
extern void scene_models_free(u32 index);
extern void load_cancel_all(void);
extern void load_free_unlocked_slots(void);
extern void fade_stop(void);
extern void font_printf_fit_width(f32, const char *, ...);
extern void font_begin_text_bounds(void);
extern void font_draw_frame(GXColor color, f32 value);
extern s8 camera_set_type(s8, u32);
extern void sprite_draw_frame(void *, f32, f32, f32, f32, f32);
extern CarBody *car_get_body(u32);
extern void burner_reset_car(void *);
extern void hud_hide_all(void);
extern void hud_draw_energy_meter_for_operation(s32 car_index);
extern void replay_set_mode(u32);
extern void replay_start(void);
extern void replay_init_playback(void);
extern u32 replay_read_bits(void *, u32 *, s32);
extern void replay_set_input_end(u16);
extern void replay_set_random_seed(u32);
extern void CalcSingleLight(void *);
extern void camera_reset_first_view(void);
extern void C_MTXOrtho(f32 (*)[4], f32, f32, f32, f32, f32, f32);
extern void GXSetTevColor(s32 id, GXColor color);
extern void screen_fade_set_alpha(f32);
extern void mathutil_quat_from_two_vecs(f32 *, OpVec *, OpVec *);
#if VERSION == VERSION_JPN
extern void GXSetProjectionv(f32 *);
#else
extern void gxutil_set_projectionv(f32 *);
#endif
extern void gx_cache_set_projection(f32 (*)[4], s32);
#ifdef __MWERKS__
extern f32 mathutil_sin(s16);
#else
extern f32 mathutil_sin(s32);
#endif
extern void mathutil_mtxA_from_quat(f32 *);
extern void mathutil_mtxA_rotate_x(s32);
extern void mathutil_mtxA_rotate_y(s32);
extern void mathutil_mtxA_rotate_z(s32);

void operation_read_replay(s32 starts_race);
void operation_read_replay_events(void);
void operation_race_setup(void *race_state);
void license_card_race_setup(void *race_state);
void operation_race_exit(void);
void license_card_race_exit(void);
void operation_show_page_accelerator(void);
void operation_show_page_air_brake(void);
void operation_show_page_steering(void);
void operation_show_page_dash_plate(void);
void operation_show_page_normal_turn(void);
void operation_show_page_slide_turn(void);
void operation_show_page_drift_turn(void);
void operation_show_page_booster(void);
void operation_show_page_booster_energy(void);
void operation_show_page_energy_meter(void);
void operation_show_page_pit(void);
void operation_show_page_jump(void);
void operation_show_page_dummy(void);
void operation_watch_init(void);
void operation_watch_exit(void);
void operation_watch_main(void);
void operation_menu_init(void);
void operation_menu_main(void);
void operation_menu_exit(void);
void license_card_show_page_variations(void);
void license_card_show_page_original_machine(void);
void license_card_show_page_pilot_points(void);
void license_card_show_page_parts_exchange(void);
void license_card_show_page_saved_data(void);
void license_card_show_page_password(void);
void license_card_show_page_internet_ranking(void);
void license_card_show_page_ax_exchange(void);
void license_card_show_page_machine_data(void);
void license_card_fade_to_internet_ranking(void);
void license_card_fade_to_memcard(void);
void license_card_update_pages(void);
void license_card_draw_rect(GXColor *color, f32 top, f32 bottom, f32 left, f32 right);
void license_card_draw_url(s32 x, s32 y, f32 alpha);
void license_card_skew_callback(void *state, void *value);
void operation_draw_pointer(s32 x, s32 y);

static s32 operation_guide_music_started = 0;   /* the guide's music has been started */
static u32 operation_replay_bit_position = 0;   /* bit position in the replay stream */
static u8 *operation_stream = 0;   /* replay stream buffer */
static s32 operation_race_setup_cleared = 0;
static CarPart *license_card_car_a = 0; /* card models */
static CarPart *license_card_car_b = 0;
static s32 operation_start_timer = 0;   /* scene countdown */
static s32 license_card_page_changed = 0;
static s32 license_card_frame = 0;   /* card page frame */
static LicenseCardModel license_card_card;
static LicenseCardModel license_card_ring_model;
static LicenseCardModel license_card_car_model;
static LicenseCardModel license_card_logo_model;
static s32 license_card_variations_blink;
static s32 license_card_banner_blink;
static s32 license_card_parts_exchange_active;
static s32 license_card_parts_exchange_frames;
static s32 operation_page_frames_left;   /* help page frame */
static s32 operation_page_duration_frames;   /* help page duration */
static s32 operation_frame;   /* guide frame */
static s32 operation_is_paused;   /* the replay is paused under the page */
static s32 operation_page;   /* current help page */
static s32 operation_flash_frames;
static u8 *operation_replay_data[9];  /* replay data per demo */
static u8 *operation_demo_car_data[9];  /* machine per demo */
static u8 *operation_demo_progress_data[9];
static u8 *operation_demo_curve_cache_data[9];
static u8 *operation_demo_track_query_data[9][4];
static u32 operation_demo_replay_sizes[9];  /* replay data size */
static s32 operation_pause_cue_timer;
static u8 operation_unused_20_bytes[0x14];  /* not referenced by any retail function */

/* Link states and race events (debug names; nothing in the REL reads them). */
char title_str_non[4] = "NON";
static char *title_link_state_names[45] = {
    title_str_non,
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
static char *title_replay_event_names[8] = {"OVERTAKE", "JUMP", "ENEMYHIT", "WALLHIT", "SIDEBYSIDE", "START", "GOAL", "LAP"};
static SubmodeEntry title_str_menu_watch_modes[2] = {
    {"menu", operation_menu_init, operation_menu_main, operation_menu_exit},
    {"watch", operation_watch_init, operation_watch_main, operation_watch_exit},
};

/* Help page text: English, German, French, Spanish, Italian, Japanese. */
static char *operation_text_accelerator[6] = {"ACCELERATOR\n", "", "", "", "", "\203A\203N\203Z\203\213\n"};
static char *operation_captions_speed_up[6] = {"speed up.\n", "", "", "", "", "\211\301\221\254\202\265\202\334\202\267\201B\n"};
static char *operation_captions_air_brake[6] = {"AIR BRAKE\n", "", "", "", "", "\203G\203A\203u\203\214\201[\203L\n"};
static char *operation_captions_slow_down[6] = {"slow down.\n", "", "", "", "", "\214\270\221\254\202\265\202\334\202\267\201B\n"};
static char *operation_captions_steering[6] = {"STEERING\n", "", "", "", "", "\203X\203e\203A\203\212\203\223\203O\n"};
static char *operation_captions_control_your_machine_with[6] = {"Control your machine with\n", "", "", "", "", "\203X\203e\203A\203\212\203\223\203O\202\306\203A\203N\203Z\203\213\202\305\203}\203V\203\223\202\360\n"};
static char *operation_captions_the_steering_wheel_and_the_accelerator[6] = {"the steering wheel and the accelerator.\n", "", "", "", "", "\203R\203\223\203g\203\215\201[\203\213\202\265\202\304\202\255\202\276\202\263\202\242\201B\n"};
static char *operation_captions_dash_plate[6] = {"DASH PLATE\n", "", "", "", "", "\203_\203b\203V\203\205\203v\203\214\201[\203g\n"};
static char *operation_captions_speed_will_temporarily_increase[6] = {"Speed will temporarily increase\n", "", "", "", "", "\222\312\211\337\202\267\202\351\202\306\203X\203s\201[\203h\202\252\210\352\216\236\223I\202\311\203A\203b\203v\202\265\202\334\202\267\n"};
static char *operation_captions_when_passing_over_a_dash_plate[6] = {"when passing over a dash plate.\n", "", "", "", "", ""};
static char *operation_captions_normal_turn[6] = {"NORMAL TURN\n", "", "", "", "", "\203m\201[\203}\203\213\203^\201[\203\223\n"};
static char *operation_captions_cornering_with_the_steering[6] = {"Cornering with the steering.\n", "", "", "", "", "\203X\203e\203A\203\212\203\223\203O\202\276\202\257\202\314\203R\201[\203i\203\212\203\223\203O\202\305\202\267\201B\n"};
static char *operation_captions_slide_turn[6] = {"SLIDE TURN\n", "", "", "", "", "\203X\203\211\203C\203h\203^\201[\203\223\n"};
static char *operation_captions_pull_the_paddle_while_cornering[6] = {"Pull the paddle while cornering.\n", "", "", "", "", "\203R\201[\203i\203\212\203\223\203O\222\206\202\311\203p\203h\203\213\203\214\203o\201[\202\360\210\370\202\253\202\334\202\267\201B\n"};
static char *operation_captions_drift_turn[6] = {"DRIFT TURN\n", "", "", "", "", "\203h\203\212\203t\203g\203^\201[\203\223\n"};
static char *operation_captions_brake_before_you_enter_the_curve[6] = {"Brake before you enter the curve with the accelerator\n", "", "", "", "", "\203R\201[\203i\201[\202\314\216\350\221O\202\305\203A\203N\203Z\203\213\202\360\223\245\202\361\202\276\202\334\202\334\n"};
static char *operation_captions_stepped_on_then_turn_the_steering[6] = {"stepped on, then turn the steering wheel.\n", "", "", "", "", "\203u\203\214\201[\203L\202\360\214y\202\255\223\245\202\335\202\310\202\252\202\347\203X\203e\203A\203\212\203\223\203O\202\360\220\330\202\350\202\334\202\267\n"};
static char *operation_captions_booster[6] = {"BOOSTER\n", "", "", "", "", "\203u\201[\203X\203g\n"};
static char *operation_captions_the_speed_of_the_machine_will[6] = {"The speed of the machine will instantly\n", "", "", "", "", "2\216\374\226\332\202\251\202\347\216g\227p\211\302\224\\\202\305\202\267\201B\n"};
static char *operation_captions_increase_by_pressing_the_boost_button[6] = {"increase by pressing the boost button once.\n", "", "", "", "", "\217u\212\324\223I\202\311\203X\203s\201[\203h\202\252\203A\203b\203v\202\265\202\334\202\267\201B\n"};
static char *operation_captions_use_the_booster_as_many_times[6] = {"Use the booster as many times as you want;\n", "", "", "", "", "\203u\201[\203X\203^\201[\202\311\211\361\220\224\220\247\214\300\202\315\202\240\202\350\202\334\202\271\202\361\202\252\201A\n"};
static char *operation_captions_however_usage_depletes_the_energy[6] = {"however, usage depletes the energy.\n", "", "", "", "", "\216g\227p\202\267\202\351\202\306\203G\203l\203\213\203M\201[\202\360\217\301\224\357\202\265\202\334\202\267\201B\n"};
static char *operation_captions_energy_meter[6] = {"ENERGY METER\n", "", "", "", "", "\203G\203i\203W\201[\203\201\201[\203^\201[\n"};
static char *operation_captions_no_energy_no_boost[6] = {"No energy, no boost.\n", "", "", "", "", "\203G\203l\203\213\203M\201[\202\252" "0\202\311\202\310\202\351\202\306\203u\201[\203X\203^\201[\202\315\n"};
static char *operation_captions_energy_zero_cannot_use[6] = {"", "", "", "", "", "\216g\227p\202\305\202\253\202\334\202\271\202\361\201B\n"};
static char *operation_captions_pit[6] = {"PIT\n", "", "", "", "", "\203s\203b\203g\n"};
static char *operation_captions_energy_can_be_replenished[6] = {"Energy can be replenished\n", "", "", "", "", "\203s\203b\203g\203G\203\212\203A\202\360\221\226\215s\202\267\202\351\202\306\n"};
static char *operation_captions_by_traveling_through_the_pit_area[6] = {"by traveling through the pit area.\n", "", "", "", "", "\203G\203l\203\213\203M\201[\202\252\211\361\225\234\202\265\202\334\202\267\201B\n"};
static char *operation_captions_jump[6] = {"JUMP\n", "", "", "", "", "\203W\203\203\203\223\203v\n"};
static char *operation_captions_pull_or_press_the_steering_wheel[6] = {"Pull or press the steering wheel to\n", "", "", "", "", "\203X\203e\203A\203\212\203\223\203O\202\314\217\343\211\272\202\305\224\362\213\227\227\243\202\342\n"};
static char *operation_captions_adjust_your_leap_and_landing_point[6] = {"adjust your leap and landing point.\n", "", "", "", "", "\222\205\222n\222n\223_\202\360\203R\203\223\203g\203\215\201[\203\213\202\305\202\253\202\334\202\267\201B"};

#include "game/race_result.h"


#define OP_READ(n) replay_read_bits(operation_stream, &operation_replay_bit_position, (n))

void operation_read_replay(s32 starts_race) {
    u8 player_cars[4];
    MachineEntrant info[4];
    u8 car_colors[4];
    u32 a;
    u32 count;
    s32 k;
    u32 i;
    u32 j;
    u8 *src;
    s32 read_value;
    s32 n;

    operation_replay_bit_position = 0;
    read_value = OP_READ(8);
    read_value;
    read_value = OP_READ(6);
    a = read_value;
    replay_set_random_seed(OP_READ(32));
    read_value = OP_READ(32);
    game_rand_seed = read_value;
    read_value = OP_READ(5);
    count = read_value;
    read_value = OP_READ(3);
    race_select.class_id = read_value;
    read_value = OP_READ(2);
    read_value;
    n = 0;
    for (i = 0; i < count; i++) {
        read_value = OP_READ(1);
        game_grid_slots[i].is_player = read_value;
        read_value = OP_READ(6);
        game_grid_slots[i].car = read_value;
        if (game_grid_slots[i].is_player != 0) {
            read_value = OP_READ(2);
            game_grid_slots[i].color = read_value;
            read_value = OP_READ(7);
            game_grid_slots[i].balance = read_value;
            k = n & 0xFF;
            player_cars[k] = game_grid_slots[i].car;
            car_colors[k] = game_grid_slots[i].color;
            read_value = OP_READ(1);
            if ((u8)read_value) {
                for (j = 0; j < 0x81C0; j++) {
                    read_value = OP_READ(8);
                    ((u8 *)&game_get_machine_records_ptr()[i])[j] = read_value;
                }
                src = (u8 *)&game_get_machine_records_ptr()[i].entrant;
                mem_util_copy(&info[k], src, 12);
            } else {
                info[k].car = game_grid_slots[i].car;
                info[k].color = 1 << game_grid_slots[i].color;
                info[k].balance = game_grid_slots[i].balance;
                info[k].part_count = 0;
                info[k].emblem_count = 0;
                info[k].cleared_byte = 0;
                info[k].cleared_lead_byte = 0;
                mem_util_set(info[i].name, 0x41, 5);
            }
            n++;
        } else {
            game_grid_slots[i].color = 0;
            game_grid_slots[i].balance = 0;
        }
    }
    for (k = 0; k < (n & 0xFF); k++) {
        read_value = OP_READ(2);
        replay_state.controller_kinds[k] = read_value + 1;
    }
    if (starts_race != 0) {
        game_set_race_mode(6);
        game_init_race_state(0, 3, 1, a, 10, count, 0);
        game_set_player_cars(n, player_cars, car_colors, 0);
        game_set_player_entrants(n, info);
        game_request_start(operation_race_setup, 1);
        game_set_exit_callback(operation_race_exit);
    }
}

static inline f32 operation_read_f32(void) {
    u32 bits = OP_READ(32);
    return *(f32 *)&bits;
}

void operation_read_replay_events(void) {
    RaceState race;
    s32 i;
    s32 j;

    game_get_race_state(&race);
    replay_state.buffer->event_count = OP_READ(8);
    replay_state.player_count = race.player_count;
    for (i = 0; i < replay_state.buffer->event_count; i++) {
        replay_state.buffer->events[i].first_frame = OP_READ(14);
        replay_state.buffer->events[i].last_frame = OP_READ(14);
        replay_state.buffer->events[i].kind = OP_READ(4);
        replay_state.buffer->events[i].car_index = OP_READ(5);
        replay_state.buffer->events[i].other_car_index = OP_READ(5);
        replay_state.buffer->events[i].start_rank = OP_READ(5);
        replay_state.buffer->events[i].rank = OP_READ(5);
        replay_state.buffer->events[i].leader = OP_READ(5);
        for (j = 0; j < replay_state.player_count; j++) {
            replay_state.buffer->events[i].begin[j].x = operation_read_f32();
            replay_state.buffer->events[i].begin[j].y = operation_read_f32();
            replay_state.buffer->events[i].begin[j].z = operation_read_f32();
            replay_state.buffer->events[i].end[j].x = operation_read_f32();
            replay_state.buffer->events[i].end[j].y = operation_read_f32();
            replay_state.buffer->events[i].end[j].z = operation_read_f32();
        }
        replay_state.buffer->events[i].stage_begin.x = operation_read_f32();
        replay_state.buffer->events[i].stage_begin.y = operation_read_f32();
        replay_state.buffer->events[i].stage_begin.z = operation_read_f32();
        replay_state.buffer->events[i].stage_end.x = operation_read_f32();
        replay_state.buffer->events[i].stage_end.y = operation_read_f32();
        replay_state.buffer->events[i].stage_end.z = operation_read_f32();
    }

    replay_state.buffer->index = OP_READ(13);
    for (i = 0; i <= replay_state.buffer->index; i++) {
        replay_state.buffer->inputs[i].requests = OP_READ(8);
        replay_state.buffer->inputs[i].slide = OP_READ(8);
        replay_state.buffer->inputs[i].accel = OP_READ(7);
        replay_state.buffer->inputs[i].brake = OP_READ(7);
        replay_state.buffer->inputs[i].count = OP_READ(8);
        replay_state.buffer->inputs[i].steer = OP_READ(8);
        replay_state.buffer->inputs[i].pitch = OP_READ(8);
    }
    replay_set_input_end(replay_state.buffer->index);
    replay_state.buffer->index = 0;
}

int operation_race_update(void) {
    return 0;
}

int operation_race_check_end(void) {
    return 0;
}

int operation_race_update_paused(void) {
    return 2;
}

s32 operation_race_start(void) {
    hud_hide_all();
    return 0;
}


void operation_race_setup(void *race_state) {
    RaceState *race = race_state;
    u32 previous_heap;
    race->race_update = (GameStepFn)operation_race_update;
    race->race_update_paused = (s32 (*)(void))operation_race_update_paused;
    race->check_race_end = (GameModeFn)operation_race_check_end;
    race->race_start_init = (GameStepFn)operation_race_start;
    camera_set_type(0, 0);
    race->flags |= 513;
    race->flags |= 0x800000;
    operation_race_setup_cleared = 0;
    previous_heap = OSSetCurrentHeap(game_get_race_heap());
    bitmap_load(148);
    OSSetCurrentHeap(previous_heap);
}

void license_card_race_setup(void *race_state) {
    RaceState *race = race_state;
    PartSelection parts1;
    PartSelection parts0;
    u32 previous_heap;

    race->race_update = (GameStepFn)operation_race_update;
    race->race_update_paused = (s32 (*)(void))operation_race_update_paused;
    race->check_race_end = (GameModeFn)operation_race_check_end;
    race->race_start_init = (GameStepFn)operation_race_start;
    race->flags |= 513;
    race->flags = (race->flags | 0x200000) | 256;
    race->flags |= 32768;
    race->flags |= 0x1000000;
    operation_race_setup_cleared = 0;
    camera_set_type(1, 0);
    previous_heap = OSSetCurrentHeap(game_get_race_heap());
    license_card_car_a = alloc_zeroed_from_heap(__OSCurrHeap, sizeof(MachineParts), "operation.c", 985);
    license_card_car_b = alloc_zeroed_from_heap(__OSCurrHeap, sizeof(MachineParts), "operation.c", 986);
    parts1.lod_mask = 2;
    parts1.indices[0] = 7;
    parts1.indices[1] = 31;
    parts1.indices[2] = 50;
    parts0.lod_mask = 2;
    parts0.indices[0] = 7;
    parts0.indices[1] = 27;
    parts0.indices[2] = 59;
    av_file_change_dir("vehicle_parts/");
    parts_load_car(&parts1, license_card_car_a);
    parts_load_car(&parts0, license_card_car_b);
    av_file_change_dir("..");
    OSSetCurrentHeap(previous_heap);
}

void operation_race_exit(void) {
    u32 race_heap, previous_heap, replaced_heap;
    race_heap = game_get_race_heap();
    previous_heap = OSSetCurrentHeap(race_heap);
    bitmap_free(148);
    replaced_heap = OSSetCurrentHeap(previous_heap);
    operation_watch_exit();
}

void license_card_race_exit(void) {
    u32 race_heap, previous_heap;

    race_heap = game_get_race_heap();
    previous_heap = OSSetCurrentHeap(race_heap);
    bitmap_free(148);
    if (license_card_car_a != 0) {
        parts_free_car(license_card_car_a);
        alloc_free_to_heap(__OSCurrHeap, license_card_car_a, "operation.c", 1035);
        license_card_car_a = 0;
    }
    if (license_card_car_b != 0) {
        parts_free_car(license_card_car_b);
        alloc_free_to_heap(__OSCurrHeap, license_card_car_b, "operation.c", 1040);
        license_card_car_b = 0;
    }
    OSSetCurrentHeap(previous_heap);
    operation_watch_exit();
}

void operation_init(void) {
    operation_start_timer = 4;
    operation_guide_music_started = 0;
}

void operation_update(void) {
    if (operation_start_timer == 1) {
        if (operation_stream != 0) {
            alloc_free_to_heap(__OSCurrHeap, operation_stream, "operation.c", 1152);
        }
        operation_stream = (u8 *)alloc_zeroed_from_heap(__OSCurrHeap, 0x90000 - 0x4000, "operation.c", 1154);
        if (main_language == LANGUAGE_JAPANESE) {
            scene_models_load(SCENE_MODELS_OPERATION);
        } else {
            scene_models_load(SCENE_MODELS_OPERATION_US);
        }
        operation_menu_init();
        operation_menu_main();
        operation_watch_init();
        operation_start_timer--;
    } else if (operation_start_timer-- <= 0) {
        operation_watch_main();
    }
}

void operation_exit(void) {
    if (main_language == LANGUAGE_JAPANESE) {
        scene_models_free(SCENE_MODELS_OPERATION);
    } else {
        scene_models_free(SCENE_MODELS_OPERATION_US);
    }
    if (operation_stream != 0) {
        alloc_free_to_heap(__OSCurrHeap, operation_stream, "operation.c", 1199);
        operation_stream = 0;
    }
}

void license_card_init(void) {
    license_card_page_changed = 0;
    operation_start_timer = 4;
    operation_guide_music_started = 0;
}

void license_card_update(void) {
    u32 course;

    if (operation_start_timer == 1) {
        switch ((rand15() >> 8) % 6) {
        case 0:
            course = 31;
            break;
        case 1:
            course = 32;
            break;
        case 2:
            course = 33;
            break;
        case 3:
            course = 34;
            break;
        case 4:
            course = 35;
            break;
        default:
            course = 36;
        }
        game_set_race_mode(6);
        game_init_race_state(0, 3, 1, course, 10, 15, 0);
        game_set_player_cars(0, 0, 0, 0);
        game_request_start(license_card_race_setup, 1);
        game_set_exit_callback(license_card_race_exit);
        game_set_demo_player_car_count(0);
        license_card_frame = 0;
        if (main_language == LANGUAGE_JAPANESE) {
            scene_models_load(SCENE_MODELS_OPERATION);
        } else {
            scene_models_load(SCENE_MODELS_OPERATION_US);
        }
        operation_start_timer--;
        mem_util_set(&license_card_card, 0, sizeof(LicenseCardModel));
        mem_util_set(&license_card_ring_model, 0, sizeof(LicenseCardModel));
        mem_util_set(&license_card_car_model, 0, sizeof(LicenseCardModel));
        mem_util_set(&license_card_logo_model, 0, sizeof(LicenseCardModel));
        license_card_variations_blink = 0;
        license_card_banner_blink = 0;
        license_card_parts_exchange_active = 0;
        license_card_parts_exchange_frames = 0;
    } else {
        if (operation_start_timer-- <= 0) {
            license_card_update_pages();
        }
    }
}

void license_card_exit(void) {
    if (main_language == LANGUAGE_JAPANESE) {
        scene_models_free(SCENE_MODELS_OPERATION);
    } else {
        scene_models_free(SCENE_MODELS_OPERATION_US);
    }
}

/* LOST CODE (docs/LOST_CODE.md): the helper that used these numbers is gone. Retail keeps the numbers but no copy of
 * the helper.
 * STRIPPED-FUNCTION STAND-IN, not original code. Retail's literal pool starts with
 * 15.0, 320.0f, 640.0f, 1.0, 150.0f, 0.1f, 20.0f, 0.8333333f and the int-to-double constant in this
 * order; 0.1f is read by no retail function, so the helper that used them was inlined and its
 * out-of-line copy stripped (strip_allow.txt). This stub reproduces that run. */
static void operation_order_page_constants(f64 *d, f32 *f, s32 i) {
    d[0] = 15.0;
    f[0] = 320.0f;
    f[1] = 640.0f;
    d[1] = 1.0;
    f[2] = 150.0f;
    f[3] = 0.1f;
    f[4] = 20.0f;
    f[5] = 0.8333333f;
    d[2] = i;
}

void operation_show_page_accelerator(void) {
    s32 n;
    f64 sq;
    f32 t;
    f32 k;

    if (operation_page_frames_left == operation_page_duration_frames - 0x1e) {
        sound_se_play(0xA9120E00);
    }
    if (operation_page_frames_left < 15.0) {
        t = (1.0 - (f32)operation_page_frames_left / 15.0);
        n = (320.0f + (640.0f * t));
    } else if (operation_page_frames_left > operation_page_duration_frames - 15.0) {
        t = (1.0 - (f32)(operation_page_duration_frames - operation_page_frames_left) / 15.0);
        n = (320.0f - (640.0f * t));
    } else {
        t = 0.0f;
        n = 320;
    }
    sq = (1.0f - t) * (1.0f - t);
    font_reset();
    font_enable_flags(0x8000u << 16);
    font_set_space_scale(0.5f);
    font_set_align(9);
    font_set_pos(n, 150.0f);
    font_set_z(0.09f);
    if (main_language == LANGUAGE_JAPANESE) {
        k = 1.0f;
        font_set_scale(k, k);
    } else {
        k = 0.8333333134651184f;
        font_set_scale(k, k);
    }
    font_set_alpha(sq);
    font_begin_text_bounds();
    font_set_vertex_callback(sprite_outline_callback);
    font_set_vertex_callback_param(5.0f);
    font_printf(operation_text_accelerator[main_language]);
    font_set_vertex_callback(0);
    font_printf(operation_captions_speed_up[main_language]);
    font_draw_frame((GXColor){0xFF, 0xFF, 0xFF, 255.0f * (f32)sq}, 20.0f);
}

void operation_show_page_air_brake(void) {
    f32 offset_or_remaining;
    f32 slide;
    f32 alpha;
    s32 x;

    if (operation_page_frames_left == operation_page_duration_frames - 1) {
        sound_se_play(0xA9120D00U);
    }
    if (operation_page_frames_left < 15.0) {
        slide = 1.0 - (f32)operation_page_frames_left / 15.0;
        offset_or_remaining = 640.0f * slide;
        x = 320.0f + offset_or_remaining;
    } else if (operation_page_frames_left > operation_page_duration_frames - 15.0) {
        slide = 1.0 - (f32)(operation_page_duration_frames - operation_page_frames_left) / 15.0;
        offset_or_remaining = 640.0f * slide;
        x = 320.0f - offset_or_remaining;
    } else {
        slide = 0.0f;
        x = 0x140;
    }
    offset_or_remaining = 1.0f - slide;
    alpha = offset_or_remaining * offset_or_remaining;
    font_reset();
    font_enable_flags(0x80000000U);
    font_set_space_scale(0.5f);
    font_set_align(9);
    font_set_pos(x, 150.0f);
    font_set_z(0.09f);
    if (main_language == LANGUAGE_JAPANESE) {
        font_set_scale(1.0f, 1.0f);
    } else {
        font_set_scale(0.833333313f, 0.833333313f);
    }
    font_set_alpha(alpha);
    font_begin_text_bounds();
    font_set_vertex_callback(sprite_outline_callback);
    font_set_vertex_callback_param(5.0f);
    font_printf(operation_captions_air_brake[main_language]);
    font_set_vertex_callback(0);
    font_printf(operation_captions_slow_down[main_language]);
    font_draw_frame((GXColor){0xFF, 0xFF, 0xFF, 255.0f * alpha}, 20.0f);
}

void operation_show_page_steering(void) {
    s32 x;
    f32 t;
    f32 sq;
    s32 end;

    if (operation_page_frames_left == operation_page_duration_frames - 1) {
        sound_se_play(0xA9120A00);
    }
    if (operation_page_frames_left < 15.0) {
        t = 1.0 - (f32)operation_page_frames_left / 15.0;
        x = 320.0f + (640.0f * t);
    } else {
        end = operation_page_duration_frames;
        if (operation_page_frames_left > end - 15.0) {
            t = 1.0 - (f32)(end - operation_page_frames_left) / 15.0;
            x = 320.0f - (640.0f * t);
        } else {
            t = 0.0f;
            x = 320;
        }
    }
    sq = (1.0f - t) * (1.0f - t);
    end = operation_page_duration_frames;
    if (end > operation_page_frames_left && operation_page_frames_left > end - 180) {
        operation_draw_pointer(0x1B7, 0xB1);
    }
    font_reset();
    font_enable_flags(0x80000000);
    font_set_space_scale(0.5f);
    font_set_align(9);
    font_set_pos(x, 150.0f);
    font_set_z(0.09f);
    if (main_language == LANGUAGE_JAPANESE) {
        font_set_scale(1.0f, 1.0f);
    } else {
        font_set_scale(0.8333333f, 0.8333333f);
    }
    font_set_alpha(sq);
    font_begin_text_bounds();
    font_set_vertex_callback(sprite_outline_callback);
    font_set_vertex_callback_param(5.0f);
    font_printf(operation_captions_steering[main_language]);
    font_set_vertex_callback(0);
    font_printf(operation_captions_control_your_machine_with[main_language]);
    font_printf(operation_captions_the_steering_wheel_and_the_accelerator[main_language]);
    font_draw_frame((GXColor){0xFF, 0xFF, 0xFF, 255.0f * sq}, 20.0f);
}

void operation_show_page_dash_plate(void) {
    s32 x;
    f32 t;
    f32 alpha;

    if (operation_page_frames_left < 15.0) {
        t = 1.0 - (f32)operation_page_frames_left / 15.0;
        x = (640.0f * t) + 320.0f;
    } else if (operation_page_frames_left > operation_page_duration_frames - 15.0) {
        t = 1.0 - (f32)(operation_page_duration_frames - operation_page_frames_left) / 15.0;
        x = 320.0f - (640.0f * t);
    } else {
        t = 0.0f;
        x = 320;
    }
    alpha = 1.0f - t;
    alpha = alpha * alpha;
    if (operation_page_duration_frames - 60 > operation_page_frames_left && operation_page_frames_left > operation_page_duration_frames - 180) {
        operation_draw_pointer(0x12e, 0xad);
    }
    font_reset();
    font_enable_flags(0x80000000);
    font_set_space_scale(0.5f);
    font_set_align(9);
    font_set_pos(x, 150.0f);
    font_set_z(0.09f);
    if (main_language == LANGUAGE_JAPANESE) {
        font_set_scale(1.0f, 1.0f);
    } else {
        font_set_scale(0.8333333f, 0.8333333f);
    }
    font_set_alpha(alpha);
    font_begin_text_bounds();
    font_set_vertex_callback(sprite_outline_callback);
    font_set_vertex_callback_param(5.0f);
    font_printf(operation_captions_dash_plate[main_language]);
    font_set_vertex_callback(0);
    font_printf(operation_captions_speed_will_temporarily_increase[main_language]);
    font_printf(operation_captions_when_passing_over_a_dash_plate[main_language]);
    font_draw_frame((GXColor){0xFF, 0xFF, 0xFF, 255.0f * alpha}, 20.0f);
}

void operation_show_page_normal_turn(void) {
    s32 x;
    f32 t;
    f32 a;
    if (operation_page_frames_left == operation_page_duration_frames - 1) {
        sound_se_play(0xA9120600);
    }
    if (operation_page_frames_left < 15.0) {
        t = 1.0 - (f32)operation_page_frames_left / 15.0;
        x = 320.0f + (640.0f * t);
    } else if (operation_page_frames_left > operation_page_duration_frames - 15.0) {
        t = 1.0 - (f32)(operation_page_duration_frames - operation_page_frames_left) / 15.0;
        x = 320.0f - (640.0f * t);
    } else {
        t = 0.0f;
        x = 320;
    }
    a = (1.0f - t) * (1.0f - t);
    font_reset();
    font_enable_flags((u32)1 << 31);
    font_set_space_scale(0.5f);
    font_set_align(9);
    font_set_pos(x, 150.0f);
    font_set_z(0.09f);
    if (main_language == LANGUAGE_JAPANESE) {
        font_set_scale(1.0f, 1.0f);
    } else {
        font_set_scale(0.8333333f, 0.8333333f);
    }
    font_set_alpha(a);
    font_begin_text_bounds();
    font_set_vertex_callback(sprite_outline_callback);
    font_set_vertex_callback_param(5.0f);
    font_printf(operation_captions_normal_turn[main_language]);
    font_set_vertex_callback(0);
    font_printf(operation_captions_cornering_with_the_steering[main_language]);
    font_draw_frame((GXColor){0xFF, 0xFF, 0xFF, 255.0f * a}, 20.0f);
}

void operation_show_page_slide_turn(void) {
    f32 alpha;
    f32 slide;
    f32 offset_or_remaining;
    s32 x;

    if (operation_page_frames_left == operation_page_duration_frames - 1) {
        sound_se_play(0xA9120800U);
    }
    if (operation_page_frames_left < 15.0) {
        slide = 1.0 - (f32)operation_page_frames_left / 15.0;
        offset_or_remaining = 640.0f * slide;
        x = 320.0f + offset_or_remaining;
    } else if (operation_page_frames_left > operation_page_duration_frames - 15.0) {
        slide = 1.0 - (f32)(operation_page_duration_frames - operation_page_frames_left) / 15.0;
        offset_or_remaining = 640.0f * slide;
        x = 320.0f - offset_or_remaining;
    } else {
        slide = 0.0f;
        x = 0x140;
    }
    alpha = (1.0f - slide) * (1.0f - slide);
    font_reset();
    font_enable_flags(0x80000000U);
    font_set_space_scale(0.5f);
    font_set_align(9U);
    font_set_pos(x, 150.0f);
    font_set_z(0.0900000036f);
    if (main_language == LANGUAGE_JAPANESE) {
        font_set_scale(1.0f, 1.0f);
    } else {
        font_set_scale(0.833333313f, 0.833333313f);
    }
    font_set_alpha(alpha);
    font_begin_text_bounds();
    font_set_vertex_callback(sprite_outline_callback);
    font_set_vertex_callback_param(5.0f);
    font_printf(operation_captions_slide_turn[main_language]);
    font_set_vertex_callback(0);
    font_printf(operation_captions_pull_the_paddle_while_cornering[main_language]);
    font_draw_frame((GXColor){0xFF, 0xFF, 0xFF, 255.0f * alpha}, 20.0f);
}

void operation_show_page_drift_turn(void) {
    f32 t;
    s32 x;

    if (operation_page_frames_left == operation_page_duration_frames - 1) {
        sound_se_play(0xA9120900);
    }
    if (operation_page_frames_left < 15.0) {
        t = 1.0 - (f32)operation_page_frames_left / 15.0;
        x = 320.0f + (640.0f * t);
    } else if (operation_page_frames_left > operation_page_duration_frames - 15.0) {
        t = 1.0 - (f32)(operation_page_duration_frames - operation_page_frames_left) / 15.0;
        x = 320.0f - (640.0f * t);
    } else {
        t = 0.0f;
        x = 320;
    }
    font_reset();
    t = (1.0f - t) * (1.0f - t);
    font_enable_flags(0x80000000);
    font_set_space_scale(0.3f);
    font_set_align(9);
    font_set_pos(x, 150.0f);
    font_set_z(0.09f);
    if (main_language == LANGUAGE_JAPANESE) {
        font_set_scale(1.0f, 1.0f);
    } else {
        font_set_scale(0.8333333f, 0.8333333f);
    }
    font_set_alpha(t);
    font_begin_text_bounds();
    font_set_vertex_callback(sprite_outline_callback);
    font_set_vertex_callback_param(5.0f);
    font_printf(operation_captions_drift_turn[main_language]);
    font_set_vertex_callback(0);
    font_printf(operation_captions_brake_before_you_enter_the_curve[main_language]);
    font_printf(operation_captions_stepped_on_then_turn_the_steering[main_language]);
    font_draw_frame((GXColor){0xFF, 0xFF, 0xFF, 255.0f * t}, 20.0f);
}

void operation_show_page_booster(void) {
    s32 x;
    f32 t;
    f32 alpha;
    if (operation_page_frames_left == operation_page_duration_frames - 1)
        sound_se_play(0xA9120100);
    if (operation_page_frames_left < 15.0) {
        t = 1.0 - (f32)operation_page_frames_left / 15.0;
        x = 320.0f + (640.0f * t);
    } else if (operation_page_frames_left > operation_page_duration_frames - 15.0) {
        t = 1.0 - (f32)(operation_page_duration_frames - operation_page_frames_left) / 15.0;
        x = 320.0f - (640.0f * t);
    } else {
        t = 0.0f;
        x = 320;
    }
    alpha = (1.0f - t) * (1.0f - t);
    font_reset();
    font_enable_flags(0x80000000);
    font_set_space_scale(0.5f);
    font_set_align(9);
    font_set_pos(x, 150.0f);
    font_set_z(0.09f);
    if (main_language == LANGUAGE_JAPANESE) font_set_scale(1.0f, 1.0f);
    else font_set_scale(0.8333333f, 0.8333333f);
    font_set_alpha(alpha);
    font_begin_text_bounds();
    font_set_vertex_callback(sprite_outline_callback);
    font_set_vertex_callback_param(5.0f);
    font_printf(operation_captions_booster[main_language]);
    font_set_vertex_callback(0);
    font_printf(operation_captions_the_speed_of_the_machine_will[main_language]);
    font_printf(operation_captions_increase_by_pressing_the_boost_button[main_language]);
    font_draw_frame((GXColor){255, 255, 255, (255.0f * alpha)}, 20.0f);
}

void operation_show_page_booster_energy(void) {
    f32 t;
    f32 alpha;
    s32 x;
    if (operation_page_frames_left == operation_page_duration_frames - 1) {
        sound_se_play(0xA9120C00);
    }
    if (operation_page_frames_left < 15.0) {
        t = 1.0 - (f32)operation_page_frames_left / 15.0;
        x = 320.0f + (640.0f * t);
    } else if (operation_page_frames_left > operation_page_duration_frames - 15.0) {
        t = 1.0 - (f32)(operation_page_duration_frames - operation_page_frames_left) / 15.0;
        x = 320.0f - (640.0f * t);
    } else {
        t = 0.0f;
        x = 320;
    }
    alpha = (1.0f - t) * (1.0f - t);
    font_reset();
    font_enable_flags(0x80000000);
    font_set_space_scale(0.5f);
    font_set_align(9);
    font_set_pos(x, 150.0f);
    font_set_z(0.09f);
    if (main_language == LANGUAGE_JAPANESE) {
        font_set_scale(1.0f, 1.0f);
    } else {
        font_set_scale(0.8333333f, 0.8333333f);
    }
    font_set_alpha(alpha);
    font_begin_text_bounds();
    font_printf(operation_captions_use_the_booster_as_many_times[main_language]);
    font_printf(operation_captions_however_usage_depletes_the_energy[main_language]);
    font_draw_frame((GXColor){0xFF, 0xFF, 0xFF, 255.0f * alpha}, 20.0f);
    if (operation_page_frames_left < 240 && operation_page_frames_left > 0) {
        operation_draw_pointer(505, 394);
    }
}

void operation_show_page_energy_meter(void) {
    s32 x;
    f32 t;
    f32 alpha;
    if (operation_page_frames_left == operation_page_duration_frames - 1)
        sound_se_play(0xA9120200);
    if (operation_page_frames_left < 15.0) {
        t = 1.0 - (f32)operation_page_frames_left / 15.0;
        x = 320.0f + (640.0f * t);
    } else if (operation_page_frames_left > operation_page_duration_frames - 15.0) {
        t = 1.0 - (f32)(operation_page_duration_frames - operation_page_frames_left) / 15.0;
        x = 320.0f - (640.0f * t);
    } else {
        t = 0.0f;
        x = 320;
    }
    alpha = (1.0f - t) * (1.0f - t);
    font_reset();
    font_enable_flags(0x80000000);
    font_set_space_scale(0.5f);
    font_set_align(9);
    font_set_pos(x, 150.0f);
    font_set_z(0.09f);
    if (main_language == LANGUAGE_JAPANESE) font_set_scale(1.0f, 1.0f);
    else font_set_scale(0.8333333f, 0.8333333f);
    font_set_alpha(alpha);
    font_begin_text_bounds();
    font_set_vertex_callback(sprite_outline_callback);
    font_set_vertex_callback_param(5.0f);
    font_printf(operation_captions_energy_meter[main_language]);
    font_set_vertex_callback(0);
    font_printf(operation_captions_no_energy_no_boost[main_language]);
    font_printf(operation_captions_energy_zero_cannot_use[main_language]);
    font_draw_frame((GXColor){255, 255, 255, (255.0f * alpha)}, 20.0f);
    operation_draw_pointer(505, 394);
}

void operation_show_page_pit(void) {
    s32 x;
    f32 t, alpha;

    if (operation_page_frames_left == operation_page_duration_frames - 1)
        sound_se_play(0xA9120300);
    if (operation_page_frames_left < 15.0) {
        t = 1.0 - (f32)operation_page_frames_left / 15.0;
        x = 320.0f + (640.0f * t);
    } else if (operation_page_frames_left > operation_page_duration_frames - 15.0) {
        t = 1.0 - (f32)(operation_page_duration_frames - operation_page_frames_left) / 15.0;
        x = 320.0f - (640.0f * t);
    } else {
        t = 0.0f;
        x = 320;
    }
    alpha = (1.0f - t) * (1.0f - t);
    font_reset();
    font_enable_flags(0x80000000);
    font_set_space_scale(0.5f);
    font_set_align(9);
    font_set_pos(x, 150.0f);
    font_set_z(0.09f);
    if (main_language == LANGUAGE_JAPANESE) font_set_scale(1.0f, 1.0f);
    else font_set_scale(0.8333333f, 0.8333333f);
    font_set_alpha(alpha);
    font_begin_text_bounds();
    font_set_vertex_callback(sprite_outline_callback);
    font_set_vertex_callback_param(5.0f);
    font_printf(operation_captions_pit[main_language]);
    font_set_vertex_callback(0);
    font_printf(operation_captions_energy_can_be_replenished[main_language]);
    font_printf(operation_captions_by_traveling_through_the_pit_area[main_language]);
    font_draw_frame((GXColor){255, 255, 255, 255.0f * alpha}, 20.0f);
    operation_draw_pointer(505, 394);
}

void operation_show_page_jump(void) {
    s32 x;
    f32 t;
    f32 alpha;
    if (operation_page_frames_left < 15.0) {
        t = 1.0 - (f32)operation_page_frames_left / 15.0;
        x = 320.0f + (640.0f * t);
    } else if (operation_page_frames_left > operation_page_duration_frames - 15.0) {
        t = 1.0 - (f32)(operation_page_duration_frames - operation_page_frames_left) / 15.0;
        x = 320.0f - (640.0f * t);
    } else {
        t = 0.0f;
        x = 320;
    }
    alpha = (1.0f - t) * (1.0f - t);
    font_reset();
    font_enable_flags(0x80000000);
    font_set_space_scale(0.5f);
    font_set_align(9);
    font_set_pos(x, 150.0f);
    font_set_z(0.09f);
    if (main_language == LANGUAGE_JAPANESE) font_set_scale(1.0f, 1.0f);
    else font_set_scale(0.8333333f, 0.8333333f);
    font_set_alpha(alpha);
    font_begin_text_bounds();
    font_set_vertex_callback(sprite_outline_callback);
    font_set_vertex_callback_param(5.0f);
    font_printf(operation_captions_jump[main_language]);
    font_set_vertex_callback(0);
    font_printf(operation_captions_pull_or_press_the_steering_wheel[main_language]);
    font_printf(operation_captions_adjust_your_leap_and_landing_point[main_language]);
    font_draw_frame((GXColor){255, 255, 255, (255.0f * alpha)}, 20.0f);
    operation_draw_pointer(0x1b7, 0xb1);
}

void operation_show_page_dummy(void) {
}

void operation_watch_init(void) {
    game_replay_event_reader = operation_read_replay_events;
    operation_frame = 0;
    operation_page_frames_left = 0;
    operation_is_paused = 0;
    operation_page = -1;
    operation_flash_frames = 0;
}

void operation_watch_exit(void) {
    s32 i;
    s32 j;

    load_cancel_all();
    load_free_unlocked_slots();
    for (i = 0; i < 9; i++) {
        if (operation_replay_data[i] != 0) {
            alloc_free_to_heap(__OSCurrHeap, operation_replay_data[i], "operation.c", 1975);
            operation_replay_data[i] = 0;
        }
        if (operation_demo_car_data[i] != 0) {
            alloc_free_to_heap(__OSCurrHeap, operation_demo_car_data[i], "operation.c", 1979);
            operation_demo_car_data[i] = 0;
        }
        if (operation_demo_progress_data[i] != 0) {
            alloc_free_to_heap(__OSCurrHeap, operation_demo_progress_data[i], "operation.c", 1983);
            operation_demo_progress_data[i] = 0;
        }
        if (operation_demo_curve_cache_data[i] != 0) {
            alloc_free_to_heap(__OSCurrHeap, operation_demo_curve_cache_data[i], "operation.c", 1987);
            operation_demo_curve_cache_data[i] = 0;
        }
        for (j = 0; j < 4; j++) {
            if (operation_demo_track_query_data[i][j] != 0) {
                alloc_free_to_heap(__OSCurrHeap, operation_demo_track_query_data[i][j], "operation.c", 1992);
                operation_demo_track_query_data[i][j] = 0;
            }
        }
    }
}

/* The help pages of the guide, in cue order. */
static void (*operation_pages[13])(void) = {
    operation_show_page_accelerator,
    operation_show_page_air_brake,
    operation_show_page_steering,
    operation_show_page_dash_plate,
    operation_show_page_normal_turn,
    operation_show_page_slide_turn,
    operation_show_page_drift_turn,
    operation_show_page_booster,
    operation_show_page_booster_energy,
    operation_show_page_energy_meter,
    operation_show_page_pit,
    operation_show_page_jump,
    operation_show_page_dummy,
};
static OpCue operation_page_cues[13] = {
    {100, 120, 0, 0},
    {240, 120, 0, 0},
    {470, 180, 0, 0},
    {730, 300, 1, 180},
    {1060, 300, 1, 150},
    {1420, 300, 1, 150},
    {1780, 300, 1, 150},
    {2200, 300, 1, 180},
    {2500, 150, 0, 0},
    {2730, 240, 1, 150},
    {2930, 240, 1, 120},
    {3220, 240, 1, 150},
    {3480, -1, 0, 0},
};
static OpReplay operation_replays[9] = {
    {"run_stop", 1},
    {"left_right", 390},
    {"dash_plate", 720},
    {"normal_turn", 1050},
    {"slide_turn", 1410},
    {"drift_turn", 1770},
    {"boost", 2130},
    {"boost_energy_pit", 2700},
    {"jump", 3180},
};
static char operation_str_guide_start_jpn[] = "\221\200\215\354\220\340\226\276\202\360\202\315\202\266\202\337\202\334\202\267(\211\274)";  /* not referenced by any retail function */


void operation_watch_main(void) {
    RaceState work;
    OpMtx place_mtx, aim_mtx;
    LightDef light;
    OpVec view_axis, model_dir;
    f32 quat[4];
    TrackQuery *save_b, *save_c, *save_d, *save_e;
    OpReplay *replay;
    u32 *size;
    u8 **data;
    u8 **machine_data;
    u8 *(*track_query_data)[4];
    u8 **curve_cache;
    u8 **progress_data;
    s32 i;
    CarBody *machine;
    void *save_a;
    CurveCache *save_f;
    CarProgress *save_g;
    OpCue *cue;
    s32 j;
    void *model0, *model1, *model2, *model3, *model4, *model5, *model6, *model7;
    f32 a, b, c, d, e;
    f32 scale;
    LightDef *src;

    game_get_race_state(&work);
    if (operation_page_frames_left <= 0) game_set_pause_flag(0);
    {
        size = operation_demo_replay_sizes;
        data = operation_replay_data;
        machine_data = operation_demo_car_data;
        replay = operation_replays;
        track_query_data = operation_demo_track_query_data;
        curve_cache = operation_demo_curve_cache_data;
        progress_data = operation_demo_progress_data;
        for (i = 0; i < 9; i++, replay++, size++, data++, machine_data++, track_query_data++, curve_cache++, progress_data++) {
            if (operation_frame == replay->frame) {
                mem_util_copy(operation_stream, data[0], size[0]);
                operation_read_replay(0);
                machine = car_get_body(0);
                save_a = machine->cpu_driver; save_b = machine->track_queries[0]; save_c = machine->track_queries[1]; save_d = machine->track_queries[2]; save_e = machine->track_queries[3]; save_f = machine->curve_cache; save_g = machine->progress;
                mem_util_copy(machine, machine_data[0], sizeof(CarBody));
                machine->cpu_driver = save_a; machine->track_queries[0] = save_b; machine->track_queries[1] = save_c; machine->track_queries[2] = save_d; machine->track_queries[3] = save_e; machine->curve_cache = save_f; machine->progress = save_g;
                mem_util_copy(machine->track_queries[0], track_query_data[0][0], sizeof(TrackQuery));
                mem_util_copy(machine->track_queries[1], track_query_data[0][1], sizeof(TrackQuery));
                mem_util_copy(machine->track_queries[2], track_query_data[0][2], sizeof(TrackQuery));
                mem_util_copy(machine->track_queries[3], track_query_data[0][3], sizeof(TrackQuery));
                mem_util_copy(machine->curve_cache, curve_cache[0], sizeof(CurveCache));
                mem_util_copy(machine->progress, progress_data[0], sizeof(CarProgress));
                car_phys_clear_course_state(machine);
                burner_reset_car(machine);
                game_replay_event_reader();
                replay_set_mode(1);
                replay_init_playback();
                replay_start();
                camera_reset_first_view();
                pad_update();
            }
        }
    }
    if (game_run_frame()) {
        mode_next_submode = SMD_TITLE_RANKING;
        return;
    }
    hud_flags[0] |= 0x40000000;
    hud_draw_energy_meter_for_operation(0);
    if (operation_frame > 3 && operation_guide_music_started == 0) {
        sound_bgm_play(sound_streams->bgm, 0x34);
        operation_guide_music_started = 1;
    }
    {
        cue = operation_page_cues;
        for (j = 0; j < 13; j++, cue++) {
            if (operation_frame == cue->frame && cue->duration == -1) {
                operation_frame = 59940;
            } else if (operation_frame == cue->frame) {
                s32 timer, pause, duration;
                duration = cue->duration;
                pause = cue->pause;
                timer = cue->timer;
                operation_page_frames_left = duration;
                operation_page_duration_frames = duration;
                operation_is_paused = pause;
                operation_pause_cue_timer = timer;
                operation_page = j;
                if (pause) game_set_pause_flag(1);
            }
        }
    }
    if (operation_is_paused && operation_pause_cue_timer <= 0) {
        game_set_pause_flag(0);
        operation_is_paused = 0;
        operation_pause_cue_timer = 0;
    }
    operation_pause_cue_timer--;
    if (operation_page_frames_left > 0) {
        operation_page_frames_left--;
        if (operation_page >= 0 && operation_page < 13) operation_pages[operation_page]();
    }
    if (operation_frame > 59940)
        screen_fade_set_alpha((operation_frame - 59940) / 60.0f);
    if (operation_frame > 60000) {
        screen_fade_set_alpha(1.0f);
        game_request_immediate_exit();
    }
    src = &light_menu_def;
    operation_frame++;
    a = pad_analog[0].steer;
    b = pad_analog[0].pitch;
    c = pad_analog[0].slide;
    d = pad_analog[0].accel;
    e = pad_analog[0].brake;
    light = *src;
    if (main_language == LANGUAGE_JAPANESE && !scene_models[SCENE_MODELS_OPERATION]) return;
    if (main_language != LANGUAGE_JAPANESE && !scene_models[SCENE_MODELS_OPERATION_US]) return;
    if (main_language == LANGUAGE_JAPANESE) {
        model0 = scene_models[SCENE_MODELS_OPERATION]->entries[0].model; model1 = scene_models[SCENE_MODELS_OPERATION]->entries[2].model;
        model2 = scene_models[SCENE_MODELS_OPERATION]->entries[3].model; model3 = scene_models[SCENE_MODELS_OPERATION]->entries[4].model;
        model4 = scene_models[SCENE_MODELS_OPERATION]->entries[5].model; model5 = scene_models[SCENE_MODELS_OPERATION]->entries[6].model;
        model6 = scene_models[SCENE_MODELS_OPERATION]->entries[12].model; model7 = scene_models[SCENE_MODELS_OPERATION]->entries[11].model;
    } else {
        model0 = scene_models[SCENE_MODELS_OPERATION_US]->entries[0].model; model1 = scene_models[SCENE_MODELS_OPERATION_US]->entries[2].model;
        model2 = scene_models[SCENE_MODELS_OPERATION_US]->entries[3].model; model3 = scene_models[SCENE_MODELS_OPERATION_US]->entries[4].model;
        model4 = scene_models[SCENE_MODELS_OPERATION_US]->entries[5].model; model5 = scene_models[SCENE_MODELS_OPERATION_US]->entries[6].model;
        model6 = scene_models[SCENE_MODELS_OPERATION_US]->entries[12].model; model7 = scene_models[SCENE_MODELS_OPERATION_US]->entries[11].model;
    }
    {
        f32 factor = 0.7f;
        light.dir[0] = (src->dir[0] * factor) - (src->dir[1] * factor);
        light.dir[1] = (src->dir[0] * factor) + (src->dir[1] * factor);
    }
    light.dir[2] = src->dir[2];
    CalcSingleLight(&light);
    scale = 0.01f / (240.0f / mathutil_tan(0x1000));
    save_perspective();
    set_perspective(45.0f, get_aspect_ratio(), 0.001f, 100.0f);
    {
        static const OpVec view_axis_init = {0.0f, 0.0f, 1.0f};
        view_axis = view_axis_init;
    }
    {
        OpVec new_dir = {0.0f, 0.0f, 0.01f};
        new_dir.x = -200.0f * scale;
        new_dir.y = 120.0f * scale;
        model_dir = new_dir;
    }
    mathutil_vec_normalize_len(&model_dir);
    mathutil_quat_from_two_vecs(quat, &view_axis, &model_dir);
    mathutil_mtxA_from_quat(quat);
    mathutil_mtxA_to_mtx(&aim_mtx);
    mathutil_mtxA_from_identity();
    mathutil_mtxA_translate_xyz(200.0f * scale, -120.0f * scale, -0.01f);
    mathutil_mtxA_scale_uniform(10.0f * scale);
    mathutil_mtxA_to_mtx(&place_mtx);
    mathutil_mtxA_from_mtx(&place_mtx);
    gxutil_load_pos_nrm_mtxA();
    if (model3) objput_draw_model_immediate(model3);
    objput_set_mul_color(1.0f, 1.0 - PPC_FABS(d), 1.0 - PPC_FABS(d), 1.0f);
    mathutil_mtxA_from_mtx(&place_mtx);
    mathutil_mtxA_rotate_x(-10240.0f * d);
    mathutil_mtxA_translate_xyz(1.8f, 0.0f, 0.0f);
    gxutil_load_pos_nrm_mtxA();
    if (model0) objput_draw_model_immediate(model0);
    objput_set_mul_color(1.0f, 1.0f, 1.0f, 1.0f);
    objput_set_mul_color(1.0f, 1.0 - PPC_FABS(e), 1.0 - PPC_FABS(e), 1.0f);
    mathutil_mtxA_from_mtx(&place_mtx);
    mathutil_mtxA_rotate_x(-10240.0f * e);
    mathutil_mtxA_translate_xyz(-1.8f, 0.0f, 0.0f);
    gxutil_load_pos_nrm_mtxA();
    if (model4) objput_draw_model_immediate(model4);
    objput_set_mul_color(1.0f, 1.0f, 1.0f, 1.0f);
    {
        static const OpVec view_axis_init = {0.0f, 0.0f, 1.0f};
        view_axis = view_axis_init;
    }
    {
        OpVec new_dir = {0.0f, 0.0f, 0.01f};
        new_dir.x = -200.0f * scale;
        new_dir.y = -20.0f * scale;
        model_dir = new_dir;
    }
    mathutil_vec_normalize_len(&model_dir);
    mathutil_quat_from_two_vecs(quat, &view_axis, &model_dir);
    mathutil_mtxA_from_quat(quat);
    mathutil_mtxA_to_mtx(&aim_mtx);
    mathutil_mtxA_from_identity();
    mathutil_mtxA_translate_xyz(200.0f * scale, 20.0f * scale, -0.01f);
    mathutil_mtxA_rotate_z(-4096.0f * a);
    mathutil_mtxA_rotate_x(-2048.0f * b);
    mathutil_mtxA_scale_uniform(10.0f * scale);
    mathutil_mtxA_to_mtx(&place_mtx);
    gxutil_load_pos_nrm_mtxA();
    if (model5) objput_draw_model_immediate(model5);
    if (c > 0.0f) objput_set_mul_color(1.0f, 1.0 - PPC_FABS(c), 1.0 - PPC_FABS(c), 1.0f);
    mathutil_mtxA_from_mtx(&place_mtx);
    mathutil_mtxA_translate_xyz(1.1f, 0.0f, -0.51f);
    if (c > 0.0f) mathutil_mtxA_rotate_y(4096.0f * c);
    if (model6) objput_draw_model_immediate(model6);
    objput_set_mul_color(1.0f, 1.0f, 1.0f, 1.0f);
    if (c < 0.0f) objput_set_mul_color(1.0f, 1.0 - PPC_FABS(c), 1.0 - PPC_FABS(c), 1.0f);
    mathutil_mtxA_from_mtx(&place_mtx);
    mathutil_mtxA_translate_xyz(-1.1f, 0.0f, -0.51f);
    if (c < 0.0f) mathutil_mtxA_rotate_y(4096.0f * c);
    if (model7) objput_draw_model_immediate(model7);
    objput_set_mul_color(1.0f, 1.0f, 1.0f, 1.0f);
    if ((pad_new_requests[0] >> 6) & 1) operation_flash_frames = 5;
    if (operation_flash_frames > 0) {
        objput_set_add_color(0.8f, 0.8f, 0.8f, 0.8f);
        operation_flash_frames--;
    }
    mathutil_mtxA_from_mtx(&place_mtx);
    gxutil_load_pos_nrm_mtxA();
    if (model1) objput_draw_model_immediate(model1);
    mathutil_mtxA_from_mtx(&place_mtx);
    gxutil_load_pos_nrm_mtxA();
    if (operation_flash_frames > 0) {
        objput_set_add_color(0.8f, 0.8f, 0.8f, 0.8f);
    }
    objput_draw_model_immediate(model2);
    objput_set_add_color(0.0f, 0.0f, 0.0f, 0.0f);
    restore_perspective();
}

void operation_menu_init(void) {
    OpReplay *replay;
    u32 *size;
    u8 **data;
    u8 **machine_data;
    u8 **progress_data;
    u8 **curve_cache;
    u8 **track_query_data;
    u8 res[0x5c];
    u8 buf[0xfc];
    s32 i;
    uintptr_t base;
    s32 j;
    uintptr_t dest;

    debug_text_clear();
    fade_stop();
    screen_fade_set_alpha(0.0f);
    system_cursor.countdown = 1200;
    replay = operation_replays;
    size = operation_demo_replay_sizes;
    data = operation_replay_data;
    machine_data = operation_demo_car_data;
    progress_data = operation_demo_progress_data;
    curve_cache = operation_demo_curve_cache_data;
    track_query_data = operation_demo_track_query_data[0];
    for (i = 0; i < 9; i++) {
        sprintf((char *)buf, "operation/op_rep_%s.bin", replay->name);
        if (load_open((const char *)buf, res) != 0) {
            size[0] = load_get_size(res);
            data[0] = (u8 *)alloc_zeroed_from_heap(__OSCurrHeap, size[0], "operation.c", 2454);
            DCFlushRange(data[0], size[0] + 32);
            load_read(res, data[0], (size[0] + 31) & ~31, 0);
            load_close(res);
        }
        sprintf((char *)buf, "operation/op_fzc_%s.bin", replay->name);
        if (load_open((const char *)buf, res) != 0) {
            machine_data[0] = (u8 *)alloc_zeroed_from_heap(__OSCurrHeap, sizeof(CarBody), "operation.c", 2472);
            progress_data[0] = (u8 *)alloc_zeroed_from_heap(__OSCurrHeap, sizeof(CarProgress), "operation.c", 2473);
            curve_cache[0] = (u8 *)alloc_zeroed_from_heap(__OSCurrHeap, sizeof(CurveCache), "operation.c", 2474);
            for (j = 0; j < 4; j++) {
                track_query_data[j] = (u8 *)alloc_zeroed_from_heap(__OSCurrHeap, sizeof(TrackQuery), "operation.c", 2476);
            }
            load_read(res, operation_stream, (load_get_size(res) + 31) & ~31, 0);
            load_close(res);
            base = (uintptr_t)operation_stream;
            mem_util_copy(machine_data[0], (void *)base, 0x5a0);
            mem_util_copy(progress_data[0], (void *)(base + 0x5a0), 0x1fc);
            dest = base + 0x79c;
            for (j = 0; j < 4; j++) {
                mem_util_copy(track_query_data[j], (void *)dest, 0xc0);
                dest += 0xc0;
            }
            mem_util_copy(curve_cache[0], (void *)dest, 0x194);
        }
        replay++;
        size++;
        data++;
        machine_data++;
        progress_data++;
        curve_cache++;
        track_query_data += 4;
    }
}

void operation_menu_main(void) {
    mem_util_copy(operation_stream, operation_replay_data[0], operation_demo_replay_sizes[0]);
    operation_read_replay(1);
}

void operation_menu_exit(void) {
}

/* Animation curves of the card pages (x, y, z, scale, and the two blend curves). */
static BackgroundCurveKey license_card_ax_exchange_keys_x[17] = {
    {2, 0.0f, -177.00002f, 0.0f, 0.0f},
    {2, 0.2f, -184.29779f, -111.64445f, -111.64445f},
    {2, 0.266667f, -194.14139f, -180.8272f, -180.8272f},
    {2, 0.333333f, -207.04805f, -179.88008f, -179.88008f},
    {2, 0.383333f, -213.26259f, -30.940248f, -30.940248f},
    {2, 0.416667f, -210.7446f, 244.74016f, 244.74016f},
    {2, 0.433333f, -204.91837f, 532.42267f, 532.42267f},
    {2, 0.45f, -192.99718f, 1015.92413f, 1015.92413f},
    {2, 0.466667f, -171.05423f, 1586.4982f, 1586.4982f},
    {2, 0.5f, -106.00941f, 1985.25f, 1985.25f},
    {2, 0.516667f, -73.93891f, 1801.9858f, 1801.9858f},
    {2, 0.55f, -21.404093f, 1388.5887f, 1388.5887f},
    {2, 0.583333f, 19.791256f, 1107.8204f, 1107.8204f},
    {2, 0.616667f, 53.020123f, 898.4202f, 898.4202f},
    {2, 0.683333f, 101.78193f, 583.99713f, 583.99713f},
    {2, 0.766667f, 137.99571f, 303.45953f, 303.45953f},
    {2, 1.0f, 160.00002f, 0.0f, 0.0f},
};
static BackgroundCurveKey license_card_ax_exchange_keys_y[16] = {
    {2, 0.0f, 138.0f, 0.0f, 0.0f},
    {2, 0.183333f, 125.271f, -216.68176f, -216.68176f},
    {2, 0.35f, 42.899998f, -856.38934f, -856.38934f},
    {2, 0.4f, -6.801069f, -1132.3663f, -1132.3663f},
    {2, 0.416667f, -26.424244f, -1213.1177f, -1213.1177f},
    {2, 0.433333f, -47.238323f, -1248.5437f, -1248.5437f},
    {2, 0.45f, -68.042366f, -1121.5836f, -1121.5836f},
    {2, 0.466667f, -84.62444f, -691.1536f, -691.1536f},
    {2, 0.483333f, -91.08082f, -87.94076f, -87.94076f},
    {2, 0.516667f, -77.706764f, 675.6911f, 675.6911f},
    {2, 0.533333f, -65.032745f, 794.5109f, 794.5109f},
    {2, 0.566667f, -37.285107f, 824.327f, 824.327f},
    {2, 0.6f, -10.870999f, 748.455f, 748.455f},
    {2, 0.666667f, 32.131477f, 538.3303f, 538.3303f},
    {2, 0.75f, 66.58791f, 298.7617f, 298.7617f},
    {2, 1.0f, 9e+01f, 0.0f, 0.0f},
};
static BackgroundCurveKey license_card_ax_exchange_keys_z[2] = {
    {2, 0.0f, 0.0f, 0.0f, 0.0f},
    {2, 1.0f, 0.0f, 0.0f, 0.0f},
};
static BackgroundCurveKey license_card_ax_exchange_keys_scale[3] = {
    {2, 0.0f, 0.0f, 0.0f, 0.0f},
    {2, 0.580228f, 0.795051f, 1.0f, 1.0f},
    {2, 1.0f, 1.0f, 0.0f, 0.0f},
};
static BackgroundCurveKey license_card_ax_exchange_keys_unread[3] = {
    {2, 0.0f, 0.5f, 0.0f, 0.0f},
    {2, 0.5f, 0.5f, 0.0f, 0.0f},
    {2, 1.0f, 0.5f, 0.0f, 0.0f},
};
static BackgroundCurve license_card_ax_exchange_curves[5] = {
    {17, license_card_ax_exchange_keys_x},
    {16, license_card_ax_exchange_keys_y},
    {2, license_card_ax_exchange_keys_z},
    {3, license_card_ax_exchange_keys_scale},
    {3, license_card_ax_exchange_keys_unread},
};
static BackgroundCurveKey license_card_original_machine_keys_x[10] = {
    {2, 0.0f, -161.49538f, 0.0f, 0.0f},
    {2, 0.2f, -155.60663f, 82.429054f, 82.429054f},
    {2, 0.266667f, -147.56592f, 173.49886f, 173.49886f},
    {2, 0.316667f, -135.70575f, 318.16455f, 318.16455f},
    {2, 0.383333f, -105.47284f, 594.67554f, 594.67554f},
    {2, 0.483333f, -26.658165f, 961.6803f, 961.6803f},
    {2, 0.516667f, 6.137211f, 943.4238f, 943.4238f},
    {2, 0.583333f, 60.092823f, 688.85876f, 688.85876f},
    {2, 0.716667f, 126.328926f, 330.98026f, 330.98026f},
    {2, 1.0f, 160.1824f, 0.0f, 0.0f},
};
static BackgroundCurveKey license_card_original_machine_keys_y[9] = {
    {2, 0.0f, 90.093445f, 0.0f, 0.0f},
    {2, 0.216667f, 73.16291f, -205.13216f, -205.13216f},
    {2, 0.283333f, 56.18966f, -297.7627f, -297.7627f},
    {2, 0.4f, 23.881685f, -168.21928f, -168.21928f},
    {2, 0.483333f, 22.539864f, 153.79956f, 153.79956f},
    {2, 0.55f, 38.971466f, 281.70392f, 281.70392f},
    {2, 0.6f, 52.64627f, 257.01224f, 257.01224f},
    {2, 0.7f, 73.69887f, 162.1952f, 162.1952f},
    {2, 1.0f, 91.408676f, 0.0f, 0.0f},
};
static BackgroundCurveKey license_card_original_machine_keys_z[2] = {
    {2, 0.0f, 0.0f, 0.0f, 0.0f},
    {2, 1.0f, 0.0f, 0.0f, 0.0f},
};
static BackgroundCurveKey license_card_original_machine_keys_scale[3] = {
    {2, 0.0f, 0.0f, 0.0f, 0.0f},
    {2, 0.649339f, 0.858503f, 1.0f, 1.0f},
    {2, 1.0f, 1.0f, 0.0f, 0.0f},
};
static BackgroundCurveKey license_card_original_machine_keys_unread[3] = {
    {2, 0.0f, 0.5f, 0.0f, 0.0f},
    {2, 0.5f, 0.5f, 0.0f, 0.0f},
    {2, 1.0f, 0.5f, 0.0f, 0.0f},
};
static BackgroundCurve license_card_original_machine_curves[5] = {
    {10, license_card_original_machine_keys_x},
    {9, license_card_original_machine_keys_y},
    {2, license_card_original_machine_keys_z},
    {3, license_card_original_machine_keys_scale},
    {3, license_card_original_machine_keys_unread},
};
static BackgroundCurveKey license_card_variations_keys_x[15] = {
    {2, 0.0f, -71.0f, 0.0f, 0.0f},
    {2, 0.216667f, -88.80731f, -272.35635f, -272.35635f},
    {2, 0.283333f, -113.4f, -470.6827f, -470.6827f},
    {2, 0.316667f, -130.77267f, -567.2658f, -567.2658f},
    {2, 0.35f, -150.88936f, -620.15173f, -620.15173f},
    {2, 0.383333f, -170.8685f, -510.8762f, -510.8762f},
    {2, 0.416667f, -181.87267f, -47.468266f, -47.468266f},
    {2, 0.45f, -169.95003f, 908.45355f, 908.45355f},
    {2, 0.466667f, -149.58589f, 1516.7302f, 1516.7302f},
    {2, 0.5f, -85.02881f, 1999.0741f, 1999.0741f},
    {2, 0.516667f, -52.756557f, 1788.7354f, 1788.7354f},
    {2, 0.566667f, 18.222612f, 1146.8055f, 1146.8055f},
    {2, 0.633333f, 79.23173f, 728.847f, 728.847f},
    {2, 0.766667f, 141.97197f, 262.5364f, 262.5364f},
    {2, 1.0f, 160.00002f, 0.0f, 0.0f},
};
static BackgroundCurveKey license_card_variations_keys_y[17] = {
    {2, 0.0f, 9e+01f, 0.0f, 0.0f},
    {2, 0.216667f, 76.83815f, -203.32216f, -203.32216f},
    {2, 0.316667f, 43.453022f, -502.0282f, -502.0282f},
    {2, 0.383333f, -2.396483f, -935.5528f, -935.5528f},
    {2, 0.416667f, -38.627026f, -1217.5443f, -1217.5443f},
    {2, 0.433333f, -59.84807f, -1281.3187f, -1281.3187f},
    {2, 0.45f, -81.33765f, -1186.1992f, -1186.1992f},
    {2, 0.466667f, -99.38804f, -805.1299f, -805.1299f},
    {2, 0.483333f, -108.17531f, -185.60052f, -185.60052f},
    {2, 0.5f, -105.57472f, 402.07812f, 402.07812f},
    {2, 0.516667f, -94.772705f, 758.0333f, 758.0333f},
    {2, 0.533333f, -80.30692f, 908.2088f, 908.2088f},
    {2, 0.55f, -64.499054f, 949.7517f, 949.7517f},
    {2, 0.583333f, -33.362717f, 891.8599f, 891.8599f},
    {2, 0.65f, 18.374249f, 652.30133f, 652.30133f},
    {2, 0.716667f, 53.875824f, 419.70862f, 419.70862f},
    {2, 1.0f, 9e+01f, 0.0f, 0.0f},
};
static BackgroundCurveKey license_card_variations_keys_z[2] = {
    {2, 0.0f, 0.0f, 0.0f, 0.0f},
    {2, 1.0f, 0.0f, 0.0f, 0.0f},
};
static BackgroundCurveKey license_card_variations_keys_scale[3] = {
    {2, 0.0f, 0.0f, 0.0f, 0.0f},
    {2, 0.5f, 0.717514f, 1.33686f, 1.33686f},
    {2, 1.0f, 1.0f, 0.0f, 0.0f},
};
static BackgroundCurveKey license_card_variations_keys_unread[3] = {
    {2, 0.0f, 0.5f, 0.0f, 0.0f},
    {2, 0.5f, 0.5f, 0.0f, 0.0f},
    {2, 1.0f, 0.5f, 0.0f, 0.0f},
};
static BackgroundCurve license_card_variations_curves[5] = {
    {15, license_card_variations_keys_x},
    {17, license_card_variations_keys_y},
    {2, license_card_variations_keys_z},
    {3, license_card_variations_keys_scale},
    {3, license_card_variations_keys_unread},
};

/* The card pages of the attract sequence: handler, length and duration of each page. */
static void (*license_card_pages[11])(void) = {
    license_card_show_page_variations,
    license_card_show_page_original_machine,
    license_card_show_page_pilot_points,
    license_card_show_page_parts_exchange,
    license_card_show_page_saved_data,
    license_card_fade_to_internet_ranking,
    license_card_show_page_password,
    license_card_show_page_internet_ranking,
    license_card_fade_to_memcard,
    license_card_show_page_ax_exchange,
    license_card_show_page_machine_data,
};
static s32 license_card_page_lengths[11] = {480, 480, 480, 480, 480, 30, 300, 300, 30, 480, 480};
static s32 license_card_page_durations[11] = {480, 480, 480, 480, 480, 30, 300, 300, 30, 480, 480};
static s32 license_card_page_count = 11;

/* Card page text: English, German, French, Spanish, Italian, Japanese. */
static char *operation_captions_card_variations[6] = {"A total of 40 + alpha card variations.", "", "", "", "", "\203J\201[\203h\202\315\221S\225\224\202\305" "41\216\355\227\336+\203\277\201B\n"};
static char *operation_captions_get_original_machine[6] = {"You will get an original machine\nas you create the F-ZERO LICENSE CARD.", "", "", "", "", "/bcff8040/F-ZERO \203\211\203C\203Z\203\223\203X\203J\201[\203h/bcffffff/\202\360\215\354\220\254\202\267\202\351\202\306\n/bcffff00/\203I\203\212\203W\203i\203\213\203}\203V\203\223/bcffffff/\202\252\202\340\202\347\202\246\202\334\202\267\201B\n"};
static char *operation_captions_earn_pilot_points[6] = {"You will earn the Pilot Points by playing\nwith your F-ZERO LICENSE CARD.", "", "", "", "", "\203J\201[\203h\202\360\216g\202\301\202\304\203v\203\214\203C\202\267\202\351\202\306\n/bcff8040/\203p\203C\203\215\203b\203g\203|\203C\203\223\203g/bcffffff/\202\252\223\374\202\350\202\334\202\267\201B"};
static char *operation_captions_exchange_pilot_points_for_parts[6] = {"Collect and exchange the Pilot Points\nfor parts items to build\nyour own custom machine.", "", "", "", "", "\202\261\202\314\203|\203C\203\223\203g\202\360\217W\202\337\202\351\202\306/bcff8040/\203p\201[\203c\202\314\214\360\212\267/bcffffff/\202\252\202\305\202\253\202\334\202\267\201B\n\216\251\225\252\202\276\202\257\202\314\203}\203V\203\223\202\311\203J\203X\203^\203}\203C\203Y\202\265\202\304\202\255\202\276\202\263\202\242\201B"};
static char *operation_captions_save_other_information[6] = {"You can save other information like\npilot rank earnings and racing data.", "", "", "", "", "\202\261\202\314\221\274\202\311\202\340\203p\203C\203\215\203b\203g\203\211\203\223\203N\202\314\212l\223\276\202\342\n\203v\203\214\203C\203f\201[\203^\202\360\203Z\201[\203u\202\267\202\351\202\261\202\306\202\252\202\305\202\253\202\334\202\267\201B"};
static char *operation_captions_get_password_by_time_attack[6] = {"You will get your password\nby playing the Time Attack Mode\nwith your F-ZERO LICENSE CARD.", "", "", "", "", "F-ZERO\203\211\203C\203Z\203\223\203X\203J\201[\203h\202\360\216g\227p\202\265\202\304\n/bcff8040/\203^\203C\203\200\203A\203^\203b\203N\203\202\201[\203h/bcffffff/\202\360\203v\203\214\203C\202\267\202\351\202\306\n/bcffff00/\203p\203X\203\217\201[\203h/bcffffff/\202\252\225\\\216\246\202\263\202\352\202\334\202\267\201B"};
static char *operation_captions_enter_password_on_website[6] = {"Enter your password at the\nF-ZERO official website to join\nthe Internet Ranking!", "", "", "", "", "F-ZERO\214\366\216\256\203y\201[\203W\202\305\203p\203X\203\217\201[\203h\202\360\223\374\227\315\202\267\202\352\202\316\201A\n/bcff8040/\203C\203\223\203^\201[\203l\203b\203g\203\211\203\223\203L\203\223\203O/bcffffff/\202\311\216Q\211\301\202\305\202\253\202\334\202\267\201B"};
static char *operation_captions_exchange_data_with_ax[6] = {"You can exchange your F-ZERO GX data\nwith F-ZERO AX by using\nthe NINTENDO GAMECUBE Memory Card.", "", "", "", "", "/bcff8040/\203j\203\223\203e\203\223\203h\201[\203Q\201[\203\200\203L\203\205\201[\203u\227p\203\\\203t\203g\nF-ZERO GX/bcffffff/\202\314\203f\201[\203^\202\314\223\374\202\301\202\275\203\201\203\202\203\212\201[\203J\201[\203h\202\360\n\216g\227p\202\267\202\351\202\306\201A/bcffff00/F-ZERO AX/bcffffff/\202\306\n\230A\223\256\202\305\202\253\202\334\202\267\201B"};
static char *operation_captions_load_machine_data_from_card[6] = {"You can load your F-ZERO GX machine data\nfrom your Memory Card and you can\nalso download the F-ZERO AX machine data\nto your Memory Card.", "", "", "", "", "\203\201\203\202\203\212\201[\203J\201[\203h\202\360\221}\223\374\202\267\202\351\202\306\201A/bcff8040/\203j\203\223\203e\203\223\203h\201[\n\203Q\201[\203\200\203L\203\205\201[\203u\227p\203\\\203t\203gF-ZERO GX/bcffffff/\202\314\n\203}\203V\203\223\203f\201[\203^\202\314\203\215\201[\203h\202\342/bcffff00/F-ZERO AX/bcffffff/\202\314\n\203X\203y\203V\203\203\203\213\203f\201[\203^\202\360\203_\203E\203\223\203\215\201[\203h\202\305\202\253\202\334\202\267\201B"};
static char *operation_captions_keep_card_slot_clear[6] = {"Please make sure there is no foreign object in the\nslot, before you insert the Memory Card. Memory\nCards without F-ZERO GX game data can not be\nused. Do not touch the Memory Card during the game\nplay. It can damage the file. It is recommended to\nsave only the F-ZERO GX data in the Memory Card.", "", "", "", "", "/bc808080/\203\201\203\202\203\212\201[\203J\201[\203h\202\360\215\267\202\265\215\236\202\336\221O\202\311\203X\203\215\203b\203g\202\311\210\331\217\355\202\252\202\310\202\242\202\261\202\306\202\360\n\212m\224F\202\265\202\304\211\272\202\263\202\242\201B/bc5050a0/F-ZERO GX/bc808080/\210\310\212O\202\314\203f\201[\203^\202\360\n\223\374\202\352\202\310\202\242\202\305\216g\227p\202\267\202\351\202\261\202\306\202\360\220\204\217\247\202\265\202\334\202\267\201B\n\203v\203\214\203C\222\206\202\314\203J\201[\203h\202\314\224\262\202\253\215\267\202\265\202\315\201A\220\342\221\316\202\311\202\250\202\342\202\337\202\255\202\276\202\263\202\242\201B"};

void license_card_show_page_variations(void) {
    f32 first;
    s32 x;
    f32 t;
    f32 ratio;
    f32 f;
    if (operation_page_frames_left == operation_page_duration_frames - 1) {
        sound_se_play(0xA9100100);
    }
    if (operation_page_frames_left < 15.0) {
        t = 1.0 - (f32)operation_page_frames_left / 15.0;
        x = 320.0f + (640.0f * t);
    } else if (operation_page_frames_left > operation_page_duration_frames - 15.0) {
        t = 1.0 - (f32)(operation_page_duration_frames - operation_page_frames_left) / 15.0;
        x = 320.0f - (640.0f * t);
    } else {
        t = 0.0f;
        x = 320;
    }
    ratio = (1.0f - t) * (1.0f - t);
    font_reset();
    font_enable_flags(0x80000000);
    font_set_space_scale(0.5f);
    font_set_align(9);
    font_set_pos(x, 345.0f);
    font_set_z(0.09f);
    font_set_scale(0.8333333f, 0.8333333f);
    font_set_alpha(ratio);
    font_begin_text_bounds();
    font_set_vertex_callback(sprite_outline_callback);
    font_set_vertex_callback_param(5.0f);
    font_printf(operation_captions_card_variations[main_language]);
    font_set_vertex_callback(0);
    font_draw_frame((GXColor){255, 255, 255, 255.0f * ratio}, 20.0f);
    if (operation_page_frames_left < operation_page_duration_frames - 180) {
        ratio = (f32)operation_page_frames_left / (operation_page_duration_frames - 180);
        ratio = 2.0f * (1.0f - ratio);
        if (ratio > 1.0f) {
            ratio = 1.0f;
        }
        first = bg_curve_eval(0.0f, license_card_variations_curves[0].count, license_card_variations_curves[0].keys);
        bg_curve_eval(0.0f, license_card_variations_curves[1].count, license_card_variations_curves[1].keys);
        bg_curve_eval(0.0f, license_card_variations_curves[2].count, license_card_variations_curves[2].keys);
        license_card_card.x = bg_curve_eval(ratio, license_card_variations_curves[0].count, license_card_variations_curves[0].keys);
        license_card_card.y = bg_curve_eval(ratio, license_card_variations_curves[1].count, license_card_variations_curves[1].keys);
        license_card_card.z = bg_curve_eval(ratio, license_card_variations_curves[2].count, license_card_variations_curves[2].keys);
        license_card_card.scale = bg_curve_eval(ratio, license_card_variations_curves[3].count, license_card_variations_curves[3].keys);
        license_card_card.x = first + (0.85 * (license_card_card.x - first));
    }
    license_card_logo_model.x = -160.0f;
    license_card_logo_model.y = 90.0f;
    if (operation_page_frames_left > operation_page_duration_frames - 60) {
        f = (operation_page_duration_frames - operation_page_frames_left) / 60.0f;
        license_card_logo_model.scale = f;
        license_card_logo_model.scale = f * f;
    } else if (operation_page_frames_left < 60) {
        f = operation_page_frames_left / 60.0f;
        license_card_logo_model.scale = f;
        license_card_logo_model.scale = f * f;
    } else {
        license_card_logo_model.scale = 1.0f;
    }
    license_card_variations_blink = 0;
    if (operation_page_frames_left < operation_page_duration_frames - 90 && operation_page_frames_left > operation_page_duration_frames - 180 &&
        operation_page_frames_left % 30 > 10) {
        license_card_variations_blink = 1;
    }
}

void license_card_show_page_original_machine(void) {
    s32 x;
    f32 t;
    f32 sq;
    f32 base;

    if (operation_page_frames_left < 15.0) {
        t = 1.0 - (f32)operation_page_frames_left / 15.0;
        x = 320.0f + (640.0f * t);
    } else {
        if (operation_page_frames_left > operation_page_duration_frames - 15.0) {
            t = 1.0 - (f32)(operation_page_duration_frames - operation_page_frames_left) / 15.0;
            x = 320.0f - (640.0f * t);
        } else {
            t = 0.0f;
            x = 320;
        }
    }
    sq = (1.0f - t) * (1.0f - t);
    font_reset();
    font_enable_flags(0x80000000);
    font_set_space_scale(0.5f);
    font_set_align(9);
    font_set_pos(x, 345.0f);
    font_set_z(0.09f);
    font_set_scale(0.8333333f, 0.8333333f);
    font_set_alpha(sq);
    font_begin_text_bounds();
    font_set_vertex_callback(sprite_outline_callback);
    font_set_vertex_callback_param(5.0f);
    font_printf(operation_captions_get_original_machine[main_language]);
    font_set_vertex_callback(0);
    font_draw_frame((GXColor){0xFF, 0xFF, 0xFF, 255.0f * sq}, 20.0f);
    {
        if (operation_page_frames_left > operation_page_duration_frames - 30) {
            license_card_card.x = 112.0f - 272.0f * (operation_page_duration_frames - operation_page_frames_left) / 30.0f;
            license_card_card.y = 90.0f;
        } else {
            license_card_card.x = -160.0f;
            license_card_card.y = 90.0f;
        }
        license_card_card.angle = 0;
        license_card_car_model.angle = game_frame_count << 9;
        if (operation_page_frames_left < (operation_page_duration_frames - 90)) {
            t = (f32)operation_page_frames_left / (operation_page_duration_frames - 90);
            t = 2.0f * (1.0f - t);
            if (t > 1.0f) {
                t = 1.0f;
            }
            base = bg_curve_eval(0.0f, license_card_original_machine_curves[0].count, license_card_original_machine_curves[0].keys);
            bg_curve_eval(0.0f, license_card_original_machine_curves[1].count, license_card_original_machine_curves[1].keys);
            bg_curve_eval(0.0f, license_card_original_machine_curves[2].count, license_card_original_machine_curves[2].keys);
            license_card_car_model.x = bg_curve_eval(t, license_card_original_machine_curves[0].count, license_card_original_machine_curves[0].keys);
            license_card_car_model.y = bg_curve_eval(t, license_card_original_machine_curves[1].count, license_card_original_machine_curves[1].keys);
            license_card_car_model.z = bg_curve_eval(t, license_card_original_machine_curves[2].count, license_card_original_machine_curves[2].keys);
            license_card_car_model.y -= 70.0f;
            license_card_car_model.scale = bg_curve_eval(t, license_card_original_machine_curves[3].count, license_card_original_machine_curves[3].keys);
            license_card_car_model.x = base + (0.85 * (license_card_car_model.x - base));
        }
    }
}

void license_card_show_page_pilot_points(void) {
    s32 pos;
    f32 t;

    if (operation_page_frames_left < 15.0) {
        t = 1.0 - (f32)operation_page_frames_left / 15.0;
        pos = 320.0f + 640.0f * t;
    } else if (operation_page_frames_left > operation_page_duration_frames - 15.0) {
        t = 1.0 - (f32)(operation_page_duration_frames - operation_page_frames_left) / 15.0;
        pos = 320.0f - 640.0f * t;
    } else {
        t = 0.0f;
        pos = 0x140;
    }
    t = (1.0f - t) * (1.0f - t);
    font_reset();
    font_enable_flags(0x80000000);
    font_set_space_scale(0.5f);
    font_set_align(9);
    font_set_pos(pos, 345.0f);
    font_set_z(0.0900000036f);
    font_set_scale(0.833333313f, 0.833333313f);
    font_set_alpha(t);
    font_begin_text_bounds();
    font_set_vertex_callback(sprite_outline_callback);
    font_set_vertex_callback_param(5.0f);
    font_printf(operation_captions_earn_pilot_points[main_language]);
    font_set_vertex_callback(0);
    font_draw_frame((GXColor){0xFF, 0xFF, 0xFF, 255.0f * t}, 20.0f);
    font_reset();
    font_set_type(5);
    font_enable_flags(0x80000000);
    font_set_vertex_callback((FontVertexCallback)license_card_skew_callback);
    font_set_vertex_callback_param(5.0f);
    font_set_space_scale(0.5f);
    font_set_align(9);
    font_set_pos(pos, 345.0f);
    font_set_z(0.0900000036f);
    font_set_scale(1.0f, 1.11111116f);
    font_set_color((GXColor){0xFF, 0x40, 0x40, 0xFF});
    if (operation_page_frames_left <= operation_page_duration_frames && operation_page_frames_left > operation_page_duration_frames * 2 / 3) {
        t = (f32)(operation_page_frames_left - operation_page_duration_frames * 2 / 3) / (operation_page_duration_frames / 3);
        font_set_alpha(mathutil_sqrt(t));
        font_set_pos(160.0f, 150.0f - 60.0f * (1.0f - t) * (1.0f - t));
        font_printf("1000PTS");
    }
    if (operation_page_frames_left <= operation_page_duration_frames * 5 / 6 && operation_page_frames_left > operation_page_duration_frames * 3 / 6) {
        t = (f32)(operation_page_frames_left - operation_page_duration_frames * 3 / 6) / (operation_page_duration_frames / 3);
        font_set_alpha(mathutil_sqrt(t));
        font_set_pos(160.0f, 150.0f - 60.0f * (1.0f - t) * (1.0f - t));
        font_printf("2000PTS");
    }
    if (operation_page_frames_left <= operation_page_duration_frames * 2 / 3 && operation_page_frames_left > operation_page_duration_frames / 3) {
        t = (f32)(operation_page_frames_left - operation_page_duration_frames / 3) / (operation_page_duration_frames / 3);
        font_set_alpha(mathutil_sqrt(t));
        font_set_pos(160.0f, 150.0f - 60.0f * (1.0f - t) * (1.0f - t));
        font_printf("4000PTS");
    }
    if (operation_page_frames_left <= operation_page_duration_frames * 3 / 6 && operation_page_frames_left > operation_page_duration_frames / 6) {
        t = (f32)(operation_page_frames_left - operation_page_duration_frames / 6) / (operation_page_duration_frames / 3);
        font_set_alpha(mathutil_sqrt(t));
        font_set_pos(160.0f, 150.0f - 60.0f * (1.0f - t) * (1.0f - t));
        font_printf("8000PTS");
    }
    license_card_card.angle = 0;
    license_card_car_model.angle = game_frame_count << 9;
}

void license_card_show_page_parts_exchange(void) {
    s32 position;
    f32 t;
    f32 opacity;
    if (operation_page_frames_left < 15.0) {
        t = 1.0 - (f32)operation_page_frames_left / 15.0;
        position = 320.0f + 640.0f * t;
    } else if (operation_page_frames_left > operation_page_duration_frames - 15.0) {
        t = 1.0 - (f32)(operation_page_duration_frames - operation_page_frames_left) / 15.0;
        position = 320.0f - 640.0f * t;
    } else {
        t = 0.0f;
        position = 320;
    }
    t = 1.0f - t;
    opacity = t * t;
    font_reset();
    font_enable_flags(0x8000u << 16);
    font_set_space_scale(0.5f);
    font_set_align(9);
    font_set_pos(position, 345.0f);
    font_set_z(0.0900000036f);
    font_set_scale(0.833333313f, 0.833333313f);
    font_set_alpha(opacity);
    font_begin_text_bounds();
    font_set_vertex_callback(sprite_outline_callback);
    font_set_vertex_callback_param(5.0f);
    font_printf(operation_captions_exchange_pilot_points_for_parts[main_language]);
    font_set_vertex_callback(0);
    font_draw_frame((GXColor){0xFF, 0xFF, 0xFF, 255.0f * opacity}, 20.0f);
    if (operation_page_frames_left == operation_page_duration_frames / 2 + 60) {
        license_card_parts_exchange_frames = 120;
        license_card_parts_exchange_active = 1;
    }
    license_card_card.angle = 0;
    license_card_car_model.angle = game_frame_count << 9;
}

void license_card_show_page_saved_data(void) {
    s32 x;
    f32 t;
    f32 alpha;
    if (operation_page_frames_left < 15.0) {
        t = 1.0 - (f32)operation_page_frames_left / 15.0;
        x = 320.0f + (640.0f * t);
    } else if (operation_page_frames_left > operation_page_duration_frames - 15.0) {
        t = 1.0 - (f32)(operation_page_duration_frames - operation_page_frames_left) / 15.0;
        x = 320.0f - (640.0f * t);
    } else {
        t = 0.0f;
        x = 320;
    }
    alpha = (1.0f - t) * (1.0f - t);
    font_reset();
    font_enable_flags(0x80000000);
    font_set_space_scale(0.5f);
    font_set_align(9);
    font_set_pos(x, 345.0f);
    font_set_z(0.09f);
    font_set_scale(0.8333333f, 0.8333333f);
    font_set_alpha(alpha);
    font_begin_text_bounds();
    font_set_vertex_callback(sprite_outline_callback);
    font_set_vertex_callback_param(5.0f);
    font_printf(operation_captions_save_other_information[main_language]);
    font_set_vertex_callback(0);
    font_draw_frame((GXColor){255, 255, 255, 255.0f * alpha}, 20.0f);
    license_card_card.angle = 0;
    license_card_car_model.angle = game_frame_count << 9;
}

void license_card_show_page_password(void) {
    s32 cb;
    f32 t;
    f32 alpha;
    f32 inv;
    s32 ca;
    s32 x;
    if (operation_page_frames_left == operation_page_duration_frames - 1) {
        sound_se_play(0xA9121600);
    }
    if (operation_page_frames_left < 15.0) {
        t = (1.0 - (f32)operation_page_frames_left / 15.0);
        x = 320.0f + (640.0f * t);
    } else if (operation_page_frames_left > operation_page_duration_frames - 15.0) {
        t = (1.0 - (f32)(operation_page_duration_frames - operation_page_frames_left) / 15.0);
        x = 320.0f - (640.0f * t);
    } else {
        t = 0.0f;
        x = 320;
    }
    alpha = (1.0f - t) * (1.0f - t);
    font_reset();
    font_enable_flags(0x80000000);
    font_set_space_scale(0.5f);
    font_set_align(9);
    font_set_pos(x, 345.0f);
    font_set_z(0.09f);
    font_set_scale(0.8333333134651184f, 0.8333333134651184f);
    font_set_alpha(alpha);
    font_begin_text_bounds();
    font_set_vertex_callback(sprite_outline_callback);
    font_set_vertex_callback_param(5.0f);
    font_printf(operation_captions_get_password_by_time_attack[main_language]);
    font_set_vertex_callback(0);
    font_draw_frame((GXColor){0xFF, 0xFF, 0xFF, 255.0f * alpha}, 20.0f);
    license_card_logo_model.scale = 0.0f;
    license_card_car_model.scale = 0.0f;
    license_card_ring_model.scale = 0.0f;
    license_card_card.scale = 1.0f;
    license_card_card.x = 0.0f;
    license_card_card.y = 90.0f;
    if (operation_page_frames_left > operation_page_duration_frames - 30) {
        alpha = (operation_page_duration_frames - operation_page_frames_left) / 30.0f;
        inv = 1.0f - alpha;
        alpha = alpha * alpha;
        alpha = alpha * alpha;
        ca = (100.0f * inv);
        license_card_draw_url(ca, ca, alpha);
        cb = (-100.0f * inv);
        license_card_draw_url(ca, cb, alpha);
        license_card_draw_url(cb, ca, alpha);
        license_card_draw_url(cb, cb, alpha);
    } else {
        license_card_draw_url(0, 0, 1.0f);
    }
}

static inline void license_card_place_sprite(LicenseCardModel *sprite, f32 scale, f32 x, f32 y) {
    sprite->scale = scale;
    sprite->x = x;
    sprite->y = y;
}

void license_card_show_page_internet_ranking(void) {
    s32 text_x;
    f32 blend;
    f32 alpha;

    if (operation_page_frames_left < 15.0) {
        blend = 1.0 - ((f32)operation_page_frames_left / 15.0);
        text_x = (640.0f * blend) + 320.0f;
    } else {
        if (operation_page_frames_left > (operation_page_duration_frames - 15.0)) {
            blend = 1.0 - ((f32)(operation_page_duration_frames - operation_page_frames_left) / 15.0);
            text_x = 320.0f - (blend * 640.0f);
        } else {
            blend = 0.0f;
            text_x = 0x140;
        }
    }
    alpha = (1.0f - blend) * (1.0f - blend);
    font_reset();
    font_enable_flags(0x80000000);
    font_set_space_scale(0.5f);
    font_set_align(9);
    font_set_pos(text_x, 345.0f);
    font_set_z(0.0900000036f);
    font_set_scale(0.833333313f, 0.833333313f);
    font_set_alpha(alpha);
    font_begin_text_bounds();
    font_set_vertex_callback(sprite_outline_callback);
    font_set_vertex_callback_param(5.0f);
    font_printf(operation_captions_enter_password_on_website[main_language]);
    font_set_vertex_callback(0);
    font_draw_frame((GXColor){0xFF, 0xFF, 0xFF, 255.0f * alpha}, 20.0f);
    license_card_place_sprite(&license_card_card, 1.0f, 0.0f, 90.0f);
    license_card_draw_url(0, 0, 1.0f);
}

static inline void license_card_update_banner(LicenseCardModel *banner) {
    banner->x = -160.0f;
    banner->y = 90.0f;
    if (operation_page_frames_left > operation_page_duration_frames - 60) {
        banner->scale = (operation_page_duration_frames - operation_page_frames_left) / 60.0f;
        banner->scale *= banner->scale;
    } else {
        banner->scale = 1.0f;
    }
    license_card_banner_blink = 0;
    if (operation_page_frames_left < operation_page_duration_frames - 90 && operation_page_frames_left > operation_page_duration_frames - 180 && operation_page_frames_left % 30 > 10) {
        license_card_banner_blink = 1;
    }
}

void license_card_show_page_ax_exchange(void) {
    s32 x;
    f32 ratio;
    f32 fade;
    f32 curve_time;
    f32 base;

    if (operation_page_frames_left == operation_page_duration_frames - 1) {
        sound_se_play(0xA9121000);
    }

    if (operation_page_frames_left < 15.0) {
        ratio = 1.0 - (f32)operation_page_frames_left / 15.0;
        x = 320.0f + (640.0f * ratio);
    } else if (operation_page_frames_left > operation_page_duration_frames - 15.0) {
        ratio = 1.0 - (f32)(operation_page_duration_frames - operation_page_frames_left) / 15.0;
        x = 320.0f - (640.0f * ratio);
    } else {
        ratio = 0.0f;
        x = 320;
    }
    fade = (1.0f - ratio) * (1.0f - ratio);

    font_reset();
    font_enable_flags(0x80000000);
    font_set_space_scale(0.5f);
    font_set_align(9);
    font_set_pos(x, 345.0f);
    font_set_z(0.09f);
    font_set_scale(0.8333333f, 0.8333333f);
    font_set_alpha(fade);
    font_set_vertex_callback(sprite_outline_callback);
    font_set_vertex_callback_param(5.0f);
    font_printf(operation_captions_exchange_data_with_ax[main_language]);
    font_set_vertex_callback(0);

{
    GXColor color = { 0xFF, 0xFF, 0xFF, 0xFF };
    color.a = 255.0f * fade;
    sprite_draw_frame(&color, x, 345.0f, 541.0f, 100.0f, 0.11f);
}

    if (operation_page_frames_left < operation_page_duration_frames - 180) {
        curve_time = (f32)operation_page_frames_left / (operation_page_duration_frames - 180);
        curve_time = 2.0f * (1.0f - curve_time);
        if (curve_time > 1.0f) {
            curve_time = 1.0f;
        }
        base = bg_curve_eval(0.0f, license_card_ax_exchange_curves[0].count, license_card_ax_exchange_curves[0].keys);
        bg_curve_eval(0.0f, license_card_ax_exchange_curves[1].count, license_card_ax_exchange_curves[1].keys);
        bg_curve_eval(0.0f, license_card_ax_exchange_curves[2].count, license_card_ax_exchange_curves[2].keys);
        license_card_ring_model.x = bg_curve_eval(curve_time, license_card_ax_exchange_curves[0].count, license_card_ax_exchange_curves[0].keys);
        license_card_ring_model.y = bg_curve_eval(curve_time, license_card_ax_exchange_curves[1].count, license_card_ax_exchange_curves[1].keys);
        license_card_ring_model.z = bg_curve_eval(curve_time, license_card_ax_exchange_curves[2].count, license_card_ax_exchange_curves[2].keys);
        license_card_ring_model.scale = bg_curve_eval(curve_time, license_card_ax_exchange_curves[3].count, license_card_ax_exchange_curves[3].keys);
        license_card_ring_model.x = base + 0.85 * (license_card_ring_model.x - base);
        license_card_ring_model.y += 20.0f * curve_time;
    }

    license_card_update_banner(&license_card_logo_model);

    font_reset();
    if (main_language == LANGUAGE_JAPANESE) {
        font_set_scale(0.48f, 0.48f);
    } else {
        font_set_scale(0.44f, 0.44f);
    }
    font_set_align(18);
    font_enable_flags(0x80000000);
    font_set_space_scale(0.5f);
    font_set_pos(591.0f, 289.0f);
    font_printf(operation_captions_keep_card_slot_clear[main_language]);
}


void license_card_show_page_machine_data(void) {
    f32 t;
    f32 opacity;
    s32 x;
    if (operation_page_frames_left < 15.0) {
        t = 1.0 - (f32)operation_page_frames_left / 15.0;
        x = 320.0f + (640.0f * t);
    } else if (operation_page_frames_left > operation_page_duration_frames - 15.0) {
        t = 1.0 - (f32)(operation_page_duration_frames - operation_page_frames_left) / 15.0;
        x = 320.0f - (640.0f * t);
    } else {
        t = 0.0f;
        x = 320;
    }
    t = 1.0f - t;
    opacity = t * t;
    font_reset();
    font_enable_flags(1U << 31);
    font_set_space_scale(0.5f);
    font_set_align(9);
    font_set_pos(x, 345.0f);
    font_set_z(0.09f);
    font_set_scale(0.8333333134651184f, 0.8333333134651184f);
    font_set_alpha(opacity);
    font_set_vertex_callback(sprite_outline_callback);
    font_set_vertex_callback_param(5.0f);
    font_printf(operation_captions_load_machine_data_from_card[main_language]);
    font_set_vertex_callback(0);
    {
        GXColor color = {255, 255, 255, 255};
        color.a = 255.0f * opacity;
        sprite_draw_frame(&color, x, 345.0f, 541.0f, 100.0f, 0.11f);
    }
    font_reset();
    if (main_language == LANGUAGE_JAPANESE) {
        font_set_scale(0.48f, 0.48f);
    } else {
        font_set_scale(0.44f, 0.44f);
    }
    font_set_align(18);
    font_enable_flags(1U << 31);
    font_set_space_scale(0.5f);
    font_set_pos(591.0f, 289.0f);
    font_printf(operation_captions_keep_card_slot_clear[main_language]);
}

void license_card_fade_to_internet_ranking(void) {
    if (operation_page_frames_left == operation_page_duration_frames / 2) {
        mem_util_set(&license_card_card, 0, sizeof(LicenseCardModel));
        mem_util_set(&license_card_ring_model, 0, sizeof(LicenseCardModel));
        mem_util_set(&license_card_car_model, 0, sizeof(LicenseCardModel));
        mem_util_set(&license_card_logo_model, 0, sizeof(LicenseCardModel));
        camera_set_type(1, 0);
    }
    license_card_car_model.angle = game_frame_count * 512;
    screen_fade_set_alpha(1.0f - (f32)PPC_FABS((f32)(operation_page_duration_frames / 2 - operation_page_frames_left)) / (operation_page_duration_frames / 2));
}

void license_card_fade_to_memcard(void) {
    if (operation_page_frames_left == operation_page_duration_frames / 2) {
        mem_util_set(&license_card_card, 0, sizeof(LicenseCardModel));
        mem_util_set(&license_card_ring_model, 0, sizeof(LicenseCardModel));
        mem_util_set(&license_card_car_model, 0, sizeof(LicenseCardModel));
        mem_util_set(&license_card_logo_model, 0, sizeof(LicenseCardModel));
        camera_set_type(1, 0);
    }
    screen_fade_set_alpha(1.0f - (f32)PPC_FABS((f32)(operation_page_frames_left - operation_page_duration_frames / 2)) / (operation_page_duration_frames / 2));
}

void license_card_update_pages(void) {
    RaceState race;
    FontDrawPacket pkt;
    s32 *durs;
    s32 *lens;
    s32 frame;
    s32 count;
    s32 i;
    s32 sum;
    s32 idx;

    game_get_race_state(&race);
    pkt = sprite_default_packet;
    pkt.image = 0x12;
    {
        static const GXColor clear = { 0x00, 0x00, 0x00, 0x00 };
        pkt.color = clear;
    }
    pkt.alpha = 0.5f;
    pkt.flags = 6;
    pkt.x = 320.0f;
    pkt.y = 0.0f;
    pkt.scale_y = 6.5f;
    pkt.scale_x = 81.25f;
    SprToBuf(&pkt);
    font_reset();
    font_set_type(5);
    font_enable_flags(0x80000000);
    font_set_vertex_callback((FontVertexCallback)license_card_skew_callback);
    font_set_vertex_callback_param(5.0f);
    font_set_space_scale(0.5f);
    font_set_align(1);
    font_set_pos(320.0f, 26.0f);
    font_set_z(0.09f);
    font_set_scale(1.1111112f, 1.1111112f);
    if (license_card_frame < 0x96F) {
        const char *msg = "F-ZERO LICENSE CARD";
        font_printf_fit_width(620.0f, msg);
    } else if (license_card_frame < 0xBE5) {
        const char *msg = "INTERNET RANKING";
        font_printf_fit_width(620.0f, msg);
    } else if (license_card_frame < 0xFB4) {
        const char *msg = "NINTENDO GAMECUBE MEMORY CARD";
        font_printf_fit_width(620.0f, msg);
    }
    if (game_run_frame() != 0) {
        mode_next_submode = SMD_TITLE_RANKING;
        return;
    }
    if (license_card_frame > 3 && operation_guide_music_started == 0) {
        sound_bgm_play(sound_streams->bgm, 0x34);
        operation_guide_music_started = 1;
    }
    count = license_card_page_count;
    durs = license_card_page_durations;
    lens = license_card_page_lengths;
    frame = license_card_frame;
    sum = 0;
    for (i = 0; i < count; i++) {
        if (sum == frame) {
            operation_page = i;
            operation_page_frames_left = operation_page_duration_frames = *durs;
        }
        sum += *lens;
        durs++;
        lens++;
    }
    if (operation_page_frames_left <= 0) {
        operation_page_frames_left = 0;
        operation_page_duration_frames = 0;
        operation_page = -1;
    }
    license_card_car_model.angle = license_card_card.angle = license_card_ring_model.angle = game_frame_count << 9;
    if (operation_page_frames_left > 0) {
        operation_page_frames_left--;
        idx = operation_page;
        if (idx >= 0 && idx < count) {
            license_card_pages[idx]();
        }
    }
    if (license_card_frame == 0xFB4) {
        license_card_frame = 59940;
    }
    if (license_card_frame >= 59940) {
        if (license_card_page_changed != 0) {
            screen_fade_set_alpha(1.0f);
        } else {
            screen_fade_set_alpha((license_card_frame - 59940) / 60.0f);
        }
    }
    if (license_card_frame > 60000) {
        screen_fade_set_alpha(1.0f);
        game_request_immediate_exit();
    }
    license_card_frame++;
}

static inline void license_card_draw_model(LicenseCardModel *part, void *model, f32 k, f32 scale) {
    objput_set_z_mode(1, 7, 1);
    mathutil_mtxA_from_identity();
    mathutil_mtxA_translate_xyz(part->x * k, (part->y - 30.0f) * k, -0.01f);
    mathutil_mtxA_rotate_y(part->angle);
    mathutil_mtxA_scale_uniform(scale * part->scale);
    gxutil_load_pos_nrm_mtxA();
    objput_draw_model_immediate(model);
    objput_set_z_mode(1, 3, 1);
}

static inline void license_card_draw_machine(LicenseCardModel *part, void *model, f32 k, void **a, void **b) {
    mathutil_mtxA_from_identity();
    mathutil_mtxA_translate_xyz(part->x * k, (part->y - 30.0f) * k, -0.01f);
    mathutil_mtxA_rotate_x(0x1000);
    mathutil_mtxA_rotate_y(part->angle);
    mathutil_mtxA_scale_uniform(0.001f * part->scale);
    gxutil_load_pos_nrm_mtxA();
    parts_draw_body(model, a, b, 1, 1.0f);
    mathutil_mtxA_push();
    parts_draw_cockpit(model, *a, 1, 1.0f);
    mathutil_mtxA_peek();
    parts_draw_booster(model, *b, 1, 1.0f);
    mathutil_mtx_stack_drop();
}

static inline void license_card_draw_blinking_model(void *model, f32 x, f32 y, f32 k) {
    mathutil_mtxA_from_identity();
    mathutil_mtxA_translate_xyz(x * k, y * k, -0.009f);
    mathutil_mtxA_scale_uniform(1.5e-5f);
    gxutil_load_pos_nrm_mtxA();
    objput_set_mul_color(1.0f, 1.0f, 0.0f, 1.0f);
    objput_draw_model_immediate(model);
    objput_set_mul_color(1.0f, 1.0f, 1.0f, 1.0f);
}

void OperationCardDisp(void) {
    f32 factor;
    LightDef light;
    f32 ortho[4][4];
    f32 projection[7];
    void *cockpit;
    void *booster;
    void *car;
    void *card;
    void *ring1;
    void *band;
    void *logo;
    f32 a;
    f32 b;
    f32 k;
    s32 n;
    f32 t;
    cockpit = 0;
    booster = 0;
    factor = 0.7f;
    a = light_menu_def.dir[0] * factor;
    b = light_menu_def.dir[1] * factor;
    light = light_menu_def;
    light.dir[0] = a - b;
    light.dir[1] = a + b;
    light.dir[2] = light_menu_def.dir[2];
    CalcSingleLight(&light);
    if (main_language == LANGUAGE_JAPANESE && scene_models[SCENE_MODELS_OPERATION] == 0) {
        return;
    }
    if (main_language != LANGUAGE_JAPANESE && scene_models[SCENE_MODELS_OPERATION_US] == 0) {
        return;
    }
    if (main_language == LANGUAGE_JAPANESE) {
        card = scene_models[SCENE_MODELS_OPERATION]->entries[8].model;
        ring1 = scene_models[SCENE_MODELS_OPERATION]->entries[10].model;
        logo = scene_models[SCENE_MODELS_OPERATION]->entries[7].model;
        band = scene_models[SCENE_MODELS_OPERATION]->entries[9].model;
    } else {
        card = scene_models[SCENE_MODELS_OPERATION_US]->entries[8].model;
        ring1 = scene_models[SCENE_MODELS_OPERATION_US]->entries[10].model;
        logo = scene_models[SCENE_MODELS_OPERATION_US]->entries[7].model;
        band = scene_models[SCENE_MODELS_OPERATION_US]->entries[9].model;
    }
    GXGetProjectionv(projection);
    C_MTXOrtho(ortho, 0.0f, 448.0f, 0.0f, 640.0f, 0.0f, 100.0f);
    gx_cache_set_projection(ortho, 1);
    mathutil_mtxA_from_identity();
    gxutil_load_pos_nrm_mtxA();
    {
        GXColor shade = { 0x00, 0x00, 0x00, 0x80 };
        license_card_draw_rect(&shade, -1.0f, 481.0f, -1.0f, 641.0f);
    }
#if VERSION == VERSION_JPN
    GXSetProjectionv(projection);
#else
    gxutil_set_projectionv(projection);
#endif
    save_perspective();
    set_perspective(45.0f, get_aspect_ratio(), 0.001f, 100.0f);
    k = 0.01f / (240.0f / mathutil_tan(0x1000));
    if (logo != 0) {
        license_card_draw_model(&license_card_logo_model, logo, k, 1.5e-5f);
    }
    if (card != 0) {
        license_card_draw_model(&license_card_card, card, k, 6e-5f);
    }
    if (ring1 != 0) {
        license_card_draw_model(&license_card_ring_model, ring1, k, 5e-5f);
    }
    if (license_card_parts_exchange_active != 0 && license_card_parts_exchange_frames <= 0) {
        car = license_card_car_b;
    } else if (license_card_parts_exchange_active != 0) {
        n = license_card_parts_exchange_frames;
        /* REVIEW NOTE: never read. Retail keeps only the int-to-float stack stores, so the expression is inferred. */
        t = PPC_FABS((n - 60) / 30.0f);
        if (n > 90.0) {
            car = (n % 10 > 9) ? license_card_car_b : license_card_car_a;
        } else if (n > 60.0) {
            car = (n % 10 > 6) ? license_card_car_b : license_card_car_a;
        } else if (n > 30.0) {
            car = (n % 10 > 4) ? license_card_car_b : license_card_car_a;
        } else {
            car = (n % 10 > 1) ? license_card_car_b : license_card_car_a;
        }
        license_card_parts_exchange_frames--;
    } else {
        car = license_card_car_a;
    }
    if (car != 0) {
        objput_set_z_mode(1, 7, 1);
        license_card_draw_machine(&license_card_car_model, car, k, &cockpit, &booster);
        objput_set_z_mode(1, 3, 1);
        license_card_draw_machine(&license_card_car_model, car, k, &cockpit, &booster);
    }
    if (band != 0) {
        k = 0.009f / (240.0f / mathutil_tan(0x1000));
        objput_set_z_mode(1, 7, 1);
        if (license_card_banner_blink != 0) {
            license_card_draw_blinking_model(band, -177.0f, 108.0f, k);
        }
        if (license_card_variations_blink != 0) {
            license_card_draw_blinking_model(band, -71.0f, 60.0f, k);
        }
        objput_set_z_mode(1, 3, 1);
    }
    restore_perspective();
}

/* Game code writes the pipe through a pointer, which can alias other memory: retail reloads
   the z constant for every vertex, which the named GXWGFifo object would let the compiler skip. */
#define GX_PIPE (*(volatile PPCWGPipe *)GX_FIFO_BASE)  /* volatile: hardware port */
#define GXPosition3f32(x, y, z) (GX_PIPE.f32 = (x), GX_PIPE.f32 = (y), GX_PIPE.f32 = (z))

void license_card_draw_rect(GXColor *color, f32 top, f32 bottom, f32 left, f32 right) {
    GXColor c;
    gx_cache_set_z_mode(1, 7, 1);
    gx_cache_set_num_chans(1);
    gx_cache_set_num_tex_gens(0);
    gx_cache_set_num_tev_stages(1);
    gx_cache_set_tev_direct(0);
    gx_cache_set_chan_ctrl(4, 0, 0, 0, 0, 2, 2);
    gx_cache_set_tev_swap_mode(0, 0, 0);
    gx_cache_set_tev_order(0, 255, 255, 4);
    gx_cache_set_tev_color_in(0, 15, 15, 15, 2);
    gx_cache_set_tev_color_op(0, 0, 0, 0, 1, 0);
    gx_cache_set_tev_alpha_in(0, 7, 7, 7, 1);
    gx_cache_set_tev_alpha_op(0, 0, 0, 0, 1, 0);
    gx_cache_set_blend_mode(1, 4, 5, 0);
    gx_cache_set_cull_mode(2);
    gxutil_set_vtx_desc_direct(512);
    c = *color;
    GXSetTevColor(1, c);
    GXBegin(128, 7, 4);
    GXPosition3f32(left, top, -1.0f);
    GXPosition3f32(right, top, -1.0f);
    GXPosition3f32(right, bottom, -1.0f);
    GXPosition3f32(left, bottom, -1.0f);
    gx_cache_set_z_mode(1, 3, 1);
}

void license_card_draw_url(s32 x, s32 y, f32 alpha) {
    font_reset();
    font_enable_flags(0x80000000);
    font_set_space_scale(0.5f);
    font_set_align(8);
    font_set_z(0.0900000036f);
    font_set_alpha(alpha);
    font_set_style(4);
    font_set_vertex_callback(sprite_outline_callback);
    font_set_vertex_callback_param(3.0f);
    font_set_color((GXColor){0xFF, 0xC8, 0x00, 255.0f * alpha});
    font_set_scale(2.0f, 2.0f);
    font_set_pos(x + 100, y + 240);
    font_printf("http");
    font_set_scale(2.0f, 2.0f);
    font_set_pos(x + 189, y + 240);
    font_printf(":");
    font_set_scale(1.0f, 2.0f);
    font_set_pos(x + 221, y + 240);
    font_printf("//");
    font_set_scale(2.0f, 2.0f);
    font_set_pos(x + 269, y + 240);
    font_printf("f-zero.jp");
    font_set_scale(1.0f, 2.0f);
    font_set_pos(x + 520, y + 240);
    font_printf("/");
}

void license_card_skew_callback(void *draw_packet, void *vertices) {
    const FontDrawPacket *packet = draw_packet;
    FontVertex *vertex = vertices;
    f32 delta;
    vertex[0].x = vertex[0].x + (delta = packet->vertex_callback_param);
    vertex[1].x = vertex[1].x + delta;
}

/* The spinning cursor model: its shadow first, then the model itself. */
void operation_draw_pointer(s32 x, s32 y) {
    void *model;
    f32 scale;
    f32 t;

    if ((main_language != LANGUAGE_JAPANESE || scene_models[SCENE_MODELS_OPERATION] != 0) && (main_language == LANGUAGE_JAPANESE || scene_models[SCENE_MODELS_OPERATION_US] != 0)) {
        if (main_language == LANGUAGE_JAPANESE) {
            model = scene_models[SCENE_MODELS_OPERATION]->entries[1].model;
        } else {
            model = scene_models[SCENE_MODELS_OPERATION_US]->entries[1].model;
        }
        objput_set_z_mode(1, 7, 1);
        scale = 0.03f / (240.0f / mathutil_tan(0x1000));
        save_perspective();
        set_perspective(45.0f, get_aspect_ratio(), 0.001f, 100.0f);
        t = (game_total_frame_count % 40) / 40.0f;
        mathutil_mtxA_from_identity();
        mathutil_mtxA_translate_xyz((x - 320) * scale, (y - 240) * scale, -0.03f);
        mathutil_mtxA_translate_xyz((40.0f * t - 20.0f) * scale, (40.0f * t - 20.0f) * scale, 0.0f);
        mathutil_mtxA_rotate_z(-0x2000);
        mathutil_mtxA_scale_uniform(0.000055f);
        gxutil_load_pos_nrm_mtxA();
        objput_set_alpha(mathutil_sin(32768.0f * t));
        objput_set_mul_color(0.0f, 0.0f, 0.0f, 1.0f);
        objput_draw_model_immediate(model);
        objput_set_mul_color(1.0f, 1.0f, 1.0f, 1.0f);
        mathutil_mtxA_from_identity();
        mathutil_mtxA_translate_xyz((x - 320) * scale, (y - 240) * scale, -0.03f);
        mathutil_mtxA_translate_xyz((40.0f * t - 20.0f) * scale, (40.0f * t - 20.0f) * scale, 0.0f);
        mathutil_mtxA_rotate_z(-0x2000);
        mathutil_mtxA_scale_uniform(0.00005f);
        gxutil_load_pos_nrm_mtxA();
        objput_set_alpha(mathutil_sin(32768.0f * t));
        objput_set_mul_color(1.0f, 1.0f, 0.0f, 1.0f);
        objput_draw_model_immediate(model);
        objput_set_mul_color(1.0f, 1.0f, 1.0f, 1.0f);
        restore_perspective();
        objput_set_alpha(1.0f);
        objput_set_z_mode(1, 3, 1);
    }
}
