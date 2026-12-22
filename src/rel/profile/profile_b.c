/* Built with -fp_contract off (TU-wide build setting, MWCC's default; SMB1's game code from the same engine builds this way).
 * Retail has no fused multiply-add anywhere in this file, though it computes a + b * c throughout. */
#include "game/machine_parameters.h"
#include "types.h"
#include "game/render_view.h"
#include "game/light.h"
#include "rel/main_rel/bitmap_api.h"
#include "dol/gxutil.h"
#include "dol/mathutil.h"
#include "msl/string.h"
#include "rel/main_rel/machine_display.h"
#include "version.h"
#include "font.h"
#include "font_color.h"
#include "rel/main_rel/car_name.h"
#include "rel/main_rel/selection_text.h"
#include "rel/profile/profile_state.h"
#include "rel/profile/profile_shared.h"


typedef struct {
    f32 x, y, z;
} ProfileVec;

extern RenderView lbl_16_bss_154[2];
extern ProfileMachineText *lbl_16_bss_A8[41];
extern ProfileMachine lbl_16_bss_220[41];
extern s16 lbl_16_bss_B060[41];
extern s16 lbl_16_bss_B0B2;
extern s16 lbl_16_bss_860B8[4];
extern ProfileBiographyBuffer lbl_16_bss_B0B8;
extern ProfileRect lbl_16_bss_860C0;


#include "game/name_tables.h"

extern s32 lbl_1_data_416B8[][3];
#include "game/game_main.h"
#include "mathutil_data.h"

extern s8 fn_1_A5DC4(void);
extern u16 fn_1_A5DB0(void);
/* Old-style declaration: profile_draw_title_bar leaves out the image argument. r3 still holds the image there, and only
 * a call without the argument gives retail's register order. A host build passes the image. */
extern u16 fn_1_486C4();
#ifdef __MWERKS__
#define TITLE_BAR_HEIGHT() fn_1_486C4()
#else
#define TITLE_BAR_HEIGHT() fn_1_486C4(IMAGE_TITLE_BAR)
#endif
extern void fn_1_50164(FontDrawPacket *, f32, f32, f32, f32);
extern void fn_1_50190(FontDrawPacket *, f32, f32, f32, f32, f32, f32);
#if VERSION == VERSION_PAL
extern void fn_1_4CF3C(f32, const char *, ...); /* prints text squeezed into a width */
#endif
extern void fn_1_51564(u16, u16, u16, u16, u16, u16);
extern void fn_1_5158C(FontDrawPacket *, u32, s16, s16);
extern void fn_1_52250(void);
extern s16 fn_1_12C930(s16);
extern s16 fn_1_12CB04(s16);
extern f32 lbl_8006D188(s32);
extern s16 fn_1_F7B80(void);
extern s32 fn_1_F7BE4(s16);
extern s32 fn_1_FA1A8(u32);
extern void fn_1_133DBC(void *);
extern void fn_1_134AD4(void);
extern void fn_1_138120(void *);
extern void fn_1_13ABA8(u32);
extern void fn_1_870BC(void *, u32, void *, u32, u32, f32);
extern u32 fn_1_8E728(void *, u32);
extern void fn_1_9250C(void *);
extern void CalcSingleLight(void *);
extern u32 mathutil_mtxA_rotate_x(u32);
extern u32 mathutil_mtxA_rotate_y(u32);
extern void fn_8006F038(void *, void *, s16);
extern void fn_16_2528(void);

/* wording of a string literal in the USA and the Japanese release */
#define TEXT(usa, jpn) VERSION_SELECT(usa, usa, jpn)

/* Profile screen captions: one row per caption, one column per language (English, German, French, Spanish, Italian,
 * Japanese; only the PAL release has the middle four). */
char *lbl_16_data_82F28[17][6] = {
#if VERSION == VERSION_PAL
    { "NO.", "NR.", "N.b", "N.b", "NUMERO", "NO." },
    { "NAME", "NAME", "Nom", "Nombre", "NOME", "NAME" },
    { "CHARACTER LIST", "PILOTENLISTE", "LISTE DES PERSONNAGES",
      "LISTA DE PERSONAJES", "LISTA PERSONAGGI",
      "CHARACTER LIST" },
    { "Select a Pilot to View. ", "W\344hle einen Piloten!", "S\351lectionnez un pilote.",
      "Selecciona un piloto.", "Seleziona un pilota da osservare.",
      "\214\251\202\275\202\242\203p\203C\203\215\203b\203g\202\360\221I\202\361\202\305\202\255\202\276\202\263\202\242\201B" },
    { "PILOT DATA", "PILOTEN-DATEN", "INFORMATIONS", "DATOS DEL PILOTO", "DATI PILOTA", "PILOT DATA" },
    { "MACHINE", "GLEITER", "MACHINE", "NAVE", "VETTURA", "MACHINE" },
    { "Machine Introductions", "Gleiterbeschreibung", "Voir la machine",
      "Detalles de la nave", "Presentazione vettura",
      "\203}\203V\203\223\217\320\211\356" },
    { "View Movie", "Film anschauen", "Voir la vid\351o",
      "Ver pel\355cula", "Guarda filmato",
      "\203\200\201[\203r\201[\202\360\214\251\202\351" },
    { "Rotation", "Drehen", "Pivoter", "Girar", "Ruota", "\211\361\223]" },
    { "Zoom", "Zoom", "Zoom", "Zoom", "Zoom", "\203Y\201[\203\200" },
    { "Back", "Zu\374ck", "Retour", "Volver", "Indietro", "\226\337\202\351" },
    { "Made By", "Hersteller", "Constructeur", "Fabricante", "Produttore", "\220\273\215\354" },
    { "Engine", "Antrieb", "Moteur", "Motor", "Motore", "\203G\203\223\203W\203\223" },
    { "Weight", "Gewicht", "Poids", "Peso", "Peso", "\221\215\217d\227\312" },
    { "Body Strength", "Panzerung", "Carrosserie", "Carrocer\355a", "Scocca", "\203{\203f\203B\220\253\224\\" },
    { "Boost Strength", "Turbo", "Boost", "Potencia", "Turbo", "\203u\201[\203X\203g\220\253\224\\" },
    { "Grip Strength", "Haftung", "Tenue de route", "Agarre", "Tenuta", "\203O\203\212\203b\203v\220\253\224\\" },
#else
    { "NO.", "", "", "", "", "NO." },
    { "NAME", "", "", "", "", "NAME" },
    { "CHARACTER LIST", "", "", "", "", "CHARACTER LIST" },
    { TEXT("Select a Pilot to View. ", "Choose a Pilot to View"), "", "", "", "",
      "\214\251\202\275\202\242\203p\203C\203\215\203b\203g\202\360\221I\202\361\202\305\202\255\202\276\202\263\202\242\201B" },
    { "PILOT DATA", "", "", "", "", "PILOT DATA" },
    { "MACHINE", "", "", "", "", "MACHINE" },
    { "Machine Introductions", "", "", "", "", "\203}\203V\203\223\217\320\211\356" },
    { "View Movie", "", "", "", "", "\203\200\201[\203r\201[\202\360\214\251\202\351" },
    { "Rotation", "", "", "", "", "\211\361\223]" },
    { "Zoom", "", "", "", "", "\203Y\201[\203\200" },
    { "Back", "", "", "", "", "\226\337\202\351" },
    { TEXT("Made By", "Made In"), "", "", "", "", "\220\273\215\354" },
    { "Engine", "", "", "", "", "\203G\203\223\203W\203\223" },
    { "Weight", "", "", "", "", "\221\215\217d\227\312" },
    { "Body Strength", "", "", "", "", "\203{\203f\203B\220\253\224\\" },
    { "Boost Strength", "", "", "", "", "\203u\201[\203X\203g\220\253\224\\" },
    { "Grip Strength", "", "", "", "", "\203O\203\212\203b\203v\220\253\224\\" },
#endif
};

