/* Built with -fp_contract off (TU-wide build setting, MWCC's default; SMB1's game code from the same engine builds this way). */
#include "minmax.h"
#include "game/machine_parameters.h"
#include "rel/customize/customize_types.h"
#include "game/machine_record.h"
#include "types.h"
#include "game/render_view.h"
#include "rel/customize/customize_state.h"
#include "game/game_progress.h"
#include "game/light.h"
#include "game/scene_models.h"
#include "dol/gxutil.h"
#include "dol/mathutil.h"
#include "dol/mem_util.h"
#include "msl/string.h"
#include "msl/stdio.h"
#include "version.h"
#include "font.h"
#include "ppc_intrinsics.h"
#include "game/pad.h"
#include "game/vec3.h"
#include "rel/customize/toolkit_render.h"
#include "rel/customize/customize_messages.h"
#include "rel/main_rel/burner.h"
#include "rel/main_rel/car_name.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/part_display.h"
#include "rel/main_rel/selection_text.h"
#include "rel/main_rel/perspective.h"
#include "rel/main_rel/screen.h"
#include "rel/main_rel/memcard_api.h"
#include "rel/main_rel/objput_api.h"
#include "rel/main_rel/sel_static_api.h"
#include "rel/main_rel/screen_effect_api.h"
#include "game/language.h"
#include "game/car_id.h"

extern RenderView customize_render_views[4];
extern CustomizePanel customize_panel;
extern MachineRecord customize_garage[4];
extern s16 customize_shop_top_choice;
extern u32 customize_parts_lod_shift;
extern MachineParts customize_garage_part_models[4];
extern CustomizeGridCell customize_car_map_cells[7][7];
extern s16 customize_shop_part_count;
extern CustomizeStockParts customize_part_models;
extern CustomizeShopItem customize_shop_items[44];
extern s16 customize_shop_item_count;
extern s16 customize_garage_anim_counter;
extern s16 customize_cursor_car;

/* ---- main.rel ---- */
/* a loaded model: textures with flag 0x20000 take their matrix from objput_set_tex_mtx */
typedef struct {
    u32 flags;
    u8 pad_4[0x1C];
} CustomizeTexture;
typedef struct {
    u8 pad_0[0x18];
    u16 texture_count;
    u8 pad_1A[0x26];
    CustomizeTexture textures[1];
} CustomizeShape;

typedef struct {
    s16 x;  // 2 loads, 7 stores
    s16 y;  // 2 loads, 7 stores
    s16 width;  // 3 loads, 10 stores
    s16 height;  // 2 loads, 7 stores
} ScissorRect;
typedef struct {
    u32 flags;
    Vec3 eye;
    Vec3 target;
    u8 pad_1C[0x8];
} CustomizeViewCamera;
#include "game/name_tables.h"

#include "game/game_main.h"





#include "mathutil_data.h"
extern s32 customize_parts_cust_dialog_active;

extern s32 customize_shown_tickets;

extern s32 sels_stock_car_ratings[41][3];
#include "game/mode.h"

extern s16 customize_owned_car_count;
extern s16 customize_owned_cars[41];
extern s16 customize_owned_car_list_count;
extern char *parts_get_car_name(s16 body, s16 cockpit, s16 booster, char *out, s16 language);
extern void parts_calc_car_parameters(s16, s16, s16, MachineParameterRecord *);
extern void sels_disp_weight_class(f32 z, f32 size, f32 alpha, s32 weight, s32 x, s32 y, s32 align, FontVertexCallback callback);
extern void sprite_add_mask(const FontDrawPacket *src);
extern void sprite_set_cell_grid(u16, u16, u16, u16, u16, u16);
extern void sprite_set_cell(FontDrawPacket *, u32, s16, s16);
extern void sprite_use_mask(FontDrawPacket *);
extern void sels_disp_param_graph(s16 x, s16 y, s16 z, MachineParameterRecord *rec, s32 image, GXColor color, FontVertexCallback callback, f32 alpha);
#ifdef __MWERKS__
extern f32 mathutil_sin(s16);
#else
extern f32 mathutil_sin(s32);
#endif
extern void sprite_draw_nine_slice(void *, f32, f32, f32, f32);
extern void mathutil_mtxA_from_view_look_at_roll(Vec3 *, Vec3 *, s16);
extern void CalcSingleLight(void *);
extern void mathutil_mtxA_rotate_x(s32);
extern void mathutil_mtxA_rotate_y(s32);
void customize_draw_base(void);
extern void car_draw(void *, s8, void *, s16, u8, f32);
extern s16 ghost_get_staff_car_type(s32 course);
extern void objput_draw_model(void *);
extern void objput_draw_model_at_entry(void *obj, s32 index);
extern void parts_set_color_record(void *);
extern void sprite_draw_nine_slice_margins(void *, f32, f32, f32, f32, f32, f32);
s32 customize_color_change_view_callback(void);
extern s32 customize_is_garage_slot_changed(s16);
void customize_draw_category_tabs(s16 x, s16 y, s16 z, s16 step, s32 no_pilot);
void customize_draw_color_sliders(s16 x, s16 y, s16 z);
extern void SelS_DispPolygonBG(void *);
extern void SelS_DispSpriteBG(void);
extern void sels_disp_button_guide(u32 buttons);
extern void sels_disp_message_bar_full(void *);
extern char *parts_get_name(s16, char *, s16);
s32 customize_item_shop_view_callback(void);
void customize_draw_tickets(s16 x, s16 y, s16 z, s16 step, s32 amount);
extern void customize_get_visible_range(s16 *, s16 *, int);
void customize_draw_item_shop_list(s16 x, s16 y, s16 z);
extern void sprite_set_offset(s32, s32);
extern void sprite_set_alpha_scale(f32);
extern void sprite_draw_window(void *, f32, f32, f32, f32, f32);
void customize_draw_top_menu_item(s16 x, s16 y, s16 z, s16 item, s32 selected);
s32 customize_parts_shop_view_callback(void);
void customize_draw_scroll_bar(s16 x, s16 y, s16 z, f32 width, f32 height, f32 position, f32 length);
void customize_draw_parts_shop_list(s16 x, s16 y, s16 z);
extern u32 parts_get_color_byte(u32, s16);
extern void draw2d_begin(void);
extern void draw2d_rect_grad(s16 x, s16 y, s16 w, s16 h, GXColor top_left, GXColor top_right, GXColor bottom_right, GXColor bottom_left);
extern void draw2d_end(void);
extern void sprite_setup_gx(void);
extern s32 game_progress_is_part_new(s32);
extern s32 game_progress_is_part_owned(s32);
extern s32 game_progress_is_item_new(s16);
extern s32 game_progress_is_item_owned(s16);
extern char *game_progress_get_item_kind_name(s16, s16, char *);
extern char * game_progress_get_item_name(s16, s16, char *);
s32 customize_parts_select_view_callback(void);
void customize_draw_parts_select_list(s16 x, s16 y, s16 z);
extern s16 game_progress_count_owned_cars(void);
extern s32 game_progress_is_car_owned(s16);
void customize_draw_pilot_card(s16 car, s16 x, s16 y, s16 z, f32 alpha, f32 scale, f32 icon_scale);
extern void parts_set_color_byte(u32 *, s16, int);
void customize_draw_color_slider_bar(const struct FontDrawPacket *packet, struct FontVertex *vertices);
extern s32 game_progress_is_car_owned_or_in_shop(s16);
extern u32 car_get_kind_flags(s16);
extern s32 game_progress_is_car_new(s16);
extern s16 car_get_cost(s16);
s32 customize_car_shop_view_callback(Vec3 *);
void customize_draw_car_shop_cell(s16 x, s16 y, s16 z, s16 value, s16 id, s16 unavailable, s16 level, s16 special, u32 icon, s16 left, s16 right);
void customize_draw_selector(s16 x, s16 y, s16 z, s32 image);
s32 customize_car_select_view_callback(Vec3 *);
void customize_draw_car_select_cell(s16 x, s16 y, s16 z, s16 unused, s16 unavailable, s16 is_new, u32 icon, s16 left, s16 right);
s32 customize_garage_view_callback(s16 *);
void customize_draw_garage_menu(s16 kind);
/* The original calls here leave out the second argument, the flag every other caller but one sets to 1: r4 holds
 * whatever was last in it. A host build passes the 1. */
#ifdef __MWERKS__
extern void customize_set_parts_from_garage_slot(s16 slot);
#define LOAD_SLOT(slot) customize_set_parts_from_garage_slot(slot)
#else
extern void customize_set_parts_from_garage_slot(s16 slot, s32 check);
#define LOAD_SLOT(slot) customize_set_parts_from_garage_slot(slot, 1)
#endif
extern void sprite_draw_nine_slice_tiled(void *sprite_packet, u32 border_width, u32 border_height, u32 width, u32 height);
extern void av_disp_set_alpha(f32);
void customize_emblem_paste_view_callback(EmbProjection *projection);
extern s16 parts_get_total_weight(s16, s16, s16);
/* The two screen-mode words of sels_disp_button_guide; GFZP01 passes 0x2400/0x2408 in place of 0x2800/0x2810. */
#define TOOLKIT_B_MODE_A VERSION_SELECT(0x28000000, 0x24000000, 0x28000000)
#define TOOLKIT_B_MODE_B VERSION_SELECT(0x28100000, 0x24080000, 0x28100000)

/* GFZJ01 has no "BOOSTER" row (30) in the message table, so its ids from "Pilot" up are one lower. */
#define TOOLKIT_B_MSG(id) VERSION_SELECT(id, id, (id) - 1)
/* ... and the booster label reuses the "BOOST" row. */
#define TOOLKIT_B_MSG_BOOSTER VERSION_SELECT(30, 30, 29)
#if VERSION == VERSION_PAL
#define TOOLKIT_B_EURO(de, fr, es, it) de, fr, es, it
#else
#define TOOLKIT_B_EURO(de, fr, es, it) "", "", "", ""
#endif

CustomizeMessage customize_messages[VERSION_SELECT(55, 55, 51)] = {
    {{
        "Really\077\n",
        "",
        "",
        "",
        "",
        "\202\334\202\266\202\305\077\n",
    }},
    {{
        "YES\n",
        TOOLKIT_B_EURO("JA", "OUI", "S\315", "S\354"),
        "\202\315\202\242\n",
    }},
    {{
        "NO\n",
        TOOLKIT_B_EURO("NEIN", "NON", "NO", "No"),
        "\202\242\202\242\202\246\n",
    }},
    {{
        "c0x83a4 Help",
        "c0x83a4",
        "c0x83a4",
        "c0x83a4",
        "c0x83a4",
        "c0x83a4 \220\340\226\276",
    }},
    {{
        "Help Msg",
        "",
        "",
        "",
        "",
        "\203K\203\214\201[\203W\223o\230^\202\305\202\253\202\351\203}\203V\203\223\202\315\201A\n(1) " "\203p\201[\203c\202\305\221g\202\335\227\247\202\304\202\275\203I\203\212\203W\203i\203\213\203}" "\203V\203\223\n(2) \216g\227p\202\305\202\253\202\351\203L\203\203\203\211\203N\203^\220\352\227" "p\203}\203V\203\223\n\202\306\202\310\202\350\202\334\202\267\201B\n\215\305\221\345%d\202\302" "\202\334\202\305\223o\230^\202\267\202\351\202\261\202\306\202\252\202\305\202\253\202\334\202" "\267\201B\n\n\203K\203\214\201[\203W\223o\230^\202\265\202\275\203}\203V\203\223\202\315\201A" "\203A\201[\203P\201[\203h\224\305\202\311\202\304\216g\227p\202\267\202\351\202\261\202\306\202" "\252\202\305\202\253\202\334\202\244\201B\n(\203\201\203\202\203\212\201[\203J\201[\203h\202\360" "\221}\223\374\202\265\202\275\217\352\215\207\202\314\202\335)",
    }},
    {{
        "You can change colors. ",
        "",
        "",
        "",
        "",
        "\203p\201[\203c\202\360\214\360\212\267\202\265\202\304\202\255\202\276\202\263\202\242\n",
    }},
    {{
        "Help Msg",
        "",
        "",
        "",
        "",
        "\203J\203\211\201[\202\360\225\317\202\246\202\304\202\255\202\276\202\263\202\242\n",
    }},
    {{
        "Help Msg",
        "",
        "",
        "",
        "",
        "\203h\203\211\203C\203o\202\360\221I\202\361\202\305\202\255\202\276\202\263\202\242\n",
    }},
    {{
        "Help Msg",
        "",
        "",
        "",
        "",
        "\202\261\202\261\202\305\224\203\202\301\202\275\202\255\202\351\202\334\202\315\203Q\201[\203" "\200\222\206\202\311\216g\202\246\202\351\202\346\202\244\202\311\202\310\202\350\202\334\202" "\267\n",
    }},
    {{
        "Help Msg",
        "",
        "",
        "",
        "",
        "\202\261\202\261\202\305\203p\201[\203c\202\360\224\203\202\301\202\304\202\251\202\347\203p\201" "[\203c\203J\201[\202\360\221g\202\337\201B\n",
    }},
    {{
        "Help Msg",
        "",
        "",
        "",
        "",
        "\203A\203C\203e\203\200\202\360\224\203\202\242 \203Q\201[\203\200\202\360\202\265\202\334\202" "\265\202\345\202\244\201B\n",
    }},
    {{
        "Change Parts\n",
        TOOLKIT_B_EURO("Teile \344ndern", "Changer les\n\351l\351ments", "Cambiar\nm\363dulos", "Cambia pezzi"),
        "\203p\201[\203c\203`\203F\203\223\203W\n",
    }},
    {{
        "Change Color\n",
        TOOLKIT_B_EURO("Farbe \344ndern", "Changer\nla couleur", "Cambiar\ncolor", "Cambia\ncolore"),
        "\203J\203\211\201[\203`\203F\203\223\203W\n",
    }},
    {{
        VERSION_SELECT("Attach\nEmblem\n", "Attach\nEmblem\n", "Attach Emblem\n"),
        TOOLKIT_B_EURO("Abzeichen\nanbringen", "Poser un\nembl\350me", "Colocar\nescudo", "Applica\nsimbolo"),
        "\203G\203\223\203u\203\214\203\200\202\360\223\\\202\351\n",
    }},
    {{
        VERSION_SELECT("Clear\nRegistration\n", "Clear\nRegistration\n", "Clear Registration\n"),
        TOOLKIT_B_EURO("Anmeldung\nl\366schen", "Annuler\nl'enregistrement", "Borrar\nregistro", "Cancella\nimmatricolazione"),
        "\223o\230^\203N\203\212\203A\n",
    }},
    {{
        "No Data\n",
        TOOLKIT_B_EURO("Keine Daten vorhanden", "Aucune donn\351e", "No hay datos.", "Vuoto"),
        "\203f\201[\203^\202\252\202\240\202\350\202\334\202\271\202\361\n",
    }},
    {{
        VERSION_SELECT("Create and\nRegister an\nOriginal Machine\n", "Create and\nRegister an\nOriginal Machine\n", "Create and Register an Original Machine\n"),
        TOOLKIT_B_EURO("Gestalte und\nmelde einen\nOriginalgleiter an.", "Cr\351er et\nenregister une\nmachine unique", "Crear y\nregistrar una\nnave original", "Crea e immatricola\nuna Vettura\nOriginale"),
        "\203I\203\212\203W\203i\203\213\203}\203V\203\223\202\360\215\354\220\254\202\265\202\304\223o" "\230^\n",
    }},
    {{
        VERSION_SELECT("Register a\nPilot-Exclusive\nMachine\n", "Register a\nPilot-Exclusive\nMachine\n", "Register a Pilot-Exclusive Machine\n"),
        TOOLKIT_B_EURO("Melde den\nGleiter eines\nPiloten an.\n", "Enregistrer la\nmachine exclusive\nd'un pilote\n", "Registrar una\nnave exclusiva\nde un piloto", "Immatricola una\nVettura Esclusiva"),
        "\203p\203C\203\215\203b\203g\220\352\227p\203}\203V\203\223\202\360\223o\230^\n",
    }},
    {{
        VERSION_SELECT("Pilot-exclusive machine available!\n", "Pilot-exclusive machine available!\n", "You can get a pilot-exclusive machine!\n"),
        TOOLKIT_B_EURO("Gleiter der Piloten erh\344ltlich!", "Machines exclusives disponibles!", "\241Consigue naves de otros pilotos!", "Disponibili Vetture Esclusive!"),
        "\203p\203C\203\215\203b\203g\220\352\227p\203}\203V\203\223\202\360\216\350\202\311\223\374\202" "\352\202\351\202\261\202\306\202\252\202\305\202\253\202\334\202\267\n",
    }},
    {{
        VERSION_SELECT("Original machine parts available!\n", "Original machine parts available!\n", "You can get parts for an original machine!\n"),
        TOOLKIT_B_EURO("Original-Zubeh\366r erh\344ltlich!", "El\351ments personnalis\351s disponibles!", "\241Consigue m\363dulos originales!", "Disponibili Pezzi Vettura Originali!"),
        "\203I\203\212\203W\203i\203\213\203}\203V\203\223\220\352\227p\203p\201[\203c\202\360\216\350" "\202\311\223\374\202\352\202\351\202\261\202\306\202\252\202\305\202\253\202\334\202\267\n",
    }},
    {{
        VERSION_SELECT("You can get various items\n", "You can get various items\n", "You can get various items!\n"),
        TOOLKIT_B_EURO("Hier gibt es verschiedene Items!", "Vous pouvez acheter divers articles!", "\241Consigue nuevos objetos!", "Puoi ottenere vari oggetti!"),
        "\202\242\202\353\202\242\202\353\202\310\203A\203C\203e\203\200\202\360\216\350\202\311\223\374" "\202\352\202\351\202\261\202\306\202\252\202\305\202\253\202\334\202\267\n",
    }},
    {{
        "Item\n",
        TOOLKIT_B_EURO("Items\n", "De nombreux articles F-ZERO.\n", "Art\355culos\n", "Oggetti\n"),
        "\203A\203C\203e\203\200",
    }},
    {{
        "Parts\n",
        TOOLKIT_B_EURO("Teile\n", "El\351ments\n", "M\363dulos\n", "Pezzi\n"),
        "\203p\201[\203c",
    }},
    {{
        "Body Parts\n",
        TOOLKIT_B_EURO("Panzerung\n", "Carrosserie\n", "Carrocer\355a\n", "Scocca\n"),
        "\203{\203f\203B\203p\201[\203c",
    }},
    {{
        "Cockpit Parts\n",
        TOOLKIT_B_EURO("Cockpit\n", "Cockpit\n", "Cabina\n", "Abitacolo"),
        "\203R\203b\203N\203s\203b\203g\203p\201[\203c",
    }},
    {{
        "Booster Parts\n",
        TOOLKIT_B_EURO("Turbo\n", "Booster\n", "Propulsi\363n\n", "Turbo\n"),
        "\203u\201[\203X\203^\201[\203p\201[\203c",
    }},
    {{
        "BODY",
        TOOLKIT_B_EURO("Panzerung", "Carrosserie", "Carrocer\355a", "Scocca"),
        "\203{\203f\203B",
    }},
    {{
        "GRIP",
        TOOLKIT_B_EURO("Haftung", "Adh\351rence", "Agarre", "Tenuta"),
        "\203O\203\212\203b\203v",
    }},
    {{
        "COCKPIT",
        TOOLKIT_B_EURO("Cockpit", "Cockpit", "Cabina", "Abitacolo"),
        "\203R\203b\203N\203s\203b\203g",
    }},
    {{
        "BOOST",
        TOOLKIT_B_EURO("Turbo", "Booster", "Turbo", "Turbo"),
        "\203u\201[\203X\203^\201[",
    }},
#if VERSION != VERSION_JPN
    {{
        "BOOSTER",
        TOOLKIT_B_EURO("Turbo", "Booster", "Turbo", "Turbo"),
        "\203u\201[\203X\203^\201[",
    }},
#endif
    {{
        "Pilot\n",
        TOOLKIT_B_EURO("Pilot\n", "Pilote\n", "Piloto\n", "Pilota\n"),
        "\203p\203C\203\215\203b\203g",
    }},
    {{
        VERSION_SELECT("Weight\n", "Weight", "Weight\n"),
        TOOLKIT_B_EURO("Gewicht", "Poids", "Peso", "Peso"),
        "\217d\227\312",
    }},
    {{
        "Strength",
        TOOLKIT_B_EURO("H\344rte", "R\351sistance", "Solidez", "Resistenza"),
        "\220\253\224\\",
    }},
    {{
        "Ticket\n",
        TOOLKIT_B_EURO("Tickets", "Tickets", "Billetes", "Biglietti"),
        "\203`\203P\203b\203g",
    }},
    {{
        "R",
        TOOLKIT_B_EURO("R", "R", "R", "R"),
        "R",
    }},
    {{
        "G",
        TOOLKIT_B_EURO("G", "V", "V", "V"),
        "G",
    }},
    {{
        "B",
        TOOLKIT_B_EURO("B", "B", "A", "A"),
        "B",
    }},
    {{
        "Select a Pilot",
        TOOLKIT_B_EURO("W\344hle einen Piloten!", "S\351lectionner un pilote.", "Elige un piloto.", "Seleziona pilota."),
        "\203p\203C\203\215\203b\203g\202\360\221I\202\361\202\305\202\255\202\276\202\263\202\242\201B",
    }},
    {{
        "Select Parts",
        TOOLKIT_B_EURO("W\344hle Teile!", "S\351lectionnez les \351l\351ments.", "Elige los m\363dulos.", "Seleziona pezzi."),
        "\203p\201[\203c\202\360\221I\202\361\202\305\202\255\202\276\202\263\202\242\201B",
    }},
    {{
        "Buy Parts",
        "",
        "",
        "",
        "",
        "\203p\201[\203c\202\360\224\203\202\301\202\304\202\255\202\276\202\263\202\242\201B",
    }},
    {{
        "Buy Items",
        "",
        "",
        "",
        "",
        "\203A\203C\203e\203\200\202\360\224\203\202\301\202\304\202\255\202\276\202\263\202\242\201B",
    }},
    {{
        "Registering a pilot-specific machine. ",
        TOOLKIT_B_EURO("Anmeldung eines Piloten-Gleiters.", "Enregistrement de la machine d'un pilote.", "Registra la nave de un piloto.", "Immatricolazione Vettura Esclusiva."),
        "\203p\203C\203\215\203b\203g\220\352\227p\203}\203V\203\223\202\360\223o\230^\202\265\202\334" "\202\267\201B",
    }},
    {{
        "You can register Garage Data for up to four machines. ",
        TOOLKIT_B_EURO("Du kannst bis zu vier Gleiter in deinem Fuhrpark anmelden.", "Jusqu'\340 4 machines peuvent \352tre enregistr\351es dans les donn\351es du garage.", "Puedes registrar hasta cuatro naves en el garaje.", "Puoi immatricolare fino a quattro vetture nei dati garage."),
        "\203K\203\214\201[\203W\203f\201[\203^\202\3114\221\344\202\334\202\305\203}\203V\203\223\202" "\360\223o\230^\202\305\202\253\202\334\202\267\201B",
    }},
    {{
        "You can buy a machine!",
        "",
        "",
        "",
        "",
        "\203}\203V\203\223\202\360\224\203\202\244\202\261\202\306\202\252\202\305\202\253\202\334\202" "\267\201B",
    }},
    {{
        "You can change part colors. ",
        TOOLKIT_B_EURO("Die Farbe der Gleiterteile kann ver\344ndert werden.", "Vous pouvez modifier la couleur des \351l\351ments.", "Puedes cambiar el color de los m\363dulos.", "Puoi cambiare i colori dei pezzi."),
        "\203p\201[\203c\202\314\220F\202\360\225\317\202\246\202\351\202\261\202\306\202\252\202\305\202" "\253\202\334\202\267\201B",
    }},
    {{
        "Garage",
        TOOLKIT_B_EURO("Fuhrpark", "Garage", "Garaje", "Garage"),
        "\203K\203\214\201[\203W",
    }},
    {{
        "Emblem Editor",
        TOOLKIT_B_EURO("Abzeichen-Editor", "Editeur d'embl\350me", "Editor de escudos", "Editor simbolo"),
        "\203G\203\223\203u\203\214\203\200\203G\203f\203B\203^",
    }},
    {{
        "F-ZERO Shop",
        TOOLKIT_B_EURO("F-ZERO Shop", "Magasin F-ZERO", "Tienda F-ZERO", "Negozio F-ZERO"),
        "F-ZERO\203V\203\207\203b\203v",
    }},
    {{
        VERSION_SELECT("Use c0x83ad or c0x83b5 to select. ", "Use c0x83ad or c0x83b5 to select. ", "Select Custommode"),
        TOOLKIT_B_EURO("Dr\374cke c0x83ad oder c0x83b5 f\374r die Auswahl.", "Utilisez c0x83ad ou c0x83b5 pour choisir.", "Elige una opci\363n con c0x83ad o c0x83b5.", "Usa c0x83ad o c0x83b5 per scegliere."),
        "c0x83ad\202\251c0x83b5\202\305\215\200\226\332\202\360\221I\202\361\202\305\202\255\202\276\202" "\263\202\242\201B",
    }},
    {{
        "There is no item",
        TOOLKIT_B_EURO("Es gibt kein Item.", "Aucun objet.", "No hay ning\372n objeto.", "Non c'\350 alcun oggetto."),
        "\203A\203C\203e\203\200\202\3151\202\302\202\340\202\240\202\350\202\334\202\271\202\361\n",
    }},
    {{
        "Help Message",
        "Help Message",
        "Help Mssage",
        "Help Mssage",
        "Help Mssage",
        "\203w\203\213\203v\203\201\203b\203Z\201[\203W",
    }},
#if VERSION != VERSION_JPN
    {{
        "Accessing the Memory Card",
        TOOLKIT_B_EURO("Zugriff auf die Memory Card (Speicherkarte)", "Acc\350s \340 la Memory Card (carte m\351moire)", "Accediendo a la Memory Card (tarjeta de memoria)", "Accesso alla Memory Card (Scheda Memoria)"),
        "\203\201\203\202\203\212\201[\203J\201[\203h\202\311\203A\203N\203Z\203X\222\206\202\305\202\267" "\201B   ",
    }},
    {{
        "in Slot A.",
        TOOLKIT_B_EURO("in Steckplatz A.", "dans le Slot A.", "de la Ranura A.", "nello Slot A"),
        "",
    }},
    {{
        "in Slot B.",
        TOOLKIT_B_EURO("in Steckplatz B.", "dans le Slot B.", "de la Ranura B.", "nello Slot B"),
        "",
    }}
#endif
};

