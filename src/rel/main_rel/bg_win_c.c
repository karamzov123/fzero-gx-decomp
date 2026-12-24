/* Built with -fp_contract off (TU-wide build setting, MWCC's default; SMB1's game code from the same engine builds this way). */
#include "game/game_progress.h"
#include "types.h"
#include "rel/main_rel/sound_se.h"
#include "rel/main_rel/camera_view.h"
#include "dolphin/gx/GXFunc.h"
#include "dol/gxutil.h"
#include "dol/mathutil.h"
#include "rel/main_rel/globals.h"
#include "font.h"
#include "font_color.h"
#include "game/pad.h"
#include "version.h"

/* GFZJ01 lacks one entry of the image table below 0x941E, so its ids from 0x9420 on are one lower. */
#define BG_WIN_IMAGE(usa) VERSION_SELECT(usa, usa, (usa) - 1)

/* Per-player window state, 0x34 bytes. */
typedef struct {
    u8 flags;
    u8 boost_timer;
    u8 final_lap_timer;
    u8 lap_time_timer;
    u32 lap_time;
    u8 laps_done;
    u8 time_gap_timer;
    u8 time_extension_timer;
    u8 retire_shown;
    u32 lap_end_total_time;
    u32 lap_times[8];
    f32 lap_list_rows;
} GameResultView;


extern u8 game_time_over_view_mask;
extern u8 game_energy_out_view_mask;
extern u8 game_course_out_view_mask;
extern u8 game_goal_view_mask;
extern u16 game_view_end_timers[4];

typedef struct { u8 m, s; u16 ms; u8 pad[0x14]; u16 valid; } Time;
struct GameResultGapView {
    u8 flags;
    u8 pad_1[7];
    u8 laps_done;
    u8 time_gap_timer;
    u8 pad_A[2];
    u32 lap_end_total_time;
};
typedef struct { s32 x,y,w,h; } Strip;
typedef struct { Strip strips[6]; } Strips;
typedef struct { u8 pad[4]; s16 index; } Player;
typedef struct { u32 words[14]; } CourseRecord;
typedef s32 (*BgWinCurrentViewFunc)(void);
typedef void (*BgWinGetViewportFunc)(f32 *values);
typedef void (*BgWinDrawViewEndFunc)(s32 index, u32 mask);
typedef s32 (*BgWinBitmapLoadedFunc)(s32 value);
typedef void (*BgWinViewportRelativeFunc)(s32 value);
typedef s32 (*BgWinCourseRecordsFunc)(s16, void *, void *, void *);
typedef s32 (*BgWinGhostResultFunc)(void);
typedef s8 (*BgWinResultRankFunc)(s32);
typedef void (*BgWinCellGridFunc)(s16, s16, s16, s16, s16, s16);
typedef void (*BgWinViewEndViewportRelativeFunc)(int);
typedef void (*BgWinFontAlignFunc)(int);
typedef void (*BgWinDrawRetireFunc)(u16);
typedef void (*BgWinResultSeFunc)(int, u8);

extern void event_finish_current(void);
#include "rel/main_rel/task_manager.h"
extern void ex_time_cnt(u8 *value);
extern void count_down_event(u8 *value);
extern void game_result_draw_view_messages(s32);
extern void game_result_draw_view_end(int, int);
extern u32 bitmap_is_loaded(s32);
extern void result_draw(void);
extern void * car_get_body(int);
extern u16 bitmap_get_image_height(u32);
extern s32 ranking_get_course_records(u32 id, TimeRecord *time, TimeRecord *max_speed, TimeRecord *best_lap);
extern u32 ghost_get_result(void);
extern f32 sprite_to_viewport_width(f32);
extern f32 sprite_to_viewport_height(f32);
extern f32 sprite_to_viewport_x(f32);
extern f32 sprite_to_viewport_y(f32);
extern void game_result_set_view_scissor_shift_x(const FontDrawPacket *, FontVertex *);
extern void sels_find_cup_course(s16, s16 *, s16 *);
extern void ax_get_dummy_course_record(u8, Time *);
extern s32 game_is_sound_enabled(void);
extern u32 result_get_rank(s32);
extern void sound_play_place_se(u8);
extern void sprite_set_cell_grid(u16, u16, u16, u16, u16, u16);
extern void sprite_set_cell(FontDrawPacket *, u32, s16, s16);
extern f32 mathutil_sin(s32);
extern void game_result_draw_retire(int);
extern void game_result_draw_goal(s32, s32);
extern void sound_play_result_se(s32, u8);
extern void game_result_draw_time_gap(struct GameResultGapView *player);

f32 game_result_viewports[4][4];
GameResultView game_result_views[4];
f32 game_result_reset_cleared;
u8 game_result_second_gap_requested;
s32 game_result_lap_leaders[8];
TaskManager *game_result_second_gap_manager;

void GameResultDisp(void) {
    s32 index;
    u8 mask;
    u8 flags;
    s32 hit;
    f32 values[4];
    f32 *output;

    index = ((BgWinCurrentViewFunc)camera_get_current_view)();
    mask = 1 << index;
    if ((game_race_state.flags & 0x00000800) != 0) {
        return;
    }

    ((BgWinGetViewportFunc)GXGetViewportv)(values);
    *((f32 *)&game_result_viewports + ((4) * (index))) = (*((0) + (values)));
    output = (f32 *)&game_result_viewports;
    *(output + ((4) * (index)) + 1) = (*((1) + (values)));
    *(output + ((4) * (index)) + 2) = (*((2) + (values)));
    *(output + ((4) * (index)) + 3) = (*((3) + (values)));

    flags = game_goal_view_mask |
            game_energy_out_view_mask |
            game_course_out_view_mask |
            game_time_over_view_mask;
    hit = flags & mask;

    if (hit != 0) {
        hud_flags[index] &= VERSION_SELECT(0x3c2, 0x3c2, 0x3c0);
    }

    if (hit == 0) {
        GameResultView *state = &game_result_views[index];

        if ((state->flags & 0x4) == 0) {
            game_result_draw_view_messages(index);
        }
    }

    if ((game_race_state.flags & 0x8) != 0) {
        return;
    }

    if (hit != 0) {
        ((BgWinDrawViewEndFunc)game_result_draw_view_end)(index, mask);
    }

    if ((game_race_state.flags & 0x1000) == 0) {
        return;
    }
    if (((BgWinBitmapLoadedFunc)bitmap_is_loaded)(0x97) == 0) {
        return;
    }
    if (game_view_end_timers[index] != 0) {
        return;
    }

    font_reset();
    ((BgWinViewportRelativeFunc)font_set_viewport_relative)(1);
    result_draw();
    ((BgWinViewportRelativeFunc)font_set_viewport_relative)(0);
}

