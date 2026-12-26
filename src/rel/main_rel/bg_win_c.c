/* Result banners at the end of a race, and the countdown. */
#include "game/sound_id.h"
#include "game/sprite_flags.h"
#include "game/race_state.h"
#include "game/hud_flag.h"
#include "game/image_id.h"
#include "game/race_mode.h"
#include "game/language.h"
#include "game/main_rel/ax_course_record.h"
#include "rel/main_rel/_prolog_d_api.h"
#include "rel/main_rel/bitmap_api.h"
#include "rel/main_rel/ranking_api.h"
#include "rel/main_rel/sel_static_disp_b_api.h"
#include "dol/mathutil_angle.h"
#include "dol/av.h"
#include "minmax.h"
#include "game/main_rel/car_types.h"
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
#include "rel/main_rel/sel_static_api.h"
#include "rel/main_rel/sound_api.h"
#include "rel/main_rel/car_api.h"
#include "rel/main_rel/game_api.h"
#include "rel/main_rel/sel_static_disp_api.h"
#include "rel/main_rel/sprite_api.h"
#include "rel/main_rel/ghost_api.h"

/* how the race ended for a view */
enum {
    VIEW_END_ENERGY_OUT = 1,
    VIEW_END_COURSE_OUT = 2,
    VIEW_END_GOAL = 3,
    VIEW_END_TIME_OVER = 4,
};

/* GameResultView.flags */
#define VIEW_BOOST_SHOWN 0x1
#define VIEW_FINAL_LAP_SHOWN 0x2
#define VIEW_NO_MESSAGES 0x4  /* the machine is out of the race */
#define VIEW_GAP_TO_LEADER 0x8  /* the time gap shown is the one to the leader */
#define VIEW_GAP_TO_SECOND 0x10  /* the leader's lead over the second */

#include "game/main_rel/bg_win_c_types.h"

extern u8 game_time_over_view_mask;
extern u8 game_energy_out_view_mask;
extern u8 game_course_out_view_mask;
extern u8 game_goal_view_mask;
extern u16 game_view_end_timers[4];

typedef struct { s32 x,y,w,h; } Strip;

#include "rel/main_rel/task_manager.h"
extern void game_result_draw_view_messages(s32);
extern void game_result_draw_view_end(s32 index, u32 flags);

f32 game_result_viewports[4][4];
GameResultView game_result_views[4];
f32 game_result_reset_cleared;
u8 game_result_second_gap_requested;
s32 game_result_lap_leaders[8];
TaskManager *game_result_second_gap_manager;

void GameResultDisp(void *context) {
    s32 index;
    u8 mask;
    u8 flags;
    s32 hit;
    f32 values[6];

    index = camera_get_current_view();
    mask = 1 << index;
    if ((game_race_state.flags & RACE_FLAG_IS_REPLAY) != 0) {
        return;
    }

    GXGetViewportv(values);
    game_result_viewports[index][0] = values[0];
    game_result_viewports[index][1] = values[1];
    game_result_viewports[index][2] = values[2];
    game_result_viewports[index][3] = values[3];

    flags = game_goal_view_mask |
            game_energy_out_view_mask |
            game_course_out_view_mask |
            game_time_over_view_mask;
    hit = flags & mask;

    if (hit != 0) {
        hud_flags[index] &= HUD_STORY_RESULTS;
    }

    if (hit == 0) {
        GameResultView *state = &game_result_views[index];

        if ((state->flags & VIEW_NO_MESSAGES) == 0) {
            game_result_draw_view_messages(index);
        }
    }

    if ((game_race_state.flags & RACE_FLAG_HIDE_RESULTS) != 0) {
        return;
    }

    if (hit != 0) {
        game_result_draw_view_end(index, mask);
    }

    if ((game_race_state.flags & RACE_FLAG_SHOW_RESULTS) == 0) {
        return;
    }
    if (bitmap_is_loaded(IMAGE_GROUP_RES) == 0) {
        return;
    }
    if (game_view_end_timers[index] != 0) {
        return;
    }

    font_reset();
    font_set_viewport_relative(1);
    result_draw();
    font_set_viewport_relative(0);
}

/* the packet is only read: through a const pointer the GC/2.5 scheduler hoists the +0x54 load above the
 * saved-LR store, as retail does */
