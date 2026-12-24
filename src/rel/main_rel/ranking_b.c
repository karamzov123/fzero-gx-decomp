#include "dolphin/gx/GXStruct.h"
#include "types.h"
#include "rel/main_rel/load_api.h"
#include "dol/mem_util.h"
#include "dolphin/os/OSError.h"
#include "rel/main_rel/heap.h"
#include "version.h"
#include "rel/main_rel/credit_line.h"
#include "game/pad.h"
extern GamePad pad_buttons[4];
#include "rel/main_rel/globals.h"
#include "rel/main_rel/ranking.h"

extern void alloc_recreate_main_heap(void);
extern void sound_mode_init(void);
#include "game/mode.h"

extern void sound_mode_main(void);
extern void sound_mode_exit(void);
extern u8 ac_setup_magcard_state[8];
extern void force_effect_start_spring(void *);
extern void force_effect_play_test_pulse();
extern void LGStopForceEffect();
extern s32 LGDestroyForceEffect(u32 value);
extern void StaffRollDispScroll(void);
extern void StaffRollDispPage(void);
extern u32 StaffRollIsActive(void);
extern void event_finish_current(void);
extern void background_draw_common(void);
extern void bitmap_cache_setup(int index, int flag);
extern void background_update_common(void);

extern void force_effect_start_spring(void *entry);

extern void force_effect_stop_all_but_spring(void *entry);
extern void sels_find_cup_course(s16 value, s16 *cup, s16 *index);
extern s16 bitmap_cache_touch(s16 value, BitmapCache *entry);
extern void bitmap_free_keep_heap(s16 value);
extern void bitmap_load_to_heap(s16 index, u32 heap_id);
extern u32 bg_win_gx_cleared_work[16];
extern void background_init_common(void);

extern CreditLine staff_credit_lines_gx[];
extern CreditLine staff_credit_lines_ax[];
#if VERSION != VERSION_PAL
extern CreditLine staff_credit_lines_extra[];
#endif

typedef struct {
    u8 pad_0[0x2];
    s16 duration;
    s16 x;
    s16 y;
    u32 align;
    s16 char_width;
    s16 char_height;
    u32 style;
    GXColor color;
    const char *text;
    s16 next_start_or_gap;
    u8 pad_1E[0x2];
    s16 next_x;
    s16 next_y;
} StaffRollLine;

u8 staff_roll_style;
f32 staff_roll_progress;
f32 staff_roll_speed;
StaffRollLine *staff_roll_lines;
u32 staff_roll_active;
s32 staff_roll_finished;
s32 staff_roll_end_wait;

#if VERSION == VERSION_PAL
/* The third roll holds only its end line in PAL. */
CreditLine staff_credit_lines_extra[] = {
    {-2, 1820, 0, 0, 0, 0, 0, 0, 0x00FFFFFF, 0},
};
#endif
CreditLine *staff_rolls[3] = {staff_credit_lines_gx, staff_credit_lines_ax, staff_credit_lines_extra};

f32 StaffRollInit(u32 style, u32 roll_index, f32 speed) {
    staff_roll_style = style;
    staff_roll_progress = 0.0f;
    staff_roll_speed = speed;
    staff_roll_lines = (StaffRollLine *)staff_rolls[(s8)roll_index];
    staff_roll_active = 1;
    staff_roll_finished = 0;
    staff_roll_end_wait = 600;
    return speed;
}

void StaffRollMain(void) {
    u8 index;

    if (staff_roll_finished == 0) {
        staff_roll_progress += staff_roll_speed;
    } else {
        if (staff_roll_end_wait > 0) {
            staff_roll_end_wait -= 1;
        }

        index = race_select.port;
        if (((*(&pad_buttons[0].pressed.buttons + index * 10) >> 8) & 1) ||
            staff_roll_end_wait == 0) {
            staff_roll_active = 0;
        }
    }

    if ((s32)StaffRollIsActive() == 0) {
        event_finish_current();
    }
}

void StaffRollDisp(void) {
    s8 style;
    u32 is_active;
    style = staff_roll_style;
    switch (style) {
    case 0:
    StaffRollDispScroll();
    break;
    case 1:
    StaffRollDispPage();
    }
    is_active = StaffRollIsActive();
    if ((s32)is_active == 0) {
    event_finish_current();
    }
}

