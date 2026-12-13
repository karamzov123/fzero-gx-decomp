#include "types.h"
#include "game/main_rel/parts.h"
#include "rel/main_rel/part_display.h"
#include "ppc_intrinsics.h"
#include "font.h"
#include "psvec.h"
#include "game/pad.h"
#include "game/vec3.h"
#include "rel/customize/globals.h"
#include "rel/main_rel/game.h"
#include "version.h"

/* Emblem paste editor (retail file name "emb_paste_editor.c", __FILE__ of its allocations): pastes saved
 * emblems onto the selected machine's parts in the garage. */

/* The message tables hold English, German, French, Spanish, Italian and Japanese; only the PAL release fills the
 * four European columns. */
#if VERSION == VERSION_PAL
#define EMB_PASTE_EURO(de, fr, es, it) de, fr, es, it
#else
#define EMB_PASTE_EURO(de, fr, es, it) "", "", "", ""
#endif

typedef struct { f32 x, y, z; } Vec;
typedef struct { s16 x, y, z; } Rot;
typedef struct { f32 v[4][4]; } Matrix44;
typedef struct { f32 v[3][4]; } Matrix34;

/* Two points: a camera's eye and target, or an emblem's placement. */
typedef struct {
    Vec3 a;
    Vec3 b;
} PasteView;

/* One pasted emblem of a machine (0x2060 bytes). */
typedef struct {
    s16 unk_0;  /* part */
    u8 pad_2[0x2];
    u32 unk_4;  /* flags: bit 31 used */
    S16Vec3 unk_8;
    u8 pad_E[0x2];
    f32 unk_10;
    f32 unk_14;
    u8 pad_18[0xD];
    u8 unk_25;
    u8 pad_26[0x2];
    PasteView unk_28;
    f32 unk_40;
    f32 unk_44;
    u8 pad_48[0x18];
    u8 unk_60[0x2000];  /* emblem image */
} PasteEntry;

typedef struct {
    u8 unk_0;
    u8 pad_1[0x7];
} PasteSel;

/* One garage machine's paste record (0x81C0 bytes). */
typedef struct {
    u32 unk_0;
    u8 pad_4;
    u8 unk_5;
    u8 pad_6;
    u8 unk_7;  /* pasted count */
    u8 unk_8;
    u8 pad_9[0x17];
    PasteEntry unk_20[4];
    u8 unk_81A0;  /* machine kind (4, 40: custom bodies) */
    u8 pad_81A1[0x3];
    PasteSel unk_81A4[3];
    u8 pad_81BC[0x4];
} PasteSlot;

/* lbl_3_bss_7EDD8: the editor state (0x68 bytes). */
typedef struct {
    u32 unk_0;
    u32 unk_4;
    u16 unk_8;
    s16 unk_A;
    u32 unk_C;  /* state: one bit, cntlzw indexes lbl_3_data_3234 */
    u32 unk_10;  /* previous state */
    u8 unk_14;  /* pad port */
    u8 unk_15;  /* selected entry */
    u8 pad_16[0x2];
    u32 unk_18;
    s16 unk_1C;
    u8 unk_1E;
    u8 unk_1F;
    u8 unk_20;
    u8 unk_21;
    s16 unk_22;
    s16 unk_24;
    S16Vec3 unk_26;
    s32 unk_2C[4];
    u8 unk_3C;
    u8 pad_3D[0x3];
    u32 unk_40;
    s16 unk_44;
    u8 unk_46;
    u8 unk_47;
    s16 unk_48;
    s16 unk_4A;
    s16 unk_4C;
    s16 unk_4E;
    u8 unk_50;
    u8 unk_51;
    u8 pad_52[0x16];
} PasteState;

typedef struct {
    void **unk_0;
    u32 unk_4;
    u32 unk_8;
} CarPartSlot;

/* The machine being edited (0x440 bytes). */
typedef struct {
    u8 pad_0[0x328];
    s8 unk_328;
    u8 pad_329[0xB];
    CarPartSlot unk_334[7];
    u8 pad_388[0x8];
    u32 unk_390;
    u8 pad_394[0xC];
    void *unk_3A0;
    void *unk_3A4;
    u8 pad_3A8[0x12];
    s16 unk_3BA;
    u8 pad_3BC[0x84];
} Car;

/* lbl_3_bss_87000: the emblem banks of the library (two memory card rows and the disc). */
typedef struct {
    u16 unk_0;
    u8 *unk_4;
    void **unk_8;
} PasteBank;

typedef struct {
    Car *unk_0;
    u8 unk_4;
    u8 pad_5[0x7];
    u32 unk_C;
    u8 pad_10[0x10410];
    u32 unk_10420;
    void (*unk_10424)(void);
    void (*unk_10428)(void);
    void (*unk_1042C)(void);
    u8 pad_10430[0x10];
} PasteWork;

typedef struct {
    u32 unk_0;
    PasteView view;
    f32 unk_1C;
    s16 unk_20;
    u16 unk_22;
} PasteCam;

/* Placement limits of a part: emblem scale range, then the box an emblem stays in. */
typedef struct {
    f32 x;
    f32 y;
    Vec3 lo;
    Vec3 hi;
} PasteBounds;

typedef struct {
    s32 unk_0;
    char *unk_4;
    void (*unk_8)(void);
} PasteStateHandler;

typedef struct { u8 bytes[0x5C]; } LoadResult;

typedef struct {
    f32 stick_x;
    f32 stick_y;
    f32 substick_x;
    f32 substick_y;
    f32 trigger_l;
    f32 trigger_r;
    u8 pad_18[0x8];
} AnalogPad;


typedef struct GXLightObj {
    u32 dummy[16];
} GXLightObj;

extern GamePad lbl_1_bss_9F8[4];
extern AnalogPad lbl_1_bss_BF0[];
extern s16 lbl_1_bss_96A;
extern const FontDrawPacket lbl_1_rodata_26F8;
extern u32 lbl_801A6410;
extern u32 lbl_801A66A0;
extern s32 lbl_801A66B4;

extern s32 fn_1_A5DC4(void);
extern s32 fn_1_4FC50();
extern u16 fn_1_48690(u32);
extern f32 lbl_8006D188(u32);
extern void fn_1_50190(void *, f32, f32, f32, f32, f32, f32);
extern void fn_1_50164(f32, f32, f32, f32, void *);
extern void fn_1_50A90(void *, s32, s32, s32, s32);
extern void fn_1_49410(void);
extern void fn_1_49514(GXColor *);
extern void fn_1_495C8(u8);
extern void fn_1_4954C(f32);
extern void fn_1_49590(f32);
extern void fn_1_495B0(u32);
extern void fn_1_4955C(f32, f32);
extern void fn_1_496FC(f32, f32);
extern char *fn_1_14EA74(s16, char *, s16);
extern u32 fn_1_4AEC0(u32);
extern void fn_1_870BC(u32, u32, u32, u32, u32, f32);
extern void fn_1_87238(void *, s32, f32);
extern void fn_1_151BDC(void *);
extern u32 fn_1_14E2DC(u32, u32, f32);
extern void fn_80008BEC(void *, int, u32);
extern void fn_80008BA8(void *, void *, u32);
extern f32 fn_1_A6FE8(void);
extern void C_MTXPerspective(void *, f32, f32, f32, f32);
extern void fn_800737E4(void *, s32);
extern void fn_1_FD844(void *, void *);
extern void fn_1_FD1D4(void);
extern void fn_1_FD27C(void);
extern void fn_1_FD324(void);
extern void fn_1_FDC00(void);
extern void fn_1_133DBC(void *);
extern void fn_1_134AD4(void);
extern void fn_1_13ABA8(u32);
extern void fn_1_138120(char *);
extern u32 camera_update_state(void *);
extern void lbl_8006DCA4(void);
extern void mathutil_mtxA_rotate_x(s16);
extern void mathutil_mtxA_rotate_y(s16);
extern void fn_80072558(void);
extern void lbl_8006DB74(void *);
extern void lbl_8006DBAC(void *);
extern void fn_1_55210(void *);
extern void fn_1_FCFA4(void *);
extern void fn_1_FD388(void *, f32);
extern void fn_3_2C73C(void *, void *, Vec *, Vec *, Rot *, f32, f32);
extern void lbl_8006E1D8(Vec3 *, f32, f32, f32);
extern void fn_1_7BCCC(Vec3 *);
extern void GXInitLightPos(GXLightObj *, f32, f32, f32);
extern void GXInitLightDir(GXLightObj *, f32, f32, f32);
extern void GXInitLightSpot(GXLightObj *, f32, int);
extern void GXInitLightColor(GXLightObj *, GXColor *);
extern void GXInitLightDistAttn(GXLightObj *, f32, f32, int);
extern void fn_1_7BB80(GXLightObj *, int);
extern void fn_1_7BD6C(int);
extern void fn_80074CF4(f32, f32, f32);
extern void fn_1_A2D84(u32);
extern void fn_1_FC414(void *, void *);
extern void lbl_8006D5A4(Vec3 *a, Vec3 *b, Vec3 *out, f32 t);
extern s32 fn_1_1310E0(void);
extern s32 fn_1_B7F08(void);
extern u32 fn_3_12D4(void);
extern void fn_1_130EE8(u32, u32);
extern void fn_1_130F98(void);
extern void fn_1_131004(void);
extern void fn_1_131050(PasteSlot *, u32);
extern void fn_3_131C(s32, const char *);
extern void fn_3_14C4(void *);
extern void fn_1_4A00(s32, u8, void *);
extern void fn_1_FDFF4(void);
extern u32 fn_1_435C(u32);
extern void fn_1_426C(u32);
extern void lbl_8006D758(void);
extern void lbl_8006E1B0(void *, void *);
extern void fn_8006E250(void *, void *);
extern void fn_1_A176C(void *, u32);
extern s32 fn_1_3F8C(void *, void (*)(void), u32, u32);
extern s32 fn_1_80CC4(u32, u32, u32, void *);
extern void *fn_1_7F254(void *, s32);
extern int fn_1_45730(void *, LoadResult *);
extern u32 fn_1_45B2C(LoadResult *);
extern void fn_1_458A0(LoadResult *, void *, u32, u32);
extern void fn_1_45850(LoadResult *);
extern s32 fn_1_F7BE4(s16);
extern void fn_1_46B4(u32, void *, char *, s32);
extern void fn_1_14DC68(void *, s16);
extern void fn_1_7F3AC(Car *);
extern void fn_1_80F1C(s32, void *);

void fn_3_C400(void);
void fn_3_CE94(s16 arg3);
void fn_3_D9A0(void);
void fn_3_E5D4(PasteCam *cam);
void fn_3_E6F8(void);
void fn_3_F044(void);
void fn_3_F878(void);
s16 fn_3_F948(PasteEntry *entry);
void fn_3_F984(void);
void fn_3_FD30(void);
void fn_3_10260(void);
void fn_3_104C4(void);
void fn_3_106FC(void);
void fn_3_10B68(void);
void fn_3_10CB8(void);
void fn_3_113AC(void);
void fn_3_1180C(void);
void fn_3_118BC(void);
int fn_3_11930(void);
void fn_3_11974(void);
void fn_3_11994(s16 arg0, s16 arg1, PasteEntry *src, PasteEntry *dst);
void fn_3_11A38(void);
char *fn_3_11FD0(s32 index, u32 value);
void fn_3_12E4C(Car *self, u8 index, Vec3 *lo, Vec3 *hi);
void fn_3_12FD4(u32 arg0, u8 arg1, u8 arg2, f32 *x, f32 *y);

static PasteSlot *lbl_3_bss_7EDC0;
static u32 lbl_3_bss_7EDC4;
static void *lbl_3_bss_7EDC8;
static Car *lbl_3_bss_7EDCC;
static void *lbl_3_bss_7EDD0;
static u8 lbl_3_bss_7EDD4;
static u8 lbl_3_bss_7EDD5;
static u8 lbl_3_bss_7EDD6;
static PasteState lbl_3_bss_7EDD8;
PasteSlot lbl_3_bss_7EE40 __attribute__((aligned(32)));
static PasteBank lbl_3_bss_87000[3] __attribute__((aligned(32)));
static PasteSlot lbl_3_bss_87040 __attribute__((aligned(32)));
static PasteWork lbl_3_bss_8F200 __attribute__((aligned(32)));
static PasteCam lbl_3_bss_9F640;
static u8 lbl_3_bss_9F664;
static u8 lbl_3_bss_9F665;
static f32 lbl_3_bss_9F668;
static PasteCam lbl_3_bss_9F66C;
static PasteCam lbl_3_bss_9F690;
static u8 lbl_3_bss_9F6B4;
static f32 lbl_3_bss_9F6B8;
static S16Vec3 lbl_3_bss_9F6BC;
static u32 lbl_3_bss_9F6C4;
static Vec3 lbl_3_bss_9F6C8;
static Vec3 lbl_3_bss_9F6D4;
/* nothing in the TU reads or writes it; retail keeps it at the end of the TU's .bss */
static u8 lbl_3_bss_9F6E0[0x2088];

