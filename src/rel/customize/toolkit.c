#include "game/customize/emblem_types.h"
#include "game/sound_id.h"
#include "game/sprite_flags.h"
#include "game/image_id.h"
#include "game/flag_bit.h"
#include "dol/mathutil_angle.h"
#include "dol/av.h"
#include "rel/customize/emb_memcard_api.h"
#include "rel/customize/emblem_api.h"
#include "rel/customize/emblem_canvas_api.h"
#include "rel/customize/editor_api.h"
#include "rel/customize/editor_b_api.h"
#include "minmax.h"
#include "types.h"
#include "rel/main_rel/sound_se.h"
#include "dol/mem_util.h"
#include "msl/string.h"
#include "rel/main_rel/heap.h"
#include "version.h"
#include "ppc_intrinsics.h"
#include "rel/customize/emblem_editor.h"
#include "font.h"
#include "game/pad.h"
#include "game/language.h"

#if VERSION == VERSION_JPN
#define TOOLKIT_TEXT(usa, jpn) jpn
#else
#define TOOLKIT_TEXT(usa, jpn) usa
#endif

#include "game/customize/toolkit_types.h"

extern GamePad pad_buttons[4];
#include "game/game_main.h"
#include "rel/main_rel/screen.h"
#include "rel/main_rel/sprite_api.h"

u8 toolkit_get_tool(void);
void toolkit_set_tool_in_use(void);
void toolkit_set_selecting2(void);
void toolkit_draw_point(u8 *canvas, s16 x, s16 y, GXColor color);
void toolkit_draw_rect(u8 *canvas, s16 x0, s16 y0, s16 x1, s16 y1, GXColor color);
void toolkit_fill_rect(u8 *canvas, s16 x0, s16 y0, s16 x1, s16 y1, GXColor color);
void toolkit_invert_rect_vertical(u8 *canvas, s16 left, s16 top, s16 right, s16 bottom);
void toolkit_invert_rect_horizontal(u8 *canvas, s16 left, s16 top, s16 right, s16 bottom);
void toolkit_rotate_rect_left(u8 *canvas, s16 left, s16 top, s16 right, s16 bottom);
void toolkit_rotate_rect_right(u8 *canvas, s16 left, s16 top, s16 right, s16 bottom);
void toolkit_flood_fill(u8 *canvas, s16 x, s16 y, GXColor color);
void toolkit_draw_line(u8 *canvas, s16 x0, s16 y0, s16 x1, s16 y1, GXColor color);
void toolkit_draw_circle(u8 *canvas, s16 center_x, s16 center_y, s16 edge_x, s16 edge_y, GXColor color);
void toolkit_fill_circle(u8 *canvas, s16 center_x, s16 center_y, s16 edge_x, s16 edge_y, GXColor color);

void toolkit_use_draw(EmblemEditor *editor);
void toolkit_use_erase(EmblemEditor *editor);
void toolkit_use_fill(EmblemEditor *editor);
void toolkit_use_line(EmblemEditor *editor);
void toolkit_use_circle(EmblemEditor *editor);
void toolkit_use_rect(EmblemEditor *editor);
void toolkit_use_zoom(EmblemEditor *editor);
void toolkit_use_filled_circle(EmblemEditor *editor);
void toolkit_use_filled_rect(EmblemEditor *editor);
void toolkit_use_rotate(EmblemEditor *editor);
void toolkit_use_invert(EmblemEditor *editor);
void toolkit_use_load_sample(EmblemEditor *editor);
void toolkit_use_clear(EmblemEditor *editor);
void toolkit_use_undo(EmblemEditor *editor);
void toolkit_use_redo(EmblemEditor *editor);
void toolkit_use_load_emblem(EmblemEditor *editor);
void toolkit_use_save_emblem(EmblemEditor *editor);
void toolkit_use_close_editor(EmblemEditor *editor);

Tool toolkit_tools[18] = {
    {0, BMP_EMB_ICON_PEN, BMP_EMB_ICON_B_PEN, 0},
    {1, BMP_EMB_ICON_ERASER, BMP_EMB_ICON_B_ERASER, 0},
    {2, BMP_EMB_ICON_PAINT, BMP_EMB_ICON_B_PAINT, 0},
    {3, BMP_EMB_ICON_LINE, BMP_EMB_ICON_B_LINE, 0},
    {4, BMP_EMB_ICON_CIRCLE, BMP_EMB_ICON_B_CIRCLE, 0},
    {5, BMP_EMB_ICON_SQUARE, BMP_EMB_ICON_B_SQUARE, 0},
    {6, BMP_EMB_ICON_LOUPE, BMP_EMB_ICON_B_LOUPE, 0},
    {7, BMP_EMB_ICON_CIRCLE_F, BMP_EMB_ICON_B_CIRCLE_F, 0},
    {8, BMP_EMB_ICON_SQUARE_F, BMP_EMB_ICON_B_SQUARE_F, 0},
    {9, BMP_EMB_ICON_ROUND, BMP_EMB_ICON_B_ROUND, 0},
    {10, BMP_EMB_ICON_REFLECT, BMP_EMB_ICON_B_REFLECT, 0},
    {11, BMP_EMB_ICON_SAMPLE, BMP_EMB_ICON_B_SAMPLE, 0},
    {12, BMP_EMB_ICON_CLEAR, BMP_EMB_ICON_B_CLEAR, 0},
    {13, BMP_EMB_ICON_UNDO, BMP_EMB_ICON_B_UNDO, 0},
    {14, BMP_EMB_ICON_REDO, BMP_EMB_ICON_B_REDO, 0},
    {15, BMP_EMB_ICON_LOAD, BMP_EMB_ICON_B_LOAD, 0},
    {16, BMP_EMB_ICON_SAVE, BMP_EMB_ICON_B_SAVE, 0},
    {17, BMP_EMB_ICON_END, BMP_EMB_ICON_B_END, 0},
};

void (*toolkit_tool_funcs[18])(EmblemEditor *) = {
    toolkit_use_draw, toolkit_use_erase, toolkit_use_fill, toolkit_use_line, toolkit_use_circle, toolkit_use_rect,
    toolkit_use_zoom, toolkit_use_filled_circle, toolkit_use_filled_rect, toolkit_use_rotate, toolkit_use_invert, toolkit_use_load_sample,
    toolkit_use_clear, toolkit_use_undo, toolkit_use_redo, toolkit_use_load_emblem, toolkit_use_save_emblem, toolkit_use_close_editor
};