ScissorRect customize_scissor_rect;
CustomizeViewCamera customize_view_camera;

/* Loads the scene light turned 45 degrees about the vertical axis. */
static void customize_load_light(void) {
    LightDef *src;
    LightDef light;
    f32 k;
    f32 a;
    f32 b;

    src = &light_menu_def;
    k = 0.7f;
    a = src->dir[0] * k;
    b = src->dir[1] * k;
    light = *src;
    light.dir[0] = a - b;
    light.dir[1] = a + b;
    light.dir[2] = src->dir[2];
    CalcSingleLight(&light);
}

/* Unknown retail object: .rodata 0x76C..0x77B holds four marker colours that no code in this TU reads. */
const GXColor customize_unused_color_white = {0xFF, 0xFF, 0xFF, 0x00};
const GXColor customize_unused_color_yellow = {0xFF, 0xFF, 0x00, 0x00};
const GXColor customize_unused_color_red = {0xFF, 0x00, 0x00, 0x00};
const GXColor customize_unused_color_blue = {0x00, 0x00, 0xFF, 0x00};
ScissorRect customize_slot_scissor_rect;
Vec3 customize_emblem_paste_view_eye;
Vec3 customize_emblem_paste_view_target;
S16Vec3 customize_emblem_paste_view_angles;

/* The stat labels of the machine list. GFZP01 indexes them by the language (the Japanese setting shows
   the English column) and prints them through font_printf_fit_width with a width; the weight line becomes
   "%s %4dkg" and calls the four-scale gauge sels_disp_weight_class_fit. */
#if VERSION == VERSION_PAL
extern void font_printf_fit_width(f32 limit, const char *format, ...);
extern void sels_disp_weight_class_fit(f32 z, f32 size, f32 width, f32 alpha, s32 weight, s32 x, s32 y, s32 align, FontVertexCallback callback);
#define TOOLKIT_B_PRINT(text, width) font_printf_fit_width((width), (text))
#define TOOLKIT_B_NAME_X 446.0f
#define TOOLKIT_B_LABEL_X 390.0f
#define TOOLKIT_B_LABEL_SCALE 0.40625f
#define TOOLKIT_B_LABEL(row) font_printf_fit_width(54.0f, customize_get_message((row), language == LANGUAGE_JAPANESE ? LANGUAGE_ENGLISH : language))
#define TOOLKIT_B_WEIGHT(level) \
    font_printf("%s %4dkg\n", customize_get_message(TOOLKIT_B_MSG(0x20), language), (level)); \
    sels_disp_weight_class_fit(100.0f, 13.0f, 118.0f, alpha, (level), 300, 381, 2, callback)
#else
#define TOOLKIT_B_PRINT(text, width) font_printf(text)
#define TOOLKIT_B_NAME_X 441.0f
#define TOOLKIT_B_LABEL_X 395.0f
#define TOOLKIT_B_LABEL_SCALE 0.48749998f
#define TOOLKIT_B_LABEL(row) font_printf(customize_get_message((row), LANGUAGE_ENGLISH))
#define TOOLKIT_B_WEIGHT(level) \
    font_printf("Weight %4dkg\n", (level)); \
    sels_disp_weight_class(100.0f, 13.0f, alpha, (level), 300, 381, 2, callback)
#endif

void customize_draw_custom_car_spec(s16 id, s16 a, s16 b, s16 c, FontVertexCallback callback, f32 alpha) {
    char text[0x40];
    FontDrawPacket packet;
    FontDrawPacket icon;
    MachineParameterRecord desc;
    s16 language;
    s16 weight;
    s32 col;
    s32 row;

    if (a == -1 || b == -1 || c == -1) {
        customize_draw_car_spec(id, callback, alpha);
        return;
    }

    language = customize_state.language;
#if VERSION != VERSION_JPN
    if (customize_state.language == LANGUAGE_JAPANESE)
#endif
    {
        font_reset();
        font_enable_shadow();
        font_enable_flags(0x80000000);
        font_set_style(2);
        font_set_align(1);
        font_set_scale(0.45833334f, 0.45833334f);
        font_set_pos(284.0f, 329.0f);
        font_set_z(100.0f);
        if (callback != NULL) {
            font_set_vertex_callback(callback);
        }
        font_set_alpha(alpha);
        font_printf("%s\n", parts_get_car_name(a, b, c, text, language));
    }

#if VERSION != VERSION_JPN
    font_reset();
#endif
    font_set_align(9);
    font_set_type(0x23);
    font_enable_uppercase();
    font_set_scale(0.9166667f, 0.9166667f);
    font_set_pos(284.0f, 360.0f);
    font_set_z(100.0f);
    if (callback != NULL) {
        font_set_vertex_callback(callback);
    }
    font_set_alpha(alpha);
    font_printf("%s\n", parts_get_car_name(a, b, c, text, 0));

    font_reset();
    font_enable_shadow();
    font_enable_flags(0x80000000);
    font_set_style(2);
    font_set_z(100.0f);
    font_set_scale(0.5416667f, 0.5416667f);
    {
        FontColor color0 = {0xFF, 0xF2, 0x00, 0xFF};
        font_set_color(color0);
    }
    if (callback != NULL) {
        font_set_vertex_callback(callback);
    }
    font_set_alpha(alpha);

    font_set_pos(TOOLKIT_B_NAME_X, 332.0f);
    font_printf("%s\n", parts_get_grade_name(customize_part_infos[a].grade, text, language));
    font_set_pos(TOOLKIT_B_NAME_X, 345.0f);
    font_printf("%s\n", parts_get_grade_name(customize_part_infos[c].grade, text, language));
    font_set_pos(TOOLKIT_B_NAME_X, 358.0f);
    font_printf("%s\n", parts_get_grade_name(customize_part_infos[b].grade, text, language));

    weight = parts_get_total_weight(a, b, c);
    parts_calc_car_parameters(a, b, c, &desc);

    font_reset();
    font_enable_shadow();
    font_enable_flags(0x80000000);
    font_set_style(2);
    font_set_z(100.0f);
    font_set_scale(TOOLKIT_B_LABEL_SCALE, 0.5416667f);
    if (callback != NULL) {
        font_set_vertex_callback(callback);
    }
    font_set_alpha(alpha);
    font_set_pos(TOOLKIT_B_LABEL_X, 331.0f);
    TOOLKIT_B_LABEL(0x1A);
    font_set_pos(TOOLKIT_B_LABEL_X, 345.0f);
    TOOLKIT_B_LABEL(0x1D);
    font_set_pos(TOOLKIT_B_LABEL_X, 359.0f);
    TOOLKIT_B_LABEL(0x1B);

    packet = sprite_default_packet;
    packet.image = 0x8903;
    packet.x = 320.0f;
    packet.y = 362.0f;
    packet.z = 200.0f;
    packet.flags = 10;
    if (callback != NULL) {
        packet.vertex_callback = callback;
        packet.flags |= 0x04000000;
    }
    packet.alpha = alpha;
    SprToBuf(&packet);

    font_reset();
    font_enable_shadow();
    font_enable_flags(0x80000000);
    font_set_style(2);
    font_set_pos(323.0f, 381.0f);
    font_set_z(100.0f);
    font_set_scale(0.5416667f, 0.5416667f);
    if (callback != NULL) {
        font_set_vertex_callback(callback);
    }
    font_set_alpha(alpha);
    TOOLKIT_B_WEIGHT(weight);

    icon = sprite_default_packet;
    icon.image = 0x890F;
    row = id / 6;
    col = id % 6;
    icon.x = 0.007843138f + col / 6.0f;
    icon.y = 0.007843138f + row / 7.0f;
    icon.scale_x *= 0.14901961f;
    icon.scale_y *= 0.12941177f;
    sprite_add_mask(&icon);

    packet = sprite_default_packet;
    packet.image = 0xA000;
    packet.flags = 10;
    sprite_set_cell_grid(0, 0, 0x78, 0x78, 6, 7);
    sprite_set_cell(&packet, packet.image, col, row);
    packet.x = 132.0f;
    packet.y = 362.0f;
    packet.z = 150.0f;
    packet.scale_x *= 0.8f;
    packet.scale_y *= 0.8f;
    sprite_use_mask(&packet);
    if (callback != NULL) {
        packet.vertex_callback = callback;
        packet.flags |= 0x04000000;
    }
    packet.alpha = alpha;
    SprToBuf(&packet);

    {
        FontColor color1 = {0xFF, 0xFF, 0x00, 0x00};
        sels_disp_param_graph(0x1FB, 0x16A, 100, &desc, 0x8906, color1, callback, 0.3f * alpha);
    }
}

#define SET_RATING_GRADE(v) \
    switch (v) { \
    case 0: grade = 1; break; \
    case 1: grade = 1; break; \
    case 2: grade = 3; break; \
    case 3: grade = 5; break; \
    case 4: grade = 7; break; \
    case 5: grade = 9; break; \
    }

#define BAR(IMG, X, Y, Z, FLAGS) \
    packet = sprite_default_packet; \
    packet.image = IMG; \
    packet.x = X; \
    packet.y = Y; \
    packet.z = Z; \
    packet.flags = FLAGS; \
    if (callback != NULL) { \
        packet.vertex_callback = callback; \
        packet.flags |= 0x04000000; \
    } \
    packet.alpha = alpha; \
    SprToBuf(&packet);

void customize_draw_car_spec(s16 id, FontVertexCallback callback, f32 alpha) {
    MachineParameterRecord desc;
    FontDrawPacket packet;
    FontDrawPacket icon;
    char text[0x40];
    s16 language;
    s16 weight;
    s16 grade;
    s32 idx;
    s32 col;
    s32 row;

    language = customize_state.language;
    if (id == -1) {
#if VERSION != VERSION_JPN
        if (customize_state.language == LANGUAGE_JAPANESE)
#endif
        {
            font_reset();
            font_enable_shadow();
            font_enable_flags(0x80000000);
            font_set_style(2);
            font_set_align(1);
            font_set_scale(0.45833334f, 0.45833334f);
            font_set_pos(320.0f, 380.0f);
            font_set_z(100.0f);
            if (callback != NULL) {
                font_set_vertex_callback(callback);
            }
            font_set_alpha(alpha);
            font_printf(customize_get_message(0xF, language));
        }
        BAR(0x891F, 320.0f, 362.0f, 200.0f, 0xF)
        BAR(0x891F, 320.0f, 362.0f, 200.0f, 0x8000D)
        BAR(0x891F, 320.0f, 362.0f, 200.0f, 0x100007)
        BAR(0x891F, 320.0f, 362.0f, 200.0f, 0x180005)
        BAR(0x890A, 320.0f, 334.0f, 100.0f, 6)
    } else {
        u32 images[41] = {
            0x4A00, 0x5400, 0x3800, 0x3E00, 0x3700, 0x5500, 0x3000, 0x3500,
            0x3A00, 0x4000, 0x4400, 0x5000, 0x3300, 0x2E00, 0x3100, 0x4F00,
            0x3900, 0x3D00, 0x4C00, 0x3F00, 0x4800, 0x5200, 0x4500, 0x5300,
            0x3C00, 0x5600, 0x4300, 0x4200, 0x3200, 0x2F00, 0x3400, 0x3600,
            0x4D00, 0x4600, 0x4100, 0x5100, 0x4E00, 0x4700, 0x3B00, 0x4B00,
            0x4900,
        };

#if VERSION != VERSION_JPN
        if (customize_state.language == LANGUAGE_JAPANESE)
#endif
        {
            font_reset();
            font_enable_shadow();
            font_enable_flags(0x80000000);
            font_set_style(2);
            font_set_align(1);
            font_set_scale(0.45833334f, 0.45833334f);
            font_set_pos(284.0f, 329.0f);
            font_set_z(100.0f);
            if (callback != NULL) {
                font_set_vertex_callback(callback);
            }
            font_set_alpha(alpha);
            font_printf("%s\n", car_get_name(id, language, text));
        }

        packet = sprite_default_packet;
        idx = id;
        packet.image = images[idx];
        packet.x = 284.0f;
        packet.y = 360.0f;
        packet.z = 100.0f;
        packet.flags = 10;
        if (callback != NULL) {
            packet.flags |= 0x04000000;
            packet.vertex_callback = customize_set_slot_scissor;
        }
        packet.alpha = alpha;
        SprToBuf(&packet);

        mem_util_copy(&desc, &machine_parameters.entries[idx], sizeof(desc));
        weight = machine_parameters.entries[idx].weight;

        font_reset();
        font_enable_shadow();
        font_enable_flags(0x80000000);
        font_set_style(2);
        font_set_z(100.0f);
        font_set_scale(0.5416667f, 0.5416667f);
        {
            FontColor color0 = {0xFF, 0xF2, 0x00, 0xFF};
            font_set_color(color0);
        }
        if (callback != NULL) {
            font_set_vertex_callback(callback);
        }
        font_set_alpha(alpha);

        SET_RATING_GRADE(sels_stock_car_ratings[idx][0])
        font_set_pos(TOOLKIT_B_NAME_X, 331.0f);
        font_printf("%s\n", parts_get_grade_name(grade, text, language));
        SET_RATING_GRADE(sels_stock_car_ratings[idx][1])
        font_set_pos(TOOLKIT_B_NAME_X, 345.0f);
        font_printf("%s\n", parts_get_grade_name(grade, text, language));
        SET_RATING_GRADE(sels_stock_car_ratings[idx][2])
        font_set_pos(TOOLKIT_B_NAME_X, 359.0f);
        font_printf("%s\n", parts_get_grade_name(grade, text, language));

        font_reset();
        font_enable_shadow();
        font_enable_flags(0x80000000);
        font_set_style(2);
        font_set_z(100.0f);
        font_set_scale(0.40625f, 0.5416667f);
        if (callback != NULL) {
            font_set_vertex_callback(callback);
        }
        font_set_alpha(alpha);
        font_set_pos(TOOLKIT_B_LABEL_X, 331.0f);
        TOOLKIT_B_LABEL(0x1A);
        font_set_pos(TOOLKIT_B_LABEL_X, 345.0f);
        TOOLKIT_B_LABEL(0x1D);
        font_set_pos(TOOLKIT_B_LABEL_X, 359.0f);
        TOOLKIT_B_LABEL(0x1B);

        BAR(0x8903, 320.0f, 362.0f, 200.0f, 10)

        font_reset();
        font_enable_shadow();
        font_enable_flags(0x80000000);
        font_set_style(2);
        font_set_pos(323.0f, 381.0f);
        font_set_z(100.0f);
        font_set_scale(0.5416667f, 0.5416667f);
        if (callback != NULL) {
            font_set_vertex_callback(callback);
        }
        font_set_alpha(alpha);
        TOOLKIT_B_WEIGHT(weight);

        icon = sprite_default_packet;
        icon.image = 0x890F;
        col = id % 6;
        row = id / 6;
        icon.x = 0.007843138f + col / 6.0f;
        icon.y = 0.007843138f + row / 7.0f;
        icon.scale_x *= 0.14901961f;
        icon.scale_y *= 0.12941177f;
        sprite_add_mask(&icon);

        packet = sprite_default_packet;
        packet.image = 0xA000;
        packet.flags = 10;
        sprite_set_cell_grid(0, 0, 0x78, 0x78, 6, 7);
        sprite_set_cell(&packet, packet.image, col, row);
        packet.x = 132.0f;
        packet.y = 362.0f;
        packet.z = 150.0f;
        packet.scale_x *= 0.8f;
        packet.scale_y *= 0.8f;
        sprite_use_mask(&packet);
        if (callback != NULL) {
            packet.vertex_callback = callback;
            packet.flags |= 0x04000000;
        }
        packet.alpha = alpha;
        SprToBuf(&packet);

        {
            FontColor color1 = {0xFF, 0xFF, 0x00, 0x00};
            sels_disp_param_graph(0x1FB, 0x16A, 100, &desc, 0x8906, color1, callback, 0.3f * alpha);
        }
    }
}

#undef SET_RATING_GRADE
#undef BAR

#define SETUP_SPRITE(id, xv, yv, zv)                                          \
    do {                                                                      \
        sprite = sprite_default_packet;                                           \
        sprite.image = id;                                                   \
        sprite.x = xv;                                                      \
        sprite.y = yv;                                                      \
        sprite.z = zv;                                                      \
        sprite.flags = 10;                                                    \
        if (!screen_is_wide()) {                                                  \
            sprite.vertex_callback = customize_set_scissor;                                         \
            sprite.flags |= 0x04000000;                                       \
        }                                                                     \
    } while (0)

#define TOOLKIT_B_PULSE() \
    mathutil_sin(16384.0f + 65536.0f * (game_menu_frame_count % 60) / 60.0f)
#define SET_COLOR()                                                           \
    do {                                                                      \
        sprite.color.r = 40.0f + 40.0f * TOOLKIT_B_PULSE();                   \
        sprite.color.g = 80.0f + 80.0f * TOOLKIT_B_PULSE();                   \
        sprite.color.b = 80.0f + 80.0f * TOOLKIT_B_PULSE();                   \
    } while (0)

