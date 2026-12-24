/* Built with -fp_contract off (TU-wide build setting, MWCC's default; SMB1's game code from the same engine builds this way). */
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
#define TOOLKIT_IMAGE(id) ((id) - 1)
#define TOOLKIT_TEXT(usa, jpn) jpn
#else
#define TOOLKIT_IMAGE(id) (id)
#define TOOLKIT_TEXT(usa, jpn) usa
#endif

#if VERSION == VERSION_PAL
#define TOOLKIT_EURO(de, fr, es, it) de, fr, es, it
#else
#define TOOLKIT_EURO(de, fr, es, it) "", "", "", ""
#endif

/* the tool box (toolkit_state) */
typedef struct Toolkit {
    u8 port;
    u8 pad_1[3];
    u32 mode;  /* 0x80000000 or 0x40000000: choosing a tool; 0x20000000: a tool is in use */
    u32 flags; /* 0x40000000: a question is open */
    u8 pen;    /* pen size, 0 to 4: 1 to 9 pixels */
    u8 cleared_byte;
    u8 tool;   /* tool in use */
    u8 cursor; /* tool under the cursor */
    u8 yes;    /* the question's cursor is on YES */
    u8 pad_11;
    s16 sample_top; /* first sample shown; the list shows four rows of five */
    u8 sample_col;
    u8 sample_row;
    s16 fade;
    s16 arrow_up; /* runs to 10 after the list scrolls */
    s16 arrow_down;
} Toolkit;

/* one tool of the tool box */
typedef struct Tool {
    u16 id;
    u32 image;
    u32 image_lit;
    u16 fade;
} Tool;


extern GamePad pad_buttons[4];
#include "game/game_main.h"
#include "rel/main_rel/screen.h"
#include "rel/main_rel/sprite_api.h"
extern s32 emblem_maker_memcard_visible;
extern s32 emb_memcard_done;

extern s32 sprite_add_pixels(const FontDrawPacket *packet, u32 format, u16 width, u16 height, void *pixels);
extern f32 mathutil_sin(s32 angle);
extern f32 mathutil_rsqrt_and_sqrt(f32 x, f32 *root);
extern void emb_memcard_init_save(void);
extern void emb_memcard_init_load(void);
extern void emb_memcard_update(void);
extern void emb_memcard_cleanup(void);
extern void emblem_maker_request_quit(void);
extern u8 *emblem_maker_get_canvas(void);
extern u8 *emblem_maker_get_sample(u8 index);
extern u8 emblem_maker_get_sample_count(void);
extern void emblem_maker_undo_redo(u32 flags);
extern u8 emblem_maker_is_undo_oldest(void);
extern u8 emblem_maker_is_undo_newest(void);
extern void emblem_maker_push_undo(void);
extern void emblem_maker_draw_undo(s16 time);
extern void emblem_canvas_draw_hline_clipped(u8 *canvas, s16 x, s16 y, s16 n, GXColor color);
extern void emblem_canvas_set_pixel(u8 *canvas, s16 x, s16 y, GXColor color);
extern GXColor emblem_canvas_get_pixel(u8 *canvas, s16 x, s16 y);
extern void emblem_canvas_swap_pixels(u8 *canvas, s16 x0, s16 y0, s16 x1, s16 y1);
extern void emblem_canvas_swap_hline(u8 *canvas, s16 x0, s16 y0, u16 n, s16 x1, s16 y1);
extern void emblem_canvas_fill_rect(u8 *canvas, s16 y0, s16 x0, s16 y1, s16 x1, GXColor color);
extern void customize_editor_open(void);
extern void customize_editor_open_wait_press(void);
extern void customize_editor_cycle_zoom(void);
extern GXColor color_picker_get_color(void);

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
void toolkit_draw_circle(u8 *canvas, s16 x0, s16 y0, s16 x1, s16 y1, GXColor color);
void toolkit_fill_circle(u8 *canvas, s16 x0, s16 y0, s16 x1, s16 y1, GXColor color);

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
    {0, TOOLKIT_IMAGE(0x8629), TOOLKIT_IMAGE(0x8617), 0},
    {1, TOOLKIT_IMAGE(0x8624), TOOLKIT_IMAGE(0x8612), 0},
    {2, TOOLKIT_IMAGE(0x8628), TOOLKIT_IMAGE(0x8616), 0},
    {3, TOOLKIT_IMAGE(0x8625), TOOLKIT_IMAGE(0x8613), 0},
    {4, TOOLKIT_IMAGE(0x8620), TOOLKIT_IMAGE(0x860E), 0},
    {5, TOOLKIT_IMAGE(0x8631), TOOLKIT_IMAGE(0x861D), 0},
    {6, TOOLKIT_IMAGE(0x8627), TOOLKIT_IMAGE(0x8615), 0},
    {7, TOOLKIT_IMAGE(0x8621), TOOLKIT_IMAGE(0x860F), 0},
    {8, TOOLKIT_IMAGE(0x8632), TOOLKIT_IMAGE(0x861E), 0},
    {9, TOOLKIT_IMAGE(0x862E), TOOLKIT_IMAGE(0x861A), 0},
    {10, TOOLKIT_IMAGE(0x862D), TOOLKIT_IMAGE(0x8619), 0},
    {11, TOOLKIT_IMAGE(0x862F), TOOLKIT_IMAGE(0x861B), 0},
    {12, TOOLKIT_IMAGE(0x8622), TOOLKIT_IMAGE(0x8610), 0},
    {13, TOOLKIT_IMAGE(0x8633), TOOLKIT_IMAGE(0x861F), 0},
    {14, TOOLKIT_IMAGE(0x862C), TOOLKIT_IMAGE(0x8618), 0},
    {15, TOOLKIT_IMAGE(0x8626), TOOLKIT_IMAGE(0x8614), 0},
    {16, TOOLKIT_IMAGE(0x8630), TOOLKIT_IMAGE(0x861C), 0},
    {17, TOOLKIT_IMAGE(0x8623), TOOLKIT_IMAGE(0x8611), 0},
};