/* Portrait image ids per pilot: one per costume. */
u32 lbl_16_data_830C0[44][4] = {
    { 0x6500, 0x6501, 0x6502, 0x6503 }, { 0x6D00, 0x6D01, 0x6D02, 0x6D03 }, { 0x8000, 0x8001, 0x8002, 0x8003 },
    { 0x5800, 0x5801, 0x5802, 0x5803 }, { 0x6900, 0x6901, 0x6902, 0x6903 }, { 0x7500, 0x7501, 0x7502, 0x7503 },
    { 0x6400, 0x6401, 0x6402, 0x6403 }, { 0x7400, 0x7401, 0x7402, 0x7403 }, { 0x6300, 0x6301, 0x6302, 0x6303 },
    { 0x6C00, 0x6C01, 0x6C02, 0x6C03 }, { 0x5A00, 0x5A01, 0x5A02, 0x5A03 }, { 0x6E00, 0x6E01, 0x6E02, 0x6E03 },
    { 0x8200, 0x8201, 0x8202, 0x8203 }, { 0x6B00, 0x6B01, 0x6B02, 0x6B03 }, { 0x7900, 0x7901, 0x7902, 0x7903 },
    { 0x6800, 0x6801, 0x6802, 0x6803 }, { 0x6A00, 0x6A01, 0x6A02, 0x6A03 }, { 0x5900, 0x5901, 0x5902, 0x5903 },
    { 0x6F00, 0x6F01, 0x6F02, 0x6F03 }, { 0x5700, 0x5701, 0x5702, 0x5703 }, { 0x7200, 0x7201, 0x7202, 0x7203 },
    { 0x7E00, 0x7E01, 0x7E02, 0x7E03 }, { 0x7300, 0x7301, 0x7302, 0x7303 }, { 0x7100, 0x7101, 0x7102, 0x7103 },
    { 0x5B00, 0x5B01, 0x5B02, 0x5B03 }, { 0x8100, 0x8101, 0x8102, 0x8103 }, { 0x6200, 0x6201, 0x6202, 0x6203 },
    { 0x7A00, 0x7A01, 0x7A02, 0x7A03 }, { 0x5D00, 0x5D01, 0x5D02, 0x5D03 }, { 0x7C00, 0x7C01, 0x7C02, 0x7C03 },
    { 0x5C00, 0x5C01, 0x5C02, 0x5C03 }, { 0x6100, 0x6101, 0x6102, 0x6103 }, { 0x6000, 0x6001, 0x6002, 0x6003 },
    { 0x5E00, 0x5E01, 0x5E02, 0x5E03 }, { 0x7F00, 0x7F01, 0x7F02, 0x7F03 }, { 0x5F00, 0x5F01, 0x5F02, 0x5F03 },
    { 0x7700, 0x7701, 0x7702, 0x7703 }, { 0x7000, 0x7001, 0x7002, 0x7003 }, { 0x7600, 0x7601, 0x7602, 0x7603 },
    { 0x7800, 0x7801, 0x7802, 0x7803 }, { 0x7D00, 0x7D01, 0x7D02, 0x7D03 }, { 0x6700, 0x6701, 0x6702, 0x6703 },
    { 0x7B00, 0x7B01, 0x7B02, 0x7B03 }, { 0x6600, 0x6601, 0x6602, 0x6603 },
};

/* Machine emblem image ids per pilot. */
u32 lbl_16_data_83380[41] = {
    0x4A00, 0x5400, 0x3800, 0x3E00, 0x3700, 0x5500, 0x3000, 0x3500, 0x3A00, 0x4000, 0x4400,
    0x5000, 0x3300, 0x2E00, 0x3100, 0x4F00, 0x3900, 0x3D00, 0x4C00, 0x3F00, 0x4800, 0x5200,
    0x4500, 0x5300, 0x3C00, 0x5600, 0x4300, 0x4200, 0x3200, 0x2F00, 0x3400, 0x3600, 0x4D00,
    0x4600, 0x4100, 0x5100, 0x4E00, 0x4700, 0x3B00, 0x4B00, 0x4900,
};

/* The shared window images are numbered differently in the Japanese release. */
#define IMAGE_TITLE_BAR VERSION_SELECT(0x9305, 0x9305, 0x9304)
#define IMAGE_PANEL VERSION_SELECT(0x9306, 0x9306, 0x9305)
#define IMAGE_SCROLL_ARROWS VERSION_SELECT(0x9300, 0x9300, 0x9306)

#define CLAMP01(v) ((v) < 0.0f ? 0.0f : ((v) > 1.0f ? 1.0f : (v)))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

static inline char *profile_caption(char **row, s32 language) {
    return row[language];
}

static inline char *profile_car_name(char **table, s16 car) {
    return table[fn_1_12C930(car)];
}

void profile_draw_title_bar(s16 car) {
    s16 shift = 0;
    s16 extra = 0;
    FontDrawPacket packet;
    s32 x;

    if (fn_1_A5DC4()) {
        shift = 94;
        extra = 110;
    }
    packet = lbl_1_rodata_26F8;
    packet.image = IMAGE_TITLE_BAR;
    packet.x = -extra;
    packet.y = 20.0f;
    packet.z = 10.0f;
    packet.alpha = 0.6f;
    fn_1_51678(&packet, packet.image, 0, 0, 8, TITLE_BAR_HEIGHT());
    packet.scale_x *= (456.0f + extra * 2) / 8.0f;
    fn_1_4F734(&packet);
    packet = lbl_1_rodata_26F8;
    packet.image = IMAGE_TITLE_BAR;
    packet.x = extra + 456;
    packet.y = 20.0f;
    packet.z = 10.0f;
    packet.alpha = 0.6f;
    fn_1_51678(&packet, packet.image, 8, 0, 24, TITLE_BAR_HEIGHT());
    fn_1_4F734(&packet);
    packet = lbl_1_rodata_26F8;
    packet.image = IMAGE_TITLE_BAR;
    packet.x = extra + 480;
    packet.y = 20.0f;
    packet.z = 10.0f;
    packet.alpha = 0.6f;
    fn_1_51678(&packet, packet.image, 32, 0, 8, TITLE_BAR_HEIGHT());
    packet.scale_x *= 20.0f;
    fn_1_4F734(&packet);

    fn_1_49410();
    fn_1_494DC(5);
    fn_1_495B0(0x80000000);
    fn_1_49738((FontVertexCallback)fn_1_52250);
    fn_1_49748(5.0f);
    fn_1_4955C(1.4444444f, 1.4444444f);
    fn_1_4962C();
    fn_1_495A0(1.0f);
    fn_1_496FC(24 - shift, 46.0f);
#if VERSION != VERSION_JPN
    if (lbl_1_bss_8B614.unk_A != 5) {
        fn_1_496FC(24 - shift, 52.0f);
    }
    if (car == 9) {
        fn_1_49644();
    }
#endif
    fn_1_4AE0C(lbl_1_data_212A8[fn_1_12C930(car)]);
    if (lbl_1_bss_8B614.unk_A == 5) {
        fn_1_49410();
        fn_1_495B0(0x80000000);
        fn_1_4965C(2);
        fn_1_4955C(0.5f, 0.5f);
        fn_1_495A0(1.0f);
        fn_1_496FC(24 - shift, 71.0f);
        fn_1_4AE0C(profile_car_name(lbl_1_data_21078, car));
    }

    fn_1_49410();
    fn_1_494DC(5);
    fn_1_495B0(0x80000000);
    fn_1_49738((FontVertexCallback)fn_1_52250);
    fn_1_49748(5.0f);
    fn_1_4955C(1.0f, 1.0f);
    fn_1_4962C();
#if VERSION == VERSION_PAL
    fn_1_49644();
#endif
    fn_1_495A0(1.0f);
    fn_1_4954C(5.0f);
    fn_1_496FC(shift + 616, 22.0f);
    {
        FontColor color = { 0xFF, 0xFF, 0x00, 0x00 };
        fn_1_49514(&color);
    }
    fn_1_495C8(2);
#if VERSION == VERSION_PAL
    fn_1_4CF3C(133.0f, "%s%02d", lbl_16_data_82F28[0][lbl_1_bss_8B614.unk_A], car == 30 ? 0 : (car > 30 ? car : car + 1));
#else
    fn_1_4AE0C("%s%02d", lbl_16_data_82F28[0][lbl_1_bss_8B614.unk_A], car == 30 ? 0 : (car > 30 ? car : car + 1));
#endif

    fn_1_49410();
    fn_1_495B0(0x80000000);
    fn_1_4965C(2);
    fn_1_4955C(0.5f, 0.5f);
    fn_1_495FC();
    fn_1_495A0(1.0f);
    fn_1_4954C(5.0f);
    x = shift + 624;
    fn_1_496FC(x, 98.0f);
    fn_1_495C8(2);
    switch (lbl_1_bss_8B614.unk_A) {
    case 5:
        fn_1_4AE0C(profile_car_name(lbl_1_data_21078, car));
        fn_1_496FC(x - fn_1_4B068(profile_car_name(lbl_1_data_21078, car)), 93.388237f);
        break;
#if VERSION == VERSION_JPN
    default:
        fn_1_4AE0C(profile_car_name(lbl_1_data_212A8, car));
        fn_1_496FC(x - fn_1_4B068(profile_car_name(lbl_1_data_21078, car)), 93.388237f);
#else
    case 0:
    default:
        fn_1_4AE0C(profile_car_name(lbl_1_data_212A8, car));
        fn_1_496FC(x - fn_1_4B068(profile_car_name(lbl_1_data_212A8, car)), 93.388237f);
#endif
        break;
    }
    fn_1_4955C(0.76862746f, 0.76862746f);
    fn_1_4A0D8("\201\364");
}

