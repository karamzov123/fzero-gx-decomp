/* Drawing of the pilot and machine profiles. */
#include "game/sprite_flags.h"
#include "game/image_id.h"
#include "game/float_constants.h"
#include "game/inline_math.h"
#include "rel/main_rel/spline_api.h"
#include "dol/mathutil_angle.h"
#include "rel/main_rel/font_api.h"
#include "rel/main_rel/spline_c_api.h"
#include "rel/profile/profile_api.h"
#include "minmax.h"
#include "game/vec3.h"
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

#include "game/name_tables.h"

extern s32 sels_stock_car_ratings[41][3];
#include "game/game_main.h"
#include "mathutil_data.h"
#include "rel/main_rel/screen.h"
#include "rel/main_rel/sel_static_api.h"
#include "rel/main_rel/sel_static_disp_api.h"
#include "rel/main_rel/sprite_api.h"

#if VERSION == VERSION_PAL
#endif
#ifdef __MWERKS__
extern void car_draw(void *, s8, void *, u32, u32, f32);
#else
extern void car_draw(void *, s8, void *, s16, u8, f32);
#endif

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
    { BMP_CHARA_GAZELLE0, BMP_CHARA_GAZELLE1, BMP_CHARA_GAZELLE2, BMP_CHARA_GAZELLE3 },
    { BMP_CHARA_JODY0, BMP_CHARA_JODY1, BMP_CHARA_JODY2, BMP_CHARA_JODY3 },
    { BMP_CHARA_STEWART0, BMP_CHARA_STEWART1, BMP_CHARA_STEWART2, BMP_CHARA_STEWART3 },
    { BMP_CHARA_BABA0, BMP_CHARA_BABA1, BMP_CHARA_BABA2, BMP_CHARA_BABA3 },
    { BMP_CHARA_GOROH0, BMP_CHARA_GOROH1, BMP_CHARA_GOROH2, BMP_CHARA_GOROH3 },
    { BMP_CHARA_PICO0, BMP_CHARA_PICO1, BMP_CHARA_PICO2, BMP_CHARA_PICO3 },
    { BMP_CHARA_FALCON0, BMP_CHARA_FALCON1, BMP_CHARA_FALCON2, BMP_CHARA_FALCON3 },
    { BMP_CHARA_OCTMAN0, BMP_CHARA_OCTMAN1, BMP_CHARA_OCTMAN2, BMP_CHARA_OCTMAN3 },
    { BMP_CHARA_EAD0, BMP_CHARA_EAD1, BMP_CHARA_EAD2, BMP_CHARA_EAD3 },
    { BMP_CHARA_JAMES0, BMP_CHARA_JAMES1, BMP_CHARA_JAMES2, BMP_CHARA_JAMES3 },
    { BMP_CHARA_BILLY0, BMP_CHARA_BILLY1, BMP_CHARA_BILLY2, BMP_CHARA_BILLY3 },
    { BMP_CHARA_KATE0, BMP_CHARA_KATE1, BMP_CHARA_KATE2, BMP_CHARA_KATE3 },
    { BMP_CHARA_ZODA0, BMP_CHARA_ZODA1, BMP_CHARA_ZODA2, BMP_CHARA_ZODA3 },
    { BMP_CHARA_JACK0, BMP_CHARA_JACK1, BMP_CHARA_JACK2, BMP_CHARA_JACK3 },
    { BMP_CHARA_REX0, BMP_CHARA_REX1, BMP_CHARA_REX2, BMP_CHARA_REX3 },
    { BMP_CHARA_GORDON0, BMP_CHARA_GORDON1, BMP_CHARA_GORDON2, BMP_CHARA_GORDON3 },
    { BMP_CHARA_GUSTER0, BMP_CHARA_GUSTER1, BMP_CHARA_GUSTER2, BMP_CHARA_GUSTER3 },
    { BMP_CHARA_BEASTMAN0, BMP_CHARA_BEASTMAN1, BMP_CHARA_BEASTMAN2, BMP_CHARA_BEASTMAN3 },
    { BMP_CHARA_LEON0, BMP_CHARA_LEON1, BMP_CHARA_LEON2, BMP_CHARA_LEON3 },
    { BMP_CHARA_ARROW0, BMP_CHARA_ARROW1, BMP_CHARA_ARROW2, BMP_CHARA_ARROW3 },
    { BMP_CHARA_MRS0, BMP_CHARA_MRS1, BMP_CHARA_MRS2, BMP_CHARA_MRS3 },
    { BMP_CHARA_SHIO0, BMP_CHARA_SHIO1, BMP_CHARA_SHIO2, BMP_CHARA_SHIO3 },
    { BMP_CHARA_NEELSEN0, BMP_CHARA_NEELSEN1, BMP_CHARA_NEELSEN2, BMP_CHARA_NEELSEN3 },
    { BMP_CHARA_MICHAEL0, BMP_CHARA_MICHAEL1, BMP_CHARA_MICHAEL2, BMP_CHARA_MICHAEL3 },
    { BMP_CHARA_BLOOD0, BMP_CHARA_BLOOD1, BMP_CHARA_BLOOD2, BMP_CHARA_BLOOD3 },
    { BMP_CHARA_TANAKA0, BMP_CHARA_TANAKA1, BMP_CHARA_TANAKA2, BMP_CHARA_TANAKA3 },
    { BMP_CHARA_DRAQ0, BMP_CHARA_DRAQ1, BMP_CHARA_DRAQ2, BMP_CHARA_DRAQ3 },
    { BMP_CHARA_ROGER0, BMP_CHARA_ROGER1, BMP_CHARA_ROGER2, BMP_CHARA_ROGER3 },
    { BMP_CHARA_CLASH0, BMP_CHARA_CLASH1, BMP_CHARA_CLASH2, BMP_CHARA_CLASH3 },
    { BMP_CHARA_SHADOW0, BMP_CHARA_SHADOW1, BMP_CHARA_SHADOW2, BMP_CHARA_SHADOW3 },
    { BMP_CHARA_BOSS0, BMP_CHARA_BOSS1, BMP_CHARA_BOSS2, BMP_CHARA_BOSS3 },
    { BMP_CHARA_DON0, BMP_CHARA_DON1, BMP_CHARA_DON2, BMP_CHARA_DON3 },
    { BMP_CHARA_DIGIBOY0, BMP_CHARA_DIGIBOY1, BMP_CHARA_DIGIBOY2, BMP_CHARA_DIGIBOY3 },
    { BMP_CHARA_DAI0, BMP_CHARA_DAI1, BMP_CHARA_DAI2, BMP_CHARA_DAI3 },
    { BMP_CHARA_SPADE0, BMP_CHARA_SPADE1, BMP_CHARA_SPADE2, BMP_CHARA_SPADE3 },
    { BMP_CHARA_DAIGOROH0, BMP_CHARA_DAIGOROH1, BMP_CHARA_DAIGOROH2, BMP_CHARA_DAIGOROH3 },
    { BMP_CHARA_PRISIA0, BMP_CHARA_PRISIA1, BMP_CHARA_PRISIA2, BMP_CHARA_PRISIA3 },
    { BMP_CHARA_LILY0, BMP_CHARA_LILY1, BMP_CHARA_LILY2, BMP_CHARA_LILY3 }, { BMP_CHARA_PJ0, BMP_CHARA_PJ1, BMP_CHARA_PJ2, BMP_CHARA_PJ3 },
    { BMP_CHARA_QQQ0, BMP_CHARA_QQQ1, BMP_CHARA_QQQ2, BMP_CHARA_QQQ3 },
    { BMP_CHARA_SHERLOCK0, BMP_CHARA_SHERLOCK1, BMP_CHARA_SHERLOCK2, BMP_CHARA_SHERLOCK3 },
    { BMP_CHARA_GOMA0, BMP_CHARA_GOMA1, BMP_CHARA_GOMA2, BMP_CHARA_GOMA3 },
    { BMP_CHARA_SAN0, BMP_CHARA_SAN1, BMP_CHARA_SAN2, BMP_CHARA_SAN3 }, { BMP_CHARA_GEN0, BMP_CHARA_GEN1, BMP_CHARA_GEN2, BMP_CHARA_GEN3 },
};