/* the packet is only read: through a const pointer the GC/2.5 scheduler hoists the +0x54 load above the
 * saved-LR store, as retail does */
void game_result_set_view_scissor(const FontDrawPacket *packet) {
    s32 index = packet->vertex_callback_param;

    gx_cache_set_scissor(game_result_viewports[index][0], game_result_viewports[index][1], game_result_viewports[index][2],
                game_result_viewports[index][3]);
}

/* Vertex callback of the FontDrawPacket family (like game_result_set_view_scissor). */
void game_result_set_view_scissor_shift_x(const FontDrawPacket *packet, FontVertex *v) {
    s32 index = packet->vertex_callback_param / 1000000.0f;

    gx_cache_set_scissor(game_result_viewports[index][0], game_result_viewports[index][1], game_result_viewports[index][2],
                game_result_viewports[index][3]);
    v[0].x += packet->vertex_callback_param - (f32)(index * 1000000);
    v[1].x += packet->vertex_callback_param - (f32)(index * 1000000);
}

/* LOST CODE (docs/LOST_CODE.md): a function that seems to draw on the screen is gone. Only a colour and twenty
   numbers are left.
   STRIPPED-FUNCTION STAND-IN, not original code: layout stub. Retail .rodata 0xDD68..0xDDBC holds a
   colour and twenty float literals that no function of this TU loads: most likely a stripped static
   helper defined here (it draws: 320x240 screen, 464, 255, 16384/32768 angles). */
static void bg_win_c_standin_draw_constants(FontColor *color, f32 *out, f32 x) {
    *color = (FontColor){0xFF, 0xFF, 0xFF, 0x00};
    out[0] = x + 320.0f;
    out[1] = x + 240.0f;
    out[2] = x + 1.0f;
    out[3] = x + 0.8f;
    out[4] = x + 464.0f;
    out[5] = x + 5.0f;
    out[6] = x + 0.7f;
    out[7] = x + 255.0f;
    out[8] = x + 3.3f;
    out[9] = x + 20.0f;
    out[10] = x + 0.5f;
    out[11] = x * 0.0f;
    out[12] = x + 800.0f;
    out[13] = x + 42.0f;
    out[14] = x + 30.0f;
    out[15] = x + 16384.0f;
    out[16] = x + 32768.0f;
    out[17] = x + 0.001f;
    out[18] = x + 3.0f;
    out[19] = x + 8.0f;
}

#define CLAMP(v, lo, hi) ((v) < (lo) ? (lo) : ((v) > (hi) ? (hi) : (v)))

#define CONVERT(p) \
    (p).scale_x = sprite_to_viewport_width((p).scale_x); \
    (p).scale_y = sprite_to_viewport_height((p).scale_y); \
    (p).x = sprite_to_viewport_x((p).x); \
    (p).y = sprite_to_viewport_y((p).y)

#define SET_COLOR(p, v) (p).color_add.r = (p).color_add.g = (p).color_add.b = (v)

#define SET_VALUE(p, v) ((p).vertex_callback_param = (v))

static inline s32 game_result_get_ordinal(s32 n) {
    s32 teen = 0;
    s32 last;
    n %= 100;
    if (n >= 10 && n <= 20) teen = 1;
    if (teen) return 3;
    teen = 0;
    last = n % 10;
    if (last >= 4 || last == 0) teen = 1;
    return teen ? 3 : last - 1;
}