char *toolkit_tool_names[18][6] = {
    {TOOLKIT_TEXT("Draw", "Plot Points"), EUROPEAN_TEXT("Zeichnen", "Dessiner", "Dibujar", "Disegna"), VERSION_SELECT("\223_\202\360\202\251\202\253\202\334\202\267", "\223_\202\360\225`\202\253\202\334\202\267", "\223_\202\360\202\251\202\253\202\334\202\267")},
    {TOOLKIT_TEXT("Erase", "Delete Points"), EUROPEAN_TEXT("L\366schen", "Effacer", "Borrar", "Cancella"), "\223_\202\360\217\301\202\265\202\334\202\267"},
    {TOOLKIT_TEXT("Fill", "Paint"), EUROPEAN_TEXT("Ausf\374llen", "Remplir", "Rellenar", "Riempi"), "\202\312\202\350\202\302\202\324\202\265\202\334\202\267"},
    {"Draw a Line", EUROPEAN_TEXT("Linie zeichnen", "Tracer une ligne", "Dibujar una l\355nea", "Disegna una linea"), "\220\374\202\360\210\370\202\253\202\334\202\267"},
    {"Draw a Circle", EUROPEAN_TEXT("Kreis zeichnen", "Tracer un cercle", "Dibujar un c\355rculo", "Disegna un cerchio"), "\211~\202\360\202\251\202\253\202\334\202\267"},
    {TOOLKIT_TEXT("Draw a Rectangle", "Draw Geometrically"), EUROPEAN_TEXT("Rechteck zeichnen", "Tracer un rectangle", "Dibujar un rect\341ngulo", "Disegna un rettangolo"), "\216l\212p\214`\202\360\202\251\202\253\202\334\202\267"},
    {"Enlarge the Edit Screen", EUROPEAN_TEXT("Entwurfsfenster vergr\366\337ern", "Agrandir l'\351cran de l'\351diteur", "Acercar pantalla", "Zooma sulla finestra di lavoro"), "\203G\203f\203B\203b\203g\211\346\226\312\202\360\212g\221\345\202\265\202\334\202\267"},
    {TOOLKIT_TEXT("Draw and Fill a Circle", "Draw and Paint a Circle"), EUROPEAN_TEXT("Kreis zeichnen und ausf\374llen", "Tracer et remplir un cercle", "Dibujar y rellenar un c\355rculo", "Disegna e Riempi un cerchio"), "\211~\202\360\202\251\202\242\202\304\202\312\202\350\202\302\202\324\202\265\202\334\202\267"},
    {TOOLKIT_TEXT("Draw and Fill a Rectangle", "Draw Geometrically and Paint"), EUROPEAN_TEXT("Rechteck zeichnen und ausf\374llen", "Tracer et remplir un rectangle", "Dibujar y rellenar un rect\341ngulo", "Disegna e Riempi un rettangolo"), "\216l\212p\214`\202\360\202\251\202\242\202\304\202\312\202\350\202\302\202\324\202\265\202\334\202\267"},
    {"Rotate Emblem", EUROPEAN_TEXT("Abzeichen drehen", "Pivoter l'embl\350me", "Girar el escudo", "Ruota simbolo"), "\203G\203\223\203u\203\214\203\200\202\360\211\361\223]\202\265\202\334\202\267"},
    {"Invert Emblem", EUROPEAN_TEXT("Abzeichen umdrehen", "Inverser l'embl\350me", "Invertir escudo", "Rovescia simbolo"), "\203G\203\223\203u\203\214\203\200\202\360\224\275\223]\202\265\202\334\202\267"},
    {"Load a Sample", EUROPEAN_TEXT("Beispiel laden", "Charger un embl\350me original", "Cargar una muestra", "Carica un campione"), "\203T\203\223\203v\203\213\202\360\203\215\201[\203h\202\265\202\334\202\267"},
    {"Clear Emblem", EUROPEAN_TEXT("Abzeichen l\366schen", "Effacer l'embl\350me", "Borrar escudo", "Cancella simbolo"), "\203G\203\223\203u\203\214\203\200\202\360\217\301\202\265\202\334\202\267"},
    {TOOLKIT_TEXT("Undo Operation", "Cancel Operation"), EUROPEAN_TEXT("R\374ckg\344ngig machen", "Annuler l'op\351ration", "Deshacer", "Annulla operazione"), "\221\200\215\354\202\360\216\346\202\350\217\301\202\265\202\334\202\267"},
    {TOOLKIT_TEXT("Redo Operation", "Undo Operation Cancel"), EUROPEAN_TEXT("Neu", "Refaire l'op\351ration", "Rehacer", "Ripeti operazione"), "\221\200\215\354\216\346\202\350\217\301\202\265\202\360\226\337\202\265\202\334\202\267"},
    {"Load Emblem", EUROPEAN_TEXT("Abzeichen laden", "Charger un embl\350me", "Cargar escudo", "Carica simbolo"), "\203G\203\223\203u\203\214\203\200\202\360\203\215\201[\203h\202\265\202\334\202\267"},
    {"Save Emblem", EUROPEAN_TEXT("Abzeichen speichern", "Sauvegarder l'embl\350me", "Guardar escudo", "Salva simbolo"), "\203G\203\223\203u\203\214\203\200\202\360\203Z\201[\203u\202\265\202\334\202\267"},
    {TOOLKIT_TEXT("Close the Editor", "Close Emblem Editor"), EUROPEAN_TEXT("Editor schlie\337en", "Quitter l'\351diteur", "Cerrar el editor", "Esci dall'Editor"), "\203G\203f\203B\203^\202\360\217I\227\271\202\265\202\334\202\267"}
};

char *toolkit_question_text[5][6] = {
    {"Is it OK to quit\077", EUROPEAN_TEXT("Editor verlassen\077", "Voulez-vous vraiment quitter\077", "\277Quieres salir\077", "Uscire\077"), "\217I\227\271\202\265\202\304\202\340\202\346\202\353\202\265\202\242\202\305\202\267\202\251\201H"},
    {"OK to erase the emblem\077", EUROPEAN_TEXT("Abzeichen l\366schen\077", "Voulez-vous effacer l'embl\350me\077", "\277Quieres borrar el escudo\077", "Cancellare simbolo\077"), "\203G\203\223\203u\203\214\203\200\202\360\217\301\202\265\202\304\202\346\202\353\202\265\202\242\202\305\202\267\202\251\201H"},
    {TOOLKIT_TEXT("Load a sample\077", ""), EUROPEAN_TEXT("Beispiel laden\077", "Voulez-vous charger cet embl\350me\077", "\277Quieres cargar una muestra\077", "Carica un campione\077"), "\203T\203\223\203v\203\213\202\360\203\215\201[\203h\202\265\202\334\202\267\202\251\201H"},
    {TOOLKIT_TEXT("YES", "Yes"), EUROPEAN_TEXT("JA", "OUI", "S\315", "S\315"), "\202\315\202\242"},
    {TOOLKIT_TEXT("NO", "No"), EUROPEAN_TEXT("NEIN", "NON", "NO", "NO"), "\202\242\202\242\202\246"}
};

Toolkit toolkit_state;
u8 *toolkit_work_canvas; /* a second canvas, for the rotations and the memory card */
u8 toolkit_memcard_idle[8];

static inline void toolkit_reset(Toolkit *toolkit) {
    toolkit->mode = 0x80000000;
    toolkit->pen = 2;
    toolkit->sample_top = 0;
    toolkit->sample_col = 0;
    toolkit->sample_row = 0;
    toolkit->cleared_byte = 0;
    toolkit->tool = 0;
    toolkit->cursor = 0;
    toolkit->yes = 0;
    toolkit->arrow_up = 0;
    toolkit->arrow_down = 0;
}

void toolkit_init(void) {
    toolkit_reset(&toolkit_state);
    toolkit_state.port = 0;
    toolkit_work_canvas = alloc_from_heap(__OSCurrHeap, 0x2000, "toolkit.c", VERSION_SELECT(0x8C, 0x8D, 0x8C));
    toolkit_memcard_idle[0] = 1;
}

