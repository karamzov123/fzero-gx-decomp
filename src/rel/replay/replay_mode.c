#include "game/machine_record.h"
#include "version.h"
#include "game/rel_module.h"
#include "game/race_select.h"
#include "dol/mem_util.h"
#include "rel/main_rel/heap.h"
#include "scene_id.h"
#include "types.h"
#include "game/race_state.h"
#include "game/vec3.h"
#include "dolphin/gx/GXStruct.h"

/* replay_mode.c: the replay scene (fze.replay.rel, one translation unit) */



#include "game/race_result.h"
#include "game/replay_state.h"

typedef struct ReplayScene {
    char *name;
    void (*init)(void);
    void (*main)(void);
    void (*exit)(void);
} ReplayScene;


#include "dol/boot_picture.h"
extern u32 game_rand_seed;
#include "game/game_main.h"
extern void (*game_replay_event_reader)(void);
#include "game/mode.h"



#include "game/system_cursor.h"
#include "game/sound_streams.h"
#include "font.h"

extern u32 replay_read_bits(u8 *stream, u32 *pos, u32 bits);
extern MachineRecord *game_get_machine_records_ptr(void);
extern void replay_set_random_seed(u32);
extern void replay_set_input_end(u16 count);
extern void sels_set_machine_records(MachineRecord *);
extern void game_set_race_mode(u8);
extern void game_init_race_state(RaceState *setup, u8 lap_count, u8 time_limit_laps, u8 course, u8 next_game_mode, u8 racers, u32 flags);
#ifdef __MWERKS__
extern void game_set_player_cars(int, u8 *, u8 *, u32 *);
extern void game_set_player_entrants(int, void *);
#else
extern void game_set_player_cars(u8, u8 *, u8 *, u32 *);
extern void game_set_player_entrants(u8, void *);
#endif
extern void game_request_start(void (*)(RaceState *), u8);
extern void game_set_start_flags(s32);
extern void game_clear_start_flags(s32);
extern void game_get_race_state(RaceState *);
extern void hud_hide_all(void);
extern void debug_text_clear(void);
extern u32 game_run_frame(void);
#include "rel/main_rel/task_manager.h"
extern void fade_set_color(GXColor color);
extern void rep_memcard_init(TaskManager *);
extern void rep_memcard_set_next_state(u32);
extern void scene_models_load(u32);
extern void load_mode_bitmaps(s16);
extern void sound_scene_begin(void);
extern void sound_bgm_play(void *, u8);
extern void bitmap_create_heap(u32);
extern void bitmap_cache_open(u32, u32);
extern void SelS_DispPolygonBG(void *);
extern void SelS_DispSpriteBG(void);

extern void sels_disp_message_bar(char *);
extern void sels_disp_button_guide(u32);
extern void event_exec(void);
extern s32 rep_memcard_is_busy(void);
extern u8 rep_memcard_is_canceled(void);
extern void timer_set_main_events_done(void);
extern void bitmap_cache_close(u32);
extern void bitmap_destroy_heap(s32 index);
extern void sound_scene_end(void);
extern void load_free_mode_bitmaps(s16);
extern void scene_models_free(u32);
extern u32 rep_memcard_take_data(void *);
#ifdef __MWERKS__
extern void rep_memcard_exit(void);
#else
extern void rep_memcard_exit(void);
#define rep_memcard_exit() (rep_memcard_exit)()
#endif
extern void event_exit(void);

void replay_mode_race_setup(RaceState *race);
void replay_mode_main(void);
void replay_mode_draw(void);
void replay_mode_submode_init(void);
void replay_mode_watch_init(void);
void replay_mode_watch_exit(void);
void replay_mode_watch_main(void);
void replay_mode_menu_init(void);
void replay_mode_menu_main(void);
void replay_mode_menu_exit(void);
void replay_mode_wait_init(void);
void replay_mode_wait_main(void);
void replay_mode_wait_exit(void);

