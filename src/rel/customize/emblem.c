#include "game/sound_id.h"
#include "game/sprite_flags.h"
#include "game/image_id.h"
#include "game/flag_bit.h"
#include "rel/main_rel/alloc_api.h"
#include "rel/main_rel/custom_memcard_api.h"
#include "dol/lg.h"
#include "rel/customize/toolkit_api.h"
#include "rel/customize/editor_api.h"
#include "rel/customize/editor_b_api.h"
#include "rel/customize/emb_memcard_api.h"
#include "rel/customize/emblem_canvas_api.h"
#include "dolphin/os_address.h"
#include "types.h"
#include "game/load_handle.h"
#include "rel/main_rel/load_api.h"
#include "rel/main_rel/bitmap_api.h"
#include "rel/main_rel/sound_se.h"
#include "dol/mem_util.h"
#include "rel/main_rel/heap.h"
#include "version.h"
#include "game/pad.h"
#include "ppc_intrinsics.h"
#include "rel/customize/emblem_editor.h"
#include "font.h"
#include "game/language.h"

#include "game/customize/emblem_types.h"

#include "game/game_main.h"
#include "game/mode.h"
extern GamePad pad_buttons[4];

#include "game/sound_streams.h"

#include "rel/main_rel/task_manager.h"
#include "rel/main_rel/memcard_api.h"
#include "rel/main_rel/sound_api.h"
#include "rel/main_rel/sel_static_disp_api.h"
#include "rel/main_rel/spline_api.h"
#include "rel/main_rel/sprite_api.h"
#include "minmax.h"

/* emblem_maker_editor.flags */
#define EMBLEM_MAKER_ALT_VIEW 0x80000000  /* the Y Button switches it */
#define EMBLEM_MAKER_QUIT_ASKED 0x40000000
#define EMBLEM_MAKER_QUITTING 0x20000000  /* fades out */
#define EMBLEM_MAKER_CAN_UNDO 0x10000000
#define EMBLEM_MAKER_UNDO_USED 0x4000000  /* the history is not at its newest entry */
#define EMBLEM_MAKER_HELP 0x2000000

void emblem_maker_calc(void *context);
void emblem_maker_disp(void *context);
void emblem_maker_draw_help(void);
u32 emblem_maker_load_samples(const char *path, u8 **out);
u32 emblem_maker_load_chara_samples(const char *path, u8 **out);
void emblem_maker_alloc_undo(void);
void emblem_maker_free_undo(void);
u8 emblem_maker_matches_undo(void);