#if VERSION == VERSION_PAL
/* caption of the remove confirmation */
static char *emb_paste_remove_text[6] = {"Remove the Emblem.", "Abzeichen entfernen.", "Retirer l'embl\350me.", "Quitar el escudo.", "Rimuovi simbolo.", "\203G\203\223\203u\203\214\203\200\202\360\202\315\202\252\202\265\202\334\202\267"};
#endif
static s16 lbl_3_data_1A40 = -1;
static char *lbl_3_data_1AB4[6] = {VERSION_SELECT("Saving current changes.\n Is this OK? ", "Save current changes. OK?", "Saving current changes.\n Is this OK? "), EMB_PASTE_EURO("Aktuelle \304nderungen speichern?", "Voulez-vous sauvegarder les derniers changements?", "\277Deseas guardar los cambios?", "Vuoi salvare i cambiamenti attuali?"), "\214\273[\202\260\202\361]\215\335[\202\264\202\242]\202\314\225\317[\202\326\202\361]\215X[\202\261\202\244]\202\360\203Z\201[\203u\202\265\202\334\202\267\201B\n\202\346\202\353\202\265\202\242\202\305\202\267\202\251?"};
static char *lbl_3_data_1B9C[6] = {VERSION_SELECT("Pasted objects have changed.\n Preparing to save and return to the Garage.\nIs this OK? ", "Pasted objects have changed.\nPreparing to save and return to the Garage.\nIs this OK?", "Pasted objects have changed.\n Preparing to save and return to the Garage.\nIs this OK? "), EMB_PASTE_EURO("Die angebrachten Objekte wurden\nver\344ndert. Soll gespeichert und zum Fuhrpark\nzur\374ckgekehrt werden?", "Les objets coll\351s ont \351t\351 modifi\351s.\nVoulez-vous sauvegarder et retourner au garage?\n", "Los objetos pegados han cambiado.\nSe guardar\341n los datos y volver\341s al garaje.\n\277Deseas continuar?", "I pezzi usati sono cambiati.\n Vuoi salvare e tornare al garage?"), "\223\\[\202\315]\202\350\225t[\202\302]\202\257\202\252\225\317[\202\326\202\361]\215X[\202\261\202\244]\202\263\202\352\202\304\202\242\202\334\202\267\201B\n\203Z\201[\203u\202\265\202\304\221O[\202\334\202\246]\202\314\211\346[\202\252]\226\312[\202\337\202\361]\202\311\226\337[\202\340\202\307]\202\350\202\334\202\267\201B\n\202\346\202\353\202\265\202\242\202\305\202\267\202\251?"};
static char *lbl_3_data_1C4C[6] = {VERSION_SELECT("Returning to the previous screen\n without saving current changes.\n Is this OK? ", "Return to previous screen\nwithout saving changes. OK?", "Returning to the previous screen\n without saving current changes.\n Is this OK? "), EMB_PASTE_EURO("Ohne Speichern zur\374ck zum\nvorherigen Bildschirm. Einverstanden?", "Voulez-vous retourner \340 l'\351cran\npr\351c\351dent sans sauvegarder les changements?", "\277Deseas volver a la \npantalla anterior sin guardar los cambios?", "Vuoi tornare allo schermo\nprecedente senza salvare?"), "\203Z\201[\203u\202\271\202\270\202\311\221O[\202\334\202\246]\202\314\211\346[\202\252]\226\312[\202\337\202\361]\202\311\226\337[\202\340\202\307]\202\350\202\334\202\267\201B\n\202\346\202\353\202\265\202\242\202\305\202\267\202\251?"};
static char *lbl_3_data_1C80[6] = {"Body Parts", EMB_PASTE_EURO("Panzerung", "Carrosserie", "Carrocer\355a", "Scocca"), "\203{\203f\203B\203p\201[\203c"};
static char *lbl_3_data_1CBC[6] = {"Cockpit Parts", EMB_PASTE_EURO("Cockpit", "Cockpit", "Cabina", "Abitacolo"), "\203R\203N\203r\203b\203g\203p\201[\203c"};
static char *lbl_3_data_1CF8[6] = {VERSION_SELECT("Booster Parts", "Booster Parts", "Boost Parts"), EMB_PASTE_EURO("Turbo", "Booster", "Turbo", "Turbo"), "\203u\201[\203X\203^\201[\203p\201[\203c"};
static char *lbl_3_data_1D44[6] = {VERSION_SELECT("Fire Stingray Body", "Fire Stingray Body", "Fire Stingrey's Body"), EMB_PASTE_EURO("Panzerung Fire Stingray", "Carrosserie du Fire Stingray", "Carrocer\355a de la Fire Stingray", "Fire Stingray Scocca"), "\203t\203@\203C\203A\203X\203e\203B\203\223\203O\203\214\203C\202\314\203{\203f\203B"};
static char *lbl_3_data_1D94[6] = {VERSION_SELECT("Fire Stingray Parts 1", "Fire Stingray Parts 1", "Fire Stingrey's Parts"), EMB_PASTE_EURO("Fire Stingray Teile 1", "El\351ments du Fire Stingray 1", "M\363dulos de la Fire Stingray 1", "Fire Stingray Pezzi 1"), VERSION_SELECT("\203t\203@\203C\203A\203X\203e\203B\203\223\203O\203\214\203C\202\314\203p\201[\203c", "\203t\203@\203C\203A\203X\203e\203B\203\223\203O\203\214\203C\202\314\203p\201[\203c\202P", "\203t\203@\203C\203A\203X\203e\203B\203\223\203O\203\214\203C\202\314\203p\201[\203c")};
static char *lbl_3_data_1DE4[6] = {VERSION_SELECT("Rainbow Phoenix Body", "Rainbow Phoenix Body", "Rainbow Phenix's Body"), EMB_PASTE_EURO("Panzerung Rainbow Phoenix", "Carrosserie du Rainbow Phoenix", "Carrocer\355a de la Rainbow Phoenix", "Rainbow Phoenix Scocca"), "\203\214\203C\203\223\203{\201[\203t\203F\203j\203b\203N\203X\202\314\203{\203f\203B"};
static char *lbl_3_data_1E38[6] = {VERSION_SELECT("Rainbow Phoenix Parts 1", "Rainbow Phoenix Parts 1", "Rainbow Phenix's Parts1"), EMB_PASTE_EURO("Rainbow Phoenix Teile 1", "El\351ments du Rainbow Phoenix 1", "M\363dulos de la Rainbow Phoenix 1", "Rainbow Phoenix Pezzi 1"), "\203\214\203C\203\223\203{\201[\203t\203F\203j\203b\203N\203X\202\314\203p\201[\203c\202P"};
static char *lbl_3_data_1E8C[6] = {VERSION_SELECT("Rainbow Phoenix Parts 2", "Rainbow Phoenix Parts 2", "Rainbow Phenix's Parts2"), EMB_PASTE_EURO("Rainbow Phoenix Teile 2", "El\351ments du Rainbow Phoenix 2", "M\363dulos de la Rainbow Phoenix 2", "Rainbow Phoenix Pezzi 2"), "\203\214\203C\203\223\203{\201[\203t\203F\203j\203b\203N\203X\202\314\203p\201[\203c\202Q"};
static char *lbl_3_data_1EBC[2][6] = {
    {VERSION_SELECT("NO", "NO", "No"), EMB_PASTE_EURO("NEIN", "NON", "NO", "NO"), "\202\242\202\242\202\246"},
    {VERSION_SELECT("YES", "YES", "Yes"), EMB_PASTE_EURO("JA", "OUI", "S\315", "S\315"), "\202\315\202\242"}
};
static PasteBounds lbl_3_data_1EEC[44] = {
    {0.5f, 0.4f, {-2.5f, -1.0f, -3.0f}, {2.5f, 2.0f, 3.5f}},
    {0.6f, 0.4f, {-1.6f, -0.8f, -2.7f}, {1.6f, 1.6f, 2.4f}},
    {0.6f, 0.4f, {-1.8f, -0.8f, -2.7f}, {1.8f, 1.6f, 2.7f}},
    {0.5f, 0.42f, {-1.8f, -0.8f, -3.0f}, {1.8f, 1.6f, 3.0f}},
    {0.5f, 0.25f, {-1.8f, -0.8f, -2.6f}, {1.8f, 1.6f, 3.0f}},
    {0.6f, 0.42f, {-2.5f, -0.8f, -2.6f}, {2.5f, 2.0f, 2.6f}},
    {0.65f, 0.5f, {-1.8f, -0.8f, -2.6f}, {1.8f, 2.0f, 2.6f}},
    {0.6f, 0.4f, {-1.8f, -0.8f, -2.6f}, {1.8f, 1.6f, 2.6f}},
    {0.5f, 0.4f, {-1.8f, -0.8f, -2.6f}, {1.8f, 2.0f, 2.6f}},
    {0.5f, 0.5f, {-2.0f, -0.8f, -2.8f}, {2.0f, 2.2f, 2.8f}},
    {0.6f, 0.4f, {-2.0f, -0.8f, -2.8f}, {2.0f, 2.2f, 2.8f}},
    {0.5f, 0.45f, {-2.0f, -0.8f, -2.2f}, {2.0f, 2.0f, 2.8f}},
    {0.5f, 0.5f, {-1.8f, -0.8f, -2.8f}, {1.8f, 2.5f, 3.2f}},
    {0.6f, 0.4f, {-1.8f, -0.8f, -2.8f}, {1.8f, 1.8f, 2.8f}},
    {0.6f, 0.35f, {-1.8f, -0.8f, -2.8f}, {1.8f, 1.8f, 2.8f}},
    {0.6f, 0.35f, {-1.8f, -0.8f, -2.8f}, {1.8f, 1.6f, 2.8f}},
    {0.5f, 0.5f, {-1.8f, -0.8f, -2.7f}, {1.8f, 1.6f, 2.7f}},
    {0.5f, 0.5f, {-1.8f, -0.8f, -2.7f}, {1.8f, 1.6f, 3.0f}},
    {0.5f, 0.38f, {-1.8f, -0.8f, -2.7f}, {1.8f, 2.3f, 3.0f}},
    {0.65f, 0.48f, {-1.8f, -0.8f, -2.7f}, {1.8f, 2.2f, 3.0f}},
    {0.5f, 0.5f, {-1.8f, -0.8f, -2.7f}, {1.8f, 2.2f, 3.0f}},
    {0.6f, 0.4f, {-1.8f, -0.8f, -2.7f}, {1.8f, 2.0f, 3.0f}},
    {0.5f, 0.14f, {-1.8f, -0.8f, -2.7f}, {1.8f, 1.8f, 3.0f}},
    {0.6f, 0.5f, {-2.0f, -0.8f, -2.7f}, {2.0f, 2.4f, 3.0f}},
    {0.5f, 0.2f, {-2.0f, -0.8f, -2.7f}, {2.0f, 2.0f, 3.0f}},
    {0.5f, 0.3f, {-2.0f, -0.8f, -2.7f}, {2.0f, 2.0f, 2.7f}},
    {0.5f, 0.35f, {-2.0f, -0.8f, -2.7f}, {2.0f, 2.0f, 2.7f}},
    {0.5f, 0.35f, {-2.0f, -0.8f, -2.7f}, {2.0f, 2.0f, 2.7f}},
    {0.5f, 0.3f, {-2.0f, -0.8f, -2.7f}, {2.0f, 2.2f, 3.0f}},
    {0.6f, 0.3f, {-2.3f, -0.8f, -3.3f}, {2.3f, 2.8f, 3.0f}},
    {0.6f, 0.3f, {-2.3f, -0.8f, -3.0f}, {2.3f, 2.3f, 3.0f}},
    {0.5f, 0.15f, {-2.3f, -0.8f, -2.5f}, {2.4f, 2.3f, 2.8f}},
    {0.6f, 0.2f, {-1.9f, -0.8f, -2.5f}, {1.9f, 2.8f, 3.3f}},
    {0.4f, 0.15f, {-2.5f, -0.8f, -2.9f}, {2.5f, 2.3f, 3.3f}},
    {0.5f, 0.2f, {-2.5f, -0.8f, -2.9f}, {2.5f, 2.3f, 3.3f}},
    {0.5f, 0.15f, {-1.6f, -0.8f, -1.8f}, {1.6f, 1.8f, 2.0f}},
    {0.5f, 0.3f, {-2.0f, -0.8f, -2.5f}, {2.0f, 2.0f, 2.5f}},
    {0.5f, 0.35f, {-2.0f, -0.8f, -2.3f}, {2.0f, 2.2f, 2.4f}},
    {0.5f, 0.5f, {-2.0f, -0.8f, -3.0f}, {2.0f, 2.2f, 3.2f}},
    {0.5f, 0.4f, {-2.0f, -0.8f, -2.9f}, {2.0f, 2.5f, 2.8f}},
    {0.65f, 0.3f, {-2.5f, -0.8f, -3.0f}, {2.5f, 2.2f, 2.8f}},
    {0.5f, 0.5f, {-0.8f, -1.0f, -2.0f}, {1.9f, 0.8f, 1.0f}},
    {0.5f, 0.5f, {-1.9f, -1.0f, -2.0f}, {0.8f, 0.8f, 1.0f}},
    {0.5f, 0.5f, {-0.5f, -0.8f, -1.8f}, {0.5f, 1.8f, 0.9f}}
};
static PasteBounds lbl_3_data_246C[75] = {
    {0.5f, 0.34f, {-2.3f, -0.7f, -2.0f}, {2.3f, 1.9f, 1.5f}},
    {0.5f, 0.4f, {-2.6f, -0.7f, -1.5f}, {2.6f, 1.3f, 2.3f}},
    {0.5f, 0.5f, {-2.3f, -1.0f, -2.3f}, {2.3f, 2.0f, 2.3f}},
    {0.5f, 0.5f, {-1.4f, -1.0f, -2.3f}, {1.4f, 1.5f, 2.6f}},
    {0.5f, 0.3f, {-2.0f, -0.8f, -2.0f}, {2.0f, 1.2f, 2.6f}},
    {0.5f, 0.3f, {-2.5f, -0.9f, -2.2f}, {2.5f, 1.8f, 2.0f}},
    {0.5f, 0.3f, {-2.1f, -1.1f, -1.4f}, {2.1f, 2.1f, 2.5f}},
    {0.45f, 0.5f, {-2.3f, -1.0f, -2.5f}, {2.3f, 2.0f, 2.5f}},
    {0.5f, 0.3f, {-2.0f, -0.8f, -2.3f}, {2.0f, 1.5f, 2.7f}},
    {0.5f, 0.2f, {-2.8f, -0.5f, -1.8f}, {2.6f, 1.5f, 1.8f}},
    {0.5f, 0.1f, {-2.8f, -0.8f, -1.7f}, {2.8f, 1.7f, 2.3f}},
    {0.5f, 0.25f, {-2.0f, -0.8f, -2.5f}, {2.0f, 1.5f, 2.5f}},
    {0.5f, 0.2f, {-2.0f, -0.8f, -1.8f}, {1.8f, 1.8f, 2.3f}},
    {0.5f, 0.25f, {-2.5f, -0.7f, -2.3f}, {2.5f, 2.0f, 2.8f}},
    {0.5f, 0.25f, {-2.4f, -0.9f, -2.8f}, {2.4f, 1.6f, 2.8f}},
    {0.5f, 0.2f, {-1.5f, -1.2f, -2.4f}, {1.5f, 2.5f, 2.4f}},
    {0.5f, 0.2f, {-1.9f, -0.7f, -2.0f}, {1.9f, 2.2f, 4.0f}},
    {0.5f, 0.2f, {-2.1f, -0.7f, -2.0f}, {2.1f, 1.8f, 3.0f}},
    {0.5f, 0.1f, {-1.7f, -0.5f, -2.4f}, {1.7f, 2.5f, 3.0f}},
    {0.5f, 0.36f, {-2.0f, -0.8f, -1.5f}, {2.0f, 1.9f, 2.8f}},
    {0.5f, 0.15f, {-2.0f, -0.8f, -2.5f}, {2.0f, 1.9f, 2.2f}},
    {0.5f, 0.2f, {-2.4f, -0.9f, -2.4f}, {2.4f, 2.0f, 2.4f}},
    {0.5f, 0.2f, {-2.2f, -1.0f, -1.8f}, {2.2f, 2.0f, 2.7f}},
    {0.5f, 0.15f, {-3.1f, -0.7f, -2.2f}, {3.1f, 2.0f, 3.9f}},
    {0.5f, 0.3f, {-3.1f, -0.6f, -2.0f}, {3.1f, 2.0f, 2.6f}},
    {0.5f, 0.4f, {-1.3f, -0.7f, -1.4f}, {1.3f, 1.5f, 1.4f}},
    {0.8f, 0.01f, {-1.3f, -0.7f, -1.5f}, {1.3f, 1.3f, 1.5f}},
    {0.5f, 0.5f, {-1.4f, -0.9f, -2.0f}, {1.4f, 1.5f, 2.5f}},
    {0.5f, 0.2f, {-1.4f, -1.0f, -1.5f}, {1.4f, 1.5f, 1.5f}},
    {0.5f, 0.3f, {-1.5f, -0.8f, -1.5f}, {1.5f, 1.6f, 1.5f}},
    {0.5f, 0.3f, {-1.3f, -0.4f, -1.5f}, {1.3f, 1.3f, 1.6f}},
    {0.5f, 0.3f, {-2.1f, -0.8f, -1.3f}, {2.1f, 1.1f, 1.5f}},
    {0.6f, 0.4f, {-1.5f, -1.0f, -1.6f}, {1.5f, 1.5f, 1.6f}},
    {0.5f, 0.3f, {-2.7f, -0.9f, -1.8f}, {2.7f, 1.4f, 1.6f}},
    {0.5f, 0.2f, {-2.0f, -0.8f, -1.6f}, {2.0f, 1.5f, 1.6f}},
    {0.5f, 0.1f, {-2.0f, -0.8f, -1.6f}, {2.0f, 2.0f, 2.2f}},
    {0.5f, 0.25f, {-2.4f, -0.8f, -1.6f}, {2.4f, 1.4f, 1.6f}},
    {0.5f, 0.45f, {-1.7f, -0.9f, -1.7f}, {1.7f, 1.6f, 3.0f}},
    {0.5f, 0.25f, {-1.7f, -0.9f, -1.6f}, {1.6f, 1.4f, 1.6f}},
    {0.5f, 0.25f, {-1.4f, -0.8f, -1.6f}, {1.4f, 1.4f, 2.0f}},
    {0.5f, 0.2f, {-1.4f, -0.8f, -1.6f}, {1.4f, 1.2f, 1.6f}},
    {0.5f, 0.2f, {-1.4f, -0.8f, -1.6f}, {1.4f, 1.2f, 1.6f}},
    {0.5f, 0.2f, {-1.9f, -0.8f, -1.6f}, {1.9f, 1.4f, 1.6f}},
    {0.5f, 0.3f, {-1.7f, -0.8f, -1.6f}, {1.7f, 1.4f, 1.9f}},
    {0.5f, 0.25f, {-1.9f, -0.8f, -1.6f}, {1.9f, 1.6f, 1.6f}},
    {0.5f, 0.3f, {-1.4f, -0.8f, -1.6f}, {1.4f, 1.5f, 1.6f}},
    {0.5f, 0.2f, {-1.4f, -0.8f, -1.6f}, {1.4f, 2.0f, 1.6f}},
    {0.5f, 0.2f, {-1.4f, -0.8f, -1.6f}, {1.4f, 1.7f, 1.6f}},
    {0.5f, 0.3f, {-1.6f, -0.8f, -1.6f}, {1.6f, 1.7f, 1.6f}},
    {0.5f, 0.34f, {-1.5f, -0.8f, -1.6f}, {1.5f, 1.7f, 1.6f}},
    {0.5f, 0.5f, {-1.8f, -0.7f, -1.5f}, {1.8f, 0.8f, 0.9f}},
    {0.5f, 0.45f, {-1.3f, -1.0f, -0.8f}, {1.3f, 1.2f, 0.8f}},
    {0.5f, 0.45f, {-1.4f, -1.0f, -1.6f}, {1.4f, 1.5f, 0.7f}},
    {0.5f, 0.3f, {-1.4f, -1.5f, -1.6f}, {1.4f, 1.5f, 0.6f}},
    {0.5f, 0.4f, {-1.2f, -0.9f, -1.5f}, {1.2f, 1.5f, 0.9f}},
    {0.5f, 0.3f, {-1.3f, -1.1f, -1.4f}, {1.3f, 1.1f, 0.8f}},
    {0.5f, 0.3f, {-1.5f, -0.8f, -1.3f}, {1.5f, 1.1f, 1.5f}},
    {0.6f, 0.4f, {-1.4f, -1.3f, -2.4f}, {1.4f, 1.3f, 1.0f}},
    {0.5f, 0.2f, {-1.6f, -1.4f, -0.8f}, {1.6f, 1.6f, 1.5f}},
    {0.5f, 0.2f, {-1.7f, -1.2f, -1.2f}, {1.7f, 1.2f, 0.8f}},
    {0.5f, 0.1f, {-2.1f, -0.8f, -2.0f}, {2.1f, 1.5f, 0.8f}},
    {0.5f, 0.25f, {-1.8f, -1.1f, -1.8f}, {1.8f, 1.8f, 0.9f}},
    {0.5f, 0.3f, {-1.9f, -1.1f, -1.7f}, {1.9f, 1.1f, 0.8f}},
    {0.5f, 0.45f, {-2.2f, -1.3f, -1.8f}, {2.2f, 1.1f, 0.7f}},
    {0.5f, 0.2f, {-1.2f, -0.8f, -2.5f}, {1.2f, 1.6f, 0.9f}},
    {0.5f, 0.2f, {-2.2f, -1.2f, -2.0f}, {2.2f, 1.0f, 0.8f}},
    {0.5f, 0.2f, {-2.2f, -1.2f, -1.6f}, {2.2f, 1.1f, 0.8f}},
    {0.5f, 0.3f, {-2.2f, -1.2f, -1.6f}, {2.2f, 1.1f, 0.8f}},
    {0.5f, 0.3f, {-1.6f, -1.5f, -2.0f}, {1.6f, 1.1f, 0.8f}},
    {0.5f, 0.25f, {-1.6f, -1.1f, -1.9f}, {1.6f, 1.1f, 0.8f}},
    {0.5f, 0.3f, {-2.0f, -1.1f, -1.5f}, {2.0f, 1.4f, 0.8f}},
    {0.5f, 0.2f, {-1.5f, -1.2f, -1.5f}, {1.5f, 2.1f, 0.8f}},
    {0.5f, 0.2f, {-1.6f, -1.4f, -1.5f}, {1.6f, 1.3f, 0.8f}},
    {0.5f, 0.15f, {-1.9f, -1.2f, -2.0f}, {1.9f, 1.2f, 1.0f}},
    {0.5f, 0.34f, {-1.9f, -1.0f, -1.7f}, {1.9f, 1.0f, 0.7f}}
};
static char *lbl_3_data_2F78[10][6] = {
    {"Loading Emblem...", EMB_PASTE_EURO("Abzeichen wird geladen...", "Chargement de l'embl\350me...", "Cargando escudo...", "Caricamento Simbolo in corso\205"), "\203G\203\223\203u\203\214\203\200\202\360\203\215\201[\203h\222\206\202\305\202\267\201B"},
    {VERSION_SELECT("Select a Place to Register the Emblem. ", "Select a Place to Paste the Emblem.", "Choose a Place to Register the Emblem. "), EMB_PASTE_EURO("W\344hle die Stelle, an der das Abzeichen angebracht werden soll!", "S\351lectionnez le fichier o\371 enregistrer l'embl\350me.", "Elige un lugar para colocar el escudo.", "Seleziona dove applicare il simbolo."), "\203G\203\223\203u\203\214\203\200\202\360\223o\230^\202\267\202\351\217\352\217\212\202\360\221I\221\360\202\265\202\304\202\255\202\276\202\263\202\242\201B"},
    {VERSION_SELECT("Remove Emblem?", "Remove Emblem?", ""), EMB_PASTE_EURO("Abzeichen entfernen?", "Enlever l'embl\350me?", "\277Quieres quitar el escudo?", "Rimuovi simbolo?"), "\203G\203\223\203u\203\214\203\200\202\360\202\315\202\252\202\265\202\334\202\267\202\251\201H"},
    {VERSION_SELECT("Select Parts. ", "Select Parts", "Select parts. "), EMB_PASTE_EURO("W\344hle Teile!", "S\351lectionnez un \351l\351ment.", "Elige los m\363dulos.", "Seleziona pezzi."), "\203p\201[\203c\202\360\221I\221\360\202\265\202\304\202\255\202\276\202\263\202\242\201B"},
    {VERSION_SELECT("Select an Emblem. ", "Select an Emblem.", "Choose an Emblem. "), EMB_PASTE_EURO("W\344hle Abzeichen!", "S\351lectionnez un embl\350me.", "Elige un escudo.", "Seleziona simbolo."), "\203G\203\223\203u\203\214\203\200\202\360\221I\221\360\202\265\202\304\202\255\202\276\202\263\202\242\201B"},
    {"", "", "", "", "", "\217\343\217\221\202\253\212m\224F\222\206\202\305\202\267\201B"},
    {VERSION_SELECT("Apply Emblem. ", "Apply Emblem.", "Apply Emblem. "), EMB_PASTE_EURO("Abzeichen anbringen.", "Application de l'embl\350me.", "Colocar escudo.", "Applica simbolo."), "\203G\203\223\203u\203\214\203\200\202\360\223\\\202\350\225t\202\257\202\334\202\267\201B"},
    {"", "", "", "", "", ""},
    {"Completing processing...", EMB_PASTE_EURO("Vorgang wird abgeschlossen...", "Processus en cours...", "Completando procesamiento...", "Completamento processo..."), "\217I\227\271\217\210\227\235\222\206\202\305\202\267\201B"},
    {"Confirming save...", EMB_PASTE_EURO("Speichervorgang best\344tigt...", "Confirmation de la sauvegarde...", "Confirmando guardado...", "Conferma salvataggio..."), "\203Z\201[\203u\212m\224F\222\206\202\305\202\267\201B"}
};
static char *lbl_3_data_318C[7][6] = {
    {"\203\255 Rotate Machine", EMB_PASTE_EURO("\203\255 Gleiterteil drehen", "\203\255 Faire pivoter la machine", "\203\255 Rotar nave", "\203\255 Ruota vettura"), "\203\255 \216\324[\202\255\202\351\202\334]\202\314\211\361[\202\251\202\242]\223][\202\304\202\361]"},
    {VERSION_SELECT("\203\246 Move Camera", "\203\246 Move the Machine", "\203\246 Move Camera"), EMB_PASTE_EURO("\203\246 Gleiterteil bewegen", "\203\246 D\351placer la machine", "\203\246 Mover nave", "\203\246 Muovi vettura"), "\203\246 \203J\203\201\203\211\202\314\210\332[\202\242]\223\256[\202\307\202\244]"},
    {"\203\241\203\257 Zoom", EMB_PASTE_EURO("\203\241\203\257 Zoom ", "\203\241\203\257 Zoom ", "\203\241\203\257 Zoom ", "\203\241\203\257 Zoom "), "\203\241\203\257 \203Y\201[\203\200"},
    {"\203\244 Preview", EMB_PASTE_EURO("\203\244 Vorschau", "\203\244 Aper\347u", "\203\244 Vista previa", "\203\244 Anteprima"), "\203\244 \203v\203\214\203r\203\205\201["},
    {"\203\262\203\264 Increase/Reduce Emblem Size", EMB_PASTE_EURO("\203\262\203\264 Abzeichen vergr\366\337ern/verkleinern", "\203\262\203\264 Augmenter/R\351duire la taille de l'embl\350me", "\203\262\203\264 Aumentar / reducir tama\361o del escudo", "\203\262\203\264 Aumenta/Riduci dimensioni simbolo"), "\203\262\203\264 \203G\203\223\203u\203\214\203\200\202\314\212g[\202\251\202\255]\221\345[\202\276\202\242]\201E\217k[\202\265\202\343\202\255 ]\217\254[ \202\265\202\345\202\244]"},
    {"\203\237 Paste", EMB_PASTE_EURO("\203\237 Anbringen", "\203\237 Poser", "\203\237 Pegar", "\203\237 Applica"), "\203\237 \223\\[\202\315]\202\351"},
    {VERSION_SELECT("\203\237 Peel off", "\203\237 Peel Off", "\203\237 Peel off"), EMB_PASTE_EURO("\203\237 Abziehen", "\203\237 Enlever", "\203\237 Quitar", "\203\237 Rimuovi"), "\203\237 \202\315\202\252\202\267"}
};
static PasteStateHandler lbl_3_data_3234[10] = {
    {0, "", fn_3_F984},
    {1, "", fn_3_FD30},
    {2, "", fn_3_104C4},
    {3, "", fn_3_10260},
    {4, "", fn_3_106FC},
    {5, "", fn_3_10B68},
    {6, "", fn_3_10CB8},
    {7, "", fn_3_118BC},
    {8, "", fn_3_1180C},
    {9, "", fn_3_113AC}
};