/* fzgx:begin replay_mode_read_replay */
u8 *replay_mode_stream;
u32 replay_mode_bit_pos;
MachineEntrant replay_mode_entrants[4];
u32 replay_mode_race_setup_cleared;
u8 replay_mode_was_watched;
s32 replay_mode_after_wait;
TaskManager *replay_mode_event_manager;
s8 replay_mode_leave_timer;
u32 replay_mode_card_data;
s32 replay_mode_wait_timer;
u8 replay_mode_unused_10_bytes[10];

void replay_mode_read_replay(void) {
    u8 idx;
    u32 count;
    u32 i;
    int n;
    u32 course;
    u8 lap_num;
    u8 flag;
    u8 ver;
    int k;
    u32 j;
    u8 cars[4];
    u8 colors[4];
    MachineEntrant *e;
    u8 *src;
    replay_mode_stream = boot_picture_image_ptr;
    replay_mode_bit_pos = 0;
    replay_read_bits(replay_mode_stream, &replay_mode_bit_pos, 8);
    ver = replay_read_bits(replay_mode_stream, &replay_mode_bit_pos, 7);
    course = replay_read_bits(replay_mode_stream, &replay_mode_bit_pos, 6);
    replay_set_random_seed(replay_read_bits(replay_mode_stream, &replay_mode_bit_pos, 32));
    game_rand_seed = replay_read_bits(replay_mode_stream, &replay_mode_bit_pos, 32);
    count = replay_read_bits(replay_mode_stream, &replay_mode_bit_pos, 5);
    race_select.class_id = replay_read_bits(replay_mode_stream, &replay_mode_bit_pos, 3);
    replay_read_bits(replay_mode_stream, &replay_mode_bit_pos, 2);
    flag = replay_read_bits(replay_mode_stream, &replay_mode_bit_pos, 1);
    lap_num = replay_read_bits(replay_mode_stream, &replay_mode_bit_pos, 7);
    n = 0;
    for (i = 0; i < count; i++) {
        game_grid_slots[i].is_player = replay_read_bits(replay_mode_stream, &replay_mode_bit_pos, 1);
        game_grid_slots[i].car = replay_read_bits(replay_mode_stream, &replay_mode_bit_pos, 6);
        if (ver >= 3) {
            game_grid_slots[i].car_index = replay_read_bits(replay_mode_stream, &replay_mode_bit_pos, 5);
        }
        if (ver >= 2) {
            game_grid_slots[i].balance = replay_read_bits(replay_mode_stream, &replay_mode_bit_pos, 7);
        }
        if (game_grid_slots[i].is_player != 0) {
            game_grid_slots[i].color = replay_read_bits(replay_mode_stream, &replay_mode_bit_pos, 2);
            if (ver < 2) {
                game_grid_slots[i].balance = replay_read_bits(replay_mode_stream, &replay_mode_bit_pos, 7);
            }
            cars[idx = n] = game_grid_slots[i].car;
            colors[idx] = game_grid_slots[i].color;
            if ((u8)replay_read_bits(replay_mode_stream, &replay_mode_bit_pos, 1) != 0) {
                for (j = 0; j < 0x81C0; j++) {
                    ((u8 *)&game_get_machine_records_ptr()[i])[j] = replay_read_bits(replay_mode_stream, &replay_mode_bit_pos, 8);
                }
                src = (u8 *)&game_get_machine_records_ptr()[i].entrant;
                mem_util_copy(&replay_mode_entrants[idx], src, 0xC);
#if VERSION != VERSION_JPN
                sels_set_machine_records(game_get_machine_records_ptr());
#endif
            } else {
                replay_mode_entrants[idx].car = game_grid_slots[i].car;
                e = &replay_mode_entrants[idx];
                e->color = 1 << game_grid_slots[i].color;
                e->balance = game_grid_slots[i].balance;
                e->part_count = 0;
                e->emblem_count = 0;
                e->cleared_byte = 0;
                e->cleared_lead_byte = 0;
                mem_util_set(replay_mode_entrants[i].name, 0x41, 5);
            }
            n++;
        } else {
            game_grid_slots[i].color = 0;
            game_grid_slots[i].balance = 0;
        }
    }
    if (ver >= 4) {
        for (k = 0; k < (u8)n; k++) {
            replay_state.wheel_steering[k] = replay_read_bits(replay_mode_stream, &replay_mode_bit_pos, 1);
        }
    }
    for (k = 0; k < (u8)n; k++) {
        replay_state.controller_kinds[k] = replay_read_bits(replay_mode_stream, &replay_mode_bit_pos, 2) + 1;
    }
    if (ver >= 5) {
        replay_state.total_frames = replay_read_bits(replay_mode_stream, &replay_mode_bit_pos, 20);
    }
    game_set_race_mode(6);
    game_init_race_state(0, lap_num, 1, course, 10, count, 0);
    game_set_player_cars(n, cars, colors, 0);
    game_set_player_entrants(n, replay_mode_entrants);
    game_request_start(replay_mode_race_setup, 1);
    if (flag != 0) {
        game_set_start_flags(0x20000);
    } else {
        game_clear_start_flags(0x20000);
    }
    game_set_start_flags(0x800000);
}
/* fzgx:end replay_mode_read_replay */