void (*toolkit_tool_funcs[18])(EmblemEditor *) = {
    toolkit_use_draw, toolkit_use_erase, toolkit_use_fill, toolkit_use_line, toolkit_use_circle, toolkit_use_rect,
    toolkit_use_zoom, toolkit_use_filled_circle, toolkit_use_filled_rect, toolkit_use_rotate, toolkit_use_invert, toolkit_use_load_sample,
    toolkit_use_clear, toolkit_use_undo, toolkit_use_redo, toolkit_use_load_emblem, toolkit_use_save_emblem, toolkit_use_close_editor
};

char *toolkit_tool_names[18][6] = {
    {TOOLKIT_TEXT("Draw", "Plot Points"), TOOLKIT_EURO("Zeichnen", "Dessiner", "Dibujar", "Disegna"), VERSION_SELECT("\223_\202\360\202\251\202\253\202\334\202\267", "\223_\202\360\225`\202\253\202\334\202\267", "\223_\202\360\202\251\202\253\202\334\202\267")},
    {TOOLKIT_TEXT("Erase", "Delete Points"), TOOLKIT_EURO("L\366schen", "Effacer", "Borrar", "Cancella"), "\223_\202\360\217\301\202\265\202\334\202\267"},
    {TOOLKIT_TEXT("Fill", "Paint"), TOOLKIT_EURO("Ausf\374llen", "Remplir", "Rellenar", "Riempi"), "\202\312\202\350\202\302\202\324\202\265\202\334\202\267"},
    {"Draw a Line", TOOLKIT_EURO("Linie zeichnen", "Tracer une ligne", "Dibujar una l\355nea", "Disegna una linea"), "\220\374\202\360\210\370\202\253\202\334\202\267"},
    {"Draw a Circle", TOOLKIT_EURO("Kreis zeichnen", "Tracer un cercle", "Dibujar un c\355rculo", "Disegna un cerchio"), "\211~\202\360\202\251\202\253\202\334\202\267"},
    {TOOLKIT_TEXT("Draw a Rectangle", "Draw Geometrically"), TOOLKIT_EURO("Rechteck zeichnen", "Tracer un rectangle", "Dibujar un rect\341ngulo", "Disegna un rettangolo"), "\216l\212p\214`\202\360\202\251\202\253\202\334\202\267"},
    {"Enlarge the Edit Screen", TOOLKIT_EURO("Entwurfsfenster vergr\366\337ern", "Agrandir l'\351cran de l'\351diteur", "Acercar pantalla", "Zooma sulla finestra di lavoro"), "\203G\203f\203B\203b\203g\211\346\226\312\202\360\212g\221\345\202\265\202\334\202\267"},
    {TOOLKIT_TEXT("Draw and Fill a Circle", "Draw and Paint a Circle"), TOOLKIT_EURO("Kreis zeichnen und ausf\374llen", "Tracer et remplir un cercle", "Dibujar y rellenar un c\355rculo", "Disegna e Riempi un cerchio"), "\211~\202\360\202\251\202\242\202\304\202\312\202\350\202\302\202\324\202\265\202\334\202\267"},
    {TOOLKIT_TEXT("Draw and Fill a Rectangle", "Draw Geometrically and Paint"), TOOLKIT_EURO("Rechteck zeichnen und ausf\374llen", "Tracer et remplir un rectangle", "Dibujar y rellenar un rect\341ngulo", "Disegna e Riempi un rettangolo"), "\216l\212p\214`\202\360\202\251\202\242\202\304\202\312\202\350\202\302\202\324\202\265\202\334\202\267"},
    {"Rotate Emblem", TOOLKIT_EURO("Abzeichen drehen", "Pivoter l'embl\350me", "Girar el escudo", "Ruota simbolo"), "\203G\203\223\203u\203\214\203\200\202\360\211\361\223]\202\265\202\334\202\267"},
    {"Invert Emblem", TOOLKIT_EURO("Abzeichen umdrehen", "Inverser l'embl\350me", "Invertir escudo", "Rovescia simbolo"), "\203G\203\223\203u\203\214\203\200\202\360\224\275\223]\202\265\202\334\202\267"},
    {"Load a Sample", TOOLKIT_EURO("Beispiel laden", "Charger un embl\350me original", "Cargar una muestra", "Carica un campione"), "\203T\203\223\203v\203\213\202\360\203\215\201[\203h\202\265\202\334\202\267"},
    {"Clear Emblem", TOOLKIT_EURO("Abzeichen l\366schen", "Effacer l'embl\350me", "Borrar escudo", "Cancella simbolo"), "\203G\203\223\203u\203\214\203\200\202\360\217\301\202\265\202\334\202\267"},
    {TOOLKIT_TEXT("Undo Operation", "Cancel Operation"), TOOLKIT_EURO("R\374ckg\344ngig machen", "Annuler l'op\351ration", "Deshacer", "Annulla operazione"), "\221\200\215\354\202\360\216\346\202\350\217\301\202\265\202\334\202\267"},
    {TOOLKIT_TEXT("Redo Operation", "Undo Operation Cancel"), TOOLKIT_EURO("Neu", "Refaire l'op\351ration", "Rehacer", "Ripeti operazione"), "\221\200\215\354\216\346\202\350\217\301\202\265\202\360\226\337\202\265\202\334\202\267"},
    {"Load Emblem", TOOLKIT_EURO("Abzeichen laden", "Charger un embl\350me", "Cargar escudo", "Carica simbolo"), "\203G\203\223\203u\203\214\203\200\202\360\203\215\201[\203h\202\265\202\334\202\267"},
    {"Save Emblem", TOOLKIT_EURO("Abzeichen speichern", "Sauvegarder l'embl\350me", "Guardar escudo", "Salva simbolo"), "\203G\203\223\203u\203\214\203\200\202\360\203Z\201[\203u\202\265\202\334\202\267"},
    {TOOLKIT_TEXT("Close the Editor", "Close Emblem Editor"), TOOLKIT_EURO("Editor schlie\337en", "Quitter l'\351diteur", "Cerrar el editor", "Esci dall'Editor"), "\203G\203f\203B\203^\202\360\217I\227\271\202\265\202\334\202\267"}
};

