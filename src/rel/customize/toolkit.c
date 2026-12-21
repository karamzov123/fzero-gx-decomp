/* Built with -fp_contract off (TU-wide build setting, MWCC's default; SMB1's game code from the same engine builds this way). */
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

/* the tool box (lbl_3_bss_A2438) */
typedef struct Toolkit {
    u8 port;
    u8 pad_1[3];
    u32 mode;  /* 0x80000000 or 0x40000000: choosing a tool; 0x20000000: a tool is in use */
    u32 flags; /* 0x40000000: a question is open */
    u8 pen;    /* pen size, 0 to 4: 1 to 9 pixels */
    u8 unk_D;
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


extern GamePad lbl_1_bss_9F8[4];
#include "game/game_main.h"
extern s32 lbl_3_bss_A1798;
extern s32 lbl_3_bss_A179C;

extern void fn_1_50A90(FontDrawPacket *packet, u32 arg1, u32 arg2, u32 width, u32 height);
extern s32 fn_1_4FC50(const FontDrawPacket *packet, u32 format, u16 width, u16 height, void *pixels);
extern s8 fn_1_A5DC4(void);
extern f32 lbl_8006D188(s32 angle);
extern f32 lbl_8006D118(f32 *scale, f32 value);
extern void emb_memcard_start_save(void);
extern void emb_memcard_start_load(void);
extern void emb_memcard_update(void);
extern void emb_memcard_cleanup(void);
extern void fn_3_14008(void);
extern u8 *fn_3_1401C(void);
extern u8 *fn_3_1402C(u8 index);
extern u8 fn_3_14064(void);
extern void fn_3_141A8(u32 flags);
extern u8 fn_3_1441C(void);
extern u8 fn_3_1443C(void);
extern void fn_3_1445C(void);
extern void fn_3_146BC(s16 time);
extern void emblem_canvas_draw_hline_clipped(u8 *canvas, s16 x, s16 y, s16 n, GXColor color);
extern void emblem_canvas_set_pixel(u8 *canvas, s16 x, s16 y, GXColor color);
extern GXColor emblem_canvas_get_pixel(u8 *canvas, s16 x, s16 y);
extern void emblem_canvas_swap_pixels(u8 *canvas, s16 x0, s16 y0, s16 x1, s16 y1);
extern void emblem_canvas_swap_hline(u8 *canvas, s16 x0, s16 y0, u16 n, s16 x1, s16 y1);
extern void emblem_canvas_fill_rect(u8 *canvas, s16 y0, s16 x0, s16 y1, s16 x1, GXColor color);
extern void customize_editor_open(void);
extern void customize_editor_close(void);
extern void customize_editor_cycle_zoom(void);
extern GXColor color_picker_get_color(void);

u8 fn_3_19C94(void);
void fn_3_19CB8(void);
void fn_3_19CCC(void);
void fn_3_1AB34(u8 *canvas, s16 x, s16 y, GXColor color);
void fn_3_1ABD8(u8 *canvas, s16 x0, s16 y0, s16 x1, s16 y1, GXColor color);
void fn_3_1ACE4(u8 *canvas, s16 x0, s16 y0, s16 x1, s16 y1, GXColor color);
void fn_3_1ADA4(u8 *canvas, s16 left, s16 top, s16 right, s16 bottom);
void fn_3_1AE40(u8 *canvas, s16 left, s16 top, s16 right, s16 bottom);
void fn_3_1AEE4(u8 *canvas, s16 left, s16 top, s16 right, s16 bottom);
void fn_3_1B008(u8 *canvas, s16 left, s16 top, s16 right, s16 bottom);
void fn_3_1B130(u8 *canvas, s16 x, s16 y, GXColor color);
void fn_3_1B4BC(u8 *canvas, s16 x0, s16 y0, s16 x1, s16 y1, GXColor color);
void fn_3_1BA20(u8 *canvas, s16 x0, s16 y0, s16 x1, s16 y1, GXColor color);
void fn_3_1BF08(u8 *canvas, s16 x0, s16 y0, s16 x1, s16 y1, GXColor color);

void fn_3_19D14(EmblemEditor *editor);
void fn_3_19D88(EmblemEditor *editor);
void fn_3_19F40(EmblemEditor *editor);
void fn_3_19F9C(EmblemEditor *editor);
void fn_3_19FE0(EmblemEditor *editor);
void fn_3_19EB8(EmblemEditor *editor);
void fn_3_1A1B8(EmblemEditor *editor);
void fn_3_1A024(EmblemEditor *editor);
void fn_3_19EFC(EmblemEditor *editor);
void fn_3_19E40(EmblemEditor *editor);
void fn_3_19DC8(EmblemEditor *editor);
void fn_3_1A648(EmblemEditor *editor);
void fn_3_1A488(EmblemEditor *editor);
void fn_3_1A1D8(EmblemEditor *editor);
void fn_3_1A264(EmblemEditor *editor);
void fn_3_1A0F4(EmblemEditor *editor);
void fn_3_1A068(EmblemEditor *editor);
void fn_3_1A2EC(EmblemEditor *editor);

Tool lbl_3_data_3618[18] = {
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

void (*lbl_3_data_3738[18])(EmblemEditor *) = {
    fn_3_19D14, fn_3_19D88, fn_3_19F40, fn_3_19F9C, fn_3_19FE0, fn_3_19EB8,
    fn_3_1A1B8, fn_3_1A024, fn_3_19EFC, fn_3_19E40, fn_3_19DC8, fn_3_1A648,
    fn_3_1A488, fn_3_1A1D8, fn_3_1A264, fn_3_1A0F4, fn_3_1A068, fn_3_1A2EC
};

char *lbl_3_data_3A24[18][6] = {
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

char *lbl_3_data_3C94[5][6] = {
    {"Is it OK to quit\077", TOOLKIT_EURO("Editor verlassen\077", "Voulez-vous vraiment quitter\077", "\277Quieres salir\077", "Uscire\077"), "\217I\227\271\202\265\202\304\202\340\202\346\202\353\202\265\202\242\202\305\202\267\202\251\201H"},
    {"OK to erase the emblem\077", TOOLKIT_EURO("Abzeichen l\366schen\077", "Voulez-vous effacer l'embl\350me\077", "\277Quieres borrar el escudo\077", "Cancellare simbolo\077"), "\203G\203\223\203u\203\214\203\200\202\360\217\301\202\265\202\304\202\346\202\353\202\265\202\242\202\305\202\267\202\251\201H"},
    {TOOLKIT_TEXT("Load a sample\077", ""), TOOLKIT_EURO("Beispiel laden\077", "Voulez-vous charger cet embl\350me\077", "\277Quieres cargar una muestra\077", "Carica un campione\077"), "\203T\203\223\203v\203\213\202\360\203\215\201[\203h\202\265\202\334\202\267\202\251\201H"},
    {TOOLKIT_TEXT("YES", "Yes"), TOOLKIT_EURO("JA", "OUI", "S\315", "S\315"), "\202\315\202\242"},
    {TOOLKIT_TEXT("NO", "No"), TOOLKIT_EURO("NEIN", "NON", "NO", "NO"), "\202\242\202\242\202\246"}
};

Toolkit lbl_3_bss_A2438;
u8 *lbl_3_bss_A2454; /* a second canvas, for the rotations and the memory card */
u8 lbl_3_bss_A2458[8];

#define CLAMP(x, lo, hi) ((x) < (lo) ? (lo) : ((x) > (hi) ? (hi) : (x)))
#define TOOLKIT lbl_3_bss_A2438
#define TOOLS lbl_3_data_3618
#define PAD lbl_1_bss_9F8[TOOLKIT.port]

static inline void toolkit_init(Toolkit *toolkit) {
    toolkit->mode = 0x80000000;
    toolkit->pen = 2;
    toolkit->sample_top = 0;
    toolkit->sample_col = 0;
    toolkit->sample_row = 0;
    toolkit->unk_D = 0;
    toolkit->tool = 0;
    toolkit->cursor = 0;
    toolkit->yes = 0;
    toolkit->arrow_up = 0;
    toolkit->arrow_down = 0;
}

void fn_3_1857C(void) {
    toolkit_init(&TOOLKIT);
    TOOLKIT.port = 0;
    lbl_3_bss_A2454 = fn_1_45D0(__OSCurrHeap, 0x2000, "toolkit.c", VERSION_SELECT(0x8C, 0x8D, 0x8C));
    lbl_3_bss_A2458[0] = 1;
}

/* moves the cursor over the tool box and picks a tool */
void fn_3_18614(void) {
    EmblemEditor *editor;
    s32 tool;
    u8 id;

    editor = fn_3_14074();
    tool = fn_3_19C94();
    editor->tool = tool;
    if (TOOLKIT.mode & 0x20000000) {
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
        lbl_3_data_3738[tool](editor);
        return;
    }

    if (PAD_BIT(PAD.pressed.buttons, 8)) {
        sound_se_play(0xA9150400);
        id = TOOLS[TOOLKIT.cursor].id;
        TOOLKIT.tool = id;
        if (id == 6) {
            lbl_3_data_3738[TOOLKIT.cursor](editor);
            return;
        }
        if (id == 11 || id == 12 || id == 14 || id == 15 || id == 16 || id == 17 || id == 13) {
            return;
        }
        if (id == 0 || id == 1) {
            fn_3_19CB8();
            customize_editor_close();
        } else {
            fn_3_19CB8();
            customize_editor_open();
        }
    } else if (PAD_BIT(PAD.pressed.buttons, 9)) {
        sound_se_play(0xA9150500);
        fn_3_19CCC();
        TOOLKIT.flags |= 0x40000000;
        editor->flags |= 0x10000000;
        TOOLKIT.yes = 0;
        TOOLKIT.tool = 17;
        return;
    }

    if (PAD_BIT(PAD.repeat.buttons, 0) || PAD_BIT(PAD.repeat.analog, 0)) {
        if (TOOLKIT.cursor % 3 != 0) {
            TOOLKIT.cursor--;
            sound_se_play(0xA9150600);
        }
    }
    if (PAD_BIT(PAD.repeat.buttons, 1) || PAD_BIT(PAD.repeat.analog, 1)) {
        if (TOOLKIT.cursor % 3 < 2) {
            sound_se_play(0xA9150600);
            TOOLKIT.cursor++;
        }
    }
    if (PAD_BIT(PAD.repeat.buttons, 3) || PAD_BIT(PAD.repeat.analog, 3)) {
        if (TOOLKIT.cursor - 3 >= 0) {
            sound_se_play(0xA9150600);
            TOOLKIT.cursor -= 3;
        }
    }
    if (PAD_BIT(PAD.repeat.buttons, 2) || PAD_BIT(PAD.repeat.analog, 2)) {
        if (TOOLKIT.cursor + 3 < 18) {
            sound_se_play(0xA9150600);
            TOOLKIT.cursor += 3;
        }
    }
}

/* the YES / NO line of a question */
#if VERSION == VERSION_PAL
void fn_3_1C364(Toolkit *toolkit, f32 scale_x, f32 scale_y, s32 language);
#define DRAW_YES_NO() fn_3_1C364(&TOOLKIT, 0.8f, 0.8f, lbl_801A66B4)
#else
#define DRAW_YES_NO()                                                                                     \
    fn_1_4AE0C("%s%s%s   %s%s%s\n", TOOLKIT.yes ? "/bcfff200/" : "/bcffffff/",                            \
               lbl_3_data_3C94[3][lbl_801A66B4], "/bcffffff/", TOOLKIT.yes ? "/bcffffff/" : "/bcfff200/", \
               lbl_3_data_3C94[4][lbl_801A66B4], "/bcffffff/")
#endif

/* draws the tool box, the questions and the list of samples; time runs from 0 to 15 and fades the tools in */
void fn_3_18960(s16 time) {
    u8 i;
    u8 j;
    s16 xoff;
    s16 yoff;
    u8 index;
    u8 *image;
    f32 pulse;
    FontDrawPacket p;

    if (TOOLKIT.mode & 0x20000000) {
        TOOLKIT.fade = CLAMP(TOOLKIT.fade - 1, 0, 10);
    } else {
        TOOLKIT.fade = CLAMP(TOOLKIT.fade + 1, 0, 10);
    }

    p = lbl_1_rodata_26F8;
    p.image = TOOLKIT_IMAGE(0x863E);
    p.x = 24.0f;
    p.y = 86.0f;
    p.z = 100.0f;
    p.flags = 5;
    fn_1_4F734(&p);
    for (i = 0; i < 6; i++) {
        p = lbl_1_rodata_26F8;
        p.image = TOOLKIT_IMAGE(0x8608);
        p.x = 24.0f;
        p.y = i * 46 + 113;
        p.z = 100.0f;
        p.flags = 5;
        fn_1_4F734(&p);
    }
    p = lbl_1_rodata_26F8;
    p.image = TOOLKIT_IMAGE(0x863F);
    p.x = 24.0f;
    p.y = 385.0f;
    p.z = 100.0f;
    p.flags = 5;
    fn_1_4F734(&p);
    p = lbl_1_rodata_26F8;
    p.image = TOOLKIT_IMAGE(0x863B);
    p.x = 170.0f;
    p.y = 104.0f;
    p.z = 100.0f;
    p.flags = 5;
    fn_1_4F734(&p);
    p = lbl_1_rodata_26F8;
    p.image = TOOLKIT_IMAGE(0x860C);
    p.x = 40.0f;
    p.y = 96.0f;
    p.z = 90.0f;
    p.flags = 5;
    fn_1_4F734(&p);

    /* the frame around the tool under the cursor */
    xoff = TOOLKIT.cursor % 3 * 48;
    yoff = TOOLKIT.cursor / 3 * 46;
    p = lbl_1_rodata_26F8;
    p.image = TOOLKIT_IMAGE(0x8604);
    p.x = xoff + 19;
    p.y = yoff + 104;
    p.alpha = 0.5f + TOOLKIT.fade / 20.0f;
    p.z = 90.0f;
    p.flags = 5;
    fn_1_4F734(&p);
    p.x = xoff + 51;
    p.y = yoff + 104;
    p.z = 90.0f;
    p.flags = 0x80005;
    fn_1_4F734(&p);
    p.x = xoff + 19;
    p.y = yoff + 136;
    p.z = 90.0f;
    p.flags = 0x100005;
    fn_1_4F734(&p);
    p.x = xoff + 51;
    p.y = yoff + 136;
    p.z = 90.0f;
    p.flags |= 0x80000;
    fn_1_4F734(&p);

    for (i = 0; i < 6; i++) {
        for (j = 0; j < 3; j++) {
            index = i * 3 + j;
            p = lbl_1_rodata_26F8;
            p.image = TOOLS[index].image;
            p.x = j * 48 + 49;
            p.y = i * 46 + 134;
            p.z = 60.0f;
            if (TOOLKIT.cursor == index) {
                TOOLS[index].fade = CLAMP(TOOLS[index].fade + 4, 0, 40);
            } else {
                TOOLS[index].fade = CLAMP(TOOLS[index].fade - 1, 0, 40);
            }
            p.alpha = 0.5f + (f32)TOOLS[index].fade / 80.0f;
            p.color.r = 255;
            p.color.g = 255;
            p.color.b = 255;
            p.color.a = 255;
            p.flags = 10;
            fn_1_4F734(&p);

            p = lbl_1_rodata_26F8;
            p.image = TOOLS[index].image_lit;
            p.x = j * 48 + 49;
            p.y = i * 46 + 134;
            p.z = 80.0f;
            if (time > 15) {
                if (TOOLKIT.cursor == index) {
                    TOOLS[index].fade = CLAMP(TOOLS[index].fade + 4, 0, 40);
                } else {
                    TOOLS[index].fade = CLAMP(TOOLS[index].fade - 1, 0, 40);
                }
                p.alpha = 0.5f + (f32)TOOLS[index].fade / 80.0f;
            } else {
                if (TOOLKIT.cursor == i * 3 + j) {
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
            fn_1_4F734(&p);
        }
    }

    /* the name of the tool */
    fn_1_49410();
    fn_1_495B0(0x80000000);
    fn_1_495C8(1);
    fn_1_496FC(320.0f, 372.0f);
    /* MWCC intrinsic __rlwnm: no C form emits retail's rlwnm (measured; owner 2026-12-04). */
    if (fn_3_19C94() == 16 || fn_3_19C94() == 15 || fn_3_19C94() == 11 ||
        PPC_RLWNM(fn_3_14074()->flags, 7, 31, 31)) {
        fn_1_4954C(30.0f);
    } else {
        fn_1_4954C(0.1f);
    }
    if (lbl_801A66B4 != 5) {
        fn_1_49590(0.5f);
        fn_1_4955C(0.6f, 0.6f);
        fn_1_496FC(320.0f, 375.0f);
    } else {
        fn_1_4955C(0.75f, 0.75f);
    }
    fn_1_4AE0C("%s\n", lbl_3_data_3A24[TOOLKIT.cursor][lbl_801A66B4]);

    /* "Is it OK to quit?" */
    if (fn_3_19C94() == 17) {
        p = lbl_1_rodata_26F8;
        p.image = 12;
        p.x = 320.0f;
        p.y = 248.0f;
        p.z = 20.0f;
        p.alpha = 1.0f;
        p.flags = 10;
        fn_1_50A90(&p, 7, 7, 360, 68);
        fn_1_49410();
        fn_1_4955C(0.8f, 0.8f);
#if VERSION == VERSION_PAL
        if (lbl_801A66B4 == 4) {
            fn_1_496FC(330.0f, 240.0f);
        } else {
            fn_1_496FC(320.0f, 240.0f);
        }
#else
        fn_1_496FC(320.0f, 240.0f);
#endif
        fn_1_495C8(9);
        fn_1_495B0(0x80000000);
        if (lbl_801A66B4 != 5) {
            fn_1_49590(0.5f);
        }
        fn_1_4AE0C("%s\n", lbl_3_data_3C94[0][lbl_801A66B4]);
        DRAW_YES_NO();
    }

    /* "OK to erase the emblem?" */
    if (fn_3_19C94() == 12) {
        p = lbl_1_rodata_26F8;
        p.image = 12;
        p.x = 320.0f;
        p.y = 248.0f;
        p.z = 20.0f;
        p.alpha = 1.0f;
        p.flags = 10;
        fn_1_50A90(&p, 7, 7, 400, 68);
        fn_1_49410();
        fn_1_4955C(0.8f, 0.8f);
        fn_1_496FC(320.0f, 240.0f);
#if VERSION == VERSION_PAL
        fn_1_495C8(9);
#endif
        fn_1_495B0(0x80000000);
        if (lbl_801A66B4 != 5) {
            fn_1_49590(0.5f);
        }
#if VERSION != VERSION_PAL
        fn_1_495C8(9);
#endif
        fn_1_4AE0C("%s\n", lbl_3_data_3C94[1][lbl_801A66B4]);
        DRAW_YES_NO();
    }

    if (fn_3_19C94() == 15 || fn_3_19C94() == 16) {
        if (lbl_3_bss_A2458[0] || lbl_3_bss_A179C != 0) {
            lbl_3_bss_A1798 = 0;
        } else {
            lbl_3_bss_A1798 = 1;
        }
    } else {
        lbl_3_bss_A1798 = 0;
    }

    /* the list of samples */
    if (fn_3_19C94() == 11) {
        p = lbl_1_rodata_26F8;
        p.image = 12;
        p.x = 320.0f;
        p.y = 240.0f;
        p.z = 25.0f;
        p.flags = 10;
        fn_1_50A90(&p, 7, 7, 429, 340);
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 5; j++) {
                image = fn_3_1402C(TOOLKIT.sample_top + i * 5 + j);
                if (image) {
                    p = lbl_1_rodata_26F8;
                    p.x = j * 75 + 139;
                    p.y = i * 72 + 100;
                    p.scale_y = 1.02f;
                    if (fn_1_A5DC4()) {
                        p.scale_x = 1.01f;
                    } else {
                        p.scale_x = 1.02f;
                    }
                    p.z = 20.0f;
                    p.flags = 5;
                    fn_1_4FC50(&p, 5, 64, 64, image);
                }
            }
        }
        xoff = TOOLKIT.sample_col * 75;
        yoff = TOOLKIT.sample_row * 72;
        p = lbl_1_rodata_26F8;
        p.image = TOOLKIT_IMAGE(0x8604);
        p.x = xoff + 125;
        p.y = yoff + 86;
        p.z = 20.0f;
        p.flags = 5;
        fn_1_4F734(&p);
        p.x = xoff + 188;
        p.y = yoff + 86;
        p.z = 20.0f;
        p.flags = 0x80005;
        fn_1_4F734(&p);
        p.x = xoff + 125;
        p.y = yoff + 151;
        p.z = 20.0f;
        p.flags = 0x100005;
        fn_1_4F734(&p);
        p.x = xoff + 188;
        p.y = yoff + 151;
        p.z = 20.0f;
        p.flags |= 0x80000;
        fn_1_4F734(&p);

        /* the arrows for more rows above and below */
        if (TOOLKIT.sample_top - 5 >= 0) {
            pulse = 0.4f * lbl_8006D188(32768.0f * (TOOLKIT.arrow_up / 10.0f));
            p = lbl_1_rodata_26F8;
            p.scale_y = p.scale_x = 1.0f + pulse;
            p.alpha = 1.0f - pulse;
            p.image = 0x8901;
            p.x = 320.0f;
            p.y = 81.0f;
            p.z = 20.0f;
            p.rotation_z = -0x4000;
            p.flags = 10;
            fn_1_4F734(&p);
            if (TOOLKIT.arrow_up < 10) {
                TOOLKIT.arrow_up++;
            }
        }
        if (TOOLKIT.sample_top + 20 < fn_3_14064()) {
            pulse = 0.4f * lbl_8006D188(32768.0f * (TOOLKIT.arrow_down / 10.0f));
            p = lbl_1_rodata_26F8;
            p.scale_y = p.scale_x = 1.0f + pulse;
            p.alpha = 1.0f - pulse;
            p.image = 0x8901;
            p.x = 320.0f;
            p.y = 399.0f;
            p.z = 20.0f;
            p.rotation_z = 0x4000;
            p.flags = 10;
            fn_1_4F734(&p);
            if (TOOLKIT.arrow_down < 10) {
                TOOLKIT.arrow_down++;
            }
        }

        /* "Load a sample?" */
        /* MWCC intrinsic __rlwnm: no C form emits retail's rlwnm (measured; owner 2026-12-04). */
        if (PPC_RLWNM(TOOLKIT.flags, 2, 31, 31)) {
            p = lbl_1_rodata_26F8;
            p.image = 12;
            p.x = 320.0f;
            p.y = 248.0f;
            p.z = 18.0f;
            p.alpha = 1.0f;
            p.flags = 10;
            fn_1_50A90(&p, 7, 7, 360, 68);
            fn_1_49410();
            fn_1_4955C(0.8f, 0.8f);
            fn_1_496FC(320.0f, 240.0f);
            fn_1_4954C(12.0f);
            fn_1_495C8(9);
            fn_1_495B0(0x80000000);
            if (lbl_801A66B4 != 5) {
                fn_1_49590(0.5f);
#if VERSION == VERSION_PAL
                if (lbl_801A66B4 == 2) {
                    fn_1_496FC(320.0f, 232.0f);
                    fn_1_4955C(0.65f, 0.65f);
                }
#endif
            }
            fn_1_4AE0C("%s\n", lbl_3_data_3C94[2][lbl_801A66B4]);
            DRAW_YES_NO();
        }
    }

    if (fn_3_19C94() == 13 || fn_3_19C94() == 14) {
        fn_3_146BC(time);
    }
}

void fn_3_19C50(void) {
    fn_1_46B4(__OSCurrHeap, lbl_3_bss_A2454, "toolkit.c", VERSION_SELECT(0x294, 0x297, 0x294));
}

u8 fn_3_19C94(void) {
    return TOOLKIT.tool;
}

void fn_3_19CA4(void) {
    TOOLKIT.mode = 0x80000000;
}

void fn_3_19CB8(void) {
    TOOLKIT.mode = 0x20000000;
}

void fn_3_19CCC(void) {
    TOOLKIT.mode = 0x40000000;
}

u8 fn_3_19CE0(void) {
    return TOOLKIT.mode == 0x80000000 || TOOLKIT.mode == 0x40000000;
}

/* the tools, rows of lbl_3_data_3738 */

/* 0: draw */
void fn_3_19D14(EmblemEditor *editor) {
    fn_3_1AB34(editor->canvas, editor->x, editor->y, editor->color);
}

void fn_3_19D50(void) {
    TOOLKIT.pen = (TOOLKIT.pen + 1) % 5;
}

/* 1: erase */
void fn_3_19D88(EmblemEditor *editor) {
    GXColor clear = {0, 0, 0, 0};

    fn_3_1AB34(editor->canvas, editor->x, editor->y, clear);
}

/* 10: flip */
void fn_3_19DC8(EmblemEditor *editor) {
    editor->color = color_picker_get_color();
    if ((editor->turn & 0x80000000) | (editor->turn & 0x40000000)) {
        fn_3_1ADA4(editor->canvas, 0, 0, 64, 64);
    } else if (editor->turn & 0x30000000) {
        fn_3_1AE40(editor->canvas, 0, 0, 64, 64);
    }
}

/* 9: rotate */
void fn_3_19E40(EmblemEditor *editor) {
    editor->color = color_picker_get_color();
    if (editor->turn & 0x20000000) {
        fn_3_1AEE4(editor->canvas, 0, 0, 64, 64);
    } else if (editor->turn & 0x10000000) {
        fn_3_1B008(editor->canvas, 0, 0, 64, 64);
    }
}

/* 5: rectangle */
void fn_3_19EB8(EmblemEditor *editor) {
    fn_3_1ABD8(editor->canvas, editor->start_x, editor->start_y, editor->x, editor->y, editor->color);
}

/* 8: filled rectangle */
void fn_3_19EFC(EmblemEditor *editor) {
    fn_3_1ACE4(editor->canvas, editor->start_x, editor->start_y, editor->x, editor->y, editor->color);
}

/* 2: fill */
void fn_3_19F40(EmblemEditor *editor) {
    fn_3_1B130(editor->canvas, editor->x, editor->y, editor->color);
}

GXColor fn_3_19F7C(u8 *canvas, s16 x, s16 y) {
    return emblem_canvas_get_pixel(canvas, x, y);
}

/* 3: line */
void fn_3_19F9C(EmblemEditor *editor) {
    fn_3_1B4BC(editor->canvas, editor->start_x, editor->start_y, editor->x, editor->y, editor->color);
}

/* 4: circle */
void fn_3_19FE0(EmblemEditor *editor) {
    fn_3_1BA20(editor->canvas, editor->start_x, editor->start_y, editor->x, editor->y, editor->color);
}

/* 7: filled circle */
void fn_3_1A024(EmblemEditor *editor) {
    fn_3_1BF08(editor->canvas, editor->start_x, editor->start_y, editor->x, editor->y, editor->color);
}

/* 16: save the emblem */
void fn_3_1A068(EmblemEditor *editor) {
    if (lbl_3_bss_A2458[0]) {
        emb_memcard_start_save();
        lbl_3_bss_A2458[0] = 0;
    } else if (lbl_3_bss_A179C != 0) {
        emb_memcard_cleanup();
        lbl_3_bss_A2458[0] = 1;
        TOOLKIT.mode = 0x40000000;
        TOOLKIT.tool = 0;
        lbl_3_bss_A179C = 0;
    } else {
        emb_memcard_update();
    }
}

/* 15: load an emblem */
void fn_3_1A0F4(EmblemEditor *editor) {
    if (lbl_3_bss_A2458[0]) {
        fn_80008BA8(lbl_3_bss_A2454, editor->canvas, 0x2000);
        emb_memcard_start_load();
        lbl_3_bss_A2458[0] = 0;
    } else if (lbl_3_bss_A179C != 0) {
        emb_memcard_cleanup();
        lbl_3_bss_A2458[0] = 1;
        TOOLKIT.mode = 0x40000000;
        TOOLKIT.tool = 0;
        lbl_3_bss_A179C = 0;
        if (memcmp(lbl_3_bss_A2454, editor->canvas, 0x2000) != 0) {
            fn_3_1445C();
        }
    } else {
        emb_memcard_update();
    }
}

/* 6: zoom */
void fn_3_1A1B8(EmblemEditor *editor) {
    customize_editor_cycle_zoom();
}

/* 13: undo */
void fn_3_1A1D8(EmblemEditor *editor) {
    if (PAD_BIT(PAD.repeat.buttons, 8)) {
        if (!fn_3_1441C()) {
            fn_3_141A8(0x80000000);
        }
    }
    if (PAD_BIT(PAD.pressed.buttons, 9)) {
        TOOLKIT.mode = 0x40000000;
        TOOLKIT.tool = 0;
    }
}

/* 14: redo */
void fn_3_1A264(EmblemEditor *editor) {
    if (PAD_BIT(PAD.repeat.buttons, 8)) {
        if (!fn_3_1443C()) {
            fn_3_141A8(0x40000000);
        }
    }
    if (PAD_BIT(PAD.repeat.buttons, 9)) {
        TOOLKIT.mode = 0x40000000;
        TOOLKIT.tool = 0;
    }
}

/* 17: quit, after a question */
void fn_3_1A2EC(EmblemEditor *editor) {
    if (PAD_BIT(PAD.repeat.buttons, 0) || PAD_BIT(PAD.repeat.analog, 0)) {
        if (!TOOLKIT.yes) {
            sound_se_play(0xA9010000);
        }
        TOOLKIT.yes = 1;
    }
    if (PAD_BIT(PAD.repeat.buttons, 1) || PAD_BIT(PAD.repeat.analog, 1)) {
        if (TOOLKIT.yes) {
            sound_se_play(0xA9010000);
        }
        TOOLKIT.yes = 0;
    }
    if (PAD_BIT(PAD.pressed.buttons, 8) && TOOLKIT.yes) {
        sound_se_play(0xA9150400);
        TOOLKIT.mode = 0x40000000;
        TOOLKIT.tool = 0;
        fn_3_14008();
        TOOLKIT.yes = 0;
    }
    if (PAD_BIT(PAD.pressed.buttons, 9) || (!TOOLKIT.yes && PAD_BIT(PAD.pressed.buttons, 8))) {
        sound_se_play(0xA9150500);
        TOOLKIT.mode = 0x40000000;
        TOOLKIT.tool = 0;
        TOOLKIT.flags &= ~0x40000000;
    }
}

/* 12: erase the emblem, after a question */
void fn_3_1A488(EmblemEditor *editor) {
    if (PAD_BIT(PAD.repeat.buttons, 0) || PAD_BIT(PAD.repeat.analog, 0)) {
        if (!TOOLKIT.yes) {
            sound_se_play(0xA9010000);
        }
        TOOLKIT.yes = 1;
    }
    if (PAD_BIT(PAD.repeat.buttons, 1) || PAD_BIT(PAD.repeat.analog, 1)) {
        if (TOOLKIT.yes) {
            sound_se_play(0xA9010000);
        }
        TOOLKIT.yes = 0;
    }
    if (PAD_BIT(PAD.pressed.buttons, 8) && TOOLKIT.yes) {
        GXColor clear = {0, 0, 0, 0};

        sound_se_play(0xA9150400);
        TOOLKIT.mode = 0x40000000;
        TOOLKIT.tool = 0;
        emblem_canvas_fill_rect(fn_3_1401C(), 0, 0, 64, 64, clear);
        TOOLKIT.yes = 0;
        fn_3_1445C();
    }
    if (PAD_BIT(PAD.pressed.buttons, 9) || (!TOOLKIT.yes && PAD_BIT(PAD.pressed.buttons, 8))) {
        sound_se_play(0xA9150500);
        TOOLKIT.mode = 0x40000000;
        TOOLKIT.tool = 0;
    }
}

/* the question of the sample list is open */
/* MWCC intrinsic __rlwnm: no C form emits retail's rlwnm (measured; owner 2026-12-04). */
#define SAMPLE_QUESTION() PPC_RLWNM(TOOLKIT.flags, 2, 31, 31)

/* 11: load a sample, after a question */
void fn_3_1A648(EmblemEditor *editor) {
    u8 *canvas;
    u8 *sample;

    if (PAD_BIT(PAD.repeat.buttons, 0) || PAD_BIT(PAD.repeat.analog, 0)) {
        if (SAMPLE_QUESTION()) {
            if (!TOOLKIT.yes) {
                sound_se_play(0xA9010000);
            }
            TOOLKIT.yes = 1;
        } else if (TOOLKIT.sample_col != 0) {
            sound_se_play(0xA9150600);
            TOOLKIT.sample_col--;
        }
    }
    if (PAD_BIT(PAD.repeat.buttons, 1) || PAD_BIT(PAD.repeat.analog, 1)) {
        if (SAMPLE_QUESTION()) {
            if (TOOLKIT.yes) {
                sound_se_play(0xA9010000);
            }
            TOOLKIT.yes = 0;
        } else if (TOOLKIT.sample_col < 4) {
            if (TOOLKIT.sample_top + TOOLKIT.sample_row * 5 + TOOLKIT.sample_col + 1 < fn_3_14064()) {
                sound_se_play(0xA9150600);
                TOOLKIT.sample_col++;
            }
        }
    }
    if (PAD_BIT(PAD.repeat.buttons, 3) || PAD_BIT(PAD.repeat.analog, 3)) {
        if (!SAMPLE_QUESTION()) {
            if (TOOLKIT.sample_row != 0) {
                sound_se_play(0xA9150600);
                TOOLKIT.sample_row--;
            } else if (TOOLKIT.sample_top - 5 >= 0) {
                sound_se_play(0xA9150600);
                TOOLKIT.arrow_down = 10;
                TOOLKIT.arrow_up = 0;
                TOOLKIT.sample_top -= 5;
            }
        }
    }
    if (PAD_BIT(PAD.repeat.buttons, 2) || PAD_BIT(PAD.repeat.analog, 2)) {
        if (!SAMPLE_QUESTION()) {
            if (TOOLKIT.sample_top + 20 < fn_3_14064()) {
                if (TOOLKIT.sample_row < 3) {
                    sound_se_play(0xA9150600);
                    TOOLKIT.sample_row++;
                } else {
                    sound_se_play(0xA9150600);
                    TOOLKIT.arrow_up = 10;
                    TOOLKIT.arrow_down = 0;
                    TOOLKIT.sample_top += 5;
                    if (TOOLKIT.sample_col + TOOLKIT.sample_row * 5 + TOOLKIT.sample_top >= fn_3_14064()) {
                        TOOLKIT.sample_row--;
                    }
                }
            } else if (TOOLKIT.sample_row < 3) {
                if (TOOLKIT.sample_col + (TOOLKIT.sample_row + 1) * 5 + TOOLKIT.sample_top < fn_3_14064()) {
                    sound_se_play(0xA9150600);
                    TOOLKIT.sample_row++;
                }
            }
        }
    }
    if (PAD_BIT(PAD.pressed.buttons, 8)) {
        canvas = fn_3_1401C();
        sample = fn_3_1402C(TOOLKIT.sample_top + TOOLKIT.sample_col + TOOLKIT.sample_row * 5);
        if (!SAMPLE_QUESTION()) {
            TOOLKIT.flags |= 0x40000000;
        } else if (TOOLKIT.yes) {
            if (sample) {
                fn_80008BA8(canvas, sample, 0x2000);
            } else {
                fn_80008BEC(canvas, 0, 1);
            }
            TOOLKIT.flags &= ~0x40000000;
            TOOLKIT.mode = 0x40000000;
            TOOLKIT.tool = 0;
            TOOLKIT.yes = 0;
            fn_3_1445C();
            sound_se_play(0xA9150400);
        } else {
            TOOLKIT.flags &= ~0x40000000;
            TOOLKIT.yes = 0;
        }
    }
    if (PAD_BIT(PAD.pressed.buttons, 9)) {
        if (SAMPLE_QUESTION()) {
            TOOLKIT.flags &= ~0x40000000;
            TOOLKIT.yes = 0;
        } else {
            TOOLKIT.yes = 0;
            sound_se_play(0xA9150500);
            TOOLKIT.mode = 0x40000000;
            TOOLKIT.tool = 0;
        }
    }
}

/* draws the pen, a square of 1 to 9 pixels around (x, y) */
void fn_3_1AB34(u8 *canvas, s16 x, s16 y, GXColor color) {
    u16 size;
    s32 half;
    s16 i;

    size = TOOLKIT.pen * 2 + 1;
    half = size;
    half /= 2;
    for (i = -half; i <= half; i++) {
        emblem_canvas_draw_hline_clipped(canvas, x - half, y + i, size, color);
    }
}

/* orders two corners: (x0, y0) becomes the upper left one.
 * F-Zero AX (GFZJ8P Rev C, customize module) has it as a function of its own, 0x900128E8, with the same four callers. */
static inline void order_corners(s16 *x0, s16 *y0, s16 *x1, s16 *y1) {
    s16 temp;

    if (*x0 > *x1) {
        temp = *x0;
        *x0 = *x1;
        *x1 = temp;
    }
    if (*y0 > *y1) {
        temp = *y0;
        *y0 = *y1;
        *y1 = temp;
    }
}

/* draws a rectangle with the pen */
void fn_3_1ABD8(u8 *canvas, s16 x0, s16 y0, s16 x1, s16 y1, GXColor color) {
    order_corners(&x0, &y0, &x1, &y1);
    fn_3_1B4BC(canvas, x0, y0, x1, y0, color);
    fn_3_1B4BC(canvas, x0, y1, x1, y1, color);
    fn_3_1B4BC(canvas, x0, y0, x0, y1, color);
    fn_3_1B4BC(canvas, x1, y0, x1, y1, color);
}

/* fills a rectangle, line by line with the pen */
void fn_3_1ACE4(u8 *canvas, s16 x0, s16 y0, s16 x1, s16 y1, GXColor color) {
    s16 height;
    s16 i;

    order_corners(&x0, &y0, &x1, &y1);
    height = y1 - y0;
    for (i = 0; i <= height; i++) {
        fn_3_1B4BC(canvas, x0, y0 + i, x1, y0 + i, color);
    }
}

/* flips a rectangle upside down: swaps its rows in pairs, from the outside in */
void fn_3_1ADA4(u8 *canvas, s16 left, s16 top, s16 right, s16 bottom) {
    s16 i;
    s16 half;

    half = (bottom - top) / 2;
    for (i = 0; i < half; i++) {
        emblem_canvas_swap_hline(canvas, left, top + i, right - left, left, bottom - i - 1);
    }
}

/* flips a rectangle left to right */
void fn_3_1AE40(u8 *canvas, s16 left, s16 top, s16 right, s16 bottom) {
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
void fn_3_1AEE4(u8 *canvas, s16 left, s16 top, s16 right, s16 bottom) {
    s16 y;
    s16 x;

    for (y = top; y < bottom; y++) {
        for (x = left; x < right; x++) {
            emblem_canvas_set_pixel(lbl_3_bss_A2454, y, bottom - 1 - x, emblem_canvas_get_pixel(canvas, x, y));
        }
    }
    canvas_copy(canvas, left, top, right, bottom, lbl_3_bss_A2454);
}

/* rotates a rectangle to the right, through the second canvas */
void fn_3_1B008(u8 *canvas, s16 left, s16 top, s16 right, s16 bottom) {
    s16 y;
    s16 x;

    for (y = top; y < bottom; y++) {
        for (x = left; x < right; x++) {
            emblem_canvas_set_pixel(lbl_3_bss_A2454, right - 1 - y, x, emblem_canvas_get_pixel(canvas, x, y));
        }
    }
    canvas_copy(canvas, left, top, right, bottom, lbl_3_bss_A2454);
}

#define SAME_COLOR(p, q) ((p).r == (q).r && (p).g == (q).g && (p).b == (q).b && (p).a == (q).a)

/* scanline flood fill of the area that has the colour of the pixel at (x, y) */
void fn_3_1B130(u8 *canvas, s16 x, s16 y, GXColor color) {
    s16 queue_x[0x1000];
    s16 queue_y[0x1000];
    GXColor pixel;
    GXColor target;
    s16 left;
    s16 right;
    s16 head = 0;
    s16 tail = 1;

    target = emblem_canvas_get_pixel(canvas, x, y);
    fn_80008BEC(queue_x, 0xFF, sizeof(queue_x));
    fn_80008BEC(queue_y, 0xFF, sizeof(queue_y));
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
void fn_3_1B4BC(u8 *canvas, s16 x0, s16 y0, s16 x1, s16 y1, GXColor color) {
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
            fn_3_1AB34(canvas, x0, i, color);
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
            fn_3_1AB34(canvas, i, y0, color);
        }
    } else {
        slope = (f32)(y1 - y0) / (x1 - x0);
        error = 0.0f;
        fn_3_1AB34(canvas, x0, y0, color);
        if (slope < 0.0f) {
            if (x0 > x1) {
                s16 temp = x0;
                x0 = x1;
                x1 = temp;
                temp = y0;
                y0 = y1;
                y1 = temp;
            }
            while (x0 < x1) {
                if (slope > -1.0f) {
                    fn_3_1AB34(canvas, x0, y0, color);
                }
                error -= slope;
                x0++;
                while (error > 0.5) {
                    error -= 1.0f;
                    y0--;
                    fn_3_1AB34(canvas, x0, y0, color);
                }
            }
        } else {
            order_corners(&x0, &y0, &x1, &y1);
            while (x0 < x1) {
                if (slope < 1.0f) {
                    fn_3_1AB34(canvas, x0, y0, color);
                }
                error += slope;
                x0++;
                while (error > 0.5) {
                    error -= 1.0f;
                    y0++;
                    fn_3_1AB34(canvas, x0, y0, color);
                }
            }
        }
    }
}

/* draws a circle with the pen: centre (x0, y0), through (x1, y1) */
void fn_3_1BA20(u8 *canvas, s16 x0, s16 y0, s16 x1, s16 y1, GXColor color) {
    s32 dx = x1 - x0;
    s32 dy = y1 - y0;
    s16 radius;
    f32 scale;
    f32 k;
    s16 x;
    s16 y;
    s16 d1;
    s16 d2;

    radius = PPC_ABS(dx) > PPC_ABS(dy) ? PPC_ABS(dx) : PPC_ABS(dy);
    k = lbl_8006D118(&scale, 1.0f);
    x = radius * k;
    d1 = 2.0f + (1.0f + -2.0f * scale * radius);
    d2 = 1.0f + (2.0f + -4.0f * scale * radius);
    y = 0;
    while (x >= 0) {
        fn_3_1AB34(canvas, x0 + x, y0 + y, color);
        fn_3_1AB34(canvas, x0 - x, y0 + y, color);
        fn_3_1AB34(canvas, x0 + x, y0 - y, color);
        fn_3_1AB34(canvas, x0 - x, y0 - y, color);
        if (d1 < 0) {
            y++;
            d1 = d1 + (2.0f + 4.0f * y);
            d2 = d2 + 4.0f * y;
        } else if (d2 >= 0) {
            x--;
            d1 = d1 - 4.0f * x;
            d2 = d2 - (4.0f * x - 2.0f);
        } else {
            y++;
            x--;
            d1 = d1 + (2.0f + (4.0f * y - 4.0f * x));
            d2 = d2 + (2.0f + (4.0f * y - 4.0f * x));
        }
    }
}

/* fills a circle with the pen: centre (x0, y0), through (x1, y1) */
void fn_3_1BF08(u8 *canvas, s16 x0, s16 y0, s16 x1, s16 y1, GXColor color) {
    s32 dx = x1 - x0;
    s32 dy = y1 - y0;
    s16 radius;
    f32 scale;
    f32 k;
    s16 x;
    s16 y;
    s16 d1;
    s16 d2;

    radius = PPC_ABS(dx) > PPC_ABS(dy) ? PPC_ABS(dx) : PPC_ABS(dy);
    k = lbl_8006D118(&scale, 1.0f);
    x = radius * k;
    d1 = 2.0f + (1.0f + -2.0f * scale * radius);
    d2 = 1.0f + (2.0f + -4.0f * scale * radius);
    y = 0;
    while (x >= 0) {
        fn_3_1B4BC(canvas, x0 - x, y0 - y, x0 + x, y0 - y, color);
        fn_3_1B4BC(canvas, x0 - x, y0 + y, x0 + x, y0 + y, color);
        if (d1 < 0) {
            y++;
            d1 = d1 + (2.0f + 4.0f * y);
            d2 = d2 + 4.0f * y;
        } else if (d2 >= 0) {
            x--;
            d1 = d1 - 4.0f * x;
            d2 = d2 - (4.0f * x - 2.0f);
        } else {
            y++;
            x--;
            d1 = d1 + (2.0f + (4.0f * y - 4.0f * x));
            d2 = d2 + (2.0f + (4.0f * y - 4.0f * x));
        }
    }
}

#if VERSION == VERSION_PAL
/* GFZP01 only: the yes/no line of a question, which GFZE01 prints in place in fn_3_18960 */
void fn_3_1C364(Toolkit *toolkit, f32 scale_x, f32 scale_y, s32 language) {
    if (language != 5) {
        fn_1_496FC(320.0f, 260.0f);
    }
    fn_1_495C8(9);
    fn_1_4955C(scale_x, scale_y);
    fn_1_4AE0C("%s%s%s   %s%s%s\n", toolkit->yes ? "/bcfff200/" : "/bcffffff/", lbl_3_data_3C94[3][lbl_801A66B4],
               "/bcffffff/", toolkit->yes ? "/bcffffff/" : "/bcfff200/", lbl_3_data_3C94[4][lbl_801A66B4],
               "/bcffffff/");
}
#endif