/* fzgx:begin replay_mode_read_replay_events */
static inline u32 replay_read(u32 bits) {
    u32 *pos = &replay_mode_bit_pos;
    return replay_read_bits(replay_mode_stream, pos, bits);
}

static inline f32 replay_read_f32(void) {
    u32 raw;
    f32 value;
    raw = replay_read(32);
    mem_util_copy(&value, &raw, 4);
    return value;
}


void replay_mode_read_replay_events(void) {
    RaceState race;
    s32 i;
    s32 j;

    game_get_race_state(&race);
    replay_state.buffer->event_count = replay_read(8);
    replay_state.player_count = race.player_count;
    for (i = 0; i < replay_state.buffer->event_count; i++) {
        replay_state.buffer->events[i].first_frame = replay_read(14);
        replay_state.buffer->events[i].last_frame = replay_read(14);
        replay_state.buffer->events[i].kind = replay_read(4);
        replay_state.buffer->events[i].car_index = replay_read(5);
        replay_state.buffer->events[i].other_car_index = replay_read(5);
        replay_state.buffer->events[i].start_rank = replay_read(5);
        replay_state.buffer->events[i].rank = replay_read(5);
        replay_state.buffer->events[i].leader = replay_read(5);
        for (j = 0; j < replay_state.player_count; j++) {
            replay_state.buffer->events[i].begin[j].x = replay_read_f32();
            replay_state.buffer->events[i].begin[j].y = replay_read_f32();
            replay_state.buffer->events[i].begin[j].z = replay_read_f32();
            replay_state.buffer->events[i].end[j].x = replay_read_f32();
            replay_state.buffer->events[i].end[j].y = replay_read_f32();
            replay_state.buffer->events[i].end[j].z = replay_read_f32();
        }
        replay_state.buffer->events[i].stage_begin.x = replay_read_f32();
        replay_state.buffer->events[i].stage_begin.y = replay_read_f32();
        replay_state.buffer->events[i].stage_begin.z = replay_read_f32();
        replay_state.buffer->events[i].stage_end.x = replay_read_f32();
        replay_state.buffer->events[i].stage_end.y = replay_read_f32();
        replay_state.buffer->events[i].stage_end.z = replay_read_f32();
    }
    replay_state.buffer->index = replay_read(VERSION_SELECT(14, 14, 13));
    for (i = 0; i <= replay_state.buffer->index; i++) {
        replay_state.buffer->inputs[i].requests = replay_read(8);
        replay_state.buffer->inputs[i].slide = replay_read(8);
        replay_state.buffer->inputs[i].accel = replay_read(7);
        replay_state.buffer->inputs[i].brake = replay_read(7);
        replay_state.buffer->inputs[i].count = replay_read(8);
        replay_state.buffer->inputs[i].steer = replay_read(8);
        replay_state.buffer->inputs[i].pitch = replay_read(8);
    }
    replay_set_input_end(replay_state.buffer->index);
    replay_state.buffer->index = 0;
}
/* fzgx:end replay_mode_read_replay_events */

/* fzgx:begin replay_mode_race_check_end */
// replay_mode_race_check_end: returns a constant.
int replay_mode_race_check_end(void) {
    return 0;
}
/* fzgx:end replay_mode_race_check_end */