void profile_draw_selection_footer(s16 index) {
    FontDrawPacket packet;
    f32 alpha;
    f32 ratio;
    f32 t0;
    f32 t1;
    s16 width;

    if (lbl_1_bss_8B614.unk_4C & 0x80000000) {
        ratio = lbl_1_bss_8B614.unk_52 / (lbl_1_bss_8B614.unk_54 / 2.0f);
        t0 = CLAMP01(ratio);
        ratio = (lbl_1_bss_8B614.unk_52 - lbl_1_bss_8B614.unk_54 / 2.0f) / (lbl_1_bss_8B614.unk_54 / 2.0f);
        t1 = CLAMP01(ratio);
        if (lbl_1_bss_8B614.unk_4C & 0x10000000) {
            alpha = t1;
            width = (32.0f + 28.0f * t0);
        } else if (lbl_1_bss_8B614.unk_4C & 0x08000000) {
            width = (32.0f + 28.0f * (1.0f - t1));
            alpha = 1.0f - t0;
        } else {
            alpha = 1.0f;
            width = 60;
        }
    } else {
        width = 60;
        alpha = 1.0f;
    }

    packet = lbl_1_rodata_26F8;
    packet.image = IMAGE_PANEL;
    packet.x = 69.0f;
    packet.y = 338.0f;
    packet.z = 10.0f;
    packet.alpha = 0.6f;
    fn_1_50190(&packet, 504.0f, width, 5.0f, 5.0f, 24.0f, 8.0f);

    fn_1_49410();
    fn_1_494DC(5);
    fn_1_495B0(0x80000000);
    fn_1_49738((FontVertexCallback)fn_1_52250);
    fn_1_49748(5.0f);
    fn_1_4955C(0.7777778f, 0.7777778f);
    fn_1_4962C();
#if VERSION == VERSION_PAL
    fn_1_49644();
#endif
    {
        FontColor color = { 0xFF, 0xFF, 0x00, 0x00 };
        fn_1_49514(&color);
    }
    fn_1_496FC(79.0f, 343.0f);
    fn_1_4954C(5.0f);
#if VERSION == VERSION_PAL
    fn_1_4CF3C(65.0f, lbl_16_data_82F28[0][lbl_1_bss_8B614.unk_A]);
    fn_1_496FC(155.0f, 343.0f);
    fn_1_4962C();
    fn_1_4CF3C(255.0f, lbl_16_data_82F28[1][lbl_1_bss_8B614.unk_A]);
#else
    fn_1_4AE0C(lbl_16_data_82F28[0][lbl_1_bss_8B614.unk_A]);
    fn_1_496FC(155.0f, 343.0f);
    fn_1_4AE0C(lbl_16_data_82F28[1][lbl_1_bss_8B614.unk_A]);
#endif

    fn_1_49410();
    fn_1_494DC(5);
    fn_1_495B0(0x80000000);
    fn_1_49738((FontVertexCallback)fn_1_52250);
    fn_1_49748(5.0f);
    fn_1_4955C(1.4444444f, 1.4444444f);
    fn_1_4962C();
    fn_1_495A0(alpha);
    fn_1_496FC(79.0f, 365.0f);
    fn_1_4AE0C("%02d", (index == 30) ? 0 : ((index > 30) ? index : index + 1));
    fn_1_496FC(155.0f, 365.0f);
#if VERSION != VERSION_JPN
    if (index == 9) {
        fn_1_49644();
    }
#endif
    fn_1_4AE0C(lbl_1_data_212A8[fn_1_12C930(index)]);
}

void profile_draw_machine_emblem_panel(s16 index, s16 x, s16 y) {
    FontDrawPacket packet;
    char name[64];
    f32 alpha;
    f32 ratio;
    f32 t0;
    f32 t1;
    s16 width;

    if (lbl_1_bss_8B614.unk_4C & 0x80000000) {
        ratio = lbl_1_bss_8B614.unk_52 / (lbl_1_bss_8B614.unk_54 / 2.0f);
        t0 = CLAMP01(ratio);
        ratio = (lbl_1_bss_8B614.unk_52 - lbl_1_bss_8B614.unk_54 / 2.0f) / (lbl_1_bss_8B614.unk_54 / 2.0f);
        t1 = CLAMP01(ratio);
        if (lbl_1_bss_8B614.unk_4C & 0x10000000) {
            alpha = t1;
            width = (32.0f + 44.0f * t0);
        } else if (lbl_1_bss_8B614.unk_4C & 0x08000000) {
            width = (32.0f + 44.0f * (1.0f - t1));
            alpha = 1.0f - t0;
        } else {
            alpha = 1.0f;
            width = 76;
        }
    } else {
        width = 76;
        alpha = 1.0f;
    }

    packet = lbl_1_rodata_26F8;
    packet.image = IMAGE_PANEL;
    packet.x = x;
    packet.y = y;
    packet.z = 1.0f;
    packet.alpha = 0.6f;
    fn_1_50190(&packet, 248.0f, width, 5.0f, 5.0f, 24.0f, 8.0f);

    fn_1_49410();
    fn_1_494DC(5);
    fn_1_495B0(0x80000000);
    fn_1_49738((FontVertexCallback)fn_1_52250);
    fn_1_49748(5.0f);
    fn_1_4955C(0.7777778f, 0.7777778f);
    fn_1_4962C();
    fn_1_495A0(1.0f);
    fn_1_496FC(x + 10, y + 5);
    {
        FontColor color = { 0xFF, 0xFF, 0x00, 0x00 };
        fn_1_49514(&color);
    }
    fn_1_4954C(0.5f);
    fn_1_4AE0C(lbl_16_data_82F28[5][lbl_1_bss_8B614.unk_A]);

    packet = lbl_1_rodata_26F8;
    packet.image = lbl_16_data_83380[index];
    packet.x = x + 124;
    packet.y = y + 41;
#if VERSION != VERSION_JPN
    if (lbl_1_bss_8B614.unk_A != 5) {
        packet.y += 6.0f;
    }
#endif
    packet.z = 0.5f;
    packet.alpha = alpha;
    packet.flags = 10;
    fn_1_4F734(&packet);

    if (lbl_1_bss_8B614.unk_A == 5) {
        fn_1_49410();
        fn_1_495B0(0x80000000);
        fn_1_4965C(2);
        fn_1_4955C(0.5f, 0.5f);
        fn_1_495C8(9);
        fn_1_496FC(x + 124, y + 64);
        fn_1_495A0(alpha);
        fn_1_4954C(0.5f);
        fn_1_4AE0C(fn_1_7F49C(index, lbl_1_bss_8B614.unk_A, name));
    }
}

