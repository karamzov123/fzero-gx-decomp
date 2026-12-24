/* Built with -fp_contract off (TU-wide build setting, MWCC's default; SMB1's game code from the same engine builds this way).
 * Retail has no fused multiply-add anywhere in this file, though it computes a + b * c throughout. */
#include "minmax.h"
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
#include "game/language.h"
#include "game/car_id.h"


typedef struct {
    f32 x, y, z;
} ProfileVec;

extern RenderView profile_render_views[2];
extern ProfileMachineText *profile_machine_texts[41];
extern Car profile_machines[41];
extern s16 profile_pilot_list[41];
extern s16 profile_pilot_count;
extern s16 profile_bio_line_count[4];
extern ProfileBiographyBuffer profile_bio_buffer;
extern ProfileRect profile_scissor_rect;


#include "game/name_tables.h"

extern s32 sels_stock_car_ratings[41][3];
#include "game/game_main.h"
#include "mathutil_data.h"
#include "rel/main_rel/screen.h"
#include "rel/main_rel/sel_static_api.h"
#include "rel/main_rel/sel_static_disp_api.h"
#include "rel/main_rel/sprite_api.h"

/* Old-style declaration: profile_draw_title_bar leaves out the image argument. r3 still holds the image there, and only
 * a call without the argument gives retail's register order. A host build passes the image. */
extern u16 bitmap_get_image_height();
#ifdef __MWERKS__
#define TITLE_BAR_HEIGHT() bitmap_get_image_height()
#else
#define TITLE_BAR_HEIGHT() bitmap_get_image_height(IMAGE_TITLE_BAR)
#endif
extern void sprite_draw_nine_slice(FontDrawPacket *, f32, f32, f32, f32);
extern void sprite_draw_nine_slice_margins(FontDrawPacket *, f32, f32, f32, f32, f32, f32);
#if VERSION == VERSION_PAL
extern void font_printf_fit_width(f32, const char *, ...); /* prints text squeezed into a width */
#endif
extern void sprite_set_cell(FontDrawPacket *, u32, s16, s16);
extern void sprite_skew_callback(const FontDrawPacket *packet, FontVertex *vertex);
extern f32 mathutil_sin(s32);
extern s16 game_progress_count_owned_cars(void);
extern s32 game_progress_is_car_owned(s16);
extern s32 game_progress_is_ending_movie_unlocked(u32);
#ifdef __MWERKS__
extern void car_draw(void *, s8, void *, u32, u32, f32);
#else
extern void car_draw(void *, s8, void *, s16, u8, f32);
#endif
extern void CalcSingleLight(void *);
extern void mathutil_mtxA_rotate_x(s32 angle);
extern void mathutil_mtxA_rotate_y(s32 angle);
extern void mathutil_mtxA_from_view_look_at_roll(void *, void *, s16);
extern void profile_set_scissor(void);

/* wording of a string literal in the USA and the Japanese release */
#define TEXT(usa, jpn) VERSION_SELECT(usa, usa, jpn)

/* Profile screen captions: one row per caption, one column per language (English, German, French, Spanish, Italian,
 * Japanese; only the PAL release has the middle four). */