/* fzgx:begin replay_mode_race_start */
s32 replay_mode_race_start(void) {
    hud_hide_all();
    return 0;
}
/* fzgx:end replay_mode_race_start */

/* fzgx:begin replay_mode_race_setup */
void replay_mode_race_setup(RaceState *race) {
    race->check_race_end = (GameModeFn)replay_mode_race_check_end;
    race->race_start_init = (GameStepFn)replay_mode_race_start;
    replay_mode_race_setup_cleared = 0;
}
/* fzgx:end replay_mode_race_setup */

/* fzgx:begin _prolog */
void _prolog(void) {
    rel_loader_mode_main = replay_mode_main;
    rel_loader_mode_draw = replay_mode_draw;
    rel_loader_submode_init = replay_mode_submode_init;
    mode_next_submode = SCENE_ID(0xA7);
    debug_text_clear();
    replay_mode_was_watched = 0;
}
/* fzgx:end _prolog */

/* fzgx:begin replay_mode_main */
// replay_mode_main: empty in retail (single blr).
void replay_mode_main(void) {
}
/* fzgx:end replay_mode_main */

/* fzgx:begin replay_mode_draw */
// replay_mode_draw: empty in retail (single blr).
void replay_mode_draw(void) {
}
/* fzgx:end replay_mode_draw */

/* fzgx:begin _epilog */
// _epilog: empty in retail (single blr).
void _epilog(void) {
}
/* fzgx:end _epilog */

/* fzgx:begin replay_mode_submode_init */
ReplayScene replay_mode_scenes[3] = {
    {"menu", replay_mode_menu_init, replay_mode_menu_main, replay_mode_menu_exit},
    {"watch", replay_mode_watch_init, replay_mode_watch_main, replay_mode_watch_exit},
    {"wait", replay_mode_wait_init, replay_mode_wait_main, replay_mode_wait_exit},
};

void replay_mode_submode_init(void) {
    ReplayScene *scene = replay_mode_scenes;

    scene += mode_current_submode - SCENE_ID(0xA7);
    rel_loader_submode_main = scene->main;
    rel_loader_submode_exit = scene->exit;
    scene->init();
}
/* fzgx:end replay_mode_submode_init */

/* fzgx:begin replay_mode_watch_init */
void replay_mode_watch_init(void) {
    game_replay_event_reader = replay_mode_read_replay_events;
}
/* fzgx:end replay_mode_watch_init */

/* fzgx:begin replay_mode_watch_exit */
// replay_mode_watch_exit: empty in retail (single blr).
void replay_mode_watch_exit(void) {
}
/* fzgx:end replay_mode_watch_exit */

/* fzgx:begin replay_mode_watch_main */
void replay_mode_watch_main(void) {
    if ((s32)game_run_frame() != 0) {
        replay_mode_was_watched = 1;
        mode_next_submode = SCENE_ID(0xA9);
        replay_mode_after_wait = SCENE_ID(0xA7);
    }
}
/* fzgx:end replay_mode_watch_main */

/* fzgx:begin replay_mode_menu_init */
/* The title picture of the replay menu. MWCC inlines it in replay_mode_menu_main and the link removes this copy.
   Its float literals are made here: they are at .rodata 0x0, before the colours of replay_mode_menu_init. */
static void replay_mode_draw_title(void) {
    FontDrawPacket packet;

    packet = sprite_default_packet;
    packet.image = VERSION_SELECT(0x9604, 0x9604, 0x9602);
    packet.x = 167.0f;
    packet.y = 38.0f;
    packet.z = 90.0f;
    packet.flags = 10;
    SprToBuf(&packet);
}

void replay_mode_menu_init(void) {
    replay_mode_event_manager = alloc_from_heap(__OSCurrHeap, TASK_MANAGER_SIZE(0x80), "replay_mode.c", VERSION_SELECT(0x244, 0x244, 0x23F));
    event_init(replay_mode_event_manager, 0x80);
    debug_text_clear();
    if (replay_mode_was_watched != 0) {
        fade_set_color((GXColor){0xFF, 0xFF, 0xFF, 0xFF});
    } else {
        fade_set_color((GXColor){0x00, 0x00, 0x00, 0x00});
    }
    fade_begin(1, 0x1E, replay_mode_event_manager);
    system_cursor.countdown = 0x4B0;
    rep_memcard_init(replay_mode_event_manager);
    rep_memcard_set_next_state(0);
    scene_models_load(1);
    load_mode_bitmaps(mode_current);
    sound_scene_begin();
    sound_bgm_play(sound_streams->bgm, 0x2E);
    replay_mode_leave_timer = 0xF;
    bitmap_create_heap(2);
    bitmap_cache_open(2, 0);
}
/* fzgx:end replay_mode_menu_init */