void game_result_draw_goal(s32 end_timer, s32 view) {
    FontDrawPacket p;
    Strips strips = {{{0, 0, 75, 100}, {76, 0, 35, 100}, {152, 0, 75, 100}, {76, 0, 35, 100}, {228, 0, 75, 100}, {304, 0, 75, 100}}};
    CourseRecord rank1, rank2, rank3;
    CourseRecord rank4, rank5, rank6;
    Time time;
    s16 cup, index;
    u8 digit;
    s32 number;
    u8 suffix;
    u32 record;
    s32 i;
    s32 half_height;
    s32 image_height;
    s32 x;
    s32 other;
    GamePlayer *view_player;
    GamePlayer *entry;
    s32 bad;
    s32 current;
    s32 work;
    s32 total;
    s32 best;
    u8 place;
    f32 fade, fade5, scale, stretch;
    u32 record2;
    s32 clamped;
    f32 fade4, stretch3, stretch4, stretch5;
    s32 start;
    s32 y;
    s32 otherY;
    s32 id;

    if (game_race_state.flags & 0x1000) return;
    if (game_race_state.mode == 2) start = 0;
    else if (game_race_state.flags & 0x4000000) start = 0;
    else start = 300;

    entry = &game_race_state.players[((Player *)car_get_body(view))->index];
    half_height = (bitmap_get_image_height(0x941D) >> 1) & 0x7FFF;
    image_height = bitmap_get_image_height(0x941D);
    ((BgWinCourseRecordsFunc)ranking_get_course_records)(game_race_state.course_id, &rank1, &rank2, &rank3);
    if (rank1.words[0] > (record = entry->race_times[game_race_state.race_index]) || record < game_race_state.target_time) {
        if (game_race_state.mode == 2 && ((BgWinGhostResultFunc)ghost_get_result)()) {
            other = bitmap_get_image_height(BG_WIN_IMAGE(0x9420));
            y = (240.0f - (half_height / 2) - (image_height / 2));
            otherY = (240.0f + (half_height / 2) + (other / 2));
        } else {
            other = bitmap_get_image_height(0x941B);
            y = (240.0f - (half_height / 2) - (image_height / 2));
            otherY = (240.0f + (half_height / 2) + (other / 2));
        }
    } else {
        if (game_race_state.mode == 2 && ((BgWinGhostResultFunc)ghost_get_result)()) { y = 240; otherY = 0; }
        else { y = 240; otherY = 0; }
    }

    if (game_race_state.mode == 2 && ((BgWinGhostResultFunc)ghost_get_result)()) {
        s32 elapsed = 480 - end_timer;

        fade = CLAMP(elapsed / 120.0f, 0.0f, 1.0f);
        if (((BgWinGhostResultFunc)ghost_get_result)() == 1) {
            f32 amount = CLAMP(elapsed / 10.0f, 0.0f, 1.0f);
            f32 growth;
            p = sprite_default_packet;
            growth = 20.0f * (1.0f - amount);
            p.image = BG_WIN_IMAGE(0x9434);
            p.x = 320.0f;
            p.y = y;
            p.flags = 10;
            p.alpha = amount;
            stretch = 1.0f + growth;
            p.scale_x *= stretch;
            p.scale_y /= stretch;
            SET_COLOR(p, ((255.0f * growth) / 10.0f));
            CONVERT(p);
            SprToBuf(&p);
        } else {
            p = sprite_default_packet;
            p.image = BG_WIN_IMAGE(0x9420);
            p.x = 320.0f;
            p.y = y;
            p.flags = 10;
            CONVERT(p);
            p.alpha = fade;
            SprToBuf(&p);
        }
    } else {
        total = 0;
        for (i = 0; i < 5; i++) {
            total += strips.strips[i].w;
            total++;
        }
        total += strips.strips[5].w;
        total += strips.strips[0].h * mathutil_tan(0xAAA);
        x = 320.0f - (total / 2);
        for (i = 0; i < 6; i++) {
            if (end_timer <= 480 - i * 5 && end_timer >= start) {
                f32 zoom;
                zoom = (f32)end_timer - (480 - (i + 1) * 5);
                if (zoom < 1.0f) {
                    if (zoom < 0.0f && zoom > -10.0f) {
                        zoom = 1.0f + (0.25f * mathutil_sin(((32768.0f * -zoom) / 10.0f)));
                    } else {
                        zoom = 1.0f;
                    }
                }
                p = sprite_default_packet;
                p.image = 0x941B;
                sprite_set_image_rect(&p, p.image, strips.strips[i].x, strips.strips[i].y,
                           strips.strips[i].w, strips.strips[i].h);
                p.x = (x + strips.strips[i].w / 2);
                p.y = y;
                p.z = 100.0f - zoom;
                p.alpha = 1.0f - (0.5f * (zoom - 1.0f)) / 5.0f;
                if (end_timer < start + 10) {
                    stretch3 = 2.0f * (start + 10 - end_timer);
                    p.scale_x *= stretch3;
                    p.scale_y /= stretch3;
                    SET_COLOR(p, ((255.0f * stretch3) / 10.0f));
                    p.alpha = 1.0f - stretch3 / 20.0f;
                }
                p.scale_x *= zoom;
                p.scale_y *= zoom;
                CONVERT(p);
                p.vertex_callback = game_result_set_view_scissor_shift_x;
                SET_VALUE(p, sprite_to_viewport_width(strips.strips[i].h * mathutil_tan(0xAAA)) + (view * 1000000));
                p.flags = 0x400000A;
                SprToBuf(&p);
                x += strips.strips[i].w;
                x++;
            }
        }
    }

    if (game_race_state.mode == 2) {
        view_player = &game_race_state.players[((Player *)car_get_body(view))->index];
        bad = 0;
        sels_find_cup_course(game_race_state.course_id, &cup, &index);
        best = game_race_state.target_time;
        ax_get_dummy_course_record((u8)index, &time);
        current = time.s * 1000 + time.m * 60000 + time.ms;
        if (time.valid == 0 || current == 0x7FFFF) bad = 1;
        if (current > best) bad = 1;
        ((BgWinCourseRecordsFunc)ranking_get_course_records)(game_race_state.course_id, &rank4, &rank5, &rank6);
        if (rank4.words[0] > (record2 = view_player->race_times[game_race_state.race_index])) {
            work = 1;
            id = 0x941D;
            if (game_is_sound_enabled()) {
                if (end_timer == 420) sound_se_play(0xA9064900);
                if (end_timer == 360) sound_se_play(0xA9064A00);
            }
        } else if (bad && record2 < game_race_state.target_time) {
            work = 0;
        } else if (current > record2) {
            work = 0;
            if (game_is_sound_enabled() && end_timer == 420) sound_se_play(0xA9072A00);
        } else {
            work = 0;
        }
        if (work && end_timer > start && end_timer < 480) {
            p = sprite_default_packet;
            p.image = id;
            p.x = 320.0f;
            p.y = otherY;
            p.flags = 0x400000A;
            clamped = end_timer < 420 ? 420 : end_timer > 480 ? 480 : end_timer;
            fade4 = (480 - clamped) / 60.0f;
            p.alpha = fade4;
            if (work == 1 && fade4 < 1.0f) {
                f32 amount = 1.0f - fade4;
                f32 growth = 1.0f + (10.0f * amount);
                p.x = 320.0f + (5120.0f * amount);
                p.scale_x *= growth;
                p.scale_y /= growth;
                p.alpha = fade4 / 1.5f;
            }
            if (end_timer < start + 10) {
                stretch4 = 2.0f * (start + 10 - end_timer);
                p.scale_x *= stretch4;
                p.scale_y /= stretch4;
                SET_COLOR(p, ((255.0f * stretch4) / 10.0f));
                p.alpha = 1.0f - stretch4 / 20.0f;
            }
            CONVERT(p);
            p.vertex_callback = (FontVertexCallback)game_result_set_view_scissor;
            SET_VALUE(p, view);
            SprToBuf(&p);
            if (work == 1 && p.alpha < 1.0f) {
                p.x = 320.0f - (5120.0f * (1.0f - p.alpha));
                p.x = sprite_to_viewport_x(p.x);
                SprToBuf(&p);
            }
        }
    } else if (end_timer <= start) {
        place = ((BgWinResultRankFunc)result_get_rank)(view);
        number = place + 1;
        suffix = game_result_get_ordinal(number);
        scale = 20.0f - (start - end_timer);
        if (scale < 1.0f) scale = 1.0f;
        fade5 = 1.0f - (0.5f * (scale - 1.0f)) / 20.0f;
        if (end_timer == start - 5) sound_play_place_se(place);
        if (place < 3) {
            p = sprite_default_packet;
            p.image = BG_WIN_IMAGE(0x9459);
            ((BgWinCellGridFunc)sprite_set_cell_grid)(0, 0, 112, bitmap_get_image_height(p.image), 3, 1);
            sprite_set_cell(&p, p.image, place, 0);
            p.x = 320.0f;
            p.y = (((bitmap_get_image_height(p.image) >> 1) & 0x7FFF) + 144);
            p.scale_x *= scale;
            p.scale_y *= scale;
            p.alpha = fade5;
            p.flags = 0x400000B;
            CONVERT(p);
            p.vertex_callback = (FontVertexCallback)game_result_set_view_scissor;
            SET_VALUE(p, view);
            SprToBuf(&p);

            p = sprite_default_packet;
            p.image = BG_WIN_IMAGE(0x9424);
            ((BgWinCellGridFunc)sprite_set_cell_grid)(0, 0, 120, bitmap_get_image_height(p.image), 3, 1);
            sprite_set_cell(&p, p.image, suffix, 0);
            p.x = 320.0f;
            p.y = 208.0f;
            p.scale_x *= scale;
            p.scale_y *= scale;
            p.alpha = fade5;
            p.flags = 0x4000005;
            CONVERT(p);
            p.vertex_callback = (FontVertexCallback)game_result_set_view_scissor;
            SET_VALUE(p, view);
            SprToBuf(&p);
        } else if (place < 9) {
            p = sprite_default_packet;
            p.image = BG_WIN_IMAGE(0x945A);
            ((BgWinCellGridFunc)sprite_set_cell_grid)(0, 0, 112, (bitmap_get_image_height(p.image) >> 1) & 0x7FFF, 5, 2);
            sprite_set_cell(&p, p.image, number % 5, number / 5);
            p.x = 320.0f;
            p.y = (((bitmap_get_image_height(p.image) >> 1) & 0x7FFF) / 2 + 144);
            p.scale_x *= scale;
            p.scale_y *= scale;
            p.alpha = fade5;
            p.flags = 0x400000B;
            CONVERT(p);
            p.vertex_callback = (FontVertexCallback)game_result_set_view_scissor;
            SET_VALUE(p, view);
            SprToBuf(&p);

            p = sprite_default_packet;
            p.image = BG_WIN_IMAGE(0x9426);
            ((BgWinCellGridFunc)sprite_set_cell_grid)(0, 0, 120, bitmap_get_image_height(p.image), 4, 1);
            sprite_set_cell(&p, p.image, suffix, 0);
            p.x = 320.0f;
            p.y = 208.0f;
            p.scale_x *= scale;
            p.scale_y *= scale;
            p.alpha = fade5;
            p.flags = 0x4000005;
            CONVERT(p);
            p.vertex_callback = (FontVertexCallback)game_result_set_view_scissor;
            SET_VALUE(p, view);
            SprToBuf(&p);
        } else {
            p = sprite_default_packet;
            p.image = BG_WIN_IMAGE(0x945A);
            ((BgWinCellGridFunc)sprite_set_cell_grid)(0, 0, 112, (bitmap_get_image_height(p.image) >> 1) & 0x7FFF, 5, 2);
            digit = number % 10;
            sprite_set_cell(&p, p.image, digit % 5, digit / 5);
            p.x = 320.0f;
            p.y = (((bitmap_get_image_height(p.image) >> 1) & 0x7FFF) / 2 + 144);
            stretch5 = 0.9f * scale;
            p.scale_x *= stretch5;
            p.scale_y *= scale;
            p.flags = 0x400000A;
            CONVERT(p);
            p.vertex_callback = (FontVertexCallback)game_result_set_view_scissor;
            SET_VALUE(p, view);
            SprToBuf(&p);

            p = sprite_default_packet;
            p.image = BG_WIN_IMAGE(0x945A);
            ((BgWinCellGridFunc)sprite_set_cell_grid)(0, 0, 112, (bitmap_get_image_height(p.image) >> 1) & 0x7FFF, 5, 2);
            digit = number / 10;
            sprite_set_cell(&p, p.image, digit % 5, digit / 5);
            p.x = 320.0f - (50.0f * scale);
            p.y = (((bitmap_get_image_height(p.image) >> 1) & 0x7FFF) / 2 + 144);
            p.scale_x *= stretch5;
            p.scale_y *= scale;
            p.flags = 0x400000B;
            CONVERT(p);
            p.vertex_callback = (FontVertexCallback)game_result_set_view_scissor;
            SET_VALUE(p, view);
            SprToBuf(&p);

            p = sprite_default_packet;
            p.image = BG_WIN_IMAGE(0x9426);
            ((BgWinCellGridFunc)sprite_set_cell_grid)(0, 0, 120, bitmap_get_image_height(p.image), 4, 1);
            sprite_set_cell(&p, p.image, suffix, 0);
            p.x = 370.0f;
            p.y = 208.0f;
            p.scale_x *= scale;
            p.scale_y *= scale;
            p.alpha = fade5;
            p.flags = 0x4000005;
            CONVERT(p);
            p.vertex_callback = (FontVertexCallback)game_result_set_view_scissor;
            SET_VALUE(p, view);
            SprToBuf(&p);
        }
    }
}

