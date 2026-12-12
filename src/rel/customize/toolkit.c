/* Built with -fp_contract off (TU-wide build setting, MWCC's default; SMB1's game code from the same engine builds this way). */
#include "types.h"
#include "rel/customize/globals.h"
#include "rel/customize/toolkit_render.h"
#include "ppc_intrinsics.h"
#include "rel/customize/toolkit.h"
#include "font.h"
#include "game/pad.h"
#include "version.h"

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





struct fn_3_1A1D8_lbl_1_bss_9F8_0_E20 {
    u8 pad_0[0x10];
    u16 unk_10;
    u8 pad_12[0x2];
};

struct fn_3_1A1D8_lbl_1_bss_9F8 {
    struct fn_3_1A1D8_lbl_1_bss_9F8_0_E20 unk_0[1];
};

struct fn_3_1A264_lbl_1_bss_9F8_10_E20 {
    u16 unk_0;
    u8 pad_2[0x12];
};

struct fn_3_1A264_lbl_1_bss_9F8 {
    u8 pad_0[0x10];
    struct fn_3_1A264_lbl_1_bss_9F8_10_E20 unk_10[1];
};

typedef struct {
    u8 pad_0[0x8];
    u16 unk_8;
    u8 pad_A[0x6];
    u16 unk_10;
    u16 unk_12;
} PadInput;

typedef struct { u32 c; } Col4;

typedef struct {
    u32 type;
    f32 x;
    f32 y;
    f32 z;
    f32 a;
    f32 b;
    u8 pad18[0x18];
    u32 mode;
    u8 pad34[8];
    u32 color;
    u8 pad40[0x18];
} Packet16E14;




typedef unsigned long fn_3_1BF08_u32;

typedef float fn_3_1BF08_f32;

typedef signed short fn_3_1BF08_s16;

typedef unsigned char fn_3_1BF08_u8;

typedef unsigned short fn_3_1BF08_u16;




typedef struct {
    u8 r, g, b, a;
} QColor;

typedef struct fn_3_1B130_Rgba {
    u8 r, g, b, a;
} fn_3_1B130_Rgba;

typedef struct { u32 rgba; } LineColor;

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct {
    u32 flags;
    u8 pad[0x1c];
} fn_3_1F81C_CustomizeEntry;

typedef struct CustomizeObject CustomizeObject;

struct CustomizeObject {
    u8 pad0[0x18];
    u16 count;
    u8 pad1[0x26];
    fn_3_1F81C_CustomizeEntry entries[1];
    u8 pad2[0xc];
    f32 value;
};

typedef double fn_3_1BF08_f64;

typedef signed long fn_3_1BF08_s32;

typedef struct Sig_fn_1_87610_Fn187610Data {
u8 pad_000[2]; s8 field_002; u8 pad_003[0x205]; u8 field_208[0x120];
} Sig_fn_1_87610_Fn187610Data;
extern const FontDrawPacket lbl_1_rodata_26F8;
extern void fn_1_49410(void);
extern void fn_1_495B0(u32 value);
extern void fn_1_495C8(u8 value);
extern void fn_1_496FC(f32 value1, f32 value2);
extern void fn_1_4954C(f32 value);
extern void fn_1_49590(f32 value);
extern void fn_1_4955C(f32 value1, f32 value2);
extern void fn_1_50A90(void *arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4);
extern s8 fn_1_A5DC4(void);
extern s32 fn_1_4FC50(const FontDrawPacket *obj, u32 format, u16 width, u16 height, void *pixels);
extern f32 lbl_8006D188(u32);
extern u8 fn_3_19C94(void);
extern u8 *fn_3_14074(void);
extern u32 lbl_3_bss_A1798;
extern s32 lbl_801A66B4;
extern u32 fn_3_1402C(u8 index);
extern u32 fn_3_14064(void);
extern void fn_3_146BC();
extern u32 lbl_801A6410;
extern void fn_1_46B4(u32 heap, u32 allocation, const char *file, int line);
extern void fn_3_1ABD8(void *arg0, s16 x1, s16 y1, s16 x2, s16 y2, u32 *value);
extern void fn_3_1B130(void *data, s16 x, s16 y, fn_3_1B130_Rgba color);
extern fn_3_1B130_Rgba fn_3_149AC(void *, s16, s16);
extern void fn_3_1BA20(void *, s16, s16, s16, s16, s32 *);
extern void fn_3_1BF08(void *data, fn_3_1BF08_s16 x1, fn_3_1BF08_s16 y1, fn_3_1BF08_s16 x2, fn_3_1BF08_s16 y2, fn_3_1BF08_u32 *color);
extern void fn_3_BD98(void);
extern void fn_3_BEF0(void);
extern void fn_3_BE88(void);
extern void fn_3_156A8(void);
extern PadInput lbl_1_bss_9F8[];
extern void fn_3_15240(u8 *canvas, s16 x0, s16 y0, u16 n, s16 x1, s16 y1);
extern void fn_3_1AB34(void *obj, s16 start, s16 base, u32 *items);
extern u32 fn_3_17820();
extern void fn_3_1ADA4(void *canvas, s16 left, s16 top, s16 right, s16 bottom);
extern void fn_3_1AE40(void *arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4);
extern void fn_3_1AEE4(void *data, u32 x1, u32 y1, u32 x2, u32 y2);
extern void fn_3_1B008(void *data, s16 x1, s16 y1, u32 x2, u32 y2);
extern void fn_3_BE10(void);
extern void fn_3_1445C(void);
extern void fn_80008BA8(void *dst, void *src, u32 size);
extern s32 memcmp(u32 arg0, u32 arg1, u32 arg2);
extern void fn_3_141A8(u32 flags);
extern u8 fn_3_1441C(void);
extern u8 fn_3_1443C(void);
extern void fn_3_1B4BC(void *dst, s16 x0, s16 y0, s16 x1, s16 y1, LineColor *color);
extern void fn_3_14E18(u8 *canvas, s16 x0, s16 y0, s16 x1, s16 y1);
extern void fn_3_14794(u8 *canvas, s16 x, s16 y, const u8 *color);
extern void fn_3_146C0(void *, s16, s16, s16, void *);
extern void fn_80008BEC(void *dest, int value, u32 size);
extern s32 fn_1_45D0();
extern void fn_3_169B8(void);
extern u8 fn_3_14600(void);
extern void fn_3_19F7C(void *a, s16 b, s16 c);
extern void fn_3_17830(void);
extern void fn_3_177AC(GXColor color);
extern void fn_3_16FD0(void *arg0);
extern void fn_3_19CA4(void);
extern void fn_3_19CCC(void);
extern void DCInvalidateRange(void *, u32);
extern void DCStoreRange(void *, u32);
extern void fn_1_A2D84(u32 arg0);
extern u8 lbl_3_bss_A2408[8];
extern void fn_3_19CB8(void);
extern void fn_3_15620(void);
extern void fn_3_1560C(void);
extern const Col4 lbl_3_rodata_5B8;
extern const Col4 lbl_3_rodata_5BC;
extern void fn_1_A9868(void);
extern void fn_1_A9FFC(s16 x, s16 y, s16 w, s16 h, GXColor color);
extern void fn_1_AA538(void);
extern void fn_1_4E0F4(void);
extern u8 lbl_3_rodata_538[];
extern Col4 lbl_3_rodata_5EC;
extern void fn_3_17100(void);
extern const f32 lbl_3_rodata_5FC[3];
extern void fn_1_517EC(FontDrawPacket *p, s16 x, s16 y, s16 width, s16 height, s16 texture_width, s16 texture_height);
extern void fn_3_14008(void);
extern u32 fn_3_1401C(void);
extern u32 fn_3_152BC(u32, u32, u32, u32, u32, void *);
extern u16 fn_1_A5DB0(void);
extern void fn_1_50164(f32 a, f32 b, f32 c, f32 d);
extern void fn_1_495A0(f32 value);
extern void fn_1_4966C(f32 value1, f32 value2);
extern void fn_8006F038(Vec3 *arg0, Vec3 *arg1, s16 arg2);
extern void lbl_8006DCDC(void);
extern void fn_1_F7870(u32 value);
extern void lbl_8006DCA4(void);
extern void lbl_8006E0B4(f32, f32, f32);
extern void mathutil_mtxA_rotate_x(s32);
extern void mathutil_mtxA_rotate_y(s32);
extern u32 fn_1_56018(s32 enable);
extern void lbl_8006D784(void *);
extern void fn_1_560F0(s32 index, void *mtx);
extern void fn_80072558(void);
extern void fn_1_55210(void *value);
extern void lbl_8006DB74(void*);
extern void fn_1_151BDC(u32 value);
extern void fn_1_14E2DC(void *parts, s16 index, f32 alpha);
extern void lbl_8006DBAC(Vec3 *);
extern void fn_1_FCFA4(void *arg0);
extern void fn_1_50190(void *arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5);
extern s32 fn_3_1FF7C(void);
extern s32 fn_3_837C(s16 arg0);
extern void fn_3_23A1C(s16 arg0,u32 arg1,u32 arg2,s16 arg3,s32 arg4);
extern void fn_3_26A34(s16 x, s16 y, s16 z);
extern void fn_1_133DBC(void* arg0);
extern void fn_1_8D1EC(void *, s32 (*)(u32), void *);
extern void fn_1_134AD4(void);
extern void fn_1_13ABA8(u32 arg0);
extern void fn_1_138120(void* arg0);
extern void fn_1_4965C(u8 value);
extern void fn_1_49748(f32 value);
extern char * fn_1_14EA74(s16 arg0, char *arg1, s16 arg2);
extern f32 fn_1_A6FE8(void);
extern s32 fn_3_1EFE4(void);
extern u32 lbl_801A66C0[1];
extern void fn_3_2A2F8(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s32 arg4);
extern void fn_3_7A08(s16 *arg0, s16 *arg1, int arg2);
extern void fn_3_225F8(s16 arg0, s16 arg1, s16 arg2);
extern void fn_1_54278(u32 arg0, u32 arg1);
extern void fn_1_5428C(f32 value);
extern void fn_1_53BD8(u8 *color, f32 a, f32 b, f32 c, f32 d, f32 e);
extern void fn_1_495FC(void);
extern void fn_3_2B778(s32 x, s32 y, s16 z, s16 idx, s32 selected);
extern f32 lbl_8006D118(f32 *, f32);
extern const f32 lbl_3_rodata_990[297];
extern u32 fn_1_870BC(u32,u32,Sig_fn_1_87610_Fn187610Data*,u32,u32,f32);
extern void fn_1_5621C(f32 r, f32 g, f32 b, f32 a);
extern void lbl_8006D7DC(void*);
extern void lbl_8006DFE8(void*);
extern void lbl_8006E14C(f32);
extern s32 fn_3_1EC2C(void);
extern void fn_3_23724(s16 arg0, s16 arg1, s16 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6);
extern void fn_3_21300(s16 arg0, s16 arg1, s16 arg2);
extern u32 fn_1_151E20(u32 value, s16 index);
extern void fn_1_AA188(s16 x, s16 y, s16 w, s16 h, GXColor c0, GXColor c1, GXColor c2, GXColor c3);
extern s32 lbl_3_bss_24370;
extern f64 lbl_3_rodata_800;
extern void fn_1_51564(u16 first, u16 second, u16 third, u16 fourth, u16 fifth, u16 sixth);
extern void fn_1_5158C(FontDrawPacket *packet, u32 color, s16 x, s16 y);
extern int sprintf(char *s, const char *format, ...);
extern u8 fn_1_B7C00(void);
extern void fn_3_1ACE4(void *data, s16 first_a, s16 second_a, s16 first_b, s16 second_b, u32 *values);