char *toolkit_question_text[5][6] = {
    {"Is it OK to quit\077", TOOLKIT_EURO("Editor verlassen\077", "Voulez-vous vraiment quitter\077", "\277Quieres salir\077", "Uscire\077"), "\217I\227\271\202\265\202\304\202\340\202\346\202\353\202\265\202\242\202\305\202\267\202\251\201H"},
    {"OK to erase the emblem\077", TOOLKIT_EURO("Abzeichen l\366schen\077", "Voulez-vous effacer l'embl\350me\077", "\277Quieres borrar el escudo\077", "Cancellare simbolo\077"), "\203G\203\223\203u\203\214\203\200\202\360\217\301\202\265\202\304\202\346\202\353\202\265\202\242\202\305\202\267\202\251\201H"},
    {TOOLKIT_TEXT("Load a sample\077", ""), TOOLKIT_EURO("Beispiel laden\077", "Voulez-vous charger cet embl\350me\077", "\277Quieres cargar una muestra\077", "Carica un campione\077"), "\203T\203\223\203v\203\213\202\360\203\215\201[\203h\202\265\202\334\202\267\202\251\201H"},
    {TOOLKIT_TEXT("YES", "Yes"), TOOLKIT_EURO("JA", "OUI", "S\315", "S\315"), "\202\315\202\242"},
    {TOOLKIT_TEXT("NO", "No"), TOOLKIT_EURO("NEIN", "NON", "NO", "NO"), "\202\242\202\242\202\246"}
};

Toolkit toolkit_state;
u8 *toolkit_work_canvas; /* a second canvas, for the rotations and the memory card */
u8 toolkit_memcard_idle[8];