/* moves the cursor over the tool box and picks a tool */
void toolkit_update(void) {
    EmblemEditor *editor;
    s32 tool;
    u8 id;

    editor = emblem_maker_get_editor();
    tool = toolkit_get_tool();
    editor->tool = tool;
    if (toolkit_state.mode & TOOLKIT_IN_USE) {
        return;
    }
    switch (tool) {
    case TOOL_LOAD_SAMPLE:
    case TOOL_CLEAR:
    case TOOL_UNDO:
    case TOOL_REDO:
    case TOOL_LOAD_EMBLEM:
    case TOOL_SAVE_EMBLEM:
    case TOOL_CLOSE_EDITOR:
        toolkit_tool_funcs[tool](editor);
        return;
    }

    if (PAD_BIT(pad_buttons[toolkit_state.port].pressed.buttons, PAD_A)) {
        sound_se_play(SE_TOOLKIT_DECIDE);
        id = toolkit_tools[toolkit_state.cursor].id;
        toolkit_state.tool = id;
        if (id == TOOL_ZOOM) {
            toolkit_tool_funcs[toolkit_state.cursor](editor);
            return;
        }
        if (id == TOOL_LOAD_SAMPLE || id == TOOL_CLEAR || id == TOOL_REDO || id == TOOL_LOAD_EMBLEM || id == TOOL_SAVE_EMBLEM || id == TOOL_CLOSE_EDITOR || id == TOOL_UNDO) {
            return;
        }
        if (id == TOOL_DRAW || id == TOOL_ERASE) {
            toolkit_set_tool_in_use();
            customize_editor_open_wait_press();
        } else {
            toolkit_set_tool_in_use();
            customize_editor_open();
        }
    } else if (PAD_BIT(pad_buttons[toolkit_state.port].pressed.buttons, PAD_B)) {
        sound_se_play(SE_TOOLKIT_CANCEL);
        toolkit_set_selecting2();
        toolkit_state.flags |= TOOLKIT_QUESTION;
        editor->flags |= EMBLEM_MAKER_CHANGED;
        toolkit_state.yes = 0;
        toolkit_state.tool = TOOL_CLOSE_EDITOR;
        return;
    }

    if (PAD_BIT(pad_buttons[toolkit_state.port].repeat.buttons, PAD_LEFT) || PAD_BIT(pad_buttons[toolkit_state.port].repeat.analog, PAD_STICK_LEFT)) {
        if (toolkit_state.cursor % 3 != 0) {
            toolkit_state.cursor--;
            sound_se_play(SE_TOOLKIT_MOVE);
        }
    }
    if (PAD_BIT(pad_buttons[toolkit_state.port].repeat.buttons, PAD_RIGHT) || PAD_BIT(pad_buttons[toolkit_state.port].repeat.analog, PAD_STICK_RIGHT)) {
        if (toolkit_state.cursor % 3 < 2) {
            sound_se_play(SE_TOOLKIT_MOVE);
            toolkit_state.cursor++;
        }
    }
    if (PAD_BIT(pad_buttons[toolkit_state.port].repeat.buttons, PAD_UP) || PAD_BIT(pad_buttons[toolkit_state.port].repeat.analog, PAD_STICK_UP)) {
        if (toolkit_state.cursor - 3 >= 0) {
            sound_se_play(SE_TOOLKIT_MOVE);
            toolkit_state.cursor -= 3;
        }
    }
    if (PAD_BIT(pad_buttons[toolkit_state.port].repeat.buttons, PAD_DOWN) || PAD_BIT(pad_buttons[toolkit_state.port].repeat.analog, PAD_STICK_DOWN)) {
        if (toolkit_state.cursor + 3 < 18) {
            sound_se_play(SE_TOOLKIT_MOVE);
            toolkit_state.cursor += 3;
        }
    }
}

/* the YES / NO line of a question */
#if VERSION == VERSION_PAL
void toolkit_draw_yes_no(Toolkit *toolkit, f32 scale_x, f32 scale_y, s32 language);
#define DRAW_YES_NO() toolkit_draw_yes_no(&toolkit_state, 0.8f, 0.8f, main_language)
#else
#define DRAW_YES_NO()                                                                                     \
    font_printf("%s%s%s   %s%s%s\n", toolkit_state.yes ? "/bcfff200/" : "/bcffffff/",                            \
               toolkit_question_text[3][main_language], "/bcffffff/", toolkit_state.yes ? "/bcffffff/" : "/bcfff200/", \
               toolkit_question_text[4][main_language], "/bcffffff/")
#endif