/* WARNING: compiler-diff device, not original code: layout stub (code stripped, strip_allow.txt).
   MWCC lays .bss out in first-access order, and fn_3_C400 reaches the state (0x7EDD8) and lbl_3_bss_7EE40
   before the card and machine pointers. The function's anchor uses also set the callee-saved register
   order of every later function: .rodata pool base first, then .data, then .bss (without the literals and
   tables here, fn_3_E6F8, fn_3_FD30, fn_3_10CB8, fn_3_113AC and fn_3_11FF0 swap their base registers).
   Most likely a stripped static setup helper stood here. */
static void emb_paste_layout_bss_order(void) {
    fn_1_50164(50.0f, 500.0f, 31.2f, 312.0f, NULL);
    fn_3_131C(0, lbl_3_data_1AB4[0]);
    fn_3_131C(0, lbl_3_data_1B9C[0]);
    fn_3_131C(0, lbl_3_data_1C4C[0]);
    fn_80008BEC(&lbl_3_bss_7EDC0, 0, sizeof(lbl_3_bss_7EDC0));
    fn_80008BEC(&lbl_3_bss_7EDC4, 0, sizeof(lbl_3_bss_7EDC4));
    fn_80008BEC(&lbl_3_bss_7EDC8, 0, sizeof(lbl_3_bss_7EDC8));
    fn_80008BEC(&lbl_3_bss_7EDCC, 0, sizeof(lbl_3_bss_7EDCC));
    fn_80008BEC(&lbl_3_bss_7EDD0, 0, sizeof(lbl_3_bss_7EDD0));
    fn_80008BEC(&lbl_3_bss_7EDD4, 0, sizeof(lbl_3_bss_7EDD4));
    fn_80008BEC(&lbl_3_bss_7EDD5, 0, sizeof(lbl_3_bss_7EDD5));
    fn_80008BEC(&lbl_3_bss_7EDD6, 0, sizeof(lbl_3_bss_7EDD6));
    fn_80008BEC(&lbl_3_bss_7EDD8, 0, sizeof(lbl_3_bss_7EDD8));
    fn_80008BEC(&lbl_3_bss_7EE40, 0, sizeof(lbl_3_bss_7EE40));
    fn_80008BEC(&lbl_3_bss_87000, 0, sizeof(lbl_3_bss_87000));
    fn_80008BEC(&lbl_3_bss_87040, 0, sizeof(lbl_3_bss_87040));
    fn_80008BEC(&lbl_3_bss_8F200, 0, sizeof(lbl_3_bss_8F200));
    fn_80008BEC(&lbl_3_bss_9F640, 0, sizeof(lbl_3_bss_9F640));
    fn_80008BEC(&lbl_3_bss_9F664, 0, sizeof(lbl_3_bss_9F664));
    fn_80008BEC(&lbl_3_bss_9F665, 0, sizeof(lbl_3_bss_9F665));
    fn_80008BEC(&lbl_3_bss_9F668, 0, sizeof(lbl_3_bss_9F668));
    fn_80008BEC(&lbl_3_bss_9F66C, 0, sizeof(lbl_3_bss_9F66C));
    fn_80008BEC(&lbl_3_bss_9F690, 0, sizeof(lbl_3_bss_9F690));
    fn_80008BEC(&lbl_3_bss_9F6B4, 0, sizeof(lbl_3_bss_9F6B4));
    fn_80008BEC(&lbl_3_bss_9F6B8, 0, sizeof(lbl_3_bss_9F6B8));
    fn_80008BEC(&lbl_3_bss_9F6BC, 0, sizeof(lbl_3_bss_9F6BC));
    fn_80008BEC(&lbl_3_bss_9F6C4, 0, sizeof(lbl_3_bss_9F6C4));
    fn_80008BEC(&lbl_3_bss_9F6C8, 0, sizeof(lbl_3_bss_9F6C8));
    fn_80008BEC(&lbl_3_bss_9F6D4, 0, sizeof(lbl_3_bss_9F6D4));
    fn_80008BEC(&lbl_3_bss_9F6E0, 0, sizeof(lbl_3_bss_9F6E0));
}

#define DRAW() fn_1_4F734(&pkt)
#define INIT() (pkt = lbl_1_rodata_26F8)
/* WARNING: compiler-diff device, not original code: opt_propagation off (360 diff lines without) */
#pragma opt_propagation off
void fn_3_C400() {
    u8 *p_lbl_1_rodata_26F8;
    s32 v12;
#define v7 (v6 + 169) /* recomputed expression: retail keeps it as a CSE web above the locals */
    s32 left;
    s32 right;
    s32 offset;
    s32 v0;
    s32 clamped;
    s32 c;
    s32 clamped2;
    s32 c2;
    f32 v35;
    f32 x;
    f32 v37;
    f32 v38;
    f32 v39;
    f32 v36;
    s32 v47;
    s32 alpha;
    s16 v6;
    s32 v40;
    s16 v1;
    s16 v50;
    s16 v51;
    FontDrawPacket pkt;
    v6 = 0;
    v40 = 0;
    if ((s8)fn_1_A5DC4() != 0) {
        v0 = lbl_3_bss_7EDD8.unk_24;
        c = v0 - 5;
        if (c < 0) clamped = 0;
        else { clamped = 10; if (c <= 10) clamped = c; }
        offset = ((f32)(50.0f * clamped) - 500.0f);
        c = v0 - 15;
        if (c < 0) clamped = 0;
        else { clamped = 10; if (c <= 10) clamped = c; }
        v1 = clamped;
    } else {
        v0 = lbl_3_bss_7EDD8.unk_24;
        c2 = v0 - 5;
        if (c2 < 0) clamped2 = 0;
        else { clamped2 = 10; if (c2 <= 10) clamped2 = c2; }
        offset = ((f32)(31.2f * clamped2) - 312.0f);
        c2 = v0 - 15;
        if (c2 < 0) clamped2 = 0;
        else { clamped2 = 10; if (c2 <= 10) clamped2 = c2; }
        v1 = clamped2;
    }
    v6 = offset;
    if (v7 >= 0) {
        INIT();
        x = (v6 + 25);
        pkt.image = 0x8924;
        pkt.y = 68.0f;
        pkt.x = x;
        pkt.z = 20.0f;
        pkt.flags = 5;
        fn_1_51678(&pkt, 0x8924, 0, 0, 144, 28);
        DRAW();
    }
    v12 = v6 + 313;
    if (v12 >= 0) {
        INIT();
        pkt.flags = 5;
        pkt.image = 0x8924;
        pkt.x = v7;
        pkt.y = 68.0f;
        pkt.z = 20.0f;
        pkt.flags = 0x80005;
        fn_1_51678(&pkt, 0x8924, 0, 0, 144, 28);
        DRAW();
    }
    if (v7 >= 0) {
        INIT();
        x = (v6 + 25);
        pkt.image = 0x8924;
        pkt.y = 96.0f;
        pkt.x = x;
        pkt.z = 20.0f;
        pkt.flags = 5;
        fn_1_51678(&pkt, 0x8924, 0, 29, 144, 2);
        pkt.scale_y = 1.36f;
        DRAW();
    }
    if (v12 >= 0) {
        INIT();
        x = v7;
        pkt.image = 0x8924;
        pkt.y = 96.0f;
        pkt.x = x;
        pkt.z = 20.0f;
        pkt.flags = 0x80005;
        fn_1_51678(&pkt, 0x8924, 0, 29, 144, 2);
        pkt.scale_y = 1.36f;
        DRAW();
    }
    if (v7 >= 0) {
        INIT();
        x = (v6 + 25);
        pkt.image = 0x8924;
        pkt.y = 161.0f;
        pkt.x = x;
        pkt.z = 20.0f;
        pkt.flags = 5;
        fn_1_51678(&pkt, 0x8924, 0, 32, 144, 12);
        DRAW();
    }
    if (v12 >= 0) {
        INIT();
        x = v7;
        pkt.image = 0x8924;
        pkt.y = 161.0f;
        pkt.x = x;
        pkt.z = 20.0f;
        pkt.flags = 0x80005;
        fn_1_51678(&pkt, 0x8924, 0, 32, 144, 12);
        DRAW();
    }
    alpha = v1 * 65535;
    v35 = 1.015625f;
    v37 = v35 * v1;
    p_lbl_1_rodata_26F8 = (u8 *)&lbl_1_rodata_26F8;
    v40 = 0;
    while ((u8)v40 < 4) {
        pkt = *(FontDrawPacket *)p_lbl_1_rodata_26F8;
        if ((s8)fn_1_A5DC4() != 0 && (u8)v40 == 0)
            pkt.x = ((u8)v40 * 69 + 65);
        else
            pkt.x = ((u8)v40 * 69 + 66);
        pkt.y = 129.0f;
        pkt.z = 15.0f;
        pkt.flags = 10;
        if ((s8)fn_1_A5DC4() != 0) {
            if ((u8)v40 != 0)
                pkt.scale_x = v1 / 10.0f;
            else
                pkt.scale_x = v1 / 10.0f;
        } else {
            pkt.scale_x = v37 / 10.0f;
        }
        pkt.scale_y = v37 / 10.0f;
        pkt.rotation_z = (alpha / 10.0f);
        v38 = 0.0f;
        if (v38 != pkt.scale_x && v38 != pkt.scale_y) {
            if (lbl_3_bss_7EE40.unk_20[(u8)v40].unk_4 & 0x80000000) {
                fn_1_4FC50(&pkt, 5, 64, 64, (u32)lbl_3_bss_7EE40.unk_20[(u8)v40].unk_60);
            } else {
                pkt.image = 0x8916;
                pkt.scale_x = v1 / 10.0f;
                pkt.scale_y = pkt.scale_x;
                DRAW();
            }
        }
        v40++;
    }
    v47 = lbl_3_bss_7EDD8.unk_15 * 69;
    v50 = v47 + 21;
    v51 = v47 + 77;
    INIT();
    pkt.image = 0x890B;
    if ((left = v50 + v6) + fn_1_48690(0x890B) >= 0) {
        x = left;
        pkt.y = 86.0f;
        pkt.z = 10.0f;
        pkt.x = x;
        if (!(lbl_3_bss_7EDD8.unk_C & 0x40000000))
            pkt.alpha = 0.5f;
        pkt.flags = 5;
        DRAW();
    }
    if ((right = v51 + v6) + fn_1_48690(0x890B) >= 0) {
        x = right;
        pkt.y = 86.0f;
        pkt.z = 10.0f;
        pkt.x = x;
        if (!(lbl_3_bss_7EDD8.unk_C & 0x40000000))
            pkt.alpha = 0.5f;
        pkt.flags = 5;
        pkt.flags |= 0x80000;
        DRAW();
    }
    if (left + fn_1_48690(0x890B) >= 0) {
        x = left;
        pkt.y = 139.0f;
        pkt.z = 10.0f;
        pkt.x = x;
        if (!(lbl_3_bss_7EDD8.unk_C & 0x40000000))
            pkt.alpha = 0.5f;
        pkt.flags = 0x100005;
        DRAW();
    }
    if (right + fn_1_48690(0x890B) >= 0) {
        x = right;
        pkt.y = 139.0f;
        pkt.z = 10.0f;
        pkt.x = x;
        if (!(lbl_3_bss_7EDD8.unk_C & 0x40000000))
            pkt.alpha = 0.5f;
        pkt.flags |= 0x80000;
        DRAW();
    }
    if (v6 + 38 + fn_1_48690(0x8914) >= 0) {
        INIT();
        x = (v6 + 38);
        pkt.image = 0x8914;
        pkt.y = 75.0f;
        pkt.x = x;
        pkt.z = 10.0f;
        pkt.flags = 5;
        DRAW();
    }
}

#undef v7
#undef DRAW
#undef INIT
#pragma opt_propagation reset

static inline PasteSlot *card_slot(u32 offset) { return (PasteSlot *)((u8 *)lbl_3_bss_7EDC0 + offset); }
/* WARNING: compiler-diff device, not original code: opt_pointer_analysis on (353 diff lines without) and opt_lifetimes off (16 diff lines without) */
#pragma opt_pointer_analysis on
static inline s32 clamp_menu(s32 n) { return n < 0 ? 0 : n > 10 ? 10 : n; }
#pragma opt_lifetimes off
void fn_3_CE94(s16 arg3) {
    PasteState *p_lbl_3_bss_7EDD8;
    s16 v0;
    s32 v1;
    s32 v2;
    u32 v5;
    f64 v6;
    f32 v7;
    f32 v8;
    f32 v9;
    u32 v10;
    f64 v12;
    f32 v13;
    u32 v14;
    f64 v15;
    FontDrawPacket loc_14;
    char buffer[256];
    GXColor color0, color1, color2;

#if VERSION != VERSION_JPN
    s32 y0, y1, y2;
#endif
    s32 x0;
    s32 x1;
#if VERSION != VERSION_JPN
    u8 *slot;
#endif
    s32 t0;
    s32 x2;
#if VERSION != VERSION_JPN
    s16 dy0, dy1;
#endif
    t0 = fn_1_A5DC4();
    v0 = arg3;
    if ((s8)t0 != 0) {
        v1 = lbl_3_bss_7EDD8.unk_24 - 5;
        v0 = (f32)(50.0f * clamp_menu(v1)) - 500.0f;
    } else {
        v2 = lbl_3_bss_7EDD8.unk_24 - 5;
        v0 = (f32)(31.2f * clamp_menu(v2)) - 312.0f;
    }
    loc_14 = lbl_1_rodata_26F8;
    v5 = 0x8918;
    v6 = 4503601774854144.0;
    loc_14.image = v5;
    v7 = (v0 + 38);
    loc_14.x = v7;
    loc_14.y = 185.0f;
    loc_14.z = 15.0f;
    loc_14.flags = 5;
    fn_1_4F734(&loc_14);
    loc_14 = lbl_1_rodata_26F8;
    v8 = 7.0f;
    v9 = (v0 + 30);
    loc_14.image = 12;
    loc_14.x = v9;
    loc_14.y = 180.0f;
    loc_14.z = 20.0f;
    loc_14.flags = 5;
    fn_1_50190(&loc_14, 276.0f, 116.0f, v8, v8, v8, v8);
    loc_14 = lbl_1_rodata_26F8;
    v10 = v0 + 32;
    v12 = 4503601774854144.0;
    loc_14.image = 0x8921;
    v13 = (s32)v10;
    loc_14.x = v13;
    loc_14.y = 205.0f;
    loc_14.z = 15.0f;
    fn_1_51678(&loc_14, 12, 7, 22, 2, 2);
    loc_14.flags = 5;
    loc_14.scale_x = 11.4f;
    fn_1_4F734(&loc_14);
    p_lbl_3_bss_7EDD8 = &lbl_3_bss_7EDD8;
    if (card_slot(p_lbl_3_bss_7EDD8->unk_46 * 0x81C0)->unk_8 > 1) {
        if (lbl_3_bss_7EE40.unk_20[p_lbl_3_bss_7EDD8->unk_15].unk_4 & 0x80000000 ||
            (p_lbl_3_bss_7EDD8->unk_C & 0x18000000)) {
            loc_14 = lbl_1_rodata_26F8;
            v14 = 0x891E;
            v15 = 4503601774854144.0;
            loc_14.image = v14;
            loc_14.x = (s32)v10;
            loc_14.y = (lbl_3_bss_7EDD8.unk_1C * 25 + 214);
            loc_14.z = 15.0f;
            loc_14.alpha = 0.5f;
            /* MWCC intrinsic __rlwnm: no C form emits retail's rlwnm (measured; owner 2026-12-04). */
            if ((PPC_RLWNM(lbl_3_bss_7EDD8.unk_C, 32 - (28), 31, 31))) {
                loc_14.color.r = (40.0f + (f32)(40.0f * lbl_8006D188((s32)((65536.0f * (lbl_801A66A0 % 60)) / 60.0f))));
                loc_14.color.g = (80.0f + (f32)(80.0f * lbl_8006D188((s32)((65536.0f * (lbl_801A66A0 % 60)) / 60.0f))));
                loc_14.color.b = (80.0f + (f32)(80.0f * lbl_8006D188((s32)((65536.0f * (lbl_801A66A0 % 60)) / 60.0f))));
                loc_14.flags = 5;
            } else {
                loc_14.color.r = 80;
                loc_14.color.g = 160;
                loc_14.color.b = 160;
                loc_14.flags = 5;
            }
            fn_1_50164(274.0f, 20.0f, 0.0f, 0.0f, &loc_14);
        }
    }
#if VERSION != VERSION_JPN
    fn_1_49410();
#endif
    color0 = (GXColor){255, 255, 0, 0};
    fn_1_49514(&color0);
    fn_1_495C8(0);
    fn_1_4954C(10.0f);
    if (lbl_3_bss_7EDC0[p_lbl_3_bss_7EDD8->unk_46].unk_5 >= 41) {
#if VERSION == VERSION_JPN
        x0 = v0 + 40;
        fn_1_496FC(x0, 219.0f);
        fn_1_4955C(0.5f, 0.5f);
        fn_1_4AE0C("%s\n", lbl_3_data_1C80[lbl_801A66B4]);
        fn_1_14EA74(lbl_3_bss_7EE40.unk_81A4[0].unk_0, buffer, lbl_801A66B4);
        x1 = v0 + 158;
        fn_1_496FC(x1, 220.0f);
        fn_1_4955C(0.4583333432674408f, 0.4583333432674408f);
        fn_1_4AE0C("%s\n", buffer);
        fn_1_496FC(x0, 244.0f);
        fn_1_4955C(0.5f, 0.5f);
        fn_1_4AE0C("%s\n", lbl_3_data_1CBC[lbl_801A66B4]);
        fn_1_14EA74(lbl_3_bss_7EE40.unk_81A4[1].unk_0, buffer, lbl_801A66B4);
        fn_1_496FC(x1, 245.0f);
        fn_1_4955C(0.4583333432674408f, 0.4583333432674408f);
        fn_1_4AE0C("%s\n", buffer);
        fn_1_496FC(x0, 269.0f);
        fn_1_4955C(0.5f, 0.5f);
        fn_1_4AE0C("%s\n", lbl_3_data_1CF8[lbl_801A66B4]);
        fn_1_496FC(x1, 270.0f);
        fn_1_14EA74(lbl_3_bss_7EE40.unk_81A4[2].unk_0, buffer, lbl_801A66B4);
        fn_1_4955C(0.4583333432674408f, 0.4583333432674408f);
        fn_1_4AE0C("%s\n", buffer);
    } else if (lbl_3_bss_7EE40.unk_8 >= 2) {
        color1 = (GXColor){255, 255, 0, 0};
        fn_1_49514(&color1);
        fn_1_4955C(0.5f, 0.5f);
        if (lbl_3_bss_7EE40.unk_81A0 == 4) {
            x2 = v0 + 40;
            fn_1_496FC(x2, 219.0f);
            fn_1_4AE0C("%s\n", lbl_3_data_1D44[lbl_801A66B4]);
            fn_1_496FC(x2, 244.0f);
            fn_1_4AE0C("%s\n", lbl_3_data_1D94[lbl_801A66B4]);
        }
        if (lbl_3_bss_7EE40.unk_81A0 == 40) {
            x0 = v0 + 40;
            fn_1_496FC(x0, 219.0f);
            fn_1_4AE0C("%s\n", lbl_3_data_1DE4[lbl_801A66B4]);
            fn_1_496FC(x0, 244.0f);
            fn_1_4AE0C("%s\n", lbl_3_data_1E38[lbl_801A66B4]);
            fn_1_496FC(x0, 269.0f);
            fn_1_4AE0C("%s\n", lbl_3_data_1E8C[lbl_801A66B4]);
        }
    }
#else
        if (lbl_801A66B4 != 5) {
            dy0 = -2;
            fn_1_49590(0.5f);
            fn_1_495B0(0x80000000);
            fn_1_4955C(0.5833333134651184f, 0.5833333134651184f);
        } else {
            dy0 = 0;
            fn_1_4955C(0.5f, 0.5f);
        }
        x0 = v0 + 40;
        y0 = dy0;
        fn_1_496FC(x0, (y0 + 219));
        fn_1_4AE0C("%s\n", lbl_3_data_1C80[lbl_801A66B4]);
        fn_1_496FC(x0, (y0 + 244));
        fn_1_4AE0C("%s\n", lbl_3_data_1CBC[lbl_801A66B4]);
        fn_1_496FC(x0, (y0 + 269));
        fn_1_4AE0C("%s\n", lbl_3_data_1CF8[lbl_801A66B4]);
        if (lbl_801A66B4 != 5) fn_1_4955C(0.5416666865348816f, 0.5416666865348816f);
        else fn_1_4955C(0.4583333432674408f, 0.4583333432674408f);
        fn_1_14EA74(lbl_3_bss_7EE40.unk_81A4[0].unk_0, buffer, lbl_801A66B4);
        x1 = v0 + 158;
        fn_1_496FC(x1, (y0 + 220));
        fn_1_4AE0C("%s\n", buffer);
        fn_1_496FC(x1, (y0 + 245));
        fn_1_14EA74(lbl_3_bss_7EE40.unk_81A4[1].unk_0, buffer, lbl_801A66B4);
        fn_1_4AE0C("%s\n", buffer);
        fn_1_496FC(x1, (y0 + 270));
        fn_1_14EA74(lbl_3_bss_7EE40.unk_81A4[2].unk_0, buffer, lbl_801A66B4);
        fn_1_4AE0C("%s\n", buffer);
    } else {
        if (lbl_801A66B4 != 5) {
            dy1 = -2;
            fn_1_49590(0.5f);
            fn_1_495B0(0x80000000);
            fn_1_4955C(0.5833333134651184f, 0.5833333134651184f);
        } else {
            dy1 = 0;
            fn_1_4955C(0.5f, 0.5f);
        }
        if (lbl_3_bss_7EE40.unk_8 >= 2) {
            color1 = (GXColor){255, 255, 0, 0};
            fn_1_49514(&color1);
            slot = (u8 *)&lbl_3_bss_7EE40 + 0x10000;
            if (((slot)[-0x7E60]) == 4) {
                x2 = v0 + 40;
                y1 = dy1;
                fn_1_496FC(x2, (y1 + 219));
                fn_1_4AE0C("%s\n", lbl_3_data_1D44[lbl_801A66B4]);
                fn_1_496FC(x2, (y1 + 244));
                fn_1_4AE0C("%s\n", lbl_3_data_1D94[lbl_801A66B4]);
            }
            if (((slot)[-0x7E60]) == 40) {
                y2 = dy1;
                x1 = v0 + 40;
                fn_1_496FC(x1, (y2 + 219));
                fn_1_4AE0C("%s\n", lbl_3_data_1DE4[lbl_801A66B4]);
                fn_1_496FC(x1, (y2 + 244));
                fn_1_4AE0C("%s\n", lbl_3_data_1E38[lbl_801A66B4]);
                fn_1_496FC(x1, (y2 + 269));
                fn_1_4AE0C("%s\n", lbl_3_data_1E8C[lbl_801A66B4]);
            }
        }
    }
