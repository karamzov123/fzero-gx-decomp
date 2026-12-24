#include "dolphin/gx/GXStruct.h"
#include "rel/main_rel/course_background.h"
#include "game/game_progress.h"
#include "game/save_data.h"
#include "game/race_select.h"
#include "rel/main_rel/bitmap_api.h"
#include "rel/main_rel/sound_se.h"
#include "dolphin/gx/GXFunc.h"
#include "dol/gxutil.h"
#include "dol/mem_util.h"
#include "dolphin/os/OSError.h"
#include "types.h"
#include "game/memcard_request.h"
#include "msl/string.h"
#include "version.h"
#include "dolphin/gx.h"
#include "dolphin/GXVert.h"
#include "rel/sel/globals.h"
#include "rel/sel/name_entry.h"
#include "font.h"
extern u8 memcard_get_busy_slots(void);
extern void result_ranking_reload(void *);
#include "game/pad.h"
extern GamePad pad_buttons[4];
extern void result_ranking_update(void *, s16);
extern u8 result_mode;
extern s16 sels_get_cup_course(s16, s16);
extern s32 game_progress_is_course_owned(u8);
extern void result_list_set_page_rows(u8);
extern void result_ranking_init(void);
extern void ranking_alloc(void);
extern s32 ranking_load_course(s32);
extern void ranking_free(void);
extern void result_ranking_exit(void);
#include "game/game_main.h"
extern void font_begin_highlight_bounds(void);
extern void sprite_draw_buffer(void);
extern void sprite_draw_nine_slice(void *, f32, f32, f32, f32);
extern void sels_find_cup_course(s16, s16 *, s16 *);
extern void game_progress_init_course_records(u32, u32, void *);
extern int memcard_is_card_inserted(int);
extern void sync_game_progress_save(void);
extern void memcard_make_file_comment(int, void *);
extern void memcard_start_request(u8, u8, MemcardRequest *);
extern void GXSetTevColor(s32 id, GXColor color);
extern GXColor color_pulse(GXColor from, GXColor to, f32 speed);
extern void font_set_color(GXColor);
extern void font_draw_highlight(GXColor color, f32 z, f32 ofs);
extern void font_set_add_color(GXColor);

#if VERSION == VERSION_JPN
static
#endif
void record_draw_yes_no(s32 y, u8 choice);
void record_dialog_init(void);
u8 record_dialog_update(void);
void record_erase_course(void);

typedef struct {
    s16 v[14];
} BitmapIdTable;

static const char *sEraseQuestion[6] __attribute__((aligned(4))) = {
#if VERSION == VERSION_JPN
    "", "", "", "", "",
#else
    "OK to erase this course record?",
#if VERSION == VERSION_PAL
    "Streckenrekord l\xf6schen?",
    "Voulez-vous effacer le\ntemps de cette course?",
    "\xbfQuieres borrar el\nr\xe9" "cord de este circuito?",
    "Cancellare il record\ndella pista?",
#else
    "GER OK to erase this course record?",
    "FRE OK to erase this course record?",
    "SPA OK to erase this course record?",
    "ITA OK to erase this course record?",
#endif
#endif
    "\x82\xb1\x82\xcc\x83R\x81[\x83X\x82\xcc\x83\x8c\x83R\x81[\x83h\x82\xf0\n"
    "\x83N\x83\x8a\x83\x41\x82\xb5\x82\xc4\x82\xe0\x82\xe6\x82\xeb\x82\xb5\x82\xa2\x82\xc5\x82\xb7\x82\xa9?",
};

static const char *sEraseYes[6] = {
#if VERSION == VERSION_JPN
    "", "", "", "", "",
#else
    "YES",
#if VERSION == VERSION_PAL
    "JA",
    "OUI",
    "S\xcd",
    "S\xcd",
#else
    "GER YES",
    "FRE YES",
    "SPA YES",
    "ITA YES",
#endif
#endif
    "\x82\xcd\x82\xa2",
};

static const char *sEraseNo[6] = {
#if VERSION == VERSION_JPN
    "", "", "", "", "",
#else
    "NO",
#if VERSION == VERSION_PAL
    "NEIN",
    "NON",
    "NO",
    "NO",
#else
    "GER NO",
    "FRE NO",
    "SPA NO",
    "ITA NO",
#endif
#endif
    "\x82\xa2\x82\xa2\x82\xa6",
};

u8 sel_record_course_id;
u8 record_is_dialog_open;
u8 record_dialog_choice;