u32 StaffRollIsActive(void) {
    return staff_roll_active;
}

u32 StaffRollIsFinished(void) {
    return staff_roll_finished;
}

void StaffRollStop(void) {
    staff_roll_active = 0;
}

#include "font.h"

extern void alloc_recreate_main_heap(void);
extern void sound_mode_init(void);


extern void sound_mode_main(void);
extern void sound_mode_exit(void);
extern u8 ac_setup_magcard_state[8];
extern void force_effect_start_spring(void *);
extern void force_effect_play_test_pulse();
extern void LGStopForceEffect();
extern s32 LGDestroyForceEffect(u32 value);
extern void StaffRollDispScroll(void);
extern void StaffRollDispPage(void);
extern u32 StaffRollIsActive(void);
extern void event_finish_current(void);
extern void background_draw_common(void);
extern void bitmap_cache_setup(int index, int flag);
extern void background_update_common(void);

extern void force_effect_start_spring(void *entry);

extern void force_effect_stop_all_but_spring(void *entry);
extern void sels_find_cup_course(s16 value, s16 *cup, s16 *index);
extern s16 bitmap_cache_touch(s16 value, BitmapCache *entry);
extern void bitmap_free_keep_heap(s16 value);
extern void bitmap_load_to_heap(s16 index, u32 heap_id);
extern u32 bg_win_gx_cleared_work[16];
extern void background_init_common(void);


enum { FONT_DRAW_FLAGS = 3u << 30 };
extern void font_set_color(GXColor value);
extern void sprite_set_image_rect(FontDrawPacket*,u32,s16,s16,s16,s16);
extern int SprToBuf(FontDrawPacket*);
extern void font_printf_fit_width(f32,const char*,...);
void StaffRollDispScroll(void) {
    f32 scroll_y;
    StaffRollLine *first_line;
    f32 line_y;
    f32 top_y;
    StaffRollLine *line;
    f32 pos;
    f32 alpha;
    scroll_y = staff_roll_progress;
    first_line = staff_roll_lines;
    line = first_line;
    line_y = 0.0f;
    top_y = (scroll_y - (448.0f / staff_roll_speed));
    while (*(s16 *)line != -2) {
        line_y += (f32)*(s16*)line / staff_roll_speed;
        if (line_y >= top_y && line_y <= staff_roll_progress) {
            pos = staff_roll_speed * (line_y-top_y);
            alpha = 1.0f;
            font_reset();
            if (pos < line->char_height) alpha = pos / line->char_height;
            else if (pos > 448.0f-line->char_height) alpha = (448.0f-pos) / line->char_height;
            if (staff_roll_end_wait < 30)
                alpha = staff_roll_end_wait / 30.0f;
            switch (line->style) {
            case 0: {
                GXColor color;
                font_enable_flags(FONT_DRAW_FLAGS);
                font_set_vertex_callback(sprite_outline_callback);
                font_set_vertex_callback_param(5.0f);
                font_set_align((s8)line->align);
                font_set_space_scale(0.5f);
                font_set_scale(line->char_width/24.0f,line->char_height/24.0f);
font_set_color(line->color);
                break;
            }
            case 1: {
                GXColor color;
                font_set_type(5);
                font_enable_flags(FONT_DRAW_FLAGS);
                font_set_align((s8)line->align);
                font_set_space_scale(0.5f);
                font_set_scale(line->char_width/18.0f,line->char_height/18.0f);
font_set_color(line->color);
                break;
            }
            case 2: {
                GXColor color;
                font_enable_flags(FONT_DRAW_FLAGS);
                font_set_vertex_callback(sprite_outline_callback);
                font_set_vertex_callback_param(3.0f);
                font_set_align((s8)line->align);
                font_set_space_scale(0.5f);
                font_set_scale(line->char_width/24.0f,line->char_height/24.0f);
font_set_color(line->color);
                break;
            }
#if VERSION == VERSION_PAL
            case 7: {
                GXColor color;
                font_enable_flags(FONT_DRAW_FLAGS);
                font_set_vertex_callback(sprite_outline_callback);
                font_set_vertex_callback_param(9.0f);
                font_set_align((s8)line->align);
                font_set_space_scale(0.5f);
                font_set_scale(line->char_width/24.0f,line->char_height/24.0f);
font_set_color(line->color);
                break;
            }
            case 8: {
                GXColor color;
                font_enable_flags(FONT_DRAW_FLAGS);
                font_set_vertex_callback(sprite_outline_callback);
                font_set_vertex_callback_param(7.0f);
                font_set_align((s8)line->align);
                font_set_space_scale(0.5f);
                font_set_scale(line->char_width/24.0f,line->char_height/24.0f);
font_set_color(line->color);
                break;
            }
#endif
            case 6: {
                GXColor color;
                font_enable_flags(FONT_DRAW_FLAGS);
                font_set_style(2);
                font_set_vertex_callback(sprite_outline_callback);
                font_set_vertex_callback_param(1.0f);
                font_set_align((s8)line->align);
                font_set_space_scale(0.5f);
                font_set_scale(line->char_width/24.0f,line->char_height/24.0f);
font_set_color(line->color);
                break;
            }
            case 3: {
                FontDrawPacket packet = sprite_default_packet;
                packet.x = line->x;
                packet.y = pos;
                packet.z = 0.1f;
                packet.flags = 5;
                packet.image = 0x100;
                packet.alpha = alpha;
                sprite_set_image_rect(&packet,0x100,0,0,120,16);
                SprToBuf(&packet);
                break;
            }
            case 4: {
                FontDrawPacket packet = sprite_default_packet;
                packet.x = line->x;
                packet.y = pos;
                packet.z = 0.1f;
                packet.flags = 5;
                packet.image = 0x100;
                packet.alpha = alpha;
                sprite_set_image_rect(&packet,0x100,0,18,248,16);
                SprToBuf(&packet);
                break;
            }
            case 5: {
                FontDrawPacket packet = sprite_default_packet;
                packet.x = line->x;
                packet.y = pos;
                packet.z = 0.1f;
                packet.flags = 5;
                packet.image = 0x8700;
                packet.alpha = alpha;
                SprToBuf(&packet);
                break;
            }
            }
            font_set_pos(line->x,pos);
            font_set_alpha(alpha);
            if ((s32)line->style != 6) font_printf_fit_width(284.0f-line->x, line->text);
            else font_printf(line->text);
        }
        line = (StaffRollLine*)((u8*)line + sizeof(CreditLine));
    }
#if VERSION == VERSION_PAL
    if (line->duration < staff_roll_progress * staff_roll_speed / 0.75f)
#else
    if (line->duration < staff_roll_progress)
#endif
        staff_roll_finished = 1;
}