/* draws the tool box, the questions and the list of samples; time runs from 0 to 15 and fades the tools in */
void toolkit_draw(s16 time) {
    u8 i;
    u8 j;
    s16 xoff;
    s16 yoff;
    u8 index;
    u8 *image;
    f32 pulse;
    FontDrawPacket packet;

    if (toolkit_state.mode & TOOLKIT_IN_USE) {
        toolkit_state.fade = CLAMP_LOW_FIRST(toolkit_state.fade - 1, 0, 10);
    } else {
        toolkit_state.fade = CLAMP_LOW_FIRST(toolkit_state.fade + 1, 0, 10);
    }

    packet = sprite_default_packet;
    packet.image = BMP_EMB_WAKU_01;
    packet.x = 24.0f;
    packet.y = 86.0f;
    packet.z = 100.0f;
    packet.flags = SPRITE_TOP_LEFT;
    SprToBuf(&packet);
    for (i = 0; i < 6; i++) {
        packet = sprite_default_packet;
        packet.image = BMP_EMB_WAKU_02;
        packet.x = 24.0f;
        packet.y = i * 46 + 113;
        packet.z = 100.0f;
        packet.flags = SPRITE_TOP_LEFT;
        SprToBuf(&packet);
    }
    packet = sprite_default_packet;
    packet.image = BMP_EMB_WAKU_03;
    packet.x = 24.0f;
    packet.y = 385.0f;
    packet.z = 100.0f;
    packet.flags = SPRITE_TOP_LEFT;
    SprToBuf(&packet);
    packet = sprite_default_packet;
    packet.image = BMP_EMB_WAKU_LINE_01;
    packet.x = 170.0f;
    packet.y = 104.0f;
    packet.z = 100.0f;
    packet.flags = SPRITE_TOP_LEFT;
    SprToBuf(&packet);
    packet = sprite_default_packet;
    packet.image = BMP_EMB_COMMAND;
    packet.x = 40.0f;
    packet.y = 96.0f;
    packet.z = 90.0f;
    packet.flags = SPRITE_TOP_LEFT;
    SprToBuf(&packet);

    /* the frame around the tool under the cursor */
    xoff = toolkit_state.cursor % 3 * 48;
    yoff = toolkit_state.cursor / 3 * 46;
    packet = sprite_default_packet;
    packet.image = BMP_EMB_SELECTOR;
    packet.x = xoff + 19;
    packet.y = yoff + 104;
    packet.alpha = 0.5f + toolkit_state.fade / 20.0f;
    packet.z = 90.0f;
    packet.flags = SPRITE_TOP_LEFT;
    SprToBuf(&packet);
    packet.x = xoff + 51;
    packet.y = yoff + 104;
    packet.z = 90.0f;
    packet.flags = SPRITE_FLIP_X | SPRITE_TOP_LEFT;
    SprToBuf(&packet);
    packet.x = xoff + 19;
    packet.y = yoff + 136;
    packet.z = 90.0f;
    packet.flags = SPRITE_FLIP_Y | SPRITE_TOP_LEFT;
    SprToBuf(&packet);
    packet.x = xoff + 51;
    packet.y = yoff + 136;
    packet.z = 90.0f;
    packet.flags |= SPRITE_FLIP_X;
    SprToBuf(&packet);

    for (i = 0; i < 6; i++) {
        for (j = 0; j < 3; j++) {
            index = i * 3 + j;
            packet = sprite_default_packet;
            packet.image = toolkit_tools[index].image;
            packet.x = j * 48 + 49;
            packet.y = i * 46 + 134;
            packet.z = 60.0f;
            if (toolkit_state.cursor == index) {
                toolkit_tools[index].fade = CLAMP_LOW_FIRST(toolkit_tools[index].fade + 4, 0, 40);
            } else {
                toolkit_tools[index].fade = CLAMP_LOW_FIRST(toolkit_tools[index].fade - 1, 0, 40);
            }
            packet.alpha = 0.5f + toolkit_tools[index].fade / 80.0f;
            packet.color.r = 255;
            packet.color.g = 255;
            packet.color.b = 255;
            packet.color.a = 255;
            packet.flags = SPRITE_CENTER;
            SprToBuf(&packet);

            packet = sprite_default_packet;
            packet.image = toolkit_tools[index].image_lit;
            packet.x = j * 48 + 49;
            packet.y = i * 46 + 134;
            packet.z = 80.0f;
            if (time > 15) {
                if (toolkit_state.cursor == index) {
                    toolkit_tools[index].fade = CLAMP_LOW_FIRST(toolkit_tools[index].fade + 4, 0, 40);
                } else {
                    toolkit_tools[index].fade = CLAMP_LOW_FIRST(toolkit_tools[index].fade - 1, 0, 40);
                }
                packet.alpha = 0.5f + toolkit_tools[index].fade / 80.0f;
            } else {
                if (toolkit_state.cursor == i * 3 + j) {
                    packet.alpha = time / 15.0f;
                } else {
                    packet.alpha = time / 30.0f;
                }
            }
            packet.color.r = 0;
            packet.color.g = 255;
            packet.color.b = 255;
            packet.color.a = 255;
            packet.flags = SPRITE_CENTER;
            SprToBuf(&packet);
        }
    }

    /* the name of the tool */
    font_reset();
    font_enable_flags(FONT_PROPORTIONAL);
    font_set_align(TEXT_CENTER);
    font_set_pos(320.0f, 372.0f);
    if (toolkit_get_tool() == TOOL_SAVE_EMBLEM || toolkit_get_tool() == TOOL_LOAD_EMBLEM || toolkit_get_tool() == TOOL_LOAD_SAMPLE ||
        BIT_TEST_MSB(emblem_maker_get_editor()->flags, 6)) {
        font_set_z(30.0f);
    } else {
        font_set_z(0.1f);
    }
    if (main_language != LANGUAGE_JAPANESE) {
        font_set_space_scale(0.5f);
        font_set_scale(0.6f, 0.6f);
        font_set_pos(320.0f, 375.0f);
    } else {
        font_set_scale(0.75f, 0.75f);
    }
    font_printf("%s\n", toolkit_tool_names[toolkit_state.cursor][main_language]);

    /* "Is it OK to quit?" */
    if (toolkit_get_tool() == TOOL_CLOSE_EDITOR) {
        packet = sprite_default_packet;
        packet.image = BMP_COM_WAKU;
        packet.x = 320.0f;
        packet.y = 248.0f;
        packet.z = 20.0f;
        packet.alpha = 1.0f;
        packet.flags = SPRITE_CENTER;
        sprite_draw_nine_slice_tiled(&packet, 7, 7, 360, 68);
        font_reset();
        font_set_scale(0.8f, 0.8f);
#if VERSION == VERSION_PAL
        if (main_language == LANGUAGE_ITALIAN) {
            font_set_pos(330.0f, 240.0f);
        } else {
            font_set_pos(320.0f, 240.0f);
        }
#else
        font_set_pos(320.0f, 240.0f);
#endif
        font_set_align(TEXT_CENTER | TEXT_MIDDLE);
        font_enable_flags(FONT_PROPORTIONAL);
        if (main_language != LANGUAGE_JAPANESE) {
            font_set_space_scale(0.5f);
        }
        font_printf("%s\n", toolkit_question_text[0][main_language]);
        DRAW_YES_NO();
    }

    /* "OK to erase the emblem?" */
    if (toolkit_get_tool() == TOOL_CLEAR) {
        packet = sprite_default_packet;
        packet.image = BMP_COM_WAKU;
        packet.x = 320.0f;
        packet.y = 248.0f;
        packet.z = 20.0f;
        packet.alpha = 1.0f;
        packet.flags = SPRITE_CENTER;
        sprite_draw_nine_slice_tiled(&packet, 7, 7, 400, 68);
        font_reset();
        font_set_scale(0.8f, 0.8f);
        font_set_pos(320.0f, 240.0f);
#if VERSION == VERSION_PAL
        font_set_align(TEXT_CENTER | TEXT_MIDDLE);
#endif
        font_enable_flags(FONT_PROPORTIONAL);
        if (main_language != LANGUAGE_JAPANESE) {
            font_set_space_scale(0.5f);
        }
#if VERSION != VERSION_PAL
        font_set_align(TEXT_CENTER | TEXT_MIDDLE);
#endif
        font_printf("%s\n", toolkit_question_text[1][main_language]);
        DRAW_YES_NO();
    }

    if (toolkit_get_tool() == TOOL_LOAD_EMBLEM || toolkit_get_tool() == TOOL_SAVE_EMBLEM) {
        if (toolkit_memcard_idle[0] || emb_memcard_done != 0) {
            emblem_maker_memcard_visible = 0;
        } else {
            emblem_maker_memcard_visible = 1;
        }
    } else {
        emblem_maker_memcard_visible = 0;
    }

    /* the list of samples */
    if (toolkit_get_tool() == TOOL_LOAD_SAMPLE) {
        packet = sprite_default_packet;
        packet.image = BMP_COM_WAKU;
        packet.x = 320.0f;
        packet.y = 240.0f;
        packet.z = 25.0f;
        packet.flags = SPRITE_CENTER;
        sprite_draw_nine_slice_tiled(&packet, 7, 7, 429, 340);
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 5; j++) {
                image = emblem_maker_get_sample(toolkit_state.sample_top + i * 5 + j);
                if (image) {
                    packet = sprite_default_packet;
                    packet.x = j * 75 + 139;
                    packet.y = i * 72 + 100;
                    packet.scale_y = 1.02f;
                    if (screen_is_wide()) {
                        packet.scale_x = 1.01f;
                    } else {
                        packet.scale_x = 1.02f;
                    }
                    packet.z = 20.0f;
                    packet.flags = SPRITE_TOP_LEFT;
                    sprite_add_pixels(&packet, 5, 64, 64, image);
                }
            }
        }
        xoff = toolkit_state.sample_col * 75;
        yoff = toolkit_state.sample_row * 72;
        packet = sprite_default_packet;
        packet.image = BMP_EMB_SELECTOR;
        packet.x = xoff + 125;
        packet.y = yoff + 86;
        packet.z = 20.0f;
        packet.flags = SPRITE_TOP_LEFT;
        SprToBuf(&packet);
        packet.x = xoff + 188;
        packet.y = yoff + 86;
        packet.z = 20.0f;
        packet.flags = SPRITE_FLIP_X | SPRITE_TOP_LEFT;
        SprToBuf(&packet);
        packet.x = xoff + 125;
        packet.y = yoff + 151;
        packet.z = 20.0f;
        packet.flags = SPRITE_FLIP_Y | SPRITE_TOP_LEFT;
        SprToBuf(&packet);
        packet.x = xoff + 188;
        packet.y = yoff + 151;
        packet.z = 20.0f;
        packet.flags |= SPRITE_FLIP_X;
        SprToBuf(&packet);

        /* the arrows for more rows above and below */
        if (toolkit_state.sample_top - 5 >= 0) {
            pulse = 0.4f * mathutil_sin(32768.0f * (toolkit_state.arrow_up / 10.0f));
            packet = sprite_default_packet;
            packet.scale_y = packet.scale_x = 1.0f + pulse;
            packet.alpha = 1.0f - pulse;
            packet.image = BMP_GAR_ARROW_B;
            packet.x = 320.0f;
            packet.y = 81.0f;
            packet.z = 20.0f;
            packet.rotation_z = -0x4000;
            packet.flags = SPRITE_CENTER;
            SprToBuf(&packet);
            if (toolkit_state.arrow_up < 10) {
                toolkit_state.arrow_up++;
            }
        }
        if (toolkit_state.sample_top + 20 < emblem_maker_get_sample_count()) {
            pulse = 0.4f * mathutil_sin(32768.0f * (toolkit_state.arrow_down / 10.0f));
            packet = sprite_default_packet;
            packet.scale_y = packet.scale_x = 1.0f + pulse;
            packet.alpha = 1.0f - pulse;
            packet.image = BMP_GAR_ARROW_B;
            packet.x = 320.0f;
            packet.y = 399.0f;
            packet.z = 20.0f;
            packet.rotation_z = 0x4000;
            packet.flags = SPRITE_CENTER;
            SprToBuf(&packet);
            if (toolkit_state.arrow_down < 10) {
                toolkit_state.arrow_down++;
            }
        }

        /* "Load a sample?" */
        if (BIT_TEST_MSB(toolkit_state.flags, 1)) {
            packet = sprite_default_packet;
            packet.image = BMP_COM_WAKU;
            packet.x = 320.0f;
            packet.y = 248.0f;
            packet.z = 18.0f;
            packet.alpha = 1.0f;
            packet.flags = SPRITE_CENTER;
            sprite_draw_nine_slice_tiled(&packet, 7, 7, 360, 68);
            font_reset();
            font_set_scale(0.8f, 0.8f);
            font_set_pos(320.0f, 240.0f);
            font_set_z(12.0f);
            font_set_align(TEXT_CENTER | TEXT_MIDDLE);
            font_enable_flags(FONT_PROPORTIONAL);
            if (main_language != LANGUAGE_JAPANESE) {
                font_set_space_scale(0.5f);
#if VERSION == VERSION_PAL
                if (main_language == LANGUAGE_FRENCH) {
                    font_set_pos(320.0f, 232.0f);
                    font_set_scale(0.65f, 0.65f);
                }
#endif
            }
            font_printf("%s\n", toolkit_question_text[2][main_language]);
            DRAW_YES_NO();
        }
    }

    if (toolkit_get_tool() == TOOL_UNDO || toolkit_get_tool() == TOOL_REDO) {
        emblem_maker_draw_undo(time);
    }
}