/* help text: [row][language] */
static const char *emblem_maker_help_text[10][6] = {
#if VERSION == VERSION_PAL
    {"Move Cursor", "Cursor bewegen", "D\xE9placer le\ncurseur", "Mover el cursor", "Muovi cursore", "\x83J\x81[\x83\\\x83\x8B\x82\xCC\x88\xDA\x93\xAE"},
#else
    {"Move Cursor", "", "", "", "", "\x83J\x81[\x83\\\x83\x8B\x82\xCC\x88\xDA\x93\xAE"},
#endif
#if VERSION == VERSION_PAL
    {"Help", "Hilfe", "Aide", "Ayuda", "Aiuto", "\x90\xE0\x96\xBE\x95\xB6\x82\xCC\x95\\\x8E\xA6"},
#else
    {"Help", "", "", "", "", "\x90\xE0\x96\xBE\x95\xB6\x82\xCC\x95\\\x8E\xA6"},
#endif
#if VERSION == VERSION_PAL
    {"Move Cursor", "Cursor bewegen", "D\xE9placer le\ncurseur", "Mover el cursor", "Muovi cursore", "\x83J\x81[\x83\\\x83\x8B\x82\xCC\x88\xDA\x93\xAE"},
#else
    {"Move Cursor", "", "", "", "", "\x83J\x81[\x83\\\x83\x8B\x82\xCC\x88\xDA\x93\xAE"},
#endif
#if VERSION == VERSION_PAL
    {"Change Pen Size", "Stiftgr\xF6\xDF" "e \xE4ndern", "Changer la taille\ndu crayon", "Cambiar grosor", "Modifica dimensioni\npenna", "\x83y\x83\x93\x83T\x83" "C\x83Y\x82\xCC\x95\xCF\x8DX"},
#else
    {"Change Pen Size", "", "", "", "", "\x83y\x83\x93\x83T\x83" "C\x83Y\x82\xCC\x95\xCF\x8DX"},
#endif
#if VERSION == VERSION_PAL
    {"Display Grid", "Gitter anzeigen", "Afficher la grille", "Mostrar rejilla", "Mostra griglia", "\x83O\x83\x8A\x83" "b\x83h\x82\xCC\x95\\\x8E\xA6"},
#else
    {"Display Grid", "", "", "", "", "\x83O\x83\x8A\x83" "b\x83h\x82\xCC\x95\\\x8E\xA6"},
#endif
#if VERSION == VERSION_PAL
    {"Syringe", "D\xFCse", "Pipette", "Cuentagotas", "Spruzza", "\x83X\x83|\x83" "C\x83g"},
#else
    {"Syringe", "", "", "", "", "\x83X\x83|\x83" "C\x83g"},
#endif
#if VERSION == VERSION_PAL
    {"Select", "W\xE4hlen", "S\xE9lectionner", "Seleccionar", "Seleziona", "\x8C\x88\x92\xE8"},
#elif VERSION == VERSION_JPN
    {"Choose", "", "", "", "", "\x8C\x88\x92\xE8"},
#else
    {"Select", "", "", "", "", "\x8C\x88\x92\xE8"},
#endif
#if VERSION == VERSION_PAL
    {"Back", "Zur\xFC" "ck", "Retour", "Volver", "Indietro", "\x82\xE0\x82\xC7\x82\xE9"},
#else
    {"Back", "", "", "", "", "\x82\xE0\x82\xC7\x82\xE9"},
#endif
#if VERSION == VERSION_PAL
    {"Change Color", "Farbe \xE4ndern", "Changer la couleur", "Cambiar color", "Cambia colore", "\x90" "F\x82\xCC\x95\xCF\x8DX"},
#else
    {"Change Color", "", "", "", "", "\x90" "F\x82\xCC\x95\xCF\x8DX"},
#endif
#if VERSION == VERSION_PAL
    {"CONTROLS", "BELEGUNG", "COMMANDES", "CONTROLES", "COMANDI", "[EMBLEM EDITOR] MANUAL"},
#elif VERSION == VERSION_JPN
    {"[EMBLEM EDITOR] MANUAL", "", "", "", "", "[EMBLEM EDITOR] MANUAL"},
#else
    {"[EMBLEM EDITOR] HELP", "", "", "", "", "[EMBLEM EDITOR] MANUAL"},
#endif
};

u32 emblem_maker_cleared_u32 = 0;
u8 **emblem_maker_samples = 0; /* the samples */
u8 **emblem_maker_undo_canvases = 0; /* the canvases of the undo ring */
u8 **emblem_maker_undo_unused_buffers = 0;
u8 emblem_maker_canvas_index;
TaskManager *emblem_maker_calc_event_manager;
TaskManager *emblem_maker_disp_event_manager;
u8 **emblem_maker_canvases;
u32 emblem_maker_calc_event;
u32 emblem_maker_disp_events[3];
s32 emblem_maker_memcard_visible;
s32 emb_memcard_done;
EmblemEditor emblem_maker_editor;
s16 emblem_maker_sample_count;
u8 emblem_maker_card_lacks_space[2];
s16 emblem_maker_quit_timer;
EmblemEntry emblem_maker_undo_entries[128];

/* the entry of the undo ring in use */

u8 emblem_maker_get_canvas_index(void) {
    return emblem_maker_canvas_index;
}

void emblem_maker_setup(u8 **canvases, TaskManager *calc_manager, TaskManager *disp_manager) {
    emblem_maker_calc_event_manager = calc_manager;
    emblem_maker_disp_event_manager = disp_manager;
    emblem_maker_samples = canvases;
    emblem_maker_canvases = canvases;
}