#include "font.h"

extern void alloc_recreate_main_heap(void);
extern void sound_mode_init(void);


extern void sound_mode_main(void);
extern void sound_mode_exit(void);
extern u8 ac_setup_magcard_state[8];
extern void force_effect_start_spring(void *);
extern void force_effect_play_test_pulse();
extern void LGStopForceEffect();
extern s32 LGDestroyForceEffect(u32 value);
extern void StaffRollDispScroll(void);
extern void StaffRollDispPage(void);
extern u32 StaffRollIsActive(void);
extern void event_finish_current(void);
extern void background_draw_common(void);
extern void bitmap_cache_setup(int index, int flag);
extern void background_update_common(void);

extern void force_effect_start_spring(void *entry);

extern void force_effect_stop_all_but_spring(void *entry);
extern void sels_find_cup_course(s16 value, s16 *cup, s16 *index);
extern s16 bitmap_cache_touch(s16 value, BitmapCache *entry);
extern void bitmap_free_keep_heap(s16 value);
extern void bitmap_load_to_heap(s16 index, u32 heap_id);
extern u32 bg_win_gx_cleared_work[16];
extern void background_init_common(void);


#define FONT_DRAW_TEXT_FLAGS ((1U << 31) | (1U << 30))
extern void font_set_color(GXColor value);
extern void sprite_set_image_rect(FontDrawPacket *, u32, s16, s16, s16, s16);
extern int SprToBuf(FontDrawPacket *);
void StaffRollDispPage(void) {
    StaffRollLine *line;
    s32 start;
    f32 frame;
    s16 x;
    s16 y;
    f32 alpha;
    s32 end;
    f32 elapsed;
    f32 remaining;
    line = staff_roll_lines;
    while ((start = *(s16 *)line->pad_0) != -2) {
        frame = staff_roll_progress;
        if (start <= frame && (end = start + line->duration) > frame) {
            x = line->x;
            y = line->y;
            alpha = 1.0f;
            elapsed = frame - start;
            if (elapsed <= 30.0f) {
                alpha = elapsed / 30.0f;
            }
            remaining = end - frame;
            if (remaining <= 30.0f && remaining >= 0.0f) {
                alpha = remaining / 30.0f;
            }
            do {
                font_reset();
                switch (line->style) {
                case 0: {
                    GXColor color;
                    font_set_pos(x, y);
                    font_enable_flags(FONT_DRAW_TEXT_FLAGS);
                    font_set_vertex_callback(sprite_outline_callback);
                    font_set_vertex_callback_param(5.0f);
                    font_set_align((s8)line->align);
                    font_set_space_scale(0.5f);
                    font_set_scale(line->char_width / 24.0f, line->char_height / 24.0f);
                    font_set_color(line->color);
                    break;
                }
                case 1: {
                    GXColor color;
                    font_set_type(5);
                    font_set_pos(x, y);
                    font_enable_flags(FONT_DRAW_TEXT_FLAGS);
                    font_set_align((s8)line->align);
                    font_set_space_scale(0.5f);
                    font_set_scale(line->char_width / 18.0f, line->char_height / 18.0f);
                    font_set_color(line->color);
                    break;
                }
                case 2: {
                    GXColor color;
                    font_set_pos(x, y);
                    font_enable_flags(FONT_DRAW_TEXT_FLAGS);
                    font_set_vertex_callback(sprite_outline_callback);
                    font_set_vertex_callback_param(3.0f);
                    font_set_align((s8)line->align);
                    font_set_space_scale(0.5f);
                    font_set_scale(line->char_width / 24.0f, line->char_height / 24.0f);
                    font_set_color(line->color);
                    break;
                }
                case 6: {
                    GXColor color;
                    font_set_pos(x, y);
                    font_enable_flags(FONT_DRAW_TEXT_FLAGS);
                    font_set_style(2);
                    font_set_vertex_callback(sprite_outline_callback);
                    font_set_vertex_callback_param(1.0f);
                    font_set_align((s8)line->align);
                    font_set_space_scale(0.5f);
                    font_set_scale(line->char_width / 24.0f, line->char_height / 24.0f);
                    font_set_color(line->color);
                    break;
                }
                case 3: {
                    FontDrawPacket packet = sprite_default_packet;
                    packet.x = (f32)x;
                    packet.y = (f32)y;
                    packet.z = 0.1f;
                    packet.flags = 10;
                    packet.image = 0x100;
                    packet.alpha = alpha;
                    sprite_set_image_rect(&packet, 0x100, 0, 0, 0x78, 0x10);
                    SprToBuf(&packet);
                    break;
                }
                case 4: {
                    FontDrawPacket packet = sprite_default_packet;
                    packet.x = (f32)x;
                    packet.y = (f32)y;
                    packet.z = 0.1f;
                    packet.flags = 10;
                    packet.image = 0x100;
                    packet.alpha = alpha;
                    sprite_set_image_rect(&packet, 0x100, 0, 0x12, 0xF8, 0x10);
                    SprToBuf(&packet);
                    break;
                }
                case 5: {
                    FontDrawPacket packet = sprite_default_packet;
                    packet.x = (f32)x;
                    packet.y = (f32)y;
                    packet.z = 0.1f;
                    packet.flags = 10;
                    packet.image = 0x8700;
                    packet.alpha = alpha;
                    SprToBuf(&packet);
                    break;
                }
                }
                font_set_alpha(alpha);
                font_print(line->text);
                x += line->next_x;
                y += line->next_y;
                line = (StaffRollLine *)((u8 *)line + sizeof(CreditLine));
            } while (*(s16 *)line->pad_0 == -1);
        } else {
            line = (StaffRollLine *)((u8 *)line + sizeof(CreditLine));
        }
    }
    if (line->duration < staff_roll_progress) {
        staff_roll_active = 0;
    }
}