void profile_draw_pilot_bio_panel(s16 pilot) {
    FontDrawPacket packet;
    f32 alpha;
    f32 offset;
    f32 progress;
    s16 shift;
    s16 height;
    f32 half;
    f32 t;
    f32 pulse;

    offset = lbl_1_bss_8B614.unk_E * -22;
    shift = 0;
    if (fn_1_A5DC4()) {
        shift = 94;
    }
    t = fn_1_A5DB0() / 480.0f;
    lbl_16_bss_860C0.width = 520;
    lbl_16_bss_860C0.y = 142.0f * t;
    lbl_16_bss_860C0.x = 0;
    lbl_16_bss_860C0.height = VERSION_SELECT(206, 206, 198);
    if ((lbl_1_bss_8B614.unk_4C & 0x80000000) && (lbl_1_bss_8B614.unk_4C & 0x02000000)) {
        progress = CLAMP01((f32)lbl_1_bss_8B614.unk_52 / lbl_1_bss_8B614.unk_54);
        if (lbl_1_bss_8B614.unk_54 > 0) {
            offset = ((lbl_1_bss_8B614.unk_E - 1) * -22) - 22.0f * progress;
        } else {
            offset = 22.0f * progress + ((lbl_1_bss_8B614.unk_E + 1) * -22);
        }
    } else {
        progress = 1.0f;
    }
    if (lbl_1_bss_8B614.unk_4C & 0x80000000) {
        if (lbl_1_bss_8B614.unk_4C & 0x10000000) {
            t = CLAMP01(lbl_1_bss_8B614.unk_52 / (lbl_1_bss_8B614.unk_54 / 2.0f));
            half = lbl_1_bss_8B614.unk_54 / 2.0f;
            height = 32.0f + 236.0f * t;
            alpha = CLAMP01((lbl_1_bss_8B614.unk_52 - half) / half);
        } else if (lbl_1_bss_8B614.unk_4C & 0x08000000) {
            half = lbl_1_bss_8B614.unk_54 / 2.0f;
            t = CLAMP01((lbl_1_bss_8B614.unk_52 - half) / half);
            height = 32.0f + 236.0f * (1.0f - t);
            alpha = 1.0f - CLAMP01(lbl_1_bss_8B614.unk_52 / half);
        } else {
            alpha = 1.0f;
            height = 268;
        }
    } else {
        height = 268;
        alpha = 1.0f;
    }
    packet = lbl_1_rodata_26F8;
    packet.image = IMAGE_PANEL;
    packet.x = 24 - shift;
    packet.y = 102.0f;
    packet.z = 1.0f;
    packet.alpha = 0.6f;
    fn_1_50190(&packet, 248.0f, height, 5.0f, 5.0f, 24.0f, 8.0f);
    fn_1_49410();
    fn_1_494DC(5);
    fn_1_495B0(0x80000000);
    fn_1_49738((FontVertexCallback)fn_1_52250);
    fn_1_49748(5.0f);
    fn_1_4955C(0.7777778f, 0.7777778f);
    fn_1_4962C();
    fn_1_495A0(1.0f);
    fn_1_496FC(34 - shift, 107.0f);
    {
        FontColor color = { 0xFF, 0xFF, 0x00, 0x00 };
        fn_1_49514(&color);
    }
    fn_1_4954C(0.5f);
#if VERSION == VERSION_PAL
    fn_1_4CF3C(225.0f, lbl_16_data_82F28[4][lbl_1_bss_8B614.unk_A]);
#else
    fn_1_4AE0C(lbl_16_data_82F28[4][lbl_1_bss_8B614.unk_A]);
#endif
    fn_1_49410();
    fn_1_495B0(0x80000000);
    fn_1_4965C(2);
    fn_1_4955C(0.625f, 0.625f);
#if VERSION == VERSION_PAL
    switch (lbl_1_bss_8B614.unk_A) {
    case 5:
        break;
    case 0:
    default:
        fn_1_49590(0.5f);
        break;
    }
#elif VERSION != VERSION_JPN
    switch (lbl_1_bss_8B614.unk_A) {
    case 0:
        fn_1_49590(0.5f);
        break;
    case 5:
    default:
        break;
    }
#endif
    fn_1_496FC(34 - shift, 141.0f + offset);
    fn_1_495A0(alpha);
    fn_1_4954C(0.5f);
    fn_1_49738((FontVertexCallback)fn_16_2528);
    fn_1_4966C(0.0f, 7.0f);
    fn_1_4A0D8(lbl_16_bss_B0B8.biographies[pilot][lbl_1_bss_8B614.unk_A]);
    if (lbl_1_bss_8B614.unk_E != 0) {
        pulse = lbl_8006D188(182.04445f * (180.0f * progress));
        if (lbl_1_bss_8B614.unk_54 > 0) {
            pulse = 0.0f;
        }
        packet = lbl_1_rodata_26F8;
        packet.image = IMAGE_SCROLL_ARROWS;
        packet.x = 144 - shift;
        packet.y = 134.0f;
        packet.z = 0.1f;
        packet.alpha = CLAMP01(alpha - 0.5f * pulse);
        packet.flags = 10;
        packet.scale_x *= 0.7529412f + 0.3f * pulse;
        packet.scale_y *= 0.7529412f + 0.3f * pulse;
        fn_1_51678(&packet, packet.image, 0, 0, 20, fn_1_486C4(packet.image));
        fn_1_4F734(&packet);
    }
    if (lbl_16_bss_860B8[0] - 10 - lbl_1_bss_8B614.unk_E > 0) {
        pulse = lbl_8006D188(182.04445f * (180.0f * progress));
        if (lbl_1_bss_8B614.unk_54 < 0) {
            pulse = 0.0f;
        }
        packet = lbl_1_rodata_26F8;
        packet.image = IMAGE_SCROLL_ARROWS;
        packet.x = 144 - shift;
        packet.y = 360.0f;
        packet.z = 0.1f;
        packet.alpha = CLAMP01(alpha - 0.5f * pulse);
        packet.flags = 10;
        packet.scale_x *= 0.7529412f + 0.3f * pulse;
        packet.scale_y *= 0.7529412f + 0.3f * pulse;
        fn_1_51678(&packet, packet.image, 20, 0, 20, fn_1_486C4(packet.image));
        fn_1_4F734(&packet);
    }
}

#define LABEL(row) profile_caption(lbl_16_data_82F28[row], lbl_1_bss_8B614.unk_A)

/* a part letter of .data 0x416B8 (1 A to 5 E) as the odd grade fn_1_14EE00 prints; any other value keeps the
 * previous grade */
#define SET_GRADE(letter)  \
    switch (letter) {      \
    case 0:                \
        grade = 1;         \
        break;             \
    case 1:                \
        grade = 1;         \
        break;             \
    case 2:                \
        grade = 3;         \
        break;             \
    case 3:                \
        grade = 5;         \
        break;             \
    case 4:                \
        grade = 7;         \
        break;             \
    case 5:                \
        grade = 9;         \
        break;             \
    }

#define SPEC_TEXT_HEIGHT VERSION_SELECT(75.0f, (height - 17.0f), 74.0f)

#if VERSION == VERSION_JPN
void profile_draw_machine_specs_panel(s16 machine)
#else
void profile_draw_machine_specs_panel(s16 machine, s16 x, s16 y)
#endif
{
#if VERSION != VERSION_JPN
    f32 top;
#endif
    FontDrawPacket packet;
#if VERSION != VERSION_JPN
    f32 labelWidth;
#endif
    f32 valueWidth;
    f32 width;
    f32 left;
    f32 alpha;
    char buffer[32];
#if VERSION != VERSION_JPN
    f32 innerLeft;
    f32 innerTop;
#endif
    f32 t;
    f32 half;
    f32 height;
    s16 grade;
    s16 shift;
    s32 h;

#if VERSION != VERSION_JPN
    shift = 0;
    fn_1_49410();
    fn_1_495B0(0x80000000);
    fn_1_4965C(2);
    fn_1_4955C(0.5f, 0.5f);
    labelWidth = MAX(fn_1_4B068(LABEL(11)), fn_1_4B068(LABEL(12)));
    labelWidth = MAX(labelWidth, fn_1_4B068(LABEL(13)));
    labelWidth = MAX(labelWidth, fn_1_4B068(LABEL(14)));
    labelWidth = MAX(labelWidth, fn_1_4B068(LABEL(15)));
    labelWidth = MAX(labelWidth, fn_1_4B068(LABEL(16)));
#endif
    valueWidth = MAX(fn_1_4B068(lbl_16_bss_A8[machine]->maker[lbl_1_bss_8B614.unk_A]),
                     fn_1_4B068(lbl_16_bss_A8[machine]->engine[lbl_1_bss_8B614.unk_A]));
#if VERSION == VERSION_JPN
    shift = 0;
#else
    valueWidth = MAX(valueWidth, fn_1_4B068("1000kg"));
#endif
    if (fn_1_A5DC4()) {
        shift = 94;
    }
#if VERSION == VERSION_JPN
    width = 110.0f + valueWidth;
    height = 91.0f;
#else
    width = 10.0f + (10.0f + (19.0f + (labelWidth + valueWidth)));
    height = 92.0f;
#endif
#if VERSION == VERSION_PAL
    /* this maker's name takes two lines in German and Spanish */
    if (machine == 36 && (lbl_1_bss_8B614.unk_A == 1 || lbl_1_bss_8B614.unk_A == 3)) {
        height += 12.0f;
    }
#endif
    if (lbl_1_bss_8B614.unk_4C & 0x80000000) {
        if (lbl_1_bss_8B614.unk_4C & 0x10000000) {
            t = CLAMP01(lbl_1_bss_8B614.unk_52 / (lbl_1_bss_8B614.unk_54 / 2.0f));
            half = lbl_1_bss_8B614.unk_54 / 2.0f;
            h = 17.0f + SPEC_TEXT_HEIGHT * t;
            alpha = CLAMP01((lbl_1_bss_8B614.unk_52 - half) / half);
        } else if (lbl_1_bss_8B614.unk_4C & 0x08000000) {
            half = lbl_1_bss_8B614.unk_54 / 2.0f;
            t = CLAMP01((lbl_1_bss_8B614.unk_52 - half) / half);
            h = 17.0f + SPEC_TEXT_HEIGHT * (1.0f - t);
            alpha = 1.0f - CLAMP01(lbl_1_bss_8B614.unk_52 / half);
        } else {
            h = height;
            alpha = 1.0f;
        }
    } else {
        h = height;
        alpha = 1.0f;
    }
    packet = lbl_1_rodata_26F8;
    packet.image = 12;
#if VERSION == VERSION_JPN
    left = 616.0f - width;
    packet.x = left + shift;
    packet.y = 365.0f;
#else
    packet.x = shift + (left = x - width);
    packet.y = top = y - height;
#endif
    packet.z = 10.0f;
    fn_1_50164(&packet, width, (s16)h, 8.0f, 8.0f);
#if VERSION == VERSION_JPN
    fn_1_49410();
    fn_1_495B0(0x80000000);
    fn_1_4965C(2);
    fn_1_4955C(0.5f, 0.5f);
    fn_1_495A0(alpha);
    left = 10.0f + left;
    fn_1_496FC(left + shift, 375.0f);
    fn_1_4AE0C("%s\n", lbl_16_data_82F28[11][lbl_1_bss_8B614.unk_A]);
    fn_1_4AE0C("%s\n", lbl_16_data_82F28[12][lbl_1_bss_8B614.unk_A]);
    fn_1_4AE0C("%s\n", lbl_16_data_82F28[13][lbl_1_bss_8B614.unk_A]);
    fn_1_4AE0C("%s\n", lbl_16_data_82F28[14][lbl_1_bss_8B614.unk_A]);
    fn_1_4AE0C("%s\n", lbl_16_data_82F28[15][lbl_1_bss_8B614.unk_A]);
    fn_1_4AE0C("%s\n", lbl_16_data_82F28[16][lbl_1_bss_8B614.unk_A]);
    fn_1_496FC(90.0f + left + shift, 375.0f);
#else
    fn_1_495A0(alpha);
    innerTop = 10.0f + top;
    innerLeft = 10.0f + left;
    fn_1_496FC(shift + innerLeft, innerTop);
#if VERSION == VERSION_PAL
    if (machine == 36 && (lbl_1_bss_8B614.unk_A == 1 || lbl_1_bss_8B614.unk_A == 3)) {
        fn_1_4AE0C("%s\n\n", LABEL(11));
    } else {
        fn_1_4AE0C("%s\n", LABEL(11));
    }
#else
    fn_1_4AE0C("%s\n", LABEL(11));
#endif
    fn_1_4AE0C("%s\n", LABEL(12));
    fn_1_4AE0C("%s\n", LABEL(13));
    fn_1_4AE0C("%s\n", LABEL(14));
    fn_1_4AE0C("%s\n", LABEL(15));
    fn_1_4AE0C("%s\n", LABEL(16));
    fn_1_496FC(shift + (19.0f + (labelWidth + innerLeft)), innerTop);
#endif
    fn_1_4AE0C("%s\n", lbl_16_bss_A8[machine]->maker[lbl_1_bss_8B614.unk_A]);
    fn_1_4AE0C("%s\n", lbl_16_bss_A8[machine]->engine[lbl_1_bss_8B614.unk_A]);
    fn_1_4AE0C("%4dkg\n", (s16)lbl_1_data_28060.entries[machine].weight);
    {
        FontColor color = { 0xFF, 0xFF, 0x00, 0x00 };
        fn_1_49514(&color);
    }
    SET_GRADE(lbl_1_data_416B8[machine][0]);
    fn_1_4AE0C("%s\n", fn_1_14EE00(grade, buffer, lbl_1_bss_8B614.unk_A));
    SET_GRADE(lbl_1_data_416B8[machine][1]);
    fn_1_4AE0C("%s\n", fn_1_14EE00(grade, buffer, lbl_1_bss_8B614.unk_A));
    SET_GRADE(lbl_1_data_416B8[machine][2]);
    fn_1_4AE0C("%s\n", fn_1_14EE00(grade, buffer, lbl_1_bss_8B614.unk_A));
}