void emblem_maker_clear_event_managers(void) {
    emblem_maker_calc_event_manager = 0;
    emblem_maker_disp_event_manager = 0;
    emblem_maker_cleared_u32 = 0;
    emblem_maker_canvases = 0;
}

void emblem_maker_init(void) {
    s16 n;
    u8 i;

    screen_fade_set_alpha(0.0f);
    event_set_manager(emblem_maker_calc_event_manager);
    emblem_maker_calc_event = event_set("emblem_maker_calc", emblem_maker_calc, 0, 5);
    event_set_manager(emblem_maker_disp_event_manager);
    emblem_maker_disp_events[1] = event_set("emblem_maker_disp", emblem_maker_disp, 0, 5);
    emblem_maker_canvas_index = 0;
    emblem_maker_memcard_visible = 0;
    emb_memcard_done = 0;
    emblem_canvas_init(0x40, 0x40, 0x10, 5);
    toolkit_init();
    customize_editor_init();
    color_picker_init();
    emblem_maker_alloc_undo();
    emblem_maker_canvases = &emblem_maker_editor.canvas;
    bitmap_load(IMAGE_GROUP_EMB);
    sound_bgm_play_new(sound_streams->bgm, 8);
    emblem_maker_editor.canvas = alloc_from_heap(__OSCurrHeap, 0x2000, "emblem.c", VERSION_SELECT(0x94, 0x94, 0x96));
    mem_util_set(emblem_maker_editor.canvas, 0, 0x2000);
    emblem_maker_editor.start_x = 0;
    emblem_maker_editor.start_y = 0;
    emblem_maker_editor.x = 0x20;
    emblem_maker_editor.y = 0x20;
    emblem_maker_editor.turn = 0;
    emblem_maker_editor.flags = 0;
    emblem_maker_editor.undo_oldest = 0;
    emblem_maker_editor.undo_newest = 0;
    emblem_maker_editor.undo_pos = 0;
    emblem_maker_editor.time = 0;
    emblem_maker_editor.port = 0;
    emblem_maker_sample_count = 0;
    emblem_maker_samples = alloc_from_heap(__OSCurrHeap, 0xee * sizeof(u8 *), "emblem.c", VERSION_SELECT(0xa6, 0xa6, 0xa8));
    n = emblem_maker_load_samples("./emblem/sample.bin", emblem_maker_samples);
    emblem_maker_sample_count = n + emblem_maker_load_chara_samples("./emblem/chara.bin", emblem_maker_samples + n);
    for (i = emblem_maker_sample_count; i < 0xee; i++) {
        emblem_maker_samples[i] = 0;
    }
    emblem_maker_card_lacks_space[0] = memcard_is_card_inserted(0) ? memcard_read_space_info(0) : 0;
    if (memcard_is_card_inserted(1)) {
        emblem_maker_card_lacks_space[1] = memcard_read_space_info(1);
    } else {
        emblem_maker_card_lacks_space[1] = 0;
    }
    custom_memcard_start_garage_load();
}

void emblem_maker_exit(void) {
    u8 i;
    u8 *v;

    event_set_manager(emblem_maker_calc_event_manager);
    event_remove(emblem_maker_calc_event);
    event_set_manager(emblem_maker_disp_event_manager);
    event_remove(emblem_maker_disp_events[1]);
    customize_editor_free_previews();
    toolkit_exit();
    emblem_maker_free_undo();
    alloc_free_to_heap(__OSCurrHeap, emblem_maker_editor.canvas, "emblem.c", VERSION_SELECT(0xd1, 0xd1, 0xd3));
    for (i = 0; i < emblem_maker_sample_count; i++) {
        v = emblem_maker_samples[i];
        if (v != 0) {
            alloc_free_to_heap(__OSCurrHeap, v, "emblem.c", VERSION_SELECT(0xd6, 0xd6, 0xd8));
        }
    }
    alloc_free_to_heap(__OSCurrHeap, emblem_maker_samples, "emblem.c", VERSION_SELECT(0xd8, 0xd8, 0xda));
    bitmap_free(IMAGE_GROUP_EMB);
}