void toolkit_exit(void) {
    alloc_free_to_heap(__OSCurrHeap, toolkit_work_canvas, "toolkit.c", VERSION_SELECT(0x294, 0x297, 0x294));
}

u8 toolkit_get_tool(void) {
    return toolkit_state.tool;
}

void toolkit_set_selecting(void) {
    toolkit_state.mode = TOOLKIT_SELECTING;
}

void toolkit_set_tool_in_use(void) {
    toolkit_state.mode = TOOLKIT_IN_USE;
}

void toolkit_set_selecting2(void) {
    toolkit_state.mode = TOOLKIT_TOOL_DONE;
}

u8 toolkit_is_selecting(void) {
    return toolkit_state.mode == TOOLKIT_SELECTING || toolkit_state.mode == TOOLKIT_TOOL_DONE;
}

/* the tools, rows of toolkit_tool_funcs */

/* 0: draw */
void toolkit_use_draw(EmblemEditor *editor) {
    toolkit_draw_point(editor->canvas, editor->x, editor->y, editor->color);
}

void toolkit_cycle_pen_size(void) {
    toolkit_state.pen = (toolkit_state.pen + 1) % 5;
}

/* 1: erase */
void toolkit_use_erase(EmblemEditor *editor) {
    GXColor clear = {0, 0, 0, 0};

    toolkit_draw_point(editor->canvas, editor->x, editor->y, clear);
}

/* 10: flip */
void toolkit_use_invert(EmblemEditor *editor) {
    editor->color = color_picker_get_color();
    if ((editor->turn & 0x80000000) | (editor->turn & 0x40000000)) {
        toolkit_invert_rect_vertical(editor->canvas, 0, 0, 64, 64);
    } else if (editor->turn & 0x30000000) {
        toolkit_invert_rect_horizontal(editor->canvas, 0, 0, 64, 64);
    }
}

/* 9: rotate */
void toolkit_use_rotate(EmblemEditor *editor) {
    editor->color = color_picker_get_color();
    if (editor->turn & 0x20000000) {
        toolkit_rotate_rect_left(editor->canvas, 0, 0, 64, 64);
    } else if (editor->turn & 0x10000000) {
        toolkit_rotate_rect_right(editor->canvas, 0, 0, 64, 64);
    }
}

/* 5: rectangle */
void toolkit_use_rect(EmblemEditor *editor) {
    toolkit_draw_rect(editor->canvas, editor->start_x, editor->start_y, editor->x, editor->y, editor->color);
}

/* 8: filled rectangle */
void toolkit_use_filled_rect(EmblemEditor *editor) {
    toolkit_fill_rect(editor->canvas, editor->start_x, editor->start_y, editor->x, editor->y, editor->color);
}

/* 2: fill */
void toolkit_use_fill(EmblemEditor *editor) {
    toolkit_flood_fill(editor->canvas, editor->x, editor->y, editor->color);
}

GXColor toolkit_get_pixel(u8 *canvas, s16 x, s16 y) {
    return emblem_canvas_get_pixel(canvas, x, y);
}

/* 3: line */
void toolkit_use_line(EmblemEditor *editor) {
    toolkit_draw_line(editor->canvas, editor->start_x, editor->start_y, editor->x, editor->y, editor->color);
}

/* 4: circle */
void toolkit_use_circle(EmblemEditor *editor) {
    toolkit_draw_circle(editor->canvas, editor->start_x, editor->start_y, editor->x, editor->y, editor->color);
}

/* 7: filled circle */
void toolkit_use_filled_circle(EmblemEditor *editor) {
    toolkit_fill_circle(editor->canvas, editor->start_x, editor->start_y, editor->x, editor->y, editor->color);
}

/* 16: save the emblem */
void toolkit_use_save_emblem(EmblemEditor *editor) {
    if (toolkit_memcard_idle[0]) {
        emb_memcard_init_save();
        toolkit_memcard_idle[0] = 0;
    } else if (emb_memcard_done != 0) {
        emb_memcard_cleanup();
        toolkit_memcard_idle[0] = 1;
        toolkit_state.mode = TOOLKIT_TOOL_DONE;
        toolkit_state.tool = TOOL_DRAW;
        emb_memcard_done = 0;
    } else {
        emb_memcard_update();
    }
}

/* 15: load an emblem */
void toolkit_use_load_emblem(EmblemEditor *editor) {
    if (toolkit_memcard_idle[0]) {
        mem_util_copy(toolkit_work_canvas, editor->canvas, 0x2000);
        emb_memcard_init_load();
        toolkit_memcard_idle[0] = 0;
    } else if (emb_memcard_done != 0) {
        emb_memcard_cleanup();
        toolkit_memcard_idle[0] = 1;
        toolkit_state.mode = TOOLKIT_TOOL_DONE;
        toolkit_state.tool = TOOL_DRAW;
        emb_memcard_done = 0;
        if (memcmp(toolkit_work_canvas, editor->canvas, 0x2000) != 0) {
            emblem_maker_push_undo();
        }
    } else {
        emb_memcard_update();
    }
}

/* 6: zoom */
void toolkit_use_zoom(EmblemEditor *editor) {
    customize_editor_cycle_zoom();
}

/* 13: undo */
void toolkit_use_undo(EmblemEditor *editor) {
    if (PAD_BIT(pad_buttons[toolkit_state.port].repeat.buttons, PAD_A)) {
        if (!emblem_maker_is_undo_oldest()) {
            emblem_maker_undo_redo(EMBLEM_UNDO);
        }
    }
    if (PAD_BIT(pad_buttons[toolkit_state.port].pressed.buttons, PAD_B)) {
        toolkit_state.mode = TOOLKIT_TOOL_DONE;
        toolkit_state.tool = TOOL_DRAW;
    }
}