#endif
    color2 = (GXColor){255, 255, 255, 0};
    fn_1_49514(&color2);
}
#pragma opt_pointer_analysis reset
#pragma opt_lifetimes reset

#define clamp_fade(x) ((x) < 0 ? 0.0f : (f32)(x) > 10.0f ? 10.0f : (f32)(x))
static void emb_paste_draw_confirm(PasteState *state3_2) {
    s16 fade;
    s32 choice;
    const char *on, *off;
    FontDrawPacket packet2;

    fade = state3_2->unk_22;
    if (fade > 0) {
        packet2 = lbl_1_rodata_26F8;
        packet2.image = 12;
        packet2.x = 320.0f;
        packet2.y = 240.0f;
        packet2.z = 5.0f;
        packet2.flags = 10;
        fn_1_50A90(&packet2,7,7,(31.200000762939453f*clamp_fade(fade)),(6.099999904632568f*clamp_fade(fade)));
        if (state3_2->unk_22 == 10) {
            fn_1_4955C(0.800000011920929f,0.800000011920929f);
            fn_1_495C8(9);
            fn_1_496FC(320.0f,228.0f);
            fn_1_4AE0C("%s\n",fn_3_11FD0(lbl_801A66B4,0x20000000));
            fn_1_496FC(320.0f,252.0f);
            fn_1_495C8(9);
            fn_1_4954C(0.10000000149011612f);
            choice = (&lbl_3_bss_7EDD8)->unk_18;
            off = choice ? "/bcffffff/" : "/bcfff200/";
            on = choice ? "/bcfff200/" : "/bcffffff/";
            fn_1_4AE0C("%s%s%s    %s%s%s\n",on,lbl_3_data_1EBC[1][lbl_801A66B4],"/bcffffff/",off,lbl_3_data_1EBC[0][lbl_801A66B4],"/bcffffff/");
        }
    }
}
#undef clamp_fade

static inline f32 packet_x(s16 x, f32 offset) { return offset + x; }
static inline s32 packet_offset(s32 x, s32 offset) { return x + offset; }

static inline s32 clamp15(s32 n) {
    return n < 0 ? 0 : n > 15 ? 15 : n;
}

void fn_3_D9A0(void) {
    PasteBank *p_lbl_3_bss_87000;
    u8 *p_lbl_1_rodata_26F8;
    PasteState *p_arrow;
    PasteState *p_lbl_3_bss_7EDD8;
    u32 index;
    s32 fade;
    s16 v19;
    s16 v68;
    u32 v66;
    s32 v0;
    s16 v1;
    u8 v67;
    PasteState *p_selected;
    PasteState *p_bottom;
    s32 v2;
    s32 v4;
    f32 v11;
    f32 v14;
    f32 v40;
    f32 v47;
    f32 v51;
    f32 v57;
    s32 n;
    s32 d;
    s32 cn;
    s32 cd;
    u8 start;
    u32 image;
    PasteBank *entry;
    FontDrawPacket loc_8;

    if ((s8)fn_1_A5DC4() != 0) {
        v2 = lbl_3_bss_7EDD8.unk_24;
        n = (s16)v2 < 0 ? 0 : v2 > 15 ? 15 : v2;
        d = v2 - 15;
        v0 = (-30.0f + (750.0f - (f32)(48.0f * n)));
        v1 = clamp15(d);
    } else {
        v4 = lbl_3_bss_7EDD8.unk_24;
        n = (s16)v4 < 0 ? 0 : v4 > 15 ? 15 : v4;
        d = v4 - 15;
        v0 = (660.0f - (f32)(44.0f * n));
        v1 = clamp15(d);
    }
    loc_8 = lbl_1_rodata_26F8;
    loc_8.image = 0x8925;
    v11 = packet_x(v0, 24.0f);
    loc_8.y = 302.0f;
    loc_8.z = 70.0f;
    loc_8.flags = 5;
    loc_8.x = v11;
    fn_1_51678(&loc_8, 0x8925, 0, 0, 296, 28);
    fn_1_4F734(&loc_8);
    v14 = packet_x(v0, 320.0f);
    loc_8.flags |= 0x80000;
    loc_8.x = v14;
    fn_1_4F734(&loc_8);
    loc_8 = lbl_1_rodata_26F8;
    loc_8.image = 0x8925;
    loc_8.x = v11;
    loc_8.y = 330.0f;
    loc_8.z = 70.0f;
    loc_8.flags = 5;
    fn_1_51678(&loc_8, 0x8925, 0, 28, 296, 8);
    loc_8.scale_y = 1.27f;
    fn_1_4F734(&loc_8);
    loc_8.x = v14;
    loc_8.flags |= 0x80000;
    fn_1_4F734(&loc_8);
    loc_8 = lbl_1_rodata_26F8;
    loc_8.image = 0x8925;
    loc_8.x = v11;
    loc_8.y = 390.0f;
    loc_8.z = 70.0f;
    loc_8.flags = 5;
    fn_1_51678(&loc_8, 0x8925, 0, 36, 296, 12);
    fn_1_4F734(&loc_8);
    loc_8.x = v14;
    loc_8.flags |= 0x80000;
    fn_1_4F734(&loc_8);
    loc_8 = lbl_1_rodata_26F8;
    v19 = v0;
    loc_8.image = 0x8915;
    loc_8.x = (v19 + 38);
    loc_8.y = 308.0f;
    loc_8.z = 60.0f;
    loc_8.flags = 5;
    fn_1_4F734(&loc_8);
    loc_8 = lbl_1_rodata_26F8;
    loc_8.x = (v19 + 405);
    p_lbl_3_bss_7EDD8 = &lbl_3_bss_7EDD8;
    loc_8.image = 0x891C;
    loc_8.y = 308.0f;
    loc_8.z = 60.0f;
    if (p_lbl_3_bss_7EDD8->unk_3C == 0) {
        loc_8.alpha = 1.0f;
    } else {
        loc_8.alpha = 0.5f;
    }
    loc_8.flags = 5;
    fn_1_4F734(&loc_8);
    loc_8 = lbl_1_rodata_26F8;
    loc_8.image = 0x891D;
    loc_8.x = (v19 + 510);
    loc_8.y = 308.0f;
    loc_8.z = 60.0f;
    if (p_lbl_3_bss_7EDD8->unk_3C == 1) {
        loc_8.alpha = 1.0f;
    } else {
        loc_8.alpha = 0.5f;
    }
    loc_8.flags = 5;
    fn_1_4F734(&loc_8);
    loc_8 = lbl_1_rodata_26F8;
    loc_8.image = 0x891B;
    loc_8.x = (v19 + 300);
    loc_8.y = 308.0f;
    loc_8.z = 60.0f;
    if (p_lbl_3_bss_7EDD8->unk_3C == 2) {
        loc_8.alpha = 1.0f;
    } else {
        loc_8.alpha = 0.5f;
    }
    loc_8.flags = 5;
    fn_1_4F734(&loc_8);
    if ((lbl_3_bss_7EDD8.unk_C & 0x8000000) != 0) {
        loc_8 = lbl_1_rodata_26F8;
        p_selected = &lbl_3_bss_7EDD8;
        loc_8.image = 0x890B;
        n = p_selected->unk_1F * 62;
        n += v19;
        loc_8.x = (n + 31);
        loc_8.y = 320.0f;
        loc_8.z = 60.0f;
        loc_8.flags = 5;
        fn_1_4F734(&loc_8);
        {
            s32 sum;
            n = p_selected->unk_1F * 62;
            sum = n;
            sum += v19;
            loc_8.x = (sum + 80);
            loc_8.flags |= 0x80000;
            fn_1_4F734(&loc_8);
            n = p_selected->unk_1F * 62;
            sum = n;
            sum += v19;
            loc_8.x = (sum + 31);
            loc_8.y = 368.0f;
            loc_8.z = 60.0f;
            loc_8.flags = 0x100005;
            fn_1_4F734(&loc_8);
            {
                u32 final_sum;
                n = p_selected->unk_1F * 62;
                final_sum = v19;
                final_sum = n + final_sum;
                loc_8.x = (s32)(final_sum + 80);
                loc_8.flags |= 0x80000;
                fn_1_4F734(&loc_8);
            }
        }
    }
    loc_8 = lbl_1_rodata_26F8;
    p_arrow = &lbl_3_bss_7EDD8;
    loc_8.image = 0x8901;
    loc_8.x = (v19 + 30);
    loc_8.y = 360.0f;
    loc_8.z = 30.0f;
    loc_8.flags = 10;
    if (p_arrow->unk_1E != 0) {
        v51 = 0.4f * lbl_8006D188((s32)(32768.0f * (p_arrow->unk_20 / 10.0f)));
        loc_8.scale_x = (1.0f + v51);
        loc_8.scale_y = loc_8.scale_x;
        loc_8.alpha = (1.0f - v51);
        fn_1_4F734(&loc_8);
        if (p_arrow->unk_20 < 10) {
            p_arrow->unk_20++;
        }
    }
    if ((p_arrow->unk_1E + 9) < lbl_3_bss_87000[p_lbl_3_bss_7EDD8->unk_3C].unk_0) {
        p_bottom = &lbl_3_bss_7EDD8;
        v57 = 0.4f * lbl_8006D188((s32)(32768.0f * (p_bottom->unk_21 / 10.0f)));
        loc_8.scale_x = (1.0f + v57);
        loc_8.scale_y = loc_8.scale_x;
        loc_8.alpha = (1.0f - v57);
        loc_8.x = (v19 + 610);
        loc_8.flags |= 0x80000;
        fn_1_4F734(&loc_8);
        if (p_bottom->unk_21 < 10) {
            p_bottom->unk_21++;
        }
    }
    {
    v68 = p_arrow->unk_1E;
    index = v68 << 2;
    v66 = 65535;
    fade = v1;
    p_lbl_1_rodata_26F8 = (u8 *)&lbl_1_rodata_26F8;
    p_lbl_3_bss_87000 = lbl_3_bss_87000;
    for (; (start = p_arrow->unk_1E), v68 < start + 9; index += 4, v68++) {
        loc_8 = *(FontDrawPacket *)p_lbl_1_rodata_26F8;
        v67 = v68 - start;
        n = v67 * 62;
        n += v19;
        loc_8.x = packet_offset(n, 72);
        loc_8.y = 360.0f;
        loc_8.z = 30.0f;
        loc_8.flags = 10;
        if ((s8)fn_1_A5DC4() != 0) {
            n = clamp15(fade - v67);
            d = clamp15(15 - v67);
            loc_8.scale_x = (0.90625f * n) / d;
        } else {
            n = clamp15(fade - v67);
            d = clamp15(15 - v67);
            loc_8.scale_x = (0.921875f * n) / d;
        }
        {
            cn = clamp15(fade - v67);
            d = 15 - v67;
            cd = clamp15(d);
            v40 = ((fade - v67) * (s32)v66) / (f32)d;
            loc_8.scale_y = (0.9375f * cn) / cd;
            *(u16 *)((u8 *)&loc_8 + 0x28) = (u16)v40;
        }
        entry = &lbl_3_bss_87000[p_lbl_3_bss_7EDD8->unk_3C];
        if (entry->unk_8 == 0 || (image = *(u32 *)((u8 *)entry->unk_8 + index)) == 0 || entry->unk_4[v68] == 0) {
            loc_8.image = 0x8917;
            fn_1_4F734(&loc_8);
        } else {
            fn_1_4FC50(&loc_8, 5, 64, 64, image);
        }
    }
    }
}

void fn_3_E5D4(PasteCam *cam) {
    Car work __attribute__((aligned(32)));

    if (lbl_3_bss_7EDC0[lbl_3_bss_7EDD8.unk_46].unk_5 < 0x29) {
        fn_1_870BC((u32)lbl_3_bss_7EDCC, 0, (u32)lbl_3_bss_7EDCC, 0, 1, 1.0f);
        if (fn_3_F948(lbl_3_bss_7EE40.unk_20) && lbl_3_bss_7EDD8.unk_1C == 0) {
            fn_1_87238(lbl_3_bss_7EDCC, 0, 1.0f);
        }
    } else {
        fn_80008BEC(&work, 0, sizeof(Car));
        work.unk_390 |= 0x4000000;
        work.unk_3A0 = lbl_3_bss_7EDC8;
        work.unk_3A4 = lbl_3_bss_7EDD0;
        work.unk_3BA = 0;
        fn_1_151BDC(&lbl_3_bss_7EE40);
        fn_1_14E2DC((u32)lbl_3_bss_7EDC8, 0, 1.0f);
    }
}

static const Vec pool_origin = {0.0f,0.0f,0.0f};
static const Rot pool_rot1 = {0,0,0};
static const Vec pool_a1 = {0.0f,5.0f,-15.0f};
static const Vec pool_b1 = {0.0f,2.5f,-15.0f};
static const Vec pool_a2 = {0.0f,5.0f,-15.0f};
static const Vec pool_b2 = {0.0f,2.5f,-15.0f};
static const Rot pool_rot2 = {0,0,0};
static const Vec pool_a3 = {0.0f,5.0f,-15.0f};
static const Vec pool_b3 = {0.0f,2.5f,-15.0f};

#define MEM(T,p,o) (*(T *)((u8 *)(p) + (o)))
#define F(o) MEM(f32,pool,o)
#define STATE (&lbl_3_bss_7EDD8)
#define CAR lbl_3_bss_7EDCC
#define SRC ((u8 *)&lbl_3_bss_87040)
#define CTX ((u8 *)&lbl_3_bss_8F200)

#define BIT(v,n) PPC_RLWNM(v,n,31,31)