void emblem_maker_main(void) {
    fade_clear_active();
    if ((emblem_maker_editor.flags & EMBLEM_MAKER_QUITTING) != 0) {
        if (emblem_maker_quit_timer > 0) {
            emblem_maker_quit_timer--;
            if (emblem_maker_quit_timer == 0) {
                mode_next_submode = SMD_CUST_MENU;
                emblem_maker_editor.flags &= ~EMBLEM_MAKER_QUITTING;
            }
        }
    }
}

void emblem_maker_calc(void *context) {
    s32 v;
    u8 saved;

    if (custom_memcard_is_garage_loading() != 0) return;
    if (emblem_maker_card_lacks_space[0] != 0) return;
    if (emblem_maker_card_lacks_space[1] != 0) return;

    if (emblem_maker_editor.flags & EMBLEM_MAKER_QUIT_ASKED) {
        fade_begin(SCREEN_FADE_IN, 15, emblem_maker_disp_event_manager);
        emblem_maker_editor.flags &= ~EMBLEM_MAKER_QUIT_ASKED;
        emblem_maker_quit_timer = 15;
        emblem_maker_editor.flags |= EMBLEM_MAKER_QUITTING;
        return;
    }

    if (toolkit_get_tool() != 16 && toolkit_get_tool() != 15 && toolkit_get_tool() != 11) {
        /* MWCC intrinsic __rlwnm: no C form emits retail's rlwnm (measured; owner 2026-12-04). */
        if (!BIT_TEST_MSB(emblem_maker_editor.flags, 6 /* EMBLEM_MAKER_HELP */)) {
            if ((pad_buttons[emblem_maker_editor.port].pressed.buttons >> PAD_Y) & 1) {
                if (emblem_maker_editor.flags & EMBLEM_MAKER_ALT_VIEW) {
                    emblem_maker_editor.flags &= ~EMBLEM_MAKER_ALT_VIEW;
                } else {
                    emblem_maker_editor.flags |= EMBLEM_MAKER_ALT_VIEW;
                }
            }
            if ((pad_buttons[emblem_maker_editor.port].pressed.buttons >> PAD_Z) & 1) {
                sound_se_play(SE_TOOLKIT_MOVE);
                toolkit_cycle_pen_size();
            }
        }
    }

    /* MWCC intrinsic __rlwnm: no C form emits retail's rlwnm (measured; owner 2026-12-04). */
    if (BIT_TEST_MSB(emblem_maker_editor.flags, 6 /* EMBLEM_MAKER_HELP */)) {
        if ((pad_buttons[emblem_maker_editor.port].pressed.buttons >> PAD_B) & 1) {
            emblem_maker_editor.flags &= ~EMBLEM_MAKER_HELP;
        }
        return;
    }

    if (((pad_buttons[emblem_maker_editor.port].pressed.buttons >> PAD_START) & 1) &&
        toolkit_get_tool() != 16 && toolkit_get_tool() != 15 &&
        toolkit_get_tool() != 17 && toolkit_get_tool() != 12) {
        emblem_maker_editor.flags |= EMBLEM_MAKER_HELP;
        return;
    }

    v = emblem_maker_editor.time + 1;
    emblem_maker_editor.time = CLAMP_LOW_FIRST(v, 0, 120);
    if (emblem_maker_editor.flags & (EMBLEM_MAKER_QUITTING | EMBLEM_MAKER_QUIT_ASKED)) return;

    saved = toolkit_is_selecting();
    toolkit_update();
    if (toolkit_get_tool() == 16 || toolkit_get_tool() == 15 || toolkit_get_tool() == 12 ||
        toolkit_get_tool() == 17 || toolkit_get_tool() == 11) {
        return;
    }
    if (saved != 0 && toolkit_is_selecting() == 0) {
        color_picker_update();
    } else {
        customize_editor_update();
        color_picker_update();
    }
}