void customize_draw_garage_menu(s16 kind) {
    FontDrawPacket sprite;
    s16 full;
    f32 scale;
    f32 width;
    f32 height;

    full = 640;
    scale = screen_get_xfb_height() / 480.0f;
    width = 640.0f;
    height = 62.0f;
    if (screen_is_wide()) {
        full *= 1.3411765f;
        width *= 1.3411765f;
    }
    if ((customize_state.status & 0x80000000) &&
        (customize_state.status & 0x20000000)) {
        if (customize_state.anim_pos < 8.0f) {
            height = 8.0f;
            width = CLAMP_LOW_FIRST(full * (f32)customize_state.anim_pos / 8.0f, 8.0f, full);
        } else if (customize_state.anim_pos < 16) {
            height = CLAMP_LOW_FIRST(62.0f * (customize_state.anim_pos - 8.0f) / 8.0f, 8.0f, 62.0f);
            width = full;
        } else {
            height = 62.0f;
            width = full;
        }
    } else if ((customize_state.status & 0x80000000) &&
               (customize_state.status & 0x10000000)) {
        if (customize_state.anim_pos < 8.0f) {
            height = CLAMP_LOW_FIRST(62.0f * (1.0f - customize_state.anim_pos / 8.0f), 8.0f, 62.0f);
            width = full;
        } else if (customize_state.anim_pos < 16) {
            height = 8.0f;
            width = CLAMP_LOW_FIRST(full * (1.0f - (customize_state.anim_pos - 8.0f) / 8.0f), 8.0f, full);
        } else {
            width = 8.0f;
            height = 8.0f;
        }
    }
    customize_scissor_rect.x = 320.0f - width / 2.0f;
    customize_scissor_rect.width = width;
    customize_scissor_rect.y = (215.0f - height / 2.0f) * scale;
    customize_scissor_rect.height = height * scale;

    sprite = sprite_default_packet;
    sprite.image = 0x8929;
    sprite.x = 320.0f;
    sprite.y = 215.0f;
    sprite.z = 100.0f;
    sprite.flags = 10;
    sprite_draw_nine_slice(&sprite, width, height, 3.0f, 3.0f);

    if (screen_is_wide()) {
        if (customize_state.status & 0x80000000) {
            if (customize_state.status & 0x20000000) {
                return;
            }
            if (customize_state.status & 0x10000000) {
                return;
            }
        }
    } else if (width != full) {
        return;
    }

    switch (kind) {
    case 0:
        SETUP_SPRITE(0x8920, 180.0f, 215.0f, 90.0f);
        sprite_draw_nine_slice(&sprite, 240.0f, 44.0f, 8.0f, 8.0f);

        SETUP_SPRITE(0x8913, 180.0f, 215.0f, 89.9f);
        sprite.alpha = 0.5f;
        if (customize_state.choice[customize_state.menu_level] == 0) {
            SET_COLOR();
        } else {
            sprite.color = (GXColor){0, 0, 0, 0};
        }
        sprite_draw_nine_slice(&sprite, 240.0f, 44.0f, 7.0f, 7.0f);

        SETUP_SPRITE(0x8920, 460.0f, 215.0f, 90.0f);
        sprite_draw_nine_slice(&sprite, 240.0f, 44.0f, 8.0f, 8.0f);

        SETUP_SPRITE(0x8913, 460.0f, 215.0f, 89.9f);
        sprite.alpha = 0.5f;
        if (customize_state.choice[customize_state.menu_level] == 1) {
            SET_COLOR();
        } else {
            sprite.color = (GXColor){0, 0, 0, 0};
        }
        sprite_draw_nine_slice(&sprite, 240.0f, 44.0f, 7.0f, 7.0f);

        font_reset();
        font_set_align(9);
        font_set_scale(0.6666667f, 0.6666667f);
#if VERSION == VERSION_JPN
        switch (customize_state.language) {
        case LANGUAGE_JAPANESE:
            break;
        case LANGUAGE_ENGLISH:
        default:
            font_set_space_scale(0.5f);
            font_set_scale(0.46666667f, 0.6666667f);
            break;
        }
        font_set_pos(180.0f, 215.0f);
        font_set_z(80.0f);
        font_set_scale(0.60784316f, 0.60784316f);
#else
        switch (customize_state.language) {
        case LANGUAGE_JAPANESE:
            font_set_scale(0.60784316f, 0.60784316f);
            break;
        case LANGUAGE_ENGLISH:
        default:
            font_set_spacing(-3.0f, 0.0f);
            font_set_space_scale(0.5f);
            font_set_scale(0.61960787f, 0.5058824f);
            break;
        }
        font_set_pos(180.0f, 215.0f);
        font_set_z(80.0f);
#endif
        if (!screen_is_wide()) {
            font_set_vertex_callback(customize_set_scissor_outline);
        } else {
            font_set_vertex_callback(sprite_outline_callback);
        }
        font_printf(customize_get_message(16, customize_state.language));
        font_set_pos(460.0f, 215.0f);
        font_set_z(80.0f);
        if (!screen_is_wide()) {
            font_set_vertex_callback(customize_set_scissor_outline);
        } else {
            font_set_vertex_callback(sprite_outline_callback);
        }
        font_printf(customize_get_message(17, customize_state.language));
        break;
    case 1:
    case 2:
        SETUP_SPRITE(0x8920, 100.0f, 216.0f, 90.0f);
        if (kind == 2) {
            sprite.alpha = 0.2f;
        }
        sprite_draw_nine_slice(&sprite, 140.0f, 44.0f, 8.0f, 8.0f);

        SETUP_SPRITE(0x8913, 100.0f, 216.0f, 89.9f);
        sprite.alpha = 0.5f;
        if (kind == 2) {
            sprite.alpha = 0.2f;
        }
        if (customize_state.choice[customize_state.menu_level] == 0) {
            SET_COLOR();
        } else {
            sprite.color = (GXColor){0, 0, 0, 0};
        }
        sprite_draw_nine_slice(&sprite, 140.0f, 44.0f, 7.0f, 7.0f);

        SETUP_SPRITE(0x8920, 250.0f, 216.0f, 90.0f);
        if (kind == 2) {
            sprite.alpha = 0.2f;
        }
        sprite_draw_nine_slice(&sprite, 140.0f, 44.0f, 8.0f, 8.0f);

        SETUP_SPRITE(0x8913, 250.0f, 216.0f, 89.9f);
        sprite.alpha = 0.5f;
        if (kind == 2) {
            sprite.alpha = 0.2f;
        }
        if (customize_state.choice[customize_state.menu_level] == 1) {
            SET_COLOR();
        } else {
            sprite.color = (GXColor){0, 0, 0, 0};
        }
        sprite_draw_nine_slice(&sprite, 140.0f, 44.0f, 7.0f, 7.0f);

        SETUP_SPRITE(0x8920, 400.0f, 216.0f, 90.0f);
        sprite_draw_nine_slice(&sprite, 140.0f, 44.0f, 8.0f, 8.0f);

        SETUP_SPRITE(0x8913, 400.0f, 216.0f, 89.9f);
        sprite.alpha = 0.5f;
        if (customize_state.choice[customize_state.menu_level] == 2) {
            SET_COLOR();
        } else {
            sprite.color = (GXColor){0, 0, 0, 0};
        }
        sprite_draw_nine_slice(&sprite, 140.0f, 44.0f, 7.0f, 7.0f);

        SETUP_SPRITE(0x8920, 550.0f, 216.0f, 90.0f);
        sprite_draw_nine_slice(&sprite, 140.0f, 44.0f, 8.0f, 8.0f);

        SETUP_SPRITE(0x8913, 550.0f, 216.0f, 89.9f);
        sprite.alpha = 0.5f;
        if (customize_state.choice[customize_state.menu_level] == 3) {
            SET_COLOR();
        } else {
            sprite.color = (GXColor){0, 0, 0, 0};
        }
        sprite_draw_nine_slice(&sprite, 140.0f, 44.0f, 7.0f, 7.0f);

        font_reset();
        font_set_align(9);
        font_set_scale(0.6666667f, 0.6666667f);
        switch (customize_state.language) {
        case LANGUAGE_JAPANESE:
            break;
#if VERSION == VERSION_PAL
        case LANGUAGE_ENGLISH:
        case LANGUAGE_GERMAN:
        case LANGUAGE_FRENCH:
        case LANGUAGE_SPANISH:
        case LANGUAGE_ITALIAN:
#else
        case LANGUAGE_ENGLISH:
        default:
#endif
            font_set_space_scale(0.5f);
            font_set_scale(0.46666667f, 0.6666667f);
            break;
        }
        font_set_pos(100.0f, 216.0f);
        font_set_z(80.0f);
        if (!screen_is_wide()) {
            font_set_vertex_callback(customize_set_scissor_outline);
        } else {
            font_set_vertex_callback(sprite_outline_callback);
        }
        if (kind == 2) {
            font_set_alpha(0.2f);
        }
        TOOLKIT_B_PRINT(customize_get_message(11, customize_state.language), 133.0f);
        if (!screen_is_wide()) {
            font_set_vertex_callback(customize_set_scissor_outline);
        } else {
            font_set_vertex_callback(sprite_outline_callback);
        }
        font_set_pos(250.0f, 216.0f);
        font_set_z(80.0f);
        if (kind == 2) {
            font_set_alpha(0.2f);
        }
        TOOLKIT_B_PRINT(customize_get_message(12, customize_state.language), 133.0f);
        if (!screen_is_wide()) {
            font_set_vertex_callback(customize_set_scissor_outline);
        } else {
            font_set_vertex_callback(sprite_outline_callback);
        }
        font_set_pos(400.0f, 216.0f);
        font_set_z(80.0f);
        font_set_alpha(1.0f);
        TOOLKIT_B_PRINT(customize_get_message(13, customize_state.language), 133.0f);
        if (!screen_is_wide()) {
            font_set_vertex_callback(customize_set_scissor_outline);
        } else {
            font_set_vertex_callback(sprite_outline_callback);
        }
        font_set_pos(550.0f, 216.0f);
        font_set_z(80.0f);
        font_set_alpha(1.0f);
        TOOLKIT_B_PRINT(customize_get_message(14, customize_state.language), 133.0f);
    }
}

#undef SETUP_SPRITE
#undef SET_COLOR

s32 customize_parts_shop_view_callback(void) {
    CustomizeItem *item;

    item = &customize_shop_parts[customize_panel.index];
    mem_util_set(&customize_view_camera.eye, 0, 12);
    mem_util_set(&customize_view_camera.target, 0, 12);
    mem_util_copy(&customize_view_camera.eye, &(Vec3){0.0f, 10.0f, -5.0f}, 12);
    mem_util_copy(&customize_view_camera.target, &(Vec3){0.0f, 0.0f, 0.0f}, 12);
    mathutil_mtxA_from_view_look_at_roll(&customize_view_camera.eye, &customize_view_camera.target, 0);
    mathutil_mtxA_to_mtxB();
    customize_load_light();

    mathutil_mtxA_from_mtxB();
    mathutil_mtxA_translate_xyz(0.0f, -0.5f, 0.0f);
    mathutil_mtxA_rotate_x(0x2000);
    mathutil_mtxA_rotate_y(182.04445f * (360 - game_frame_count % 360));
    customize_draw_base();

    mathutil_mtxA_from_mtxB();
    mathutil_mtxA_rotate_x(0x2000);
    mathutil_mtxA_rotate_y(182.04445f * (game_frame_count % 360));
    objput_set_alpha(customize_garage_anim_counter / 10.0f);
    {
        void *cockpit = NULL;
        void *booster = NULL;
        Vec3 origin = {0.0f, 0.0f, 0.0f};

        switch (item->kind) {
        case 0:
            parts_draw_body(customize_part_models.machines[parts_get_index_in_kind(item->id, item->kind)], &cockpit, &booster, customize_parts_lod_shift, 1.0f);
            break;
        case 1:
            parts_draw_cockpit(customize_part_models.machines[parts_get_index_in_kind(item->id, item->kind)], &origin, customize_parts_lod_shift, 1.0f);
            break;
        case 2:
            parts_draw_booster(customize_part_models.machines[parts_get_index_in_kind(item->id, item->kind)], &origin, customize_parts_lod_shift, 1.0f);
            break;
        }
    }
    return 0;
}

s32 customize_item_shop_view_callback(void) {
    CustomizeShopItem *item;
    CustomizeShape *shape;
    Car *machine;
    s16 id;

    item = &customize_shop_items[customize_panel.index];
    mem_util_set(&customize_view_camera.eye, 0, 12);
    mem_util_set(&customize_view_camera.target, 0, 12);
    mem_util_copy(&customize_view_camera.eye, &(Vec3){0.0f, 10.0f, -5.0f}, 12);
    mem_util_copy(&customize_view_camera.target, &(Vec3){0.0f, 0.0f, 0.0f}, 12);
    mathutil_mtxA_from_view_look_at_roll(&customize_view_camera.eye, &customize_view_camera.target, 0);
    mathutil_mtxA_to_mtxB();
    customize_load_light();

    mathutil_mtxA_from_mtxB();
    mathutil_mtxA_translate_xyz(0.0f, -0.5f, 0.0f);
    mathutil_mtxA_rotate_x(0x2000);
    mathutil_mtxA_rotate_y(182.04445f * (360 - game_frame_count % 360));
    customize_draw_base();

    if (customize_shop_item_count > 0) {
        switch (item->kind) {
        case 0:
            shape = (CustomizeShape *)scene_models[SCENE_MODELS_CUSTOM]->entries[4].model;
            objput_load_or_clear_tex_mtxs(1);
            mathutil_mtx_from_identity(av_system_mathutil_data->scratchMtx);
            av_system_mathutil_data->scratchMtx[0][3] = (60.0f - game_frame_count % 120) / 60.0f;
            objput_set_tex_mtx(0, av_system_mathutil_data->scratchMtx);
            objput_load_or_clear_tex_mtxs(1);
            mathutil_mtx_from_identity(av_system_mathutil_data->scratchMtx);
            av_system_mathutil_data->scratchMtx[1][3] = (3.75f - (game_frame_count % 60) / 8) / 3.5f;
            objput_set_tex_mtx(1, av_system_mathutil_data->scratchMtx);
            objput_load_or_clear_tex_mtxs(1);
            mathutil_mtx_from_identity(av_system_mathutil_data->scratchMtx);
            av_system_mathutil_data->scratchMtx[0][3] = (60.0f - game_frame_count % 120) / 60.0f;
            objput_set_tex_mtx(2, av_system_mathutil_data->scratchMtx);
            objput_load_or_clear_tex_mtxs(1);
            mathutil_mtx_from_identity(av_system_mathutil_data->scratchMtx);
            av_system_mathutil_data->scratchMtx[0][3] = -((60.0f - game_frame_count % 120) / 60.0f);
            objput_set_tex_mtx(3, av_system_mathutil_data->scratchMtx);

            mathutil_mtxA_from_mtxB();
            mathutil_mtxA_rotate_x(0x2000);
            mathutil_mtxA_rotate_y(182.04445f * (game_frame_count % 360));
            mathutil_mtxA_scale_uniform(0.5f);
            mathutil_mtxA_translate_xyz(0.0f, 0.2f * mathutil_sin(182.04445f * (game_frame_count * 4 % 360)), 0.0f);
            gxutil_load_pos_nrm_mtxA();
            objput_draw_model(shape);
            break;
        case 1:
            mathutil_mtxA_from_mtxB();
            mathutil_mtxA_rotate_x(0x2000);
            stage_draw_select(1, 1, 210, 17, 208, 208, 1.0f);
            break;
        case 2:
            mathutil_mtxA_from_mtxB();
            mathutil_mtxA_rotate_x(0x2000);
            mathutil_mtxA_rotate_y(182.04445f * (game_frame_count % 360));
            gxutil_load_pos_nrm_mtxA();
            id = ghost_get_staff_car_type(item->ghost_course_id);
            machine = &customize_car_models[id];
            if (id < 0 || id > 40) {
                machine = NULL;
            }
            if (machine == NULL) {
                return 0;
            }
            car_draw(machine, 1, machine, 0, 4, 0.5f);
            break;
        case 3:
            mathutil_mtxA_from_mtxB();
            mathutil_mtxA_rotate_x(0x2000);
            mathutil_mtxA_rotate_y(0x8000);
            mathutil_mtxA_scale_uniform(1.0f + 0.05f * mathutil_sin(182.04445f * (game_frame_count * 4 % 360)));
            mathutil_mtxA_scale_uniform(0.5f);
            mathutil_mtxA_translate_xyz(0.0f, 0.2f * mathutil_sin(182.04445f * (game_frame_count * 4 % 360)), 0.0f);
            gxutil_load_pos_nrm_mtxA();
            objput_draw_model(scene_models[SCENE_MODELS_CUSTOM]->entries[2].model);

            mathutil_mtxA_from_mtxB();
            mathutil_mtxA_rotate_x(0x2000);
            mathutil_mtxA_rotate_y(182.04445f * (game_frame_count * 3 % 360));
            mathutil_mtxA_scale_uniform(0.5f);
            gxutil_load_pos_nrm_mtxA();
            objput_draw_model_at_entry(scene_models[SCENE_MODELS_CUSTOM]->entries[3].model, 1);
            break;
        }
    }
    return 0;
}

/* The stand under the machine: its textures with flag 0x20000 slide along x. */
void customize_draw_base(void) {
    s16 i;
    CustomizeShape *shape;
    CustomizeTexture *texture;

    shape = (CustomizeShape *)scene_models[SCENE_MODELS_CUSTOM]->entries[0].model;
    texture = shape->textures;
    for (i = 0; i < shape->texture_count; i++, texture++) {
        if (texture->flags & 0x20000) {
            objput_load_or_clear_tex_mtxs(1);
            mathutil_mtx_from_identity(av_system_mathutil_data->scratchMtx);
            av_system_mathutil_data->scratchMtx[0][3] = 1.0f - mathutil_sin((s32)(182.04445f * (game_frame_count % 180)) + 0x4000);
            objput_set_tex_mtx(0, av_system_mathutil_data->scratchMtx);
        }
    }
    gxutil_load_pos_nrm_mtxA();
    objput_draw_model(shape);
}

/* The three chosen parts: the category being picked blinks, the other two are faint unless all are shown. */
s32 customize_parts_select_view_callback(void) {
    s16 i;
    s16 index;
    s16 controller;
    s32 saved;
    s32 show_all;
    f32 blink;
    f32 alpha;
    void *cockpit;
    void *booster;
    f32 mtx[3][4];

    index = customize_state.garage_slot;
    controller = customize_state.controller;
    mem_util_set(&customize_view_camera.eye, 0, 12);
    mem_util_set(&customize_view_camera.target, 0, 12);
    mem_util_copy(&customize_view_camera.eye, &(Vec3){0.0f, 10.0f, -5.0f}, 12);
    mem_util_copy(&customize_view_camera.target, &(Vec3){0.0f, 0.0f, 0.0f}, 12);
    mathutil_mtxA_from_view_look_at_roll(&customize_view_camera.eye, &customize_view_camera.target, 0);
    mathutil_mtxA_to_mtxB();
    customize_load_light();

    mathutil_mtxA_from_mtxB();
    mathutil_mtxA_translate_xyz(0.0f, -0.5f, 0.0f);
    mathutil_mtxA_rotate_x(0x2000);
    mathutil_mtxA_rotate_y(182.04445f * (360 - game_frame_count % 360));
    customize_draw_base();

    mathutil_mtxA_from_mtxB();
    mathutil_mtxA_rotate_x(0x2000);
    mathutil_mtxA_rotate_y(182.04445f * (game_frame_count % 360));
    mathutil_mtxA_to_mtx(mtx);
    for (i = 0; i < 25; i++) {
        if (customize_panel.variants[0] == i) {
            saved = 0;
            blink = customize_garage_anim_counter / 10.0f;
            /* PAD_BIT (game/pad.h) stands in here only: plain shifts leave 20 diff lines in this function */
            show_all = (PAD_BIT(pad_buttons[controller].held.buttons, 10) && customize_parts_cust_dialog_active == 0) ? 1 : 0;
            cockpit = NULL;
            booster = NULL;
            if ((customize_garage[index].flags & 0x80000000) | (customize_garage[index].flags & 0x40000000)) {
                saved = 1;
            }

            parts_set_color_record(NULL);
            if (saved == 1 && customize_panel.parts[0].id == customize_garage[index].parts[0].id) {
                parts_set_color_record(&customize_garage[index]);
            }
            if (customize_panel.category == 0) {
                alpha = blink;
            } else if (show_all) {
                alpha = 1.0f;
            } else {
                alpha = 0.25f;
            }
            parts_draw_body_immediate(customize_part_models.machines[customize_panel.variants[0]], &cockpit, &booster, customize_parts_lod_shift, alpha);
            mathutil_mtxA_push();

            parts_set_color_record(NULL);
            if (saved == 1 && customize_panel.parts[1].id == customize_garage[index].parts[1].id) {
                parts_set_color_record(&customize_garage[index]);
            }
            if (customize_panel.category == 1) {
                alpha = blink;
            } else if (show_all) {
                alpha = 1.0f;
            } else {
                alpha = 0.25f;
            }
            parts_draw_cockpit_immediate(customize_part_models.machines[customize_panel.variants[1]], cockpit, customize_parts_lod_shift, alpha);
            mathutil_mtxA_pop();

            parts_set_color_record(NULL);
            if (saved == 1 && customize_panel.parts[2].id == customize_garage[index].parts[2].id) {
                parts_set_color_record(&customize_garage[index]);
            }
            if (customize_panel.category == 2) {
                alpha = blink;
            } else if (show_all) {
                alpha = 1.0f;
            } else {
                alpha = 0.25f;
            }
            parts_draw_booster_immediate(customize_part_models.machines[customize_panel.variants[2]], booster, customize_parts_lod_shift, alpha);
        }
    }
    if (customize_panel.category < 3) {
        mathutil_mtxA_from_mtx(mtx);
        gxutil_load_pos_nrm_mtxA();
        EmbProjectionDummyObjPutMain(&customize_garage_projections[index]);
    }
    return 0;
}

s32 customize_color_change_view_callback(void) {
    s16 index;

    index = customize_state.garage_slot;
    mem_util_set(&customize_view_camera.eye, 0, 12);
    mem_util_set(&customize_view_camera.target, 0, 12);
    mem_util_copy(&customize_view_camera.eye, &(Vec3){0.0f, 10.0f, -5.0f}, 12);
    mem_util_copy(&customize_view_camera.target, &(Vec3){0.0f, 0.0f, 0.0f}, 12);
    mathutil_mtxA_from_view_look_at_roll(&customize_view_camera.eye, &customize_view_camera.target, 0);
    mathutil_mtxA_to_mtxB();
    customize_load_light();

    mathutil_mtxA_from_mtxB();
    mathutil_mtxA_translate_xyz(0.0f, -0.5f, 0.0f);
    mathutil_mtxA_rotate_x(0x2000);
    mathutil_mtxA_rotate_y(182.04445f * (360 - game_frame_count % 360));
    customize_draw_base();

    mathutil_mtxA_from_mtxB();
    mathutil_mtxA_rotate_x(0x2000);
    mathutil_mtxA_rotate_y(182.04445f * (game_frame_count % 360));
    mathutil_mtxA_to_mtx(av_system_mathutil_data->scratchMtx);
    parts_set_color_record(&customize_garage[index]);
    parts_draw_car(customize_garage_part_models[index], customize_parts_lod_shift, 1.0f);
    mathutil_mtxA_from_mtx(av_system_mathutil_data->scratchMtx);
    gxutil_load_pos_nrm_mtxA();
    EmbProjectionDummyObjPutMain(&customize_garage_projections[customize_state.garage_slot]);
    return 0;
}

/* The machine select grid. F-Zero AX's debug build (GFZJ8P Rev C, fzD.customize.rel 0x90026F74) keeps the two
   cell sizes in locals and centres each axis by half a cell times the cell count minus one; GX's constants
   are the folded products. */
s32 customize_car_shop_view_callback(Vec3 *origin) {
    Vec3 base = *origin;
    f32 width = 3.517647f;
    f32 depth = 3.517647f;
    f32 mtx[3][4];
    Vec3 pos;
    Car *machine;
    s16 row;
    s16 col;
    s16 id;
    s32 dim;

    mem_util_set(&customize_view_camera.eye, 0, 12);
    mem_util_set(&customize_view_camera.target, 0, 12);
    customize_view_camera.target.y = base.y;
    mathutil_mtxA_from_view_look_at_roll(&customize_view_camera.eye, &customize_view_camera.target, 0);
    mathutil_mtxA_to_mtxB();
    customize_load_light();

    for (row = 0; row < 7; row++) {
        for (col = 0; col < 7; col++) {
            id = customize_car_map_cells[row][col].id;
            dim = 0;
            if (id == -1 || (customize_car_map_cells[row][col].flags & 0x40000000) ||
                (customize_car_map_cells[row][col].flags & 0x80000000)) {
                continue;
            }
            if (customize_car_map_cells[row][col].flags & 0x08000000) {
                dim = 1;
            }
            mem_util_copy(&pos, &base, 12);
            pos.x += col * width - 6.0f * (0.5f * width);
            pos.z += row * depth - 5.0f * (0.5f * depth);
            mathutil_mtxA_from_translate(&pos);
            mathutil_mtxA_rotate_x(182.04445f * (315.0f - 2.0f * pos.z));
            if (customize_cursor_car == id && dim != 1) {
                mathutil_mtxA_rotate_y(182.04445f * (game_frame_count % 360));
                mathutil_mtxA_scale_uniform(1.3f);
            } else {
                mathutil_mtxA_rotate_y(0x6000);
            }
            mathutil_mtxA_scale_uniform(0.6f);
            mathutil_mtxA_to_mtx(mtx);
            mathutil_mtxA_from_mtxB_mult_right(mtx);
            gxutil_load_pos_nrm_mtxA();
            machine = &customize_car_models[id];
            if (machine == NULL) {
                return 0;
            }
            if (dim == 1) {
                objput_set_mul_color(0.627451f, 0.627451f, 0.627451f, 0.7529412f);
            }
            car_draw(machine, 1, machine, 0, 4, 1.0f);
            objput_set_mul_color(1.0f, 1.0f, 1.0f, 1.0f);
        }
    }
    return 0;
}

/* The same grid for the garage, rows 3.6 apart, only the visible rows (AX fzD.customize.rel 0x900273A0). */
s32 customize_car_select_view_callback(Vec3 *origin) {
    Vec3 base = *origin;
    f32 width = 3.517647f;
    f32 depth = 3.6f;
    f32 mtx[3][4];
    Vec3 pos;
    Car *machine;
    s16 first;
    s16 last;
    s16 row;
    s16 col;
    s16 id;

    mem_util_set(&customize_view_camera.eye, 0, 12);
    mem_util_set(&customize_view_camera.target, 0, 12);
    customize_view_camera.target.y = base.y;
    mathutil_mtxA_from_view_look_at_roll(&customize_view_camera.eye, &customize_view_camera.target, 0);
    mathutil_mtxA_to_mtxB();
    customize_load_light();

    for (row = 0; row < 7; row++) {
        for (col = 0; col < 7; col++) {
            id = customize_car_map_cells[row][col].id;
            if (id == -1 || (customize_car_map_cells[row][col].flags & 0x40000000) ||
                (customize_car_map_cells[row][col].flags & 0x80000000)) {
                continue;
            }
            customize_get_visible_range(&first, &last, 3);
            if ((customize_state.status & 0x80000000) && (customize_state.status & 0x00800000)) {
                if (row < first - 1 || row > last + 1) {
                    continue;
                }
            } else {
                if (row < first || row > last) {
                    continue;
                }
            }
            mem_util_copy(&pos, &base, 12);
            pos.x += col * width - 6.0f * (0.5f * width);
            pos.z += row * depth - 5.0f * (0.5f * depth);
            mathutil_mtxA_from_translate(&pos);
            mathutil_mtxA_rotate_x(182.04445f * (315.0f - 2.0f * pos.z));
            if (customize_cursor_car == id) {
                mathutil_mtxA_rotate_y(182.04445f * (game_frame_count % 360));
                mathutil_mtxA_scale_uniform(1.3f);
            } else {
                mathutil_mtxA_rotate_y(0x6000);
            }
            mathutil_mtxA_scale_uniform(0.6f);
            mathutil_mtxA_to_mtx(mtx);
            mathutil_mtxA_from_mtxB_mult_right(mtx);
            gxutil_load_pos_nrm_mtxA();
            machine = &customize_car_models[id];
            if (machine == NULL) {
                return 0;
            }
            car_draw(machine, 1, machine, 0, 4, 1.0f);
        }
    }
    return 0;
}