static inline f32 profile_float(s16 value) {
    return value;
}

static inline s32 profile_pilot_number(s16 pilot) {
    return pilot == 30 ? 0 : (pilot > 30 ? pilot : pilot + 1);
}

static inline void profile_digit(FontDrawPacket *packet, u32 image, s32 number, int tens) {
    s16 digit = tens ? number / 10 : number % 10;
    fn_1_5158C(packet, image, digit % 10, digit / 10);
}

void profile_draw_pilot_card(s16 pilot, s32 x, s32 y, s32 z, f32 alpha, f32 scale, f32 portraitScale) {
    s32 number;
    s16 i;
    f32 top;
    f32 ratio;
    char buffer[64];
    FontDrawPacket packet;

    packet = lbl_1_rodata_26F8;
    packet.image = 0x8919;
    packet.x = (s16)x;
    packet.y = (s16)y;
    packet.z = (s16)z;
    packet.alpha = alpha;
    packet.flags = 0x0400000F;
    packet.vertex_callback = (FontVertexCallback)fn_16_2528;
    packet.color = (GXColor){ 0x00, 0xFF, 0xFF, 0x00 };
    packet.scale_x *= scale;
    packet.scale_y *= scale;
    fn_1_4F734(&packet);
    packet = lbl_1_rodata_26F8;
    packet.image = 0x8919;
    packet.x = (s16)x;
    packet.y = (s16)y;
    packet.z = (s16)z;
    packet.alpha = alpha;
    packet.flags = 0x0408000D;
    packet.vertex_callback = (FontVertexCallback)fn_16_2528;
    packet.color = (GXColor){ 0x00, 0xFF, 0xFF, 0x00 };
    packet.scale_x *= scale;
    packet.scale_y *= scale;
    fn_1_4F734(&packet);
    packet = lbl_1_rodata_26F8;
    packet.image = 0x8919;
    packet.x = (s16)x;
    packet.y = (s16)y;
    packet.z = (s16)z;
    packet.alpha = alpha;
    packet.flags = 0x04100007;
    packet.vertex_callback = (FontVertexCallback)fn_16_2528;
    packet.color = (GXColor){ 0x00, 0xFF, 0xFF, 0x00 };
    packet.scale_x *= scale;
    packet.scale_y *= scale;
    fn_1_4F734(&packet);
    packet = lbl_1_rodata_26F8;
    packet.image = 0x8919;
    packet.x = (s16)x;
    packet.y = (s16)y;
    packet.z = (s16)z;
    packet.alpha = alpha;
    packet.flags = 0x04180005;
    packet.vertex_callback = (FontVertexCallback)fn_16_2528;
    packet.color = (GXColor){ 0x00, 0xFF, 0xFF, 0x00 };
    packet.scale_x *= scale;
    packet.scale_y *= scale;
    fn_1_4F734(&packet);
    packet = lbl_1_rodata_26F8;
    packet.image = lbl_16_data_830C0[fn_1_12C930(pilot)][lbl_1_bss_8B614.unk_30];
    packet.x = (s16)x;
    packet.y = (s16)y;
    packet.z = (s16)z - 1;
    packet.alpha = alpha;
    packet.flags = 0x0400000A;
    packet.vertex_callback = (FontVertexCallback)fn_16_2528;
    packet.scale_x *= 0.75f;
    packet.scale_y *= 0.75f;
    packet.scale_x *= portraitScale;
    packet.scale_y *= portraitScale;
    fn_1_4F734(&packet);
    number = profile_pilot_number(pilot);
    packet = lbl_1_rodata_26F8;
    packet.image = 0x891A;
    packet.x = profile_float(x) - 37.0f * scale;
    top = profile_float(y) - 74.0f * scale;
    packet.y = top;
    packet.z = profile_float(z);
    packet.alpha = alpha;
    packet.flags = 0x04000005;
    packet.vertex_callback = (FontVertexCallback)fn_16_2528;
    packet.color = (GXColor){ 0x00, 0xFF, 0xFF, 0x00 };
    packet.scale_x *= scale;
    packet.scale_y *= scale;
    fn_1_51564(0, 0, 12, 16, 10, 1);
    profile_digit(&packet, packet.image, number, 1);
    fn_1_4F734(&packet);
    number = profile_pilot_number(pilot);
    packet = lbl_1_rodata_26F8;
    packet.image = 0x891A;
    packet.x = (s16)x - 26.0f * scale;
    packet.y = top;
    packet.z = (s16)z;
    packet.alpha = alpha;
    packet.flags = 0x04000005;
    packet.vertex_callback = (FontVertexCallback)fn_16_2528;
    packet.color = (GXColor){ 0x00, 0xFF, 0xFF, 0x00 };
    packet.scale_x *= scale;
    packet.scale_y *= scale;
    fn_1_51564(0, 0, 12, 16, 10, 1);
    profile_digit(&packet, packet.image, number, 0);
    fn_1_4F734(&packet);

    fn_1_49410();
    fn_1_494DC(9);
    fn_1_495C8(1);
    fn_1_496FC((s16)x, (s16)y + 63.0f * scale);
    fn_1_4954C((s16)z);
    fn_1_4962C();
    fn_1_495A0(alpha);
    {
        FontColor color = { 0x00, 0xFF, 0xFF, 0x00 };
        fn_1_49514(&color);
    }
    fn_1_49738((FontVertexCallback)fn_16_2528);
    for (i = 0; i < strlen(lbl_1_data_212A8[fn_1_12C930(pilot)]); i++) {
        if ((u8)lbl_1_data_212A8[fn_1_12C930(pilot)][i] == '&') {
            buffer[i] = '_';
        } else if ((u8)lbl_1_data_212A8[fn_1_12C930(pilot)][i] == 0x8145U) {
            buffer[i] = '^';
        } else if ((u8)lbl_1_data_212A8[fn_1_12C930(pilot)][i] == '-') {
            buffer[i] = '\\';
        } else if ((u8)lbl_1_data_212A8[fn_1_12C930(pilot)][i] == '.') {
            buffer[i] = '[';
        } else {
            buffer[i] = lbl_1_data_212A8[fn_1_12C930(pilot)][i];
        }
    }
    buffer[i] = 0;
    ratio = 70.0f / fn_1_4B040(buffer);
    if (ratio < 1.0f) {
        ratio = 70.0f / fn_1_4B040(buffer);
    } else {
        ratio = 1.0f;
    }
    fn_1_4955C(ratio, 1.0f);
    fn_1_4AE0C("%s\n", buffer);
}

#define RATIO() ((f32)lbl_1_bss_8B614.unk_52 / (f32)lbl_1_bss_8B614.unk_54)