void emblem_maker_disp(void *context) {
    FontDrawPacket pkt;
    s32 c;
    s32 n;

    SelS_DispPolygonBG((void *)1);
    SelS_DispSpriteBG();

    /* MWCC intrinsic __rlwnm: no C form emits retail's rlwnm (measured; owner 2026-12-04). */
    if (BIT_TEST_MSB(emblem_maker_editor.flags, 6 /* EMBLEM_MAKER_HELP */)) {
        sels_disp_button_guide(GUIDE_RETURN);
    } else {
        if (toolkit_get_tool() == 9) {
            if (toolkit_is_selecting() == 0) {
                sels_disp_button_guide(GUIDE_RETURN | GUIDE_ENTER | GUIDE_ROTATE | GUIDE_HELP);
            } else {
                sels_disp_button_guide(GUIDE_RETURN | GUIDE_ENTER | GUIDE_HELP);
            }
        } else if (toolkit_get_tool() == 10) {
            if (toolkit_is_selecting() == 0) {
                sels_disp_button_guide(GUIDE_RETURN | GUIDE_ENTER | GUIDE_INVERT | GUIDE_HELP);
            } else {
                sels_disp_button_guide(GUIDE_RETURN | GUIDE_ENTER | GUIDE_HELP);
            }
        } else if (toolkit_get_tool() == 16 || toolkit_get_tool() == 15
                   || toolkit_get_tool() == 12 || toolkit_get_tool() == 17) {
            sels_disp_button_guide(GUIDE_RETURN | GUIDE_ENTER);
        } else {
            sels_disp_button_guide(GUIDE_RETURN | GUIDE_ENTER | GUIDE_HELP);
        }
    }

    pkt = sprite_default_packet;
    pkt.image = BMP_EMB_TOP;
    pkt.x = 165.0f;
    pkt.y = 38.0f;
    pkt.z = 50.0f;
    pkt.flags = SPRITE_CENTER;
    SprToBuf(&pkt);

    if (custom_memcard_update_garage_load() != 0) {
        return;
    }

    if (emblem_maker_card_lacks_space[0] != 0) {
        if (memcard_draw_space_warning(0) != 0) {
            emblem_maker_card_lacks_space[0] = 0;
        }
    } else if (emblem_maker_card_lacks_space[1] != 0) {
        if (memcard_draw_space_warning(1) != 0) {
            emblem_maker_card_lacks_space[1] = 0;
        }
    } else {
        n = emblem_maker_editor.time - 15;
        if (n < 0) {
            c = 0;
        } else {
            c = 15;
            if (n <= 15) {
                c = n;
            }
        }
        toolkit_draw(c);
        customize_editor_draw_window(emblem_maker_editor.time);
        color_picker_draw(emblem_maker_editor.time);
        emb_memcard_draw();
        /* MWCC intrinsic __rlwnm: no C form emits retail's rlwnm (measured; owner 2026-12-04). */
        if (BIT_TEST_MSB(emblem_maker_editor.flags, 6 /* EMBLEM_MAKER_HELP */)) {
            emblem_maker_draw_help();
        }
    }
}