/* Unknown retail object: .rodata 0xA1C..0xA3F holds three camera vectors that no code in this TU reads. */
const f32 customize_unused_float_run_a_0 = 0.0f;
const f32 customize_unused_float_run_a_1 = 10.0f;
const f32 customize_unused_float_run_a_2 = -5.0f;
const f32 customize_unused_float_run_a_3 = 0.0f;
const f32 customize_unused_float_run_a_4 = 0.0f;
const f32 customize_unused_float_run_a_5 = 0.0f;
const f32 customize_unused_float_run_a_6 = 0.0f;
const f32 customize_unused_float_run_a_7 = 0.0f;
const f32 customize_unused_float_run_a_8 = 0.0f;

s32 customize_garage_view_callback(s16 *selected) {
    s16 order[4] = {0, 3, 2, 1};
    s16 base[4] = {0, 1, 2, 3};
    f32 mtx[3][4];
    s16 i;
    Vec3 pos;
    MachineRecord *record;
    Car *machine;
    f32 radius;
    f32 bin_angle;
    s16 angle;
    s16 start;
    u8 emblem_count;

    mem_util_set(&customize_view_camera.eye, 0, 12);
    mem_util_set(&customize_view_camera.target, 0, 12);
    mem_util_copy(&customize_view_camera.eye, &(Vec3){0.0f, 5.0f, -15.0f}, 12);
    mem_util_copy(&customize_view_camera.target, &(Vec3){0.0f, 0.0f, 0.0f}, 12);
    mathutil_mtxA_from_view_look_at_roll(&customize_view_camera.eye, &customize_view_camera.target, 0);
    mathutil_mtxA_to_mtxB();
    customize_load_light();

    radius = 5.2117648f;
    for (i = 0; i < 4; i++) {
        if ((customize_state.status & 0x80000000) && (customize_state.status & 0x40000000)) {
            start = customize_state.anim_pos;
        } else {
            start = base[*selected] * 90;
        }
        pos.y = 0.0f;
        angle = start + order[i] * 90;
        angle %= 360;
        bin_angle = 182.04445f * angle;
        pos.x = -radius * mathutil_sin(bin_angle);
        pos.z = -radius * mathutil_sin((s32)bin_angle + 0x4000);
        mathutil_mtxA_from_mtxB();
        pos.y -= 0.5f;
        mathutil_mtxA_translate(&pos);
        mathutil_mtxA_rotate_y(182.04445f * (360 - game_frame_count % 360));
        customize_draw_base();

        mathutil_mtxA_from_mtxB();
        mathutil_mtxA_translate(&pos);
        record = &customize_garage[i];
        if (!(record->flags & 0x80000000)) {
            mathutil_mtxA_rotate_y(0x82D8);
            mathutil_mtxA_scale_uniform(1.0f + 0.05f * mathutil_sin(182.04445f * (game_frame_count * 4 % 360)));
            mathutil_mtxA_scale_uniform(0.5f);
            mathutil_mtxA_translate_xyz(0.0f, 0.2f * mathutil_sin(182.04445f * (game_frame_count * 4 % 360)), 0.0f);
            gxutil_load_pos_nrm_mtxA();
            objput_draw_model(scene_models[SCENE_MODELS_CUSTOM]->entries[1].model);
        } else if (record->flags & 0x40000000) {
            parts_set_color_record(record);
            mathutil_mtxA_rotate_y(182.04445f * (game_frame_count % 360));
            mathutil_mtxA_to_mtx(mtx);
            objput_set_alpha(customize_garage_anim_counter / 10.0f);
            parts_draw_car(customize_garage_part_models[i], customize_parts_lod_shift, 1.0f);
            emblem_count = record->entrant.emblem_count;
            if (emblem_count != 0 && emblem_count <= 4) {
                machine = customize_garage_projections[i].car;
                if (machine != NULL && machine->emblem_models != NULL) {
                    machine->parts = customize_garage_part_models[i];
                    machine->flags |= 0x04000000;
                    mathutil_mtxA_from_mtx(mtx);
                    EmbProjectionDummyObjPutMain(&customize_garage_projections[i]);
                    machine->flags &= ~0x04000000;
                    machine->parts = NULL;
                }
            }
        } else {
            mathutil_mtxA_rotate_y(182.04445f * (game_frame_count % 360));
            car_draw(&customize_garage_car_models[i], 1, &customize_garage_car_models[i], 0, 4, 1.0f);
            emblem_count = record->entrant.emblem_count;
            if (emblem_count != 0 && emblem_count <= 4) {
                machine = customize_garage_projections[i].car;
                if (machine != NULL && machine->emblem_models != NULL) {
                    EmbProjectionDummyObjPutMain(&customize_garage_projections[i]);
                }
            }
        }
    }
    return 0;
}

/* The style every list on these pages is written in. */
#define TEXT_STYLE() \
    font_reset(); \
    font_enable_flags(0x80000000); \
    font_set_style(2); \
    font_set_scale(0.5f, 0.5f)

#define TEXT_COLOR(r, g, b, a) \
    do { \
        FontColor color = {r, g, b, a}; \
        font_set_color(color); \
    } while (0)

/* Unknown retail object: .rodata 0xA6C..0xA8F holds three camera vectors that no code in this TU reads. */
const f32 customize_unused_float_run_b_0 = 0.0f;
const f32 customize_unused_float_run_b_1 = 0.0f;
const f32 customize_unused_float_run_b_2 = -0.21176471f;
const f32 customize_unused_float_run_b_3 = 0.0f;
const f32 customize_unused_float_run_b_4 = 0.0f;
const f32 customize_unused_float_run_b_5 = 0.0f;
const f32 customize_unused_float_run_b_6 = 0.0f;
const f32 customize_unused_float_run_b_7 = 0.0f;
const f32 customize_unused_float_run_b_8 = 0.0f;

void customize_draw_parts_shop_list(s16 x, s16 y, s16 z) {
    FontDrawPacket pkt;
    char text[64];
    s16 first;
    s16 last;
    s16 i;
    s16 language;
    f32 scale;
    f32 scroll;
    f32 row_y;
    f32 wave;
    s16 digit;
    s32 id;
    s16 kind;
    s16 weight;
    s16 grade;
    s16 cost;
    s16 is_new;
    s16 owned;

    language = customize_state.language;
    scale = screen_get_xfb_height() / 480.0f;
    customize_scissor_rect.x = 30;
    customize_scissor_rect.y = 266.0f * scale;
    customize_scissor_rect.width = 640;
    customize_scissor_rect.height = 120.0f * scale;
    customize_get_visible_range(&first, &last, 6);

    pkt = sprite_default_packet;
    pkt.image = 0xA321;
    pkt.x = x;
    pkt.y = y;
    pkt.z = z;
    pkt.flags = 10;
    sprite_draw_nine_slice_margins(&pkt, 547.0f, 173.0f, 7.0f, 7.0f, 23.0f, 7.0f);
    if (first > 0) {
        pkt = sprite_default_packet;
        pkt.image = 0xA317;
        pkt.x = 223.0f;
        pkt.y = 257.0f;
        pkt.z = 10.0f;
        pkt.flags = 10;
        pkt.color = (GXColor){0x00, 0xFF, 0xFF, 0x00};
        if ((customize_state.status & 0x80000000) && (customize_state.status & 0x08000000) && customize_state.anim_end < 0) {
            wave = mathutil_sin(182.04445f * (180.0f * ((f32)customize_state.anim_pos / customize_state.anim_end)));
            pkt.scale_x *= 1.0f + 0.5f * wave;
            pkt.scale_y *= 1.0f + 0.5f * wave;
            pkt.alpha = 1.0f - 0.5f * wave;
        }
        SprToBuf(&pkt);
    }
    if (last < customize_shop_part_count - 1) {
        pkt = sprite_default_packet;
        pkt.image = 0xA317;
        pkt.x = 223.0f;
        pkt.y = 395.0f;
        pkt.z = 10.0f;
        pkt.flags = 0x10000A;
        pkt.color = (GXColor){0x00, 0xFF, 0xFF, 0x00};
        if ((customize_state.status & 0x80000000) && (customize_state.status & 0x08000000) && customize_state.anim_end > 0) {
            wave = mathutil_sin(182.04445f * (180.0f * ((f32)customize_state.anim_pos / customize_state.anim_end)));
            pkt.scale_x *= 1.0f + 0.5f * wave;
            pkt.scale_y *= 1.0f + 0.5f * wave;
            pkt.alpha = 1.0f - 0.5f * wave;
        }
        SprToBuf(&pkt);
    }

    scroll = 20.0f * customize_panel.scroll;
    TEXT_STYLE();
    font_set_pos(x - 137, y - 82);
    font_set_z(10.0f);
    font_set_vertex_callback_param(1.0f);
    TEXT_COLOR(0x00, 0xFF, 0x00, 0x00);
    font_printf(customize_get_message(22, language));
    TEXT_STYLE();
#if VERSION == VERSION_PAL
    font_set_pos(x + 30, y - 82);
#else
    font_set_pos(x + 41, y - 82);
#endif
    font_set_z(10.0f);
    font_set_vertex_callback_param(1.0f);
    TEXT_COLOR(0x00, 0xFF, 0x00, 0x00);
    font_printf(customize_get_message(TOOLKIT_B_MSG(32), language));
    TEXT_STYLE();
#if VERSION == VERSION_JPN
    font_set_pos(x + 98, y - 82);
#elif VERSION == VERSION_PAL
    switch (customize_state.language) {
    case LANGUAGE_JAPANESE:
        font_set_pos(x + 98, y - 82);
        break;
    case LANGUAGE_ENGLISH:
        font_set_pos(x + 92, y - 82);
        break;
    default:
        font_set_pos(x + 87, y - 82);
        break;
    }
#else
    switch (customize_state.language) {
    default:
    case LANGUAGE_JAPANESE:
        font_set_pos(x + 98, y - 82);
        break;
    case LANGUAGE_ENGLISH:
        font_set_pos(x + 92, y - 82);
        break;
    }
#endif
    font_set_z(10.0f);
    font_set_vertex_callback_param(1.0f);
    TEXT_COLOR(0x00, 0xFF, 0x00, 0x00);
#if VERSION == VERSION_PAL
    switch (customize_shop_parts[customize_panel.index].kind) {
    case 0:
        font_printf_fit_width(111.0f, "%s(%s)", customize_get_message(TOOLKIT_B_MSG(33), language), customize_get_message(26, language == LANGUAGE_JAPANESE ? LANGUAGE_ENGLISH : language));
        break;
    case 1:
        font_printf_fit_width(111.0f, "%s(%s)", customize_get_message(TOOLKIT_B_MSG(33), language), customize_get_message(28, language == LANGUAGE_JAPANESE ? LANGUAGE_ENGLISH : language));
        break;
    case 2:
        font_printf_fit_width(111.0f, "%s(%s)", customize_get_message(TOOLKIT_B_MSG(33), language),
                   customize_get_message(TOOLKIT_B_MSG_BOOSTER, language == LANGUAGE_JAPANESE ? LANGUAGE_ENGLISH : language));
        break;
    }
#else
    font_printf("%s", customize_get_message(TOOLKIT_B_MSG(33), language));
    switch (customize_shop_parts[customize_panel.index].kind) {
    case 0:
        font_printf("(%s)", customize_get_message(26, LANGUAGE_ENGLISH));
        break;
    case 1:
        font_printf("(%s)", customize_get_message(28, LANGUAGE_ENGLISH));
        break;
    case 2:
        font_printf("(%s)", customize_get_message(TOOLKIT_B_MSG_BOOSTER, LANGUAGE_ENGLISH));
        break;
    }
#endif
    TEXT_STYLE();
#if VERSION == VERSION_JPN
    font_set_pos(x + 207, y - 82);
#else
    switch (customize_state.language) {
    default:
    case LANGUAGE_JAPANESE:
        font_set_pos(x + 207, y - 82);
        break;
    case LANGUAGE_ENGLISH:
        font_set_pos(x + 227, y - 82);
        break;
    }
#endif
    font_set_z(10.0f);
    font_set_vertex_callback_param(1.0f);
    TEXT_COLOR(0x00, 0xFF, 0x00, 0x00);
    font_printf(customize_get_message(TOOLKIT_B_MSG(34), language));

    for (i = 0; i < customize_shop_part_count; i++) {
        id = customize_shop_parts[i].id;
        kind = customize_shop_parts[i].kind;
        weight = customize_shop_parts[i].weight;
        grade = customize_shop_parts[i].grade;
        cost = customize_shop_parts[i].cost;
        is_new = game_progress_is_part_new(id);
        owned = game_progress_is_part_owned(id);
        if (i < first - 2 || i > last + 2) {
            continue;
        }
        if (i == customize_panel.index) {
            pkt = sprite_default_packet;
            pkt.image = 0xA31E;
            pkt.x = x - 271;
            pkt.y = scroll + (y - 51 + i * 20);
            pkt.z = 12.0f;
            pkt.scale_x *= 67.75f;
            pkt.scale_y *= 2.5f;
            pkt.color.r = 40.0f + 40.0f * TOOLKIT_B_PULSE();
            pkt.color.g = 80.0f + 80.0f * TOOLKIT_B_PULSE();
            pkt.color.b = 80.0f + 80.0f * TOOLKIT_B_PULSE();
            pkt.alpha = 0.35f + 0.15f * TOOLKIT_B_PULSE();
            SprToBuf(&pkt);
        }
        if (is_new) {
            pkt = sprite_default_packet;
            pkt.image = 0xA30B;
            pkt.x = x - 269;
            pkt.y = scroll + (y - 45 + i * 20);
            pkt.z = 10.0f;
            pkt.flags = 0x04000000;
            pkt.vertex_callback = customize_set_scissor;
            SprToBuf(&pkt);
        }

        font_reset();
        font_enable_flags(0x80000000);
        font_set_style(2);
        font_set_align(9);
        font_set_scale(0.5f, 0.5f);
        font_set_pos(x - 202, row_y = scroll + (y - 40 + i * 20));
        font_set_z(10.0f);
        font_set_vertex_callback(customize_set_scissor_outline);
        font_set_vertex_callback_param(1.0f);
        pkt = sprite_default_packet;
        switch (kind) {
        case 0:
            pkt.image = 0xA316;
            font_printf(customize_get_message(26, language));
            break;
        case 1:
            pkt.image = 0xA314;
            font_printf(customize_get_message(28, language));
            break;
        case 2:
            pkt.image = 0xA313;
            font_printf(customize_get_message(TOOLKIT_B_MSG_BOOSTER, language));
            break;
        }
        pkt.x = x - 202;
        pkt.y = row_y;
        pkt.z = 11.0f;
        pkt.flags = 0x0400000A;
        pkt.vertex_callback = customize_set_scissor;
        sprite_draw_nine_slice(&pkt, 80.0f, 16.0f, 6.0f, 6.0f);

        TEXT_STYLE();
        font_set_pos(x - 153, row_y = scroll + (y - 47 + i * 20));
        font_set_z(10.0f);
        font_set_vertex_callback(customize_set_scissor_outline);
        font_set_vertex_callback_param(1.0f);
        font_printf("%s", parts_get_name(id, text, language));
        TEXT_STYLE();
        font_set_pos(x + 19, row_y);
        font_set_z(10.0f);
        font_set_vertex_callback(customize_set_scissor_outline);
        font_set_vertex_callback_param(1.0f);
        font_printf("%4dkg", weight);
        TEXT_STYLE();
        font_set_pos(x + 105, row_y);
        font_set_z(10.0f);
        font_set_vertex_callback(customize_set_scissor_outline);
        font_set_vertex_callback_param(1.0f);
        TEXT_COLOR(0xFF, 0xFF, 0x00, 0x00);
        font_printf("%s", parts_get_grade_name(grade, text, language));

        if (owned) {
            pkt = sprite_default_packet;
            pkt.image = 0xA30F;
            pkt.x = x + 233;
            pkt.y = scroll + (y - 39 + i * 20);
            pkt.z = 10.0f;
            pkt.flags = 0x0400000A;
            pkt.vertex_callback = customize_set_scissor;
            SprToBuf(&pkt);
        } else {
            pkt = sprite_default_packet;
            pkt.image = 0xA302;
            pkt.x = x + 204;
            pkt.y = row_y = scroll + (y - 48 + i * 20);
            pkt.z = 10.0f;
            pkt.flags = 0x04000000;
            pkt.vertex_callback = customize_set_scissor;
            pkt.scale_x = pkt.scale_y = 0.8f;
            SprToBuf(&pkt);

            cost = CLAMP_LOW_FIRST(cost, 0, 99);
            digit = cost / 10 % 10;
            pkt = sprite_default_packet;
            pkt.image = 0xA31F;
            pkt.x = x + 236;
            pkt.y = row_y;
            pkt.z = 10.0f;
            pkt.flags = 0x04000000;
            pkt.vertex_callback = customize_set_scissor;
            sprite_set_cell_grid(0, 0, 12, 16, 10, 9);
            sprite_set_cell(&pkt, pkt.image, digit % 10, digit / 10);
            SprToBuf(&pkt);

            pkt = sprite_default_packet;
            pkt.image = 0xA31F;
            pkt.x = x + 248;
            pkt.y = row_y;
            pkt.z = 10.0f;
            pkt.flags = 0x04000000;
            pkt.vertex_callback = customize_set_scissor;
            sprite_set_cell_grid(0, 0, 12, 16, 10, 9);
            digit = cost % 10;
            sprite_set_cell(&pkt, pkt.image, digit % 10, digit / 10);
            SprToBuf(&pkt);
        }
    }
}

void customize_draw_item_shop_list(s16 x, s16 y, s16 z) {
    FontDrawPacket pkt;
    char text[64];
    s16 first;
    s16 last;
    s16 i;
    s16 language;
    f32 scale;
    f32 scroll;
    f32 row_y;
    f32 wave;
    s16 digit;
    s16 id;
    s16 kind;
    s16 cost;
    s16 is_new;
    s16 owned;

    language = customize_state.language;
    scale = screen_get_xfb_height() / 480.0f;
    customize_scissor_rect.x = 30;
    customize_scissor_rect.y = 286.0f * scale;
    customize_scissor_rect.width = 640;
    customize_scissor_rect.height = 100.0f * scale;
    customize_get_visible_range(&first, &last, 5);

    pkt = sprite_default_packet;
    pkt.image = 0xA321;
    pkt.x = x;
    pkt.y = y;
    pkt.z = z;
    pkt.flags = 10;
    sprite_draw_nine_slice_margins(&pkt, 547.0f, 153.0f, 7.0f, 7.0f, 23.0f, 7.0f);
    if (first > 0) {
        pkt = sprite_default_packet;
        pkt.image = 0xA317;
        pkt.x = 223.0f;
        pkt.y = 277.0f;
        pkt.z = 10.0f;
        pkt.flags = 10;
        pkt.color = (GXColor){0x00, 0xFF, 0xFF, 0x00};
        if ((customize_state.status & 0x80000000) && (customize_state.status & 0x08000000) && customize_state.anim_end < 0) {
            wave = mathutil_sin(182.04445f * (180.0f * ((f32)customize_state.anim_pos / customize_state.anim_end)));
            pkt.scale_x *= 1.0f + 0.5f * wave;
            pkt.scale_y *= 1.0f + 0.5f * wave;
            pkt.alpha = 1.0f - 0.5f * wave;
        }
        SprToBuf(&pkt);
    }
    if (last < customize_shop_item_count - 1) {
        pkt = sprite_default_packet;
        pkt.image = 0xA317;
        pkt.x = 223.0f;
        pkt.y = 395.0f;
        pkt.z = 10.0f;
        pkt.flags = 0x10000A;
        pkt.color = (GXColor){0x00, 0xFF, 0xFF, 0x00};
        if ((customize_state.status & 0x80000000) && (customize_state.status & 0x08000000) && customize_state.anim_end > 0) {
            wave = mathutil_sin(182.04445f * (180.0f * ((f32)customize_state.anim_pos / customize_state.anim_end)));
            pkt.scale_x *= 1.0f + 0.5f * wave;
            pkt.scale_y *= 1.0f + 0.5f * wave;
            pkt.alpha = 1.0f - 0.5f * wave;
        }
        SprToBuf(&pkt);
    }

    scroll = 20.0f * customize_panel.scroll;
    TEXT_STYLE();
    font_set_pos(x - 153, y - 72);
    font_set_z(10.0f);
    font_set_vertex_callback_param(1.0f);
    TEXT_COLOR(0x00, 0xFF, 0x00, 0x00);
    font_printf(customize_get_message(21, language));
    TEXT_STYLE();
    font_set_pos(x + 204, y - 72);
    font_set_z(10.0f);
    font_set_vertex_callback_param(1.0f);
    TEXT_COLOR(0x00, 0xFF, 0x00, 0x00);
    font_printf(customize_get_message(TOOLKIT_B_MSG(34), language));

    for (i = 0; i < customize_shop_item_count; i++) {
        id = customize_shop_items[i].id;
        kind = customize_shop_items[i].kind;
        cost = customize_shop_items[i].cost;
        is_new = game_progress_is_item_new(id);
        owned = game_progress_is_item_owned(id);
        if (i < first - 2 || i > last + 2) {
            continue;
        }
        if (i == customize_panel.index) {
            pkt = sprite_default_packet;
            pkt.image = 0xA31E;
            pkt.x = x - 271;
            pkt.y = scroll + (y - 40 + i * 20);
            pkt.z = 12.0f;
            pkt.scale_x *= 67.75f;
            pkt.scale_y *= 2.5f;
            pkt.color.r = 40.0f + 40.0f * TOOLKIT_B_PULSE();
            pkt.color.g = 80.0f + 80.0f * TOOLKIT_B_PULSE();
            pkt.color.b = 80.0f + 80.0f * TOOLKIT_B_PULSE();
            pkt.alpha = 0.35f + 0.15f * TOOLKIT_B_PULSE();
            pkt.alpha = 0.5f;
            SprToBuf(&pkt);
        }
        if (is_new) {
            pkt = sprite_default_packet;
            pkt.image = 0xA30B;
            pkt.x = x - 269;
            pkt.y = scroll + (y - 35 + i * 20);
            pkt.z = 10.0f;
            pkt.flags = 0x04000000;
            pkt.vertex_callback = customize_set_scissor;
            SprToBuf(&pkt);
        }

        font_reset();
        font_enable_flags(0x80000000);
        font_set_style(2);
        font_set_align(9);
        font_set_scale(0.5f, 0.5f);
        font_set_pos(x - 202, row_y = scroll + (y - 30 + i * 20));
        font_set_z(10.0f);
        font_set_vertex_callback(customize_set_scissor_outline);
        font_set_vertex_callback_param(1.0f);
        pkt = sprite_default_packet;
        switch (kind) {
        case 0:
            pkt.image = 0xA315;
            break;
        case 1:
            pkt.image = 0xA313;
            break;
        case 2:
            pkt.image = 0xA312;
            break;
        case 3:
            pkt.image = 0xA314;
            break;
        }
        TOOLKIT_B_PRINT(game_progress_get_item_kind_name(kind, language, text), 73.0f);
        pkt.x = x - 202;
        pkt.y = row_y;
        pkt.z = 11.0f;
        pkt.flags = 0x0400000A;
        pkt.vertex_callback = customize_set_scissor;
        sprite_draw_nine_slice(&pkt, 80.0f, 16.0f, 6.0f, 6.0f);

        TEXT_STYLE();
        font_set_pos(x - 153, scroll + (y - 37 + i * 20));
        font_set_z(10.0f);
        font_set_vertex_callback(customize_set_scissor_outline);
        font_set_vertex_callback_param(1.0f);
        font_printf(game_progress_get_item_name(id, language, text));

        if (owned) {
            pkt = sprite_default_packet;
            pkt.image = 0xA30F;
            pkt.x = x + 233;
            pkt.y = scroll + (y - 29 + i * 20);
            pkt.z = 10.0f;
            pkt.flags = 0x0400000A;
            pkt.vertex_callback = customize_set_scissor;
            SprToBuf(&pkt);
        } else {
            pkt = sprite_default_packet;
            pkt.image = 0xA302;
            pkt.x = x + 204;
            pkt.y = row_y = scroll + (y - 38 + i * 20);
            pkt.z = 10.0f;
            pkt.flags = 0x04000000;
            pkt.vertex_callback = customize_set_scissor;
            pkt.scale_x = pkt.scale_y = 0.8f;
            SprToBuf(&pkt);

            cost = CLAMP_LOW_FIRST(cost, 0, 99);
            digit = cost / 10 % 10;
            pkt = sprite_default_packet;
            pkt.image = 0xA31F;
            pkt.x = x + 236;
            pkt.y = row_y;
            pkt.z = 10.0f;
            pkt.flags = 0x04000000;
            pkt.vertex_callback = customize_set_scissor;
            sprite_set_cell_grid(0, 0, 12, 16, 10, 9);
            sprite_set_cell(&pkt, pkt.image, digit % 10, digit / 10);
            SprToBuf(&pkt);

            pkt = sprite_default_packet;
            pkt.image = 0xA31F;
            pkt.x = x + 248;
            pkt.y = row_y;
            pkt.z = 10.0f;
            pkt.flags = 0x04000000;
            pkt.vertex_callback = customize_set_scissor;
            sprite_set_cell_grid(0, 0, 12, 16, 10, 9);
            digit = cost % 10;
            sprite_set_cell(&pkt, pkt.image, digit % 10, digit / 10);
            SprToBuf(&pkt);
        }
    }
}