void record_init(void) {
    RaceSelect *state = &race_select;
    s32 i;
    s16 course;

    for (i = 0; i < 6; i++) {
        course = sels_get_cup_course(state->cup, i);
        if (state->cup == 5) {
            if ((i == 5 && game_progress_is_course_owned(0) == 0) || (i != 5 && game_progress_is_course_owned(i + 1) == 0)) {
                course = -1;
            }
        }
        if (course != -1) {
            break;
        }
    }

    if (course != -1) {
        sel_record_course_id = course;
    } else {
        sel_record_course_id = sels_get_cup_course(state->cup, 0);
    }

    result_list_set_page_rows(result_mode);
    result_ranking_init();
    ranking_alloc();
    ranking_load_course(sel_record_course_id);
    bitmap_load(0x91);
    bitmap_load(0x97);
    bitmap_load(0x99);

    for (i = 0; i < 6; i++) {
        course = sels_get_cup_course(state->cup, i);
        if (course != -1) {
            u8 background = background_index_by_course[course];
            BitmapIdTable table = {{0xB5, 0xB6, 0xAD, 0xB3, 0xB8, 0xB2, 0xB1, 0xAE, 0xB4, 0xB9, 0xB0, 0xAF, 0xB7, -1}};
            s16 index = background_venue_ids[background] - 1;

            if ((((u32)index > 13) ? 0 : (index >= 0)) && table.v[index] != -1) {
                bitmap_load(table.v[index]);
            }
        }
    }
    record_is_dialog_open = 0;
}

u8 record_update(void) {
    u8 result;
    u16 flags;

    if (memcard_get_busy_slots()) {
        return 0;
    }

    if (record_is_dialog_open != 0) {
        result = record_dialog_update();
        if (result == 1) {
            record_erase_course();
            result_ranking_reload(&sel_record_course_id);
        }
        if (result != 0) {
            record_is_dialog_open = 0;
        }
        return result;
    }

    flags = pad_buttons[0].pressed.buttons;
    if (((flags >> 11) & 1) != 0) {
        sound_se_play(0xA9011100);
        record_dialog_init();
        record_is_dialog_open = 1;
    }
    result_ranking_update(&sel_record_course_id, race_select.port);
    return 0;
}

void record_exit(void) {
    RaceSelect *state = &race_select;
    s32 i;

    for (i = 5; i >= 0; i--) {
        s16 course = sels_get_cup_course(state->cup, i);
        if (course != -1) {
            u8 background = background_index_by_course[course];
            BitmapIdTable table = {{0xB5, 0xB6, 0xAD, 0xB3, 0xB8, 0xB2, 0xB1, 0xAE, 0xB4, 0xB9, 0xB0, 0xAF, 0xB7, -1}};
            s16 index = background_venue_ids[background] - 1;

            if ((((u32)index > 13) ? 0 : (index >= 0)) && table.v[index] != -1) {
                bitmap_free(table.v[index]);
            }
        }
    }
    bitmap_free(0x99);
    bitmap_free(0x97);
    bitmap_free(0x91);
    ranking_free();
    result_ranking_exit();
}

/* The erase-confirmation dialog as a function of its own. Nothing in the retail module calls it (the link
 * strips it, strip_allow.txt) and record_draw draws the same dialog in line, but its literals are the ones at
 * .rodata 0x1DA8..0x1DE8 in this order, ahead of record_draw_yes_no's, ending with the signed int-to-float constant
 * that only the int `y` conversion needs (record_draw passes the constant 220.0f instead). */
static void record_draw_dialog_box(const char *str, s32 y) {
    FontDrawPacket packet;

    packet = sprite_default_packet;
    packet.image = 2;
    packet.x = 320.0f;
    packet.y = 240.0f;
    packet.z = 0.1f;
    packet.flags = 10;
    sprite_draw_nine_slice(&packet, 400.0f, 200.0f, 13.0f, 26.0f);
    font_set_furigana_markup(1);
    font_set_furigana_offset_y(1.5f);
    font_reset();
    font_set_scale(0.75f, 0.75f);
    font_set_z(0.09f);
#if VERSION != VERSION_JPN
    font_enable_flags(0x80000000);
    font_set_space_scale(0.5f);
#endif
    font_set_align(9);
    font_set_pos(320.0f, y);
    font_set_spacing(-1.0f, 8.0f);
    font_print(str);
    font_set_furigana_markup(0);
    font_set_furigana_offset_y(0.0f);
}

/* GFZJ01 has no centring calls, so MWCC inlines this into record_draw and the link strips the copy (strip_allow.txt). */
#if VERSION == VERSION_JPN
static
#endif
void record_draw_yes_no(s32 y, u8 choice) {
    GXColor from = {0xA0, 0x50, 0x50, 0x00};
    GXColor to = {0xA0, 0xA0, 0xA0, 0x00};
    GXColor col = color_pulse(from, to, 1.0f);

    font_reset();
    font_set_scale(0.75f, 0.75f);
    font_set_z(0.09f);
    font_set_align(9);
#if VERSION != VERSION_JPN
    font_enable_flags(0x80000000);
    font_set_space_scale(0.5f);
#endif
    font_set_pos(288.0f, y);
    font_set_align(10);
    if (!choice) {
        font_begin_highlight_bounds();
        font_set_color((GXColor){0xFF, 0xFF, 0xFF, 0x00});
        font_printf("%s", sEraseYes[main_language]);
        font_draw_highlight(col, 0.09f, 10.0f);
    } else {
        font_set_color((GXColor){0x70, 0x70, 0x70, 0x00});
        font_set_add_color((GXColor){0x00, 0x00, 0x00, 0x00});
        font_printf("%s", sEraseYes[main_language]);
    }
    font_set_pos(352.0f, y);
    font_set_align(8);
    if (!choice) {
        font_set_color((GXColor){0x70, 0x70, 0x70, 0x00});
        font_set_add_color((GXColor){0x00, 0x00, 0x00, 0x00});
        font_printf("%s", sEraseNo[main_language]);
    } else {
        font_begin_highlight_bounds();
        font_set_color((GXColor){0xFF, 0xFF, 0xFF, 0x00});
        font_printf("%s", sEraseNo[main_language]);
        font_draw_highlight(col, 0.09f, 10.0f);
    }
}