/* 14: redo */
void toolkit_use_redo(EmblemEditor *editor) {
    if (PAD_BIT(pad_buttons[toolkit_state.port].repeat.buttons, PAD_A)) {
        if (!emblem_maker_is_undo_newest()) {
            emblem_maker_undo_redo(EMBLEM_REDO);
        }
    }
    if (PAD_BIT(pad_buttons[toolkit_state.port].repeat.buttons, PAD_B)) {
        toolkit_state.mode = TOOLKIT_TOOL_DONE;
        toolkit_state.tool = TOOL_DRAW;
    }
}

/* 17: quit, after a question */
void toolkit_use_close_editor(EmblemEditor *editor) {
    if (PAD_BIT(pad_buttons[toolkit_state.port].repeat.buttons, PAD_LEFT) || PAD_BIT(pad_buttons[toolkit_state.port].repeat.analog, PAD_STICK_LEFT)) {
        if (!toolkit_state.yes) {
            sound_se_play(SE_MENU_MOVE);
        }
        toolkit_state.yes = 1;
    }
    if (PAD_BIT(pad_buttons[toolkit_state.port].repeat.buttons, PAD_RIGHT) || PAD_BIT(pad_buttons[toolkit_state.port].repeat.analog, PAD_STICK_RIGHT)) {
        if (toolkit_state.yes) {
            sound_se_play(SE_MENU_MOVE);
        }
        toolkit_state.yes = 0;
    }
    if (PAD_BIT(pad_buttons[toolkit_state.port].pressed.buttons, PAD_A) && toolkit_state.yes) {
        sound_se_play(SE_TOOLKIT_DECIDE);
        toolkit_state.mode = TOOLKIT_TOOL_DONE;
        toolkit_state.tool = TOOL_DRAW;
        emblem_maker_request_quit();
        toolkit_state.yes = 0;
    }
    if (PAD_BIT(pad_buttons[toolkit_state.port].pressed.buttons, PAD_B) || (!toolkit_state.yes && PAD_BIT(pad_buttons[toolkit_state.port].pressed.buttons, PAD_A))) {
        sound_se_play(SE_TOOLKIT_CANCEL);
        toolkit_state.mode = TOOLKIT_TOOL_DONE;
        toolkit_state.tool = TOOL_DRAW;
        toolkit_state.flags &= ~TOOLKIT_QUESTION;
    }
}

/* 12: erase the emblem, after a question */
void toolkit_use_clear(EmblemEditor *editor) {
    if (PAD_BIT(pad_buttons[toolkit_state.port].repeat.buttons, PAD_LEFT) || PAD_BIT(pad_buttons[toolkit_state.port].repeat.analog, PAD_STICK_LEFT)) {
        if (!toolkit_state.yes) {
            sound_se_play(SE_MENU_MOVE);
        }
        toolkit_state.yes = 1;
    }
    if (PAD_BIT(pad_buttons[toolkit_state.port].repeat.buttons, PAD_RIGHT) || PAD_BIT(pad_buttons[toolkit_state.port].repeat.analog, PAD_STICK_RIGHT)) {
        if (toolkit_state.yes) {
            sound_se_play(SE_MENU_MOVE);
        }
        toolkit_state.yes = 0;
    }
    if (PAD_BIT(pad_buttons[toolkit_state.port].pressed.buttons, PAD_A) && toolkit_state.yes) {
        GXColor clear = {0, 0, 0, 0};

        sound_se_play(SE_TOOLKIT_DECIDE);
        toolkit_state.mode = TOOLKIT_TOOL_DONE;
        toolkit_state.tool = TOOL_DRAW;
        emblem_canvas_fill_rect(emblem_maker_get_canvas(), 0, 0, 64, 64, clear);
        toolkit_state.yes = 0;
        emblem_maker_push_undo();
    }
    if (PAD_BIT(pad_buttons[toolkit_state.port].pressed.buttons, PAD_B) || (!toolkit_state.yes && PAD_BIT(pad_buttons[toolkit_state.port].pressed.buttons, PAD_A))) {
        sound_se_play(SE_TOOLKIT_CANCEL);
        toolkit_state.mode = TOOLKIT_TOOL_DONE;
        toolkit_state.tool = TOOL_DRAW;
    }
}

/* the question of the sample list is open */
#define SAMPLE_QUESTION() BIT_TEST_MSB(toolkit_state.flags, 1)

/* 11: load a sample, after a question */
void toolkit_use_load_sample(EmblemEditor *editor) {
    u8 *canvas;
    u8 *sample;

    if (PAD_BIT(pad_buttons[toolkit_state.port].repeat.buttons, PAD_LEFT) || PAD_BIT(pad_buttons[toolkit_state.port].repeat.analog, PAD_STICK_LEFT)) {
        if (SAMPLE_QUESTION()) {
            if (!toolkit_state.yes) {
                sound_se_play(SE_MENU_MOVE);
            }
            toolkit_state.yes = 1;
        } else if (toolkit_state.sample_col != 0) {
            sound_se_play(SE_TOOLKIT_MOVE);
            toolkit_state.sample_col--;
        }
    }
    if (PAD_BIT(pad_buttons[toolkit_state.port].repeat.buttons, PAD_RIGHT) || PAD_BIT(pad_buttons[toolkit_state.port].repeat.analog, PAD_STICK_RIGHT)) {
        if (SAMPLE_QUESTION()) {
            if (toolkit_state.yes) {
                sound_se_play(SE_MENU_MOVE);
            }
            toolkit_state.yes = 0;
        } else if (toolkit_state.sample_col < 4) {
            if (toolkit_state.sample_top + toolkit_state.sample_row * 5 + toolkit_state.sample_col + 1 < emblem_maker_get_sample_count()) {
                sound_se_play(SE_TOOLKIT_MOVE);
                toolkit_state.sample_col++;
            }
        }
    }
    if (PAD_BIT(pad_buttons[toolkit_state.port].repeat.buttons, PAD_UP) || PAD_BIT(pad_buttons[toolkit_state.port].repeat.analog, PAD_STICK_UP)) {
        if (!SAMPLE_QUESTION()) {
            if (toolkit_state.sample_row != 0) {
                sound_se_play(SE_TOOLKIT_MOVE);
                toolkit_state.sample_row--;
            } else if (toolkit_state.sample_top - 5 >= 0) {
                sound_se_play(SE_TOOLKIT_MOVE);
                toolkit_state.arrow_down = 10;
                toolkit_state.arrow_up = 0;
                toolkit_state.sample_top -= 5;
            }
        }
    }
    if (PAD_BIT(pad_buttons[toolkit_state.port].repeat.buttons, PAD_DOWN) || PAD_BIT(pad_buttons[toolkit_state.port].repeat.analog, PAD_STICK_DOWN)) {
        if (!SAMPLE_QUESTION()) {
            if (toolkit_state.sample_top + 20 < emblem_maker_get_sample_count()) {
                if (toolkit_state.sample_row < 3) {
                    sound_se_play(SE_TOOLKIT_MOVE);
                    toolkit_state.sample_row++;
                } else {
                    sound_se_play(SE_TOOLKIT_MOVE);
                    toolkit_state.arrow_up = 10;
                    toolkit_state.arrow_down = 0;
                    toolkit_state.sample_top += 5;
                    if (toolkit_state.sample_col + toolkit_state.sample_row * 5 + toolkit_state.sample_top >= emblem_maker_get_sample_count()) {
                        toolkit_state.sample_row--;
                    }
                }
            } else if (toolkit_state.sample_row < 3) {
                if (toolkit_state.sample_col + (toolkit_state.sample_row + 1) * 5 + toolkit_state.sample_top < emblem_maker_get_sample_count()) {
                    sound_se_play(SE_TOOLKIT_MOVE);
                    toolkit_state.sample_row++;
                }
            }
        }
    }
    if (PAD_BIT(pad_buttons[toolkit_state.port].pressed.buttons, PAD_A)) {
        canvas = emblem_maker_get_canvas();
        sample = emblem_maker_get_sample(toolkit_state.sample_top + toolkit_state.sample_col + toolkit_state.sample_row * 5);
        if (!SAMPLE_QUESTION()) {
            toolkit_state.flags |= TOOLKIT_QUESTION;
        } else if (toolkit_state.yes) {
            if (sample) {
                mem_util_copy(canvas, sample, 0x2000);
            } else {
                mem_util_set(canvas, 0, 1);
            }
            toolkit_state.flags &= ~TOOLKIT_QUESTION;
            toolkit_state.mode = TOOLKIT_TOOL_DONE;
            toolkit_state.tool = TOOL_DRAW;
            toolkit_state.yes = 0;
            emblem_maker_push_undo();
            sound_se_play(SE_TOOLKIT_DECIDE);
        } else {
            toolkit_state.flags &= ~TOOLKIT_QUESTION;
            toolkit_state.yes = 0;
        }
    }
    if (PAD_BIT(pad_buttons[toolkit_state.port].pressed.buttons, PAD_B)) {
        if (SAMPLE_QUESTION()) {
            toolkit_state.flags &= ~TOOLKIT_QUESTION;
            toolkit_state.yes = 0;
        } else {
            toolkit_state.yes = 0;
            sound_se_play(SE_TOOLKIT_CANCEL);
            toolkit_state.mode = TOOLKIT_TOOL_DONE;
            toolkit_state.tool = TOOL_DRAW;
        }
    }
}