#undef CLAMP
#undef CONVERT
#undef SET_COLOR
#undef SET_VALUE

void game_result_draw_retire(int end_timer) {
    FontDrawPacket s;

    s = sprite_default_packet;

    if (game_race_state.flags & 0x8000) {
        return;
    }

    s.x = 320.0f;
    s.y = 240.0f;
    s.image = BG_WIN_IMAGE(0x942B);
    s.flags = 10;

    if (camera_get_view_count() > 1 || game_race_state.machine_stock == 0) {
        if (240.0f < end_timer) {
            s.alpha = (end_timer - 240.0f) / 60.0f * 2.0f;
            if (s.alpha > 1.0f) {
                s.alpha = 1.0f;
            }
            s.alpha = 1.0f - s.alpha;
        } else {
            s.alpha = 1.0f;
        }
    } else {
        if (240.0f < end_timer) {
            f32 u = (end_timer - 240.0f) / 60.0f;
            if (u > 1.0f) {
                u = 1.0f;
            }
            s.alpha = 1.0f - u;
        } else if (end_timer < 60.0f) {
            s.alpha = end_timer / 60.0f;
        } else {
            s.alpha = 1.0f;
        }
    }

    s.scale_y = 1.0f;
    s.scale_x = 1.0f;
    s.x = sprite_to_viewport_x(s.x);
    s.y = sprite_to_viewport_y(s.y);
    s.z = 2.0f;
    s.scale_x = s.scale_x * (camera_get_view_count() == 1 ? 1.0f : 0.8f);
    s.scale_y = s.scale_y * (camera_get_view_count() == 1 ? 1.0f : 0.8f);
    SprToBuf(&s);
}