/* WARNING: compiler-diff device, not original code: opt_propagation off (316 diff lines without) */
#pragma opt_propagation off
#define clamp_fade(x) ((x) < 0 ? 0.0f : (f32)(x) > 10.0f ? 10.0f : (f32)(x))
void fn_3_E6F8(void) {
    PasteState *state;
    PasteState *state3;
    PasteState *state2;
    u8 *slot_flags;
    u32 flags;
    s16 phase;
    s32 tick;
    s16 fade;
    PasteState * state3_2;
    f32 upper, lower;
    const char *on, *off;
    s32 choice;
    FontDrawPacket packet1;
    FontDrawPacket packet2;
    Matrix44 projection;
    Matrix34 matrix;
    PasteCam camera;
    Vec a1, b1, a2, b2, a3, b3, origin;
    Rot rot, rot1, rot2, rot3, rot_default;
    void *second;
    void *first;
    C_MTXPerspective(&projection, 55.0f, fn_1_A6FE8(), 0.10000000149011612f, 90000.0f);
    fn_800737E4(&projection, 0);
    fn_3_F878();
    state = STATE;
    if ((BIT(state->unk_C, 7) && state->unk_24 <= -15) ||
        (BIT(STATE->unk_10, 8) && BIT(state->unk_C, 7))) {
        fn_1_FD844(SRC, CTX);
        lbl_3_bss_8F200.unk_1042C = fn_1_FD1D4;
    } else {
        u8 *src;
        u8 *source_base;
        s32 off;
        f32 x;
        source_base = SRC;
        src = (u8 *)STATE;
        off = src[0x15] * 0x2060;
        src = source_base + off;
        x = MEM(f32, src, 0x60);
        if (0.0f != x) {
            f32 y = MEM(f32, src, 0x64);
            if (0.0f != y) {
                src = (u8 *)&lbl_3_bss_7EE40 + off;
                MEM(f32,src,0x60) = x;
                MEM(f32,src,0x64) = y;
            }
        }
        fn_1_FD844(&lbl_3_bss_7EE40, CTX);
        lbl_3_bss_8F200.unk_1042C = fn_1_FD27C;
    }
    fn_1_133DBC(0);
    if (!(state->unk_C & 0x01000000)) {
        fn_1_134AD4();
        if (state->unk_C & 0x40000000) {
            flags = VERSION_SELECT(0x28000000, 0x24000000, 0x28000000);
            if (fn_3_11930()) flags |= VERSION_SELECT(0x100000, 0x80000, 0x100000);
            if (BIT(lbl_3_bss_7EE40.unk_20[STATE->unk_15].unk_4,1)) flags |= VERSION_SELECT(0x20000, 0x10000, 0x20000);
            fn_1_13ABA8(flags);
        } else if (state->unk_C & 0x02000000) {
            fn_1_13ABA8(0x20000000);
        } else if (state->unk_C & 0x08000000) {
            fn_1_13ABA8(VERSION_SELECT(0x28040000, 0x24020000, 0x28040000));
        } else {
            fn_1_13ABA8(VERSION_SELECT(0x28000000, 0x24000000, 0x28000000));
        }
#if VERSION == VERSION_PAL
        if (state->unk_C & 0x20000000) {
            fn_1_138120(emb_paste_remove_text[lbl_801A66B4]);
        } else {
            fn_1_138120(fn_3_11FD0(lbl_801A66B4, state->unk_C));
        }
#else
        fn_1_138120(fn_3_11FD0(lbl_801A66B4, state->unk_C));
#endif
        packet1 = lbl_1_rodata_26F8;
        packet1.image = 0x890c;
        packet1.flags = 5;
        packet1.x = 95.0f;
        packet1.y = 17.0f;
        packet1.z = 10.0f;
        fn_1_4F734(&packet1);
    }
    state2 = STATE;
    if (state2->unk_24 <= -15 || (state->unk_C & 0x01000000) || (state->unk_C & 0x02000000)) {
        state3 = STATE;
        rot = pool_rot1;
        slot_flags = (u8 *)&lbl_3_bss_7EE40 + 0x24;
        if (BIT(MEM(u32,slot_flags,state3->unk_15 * 0x2060),1))
            rot.y = lbl_3_bss_7EE40.unk_20[state3->unk_15].unk_8.y;
        camera_update_state(&lbl_3_bss_9F640);
        lbl_8006DCA4();
        mathutil_mtxA_rotate_x(STATE->unk_26.x);
        mathutil_mtxA_rotate_y(STATE->unk_26.y);
        fn_80072558();
        lbl_8006DB74(&matrix);
        if (BIT(state->unk_C,7)) {
            phase = state2->unk_24;
            if (phase <= -15 || (STATE->unk_10 & 0x01000000)) {
                s32 index = 0;
                CAR->unk_3BA = index;
                if (CAR->unk_390 & 0x04000000) {
                    first = (void *)index;
                    second = (void *)index;
                    origin = pool_origin;
                    switch (STATE->unk_1C) {
                    case 0: fn_1_14DE80(CAR->unk_3A0,&first,&second,0,1.0f); break;
                    case 1: fn_1_14E054(CAR->unk_3A0,&origin,0,1.0f); break;
                    case 2: fn_1_14E198(CAR->unk_3A0,&origin,0,1.0f); break;
                    }
                } else {
                    s16 mode = STATE->unk_1C;
                    if (mode == 0) fn_1_87238(CAR,0,1.0f);
                    else if (CAR->unk_328 == 4) {
                        fn_1_55210(CAR->unk_334[index].unk_0[mode]);
                    } else if (CAR->unk_328 == 0x28) {
                        fn_1_55210(((index)[CAR->unk_334]).unk_0[mode + 2]);
                    }
                }
                lbl_8006DBAC(&matrix);
                fn_80072558();
                fn_1_FCFA4(CTX);
                if (!BIT(MEM(u32,slot_flags,state3->unk_15 * 0x2060),1)) {
                    f32 zero = 0.0f;
                    f32 depth = 5.0f;
                    camera.view.a.x = zero;
                    camera.view.a.y = zero;
                    camera.view.a.z = depth;
                    camera.view.b.x = zero;
                    camera.view.b.y = zero;
                    camera.view.b.z = zero;
                    camera.unk_20 = 0;
                    camera_update_state(&camera);
                    fn_80072558();
                    fn_1_FD388(((state3->unk_15 * 0x2060) + ((0x20) + SRC)), 5.0f / lbl_3_bss_9F640.view.a.z);
                }
            } else {
                rot1 = rot;
                b1 = pool_b1;
                a1 = pool_a1;
                fn_3_2C73C(&lbl_3_bss_7EE40,CTX,&a1,&b1,&rot1,phase,10.0f);
            }
        } else {
            tick = state2->unk_24 - 15;
            if (tick >= 0 && !(state->unk_C & 0x02000000)) {
                rot2 = rot;
                b2 = pool_b2;
                a2 = pool_a2;
                fn_3_2C73C(&lbl_3_bss_7EE40,CTX,&a2,&b2,&rot2,tick,10.0f);
            } else {
                fn_3_E5D4(&lbl_3_bss_9F640);
                lbl_8006DBAC(&matrix);
                fn_80072558();
                fn_1_FCFA4(CTX);
            }
        }
    } else {
        rot_default = pool_rot2;
        lbl_8006DBAC(&matrix);
        fn_80072558();
        if (BIT(lbl_3_bss_7EE40.unk_20[state2->unk_15].unk_4,1))
            rot_default.y = lbl_3_bss_7EE40.unk_20[state2->unk_15].unk_8.y;
        rot3 = rot_default;
        b3 = pool_b3;
        a3 = pool_a3;
        fn_3_2C73C(&lbl_3_bss_7EE40,CTX,&a3,&b3,&rot3,state2->unk_24,10.0f);
    }
    if (!(state->unk_C & 0x80000000)) {
        u8 *slots;
        s32 selected_offset;
        fn_3_C400();
        tick = STATE->unk_46 * 0x81c0;
        selected_offset = tick;
        slots = (u8 *)lbl_3_bss_7EDC0;
        if (MEM(u32,slots,selected_offset) & 0x40000000) fn_3_CE94(lbl_801A66B4);
        else if (*(u8 *)((u32)slots + 0x10000 + selected_offset - 0x7e60) == 4 || *(u8 *)((u32)slots + 0x10000 + selected_offset - 0x7e60) == 0x28) fn_3_CE94(lbl_801A66B4);
        fn_3_D9A0();
        fn_3_F044();
        state3_2 = STATE;
        emb_paste_draw_confirm(state3_2);
    }
}
#undef MEM
#undef F
#undef STATE
#undef CAR
#undef SRC
#undef CTX
#undef SLOT
#undef BIT
#undef clamp_fade
#pragma opt_propagation reset

#define COPY() (packet = lbl_1_rodata_26F8)
static inline PasteEntry *fn_3_F044_slot(u32 index) {
    u8 *slot = (u8 *)&lbl_3_bss_7EE40;
    slot += index * 0x2060;
    return (PasteEntry *)(slot + 0x20);
}
#define SLOT() fn_3_F044_slot(lbl_3_bss_7EDD8.unk_15)

void fn_3_F044(void) {
    s16 v0;
    s32 v1;
    s32 v3;
    s16 v2;
    u32 v4;
    FontDrawPacket packet;
#if VERSION == VERSION_PAL
    s16 rotate_x, camera_x, zoom_x, preview_x, size_x, paste_x;
#endif
    v0 = lbl_3_bss_7EDD8.unk_24;
    if (v0 < -15) {
        v1 = -15;
    } else {
        v1 = v0 > 0 ? 0 : v0;
    }
    v2 = (-(v1 * 62 + 930));
    COPY();
    v3 = v2 + 82;
    packet.image = 0x8927;
    packet.x = v3;
    packet.y = 354.0f;
    packet.z = 30.0f;
    packet.flags = 10;
    fn_1_50A90(&packet, 7, 0, 104, 104);
    v4 = lbl_3_bss_7EDD8.unk_3C;
    if (v4 < 3) {
        COPY();
        if (v4 == 0) packet.image = 0x891c;
        else if (v4 == 1) packet.image = 0x891d;
        else if (v4 == 2) packet.image = 0x891b;
        packet.x = v2 + 38;
        packet.y = 310.0f;
        packet.z = 20.0f;
        packet.flags = 5;
        fn_1_4F734(&packet);
    }
    if (lbl_3_bss_7EDD8.unk_C & 0x03000000) {
        COPY();
        packet.x = v3;
        packet.y = 360.0f;
        packet.z = 20.0f;
        packet.flags = 10;
        packet.scale_x = 0.90625f;
        packet.scale_y = 0.9375f;
        fn_1_4FC50(&packet, 5, 64, 64, (u8 *)&lbl_3_bss_87040 + lbl_3_bss_7EDD8.unk_15 * 0x2060 + 0x80);
    }
    COPY();
    packet.image = 12;
    packet.x = v2 + 375;
    packet.y = 365.0f;
    packet.z = 30.0f;
    packet.flags = 10;
    fn_1_50A90(&packet, 7, 7, 468, 74);
    COPY();
    packet.image = 12;
    packet.x = 143.0f + v2;
    packet.y = 365.0f;
    packet.z = 20.0f;
    fn_1_51678(&packet, 12, 7, 22, 2, 2);
    packet.scale_x = 19.2999f;
    packet.flags = 5;
    fn_1_4F734(&packet);
    if (lbl_801A66B4 == 5) {
        fn_1_4AEC0(1);
        fn_1_4954C(0.01f);
        fn_1_495C8(8);
        fn_1_495B0(0x80000000);
        fn_1_49590(0.5f);
        fn_1_4955C(0.75f, 0.75f);
        fn_1_496FC(v2 + 178, 351.0f);
        fn_1_4A0D8(lbl_3_data_318C[0][lbl_801A66B4]);
        fn_1_496FC(v2 + 312, 351.0f);
        fn_1_4A0D8(lbl_3_data_318C[1][lbl_801A66B4]);
        fn_1_496FC(v2 + 492, 387.0f);
        fn_1_4A0D8(lbl_3_data_318C[2][lbl_801A66B4]);
        fn_1_496FC(v2 + 362, 387.0f);
        fn_1_4A0D8(lbl_3_data_318C[3][lbl_801A66B4]);
        fn_1_496FC(v2 + 158, 387.0f);
        fn_1_4955C(0.6f, 0.7f);
        fn_1_4A0D8(lbl_3_data_318C[4][lbl_801A66B4]);
        fn_1_496FC(v2 + 481, 351.0f);
        fn_1_4955C(0.75f, 0.75f);
        if (SLOT()->unk_4 & 0x80000000)
            fn_1_4A0D8(lbl_3_data_318C[6][lbl_801A66B4]);
        else
            fn_1_4A0D8(lbl_3_data_318C[5][lbl_801A66B4]);
        fn_1_4AEC0(0);
    } else {
#if VERSION == VERSION_PAL
        switch (lbl_801A66B4) {
        case 0:
            rotate_x = 163;
            camera_x = 340;
            zoom_x = 521;
            preview_x = 432;
            size_x = 150;
            paste_x = 500;
            break;
        case 2:
            rotate_x = 150;
            camera_x = 345;
            zoom_x = 537;
            preview_x = 467;
            size_x = 149;
            paste_x = 509;
            break;
        case 1:
            rotate_x = 168;
            camera_x = 326;
            zoom_x = 521;
            preview_x = 432;
            size_x = 150;
            paste_x = 500;
            break;
        case 3:
            rotate_x = 181;
            camera_x = 329;
            zoom_x = 538;
            preview_x = 440;
            size_x = 145;
            paste_x = 501;
            break;
        case 4:
            rotate_x = 182;
            camera_x = 342;
            zoom_x = 535;
            preview_x = 436;
            size_x = 148;
            paste_x = 498;
            break;
        }
#endif
        fn_1_4954C(0.01f);
        fn_1_495C8(8);
        fn_1_495B0(0x80000000);
        fn_1_49590(VERSION_SELECT(0.5f, 0.25f, 0.5f));
        fn_1_4955C(VERSION_SELECT(0.6f, 0.55f, 0.6f), VERSION_SELECT(0.6f, 0.55f, 0.6f));
        fn_1_496FC(VERSION_SELECT(v2 + 163, rotate_x + v2, v2 + 163), 348.0f);
        fn_1_4A0D8(lbl_3_data_318C[0][lbl_801A66B4]);
        fn_1_496FC(VERSION_SELECT(v2 + 340, camera_x + v2, v2 + 340), 348.0f);
        fn_1_4A0D8(lbl_3_data_318C[1][lbl_801A66B4]);
        fn_1_496FC(VERSION_SELECT(v2 + 521, zoom_x + v2, v2 + 521), 384.0f);
        fn_1_4A0D8(lbl_3_data_318C[2][lbl_801A66B4]);
        fn_1_496FC(VERSION_SELECT(v2 + 432, preview_x + v2, v2 + 432), 384.0f);
        fn_1_4A0D8(lbl_3_data_318C[3][lbl_801A66B4]);
        fn_1_496FC(VERSION_SELECT(v2 + 150, size_x + v2, v2 + 150), 384.0f);
        fn_1_4A0D8(lbl_3_data_318C[4][lbl_801A66B4]);
        fn_1_496FC(VERSION_SELECT(v2 + 500, paste_x + v2, v2 + 500), 348.0f);
        if (SLOT()->unk_4 & 0x80000000)
            fn_1_4A0D8(lbl_3_data_318C[6][lbl_801A66B4]);
        else
            fn_1_4A0D8(lbl_3_data_318C[5][lbl_801A66B4]);
    }
}
#undef COPY
#undef SLOT

void fn_3_F878(void) {
    GXLightObj light;
    Vec3 pos;
    GXColor color;
    f32 scale;

    lbl_8006DCA4();
    scale = 200.0f;
    lbl_8006E1D8(&pos, scale, scale, scale);
    fn_1_7BCCC(&pos);
    GXInitLightPos(&light, pos.x, pos.y, pos.z);
    GXInitLightDir(&light, pos.x, pos.y, pos.z);
    GXInitLightSpot(&light, 0.0f, 0);
    color = (GXColor){255, 255, 255, 255};
    GXInitLightColor(&light, &color);
    GXInitLightDistAttn(&light, 0.0f, 0.0f, 0);
    fn_1_7BB80(&light, 1);
    fn_1_7BD6C(1);
    scale = 0.6f;
    fn_80074CF4(scale, scale, scale);
}

s16 fn_3_F948(PasteEntry *entry) {
    s16 i;
    s16 count = 0;
    i = 0;

    while (i < 4) {
        if (entry->unk_4 & (1u << 31)) {
            count++;
        }
        entry++;
        i++;
    }
    return count;
}

/* lbl_1_bss_77380: two rows of 128 0x30-byte memory card file entries */
typedef struct {
    u8 pad_0[0x24];
    u32 unk_24;
    u8 pad_28[0x4];
    void *unk_2C;
} Entry_1_bss_77380;

extern Entry_1_bss_77380 lbl_1_bss_77380[2][128];
extern void fn_1_B9BE0(void);
extern u8 fn_1_B7C00(void);
extern int fn_1_B7E98(s32);
extern void fn_1_B9CCC(s32, u32);
extern int fn_1_B7CD4(void);
extern void *fn_1_45D0(u32, u32, char *, u32);
extern void fn_1_B9C0C(void);
extern void fn_1_FE004(void);


/* card row `row`: on its first pass fn_1_B9CCC(row, 16); once fn_1_B7CD4 reports done, copies each
 * lbl_1_bss_77380 entry's 0x2000-byte block into a new allocation and stores the clamped count; returns the
 * row's next state */
static inline u8 copy_row(s32 row, u8 *state) {
    u8 i;
    u8 count;
    u8 next;

    if (fn_1_B7E98(row) != 0) {
        if (*state == 0) {
            fn_1_B9CCC(row, 16);
            *state = 1;
            next = 1;
        } else if (fn_1_B7CD4() != 0 && *state == 1) {
            count = 0;
            for (i = 0; i < 128; i++) {
                if (lbl_1_bss_77380[row][i].unk_24 == 0 || lbl_1_bss_77380[row][i].unk_2C == NULL) {
                    lbl_3_bss_87000[row].unk_8[i] = NULL;
                } else {
                    lbl_3_bss_87000[row].unk_8[i] = fn_1_45D0(lbl_801A6410, 0x2000, "emb_paste_editor.c", VERSION_SELECT(0x61B, 0x661, 0x601));
                    fn_80008BA8(lbl_3_bss_87000[row].unk_8[i], lbl_1_bss_77380[row][i].unk_2C, 0x2000);
                    lbl_3_bss_87000[row].unk_4[i] = 1;
                    count++;
                }
            }
            lbl_3_bss_87000[row].unk_0 = count < 9 ? 9 : count > 128 ? 128 : count;
            *state = 2;
            next = 2;
        } else {
            lbl_3_bss_87000[row].unk_0 = 9;
            return 2;
        }
        return next;
    } else {
        return 2;
    }
}

/* WARNING: compiler-diff device, not original code: layout stub. Retail .data has the file name literal
   ahead of the card row states below, so a function compiled before them used it first (most likely a
   stripped allocation helper). Its code is stripped (strip_allow.txt). */
static void *emb_paste_layout_data_file(u32 size) {
    return fn_1_45D0(lbl_801A6410, size, "emb_paste_editor.c", 0);
}

/* the two card rows' load states */
static u8 lbl_3_data_32F0[2] = {0, 0};

void fn_3_F984(void) {
    if (lbl_3_bss_9F664 == 0) {
        fn_1_B9BE0();
        lbl_3_bss_9F664 = 1;
    } else if (fn_1_B7C00() == 0) {
        if (lbl_3_data_32F0[0] < 2) {
            lbl_3_data_32F0[0] = copy_row(0, &lbl_3_data_32F0[0]);
        } else if (lbl_3_data_32F0[1] < 2) {
            lbl_3_data_32F0[1] = copy_row(1, &lbl_3_data_32F0[1]);
        } else if (lbl_3_bss_9F665 == 0) {
            fn_1_B9C0C();
            lbl_3_bss_9F665 = 1;
        } else {
            lbl_3_data_32F0[1] = 0;
            lbl_3_data_32F0[0] = 0;
            lbl_3_bss_7EDD8.unk_C = 0x40000000;
            lbl_3_bss_9F664 = 0;
            lbl_3_bss_9F665 = 0;
            fn_1_FE004();
        }
    }
}

/* Same body as fn_3_F948 (emb_memcard.c): number of occupied entries. */
static inline s16 count_used(PasteSlot *slot) {
    s16 i;
    s16 count = 0;

    for (i = 0; i < 4; i++) {
        if (slot->unk_20[i].unk_4 & 0x80000000) {
            count++;
        }
    }
    return count;
}

#undef CLAMP
#define CLAMP(x, lo, hi) ((x) < (lo) ? (lo) : ((x) > (hi) ? (hi) : (x)))


static inline void initialize_entry(PasteSlot *slot, PasteState *state, Car *character) {
    state->unk_C = 0x8000000;
    fn_3_12FD4(0, state->unk_1C, (u8)character->unk_328, &slot->unk_20[0].unk_10, &slot->unk_20[0].unk_14);
}