/* Machine emblem image ids per pilot. */
u32 profile_machine_emblem_images[41] = {
    BMP_SEL_CARNAME_RGAZE, BMP_SEL_CARNAME_WCAT, BMP_SEL_CARNAME_GFOX, BMP_SEL_CARNAME_ITIGER, BMP_SEL_CARNAME_FSTING,
    BMP_SEL_CARNAME_WGOOSE, BMP_SEL_CARNAME_BFALCON, BMP_SEL_CARNAME_DCLAW, BMP_SEL_CARNAME_GSTAR, BMP_SEL_CARNAME_LWY,
    BMP_SEL_CARNAME_MWOLF,
    BMP_SEL_CARNAME_SPIRA, BMP_SEL_CARNAME_DANC, BMP_SEL_CARNAME_AROBIN, BMP_SEL_CARNAME_BFANG, BMP_SEL_CARNAME_SPHAN,
    BMP_SEL_CARNAME_GPAN, BMP_SEL_CARNAME_HSPEED, BMP_SEL_CARNAME_SANG, BMP_SEL_CARNAME_KMETE, BMP_SEL_CARNAME_QMETE, BMP_SEL_CARNAME_TNORI,
    BMP_SEL_CARNAME_NTHUN, BMP_SEL_CARNAME_WBOAR, BMP_SEL_CARNAME_HHAWK, BMP_SEL_CARNAME_WWASP, BMP_SEL_CARNAME_MTY,
    BMP_SEL_CARNAME_MHURR, BMP_SEL_CARNAME_CBEAR, BMP_SEL_CARNAME_BBULL, BMP_SEL_CARNAME_DARKS, BMP_SEL_CARNAME_FATS, BMP_SEL_CARNAME_SCARP,
    BMP_SEL_CARNAME_PINKS, BMP_SEL_CARNAME_MGULL, BMP_SEL_CARNAME_SRAT, BMP_SEL_CARNAME_SMOON, BMP_SEL_CARNAME_PRABBIT,
    BMP_SEL_CARNAME_GTAXI, BMP_SEL_CARNAME_RROCK, BMP_SEL_CARNAME_RAINP,
};