char *profile_texts[17][6] = {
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
u32 profile_pilot_portrait_images[44][4] = {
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
u32 profile_machine_emblem_images[41] = {
    0x4A00, 0x5400, 0x3800, 0x3E00, 0x3700, 0x5500, 0x3000, 0x3500, 0x3A00, 0x4000, 0x4400,
    0x5000, 0x3300, 0x2E00, 0x3100, 0x4F00, 0x3900, 0x3D00, 0x4C00, 0x3F00, 0x4800, 0x5200,
    0x4500, 0x5300, 0x3C00, 0x5600, 0x4300, 0x4200, 0x3200, 0x2F00, 0x3400, 0x3600, 0x4D00,
    0x4600, 0x4100, 0x5100, 0x4E00, 0x4700, 0x3B00, 0x4B00, 0x4900,
};

/* The shared window images are numbered differently in the Japanese release. */
#define IMAGE_TITLE_BAR VERSION_SELECT(0x9305, 0x9305, 0x9304)
#define IMAGE_PANEL VERSION_SELECT(0x9306, 0x9306, 0x9305)
#define IMAGE_SCROLL_ARROWS VERSION_SELECT(0x9300, 0x9300, 0x9306)

static inline char *profile_caption(char **row, s32 language) {
    return row[language];
}

static inline char *profile_chara_name(char **table, s16 car) {
    return table[sels_get_car_chara_id(car)];
}

void profile_draw_title_bar(s16 car) {
    s16 shift = 0;
    s16 extra = 0;
    FontDrawPacket packet;
    s32 x;

    if (screen_is_wide()) {
        shift = 94;
        extra = 110;
    }
    packet = sprite_default_packet;
    packet.image = IMAGE_TITLE_BAR;
    packet.x = -extra;
    packet.y = 20.0f;
    packet.z = 10.0f;
    packet.alpha = 0.6f;
    sprite_set_image_rect(&packet, packet.image, 0, 0, 8, TITLE_BAR_HEIGHT());
    packet.scale_x *= (456.0f + extra * 2) / 8.0f;
    SprToBuf(&packet);
    packet = sprite_default_packet;
    packet.image = IMAGE_TITLE_BAR;
    packet.x = extra + 456;
    packet.y = 20.0f;
    packet.z = 10.0f;
    packet.alpha = 0.6f;
    sprite_set_image_rect(&packet, packet.image, 8, 0, 24, TITLE_BAR_HEIGHT());
    SprToBuf(&packet);
    packet = sprite_default_packet;
    packet.image = IMAGE_TITLE_BAR;
    packet.x = extra + 480;
    packet.y = 20.0f;
    packet.z = 10.0f;
    packet.alpha = 0.6f;
    sprite_set_image_rect(&packet, packet.image, 32, 0, 8, TITLE_BAR_HEIGHT());
    packet.scale_x *= 20.0f;
    SprToBuf(&packet);

    font_reset();
    font_set_type(5);
    font_enable_flags(0x80000000);
    font_set_vertex_callback((FontVertexCallback)sprite_skew_callback);
    font_set_vertex_callback_param(5.0f);
    font_set_scale(1.4444444f, 1.4444444f);
    font_enable_uppercase();
    font_set_alpha(1.0f);
    font_set_pos(24 - shift, 46.0f);
#if VERSION != VERSION_JPN
    if (profile_state.language != LANGUAGE_JAPANESE) {
        font_set_pos(24 - shift, 52.0f);
    }
    if (car == CAR_LWY) {
        font_disable_uppercase();
    }
#endif
    font_printf(rob_chara_names[sels_get_car_chara_id(car)]);
    if (profile_state.language == LANGUAGE_JAPANESE) {
        font_reset();
        font_enable_flags(0x80000000);
        font_set_style(2);
        font_set_scale(0.5f, 0.5f);
        font_set_alpha(1.0f);
        font_set_pos(24 - shift, 71.0f);
        font_printf(profile_chara_name(rob_chara_names_japanese, car));
    }

    font_reset();
    font_set_type(5);
    font_enable_flags(0x80000000);
    font_set_vertex_callback((FontVertexCallback)sprite_skew_callback);
    font_set_vertex_callback_param(5.0f);
    font_set_scale(1.0f, 1.0f);
    font_enable_uppercase();
#if VERSION == VERSION_PAL
    font_disable_uppercase();
#endif
    font_set_alpha(1.0f);
    font_set_z(5.0f);
    font_set_pos(shift + 616, 22.0f);
    {
        FontColor color = { 0xFF, 0xFF, 0x00, 0x00 };
        font_set_color(color);
    }
    font_set_align(2);
#if VERSION == VERSION_PAL
    font_printf_fit_width(133.0f, "%s%02d", profile_texts[0][profile_state.language], car == CAR_DARKS ? 0 : (car > 30 ? car : car + 1));
#else
    font_printf("%s%02d", profile_texts[0][profile_state.language], car == CAR_DARKS ? 0 : (car > 30 ? car : car + 1));
#endif

    font_reset();
    font_enable_flags(0x80000000);
    font_set_style(2);
    font_set_scale(0.5f, 0.5f);
    font_enable_shadow();
    font_set_alpha(1.0f);
    font_set_z(5.0f);
    x = shift + 624;
    font_set_pos(x, 98.0f);
    font_set_align(2);
    switch (profile_state.language) {
    case LANGUAGE_JAPANESE:
        font_printf(profile_chara_name(rob_chara_names_japanese, car));
        font_set_pos(x - font_get_max_width(profile_chara_name(rob_chara_names_japanese, car)), 93.388237f);
        break;
#if VERSION == VERSION_JPN
    default:
        font_printf(profile_chara_name(rob_chara_names, car));
        font_set_pos(x - font_get_max_width(profile_chara_name(rob_chara_names_japanese, car)), 93.388237f);
#else
    case LANGUAGE_ENGLISH:
    default:
        font_printf(profile_chara_name(rob_chara_names, car));
        font_set_pos(x - font_get_max_width(profile_chara_name(rob_chara_names, car)), 93.388237f);
#endif
        break;
    }
    font_set_scale(0.76862746f, 0.76862746f);
    font_print("\201\364");
}

void profile_draw_selection_footer(s16 car) {
    FontDrawPacket packet;
    f32 alpha;
    f32 ratio;
    f32 first_half_ratio;
    f32 second_half_ratio;
    s16 height;

    if (profile_state.anim_flags & 0x80000000) {
        ratio = profile_state.anim_timer / (profile_state.anim_duration / 2.0f);
        first_half_ratio = CLAMP_LOW_FIRST(ratio, 0.0f, 1.0f);
        ratio = (profile_state.anim_timer - profile_state.anim_duration / 2.0f) / (profile_state.anim_duration / 2.0f);
        second_half_ratio = CLAMP_LOW_FIRST(ratio, 0.0f, 1.0f);
        if (profile_state.anim_flags & 0x10000000) {
            alpha = second_half_ratio;
            height = (32.0f + 28.0f * first_half_ratio);
        } else if (profile_state.anim_flags & 0x08000000) {
            height = (32.0f + 28.0f * (1.0f - second_half_ratio));
            alpha = 1.0f - first_half_ratio;
        } else {
            alpha = 1.0f;
            height = 60;
        }
    } else {
        height = 60;
        alpha = 1.0f;
    }

    packet = sprite_default_packet;
    packet.image = IMAGE_PANEL;
    packet.x = 69.0f;
    packet.y = 338.0f;
    packet.z = 10.0f;
    packet.alpha = 0.6f;
    sprite_draw_nine_slice_margins(&packet, 504.0f, height, 5.0f, 5.0f, 24.0f, 8.0f);

    font_reset();
    font_set_type(5);
    font_enable_flags(0x80000000);
    font_set_vertex_callback((FontVertexCallback)sprite_skew_callback);
    font_set_vertex_callback_param(5.0f);
    font_set_scale(0.7777778f, 0.7777778f);
    font_enable_uppercase();
#if VERSION == VERSION_PAL
    font_disable_uppercase();
#endif
    {
        FontColor color = { 0xFF, 0xFF, 0x00, 0x00 };
        font_set_color(color);
    }
    font_set_pos(79.0f, 343.0f);
    font_set_z(5.0f);
#if VERSION == VERSION_PAL
    font_printf_fit_width(65.0f, profile_texts[0][profile_state.language]);
    font_set_pos(155.0f, 343.0f);
    font_enable_uppercase();
    font_printf_fit_width(255.0f, profile_texts[1][profile_state.language]);
#else
    font_printf(profile_texts[0][profile_state.language]);
    font_set_pos(155.0f, 343.0f);
    font_printf(profile_texts[1][profile_state.language]);
#endif

    font_reset();
    font_set_type(5);
    font_enable_flags(0x80000000);
    font_set_vertex_callback((FontVertexCallback)sprite_skew_callback);
    font_set_vertex_callback_param(5.0f);
    font_set_scale(1.4444444f, 1.4444444f);
    font_enable_uppercase();
    font_set_alpha(alpha);
    font_set_pos(79.0f, 365.0f);
    font_printf("%02d", (car == CAR_DARKS) ? 0 : ((car > 30) ? car : car + 1));
    font_set_pos(155.0f, 365.0f);
#if VERSION != VERSION_JPN
    if (car == CAR_LWY) {
        font_disable_uppercase();
    }
#endif
    font_printf(rob_chara_names[sels_get_car_chara_id(car)]);
}

void profile_draw_machine_emblem_panel(s16 car, s16 x, s16 y) {
    FontDrawPacket packet;
    char name[64];
    f32 alpha;
    f32 ratio;
    f32 first_half_ratio;
    f32 second_half_ratio;
    s16 height;

    if (profile_state.anim_flags & 0x80000000) {
        ratio = profile_state.anim_timer / (profile_state.anim_duration / 2.0f);
        first_half_ratio = CLAMP_LOW_FIRST(ratio, 0.0f, 1.0f);
        ratio = (profile_state.anim_timer - profile_state.anim_duration / 2.0f) / (profile_state.anim_duration / 2.0f);
        second_half_ratio = CLAMP_LOW_FIRST(ratio, 0.0f, 1.0f);
        if (profile_state.anim_flags & 0x10000000) {
            alpha = second_half_ratio;
            height = (32.0f + 44.0f * first_half_ratio);
        } else if (profile_state.anim_flags & 0x08000000) {
            height = (32.0f + 44.0f * (1.0f - second_half_ratio));
            alpha = 1.0f - first_half_ratio;
        } else {
            alpha = 1.0f;
            height = 76;
        }
    } else {
        height = 76;
        alpha = 1.0f;
    }

    packet = sprite_default_packet;
    packet.image = IMAGE_PANEL;
    packet.x = x;
    packet.y = y;
    packet.z = 1.0f;
    packet.alpha = 0.6f;
    sprite_draw_nine_slice_margins(&packet, 248.0f, height, 5.0f, 5.0f, 24.0f, 8.0f);

    font_reset();
    font_set_type(5);
    font_enable_flags(0x80000000);
    font_set_vertex_callback((FontVertexCallback)sprite_skew_callback);
    font_set_vertex_callback_param(5.0f);
    font_set_scale(0.7777778f, 0.7777778f);
    font_enable_uppercase();
    font_set_alpha(1.0f);
    font_set_pos(x + 10, y + 5);
    {
        FontColor color = { 0xFF, 0xFF, 0x00, 0x00 };
        font_set_color(color);
    }
    font_set_z(0.5f);
    font_printf(profile_texts[5][profile_state.language]);

    packet = sprite_default_packet;
    packet.image = profile_machine_emblem_images[car];
    packet.x = x + 124;
    packet.y = y + 41;
#if VERSION != VERSION_JPN
    if (profile_state.language != LANGUAGE_JAPANESE) {
        packet.y += 6.0f;
    }
#endif
    packet.z = 0.5f;
    packet.alpha = alpha;
    packet.flags = 10;
    SprToBuf(&packet);

    if (profile_state.language == LANGUAGE_JAPANESE) {
        font_reset();
        font_enable_flags(0x80000000);
        font_set_style(2);
        font_set_scale(0.5f, 0.5f);
        font_set_align(9);
        font_set_pos(x + 124, y + 64);
        font_set_alpha(alpha);
        font_set_z(0.5f);
        font_printf(car_get_name(car, profile_state.language, name));
    }
}

void profile_draw_pilot_bio_panel(s16 car) {
    FontDrawPacket packet;
    f32 alpha;
    f32 offset;
    f32 progress;
    s16 shift;
    s16 height;
    f32 half;
    f32 t;
    f32 pulse;

    offset = profile_state.bio_scroll_line * -22;
    shift = 0;
    if (screen_is_wide()) {
        shift = 94;
    }
    t = screen_get_xfb_height() / 480.0f;
    profile_scissor_rect.width = 520;
    profile_scissor_rect.y = 142.0f * t;
    profile_scissor_rect.x = 0;
    profile_scissor_rect.height = VERSION_SELECT(206, 206, 198);
    if ((profile_state.anim_flags & 0x80000000) && (profile_state.anim_flags & 0x02000000)) {
        progress = CLAMP_LOW_FIRST((f32)profile_state.anim_timer / profile_state.anim_duration, 0.0f, 1.0f);
        if (profile_state.anim_duration > 0) {
            offset = ((profile_state.bio_scroll_line - 1) * -22) - 22.0f * progress;
        } else {
            offset = 22.0f * progress + ((profile_state.bio_scroll_line + 1) * -22);
        }
    } else {
        progress = 1.0f;
    }
    if (profile_state.anim_flags & 0x80000000) {
        if (profile_state.anim_flags & 0x10000000) {
            t = CLAMP_LOW_FIRST(profile_state.anim_timer / (profile_state.anim_duration / 2.0f), 0.0f, 1.0f);
            half = profile_state.anim_duration / 2.0f;
            height = 32.0f + 236.0f * t;
            alpha = CLAMP_LOW_FIRST((profile_state.anim_timer - half) / half, 0.0f, 1.0f);
        } else if (profile_state.anim_flags & 0x08000000) {
            half = profile_state.anim_duration / 2.0f;
            t = CLAMP_LOW_FIRST((profile_state.anim_timer - half) / half, 0.0f, 1.0f);
            height = 32.0f + 236.0f * (1.0f - t);
            alpha = 1.0f - CLAMP_LOW_FIRST(profile_state.anim_timer / half, 0.0f, 1.0f);
        } else {
            alpha = 1.0f;
            height = 268;
        }
    } else {
        height = 268;
        alpha = 1.0f;
    }
    packet = sprite_default_packet;
    packet.image = IMAGE_PANEL;
    packet.x = 24 - shift;
    packet.y = 102.0f;
    packet.z = 1.0f;
    packet.alpha = 0.6f;
    sprite_draw_nine_slice_margins(&packet, 248.0f, height, 5.0f, 5.0f, 24.0f, 8.0f);
    font_reset();
    font_set_type(5);
    font_enable_flags(0x80000000);
    font_set_vertex_callback((FontVertexCallback)sprite_skew_callback);
    font_set_vertex_callback_param(5.0f);
    font_set_scale(0.7777778f, 0.7777778f);
    font_enable_uppercase();
    font_set_alpha(1.0f);
    font_set_pos(34 - shift, 107.0f);
    {
        FontColor color = { 0xFF, 0xFF, 0x00, 0x00 };
        font_set_color(color);
    }
    font_set_z(0.5f);
#if VERSION == VERSION_PAL
    font_printf_fit_width(225.0f, profile_texts[4][profile_state.language]);
#else
    font_printf(profile_texts[4][profile_state.language]);
#endif
    font_reset();
    font_enable_flags(0x80000000);
    font_set_style(2);
    font_set_scale(0.625f, 0.625f);
#if VERSION == VERSION_PAL
    switch (profile_state.language) {
    case LANGUAGE_JAPANESE:
        break;
    case LANGUAGE_ENGLISH:
    default:
        font_set_space_scale(0.5f);
        break;
    }
#elif VERSION != VERSION_JPN
    switch (profile_state.language) {
    case LANGUAGE_ENGLISH:
        font_set_space_scale(0.5f);
        break;
    case LANGUAGE_JAPANESE:
    default:
        break;
    }
#endif
    font_set_pos(34 - shift, 141.0f + offset);
    font_set_alpha(alpha);
    font_set_z(0.5f);
    font_set_vertex_callback((FontVertexCallback)profile_set_scissor);
    font_set_spacing(0.0f, 7.0f);
    font_print(profile_bio_buffer.biographies[car][profile_state.language]);
    if (profile_state.bio_scroll_line != 0) {
        pulse = mathutil_sin(182.04445f * (180.0f * progress));
        if (profile_state.anim_duration > 0) {
            pulse = 0.0f;
        }
        packet = sprite_default_packet;
        packet.image = IMAGE_SCROLL_ARROWS;
        packet.x = 144 - shift;
        packet.y = 134.0f;
        packet.z = 0.1f;
        packet.alpha = CLAMP_LOW_FIRST(alpha - 0.5f * pulse, 0.0f, 1.0f);
        packet.flags = 10;
        packet.scale_x *= 0.7529412f + 0.3f * pulse;
        packet.scale_y *= 0.7529412f + 0.3f * pulse;
        sprite_set_image_rect(&packet, packet.image, 0, 0, 20, bitmap_get_image_height(packet.image));
        SprToBuf(&packet);
    }
    if (profile_bio_line_count[0] - 10 - profile_state.bio_scroll_line > 0) {
        pulse = mathutil_sin(182.04445f * (180.0f * progress));
        if (profile_state.anim_duration < 0) {
            pulse = 0.0f;
        }
        packet = sprite_default_packet;
        packet.image = IMAGE_SCROLL_ARROWS;
        packet.x = 144 - shift;
        packet.y = 360.0f;
        packet.z = 0.1f;
        packet.alpha = CLAMP_LOW_FIRST(alpha - 0.5f * pulse, 0.0f, 1.0f);
        packet.flags = 10;
        packet.scale_x *= 0.7529412f + 0.3f * pulse;
        packet.scale_y *= 0.7529412f + 0.3f * pulse;
        sprite_set_image_rect(&packet, packet.image, 20, 0, 20, bitmap_get_image_height(packet.image));
        SprToBuf(&packet);
    }
}

#define LABEL(row) profile_caption(profile_texts[row], profile_state.language)

/* a part letter of .data 0x416B8 (1 A to 5 E) as the odd grade parts_get_grade_name prints; any other value keeps the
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
void profile_draw_machine_specs_panel(s16 car)
#else
void profile_draw_machine_specs_panel(s16 car, s16 x, s16 y)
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
    font_reset();
    font_enable_flags(0x80000000);
    font_set_style(2);
    font_set_scale(0.5f, 0.5f);
    labelWidth = MAX(font_get_max_width(LABEL(11)), font_get_max_width(LABEL(12)));
    labelWidth = MAX(labelWidth, font_get_max_width(LABEL(13)));
    labelWidth = MAX(labelWidth, font_get_max_width(LABEL(14)));
    labelWidth = MAX(labelWidth, font_get_max_width(LABEL(15)));
    labelWidth = MAX(labelWidth, font_get_max_width(LABEL(16)));
#endif
    valueWidth = MAX(font_get_max_width(profile_machine_texts[car]->maker[profile_state.language]), font_get_max_width(profile_machine_texts[car]->engine[profile_state.language]));
#if VERSION == VERSION_JPN
    shift = 0;
#else
    valueWidth = MAX(valueWidth, font_get_max_width("1000kg"));
#endif
    if (screen_is_wide()) {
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
    if (car == CAR_SMOON && (profile_state.language == LANGUAGE_GERMAN || profile_state.language == LANGUAGE_SPANISH)) {
        height += 12.0f;
    }
#endif
    if (profile_state.anim_flags & 0x80000000) {
        if (profile_state.anim_flags & 0x10000000) {
            t = CLAMP_LOW_FIRST(profile_state.anim_timer / (profile_state.anim_duration / 2.0f), 0.0f, 1.0f);
            half = profile_state.anim_duration / 2.0f;
            h = 17.0f + SPEC_TEXT_HEIGHT * t;
            alpha = CLAMP_LOW_FIRST((profile_state.anim_timer - half) / half, 0.0f, 1.0f);
        } else if (profile_state.anim_flags & 0x08000000) {
            half = profile_state.anim_duration / 2.0f;
            t = CLAMP_LOW_FIRST((profile_state.anim_timer - half) / half, 0.0f, 1.0f);
            h = 17.0f + SPEC_TEXT_HEIGHT * (1.0f - t);
            alpha = 1.0f - CLAMP_LOW_FIRST(profile_state.anim_timer / half, 0.0f, 1.0f);
        } else {
            h = height;
            alpha = 1.0f;
        }
    } else {
        h = height;
        alpha = 1.0f;
    }
    packet = sprite_default_packet;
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
    sprite_draw_nine_slice(&packet, width, (s16)h, 8.0f, 8.0f);
#if VERSION == VERSION_JPN
    font_reset();
    font_enable_flags(0x80000000);
    font_set_style(2);
    font_set_scale(0.5f, 0.5f);
    font_set_alpha(alpha);
    left = 10.0f + left;
    font_set_pos(left + shift, 375.0f);
    font_printf("%s\n", profile_texts[11][profile_state.language]);
    font_printf("%s\n", profile_texts[12][profile_state.language]);
    font_printf("%s\n", profile_texts[13][profile_state.language]);
    font_printf("%s\n", profile_texts[14][profile_state.language]);
    font_printf("%s\n", profile_texts[15][profile_state.language]);
    font_printf("%s\n", profile_texts[16][profile_state.language]);
    font_set_pos(90.0f + left + shift, 375.0f);
#else
    font_set_alpha(alpha);
    innerTop = 10.0f + top;
    innerLeft = 10.0f + left;
    font_set_pos(shift + innerLeft, innerTop);
#if VERSION == VERSION_PAL
    if (car == CAR_SMOON && (profile_state.language == LANGUAGE_GERMAN || profile_state.language == LANGUAGE_SPANISH)) {
        font_printf("%s\n\n", LABEL(11));
    } else {
        font_printf("%s\n", LABEL(11));
    }
#else
    font_printf("%s\n", LABEL(11));
#endif
    font_printf("%s\n", LABEL(12));
    font_printf("%s\n", LABEL(13));
    font_printf("%s\n", LABEL(14));
    font_printf("%s\n", LABEL(15));
    font_printf("%s\n", LABEL(16));
    font_set_pos(shift + (19.0f + (labelWidth + innerLeft)), innerTop);
#endif
    font_printf("%s\n", profile_machine_texts[car]->maker[profile_state.language]);
    font_printf("%s\n", profile_machine_texts[car]->engine[profile_state.language]);
    font_printf("%4dkg\n", (s16)machine_parameters.entries[car].weight);
    {
        FontColor color = { 0xFF, 0xFF, 0x00, 0x00 };
        font_set_color(color);
    }
    SET_GRADE(sels_stock_car_ratings[car][0]);
    font_printf("%s\n", parts_get_grade_name(grade, buffer, profile_state.language));
    SET_GRADE(sels_stock_car_ratings[car][1]);
    font_printf("%s\n", parts_get_grade_name(grade, buffer, profile_state.language));
    SET_GRADE(sels_stock_car_ratings[car][2]);
    font_printf("%s\n", parts_get_grade_name(grade, buffer, profile_state.language));
}

static inline f32 profile_float(s16 value) {
    return value;
}

static inline s32 profile_pilot_number(s16 pilot) {
    return pilot == 30 ? 0 : (pilot > 30 ? pilot : pilot + 1);
}

static inline void profile_digit(FontDrawPacket *packet, u32 image, s32 number, int tens) {
    s16 digit = tens ? number / 10 : number % 10;
    sprite_set_cell(packet, image, digit % 10, digit / 10);
}

void profile_draw_pilot_card(s16 car, s32 x, s32 y, s32 z, f32 alpha, f32 scale, f32 portraitScale) {
    s32 number;
    s16 i;
    f32 top;
    f32 ratio;
    char buffer[64];
    FontDrawPacket packet;

    packet = sprite_default_packet;
    packet.image = 0x8919;
    packet.x = (s16)x;
    packet.y = (s16)y;
    packet.z = (s16)z;
    packet.alpha = alpha;
    packet.flags = 0x0400000F;
    packet.vertex_callback = (FontVertexCallback)profile_set_scissor;
    packet.color = (GXColor){ 0x00, 0xFF, 0xFF, 0x00 };
    packet.scale_x *= scale;
    packet.scale_y *= scale;
    SprToBuf(&packet);
    packet = sprite_default_packet;
    packet.image = 0x8919;
    packet.x = (s16)x;
    packet.y = (s16)y;
    packet.z = (s16)z;
    packet.alpha = alpha;
    packet.flags = 0x0408000D;
    packet.vertex_callback = (FontVertexCallback)profile_set_scissor;
    packet.color = (GXColor){ 0x00, 0xFF, 0xFF, 0x00 };
    packet.scale_x *= scale;
    packet.scale_y *= scale;
    SprToBuf(&packet);
    packet = sprite_default_packet;
    packet.image = 0x8919;
    packet.x = (s16)x;
    packet.y = (s16)y;
    packet.z = (s16)z;
    packet.alpha = alpha;
    packet.flags = 0x04100007;
    packet.vertex_callback = (FontVertexCallback)profile_set_scissor;
    packet.color = (GXColor){ 0x00, 0xFF, 0xFF, 0x00 };
    packet.scale_x *= scale;
    packet.scale_y *= scale;
    SprToBuf(&packet);
    packet = sprite_default_packet;
    packet.image = 0x8919;
    packet.x = (s16)x;
    packet.y = (s16)y;
    packet.z = (s16)z;
    packet.alpha = alpha;
    packet.flags = 0x04180005;
    packet.vertex_callback = (FontVertexCallback)profile_set_scissor;
    packet.color = (GXColor){ 0x00, 0xFF, 0xFF, 0x00 };
    packet.scale_x *= scale;
    packet.scale_y *= scale;
    SprToBuf(&packet);
    packet = sprite_default_packet;
    packet.image = profile_pilot_portrait_images[sels_get_car_chara_id(car)][profile_state.color];
    packet.x = (s16)x;
    packet.y = (s16)y;
    packet.z = (s16)z - 1;
    packet.alpha = alpha;
    packet.flags = 0x0400000A;
    packet.vertex_callback = (FontVertexCallback)profile_set_scissor;
    packet.scale_x *= 0.75f;
    packet.scale_y *= 0.75f;
    packet.scale_x *= portraitScale;
    packet.scale_y *= portraitScale;
    SprToBuf(&packet);
    number = profile_pilot_number(car);
    packet = sprite_default_packet;
    packet.image = 0x891A;
    packet.x = profile_float(x) - 37.0f * scale;
    top = profile_float(y) - 74.0f * scale;
    packet.y = top;
    packet.z = profile_float(z);
    packet.alpha = alpha;
    packet.flags = 0x04000005;
    packet.vertex_callback = (FontVertexCallback)profile_set_scissor;
    packet.color = (GXColor){ 0x00, 0xFF, 0xFF, 0x00 };
    packet.scale_x *= scale;
    packet.scale_y *= scale;
    sprite_set_cell_grid(0, 0, 12, 16, 10, 1);
    profile_digit(&packet, packet.image, number, 1);
    SprToBuf(&packet);
    number = profile_pilot_number(car);
    packet = sprite_default_packet;
    packet.image = 0x891A;
    packet.x = (s16)x - 26.0f * scale;
    packet.y = top;
    packet.z = (s16)z;
    packet.alpha = alpha;
    packet.flags = 0x04000005;
    packet.vertex_callback = (FontVertexCallback)profile_set_scissor;
    packet.color = (GXColor){ 0x00, 0xFF, 0xFF, 0x00 };
    packet.scale_x *= scale;
    packet.scale_y *= scale;
    sprite_set_cell_grid(0, 0, 12, 16, 10, 1);
    profile_digit(&packet, packet.image, number, 0);
    SprToBuf(&packet);

    font_reset();
    font_set_type(9);
    font_set_align(1);
    font_set_pos((s16)x, (s16)y + 63.0f * scale);
    font_set_z((s16)z);
    font_enable_uppercase();
    font_set_alpha(alpha);
    {
        FontColor color = { 0x00, 0xFF, 0xFF, 0x00 };
        font_set_color(color);
    }
    font_set_vertex_callback((FontVertexCallback)profile_set_scissor);
    for (i = 0; i < strlen(rob_chara_names[sels_get_car_chara_id(car)]); i++) {
        if ((u8)rob_chara_names[sels_get_car_chara_id(car)][i] == '&') {
            buffer[i] = '_';
        } else if ((u8)rob_chara_names[sels_get_car_chara_id(car)][i] == 0x8145U) {
            buffer[i] = '^';
        } else if ((u8)rob_chara_names[sels_get_car_chara_id(car)][i] == '-') {
            buffer[i] = '\\';
        } else if ((u8)rob_chara_names[sels_get_car_chara_id(car)][i] == '.') {
            buffer[i] = '[';
        } else {
            buffer[i] = rob_chara_names[sels_get_car_chara_id(car)][i];
        }
    }
    buffer[i] = 0;
    ratio = 70.0f / font_get_width(buffer);
    if (ratio < 1.0f) {
        ratio = 70.0f / font_get_width(buffer);
    } else {
        ratio = 1.0f;
    }
    font_set_scale(ratio, 1.0f);
    font_printf("%s\n", buffer);
}

#define RATIO() ((f32)profile_state.anim_timer / (f32)profile_state.anim_duration)

void ProfileMenuDisp(void *context) {
    struct ProfileState *state;
    f32 scale;
    u32 flags;
    f32 card_scale;
    u32 active;
    f32 alpha;
    f32 portrait_scale;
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

    scale = screen_get_xfb_height() / 480.0f;
    if (screen_is_wide()) {
        profile_scissor_rect.width = 373;
        if (game_progress_count_owned_cars() < 5) {
            profile_scissor_rect.width = 220;
        }
    } else {
        profile_scissor_rect.width = 520;
        if (game_progress_count_owned_cars() < 5) {
            profile_scissor_rect.width = 290;
        }
    }
    profile_scissor_rect.x = 320.0f - (profile_scissor_rect.width / 2.0f);
    profile_scissor_rect.height = 201;
    profile_scissor_rect.y = (216.0f - (profile_scissor_rect.height / 2.0f)) * scale;
    state = &profile_state;
    flags = state->anim_flags;
    active = flags & 0x80000000;
    if (!active || !(flags & 0x10000000)) {
        packet = sprite_default_packet;
        packet.image = 0x890D;
        packet.x = 320.0f;
        packet.y = 122.0f;
        packet.z = 200.0f;
        packet.flags = 0x10000A;
        packet.color = (GXColor){ 0x00, 0xFF, 0xFF, 0x00 };
        if (active && (flags & 0x60000000)) {
            sine = mathutil_sin(182.04445f * (180.0f * RATIO()));
            packet.scale_x *= 1.0f + 0.5f * sine;
            packet.scale_y *= 1.0f + 0.5f * sine;
            packet.alpha = 1.0f - (0.5f * sine);
        }
        SprToBuf(&packet);
        packet = sprite_default_packet;
        packet.image = 0x890D;
        packet.x = 320.0f;
        packet.y = 304.0f;
        packet.z = 200.0f;
        packet.flags = 10;
        packet.color = (GXColor){ 0x00, 0xFF, 0xFF, 0x00 };
        if ((state->anim_flags & 0x80000000) && (state->anim_flags & 0x60000000)) {
            sine = mathutil_sin(182.04445f * (180.0f * RATIO()));
            packet.scale_x *= 1.0f + 0.5f * sine;
            packet.scale_y *= 1.0f + 0.5f * sine;
            packet.alpha = 1.0f - (0.5f * sine);
        }
        SprToBuf(&packet);
        packet = sprite_default_packet;
        packet.image = 0x8900;
        packet.x = 40.0f;
        packet.y = 216.0f;
        packet.z = 200.0f;
        packet.flags = 0x8000A;
        packet.color = (GXColor){ 0x00, 0xFF, 0xFF, 0x00 };
        if ((state->anim_flags & 0x80000000) && (state->anim_flags & 0x60000000)) {
            sine = mathutil_sin(182.04445f * (180.0f * RATIO()));
            packet.scale_x *= 1.0f + 0.3f * sine;
            packet.scale_y *= 1.0f + 0.3f * sine;
            packet.alpha = 1.0f - 0.5f * sine;
        }
        SprToBuf(&packet);
        packet = sprite_default_packet;
        packet.image = 0x8900;
        packet.x = 600.0f;
        packet.y = 216.0f;
        packet.z = 200.0f;
        packet.flags = 10;
        packet.color = (GXColor){ 0x00, 0xFF, 0xFF, 0x00 };
        if ((state->anim_flags & 0x80000000) && (state->anim_flags & 0x60000000)) {
            sine = mathutil_sin(182.04445f * (180.0f * RATIO()));
            packet.scale_x *= 1.0f + 0.3f * sine;
            packet.scale_y *= 1.0f + 0.3f * sine;
            packet.alpha = 1.0f - 0.5f * sine;
        }
        SprToBuf(&packet);
    }

    card_scale = 1.0f;
    offset = 0;
    flags = state->anim_flags;
    portrait_scale = card_scale;
    alpha = card_scale;
    if (flags & 0x80000000) {
        f32 ratio = RATIO();
        if (flags & 0x10000000) {
            alpha *= ratio;
            selected = profile_state.car;
        } else if (flags & 0x60000000) {
            card_scale = 1.0f - 0.100000024f * ratio;
            alpha = 1.0f - 0.5f * ratio;
            portrait_scale = 1.0f - 0.33999997f * ratio;
            for (i = 0; i < 41; i++) {
                if (profile_pilot_list[i] == profile_state.car) {
                    index = i;
                    break;
                }
            }
            if (flags & 0x40000000) {
                offset = -102.0f * ratio;
                selected = profile_state.car;
                do {
                    next = index - 1;
                    last = profile_pilot_count - 1;
                    index = (next > last) ? 0 : ((next < 0) ? last : next);
                } while (game_progress_is_car_owned(profile_pilot_list[index]) == 0);
            } else if (flags & 0x20000000) {
                offset = 102.0f * ratio;
                selected = profile_state.car;
                do {
                    next = index + 1;
                    last = profile_pilot_count - 1;
                    index = (next > last) ? 0 : ((next < 0) ? last : next);
                } while (game_progress_is_car_owned(profile_pilot_list[index]) == 0);
            }
        }
    } else {
        selected = profile_state.car;
    }
    position = 0.0f;
    for (i = 0; i < 41; i++) {
        if (profile_pilot_list[i] == selected) {
            index = i;
            break;
        }
    }
    profile_draw_pilot_card(selected, 320.0f + offset, 216, 200, alpha, card_scale, portrait_scale);

    position -= 1.0f;
    flags = state->anim_flags;
    displacement = 102.0f * position;
    card_scale = 0.9f;
    alpha = 0.5f;
    portrait_scale = 0.66f;
    if (flags & 0x80000000) {
        f32 ratio = RATIO();
        if (flags & 0x10000000) {
            displacement *= ratio;
            alpha *= ratio;
        } else if (flags & 0x20000000) {
            card_scale += 0.100000024f * ratio;
            alpha += 0.5f * ratio;
            portrait_scale += 0.33999997f * ratio;
        }
    }
    neighbor = index - 1;
    if (neighbor < 0) {
        neighbor += profile_pilot_count;
    }
    profile_draw_pilot_card(profile_pilot_list[neighbor], 320.0f + displacement + offset, 216, 210, alpha, card_scale, portrait_scale);
    if (game_progress_count_owned_cars() >= 5) {
        position -= 1.0f;
        flags = state->anim_flags;
        displacement = 102.0f * position;
        alpha = 0.5f;
        portrait_scale = 0.66f;
        if ((flags & 0x80000000) && (flags & 0x10000000)) {
            f32 ratio = RATIO();
            displacement *= ratio;
            alpha *= ratio;
        }
        neighbor = index - 2;
        if (neighbor < 0) {
            neighbor += profile_pilot_count;
        }
        profile_draw_pilot_card(profile_pilot_list[neighbor], 320.0f + displacement + offset, 216, 220, alpha, 0.9f, portrait_scale);
        position -= 1.0f;
        flags = state->anim_flags;
        displacement = 102.0f * position;
        if ((flags & 0x80000000) && (flags & 0x10000000)) {
            f32 ratio = RATIO();
            displacement *= ratio;
            alpha *= ratio;
        }
        neighbor = index - 3;
        if (neighbor < 0) {
            neighbor += profile_pilot_count;
        }
        profile_draw_pilot_card(profile_pilot_list[neighbor], 320.0f + displacement + offset, 216, 220, alpha, 0.9f, portrait_scale);
    }

    flags = state->anim_flags;
    card_scale = 0.9f;
    alpha = 0.5f;
    position = 1.0f;
    displacement = 102.0f * position;
    if (flags & 0x80000000) {
        f32 ratio = RATIO();
        if (flags & 0x10000000) {
            displacement *= ratio;
            alpha *= ratio;
        } else if (flags & 0x40000000) {
            card_scale += 0.100000024f * ratio;
            alpha += 0.5f * ratio;
            portrait_scale = 0.66f + 0.33999997f * ratio;
        }
    }
    neighbor = index + 1;
    if (neighbor > profile_pilot_count - 1) {
        neighbor -= profile_pilot_count;
    }
    profile_draw_pilot_card(profile_pilot_list[neighbor], 320.0f + displacement + offset, 216, 210, alpha, card_scale, portrait_scale);
    if (game_progress_count_owned_cars() >= 5) {
        position += 1.0f;
        flags = state->anim_flags;
        displacement = 102.0f * position;
        alpha = 0.5f;
        if ((flags & 0x80000000) && (flags & 0x10000000)) {
            f32 ratio = RATIO();
            displacement *= ratio;
            alpha *= ratio;
        }
        neighbor = index + 2;
        if (neighbor > profile_pilot_count - 1) {
            neighbor -= profile_pilot_count;
        }
        profile_draw_pilot_card(profile_pilot_list[neighbor], 320.0f + displacement + offset, 216, 220, alpha, 0.9f, 0.66f);
        position += 1.0f;
        flags = state->anim_flags;
        displacement = 102.0f * position;
        if ((flags & 0x80000000) && (flags & 0x10000000)) {
            f32 ratio = RATIO();
            displacement *= ratio;
            alpha *= ratio;
        }
        neighbor = index + 3;
        if (neighbor > profile_pilot_count - 1) {
            neighbor -= profile_pilot_count;
        }
        profile_draw_pilot_card(profile_pilot_list[neighbor], 320.0f + displacement + offset, 216, 220, alpha, 0.9f, 0.66f);
    }

    state = &profile_state;
    sels_disp_message_bar_full(profile_texts[3][state->language]);
    font_reset();
    font_set_type(5);
    font_enable_flags(0x80000000);
    font_set_vertex_callback((FontVertexCallback)sprite_skew_callback);
    font_set_vertex_callback_param(5.0f);
    font_set_scale(0.8888889f, 0.8888889f);
    font_enable_uppercase();
    font_set_pos(69.0f, 79.0f);
    {
        FontColor color = { 0x00, 0xFF, 0xFF, 0x00 };
        font_set_color(color);
    }
    font_set_alpha(1.0f);
    font_printf(profile_texts[2][state->language]);
    packet = sprite_default_packet;
    packet.image = 18;
    packet.x = 69.0f;
    packet.y = 95.0f;
    packet.z = 10.0f;
    packet.color = (GXColor){ 0x00, 0xFF, 0xFF, 0x00 };
    packet.scale_x = 504.0f / bitmap_get_image_width(18);
    packet.scale_y = 2.0f / bitmap_get_image_height(packet.image);
    packet.alpha = 0.6f;
    SprToBuf(&packet);
    SelS_DispPolygonBG((void *)1);
    SelS_DispSpriteBG();
    sels_disp_button_guide(VERSION_SELECT(0x28000000, 0x24000000, 0x28000000));
    packet = sprite_default_packet;
    packet.image = VERSION_SELECT(0x9301, 0x9301, 0x9300);
    packet.x = 47.0f;
    packet.y = 16.0f;
    packet.z = 10.0f;
    SprToBuf(&packet);
    profile_draw_selection_footer(profile_state.car);
}

typedef struct ProfileTurntableView {
    u8 pad_00[0x0C];
    s16 machine_index;
    u8 pad_0E[0x02];
    u8 camera_eye[0x0C];
    u8 camera_look_at[0x0C];
    s16 rot_x;
} ProfileTurntableView;

s32 profile_turntable_machine_view_callback(void *context) {
    ProfileTurntableView *obj = context;
    void *model;

    mathutil_mtxA_from_view_look_at_roll(obj->camera_eye, obj->camera_look_at, 0);
    mathutil_mtxA_to_mtxB();
    CalcSingleLight(&light_menu_def);
    mathutil_mtxA_from_identity();
    mathutil_mtxA_rotate_x((s32)(182.04445f * obj->rot_x));
    mathutil_mtxA_rotate_y((s32)(182.04445f * (game_frame_count % 360)));
    mathutil_mtxA_scale_uniform(2.0f);
    mathutil_mtxA_to_mtx(av_system_mathutil_data->scratchMtx);
    mathutil_mtxA_from_mtxB_mult_right(av_system_mathutil_data->scratchMtx);
    gxutil_load_pos_nrm_mtxA();
    model = &profile_machines[obj->machine_index];
    car_draw(model, 0, model, 0, profile_state.color & 0xFF, 1.0f);
    return 0;
}

s32 profile_pilot_view_callback(void *context) {
    struct ProfileState *obj = context;
    s16 i;

    mathutil_mtxA_from_view_look_at_roll(&obj->pilot_eye_x, &obj->pilot_target_x, 0);
    mathutil_mtxA_to_mtxB();
    CalcSingleLight(&light_menu_def);
    {
        ProfileVec origin = { 0.0f, 0.0f, 0.0f };
        mathutil_mtxA_from_translate(&origin);
    }
    mathutil_mtxA_to_mtx(av_system_mathutil_data->scratchMtx);
    mathutil_mtxA_from_mtxB_mult_right(av_system_mathutil_data->scratchMtx);
    gxutil_load_pos_nrm_mtxA();
    obj->pilot.rob.pos.x = 0.0f;
    obj->pilot.rob.pos.y = 0.0f;
    obj->pilot.rob.pos.z = 0.0f;
    rob_set_color(&obj->pilot.rob, profile_state.color);
    rob_draw(&obj->pilot.rob);
    i = 0;
    while (i < sels_get_partner_num(obj->car)) {
        obj->partners[i].rob.pos.x = 0.0f;
        obj->partners[i].rob.pos.y = 0.0f;
        obj->partners[i].rob.pos.z = 0.0f;
        rob_set_color(&obj->partners[i].rob, profile_state.color);
        rob_draw(&obj->partners[i].rob);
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

    if ((profile_state.anim_flags & 0x80000000) != 0 && (profile_state.anim_flags & 0x04000000) != 0) {
        fade = profile_clamp01(profile_state.anim_timer / (profile_state.anim_duration / 2.0f));
        packet = sprite_default_packet;
        packet.x = 440.0f;
        packet.y = 484.0f;
        packet.z = 3.0f;
        packet.alpha = fade;
        packet.flags = 14;
        render_view_draw_as_sprite(&profile_render_views[1], &packet, (RenderViewCallback)profile_pilot_view_callback, &profile_state);
        packet = sprite_default_packet;
        packet.image = profile_pilot_portrait_images[sels_get_car_chara_id(profile_state.car)][profile_state.color];
        packet.x = 440.0f;
        packet.y = 456.0f;
        packet.z = 2.0f;
        packet.alpha = 1.0f - fade;
        packet.flags = 14;
        packet.scale_x *= 1.6f;
        packet.scale_y *= 1.6f;
        SprToBuf(&packet);
        return;
    }
    if (profile_state.rob_load_state == 4) {
        packet = sprite_default_packet;
        packet.x = 440.0f;
        packet.y = 484.0f;
        packet.z = 3.0f;
        packet.alpha = 1.0f;
        packet.flags = 14;
        render_view_draw_as_sprite(&profile_render_views[1], &packet, (RenderViewCallback)profile_pilot_view_callback, &profile_state);
        return;
    }
    packet = sprite_default_packet;
    packet.image = profile_pilot_portrait_images[sels_get_car_chara_id(profile_state.car)][profile_state.color];
    packet.x = 440.0f;
    packet.y = 456.0f;
    packet.z = 2.0f;
    packet.alpha = 1.0f;
    packet.flags = 14;
    packet.scale_x *= 1.6f;
    packet.scale_y *= 1.6f;
    SprToBuf(&packet);
}

void DriverProfileDisp(void *context) {
#if VERSION != VERSION_JPN
    s16 x;
#endif
    FontDrawPacket packet;

    packet = sprite_default_packet;
    packet.x = 320.0f;
    packet.y = 240.0f + sels_car_view_y_offsets[profile_state.car];
    packet.z = 300.0f;
    packet.flags = 10;
    render_view_draw_as_sprite(profile_render_views, &packet, (RenderViewCallback)profile_turntable_machine_view_callback, &profile_state);
    profile_draw_pilot_portrait_or_model();
    SelS_DispPolygonBG(NULL);
    profile_draw_title_bar(profile_state.car);
    font_reset();
    font_enable_flags(0x80000000);
    font_set_style(2);
    font_set_scale(0.5f, 0.5f);
    font_set_align(8);
    font_set_alpha(1.0f);
#if VERSION == VERSION_JPN
    if (screen_is_wide()) {
        font_set_pos(612.0f, 56.0f);
    } else {
        font_set_pos(518.0f, 56.0f);
    }
    font_set_z(5.0f);
    font_set_scale(0.6666667f, 0.6666667f);
    font_printf("c0x83b4");
    font_set_scale(0.5f, 0.5f);
    if (screen_is_wide()) {
        font_set_pos(628.0f, 56.0f);
    } else {
        font_set_pos(534.0f, 56.0f);
    }
    font_printf(profile_texts[6][profile_state.language]);

    if (game_progress_is_ending_movie_unlocked(profile_state.car) == 1) {
        if (screen_is_wide()) {
            font_set_pos(612.0f, 74.0f);
        } else {
            font_set_pos(518.0f, 74.0f);
        }
        font_set_scale(0.6666667f, 0.6666667f);
        font_printf("c0x83b2");
        font_set_scale(0.5f, 0.5f);
        if (screen_is_wide()) {
            font_set_pos(628.0f, 74.0f);
        } else {
            font_set_pos(534.0f, 74.0f);
        }
        font_printf(profile_texts[7][profile_state.language]);
    }

#else
    font_set_scale(0.5f, 0.5f);

    x = 629 - (s32)MAX(font_get_max_width(profile_caption(profile_texts[6], profile_state.language)), font_get_max_width(profile_caption(profile_texts[7], profile_state.language)));
    if (screen_is_wide()) {
        x += 94;
    }

    font_set_pos(x - 20, 56.0f);
    font_set_z(5.0f);
    font_set_scale(0.6666667f, 0.6666667f);
    font_printf("c0x83b4");
    font_set_scale(0.5f, 0.5f);
    font_set_pos(x, 56.0f);
    font_printf(profile_caption(profile_texts[6], profile_state.language));

    if (game_progress_is_ending_movie_unlocked(profile_state.car) == 1) {
        font_set_pos(x - 20, 74.0f);
        font_set_scale(0.6666667f, 0.6666667f);
        font_printf("c0x83b2");
        font_set_scale(0.5f, 0.5f);
        font_set_pos(x, 74.0f);
        font_printf(profile_caption(profile_texts[7], profile_state.language));
    }

#endif
    if (screen_is_wide()) {
        profile_draw_machine_emblem_panel(profile_state.car, -70, 380);
    } else {
        profile_draw_machine_emblem_panel(profile_state.car, 24, 380);
    }
    profile_draw_pilot_bio_panel(profile_state.car);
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

typedef struct ProfileMachinePreviewView {
    u8 pad_00[0x0C];
    s16 machine_index;
    u8 pad_0E[0x02];
    u8 camera_eye[0x0C];
    u8 camera_look_at[0x0C];
    s16 rot_x;
    s16 rot_y;
} ProfileMachinePreviewView;

s32 profile_machine_preview_view_callback(void *context) {
    ProfileMachinePreviewView *obj = context;
    ProfileVec offset = { 0.0f, 0.0f, 0.0f };
    void *model;

    offset.y = -profile_get_machine_model_height(obj->machine_index);
    mathutil_mtxA_from_view_look_at_roll(obj->camera_eye, obj->camera_look_at, 0);
    mathutil_mtxA_to_mtxB();
    CalcSingleLight(&light_menu_def);
    mathutil_mtxA_from_identity();
    mathutil_mtxA_rotate_x((s32)(182.04445f * obj->rot_x));
    mathutil_mtxA_rotate_y((s32)(182.04445f * obj->rot_y));
    mathutil_mtxA_translate(&offset);
    mathutil_mtxA_scale_uniform(2.0f);
    mathutil_mtxA_to_mtx(av_system_mathutil_data->scratchMtx);
    mathutil_mtxA_from_mtxB_mult_right(av_system_mathutil_data->scratchMtx);
    gxutil_load_pos_nrm_mtxA();
    model = &profile_machines[obj->machine_index];
    car_draw(model, 0, model, 0, profile_state.color & 0xFF, 1.0f);
    return 0;
}

void MachineProfileDisp(void *context) {
    FontDrawPacket packet;

    packet = sprite_default_packet;
    packet.x = 320.0f;
    packet.y = 240.0f;
    packet.z = 300.0f;
    if (screen_is_wide() != 0) {
        packet.scale_x *= 1.34f;
        packet.scale_y *= 1.34f;
    }
    packet.flags = 10;
    render_view_draw_as_sprite(profile_render_views, &packet, (RenderViewCallback)profile_machine_preview_view_callback, &profile_state);
    SelS_DispPolygonBG(0);
    if (profile_state.panels_hidden == 0) {
        profile_draw_title_bar(profile_state.car);
        if (screen_is_wide() != 0) {
            profile_draw_machine_emblem_panel(profile_state.car, -70, 102);
        } else {
            profile_draw_machine_emblem_panel(profile_state.car, 24, 102);
        }
#if VERSION == VERSION_JPN
        profile_draw_machine_specs_panel(profile_state.car);
#else
        profile_draw_machine_specs_panel(profile_state.car, 616, 439);
#endif
    }
    font_reset();
    font_enable_flags(0x80000000);
    font_set_style(2);
    font_set_scale(0.5f, 0.5f);
    font_set_align(16);
    if (screen_is_wide() != 0) {
        font_set_pos(-70.0f, 456.0f);
    } else {
        font_set_pos(24.0f, 456.0f);
    }
    font_printf("c0x83ad %s c0x83a6 %s c0x83a0 %s",
               profile_caption(profile_texts[8], profile_state.language),
               profile_caption(profile_texts[9], profile_state.language),
               profile_caption(profile_texts[10], profile_state.language));
}

void MovieProfileDisp(void *context) {
    font_reset();
    font_enable_flags(0x80000000);
    font_set_style(2);
    font_set_scale(1.0f, 1.0f);
    font_set_pos(320.0f, 240.0f);
    font_printf("\203\200\201[\203r\201[\203v\203\215\203t\203B\201[\203\213\n");
    SelS_DispPolygonBG(0);
}