/* draws the pen, a square of 1 to 9 pixels around (x, y) */
void toolkit_draw_point(u8 *canvas, s16 x, s16 y, GXColor color) {
    u16 size;
    s32 half;
    s16 i;

    size = toolkit_state.pen * 2 + 1;
    half = size;
    half /= 2;
    for (i = -half; i <= half; i++) {
        emblem_canvas_draw_hline_clipped(canvas, x - half, y + i, size, color);
    }
}

/* orders two corners: (x0, y0) becomes the upper left one.
 * F-Zero AX (GFZJ8P Rev C, customize module) has it as a function of its own, 0x900128E8, with the same four callers. */
static inline void order_corners(s16 *x0, s16 *y0, s16 *x1, s16 *y1) {
    s16 swap_coord;

    if (*x0 > *x1) {
        swap_coord = *x0;
        *x0 = *x1;
        *x1 = swap_coord;
    }
    if (*y0 > *y1) {
        swap_coord = *y0;
        *y0 = *y1;
        *y1 = swap_coord;
    }
}

/* draws a rectangle with the pen */
void toolkit_draw_rect(u8 *canvas, s16 x0, s16 y0, s16 x1, s16 y1, GXColor color) {
    order_corners(&x0, &y0, &x1, &y1);
    toolkit_draw_line(canvas, x0, y0, x1, y0, color);
    toolkit_draw_line(canvas, x0, y1, x1, y1, color);
    toolkit_draw_line(canvas, x0, y0, x0, y1, color);
    toolkit_draw_line(canvas, x1, y0, x1, y1, color);
}

/* fills a rectangle, line by line with the pen */
void toolkit_fill_rect(u8 *canvas, s16 x0, s16 y0, s16 x1, s16 y1, GXColor color) {
    s16 height;
    s16 i;

    order_corners(&x0, &y0, &x1, &y1);
    height = y1 - y0;
    for (i = 0; i <= height; i++) {
        toolkit_draw_line(canvas, x0, y0 + i, x1, y0 + i, color);
    }
}

/* flips a rectangle upside down: swaps its rows in pairs, from the outside in */
void toolkit_invert_rect_vertical(u8 *canvas, s16 left, s16 top, s16 right, s16 bottom) {
    s16 i;
    s16 half;

    half = (bottom - top) / 2;
    for (i = 0; i < half; i++) {
        emblem_canvas_swap_hline(canvas, left, top + i, right - left, left, bottom - i - 1);
    }
}

/* flips a rectangle left to right */
void toolkit_invert_rect_horizontal(u8 *canvas, s16 left, s16 top, s16 right, s16 bottom) {
    s16 y;
    s16 x;
    s16 half;

    half = (right - left) / 2;
    for (y = top; y < bottom; y++) {
        for (x = left; x < half; x++) {
            emblem_canvas_swap_pixels(canvas, x, y, right - left - x - 1, y);
        }
    }
}

/* copies a rectangle's worth of pixels from the corner of src to the corner of dst.
 * F-Zero AX (GFZJ8P Rev C, customize module) ends both rotations with a call of such a function, 0x90013AE0.
 * REVIEW NOTE: its GX body is inferred from the two inlined copies; AX's also takes an offset into src, and falls
 * back to another canvas where GX tests dst. */
static inline void canvas_copy(u8 *dst, s16 left, s16 top, s16 right, s16 bottom, u8 *src) {
    s16 y;
    s16 x;
    s16 height = bottom - top;
    s16 width = right - left;

    if (dst) {
        for (y = 0; y < height; y++) {
            for (x = 0; x < width; x++) {
                emblem_canvas_set_pixel(dst, x, y, emblem_canvas_get_pixel(src, x, y));
            }
        }
    }
}

/* rotates a rectangle to the left, through the second canvas */
void toolkit_rotate_rect_left(u8 *canvas, s16 left, s16 top, s16 right, s16 bottom) {
    s16 y;
    s16 x;

    for (y = top; y < bottom; y++) {
        for (x = left; x < right; x++) {
            emblem_canvas_set_pixel(toolkit_work_canvas, y, bottom - 1 - x, emblem_canvas_get_pixel(canvas, x, y));
        }
    }
    canvas_copy(canvas, left, top, right, bottom, toolkit_work_canvas);
}

/* rotates a rectangle to the right, through the second canvas */
void toolkit_rotate_rect_right(u8 *canvas, s16 left, s16 top, s16 right, s16 bottom) {
    s16 y;
    s16 x;

    for (y = top; y < bottom; y++) {
        for (x = left; x < right; x++) {
            emblem_canvas_set_pixel(toolkit_work_canvas, right - 1 - y, x, emblem_canvas_get_pixel(canvas, x, y));
        }
    }
    canvas_copy(canvas, left, top, right, bottom, toolkit_work_canvas);
}

#define SAME_COLOR(p, q) ((p).r == (q).r && (p).g == (q).g && (p).b == (q).b && (p).a == (q).a)