void game_result_draw_view_end(int index, int flags) {
    int state;

    flags &= 0xff;
    if (game_time_over_view_mask & flags) {
        state = 4;
    } else if (game_course_out_view_mask & flags) {
        state = 2;
    } else if (game_energy_out_view_mask & flags) {
        state = 1;
    } else if (game_goal_view_mask & flags) {
        state = 3;
    } else {
        return;
    }

    if (game_race_state.flags & 0x1000) {
        game_result_views[index].retire_shown = 0;
    } else {
        game_result_views[index].retire_shown = 1;
    }

    font_set_pos(320.0f, 128.0f);
    font_reset();
    font_set_viewport_relative(1);
    font_enable_shadow();
    font_set_align(9);

    switch (state) {
    case 1: {
        u16 v = game_view_end_timers[index];
        if (game_result_views[index].retire_shown != 0) {
            game_result_draw_retire(v);
        }
        break;
    }
    case 2: {
        u16 v = game_view_end_timers[index];
        if (game_result_views[index].retire_shown != 0) {
            game_result_draw_retire(v);
        }
        break;
    }
    case 3:
        game_result_draw_goal(game_view_end_timers[index], index);
        break;
    case 4: {
        u16 v = game_view_end_timers[index];
        if (game_result_views[index].retire_shown != 0) {
            game_result_draw_retire(v);
        }
        break;
    }
    }

    font_disable_shadow();
    font_set_viewport_relative(0);
    sound_play_result_se(index, state);
}

f32 game_result_get_lap_list_rows(u32 view) {
    return game_result_views[view].lap_list_rows;
}

void count_down_event(u8 *value) {
    u8 time = *value;

    if (time == 0) {
        event_finish_current();
    } else {
        *value = time - 1;
    }
}

void ex_time_cnt(u8 *value) {
    u8 time = *value;

    if (time == 0) {
        event_finish_current();
    } else if (time != 0xff) {
        *value = time - 1;
    }
}

// Hides the timed messages of a view.

void game_result_hide_messages(s32 index) {
    game_result_views[index].flags |= 4;
}


void game_result_reset(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        game_result_views[i].flags = 0;
        game_result_views[i].boost_timer = 0;
        game_result_views[i].final_lap_timer = 0;
        game_result_views[i].lap_time_timer = 0;
        game_result_views[i].laps_done = 0;
        game_result_views[i].time_gap_timer = 0;
        game_result_views[i].retire_shown = 0;
        game_result_views[i].time_extension_timer = 0;
        game_result_views[i].lap_list_rows = 0.0f;
    }
    game_result_reset_cleared = 0.0f;
    game_result_second_gap_requested = 0;
}

void game_result_show_leader_gap(s32 index, u32 value, void *manager) {
    if (game_race_state.leader_laps_done - game_result_views[index].laps_done < 4) {
        void *result;

        game_result_views[index].flags |= 8;
        game_result_views[index].lap_end_total_time = value;
        result = event_set_manager(manager);
        event_set("count_down_event", (TaskCallback)count_down_event, &game_result_views[index].time_gap_timer, 13);
        game_result_views[index].time_gap_timer = 0x3c;
        event_set_manager(result);
    }
}

// Stores the view of the racer who leads this lap (-1 = a CPU car) and its total time.

