/* Built with -fp_contract off (TU-wide build setting, MWCC's default; SMB1's game code from the same engine builds this way). */
#include "dolphin/gx/GXStruct.h"
#include "types.h"
#include "game/race_state.h"
#include "rel/main_rel/bitmap_api.h"
#include "rel/main_rel/sound_se.h"
#include "font.h"



#include "game/mode.h"
#include "game/pad.h"
extern GamePad pad_buttons[4];
extern u8 result_mode;
#include "game/game_main.h"

extern void hud_hide_all(void);
extern s8 camera_set_type(s8, u32);
extern void game_set_player_cars(u8 count, u8 *names, u8 *codes, u32 *values);
extern void game_init_race_state(void *, u8, u8, u8, u8, u8, u32);
extern void game_set_demo_player_car_count(u8);
extern void game_set_race_mode(u8);
extern void game_request_start(void (*setup)(RaceState *), u8 hosted);
extern void game_set_exit_callback(void (*setup)(RaceState *gs));
extern s32 ranking_load_course(s32);
extern void result_list_set_page_rows(u8);
extern void result_ranking_init(void);
extern void ranking_alloc(void);
extern void result_ranking_update(void *, s16);
extern void result_draw_list(s32 mode, u8 *course);
extern void font_begin_text_bounds(void);
extern void font_draw_frame(GXColor color, f32 value);
extern int game_run_frame(void);
extern void screen_fade_set_alpha(f32);
extern void game_request_immediate_exit(void);
extern void ranking_free(void);
extern void result_ranking_exit(void);

u8 title_ranking_last_course = 36;

u8 title_ranking_course = 0;
s32 title_ranking_start_timer = 0;
s32 title_ranking_frames_left = 0;
s32 title_ranking_was_operated = 0;

int title_ranking_race_update(void) {
    return 0;
}

int title_ranking_race_check_end(void) {
    return 0;
}

int title_ranking_race_update_paused(void) {
    return 2;
}

s32 title_ranking_race_start(void) {
    hud_hide_all();
    return 0;
}

void title_ranking_race_setup(RaceState *race) {
    race->race_update = (GameStepFn)title_ranking_race_update;
    race->race_update_paused = (s32 (*)(void))title_ranking_race_update_paused;
    race->check_race_end = (GameModeFn)title_ranking_race_check_end;
    race->race_start_init = (GameStepFn)title_ranking_race_start;
    race->flags = race->flags | 513;
    race->flags = (race->flags | 0x200000) | 256;
    race->flags = race->flags | 32768;
    race->flags = race->flags | 0x1000000;
    camera_set_type(1, 0);
}

void title_ranking_race_exit(void) {
}

void title_ranking_screen_init(void) {
    title_ranking_start_timer = 4;
}

void title_ranking_screen_update(void) {
    const char *msgs[6] = {
        "By inputting data with the Paddle lever, view\nchange button and/or start button during the\nran"    "king display, you can sort by best laps,\nmaximum speed and machine type ranking. ",
        "GER", "FRA", "SPA", "ITA",
        "\203u\201[\203X\203g\203{\203^\203\223\202\342\203r\203\205\201[\203`\203F\203\223\203W\203{\203^\203\223\202\310\202\307\202\360\211\237\202\267\202\306\n\203\211\203\223\203L\203\223\203O\202\314\225\134\216\246\202\360\220\330\202\350\221\326\202\246\202\351\202\261\202\306\202\252\202\305\202\253\202\334\202\267\201B",
    };
    s32 n;
    s32 m;
    f32 x;
    f64 curve;
    f32 alpha;
    f64 t;

    if (title_ranking_start_timer == 1) {
        n = title_ranking_last_course + 1;
        m = n > 36 ? 31 : (n < 31 ? 36 : n);
        title_ranking_course = m;
        title_ranking_last_course = m;
        game_set_race_mode(6);
        game_init_race_state(0, 3, 1, title_ranking_last_course, 10, 10, 0);
        game_set_player_cars(0, 0, 0, 0);
        game_request_start(title_ranking_race_setup, 1);
        game_set_exit_callback((void *)title_ranking_race_exit);
        game_set_demo_player_car_count(0);
        result_list_set_page_rows(result_mode);
        result_ranking_init();
        ranking_alloc();
        ranking_load_course(title_ranking_course);
        title_ranking_frames_left = 1020;
        title_ranking_was_operated = 0;
        bitmap_load(149);
        bitmap_load(151);
        bitmap_load(152);
    }
    if (title_ranking_start_timer-- > 0) {
        return;
    }
    if (title_ranking_was_operated == 0 && title_ranking_frames_left == 989.0) {
        sound_se_play(0xA9121C00);
    }
    if (title_ranking_was_operated == 0) {
        curve = title_ranking_frames_left < 795.0 ? (f32)(title_ranking_frames_left - 795.0) / 15.0
              : (title_ranking_frames_left > 975.0 ? (f32)(title_ranking_frames_left - 975.0) / 15.0 : 0.0);
        x = 320.0 + (640.0 * curve);
        t = (title_ranking_frames_left < 780.0 || 990.0 < title_ranking_frames_left) ? 0.0
          : ((795.0 < title_ranking_frames_left && title_ranking_frames_left < 975.0) ? 1.0
          : ((780.0 <= title_ranking_frames_left && title_ranking_frames_left <= 795.0) ? (f32)(title_ranking_frames_left - 780.0) / 15.0
          : (f32)(990.0 - title_ranking_frames_left) / 15.0));
        alpha = t;
        alpha *= alpha;
        font_reset();
        font_enable_flags(0x80000000);
        font_set_space_scale(0.5f);
        font_set_align(9);
        font_set_pos(x, 240.0f);
        font_set_z(0.0f);
        if (main_language == 5) {
            font_set_scale(1.0f, 1.0f);
        } else {
            font_set_scale(0.8333333f, 0.8333333f);
        }
        font_set_alpha(alpha);
        font_begin_text_bounds();
        font_set_vertex_callback(sprite_outline_callback);
        font_set_vertex_callback_param(5.0f);
        font_print(msgs[main_language]);
        font_draw_frame((GXColor){0xFF, 0xFF, 0xFF, 255.0f * alpha}, 20.0f);
    }
    result_ranking_update(&title_ranking_course, 0);
    if (PAD_BIT(pad_buttons[1].pressed.buttons, 3) || PAD_BIT(pad_buttons[1].pressed.buttons, 2) || PAD_BIT(pad_buttons[1].pressed.buttons, 0)
        || PAD_BIT(pad_buttons[1].pressed.buttons, 1) || PAD_BIT(pad_buttons[0].pressed.buttons, 11) || PAD_BIT(pad_buttons[0].pressed.buttons, 9)
        || PAD_BIT(pad_buttons[0].pressed.buttons, 8)) {
        if (0 == title_ranking_was_operated) {
            title_ranking_frames_left += 1800.0;
            title_ranking_was_operated = 1;
        }
    }
    result_draw_list(10, &title_ranking_course);
    if (game_run_frame()) {
        mode_next_submode = 0x9e;
    } else if (title_ranking_frames_left-- < 0) {
        screen_fade_set_alpha(1.0f);
        game_request_immediate_exit();
    }
}

void title_ranking_screen_exit(void) {
    bitmap_free(149);
    bitmap_free(152);
    bitmap_free(151);
    ranking_free();
    result_ranking_exit();
}