typedef struct { u32 id; u32 image; u32 image2; u16 fade_values[1]; u16 pad; } Tool;

void fn_3_19D14();
void fn_3_19D88();
void fn_3_19F40();
void fn_3_19F9C();
void fn_3_19FE0();
void fn_3_19EB8();
void fn_3_1A1B8();
void fn_3_1A024();
void fn_3_19EFC();
void fn_3_19E40();
void fn_3_19DC8();
void fn_3_1A648();
void fn_3_1A488();
void fn_3_1A1D8();
void fn_3_1A264();
void fn_3_1A0F4();
void fn_3_1A068();
void fn_3_1A2EC();

Tool lbl_3_data_3618[18] = {
    { 0x00000000, TOOLKIT_IMAGE(0x8629), TOOLKIT_IMAGE(0x8617), {0}, 0 },
    { 0x00010000, TOOLKIT_IMAGE(0x8624), TOOLKIT_IMAGE(0x8612), {0}, 0 },
    { 0x00020000, TOOLKIT_IMAGE(0x8628), TOOLKIT_IMAGE(0x8616), {0}, 0 },
    { 0x00030000, TOOLKIT_IMAGE(0x8625), TOOLKIT_IMAGE(0x8613), {0}, 0 },
    { 0x00040000, TOOLKIT_IMAGE(0x8620), TOOLKIT_IMAGE(0x860E), {0}, 0 },
    { 0x00050000, TOOLKIT_IMAGE(0x8631), TOOLKIT_IMAGE(0x861D), {0}, 0 },
    { 0x00060000, TOOLKIT_IMAGE(0x8627), TOOLKIT_IMAGE(0x8615), {0}, 0 },
    { 0x00070000, TOOLKIT_IMAGE(0x8621), TOOLKIT_IMAGE(0x860F), {0}, 0 },
    { 0x00080000, TOOLKIT_IMAGE(0x8632), TOOLKIT_IMAGE(0x861E), {0}, 0 },
    { 0x00090000, TOOLKIT_IMAGE(0x862E), TOOLKIT_IMAGE(0x861A), {0}, 0 },
    { 0x000A0000, TOOLKIT_IMAGE(0x862D), TOOLKIT_IMAGE(0x8619), {0}, 0 },
    { 0x000B0000, TOOLKIT_IMAGE(0x862F), TOOLKIT_IMAGE(0x861B), {0}, 0 },
    { 0x000C0000, TOOLKIT_IMAGE(0x8622), TOOLKIT_IMAGE(0x8610), {0}, 0 },
    { 0x000D0000, TOOLKIT_IMAGE(0x8633), TOOLKIT_IMAGE(0x861F), {0}, 0 },
    { 0x000E0000, TOOLKIT_IMAGE(0x862C), TOOLKIT_IMAGE(0x8618), {0}, 0 },
    { 0x000F0000, TOOLKIT_IMAGE(0x8626), TOOLKIT_IMAGE(0x8614), {0}, 0 },
    { 0x00100000, TOOLKIT_IMAGE(0x8630), TOOLKIT_IMAGE(0x861C), {0}, 0 },
    { 0x00110000, TOOLKIT_IMAGE(0x8623), TOOLKIT_IMAGE(0x8611), {0}, 0 },
};