void ProfileMenuDisp(void *context) {
    struct ProfileState *state;
    f32 scale;
    u32 flags;
    f32 brightness;
    u32 active;
    f32 alpha;
    f32 depth;
    f32 sine;
    f32 position;
    f32 displacement;
    s16 selected;
    s16 offset;
    s16 index;
    s16 neighbor;
    s16 i;
    s32 next;
    s32 last;
    FontDrawPacket packet;

    scale = fn_1_A5DB0() / 480.0f;
    if (fn_1_A5DC4()) {
        lbl_16_bss_860C0.width = 373;
        if (fn_1_F7B80() < 5) {
            lbl_16_bss_860C0.width = 220;
        }
    } else {
        lbl_16_bss_860C0.width = 520;
        if (fn_1_F7B80() < 5) {
            lbl_16_bss_860C0.width = 290;
        }
    }
    lbl_16_bss_860C0.x = 320.0f - (lbl_16_bss_860C0.width / 2.0f);
    lbl_16_bss_860C0.height = 201;
    lbl_16_bss_860C0.y = (216.0f - (lbl_16_bss_860C0.height / 2.0f)) * scale;
    state = &lbl_1_bss_8B614;
    flags = state->unk_4C;
    active = flags & 0x80000000;
    if (!active || !(flags & 0x10000000)) {
        packet = lbl_1_rodata_26F8;
        packet.image = 0x890D;
        packet.x = 320.0f;
        packet.y = 122.0f;
        packet.z = 200.0f;
        packet.flags = 0x10000A;
        packet.color = (GXColor){ 0x00, 0xFF, 0xFF, 0x00 };
        if (active && (flags & 0x60000000)) {
            sine = lbl_8006D188(182.04445f * (180.0f * RATIO()));
            packet.scale_x *= 1.0f + 0.5f * sine;
            packet.scale_y *= 1.0f + 0.5f * sine;
            packet.alpha = 1.0f - (0.5f * sine);
        }
        fn_1_4F734(&packet);
        packet = lbl_1_rodata_26F8;
        packet.image = 0x890D;
        packet.x = 320.0f;
        packet.y = 304.0f;
        packet.z = 200.0f;
        packet.flags = 10;
        packet.color = (GXColor){ 0x00, 0xFF, 0xFF, 0x00 };
        if ((state->unk_4C & 0x80000000) && (state->unk_4C & 0x60000000)) {
            sine = lbl_8006D188(182.04445f * (180.0f * RATIO()));
            packet.scale_x *= 1.0f + 0.5f * sine;
            packet.scale_y *= 1.0f + 0.5f * sine;
            packet.alpha = 1.0f - (0.5f * sine);
        }
        fn_1_4F734(&packet);
        packet = lbl_1_rodata_26F8;
        packet.image = 0x8900;
        packet.x = 40.0f;
        packet.y = 216.0f;
        packet.z = 200.0f;
        packet.flags = 0x8000A;
        packet.color = (GXColor){ 0x00, 0xFF, 0xFF, 0x00 };
        if ((state->unk_4C & 0x80000000) && (state->unk_4C & 0x60000000)) {
            sine = lbl_8006D188(182.04445f * (180.0f * RATIO()));
            packet.scale_x *= 1.0f + 0.3f * sine;
            packet.scale_y *= 1.0f + 0.3f * sine;
            packet.alpha = 1.0f - 0.5f * sine;
        }
        fn_1_4F734(&packet);
        packet = lbl_1_rodata_26F8;
        packet.image = 0x8900;
        packet.x = 600.0f;
        packet.y = 216.0f;
        packet.z = 200.0f;
        packet.flags = 10;
        packet.color = (GXColor){ 0x00, 0xFF, 0xFF, 0x00 };
        if ((state->unk_4C & 0x80000000) && (state->unk_4C & 0x60000000)) {
            sine = lbl_8006D188(182.04445f * (180.0f * RATIO()));
            packet.scale_x *= 1.0f + 0.3f * sine;
            packet.scale_y *= 1.0f + 0.3f * sine;
            packet.alpha = 1.0f - 0.5f * sine;
        }
        fn_1_4F734(&packet);
    }

    brightness = 1.0f;
    offset = 0;
    flags = state->unk_4C;
    depth = brightness;
    alpha = brightness;
    if (flags & 0x80000000) {
        f32 ratio = RATIO();
        if (flags & 0x10000000) {
            alpha *= ratio;
            selected = lbl_1_bss_8B614.unk_C;
        } else if (flags & 0x60000000) {
            brightness = 1.0f - 0.100000024f * ratio;
            alpha = 1.0f - 0.5f * ratio;
            depth = 1.0f - 0.33999997f * ratio;
            for (i = 0; i < 41; i++) {
                if (lbl_16_bss_B060[i] == lbl_1_bss_8B614.unk_C) {
                    index = i;
                    break;
                }
            }
            if (flags & 0x40000000) {
                offset = -102.0f * ratio;
                selected = lbl_1_bss_8B614.unk_C;
                do {
                    next = index - 1;
                    last = lbl_16_bss_B0B2 - 1;
                    index = (next > last) ? 0 : ((next < 0) ? last : next);
                } while (fn_1_F7BE4(lbl_16_bss_B060[index]) == 0);
            } else if (flags & 0x20000000) {
                offset = 102.0f * ratio;
                selected = lbl_1_bss_8B614.unk_C;
                do {
                    next = index + 1;
                    last = lbl_16_bss_B0B2 - 1;
                    index = (next > last) ? 0 : ((next < 0) ? last : next);
                } while (fn_1_F7BE4(lbl_16_bss_B060[index]) == 0);
            }
        }
    } else {
        selected = lbl_1_bss_8B614.unk_C;
    }
    position = 0.0f;
    for (i = 0; i < 41; i++) {
        if (lbl_16_bss_B060[i] == selected) {
            index = i;
            break;
        }
    }
    profile_draw_pilot_card(selected, 320.0f + offset, 216, 200, alpha, brightness, depth);

    position -= 1.0f;
    flags = state->unk_4C;
    displacement = 102.0f * position;
    brightness = 0.9f;
    alpha = 0.5f;
    depth = 0.66f;
    if (flags & 0x80000000) {
        f32 ratio = RATIO();
        if (flags & 0x10000000) {
            displacement *= ratio;
            alpha *= ratio;
        } else if (flags & 0x20000000) {
            brightness += 0.100000024f * ratio;
            alpha += 0.5f * ratio;
            depth += 0.33999997f * ratio;
        }
    }
    neighbor = index - 1;
    if (neighbor < 0) {
        neighbor += lbl_16_bss_B0B2;
    }
    profile_draw_pilot_card(lbl_16_bss_B060[neighbor], 320.0f + displacement + offset, 216, 210, alpha, brightness, depth);
    if (fn_1_F7B80() >= 5) {
        position -= 1.0f;
        flags = state->unk_4C;
        displacement = 102.0f * position;
        alpha = 0.5f;
        depth = 0.66f;
        if ((flags & 0x80000000) && (flags & 0x10000000)) {
            f32 ratio = RATIO();
            displacement *= ratio;
            alpha *= ratio;
        }
        neighbor = index - 2;
        if (neighbor < 0) {
            neighbor += lbl_16_bss_B0B2;
        }
        profile_draw_pilot_card(lbl_16_bss_B060[neighbor], 320.0f + displacement + offset, 216, 220, alpha, 0.9f, depth);
        position -= 1.0f;
        flags = state->unk_4C;
        displacement = 102.0f * position;
        if ((flags & 0x80000000) && (flags & 0x10000000)) {
            f32 ratio = RATIO();
            displacement *= ratio;
            alpha *= ratio;
        }
        neighbor = index - 3;
        if (neighbor < 0) {
            neighbor += lbl_16_bss_B0B2;
        }
        profile_draw_pilot_card(lbl_16_bss_B060[neighbor], 320.0f + displacement + offset, 216, 220, alpha, 0.9f, depth);
    }

    flags = state->unk_4C;
    brightness = 0.9f;
    alpha = 0.5f;
    position = 1.0f;
    displacement = 102.0f * position;
    if (flags & 0x80000000) {
        f32 ratio = RATIO();
        if (flags & 0x10000000) {
            displacement *= ratio;
            alpha *= ratio;
        } else if (flags & 0x40000000) {
            brightness += 0.100000024f * ratio;
            alpha += 0.5f * ratio;
            depth = 0.66f + 0.33999997f * ratio;
        }
    }
    neighbor = index + 1;
    if (neighbor > lbl_16_bss_B0B2 - 1) {
        neighbor -= lbl_16_bss_B0B2;
    }
    profile_draw_pilot_card(lbl_16_bss_B060[neighbor], 320.0f + displacement + offset, 216, 210, alpha, brightness, depth);
    if (fn_1_F7B80() >= 5) {
        position += 1.0f;
        flags = state->unk_4C;
        displacement = 102.0f * position;
        alpha = 0.5f;
        if ((flags & 0x80000000) && (flags & 0x10000000)) {
            f32 ratio = RATIO();
            displacement *= ratio;
            alpha *= ratio;
        }
        neighbor = index + 2;
        if (neighbor > lbl_16_bss_B0B2 - 1) {
            neighbor -= lbl_16_bss_B0B2;
        }
        profile_draw_pilot_card(lbl_16_bss_B060[neighbor], 320.0f + displacement + offset, 216, 220, alpha, 0.9f, 0.66f);
        position += 1.0f;
        flags = state->unk_4C;
        displacement = 102.0f * position;
        if ((flags & 0x80000000) && (flags & 0x10000000)) {
            f32 ratio = RATIO();
            displacement *= ratio;
            alpha *= ratio;
        }
        neighbor = index + 3;
        if (neighbor > lbl_16_bss_B0B2 - 1) {
            neighbor -= lbl_16_bss_B0B2;
        }
        profile_draw_pilot_card(lbl_16_bss_B060[neighbor], 320.0f + displacement + offset, 216, 220, alpha, 0.9f, 0.66f);
    }

    state = &lbl_1_bss_8B614;
    fn_1_138120(lbl_16_data_82F28[3][state->unk_A]);
    fn_1_49410();
    fn_1_494DC(5);
    fn_1_495B0(0x80000000);
    fn_1_49738((FontVertexCallback)fn_1_52250);
    fn_1_49748(5.0f);
    fn_1_4955C(0.8888889f, 0.8888889f);
    fn_1_4962C();
    fn_1_496FC(69.0f, 79.0f);
    {
        FontColor color = { 0x00, 0xFF, 0xFF, 0x00 };
        fn_1_49514(&color);
    }
    fn_1_495A0(1.0f);
    fn_1_4AE0C(lbl_16_data_82F28[2][state->unk_A]);
    packet = lbl_1_rodata_26F8;
    packet.image = 18;
    packet.x = 69.0f;
    packet.y = 95.0f;
    packet.z = 10.0f;
    packet.color = (GXColor){ 0x00, 0xFF, 0xFF, 0x00 };
    packet.scale_x = 504.0f / fn_1_48690(18);
    packet.scale_y = 2.0f / fn_1_486C4(packet.image);
    packet.alpha = 0.6f;
    fn_1_4F734(&packet);
    fn_1_133DBC((void *)1);
    fn_1_134AD4();
    fn_1_13ABA8(VERSION_SELECT(0x28000000, 0x24000000, 0x28000000));
    packet = lbl_1_rodata_26F8;
    packet.image = VERSION_SELECT(0x9301, 0x9301, 0x9300);
    packet.x = 47.0f;
    packet.y = 16.0f;
    packet.z = 10.0f;
    fn_1_4F734(&packet);
    profile_draw_selection_footer(lbl_1_bss_8B614.unk_C);
}