/* scanline flood fill of the area that has the colour of the pixel at (x, y) */
void toolkit_flood_fill(u8 *canvas, s16 x, s16 y, GXColor color) {
    s16 queue_x[0x1000];
    s16 queue_y[0x1000];
    GXColor pixel;
    GXColor target;
    s16 left;
    s16 right;
    s16 head = 0;
    s16 tail = 1;

    target = emblem_canvas_get_pixel(canvas, x, y);
    mem_util_set(queue_x, 0xFF, sizeof(queue_x));
    mem_util_set(queue_y, 0xFF, sizeof(queue_y));
    queue_x[0] = x;
    queue_y[0] = y;
    if (target.r >> 3 == color.r >> 3 && target.g >> 3 == color.g >> 3 && target.b >> 3 == color.b >> 3 &&
        target.a == color.a) {
        return;
    }

    while (head != tail) {
        for (x = queue_x[head]; x >= 0; x--) {
            pixel = emblem_canvas_get_pixel(canvas, x, queue_y[head]);
            if (!SAME_COLOR(pixel, target)) {
                left = x + 1;
                break;
            }
        }
        if (x == -1) {
            left = 1;
        }
        for (x = queue_x[head] + 1; x < 63; x++) {
            pixel = emblem_canvas_get_pixel(canvas, x, queue_y[head]);
            if (!SAME_COLOR(pixel, target)) {
                right = x;
                break;
            }
        }
        if (x == 63) {
            right = 63;
        }
        emblem_canvas_draw_hline_clipped(canvas, left, queue_y[head], right - left, color);

        for (x = left; x < right; x++) {
            if (queue_y[head] - 1 < 1) {
                break;
            }
            pixel = emblem_canvas_get_pixel(canvas, x, queue_y[head] - 1);
            if (SAME_COLOR(pixel, target)) {
                queue_x[tail] = x;
                queue_y[tail] = queue_y[head] - 1;
                tail = (tail + 1) % 0x1000;
            }
        }
        for (x = left; x < right; x++) {
            if (queue_y[head] + 1 >= 63) {
                break;
            }
            pixel = emblem_canvas_get_pixel(canvas, x, queue_y[head] + 1);
            if (SAME_COLOR(pixel, target)) {
                queue_x[tail] = x;
                queue_y[tail] = queue_y[head] + 1;
                tail = (tail + 1) % 0x1000;
            }
        }
        head = (head + 1) % 0x1000;
    }
}

/* draws a line with the pen */
void toolkit_draw_line(u8 *canvas, s16 x0, s16 y0, s16 x1, s16 y1, GXColor color) {
    s16 start;
    s16 end;
    s16 i;
    f32 slope;
    f32 error;

    if (x1 == x0) {
        if (y1 > y0) {
            start = y0;
            end = y1;
        } else {
            start = y1;
            end = y0;
        }
        for (i = start; i <= end; i++) {
            toolkit_draw_point(canvas, x0, i, color);
        }
    } else if (y1 == y0) {
        if (x1 > x0) {
            start = x0;
            end = x1;
        } else {
            start = x1;
            end = x0;
        }
        for (i = start; i <= end; i++) {
            toolkit_draw_point(canvas, i, y0, color);
        }
    } else {
        slope = (f32)(y1 - y0) / (x1 - x0);
        error = 0.0f;
        toolkit_draw_point(canvas, x0, y0, color);
        if (slope < 0.0f) {
            if (x0 > x1) {
                s16 swap_coord = x0;
                x0 = x1;
                x1 = swap_coord;
                swap_coord = y0;
                y0 = y1;
                y1 = swap_coord;
            }
            while (x0 < x1) {
                if (slope > -1.0f) {
                    toolkit_draw_point(canvas, x0, y0, color);
                }
                error -= slope;
                x0++;
                while (error > 0.5) {
                    error -= 1.0f;
                    y0--;
                    toolkit_draw_point(canvas, x0, y0, color);
                }
            }
        } else {
            order_corners(&x0, &y0, &x1, &y1);
            while (x0 < x1) {
                if (slope < 1.0f) {
                    toolkit_draw_point(canvas, x0, y0, color);
                }
                error += slope;
                x0++;
                while (error > 0.5) {
                    error -= 1.0f;
                    y0++;
                    toolkit_draw_point(canvas, x0, y0, color);
                }
            }
        }
    }
}

/* draws a circle with the pen: centre (x0, y0), through (x1, y1) */
void toolkit_draw_circle(u8 *canvas, s16 center_x, s16 center_y, s16 edge_x, s16 edge_y, GXColor color) {
    s32 dx = edge_x - center_x;
    s32 dy = edge_y - center_y;
    s16 radius;
    f32 scale;
    f32 k;
    s16 x;
    s16 y;
    s16 y_step_error;
    s16 x_step_error;

    radius = MAX(PPC_ABS(dx), PPC_ABS(dy));
    k = mathutil_rsqrt_and_sqrt(1.0f, &scale);
    x = radius * k;
    y_step_error = 2.0f + (1.0f + -2.0f * scale * radius);
    x_step_error = 1.0f + (2.0f + -4.0f * scale * radius);
    y = 0;
    while (x >= 0) {
        toolkit_draw_point(canvas, center_x + x, center_y + y, color);
        toolkit_draw_point(canvas, center_x - x, center_y + y, color);
        toolkit_draw_point(canvas, center_x + x, center_y - y, color);
        toolkit_draw_point(canvas, center_x - x, center_y - y, color);
        if (y_step_error < 0) {
            y++;
            y_step_error = y_step_error + (2.0f + 4.0f * y);
            x_step_error = x_step_error + 4.0f * y;
        } else if (x_step_error >= 0) {
            x--;
            y_step_error = y_step_error - 4.0f * x;
            x_step_error = x_step_error - (4.0f * x - 2.0f);
        } else {
            y++;
            x--;
            y_step_error = y_step_error + (2.0f + (4.0f * y - 4.0f * x));
            x_step_error = x_step_error + (2.0f + (4.0f * y - 4.0f * x));
        }
    }
}

/* fills a circle with the pen: centre (x0, y0), through (x1, y1) */
void toolkit_fill_circle(u8 *canvas, s16 center_x, s16 center_y, s16 edge_x, s16 edge_y, GXColor color) {
    s32 dx = edge_x - center_x;
    s32 dy = edge_y - center_y;
    s16 radius;
    f32 scale;
    f32 k;
    s16 x;
    s16 y;
    s16 y_step_error;
    s16 x_step_error;

    radius = MAX(PPC_ABS(dx), PPC_ABS(dy));
    k = mathutil_rsqrt_and_sqrt(1.0f, &scale);
    x = radius * k;
    y_step_error = 2.0f + (1.0f + -2.0f * scale * radius);
    x_step_error = 1.0f + (2.0f + -4.0f * scale * radius);
    y = 0;
    while (x >= 0) {
        toolkit_draw_line(canvas, center_x - x, center_y - y, center_x + x, center_y - y, color);
        toolkit_draw_line(canvas, center_x - x, center_y + y, center_x + x, center_y + y, color);
        if (y_step_error < 0) {
            y++;
            y_step_error = y_step_error + (2.0f + 4.0f * y);
            x_step_error = x_step_error + 4.0f * y;
        } else if (x_step_error >= 0) {
            x--;
            y_step_error = y_step_error - 4.0f * x;
            x_step_error = x_step_error - (4.0f * x - 2.0f);
        } else {
            y++;
            x--;
            y_step_error = y_step_error + (2.0f + (4.0f * y - 4.0f * x));
            x_step_error = x_step_error + (2.0f + (4.0f * y - 4.0f * x));
        }
    }
}

#if VERSION == VERSION_PAL
/* GFZP01 only: the yes/no line of a question, which GFZE01 prints in place in toolkit_draw */
void toolkit_draw_yes_no(Toolkit *toolkit, f32 scale_x, f32 scale_y, s32 language) {
    if (language != LANGUAGE_JAPANESE) {
        font_set_pos(320.0f, 260.0f);
    }
    font_set_align(TEXT_CENTER | TEXT_MIDDLE);
    font_set_scale(scale_x, scale_y);
    font_printf("%s%s%s   %s%s%s\n", toolkit->yes ? "/bcfff200/" : "/bcffffff/", toolkit_question_text[3][main_language],
               "/bcffffff/", toolkit->yes ? "/bcffffff/" : "/bcfff200/", toolkit_question_text[4][main_language],
               "/bcffffff/");
}
#endif