void CD_PartsShopDisp(void) {
    FontDrawPacket pkt;
    s16 first;
    s16 last;
    f32 length;

    SelS_DispPolygonBG((void *)1);
    customize_render_views[0].clear = 0;
    customize_render_views[0].fill = 0;
    customize_render_views[0].left = 0.0f;
    customize_render_views[0].top = -71.0f;
    customize_render_views[0].width = customize_render_views[0].scissor_width;
    customize_render_views[0].height = customize_render_views[0].scissor_height;
#if VERSION != VERSION_JPN
    customize_render_views[0].aspect = get_aspect_ratio();
#endif
    render_view_draw(&customize_render_views[0], (RenderViewCallback)customize_parts_shop_view_callback, NULL);
    customize_draw_tickets(552, 25, 5, 15, game_progress.tickets);
#if VERSION == VERSION_JPN
    if (customize_shop_part_count > 6)
#endif
    {
        length = CLAMP_LOW_FIRST(6.0f / customize_shop_part_count, 0.0f, 1.0f);
        customize_get_visible_range(&first, &last, 6);
        customize_draw_scroll_bar(594, 230, 10, 16.0f, 172.0f, (first + last) / 2.0f / (customize_shop_part_count - 1.0f), length);
    }
    customize_draw_parts_shop_list(303, 316, 200);
    SelS_DispSpriteBG();
    sels_disp_button_guide(TOOLKIT_B_MODE_A);
    pkt = sprite_default_packet;
    pkt.image = 0xA310;
    pkt.x = 63.0f;
    pkt.y = 16.0f;
    pkt.z = 10.0f;
    SprToBuf(&pkt);
}

/* A vertical scroll bar: position and length are fractions of the list. */
void customize_draw_scroll_bar(s16 x, s16 y, s16 z, f32 width, f32 height, f32 position, f32 length) {
    FontDrawPacket pkt;
    f32 bottom;
    f32 travel;
    f32 size;
    f32 offset;

    bottom = height - 4.0f;
    travel = bottom - 24.0f;
    pkt = sprite_default_packet;
    pkt.image = 0x8921;
    pkt.x = x;
    pkt.y = y;
    pkt.z = z;
    pkt.flags = 6;
    sprite_draw_nine_slice_margins(&pkt, width, height, 7.0f, 7.0f, 23.0f, 7.0f);
    size = travel * CLAMP_LOW_FIRST(length, 0.0f, 1.0f);
    pkt = sprite_default_packet;
    pkt.image = 0x8902;
    pkt.x = x;
    offset = CLAMP_LOW_FIRST(24.0f + travel * CLAMP_LOW_FIRST(position, 0.0f, 1.0f), 24.0f + size / 2.0f, bottom - size / 2.0f);
    pkt.y = y + offset;
    pkt.z = z - 1;
    pkt.flags = 10;
    sprite_draw_nine_slice(&pkt, 12.0f, size, 5.0f, 5.0f);
}

/* The four tabs of the machine page: three part categories and the pilot. */
void customize_draw_category_tabs(s16 x, s16 y, s16 z, s16 step, s32 no_pilot) {
    FontDrawPacket pkt;
    char text[64];
    s16 i;
    s16 language;

    language = customize_state.language;
    for (i = 0; i < 4; i++) {
        s16 labels[4] = {23, 24, 25, TOOLKIT_B_MSG(31)};

        pkt = sprite_default_packet;
        pkt.image = 0x8904;
        pkt.x = x + i * step;
        pkt.y = y;
        pkt.z = z;
        pkt.flags = 10;
        if (no_pilot == 1 && i == 3) {
            pkt.alpha = 0.2f;
        }
        sprite_draw_nine_slice(&pkt, 127.0f, 40.0f, 8.0f, 8.0f);
        if (customize_panel.category == i) {
            pkt = sprite_default_packet;
            pkt.image = 0x8913;
            pkt.x = x + i * step;
            pkt.y = y;
            pkt.z = z - 0.1f;
            pkt.flags = 10;
            pkt.alpha = 0.5f;
            if (no_pilot == 1 && i == 3) {
                pkt.alpha = 0.2f;
            }
            pkt.color.r = 40.0f + 40.0f * TOOLKIT_B_PULSE();
            pkt.color.g = 80.0f + 80.0f * TOOLKIT_B_PULSE();
            pkt.color.b = 80.0f + 80.0f * TOOLKIT_B_PULSE();
            sprite_draw_nine_slice(&pkt, 127.0f, 40.0f, 7.0f, 7.0f);
        }

        font_reset();
        font_set_align(1);
#if VERSION == VERSION_JPN
        font_set_scale(0.5416667f, 0.5416667f);
#elif VERSION == VERSION_PAL
        switch (customize_state.language) {
        case LANGUAGE_JAPANESE:
            font_set_scale(0.5416667f, 0.5416667f);
            break;
        case LANGUAGE_ENGLISH:
        case LANGUAGE_GERMAN:
        case LANGUAGE_FRENCH:
        case LANGUAGE_SPANISH:
        case LANGUAGE_ITALIAN:
        default:
            font_set_scale(0.45833334f, 0.5416667f);
            break;
        }
#else
        switch (customize_state.language) {
        case LANGUAGE_JAPANESE:
        default:
            font_set_scale(0.5416667f, 0.5416667f);
            break;
        case LANGUAGE_ENGLISH:
            font_set_scale(0.45833334f, 0.5416667f);
            break;
        }
#endif
        font_set_spacing(-2.0f, 0.0f);
        TEXT_COLOR(0xFF, 0xFF, 0xFF, 0x00);
        font_set_pos(pkt.x, pkt.y - 15.0f);
        font_set_z(pkt.z - 1.0f);
        font_set_vertex_callback(sprite_outline_callback);
        if (no_pilot == 1 && i == 3) {
            font_set_alpha(0.2f);
        }
        switch (customize_state.language) {
        case LANGUAGE_ENGLISH:
        default:
            font_set_space_scale(0.5f);
            break;
        case LANGUAGE_JAPANESE:
            break;
        }
        TOOLKIT_B_PRINT(customize_get_message(labels[i], language), 99.0f);

        font_reset();
        font_set_align(1);
        font_enable_flags(0x80000000);
        font_set_style(2);
        font_set_scale(0.41666666f, 0.5f);
        TEXT_COLOR(0xFF, 0xFF, 0x00, 0x00);
        font_set_pos(pkt.x, pkt.y + 5.0f - 1.0f);
        font_set_z(pkt.z - 1.0f);
        font_set_vertex_callback(sprite_outline_callback);
        font_set_vertex_callback_param(1.0f);
        if (no_pilot == 1 && i == 3) {
            font_set_alpha(0.2f);
        }
        switch (customize_state.language) {
        case LANGUAGE_ENGLISH:
        default:
            font_set_space_scale(0.5f);
            break;
        case LANGUAGE_JAPANESE:
            break;
        }
        if (i == 3) {
            s16 machine = customize_panel.car;

            switch (customize_state.language) {
            case LANGUAGE_JAPANESE:
                font_printf("%s\n", rob_chara_names_japanese[sels_get_car_chara_id(machine)]);
                break;
            default:
                font_printf("%s\n", rob_chara_names[sels_get_car_chara_id(machine)]);
                break;
            }
        } else {
            font_printf("%s", parts_get_name(customize_part_infos[customize_panel.parts[i].id].id, text, language));
        }
    }
}

void customize_set_scissor(const struct FontDrawPacket *packet, struct FontVertex *vertices) {
    (void)packet;
    (void)vertices;
    gx_cache_set_scissor(customize_scissor_rect.x, customize_scissor_rect.y, customize_scissor_rect.width, customize_scissor_rect.height);
}

void customize_set_slot_scissor(const struct FontDrawPacket *packet, struct FontVertex *vertices) {
    (void)packet;
    (void)vertices;
    gx_cache_set_scissor(customize_slot_scissor_rect.x, customize_slot_scissor_rect.y, customize_slot_scissor_rect.width, customize_slot_scissor_rect.height);
}

void customize_set_scissor_outline(const struct FontDrawPacket *packet, struct FontVertex *vertices) {
    gx_cache_set_scissor(customize_scissor_rect.x, customize_scissor_rect.y, customize_scissor_rect.width, customize_scissor_rect.height);
    sprite_outline_callback(packet, vertices);
}

void customize_draw_parts_select_list(s16 x, s16 y, s16 z) {
    FontDrawPacket pkt;
    char text[64];
    s16 first;
    s16 last;
    s16 i;
    s16 language;
    f32 scale;
    f32 scroll;
    f32 row_y;
    f32 wave;
    s16 item;
    s16 weight;
    s16 grade;

    language = customize_state.language;
    scale = screen_get_xfb_height() / 480.0f;
    customize_scissor_rect.x = 38;
    customize_scissor_rect.y = 161.0f * scale;
    customize_scissor_rect.width = 260;
    customize_scissor_rect.height = 127.0f * scale;

    pkt = sprite_default_packet;
    pkt.image = 0x8921;
    pkt.x = x;
    pkt.y = y;
    pkt.z = z;
    pkt.flags = 10;
    sprite_draw_nine_slice_margins(&pkt, 278.0f, 184.0f, 7.0f, 7.0f, 23.0f, 7.0f);
    if (customize_panel.category != 4) {
        font_reset();
        font_enable_flags(0x80000000);
        font_set_style(2);
        font_set_scale(0.45833334f, 0.45833334f);
        font_set_pos(47.0f, 127.0f);
        font_set_z(10.0f);
        font_set_vertex_callback(sprite_outline_callback);
        font_set_vertex_callback_param(1.0f);
        TEXT_COLOR(0x19, 0xFF, 0x19, 0x00);
        font_printf("%s", parts_get_kind_name(customize_panel.category, text, language));

        font_reset();
        font_enable_flags(0x80000000);
        font_set_style(2);
        font_set_scale(0.45833334f, 0.45833334f);
#if VERSION == VERSION_JPN
        font_set_pos(216.0f, 127.0f);
#elif VERSION == VERSION_PAL
        switch (customize_state.language) {
        case LANGUAGE_JAPANESE:
            font_set_pos(216.0f, 127.0f);
            break;
        case LANGUAGE_ENGLISH:
        default:
            font_set_pos(197.0f, 127.0f);
            break;
        }
#else
        switch (customize_state.language) {
        case LANGUAGE_JAPANESE:
        default:
            font_set_pos(216.0f, 127.0f);
            break;
        case LANGUAGE_ENGLISH:
            font_set_pos(197.0f, 127.0f);
            break;
        }
#endif
        font_set_z(10.0f);
        font_set_vertex_callback(sprite_outline_callback);
        font_set_vertex_callback_param(1.0f);
        TEXT_COLOR(0x19, 0xFF, 0x19, 0x00);
        font_printf(customize_get_message(TOOLKIT_B_MSG(32), language));

        font_reset();
        font_enable_flags(0x80000000);
        font_set_style(2);
        font_set_scale(0.45833334f, 0.45833334f);
#if VERSION == VERSION_JPN
        font_set_pos(269.0f, 127.0f);
#elif VERSION == VERSION_PAL
        switch (customize_state.language) {
        case LANGUAGE_JAPANESE:
            font_set_pos(269.0f, 127.0f);
            break;
        case LANGUAGE_ENGLISH:
        default:
            font_set_pos(250.0f, 127.0f);
            break;
        }
#else
        switch (customize_state.language) {
        case LANGUAGE_JAPANESE:
        default:
            font_set_pos(269.0f, 127.0f);
            break;
        case LANGUAGE_ENGLISH:
            font_set_pos(250.0f, 127.0f);
            break;
        }
#endif
        font_set_z(10.0f);
        font_set_vertex_callback(sprite_outline_callback);
        font_set_vertex_callback_param(1.0f);
        TEXT_COLOR(0x19, 0xFF, 0x19, 0x00);
        TOOLKIT_B_PRINT(customize_get_message(TOOLKIT_B_MSG(33), language), 50.0f);
    }

    customize_get_visible_range(&first, &last, 6);
    if (first > 0) {
        pkt = sprite_default_packet;
        pkt.image = 0x890D;
        pkt.x = 181.0f;
        pkt.y = 152.0f;
        pkt.z = 10.0f;
        pkt.flags = 10;
        pkt.color = (GXColor){0x00, 0xFF, 0xFF, 0x00};
        if ((customize_state.status & 0x80000000) && (customize_state.status & 0x08000000) && customize_state.anim_end < 0) {
            wave = mathutil_sin(182.04445f * (180.0f * ((f32)customize_state.anim_pos / customize_state.anim_end)));
            pkt.scale_x *= 1.0f + 0.5f * wave;
            pkt.scale_y *= 1.0f + 0.5f * wave;
            pkt.alpha = 1.0f - 0.5f * wave;
        }
        SprToBuf(&pkt);
    }
    if (last < customize_panel.choices[customize_panel.category].count - 1) {
        pkt = sprite_default_packet;
        pkt.image = 0x890D;
        pkt.x = 181.0f;
        pkt.y = 297.0f;
        pkt.z = 10.0f;
        pkt.flags = 0x10000A;
        pkt.color = (GXColor){0x00, 0xFF, 0xFF, 0x00};
        if ((customize_state.status & 0x80000000) && (customize_state.status & 0x08000000) && customize_state.anim_end > 0) {
            wave = mathutil_sin(182.04445f * (180.0f * ((f32)customize_state.anim_pos / customize_state.anim_end)));
            pkt.scale_x *= 1.0f + 0.5f * wave;
            pkt.scale_y *= 1.0f + 0.5f * wave;
            pkt.alpha = 1.0f - 0.5f * wave;
        }
        SprToBuf(&pkt);
    }

    scroll = 23.0f * customize_panel.scroll;
    for (i = 0; i < customize_panel.choices[customize_panel.category].count; i++) {
        item = customize_panel.choices[customize_panel.category].items[i];
        weight = customize_part_infos[item].weight;
        grade = customize_part_infos[item].grade;
        if (item == customize_panel.parts[customize_panel.category].id) {
            pkt = sprite_default_packet;
            pkt.image = 0x891E;
            pkt.x = x - 137;
            pkt.y = scroll + (y - 57 + i * 23);
            pkt.z = 11.0f;
            pkt.scale_x *= 34.25f;
            pkt.scale_y *= 2.5f;
            pkt.color.r = 40.0f + 40.0f * TOOLKIT_B_PULSE();
            pkt.color.g = 80.0f + 80.0f * TOOLKIT_B_PULSE();
            pkt.color.b = 80.0f + 80.0f * TOOLKIT_B_PULSE();
            pkt.alpha = 0.35f + 0.15f * TOOLKIT_B_PULSE();
            SprToBuf(&pkt);
        }

        font_reset();
        font_enable_flags(0x80000000);
        font_set_style(2);
        font_set_scale(0.45833334f, 0.45833334f);
        row_y = scroll + (161 + i * 23);
        font_set_pos(38.0f, row_y);
        font_set_z(10.0f);
        font_set_vertex_callback(customize_set_scissor_outline);
        font_set_vertex_callback_param(1.0f);
        font_printf("%s", parts_get_name(item, text, language));

        font_reset();
        font_enable_flags(0x80000000);
        font_set_style(2);
        font_set_scale(0.45833334f, 0.45833334f);
        font_set_pos(198.0f, row_y);
        font_set_z(10.0f);
        font_set_vertex_callback(customize_set_scissor_outline);
        font_set_vertex_callback_param(1.0f);
        font_printf("%4dkg\n", weight);

        font_reset();
        font_enable_flags(0x80000000);
        font_set_style(2);
        font_set_scale(0.45833334f, 0.45833334f);
        font_set_pos(276.0f, row_y);
        font_set_z(10.0f);
        font_set_vertex_callback(customize_set_scissor_outline);
        font_set_vertex_callback_param(1.0f);
        TEXT_COLOR(0xFF, 0xFF, 0x00, 0x00);
        font_printf("%s", parts_get_grade_name(grade, text, language));
    }
}

/* One pilot card: the frame in four mirrored corners, the pilot's portrait, the car number
   and name in the font's condensed letters. */
void customize_draw_pilot_card(s16 car, s16 x, s16 y, s16 z, f32 alpha, f32 scale, f32 icon_scale) {
    FontDrawPacket pkt;
    char name[64];
    s32 number;
    s16 digit;
    s16 i;
    f32 ratio;

    pkt = sprite_default_packet;
    pkt.image = 0x8919;
    pkt.x = x;
    pkt.y = y;
    pkt.z = z;
    pkt.alpha = alpha;
    pkt.flags = 0x0400000F;
    pkt.vertex_callback = customize_set_scissor;
    pkt.color = (GXColor){0x00, 0xFF, 0xFF, 0x00};
    pkt.scale_x *= scale;
    pkt.scale_y *= scale;
    SprToBuf(&pkt);
    pkt = sprite_default_packet;
    pkt.image = 0x8919;
    pkt.x = x;
    pkt.y = y;
    pkt.z = z;
    pkt.alpha = alpha;
    pkt.flags = 0x0408000D;
    pkt.vertex_callback = customize_set_scissor;
    pkt.color = (GXColor){0x00, 0xFF, 0xFF, 0x00};
    pkt.scale_x *= scale;
    pkt.scale_y *= scale;
    SprToBuf(&pkt);
    pkt = sprite_default_packet;
    pkt.image = 0x8919;
    pkt.x = x;
    pkt.y = y;
    pkt.z = z;
    pkt.alpha = alpha;
    pkt.flags = 0x04100007;
    pkt.vertex_callback = customize_set_scissor;
    pkt.color = (GXColor){0x00, 0xFF, 0xFF, 0x00};
    pkt.scale_x *= scale;
    pkt.scale_y *= scale;
    SprToBuf(&pkt);
    pkt = sprite_default_packet;
    pkt.image = 0x8919;
    pkt.x = x;
    pkt.y = y;
    pkt.z = z;
    pkt.alpha = alpha;
    pkt.flags = 0x04180005;
    pkt.vertex_callback = customize_set_scissor;
    pkt.color = (GXColor){0x00, 0xFF, 0xFF, 0x00};
    pkt.scale_x *= scale;
    pkt.scale_y *= scale;
    SprToBuf(&pkt);

    {
    u32 pictures[44] = {
        0x6500, 0x6D00, 0x8000, 0x5800, 0x6900, 0x7500, 0x6400, 0x7400, 0x6300, 0x6C00, 0x5A00,
        0x6E00, 0x8200, 0x6B00, 0x7900, 0x6800, 0x6A00, 0x5900, 0x6F00, 0x5700, 0x7200, 0x7E00,
        0x7300, 0x7100, 0x5B00, 0x8100, 0x6200, 0x7A00, 0x5D00, 0x7C00, 0x5C00, 0x6100, 0x6000,
        0x5E00, 0x7F00, 0x5F00, 0x7700, 0x7000, 0x7600, 0x7800, 0x7D00, 0x6700, 0x7B00, 0x6600,
    };

    pkt = sprite_default_packet;
    pkt.image = pictures[sels_get_car_chara_id(car)];
    pkt.x = x;
    pkt.y = y;
    pkt.z = z - 1;
    pkt.alpha = alpha;
    pkt.flags = 0x0400000A;
    pkt.vertex_callback = customize_set_scissor;
    pkt.scale_x *= 0.75f;
    pkt.scale_y *= 0.75f;
    pkt.scale_x *= icon_scale;
    pkt.scale_y *= icon_scale;
    SprToBuf(&pkt);
    }

    number = car == CAR_DARKS ? 0 : car > 30 ? car : car + 1;
    pkt = sprite_default_packet;
    pkt.image = 0x891A;
    pkt.x = x - 37.0f * scale;
    pkt.y = y - 74.0f * scale;
    pkt.z = z;
    pkt.alpha = alpha;
    pkt.flags = 0x04000005;
    pkt.vertex_callback = customize_set_scissor;
    pkt.color = (GXColor){0x00, 0xFF, 0xFF, 0x00};
    pkt.scale_x *= scale;
    pkt.scale_y *= scale;
    sprite_set_cell_grid(0, 0, 12, 16, 10, 1);
    digit = number / 10;
    sprite_set_cell(&pkt, pkt.image, digit % 10, digit / 10);
    SprToBuf(&pkt);

    number = car == CAR_DARKS ? 0 : car > 30 ? car : car + 1;
    pkt = sprite_default_packet;
    pkt.image = 0x891A;
    pkt.x = x - 26.0f * scale;
    pkt.y = y - 74.0f * scale;
    pkt.z = z;
    pkt.alpha = alpha;
    pkt.flags = 0x04000005;
    pkt.vertex_callback = customize_set_scissor;
    pkt.color = (GXColor){0x00, 0xFF, 0xFF, 0x00};
    pkt.scale_x *= scale;
    pkt.scale_y *= scale;
    sprite_set_cell_grid(0, 0, 12, 16, 10, 1);
    digit = number % 10;
    sprite_set_cell(&pkt, pkt.image, digit % 10, digit / 10);
    SprToBuf(&pkt);

    if (mode_current_submode != SMD_CUST_MEMCARD_SAVE) {
        font_reset();
        font_set_type(9);
        font_set_align(1);
        font_set_pos(x, y + 63.0f * scale);
        font_set_z(z);
        font_enable_uppercase();
        font_set_alpha(alpha);
        TEXT_COLOR(0x00, 0xFF, 0xFF, 0x00);
        font_set_vertex_callback(customize_set_scissor);
        for (i = 0; i < strlen(rob_chara_names[sels_get_car_chara_id(car)]); i++) {
            if ((u8)rob_chara_names[sels_get_car_chara_id(car)][i] == '&') {
                name[i] = '_';
            } else if ((u8)rob_chara_names[sels_get_car_chara_id(car)][i] == 0x8145u) { /* the two-byte middle dot; never true of one byte */
                name[i] = '^';
            } else if ((u8)rob_chara_names[sels_get_car_chara_id(car)][i] == '-') {
                name[i] = '\\';
            } else if ((u8)rob_chara_names[sels_get_car_chara_id(car)][i] == '.') {
                name[i] = '[';
            } else {
                name[i] = rob_chara_names[sels_get_car_chara_id(car)][i];
            }
        }
        name[i] = '\0';
        ratio = MIN(70.0f / font_get_width(name), 1.0f);
        font_set_scale(ratio, 1.0f);
        font_printf("%s\n", name);
    }
}