void emblem_maker_draw_help(void) {
    FontDrawPacket pkt;
    u8 i;

    pkt = sprite_default_packet;
    pkt.image = BMP_COM_WAKU;
    pkt.x = 320.0f;
    pkt.y = 240.0f;
    pkt.z = 10.0f;
    pkt.flags = SPRITE_CENTER;
    sprite_draw_nine_slice_tiled(&pkt, 7, 7, 0x250, 0x136);
    font_set_pos(320.0f, 90.0f);
    font_reset();
    font_set_align(TEXT_CENTER);
    font_set_scale(0.8f, 0.8f);
    pkt = sprite_default_packet;
    pkt.image = BMP_EMB_CONT;
    pkt.x = 148.0f;
    pkt.y = 148.0f;
    pkt.z = 9.0f;
    pkt.flags = SPRITE_TOP_LEFT;
    SprToBuf(&pkt);
    for (i = 0; i < 3; i++) {
        font_reset();
        font_set_align(TEXT_LEFT);
        font_set_vertex_callback(sprite_outline_callback);
        font_set_vertex_callback_param(5.0f);
        font_set_scale(0.6666667f, 0.6666667f);
        font_set_z(7.0f);
        font_enable_flags(FONT_PROPORTIONAL);
        if (main_language != LANGUAGE_JAPANESE) {
            font_set_space_scale(0.5f);
#if VERSION == VERSION_PAL
            if (i == 0 || i == 2) {
                font_set_scale(0.55f, 0.55f);
            } else {
                font_set_scale(0.6f, 0.6f);
            }
#else
            font_set_scale(0.6f, 0.6f);
#endif
            font_set_pos(49.0f, 0x91 + i * 99 + i * 3);
        } else {
            font_set_pos(49.0f, i * 100 + 0x93);
        }
        font_printf("%s\n", emblem_maker_help_text[i][main_language]);
    }
    for (i = 3; i < 9; i++) {
        font_reset();
        font_set_align(TEXT_LEFT);
        font_set_vertex_callback(sprite_outline_callback);
        font_set_vertex_callback_param(8.0f);
        font_set_scale(0.6666667f, 0.6666667f);
        font_enable_flags(FONT_PROPORTIONAL);
        font_set_z(7.0f);
        if (main_language != LANGUAGE_JAPANESE) {
            font_set_space_scale(0.5f);
            font_set_scale(0.6f, 0.6f);
            font_set_pos(458.0f, 0x91 + (i - 3) * 40 + (i - 3));
        } else {
            font_set_pos(458.0f, 0x8f + (i - 3) * 40 + (i - 3));
        }
        font_printf("%s\n", emblem_maker_help_text[i][main_language]);
    }
    font_reset();
    font_set_type(FONT_ASC_18x18);
    font_set_align(TEXT_CENTER);
    font_set_z(7.0f);
    font_set_pos(320.0f, 110.0f);
#if VERSION == VERSION_PAL
    font_print(emblem_maker_help_text[9][main_language]);
#else
    font_printf("%s", emblem_maker_help_text[9][main_language]);
#endif
}

u32 emblem_maker_load_samples(const char *path, u8 **out) {
    LoadHandle file;
    u8 buffer[0x2000] __attribute__((aligned(32)));
    u8 i;
    u32 count;
    u32 size;

    if (load_open(path, &file) != 0) {
        size = load_get_size(&file);
        count = size >> 13;
        if (count >= 0xc2) {
            count = 0xc2;
        }
        if (size != 0) {
            for (i = 0; i < count; i++) {
                emblem_maker_samples[i] = alloc_from_heap(__OSCurrHeap, 0x2000, "emblem.c", VERSION_SELECT(0x236, 0x23b, 0x238));
                mem_util_set(emblem_maker_samples[i], 0, 0x2000);
                load_read(&file, buffer, 0x2000, OSRoundUp32B(i << 13));
                mem_util_copy(emblem_maker_samples[i], buffer, 0x2000);
            }
            load_close(&file);
        }
    }
    return count;
}

u32 emblem_maker_load_chara_samples(const char *path, u8 **out) {
    LoadHandle file;
    u8 buffer[0x2000] __attribute__((aligned(32)));
    u8 i;
    u8 count;
    u32 limit;
    u32 size;

    count = 0;
    if (load_open(path, &file) != 0) {
        size = load_get_size(&file);
        limit = size >> 13;
        if (limit >= 0x2c) {
            limit = 0x2c;
        }
        if (size != 0) {
            for (i = 0; i < limit; i++) {
                if ((i == limit - 3 && game_progress_is_car_owned(0x15) != 0) ||
                    (i == limit - 2 && game_progress_is_car_owned(0x21) != 0) ||
                    (i == limit - 1 && game_progress_is_car_owned(0x21) != 0) ||
                    (game_progress_is_car_owned(i) != 0)) {
                    out[count] = alloc_from_heap(__OSCurrHeap, 0x2000, "emblem.c", VERSION_SELECT(0x27b, 0x280, 0x26a));
                    mem_util_set(out[count], 0, 0x2000);
                    load_read(&file, buffer, 0x2000, OSRoundUp32B(i << 13));
                    mem_util_copy(out[count], buffer, 0x2000);
                    count++;
                }
            }
        }
        load_close(&file);
    }
    return count;
}

void emblem_maker_request_quit(void) {
    emblem_maker_editor.flags |= EMBLEM_MAKER_QUIT_ASKED;
}