void fn_3_FD30(void) {
    u32 sel;
    s32 next;
    u32 idx;
    s16 i;
    s16 count;

    lbl_3_bss_9F668 += (0.00999999978f);

    if (PAD_BIT(lbl_1_bss_9F8[lbl_3_bss_7EDD8.unk_14].pressed.buttons, 4)) {
        lbl_3_bss_7EDD8.unk_10 = lbl_3_bss_7EDD8.unk_C;
        lbl_3_bss_7EDD8.unk_C = 0x1000000;
        lbl_3_bss_9F66C = lbl_3_bss_9F640;
    }

    if (PAD_BIT(lbl_1_bss_9F8[lbl_3_bss_7EDD8.unk_14].repeat.analog, 0) || PAD_BIT(lbl_1_bss_9F8[lbl_3_bss_7EDD8.unk_14].repeat.buttons, 0)) {
        sel = (u8)(lbl_3_bss_7EDD8.unk_15);
        next = sel - 1;
        lbl_3_bss_7EDD8.unk_15 = CLAMP(next, 0, 3);
        if (sel != lbl_3_bss_7EDD8.unk_15) {
            lbl_3_bss_9F668 = (0.00999999978f);
            fn_1_A2D84(0xA9010000);
        }
    }

    if (PAD_BIT(lbl_1_bss_9F8[lbl_3_bss_7EDD8.unk_14].repeat.analog, 1) || PAD_BIT(lbl_1_bss_9F8[lbl_3_bss_7EDD8.unk_14].repeat.buttons, 1)) {
        sel = (u8)(lbl_3_bss_7EDD8.unk_15);
        next = sel + 1;
        lbl_3_bss_7EDD8.unk_15 = CLAMP(next, 0, 3);
        if (sel != lbl_3_bss_7EDD8.unk_15) {
            lbl_3_bss_9F668 = (0.0500000007f);
            fn_1_A2D84(0xA9010000);
        }
    }

    lbl_3_bss_9F668 = CLAMP(lbl_3_bss_9F668, 0.0f, 1.0f);

    if (lbl_3_bss_7EE40.unk_20[lbl_3_bss_7EDD8.unk_15].unk_4 & 0x80000000) {
        lbl_3_bss_7EDD8.unk_1C = lbl_3_bss_7EE40.unk_20[lbl_3_bss_7EDD8.unk_15].unk_0;
    }

    if (PAD_BIT(lbl_1_bss_9F8[lbl_3_bss_7EDD8.unk_14].pressed.buttons, 8)) {
        fn_1_A2D84(0xA9010100);
#if VERSION != VERSION_JPN
        fn_80008BEC(&lbl_3_bss_87040, 0, 0x8180);
#endif
        idx = lbl_3_bss_7EDD8.unk_15;
        if (lbl_3_bss_7EE40.unk_20[idx].unk_4 & 0x80000000) {
            fn_80008BA8(&lbl_3_bss_87040.unk_20[idx], &lbl_3_bss_7EE40.unk_20[idx], 0x2060);
            lbl_3_bss_7EDD8.unk_C = 0x2000000;
            lbl_3_bss_7EDD8.unk_10 = 0;
            fn_3_11994(lbl_3_bss_7EDD8.unk_15, lbl_3_bss_7EDD8.unk_1C, lbl_3_bss_7EE40.unk_20, lbl_3_bss_87040.unk_20);
            idx = lbl_3_bss_7EDD8.unk_15;
            lbl_3_bss_9F690.view = lbl_3_bss_87040.unk_20[idx].unk_28;
            lbl_3_bss_7EDD8.unk_26 = lbl_3_bss_87040.unk_20[idx].unk_8;
        } else if (lbl_3_bss_7EDC0[lbl_3_bss_7EDD8.unk_46].unk_8 > 1) {
            lbl_3_bss_7EDD8.unk_C = 0x10000000;
        } else {
            initialize_entry((PasteSlot *)((u8 *)&lbl_3_bss_87040 + idx * sizeof(PasteEntry)), &lbl_3_bss_7EDD8, lbl_3_bss_7EDCC);
        }
    }

    if (PAD_BIT(lbl_1_bss_9F8[lbl_3_bss_7EDD8.unk_14].pressed.buttons, 11) && fn_3_11930() != 0) {
        fn_1_A2D84(0xA9010200);
        lbl_3_bss_7EDD8.unk_C = 0x400000;
        lbl_3_bss_9F6B4 = 1;
        lbl_3_bss_7EDD6 = 1;
    }

    if (PAD_BIT(lbl_1_bss_9F8[lbl_3_bss_7EDD8.unk_14].pressed.buttons, 9)) {
        fn_1_A2D84(0xA9010200);
        lbl_3_bss_7EDD8.unk_C = 0x400000;
        lbl_3_bss_9F6B4 = 1;
        if (fn_3_11930() != 0) {
            lbl_3_bss_7EDD6 = 2;
        } else {
            lbl_3_bss_7EDD6 = 4;
        }
    }

    if (PAD_BIT(lbl_1_bss_9F8[lbl_3_bss_7EDD8.unk_14].pressed.buttons, 10)) {
        if (lbl_3_bss_7EE40.unk_20[lbl_3_bss_7EDD8.unk_15].unk_4 & 0x80000000) {
            if ((lbl_3_bss_7EDD8.unk_10 & 0x20000000) && (s32)lbl_3_bss_7EDD8.unk_18 != 0) {
                lbl_3_bss_7EE40.unk_7 = count_used(&lbl_3_bss_7EE40);
                fn_1_A2D84(0xA9010000);
                fn_80008BEC((u8 *)&lbl_3_bss_7EE40 + lbl_3_bss_7EDD8.unk_15 * 0x2060 + 0x20, 0, 0x2060);
                fn_80008BEC(&lbl_3_bss_87040.unk_20[lbl_3_bss_7EDD8.unk_15], 0, 0x2060);
                fn_1_FC414(&lbl_3_bss_8F200, (void *)1);
                lbl_3_bss_7EDD8.unk_2C[lbl_3_bss_7EDD8.unk_15] = 1;
            } else {
                lbl_3_bss_7EDD8.unk_10 = lbl_3_bss_7EDD8.unk_C;
                lbl_3_bss_7EDD8.unk_C = 0x20000000;
            }
        }
        lbl_3_bss_7EDD8.unk_18 = 0;
    }
}

void fn_3_10260(void) {
    u32 index;

    if ((lbl_1_bss_9F8[lbl_3_bss_7EDD8.unk_14].pressed.buttons >> 4) & 1) {
        lbl_3_bss_7EDD8.unk_10 = lbl_3_bss_7EDD8.unk_C;
        lbl_3_bss_7EDD8.unk_C = 0x01000000;
    }
    /* step unk_1C down or up, wrapping at lbl_3_bss_7EE40.unk_8 */
    if (((lbl_1_bss_9F8[index = lbl_3_bss_7EDD8.unk_14].repeat.buttons >> 3) & 1) ||
        ((lbl_1_bss_9F8[index].repeat.analog >> 3) & 1)) {
        lbl_3_bss_7EDD8.unk_1C = (lbl_3_bss_7EDD8.unk_1C - 1 + lbl_3_bss_7EE40.unk_8) %
                                          lbl_3_bss_7EE40.unk_8;
        fn_1_A2D84(0xA9010000);
    }
    if (((lbl_1_bss_9F8[index = lbl_3_bss_7EDD8.unk_14].repeat.buttons >> 2) & 1) ||
        ((lbl_1_bss_9F8[index].repeat.analog >> 2) & 1)) {
        lbl_3_bss_7EDD8.unk_1C = (lbl_3_bss_7EDD8.unk_1C + 1) % lbl_3_bss_7EE40.unk_8;
        fn_1_A2D84(0xA9010000);
    }
    lbl_3_bss_7EDD8.unk_1C = lbl_3_bss_7EDD8.unk_1C > lbl_3_bss_7EE40.unk_8 - 1 ? 0
                                      : lbl_3_bss_7EDD8.unk_1C < 0 ? lbl_3_bss_7EE40.unk_8 - 1
                                                                             : lbl_3_bss_7EDD8.unk_1C;
    if ((lbl_1_bss_9F8[lbl_3_bss_7EDD8.unk_14].pressed.buttons >> 8) & 1) {
        fn_1_A2D84(0xA9010100);
        lbl_3_bss_7EDD8.unk_C = 0x08000000;
        /* retail tests the flag with a register rotate, as fn_3_106FC does */
        /* MWCC intrinsic __rlwnm: no C form emits retail's rlwnm (measured; owner 2026-12-04). */
        if (PPC_RLWNM(lbl_3_bss_7EDCC->unk_390, 6, 31, 31)) {
            fn_3_12FD4(5, lbl_3_bss_7EDD8.unk_1C,
                       lbl_3_bss_7EDC0[lbl_3_bss_7EDD8.unk_46].unk_81A4[lbl_3_bss_7EDD8.unk_1C].unk_0,
                       &lbl_3_bss_87040.unk_20[lbl_3_bss_7EDD8.unk_15].unk_10,
                       &lbl_3_bss_87040.unk_20[lbl_3_bss_7EDD8.unk_15].unk_14);
        } else {
            fn_3_12FD4(0, lbl_3_bss_7EDD8.unk_1C, lbl_3_bss_7EDCC->unk_328,
                       &lbl_3_bss_87040.unk_20[lbl_3_bss_7EDD8.unk_15].unk_10,
                       &lbl_3_bss_87040.unk_20[lbl_3_bss_7EDD8.unk_15].unk_14);
        }
    }
    if ((lbl_1_bss_9F8[lbl_3_bss_7EDD8.unk_14].pressed.buttons >> 9) & 1) {
        fn_1_A2D84(0xA9010200);
        lbl_3_bss_7EDD8.unk_C = 0x40000000;
    }
}

static inline void finish(PasteState *q, u32 state) {
 q->unk_10 = q->unk_C;
 q->unk_C = state;
 lbl_3_bss_7EDD8.unk_18 = 0;
}
void fn_3_104C4(void) {
 u32 index;
 u8 *slot;
 u32 state;
 if (PAD_BIT(lbl_1_bss_9F8[lbl_3_bss_7EDD8.unk_14].repeat.analog, 0) || PAD_BIT(lbl_1_bss_9F8[lbl_3_bss_7EDD8.unk_14].repeat.buttons, 0)) {
  if ((s32)lbl_3_bss_7EDD8.unk_18 == 0) fn_1_A2D84(0xA9010000);
  lbl_3_bss_7EDD8.unk_18 = 1;
 }
 if (PAD_BIT(lbl_1_bss_9F8[lbl_3_bss_7EDD8.unk_14].repeat.analog, 1) || PAD_BIT(lbl_1_bss_9F8[lbl_3_bss_7EDD8.unk_14].repeat.buttons, 1)) {
  if ((s32)lbl_3_bss_7EDD8.unk_18 == 1) fn_1_A2D84(0xA9010000);
  lbl_3_bss_7EDD8.unk_18 = 0;
 }
 if (PAD_BIT(lbl_1_bss_9F8[lbl_3_bss_7EDD8.unk_14].pressed.buttons, 9) || (PAD_BIT(lbl_1_bss_9F8[lbl_3_bss_7EDD8.unk_14].pressed.buttons, 8) && (s32)lbl_3_bss_7EDD8.unk_18 == 0)) {
  if (PAD_BIT(lbl_1_bss_9F8[lbl_3_bss_7EDD8.unk_14].pressed.buttons, 8))
   fn_1_A2D84(0xA9010100);
  else fn_1_A2D84(0xA9010200);
  lbl_3_bss_7EDD8.unk_18 = 0;
  lbl_3_bss_7EDD8.unk_C = 0x40000000;
 }
 if (PAD_BIT(lbl_1_bss_9F8[lbl_3_bss_7EDD8.unk_14].pressed.buttons, 8) && (s32)lbl_3_bss_7EDD8.unk_18 != 0) {
  fn_1_A2D84(0xA9010100);
  slot = (u8 *)&lbl_3_bss_7EE40;
  index = lbl_3_bss_7EDD8.unk_15;
  slot += index * 0x2060;
  if (((PasteEntry *)(slot + 0x20))->unk_4 & 0x80000000)
   *((u32 *)&lbl_3_bss_7EDD8.unk_2C + index) = 1;
  fn_80008BEC((u8 *)&lbl_3_bss_7EE40 + lbl_3_bss_7EDD8.unk_15 * 0x2060 + 0x20, 0, 0x2060);
  fn_80008BEC((u8 *)&lbl_3_bss_87040 + lbl_3_bss_7EDD8.unk_15 * 0x2060 + 0x20, 0, 0x2060);
  finish(&lbl_3_bss_7EDD8, 0x40000000);
 }
}

/* lbl_3_bss_87040 seen from one entry's slot offset (entry = slot + 0x20) */
typedef struct {
    u8 pad_0[0x24];
    u32 unk_24;
    S16Vec3 unk_28;
    u8 pad_2E[0x1A];
    PasteView unk_48;
    f32 unk_60;
    f32 unk_64;
} PasteSlotAt;

/* Editor setup context: members stay register variables (constants assigned
 * to plain locals would be folded into their uses). */
typedef struct {
    PasteSlotAt *slot;
    u32 state;
    u8 *slots;
    u32 zero;
    PasteView *view;
    PasteCam *cam;
} EditSetup;

#define BANK_COUNT(p) (lbl_3_bss_87000[(p)->unk_3C].unk_0)
#undef CLAMP
#define CLAMP(x, lo, hi) (((x) < (lo)) ? (lo) : (((x) > (hi)) ? (hi) : (x)))

/* WARNING: compiler-diff device, not original code: opt_propagation off (134 diff lines without) */
#pragma opt_propagation off
void fn_3_106FC(void) {
    u16 *buttons;
    PasteState *q;
    u32 index;
    PasteState *p;
    s32 next;
    u8 row;
    u8 top;

    p = &lbl_3_bss_7EDD8;
    top = p->unk_1E;
    next = top + 1;
    row = p->unk_1F;
    if (row + next > BANK_COUNT(p)) {
        p->unk_1E = CLAMP(top - 1, 0, BANK_COUNT(p) - 1);
    }

    buttons = &lbl_1_bss_9F8[0].pressed.buttons;
    q = &lbl_3_bss_7EDD8;
    if ((buttons[q->unk_14 * 10] >> 4) & 1) {
        q->unk_10 = q->unk_C;
        q->unk_C = 0x1000000;
    }
    if ((lbl_1_bss_9F8[index = q->unk_14].repeat.buttons & 1) || (lbl_1_bss_9F8[index].repeat.analog & 1)) {
        if (p->unk_1F == 0) {
            if (p->unk_1E != 0) {
                lbl_3_bss_7EDD8.unk_21 = 10;
                lbl_3_bss_7EDD8.unk_20 = 0;
                p->unk_1E--;
                fn_1_A2D84(0xA9010000);
            }
        } else {
            p->unk_1F--;
            fn_1_A2D84(0xA9010000);
        }
    }
    index = q->unk_14;
    if (((lbl_1_bss_9F8[index].repeat.buttons >> 1) & 1) || ((lbl_1_bss_9F8[index].repeat.analog >> 1) & 1)) {
        if (p->unk_1F > 7) {
            if (p->unk_1E + 9 < lbl_3_bss_87000[p->unk_3C].unk_0) {
                lbl_3_bss_7EDD8.unk_20 = 10;
                lbl_3_bss_7EDD8.unk_21 = 0;
                p->unk_1E++;
                fn_1_A2D84(0xA9010000);
            }
        } else {
            p->unk_1F++;
            fn_1_A2D84(0xA9010000);
        }
    }
    if ((lbl_1_bss_9F8[q->unk_14].repeat.analog >> 8) & 1) {
        p->unk_3C = (p->unk_3C + 2) % 3;
        fn_1_A2D84(0xA9010000);
    }
    if ((lbl_1_bss_9F8[q->unk_14].repeat.analog >> 9) & 1) {
        p->unk_3C = (p->unk_3C + 1) % 3;
        fn_1_A2D84(0xA9010000);
    }
    if ((lbl_1_bss_9F8[q->unk_14].pressed.buttons >> 8) & 1) {
        u32 bank = p->unk_3C;
        if (lbl_3_bss_87000[bank].unk_8 != NULL) {
            if (lbl_3_bss_87000[bank].unk_8[p->unk_1E + p->unk_1F] != NULL &&
                ((u8 *)lbl_3_bss_87000[bank].unk_4)[p->unk_1E + p->unk_1F] != 0) {
                PasteState *r;
                u8 *recs;
                EditSetup e;
                fn_1_A2D84(0xA9010100);
                r = &lbl_3_bss_7EDD8;
                e.slots = (u8 *)&lbl_3_bss_87040;
                recs = e.slots + 0x20;
                e.slot = (PasteSlotAt *)(e.slots + r->unk_15 * 0x2060);
                e.state = 0x2000000;
                e.zero = 0;
                e.view = &lbl_3_bss_9F640.view;
                e.cam = &lbl_3_bss_9F690;
                r->unk_26.x = 0x3FFF;
                r->unk_26.y = e.zero;
                e.slot->unk_24 |= 0x80000000;
                e.slot->unk_28 = r->unk_26;
                e.view->a.z = 5.0f;
                e.view->a.x = 0.0f;
                e.view->a.y = 0.0f;
                e.view->b.x = 0.0f;
                e.view->b.y = 0.0f;
                e.view->b.z = 0.0f;
                e.slot->unk_60 = e.slot->unk_64 = 0.35f;
                e.slot->unk_48 = *e.view;
                r->unk_10 = e.zero;
                r->unk_C = e.state;
                e.cam->view.a.x = 0.0f;
                e.cam->view.a.y = 0.0f;
                e.cam->view.a.z = 5.0f;
                e.cam->view.b.x = 0.0f;
                e.cam->view.b.y = 0.0f;
                e.cam->view.b.z = 0.0f;
                *(s16 *)(recs + r->unk_15 * 0x2060) = r->unk_1C;
                fn_80008BA8((u8 *)e.slot + 0x80,
                            lbl_3_bss_87000[p->unk_3C].unk_8[p->unk_1E + p->unk_1F], 0x2000);
                fn_3_11994(r->unk_15, r->unk_1C, (PasteEntry *)((u8 *)&lbl_3_bss_7EE40 + 0x20), (PasteEntry *)recs);
            }
        }
    }
    if ((lbl_1_bss_9F8[q->unk_14].pressed.buttons >> 9) & 1) {
        fn_1_A2D84(0xA9010200);
        /* Retail tests the flag with a register rotate. */
        /* MWCC intrinsic __rlwnm: no C form emits retail's rlwnm (measured; owner 2026-12-04). */
        if (!PPC_RLWNM(lbl_3_bss_7EE40.unk_0, 2, 31, 31)) {
            lbl_3_bss_7EDD8.unk_C = 0x40000000;
        } else {
            lbl_3_bss_7EDD8.unk_C = 0x10000000;
        }
    }
}
#pragma opt_propagation reset

void fn_3_10B68(void) {
    if (PAD_BIT(lbl_1_bss_9F8[lbl_3_bss_7EDD8.unk_14].repeat.analog, 0)) {
        lbl_3_bss_7EDD8.unk_18 = 1;
        fn_1_A2D84(0xA9010000);
    }
    if (PAD_BIT(lbl_1_bss_9F8[lbl_3_bss_7EDD8.unk_14].repeat.analog, 1)) {
        lbl_3_bss_7EDD8.unk_18 = 0;
        fn_1_A2D84(0xA9010000);
    }
    if (PAD_BIT(lbl_1_bss_9F8[lbl_3_bss_7EDD8.unk_14].pressed.buttons, 9) || (PAD_BIT(lbl_1_bss_9F8[lbl_3_bss_7EDD8.unk_14].pressed.buttons, 8) && (s32)lbl_3_bss_7EDD8.unk_18 == 0)) {
        if (PAD_BIT(lbl_1_bss_9F8[lbl_3_bss_7EDD8.unk_14].pressed.buttons, 8)) {
            fn_1_A2D84(0xA9010100);
        } else {
            fn_1_A2D84(0xA9010200);
        }
        lbl_3_bss_7EDD8.unk_2C[lbl_3_bss_7EDD8.unk_15] = 0;
    } else if (PAD_BIT(lbl_1_bss_9F8[lbl_3_bss_7EDD8.unk_14].pressed.buttons, 8) && (s32)lbl_3_bss_7EDD8.unk_18 != 0) {
        fn_1_A2D84(0xA9010100);
    }
}