void CD_PartsSelDisp(void) {
    s16 language;
    FontDrawPacket packet;

    language = customize_state.language;
    if (customize_panel.category != 3) {
        s16 first;
        s16 last;
        f32 ratio;
        f32 scroll;
        s16 i;
        s16 cat;

        SelS_DispPolygonBG((void *)1);
        customize_render_views[0].clear = 0;
        customize_render_views[0].fill = 0;
        customize_render_views[0].left = 147.0f;
        customize_render_views[0].top = 0.0f;
        customize_render_views[0].width = customize_render_views[0].scissor_width;
        customize_render_views[0].height = customize_render_views[0].scissor_height;
        render_view_draw(&customize_render_views[0], (RenderViewCallback)customize_parts_select_view_callback, NULL);
        customize_draw_parts_select_list(166, 214, 200);
        cat = customize_panel.category;
#if VERSION == VERSION_JPN
        if (customize_panel.choices[cat].count > 6.0f) {
#endif
        ratio = CLAMP_LOW_FIRST(6.0f / customize_panel.choices[cat].count, 0.0f, 1.0f);
        for (i = 0; i < customize_panel.choices[cat].count; i++) {
            if (customize_panel.choices[cat].items[i] == customize_panel.parts[cat].id) {
                break;
            }
        }
        customize_get_visible_range(&first, &last, 6);
        scroll = ((first + last) / 2.0f) / (customize_panel.choices[customize_panel.category].count - 1.0f);
        customize_draw_scroll_bar(317, 122, 10, 16.0f, 184.0f, scroll, ratio);
#if VERSION == VERSION_JPN
        }
#endif
        sels_disp_message_bar_full(customize_get_message(TOOLKIT_B_MSG(39), language));
    } else {
        f32 pulse;
        f32 progress;
        f32 shiftX;
        f32 slide;
        f32 alpha;
        f32 scale;
        f32 iconScale;
        f32 slot;
        f32 heightScale;
        s16 offset;
        s16 index;
        s16 neighbor;
        s16 i;
        s16 machine;

        heightScale = screen_get_xfb_height() / 480.0f;
        if (screen_is_wide()) {
            customize_scissor_rect.width = 373;
            if (game_progress_count_owned_cars() < 5) {
                customize_scissor_rect.width = 220;
            }
        } else {
            customize_scissor_rect.width = 520;
            if (customize_owned_car_count < 5) {
                customize_scissor_rect.width = 290;
            }
        }
        customize_scissor_rect.x = 320.0f - customize_scissor_rect.width / 2.0f;
        customize_scissor_rect.height = 201;
        customize_scissor_rect.y = (216.0f - customize_scissor_rect.height / 2.0f) * heightScale;
        SelS_DispPolygonBG((void *)1);
        if (!((customize_state.status & 0x80000000) && (customize_state.status & 0x01000000))) {
            packet = sprite_default_packet;
            packet.image = 0x890D;
            packet.x = 320.0f;
            packet.y = 122.0f;
            packet.z = 200.0f;
            packet.flags = 0x0010000A;
            packet.color = (GXColor){0x00, 0xFF, 0xFF, 0x00};
            if ((customize_state.status & 0x80000000) && (customize_state.status & 0x06000000)) {
                pulse = mathutil_sin(182.04445f * (180.0f * ((f32)customize_state.anim_pos / customize_state.anim_end)));
                packet.scale_x *= 1.0f + 0.5f * pulse;
                packet.scale_y *= 1.0f + 0.5f * pulse;
                packet.alpha = 1.0f - 0.5f * pulse;
            }
            SprToBuf(&packet);

            packet = sprite_default_packet;
            packet.image = 0x890D;
            packet.x = 320.0f;
            packet.y = 304.0f;
            packet.z = 200.0f;
            packet.flags = 0x0000000A;
            packet.color = (GXColor){0x00, 0xFF, 0xFF, 0x00};
            if ((customize_state.status & 0x80000000) && (customize_state.status & 0x06000000)) {
                pulse = mathutil_sin(182.04445f * (180.0f * ((f32)customize_state.anim_pos / customize_state.anim_end)));
                packet.scale_x *= 1.0f + 0.5f * pulse;
                packet.scale_y *= 1.0f + 0.5f * pulse;
                packet.alpha = 1.0f - 0.5f * pulse;
            }
            SprToBuf(&packet);

            packet = sprite_default_packet;
            packet.image = 0x8900;
            packet.x = 40.0f;
            packet.y = 216.0f;
            packet.z = 200.0f;
            packet.flags = 0x0008000A;
            packet.color = (GXColor){0x00, 0xFF, 0xFF, 0x00};
            if ((customize_state.status & 0x80000000) && (customize_state.status & 0x06000000)) {
                pulse = mathutil_sin(182.04445f * (180.0f * ((f32)customize_state.anim_pos / customize_state.anim_end)));
                packet.scale_x *= 1.0f + 0.3f * pulse;
                packet.scale_y *= 1.0f + 0.3f * pulse;
                packet.alpha = 1.0f - 0.5f * pulse;
            }
            SprToBuf(&packet);

            packet = sprite_default_packet;
            packet.image = 0x8900;
            packet.x = 600.0f;
            packet.y = 216.0f;
            packet.z = 200.0f;
            packet.flags = 0x0000000A;
            packet.color = (GXColor){0x00, 0xFF, 0xFF, 0x00};
            if ((customize_state.status & 0x80000000) && (customize_state.status & 0x06000000)) {
                pulse = mathutil_sin(182.04445f * (180.0f * ((f32)customize_state.anim_pos / customize_state.anim_end)));
                packet.scale_x *= 1.0f + 0.3f * pulse;
                packet.scale_y *= 1.0f + 0.3f * pulse;
                packet.alpha = 1.0f - 0.5f * pulse;
            }
            SprToBuf(&packet);
        }

        alpha = iconScale = scale = 1.0f;
        offset = 0;
        if (customize_state.status & 0x80000000) {
            progress = (f32)customize_state.anim_pos / customize_state.anim_end;
            if (customize_state.status & 0x01000000) {
                alpha *= progress;
                machine = customize_panel.car;
            } else {
                scale = 1.0f - (1.0f - 0.9f) * progress;
                alpha = 1.0f - (1.0f - 0.5f) * progress;
                iconScale = 1.0f - (1.0f - 0.66f) * progress;
                for (i = 0; i < 41; i++) {
                    if (customize_panel.car == customize_owned_cars[i]) {
                        index = i;
                        break;
                    }
                }
                if (customize_state.status & 0x04000000) {
                    offset = -102.0f * progress;
                    do {
                        s32 next = index - 1;
                        s32 last = customize_owned_car_list_count - 1;
                        if (next > last) {
                            next = 0;
                        } else if (next < 0) {
                            next = last;
                        }
                        index = next;
                    } while (!game_progress_is_car_owned(customize_owned_cars[index]));
                } else if (customize_state.status & 0x02000000) {
                    offset = 102.0f * progress;
                    do {
                        s32 next = index + 1;
                        s32 last = customize_owned_car_list_count - 1;
                        if (next > last) {
                            next = 0;
                        } else if (next < 0) {
                            next = last;
                        }
                        index = next;
                    } while (!game_progress_is_car_owned(customize_owned_cars[index]));
                }
                machine = customize_panel.car;
            }
        } else {
            machine = customize_panel.car;
        }
        slot = 0.0f;
        for (i = 0; i < 41; i++) {
            if (machine == customize_owned_cars[i]) {
                index = i;
                break;
            }
        }
        customize_draw_pilot_card(machine, 320.0f + offset, 216, 200, alpha, scale, iconScale);

        slot -= 1.0f;
        shiftX = 102.0f * slot;
        scale = 0.9f;
        alpha = 0.5f;
        iconScale = 0.66f;
        if (customize_state.status & 0x80000000) {
            slide = (f32)customize_state.anim_pos / customize_state.anim_end;
            if (customize_state.status & 0x01000000) {
                shiftX *= slide;
                alpha *= slide;
            } else if (customize_state.status & 0x02000000) {
                scale = 0.9f + (1.0f - 0.9f) * slide;
                alpha = 0.5f + (1.0f - 0.5f) * slide;
                iconScale = 0.66f + (1.0f - 0.66f) * slide;
            }
        }
        neighbor = index - 1;
        if (neighbor < 0) {
            neighbor += customize_owned_car_list_count;
        }
        customize_draw_pilot_card(customize_owned_cars[neighbor], 320.0f + shiftX + offset, 216, 210, alpha, scale, iconScale);
        if (customize_owned_car_count >= 5) {
            slot -= 1.0f;
            shiftX = 102.0f * slot;
            alpha = 0.5f;
            scale = 0.9f;
            iconScale = 0.66f;
            if ((customize_state.status & 0x80000000) && (customize_state.status & 0x01000000)) {
                slide = (f32)customize_state.anim_pos / customize_state.anim_end;
                shiftX *= slide;
                alpha *= slide;
            }
            neighbor = index - 2;
            if (neighbor < 0) {
                neighbor += customize_owned_car_list_count;
            }
            customize_draw_pilot_card(customize_owned_cars[neighbor], 320.0f + shiftX + offset, 216, 220, alpha, scale, iconScale);
            slot -= 1.0f;
            shiftX = 102.0f * slot;
            if ((customize_state.status & 0x80000000) && (customize_state.status & 0x01000000)) {
                slide = (f32)customize_state.anim_pos / customize_state.anim_end;
                shiftX *= slide;
                alpha *= slide;
            }
            neighbor = index - 3;
            if (neighbor < 0) {
                neighbor += customize_owned_car_list_count;
            }
            customize_draw_pilot_card(customize_owned_cars[neighbor], 320.0f + shiftX + offset, 216, 220, alpha, scale, iconScale);
        }

        scale = 0.9f;
        alpha = 0.5f;
        slot = 1.0f;
        shiftX = 102.0f * slot;
        if (customize_state.status & 0x80000000) {
            slide = (f32)customize_state.anim_pos / customize_state.anim_end;
            if (customize_state.status & 0x01000000) {
                shiftX *= slide;
                alpha *= slide;
            } else if (customize_state.status & 0x04000000) {
                scale = 0.9f + (1.0f - 0.9f) * slide;
                alpha = 0.5f + (1.0f - 0.5f) * slide;
                iconScale = 0.66f + (1.0f - 0.66f) * slide;
            }
        }
        neighbor = index + 1;
        if (neighbor > customize_owned_car_list_count - 1) {
            neighbor -= customize_owned_car_list_count;
        }
        customize_draw_pilot_card(customize_owned_cars[neighbor], 320.0f + shiftX + offset, 216, 210, alpha, scale, iconScale);
        if (customize_owned_car_count >= 5) {
            slot += 1.0f;
            shiftX = 102.0f * slot;
            alpha = 0.5f;
            scale = 0.9f;
            iconScale = 0.66f;
            if ((customize_state.status & 0x80000000) && (customize_state.status & 0x01000000)) {
                slide = (f32)customize_state.anim_pos / customize_state.anim_end;
                shiftX *= slide;
                alpha *= slide;
            }
            neighbor = index + 2;
            if (neighbor > customize_owned_car_list_count - 1) {
                neighbor -= customize_owned_car_list_count;
            }
            customize_draw_pilot_card(customize_owned_cars[neighbor], 320.0f + shiftX + offset, 216, 220, alpha, scale, iconScale);
            slot += 1.0f;
            shiftX = 102.0f * slot;
            if ((customize_state.status & 0x80000000) && (customize_state.status & 0x01000000)) {
                slide = (f32)customize_state.anim_pos / customize_state.anim_end;
                shiftX *= slide;
                alpha *= slide;
            }
            neighbor = index + 3;
            if (neighbor > customize_owned_car_list_count - 1) {
                neighbor -= customize_owned_car_list_count;
            }
            customize_draw_pilot_card(customize_owned_cars[neighbor], 320.0f + shiftX + offset, 216, 220, alpha, scale, iconScale);
        }
        sels_disp_message_bar_full(customize_get_message(TOOLKIT_B_MSG(38), language));
    }
    SelS_DispSpriteBG();
    if (customize_is_garage_slot_changed(customize_state.garage_slot) == 1) {
        sels_disp_button_guide(TOOLKIT_B_MODE_B);
    } else {
        sels_disp_button_guide(TOOLKIT_B_MODE_A);
    }
    packet = sprite_default_packet;
    packet.image = 0x890C;
    packet.x = 95.0f;
    packet.y = 16.0f;
    packet.z = 10.0f;
    SprToBuf(&packet);
    customize_draw_category_tabs(90, 90, 10, 151, 0);
    customize_draw_custom_car_spec(customize_panel.car, customize_panel.parts[0].id, customize_panel.parts[1].id, customize_panel.parts[2].id, NULL, 1.0f);
}

/* Draws a colour slider's bar in place of the packet's own quad: from the packet's colour on the left to the
   colour stored in vertex_callback_param on the right. */
void customize_draw_color_slider_bar(const struct FontDrawPacket *packet, struct FontVertex *vertices) {
    GXColor right;
    u32 value;

    (void)vertices;
    mem_util_copy(&value, (void *)&packet->vertex_callback_param, 4);
    right.r = parts_get_color_byte(value, 0);
    right.g = parts_get_color_byte(value, 1);
    right.b = parts_get_color_byte(value, 2);
    right.a = 255;
    draw2d_begin();
    if (screen_is_wide()) {
        draw2d_rect_grad(packet->x - 37.0f, packet->y - 6.0f, 129, 11, packet->color, right, right, packet->color);
    } else {
        draw2d_rect_grad(packet->x - 84.0f, packet->y - 6.0f, 170, 11, packet->color, right, right, packet->color);
    }
    draw2d_end();
    sprite_setup_gx();
}

/* The colour panel of the selected part: the picture, the mixed colour and one slider for each component. */
void customize_draw_color_sliders(s16 x, s16 y, s16 z) {
    FontDrawPacket pkt;
    u32 full;
    s16 i;
    u32 color;
    f32 back;
    f32 front;

    front = z - 10;
    color = customize_panel.parts[customize_panel.category].colors[customize_panel.sel[customize_panel.category]];

    pkt = sprite_default_packet;
    pkt.image = 0x8904;
    pkt.x = x;
    pkt.y = y;
    pkt.z = z;
    pkt.flags = 10;
    sprite_draw_nine_slice_margins(&pkt, 278.0f, 116.0f, 8.0f, 8.0f, 30.0f, 8.0f);

    pkt = sprite_default_packet;
    pkt.image = 0x8910;
    pkt.x = 34.0f;
    pkt.y = 195.0f;
    pkt.z = z - 10;
    pkt.scale_y *= 0.9f;
    SprToBuf(&pkt);

    pkt = sprite_default_packet;
    pkt.image = 0x8912;
    pkt.x = 270.0f;
    pkt.y = 202.0f;
    pkt.z = front;
    pkt.flags = 10;
    sprite_draw_nine_slice(&pkt, 40.0f, 14.0f, 3.0f, 3.0f);

    pkt = sprite_default_packet;
    back = 1.0f + front;
    pkt.image = 0x12;
    pkt.x = 270.0f;
    pkt.y = 202.0f;
    pkt.z = back;
    pkt.color.r = parts_get_color_byte(color, 0);
    pkt.color.g = parts_get_color_byte(color, 1);
    pkt.color.b = parts_get_color_byte(color, 2);
    pkt.flags = 10;
    sprite_draw_nine_slice(&pkt, 40.0f, 14.0f, 3.0f, 3.0f);

    for (i = 0; i < 3; i++) {
        u32 level = parts_get_color_byte(color, i);
        s16 names[3] = {TOOLKIT_B_MSG(35), TOOLKIT_B_MSG(36), TOOLKIT_B_MSG(37)};

        pkt = sprite_default_packet;
        pkt.image = 0x8912;
        pkt.x = 204.0f;
        pkt.y = i * 24 + 238;
        pkt.z = front;
        pkt.flags = 10;
        sprite_draw_nine_slice(&pkt, 172.0f, 12.0f, 3.0f, 3.0f);

        pkt = sprite_default_packet;
        pkt.image = 0x12;
        pkt.x = 204.0f;
        pkt.y = i * 24 + 238;
        pkt.z = back;
        pkt.flags = 0x0400000A;
        pkt.alpha = 0.0f;
        pkt.scale_x *= 21.5f;
        pkt.scale_y *= 1.5f;
        pkt.color.r = parts_get_color_byte(color, 0);
        pkt.color.g = parts_get_color_byte(color, 1);
        pkt.color.b = parts_get_color_byte(color, 2);
        pkt.color.a = 255;
        parts_set_color_byte(&full, 0, pkt.color.r);
        parts_set_color_byte(&full, 1, pkt.color.g);
        parts_set_color_byte(&full, 2, pkt.color.b);
        switch (i) {
        case 0:
            pkt.color.r = 0;
            parts_set_color_byte(&full, 0, 255);
            break;
        case 1:
            pkt.color.g = 0;
            parts_set_color_byte(&full, 1, 255);
            break;
        case 2:
            pkt.color.b = 0;
            parts_set_color_byte(&full, 2, 255);
            break;
        }
        mem_util_copy(&pkt.vertex_callback_param, &full, 4);
        pkt.vertex_callback = customize_draw_color_slider_bar;
        SprToBuf(&pkt);

        font_reset();
        font_enable_shadow();
        font_enable_flags(0x80000000);
        font_set_style(2);
        font_set_scale(0.5f, 0.5f);
        font_set_pos(48.0f, i * 24 + 232);
        font_set_z(front);
        TEXT_COLOR(0xFF, 0xFF, 0xFF, 0x00);
        if (i == customize_panel.channel) {
            TEXT_COLOR(0xFF, 0xFF, 0x00, 0x00);
        }
        font_printf(customize_get_message(names[i], customize_state.language));
        font_printf(" %3d\n", level);

        pkt = sprite_default_packet;
        pkt.image = 0x8911;
        pkt.x = 117.0f + 166.0f * level / 255.0f;
        pkt.y = i * 24 + 244;
        pkt.z = front;
        pkt.color = (GXColor){0xFF, 0xF2, 0x00, 0x00};
        SprToBuf(&pkt);

        if (i == customize_panel.channel) {
            pkt = sprite_default_packet;
            pkt.image = 0x891E;
            pkt.x = 29.0f;
            pkt.y = i * 24 + 228;
            pkt.z = z - 1;
            pkt.color.r = 40.0f + 40.0f * TOOLKIT_B_PULSE();
            pkt.color.g = 80.0f + 80.0f * TOOLKIT_B_PULSE();
            pkt.color.b = 80.0f + 80.0f * TOOLKIT_B_PULSE();
            pkt.scale_x = 34.25f;
            pkt.scale_y = 2.5f;
            pkt.alpha = 0.35f + 0.15f * TOOLKIT_B_PULSE();
            SprToBuf(&pkt);
        }
    }
}

/* The colour page of the part selection: the chosen part's row over the colour panel. */
void CD_ColChgDisp(void) {
    FontDrawPacket pkt;
    char text[64];
    s16 language;
    s16 item;
    s16 weight;
    s16 grade;

    language = customize_state.language;
    SelS_DispPolygonBG((void *)1);
    customize_render_views[0].clear = 0;
    customize_render_views[0].fill = 0;
    customize_render_views[0].left = 147.0f;
    customize_render_views[0].top = 0.0f;
    customize_render_views[0].width = customize_render_views[0].scissor_width;
    customize_render_views[0].height = customize_render_views[0].scissor_height;
    render_view_draw(&customize_render_views[0], (RenderViewCallback)customize_color_change_view_callback, NULL);
    SelS_DispSpriteBG();
    if (customize_is_garage_slot_changed(customize_state.garage_slot) == 1) {
        sels_disp_button_guide(TOOLKIT_B_MODE_B);
    } else {
        sels_disp_button_guide(TOOLKIT_B_MODE_A);
    }
    sels_disp_message_bar_full(customize_get_message(TOOLKIT_B_MSG(45), customize_state.language));
    customize_draw_category_tabs(90, 90, 10, 151, 1);

    item = customize_panel.parts[customize_panel.category].id;
    weight = customize_part_infos[item].weight;
    grade = customize_part_infos[item].grade;
    pkt = sprite_default_packet;
    pkt.image = 0x8904;
    pkt.x = 27.0f;
    pkt.y = 122.0f;
    pkt.z = 200.0f;
    sprite_draw_nine_slice_margins(&pkt, 278.0f, 64.0f, 8.0f, 8.0f, 30.0f, 8.0f);

    font_reset();
    font_enable_flags(0x80000000);
    font_set_style(2);
    font_set_scale(0.45833334f, 0.45833334f);
    font_set_pos(38.0f, 128.0f);
    font_set_z(199.0f);
    font_set_vertex_callback(sprite_outline_callback);
    font_set_vertex_callback_param(1.0f);
    TEXT_COLOR(0x19, 0xFF, 0x19, 0x00);
    font_printf("%s", parts_get_kind_name(customize_panel.category, text, language));

    font_reset();
    font_enable_flags(0x80000000);
    font_set_style(2);
    font_set_scale(0.45833334f, 0.45833334f);
#if VERSION == VERSION_JPN
    font_set_pos(214.0f, 128.0f);
#elif VERSION == VERSION_PAL
    switch (customize_state.language) {
    case LANGUAGE_JAPANESE:
        font_set_pos(214.0f, 128.0f);
        break;
    case LANGUAGE_ENGLISH:
    default:
        font_set_pos(194.0f, 128.0f);
        break;
    }
#else
    switch (customize_state.language) {
    default:
    case LANGUAGE_JAPANESE:
        font_set_pos(214.0f, 128.0f);
        break;
    case LANGUAGE_ENGLISH:
        font_set_pos(194.0f, 128.0f);
        break;
    }
#endif
    font_set_z(199.0f);
    font_set_vertex_callback(sprite_outline_callback);
    font_set_vertex_callback_param(1.0f);
    TEXT_COLOR(0x19, 0xFF, 0x19, 0x00);
    font_printf(customize_get_message(TOOLKIT_B_MSG(32), language));

    font_reset();
    font_enable_flags(0x80000000);
    font_set_style(2);
    font_set_scale(0.45833334f, 0.45833334f);
#if VERSION == VERSION_JPN
    font_set_pos(269.0f, 128.0f);
#elif VERSION == VERSION_PAL
    switch (customize_state.language) {
    case LANGUAGE_JAPANESE:
        font_set_pos(269.0f, 128.0f);
        break;
    case LANGUAGE_ENGLISH:
    default:
        font_set_pos(249.0f, 128.0f);
        break;
    }
#else
    switch (customize_state.language) {
    default:
    case LANGUAGE_JAPANESE:
        font_set_pos(269.0f, 128.0f);
        break;
    case LANGUAGE_ENGLISH:
        font_set_pos(249.0f, 128.0f);
        break;
    }
#endif
    font_set_z(199.0f);
    font_set_vertex_callback(sprite_outline_callback);
    font_set_vertex_callback_param(1.0f);
    TEXT_COLOR(0x19, 0xFF, 0x19, 0x00);
    TOOLKIT_B_PRINT(customize_get_message(TOOLKIT_B_MSG(33), language), 52.0f);

    font_reset();
    font_enable_flags(0x80000000);
    font_set_style(2);
    font_set_scale(0.45833334f, 0.45833334f);
    font_set_pos(38.0f, 157.0f);
    font_set_z(199.0f);
    font_set_vertex_callback(sprite_outline_callback);
    font_set_vertex_callback_param(1.0f);
    font_printf("%s", parts_get_name(item, text, language));

    font_reset();
    font_enable_flags(0x80000000);
    font_set_style(2);
    font_set_scale(0.45833334f, 0.45833334f);
    font_set_pos(214.0f, 157.0f);
    font_set_z(199.0f);
    font_set_vertex_callback(sprite_outline_callback);
    font_set_vertex_callback_param(1.0f);
    font_printf("%4dkg\n", weight);

    font_reset();
    font_enable_flags(0x80000000);
    font_set_style(2);
    font_set_scale(0.45833334f, 0.45833334f);
    font_set_pos(282.0f, 157.0f);
    font_set_z(199.0f);
    font_set_vertex_callback(sprite_outline_callback);
    font_set_vertex_callback_param(1.0f);
    TEXT_COLOR(0xFF, 0xFF, 0x00, 0x00);
    font_printf("%s", parts_get_grade_name(grade, text, language));

    customize_draw_color_sliders(166, 248, 200);
    pkt = sprite_default_packet;
    pkt.image = 0x890C;
    pkt.x = 95.0f;
    pkt.y = 16.0f;
    pkt.z = 10.0f;
    SprToBuf(&pkt);
    customize_draw_custom_car_spec(customize_panel.car, customize_panel.parts[0].id, customize_panel.parts[1].id, customize_panel.parts[2].id, NULL, 1.0f);
}