typedef struct Fn165F18Obj {
    u8 pad_00[0x0C];
    s16 id_0C;
    u8 pad_0E[0x02];
    u8 vec_10[0x0C];
    u8 vec_1C[0x0C];
    s16 rot_x_28;
} Fn165F18Obj;

s32 profile_render_turntable_machine(u32 arg0) {
    Fn165F18Obj *obj = (Fn165F18Obj *)arg0;
    void *model;

    fn_8006F038(obj->vec_10, obj->vec_1C, 0);
    lbl_8006DCDC();
    CalcSingleLight(&lbl_1_data_1E5C0);
    lbl_8006D758();
    mathutil_mtxA_rotate_x((s32)(182.04445f * obj->rot_x_28));
    mathutil_mtxA_rotate_y((s32)(182.04445f * (lbl_801A66A0 % 360)));
    lbl_8006E14C(2.0f);
    lbl_8006DB74(lbl_801A6D00->unk_60);
    lbl_8006DFE8(lbl_801A6D00->unk_60);
    fn_80072558();
    model = &lbl_16_bss_220[obj->id_0C];
    fn_1_870BC(model, 0, model, 0, lbl_1_bss_8B614.unk_30 & 0xFF, 1.0f);
    return 0;
}

typedef struct Fn16607CElem {
    u8 pad_000[0x55C];
    u8 model_55C[0xA8];
    f32 pos_604[3];
    u8 pad_610[0x434];
} Fn16607CElem;

typedef struct Fn16607CObj {
    u8 pad_000[0x0C];
    s16 id_0C;
    u8 pad_0E[0x26];
    u8 vec_34[0x0C];
    u8 vec_40[0x34];
    u8 model_74[0xA8];
    f32 pos_11C[3];
} Fn16607CObj;

s32 profile_render_pilot_model(u32 arg0) {
    Fn16607CObj *obj = (Fn16607CObj *)arg0;
    u32 elem;
    s16 i;

    fn_8006F038(obj->vec_34, obj->vec_40, 0);
    lbl_8006DCDC();
    CalcSingleLight(&lbl_1_data_1E5C0);
    {
        ProfileVec origin = { 0.0f, 0.0f, 0.0f };
        lbl_8006D7DC(&origin);
    }
    lbl_8006DB74(lbl_801A6D00->unk_60);
    lbl_8006DFE8(lbl_801A6D00->unk_60);
    fn_80072558();
    obj->pos_11C[0] = 0.0f;
    obj->pos_11C[1] = 0.0f;
    obj->pos_11C[2] = 0.0f;
    fn_1_8E728(obj->model_74, lbl_1_bss_8B614.unk_30 & 0xFF);
    fn_1_9250C(obj->model_74);
    elem = arg0;
    i = 0;
    while (i < fn_1_12CB04(obj->id_0C)) {
        Fn16607CElem *e = (Fn16607CElem *)elem;
        e->pos_604[0] = 0.0f;
        e->pos_604[1] = 0.0f;
        e->pos_604[2] = 0.0f;
        fn_1_8E728(e->model_55C, lbl_1_bss_8B614.unk_30 & 0xFF);
        fn_1_9250C(e->model_55C);
        elem += 1256;
        i++;
    }
    return 0;
}

static inline f32 profile_clamp01(f32 x) {
    if (x < 0.0f) {
        return 0.0f;
    } else if (x > 1.0f) {
        return 1.0f;
    }
    return x;
}

void profile_draw_pilot_portrait_or_model(void) {
    FontDrawPacket packet;
    f32 fade;

    if ((lbl_1_bss_8B614.unk_4C & 0x80000000) != 0 && (lbl_1_bss_8B614.unk_4C & 0x04000000) != 0) {
        fade = profile_clamp01(lbl_1_bss_8B614.unk_52 / (lbl_1_bss_8B614.unk_54 / 2.0f));
        packet = lbl_1_rodata_26F8;
        packet.x = 440.0f;
        packet.y = 484.0f;
        packet.z = 3.0f;
        packet.alpha = fade;
        packet.flags = 14;
        fn_1_8D3F8(&lbl_16_bss_154[1], &packet, (RenderViewCallback)profile_render_pilot_model, &lbl_1_bss_8B614);
        packet = lbl_1_rodata_26F8;
        packet.image = lbl_16_data_830C0[fn_1_12C930(lbl_1_bss_8B614.unk_C)][lbl_1_bss_8B614.unk_30];
        packet.x = 440.0f;
        packet.y = 456.0f;
        packet.z = 2.0f;
        packet.alpha = 1.0f - fade;
        packet.flags = 14;
        packet.scale_x *= 1.6f;
        packet.scale_y *= 1.6f;
        fn_1_4F734(&packet);
        return;
    }
    if (lbl_1_bss_8B614.busy == 4) {
        packet = lbl_1_rodata_26F8;
        packet.x = 440.0f;
        packet.y = 484.0f;
        packet.z = 3.0f;
        packet.alpha = 1.0f;
        packet.flags = 14;
        fn_1_8D3F8(&lbl_16_bss_154[1], &packet, (RenderViewCallback)profile_render_pilot_model, &lbl_1_bss_8B614);
        return;
    }
    packet = lbl_1_rodata_26F8;
    packet.image = lbl_16_data_830C0[fn_1_12C930(lbl_1_bss_8B614.unk_C)][lbl_1_bss_8B614.unk_30];
    packet.x = 440.0f;
    packet.y = 456.0f;
    packet.z = 2.0f;
    packet.alpha = 1.0f;
    packet.flags = 14;
    packet.scale_x *= 1.6f;
    packet.scale_y *= 1.6f;
    fn_1_4F734(&packet);
}