void game_result_set_lap_leader(s32 index, u32 value) {
    s32 slot = (game_race_state.leader_laps_done - 1) % 4;

    game_result_lap_leaders[slot] = index;
    if (index != -1) {
        game_result_views[index].lap_end_total_time = value;
    }
}

void game_result_request_second_gap(TaskManager *manager) {
    game_result_second_gap_requested = 1;
    game_result_second_gap_manager = manager;
}

/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */


void game_result_show_second_gap(void) {
    
    u8 laps_done = game_race_state.second_laps_done;
    s32 index = game_result_lap_leaders[(laps_done - 1) % 4];
    TaskManager *value = game_result_second_gap_manager;
    TaskManager *result;

    if (game_result_second_gap_requested) {
        s32 count = game_race_state.leader_laps_done;
        game_result_second_gap_requested = 0;
        if (count - laps_done < 4 && index != -1) {
            s32 offset = index * 0x34;
            GameResultView *entry = (GameResultView *)((u8 *)game_result_views + offset);
            entry->flags |= 0x10;
            result = event_set_manager(value);
            event_set("count_down_event", (TaskCallback)count_down_event, &entry->time_gap_timer, 13);
            (&game_result_views[0].time_gap_timer)[offset] = 0x3c;
            event_set_manager(result);
        }
    }
}

// Shows the boost message, once per race.

void game_result_show_boost(s32 index, void *manager) {
    if (!(game_result_views[index].flags & 1)) {
        void *value = event_set_manager(manager);

        event_set("ex_time_cnt", (TaskCallback)ex_time_cnt, &game_result_views[index].boost_timer, 13);
        game_result_views[index].boost_timer = 0xff;
        event_set_manager(value);
        game_result_views[index].flags |= 1;
    }
}

// Shows the final lap message, once per race.

void game_result_show_final_lap(s32 index, void *manager) {
    GameResultView *obj;
    s32 offset = index * 0x34;

    obj = (GameResultView *)((u8 *)game_result_views + offset);
    if (!(obj->flags & 2)) {
        void *value = event_set_manager(manager);

        event_set("ex_time_cnt", (TaskCallback)ex_time_cnt, &obj->final_lap_timer, 13);
        (&game_result_views[0].final_lap_timer)[offset] = 0xff;
        event_set_manager(value);
        obj->flags |= 2;
    }
}

void game_result_show_lap_time(s32 index, u32 lap_time, u8 laps_done, void *manager) {
    void *obj;
    GameResultView *entry;

    obj = event_set_manager(manager);
    event_set("count_down_event", (TaskCallback)count_down_event, &(&game_result_views[0].flags)[index * 0x34] + 3, 13);
    (&game_result_views[0].flags)[index * 0x34 + 3] = 0x5a;
    event_set_manager(obj);
    entry = (GameResultView *)((u8 *)game_result_views + index * 0x34);
    entry->lap_times[(laps_done - 1) % 8] = lap_time;
    entry->lap_time = lap_time;
    entry->laps_done = laps_done;
}

// Shows the time extension message.

void game_result_show_time_extension(s32 index, void *manager) {
    void *value = event_set_manager(manager);

    event_set("ex_time_cnt", (TaskCallback)ex_time_cnt, &game_result_views[index].time_extension_timer, 13);
    game_result_views[index].time_extension_timer = 0xff;
    event_set_manager(value);
    game_result_views[index].time_extension_timer = 0xff;
}


/* REVIEW NOTE: game_result_init_banner, game_result_open_banner and game_result_draw_lap_time are inferred. Retail inlines them into
   game_result_draw_view_messages; their literals stay where their bodies are, ahead of game_result_draw_final_lap's and game_result_draw_time_gap's. */
static void game_result_init_banner(FontDrawPacket *packet, s32 index, u32 image, f32 z) {
    *packet = sprite_default_packet;
    packet->x = sprite_to_viewport_x(320.0f);
    packet->y = sprite_to_viewport_y(150.0f);
    packet->z = z;
    packet->image = image;
    packet->flags = 0x400000A;
    packet->vertex_callback = (FontVertexCallback)game_result_set_view_scissor;
    packet->vertex_callback_param = (f32)index;
}

static void game_result_open_banner(FontDrawPacket *packet, u8 time) {
    f32 rate = time / 8.0f;

    packet->alpha = rate;
    packet->scale_y *= rate;
    packet->scale_x *= 3.0f - 1.5f * rate;
}