/* The shared window images are numbered differently in the Japanese release. */
#define IMAGE_TITLE_BAR BMP_PRO_TOP
#define IMAGE_PANEL BMP_PRO_WAKU
#define IMAGE_SCROLL_ARROWS BMP_PRO_NEXT

static inline char *profile_caption(char **row, s32 language) {
    return row[language];
}

static inline void profile_begin_title_text(void) {
    font_reset();
    font_set_type(FONT_ASC_18x18);
    font_enable_flags(FONT_PROPORTIONAL);
    font_set_vertex_callback(sprite_skew_callback);
    font_set_vertex_callback_param(5.0f);
    font_set_scale(1.4444444f, 1.4444444f);
    font_enable_uppercase();
}

/* Draws the title bar of the profile pages with the names of pilot and machine. */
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
    sprite_set_image_rect(&packet, packet.image, 0, 0, 8, bitmap_get_image_height(packet.image));
    packet.scale_x *= (456.0f + extra * 2) / 8.0f;
    SprToBuf(&packet);
    packet = sprite_default_packet;
    packet.image = IMAGE_TITLE_BAR;
    packet.x = extra + 456;
    packet.y = 20.0f;
    packet.z = 10.0f;
    packet.alpha = 0.6f;
    sprite_set_image_rect(&packet, packet.image, 8, 0, 24, bitmap_get_image_height(packet.image));
    SprToBuf(&packet);
    packet = sprite_default_packet;
    packet.image = IMAGE_TITLE_BAR;
    packet.x = extra + 480;
    packet.y = 20.0f;
    packet.z = 10.0f;
    packet.alpha = 0.6f;
    sprite_set_image_rect(&packet, packet.image, 32, 0, 8, bitmap_get_image_height(packet.image));
    packet.scale_x *= 20.0f;
    SprToBuf(&packet);

    profile_begin_title_text();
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
        font_enable_flags(FONT_PROPORTIONAL);
        font_set_style(2);
        font_set_scale(0.5f, 0.5f);
        font_set_alpha(1.0f);
        font_set_pos(24 - shift, 71.0f);
        font_printf(rob_chara_names_japanese[sels_get_car_chara_id(car)]);
    }

    font_reset();
    font_set_type(FONT_ASC_18x18);
    font_enable_flags(FONT_PROPORTIONAL);
    font_set_vertex_callback(sprite_skew_callback);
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
    font_set_align(TEXT_RIGHT);
#if VERSION == VERSION_PAL
    font_printf_fit_width(133.0f, "%s%02d", profile_texts[0][profile_state.language], car == CAR_DARKS ? 0 : (car > 30 ? car : car + 1));
#else
    font_printf("%s%02d", profile_texts[0][profile_state.language], car == CAR_DARKS ? 0 : (car > 30 ? car : car + 1));
#endif

    font_reset();
    font_enable_flags(FONT_PROPORTIONAL);
    font_set_style(2);
    font_set_scale(0.5f, 0.5f);
    font_enable_shadow();
    font_set_alpha(1.0f);
    font_set_z(5.0f);
    x = shift + 624;
    font_set_pos(x, 98.0f);
    font_set_align(TEXT_RIGHT);
    switch (profile_state.language) {
    case LANGUAGE_JAPANESE:
        font_printf(rob_chara_names_japanese[sels_get_car_chara_id(car)]);
        font_set_pos(x - font_get_max_width(rob_chara_names_japanese[sels_get_car_chara_id(car)]), 93.38824f);
        break;
#if VERSION == VERSION_JPN
    default:
        font_printf(rob_chara_names[sels_get_car_chara_id(car)]);
        font_set_pos(x - font_get_max_width(rob_chara_names_japanese[sels_get_car_chara_id(car)]), 93.38824f);
#else
    case LANGUAGE_ENGLISH:
    default:
        font_printf(rob_chara_names[sels_get_car_chara_id(car)]);
        font_set_pos(x - font_get_max_width(rob_chara_names[sels_get_car_chara_id(car)]), 93.38824f);
#endif
        break;
    }
    font_set_scale(0.76862746f, 0.76862746f);
    font_print("\201\364");
}

static inline void profile_begin_small_text(void) {
    font_reset();
    font_set_type(FONT_ASC_18x18);
    font_enable_flags(FONT_PROPORTIONAL);
    font_set_vertex_callback(sprite_skew_callback);
    font_set_vertex_callback_param(5.0f);
    font_set_scale(0.7777778f, 0.7777778f);
    font_enable_uppercase();
}