u8 *emblem_maker_get_canvas(void) {
    return emblem_maker_editor.canvas;
}

u8 *emblem_maker_get_sample(u8 index) {
    if (emblem_maker_sample_count <= index) {
        return 0;
    }
    return emblem_maker_samples[index];
}

u8 emblem_maker_get_sample_count(void) {
    return emblem_maker_sample_count;
}

EmblemEditor *emblem_maker_get_editor(void) {
    return &emblem_maker_editor;
}

void emblem_maker_alloc_undo(void) {
    u8 i = 0;

    emblem_maker_undo_canvases = alloc_from_heap(__OSCurrHeap, 128 * sizeof(u8 *), "emblem.c", VERSION_SELECT(0x2d1, 0x2d6, 0x2c0));
    emblem_maker_undo_unused_buffers = alloc_from_heap(__OSCurrHeap, 128 * sizeof(u8 *), "emblem.c", VERSION_SELECT(0x2d2, 0x2d7, 0x2c1));
    for (; i < 128; i++) {
        emblem_maker_undo_canvases[i] = alloc_from_heap(__OSCurrHeap, 0x2000, "emblem.c", VERSION_SELECT(0x2d6, 0x2db, 0x2c5));
        emblem_maker_undo_unused_buffers[i] = 0;
        mem_util_set(emblem_maker_undo_canvases[i], 0, 0x2000);
        mem_util_set(&emblem_maker_undo_entries[i], 0, sizeof(emblem_maker_undo_entries[i]));
        emblem_maker_undo_entries[i].canvas = emblem_maker_undo_canvases[i];
        emblem_maker_undo_entries[i].x = 31;
        emblem_maker_undo_entries[i].y = 31;
        emblem_maker_undo_entries[i].color = color_picker_get_color();
        emblem_maker_undo_entries[i].cleared_word = 0;
    }
}

void emblem_maker_undo_redo(u32 flags) {
    if (!((flags & 0x80000000) | (flags & 0x40000000))) {
        return;
    }
    if (flags & 0x40000000) {
        flags = 0; /* retail clears the request before the second test */
        if (emblem_maker_editor.undo_pos + 1 == 128) {
            emblem_maker_editor.undo_pos = 0;
        } else {
            emblem_maker_editor.undo_pos++;
        }
    }
    if (flags & 0x80000000) {
        if (emblem_maker_editor.undo_pos - 1 < 0) {
            emblem_maker_editor.undo_pos = 127;
        } else {
            emblem_maker_editor.undo_pos--;
        }
    }
    if (emblem_maker_undo_entries[emblem_maker_editor.undo_pos].flags & 0x20000000) {
        return;
    }
    mem_util_copy(emblem_maker_editor.canvas, emblem_maker_undo_entries[emblem_maker_editor.undo_pos].canvas, 0x2000);
    emblem_maker_editor.x = emblem_maker_undo_entries[emblem_maker_editor.undo_pos].x;
    emblem_maker_editor.y = emblem_maker_undo_entries[emblem_maker_editor.undo_pos].y;
    color_picker_use_custom_color();
    color_picker_set_color(emblem_maker_undo_entries[emblem_maker_editor.undo_pos].color);
}

void emblem_maker_free_undo(void) {
    u8 i;

    for (i = 0; i < 0x80; i++) {
        if (emblem_maker_undo_canvases[i] != 0) {
            alloc_free_to_heap(__OSCurrHeap, emblem_maker_undo_canvases[i], "emblem.c", VERSION_SELECT(0x321, 0x326, 0x310));
            emblem_maker_undo_canvases[i] = 0;
        }

        if (emblem_maker_undo_unused_buffers[i] != 0) {
            alloc_free_to_heap(__OSCurrHeap, emblem_maker_undo_unused_buffers[i], "emblem.c", VERSION_SELECT(0x326, 0x32b, 0x315));
            emblem_maker_undo_unused_buffers[i] = 0;
        }
    }

    if (emblem_maker_undo_unused_buffers != 0) {
        alloc_free_to_heap(__OSCurrHeap, emblem_maker_undo_unused_buffers, "emblem.c", VERSION_SELECT(0x32e, 0x333, 0x31d));
        emblem_maker_undo_unused_buffers = 0;
    }

    if (emblem_maker_undo_canvases != 0) {
        alloc_free_to_heap(__OSCurrHeap, emblem_maker_undo_canvases, "emblem.c", VERSION_SELECT(0x334, 0x339, 0x323));
        emblem_maker_undo_canvases = 0;
    }
}