void DriverProfileDisp(void *context) {
#if VERSION != VERSION_JPN
    s16 x;
#endif
    FontDrawPacket packet;

    packet = lbl_1_rodata_26F8;
    packet.x = 320.0f;
    packet.y = 240.0f + lbl_1_rodata_8558[lbl_1_bss_8B614.unk_C];
    packet.z = 300.0f;
    packet.flags = 10;
    fn_1_8D3F8(lbl_16_bss_154, &packet, (RenderViewCallback)profile_render_turntable_machine, &lbl_1_bss_8B614);
    profile_draw_pilot_portrait_or_model();
    fn_1_133DBC(NULL);
    profile_draw_title_bar(lbl_1_bss_8B614.unk_C);
    fn_1_49410();
    fn_1_495B0(0x80000000);
    fn_1_4965C(2);
    fn_1_4955C(0.5f, 0.5f);
    fn_1_495C8(8);
    fn_1_495A0(1.0f);
#if VERSION == VERSION_JPN
    if (fn_1_A5DC4()) {
        fn_1_496FC(612.0f, 56.0f);
    } else {
        fn_1_496FC(518.0f, 56.0f);
    }
    fn_1_4954C(5.0f);
    fn_1_4955C(0.6666667f, 0.6666667f);
    fn_1_4AE0C("c0x83b4");
    fn_1_4955C(0.5f, 0.5f);
    if (fn_1_A5DC4()) {
        fn_1_496FC(628.0f, 56.0f);
    } else {
        fn_1_496FC(534.0f, 56.0f);
    }
    fn_1_4AE0C(lbl_16_data_82F28[6][lbl_1_bss_8B614.unk_A]);

    if (fn_1_FA1A8(lbl_1_bss_8B614.unk_C) == 1) {
        if (fn_1_A5DC4()) {
            fn_1_496FC(612.0f, 74.0f);
        } else {
            fn_1_496FC(518.0f, 74.0f);
        }
        fn_1_4955C(0.6666667f, 0.6666667f);
        fn_1_4AE0C("c0x83b2");
        fn_1_4955C(0.5f, 0.5f);
        if (fn_1_A5DC4()) {
            fn_1_496FC(628.0f, 74.0f);
        } else {
            fn_1_496FC(534.0f, 74.0f);
        }
        fn_1_4AE0C(lbl_16_data_82F28[7][lbl_1_bss_8B614.unk_A]);
    }

#else
    fn_1_4955C(0.5f, 0.5f);

    x = 629 - (s32)MAX(fn_1_4B068(profile_caption(lbl_16_data_82F28[6], lbl_1_bss_8B614.unk_A)),
                       fn_1_4B068(profile_caption(lbl_16_data_82F28[7], lbl_1_bss_8B614.unk_A)));
    if (fn_1_A5DC4()) {
        x += 94;
    }

    fn_1_496FC(x - 20, 56.0f);
    fn_1_4954C(5.0f);
    fn_1_4955C(0.6666667f, 0.6666667f);
    fn_1_4AE0C("c0x83b4");
    fn_1_4955C(0.5f, 0.5f);
    fn_1_496FC(x, 56.0f);
    fn_1_4AE0C(profile_caption(lbl_16_data_82F28[6], lbl_1_bss_8B614.unk_A));

    if (fn_1_FA1A8(lbl_1_bss_8B614.unk_C) == 1) {
        fn_1_496FC(x - 20, 74.0f);
        fn_1_4955C(0.6666667f, 0.6666667f);
        fn_1_4AE0C("c0x83b2");
        fn_1_4955C(0.5f, 0.5f);
        fn_1_496FC(x, 74.0f);
        fn_1_4AE0C(profile_caption(lbl_16_data_82F28[7], lbl_1_bss_8B614.unk_A));
    }

#endif
    if (fn_1_A5DC4()) {
        profile_draw_machine_emblem_panel(lbl_1_bss_8B614.unk_C, -70, 380);
    } else {
        profile_draw_machine_emblem_panel(lbl_1_bss_8B614.unk_C, 24, 380);
    }
    profile_draw_pilot_bio_panel(lbl_1_bss_8B614.unk_C);
}

/* Height of a pilot's model above the turntable. */
f32 profile_get_machine_model_height(pilot)
u32 pilot;
{
    f32 v;

    switch ((s16)pilot) {
    case 0: v = 8.0f; break;
    case 1: v = 8.0f; break;
    case 2: v = 9.0f; break;
    case 3: v = 9.0f; break;
    case 4: v = 10.0f; break;
    case 5: v = 11.0f; break;
    case 6: v = 8.0f; break;
    case 7: v = 10.0f; break;
    case 8: v = 14.0f; break;
    case 9: v = 11.0f; break;
    case 10: v = 12.0f; break;
    case 11: v = 10.0f; break;
    case 12: v = 15.0f; break;
    case 13: v = 8.0f; break;
    case 14: v = 11.0f; break;
    case 15: v = 8.0f; break;
    case 16: v = 10.0f; break;
    case 17: v = 9.0f; break;
    case 18: v = 16.0f; break;
    case 19: v = 14.0f; break;
    case 20: v = 14.0f; break;
    case 21: v = 7.0f; break;
    case 22: v = 8.0f; break;
    case 23: v = 11.0f; break;
    case 24: v = 7.0f; break;
    case 25: v = 12.0f; break;
    case 26: v = 9.0f; break;
    case 27: v = 11.0f; break;
    case 28: v = 12.0f; break;
    case 29: v = 14.0f; break;
    case 30: v = 13.0f; break;
    case 31: v = 13.0f; break;
    case 32: v = 22.0f; break;
    case 33: v = 14.0f; break;
    case 34: v = 11.0f; break;
    case 35: v = 8.0f; break;
    case 36: v = 10.0f; break;
    case 37: v = 12.0f; break;
    case 38: v = 10.0f; break;
    case 39: v = 18.0f; break;
    case 40: v = 13.0f; break;
    default: v = 0.0f; break;
    }
    return 0.05f * v;
}

typedef struct Fn1669B8Obj {
    u8 pad_00[0x0C];
    s16 id_0C;
    u8 pad_0E[0x02];
    u8 vec_10[0x0C];
    u8 vec_1C[0x0C];
    s16 rot_x_28;
    s16 rot_y_2A;
} Fn1669B8Obj;

s32 profile_render_machine_preview(u32 arg0) {
    Fn1669B8Obj *obj = (Fn1669B8Obj *)arg0;
    ProfileVec offset = { 0.0f, 0.0f, 0.0f };
    void *model;

    offset.y = -profile_get_machine_model_height(obj->id_0C);
    fn_8006F038(obj->vec_10, obj->vec_1C, 0);
    lbl_8006DCDC();
    CalcSingleLight(&lbl_1_data_1E5C0);
    lbl_8006D758();
    mathutil_mtxA_rotate_x((s32)(182.04445f * obj->rot_x_28));
    mathutil_mtxA_rotate_y((s32)(182.04445f * obj->rot_y_2A));
    lbl_8006E0A4(&offset);
    lbl_8006E14C(2.0f);
    lbl_8006DB74(lbl_801A6D00->unk_60);
    lbl_8006DFE8(lbl_801A6D00->unk_60);
    fn_80072558();
    model = &lbl_16_bss_220[obj->id_0C];
    fn_1_870BC(model, 0, model, 0, lbl_1_bss_8B614.unk_30 & 0xFF, 1.0f);
    return 0;
}

void MachineProfileDisp(void *context) {
    FontDrawPacket packet;

    packet = lbl_1_rodata_26F8;
    packet.x = 320.0f;
    packet.y = 240.0f;
    packet.z = 300.0f;
    if (fn_1_A5DC4() != 0) {
        packet.scale_x *= 1.34f;
        packet.scale_y *= 1.34f;
    }
    packet.flags = 10;
    fn_1_8D3F8(lbl_16_bss_154, &packet, (RenderViewCallback)profile_render_machine_preview, &lbl_1_bss_8B614);
    fn_1_133DBC(0);
    if (lbl_1_bss_8B614.unk_2C == 0) {
        profile_draw_title_bar(lbl_1_bss_8B614.unk_C);
        if (fn_1_A5DC4() != 0) {
            profile_draw_machine_emblem_panel(lbl_1_bss_8B614.unk_C, -70, 102);
        } else {
            profile_draw_machine_emblem_panel(lbl_1_bss_8B614.unk_C, 24, 102);
        }
#if VERSION == VERSION_JPN
        profile_draw_machine_specs_panel(lbl_1_bss_8B614.unk_C);
#else
        profile_draw_machine_specs_panel(lbl_1_bss_8B614.unk_C, 616, 439);
#endif
    }
    fn_1_49410();
    fn_1_495B0(0x80000000);
    fn_1_4965C(2);
    fn_1_4955C(0.5f, 0.5f);
    fn_1_495C8(16);
    if (fn_1_A5DC4() != 0) {
        fn_1_496FC(-70.0f, 456.0f);
    } else {
        fn_1_496FC(24.0f, 456.0f);
    }
    fn_1_4AE0C("c0x83ad %s c0x83a6 %s c0x83a0 %s",
               profile_caption(lbl_16_data_82F28[8], lbl_1_bss_8B614.unk_A),
               profile_caption(lbl_16_data_82F28[9], lbl_1_bss_8B614.unk_A),
               profile_caption(lbl_16_data_82F28[10], lbl_1_bss_8B614.unk_A));
}

void MovieProfileDisp(void *context) {
    fn_1_49410();
    fn_1_495B0(0x80000000);
    fn_1_4965C(2);
    fn_1_4955C(1.0f, 1.0f);
    fn_1_496FC(320.0f, 240.0f);
    fn_1_4AE0C("\203\200\201[\203r\201[\203v\203\215\203t\203B\201[\203\213\n");
    fn_1_133DBC(0);
}