void record_dialog_init(void) {
    record_dialog_choice = 1;
}

u8 record_dialog_update(void) {
    if ((pad_buttons[0].repeat.buttons & 1) ||
        (pad_buttons[0].repeat.analog & 1)) {
        if (record_dialog_choice == 1) {
            record_dialog_choice = 0;
            sound_se_play(0xA9011300);
        }
    }

    if ((((pad_buttons[0].repeat.buttons >> 1) & 1)) ||
        (((pad_buttons[0].repeat.analog >> 1) & 1))) {
        if (record_dialog_choice == 0) {
            record_dialog_choice = 1;
            sound_se_play(0xA9011300);
        }
    }

    if (((pad_buttons[0].pressed.buttons >> 8) & 1)) {
        sound_se_play(0xA9011100);
        if (record_dialog_choice == 0) {
            return 1;
        }
        if (record_dialog_choice == 1) {
            return 2;
        }
    }

    if (((pad_buttons[0].pressed.buttons >> 9) & 1)) {
        sound_se_play(0xA9011000);
        return 2;
    }

    return 0;
}

void record_erase_course(void) {
    s16 cup;
    u8 work[0x100];
    s16 index_in_cup;
    u8 *p;

    sels_find_cup_course(sel_record_course_id, &cup, &index_in_cup);
    game_progress_init_course_records(cup, index_in_cup, &game_progress.courses[0][cup * 6 + index_in_cup]);
    if (memcard_is_card_inserted(0) != 0) {
        sync_game_progress_save();
        p = memcard_race_settings->balance;
        mem_util_copy(p, race_select.balance, 4);
        mem_util_copy(p + 4, &race_select.cup, 6);
        mem_util_copy(p + 0xa, race_select.players, 0x80);
        if ((u32)((p + 0x8a) - memcard_race_settings->balance) != 0x8a) {
            OSPanic("record.c", VERSION_SELECT(0x184, 0x184, 0x180), "OKASII by tokieda\n");
        }
        memcard_make_file_comment(1, work);
        {
            MemcardRequest data;
            memset(&data, 0, sizeof(data));
            data.file_type = 1;
            data.flags = 4;
            data.buffer = &memcard_game_data;
            data.comment = (char *)work;
            memcard_start_request(0, 0, &data);
        }
    }
}

void record_draw(void) {
    FontDrawPacket packet;
    GXColor color;
    const char *str;

    if (memcard_get_busy_slots() != 0 || record_is_dialog_open != 0) {
        sprite_draw_buffer();
        gx_cache_set_z_mode(0, 7, 0);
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
        color = (GXColor){0x00, 0x00, 0x00, 0xA0};
        GXSetTevColor(1, color);
        GXBegin(128, 7, 4);
        GXPosition3f32(0.0f, 0.0f, -1.0f);
        GXPosition3f32(640.0f, 0.0f, -1.0f);
        GXPosition3f32(640.0f, 480.0f, -1.0f);
        GXPosition3f32(0.0f, 480.0f, -1.0f);
    }
    if (record_is_dialog_open != 0) {
        packet = sprite_default_packet;
        packet.image = 2;
        packet.x = 320.0f;
        packet.y = 240.0f;
        packet.z = 0.1f;
        packet.flags = 10;
        sprite_draw_nine_slice(&packet, 400.0f, 200.0f, 13.0f, 26.0f);
        str = sEraseQuestion[main_language];
        font_set_furigana_markup(1);
        font_set_furigana_offset_y(1.5f);
        font_reset();
        font_set_scale(0.75f, 0.75f);
        font_set_z(0.09f);
#if VERSION != VERSION_JPN
        font_enable_flags(0x80000000);
        font_set_space_scale(0.5f);
#endif
        font_set_align(9);
        font_set_pos(320.0f, 220.0f);
        font_set_spacing(-1.0f, 8.0f);
        font_print(str);
        font_set_furigana_markup(0);
        font_set_furigana_offset_y(0.0f);
        record_draw_yes_no(0x118, record_dialog_choice);
    }
}