u8 emblem_maker_is_undo_oldest(void) {
    return emblem_maker_editor.undo_pos == emblem_maker_editor.undo_oldest;
}

u8 emblem_maker_is_undo_newest(void) {
    return emblem_maker_editor.undo_pos == emblem_maker_editor.undo_newest;
}

void emblem_maker_push_undo(void) {
    if (!(emblem_maker_editor.flags & EMBLEM_MAKER_UNDO_USED)) {
        if (emblem_maker_matches_undo()) {
            return;
        }
    } else {
        emblem_maker_editor.flags &= ~EMBLEM_MAKER_UNDO_USED;
    }

    emblem_maker_editor.flags |= EMBLEM_MAKER_CAN_UNDO;
    if (emblem_maker_editor.undo_pos + 1 == 128) {
        emblem_maker_editor.undo_pos = 0;
    } else {
        emblem_maker_editor.undo_pos++;
    }
    if (emblem_maker_editor.undo_pos == emblem_maker_editor.undo_newest) {
        if (emblem_maker_editor.undo_newest + 1 == 128) {
            emblem_maker_editor.undo_newest = 0;
        } else {
            emblem_maker_editor.undo_newest++;
        }
    }
    if (emblem_maker_editor.undo_pos != emblem_maker_editor.undo_newest) {
        emblem_maker_editor.undo_newest = emblem_maker_editor.undo_pos;
    }
    if (emblem_maker_editor.undo_oldest == emblem_maker_editor.undo_newest) {
        emblem_maker_editor.undo_oldest++;
    }
    if (emblem_maker_editor.undo_oldest == 127) {
        emblem_maker_editor.undo_oldest = 0;
    }
    if (emblem_maker_undo_entries[emblem_maker_editor.undo_pos].restore_skip_gate < 0x2000 && emblem_maker_undo_entries[emblem_maker_editor.undo_pos].restore_skip_gate != 0) {
        emblem_maker_undo_entries[emblem_maker_editor.undo_pos].flags = 0x20000000;
    }
    emblem_maker_undo_entries[emblem_maker_editor.undo_pos].x = emblem_maker_editor.x;
    emblem_maker_undo_entries[emblem_maker_editor.undo_pos].y = emblem_maker_editor.y;
    emblem_maker_undo_entries[emblem_maker_editor.undo_pos].color = color_picker_get_color();
    emblem_maker_undo_entries[emblem_maker_editor.undo_pos].tool = toolkit_get_tool();
    mem_util_copy(emblem_maker_undo_entries[emblem_maker_editor.undo_pos].canvas, emblem_maker_editor.canvas, 0x2000);
}

u8 emblem_maker_matches_undo(void) {
    if (emblem_maker_editor.tool == 11 || emblem_maker_editor.tool == 16 || emblem_maker_editor.tool == 15) {
        return 0;
    }
    if (emblem_maker_editor.x == emblem_maker_undo_entries[emblem_maker_editor.undo_pos].x && emblem_maker_editor.y == emblem_maker_undo_entries[emblem_maker_editor.undo_pos].y && emblem_maker_editor.color.r == emblem_maker_undo_entries[emblem_maker_editor.undo_pos].color.r &&
        emblem_maker_editor.color.g == emblem_maker_undo_entries[emblem_maker_editor.undo_pos].color.g && emblem_maker_editor.color.b == emblem_maker_undo_entries[emblem_maker_editor.undo_pos].color.b && emblem_maker_editor.color.a == emblem_maker_undo_entries[emblem_maker_editor.undo_pos].color.a &&
        emblem_maker_editor.tool == emblem_maker_undo_entries[emblem_maker_editor.undo_pos].tool) {
        return 1;
    }
    return 0;
}

void emblem_maker_draw_undo(s16 time) {
}