void game_result_set_view_scissor(const FontDrawPacket *packet, FontVertex *vertices) {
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

static inline void bg_win_convert_to_viewport(FontDrawPacket *packet) {
    packet->scale_x = sprite_to_viewport_width(packet->scale_x);
    packet->scale_y = sprite_to_viewport_height(packet->scale_y);
    packet->x = sprite_to_viewport_x(packet->x);
    packet->y = sprite_to_viewport_y(packet->y);
}

#define SET_COLOR(p, v) (p).color_add.r = (p).color_add.g = (p).color_add.b = (v)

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

/* Draws the result when a machine reaches the goal: its place, the time, and new record or ghost result messages,
 * each sliding in. */
void game_result_draw_goal(s32 end_timer, s32 view) {
    FontDrawPacket packet;
    Strip strips[6] = {{0, 0, 75, 100}, {76, 0, 35, 100}, {152, 0, 75, 100}, {76, 0, 35, 100}, {228, 0, 75, 100}, {304, 0, 75, 100}};
    RankedTime rank1, rank2, rank3;
    RankedTime rank4, rank5, rank6;
    AxCourseRecord time;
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

    if (game_race_state.flags & RACE_FLAG_SHOW_RESULTS) return;
    if (game_race_state.mode == RACE_MODE_TIME_ATTACK) start = 0;
    else if (game_race_state.flags & RACE_FLAG_PRACTICE) start = 0;
    else start = 300;

    entry = &game_race_state.players[car_get_body(view)->index];
    half_height = (bitmap_get_image_height(BMP_RAC_IMPRESSIVE) >> 1) & 0x7FFF;
    image_height = bitmap_get_image_height(BMP_RAC_IMPRESSIVE);
    ranking_get_course_records(game_race_state.course_id, &rank1.record, &rank2.record, &rank3.record);
    if (rank1.record.time > (record = entry->race_times[game_race_state.race_index]) || record < game_race_state.target_time) {
        if (game_race_state.mode == RACE_MODE_TIME_ATTACK && ghost_get_result()) {
            other = bitmap_get_image_height(BMP_RAC_LOSER);
            y = 240.0f - (half_height / 2) - (image_height / 2);
            otherY = 240.0f + (half_height / 2) + (other / 2);
        } else {
            other = bitmap_get_image_height(BMP_RAC_FINISH);
            y = 240.0f - (half_height / 2) - (image_height / 2);
            otherY = 240.0f + (half_height / 2) + (other / 2);
        }
    } else {
        if (game_race_state.mode == RACE_MODE_TIME_ATTACK && ghost_get_result()) { y = 240; otherY = 0; }
        else { y = 240; otherY = 0; }
    }

    if (game_race_state.mode == RACE_MODE_TIME_ATTACK && ghost_get_result()) {
        s32 elapsed = 480 - end_timer;

        fade = CLAMP_LOW_FIRST(elapsed / 120.0f, 0.0f, 1.0f);
        if (ghost_get_result() == 1) {
            f32 amount = CLAMP_LOW_FIRST(elapsed / 10.0f, 0.0f, 1.0f);
            f32 growth;
            packet = sprite_default_packet;
            growth = 20.0f * (1.0f - amount);
            packet.image = BMP_RAC_WINNER;
            packet.x = 320.0f;
            packet.y = y;
            packet.flags = SPRITE_CENTER;
            packet.alpha = amount;
            stretch = 1.0f + growth;
            packet.scale_x *= stretch;
            packet.scale_y /= stretch;
            SET_COLOR(packet, ((255.0f * growth) / 10.0f));
            bg_win_convert_to_viewport(&packet);
            SprToBuf(&packet);
        } else {
            packet = sprite_default_packet;
            packet.image = BMP_RAC_LOSER;
            packet.x = 320.0f;
            packet.y = y;
            packet.flags = SPRITE_CENTER;
            bg_win_convert_to_viewport(&packet);
            packet.alpha = fade;
            SprToBuf(&packet);
        }
    } else {
        total = 0;
        for (i = 0; i < 5; i++) {
            total += strips[i].w;
            total++;
        }
        total += strips[5].w;
        total += strips[0].h * mathutil_tan(0xAAA);
        x = 320.0f - (total / 2);
        for (i = 0; i < 6; i++) {
            if (end_timer <= 480 - i * 5 && end_timer >= start) {
                f32 zoom;
                zoom = (f32)end_timer - (480 - (i + 1) * 5);
                if (zoom < 1.0f) {
                    if (zoom < 0.0f && zoom > -10.0f) {
                        zoom = 1.0f + (0.25f * mathutil_sin((32768.0f * -zoom) / 10.0f));
                    } else {
                        zoom = 1.0f;
                    }
                }
                packet = sprite_default_packet;
                packet.image = BMP_RAC_FINISH;
                sprite_set_image_rect(&packet, packet.image, strips[i].x, strips[i].y,
                           strips[i].w, strips[i].h);
                packet.x = x + strips[i].w / 2;
                packet.y = y;
                packet.z = 100.0f - zoom;
                packet.alpha = 1.0f - (0.5f * (zoom - 1.0f)) / 5.0f;
                if (end_timer < start + 10) {
                    stretch3 = 2.0f * (start + 10 - end_timer);
                    packet.scale_x *= stretch3;
                    packet.scale_y /= stretch3;
                    SET_COLOR(packet, ((255.0f * stretch3) / 10.0f));
                    packet.alpha = 1.0f - stretch3 / 20.0f;
                }
                packet.scale_x *= zoom;
                packet.scale_y *= zoom;
                bg_win_convert_to_viewport(&packet);
                packet.vertex_callback = game_result_set_view_scissor_shift_x;
                (packet.vertex_callback_param = (sprite_to_viewport_width(strips[i].h * mathutil_tan(0xAAA)) + (view * 1000000)));
                packet.flags = SPRITE_CALLBACK | SPRITE_CENTER;
                SprToBuf(&packet);
                x += strips[i].w;
                x++;
            }
        }
    }

    if (game_race_state.mode == RACE_MODE_TIME_ATTACK) {
        view_player = &game_race_state.players[car_get_body(view)->index];
        bad = 0;
        sels_find_cup_course(game_race_state.course_id, &cup, &index);
        best = game_race_state.target_time;
        ax_get_dummy_course_record((u8)index, &time);
        current = time.seconds * 1000 + time.minutes * 60000 + time.milliseconds;
        if (time.run_count == 0 || current == 0x7FFFF) bad = 1;
        if (current > best) bad = 1;
        ranking_get_course_records(game_race_state.course_id, &rank4.record, &rank5.record, &rank6.record);
        if (rank4.record.time > (record2 = view_player->race_times[game_race_state.race_index])) {
            work = 1;
            id = BMP_RAC_IMPRESSIVE;
            if (game_is_sound_enabled()) {
                if (end_timer == 420) sound_se_play(SE_CALL_IMPRESSIVE_1);
                if (end_timer == 360) sound_se_play(SE_CALL_IMPRESSIVE_2);
            }
        } else if (bad && record2 < game_race_state.target_time) {
            work = 0;
        } else if (current > record2) {
            work = 0;
            if (game_is_sound_enabled() && end_timer == 420) sound_se_play(SE_CALL_TARGET_MISSED);
        } else {
            work = 0;
        }
        if (work && end_timer > start && end_timer < 480) {
            packet = sprite_default_packet;
            packet.image = id;
            packet.x = 320.0f;
            packet.y = otherY;
            packet.flags = SPRITE_CALLBACK | SPRITE_CENTER;
            clamped = CLAMP_LOW_FIRST(end_timer, 420, 480);
            fade4 = (480 - clamped) / 60.0f;
            packet.alpha = fade4;
            if (work == 1 && fade4 < 1.0f) {
                f32 amount = 1.0f - fade4;
                f32 growth = 1.0f + (10.0f * amount);
                packet.x = 320.0f + (5120.0f * amount);
                packet.scale_x *= growth;
                packet.scale_y /= growth;
                packet.alpha = fade4 / 1.5f;
            }
            if (end_timer < start + 10) {
                stretch4 = 2.0f * (start + 10 - end_timer);
                packet.scale_x *= stretch4;
                packet.scale_y /= stretch4;
                SET_COLOR(packet, ((255.0f * stretch4) / 10.0f));
                packet.alpha = 1.0f - stretch4 / 20.0f;
            }
            bg_win_convert_to_viewport(&packet);
            packet.vertex_callback = game_result_set_view_scissor;
            (packet.vertex_callback_param = view);
            SprToBuf(&packet);
            if (work == 1 && packet.alpha < 1.0f) {
                packet.x = 320.0f - (5120.0f * (1.0f - packet.alpha));
                packet.x = sprite_to_viewport_x(packet.x);
                SprToBuf(&packet);
            }
        }
    } else if (end_timer <= start) {
        place = result_get_rank(view);
        number = place + 1;
        suffix = game_result_get_ordinal(number);
        scale = 20.0f - (start - end_timer);
        if (scale < 1.0f) scale = 1.0f;
        fade5 = 1.0f - (0.5f * (scale - 1.0f)) / 20.0f;
        if (end_timer == start - 5) sound_play_place_se(place);
        if (place < 3) {
            packet = sprite_default_packet;
            packet.image = BMP_RAC_POS_123;
            sprite_set_cell_grid(0, 0, 112, bitmap_get_image_height(packet.image), 3, 1);
            sprite_set_cell(&packet, packet.image, place, 0);
            packet.x = 320.0f;
            packet.y = ((bitmap_get_image_height(packet.image) >> 1) & 0x7FFF) + 144;
            packet.scale_x *= scale;
            packet.scale_y *= scale;
            packet.alpha = fade5;
            packet.flags = SPRITE_CALLBACK | SPRITE_RIGHT;
            bg_win_convert_to_viewport(&packet);
            packet.vertex_callback = game_result_set_view_scissor;
            (packet.vertex_callback_param = view);
            SprToBuf(&packet);

            packet = sprite_default_packet;
            packet.image = BMP_RAC_POS_123_TH;
            sprite_set_cell_grid(0, 0, 120, bitmap_get_image_height(packet.image), 3, 1);
            sprite_set_cell(&packet, packet.image, suffix, 0);
            packet.x = 320.0f;
            packet.y = 208.0f;
            packet.scale_x *= scale;
            packet.scale_y *= scale;
            packet.alpha = fade5;
            packet.flags = SPRITE_CALLBACK | SPRITE_TOP_LEFT;
            bg_win_convert_to_viewport(&packet);
            packet.vertex_callback = game_result_set_view_scissor;
            (packet.vertex_callback_param = view);
            SprToBuf(&packet);
        } else if (place < 9) {
            packet = sprite_default_packet;
            packet.image = BMP_RAC_POS_IRON;
            sprite_set_cell_grid(0, 0, 112, (bitmap_get_image_height(packet.image) >> 1) & 0x7FFF, 5, 2);
            sprite_set_cell(&packet, packet.image, number % 5, number / 5);
            packet.x = 320.0f;
            packet.y = ((bitmap_get_image_height(packet.image) >> 1) & 0x7FFF) / 2 + 144;
            packet.scale_x *= scale;
            packet.scale_y *= scale;
            packet.alpha = fade5;
            packet.flags = SPRITE_CALLBACK | SPRITE_RIGHT;
            bg_win_convert_to_viewport(&packet);
            packet.vertex_callback = game_result_set_view_scissor;
            (packet.vertex_callback_param = view);
            SprToBuf(&packet);

            packet = sprite_default_packet;
            packet.image = BMP_RAC_POS_IRON_TH;
            sprite_set_cell_grid(0, 0, 120, bitmap_get_image_height(packet.image), 4, 1);
            sprite_set_cell(&packet, packet.image, suffix, 0);
            packet.x = 320.0f;
            packet.y = 208.0f;
            packet.scale_x *= scale;
            packet.scale_y *= scale;
            packet.alpha = fade5;
            packet.flags = SPRITE_CALLBACK | SPRITE_TOP_LEFT;
            bg_win_convert_to_viewport(&packet);
            packet.vertex_callback = game_result_set_view_scissor;
            (packet.vertex_callback_param = view);
            SprToBuf(&packet);
        } else {
            packet = sprite_default_packet;
            packet.image = BMP_RAC_POS_IRON;
            sprite_set_cell_grid(0, 0, 112, (bitmap_get_image_height(packet.image) >> 1) & 0x7FFF, 5, 2);
            digit = number % 10;
            sprite_set_cell(&packet, packet.image, digit % 5, digit / 5);
            packet.x = 320.0f;
            packet.y = ((bitmap_get_image_height(packet.image) >> 1) & 0x7FFF) / 2 + 144;
            stretch5 = 0.9f * scale;
            packet.scale_x *= stretch5;
            packet.scale_y *= scale;
            packet.flags = SPRITE_CALLBACK | SPRITE_CENTER;
            bg_win_convert_to_viewport(&packet);
            packet.vertex_callback = game_result_set_view_scissor;
            (packet.vertex_callback_param = view);
            SprToBuf(&packet);

            packet = sprite_default_packet;
            packet.image = BMP_RAC_POS_IRON;
            sprite_set_cell_grid(0, 0, 112, (bitmap_get_image_height(packet.image) >> 1) & 0x7FFF, 5, 2);
            digit = number / 10;
            sprite_set_cell(&packet, packet.image, digit % 5, digit / 5);
            packet.x = 320.0f - (50.0f * scale);
            packet.y = ((bitmap_get_image_height(packet.image) >> 1) & 0x7FFF) / 2 + 144;
            packet.scale_x *= stretch5;
            packet.scale_y *= scale;
            packet.flags = SPRITE_CALLBACK | SPRITE_RIGHT;
            bg_win_convert_to_viewport(&packet);
            packet.vertex_callback = game_result_set_view_scissor;
            (packet.vertex_callback_param = view);
            SprToBuf(&packet);

            packet = sprite_default_packet;
            packet.image = BMP_RAC_POS_IRON_TH;
            sprite_set_cell_grid(0, 0, 120, bitmap_get_image_height(packet.image), 4, 1);
            sprite_set_cell(&packet, packet.image, suffix, 0);
            packet.x = 370.0f;
            packet.y = 208.0f;
            packet.scale_x *= scale;
            packet.scale_y *= scale;
            packet.alpha = fade5;
            packet.flags = SPRITE_CALLBACK | SPRITE_TOP_LEFT;
            bg_win_convert_to_viewport(&packet);
            packet.vertex_callback = game_result_set_view_scissor;
            (packet.vertex_callback_param = view);
            SprToBuf(&packet);
        }
    }
}

#undef SET_COLOR

void game_result_draw_retire(int end_timer) {
    FontDrawPacket packet;

    packet = sprite_default_packet;

    if (game_race_state.flags & RACE_FLAG_NO_RETIRE) {
        return;
    }

    packet.x = 320.0f;
    packet.y = 240.0f;
    packet.image = BMP_RAC_RETIRE;
    packet.flags = SPRITE_CENTER;

    if (camera_get_view_count() > 1 || game_race_state.machine_stock == 0) {
        if (240.0f < end_timer) {
            packet.alpha = (end_timer - 240.0f) / 60.0f * 2.0f;
            if (packet.alpha > 1.0f) {
                packet.alpha = 1.0f;
            }
            packet.alpha = 1.0f - packet.alpha;
        } else {
            packet.alpha = 1.0f;
        }
    } else {
        if (240.0f < end_timer) {
            f32 u = (end_timer - 240.0f) / 60.0f;
            if (u > 1.0f) {
                u = 1.0f;
            }
            packet.alpha = 1.0f - u;
        } else if (end_timer < 60.0f) {
            packet.alpha = end_timer / 60.0f;
        } else {
            packet.alpha = 1.0f;
        }
    }

    packet.scale_y = 1.0f;
    packet.scale_x = 1.0f;
    packet.x = sprite_to_viewport_x(packet.x);
    packet.y = sprite_to_viewport_y(packet.y);
    packet.z = 2.0f;
    packet.scale_x = packet.scale_x * (camera_get_view_count() == 1 ? 1.0f : 0.8f);
    packet.scale_y = packet.scale_y * (camera_get_view_count() == 1 ? 1.0f : 0.8f);
    SprToBuf(&packet);
}

void game_result_draw_view_end(s32 index, u32 flags) {
    int state;

    flags &= 0xff;
    if (game_time_over_view_mask & flags) {
        state = VIEW_END_TIME_OVER;
    } else if (game_course_out_view_mask & flags) {
        state = VIEW_END_COURSE_OUT;
    } else if (game_energy_out_view_mask & flags) {
        state = VIEW_END_ENERGY_OUT;
    } else if (game_goal_view_mask & flags) {
        state = VIEW_END_GOAL;
    } else {
        return;
    }

    if (game_race_state.flags & RACE_FLAG_SHOW_RESULTS) {
        game_result_views[index].retire_shown = 0;
    } else {
        game_result_views[index].retire_shown = 1;
    }

    font_set_pos(320.0f, 128.0f);
    font_reset();
    font_set_viewport_relative(1);
    font_enable_shadow();
    font_set_align(TEXT_CENTER | TEXT_MIDDLE);

    switch (state) {
    case VIEW_END_ENERGY_OUT: {
        u16 v = game_view_end_timers[index];
        if (game_result_views[index].retire_shown != 0) {
            game_result_draw_retire(v);
        }
        break;
    }
    case VIEW_END_COURSE_OUT: {
        u16 v = game_view_end_timers[index];
        if (game_result_views[index].retire_shown != 0) {
            game_result_draw_retire(v);
        }
        break;
    }
    case VIEW_END_GOAL:
        game_result_draw_goal(game_view_end_timers[index], index);
        break;
    case VIEW_END_TIME_OVER: {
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

void count_down_event(void *context) {
    u8 *value = context;
    u8 time = *value;

    if (time == 0) {
        event_finish_current();
    } else {
        *value = time - 1;
    }
}

void ex_time_cnt(void *context) {
    u8 *value = context;
    u8 time = *value;

    if (time == 0) {
        event_finish_current();
    } else if (time != 0xff) {
        *value = time - 1;
    }
}

// Hides the timed messages of a view.

void game_result_hide_messages(s32 index) {
    game_result_views[index].flags |= VIEW_NO_MESSAGES;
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

void game_result_show_leader_gap(s32 index, u32 value, TaskManager *manager) {
    if (game_race_state.leader_laps_done - game_result_views[index].laps_done < 4) {
        TaskManager *result;

        game_result_views[index].flags |= VIEW_GAP_TO_LEADER;
        game_result_views[index].lap_end_total_time = value;
        result = event_set_manager(manager);
        event_set("count_down_event", count_down_event, &game_result_views[index].time_gap_timer, 13);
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

void game_result_show_second_gap(void) {

    u8 laps_done = game_race_state.second_laps_done;
#ifdef __MWERKS__
    s32 index = game_result_lap_leaders[(laps_done - 1) % 4];
#else
    s32 index = laps_done ? game_result_lap_leaders[(laps_done - 1) % 4] : -1;
#endif
    TaskManager *value = game_result_second_gap_manager;
    TaskManager *result;

    if (game_result_second_gap_requested) {
        s32 count = game_race_state.leader_laps_done;
        game_result_second_gap_requested = 0;
        if (count - laps_done < 4 && index != -1) {
            game_result_views[index].flags |= VIEW_GAP_TO_SECOND;
            result = event_set_manager(value);
            event_set("count_down_event", count_down_event, &game_result_views[index].time_gap_timer, 13);
            game_result_views[index].time_gap_timer = 0x3c;
            event_set_manager(result);
        }
    }
}

// Shows the boost message, once per race.

void game_result_show_boost(s32 index, TaskManager *manager) {
    if (!(game_result_views[index].flags & VIEW_BOOST_SHOWN)) {
        TaskManager *value = event_set_manager(manager);

        event_set("ex_time_cnt", ex_time_cnt, &game_result_views[index].boost_timer, 13);
        game_result_views[index].boost_timer = 0xff;
        event_set_manager(value);
        game_result_views[index].flags |= VIEW_BOOST_SHOWN;
    }
}

// Shows the final lap message, once per race.

void game_result_show_final_lap(s32 index, TaskManager *manager) {
    if (!(game_result_views[index].flags & VIEW_FINAL_LAP_SHOWN)) {
        TaskManager *value = event_set_manager(manager);

        event_set("ex_time_cnt", ex_time_cnt, &game_result_views[index].final_lap_timer, 13);
        game_result_views[index].final_lap_timer = 0xff;
        event_set_manager(value);
        game_result_views[index].flags |= VIEW_FINAL_LAP_SHOWN;
    }
}

void game_result_show_lap_time(s32 index, u32 lap_time, u8 laps_done, TaskManager *manager) {
    TaskManager *obj;

    obj = event_set_manager(manager);
    event_set("count_down_event", count_down_event, &game_result_views[index].lap_time_timer, 13);
    game_result_views[index].lap_time_timer = 0x5a;
    event_set_manager(obj);
    game_result_views[index].lap_times[(laps_done - 1) % 8] = lap_time;
    game_result_views[index].lap_time = lap_time;
    game_result_views[index].laps_done = laps_done;
}

// Shows the time extension message.

void game_result_show_time_extension(s32 index, TaskManager *manager) {
    TaskManager *value = event_set_manager(manager);

    event_set("ex_time_cnt", ex_time_cnt, &game_result_views[index].time_extension_timer, 13);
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
    packet->flags = SPRITE_CALLBACK | SPRITE_CENTER;
    packet->vertex_callback = game_result_set_view_scissor;
    packet->vertex_callback_param = (f32)index;
}

static void game_result_open_banner(FontDrawPacket *packet, u8 time) {
    f32 rate = time / 8.0f;

    packet->alpha = rate;
    packet->scale_y *= rate;
    packet->scale_x *= 3.0f - 1.5f * rate;
}

void game_result_draw_final_lap(GameResultView *player, s32 index) {
    f32 scale_y;
    f32 level;
    f32 rise;
    f32 half_scale_y;
    u32 quad_flags;
    u32 time;
    f32 zoom;
    f32 *uv;
    u32 *flags_ptr;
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
        if (game_is_sound_enabled() != 0) sound_se_play(SE_CALL_FINAL_LAP);
        player->final_lap_timer = 120;
    }
    packet = sprite_default_packet;
    packet.image = BMP_RAC_FINALLAP;
    packet.x = sprite_to_viewport_x(320.0f);
    packet.y = sprite_to_viewport_y(150.0f);
    packet.z = 0.001f;
    packet.scale_x *= camera_get_view_count() == 1 ? 1.0f : 0.8f;
    scale_y = packet.scale_y * (camera_get_view_count() == 1 ? 1.0f : 0.8f);
    packet.flags = SPRITE_CALLBACK | SPRITE_CENTER;
    packet.scale_y = scale_y;
    packet.vertex_callback_param = (f32)index;
    packet.vertex_callback = game_result_set_view_scissor;
    if (player->final_lap_timer > 110) {
        u32 colors[4] = {15, 7, 13, 5};
        f32 uvs[16] = {0.0f, 0.0f, 0.5f, 0.5f, 0.0f, 0.5f, 0.5f, 1.0f, 0.5f, 0.0f, 1.0f, 0.5f, 0.5f, 0.5f, 1.0f, 1.0f};
        s32 i;

        level = 0.5f;
        half_scale_y = scale_y * level;
        level = packet.scale_x * level;
        packet.scale_x = level;
        packet.scale_y = half_scale_y;
        uv = uvs;
        flags_ptr = colors;
        for (i = 0; i < 4; i++) {
            quad_flags = *flags_ptr;
            packet.u0 = uv[0];
            packet.v0 = uv[1];
            packet.u1 = uv[2];
            packet.v1 = uv[3];
            packet.flags = quad_flags | 0x4000000;
            remain = 1.0f - (120 - player->final_lap_timer) / 10.0f;
            offset_y = 40.0f * remain;
            offset = 350.0f * remain;
            if (i & 1) offset_y = -offset_y;
            if (i & 2) offset = -offset;
            packet.x = sprite_to_viewport_x(320.0f - offset);
            packet.y = sprite_to_viewport_y(150.0f - offset_y);
            SprToBuf(&packet);
            uv += 4;
            flags_ptr++;
        }
    } else {
        if (player->final_lap_timer < 16) {
            level = mathutil_sin((s16)((16 - player->final_lap_timer) << 11));
            sine_limit = 1.0f;
            level = 1.4f * level;
            if (level > sine_limit) level = sine_limit;
            brightness = 255.0f * level;
            packet.color_add.b = brightness;
            packet.color_add.g = brightness;
            packet.color_add.r = brightness;
        }
        time = player->final_lap_timer;
        if (time < 10) {
            unit = 1.0f;
            ratio = time / 10.0f;
            packet.alpha = ratio;
            remain_sq = (unit - ratio) * (unit - ratio);
            rise = 90.0f * remain_sq;
            packet.y -= rise;
            zoom = unit + (2.0f * remain_sq);
            packet.scale_x = (1.5f * zoom) * (camera_get_view_count() == 1 ? 1.0f : 0.8f);
            packet.scale_y = zoom * (camera_get_view_count() == 1 ? 1.0f : 0.8f);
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
    font_set_type(FONT_RAC_ASC_TIME_NUM);
    font_enable_flags(FONT_PROPORTIONAL);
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

void game_result_draw_time_gap(GameResultView *player) {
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
    if (player->flags & VIEW_GAP_TO_LEADER) {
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
    font_set_type(FONT_RAC_ASC_TIME_NUM);
    font_enable_flags(FONT_PROPORTIONAL);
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
    f32 width_scale, height_scale, scale_y, boost_width_scale, boost_height_scale, small_scale, scale_x;
    f32 row_blend;
    u8 extension_time, boost_time, lap_time_timer;
    s32 brightness, boost_brightness;
    f32 extension_sin, extension_cos, boost_sin;
    FontDrawPacket extension_packet;
    FontDrawPacket boost_packet;
    index = view;
    player = &game_result_views[index];
    font_reset();
    font_enable_shadow();
    font_set_align(TEXT_CENTER | TEXT_MIDDLE);
    view_index = index;
    if (hud_flags[view_index] & HUD_TIME_EXTENSION) {
        if (player->time_extension_timer != 0) {
            if (player->time_extension_timer == 255) {
                if (game_is_sound_enabled()) {
                    sound_se_play(SE_CALL_TIME_EXTENSION);
                    sound_se_play(SE_BONUS_GAINED);
                }
                player->time_extension_timer = 120;
            }
            game_result_init_banner(&extension_packet, index, BMP_RAC_TIMEEXTENSION, 0.01f);
            width_scale = camera_get_view_count() == 1 ? 1.0f : 0.8f;
            extension_packet.scale_x *= width_scale;
            height_scale = camera_get_view_count() == 1 ? 1.0f : 0.8f;
            extension_time = player->time_extension_timer;
            scale_y = extension_packet.scale_y * height_scale;
            extension_packet.scale_y = scale_y;
            if (extension_time > 90) {
                extension_sin = mathutil_sin((s16)((120 - extension_time) * 1092));
                extension_cos = mathutil_sqrt(1.0f - (extension_sin * extension_sin));
                extension_packet.scale_y *= extension_cos;
                brightness = 255.0f * extension_sin;
                extension_packet.color_add.b = brightness;
                extension_packet.color_add.g = brightness;
                extension_packet.color_add.r = brightness;
            } else if (extension_time < 8) {
                game_result_open_banner(&extension_packet, extension_time);
            }
            SprToBuf(&extension_packet);
            show_others = 0;
        }
        if (show_others) {
            if (player->final_lap_timer) {
                game_result_draw_final_lap(player, index);
            } else if (player->boost_timer) {
                if (player->boost_timer == 255) {
                    if (game_is_sound_enabled())
                        sound_se_play(SE_CALL_BOOST_OK);
                    player->boost_timer = 120;
                }
                game_result_init_banner(&boost_packet, index, BMP_RAC_BOOST, 0.001f);
                boost_width_scale = camera_get_view_count() == 1 ? 1.0f : 0.8f;
                boost_packet.scale_x *= 0.9f * boost_width_scale;
                boost_height_scale = camera_get_view_count() == 1 ? 1.0f : 0.8f;
                boost_packet.scale_y *= 0.9f * boost_height_scale;
                if (camera_get_view_count() > 1) {
                    small_scale = 0.8f;
                    scale_x = boost_packet.scale_x * small_scale;
                    boost_packet.scale_x = scale_x;
                    boost_packet.scale_y *= small_scale;
                }
                boost_time = player->boost_timer;
                if (boost_time > 90) {
                    boost_sin = mathutil_sin((s16)((120 - boost_time) * 1092));
                    boost_brightness = 255.0f * boost_sin;
                    boost_packet.color_add.b = boost_brightness;
                    boost_packet.color_add.g = boost_brightness;
                    boost_packet.color_add.r = boost_brightness;
                } else if (boost_time < 8) {
                    game_result_open_banner(&boost_packet, boost_time);
                }
                SprToBuf(&boost_packet);
            }
        }
    }
    lap_time_timer = player->lap_time_timer;
    if (lap_time_timer && (hud_flags[view_index] & HUD_LAP_TIME)) {
        game_result_draw_lap_time(player);
    }
    if (player->time_gap_timer && (hud_flags[view_index] & HUD_TIME_GAP))
        game_result_draw_time_gap(player);
    else
        player->flags &= ~(VIEW_GAP_TO_LEADER | VIEW_GAP_TO_SECOND);
    row_blend = player->lap_time_timer / 15.0f;
    if (row_blend > 1.0f)
        row_blend = 1.0f;
    player->lap_list_rows = player->laps_done - row_blend;
    font_set_viewport_relative(0);
}

GameResultView *game_result_get_player_ptr(s32 index) {
    return &game_result_views[index];
}