#define PAD pad_buttons[toolkit_state.port]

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
    if (toolkit_state.mode & 0x20000000) {
        return;
    }
    switch (tool) {
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
        toolkit_tool_funcs[tool](editor);
        return;
    }

    if (PAD_BIT(PAD.pressed.buttons, 8)) {
        sound_se_play(0xA9150400);
        id = toolkit_tools[toolkit_state.cursor].id;
        toolkit_state.tool = id;
        if (id == 6) {
            toolkit_tool_funcs[toolkit_state.cursor](editor);
            return;
        }
        if (id == 11 || id == 12 || id == 14 || id == 15 || id == 16 || id == 17 || id == 13) {
            return;
        }
        if (id == 0 || id == 1) {
            toolkit_set_tool_in_use();
            customize_editor_open_wait_press();
        } else {
            toolkit_set_tool_in_use();
            customize_editor_open();
        }
    } else if (PAD_BIT(PAD.pressed.buttons, 9)) {
        sound_se_play(0xA9150500);
        toolkit_set_selecting2();
        toolkit_state.flags |= 0x40000000;
        editor->flags |= 0x10000000;
        toolkit_state.yes = 0;
        toolkit_state.tool = 17;
        return;
    }

    if (PAD_BIT(PAD.repeat.buttons, 0) || PAD_BIT(PAD.repeat.analog, 0)) {
        if (toolkit_state.cursor % 3 != 0) {
            toolkit_state.cursor--;
            sound_se_play(0xA9150600);
        }
    }
    if (PAD_BIT(PAD.repeat.buttons, 1) || PAD_BIT(PAD.repeat.analog, 1)) {
        if (toolkit_state.cursor % 3 < 2) {
            sound_se_play(0xA9150600);
            toolkit_state.cursor++;
        }
    }
    if (PAD_BIT(PAD.repeat.buttons, 3) || PAD_BIT(PAD.repeat.analog, 3)) {
        if (toolkit_state.cursor - 3 >= 0) {
            sound_se_play(0xA9150600);
            toolkit_state.cursor -= 3;
        }
    }
    if (PAD_BIT(PAD.repeat.buttons, 2) || PAD_BIT(PAD.repeat.analog, 2)) {
        if (toolkit_state.cursor + 3 < 18) {
            sound_se_play(0xA9150600);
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
    FontDrawPacket p;

    if (toolkit_state.mode & 0x20000000) {
        toolkit_state.fade = CLAMP_LOW_FIRST(toolkit_state.fade - 1, 0, 10);
    } else {
        toolkit_state.fade = CLAMP_LOW_FIRST(toolkit_state.fade + 1, 0, 10);
    }

    p = sprite_default_packet;
    p.image = TOOLKIT_IMAGE(0x863E);
    p.x = 24.0f;
    p.y = 86.0f;
    p.z = 100.0f;
    p.flags = 5;
    SprToBuf(&p);
    for (i = 0; i < 6; i++) {
        p = sprite_default_packet;
        p.image = TOOLKIT_IMAGE(0x8608);
        p.x = 24.0f;
        p.y = i * 46 + 113;
        p.z = 100.0f;
        p.flags = 5;
        SprToBuf(&p);
    }
    p = sprite_default_packet;
    p.image = TOOLKIT_IMAGE(0x863F);
    p.x = 24.0f;
    p.y = 385.0f;
    p.z = 100.0f;
    p.flags = 5;
    SprToBuf(&p);
    p = sprite_default_packet;
    p.image = TOOLKIT_IMAGE(0x863B);
    p.x = 170.0f;
    p.y = 104.0f;
    p.z = 100.0f;
    p.flags = 5;
    SprToBuf(&p);
    p = sprite_default_packet;
    p.image = TOOLKIT_IMAGE(0x860C);
    p.x = 40.0f;
    p.y = 96.0f;
    p.z = 90.0f;
    p.flags = 5;
    SprToBuf(&p);

    /* the frame around the tool under the cursor */
    xoff = toolkit_state.cursor % 3 * 48;
    yoff = toolkit_state.cursor / 3 * 46;
    p = sprite_default_packet;
    p.image = TOOLKIT_IMAGE(0x8604);
    p.x = xoff + 19;
    p.y = yoff + 104;
    p.alpha = 0.5f + toolkit_state.fade / 20.0f;
    p.z = 90.0f;
    p.flags = 5;
    SprToBuf(&p);
    p.x = xoff + 51;
    p.y = yoff + 104;
    p.z = 90.0f;
    p.flags = 0x80005;
    SprToBuf(&p);
    p.x = xoff + 19;
    p.y = yoff + 136;
    p.z = 90.0f;
    p.flags = 0x100005;
    SprToBuf(&p);
    p.x = xoff + 51;
    p.y = yoff + 136;
    p.z = 90.0f;
    p.flags |= 0x80000;
    SprToBuf(&p);

    for (i = 0; i < 6; i++) {
        for (j = 0; j < 3; j++) {
            index = i * 3 + j;
            p = sprite_default_packet;
            p.image = toolkit_tools[index].image;
            p.x = j * 48 + 49;
            p.y = i * 46 + 134;
            p.z = 60.0f;
            if (toolkit_state.cursor == index) {
                toolkit_tools[index].fade = CLAMP_LOW_FIRST(toolkit_tools[index].fade + 4, 0, 40);
            } else {
                toolkit_tools[index].fade = CLAMP_LOW_FIRST(toolkit_tools[index].fade - 1, 0, 40);
            }
            p.alpha = 0.5f + (f32)toolkit_tools[index].fade / 80.0f;
            p.color.r = 255;
            p.color.g = 255;
            p.color.b = 255;
            p.color.a = 255;
            p.flags = 10;
            SprToBuf(&p);

            p = sprite_default_packet;
            p.image = toolkit_tools[index].image_lit;
            p.x = j * 48 + 49;
            p.y = i * 46 + 134;
            p.z = 80.0f;
            if (time > 15) {
                if (toolkit_state.cursor == index) {
                    toolkit_tools[index].fade = CLAMP_LOW_FIRST(toolkit_tools[index].fade + 4, 0, 40);
                } else {
                    toolkit_tools[index].fade = CLAMP_LOW_FIRST(toolkit_tools[index].fade - 1, 0, 40);
                }
                p.alpha = 0.5f + (f32)toolkit_tools[index].fade / 80.0f;
            } else {
                if (toolkit_state.cursor == i * 3 + j) {
                    p.alpha = time / 15.0f;
                } else {
                    p.alpha = time / 30.0f;
                }
            }
            p.color.r = 0;
            p.color.g = 255;
            p.color.b = 255;
            p.color.a = 255;
            p.flags = 10;
            SprToBuf(&p);
        }
    }

    /* the name of the tool */
    font_reset();
    font_enable_flags(0x80000000);
    font_set_align(1);
    font_set_pos(320.0f, 372.0f);
    /* MWCC intrinsic __rlwnm: no C form emits retail's rlwnm (measured; owner 2026-12-04). */
    if (toolkit_get_tool() == 16 || toolkit_get_tool() == 15 || toolkit_get_tool() == 11 ||
        PPC_RLWNM(emblem_maker_get_editor()->flags, 7, 31, 31)) {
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
    if (toolkit_get_tool() == 17) {
        p = sprite_default_packet;
        p.image = 12;
        p.x = 320.0f;
        p.y = 248.0f;
        p.z = 20.0f;
        p.alpha = 1.0f;
        p.flags = 10;
        sprite_draw_nine_slice_tiled(&p, 7, 7, 360, 68);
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
        font_set_align(9);
        font_enable_flags(0x80000000);
        if (main_language != LANGUAGE_JAPANESE) {
            font_set_space_scale(0.5f);
        }
        font_printf("%s\n", toolkit_question_text[0][main_language]);
        DRAW_YES_NO();
    }

    /* "OK to erase the emblem?" */
    if (toolkit_get_tool() == 12) {
        p = sprite_default_packet;
        p.image = 12;
        p.x = 320.0f;
        p.y = 248.0f;
        p.z = 20.0f;
        p.alpha = 1.0f;
        p.flags = 10;
        sprite_draw_nine_slice_tiled(&p, 7, 7, 400, 68);
        font_reset();
        font_set_scale(0.8f, 0.8f);
        font_set_pos(320.0f, 240.0f);
#if VERSION == VERSION_PAL
        font_set_align(9);
#endif
        font_enable_flags(0x80000000);
        if (main_language != LANGUAGE_JAPANESE) {
            font_set_space_scale(0.5f);
        }
#if VERSION != VERSION_PAL
        font_set_align(9);
#endif
        font_printf("%s\n", toolkit_question_text[1][main_language]);
        DRAW_YES_NO();
    }

    if (toolkit_get_tool() == 15 || toolkit_get_tool() == 16) {
        if (toolkit_memcard_idle[0] || emb_memcard_done != 0) {
            emblem_maker_memcard_visible = 0;
        } else {
            emblem_maker_memcard_visible = 1;
        }
    } else {
        emblem_maker_memcard_visible = 0;
    }

    /* the list of samples */
    if (toolkit_get_tool() == 11) {
        p = sprite_default_packet;
        p.image = 12;
        p.x = 320.0f;
        p.y = 240.0f;
        p.z = 25.0f;
        p.flags = 10;
        sprite_draw_nine_slice_tiled(&p, 7, 7, 429, 340);
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 5; j++) {
                image = emblem_maker_get_sample(toolkit_state.sample_top + i * 5 + j);
                if (image) {
                    p = sprite_default_packet;
                    p.x = j * 75 + 139;
                    p.y = i * 72 + 100;
                    p.scale_y = 1.02f;
                    if (screen_is_wide()) {
                        p.scale_x = 1.01f;
                    } else {
                        p.scale_x = 1.02f;
                    }
                    p.z = 20.0f;
                    p.flags = 5;
                    sprite_add_pixels(&p, 5, 64, 64, image);
                }
            }
        }
        xoff = toolkit_state.sample_col * 75;
        yoff = toolkit_state.sample_row * 72;
        p = sprite_default_packet;
        p.image = TOOLKIT_IMAGE(0x8604);
        p.x = xoff + 125;
        p.y = yoff + 86;
        p.z = 20.0f;
        p.flags = 5;
        SprToBuf(&p);
        p.x = xoff + 188;
        p.y = yoff + 86;
        p.z = 20.0f;
        p.flags = 0x80005;
        SprToBuf(&p);
        p.x = xoff + 125;
        p.y = yoff + 151;
        p.z = 20.0f;
        p.flags = 0x100005;
        SprToBuf(&p);
        p.x = xoff + 188;
        p.y = yoff + 151;
        p.z = 20.0f;
        p.flags |= 0x80000;
        SprToBuf(&p);

        /* the arrows for more rows above and below */
        if (toolkit_state.sample_top - 5 >= 0) {
            pulse = 0.4f * mathutil_sin(32768.0f * (toolkit_state.arrow_up / 10.0f));
            p = sprite_default_packet;
            p.scale_y = p.scale_x = 1.0f + pulse;
            p.alpha = 1.0f - pulse;
            p.image = 0x8901;
            p.x = 320.0f;
            p.y = 81.0f;
            p.z = 20.0f;
            p.rotation_z = -0x4000;
            p.flags = 10;
            SprToBuf(&p);
            if (toolkit_state.arrow_up < 10) {
                toolkit_state.arrow_up++;
            }
        }
        if (toolkit_state.sample_top + 20 < emblem_maker_get_sample_count()) {
            pulse = 0.4f * mathutil_sin(32768.0f * (toolkit_state.arrow_down / 10.0f));
            p = sprite_default_packet;
            p.scale_y = p.scale_x = 1.0f + pulse;
            p.alpha = 1.0f - pulse;
            p.image = 0x8901;
            p.x = 320.0f;
            p.y = 399.0f;
            p.z = 20.0f;
            p.rotation_z = 0x4000;
            p.flags = 10;
            SprToBuf(&p);
            if (toolkit_state.arrow_down < 10) {
                toolkit_state.arrow_down++;
            }
        }

        /* "Load a sample?" */
        /* MWCC intrinsic __rlwnm: no C form emits retail's rlwnm (measured; owner 2026-12-04). */
        if (PPC_RLWNM(toolkit_state.flags, 2, 31, 31)) {
            p = sprite_default_packet;
            p.image = 12;
            p.x = 320.0f;
            p.y = 248.0f;
            p.z = 18.0f;
            p.alpha = 1.0f;
            p.flags = 10;
            sprite_draw_nine_slice_tiled(&p, 7, 7, 360, 68);
            font_reset();
            font_set_scale(0.8f, 0.8f);
            font_set_pos(320.0f, 240.0f);
            font_set_z(12.0f);
            font_set_align(9);
            font_enable_flags(0x80000000);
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

    if (toolkit_get_tool() == 13 || toolkit_get_tool() == 14) {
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
    toolkit_state.mode = 0x80000000;
}

void toolkit_set_tool_in_use(void) {
    toolkit_state.mode = 0x20000000;
}

void toolkit_set_selecting2(void) {
    toolkit_state.mode = 0x40000000;
}

u8 toolkit_is_selecting(void) {
    return toolkit_state.mode == 0x80000000 || toolkit_state.mode == 0x40000000;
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
        toolkit_state.mode = 0x40000000;
        toolkit_state.tool = 0;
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
        toolkit_state.mode = 0x40000000;
        toolkit_state.tool = 0;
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
    if (PAD_BIT(PAD.repeat.buttons, 8)) {
        if (!emblem_maker_is_undo_oldest()) {
            emblem_maker_undo_redo(0x80000000);
        }
    }
    if (PAD_BIT(PAD.pressed.buttons, 9)) {
        toolkit_state.mode = 0x40000000;
        toolkit_state.tool = 0;
    }
}

/* 14: redo */
void toolkit_use_redo(EmblemEditor *editor) {
    if (PAD_BIT(PAD.repeat.buttons, 8)) {
        if (!emblem_maker_is_undo_newest()) {
            emblem_maker_undo_redo(0x40000000);
        }
    }
    if (PAD_BIT(PAD.repeat.buttons, 9)) {
        toolkit_state.mode = 0x40000000;
        toolkit_state.tool = 0;
    }
}

/* 17: quit, after a question */
void toolkit_use_close_editor(EmblemEditor *editor) {
    if (PAD_BIT(PAD.repeat.buttons, 0) || PAD_BIT(PAD.repeat.analog, 0)) {
        if (!toolkit_state.yes) {
            sound_se_play(0xA9010000);
        }
        toolkit_state.yes = 1;
    }
    if (PAD_BIT(PAD.repeat.buttons, 1) || PAD_BIT(PAD.repeat.analog, 1)) {
        if (toolkit_state.yes) {
            sound_se_play(0xA9010000);
        }
        toolkit_state.yes = 0;
    }
    if (PAD_BIT(PAD.pressed.buttons, 8) && toolkit_state.yes) {
        sound_se_play(0xA9150400);
        toolkit_state.mode = 0x40000000;
        toolkit_state.tool = 0;
        emblem_maker_request_quit();
        toolkit_state.yes = 0;
    }
    if (PAD_BIT(PAD.pressed.buttons, 9) || (!toolkit_state.yes && PAD_BIT(PAD.pressed.buttons, 8))) {
        sound_se_play(0xA9150500);
        toolkit_state.mode = 0x40000000;
        toolkit_state.tool = 0;
        toolkit_state.flags &= ~0x40000000;
    }
}

/* 12: erase the emblem, after a question */
void toolkit_use_clear(EmblemEditor *editor) {
    if (PAD_BIT(PAD.repeat.buttons, 0) || PAD_BIT(PAD.repeat.analog, 0)) {
        if (!toolkit_state.yes) {
            sound_se_play(0xA9010000);
        }
        toolkit_state.yes = 1;
    }
    if (PAD_BIT(PAD.repeat.buttons, 1) || PAD_BIT(PAD.repeat.analog, 1)) {
        if (toolkit_state.yes) {
            sound_se_play(0xA9010000);
        }
        toolkit_state.yes = 0;
    }
    if (PAD_BIT(PAD.pressed.buttons, 8) && toolkit_state.yes) {
        GXColor clear = {0, 0, 0, 0};

        sound_se_play(0xA9150400);
        toolkit_state.mode = 0x40000000;
        toolkit_state.tool = 0;
        emblem_canvas_fill_rect(emblem_maker_get_canvas(), 0, 0, 64, 64, clear);
        toolkit_state.yes = 0;
        emblem_maker_push_undo();
    }
    if (PAD_BIT(PAD.pressed.buttons, 9) || (!toolkit_state.yes && PAD_BIT(PAD.pressed.buttons, 8))) {
        sound_se_play(0xA9150500);
        toolkit_state.mode = 0x40000000;
        toolkit_state.tool = 0;
    }
}

/* the question of the sample list is open */
/* MWCC intrinsic __rlwnm: no C form emits retail's rlwnm (measured; owner 2026-12-04). */
#define SAMPLE_QUESTION() PPC_RLWNM(toolkit_state.flags, 2, 31, 31)

/* 11: load a sample, after a question */
void toolkit_use_load_sample(EmblemEditor *editor) {
    u8 *canvas;
    u8 *sample;

    if (PAD_BIT(PAD.repeat.buttons, 0) || PAD_BIT(PAD.repeat.analog, 0)) {
        if (SAMPLE_QUESTION()) {
            if (!toolkit_state.yes) {
                sound_se_play(0xA9010000);
            }
            toolkit_state.yes = 1;
        } else if (toolkit_state.sample_col != 0) {
            sound_se_play(0xA9150600);
            toolkit_state.sample_col--;
        }
    }
    if (PAD_BIT(PAD.repeat.buttons, 1) || PAD_BIT(PAD.repeat.analog, 1)) {
        if (SAMPLE_QUESTION()) {
            if (toolkit_state.yes) {
                sound_se_play(0xA9010000);
            }
            toolkit_state.yes = 0;
        } else if (toolkit_state.sample_col < 4) {
            if (toolkit_state.sample_top + toolkit_state.sample_row * 5 + toolkit_state.sample_col + 1 < emblem_maker_get_sample_count()) {
                sound_se_play(0xA9150600);
                toolkit_state.sample_col++;
            }
        }
    }
    if (PAD_BIT(PAD.repeat.buttons, 3) || PAD_BIT(PAD.repeat.analog, 3)) {
        if (!SAMPLE_QUESTION()) {
            if (toolkit_state.sample_row != 0) {
                sound_se_play(0xA9150600);
                toolkit_state.sample_row--;
            } else if (toolkit_state.sample_top - 5 >= 0) {
                sound_se_play(0xA9150600);
                toolkit_state.arrow_down = 10;
                toolkit_state.arrow_up = 0;
                toolkit_state.sample_top -= 5;
            }
        }
    }
    if (PAD_BIT(PAD.repeat.buttons, 2) || PAD_BIT(PAD.repeat.analog, 2)) {
        if (!SAMPLE_QUESTION()) {
            if (toolkit_state.sample_top + 20 < emblem_maker_get_sample_count()) {
                if (toolkit_state.sample_row < 3) {
                    sound_se_play(0xA9150600);
                    toolkit_state.sample_row++;
                } else {
                    sound_se_play(0xA9150600);
                    toolkit_state.arrow_up = 10;
                    toolkit_state.arrow_down = 0;
                    toolkit_state.sample_top += 5;
                    if (toolkit_state.sample_col + toolkit_state.sample_row * 5 + toolkit_state.sample_top >= emblem_maker_get_sample_count()) {
                        toolkit_state.sample_row--;
                    }
                }
            } else if (toolkit_state.sample_row < 3) {
                if (toolkit_state.sample_col + (toolkit_state.sample_row + 1) * 5 + toolkit_state.sample_top < emblem_maker_get_sample_count()) {
                    sound_se_play(0xA9150600);
                    toolkit_state.sample_row++;
                }
            }
        }
    }
    if (PAD_BIT(PAD.pressed.buttons, 8)) {
        canvas = emblem_maker_get_canvas();
        sample = emblem_maker_get_sample(toolkit_state.sample_top + toolkit_state.sample_col + toolkit_state.sample_row * 5);
        if (!SAMPLE_QUESTION()) {
            toolkit_state.flags |= 0x40000000;
        } else if (toolkit_state.yes) {
            if (sample) {
                mem_util_copy(canvas, sample, 0x2000);
            } else {
                mem_util_set(canvas, 0, 1);
            }
            toolkit_state.flags &= ~0x40000000;
            toolkit_state.mode = 0x40000000;
            toolkit_state.tool = 0;
            toolkit_state.yes = 0;
            emblem_maker_push_undo();
            sound_se_play(0xA9150400);
        } else {
            toolkit_state.flags &= ~0x40000000;
            toolkit_state.yes = 0;
        }
    }
    if (PAD_BIT(PAD.pressed.buttons, 9)) {
        if (SAMPLE_QUESTION()) {
            toolkit_state.flags &= ~0x40000000;
            toolkit_state.yes = 0;
        } else {
            toolkit_state.yes = 0;
            sound_se_play(0xA9150500);
            toolkit_state.mode = 0x40000000;
            toolkit_state.tool = 0;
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
void toolkit_draw_circle(u8 *canvas, s16 x0, s16 y0, s16 x1, s16 y1, GXColor color) {
    s32 dx = x1 - x0;
    s32 dy = y1 - y0;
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
        toolkit_draw_point(canvas, x0 + x, y0 + y, color);
        toolkit_draw_point(canvas, x0 - x, y0 + y, color);
        toolkit_draw_point(canvas, x0 + x, y0 - y, color);
        toolkit_draw_point(canvas, x0 - x, y0 - y, color);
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
void toolkit_fill_circle(u8 *canvas, s16 x0, s16 y0, s16 x1, s16 y1, GXColor color) {
    s32 dx = x1 - x0;
    s32 dy = y1 - y0;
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
        toolkit_draw_line(canvas, x0 - x, y0 - y, x0 + x, y0 - y, color);
        toolkit_draw_line(canvas, x0 - x, y0 + y, x0 + x, y0 + y, color);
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
    font_set_align(9);
    font_set_scale(scale_x, scale_y);
    font_printf("%s%s%s   %s%s%s\n", toolkit->yes ? "/bcfff200/" : "/bcffffff/", toolkit_question_text[3][main_language],
               "/bcffffff/", toolkit->yes ? "/bcffffff/" : "/bcfff200/", toolkit_question_text[4][main_language],
               "/bcffffff/");
}
#endif