void customize_draw_car_shop_cell(s16 x, s16 y, s16 z, s16 cost, s16 unused, s16 unavailable, s16 is_new, s16 owned,
                u32 icon, s16 left, s16 right) {
    FontDrawPacket pkt;
    f32 back;
    s16 digit;
    FontVertexCallback clip;
    f32 pulse;

    back = z - 20;
    clip = customize_set_scissor;

    pkt = sprite_default_packet;
    pkt.image = icon;
    pkt.x = x;
    pkt.y = y;
    pkt.z = z;
    pkt.flags = 10;
    if (clip != NULL) {
        pkt.vertex_callback = clip;
        pkt.flags |= 0x04000000;
    }
    pkt.alpha = 1.0f;
    SprToBuf(&pkt);

    if (unavailable) {
        pkt = sprite_default_packet;
        pkt.image = 0xA324;
        pkt.x = x;
        pkt.y = y - 10;
        pkt.z = z + 1;
        pkt.flags = 10;
        if (clip != NULL) {
            pkt.vertex_callback = clip;
            pkt.flags |= 0x04000000;
        }
        pkt.alpha = 1.0f;
        SprToBuf(&pkt);
    } else {
        cost = CLAMP_LOW_FIRST(cost, 0, 99);

        pkt = sprite_default_packet;
        pkt.image = 0xA302;
        pkt.x = x - 27;
        pkt.y = y + 16;
        pkt.z = z + 1;
        if (clip != NULL) {
            pkt.vertex_callback = clip;
            pkt.flags |= 0x04000000;
        }
        pkt.scale_x = pkt.scale_y = 0.8f;
        pkt.alpha = 1.0f;
        SprToBuf(&pkt);

        digit = cost / 10 % 10;
        pkt = sprite_default_packet;
        pkt.image = 0xA31F;
        pkt.x = x + 3;
        pkt.y = y + 16;
        pkt.z = z + 1;
        if (clip != NULL) {
            pkt.vertex_callback = clip;
            pkt.flags |= 0x04000000;
        }
        pkt.alpha = 1.0f;
        sprite_set_cell_grid(0, 0, 12, 16, 10, 1);
        sprite_set_cell(&pkt, pkt.image, digit % 10, digit / 10);
        SprToBuf(&pkt);

        cost = cost % 10;
        pkt = sprite_default_packet;
        pkt.image = 0xA31F;
        pkt.x = x + 15;
        pkt.y = y + 16;
        pkt.z = z + 1;
        if (clip != NULL) {
            pkt.vertex_callback = clip;
            pkt.flags |= 0x04000000;
        }
        pkt.alpha = 1.0f;
        sprite_set_cell_grid(0, 0, 12, 16, 10, 1);
        sprite_set_cell(&pkt, pkt.image, cost % 10, cost / 10);
        SprToBuf(&pkt);
    }

    if (is_new) {
        pkt = sprite_default_packet;
        pkt.image = 0xA30C;
        pkt.x = x;
        pkt.y = y - 10;
        pkt.z = z + 1;
        pkt.flags = 10;
        pkt.rotation_z = 182.04445f * (game_frame_count % 360);
        pulse = 0.125f * mathutil_sin(182.04445f * (game_frame_count * 2 % 360));
        pkt.scale_x = pkt.scale_y = 1.0f + pulse;
        if (clip != NULL) {
            pkt.vertex_callback = clip;
            pkt.flags |= 0x04000000;
        }
        pkt.alpha = 1.0f;
        SprToBuf(&pkt);

        pkt = sprite_default_packet;
        pkt.image = 0xA30B;
        pkt.x = x;
        pkt.y = y - 10;
        pkt.z = back;
        pkt.flags = 10;
        if (clip != NULL) {
            pkt.vertex_callback = clip;
            pkt.flags |= 0x04000000;
        }
        pkt.alpha = 1.0f;
        SprToBuf(&pkt);
    }

    if (owned) {
        pkt = sprite_default_packet;
        pkt.image = 0xA30F;
        pkt.x = x;
        pkt.y = y - 10;
        pkt.z = back;
        pkt.flags = 10;
        if (clip != NULL) {
            pkt.vertex_callback = clip;
            pkt.flags |= 0x04000000;
        }
        pkt.alpha = 1.0f;
        SprToBuf(&pkt);
    }

    if (left) {
        pkt = sprite_default_packet;
        pkt.image = 0xA323;
        pkt.x = x - 26;
        if (left > 1) {
            pkt.image = 0xA322;
            pkt.x = x - 28;
        }
        pkt.y = y - 36;
        pkt.z = z;
        pkt.flags = 7;
        if (clip != NULL) {
            pkt.vertex_callback = clip;
            pkt.flags |= 0x04000000;
        }
        pkt.alpha = 1.0f;
        SprToBuf(&pkt);
    }

    if (right) {
        pkt = sprite_default_packet;
        pkt.image = 0xA323;
        pkt.x = x + 26;
        if (right > 1) {
            pkt.image = 0xA322;
            pkt.x = x + 28;
        }
        pkt.y = y - 36;
        pkt.z = z;
        pkt.flags = 0x80005;
        if (clip != NULL) {
            pkt.vertex_callback = clip;
            pkt.flags |= 0x04000000;
        }
        pkt.alpha = 1.0f;
        SprToBuf(&pkt);
    }
}

/* An outline: the same sprite drawn in four mirrored corners. */
void customize_draw_selector(s16 x, s16 y, s16 z, s32 image) {
    FontDrawPacket pkt;
    FontVertexCallback clip;

    clip = customize_set_scissor;

    pkt = sprite_default_packet;
    pkt.image = image;
    pkt.x = x - 8;
    pkt.y = y - 1;
    pkt.z = z;
    pkt.flags = 0xF;
    if (clip != NULL) {
        pkt.vertex_callback = clip;
        pkt.flags |= 0x04000000;
    }
    pkt.alpha = 1.0f;
    SprToBuf(&pkt);

    pkt = sprite_default_packet;
    pkt.image = image;
    pkt.x = x + 8;
    pkt.y = y - 1;
    pkt.z = z;
    pkt.flags = 0x8000D;
    if (clip != NULL) {
        pkt.vertex_callback = clip;
        pkt.flags |= 0x04000000;
    }
    pkt.alpha = 1.0f;
    SprToBuf(&pkt);

    pkt = sprite_default_packet;
    pkt.image = image;
    pkt.x = x - 8;
    pkt.y = y + 1;
    pkt.z = z;
    pkt.flags = 0x100007;
    if (clip != NULL) {
        pkt.vertex_callback = clip;
        pkt.flags |= 0x04000000;
    }
    pkt.alpha = 1.0f;
    SprToBuf(&pkt);

    pkt = sprite_default_packet;
    pkt.image = image;
    pkt.x = x + 8;
    pkt.y = y + 1;
    pkt.z = z;
    pkt.flags = 0x180005;
    if (clip != NULL) {
        pkt.vertex_callback = clip;
        pkt.flags |= 0x04000000;
    }
    pkt.alpha = 1.0f;
    SprToBuf(&pkt);
}

/* The machine shop: the 7x7 grid, three rows at a time. F-Zero AX's debug build (GFZJ8P Rev C, fzD.customize.rel
   0x90032620) gave the order the clip rectangle is set in, the variable shared by the first scan and the row loop,
   and the two cell flags taken as 1 or 0. */
void CD_CarShopDisp(void) {
    FontDrawPacket pkt;
    FontDrawPacket view;
    s16 first;
    s16 last;
    s16 i;
    s16 col;
    s16 offset;
    s32 has_ax_car;
    s16 left;
    s16 right;
    s16 x;
    s16 y;
    s16 id;
    s16 unavailable;
    s16 owned;
    s16 is_new;
    u32 icon;
    s16 direction;
    s16 last_row;
    f32 scale;
    f32 wave;

    has_ax_car = 0;
    for (i = 0; i < 41; i++) {
        if ((car_get_kind_flags(i) & 0x10000000) && game_progress_is_car_owned_or_in_shop(i)) {
            has_ax_car = 1;
            break;
        }
    }
    if ((customize_state.status & 0x80000000) && (customize_state.status & 0x00800000)) {
        direction = customize_state.anim_step > 0 ? -1 : 1;
        offset = 76.0f * (customize_panel.scroll - direction) + 76.0f * direction * ((f32)customize_state.anim_pos / customize_state.anim_end);
    } else {
        offset = customize_panel.scroll * 76;
    }

    scale = screen_get_xfb_height() / 480.0f;
    customize_scissor_rect.width = 640;
    customize_scissor_rect.x = 0;
    customize_scissor_rect.height = 229.0f * scale;
    customize_scissor_rect.y = 74.0f * scale;
    {
        Vec3 origin = {0.0f, -20.0f, 0.0f};

        view = sprite_default_packet;
        view.x = 320.0f;
        view.y = 299.0f + offset;
        view.z = 80.0f;
        view.flags = 10;
        view.flags |= 0x04000000;
        view.vertex_callback = customize_set_scissor;
        customize_render_views[0].clear = 1;
        customize_render_views[0].fill = 1;
        customize_render_views[0].left = customize_render_views[0].top = 0.0f;
        customize_render_views[0].width = customize_render_views[0].scissor_width;
        customize_render_views[0].height = customize_render_views[0].scissor_height;
#if VERSION != VERSION_JPN
        customize_render_views[0].aspect = 1.3333334f;
#endif
        render_view_draw_as_sprite(&customize_render_views[0], &view, (RenderViewCallback)customize_car_shop_view_callback, &origin);
    }
    SelS_DispPolygonBG((void *)1);
    SelS_DispSpriteBG();
    sels_disp_button_guide(TOOLKIT_B_MODE_A);
    pkt = sprite_default_packet;
    pkt.image = 0xA310;
    pkt.x = 63.0f;
    pkt.y = 16.0f;
    pkt.z = 10.0f;
    SprToBuf(&pkt);

    last_row = 3;
    if (has_ax_car == 1) {
        last_row = 5;
    }
    customize_get_visible_range(&first, &last, 3);
    if (first > 0 || ((customize_state.status & 0x80000000) && (customize_state.status & 0x00800000) && customize_state.anim_end < 0)) {
        pkt = sprite_default_packet;
        pkt.image = 0xA30D;
        pkt.x = 320.0f;
        pkt.y = 69.0f;
        pkt.z = 85.0f;
        pkt.scale_x = pkt.scale_y = 1.0f;
        pkt.alpha = 1.0f;
        pkt.flags = 10;
        sprite_set_image_rect(&pkt, 0xA30D, 0, 0, 20, 12);
        if ((customize_state.status & 0x80000000) && (customize_state.status & 0x00800000) && customize_state.anim_end < 0) {
            wave = mathutil_sin(182.04445f * (180.0f * ((f32)customize_state.anim_pos / customize_state.anim_end)));
            pkt.scale_x *= 1.0f + 0.5f * wave;
            pkt.scale_y *= 1.0f + 0.5f * wave;
            pkt.alpha = 1.0f - 0.5f * wave;
        }
        SprToBuf(&pkt);
    }
    if (last < last_row || ((customize_state.status & 0x80000000) && (customize_state.status & 0x00800000) && customize_state.anim_end > 0)) {
        pkt = sprite_default_packet;
        pkt.image = 0xA30D;
        pkt.x = 320.0f;
        pkt.y = 309.0f;
        pkt.z = 85.0f;
        pkt.scale_x = pkt.scale_y = 1.0f;
        pkt.alpha = 1.0f;
        pkt.flags = 10;
        sprite_set_image_rect(&pkt, 0xA30D, 20, 0, 20, 12);
        if ((customize_state.status & 0x80000000) && (customize_state.status & 0x00800000) && customize_state.anim_end > 0) {
            wave = mathutil_sin(182.04445f * (180.0f * ((f32)customize_state.anim_pos / customize_state.anim_end)));
            pkt.scale_x *= 1.0f + 0.5f * wave;
            pkt.scale_y *= 1.0f + 0.5f * wave;
            pkt.alpha = 1.0f - 0.5f * wave;
        }
        SprToBuf(&pkt);
    }
    customize_draw_tickets(552, 25, 5, 15, game_progress.tickets);

    for (i = 0; i < 7; i++) {
        for (col = 0; col < 7; col++) {
            left = 0;
            id = customize_car_map_cells[i][col].id;
            unavailable = (customize_car_map_cells[i][col].flags & 0x80000000) ? 1 : 0;
            owned = (customize_car_map_cells[i][col].flags & 0x08000000) ? 1 : 0;
            is_new = game_progress_is_car_new(id);
            icon = 0xA305;
            if (owned == 1) {
                is_new = 0;
            }
            if (car_get_kind_flags(id) & 0x10000000) {
                icon = 0xA306;
            }
            if (id != -1 && !(customize_car_map_cells[i][col].flags & 0x40000000)) {
                x = 74 + col * 82;
                y = 113 + i * 76;
                if (col == 0) {
                    left = 2;
                }
                if (col == 6) {
                    right = 2;
                } else if ((has_ax_car == 0 && id == 30) || (has_ax_car == 1 && id == 40)) {
                    right = 2;
                } else {
                    right = 1;
                }
                customize_draw_car_shop_cell(x, y + offset, 90, car_get_cost(id), id, unavailable, is_new, owned, icon, left, right);
                if (id == customize_cursor_car) {
                    customize_draw_selector(x, y - 10 + offset, 81, 0xA30E);
                }
            }
        }
    }
    customize_draw_car_spec(game_progress_is_car_owned_or_in_shop(customize_cursor_car) ? customize_cursor_car : -1, NULL, 1.0f);
}

void customize_draw_car_select_cell(s16 x, s16 y, s16 z, s16 unused, s16 unavailable, s16 is_new, u32 icon, s16 left, s16 right) {
    FontDrawPacket pkt;
    f32 back;
    FontVertexCallback clip;

    back = z - 20;
    clip = customize_set_scissor;

    pkt = sprite_default_packet;
    pkt.image = icon;
    pkt.x = x;
    pkt.y = y;
    pkt.z = z;
    pkt.flags = 10;
    if (clip != NULL) {
        pkt.vertex_callback = clip;
        pkt.flags |= 0x04000000;
    }
    pkt.alpha = 1.0f;
    SprToBuf(&pkt);

    if (unavailable) {
        pkt = sprite_default_packet;
        pkt.image = 0x892A;
        pkt.x = x;
        pkt.y = y;
        pkt.z = z + 1;
        pkt.flags = 10;
        if (clip != NULL) {
            pkt.vertex_callback = clip;
            pkt.flags |= 0x04000000;
        }
        pkt.alpha = 1.0f;
        SprToBuf(&pkt);
    }

    if (is_new) {
        pkt = sprite_default_packet;
        pkt.image = 0x8908;
        pkt.x = x;
        pkt.y = y;
        pkt.z = z + 1;
        pkt.flags = 10;
        pkt.rotation_z = 182.04445f * (game_frame_count % 360);
        pkt.scale_x = pkt.scale_y = 1.0f + 0.125f * mathutil_sin(182.04445f * (game_frame_count * 2 % 360));
        if (clip != NULL) {
            pkt.vertex_callback = clip;
            pkt.flags |= 0x04000000;
        }
        pkt.alpha = 1.0f;
        SprToBuf(&pkt);

        pkt = sprite_default_packet;
        pkt.image = 0x8907;
        pkt.x = x;
        pkt.y = y;
        pkt.z = back;
        pkt.flags = 10;
        if (clip != NULL) {
            pkt.vertex_callback = clip;
            pkt.flags |= 0x04000000;
        }
        pkt.alpha = 1.0f;
        SprToBuf(&pkt);
    }

    if (left) {
        pkt = sprite_default_packet;
        pkt.image = 0x8923;
        pkt.x = x - 26;
        if (left > 1) {
            pkt.image = 0x8922;
            pkt.x = x - 28;
        }
        pkt.y = y - 36;
        pkt.z = z;
        pkt.flags = 7;
        if (clip != NULL) {
            pkt.vertex_callback = clip;
            pkt.flags |= 0x04000000;
        }
        pkt.alpha = 1.0f;
        SprToBuf(&pkt);
    }

    if (right) {
        pkt = sprite_default_packet;
        pkt.image = 0x8923;
        pkt.x = x + 26;
        if (right > 1) {
            pkt.image = 0x8922;
            pkt.x = x + 28;
        }
        pkt.y = y - 36;
        pkt.z = z;
        pkt.flags = 0x80005;
        if (clip != NULL) {
            pkt.vertex_callback = clip;
            pkt.flags |= 0x04000000;
        }
        pkt.alpha = 1.0f;
        SprToBuf(&pkt);
    }
}

/* The garage's machine grid, written as CD_CarShopDisp is (AX fzD.customize.rel 0x90032620). */
void CD_FZCarSelDisp(void) {
    FontDrawPacket pkt;
    FontDrawPacket view;
    s16 first;
    s16 last;
    s16 col;
    s16 offset;
    s16 direction;
    s16 last_row;
    s16 right;
    s16 i;
    s16 left;
    s16 unavailable;
    s16 x;
    s16 y;
    s16 id;
    s32 has_ax_car;
    f32 scale;
    f32 wave;

    has_ax_car = 0;
    for (i = 0; i < 41; i++) {
        if ((car_get_kind_flags(i) & 0x10000000) && game_progress_is_car_owned(i)) {
            has_ax_car = 1;
            break;
        }
    }
    if ((customize_state.status & 0x80000000) && (customize_state.status & 0x00800000)) {
        direction = customize_state.anim_step > 0 ? -1 : 1;
        offset = 76.0f * (customize_panel.scroll - direction) + 76.0f * direction * ((f32)customize_state.anim_pos / customize_state.anim_end);
    } else {
        offset = customize_panel.scroll * 76;
    }

    scale = screen_get_xfb_height() / 480.0f;
    customize_scissor_rect.width = 640;
    customize_scissor_rect.x = 0;
    customize_scissor_rect.height = 229.0f * scale;
    customize_scissor_rect.y = 74.0f * scale;
    {
        Vec3 origin = {0.0f, -20.0f, 0.0f};

        view = sprite_default_packet;
        view.x = 320.0f;
        view.y = 308.0f + offset;
        view.z = 80.0f;
        view.flags = 10;
        customize_render_views[0].clear = 1;
        customize_render_views[0].fill = 1;
        customize_render_views[0].left = customize_render_views[0].top = 0.0f;
        customize_render_views[0].width = customize_render_views[0].scissor_width;
        customize_render_views[0].height = customize_render_views[0].scissor_height;
        view.flags |= 0x04000000;
        view.vertex_callback = customize_set_scissor;
#if VERSION != VERSION_JPN
        customize_render_views[0].aspect = 1.3333334f;
#endif
        render_view_draw_as_sprite(&customize_render_views[0], &view, (RenderViewCallback)customize_car_select_view_callback, &origin);
    }
    SelS_DispPolygonBG((void *)1);
    SelS_DispSpriteBG();
    sels_disp_button_guide(TOOLKIT_B_MODE_B);
    sels_disp_message_bar_full(customize_get_message(TOOLKIT_B_MSG(42), customize_state.language));
    pkt = sprite_default_packet;
    pkt.image = 0x890C;
    pkt.x = 95.0f;
    pkt.y = 16.0f;
    pkt.z = 10.0f;
    SprToBuf(&pkt);

    last_row = 4;
    if (has_ax_car == 1) {
        last_row = 5;
    }
    customize_get_visible_range(&first, &last, 3);
    if (first > 0 || ((customize_state.status & 0x80000000) && (customize_state.status & 0x00800000) && customize_state.anim_end < 0)) {
        pkt = sprite_default_packet;
        pkt.image = 0x8909;
        pkt.x = 320.0f;
        pkt.y = 69.0f;
        pkt.z = 85.0f;
        pkt.scale_x = pkt.scale_y = 1.0f;
        pkt.alpha = 1.0f;
        pkt.flags = 10;
        sprite_set_image_rect(&pkt, 0x8909, 0, 0, 20, 12);
        if ((customize_state.status & 0x80000000) && (customize_state.status & 0x00800000) && customize_state.anim_end < 0) {
            wave = mathutil_sin(182.04445f * (180.0f * ((f32)customize_state.anim_pos / customize_state.anim_end)));
            pkt.scale_x *= 1.0f + 0.5f * wave;
            pkt.scale_y *= 1.0f + 0.5f * wave;
            pkt.alpha = 1.0f - 0.5f * wave;
        }
        SprToBuf(&pkt);
    }
    if (last < last_row || ((customize_state.status & 0x80000000) && (customize_state.status & 0x00800000) && customize_state.anim_end > 0)) {
        pkt = sprite_default_packet;
        pkt.image = 0x8909;
        pkt.x = 320.0f;
        pkt.y = 309.0f;
        pkt.z = 85.0f;
        pkt.scale_x = pkt.scale_y = 1.0f;
        pkt.alpha = 1.0f;
        pkt.flags = 10;
        sprite_set_image_rect(&pkt, 0x8909, 20, 0, 20, 12);
        if ((customize_state.status & 0x80000000) && (customize_state.status & 0x00800000) && customize_state.anim_end > 0) {
            wave = mathutil_sin(182.04445f * (180.0f * ((f32)customize_state.anim_pos / customize_state.anim_end)));
            pkt.scale_x *= 1.0f + 0.5f * wave;
            pkt.scale_y *= 1.0f + 0.5f * wave;
            pkt.alpha = 1.0f - 0.5f * wave;
        }
        SprToBuf(&pkt);
    }

    for (i = 0; i < 7; i++) {
        for (col = 0; col < 7; col++) {
            left = 0;
            id = customize_car_map_cells[i][col].id;
            unavailable = (customize_car_map_cells[i][col].flags & 0x80000000) ? 1 : 0;
            if (id != -1 && !(customize_car_map_cells[i][col].flags & 0x40000000)) {
                x = 74 + col * 82;
                y = 113 + i * 76;
                if (col == 0) {
                    left = 2;
                }
                if (col == 6) {
                    right = 2;
                } else if ((has_ax_car == 0 && id == 30) || (has_ax_car == 1 && id == 40)) {
                    right = 2;
                } else {
                    right = 1;
                }
                customize_draw_car_select_cell(x, y + offset, 90, id, unavailable, 0, 0x8905, left, right);
                if (id == customize_cursor_car) {
                    customize_draw_selector(x, y + offset, 81, 0x890B);
                }
            }
        }
    }
    customize_draw_car_spec(game_progress_is_car_owned(customize_cursor_car) ? customize_cursor_car : -1, NULL, 1.0f);
}

/* Shows what garage slot `index` holds. A function of its own in AX's debug build (GFZJ8P Rev C,
   fzD.customize.rel 0x90021D1C); GX has it inlined in CD_SaveNoSel. */
static inline void customize_draw_garage_slot_spec(s16 index, FontVertexCallback clip, f32 alpha) {
    if (!(customize_garage[index].flags & 0x80000000)) {
        customize_draw_custom_car_spec(-1, -1, -1, -1, clip, alpha);
    } else if (!(customize_garage[index].flags & 0x40000000)) {
        customize_draw_custom_car_spec(customize_garage[index].car, -1, -1, -1, clip, alpha);
    } else {
        customize_draw_custom_car_spec(customize_garage[index].car, customize_garage[index].parts[0].id, customize_garage[index].parts[1].id,
                   customize_garage[index].parts[2].id, clip, alpha);
    }
}