void game_result_draw_final_lap(GameResultView *player, s32 index) {
    f32 v0;
    f32 v1;
    f32 scale_y;
    f32 scratch_value;
    f32 half_scale_y;
    u32 quad_flags;
    u32 unused_word_a;
    u32 unused_word_b;
    u32 unused_word_c;
    u32 unused_word_d;
    u32 unused_word_e;
    u32 unused_word_f;
    u32 time;
    u32 unused_word_g;
    f32 zoom;
    f32 d;
    f32 *uv;
    void *flags_ptr;
    f32 remain;
    f32 offset_y;
    f32 sine_limit;
    s32 brightness;
    f32 unit;
    f32 ratio;
    f32 remain_sq;
    f32 offset;
    FontDrawPacket packet;
    if (player->final_lap_timer == 255) {
        if (game_is_sound_enabled() != 0) sound_se_play(0xA9061700);
        player->final_lap_timer = 120;
    }
    packet = sprite_default_packet;
    packet.image = 0x941A;
    packet.x = sprite_to_viewport_x((320.0f));
    packet.y = sprite_to_viewport_y((150.0f));
    packet.z = (0.00100000005f);
    v0 = camera_get_view_count() == 1 ? (1.0f) : (0.800000012f);
    packet.scale_x *= v0;
    v1 = camera_get_view_count() == 1 ? (1.0f) : (0.800000012f);
    scale_y = packet.scale_y * v1;
    packet.flags = 0x400000A;
    packet.scale_y = scale_y;
    packet.vertex_callback_param = (f32)index;
    packet.vertex_callback = (FontVertexCallback)game_result_set_view_scissor;
    if (player->final_lap_timer > 110) {
        u32 colors[4] = {15, 7, 13, 5};
        f32 uvs[16] = {0.0f, 0.0f, 0.5f, 0.5f, 0.0f, 0.5f, 0.5f, 1.0f, 0.5f, 0.0f, 1.0f, 0.5f, 0.5f, 0.5f, 1.0f, 1.0f};

        scratch_value = (0.5f);
        half_scale_y = scale_y * scratch_value;
        scratch_value = packet.scale_x * scratch_value;
        packet.scale_x = scratch_value;
        packet.scale_y = half_scale_y;
{
    s32 i;
        uv = uvs;
        flags_ptr = colors;
        for (i = 0; i < 4; i++) {
            f32 a;
            quad_flags = *(u32 *)flags_ptr;
            packet.u0 = uv[0];
            packet.v0 = uv[1];
            packet.u1 = uv[2];
            packet.v1 = uv[3];
            packet.flags = quad_flags | 0x4000000;
            remain = (1.0f) - (120 - player->final_lap_timer) / (10.0f);
            offset_y = (40.0f) * remain;
            offset = (350.0f) * remain;
            if (i & 1) offset_y = -offset_y;
            if (i & 2) offset = -offset;
            packet.x = sprite_to_viewport_x((320.0f) - offset);
            packet.y = sprite_to_viewport_y((150.0f) - offset_y);
            SprToBuf(&packet);
            uv += 4;
            flags_ptr = (u8 *)flags_ptr + 4;
        }
}
    } else {
        if (player->final_lap_timer < 16) {
            scratch_value = mathutil_sin((s16)((16 - player->final_lap_timer) << 11));
            sine_limit = (1.0f);
            scratch_value = (1.39999998f) * scratch_value;
            if (scratch_value > sine_limit) scratch_value = sine_limit;
            brightness = ((255.0f) * scratch_value);
            packet.color_add.b = brightness;
            packet.color_add.g = brightness;
            packet.color_add.r = brightness;
        }
        time = player->final_lap_timer;
        if (time < 10) {
            unit = (1.0f);
            ratio = time / (10.0f);
            packet.alpha = ratio;
            remain_sq = (unit - ratio) * (unit - ratio);
            scratch_value = ((90.0f) * remain_sq);
            packet.y -= scratch_value;
            zoom = unit + (f32)((2.0f) * remain_sq);
            scratch_value = camera_get_view_count() == 1 ? (1.0f) : (0.800000012f);
            packet.scale_x = (f32)((1.5f) * zoom) * scratch_value;
            scratch_value = camera_get_view_count() == 1 ? (1.0f) : (0.800000012f);
            packet.scale_y = zoom * scratch_value;
        }
        SprToBuf(&packet);
    }
}


static void game_result_draw_lap_time(GameResultView *player) {
    f32 fade;
    f32 alpha;
    u8 time = player->lap_time_timer;
    u32 value;

    if (time > 75) {
        fade = (90 - time) / 15.0f;
        alpha = 0.5f * fade;
    } else if (time < 15) {
        fade = time / 15.0f;
        alpha = 0.5f * fade;
    } else {
        alpha = 0.5f;
        fade = 1.0f;
    }
    font_set_type(10);
    font_enable_flags(0x80000000);
    font_set_scale(fade * (camera_get_view_count() == 1 ? 1.0f : 0.8f), camera_get_view_count() == 1 ? 1.0f : 0.8f);
    font_set_alpha(alpha);
    font_set_pos(sprite_to_viewport_x(320.0f), sprite_to_viewport_y(300.0f));
    value = player->lap_time;
    font_printf("%02d<%02d=%03d", (value >> 20) & 255, (value >> 12) & 255, value & 4095);
}

static inline u32 time_difference(u32 a, u32 b) {
    u32 am = (a >> 20) & 0xFF;
    u32 bm = (b >> 20) & 0xFF;
    u32 as = (a >> 12) & 0xFF;
    u32 bs = (b >> 12) & 0xFF;
    u32 diff;
    u32 at = as + am * 60;
    u32 bt = bs + bm * 60;

    at = (a & 0xFFF) + at * 1000;
    bt = (b & 0xFFF) + bt * 1000;
    diff = at - bt;
    if (bt > at) diff = bt - at;
    return ((diff / 60000) << 20) | (((diff / 1000) % 60) << 12) | (diff % 1000);
}