#define STATE lbl_3_bss_7EDD8
#define CAM lbl_3_bss_9F640
#define CAM_TARGET lbl_3_bss_9F66C
#define VIEW lbl_3_bss_9F690
#define BLEND lbl_3_bss_9F6B8
#define POS_TARGET lbl_3_bss_9F6BC

#undef CLAMP
#define CLAMP(v, lo, hi) ((v) < (lo) ? (lo) : ((v) > (hi) ? (hi) : (v)))

static inline void count_active(void) {
    s16 i;
    s16 n = 0;
    for (i = 0; i < 4; i++) {
        if (lbl_3_bss_7EE40.unk_20[i].unk_4 & 0x80000000) {
            n++;
        }
    }
    lbl_3_bss_7EE40.unk_7 = n;
}

static inline void set_vec(Vec3 *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline f32 clamp_blend(f32 *bound, f32 blend) {
    *bound = 0.0f;
    if (blend < *bound) {
        return *bound;
    }
    *bound = 1.0f;
    if (blend > *bound) {
        return *bound;
    }
    *bound = blend;
    return *bound;
}

void fn_3_10CB8(void) {
    PasteEntry *cur;
    PasteEntry *bak;
    u8 active;
    s32 n;

    cur = &lbl_3_bss_7EE40.unk_20[STATE.unk_15];
    bak = &lbl_3_bss_87040.unk_20[STATE.unk_15];
    /* MWCC intrinsic __rlwnm: no C form emits retail's rlwnm (measured; owner 2026-12-04). */
    active = PPC_RLWNM(cur->unk_4, 1, 31, 31);

    if (PPC_RLWNM(STATE.unk_10, 8, 31, 31) && BLEND < 1.0f) {
        STATE.unk_26.x = STATE.unk_26.x + BLEND * (POS_TARGET.x - STATE.unk_26.x);
        STATE.unk_26.y = STATE.unk_26.y + BLEND * (POS_TARGET.y - STATE.unk_26.y);
        CAM.view.a.z = CAM.view.a.z + BLEND * (CAM_TARGET.view.a.z - CAM.view.a.z);
        lbl_8006D5A4(&VIEW.view.a, &CAM_TARGET.view.a, &VIEW.view.a, BLEND);
        lbl_8006D5A4(&VIEW.view.b, &CAM_TARGET.view.b, &VIEW.view.b, BLEND);
        {
            /* WARNING: compiler-diff device, not original code: volatile snapshot loads keep retail's load order (no natural spelling known) */
            volatile PasteCam *snapshot = &VIEW; /* Retail snapshot loads. */
            f32 bound, blend;
            set_vec(&CAM.view.a, snapshot->view.a.x, snapshot->view.a.y,
                    ((volatile PasteCam *)&CAM)->view.a.z);  /* fzgx-allow: S2 volatile view keeps the verified load order */
            set_vec(&CAM.view.b, snapshot->view.b.x, snapshot->view.b.y, snapshot->view.b.z);
            blend = 0.1f + BLEND;
            BLEND = clamp_blend(&bound, blend);
        }
        return;
    }

    if ((lbl_1_bss_9F8[STATE.unk_14].pressed.buttons >> 4) & 1) {
        BLEND = 0.0f;
        STATE.unk_10 = STATE.unk_C;
        STATE.unk_C = 0x1000000;
        CAM_TARGET = CAM;
        POS_TARGET = STATE.unk_26;
        return;
    }

    fn_3_11A38();
    if ((lbl_1_bss_9F8[STATE.unk_14].pressed.buttons >> 8) & 1) {
        fn_1_A2D84(0xA9010100);
        if (active) {
            fn_80008BEC(cur, 0, 0x2060);
            count_active();
        } else {
            cur->unk_4 = 0x80000000;
            fn_80008BA8(cur, bak, 0x2060);
            count_active();
        }
    }

    if ((lbl_1_bss_9F8[STATE.unk_14].pressed.buttons >> 9) & 1) {
        PasteEntry *saved = &lbl_3_bss_7EDC0[STATE.unk_46].unk_20[STATE.unk_15];
        fn_1_A2D84(0xA9010200);
        if (active) {
            fn_80008BEC(cur, 0, 0x2060);
            STATE.unk_2C[STATE.unk_15] = 0;
            fn_80008BA8(cur, bak, 0x2060);
            cur->unk_4 |= 0x80000000;
            STATE.unk_C = 0x40000000;
            STATE.unk_2C[STATE.unk_15] = 1;
            count_active();
        } else {
            fn_80008BEC(bak, 0, 0x2060);
            fn_80008BEC(cur, 0, 0x2060);
            if (saved->unk_4 & 0x80000000) {
                STATE.unk_2C[STATE.unk_15] = 1;
                STATE.unk_C = 0x40000000;
            } else {
                STATE.unk_2C[STATE.unk_15] = 0;
                STATE.unk_C = 0x8000000;
            }
            camera_update_state(&VIEW);
        }
    } else {
        s16 dir;
        PasteState *s = &STATE;
        PasteEntry *e = &lbl_3_bss_87040.unk_20[STATE.unk_15];
        f32 step;
        s16 held;
        step = 0.0f;
        held = s->unk_50;
        dir = 0;
        if ((lbl_1_bss_9F8[STATE.unk_14].held.buttons >> 10) & 1) {
            dir = 1;
        }
        /* Retail reloads the input selector. */
        if ((lbl_1_bss_9F8[*(u8 *)&STATE.unk_14].held.buttons >> 11) & 1) {
            dir = -1;
        }
        if (dir) {
            n = held + 1;
            s->unk_50 = CLAMP(n, 0, 255);
        } else {
            s->unk_50 = 0;
        }
        step += 0.0005f * dir;
        if (s->unk_50 >= 15) {
            step += 0.002f * dir;
        }
        if (s->unk_50 >= 30) {
            step += 0.005f * dir;
        }
        e->unk_40 = CLAMP(e->unk_40 + step, 0.05f, 0.35f);
        e->unk_44 = CLAMP(e->unk_44 + step, 0.05f, 0.35f);
        if (!active) {
            PasteEntry *out = &lbl_3_bss_87040.unk_20[STATE.unk_15];
            out->unk_8 = STATE.unk_26;
            out->unk_28 = VIEW.view;
            camera_update_state(&CAM);
        }
    }
}

#define SLOT_SIZE sizeof(PasteSlot)

static inline s16 fn_3_113AC_CountUsed(PasteSlot *slot) {
    s16 count;
    s16 i;

    count = 0;
    for (i = 0; i < 4; i++) {
        if (slot->unk_20[i].unk_4 & 0x80000000) {
            count++;
        }
    }
    return count;
}


void fn_3_113AC(void) {
    s32 idx;
    s16 count;
    u8 j;
    u16 v;
    u16 *btn;

    if (fn_1_1310E0() != 0) {
        return;
    }
    if (lbl_3_bss_7EDD6 != 0) {
        idx = lbl_3_bss_F0.unk_6;
        if (lbl_3_bss_7EDD6 == 4) {
            lbl_3_bss_7EDD6 = 0;
            lbl_3_bss_7EDD8.unk_C |= 0x800000;
            return;
        }
        if ((lbl_1_bss_9F8[idx].repeat.buttons & 1) || (lbl_1_bss_9F8[idx].repeat.analog & 1)) {
            lbl_3_bss_9F6B4 = 0;
            fn_1_A2D84(0xA9011300);
        }
        if (((lbl_1_bss_9F8[idx].repeat.buttons >> 1) & 1) || ((lbl_1_bss_9F8[idx].repeat.analog >> 1) & 1)) {
            lbl_3_bss_9F6B4 = 1;
            fn_1_A2D84(0xA9011300);
        }
        btn = &lbl_1_bss_9F8[idx].pressed.buttons;
        if ((*btn >> 9) & 1) {
            lbl_3_bss_9F6B4 = 1;
        }
        v = *btn;
        if (((v >> 8) & 1) || ((v >> 9) & 1)) {
            if (lbl_3_bss_7EDD6 == 1) {
                if (lbl_3_bss_9F6B4 == 0) {
                    fn_1_A2D84(0xA9010100);
                    lbl_3_bss_9F6C4 = 0x40000000;
                } else {
                    fn_1_A2D84(0xA9010200);
                    lbl_3_bss_7EDD8.unk_C = 0x40000000;
                }
                lbl_3_bss_7EDD6 = 0;
            } else if (lbl_3_bss_7EDD6 == 2) {
                if (lbl_3_bss_9F6B4 == 0) {
                    fn_1_A2D84(0xA9010100);
                    lbl_3_bss_9F6C4 = 0x800000;
                    lbl_3_bss_7EDD6 = 0;
                } else {
                    fn_1_A2D84(0xA9010200);
                    lbl_3_bss_7EDD6 = 3;
                }
            } else if (lbl_3_bss_7EDD6 == 3) {
                if (lbl_3_bss_9F6B4 == 0) {
                    fn_1_A2D84(0xA9010100);
                    lbl_3_bss_7EDD8.unk_C |= 0x800000;
                } else {
                    fn_1_A2D84(0xA9010200);
                    lbl_3_bss_7EDD8.unk_C = 0x40000000;
                }
                lbl_3_bss_7EDD6 = 0;
            }
        } else {
            fn_3_12D4();
            fn_3_14C4(&lbl_3_bss_9F6B4);
            if (lbl_3_bss_7EDD6 == 1) {
                fn_3_131C(0xDC, lbl_3_data_1AB4[lbl_801A66B4]);
            } else if (lbl_3_bss_7EDD6 == 2) {
                fn_3_131C(0xDC, lbl_3_data_1B9C[lbl_801A66B4]);
            } else if (lbl_3_bss_7EDD6 == 3) {
                fn_3_131C(0xDC, lbl_3_data_1C4C[lbl_801A66B4]);
            }
        }
    } else if (lbl_3_bss_7EDD4 == 0) {
        fn_80008BA8(&lbl_3_bss_87040, &lbl_3_bss_7EDC0[lbl_3_bss_7EDD8.unk_46], SLOT_SIZE);
        count = fn_3_113AC_CountUsed(&lbl_3_bss_7EE40);
        lbl_3_bss_7EDC0[lbl_3_bss_7EDD8.unk_46].unk_7 = count;
        lbl_3_bss_7EE40.unk_7 = count;
        for (j = 0; j < 4; j++) {
            fn_80008BA8(&lbl_3_bss_7EDC0[lbl_3_bss_7EDD8.unk_46].unk_20[j], &lbl_3_bss_7EE40.unk_20[j],
                        sizeof(PasteEntry));
        }
        fn_1_130EE8(lbl_3_bss_7EDD8.unk_0, lbl_3_bss_7EDD8.unk_4);
        fn_1_131050(lbl_3_bss_7EDC0, lbl_3_bss_7EDD8.unk_47);
        lbl_3_bss_7EDD4 = 1;
    } else if (lbl_3_bss_7EDD5 != 0) {
        if (fn_1_B7F08() != 0) {
            fn_80008BA8(&lbl_3_bss_7EDC0[lbl_3_bss_7EDD8.unk_46], &lbl_3_bss_87040, SLOT_SIZE);
        } else {
            fn_3_11974();
        }
        fn_1_131004();
        lbl_3_bss_7EDD4 = 0;
        lbl_3_bss_7EDD5 = 0;
        if (lbl_3_bss_9F6C4 == 0x800000) {
            lbl_3_bss_7EDD8.unk_C |= 0x800000;
        } else {
            lbl_3_bss_7EDD8.unk_C = lbl_3_bss_9F6C4;
        }
    } else {
        fn_1_130F98();
        lbl_3_bss_7EDD5 = 1;
    }
}

void fn_3_1180C(void) {
    if (lbl_3_bss_7EDD8.unk_24 == 0xf) {
        fn_1_4A00(0, 0xf, (void *)lbl_3_bss_7EDD8.unk_4);
    } else if (lbl_3_bss_7EDD8.unk_24 == 0) {
        fn_1_FDFF4();
        if (lbl_3_data_1A40 != -1) {
            fn_1_435C(lbl_3_bss_7EDD8.unk_4);
            fn_1_426C(lbl_3_bss_7EDD8.unk_A);
            lbl_3_bss_7EDD8.unk_A = -1;
            lbl_1_bss_96A = lbl_3_data_1A40;
            lbl_3_data_1A40 = -1;
        } else {
            lbl_3_data_1A40 = 0x5f;
        }
    }
}

void fn_3_118BC(void) {
    u16 *p;

    fn_3_11A38();
    /* lbl_1_bss_9F8 is four 0x14-byte pad records; step over the button words (10 u16 per record). */
    p = &lbl_1_bss_9F8[0].pressed.buttons;
    if (PAD_BIT(p[lbl_3_bss_7EDD8.unk_14 * 10], 4) || PAD_BIT(p[lbl_3_bss_7EDD8.unk_14 * 10], 9)) {
        fn_1_A2D84(0xa9010200);
        lbl_3_bss_7EDD8.unk_C = lbl_3_bss_7EDD8.unk_10;
        lbl_3_bss_7EDD8.unk_10 = 0x1000000;
    }
}

int fn_3_11930(void) {
    u8 i;

    for (i = 0; i < 4; i++) {
        if (lbl_3_bss_7EDD8.unk_2C[i] != 0) {
            return 1;
        }
    }
    return 0;
}

void fn_3_11974(void) {
    lbl_3_bss_7EDD8.unk_2C[0] = 0;
    lbl_3_bss_7EDD8.unk_2C[1] = 0;
    lbl_3_bss_7EDD8.unk_2C[2] = 0;
    lbl_3_bss_7EDD8.unk_2C[3] = 0;
}

void fn_3_11994(s16 arg0, s16 arg1, PasteEntry *src, PasteEntry *dst) {
    s32 temp_r5;
    u8 var_r30;
    PasteEntry *temp_r4;

    var_r30 = 0;
    while (var_r30 < 4U) {
        if (arg0 != var_r30) {
            temp_r5 = var_r30 * 0x2060;
            temp_r4 = (PasteEntry *)((u8 *)src + temp_r5);
            if (arg1 == temp_r4->unk_0) {
                if (temp_r4->unk_4 & 0x80000000) {
                    fn_80008BA8((u8 *)dst + temp_r5, temp_r4, 0x2060U);
                }
            } else {
                fn_80008BEC((u8 *)dst + temp_r5, 0, 0x2060U);
            }
        }
        var_r30 += 1;
    }
}

#define STATE lbl_3_bss_7EDD8
#define CAM lbl_3_bss_9F640
#define VIEW lbl_3_bss_9F690

#undef CLAMP
#define CLAMP(v, lo, hi) ((v) < (lo) ? (lo) : ((v) > (hi) ? (hi) : (v)))


/* WARNING: compiler-diff device, not original code: opt_dead_assignments off (16 diff lines without) */
#pragma opt_dead_assignments off
void fn_3_11A38(void) {
    Vec3 hi;
    Vec3 lo;
    Vec3 pos;
    Vec3 move;
    f32 stick_y;
    f32 stick_x;
    f32 yaw;
    f32 pitch;
    f32 trigger;
    f32 rate;
    f32 speed;

    stick_x = lbl_1_bss_BF0[STATE.unk_14].stick_x;
    stick_y = lbl_1_bss_BF0[STATE.unk_14].stick_y;
    yaw = 0.0f;
    pitch = 0.0f;

    if (PPC_FABS(stick_y) >= 0.75) {
        if (STATE.unk_4E > 40) {
            pitch = 256.0f * stick_y;
        } else {
            pitch = 128.0f * stick_y;
        }
        STATE.unk_4E++;
    } else {
        STATE.unk_4E = 0;
    }

    if (PPC_FABS(stick_x) >= 0.75) {
        if (STATE.unk_4C > 40) {
            yaw = 512.0f * stick_x;
        } else {
            yaw = 256.0f * stick_x;
        }
        STATE.unk_4C++;
    } else {
        STATE.unk_4C = 0;
    }

    STATE.unk_26.x = CLAMP(STATE.unk_26.x + pitch, 2048.0f, 16383.0f);
    STATE.unk_26.y = STATE.unk_26.y + yaw;

    trigger = lbl_1_bss_BF0[STATE.unk_14].trigger_l - lbl_1_bss_BF0[STATE.unk_14].trigger_r;
    rate = 0.0f;
    if (trigger != 0.0f) {
        s32 n = STATE.unk_51 + 1;
        STATE.unk_51 = CLAMP(n, 0, 255);
    } else {
        STATE.unk_51 = 0;
    }
    rate += 0.1f;

    /* MWCC intrinsic __rlwnm: no C form emits retail's rlwnm (measured; owner 2026-12-04). */
    if (PPC_RLWNM(STATE.unk_C, 7, 31, 31)) {
        CAM.view.a.z = CLAMP(CAM.view.a.z + trigger * rate, 4.5f, 7.0f);
    } else if (PPC_RLWNM(STATE.unk_C, 8, 31, 31)) {
        CAM.view.a.z = CLAMP(CAM.view.a.z + trigger * rate, 4.5f, 10.0f);
    }

    move.z = move.y = move.x = speed = 0.0f;
    if (PPC_FABS(lbl_1_bss_BF0[STATE.unk_14].substick_x) <= 0.1f &&
        PPC_FABS(lbl_1_bss_BF0[STATE.unk_14].substick_y) <= 0.1f) {
        STATE.unk_48 = 0;
    } else {
        STATE.unk_48++;
    }
    if (STATE.unk_48) {
        if (STATE.unk_48 > 40) {
            speed = 0.05f;
        } else if (STATE.unk_48 > 20) {
            speed = 0.025f;
        } else {
            speed = 0.01f;
        }
    }
    if (PPC_FABS(lbl_1_bss_BF0[STATE.unk_14].substick_x) >= 0.5) {
        move.x = lbl_1_bss_BF0[STATE.unk_14].substick_x;
    }
    if (PPC_FABS(lbl_1_bss_BF0[STATE.unk_14].substick_y) >= 0.5) {
        move.y = lbl_1_bss_BF0[STATE.unk_14].substick_y;
    }
    psvec_scale_add(&VIEW.view.b, &move, speed, &pos);

    lbl_8006D758();
    mathutil_mtxA_rotate_y(STATE.unk_26.y);
    mathutil_mtxA_rotate_x(STATE.unk_26.x);
    fn_80072558();
    lbl_8006E1B0(&pos, &pos);
    fn_3_12E4C(lbl_3_bss_7EDCC, STATE.unk_1C, &lo, &hi);
    set_vec(&pos, CLAMP(pos.x, lo.x, hi.x), CLAMP(pos.y, lo.y, hi.y), CLAMP(pos.z, lo.z, hi.z));
    fn_8006E250(&pos, &pos);
    pos.z = 0.0f;
    fn_80008BA8(&CAM.view.b, &pos, sizeof(Vec3));
    fn_80008BA8(&VIEW.view.b, &pos, sizeof(Vec3));
    {
        f32 eye_z = CAM.view.a.z;
        f32 dist = 5.0f;
        set_vec(&CAM.view.a, pos.x, pos.y, eye_z);
        set_vec(&VIEW.view.a, pos.x, pos.y, dist);
    }
}
#pragma opt_dead_assignments reset

void fn_3_11F60(u32 value0, u32 value1) {
    lbl_3_bss_7EDD8.unk_4 = value1;
    lbl_3_bss_7EDD8.unk_0 = value0;
    fn_1_FC414(&lbl_3_bss_8F200, (void *)(int)(1));
}

void fn_3_11FA0(void) {
    lbl_3_bss_7EDD8.unk_0 = 0;
    lbl_3_bss_7EDD8.unk_4 = 0;
}

void fn_3_11FB4(u8 value_47, u8 value_46, u32 value_7EDC0) {
    lbl_3_bss_7EDD8.unk_47 = value_47;
    lbl_3_bss_7EDC0 = (PasteSlot *)value_7EDC0;
    lbl_3_bss_7EDD8.unk_46 = value_46;
}

char *fn_3_11FD0(s32 index, u32 value) {
    return ((char **)((u8 *)lbl_3_data_2F78 + (PPC_CNTLZW(value) * 24)))[index];
}

#define CUR (lbl_3_bss_7EDC0[lbl_3_bss_7EDD8.unk_46])
void fn_3_11FF0(void) {
    u8 buffer1[0x2000] __attribute__((aligned(32)));
    u8 buffer2[0x2000] __attribute__((aligned(32)));
    LoadResult file1;
    LoadResult file2;
    static char *lbl_3_data_3308[6] = {"./emblem/sample.bin", "./emblem/sample.bin", "./emblem/sample.bin",
                                       "./emblem/sample.bin", "./emblem/sample.bin", "./emblem/sample.bin"};
    static char *lbl_3_data_3334[6] = {"./emblem/chara.bin", "./emblem/chara.bin", "./emblem/chara.bin",
                                       "./emblem/chara.bin", "./emblem/chara.bin", "./emblem/chara.bin"};
    Vec3 pos = {0.0f, 0.0f, 5.0f};
    Vec3 target = {0.0f, 0.0f, 0.0f};
    Vec3 up = {0.0f, 1.0f, 0.0f};
    PartSelection parts;
    
    s8 mode;
    u8 i, j;
    s32 oldCount;
    s32 count;
    u32 packed;

    fn_1_4A00(1, 15, (void *)lbl_3_bss_7EDD8.unk_4);
    fn_1_A176C((void *)lbl_1_bss_6EAD0.unk_0->unk_0, 8);
    fn_80008BA8(&lbl_3_bss_7EE40, &CUR, sizeof(PasteSlot));
    fn_80008BA8(&lbl_3_bss_87040, &CUR, sizeof(PasteSlot));
    lbl_3_bss_9F640.view.a = pos;
    lbl_3_bss_9F690.view.b = target;
    lbl_3_bss_9F640.view.b = target;
    {
        Vec3 eye = {0.0f, 0.0f, 5.0f};
        lbl_3_bss_9F690.view.a = eye;
    }
    lbl_3_bss_9F690.unk_20 = 0;
    camera_update_state(&lbl_3_bss_9F690);
    lbl_3_bss_7EDD8.unk_C = 0;
    lbl_3_bss_7EDD8.unk_10 = 0;
    lbl_3_bss_7EDD8.unk_26 = lbl_3_bss_7EE40.unk_20[0].unk_8;
    lbl_3_bss_7EDD8.unk_14 = 0;
    lbl_3_bss_7EDD8.unk_24 = -1;
    lbl_3_bss_7EDD8.unk_22 = 0;
    lbl_3_bss_7EDD8.unk_15 = 0;
    lbl_3_bss_7EDD8.unk_18 = 0;
    lbl_3_bss_7EDD8.unk_1C = 0;
    lbl_3_bss_7EDD8.unk_1F = 4;
    lbl_3_bss_7EDD8.unk_A = -1;
    lbl_3_bss_7EDD8.unk_1E = 0;
    lbl_3_bss_7EDD8.unk_40 = 0;
    lbl_3_bss_7EDD8.unk_C = 0x80000000;
    lbl_3_bss_7EDD8.unk_21 = 10;
    lbl_3_bss_7EDD8.unk_20 = 10;
    lbl_3_bss_7EDD8.unk_3C = 2;
    lbl_3_bss_7EDD8.unk_48 = 0;
    lbl_3_bss_7EDD8.unk_4A = 0;
    lbl_3_bss_7EDD8.unk_4C = 0;
    lbl_3_bss_7EDD8.unk_4E = 0;
    lbl_3_bss_7EDD8.unk_50 = 0;
    lbl_3_bss_7EDD8.unk_51 = 0;
    lbl_3_bss_7EDD8.unk_2C[0] = 0;
    lbl_3_bss_7EDD8.unk_2C[1] = 0;
    lbl_3_bss_7EDD8.unk_2C[2] = 0;
    lbl_3_bss_7EDD8.unk_2C[3] = 0;
    fn_1_435C(lbl_3_bss_7EDD8.unk_4);
    lbl_3_bss_7EDD8.unk_A = fn_1_3F8C("emblem_paste_disp", fn_3_E6F8, 0, 6);
    lbl_3_bss_7EDCC = fn_1_45D0(lbl_801A6410, 0x440, "emb_paste_editor.c", VERSION_SELECT(0xA3B, 0xA81, 0xA20));
    fn_80008BEC(lbl_3_bss_7EDCC, 0, 0x440);
    if (!(CUR.unk_0 & 0x40000000)) {
        lbl_3_bss_7EDD8.unk_44 = fn_1_80CC4(CUR.unk_5, 0, 0, lbl_3_bss_7EDCC);
        mode = 1;
        if (CUR.unk_81A0 == 4) {
            CUR.unk_8 = 2;
            lbl_3_bss_7EE40.unk_8 = 2;
        } else if (CUR.unk_81A0 == 40) {
            CUR.unk_8 = 3;
            lbl_3_bss_7EE40.unk_8 = 3;
        } else {
            CUR.unk_8 = 1;
            lbl_3_bss_7EE40.unk_8 = 1;
        }
        for (i = 0; i < 4; i++) {
            fn_3_12FD4(0, (u8)CUR.unk_20[i].unk_0, CUR.unk_81A0, &CUR.unk_20[i].unk_10, &CUR.unk_20[i].unk_14);
            lbl_3_bss_7EE40.unk_20[i].unk_10 = CUR.unk_20[i].unk_10;
            lbl_3_bss_7EE40.unk_20[i].unk_14 = CUR.unk_20[i].unk_14;
            lbl_3_bss_87040.unk_20[i].unk_10 = CUR.unk_20[i].unk_10;
            lbl_3_bss_87040.unk_20[i].unk_14 = CUR.unk_20[i].unk_14;
        }
    } else {
        lbl_3_bss_7EDC8 = fn_1_45D0(lbl_801A6410, 0xA20, "emb_paste_editor.c", VERSION_SELECT(0xA5F, 0xAA5, 0xA44));
        fn_80008BEC(lbl_3_bss_7EDC8, 0, 0xA20);
        fn_80008BEC(&parts, 0, sizeof(parts));
        {
            for (j = 0; j < 3; j++) {
                parts.indices[j] = CUR.unk_81A4[j].unk_0;
            }
            parts.lod_mask = 1;
            mode = 1;
            fn_1_14D8DC(&parts, lbl_3_bss_7EDC8, 1);
        }
        lbl_3_bss_7EDCC->unk_3A0 = lbl_3_bss_7EDC8;
        lbl_3_bss_7EDCC->unk_390 |= 0x04000000;
        for (i = 0; i < 4; i++) {
            fn_3_12FD4(5, (u8)CUR.unk_20[i].unk_0, CUR.unk_81A4[CUR.unk_20[i].unk_0].unk_0, &CUR.unk_20[i].unk_10, &CUR.unk_20[i].unk_14);
        }
    }
    lbl_3_bss_7EDD0 = fn_1_7F254(&CUR, mode);
    lbl_3_bss_7EDCC->unk_3A4 = lbl_3_bss_7EDD0;
    lbl_3_bss_8F200.unk_4 = 4;
    lbl_3_bss_8F200.unk_0 = lbl_3_bss_7EDCC;
    lbl_3_bss_8F200.unk_10424 = fn_1_FD324;
    lbl_3_bss_8F200.unk_10428 = fn_1_FDC00;
    lbl_3_bss_8F200.unk_1042C = fn_1_FD27C;
    lbl_3_bss_8F200.unk_10420 = 0;
    lbl_3_bss_8F200.unk_C = 0x20000000;
    for (i = 0; i < 2; i++) {
        lbl_3_bss_87000[i].unk_8 = fn_1_45D0(lbl_801A6410, 0x200, "emb_paste_editor.c", VERSION_SELECT(0xA87, 0xACD, 0xA6C));
        lbl_3_bss_87000[i].unk_4 = fn_1_45D0(lbl_801A6410, 0x80, "emb_paste_editor.c", VERSION_SELECT(0xA88, 0xACE, 0xA6D));
        for (j = 0; j < 0x80; j++) {
            lbl_3_bss_87000[i].unk_8[j] = 0;
        }
        lbl_3_bss_87000[i].unk_0 = 9;
    }
    if (fn_1_45730(lbl_3_data_3308[lbl_801A66B4], &file1)) {
        packed = fn_1_45B2C(&file1);
        lbl_3_bss_87000[2].unk_0 = packed >> 13;
        if (packed != 0) {
            lbl_3_bss_87000[2].unk_4 = fn_1_45D0(lbl_801A6410, 0x100, "emb_paste_editor.c", VERSION_SELECT(0xAA3, 0xAE9, 0xA88));
            fn_80008BEC(lbl_3_bss_87000[2].unk_4, 0, 0xEE);
            lbl_3_bss_87000[2].unk_8 = fn_1_45D0(lbl_801A6410, 0x3C0, "emb_paste_editor.c", VERSION_SELECT(0xAA5, 0xAEB, 0xA8A));
            for (i = 0; i < lbl_3_bss_87000[2].unk_0; i++) {
                if (lbl_3_bss_87000[2].unk_0 > i) {
                    lbl_3_bss_87000[2].unk_4[i] = 1;
                    lbl_3_bss_87000[2].unk_8[i] = fn_1_45D0(lbl_801A6410, 0x2000, "emb_paste_editor.c", VERSION_SELECT(0xAAB, 0xAF1, 0xA90));
                    fn_80008BEC(lbl_3_bss_87000[2].unk_8[i], 0, 0x2000);
                    fn_1_458A0(&file1, buffer1, 0x2000, ((i << 13) + 31) & ~31);
                    fn_80008BA8(lbl_3_bss_87000[2].unk_8[i], buffer1, 0x2000);
                } else {
                    lbl_3_bss_87000[2].unk_4[i] = 0;
                    lbl_3_bss_87000[2].unk_8[i] = 0;
                }
            }
        }
        fn_1_45850(&file1);
    }
    if (fn_1_45730(lbl_3_data_3334[lbl_801A66B4], &file2)) {
        oldCount = lbl_3_bss_87000[2].unk_0;
        count = oldCount;
        packed = fn_1_45B2C(&file2);
        if (packed != 0) {
            for (i = oldCount; i < oldCount + (packed >> 13); i++) {
                if ((i == oldCount + (packed >> 13) - 3 && fn_1_F7BE4(0x15)) ||
                    (i == oldCount + (packed >> 13) - 2 && fn_1_F7BE4(0x21)) ||
                    (i == oldCount + (packed >> 13) - 1 && fn_1_F7BE4(0x21)) ||
                    fn_1_F7BE4((i - oldCount))) {
                    lbl_3_bss_87000[2].unk_4[count] = 1;
                    lbl_3_bss_87000[2].unk_8[count] = fn_1_45D0(lbl_801A6410, 0x2000, "emb_paste_editor.c", VERSION_SELECT(0xAE3, 0xB29, 0xAC8));
                    fn_80008BEC(lbl_3_bss_87000[2].unk_8[count], 0, 0x2000);
                    fn_1_458A0(&file2, buffer2, 0x2000, (((i - oldCount) << 13) + 31) & ~31);
                    fn_80008BA8(lbl_3_bss_87000[2].unk_8[count], buffer2, 0x2000);
                    count++;
                }
            }
            for (; i < 0xEE; i++) {
                lbl_3_bss_87000[2].unk_8[i] = 0;
                lbl_3_bss_87000[2].unk_4[i] = 0;
            }
            lbl_3_bss_87000[2].unk_0 = count;
        }
        fn_1_45850(&file2);
    }
    lbl_3_bss_7EDD6 = 0;
}
#undef CUR

void fn_3_12910(void) {
    PasteState *p;
    PasteStateHandler *t;
    u32 f;
    u32 idx;

    t = lbl_3_data_3234;
    p = &lbl_3_bss_7EDD8;
    idx = PPC_CNTLZW(p->unk_C);
    t += idx;
    t->unk_8();

    f = p->unk_C;
    if (!(f & 0x80000000)) {
        if (f & 0x2000000) {
            s32 v = lbl_3_bss_7EDD8.unk_24 - 1;

            lbl_3_bss_7EDD8.unk_24 = (v < -15) ? -15 : ((v > 30) ? 30 : v);
        } else if (f & 0x1000000) {
            if (lbl_3_bss_7EDD8.unk_10 & 0x2000000) {
                s32 v = lbl_3_bss_7EDD8.unk_24 + 1;

                lbl_3_bss_7EDD8.unk_24 = (v < -15) ? -15 : ((v > 0) ? 0 : v);
            } else {
                s32 v = lbl_3_bss_7EDD8.unk_24 - 1;

                lbl_3_bss_7EDD8.unk_24 = (v < 0) ? 0 : ((v > 30) ? 30 : v);
            }
        } else if (f & 0x400000) {
            s32 v = lbl_3_bss_7EDD8.unk_24 - 1;

            lbl_3_bss_7EDD8.unk_24 = (v < 0) ? 0 : ((v > 30) ? 30 : v);
        } else if (!(f & 0x800000)) {
            s32 v = lbl_3_bss_7EDD8.unk_24 + 1;

            lbl_3_bss_7EDD8.unk_24 = (v < -15) ? -15 : ((v > 30) ? 30 : v);
        }

        f = p->unk_C;
        if (f & 0x40000000) {
            s32 v = lbl_3_bss_7EDD8.unk_22 - 1;

            lbl_3_bss_7EDD8.unk_22 = (v < 0) ? 0 : ((v > 10) ? 10 : v);
        } else if (f & 0x20000000) {
            s32 v = lbl_3_bss_7EDD8.unk_22 + 1;

            lbl_3_bss_7EDD8.unk_22 = (v < 0) ? 0 : ((v > 10) ? 10 : v);
        }
    }
}

void fn_3_12B14(void) {
    Vec3 eye;
    Vec3 at;
    void ***items;
    u8 k;
    u8 **data;
    u32 off;
    PasteBank *pool;
    u8 i;
    u8 j;

    fn_1_FC414(&lbl_3_bss_8F200, (void *)(1));
    eye = lbl_3_bss_9F6C8 = (Vec3){0.0f, 0.0f, 5.0f};
    at = lbl_3_bss_9F6D4 = (Vec3){0.0f, 0.0f, 0.0f};
    lbl_3_bss_9F690.view.a = eye;
    lbl_3_bss_9F640.view.a = eye;
    lbl_3_bss_9F690.view.b = at;
    lbl_3_bss_9F640.view.b = at;
    lbl_3_bss_9F640.unk_20 = 0;
    camera_update_state(&lbl_3_bss_9F640);

    if (lbl_3_bss_7EDCC->unk_390 & 0x04000000) {
        fn_1_14DC68(lbl_3_bss_7EDCC->unk_3A0, 1);
        fn_1_7F3AC(lbl_3_bss_7EDCC);
        fn_1_46B4(lbl_801A6410, lbl_3_bss_7EDCC->unk_3A0, "emb_paste_editor.c", VERSION_SELECT(0xB46, 0xB8C, 0xB2B));
        fn_1_46B4(lbl_801A6410, lbl_3_bss_7EDCC, "emb_paste_editor.c", VERSION_SELECT(0xB47, 0xB8D, 0xB2C));
    } else {
        fn_1_7F3AC(lbl_3_bss_7EDCC);
        fn_1_80F1C(lbl_3_bss_7EDD8.unk_44, lbl_3_bss_7EDCC);
        fn_1_46B4(lbl_801A6410, lbl_3_bss_7EDCC, "emb_paste_editor.c", VERSION_SELECT(0xB4D, 0xB93, 0xB32));
    }

    if (lbl_3_bss_7EDD8.unk_A != -1) {
        fn_1_435C(lbl_3_bss_7EDD8.unk_4);
        fn_1_426C(lbl_3_bss_7EDD8.unk_A);
        lbl_3_bss_7EDD8.unk_A = -1;
    }

    for (i = 0; i < 2; i++) {
        data = &lbl_3_bss_87000[i].unk_4;
        fn_1_46B4(lbl_801A6410, *data, "emb_paste_editor.c", VERSION_SELECT(0xB5A, 0xBA0, 0xB3F));
        items = &lbl_3_bss_87000[i].unk_8;
        for (j = 0; j < lbl_3_bss_87000[i].unk_0; j++) {
            if ((*items)[j] != NULL) {
                fn_1_46B4(lbl_801A6410, (*items)[j], "emb_paste_editor.c", VERSION_SELECT(0xB5F, 0xBA5, 0xB44));
                (*items)[j] = NULL;
            }
        }
        fn_1_46B4(lbl_801A6410, *items, "emb_paste_editor.c", VERSION_SELECT(0xB63, 0xBA9, 0xB48));
        *data = NULL;
        *items = NULL;
    }

    pool = lbl_3_bss_87000;
    for (k = 0; k < 0xEE; k++) {
        off = k * 4;
        if (*(void **)((u8 *)pool[2].unk_8 + off) != NULL && pool[2].unk_4[k] != 0) {
            fn_1_46B4(lbl_801A6410, *(void **)((u8 *)pool[2].unk_8 + off), "emb_paste_editor.c", VERSION_SELECT(0xB6C, 0xBB2, 0xB51));
        }
        *(void **)((u8 *)pool[2].unk_8 + off) = NULL;
    }
    fn_1_46B4(lbl_801A6410, pool[2].unk_8, "emb_paste_editor.c", VERSION_SELECT(0xB71, 0xBB7, 0xB56));
    fn_1_46B4(lbl_801A6410, pool[2].unk_4, "emb_paste_editor.c", VERSION_SELECT(0xB72, 0xBB8, 0xB57));
    pool[2].unk_4 = NULL;
    pool[2].unk_8 = NULL;
    lbl_3_bss_7EDCC = NULL;
    lbl_3_bss_7EDC8 = NULL;
    lbl_3_bss_7EDD0 = NULL;
    fn_1_FDFF4();
}

void fn_3_12E4C(Car *self, u8 index, Vec3 *lo, Vec3 *hi) {
    PasteBounds *bounds;
    u8 state;

    if (self->unk_390 & 0x04000000) {
        bounds = lbl_3_data_246C;
        bounds += (u8)((s16 *)self->unk_3A0)[index * 0x1b0];
        *lo = bounds->lo;
        *hi = bounds->hi;
        return;
    }

    state = self->unk_328;
    if (state == 4) {
        if (index != 0) {
            bounds = &lbl_3_data_1EEC[43];
            *lo = bounds->lo;
            *hi = bounds->hi;
            return;
        }
        bounds = &lbl_3_data_1EEC[state];
        *lo = bounds->lo;
        *hi = bounds->hi;
        return;
    }

    if (state == 0x28) {
        *lo = lbl_3_data_1EEC[index + 40].lo;
        *hi = lbl_3_data_1EEC[index + 40].hi;
        return;
    }

    bounds = &lbl_3_data_1EEC[state];
    *lo = bounds->lo;
    *hi = bounds->hi;
}

void fn_3_12FD4(u32 arg0, u8 arg1, u8 arg2, f32 *x, f32 *y) {
    /* MWCC intrinsic __rlwnm: no C form emits retail's rlwnm (measured; owner 2026-12-04). */
    if (PPC_RLWNM(arg0, 6, 31, 31)) {
        *x = lbl_3_data_246C[arg2].x;
        *y = lbl_3_data_246C[arg2].y;
        return;
    }
    if (arg2 == 4) {
        arg2 = 43;
    } else if (arg2 == 40) {
        arg2 = arg1 + 40;
    }
    *x = lbl_3_data_1EEC[arg2].x;
    *y = lbl_3_data_1EEC[arg2].y;
}

void fn_3_1304C(void) {
}

void fn_3_13050(void) {
}

void fn_3_13054(void) {
}

void fn_3_13058(void) {
}

void fn_3_1305C(void) {
}

void fn_3_13060(void) {
}

void fn_3_13064(void) {
}

void fn_3_13068(void) {
}

void fn_3_1306C(void) {
}

void fn_3_13070(void) {
}

void fn_3_13074(void) {
}

void fn_3_13078(void) {
}