void (*lbl_3_data_3738[18])() = {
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

Obj_3_bss_A2438 lbl_3_bss_A2438;
u32 lbl_3_bss_A2454;
u8 lbl_3_bss_A2458[8];

static inline void InitCustomizeState(Obj_3_bss_A2438 *p) {
    p->unk_4 = 0x80000000;
    p->unk_C = 2;
    p->unk_12 = 0;
    p->unk_14 = 0;
    p->unk_15 = 0;
    p->unk_D = 0;
    p->unk_E = 0;
    p->unk_F = 0;
    p->unk_10 = 0;
    p->unk_18 = 0;
    p->unk_1A = 0;
}

void fn_3_1857C(void) {
    InitCustomizeState(&lbl_3_bss_A2438);
    lbl_3_bss_A2438.unk_0 = 0;
    lbl_3_bss_A2454 = fn_1_45D0(lbl_801A6410, 0x2000, "toolkit.c", VERSION_SELECT(0x8C, 0x8D, 0x8C));
    lbl_3_bss_A2458[0] = 1;
}

struct fn_3_156D0_Obj {
    u32 unk_0;
    u32 unk_4;
    u32 unk_8;
    s16 unk_C;
    s16 unk_E;
    s16 unk_10;
    s16 unk_12;
    u8 pad_14[8];
    u8 unk_1C;
    u8 pad_1D[3];
    void *unk_20;
};


struct fn_3_1552C_Obj {
    u8 pad[0x10];
    u16 width;
    u16 height;
};


struct Obj {
    u32 unk_0;
    u32 unk_4;
    u32 unk_8;
    s16 unk_C;
    s16 unk_E;
    s16 unk_10;
    s16 unk_12;
    u8 pad_14[8];
    u8 unk_1C;
    u8 pad_1D[3];
    void *unk_20;
};

typedef struct {
    u32 flags;
    u8 pad_4[0x18];
    u8 unk_1C;
} EditorObj;

typedef struct {
    u8 unk_0;
    u8 pad_1[0x3];
    u32 unk_4;
    u32 unk_8;
    u8 unk_C;
    u8 unk_D;
    u8 unk_E;
    u8 unk_F;
    u8 unk_10;
} EditorState;


typedef struct {
    u16 unk_0;
    u8 pad_2[0xE];
} MenuEntry;

typedef void (*EditorHandler)(EditorObj *);


/* pressed / repeat button words of the current pad slot (0x14-byte rows) */
#define PAD_PRESS() ((&lbl_1_bss_9F8[0].unk_10)[((EditorState *)&lbl_3_bss_A2438)->unk_0 * 10])
#define PAD_REPEAT() (lbl_1_bss_9F8[((EditorState *)&lbl_3_bss_A2438)->unk_0].unk_12)
#define BIT(word, n) (((word) >> (n)) & 1)

/* entry is within [lo, hi] (unsigned byte range test) */
#define ENTRY_IN(e, lo, hi) ((u8)((e) - (lo)) <= (hi) - (lo))


void fn_3_18614(void) {
    EditorObj *obj;
    EditorState *st;
    s32 mode;
    u8 entry;

    obj = (EditorObj *)fn_3_14074();
    mode = fn_3_19C94();
    obj->unk_1C = mode;
    if (((EditorState *)&lbl_3_bss_A2438)->unk_4 & 0x20000000) {
        return;
    }
    switch (mode) {
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
        (((EditorHandler *)&lbl_3_data_3738))[mode](obj);
        return;
    default:
        break;
    }

    /* Accepted shortcut: PAD_BIT (game/pad.h __rlwinm pad accessor). Retail reads the trigger word once as
     * `addi 8; lhzx` for both tests; a held local, a per-test plain read or the (&pad[0].unk_8)[port * 10] form all
     * fold to `add; lhz 8` (they needed opt_propagation off), per-test PAD_BIT matches. */
    if (PAD_BIT(lbl_1_bss_9F8[((EditorState *)&lbl_3_bss_A2438)->unk_0].unk_8, 8)) {
        fn_1_A2D84(0xA9150400);
        entry = (((MenuEntry *)&lbl_3_data_3618))[((EditorState *)&lbl_3_bss_A2438)->unk_F].unk_0;
        ((EditorState *)&lbl_3_bss_A2438)->unk_E = entry;
        if (entry == 6) {
            (((EditorHandler *)&lbl_3_data_3738))[((EditorState *)&lbl_3_bss_A2438)->unk_F](obj);
            return;
        }
        if (ENTRY_IN(entry, 11, 12) || ENTRY_IN(entry, 14, 17) || entry == 13) {
            return;
        }
        if (entry == 0 || entry == 1) {
            fn_3_19CB8();
            fn_3_15620();
        } else {
            fn_3_19CB8();
            fn_3_1560C();
        }
    } else if (PAD_BIT(lbl_1_bss_9F8[((EditorState *)&lbl_3_bss_A2438)->unk_0].unk_8, 9)) {
        fn_1_A2D84(0xA9150500);
        fn_3_19CCC();
        ((EditorState *)&lbl_3_bss_A2438)->unk_8 |= 0x40000000;
        obj->flags |= 0x10000000;
        ((EditorState *)&lbl_3_bss_A2438)->unk_10 = 0;
        ((EditorState *)&lbl_3_bss_A2438)->unk_E = 0x11;
        return;
    }

    if ((PAD_PRESS() & 1) || (PAD_REPEAT() & 1)) {
        if (((EditorState *)&lbl_3_bss_A2438)->unk_F % 3 != 0) {
            ((EditorState *)&lbl_3_bss_A2438)->unk_F--;
            fn_1_A2D84(0xA9150600);
        }
    }
    if (BIT(PAD_PRESS(), 1) || BIT(PAD_REPEAT(), 1)) {
        st = &(*((EditorState *)&lbl_3_bss_A2438));
        if (st->unk_F % 3 < 2) {
            fn_1_A2D84(0xA9150600);
            st->unk_F++;
        }
    }
    if (BIT(PAD_PRESS(), 3) || BIT(PAD_REPEAT(), 3)) {
        st = &(*((EditorState *)&lbl_3_bss_A2438));
        if (st->unk_F - 3 >= 0) {
            fn_1_A2D84(0xA9150600);
            st->unk_F -= 3;
        }
    }
    if (BIT(PAD_PRESS(), 2) || BIT(PAD_REPEAT(), 2)) {
        st = &(*((EditorState *)&lbl_3_bss_A2438));
        if (st->unk_F + 3 < 18) {
            fn_1_A2D84(0xA9150600);
            st->unk_F += 3;
        }
    }
}

typedef signed char s8;
typedef signed short s16;

typedef unsigned char u8;
typedef unsigned short u16;

typedef float f32;


/* lbl_3_bss_A2438: .bss size 0x1C, 2 refs from editor.c */
/* one layout for every TU header that declares this symbol (librarian, typedefs.json) */
extern Obj_3_bss_A2438 lbl_3_bss_A2438; /* typedefs.json decl override */
/* lbl_3_data_3618: .data size 0x120, 2 refs from editor.c (own data block) */

#define fade fade_values[0]
static inline int clamp(int v, int max) { return v < 0 ? 0 : v > max ? max : v; }
static inline void fade_set(u16 *value, int updated) { *value = clamp(updated, 40); }
#define fade_add(value, delta) fade_set(value, *(value) + (delta))
typedef struct { char *line[6]; } MessageRow;
typedef struct { char *quit; u8 pad_4[20]; char *erase; u8 pad_1C[20]; char *load; u8 pad_34[20]; char *yes; u8 pad_4C[20]; char *no; } MessageColumn;
#if VERSION == VERSION_PAL
void fn_3_1C364(Obj_3_bss_A2438 *state, f32 scale_x, f32 scale_y, s32 language);
#endif
void fn_3_18960(u32 arg0) {

Obj_3_bss_A2438 *state;
u8 i, j;
s16 xoff, yoff;
int y0, y1, x0, x1;
Tool *tool;
int x, y;
u16 *fadePtr;
int fullindex;
u8 index;
u32 image;
f32 pulse;
FontDrawPacket p;
if (lbl_3_bss_A2438.unk_4 & 0x20000000)
lbl_3_bss_A2438.unk_16 = clamp(lbl_3_bss_A2438.unk_16 - 1, 10);
else
lbl_3_bss_A2438.unk_16 = clamp(lbl_3_bss_A2438.unk_16 + 1, 10);
p = lbl_1_rodata_26F8 ;
p.image = TOOLKIT_IMAGE(0x863e); p.x = 24.0f; p.y = 86.0f; p.z = 100.0f; p.flags = 5; fn_1_4F734(&p) ;
for (i = 0; i < 6; i++) {
p = lbl_1_rodata_26F8 ;
p.image = TOOLKIT_IMAGE(0x8608); p.x = 24.0f; p.y = (i * 46 + 113);
p.z = 100.0f; p.flags = 5; fn_1_4F734(&p) ;
}
p = lbl_1_rodata_26F8 ;
p.image = TOOLKIT_IMAGE(0x863f); p.x = 24.0f; p.y = 385.0f; p.z = 100.0f; p.flags = 5; fn_1_4F734(&p) ;
p = lbl_1_rodata_26F8 ;
p.image = TOOLKIT_IMAGE(0x863b); p.x = 170.0f; p.y = 104.0f; p.z = 100.0f; p.flags = 5; fn_1_4F734(&p) ;
p = lbl_1_rodata_26F8 ;
p.image = TOOLKIT_IMAGE(0x860c); p.x = 40.0f; p.y = 96.0f; p.z = 90.0f; p.flags = 5; fn_1_4F734(&p) ;
state = &lbl_3_bss_A2438;
xoff = (state->unk_F % 3) * 48;
p = lbl_1_rodata_26F8 ;
yoff = (state->unk_F / 3) * 46;
p.image = TOOLKIT_IMAGE(0x8604);
p.x = xoff + 19; p.y = yoff + 104;
p.alpha = 0.5f + lbl_3_bss_A2438.unk_16 / 20.0f;
p.z = 90.0f; p.flags = 5; fn_1_4F734(&p) ;
p.x = xoff + 51; p.y = yoff + 104; p.z = 90.0f; p.flags = 0x80005; fn_1_4F734(&p) ;
p.x = xoff + 19; p.y = yoff + 136; p.z = 90.0f; p.flags = 0x100005; fn_1_4F734(&p) ;
p.x = xoff + 51; p.y = yoff + 136; p.z = 90.0f; p.flags |= 0x80000; fn_1_4F734(&p) ;
{
u8 i, j;
for (i = 0; i < 6; i++) {
for (j = 0; j < 3; j++) {
fullindex = j + i * 3;
index = fullindex;
p = lbl_1_rodata_26F8 ;
tool = (Tool *)((((u8 (*)[16])lbl_3_data_3618)[index]));
x = j * 48 + 49; y = i * 46 + 134;
p.image = tool->image; p.x = x; p.y = y; p.z = 60.0f;
if (state->unk_F == index) fade_add(&((Tool *)lbl_3_data_3618)[index].fade, 4);
else fade_add(&((Tool *)lbl_3_data_3618)[index].fade, -1);
fadePtr = &((Tool *)lbl_3_data_3618)[index].fade;
p.alpha = 0.5f + (f32)*fadePtr / 80.0f;
p.color.r = 255; p.color.g = 255; p.color.b = 255; p.color.a = 255;
p.flags = 10; fn_1_4F734(&p) ;
p = lbl_1_rodata_26F8 ;
p.image = tool->image2; p.x = x; p.y = y; p.z = 80.0f;
if ((s16)arg0 > 15) {
if (state->unk_F == index) *fadePtr = clamp(*fadePtr + 4,40);
else *fadePtr = clamp(*fadePtr - 1,40);
p.alpha = 0.5f + (f32)*fadePtr / 80.0f;
} else {
if (state->unk_F == fullindex) p.alpha = (s16)arg0 / 15.0f;
else p.alpha = (s16)arg0 / 30.0f;
}
p.color.r = 0; p.color.g = 255; p.color.b = 255; p.color.a = 255; p.flags = 10; fn_1_4F734(&p) ;
}
}
}
fn_1_49410(); fn_1_495B0(0x80000000); fn_1_495C8(1);
fn_1_496FC(320.0f,372.0f);
if (fn_3_19C94() == 16 || fn_3_19C94() == 15 || fn_3_19C94() == 11 || (PPC_RLWNM(*(u32 *)fn_3_14074(), 7, 31, 31)))
fn_1_4954C(30.0f);
else fn_1_4954C(0.1f);
if (lbl_801A66B4 != 5) {
fn_1_49590(0.5f); fn_1_4955C(0.6f,0.6f); fn_1_496FC(320.0f,375.0f);
} else fn_1_4955C(0.75f,0.75f);
fn_1_4AE0C(((char *)(((u8 *)"%s\n"))) , ((MessageRow *)lbl_3_data_3A24)[state->unk_F].line[lbl_801A66B4] );
if (fn_3_19C94() == 17) {
p = lbl_1_rodata_26F8 ;
p.image = 12; p.x = 320.0f; p.y = 248.0f; p.z = 20.0f; p.alpha = 1.0f; p.flags = 10;
fn_1_50A90(&p,7,7,360,68);
fn_1_49410(); fn_1_4955C(0.8f,0.8f);
#if VERSION == VERSION_PAL
if (lbl_801A66B4 == 4) fn_1_496FC(330.0f,240.0f); else fn_1_496FC(320.0f,240.0f);
#else
fn_1_496FC(320.0f,240.0f);
#endif
fn_1_495C8(9); fn_1_495B0(0x80000000);
if (lbl_801A66B4 != 5) fn_1_49590(0.5f);
fn_1_4AE0C(((char *)(((u8 *)"%s\n"))) , ((MessageRow *)lbl_3_data_3C94)[0].line[lbl_801A66B4] );
#if VERSION == VERSION_PAL
fn_3_1C364(&lbl_3_bss_A2438, 0.8f, 0.8f, lbl_801A66B4);
#else
fn_1_4AE0C((char *)"%s%s%s   %s%s%s\n",
lbl_3_bss_A2438.unk_10 ? (char *)"/bcfff200/" : (char *)"/bcffffff/",
(char *)lbl_3_data_3C94[3][lbl_801A66B4],
(char *)"/bcffffff/",
lbl_3_bss_A2438.unk_10 ? (char *)"/bcffffff/" : (char *)"/bcfff200/",
(char *)lbl_3_data_3C94[4][lbl_801A66B4],
(char *)"/bcffffff/");
#endif
}
if (fn_3_19C94() == 12) {
p = lbl_1_rodata_26F8 ;
p.image = 12; p.x = 320.0f; p.y = 248.0f; p.z = 20.0f; p.alpha = 1.0f; p.flags = 10;
fn_1_50A90(&p,7,7,400,68);
fn_1_49410(); fn_1_4955C(0.8f,0.8f); fn_1_496FC(320.0f,240.0f);
#if VERSION == VERSION_PAL
fn_1_495C8(9); fn_1_495B0(0x80000000);
if (lbl_801A66B4 != 5) fn_1_49590(0.5f);
#else
fn_1_495B0(0x80000000);
if (lbl_801A66B4 != 5) fn_1_49590(0.5f);
fn_1_495C8(9);
#endif
fn_1_4AE0C(((char *)(((u8 *)"%s\n"))) , (char *)lbl_3_data_3C94[1][lbl_801A66B4] );
#if VERSION == VERSION_PAL
fn_3_1C364(&lbl_3_bss_A2438, 0.8f, 0.8f, lbl_801A66B4);
#else
fn_1_4AE0C((char *)"%s%s%s   %s%s%s\n",
lbl_3_bss_A2438.unk_10 ? (char *)"/bcfff200/" : (char *)"/bcffffff/",
(char *)lbl_3_data_3C94[3][lbl_801A66B4],
(char *)"/bcffffff/",
lbl_3_bss_A2438.unk_10 ? (char *)"/bcffffff/" : (char *)"/bcfff200/",
(char *)lbl_3_data_3C94[4][lbl_801A66B4],
(char *)"/bcffffff/");
#endif
}
if (fn_3_19C94() == 15 || fn_3_19C94() == 16) {
if (lbl_3_bss_A2458[0] || ((s32)lbl_3_bss_A179C != 0)) lbl_3_bss_A1798 = 0;
else lbl_3_bss_A1798 = 1;
} else lbl_3_bss_A1798 = 0;
if (fn_3_19C94() == 11) {
p = lbl_1_rodata_26F8 ;
p.image = 12; p.x = 320.0f; p.y = 240.0f; p.z = 25.0f; p.flags = 10;
fn_1_50A90(&p,7,7,429,340);
{
Obj_3_bss_A2438 *state2 = &lbl_3_bss_A2438;
s16 yoff, xoff;
int x0, x1, y0, y1;
for (i = 0; i < 4; i++) {
for (j = 0; j < 5; j++) {
image = fn_3_1402C((state2 ->unk_12 + i * 5 + j));
if (image) {
p = lbl_1_rodata_26F8 ;
p.x = j * 75 + 139; p.y = i * 72 + 100; (*(f32 *)((u8 *)&p + 0x14)) = 1.02f;
if ((s8)fn_1_A5DC4()) (*(f32 *)((u8 *)&p + 0x10)) = 1.01f; else (*(f32 *)((u8 *)&p + 0x10)) = 1.02f;
p.z = 20.0f; p.flags = 5;
fn_1_4FC50(&p,5,64,64,(void *)image);
}
}
}
yoff = lbl_3_bss_A2438.unk_15 * 72;
p = lbl_1_rodata_26F8 ;
xoff = lbl_3_bss_A2438.unk_14;
xoff *= 75;
p.image = TOOLKIT_IMAGE(0x8604); p.x = xoff + 125; p.y = yoff + 86; p.z = 20.0f; p.flags = 5; fn_1_4F734(&p) ;
p.x = xoff + 188; p.y = yoff + 86; p.z = 20.0f; p.flags = 0x80005; fn_1_4F734(&p) ;
p.x = xoff + 125; p.y = yoff + 151; p.z = 20.0f; p.flags = 0x100005; fn_1_4F734(&p) ;
p.x = xoff + 188; p.y = yoff + 151; p.z = 20.0f; p.flags |= 0x80000; fn_1_4F734(&p) ;
if (state2 ->unk_12 - 5 >= 0) {
pulse = 0.4f * lbl_8006D188((s32)(32768.0f * (lbl_3_bss_A2438.unk_18 / 10.0f)));
p = lbl_1_rodata_26F8 ;
p.scale_y = p.scale_x = 1.0f + pulse; p.alpha = 1.0f - pulse;
p.image = 0x8901; p.x = 320.0f; p.y = 81.0f; p.z = 20.0f; (*(s16 *)((u8 *)&p + 0x28)) = -16384; p.flags = 10; fn_1_4F734(&p) ;
if (lbl_3_bss_A2438.unk_18 < 10) lbl_3_bss_A2438.unk_18++;
}
if (state2 ->unk_12 + 20 < (u8)fn_3_14064()) {
pulse = 0.4f * lbl_8006D188((s32)(32768.0f * (lbl_3_bss_A2438.unk_1A / 10.0f)));
p = lbl_1_rodata_26F8 ;
p.scale_y = p.scale_x = 1.0f + pulse; p.alpha = 1.0f - pulse;
p.image = 0x8901; p.x = 320.0f; p.y = 399.0f; p.z = 20.0f; (*(s16 *)((u8 *)&p + 0x28)) = 16384; p.flags = 10; fn_1_4F734(&p) ;
if (lbl_3_bss_A2438.unk_1A < 10) lbl_3_bss_A2438.unk_1A++;
}
if ((PPC_RLWNM(lbl_3_bss_A2438.unk_8, 32 - (30), 31, 31))) {
p = lbl_1_rodata_26F8 ;
p.image = 12; p.x = 320.0f; p.y = 248.0f; p.z = 18.0f; p.alpha = 1.0f; p.flags = 10;
fn_1_50A90(&p,7,7,360,68);
fn_1_49410(); fn_1_4955C(0.8f,0.8f); fn_1_496FC(320.0f,240.0f); fn_1_4954C(12.0f);
fn_1_495C8(9); fn_1_495B0(0x80000000);
#if VERSION == VERSION_PAL
if (lbl_801A66B4 != 5) {
fn_1_49590(0.5f);
if (lbl_801A66B4 == 2) {
fn_1_496FC(320.0f,232.0f); fn_1_4955C(0.65f,0.65f);
}
}
#else
if (lbl_801A66B4 != 5) fn_1_49590(0.5f);
#endif
fn_1_4AE0C(((char *)(((u8 *)"%s\n"))) ,(char *)lbl_3_data_3C94[2][lbl_801A66B4] );
#if VERSION == VERSION_PAL
fn_3_1C364(&lbl_3_bss_A2438, 0.8f, 0.8f, lbl_801A66B4);
#else
fn_1_4AE0C((char *)"%s%s%s   %s%s%s\n",
lbl_3_bss_A2438.unk_10 ? (char *)"/bcfff200/" : (char *)"/bcffffff/",
(char *)lbl_3_data_3C94[3][lbl_801A66B4],
(char *)"/bcffffff/",
lbl_3_bss_A2438.unk_10 ? (char *)"/bcffffff/" : (char *)"/bcfff200/",
(char *)lbl_3_data_3C94[4][lbl_801A66B4],
(char *)"/bcffffff/");
#endif
}
}
}
if (fn_3_19C94() == 13 || fn_3_19C94() == 14) fn_3_146BC(arg0);
}




void fn_3_19C50(void) {
    fn_1_46B4(lbl_801A6410, lbl_3_bss_A2454, "toolkit.c", VERSION_SELECT(0x294, 0x297, 0x294));
}

u8 fn_3_19C94(void) {
    return ((u8 *)&lbl_3_bss_A2438)[0xe];
}




void fn_3_19CA4(void) {
    *(u32 *)((*(u8 (*)[28])&lbl_3_bss_A2438) + 4) = (u32)-2147483648;
}




void fn_3_19CB8(void) {
    *(u32 *)((*(u8 (*)[28])&lbl_3_bss_A2438) + 4) = 0x20000000;
}




void fn_3_19CCC(void) {
    *(u32 *)((*(u8 (*)[28])&lbl_3_bss_A2438) + 4) = 0x40000000;
}

u32 fn_3_19CE0(void) {
    u32 v0;
    s32 v1;

    v1 = 0;
    v0 = *(u32 *)((*(u8 (*)[28])&lbl_3_bss_A2438) + 4);
    if (v0 == 0x80000000 || v0 == 0x40000000) {
        v1 = 1;
    }
    return (v1 & 0xFF);
}

typedef struct fn_3_19D14_CustomizeData {
    u8 _pad08[0x08];
    u32 value_08;
    u8 _pad0c[0x04];
    s16 value_10;
    s16 value_12;
    u8 _pad14[0x0c];
    void *value_20;
} fn_3_19D14_CustomizeData;


void fn_3_19D14(fn_3_19D14_CustomizeData *data) {
    u32 value = data->value_08;
    fn_3_1AB34(data->value_20, data->value_10, data->value_12, &value);
}




void fn_3_19D50(void) {
    (*(u8 (*)[28])&lbl_3_bss_A2438)[12] = ((*(u8 (*)[28])&lbl_3_bss_A2438)[12] + 1) % 5;
}

typedef struct Fn319D88Object {
    u8 pad_00[0x10];
    s16 value_10;
    s16 value_12;
    u8 pad_14[0x0c];
    void *value_20;
} Fn319D88Object;

void fn_3_19D88(Fn319D88Object *object) {
    GXColor value = {0, 0, 0, 0};
    fn_3_1AB34(object->value_20, object->value_10, object->value_12,
               (u32 *)&value);
}


typedef struct Fn319DC8Object {
    u8 pad_00[0x04];
    u32 flags_04;
    u32 value_08;
    u8 pad_0c[0x14];
    void *value_20;
} Fn319DC8Object;

void fn_3_19DC8(Fn319DC8Object *object) {
    object->value_08 = fn_3_17820(object);
    if (object->flags_04 & 0xc0000000u) {
        fn_3_1ADA4(object->value_20, 0, 0, 64, 64);
    } else if (object->flags_04 & 0x30000000u) {
        fn_3_1AE40(object->value_20, 0, 0, 64, 64);
    }
}

typedef struct fn_3_19E40_CustomizeData {
    u32 unk_00[2];
    u32 unk_08;
    u8 pad_0c[0x14];
    void *unk_20;
} fn_3_19E40_CustomizeData;


void fn_3_19E40(fn_3_19E40_CustomizeData *self) {
    self->unk_08 = fn_3_17820(self);
    if (self->unk_00[1] & 0x20000000) {
        fn_3_1AEE4(self->unk_20, 0, 0, 0x40, 0x40);
    } else if (self->unk_00[1] & 0x10000000) {
        fn_3_1B008(self->unk_20, 0, 0, 0x40, 0x40);
    }
}

typedef struct fn_3_19EB8_CustomizeData {
    u32 unk_00[2];
    u32 unk_08;
    s16 unk_0c;
    s16 unk_0e;
    s16 unk_10;
    s16 unk_12;
    u8 unk_14[0x0c];
    void *unk_20;
} fn_3_19EB8_CustomizeData;

void fn_3_19EB8(fn_3_19EB8_CustomizeData *self) {
    u32 local = self->unk_08;
    fn_3_1ABD8(self->unk_20, self->unk_0c, self->unk_0e, self->unk_10, self->unk_12, &local);
}

typedef struct fn_3_19EFC_CustomizeTool {
    u8 unk00[8];
    u32 unk08;
    s16 unk0c;
    s16 unk0e;
    s16 unk10;
    s16 unk12;
    u8 unk14[12];
    void *unk20;
} fn_3_19EFC_CustomizeTool;

void fn_3_19EFC(fn_3_19EFC_CustomizeTool *self) {
    u32 value = self->unk08;
    fn_3_1ACE4(self->unk20, self->unk0c, self->unk0e, self->unk10, self->unk12, &value);
}

typedef struct fn_3_19F40_CustomizeObject {
    u8 pad08[8];
    fn_3_1B130_Rgba value08;
    u8 pad0c[4];
    s16 value10;
    s16 value12;
    u8 pad14[12];
    void *value20;
} fn_3_19F40_CustomizeObject;

void fn_3_19F40(fn_3_19F40_CustomizeObject *self) {
    fn_3_1B130_Rgba value = self->value08;
    fn_3_1B130(self->value20, self->value10, self->value12, value);
}

void fn_3_19F7C(void *a, s16 b, s16 c) {
    fn_3_149AC(a, b, c);
}

typedef struct fn_3_19F9C_CustomizeTool {
    u8 pad00[8];
    u32 value08;
    s16 value0c;
    s16 value0e;
    s16 value10;
    s16 value12;
    u8 pad14[12];
    void *value20;
} fn_3_19F9C_CustomizeTool;

void fn_3_19F9C(fn_3_19F9C_CustomizeTool *tool) {
    u32 value;

    value = tool->value08;
    fn_3_1B4BC(tool->value20, tool->value0c, tool->value0e,
               tool->value10, tool->value12, (LineColor *)&value);
}

typedef struct Fn319FE0Data {
    u8 _pad0[0x8];
    s32 value;
    s16 x;
    s16 y;
    s16 z;
    s16 w;
    u8 _pad14[0xC];
    void *target;
} Fn319FE0Data;

void fn_3_19FE0(Fn319FE0Data *data) {
    s32 value = data->value;
    fn_3_1BA20(data->target, data->x, data->y, data->z, data->w, &value);
}

typedef struct Fn3_1A024Data {
    u8 pad_00[8];
    u32 value_08;
    s16 value_0c;
    s16 value_0e;
    s16 value_10;
    s16 value_12;
    u8 pad_14[12];
    void *value_20;
} Fn3_1A024Data;

void fn_3_1A024(Fn3_1A024Data *data) {
    u32 value = data->value_08;
    fn_3_1BF08(data->value_20, data->value_0c, data->value_0e,
               data->value_10, data->value_12, &value);
}








void fn_3_1A068(void) {
    if (lbl_3_bss_A2458[0] != 0) {
        fn_3_BD98();
        lbl_3_bss_A2458[0] = 0;
    } else if ((*(s32 *)&lbl_3_bss_A179C) != 0) {
        fn_3_BEF0();
        lbl_3_bss_A2458[0] = 1;
        *(u32 *)&(*(u8 (*)[28])&lbl_3_bss_A2438)[4] = 0x40000000;
        (*(u8 (*)[28])&lbl_3_bss_A2438)[0xE] = 0;
        lbl_3_bss_A179C = 0;
    } else {
        fn_3_BE88();
    }
}


typedef struct {
    u8 unk_0;
    u8 pad_1[3];
    u32 unk_4;
    u32 unk_8;
    u8 unk_C;
    u8 unk_D;
    u8 unk_E;
    u8 unk_F;
    u8 unk_10;
    u8 pad_11[1];
    s16 unk_12;
    u8 unk_14;
    u8 unk_15;
    s16 unk_16;
    s16 unk_18;
    s16 unk_1A;
} Obj_1A0F4;

/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */




void fn_3_1A0F4(u8 *arg0) {
    if (lbl_3_bss_A2458[0] != 0) {
        fn_80008BA8((void *)lbl_3_bss_A2454, (void *)*(u32 *)(arg0 + 0x20), 0x2000);
        fn_3_BE10();
        lbl_3_bss_A2458[0] = 0;
    } else if ((*(s32 *)&lbl_3_bss_A179C) != 0) {
        fn_3_BEF0();
        lbl_3_bss_A2458[0] = 1;
        lbl_3_bss_A2438.unk_4 = 0x40000000;
        lbl_3_bss_A2438.unk_E = 0;
        lbl_3_bss_A179C = 0;
        if (memcmp(lbl_3_bss_A2454, *(u32 *)(arg0 + 0x20), 0x2000) != 0) {
            fn_3_1445C();
        }
    } else {
        fn_3_BE88();
    }
}

void fn_3_1A1B8(void) {
    fn_3_156A8();
}


void fn_3_1A1D8(void) {
    if ((lbl_1_bss_9F8[lbl_3_bss_A2438.unk_0].unk_10 >> 8) & 1) {
        if (fn_3_1441C() == 0) {
            fn_3_141A8(0x80000000);
        }
    }
    if ((lbl_1_bss_9F8[lbl_3_bss_A2438.unk_0].unk_8 >> 9) & 1) {
        lbl_3_bss_A2438.unk_4 = 0x40000000;
        lbl_3_bss_A2438.unk_E = 0;
    }
}


void fn_3_1A264(void) {
    if ((lbl_1_bss_9F8[lbl_3_bss_A2438.unk_0].unk_10 >> 8) & 1) {
        if (fn_3_1443C() == 0) {
            fn_3_141A8(0x40000000);
        }
    }
    if ((lbl_1_bss_9F8[lbl_3_bss_A2438.unk_0].unk_10 >> 9) & 1) {
        lbl_3_bss_A2438.unk_4 = 0x40000000;
        lbl_3_bss_A2438.unk_E = 0;
    }
}

typedef struct {
    u16 flags;
    u8 pad[18];
} fn_3_1A2EC_CustomizeEntry;

struct fn_3_1A2EC_QView {
    u8 unk_0;
    u8 pad_1[0x3];
    u32 unk_4;
    u32 unk_8;
    u8 pad_C[0x2];
    u8 unk_E;
    u8 pad_F[0x1];
    u8 unk_10;
};





void fn_3_1A2EC(void) {
    fn_3_1A2EC_CustomizeEntry *entries;
    fn_3_1A2EC_CustomizeEntry *entries_alt;
    u8 index;
    u32 flags;
    struct fn_3_1A2EC_QView *st;

    entries = (fn_3_1A2EC_CustomizeEntry *)((*(u8 (*)[])&(*((struct fn_3_1A1D8_lbl_1_bss_9F8 *)&lbl_1_bss_9F8))) + 0x10);
    index = (*(u8 (*)[28])&lbl_3_bss_A2438)[0];
    if ((entries[index].flags & 1) == 0) {
        if ((*(u16 *)((*(u8 (*)[])&(*((struct fn_3_1A1D8_lbl_1_bss_9F8 *)&lbl_1_bss_9F8))) + 0x12 + index * 20) & 1) == 0) {
            goto after_enable; /* Keep the verified branch to after_enable. */
        }
    }

    if ((*(u8 (*)[28])&lbl_3_bss_A2438)[0x10] == 0) {
        fn_1_A2D84(0xA9010000);
    }
    (*(u8 (*)[28])&lbl_3_bss_A2438)[0x10] = 1;

after_enable:
    index = (*(u8 (*)[28])&lbl_3_bss_A2438)[0];
    flags = (entries[index].flags);
    if (((flags >> 1) & 1) == 0 &&
        (((*(u16 *)((*(u8 (*)[])&(*((struct fn_3_1A1D8_lbl_1_bss_9F8 *)&lbl_1_bss_9F8))) + 0x12 + index * 20) >> 1) & 1) == 0)) {
        goto after_disable; /* Keep the verified branch to after_disable. */
    }

    if ((*(u8 (*)[28])&lbl_3_bss_A2438)[0x10] != 0) {
        fn_1_A2D84(0xA9010000);
    }
    (*(u8 (*)[28])&lbl_3_bss_A2438)[0x10] = 0;

after_disable:
    entries_alt = (fn_3_1A2EC_CustomizeEntry *)((*(u8 (*)[])&(*((struct fn_3_1A1D8_lbl_1_bss_9F8 *)&lbl_1_bss_9F8))) + 8);
    index = (*(u8 (*)[28])&lbl_3_bss_A2438)[0];
    flags = (entries_alt[index].flags);
    if (((flags >> 8) & 1) != 0 && (*(u8 (*)[28])&lbl_3_bss_A2438)[0x10] != 0) {
        fn_1_A2D84(0xA9150400);
        *(u32 *)&(*(u8 (*)[28])&lbl_3_bss_A2438)[4] = 0x40000000;
        (*(u8 (*)[28])&lbl_3_bss_A2438)[0xE] = 0;
        fn_3_14008();
        (*(u8 (*)[28])&lbl_3_bss_A2438)[0x10] = 0;
    }

    st = (struct fn_3_1A2EC_QView *)(*(u8 (*)[28])&lbl_3_bss_A2438);
    flags = (u16)(entries_alt[st->unk_0].flags);
    if (((flags >> 9) & 1) != 0 ||
        (st->unk_10 == 0 && ((flags >> 8) & 1) != 0)) {
        fn_1_A2D84(0xA9150500);
        *(u32 *)&(*(u8 (*)[28])&lbl_3_bss_A2438)[4] = 0x40000000;
        (*(u8 (*)[28])&lbl_3_bss_A2438)[0xE] = 0;
        *(u32 *)&(*(u8 (*)[28])&lbl_3_bss_A2438)[8] &= 0xBFFFFFFF;
    }
}

struct fn_3_1A488_lbl_1_bss_9F8_8_E20 {
    u16 unk_0;
    u8 pad_2[0x12];
};
struct fn_3_1A488_lbl_1_bss_9F8 {
    u8 pad_0[0x8];
    struct fn_3_1A488_lbl_1_bss_9F8_8_E20 unk_8[1];
};





void fn_3_1A488(void) {
    struct fn_3_1A488_lbl_1_bss_9F8_8_E20 *entries;
    s32 v1;
    u16 v0;
    u32 v2;
    u32 t3;
    entries = (struct fn_3_1A488_lbl_1_bss_9F8_8_E20 *)((u8 *)&(*(struct fn_3_1A488_lbl_1_bss_9F8 *)&(*((struct fn_3_1A1D8_lbl_1_bss_9F8 *)&lbl_1_bss_9F8))) + 16);
    v0 = lbl_3_bss_A2438.unk_0;
    if ((entries[v0].unk_0 & 1) != 0 ||
        (((1) & (*(u16 *)((u8 *)&(*(struct fn_3_1A488_lbl_1_bss_9F8 *)&(*((struct fn_3_1A1D8_lbl_1_bss_9F8 *)&lbl_1_bss_9F8))) + v0 * 20 + 18)))) != 0) {
        Obj_3_bss_A2438 *st = &lbl_3_bss_A2438;
        if (st->unk_10 == 0) {
            fn_1_A2D84(0xA9010000);
        }
        st->unk_10 = 1;
    }
    v1 = lbl_3_bss_A2438.unk_0;
    if (((entries[v1].unk_0 >> 1) & 1) != 0 ||
        ((*(u16 *)((u8 *)&(*(struct fn_3_1A488_lbl_1_bss_9F8 *)&(*((struct fn_3_1A1D8_lbl_1_bss_9F8 *)&lbl_1_bss_9F8))) + v1 * 20 + 18) >> 1) & 1) != 0) {
        Obj_3_bss_A2438 *st = &lbl_3_bss_A2438;
        if (st->unk_10 != 0) {
            fn_1_A2D84(0xA9010000);
        }
        st->unk_10 = 0;
    }
    entries = (struct fn_3_1A488_lbl_1_bss_9F8_8_E20 *)((u8 *)&(*(struct fn_3_1A488_lbl_1_bss_9F8 *)&(*((struct fn_3_1A1D8_lbl_1_bss_9F8 *)&lbl_1_bss_9F8))) + 8);
    {
        Obj_3_bss_A2438 *st = &lbl_3_bss_A2438;
        if (((st->unk_0[entries].unk_0 >> 8) & 1) != 0 &&
            st->unk_10 != 0) {
            GXColor zero = {0, 0, 0, 0};
            GXColor loc_8;
            fn_1_A2D84(0xA9150400);
            lbl_3_bss_A2438.unk_4 = 0x40000000;
            lbl_3_bss_A2438.unk_E = 0;
            loc_8 = zero;
            t3 = fn_3_1401C();
            fn_3_152BC(t3, 0, 0, 64, 64, &loc_8);
            st->unk_10 = 0;
            fn_3_1445C();
        }
    }
    {
        Obj_3_bss_A2438 *st = &lbl_3_bss_A2438;
        v2 = (u16)((st->unk_0)[entries]).unk_0;
        if (((v2 >> 9) & 1) != 0 ||
            (st->unk_10 == 0 && ((v2 >> 8) & 1) != 0)) {
            fn_1_A2D84(0xA9150500);
            lbl_3_bss_A2438.unk_4 = 0x40000000;
            lbl_3_bss_A2438.unk_E = 0;
        }
    }
}

struct fn_3_1A648_lbl_1_bss_9F8_8_E20 {
    u16 unk_0;
    u8 pad_2[0x12];
};

struct fn_3_1A648_lbl_1_bss_9F8 {
    u8 pad_0[0x8];
    struct fn_3_1A648_lbl_1_bss_9F8_8_E20 unk_8[1];
};



void fn_3_1A648(void) {
    struct fn_3_1A648_lbl_1_bss_9F8_8_E20 *entries;
    u32 t3;
    u32 t4;
    struct fn_3_1A648_lbl_1_bss_9F8_8_E20 *entries_2;
    u32 t5;

    entries = (struct fn_3_1A648_lbl_1_bss_9F8_8_E20 *)((u8 *)&(*(struct fn_3_1A648_lbl_1_bss_9F8 *)&(*((struct fn_3_1A1D8_lbl_1_bss_9F8 *)&lbl_1_bss_9F8))) + 0x10);

    if ((entries[lbl_3_bss_A2438.unk_0].unk_0 & 1) != 0 ||
        (*(u16 *)((u8 *)&(*(struct fn_3_1A648_lbl_1_bss_9F8 *)&(*((struct fn_3_1A1D8_lbl_1_bss_9F8 *)&lbl_1_bss_9F8))) + lbl_3_bss_A2438.unk_0 * 0x14 + 0x12) & 1) != 0) {
        if (PPC_RLWNM(lbl_3_bss_A2438.unk_8, 2, 31, 31)) {
            if (lbl_3_bss_A2438.unk_10 == 0) {
                fn_1_A2D84(0xA9010000);
            }
            lbl_3_bss_A2438.unk_10 = 1;
        } else if (lbl_3_bss_A2438.unk_14 != 0) {
            fn_1_A2D84(0xA9150600);
            lbl_3_bss_A2438.unk_14--;
        }
    }

    if (((entries[lbl_3_bss_A2438.unk_0].unk_0 >> 1) & 1) != 0 ||
        ((*(u16 *)((u8 *)&(*(struct fn_3_1A648_lbl_1_bss_9F8 *)&(*((struct fn_3_1A1D8_lbl_1_bss_9F8 *)&lbl_1_bss_9F8))) + lbl_3_bss_A2438.unk_0 * 0x14 + 0x12) >> 1) & 1) != 0) {
        if (PPC_RLWNM(lbl_3_bss_A2438.unk_8, 2, 31, 31)) {
            if (lbl_3_bss_A2438.unk_10 != 0) {
                fn_1_A2D84(0xA9010000);
            }
            lbl_3_bss_A2438.unk_10 = 0;
        } else if (lbl_3_bss_A2438.unk_14 < 4) {
            t3 = ((u8)fn_3_14064());
            if (((1) + (((lbl_3_bss_A2438.unk_14) + ((lbl_3_bss_A2438.unk_15 * 5) + lbl_3_bss_A2438.unk_12)))) < (s32)(t3 & 0xFF)) {
                fn_1_A2D84(0xA9150600);
                lbl_3_bss_A2438.unk_14++;
            }
        }
    }

    if (((entries[lbl_3_bss_A2438.unk_0].unk_0 >> 3) & 1) != 0 ||
        ((*(u16 *)((u8 *)&(*(struct fn_3_1A648_lbl_1_bss_9F8 *)&(*((struct fn_3_1A1D8_lbl_1_bss_9F8 *)&lbl_1_bss_9F8))) + lbl_3_bss_A2438.unk_0 * 0x14 + 0x12) >> 3) & 1) != 0) {
        if (!PPC_RLWNM(lbl_3_bss_A2438.unk_8, 2, 31, 31)) {
            if (lbl_3_bss_A2438.unk_15 != 0) {
                fn_1_A2D84(0xA9150600);
                lbl_3_bss_A2438.unk_15--;
            } else if (lbl_3_bss_A2438.unk_12 - 5 >= 0) {
                fn_1_A2D84(0xA9150600);
                lbl_3_bss_A2438.unk_1A = 10;
                lbl_3_bss_A2438.unk_18 = 0;
                lbl_3_bss_A2438.unk_12 = lbl_3_bss_A2438.unk_12 - 5;
            }
        }
    }

    if (((entries[lbl_3_bss_A2438.unk_0].unk_0 >> 2) & 1) != 0 ||
        ((*(u16 *)((u8 *)&(*(struct fn_3_1A648_lbl_1_bss_9F8 *)&(*((struct fn_3_1A1D8_lbl_1_bss_9F8 *)&lbl_1_bss_9F8))) + lbl_3_bss_A2438.unk_0 * 0x14 + 0x12) >> 2) & 1) != 0) {
        if (!PPC_RLWNM(lbl_3_bss_A2438.unk_8, 2, 31, 31)) {
            t3 = ((u8)fn_3_14064());
            if (lbl_3_bss_A2438.unk_12 + 20 < (s32)(t3 & 0xFF)) {
                if (lbl_3_bss_A2438.unk_15 < 3) {
                    fn_1_A2D84(0xA9150600);
                    lbl_3_bss_A2438.unk_15++;
                } else {
                    fn_1_A2D84(0xA9150600);
                    lbl_3_bss_A2438.unk_18 = 10;
                    lbl_3_bss_A2438.unk_1A = 0;
                    lbl_3_bss_A2438.unk_12 = lbl_3_bss_A2438.unk_12 + 5;
                    t3 = ((u8)fn_3_14064());
                    if ((((lbl_3_bss_A2438.unk_14) + (lbl_3_bss_A2438.unk_15 * 5)) +
                            lbl_3_bss_A2438.unk_12) >= (s32)(t3 & 0xFF)) {
                        lbl_3_bss_A2438.unk_15--;
                    }
                }
            } else if (lbl_3_bss_A2438.unk_15 < 3) {
                t3 = ((u8)fn_3_14064());
                if (((lbl_3_bss_A2438.unk_12) + (((lbl_3_bss_A2438.unk_15 + 1) * 5) +
                        lbl_3_bss_A2438.unk_14)) < (s32)(t3 & 0xFF)) {
                    fn_1_A2D84(0xA9150600);
                    lbl_3_bss_A2438.unk_15++;
                }
            }
        }
    }

    entries_2 = (struct fn_3_1A648_lbl_1_bss_9F8_8_E20 *)((u8 *)&(*(struct fn_3_1A648_lbl_1_bss_9F8 *)&(*((struct fn_3_1A1D8_lbl_1_bss_9F8 *)&lbl_1_bss_9F8))) + 8);

    if (((entries_2[lbl_3_bss_A2438.unk_0].unk_0 >> 8) & 1) != 0) {
        t4 = fn_3_1401C();
        t5 = fn_3_1402C(((((lbl_3_bss_A2438.unk_12) + lbl_3_bss_A2438.unk_14) +
                              (lbl_3_bss_A2438.unk_15 * 5))));
        if (!PPC_RLWNM(lbl_3_bss_A2438.unk_8, 2, 31, 31)) {
            lbl_3_bss_A2438.unk_8 = lbl_3_bss_A2438.unk_8 | 0x40000000;
        } else if (lbl_3_bss_A2438.unk_10 != 0) {
            if (t5 != 0) {
                fn_80008BA8( (void *)(u32)(t4), (void *)(u32)(t5), 0x2000);
            } else {
                fn_80008BEC((void *)t4, 0, 1);
            }
            lbl_3_bss_A2438.unk_8 = lbl_3_bss_A2438.unk_8 & ~0x40000000;
            lbl_3_bss_A2438.unk_4 = 0x40000000;
            lbl_3_bss_A2438.unk_E = 0;
            lbl_3_bss_A2438.unk_10 = 0;
            fn_3_1445C();
            fn_1_A2D84(0xA9150400);
        } else {
            lbl_3_bss_A2438.unk_8 = lbl_3_bss_A2438.unk_8 & ~0x40000000;
            lbl_3_bss_A2438.unk_10 = 0;
        }
    }

    if (((entries_2[lbl_3_bss_A2438.unk_0].unk_0 >> 9) & 1) != 0) {
        if (PPC_RLWNM(lbl_3_bss_A2438.unk_8, 2, 31, 31)) {
            lbl_3_bss_A2438.unk_8 = lbl_3_bss_A2438.unk_8 & ~0x40000000;
            lbl_3_bss_A2438.unk_10 = 0;
        } else {
            lbl_3_bss_A2438.unk_10 = 0;
            fn_1_A2D84(0xA9150500);
            lbl_3_bss_A2438.unk_4 = 0x40000000;
            lbl_3_bss_A2438.unk_E = 0;
        }
    }
}

void fn_3_1AB34(void *obj, s16 start, s16 base, u32 *items) {
    s32 x;
    s16 width;
    s32 y;
    s32 half;
    s16 i;
    u16 size;
    u32 item;

    size = (*(u8 (*)[28])&lbl_3_bss_A2438)[0xc] * 2 + 1;
    half = size >> 1;
    i = -half;
    x = base + i;
    y = start - half;
    width = size;

    while (i <= half) {
        item = *items;
        fn_3_146C0(obj, y, x, width, &item);
        x++;
        i++;
    }
}

void fn_3_1ABD8(void *arg0, s16 x1, s16 y1, s16 x2, s16 y2, u32 *value) {
    u32 result1;
    u32 result2;
    u32 result3;
    u32 result4;

    if (x1 > x2) {
        s16 temp = x1;
        x1 = x2;
        x2 = temp;
    }

    if (y1 > y2) {
        s16 temp = y1;
        y1 = y2;
        y2 = temp;
    }

    result1 = *value;
    fn_3_1B4BC(arg0, x1, y1, x2, y1, (LineColor *)(u32 *)(&result1));
    result2 = *value;
    fn_3_1B4BC(arg0, x1, y2, x2, y2, (LineColor *)(u32 *)(&result2));
    result3 = *value;
    fn_3_1B4BC(arg0, x1, y1, x1, y2, (LineColor *)(u32 *)(&result3));
    result4 = *value;
    fn_3_1B4BC(arg0, x2, y1, x2, y2, (LineColor *)(u32 *)(&result4));
}





void fn_3_1ACE4(void *data, s16 first_a, s16 second_a, s16 first_b, s16 second_b, u32 *values) {
    s16 temp;
    s32 current;
    s16 limit;
    s16 count;
    u32 value;

    if (first_a > first_b) {
        temp = first_a;
        first_a = first_b;
        first_b = temp;
    }
    if (second_a > second_b) {
        temp = second_a;
        second_a = second_b;
        second_b = temp;
    }

    current = second_a;
    count = 0;
    limit = second_b - (s16)current;
    while (count <= limit) {
        value = *values;
        fn_3_1B4BC(data, first_a, current, first_b, current, (LineColor *)&value);
        current++;
        count++;
    }
}

/* Flips the rectangle vertically by swapping row pairs from the outside in. */
void fn_3_1ADA4(void *canvas, s16 left, s16 top, s16 right, s16 bottom) {
    s32 i;
    s16 half;

    half = (bottom - top) / 2;
    for (i = 0; (s16)i < half; i++) {
        fn_3_15240(canvas, left, top + i, right - (s16)left, left, bottom - i - 1);
    }
}


void fn_3_1AE40(void *arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4) {
    s16 y;
    s16 x;
    s16 half;

    half = (arg3 - arg1) / 2;
    for (y = arg2; y < arg4; y++) {
        for (x = arg1; x < half; x++) {
            fn_3_14E18(arg0, x, y, (arg3 - arg1) - x - 1, y);
        }
    }
}



void fn_3_1AEE4(void *data, u32 x1, u32 y1, u32 x2, u32 y2) {
    extern u32 fn_3_149AC();
    extern void fn_3_14794(void *, u32, s16, u32 *);
    s16 width;
    s16 height;
    u32 copy_x;
    u32 copy_y;
    void *temp;
    s32 last;
    s16 end = y2;
    u32 y = y1;
    u32 x;
    u32 value1;
    u32 value2;

    last = end - 1;
    for (; (s16)y < end; y++) {
        for (x = x1; (s16)x < (s16)x2; x++) {
            value1 = fn_3_149AC(data, x, y);
            fn_3_14794((void *)lbl_3_bss_A2454, y, (last - x), &value1);
        }
    }
    temp = (void *)lbl_3_bss_A2454;
    height = end - y1;
    width = x2 - x1;
    if (data != 0) {
        for (copy_y = 0; (s16)copy_y < height; copy_y++) {
            for (copy_x = 0; (s16)copy_x < width; copy_x++) {
                value2 = fn_3_149AC(temp, copy_x, copy_y);
                {
                    extern void fn_3_14794(void *, u32, u32, u32 *);
                    fn_3_14794(data, copy_x, copy_y, &value2);
                }
            }
        }
    }
}



void fn_3_1B008(void *data, s16 x1, s16 y1, u32 x2, u32 y2) {
    s16 copy_y;
    s16 width;
    s16 height;
    s16 copy_x;
    u32 buffer;
    fn_3_1B130_Rgba value;
    fn_3_1B130_Rgba copy_value;
    s32 destination_x;
    s16 right = x2;
    s16 y;
    s16 x;
    void *target = data;
    s16 first_x = x1;

    for (y = y1; y < (s16)y2; y++) {
        destination_x = right - 1 - y;
        for (x = first_x; x < right; x++) {
            value = fn_3_149AC(data, x, y);
            fn_3_14794((void *)lbl_3_bss_A2454, destination_x, x, (const u8 *)&value);
        }
    }
    buffer = lbl_3_bss_A2454;
    height = y2 - (u32)y1;
    width = right - x1;
    if (data != 0) {
        for (copy_y = 0; copy_y < height; copy_y++) {
            for (copy_x = 0; copy_x < width; copy_x++) {
                copy_value = fn_3_149AC((void *)buffer, copy_x, copy_y);
                fn_3_14794(target, copy_x, copy_y, (const u8 *)&copy_value);
            }
        }
    }
}


#ifndef GAME_VEC3_H
#define GAME_VEC3_H

#endif  // GAME_VEC3_H

/* end game/vec3.h */



/* Scanline flood fill of the region whose colour equals the pixel at (x, y). */
void fn_3_1B130(void *data, s16 x, s16 y, fn_3_1B130_Rgba color) {
    s16 queue_x[0x1000];
    s16 queue_y[0x1000];
    fn_3_1B130_Rgba pixel;
    fn_3_1B130_Rgba target;
    fn_3_1B130_Rgba fill;
    s16 left;
    s16 right;
    s16 head = 0;
    s16 tail = 1;

    target = fn_3_149AC(data, x, y);
    fn_80008BEC(queue_x, 0xff, 0x2000);
    fn_80008BEC(queue_y, 0xff, 0x2000);
    queue_x[0] = x;
    queue_y[0] = y;
    if ((target.r >> 3) == (color.r >> 3) && (target.g >> 3) == (color.g >> 3) &&
        (target.b >> 3) == (color.b >> 3) && target.a == color.a) {
        return;
    }

    while (head != tail) {
        for (x = queue_x[head]; x >= 0; x--) {
            pixel = fn_3_149AC(data, x, queue_y[head]);
            if (pixel.r != target.r || pixel.g != target.g || pixel.b != target.b ||
                pixel.a != target.a) {
                left = x + 1;
                break;
            }
        }
        if (x == -1) {
            left = 1;
        }
        for (x = queue_x[head] + 1; x < 0x3f; x++) {
            pixel = fn_3_149AC(data, x, queue_y[head]);
            if (pixel.r != target.r || pixel.g != target.g || pixel.b != target.b ||
                pixel.a != target.a) {
                right = x;
                break;
            }
        }
        if (x == 0x3f) {
            right = 0x3f;
        }
        fill = color;
        fn_3_146C0(data, left, queue_y[head], right - left, &fill);

        for (x = left, y = right; x < y; x++) {
            s32 ny = queue_y[head] - 1;
            if (ny < 1) {
                break;
            }
            pixel = fn_3_149AC(data, x, ny);
            if (pixel.r == target.r && pixel.g == target.g && pixel.b == target.b &&
                pixel.a == target.a) {
                queue_x[tail] = x;
                queue_y[tail] = queue_y[head] - 1;
                tail = (tail + 1) % 0x1000;
            }
        }
        for (x = left, y = right; x < y; x++) {
            s32 ny = queue_y[head] + 1;
            if (ny >= 0x3f) {
                break;
            }
            pixel = fn_3_149AC(data, x, ny);
            if (pixel.r == target.r && pixel.g == target.g && pixel.b == target.b &&
                pixel.a == target.a) {
                queue_x[tail] = x;
                queue_y[tail] = queue_y[head] + 1;
                tail = (tail + 1) % 0x1000;
            }
        }
        head = (head + 1) % 0x1000;
    }
}

static inline void line_point(void *dst, s16 x, s16 y, LineColor color) {
    s16 i;
    s32 radius;
    u16 width;
    width = lbl_3_bss_A2438.unk_C * 2 + 1;
    radius = width;
    radius = radius >> 1;
    for (i = -radius; i <= radius; i++) {
        LineColor c = color;
        fn_3_146C0(dst, x - radius, y + i, width, &c.rgba);
    }
}

void fn_3_1B4BC(void *dst, s16 x0, s16 y0, s16 x1, s16 y1, LineColor *color) {
    s16 start;
    s16 hi;
    s16 tmp;
    s16 lo;
    f32 slope;
    f32 error;
    if (x1 == x0) {
        if (y1 > y0) { start = y0; hi = y1; }
        else { start = y1; hi = y0; }
        for (lo = start; lo <= hi; lo++) line_point(dst, x0, lo, *color);
    } else if (y1 == y0) {
        if (x1 > x0) { start = x0; hi = x1; }
        else { start = x1; hi = x0; }
        for (lo = start; lo <= hi; lo++) line_point(dst, lo, y0, *color);
    } else {
        slope = (f32)(y1 - y0) / (x1 - x0);
        error = 0.0f;
        line_point(dst, x0, y0, *color);
        if (slope < 0.0f) {
            if (x0 > x1) { tmp = x0; x0 = x1; x1 = tmp; y0 = y1; }
            while (x0 < x1) {
                if (slope > -1.0f) line_point(dst, x0, y0, *color);
                error -= slope;
                x0++;
                while (error > 0.5) {
                    error -= 1.0f;
                    y0--;
                    line_point(dst, x0, y0, *color);
                }
            }
        } else {
            if (x0 > x1) { tmp = x0; x0 = x1; x1 = tmp; }
            if (y0 > y1) y0 = y1;
            while (x0 < x1) {
                if (slope < 1.0f) line_point(dst, x0, y0, *color);
                error += slope;
                x0++;
                while (error > 0.5) {
                    error -= 1.0f;
                    y0++;
                    line_point(dst, x0, y0, *color);
                }
            }
        }
    }
}

/* begin game/vec3.h (deltawave784/fzgx, CC0) */
#ifndef GAME_VEC3_H
#define GAME_VEC3_H

// Three-float vector shared by the main_rel type headers (camera, car, font, ghost,
// live_camera each carried an identical private copy); Vec3f likewise (car, screen_effect,
// stcoli). Hand-owned (librarian).



typedef struct Vec3f {
    f32 x, y, z;
} Vec3f;

#endif  // GAME_VEC3_H

/* end game/vec3.h */





struct QView {
    u8 unk_0;
    u8 pad_1[0x3];
    u32 unk_4;
    u32 unk_8;
    u8 pad_C[0x2];
    u8 unk_E;
    u8 pad_F[0x1];
    u8 unk_10;
};

typedef struct CustomizeData {
    u32 unk_00[2];
    u32 unk_08;
    u8 pad_0c[0x14];
    void *unk_20;
} CustomizeData;






typedef struct { u32 id; f32 x,y,z; u32 rest[18]; } Packet23524;

struct fn_3_1D338_sprite {
    u32 unk0;
    f32 x;
    f32 y;
    f32 z;
    u8 pad10[0x1C];
    f32 unk2C;
    u32 unk30;
    u8 pad34[4];
    GXColor color;
    u8 pad3C[0x14];
    void (*draw)(void *, void *);
    u8 pad54[4];
};

struct fn_3_23724_Copy88 {
    u32 flags;
    f32 x, y, z;
    u32 pad[8];
    u32 mode;
    u32 tail[9];
};


typedef struct {
    CustomizeObject *object;
} CustomizeSlot;

typedef struct {
    u8 pad0[8];
    CustomizeSlot *slot;
} CustomizeManager;

typedef struct {
    u8 pad0[0xc];
    CustomizeManager *manager;
} CustomizeRoot;

struct fn_3_20374_lbl_1_data_1E5C0 {
u32 unk_0,unk_4,unk_8; f32 unk_C,unk_10,unk_14; u32 unk_18,unk_1C,unk_20,unk_24,unk_28,unk_2C,unk_30;
};

struct fn_3_23724_lbl_3_rodata_768 {
    u8 pad_0[0x78];
    f32 seven;
    u8 pad_7C[0x10C];
    f32 one;
    f32 half;
    u8 pad_190[0x40];
    f32 zero;
    u8 pad_1D4[0x180];
    f32 twentythree;
    u8 pad_358[0xC];
    f32 twelve;
    u8 pad_368[0x40];
    f32 unk_3A8;
    f32 unk_3AC;
    f32 five;
};

struct fn_3_2BFB4_lbl_3_rodata_768 {
    u8 pad_0[0x22C];
    f32 unk_22C;
    u8 pad_230[0x1E8];
    f32 unk_418;
    u8 pad_41C[0x25C];
    f32 unk_678;
};

struct fn_3_2C164_lbl_3_rodata_768 {
    u8 pad_0[0x22C];
    f32 unk_22C;
    u8 pad_230[0x1E8];
    f32 unk_418;
    u8 pad_41C[0x25C];
    f32 unk_678;
};

struct fn_3_20374_lbl_3_rodata_768 {
f32 unk_0; u8 pad_4[0x94]; f64 unk_98; u8 pad_A0[0xE8]; f32 unk_188;
u8 pad_18C[0x6C]; f64 unk_1F8; u8 pad_200[0x28]; f32 unk_228;
u8 pad_22C[0x5C]; f32 unk_288,unk_28C,unk_290,unk_294,unk_298,unk_29C,unk_2A0,unk_2A4,unk_2A8;
};


typedef struct Sig_fn_8006F038_Vec3 { f32 x,y,z; } Sig_fn_8006F038_Vec3;

struct fn_3_2B268_lbl_1_bss_7F0C0 {
    u8 pad_0[0x48F8];
    u32 unk_48F8;
};

typedef struct Sig_fn_1_8D210_fn_1_8D210_car {
    f32 position[6];
    f32 scale_z;
    f32 scale_y;
    f32 scale_x;
    f32 field_24;
    u16 field_28;
    u16 field_2a;
    u16 field_2c;
    u16 field_2e;
    u16 field_30;
    u16 field_32;
    u32 field_34;
    u8 field_38;
    u8 field_39;
    u8 field_3a;
    u8 pad_3b;
    u32 field_3c;
    u8 field_40;
    u8 pad_41[3];
    f32 field_44;
    f32 field_48;
    f32 field_4c;
    f32 field_50;
    s16 field_54;
    u8 pad_56[2];
    s32 field_58;
    u8 field_5c[4];
    u32 field_60;
} Sig_fn_1_8D210_fn_1_8D210_car;

typedef s32 (*Sig_fn_1_8D210_fn_1_8D210_callback)(u32);

struct fn_3_2BFB4_lbl_801A66B4 {
    u32 unk_0;
};

typedef struct Rgba {
    u8 r, g, b, a;
} Rgba;

typedef struct {
    u32 unk_0;
    u32 unk_4;
    u32 unk_8;
    Vec3 pos;
    u32 unk_18[7];
} Fn3_1FF7C_Camera;

typedef struct {
    u8 pad_0[0x60];
    Vec3 pos;
    f32 unk_6C;
} Fn3_1FF7C_Mtx;

typedef struct {
    u32 flags;
    u8 pad_4[0x1C];
} Fn3_1FF7C_Entry;

typedef struct {
    u8 pad_0[0x18];
    u16 count;
    u8 pad_1A[0x26];
    Fn3_1FF7C_Entry entries[1];
} Fn3_1FF7C_Model;


typedef struct {
    u8 pad_0[0x8];
    u16 unk_8;
    u8 pad_A[0x6];
    u16 unk_10;
    u16 unk_12;
} fn_3_1A648_Pad;

typedef struct fn_3_273F4_Pool {
    u8 pad_0[0x1c];
    f32 unk_1C;
    u8 pad_20[0x40];
    f32 unk_60;
    u8 pad_64[0x11c];
    f32 unk_180;
    u8 pad_184[0x4];
    f32 unk_188;
    u8 pad_18C[0x44];
    f32 unk_1D0;
    u8 pad_1D4[0x58];
    f32 unk_22C;
    u8 pad_230[0x14c];
    f32 unk_37C;
    u8 pad_380[0x74];
    f32 unk_3F4;
    u8 pad_3F8[0xc];
    f32 unk_404;
    u8 pad_408[0x10];
    f32 unk_418;
    u8 pad_41C[0xf8];
    f32 unk_514;
    u8 pad_518[0x4];
    f32 unk_51C;
    u8 pad_520[0x24];
    f32 unk_544;
    u8 pad_548[0x1c];
    f32 unk_564;
    u8 pad_568[0x34];
    u32 unk_59C;
    u32 unk_5A0;
    u32 unk_5A4;
    u32 unk_5A8;
    f32 unk_5AC;
    f32 unk_5B0;
    f32 unk_5B4;
    f32 unk_5B8;
    f32 unk_5BC;
    f32 unk_5C0;
    f32 unk_5C4;
    f32 unk_5C8;
    f32 unk_5CC;
} fn_3_273F4_Pool;



typedef struct { u32 value; } DrawColor;
static inline void draw(void *obj, s16 start, s16 base, DrawColor *items) {
    s32 half;
    s32 y;
    s16 width;
    s32 x;
    s16 i;
    u16 size;
    u32 item;

    size = lbl_3_bss_A2438.unk_C * 2 + 1;
    half = size >> 1;
    i = -half;
    x = base + i;
    y = start - half;
    width = size;
    while (i <= half) {
        item = items->value;
        fn_3_146C0(obj, y, x, width, &item);
        x++;
        i++;
    }
}

#pragma opt_propagation off
void fn_3_1BA20(void *arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s32 *arg5) {
    s32 v7, v1, v4, v3, v5;
    s16 v10;
    f32 loc_28;
    f32 t0;
    s16 v24, v22;
    s32 v21, v20, v19, v18;
    s16 v27, v28, v36, v44;
    s32 v26, v35, v43, v51;
    u16 v25, v34, v42, v50;
    s16 v32, v39, v47, v55;
    s32 v31, v40, v48, v54;
    u32 v23, v33, v41, v49;
    DrawColor loc_14, loc_10, loc_C, loc_8;
    f32 v59, v62, v68;

    v1 = arg3 - arg1;
    v4 = arg4 - arg2;
    v10 = PPC_ABS(v1) > PPC_ABS(v4) ? PPC_ABS(v1) : PPC_ABS(v4);
    t0 = lbl_8006D118(&loc_28, 1.0f);
    v21 = (v10 * t0);
    v19 = (2.0f + (1.0f + ((-2.0f * loc_28) * v10)));
    v18 = (1.0f + (2.0f + ((-4.0f * loc_28) * v10)));
    v20 = 0;
    while ((s16)v21 >= 0) {
        v22 = v20;
        v24 = v21;
        loc_14 = *(DrawColor *)arg5;
        draw(arg0, arg1 + v24, arg2 + v22, &loc_14);
        loc_10 = *(DrawColor *)arg5;
        draw(arg0, arg1 - v24, arg2 + v22, &loc_10);
        loc_C = *(DrawColor *)arg5;
        draw(arg0, arg1 + v24, arg2 - v22, &loc_C);
        loc_8 = *(DrawColor *)arg5;
        draw(arg0, arg1 - v24, arg2 - v22, &loc_8);
        if ((s16)v19 < 0) {
            v20++;
            v19 = ((s16)v19 + (2.0f + (4.0f * (s16)v20)));
            v18 = ((s16)v18 + (4.0f * (s16)v20));
        } else if ((s16)v18 >= 0) {
            v21--;
            v19 = ((s16)v19 - (4.0f * (s16)v21));
            v18 = ((s16)v18 - ((4.0f * (s16)v21) - 2.0f));
        } else {
            v20++;
            v21--;
            v19 = ((s16)v19 + (2.0f + ((4.0f * (s16)v20) - (4.0f * (s16)v21))));
            v18 = ((s16)v18 + (2.0f + ((4.0f * (s16)v20) - (4.0f * (s16)v21))));
        }
    }
}
#pragma opt_propagation reset


void fn_3_1BF08(void *data, fn_3_1BF08_s16 x1, fn_3_1BF08_s16 y1, fn_3_1BF08_s16 x2, fn_3_1BF08_s16 y2, fn_3_1BF08_u32 *color) {
fn_3_1BF08_s32 dx = x2 - x1;
fn_3_1BF08_s32 dy = y2 - y1;
fn_3_1BF08_s16 radius;
fn_3_1BF08_f32 scale;
fn_3_1BF08_f32 step;
fn_3_1BF08_f32 k;
fn_3_1BF08_s16 x;
fn_3_1BF08_s16 y;
fn_3_1BF08_s16 d1;
fn_3_1BF08_s16 d2;
fn_3_1BF08_u32 c0;
fn_3_1BF08_u32 c1;
radius = PPC_ABS(dx) > PPC_ABS(dy) ? PPC_ABS(dx) : PPC_ABS(dy);
k = ((fn_3_1BF08_f32)lbl_8006D118( (f32 *)(fn_3_1BF08_f32 *)(&scale), 1.0f));
x = radius * k;
d1 = 2.0f + (1.0f + (fn_3_1BF08_f32)((fn_3_1BF08_f32)(-2.0f * scale) * radius));
d2 = 1.0f + (2.0f + (fn_3_1BF08_f32)((fn_3_1BF08_f32)(-4.0f * scale) * radius));
y = 0;
while (x >= 0) {
c0 = *color;
fn_3_1B4BC(data, x1 - x, y1 - y, x1 + x, y1 - y, (LineColor *)(fn_3_1BF08_u32 *)(&c0));
c1 = *color;
fn_3_1B4BC(data, x1 - x, y1 + y, x1 + x, y1 + y, (LineColor *)(fn_3_1BF08_u32 *)(&c1));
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
d1 = d1 + (2.0f + ((fn_3_1BF08_f32)(4.0f * y) - (fn_3_1BF08_f32)(4.0f * x)));
d2 = d2 + (2.0f + ((fn_3_1BF08_f32)(4.0f * y) - (fn_3_1BF08_f32)(4.0f * x)));
}
}
}

#if VERSION == VERSION_PAL
/* GFZP01 only: the yes/no line of the confirm box, which GFZE01 prints inline in fn_3_18960. */
void fn_3_1C364(Obj_3_bss_A2438 *state, f32 scale_x, f32 scale_y, s32 language) {
if (language != 5) fn_1_496FC(320.0f, 260.0f);
fn_1_495C8(9);
fn_1_4955C(scale_x, scale_y);
fn_1_4AE0C((char *)"%s%s%s   %s%s%s\n",
state->unk_10 ? (char *)"/bcfff200/" : (char *)"/bcffffff/",
(char *)lbl_3_data_3C94[3][lbl_801A66B4],
(char *)"/bcffffff/",
state->unk_10 ? (char *)"/bcffffff/" : (char *)"/bcfff200/",
(char *)lbl_3_data_3C94[4][lbl_801A66B4],
(char *)"/bcffffff/");
}
#endif