void game_result_draw_time_gap(struct GameResultGapView *player) {
    u32 view_count;
    u8 time;
    f32 alpha;
    u32 other_time;
    s32 positive;
    u32 leader_time;
    f32 fade;
    s32 lap_slot;
    u32 gap;
    u32 sign_char;
    f32 height_scale;
    f32 width_scale;
    time = player->time_gap_timer;
    
    positive = 1;
    if (time > 45) {
        fade = (f32)(s32)(60 - time) / 15.0f;
        alpha = 0.5f * fade;
    } else if (time < 15) {
        fade = (f32)(u32)time / 15.0f;
        alpha = 0.5f * fade;
    } else {
        alpha = 0.5f;
        fade = 1.0f;
    }
    if (player->flags & 8) {
        lap_slot = (player->laps_done - 1) % 4;
        leader_time = game_race_state.leader_lap_end_times[lap_slot];
#if VERSION == VERSION_JPN
        other_time = player->lap_end_total_time;
#else
        if (!leader_time || !(other_time = player->lap_end_total_time)) return;
#endif
        gap = time_difference(leader_time, other_time);
        if (leader_time < other_time) positive = 0;
    } else {
        lap_slot = (game_race_state.second_laps_done - 1) % 4;
        leader_time = game_race_state.leader_lap_end_times[lap_slot];
        other_time = game_race_state.second_lap_end_times[lap_slot];
#if VERSION != VERSION_JPN
        if (!leader_time || !other_time) return;
#endif
        gap = time_difference(leader_time, other_time);
        if (leader_time > other_time) positive = 0;
    }
    if (positive) {
        FontColor green = {0x00, 0xFF, 0x00, 0x00};
        font_set_color(green);
        sign_char = 59;
    } else {
        FontColor red = {0xE6, 0x00, 0x00, 0xFF};
        font_set_color(red);
        sign_char = 58;
    }
    font_set_type(10);
    font_enable_flags(0x80000000);
    font_set_alpha(alpha);
    view_count = camera_get_view_count();
    if (view_count == 1) height_scale = 1.0f;
    else height_scale = 0.8f;
    view_count = camera_get_view_count();
    if (view_count == 1) width_scale = 1.0f;
    else width_scale = 0.8f;
    {
        f32 intensity = 0.885f * fade;
        intensity *= width_scale;
        font_set_scale(intensity, 0.9f * height_scale);
    }
    font_set_pos(sprite_to_viewport_x(315.0f), sprite_to_viewport_y(250.0f));
    font_printf("%c%02d<%02d=%03d", sign_char & 0xFF, (gap >> 20) & 0xFF, (gap >> 12) & 0xFF, gap & 0xFFF);
    {
        FontColor white = {0xFF, 0xFF, 0xFF, 0x00};
        font_set_color(white);
    }
}

void game_result_draw_view_messages(s32 view) {
 s32 show_others = 1;
 GameResultView *player;
 s32 index;
 u32 view_index;
 f32 width_scale,height_scale,scale_y,boost_width_scale,boost_height_scale,small_scale,scale_x;
 f32 row_blend;
 u8 extension_time,boost_time,lap_time_timer;
 s32 brightness,boost_brightness;
 f32 extension_sin,extension_cos,boost_sin;
 FontDrawPacket extension_packet;
 FontDrawPacket boost_packet;
 index = view;
 player = &game_result_views[index];
 font_reset();
 font_enable_shadow();
 font_set_align(9);
 view_index = index;
 if (hud_flags[view_index] & 4) {
 if (player->time_extension_timer != 0) {
 if (player->time_extension_timer == 255) {
 if (game_is_sound_enabled()) { sound_se_play(0xA9061A00); sound_se_play(0xA9092800); }
 player->time_extension_timer = 120;
 }
 game_result_init_banner(&extension_packet, index, BG_WIN_IMAGE(0x9431), 0.01f);
 width_scale = camera_get_view_count() == 1 ? 1.0f : 0.8f;
 extension_packet.scale_x *= width_scale;
 height_scale = camera_get_view_count() == 1 ? 1.0f : 0.8f;
 extension_time = player->time_extension_timer;
 scale_y = extension_packet.scale_y * height_scale;
 extension_packet.scale_y = scale_y;
 if (extension_time > 90) {
 extension_sin = mathutil_sin((s16)((120-extension_time)*1092));
 extension_cos = mathutil_sqrt(1.0f - (f32)(extension_sin*extension_sin));
 extension_packet.scale_y *= extension_cos;
 brightness = (255.0f * extension_sin);
 extension_packet.color_add.b = brightness; extension_packet.color_add.g = brightness; extension_packet.color_add.r = brightness;
 } else if (extension_time < 8) {
 game_result_open_banner(&extension_packet, extension_time);
 }
 SprToBuf(&extension_packet);
 show_others=0;
 }
 if (show_others) {
 if (player->final_lap_timer) { game_result_draw_final_lap(player,index); }
 else if (player->boost_timer) {
 if (player->boost_timer==255) {
 if (game_is_sound_enabled()) sound_se_play(0xA9061600);
 player->boost_timer=120;
 }
 game_result_init_banner(&boost_packet, index, 0x940B, 0.001f);
 boost_width_scale = camera_get_view_count()==1 ? 1.0f : 0.8f;
 boost_packet.scale_x *= (0.9f*boost_width_scale);
 boost_height_scale = camera_get_view_count()==1 ? 1.0f : 0.8f;
 boost_packet.scale_y *= (0.9f*boost_height_scale);
 if (camera_get_view_count()>1) {
 small_scale = 0.8f;
 scale_x = boost_packet.scale_x*small_scale;
 boost_packet.scale_x = scale_x;
 boost_packet.scale_y *= small_scale;
 }
 boost_time = player->boost_timer;
 if (boost_time>90) {
 boost_sin = mathutil_sin((s16)((120-boost_time)*1092));
 boost_brightness = (255.0f*boost_sin);
 boost_packet.color_add.b=boost_brightness; boost_packet.color_add.g=boost_brightness; boost_packet.color_add.r=boost_brightness;
 } else if (boost_time<8) {
 game_result_open_banner(&boost_packet, boost_time);
 }
 SprToBuf(&boost_packet);
 }
 }
 }
 lap_time_timer=player->lap_time_timer;
 if (lap_time_timer && (hud_flags[view_index]&0x1000000)) {
 game_result_draw_lap_time(player);
 }
 if (player->time_gap_timer && (hud_flags[view_index]&0x400000)) game_result_draw_time_gap( (struct GameResultGapView *)(void*)(player));
 else player->flags &= ~0x18;
 row_blend=player->lap_time_timer/15.0f;
 if (row_blend>1.0f) row_blend=1.0f;
 player->lap_list_rows = player->laps_done-row_blend;
 font_set_viewport_relative(0);
}


void *game_result_get_player_ptr(s32 index) {
    return &game_result_views[index];
}