void profile_draw_selection_footer(s16 car) {
    FontDrawPacket packet;
    f32 alpha;
    f32 ratio;
    f32 first_half_ratio;
    f32 second_half_ratio;
    s16 height;

    if (profile_state.anim_flags & PROFILE_ANIM_ACTIVE) {
        ratio = profile_state.anim_timer / (profile_state.anim_duration / 2.0f);
        first_half_ratio = CLAMP_LOW_FIRST(ratio, 0.0f, 1.0f);
        ratio = (profile_state.anim_timer - profile_state.anim_duration / 2.0f) / (profile_state.anim_duration / 2.0f);
        second_half_ratio = CLAMP_LOW_FIRST(ratio, 0.0f, 1.0f);
        if (profile_state.anim_flags & PROFILE_ANIM_OPEN) {
            alpha = second_half_ratio;
            height = 32.0f + 28.0f * first_half_ratio;
        } else if (profile_state.anim_flags & PROFILE_ANIM_CLOSE) {
            height = 32.0f + 28.0f * (1.0f - second_half_ratio);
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

    profile_begin_small_text();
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

    profile_begin_title_text();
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

    if (profile_state.anim_flags & PROFILE_ANIM_ACTIVE) {
        ratio = profile_state.anim_timer / (profile_state.anim_duration / 2.0f);
        first_half_ratio = CLAMP_LOW_FIRST(ratio, 0.0f, 1.0f);
        ratio = (profile_state.anim_timer - profile_state.anim_duration / 2.0f) / (profile_state.anim_duration / 2.0f);
        second_half_ratio = CLAMP_LOW_FIRST(ratio, 0.0f, 1.0f);
        if (profile_state.anim_flags & PROFILE_ANIM_OPEN) {
            alpha = second_half_ratio;
            height = 32.0f + 44.0f * first_half_ratio;
        } else if (profile_state.anim_flags & PROFILE_ANIM_CLOSE) {
            height = 32.0f + 44.0f * (1.0f - second_half_ratio);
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

    profile_begin_small_text();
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
    packet.flags = SPRITE_CENTER;
    SprToBuf(&packet);

    if (profile_state.language == LANGUAGE_JAPANESE) {
        font_reset();
        font_enable_flags(FONT_PROPORTIONAL);
        font_set_style(2);
        font_set_scale(0.5f, 0.5f);
        font_set_align(TEXT_CENTER | TEXT_MIDDLE);
        font_set_pos(x + 124, y + 64);
        font_set_alpha(alpha);
        font_set_z(0.5f);
        font_printf(car_get_name(car, profile_state.language, name));
    }
}

/* Draws the panel with a pilot's data, opening or closing. */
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
#ifndef __MWERKS__
    /* The original's 206 lines are 10 lines of text and two thirds of a line more: a picture sharper than the console's shows the top of
     * the next text there. */
    profile_scissor_rect.height = VERSION_SELECT(205, 205, 198);
#else
    profile_scissor_rect.height = VERSION_SELECT(206, 206, 198);
#endif
    if ((profile_state.anim_flags & PROFILE_ANIM_ACTIVE) && (profile_state.anim_flags & PROFILE_ANIM_BIO_SCROLL)) {
        progress = CLAMP_LOW_FIRST((f32)profile_state.anim_timer / profile_state.anim_duration, 0.0f, 1.0f);
        if (profile_state.anim_duration > 0) {
            offset = ((profile_state.bio_scroll_line - 1) * -22) - 22.0f * progress;
        } else {
            offset = 22.0f * progress + ((profile_state.bio_scroll_line + 1) * -22);
        }
    } else {
        progress = 1.0f;
    }
    if (profile_state.anim_flags & PROFILE_ANIM_ACTIVE) {
        if (profile_state.anim_flags & PROFILE_ANIM_OPEN) {
            t = CLAMP_LOW_FIRST(profile_state.anim_timer / (profile_state.anim_duration / 2.0f), 0.0f, 1.0f);
            half = profile_state.anim_duration / 2.0f;
            height = 32.0f + 236.0f * t;
            alpha = CLAMP_LOW_FIRST((profile_state.anim_timer - half) / half, 0.0f, 1.0f);
        } else if (profile_state.anim_flags & PROFILE_ANIM_CLOSE) {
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
    profile_begin_small_text();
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
    font_enable_flags(FONT_PROPORTIONAL);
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
    font_set_vertex_callback(profile_set_scissor);
    font_set_spacing(0.0f, 7.0f);
    font_print(profile_bio_buffer.biographies[car][profile_state.language]);
    if (profile_state.bio_scroll_line != 0) {
        pulse = mathutil_sin(ANGLE_PER_DEGREE * (180.0f * progress));
        if (profile_state.anim_duration > 0) {
            pulse = 0.0f;
        }
        packet = sprite_default_packet;
        packet.image = IMAGE_SCROLL_ARROWS;
        packet.x = 144 - shift;
        packet.y = 134.0f;
        packet.z = 0.1f;
        packet.alpha = CLAMP_LOW_FIRST(alpha - 0.5f * pulse, 0.0f, 1.0f);
        packet.flags = SPRITE_CENTER;
        packet.scale_x *= 0.7529412f + 0.3f * pulse;
        packet.scale_y *= 0.7529412f + 0.3f * pulse;
        sprite_set_image_rect(&packet, packet.image, 0, 0, 20, bitmap_get_image_height(packet.image));
        SprToBuf(&packet);
    }
    if (profile_bio_line_count[0] - 10 - profile_state.bio_scroll_line > 0) {
        pulse = mathutil_sin(ANGLE_PER_DEGREE * (180.0f * progress));
        if (profile_state.anim_duration < 0) {
            pulse = 0.0f;
        }
        packet = sprite_default_packet;
        packet.image = IMAGE_SCROLL_ARROWS;
        packet.x = 144 - shift;
        packet.y = 360.0f;
        packet.z = 0.1f;
        packet.alpha = CLAMP_LOW_FIRST(alpha - 0.5f * pulse, 0.0f, 1.0f);
        packet.flags = SPRITE_CENTER;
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
    font_enable_flags(FONT_PROPORTIONAL);
    font_set_style(2);
    font_set_scale(0.5f, 0.5f);
    labelWidth = MAX(font_get_max_width(LABEL(11)), font_get_max_width(LABEL(12)));
    labelWidth = MAX(labelWidth, font_get_max_width(LABEL(13)));
    labelWidth = MAX(labelWidth, font_get_max_width(LABEL(14)));
    labelWidth = MAX(labelWidth, font_get_max_width(LABEL(15)));
    labelWidth = MAX(labelWidth, font_get_max_width(LABEL(16)));
#endif
    valueWidth = MAX(font_get_max_width(profile_machine_texts[car]->maker[profile_state.language]),
        font_get_max_width(profile_machine_texts[car]->engine[profile_state.language]));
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
    if (profile_state.anim_flags & PROFILE_ANIM_ACTIVE) {
        if (profile_state.anim_flags & PROFILE_ANIM_OPEN) {
            t = CLAMP_LOW_FIRST(profile_state.anim_timer / (profile_state.anim_duration / 2.0f), 0.0f, 1.0f);
            half = profile_state.anim_duration / 2.0f;
            h = 17.0f + SPEC_TEXT_HEIGHT * t;
            alpha = CLAMP_LOW_FIRST((profile_state.anim_timer - half) / half, 0.0f, 1.0f);
        } else if (profile_state.anim_flags & PROFILE_ANIM_CLOSE) {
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
    packet.image = BMP_COM_WAKU;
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
    font_enable_flags(FONT_PROPORTIONAL);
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

/* Draws the card of a pilot: portrait, number and name. */
void profile_draw_pilot_card(s16 car, s32 x, s32 y, s32 z, f32 alpha, f32 scale, f32 portraitScale) {
    s32 number;
    s16 i;
    f32 top;
    f32 ratio;
    char buffer[64];
    FontDrawPacket packet;

    packet = sprite_default_packet;
    packet.image = BMP_GAR_PILOT_BASE;
    packet.x = (s16)x;
    packet.y = (s16)y;
    packet.z = (s16)z;
    packet.alpha = alpha;
    packet.flags = SPRITE_CALLBACK | SPRITE_BOTTOM_RIGHT;
    packet.vertex_callback = profile_set_scissor;
    packet.color = (GXColor){ 0x00, 0xFF, 0xFF, 0x00 };
    packet.scale_x *= scale;
    packet.scale_y *= scale;
    SprToBuf(&packet);
    packet = sprite_default_packet;
    packet.image = BMP_GAR_PILOT_BASE;
    packet.x = (s16)x;
    packet.y = (s16)y;
    packet.z = (s16)z;
    packet.alpha = alpha;
    packet.flags = SPRITE_FLIP_X | SPRITE_CALLBACK | SPRITE_BOTTOM_LEFT;
    packet.vertex_callback = profile_set_scissor;
    packet.color = (GXColor){ 0x00, 0xFF, 0xFF, 0x00 };
    packet.scale_x *= scale;
    packet.scale_y *= scale;
    SprToBuf(&packet);
    packet = sprite_default_packet;
    packet.image = BMP_GAR_PILOT_BASE;
    packet.x = (s16)x;
    packet.y = (s16)y;
    packet.z = (s16)z;
    packet.alpha = alpha;
    packet.flags = SPRITE_FLIP_Y | SPRITE_CALLBACK | SPRITE_TOP_RIGHT;
    packet.vertex_callback = profile_set_scissor;
    packet.color = (GXColor){ 0x00, 0xFF, 0xFF, 0x00 };
    packet.scale_x *= scale;
    packet.scale_y *= scale;
    SprToBuf(&packet);
    packet = sprite_default_packet;
    packet.image = BMP_GAR_PILOT_BASE;
    packet.x = (s16)x;
    packet.y = (s16)y;
    packet.z = (s16)z;
    packet.alpha = alpha;
    packet.flags = SPRITE_FLIP_X | SPRITE_FLIP_Y | SPRITE_CALLBACK | SPRITE_TOP_LEFT;
    packet.vertex_callback = profile_set_scissor;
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
    packet.flags = SPRITE_CALLBACK | SPRITE_CENTER;
    packet.vertex_callback = profile_set_scissor;
    packet.scale_x *= 0.75f;
    packet.scale_y *= 0.75f;
    packet.scale_x *= portraitScale;
    packet.scale_y *= portraitScale;
    SprToBuf(&packet);
    number = profile_pilot_number(car);
    packet = sprite_default_packet;
    packet.image = BMP_GAR_PILOT_NUM;
    packet.x = profile_float(x) - 37.0f * scale;
    top = profile_float(y) - 74.0f * scale;
    packet.y = top;
    packet.z = profile_float(z);
    packet.alpha = alpha;
    packet.flags = SPRITE_CALLBACK | SPRITE_TOP_LEFT;
    packet.vertex_callback = profile_set_scissor;
    packet.color = (GXColor){ 0x00, 0xFF, 0xFF, 0x00 };
    packet.scale_x *= scale;
    packet.scale_y *= scale;
    sprite_set_cell_grid(0, 0, 12, 16, 10, 1);
    profile_digit(&packet, packet.image, number, 1);
    SprToBuf(&packet);
    number = profile_pilot_number(car);
    packet = sprite_default_packet;
    packet.image = BMP_GAR_PILOT_NUM;
    packet.x = (s16)x - 26.0f * scale;
    packet.y = top;
    packet.z = (s16)z;
    packet.alpha = alpha;
    packet.flags = SPRITE_CALLBACK | SPRITE_TOP_LEFT;
    packet.vertex_callback = profile_set_scissor;
    packet.color = (GXColor){ 0x00, 0xFF, 0xFF, 0x00 };
    packet.scale_x *= scale;
    packet.scale_y *= scale;
    sprite_set_cell_grid(0, 0, 12, 16, 10, 1);
    profile_digit(&packet, packet.image, number, 0);
    SprToBuf(&packet);

    font_reset();
    font_set_type(FONT_GAR_ASC_8x10);
    font_set_align(TEXT_CENTER);
    font_set_pos((s16)x, (s16)y + 63.0f * scale);
    font_set_z((s16)z);
    font_enable_uppercase();
    font_set_alpha(alpha);
    {
        FontColor color = { 0x00, 0xFF, 0xFF, 0x00 };
        font_set_color(color);
    }
    font_set_vertex_callback(profile_set_scissor);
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

/* Draws the pilot choice of the profile mode: the row of cards moving sideways, arrows and guides. */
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
    active = flags & PROFILE_ANIM_ACTIVE;
    if (!active || !(flags & PROFILE_ANIM_OPEN)) {
        packet = sprite_default_packet;
        packet.image = BMP_GAR_ARROW_GROW;
        packet.x = 320.0f;
        packet.y = 122.0f;
        packet.z = 200.0f;
        packet.flags = SPRITE_FLIP_Y | SPRITE_CENTER;
        packet.color = (GXColor){ 0x00, 0xFF, 0xFF, 0x00 };
        if (active && (flags & (PROFILE_ANIM_LEFT | PROFILE_ANIM_RIGHT))) {
            sine = mathutil_sin(ANGLE_PER_DEGREE * (180.0f * ((f32)profile_state.anim_timer / (f32)profile_state.anim_duration)));
            packet.scale_x *= 1.0f + 0.5f * sine;
            packet.scale_y *= 1.0f + 0.5f * sine;
            packet.alpha = 1.0f - (0.5f * sine);
        }
        SprToBuf(&packet);
        packet = sprite_default_packet;
        packet.image = BMP_GAR_ARROW_GROW;
        packet.x = 320.0f;
        packet.y = 304.0f;
        packet.z = 200.0f;
        packet.flags = SPRITE_CENTER;
        packet.color = (GXColor){ 0x00, 0xFF, 0xFF, 0x00 };
        if ((state->anim_flags & PROFILE_ANIM_ACTIVE) && (state->anim_flags & (PROFILE_ANIM_LEFT | PROFILE_ANIM_RIGHT))) {
            sine = mathutil_sin(ANGLE_PER_DEGREE * (180.0f * ((f32)profile_state.anim_timer / (f32)profile_state.anim_duration)));
            packet.scale_x *= 1.0f + 0.5f * sine;
            packet.scale_y *= 1.0f + 0.5f * sine;
            packet.alpha = 1.0f - (0.5f * sine);
        }
        SprToBuf(&packet);
        packet = sprite_default_packet;
        packet.image = BMP_GAR_ARROW;
        packet.x = 40.0f;
        packet.y = 216.0f;
        packet.z = 200.0f;
        packet.flags = SPRITE_FLIP_X | SPRITE_CENTER;
        packet.color = (GXColor){ 0x00, 0xFF, 0xFF, 0x00 };
        if ((state->anim_flags & PROFILE_ANIM_ACTIVE) && (state->anim_flags & (PROFILE_ANIM_LEFT | PROFILE_ANIM_RIGHT))) {
            sine = mathutil_sin(ANGLE_PER_DEGREE * (180.0f * ((f32)profile_state.anim_timer / (f32)profile_state.anim_duration)));
            packet.scale_x *= 1.0f + 0.3f * sine;
            packet.scale_y *= 1.0f + 0.3f * sine;
            packet.alpha = 1.0f - 0.5f * sine;
        }
        SprToBuf(&packet);
        packet = sprite_default_packet;
        packet.image = BMP_GAR_ARROW;
        packet.x = 600.0f;
        packet.y = 216.0f;
        packet.z = 200.0f;
        packet.flags = SPRITE_CENTER;
        packet.color = (GXColor){ 0x00, 0xFF, 0xFF, 0x00 };
        if ((state->anim_flags & PROFILE_ANIM_ACTIVE) && (state->anim_flags & (PROFILE_ANIM_LEFT | PROFILE_ANIM_RIGHT))) {
            sine = mathutil_sin(ANGLE_PER_DEGREE * (180.0f * ((f32)profile_state.anim_timer / (f32)profile_state.anim_duration)));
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
    if (flags & PROFILE_ANIM_ACTIVE) {
        f32 ratio = (f32)profile_state.anim_timer / (f32)profile_state.anim_duration;
        if (flags & PROFILE_ANIM_OPEN) {
            alpha *= ratio;
            selected = profile_state.car;
        } else if (flags & (PROFILE_ANIM_LEFT | PROFILE_ANIM_RIGHT)) {
            card_scale = 1.0f - 0.100000024f * ratio;
            alpha = 1.0f - 0.5f * ratio;
            portrait_scale = 1.0f - 0.33999997f * ratio;
            for (i = 0; i < 41; i++) {
                if (profile_pilot_list[i] == profile_state.car) {
                    index = i;
                    break;
                }
            }
            if (flags & PROFILE_ANIM_RIGHT) {
                offset = -102.0f * ratio;
                selected = profile_state.car;
                do {
                    next = index - 1;
                    last = profile_pilot_count - 1;
                    index = (next > last) ? 0 : ((next < 0) ? last : next);
                } while (game_progress_is_car_owned(profile_pilot_list[index]) == 0);
            } else if (flags & PROFILE_ANIM_LEFT) {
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
    if (flags & PROFILE_ANIM_ACTIVE) {
        f32 ratio = (f32)profile_state.anim_timer / (f32)profile_state.anim_duration;
        if (flags & PROFILE_ANIM_OPEN) {
            displacement *= ratio;
            alpha *= ratio;
        } else if (flags & PROFILE_ANIM_LEFT) {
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
        if ((flags & PROFILE_ANIM_ACTIVE) && (flags & PROFILE_ANIM_OPEN)) {
            f32 ratio = (f32)profile_state.anim_timer / (f32)profile_state.anim_duration;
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
        if ((flags & PROFILE_ANIM_ACTIVE) && (flags & PROFILE_ANIM_OPEN)) {
            f32 ratio = (f32)profile_state.anim_timer / (f32)profile_state.anim_duration;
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
    if (flags & PROFILE_ANIM_ACTIVE) {
        f32 ratio = (f32)profile_state.anim_timer / (f32)profile_state.anim_duration;
        if (flags & PROFILE_ANIM_OPEN) {
            displacement *= ratio;
            alpha *= ratio;
        } else if (flags & PROFILE_ANIM_RIGHT) {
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
        if ((flags & PROFILE_ANIM_ACTIVE) && (flags & PROFILE_ANIM_OPEN)) {
            f32 ratio = (f32)profile_state.anim_timer / (f32)profile_state.anim_duration;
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
        if ((flags & PROFILE_ANIM_ACTIVE) && (flags & PROFILE_ANIM_OPEN)) {
            f32 ratio = (f32)profile_state.anim_timer / (f32)profile_state.anim_duration;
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
    font_set_type(FONT_ASC_18x18);
    font_enable_flags(FONT_PROPORTIONAL);
    font_set_vertex_callback(sprite_skew_callback);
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
    packet.image = BMP_WHITE_MASK8X8;
    packet.x = 69.0f;
    packet.y = 95.0f;
    packet.z = 10.0f;
    packet.color = (GXColor){ 0x00, 0xFF, 0xFF, 0x00 };
    packet.scale_x = 504.0f / bitmap_get_image_width(BMP_WHITE_MASK8X8);
    packet.scale_y = 2.0f / bitmap_get_image_height(packet.image);
    packet.alpha = 0.6f;
    SprToBuf(&packet);
    SelS_DispPolygonBG((void *)1);
    SelS_DispSpriteBG();
    sels_disp_button_guide(GUIDE_RETURN | GUIDE_ENTER);
    packet = sprite_default_packet;
    packet.image = BMP_PRO_TOP_PROFILES;
    packet.x = 47.0f;
    packet.y = 16.0f;
    packet.z = 10.0f;
    SprToBuf(&packet);
    profile_draw_selection_footer(profile_state.car);
}

static inline void profile_draw_view_machine(struct ProfileState *state) {
    Car *model;

    mathutil_mtxA_scale_uniform(2.0f);
    mathutil_mtxA_to_mtx(av_system_mathutil_data->scratchMtx);
    mathutil_mtxA_from_mtxB_mult_right(av_system_mathutil_data->scratchMtx);
    gxutil_load_pos_nrm_mtxA();
    model = &profile_machines[state->car];
    car_draw(model, 0, model, 0, profile_state.color & 0xFF, 1.0f);
}

s32 profile_turntable_machine_view_callback(void *context) {
    struct ProfileState *state = context;
    Car *model;

    mathutil_mtxA_from_view_look_at_roll(&state->eye, &state->target, 0);
    mathutil_mtxA_to_mtxB();
    CalcSingleLight(&light_menu_def);
    mathutil_mtxA_from_identity();
    mathutil_mtxA_rotate_x((s32)(ANGLE_PER_DEGREE * state->rot_x));
    mathutil_mtxA_rotate_y((s32)(ANGLE_PER_DEGREE * (game_frame_count % 360)));
    profile_draw_view_machine(state);
    return 0;
}

s32 profile_pilot_view_callback(void *context) {
    struct ProfileState *state = context;
    s16 i;

    mathutil_mtxA_from_view_look_at_roll(&state->pilot_eye, &state->pilot_target, 0);
    mathutil_mtxA_to_mtxB();
    CalcSingleLight(&light_menu_def);
    {
        Vec3 origin = { 0.0f, 0.0f, 0.0f };
        mathutil_mtxA_from_translate(&origin);
    }
    mathutil_mtxA_to_mtx(av_system_mathutil_data->scratchMtx);
    mathutil_mtxA_from_mtxB_mult_right(av_system_mathutil_data->scratchMtx);
    gxutil_load_pos_nrm_mtxA();
    state->pilot.rob.pos.x = 0.0f;
    state->pilot.rob.pos.y = 0.0f;
    state->pilot.rob.pos.z = 0.0f;
    rob_set_color(&state->pilot.rob, profile_state.color);
    rob_draw(&state->pilot.rob);
    for (i = 0; i < sels_get_partner_num(state->car); i++) {
        state->partners[i].rob.pos.x = 0.0f;
        state->partners[i].rob.pos.y = 0.0f;
        state->partners[i].rob.pos.z = 0.0f;
        rob_set_color(&state->partners[i].rob, profile_state.color);
        rob_draw(&state->partners[i].rob);
    }
    return 0;
}

void profile_draw_pilot_portrait_or_model(void) {
    FontDrawPacket packet;
    f32 fade;

    if ((profile_state.anim_flags & PROFILE_ANIM_ACTIVE) != 0 && (profile_state.anim_flags & PROFILE_ANIM_PILOT_FADE) != 0) {
        fade = clamp_unit(profile_state.anim_timer / (profile_state.anim_duration / 2.0f));
        packet = sprite_default_packet;
        packet.x = 440.0f;
        packet.y = 484.0f;
        packet.z = 3.0f;
        packet.alpha = fade;
        packet.flags = SPRITE_BOTTOM;
        render_view_draw_as_sprite(&profile_render_views[1], &packet, profile_pilot_view_callback, &profile_state);
        packet = sprite_default_packet;
        packet.image = profile_pilot_portrait_images[sels_get_car_chara_id(profile_state.car)][profile_state.color];
        packet.x = 440.0f;
        packet.y = 456.0f;
        packet.z = 2.0f;
        packet.alpha = 1.0f - fade;
        packet.flags = SPRITE_BOTTOM;
        packet.scale_x *= 1.6f;
        packet.scale_y *= 1.6f;
        SprToBuf(&packet);
        return;
    }
    if (profile_state.rob_load_state == PROFILE_ROB_READY) {
        packet = sprite_default_packet;
        packet.x = 440.0f;
        packet.y = 484.0f;
        packet.z = 3.0f;
        packet.alpha = 1.0f;
        packet.flags = SPRITE_BOTTOM;
        render_view_draw_as_sprite(&profile_render_views[1], &packet, profile_pilot_view_callback, &profile_state);
        return;
    }
    packet = sprite_default_packet;
    packet.image = profile_pilot_portrait_images[sels_get_car_chara_id(profile_state.car)][profile_state.color];
    packet.x = 440.0f;
    packet.y = 456.0f;
    packet.z = 2.0f;
    packet.alpha = 1.0f;
    packet.flags = SPRITE_BOTTOM;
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
    packet.flags = SPRITE_CENTER;
    render_view_draw_as_sprite(profile_render_views, &packet, profile_turntable_machine_view_callback, &profile_state);
    profile_draw_pilot_portrait_or_model();
    SelS_DispPolygonBG(NULL);
    profile_draw_title_bar(profile_state.car);
    font_reset();
    font_enable_flags(FONT_PROPORTIONAL);
    font_set_style(2);
    font_set_scale(0.5f, 0.5f);
    font_set_align(TEXT_LEFT | TEXT_MIDDLE);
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

    x = 629 -
        (s32)MAX(font_get_max_width(profile_caption(profile_texts[6], profile_state.language)),
            font_get_max_width(profile_caption(profile_texts[7], profile_state.language)));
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

s32 profile_machine_preview_view_callback(void *context) {
    struct ProfileState *state = context;
    Vec3 offset = { 0.0f, 0.0f, 0.0f };
    Car *model;

    offset.y = -profile_get_machine_model_height(state->car);
    mathutil_mtxA_from_view_look_at_roll(&state->eye, &state->target, 0);
    mathutil_mtxA_to_mtxB();
    CalcSingleLight(&light_menu_def);
    mathutil_mtxA_from_identity();
    mathutil_mtxA_rotate_x((s32)(ANGLE_PER_DEGREE * state->rot_x));
    mathutil_mtxA_rotate_y((s32)(ANGLE_PER_DEGREE * state->rot_y));
    mathutil_mtxA_translate(&offset);
    profile_draw_view_machine(state);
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
    packet.flags = SPRITE_CENTER;
    render_view_draw_as_sprite(profile_render_views, &packet, profile_machine_preview_view_callback, &profile_state);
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
    font_enable_flags(FONT_PROPORTIONAL);
    font_set_style(2);
    font_set_scale(0.5f, 0.5f);
    font_set_align(TEXT_LEFT | TEXT_BOTTOM);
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
    font_enable_flags(FONT_PROPORTIONAL);
    font_set_style(2);
    font_set_scale(1.0f, 1.0f);
    font_set_pos(320.0f, 240.0f);
    font_printf("\203\200\201[\203r\201[\203v\203\215\203t\203B\201[\203\213\n");
    SelS_DispPolygonBG(0);
}