void CD_SaveNoSel(void) {
    FontDrawPacket pkt;
    f32 scale;
    f32 turn;
    f32 fade;
    f32 open;
    s16 i;
    s16 direction;
    s16 slot;

    SelS_DispPolygonBG((void *)1);
    customize_render_views[0].clear = 0;
    customize_render_views[0].fill = 0;
    customize_render_views[0].left = 0.0f;
    customize_render_views[0].top = -98.0f;
    customize_render_views[0].width = customize_render_views[0].scissor_width;
    customize_render_views[0].height = customize_render_views[0].scissor_height;
#if VERSION != VERSION_JPN
    customize_render_views[0].aspect = get_aspect_ratio();
#endif
    render_view_draw(&customize_render_views[0], (RenderViewCallback)customize_garage_view_callback, &customize_state.garage_slot);
    SelS_DispSpriteBG();
    sels_disp_button_guide(TOOLKIT_B_MODE_A);
    sels_disp_message_bar_full(customize_get_message(TOOLKIT_B_MSG(43), customize_state.language));
    if (!(customize_garage[customize_state.garage_slot].flags & 0x80000000)) {
        if (customize_state.menu_level == 1 || ((customize_state.status & 0x80000000) && (customize_state.status & 0x10000000))) {
            customize_draw_garage_menu(0);
        }
    } else if (customize_state.menu_level == 1 || ((customize_state.status & 0x80000000) && (customize_state.status & 0x10000000))) {
        if (!(customize_garage[customize_state.garage_slot].flags & 0x40000000)) {
            customize_draw_garage_menu(2);
        } else {
            customize_draw_garage_menu(1);
        }
    } else if (customize_state.menu_level == 2) {
        s16 answers[2] = {2, 1};

        font_reset();
        font_set_align(1);
        font_set_pos(320.0f, 240.0f);
        TEXT_COLOR(0xFF, 0x00, 0x00, 0x00);
        font_printf(customize_get_message(0, customize_state.language));
        TEXT_COLOR(0xFF, 0xFF, 0xFF, 0x00);
        for (i = 0; i <= 1; i++) {
            TEXT_COLOR(0xFF, 0xFF, 0xFF, 0x00);
            if (customize_state.choice[customize_state.menu_level] == i) {
                TEXT_COLOR(0x00, 0xFF, 0x00, 0x00);
            }
            font_printf(customize_get_message(answers[i], customize_state.language));
            TEXT_COLOR(0xFF, 0xFF, 0xFF, 0x00);
        }
    }

    pkt = sprite_default_packet;
    pkt.image = 0x890C;
    pkt.x = 95.0f;
    pkt.y = 16.0f;
    pkt.z = 10.0f;
    SprToBuf(&pkt);

    scale = screen_get_xfb_height() / 480.0f;
    turn = PPC_FABS((f32)(customize_state.anim_end - customize_state.anim_pos)) / 90.0;
    open = PPC_FABS(mathutil_sin((s32)(182.04445f * (180.0f * turn)) + 0x4000));
    fade = PPC_FABS(mathutil_sin(182.04445f * (90.0f * turn)));
    customize_slot_scissor_rect.width = 640;
    customize_slot_scissor_rect.x = 320.0f - customize_slot_scissor_rect.width / 2.0f;
    customize_slot_scissor_rect.height = 100.0f * open;
    customize_slot_scissor_rect.y = (362.0f - customize_slot_scissor_rect.height / 2.0f) * scale;
    if ((customize_state.status & 0x80000000) && (customize_state.status & 0x40000000)) {
        direction = customize_state.anim_end > customize_state.anim_pos ? -1 : 1;
        slot = (customize_state.garage_slot + direction + 4) % 4;
        LOAD_SLOT(slot);
        customize_draw_garage_slot_spec(slot, NULL, fade);
        LOAD_SLOT(customize_state.garage_slot);
        customize_draw_garage_slot_spec(customize_state.garage_slot, NULL, 1.0f - fade);
    } else {
        customize_draw_garage_slot_spec(customize_state.garage_slot, NULL, 1.0f);
    }
}

/* The ticket total, counting down one a frame to the amount and five digits wide. */
void customize_draw_tickets(s16 x, s16 y, s16 z, s16 step, s32 amount) {
    FontDrawPacket pkt;
    s32 digit;

    amount = CLAMP_LOW_FIRST(amount, 0, 99999);
    customize_shown_tickets = MAX(customize_shown_tickets - 1, amount);

    pkt = sprite_default_packet;
    pkt.image = 0xA302;
    pkt.x = x - 50;
    pkt.y = y;
    pkt.z = z - 1;
    SprToBuf(&pkt);

    pkt = sprite_default_packet;
    pkt.image = 0xA311;
    pkt.x = x - 63;
    pkt.y = y - 15;
    pkt.z = z;
    SprToBuf(&pkt);

    digit = customize_shown_tickets % 10;
    pkt = sprite_default_packet;
    pkt.image = 0xA300;
    pkt.x = x + step * 3 + 3;
    pkt.y = y;
    pkt.z = z - 2;
    sprite_set_cell_grid(0, 0, 16, 20, 10, 1);
    sprite_set_cell(&pkt, pkt.image, digit % 10, digit / 10);
    SprToBuf(&pkt);

    digit = customize_shown_tickets / 10 % 10;
    pkt = sprite_default_packet;
    pkt.image = 0xA300;
    pkt.x = x + step * 2 + 3;
    pkt.y = y;
    pkt.z = z - 2;
    sprite_set_cell_grid(0, 0, 16, 20, 10, 1);
    sprite_set_cell(&pkt, pkt.image, digit % 10, digit / 10);
    SprToBuf(&pkt);

    digit = customize_shown_tickets / 100 % 10;
    pkt = sprite_default_packet;
    pkt.image = 0xA300;
    pkt.x = x + step + 3;
    pkt.y = y;
    pkt.z = z - 2;
    sprite_set_cell_grid(0, 0, 16, 20, 10, 1);
    sprite_set_cell(&pkt, pkt.image, digit % 10, digit / 10);
    SprToBuf(&pkt);

    digit = customize_shown_tickets / 1000 % 10;
    pkt = sprite_default_packet;
    pkt.image = 0xA300;
    pkt.x = x + 3;
    pkt.y = y;
    pkt.z = z - 2;
    sprite_set_cell_grid(0, 0, 16, 20, 10, 1);
    sprite_set_cell(&pkt, pkt.image, digit % 10, digit / 10);
    SprToBuf(&pkt);

    digit = customize_shown_tickets / 10000 % 10;
    pkt = sprite_default_packet;
    pkt.image = 0xA300;
    pkt.x = x - step + 3;
    pkt.y = y;
    pkt.z = z - 2;
    sprite_set_cell_grid(0, 0, 16, 20, 10, 1);
    sprite_set_cell(&pkt, pkt.image, digit % 10, digit / 10);
    SprToBuf(&pkt);
}

static void customize_set_shop_top_frame(FontDrawPacket *packet, s32 selected) {
    packet->scale_x *= 56.350002f;
    packet->scale_y *= 9.45f;
    packet->flags = 10;
    if (selected) {
        packet->color.r = (40.0f + (40.0f * mathutil_sin(16384.0f + 65536.0f * (game_menu_frame_count % 60) / 60.0f)));
        packet->color.g = (80.0f + (80.0f * mathutil_sin(16384.0f + 65536.0f * (game_menu_frame_count % 60) / 60.0f)));
        packet->color.b = (80.0f + (80.0f * mathutil_sin(16384.0f + 65536.0f * (game_menu_frame_count % 60) / 60.0f)));
    } else {
        packet->color = (GXColor){0, 0, 0, 0};
    }
}

void CD_ShopTopDisp(void) {
    FontDrawPacket sprite;
    FontDrawPacket frame;
    s16 i;
    s16 language;

    language = customize_state.language;
    sprite = sprite_default_packet;
    sprite.image = 0xA310;
    sprite.x = 63.0f;
    sprite.y = 17.0f;
    sprite.z = 10.0f;
    SprToBuf(&sprite);
    customize_draw_tickets(552, 25, 5, 15, game_progress.tickets);
    for (i = 0; i < 3; i++) {
        s32 selected = customize_shop_top_choice == i ? 1 : 0;
        u32 icons[3] = {0xA309, 0xA307, 0xA308};
        u32 titles[3] = {0xA31C, 0xA318, 0xA31A};
        u32 glows[3] = {0xA31D, 0xA319, 0xA31B};

        frame = sprite_default_packet;
        frame.image = 0xA31E;
        frame.x = 317.0f;
        frame.y = (s16)(138 + i * 98);
        frame.z = 200.0f;
        customize_set_shop_top_frame(&frame, selected);
        frame.alpha = 0.5f;
        SprToBuf(&frame);

        frame = sprite_default_packet;
        frame.image = 0xA30A;
        frame.x = 317.0f;
        frame.y = (s16)(138 + i * 98);
        frame.z = 199.0f;
        frame.flags = 10;
        sprite_draw_nine_slice_tiled(&frame, 30, 28, 460, 84);

        sprite = sprite_default_packet;
        sprite.image = 0xA320;
        sprite.x = 131.0f;
        sprite.y = 112 + i * 98;
        sprite.z = 190.0f;
        sprite_draw_nine_slice(&sprite, 72.0f, 54.0f, 8.0f, 8.0f);

        sprite = sprite_default_packet;
        sprite.image = icons[i];
        sprite.x = 167.0f;
        sprite.y = 139 + i * 98;
        sprite.z = 180.0f;
        sprite.flags = 10;
        SprToBuf(&sprite);

        sprite = sprite_default_packet;
        sprite.image = titles[i];
        sprite.x = 211.0f;
        sprite.y = 119 + i * 98;
        sprite.z = 190.0f;
        SprToBuf(&sprite);

        sprite = sprite_default_packet;
        sprite.image = glows[i];
        sprite.x = 211.0f;
        sprite.y = 119 + i * 98;
        sprite.z = 190.1f;
        sprite.color = (GXColor){255, 242, 0, 255};
        sprite.alpha = 0.5f;
        SprToBuf(&sprite);

        font_reset();
        font_set_pos(211.0f, 149 + i * 98);
        font_set_z(190.0f);
#if VERSION == VERSION_JPN
        font_set_scale(0.5f, 0.5f);
#else
        switch (customize_state.language) {
        default:
        case LANGUAGE_JAPANESE:
            font_set_scale(0.5f, 0.5f);
            break;
        case LANGUAGE_ENGLISH:
            font_set_space_scale(0.5f);
            font_set_spacing(-2.0f, 0.0f);
            font_set_scale(0.4862745f, 0.6117647f);
            break;
        }
#endif
        switch (i) {
        case 0: TOOLKIT_B_PRINT(customize_get_message(18, language), 322.0f); break;
        case 1: TOOLKIT_B_PRINT(customize_get_message(19, language), 322.0f); break;
        case 2: TOOLKIT_B_PRINT(customize_get_message(20, language), 322.0f); break;
        }
    }
    SelS_DispPolygonBG((void *)1);
    SelS_DispSpriteBG();
    sels_disp_button_guide(TOOLKIT_B_MODE_A);
}

void CD_ItemShopDisp(void) {
    FontDrawPacket pkt;
    s16 first;
    s16 last;
    f32 length;
    f32 position;
    f32 alpha;
    f32 time;

    SelS_DispPolygonBG((void *)1);
    customize_render_views[0].clear = 0;
    customize_render_views[0].fill = 0;
    customize_render_views[0].left = 0.0f;
    customize_render_views[0].top = -71.0f;
    customize_render_views[0].width = customize_render_views[0].scissor_width;
    customize_render_views[0].height = customize_render_views[0].scissor_height;
#if VERSION != VERSION_JPN
    customize_render_views[0].aspect = get_aspect_ratio();
#endif
    render_view_draw(&customize_render_views[0], (RenderViewCallback)customize_item_shop_view_callback, NULL);
    customize_draw_tickets(552, 25, 5, 15, game_progress.tickets);
#if VERSION == VERSION_JPN
    if (customize_shop_item_count > 5)
#endif
    {
        length = CLAMP_LOW_FIRST(5.0f / customize_shop_item_count, 0.0f, 1.0f);
        customize_get_visible_range(&first, &last, 5);
        position = (first + last) / 2.0f / (customize_shop_item_count - 1.0f);
        customize_draw_scroll_bar(594, 250, 10, 16.0f, 152.0f, position, length);
    }
    customize_draw_item_shop_list(303, 326, 200);
    SelS_DispSpriteBG();
    sels_disp_button_guide(TOOLKIT_B_MODE_A);
    pkt = sprite_default_packet;
    pkt.image = 0xA310;
    pkt.x = 63.0f;
    pkt.y = 16.0f;
    pkt.z = 10.0f;
    SprToBuf(&pkt);

    if (customize_shop_item_count == 0) {
        alpha = 1.0f;
        if (game_mode_frame_count < 25) {
            time = game_mode_frame_count / 25.0f;
            sprite_set_offset(320.0f * (1.0f - time) * (1.0f - time), 0);
            alpha = time * time;
        } else {
            sprite_set_offset(0, 0);
        }
        sprite_set_alpha_scale(alpha);
        {
            GXColor white = {0xFF, 0xFF, 0xFF, 0xFF};

            sprite_draw_window(&white, 320.0f, 240.0f, 300.0f, 100.0f, 0.1f);
        }
        font_reset();
        font_enable_shadow();
        font_enable_flags(0x80000000);
        font_set_style(2);
        font_set_align(9);
        font_set_pos(320.0f, 240.0f);
        font_set_z(0.001f);
        font_set_alpha(alpha);
        font_set_scale(0.75f, 0.75f);
        font_printf(customize_get_message(TOOLKIT_B_MSG(50), customize_state.language));
        sprite_set_offset(0, 0);
    }
}

char *customize_get_message(s16 message, s16 language) {
    return customize_messages[message].text[language];
}

void customize_main_noop(void) {
}

/* Unknown retail object: .rodata 0xE10 is a zero colour that no code in this TU reads. */
const GXColor customize_unused_color_zero = {0, 0, 0, 0};

void customize_draw_top_menu_item(s16 x, s16 y, s16 z, s16 item, s32 selected) {
    FontDrawPacket pkt;
    s16 left;
    s16 top;

    left = x - 90;
    top = y - 112;
    if (memcard_get_busy_slots() != 0) {
        return;
    }
    pkt = sprite_default_packet;
    pkt.image = 18;
    pkt.x = x;
    pkt.y = y;
    pkt.z = z;
    pkt.flags = 10;
    if (selected == 1) {
        pkt.color.r = 40.0f + 40.0f * TOOLKIT_B_PULSE();
        pkt.color.g = 80.0f + 80.0f * TOOLKIT_B_PULSE();
        pkt.color.b = 80.0f + 80.0f * TOOLKIT_B_PULSE();
    } else {
        pkt.color = (GXColor){0, 0, 0, 0};
    }
    pkt.alpha = 0.5f;
    pkt.scale_x = 20.0f;
    pkt.scale_y = 27.0f;
    SprToBuf(&pkt);

    pkt = sprite_default_packet;
    pkt.image = 0xA109;
    pkt.x = x;
    pkt.y = y;
    pkt.z = z - 1;
    pkt.flags = 10;
    sprite_draw_nine_slice_tiled(&pkt, 30, 28, 180, 224);

    pkt = sprite_default_packet;
    switch (item) {
    case 0:
        pkt.image = 0x8506;
        break;
    case 1:
        pkt.image = 0x8504;
        break;
    case 2:
        pkt.image = 0x8508;
        break;
    default:
        pkt.image = 0x8506;
        break;
    }
    pkt.x = left + 90;
    pkt.y = top + 53;
    pkt.z = z - 3;
    pkt.flags = 10;
    SprToBuf(&pkt);

    pkt = sprite_default_packet;
    switch (item) {
    case 0:
        pkt.image = 0x8507;
        break;
    case 1:
        pkt.image = 0x8505;
        break;
    case 2:
        pkt.image = 0x8509;
        break;
    default:
        pkt.image = 0x8507;
        break;
    }
    pkt.x = left + 90;
    pkt.y = top + 53;
    pkt.z = z - 2;
    pkt.color = (GXColor){255, 208, 0, 0};
    pkt.flags = 10;
    pkt.alpha = 0.5f;
    SprToBuf(&pkt);

#if VERSION != VERSION_JPN
    if (customize_state.language == LANGUAGE_JAPANESE)
#endif
    {
        font_reset();
        font_enable_shadow();
        font_enable_flags(0x80000000);
        font_set_style(2);
        font_set_align(9);
        font_set_scale(0.5f, 0.5f);
        font_set_pos(left + 90, top + 92);
        font_set_z(z - 2);
        switch (item) {
        case 0:
            font_printf(customize_messages[TOOLKIT_B_MSG(46)].text[customize_state.language]);
            break;
        case 1:
            font_printf(customize_messages[TOOLKIT_B_MSG(47)].text[customize_state.language]);
            break;
        case 2:
            font_printf(customize_messages[TOOLKIT_B_MSG(48)].text[customize_state.language]);
            break;
        default:
            font_printf(customize_messages[TOOLKIT_B_MSG(46)].text[customize_state.language]);
            break;
        }
    }

    pkt = sprite_default_packet;
    switch (item) {
    case 0:
        pkt.image = 0x8501;
        break;
    case 1:
        pkt.image = 0x8500;
        break;
    case 2:
        pkt.image = 0x8502;
        break;
    default:
        pkt.image = 0x8501;
        break;
    }
    pkt.x = left + 90;
    pkt.y = top + 154;
    pkt.z = z - 3;
    pkt.flags = 10;
    SprToBuf(&pkt);

    pkt = sprite_default_packet;
    pkt.image = 12;
    pkt.x = left + 90;
    pkt.y = top + 154;
    pkt.z = z - 2;
    pkt.flags = 10;
    sprite_draw_nine_slice(&pkt, 136.0f, 100.0f, 8.0f, 8.0f);
}

void CustomizeMemcardDisp(void) {
#if VERSION != VERSION_JPN
    char text[0x108];
#endif
    FontDrawPacket packet;
#if VERSION != VERSION_JPN
    u8 busy_slots;
#endif

    SelS_DispPolygonBG((void *)1);
    SelS_DispSpriteBG();
    sels_disp_button_guide(0);
    packet = sprite_default_packet;
    packet.image = 0x8503;
    packet.x = 167.0f;
    packet.y = 38.0f;
    packet.z = 10.0f;
    packet.flags = 10;
    SprToBuf(&packet);
    sels_disp_button_guide(TOOLKIT_B_MODE_A);
#if VERSION == VERSION_JPN
    /* "Accessing the Memory Card." */
    sels_disp_message_bar_full("\203\201\203\202\203\212\201[\203J\201[\203h\202\311\203A\203N\203Z\203X\222\206\202\305\202\267\201B   ");
#else
    if (main_language == LANGUAGE_ENGLISH) {
        busy_slots = memcard_get_busy_slots();
        if (busy_slots & 1) {
            sprintf(text, "%s %s", customize_get_message(52, main_language), customize_get_message(53, main_language));
        } else if (busy_slots & 2) {
            sprintf(text, "%s %s", customize_get_message(52, main_language), customize_get_message(54, main_language));
        } else {
            sprintf(text, "%s.", customize_messages[52].text[(s16)main_language]);
        }
    } else {
        sprintf(text, "%s.", customize_get_message(52, main_language));
    }
    sels_disp_message_bar_full(text);
#endif
}

void CustomizeTopDisp(void) {
    FontDrawPacket pkt;
    s16 i;

    for (i = 0; i < 3; i++) {
        customize_draw_top_menu_item(128 + i * 192, 236, 10, i, customize_state.top_menu_item == i);
    }
    SelS_DispPolygonBG((void *)1);
    SelS_DispSpriteBG();
    sels_disp_button_guide(TOOLKIT_B_MODE_A);
    pkt = sprite_default_packet;
    pkt.image = 0x8503;
    pkt.x = 167.0f;
    pkt.y = 38.0f;
    pkt.z = 10.0f;
    pkt.flags = 10;
    SprToBuf(&pkt);
    sels_disp_message_bar_full(customize_get_message(TOOLKIT_B_MSG(49), customize_state.language));
}

/* Frame counter of the machine view, a file-scope variable defined here with its initialiser (.bss order: MWCC places an
   initialised definition where it stands, which puts the counter ahead of the view's two vectors as in retail; defined
   without the initialiser it would come after them). customize_emblem_paste_view_callback turns -counter into the
   fade level, clamped to 0..15, written in place as F-Zero AX's debug build does (GFZJ8P Rev C, fzD.customize.rel 0x90036820). */
s16 customize_emblem_paste_view_frame = 0;

/* The machine view of customize_draw_emblem_paste_view. F-Zero AX's debug build (GFZJ8P Rev C, fzD.customize.rel 0x90036820) calls the
   stand function here, keeps the distance in a local and places the machine from an angle wrapped at run time. */
void customize_emblem_paste_view_callback(EmbProjection *projection) {
    Car *entry;
    f32 distance = 5.2117648f;
    s16 angle;
    f32 mtx[3][4];
    Vec3 pos;

    entry = projection->car;
    mathutil_mtxA_from_view_look_at_roll(&customize_emblem_paste_view_eye, &customize_emblem_paste_view_target, 0);
    mathutil_mtxA_to_mtxB();
    customize_load_light();

    angle = 0;
    angle %= 360;
    pos.y = 0.0f;
    pos.x = -distance * mathutil_sin(182.04445f * angle);
    pos.z = -distance * mathutil_sin((s32)(182.04445f * angle) + 0x4000);
    mathutil_mtxA_from_mtxB();
    pos.y -= 0.5f;
    mathutil_mtxA_translate(&pos);
    mathutil_mtxA_rotate_y(182.04445f * (360 - game_frame_count % 360));
    av_disp_set_alpha(1.0f - CLAMP_LOW_FIRST(-customize_emblem_paste_view_frame, 0, 15) / 15.0f);
    if (customize_emblem_paste_view_frame >= -1) {
        customize_draw_base();
    }
    av_disp_set_alpha(1.0f);

    mathutil_mtxA_from_mtxB();
    mathutil_mtxA_translate(&pos);
    if (entry->flags & 0x04000000) {
        mathutil_mtxA_rotate_y(182.04445f * (game_frame_count % 360));
        mathutil_mtxA_to_mtx(mtx);
        parts_draw_car(entry->parts, 0, 1.0f);
        mathutil_mtxA_from_mtx(mtx);
        EmbProjectionDummyObjPutMain(projection);
    } else {
        mathutil_mtxA_rotate_y(182.04445f * (game_frame_count % 360));
        car_draw(entry, 0, entry, 0, 4, 1.0f);
        EmbProjectionDummyObjPutMain(projection);
    }
}

void customize_draw_emblem_paste_view(void *colors, EmbProjection *projection, Vec3 from, Vec3 to, S16Vec3 angles, f32 time, f32 duration) {
    Car *entry;
    f32 t;
    f32 ratio;
    f32 rest;

    entry = projection->car;
    t = CLAMP_LOW_FIRST(time, 0.0f, duration);
    ratio = t / duration;
    rest = 1.0f - ratio;
    customize_emblem_paste_view_angles = angles;
    customize_emblem_paste_view_eye.x = from.x * rest + to.x * ratio;
    customize_emblem_paste_view_eye.y = from.y * rest + to.y * ratio;
    customize_emblem_paste_view_eye.z = from.z * rest + to.z * ratio;
    customize_emblem_paste_view_target = (Vec3){0.0f, 0.0f, 0.0f};
    customize_emblem_paste_view_frame = t;
    customize_render_views[0].clear = 0;
    customize_render_views[0].fill = 0;
    customize_render_views[0].left = 14.0f * CLAMP_LOW_FIRST(t, 0.0f, 10.0f);
    customize_render_views[0].top = -99.0f + 4.3f * CLAMP_LOW_FIRST(t, 0.0f, duration);
    if (entry->flags & 0x04000000) {
        parts_set_color_record(colors);
    }
    render_view_draw(&customize_render_views[0], (RenderViewCallback)customize_emblem_paste_view_callback, projection);
}