/* fzgx:begin replay_mode_menu_main */
/* the message bar text of the replay menu, by language */
char *replay_mode_menu_messages[6] = {
    VERSION_SELECT("Use \x83\xAD or \x83\xB5 to choose. ", "Use \x83\xAD or \x83\xB5 to choose. ", "Please choice. "),
    "",
    "",
    "",
    "",
    /* "choose an item with <button> or <button>." */
    "\x83\xAD\x82\xA9\x83\xB5\x82\xC5\x8D\x80\x96\xDA\x82\xF0\x91I\x82\xF1\x82\xC5\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81" "B",
};

void replay_mode_menu_main(void) {
    SelS_DispPolygonBG(NULL);
    SelS_DispSpriteBG();
    replay_mode_draw_title();
    sels_disp_message_bar(replay_mode_menu_messages[main_language]);
    sels_disp_button_guide(VERSION_SELECT(0x28000000, 0x24000000, 0x28000000));
    event_set_manager(replay_mode_event_manager);
    event_exec();
    if (rep_memcard_is_busy() == 0) {
        if (rep_memcard_is_canceled() != 0) {
            fade_set_color((GXColor){0x00, 0x00, 0x00, 0x00});
            fade_begin(0, 15, replay_mode_event_manager);
            sound_fade_flags |= 0x24;
            if (fade_is_active() == 0) {
                mode_next = 1;
            }
        } else if (replay_mode_leave_timer == 15) {
            fade_set_color((GXColor){0x00, 0x00, 0x00, 0x00});
            fade_begin(0, 15, replay_mode_event_manager);
            replay_mode_leave_timer -= 1;
        } else if (replay_mode_leave_timer > 0) {
            replay_mode_leave_timer -= 1;
            return;
        } else {
            mode_next_submode = SCENE_ID(0xA9);
            replay_mode_after_wait = SCENE_ID(0xA8);
        }
        timer_set_main_events_done();
        event_set_manager(replay_mode_event_manager);
        event_exec();
    }
}
/* fzgx:end replay_mode_menu_main */

/* fzgx:begin replay_mode_menu_exit */
void replay_mode_menu_exit(void) {
    bitmap_cache_close(2);
    bitmap_destroy_heap(2);
    sound_scene_end();
    load_free_mode_bitmaps(mode_current);
    scene_models_free(1);
    replay_mode_card_data = rep_memcard_take_data(boot_picture_image_ptr);
    rep_memcard_exit();
}
/* fzgx:end replay_mode_menu_exit */

/* fzgx:begin replay_mode_wait_init */
void replay_mode_wait_init(void) {
    replay_mode_wait_timer = 3;
}
/* fzgx:end replay_mode_wait_init */

/* fzgx:begin replay_mode_wait_main */
void replay_mode_wait_main(void) {
    if (replay_mode_wait_timer-- <= 0) {
        if (mode_next != 1 && replay_mode_after_wait != SCENE_ID(0xA7)) {
            replay_mode_read_replay();
        }
        if (replay_mode_event_manager != 0) {
            event_set_manager(replay_mode_event_manager);
            event_exit();
            alloc_free_to_heap(__OSCurrHeap, replay_mode_event_manager, "replay_mode.c", VERSION_SELECT(713, 713, 708));
            replay_mode_event_manager = 0;
        }
        mode_next_submode = replay_mode_after_wait;
    }
}
/* fzgx:end replay_mode_wait_main */

/* fzgx:begin replay_mode_wait_exit */
// replay_mode_wait_exit: empty in retail (single blr).
void replay_mode_wait_exit(void) {
}
/* fzgx:end replay_mode_wait_exit */
