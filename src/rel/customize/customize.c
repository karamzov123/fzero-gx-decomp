#include "game/shop_music.h"
#include "game/machine_kinds.h"
#include "game/load_command.h"
#include "game/sound_id.h"
#include "game/sprite_flags.h"
#include "game/main_rel/car_flags.h"
#include "game/image_id.h"
#include "game/flag_bit.h"
#include "dolphin/card.h"
#include "rel/main_rel/sprite_api.h"
#include "game/shop_item.h"
#include "rel/main_rel/car_api.h"
#include "rel/main_rel/sel_static_disp_d_api.h"
#include "rel/main_rel/bg_for_api.h"
#include "rel/customize/emblem_api.h"
#include "rel/customize/emb_paste_editor_api.h"
#include "dol/av.h"
#include "rel/main_rel/game_b_api.h"
#include "rel/main_rel/light_api.h"
#include "rel/main_rel/ord_tbl_api.h"
#include "rel/main_rel/_prolog_c_api.h"
#include "rel/main_rel/_prolog_d_api.h"
#include "rel/customize/toolkit_b_api.h"
#include "rel/main_rel/spline_c_api.h"
#include "dol/lg.h"
#include "rel/main_rel/custom_memcard_api.h"
#include "rel/main_rel/bg_win_b_api.h"
#include "rel/main_rel/spline_d_api.h"
#include "rel/main_rel/mdlload_api.h"
#include "rel/main_rel/font_api.h"
#include "dol/render.h"
#include "rel/car_colchg/car_colchg_api.h"
#include "rel/main_rel/sound_api.h"
#include "rel/main_rel/screen.h"
#include "rel/main_rel/load_api.h"
#include "rel/main_rel/camera_api.h"
#include "rel/main_rel/objput_api.h"
#include "rel/main_rel/memcard_api.h"
#include "dol/mem_util.h"
#include "rel/main_rel/bitmap_api.h"
#include "msl/stdio.h"
#include "rel/main_rel/sound_se.h"
#include "font.h"
#include "rel/main_rel/mode_api.h"
#include "rel/main_rel/perspective.h"
#include "rel/main_rel/archive.h"
#include "font_color.h"
#include "rel/main_rel/screen_effect_api.h"
#include "game/car_map.h"
#include "game/car_load_entry.h"
#include "game/render_view.h"
#include "game/customize/customize_types.h"
#include "rel/customize/customize_state.h"
#include "game/machine_record.h"
#include "types.h"
#include "game/game_progress.h"
#include "game/pad_state.h"
#include "game/rel_module.h"
#include "game/race_select.h"
#include "msl/string.h"
#include "dolphin/os/OSError.h"
#include "game/main_rel/parts.h"
#include "ppc_intrinsics.h"
#include "game/pad.h"
#include "rel/main_rel/heap.h"
#include "rel/main_rel/part_display.h"
#include "rel/main_rel/task_manager.h"
#include "dolphin/gx/GXStruct.h"
#include "game/vec3.h"
#include "version.h"
#include "game/language.h"
#include "game/car_id.h"
#include "minmax.h"
#include "rel/customize/customize_api.h"

/* The Japanese release leaves the English column empty too. */
#if VERSION == VERSION_JPN
#define CUSTOMIZE_EN(en) ""
#define CUSTOMIZE_LOCAL static inline
#define CUSTOMIZE_CONFIRM_PANEL() customize_draw_white_window()
#define CUSTOMIZE_CONFIRM_Y 320.0f
#define CUSTOMIZE_CONFIRM_SCALE
#else
#define CUSTOMIZE_EN(en) en
#define CUSTOMIZE_LOCAL
#define CUSTOMIZE_CONFIRM_PANEL() customize_draw_dialog_panel()
#define CUSTOMIZE_CONFIRM_Y 320.0f
#define CUSTOMIZE_CONFIRM_SCALE font_set_z(0.08f);
#endif


/* ---- other TUs (prototypes from their definitions) ---- */
u8 game_progress_is_music_in_shop(s32); /* rel/main_rel/spline_d.c */
extern s16 game_progress_count_owned_cars(void);
#ifdef __MWERKS__
s32 game_progress_is_part_owned(s16); /* rel/main_rel/spline_d.c */
#else
s32 game_progress_is_part_owned(s32); /* rel/main_rel/spline_d.c */
#endif
#ifdef __MWERKS__
extern s16 car_map_move_cursor_no_wrap(s32, s16, s16, void *, s16, s16);
#else
extern s32 car_map_move_cursor_no_wrap(s32, s16, s16, void *, s16, s16);
#endif
s32 game_progress_is_car_owned(s16); /* rel/main_rel/spline_d.c */
extern s32 car_map_find_car(s16 *, s16 *, s16, u32, void *, s16, s16);
int game_progress_is_course_in_shop(u8); /* rel/main_rel/spline_d.c (defined returning u32) */
extern void game_progress_add_course_to_shop(u32);
extern void game_progress_add_part_to_shop(s16);
extern void game_progress_add_music_to_shop(s32);
#ifdef __MWERKS__
#else
#endif
#ifdef __MWERKS__
#else
#endif
int game_progress_is_part_in_shop(s16); /* rel/main_rel/spline_d.c */
extern void parts_set_color_record(void *);
#ifdef __MWERKS__
extern void emb_projection_set_customize_selection(s16 category, MachineParts *part_models, MachinePart *selected_parts, u8 show_all); /* retail passes the category as s16 */
#else
#include "rel/main_rel/bg_cas_c_api.h"
#endif
extern void car_map_init_fzcar_sel(s16 *, s16, void *, s16, s16);
s32 game_progress_is_item_in_shop(s16); /* rel/main_rel/spline_d.c */
s32 game_progress_is_item_owned(s16); /* rel/main_rel/spline_d.c */
extern void game_progress_set_part_owned(s16);
extern u32 parts_get_color_byte(u32, s16);
extern void parts_set_color_byte(u32 *, s16, int);
extern void car_map_init_car_shop(s16 *, s16, void *, s16, s16);
s32 game_progress_is_car_owned_or_in_shop(s16); /* rel/main_rel/spline_d.c */
extern void game_progress_set_car_owned(s16);

/* ---- the TU's .bss ---- */
extern MachineRecord customize_garage[4];
/* the pending confirmation: a callback run with its argument once the save completes */
typedef s32 (*CustomizeAfterSaveFn)(s16 *);
/* the memory card dialog of customize_memcard_load_main (separate variables: retail addresses them off the .bss base) */
#if VERSION != VERSION_JPN
extern s32 save_result;
#endif
extern MachineRecord customize_record_before_edit; /* the record as it was on entry, to detect changes */
/* the 7x7 machine select grid (car_map_init_fzcar_sel) */
/* the customize screen camera (0xA0 bytes, the layout of bg_for.c's camera) */
extern Car *customize_emb_car_entry; /* the machine being painted, and its 0xA20-byte texture */
/* Unknown retail objects, not code steering: the word at .bss 0x14 and the 0x14C bytes at 0x7EC0C..0x7ED58 (the end of
   the section) are not read or written by any function of this module, and no relocation in the module refers to them.
   Known: both exist in all three regions at the same offsets and sizes, and the section is 332 bytes shorter without the
   tail and every later object is 4 bytes lower without the word. MWCC keeps an unused `= 0` definition in place among its
   neighbours and puts unused uninitialised objects after every used one, so they read like variables the shipped code no
   longer touches. Not known: their real types, split and names (the names here are invented). */

/* ---- the TU's .data ---- */
#if VERSION != VERSION_JPN
extern char *customize_card_corrupted_texts[6];
#endif
#if VERSION != VERSION_JPN
extern char *customize_continue_or_retry_texts[6];
#endif
/* the shop's item table list (cmd_code_init) */
typedef struct {
    s32 count;
    u32 **tables;
} CustomizeCmdCodeList;
/* a scene: its name and its init, main and exit functions */
/* a text menu entry (0x24 bytes): column, row, the next mode and the label */
typedef struct {
    u8 column;
    u8 row;
    s16 submode;
    char label[0x20];
} MenuEntry;

/* ---- this TU's functions ---- */
void customize_set_parts_from_garage_slot(s16 garage_slot, s32 check_owned);
void customize_mode_main(void);
void customize_mode_draw(void);
s32 customize_mark_garage_slot_stock(s16 *index);
s32 customize_mark_garage_slot_custom(s16 *index);
s32 customize_mark_garage_slot_empty(s16 *index);
void customize_submode_init(void);
void customize_str_replace(char *destination, const char *text, const char *search, const char *replacement);
void customize_draw_card_message(const char *text);
CUSTOMIZE_LOCAL void customize_draw_yes_no(u8 *choice);
CUSTOMIZE_LOCAL void customize_draw_card_slot_choice(u8 *choice);
void customize_draw_dialog_panel(void);
void customize_draw_dialog_text(s32 y, const char *text);
void customize_draw_dialog_yes_no(u8 *choice);
void customize_memcard_load_init(void);
void customize_memcard_load_main(void);
void customize_memcard_load_exit(void);
void customize_exit_kept_submode(void);
void customize_memcard_save_init(void);
void customize_memcard_save_main(void);
void customize_memcard_save_exit(void);
void customize_update_text_menu(s16 last_item, MenuEntry *entries, s16 back_submode);
void customize_menu_init(void);
void customize_menu_main(void);
void customize_menu_exit(void);
void customize_load_fzcar_sel_data(void);
void customize_fzcar_sel_init(void);
s32 customize_update_fzcar_sel(void);
void customize_fzcar_sel_main(void);
void customize_free_fzcar_sel_data(void);
void customize_fzcar_sel_exit(void);
void customize_load_garage_machines(void);
void customize_garage_init(void);
s16 customize_update_garage(void);
void customize_garage_main(void);
void customize_free_garage_machines(void);
void customize_garage_exit(void);
void customize_garage_menu_init(void);
void customize_garage_menu_main(void);
void customize_garage_menu_exit(void);
void customize_init_camera(Vec3 *pos, Vec3 *target);
void customize_load_garage_machine(s16 index);
void customize_free_garage_machine(s16 index);
void customize_load_car_models(void);
void customize_free_car_models(void);
void customize_shop_top_init(void);
void customize_shop_top_main(void);
void customize_shop_top_exit(void);
void customize_apply_cmd_code(u32 value);
void customize_update_cmd_code(void);
void customize_item_shop_init(void);
s16 customize_update_item_shop(void);
void customize_item_shop_main(void);
void customize_item_shop_exit(void);
void customize_group_parts_by_kind(void);
void customize_shop_menu_init(void);
s16 customize_update_shop_menu(void);
void customize_shop_menu_main(void);
void customize_shop_menu_exit(void);
void customize_machine_name_init(void);
void customize_machine_name_main(void);
void customize_machine_name_exit(void);
void customize_pilot_sel_init(void);
void customize_pilot_sel_main(void);
void customize_remove_disp_event(void);
void customize_build_part_choices(s32 for_shop);
void customize_get_visible_range(s16 *first, s16 *last, int row_count);
void customize_load_pilot_bitmaps(void);
void customize_free_pilot_bitmaps(void);
void customize_load_parts_cust_data(void);
void customize_parts_cust_init(void);
s32 customize_is_garage_slot_changed(s16 index);
s16 customize_update_parts_cust(void);
void customize_parts_cust_main(void);
void customize_free_parts_cust_data(void);
void customize_parts_cust_exit(void);
void customize_load_selected_machine(void);
void customize_colch_menu_init(void);
s32 customize_update_colch_menu(void);
void customize_colch_menu_main(void);
void customize_free_selected_machine(void);
void customize_colch_menu_exit(void);
void customize_car_shop_menu_init(void);
s16 customize_update_car_shop_menu(void);
void customize_car_shop_menu_main(void);
void customize_car_shop_menu_exit(void);
void customize_remove_changed_part_emblems(MachineRecord *record, MachineRecord *saved);
void customize_setup_emb_projection(void);
void customize_free_emb_projection(void);
void customize_start_anim(s16 step, s16 start, s16 end, u32 flags);
void customize_update_anim(void);

/* ==== prologue ==== */
#include "game/scene_models.h"
#include "game/sound_streams.h" /* the sound state: its first word is the BGM stream handle */

#include "game/mode.h"

#include "game/system_cursor.h"

#include "game/game_main.h"

s16 customize_car_shop_map[42] = {
    1, 0, 3, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17,
    18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31,
    32, 33, 34, 35, 36, 37, 38, 39, 40, -1, -1, -1, -1, -1
};
s16 customize_fzcar_sel_map[42] = {
    6, 2, 5, 4, 1, 0, 3, 7, 8, 9, 10, 11, 12, 13,
    14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27,
    28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, -1
};
s16 customize_menu_exit_delay[6] = {-1, 0, -1, -1, -1, -1};
s32 customize_exit_submode = -1;
s32 customize_disp_event_id = -1;
u32 customize_memcard_disp_event[2] = {-1, -1};
s16 customize_cursor_car = -1;

char *customize_confirm_return_unsaved_texts[6] = {
    CUSTOMIZE_EN("Return to previous screen\nwithout saving changes. OK?"), EUROPEAN_TEXT("Ohne Speichern zur\374ck zum\n vorherigen Bildschirm. Einverstanden?", "Voulez-vous retourner \340 l'\351cran\n pr\351c\351dent sans sauvegarder les changements?", "\277Deseas volver a la pantalla\n anterior sin guardar los cambios?", "Vuoi tornare allo schermo\n precedente senza salvare?"), "\214\273[\202\260\202\361]\215\335[\202\264\202\242]\202\314\225\317[\202\326\202\361]\215X[\202\261\202\244]\202\360\203Z\201[\203u\202\271\202\270\202\311\n\221O\202\314\211\346\226\312\202\311\226\337[\202\340\202\307]\202\350\202\334\202\267\201B\202\346\202\353\202\265\202\242\202\305\202\267\202\251?\n",
};

char *customize_confirm_save_parts_texts[6] = {
    CUSTOMIZE_EN("Selected parts and pilot.\nSave and return to\nthe previous screen. OK?"), EUROPEAN_TEXT("Zubeh\366r und Pilot wurden ausgew\344hlt.\n Speichern und zum vorherigen\n Bildschirm zur\374ckkehren?", "Le pilote et les \351l\351ments ont\n \351t\351 s\351lectionn\351s. Voulez-vous\n sauvegarder et retourner \340 l'\351cran pr\351c\351dent?", "Has seleccionado m\363dulos y un\n piloto. \277Deseas guardar los\n datos y volver a la pantalla anterior?", "Selezionati pezzi e pilota.\n Vuoi salvare e tornare\n allo schermo precedente?"), "\214\273[\202\260\202\361]\215\335[\202\264\202\242]\202\314\203p\201[\203c\201A\203p\203C\203\215\203b\203g\202\311\214\210\222\350\202\265\202\334\202\267\201B\n\203Z\201[\203u\202\265\202\304\221O\202\314\211\346\226\312\202\311\226\337[\202\340\202\307]\202\350\202\334\202\267\201B\202\346\202\353\202\265\202\242\202\305\202\267\202\251?\n",
};

char *customize_confirm_save_color_texts[6] = {
    CUSTOMIZE_EN("Select the current color.\nSave and return to\nthe previous screen. OK?"), EUROPEAN_TEXT("Aktuelle Farbe ausw\344hlen.\n Speichern und zum vorherigen\n Bildschirm zur\374ckkehren?", "La couleur actuelle a \351t\351\n s\351lectionn\351e. Voulez-vous sauvegarder\n et retourner \340 l'\351cran pr\351c\351dent?", "Han combiado los colores. \277Deseas\n guardar los datos y volver\n a la pantalla anterior?", "Colore attuale selezionato.\n Vuoi salvare e tornare allo\n schermo precedente?"), "\214\273[\202\260\202\361]\215\335[\202\264\202\242]\202\314\203J\203\211\201[\202\311\214\210\222\350\202\265\202\334\202\267\201B\n\203Z\201[\203u\202\265\202\304\221O\202\314\211\346\226\312\202\311\226\337[\202\340\202\307]\202\350\202\334\202\267\201B\202\346\202\353\202\265\202\242\202\305\202\267\202\251?\n",
};

char *customize_confirm_save_changes_texts[6] = {
    CUSTOMIZE_EN("Save current changes. OK?"), EUROPEAN_TEXT("Aktuelle \304nderungen speichern?", "Voulez-vous sauvegarder\n les derniers changements?", "\277Deseas guardar los cambios?", "Vuoi salvare i cambiamenti attuali?"), "\214\273[\202\260\202\361]\215\335[\202\264\202\242]\202\314\225\317[\202\326\202\361]\215X[\202\261\202\244]\202\360\203Z\201[\203u\202\265\202\334\202\267\201B\n\202\346\202\353\202\265\202\242\202\305\202\267\202\251?",
};

char *customize_free_blocks_texts[6] = {
    CUSTOMIZE_EN("There are %d free blocks of space\non the Memory Card in SLOT."), EUROPEAN_TEXT("Auf der Memory Card (Speicherkarte)\n in SLOT stehen %d Bl\366cke zur Verf\374gung.", "Il y a %d blocs libres sur la Memory\n Card (carte m\351moire) dans le SLOT. ", "El n\372mero de bloques libres que hay en la\nMemory Card (tarjeta de memoria) de la SLOT es %d.", "Blocchi liberi nella Memory Card\n (Scheda Memoria) nello SLOT: %d."), "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\315\n%d\203u\203\215\203b\203N\202\314\213\363[\202\240]\202\253\202\252\202\240\202\350\202\334\202\267",
};

char *customize_garage_not_saved_texts[6] = {
    CUSTOMIZE_EN("Garage Data was not saved."), EUROPEAN_TEXT("Fuhrpark-Daten wurden nicht\n gespeichert.", "Les donn\351es du garage n'ont\n pas \351t\351 sauvegard\351es.", "No se han guardado los\n datos del garaje.", "I dati garage non sono\n stati salvati."), "\203K\203\214\201[\203W\203f\201[\203^\202\315\203Z\201[\203u\202\263\202\352\202\334\202\271\202\361\202\305\202\265\202\275",
};

char *customize_no_space_texts[6] = {
    CUSTOMIZE_EN("There is not enough free space on the Memory Card in SLOT.\nTo save F-ZERO GX Garage Data, you need at least 1 free file and\n18 free blocks. (To manage files on the Memory Card, please go to\nthe Nintendo GameCube Memory Card management screen.)"), EUROPEAN_TEXT("Es befindet sich nicht gen\374gend freier Platz auf der Memory Card\n(Speicherkarte) in Steckplatz A. F-ZERO GX Fuhrpark-Daten ben\366tigen\nzum Speichern 1 Datei und 18 Bl\366cke. (Bitte rufe den Memory Card\n(Speicherkarten)-Bildschirm auf, um die Inhalte deiner Memory Card\n(Speicherkarte) zu verwalten.)", "Il n'y a pas assez d'espace libre sur la Memory Card (carte\nm\351moire) dans le Slot A. F-ZERO GX n\351cessite au moins 1 fichier\net 18 blocs pour \352tre sauvegard\351. Pour g\351rer le contenu de\nvotre Memory Card (carte m\351moire), utilisez l'Ecran Memory\nCard (carte m\351moire).", "No hay espacio libre suficiente en la Memory Card (tarjeta de\nmemoria) de la Ranura A. Para guardar datos del garaje de F-ZERO GX,\nse requiere al menos 1 archivo y 18 bloques libres. Para reorganizar\nel contenido de la Memory Card (tarjeta de memoria), ve a la pantalla\nMemory Card (tarjeta de memoria) de la consola Nintendo GameCube. ", "Lo spazio libero nella Memory Card (Scheda Memoria) nello Slot A\n\350 insufficiente. Per salvare i dati garage di F-ZERO GX sono\nnecessari 1 file e 18 blocchi. Per organizzare i file nella Memory\nCard (Scheda Memoria) utilizza lo schermo Memory Card\n(Scheda Memoria) del Nintendo GameCube."), "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\311\202\315\213\363\202\253\227e\227\312\202\252\202\310\202\242\202\251\201A\203t\203@\203C\203\213\220\224\202\314\220\247\214\300\202\360\n\211z\202\246\202\304\202\265\202\334\202\242\202\334\202\267\201B\203Z\201[\203u\202\267\202\351\202\311\202\315\217\255\202\310\202\255\202\306\202\340\203t\203@\203C\203\2131\202\302\202\306\n18\203u\203\215\203b\203N\225K\227v\202\305\202\267\201B(\203\201\203\202\203\212\201[\203J\201[\203h\202\314\223\340\227e\202\360\220\256\227\235\202\267\202\351\202\311\202\315\201A\n\226{\221\314\202\314\203\201\203\202\203\212\201[\203J\201[\203h\211\346\226\312\202\305\215s\202\310\202\301\202\304\202\255\202\276\202\263\202\242)",
};

#if VERSION != VERSION_JPN
char *customize_card_corrupted_texts[6] = {
    CUSTOMIZE_EN("The Memory Card in SLOT\nis corrupted and cannot be used."), EUROPEAN_TEXT("Die Memory Card (Speicherkarte) in SLOT\nist besch\344digt und kann\nnicht verwendet werden.", "La Memory Card (carte m\351moire) dans\nle SLOT est endommag\351e et ne\npeut pas \352tre utilis\351e.", "La Memory Card (tarjeta de memoria) de la\nSLOT est\341 da\361ada y no\npuede utilizarse.", "I dati nella Memory Card (Scheda\nMemoria) nello SLOT sono danneggiati\ne non possono essere utilizzati."), "\203G\203\223\203R\201[\203h\202\252\202\250\202\251\202\265\202\242\202\305\202\267\202\346",
};
#endif

char *customize_card_damaged_texts[6] = {
    CUSTOMIZE_EN("The Memory Card in SLOT\nis damaged and cannot be used."), EUROPEAN_TEXT("Die Memory Card (Speicherkarte) in SLOT\nist besch\344digt und kann\nnicht verwendet werden.", "La Memory Card (carte m\351moire) dans\nle SLOT est endommag\351e et ne\npeut pas \352tre utilis\351e.", "La Memory Card (tarjeta de memoria) de la\nSLOT est\341 da\361ada y no\npuede utilizarse.", "I dati nella Memory Card (Scheda\nMemoria) nello SLOT sono danneggiati\ne non possono essere utilizzati."), "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\315\201A\203f\201[\203^\202\252\n\202\261\202\355\202\352\202\304\202\242\202\351\202\314\202\305\216g[\202\265]\227p[\202\346\202\244]\202\305\202\253\202\334\202\271\202\361\201B",
};

char *customize_insert_card_texts[6] = {
    CUSTOMIZE_EN("Please insert a functional Memory Card in SLOT."), EUROPEAN_TEXT("Bitte stecke eine funktionierende\nMemory Card (Speicherkarte) in SLOT.", "Veuillez ins\351rer une Memory Card\n(carte m\351moire) valide dans le SLOT.", "Inserta una Memory Card (tarjeta de\nmemoria) v\341lida en la SLOT.", "Inserisci una Memory Card\n(Scheda Memoria) idonea nello SLOT."), "SLOT\202\311\216g[\202\265]\227p[\202\346\202\244]\202\267\202\351\203\201\203\202\203\212\201[\203J\201[\203h\202\360\202\263\202\265\202\304\202\255\202\276\202\263\202\242",
};

char *customize_device_unsupported_texts[6] = {
    CUSTOMIZE_EN("The device in SLOT is not supported.\nPlease insert a Memory Card."), EUROPEAN_TEXT("Das Objekt in SLOT wird nicht als Memory Card\n(Speicherkarte) anerkannt. Bitte\nstecke eine Memory Card (Speicherkarte) ein.", "L'objet ins\351r\351 dans le SLOT\nn'est pas valide. Remplacez-le par\nune Memory Card (carte m\351moire).", "El objeto insertado en la SLOT no\nes v\341lido. Inserta una\nMemory Card (tarjeta de memoria).", "L'oggetto presente nello SLOT non \350 idoneo.\nInserisci una Memory Card (Scheda Memoria) idonea."), "SLOT\202\311\202\315\203\201\203\202\203\212\201[\203J\201[\203h\210\310[\202\242]\212O[\202\252\202\242]\202\314\202\340\202\314\202\252\n\202\263\202\263\202\301\202\304\202\242\202\334\202\267\201B",
};

char *customize_select_slot_texts[6] = {
    CUSTOMIZE_EN("Please select the Memory Card Slot to be used."), EUROPEAN_TEXT("Bitte w\344hle einen Steckplatz f\374r\ndie Memory Card (Speicherkarte) aus.", "Veuillez s\351lectionner le\nSlot que vous voulez utiliser.", "Selecciona la ranura que\nvas a utilizar.", "Seleziona lo Slot per Memory Card\n(Scheda Memoria) da utilizzare."), "\216g[\202\265]\227p[\202\346\202\244]\202\267\202\351\203\201\203\202\203\212\201[\203J\201[\203h\203X\203\215\203b\203g\202\360\n\221I[\202\246\202\347]\202\361\202\305\202\255\202\276\202\263\202\242",
};

#if VERSION != VERSION_JPN
char *customize_continue_or_retry_texts[6] = {
    CUSTOMIZE_EN("\203\237\201cContinue without saving\n\203\262\201cTry again"), EUROPEAN_TEXT("\203\237-Knopf: Ohne Speichern fortfahren\n \203\262-Knopf: Wiederholen", "Bouton \203\237: Continuer sans sauvegarder\n Bouton \203\262: R\351essayer", "Bot\363n \203\237: continuar sin guardar\n Bot\363n \203\262: volver a intentarlo", "Pulsante \203\237: Prosegui senza salvare Pulsante\n \203\262: Riprova"), "",
};
#endif

char *customize_cannot_save_texts[6] = {
    CUSTOMIZE_EN("Garage Data cannot be saved.\nContinue without saving?"), EUROPEAN_TEXT("Fuhrpark-Daten k\366nnen nicht\ngespeichert werden.\nFortfahren ohne Speichern?", "Les donn\351es du garage n'ont\npas pu \352tre sauvegard\351es.\nVoulez-vous continuer sans sauvegarder?", "No se pueden guardar los datos del garaje.\n\277Deseas continuar sin guardar?", "Non \350 possibile salvare i dati garage.\nContinuare senza salvare?"), "\202\261\202\314\202\334\202\334\202\305\202\315\201A\203K\203\214\201[\203W\203f\201[\203^\202\360\n\203Z\201[\203u\202\305\202\253\202\334\202\271\202\361\202\252\202\346\202\353\202\265\202\242\202\305\202\267\202\251?",
};

char *customize_no_card_texts[6] = {
    CUSTOMIZE_EN("No Memory Card was detected.\nGarage Data could not be loaded."), EUROPEAN_TEXT("Es wurde keine Memory Card (Speicherkarte)\ngefunden. Fuhrpark-Daten k\366nnen\nnicht geladen werden.", "Aucune Memory Card (carte m\351moire)\nn'est d\351tect\351e. Les donn\351es du\ngarage ne peuvent pas \352tre charg\351es.", "No se ha detectado ninguna Memory\nCard (tarjeta de memoria).\nNo se han cargado los datos del garaje.", "Non \350 stata trovata alcuna Memory\nCard (Scheda Memoria).\nImpossibile caricare i dati garage."), "\203\201\203\202\203\212\201[\203J\201[\203h\202\252\214\251[\202\335]\202\302\202\251\202\350\202\334\202\271\202\361\201B\n\203K\203\214\201[\203W\203f\201[\203^\202\360\203\215\201[\203h\202\305\202\253\202\334\202\271\202\361\202\305\202\265\202\275\201B",
};

char *customize_not_loaded_texts[6] = {
    CUSTOMIZE_EN("Garage Data was not loaded."), EUROPEAN_TEXT("Fuhrpark-Daten wurden nicht geladen.", "Les donn\351es du garage\nn'ont pas \351t\351 charg\351es.", "No se han cargado los datos del garaje.", "I dati garage non sono stati caricati."), "\203K\203\214\201[\203W\203f\201[\203^\202\315\203\215\201[\203h\202\263\202\352\202\334\202\271\202\361\202\305\202\265\202\275\201B",
};

char *customize_not_created_texts[6] = {
    CUSTOMIZE_EN("Garage Data was not created."), EUROPEAN_TEXT("Fuhrpark-Daten wurden nicht erstellt.", "Les donn\351es du garage\nn'ont pas \351t\351 cr\351\351es.", "No se han creado los datos del garaje.", "I dati garage non sono stati creati."), "\203K\203\214\201[\203W\203f\201[\203^\202\315\215\354[\202\263\202\255]\220\254[\202\271\202\242]\202\263\202\352\202\334\202\271\202\361\202\305\202\265\202\275\201B",
};

char *customize_create_garage_data_texts[6] = {
    CUSTOMIZE_EN("There is no Garage Data on the Memory\nCard in SLOT. Would you like to create\nGarage Data on the Memory Card in SLOT?\n(1 free file and 18 free blocks are required.)"), EUROPEAN_TEXT("Es befinden sich keine Fuhrpark-Daten auf der\nMemory Card (Speicherkarte) in SLOT. Sollen jetzt\nFuhrpark-Daten auf der Memory Card (Speicherkarte)\nin SLOT erstellt werden? (Dazu werden 1 Datei und\n 18 Bl\366cke ben\366tigt.)", "Il n'y a pas de donn\351es de garage sur la Memory Card\n(carte m\351moire) dans le SLOT. Voulez-vous cr\351er\ndes donn\351es de garage sur la Memory Card (carte\nm\351moire) dans le SLOT? (1 fichier libre et\n18 blocs libres sont n\351cessaires)", "No hay ning\372n archivo de datos del garaje en la\nMemory Card (tarjeta de memoria) de la SLOT.\n\277Quieres crear uno? (Se requiere 1 archivo\ny 18 bloques libres).", "Nella Memory Card (Scheda Memoria) nello SLOT non\nsono presenti dati garage. Vuoi creare i dati garage\nnella Memory Card (Scheda Memoria) nello SLOT?\nSono necessari 1 file e 18 blocchi liberi."), "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\311\202\315\203K\203\214\201[\203W\203f\201[\203^\202\252\n\202\240\202\350\202\334\202\271\202\361\201BSLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\311\n\203K\203\214\201[\203W\203f\201[\203^\202\360\215\354[\202\263\202\255]\220\254[\202\271\202\242]\202\265\202\304\202\340\202\346\202\353\202\265\202\242\202\305\202\267\202\251?\n(18\203u\203\215\203b\203N\216g[\202\265]\227p[\202\346\202\244]\202\265\202\334\202\267)",
};

char *customize_press_a_when_ready_texts[6] = {
    CUSTOMIZE_EN("Once you're ready, press the \203\237 Button.\nPress the \203\240 Button to cancel."), EUROPEAN_TEXT("Sobald du bereit bist, dr\374cke \203\237-Knopf.\nDr\374cke \203\240-Knopf, um den Vorgang abzubrechen.", "Appuyez sur \203\237 lorsque vous \352tes pr\352t.\nAppuyez sur \203\240 pour annuler.", "Pulsa \203\237 para empezar.\nPulsa \203\240 para cancelar.", "Una volta terminato premi \203\237.\n Premi \203\240 per annullare."), "\217\200[\202\266\202\343]\224\365[\202\361\202\321]\202\252\202\305\202\253\202\275\202\347\203\237\202\360\211\237[\202\250]\202\265\202\304\202\255\202\276\202\263\202\242\201B\n\203\240\202\305\203L\203\203\203\223\203Z\203\213\202\265\202\334\202\267\201B",
};

char *customize_cancel_card_ops_texts[6] = {
    CUSTOMIZE_EN("Cancel Memory Card operations."), EUROPEAN_TEXT("Memory Card (Speicherkarten)-Vorg\344nge\n abgebrochen.", "Annuler les op\351rations sur\n la Memory Card (carte m\351moire).", "Cancelar las operaciones de la\n Memory Card (tarjeta de memoria)", "Annulla le operazioni nella\n Memory Card (Scheda Memoria)."), "\203\201\203\202\203\212\201[\203J\201[\203h\202\314\215\354[\202\263\202\254]\213\306[\202\345\202\244]\202\360\203L\203\203\203\223\203Z\203\213\202\265\202\334\202\265\202\275\201B",
};

char *customize_press_a_texts[6] = {
    CUSTOMIZE_EN("Please Press the \203\237 Button."), EUROPEAN_TEXT("Bitte dr\374cke \203\237.", "Veuillez appuyer sur \203\237.", "Pulsa \203\237. ", "Premi \203\237."), "\203\237\202\360\211\237[\202\250]\202\265\202\304\202\255\202\276\202\263\202\242\201B",
};

char *customize_yes_texts[6] = {
    CUSTOMIZE_EN("YES"), EUROPEAN_TEXT("JA", "OUI", "S\315", "S\315"), "\202\315\202\242",
};

char *customize_no_texts[6] = {
    CUSTOMIZE_EN(VERSION_SELECT("NO", "NO\n", "NO")), EUROPEAN_TEXT("NEIN", "NON", "NO", "NO"), "\202\242\202\242\202\246",
};

const char *customize_card_slot_names[2][6] = {
    {CUSTOMIZE_EN("Slot A"), EUROPEAN_TEXT("Steckplatz A", "Slot A", "Ranura A", "Slot A"), "\203X\203\215\203b\203gA"},
    {CUSTOMIZE_EN("Slot B"), EUROPEAN_TEXT("Steckplatz B", "Slot B", "Ranura B", "Slot B"), "\203X\203\215\203b\203gB"},
};

char *customize_confirm_clear_registration_texts[6] = {
    CUSTOMIZE_EN("Clearing registration. OK?"), EUROPEAN_TEXT("Anmeldung l\366schen?", "Voulez-vous annuler l'enregistrement?", "\277Deseas borrar el registro?", "Vuoi cancellare la registrazione?"), "\223o[\202\306\202\244]\230^[\202\353\202\255]\202\360\203N\203\212\203A\202\265\202\334\202\267\201B\n\202\346\202\353\202\265\202\242\202\305\202\267\202\251?",
};

u32 customize_cmd_code_1[18] = {
    0x01000021, 0x01000041, 0x01000081, 0x01000101, 0x01000011, 0x01000011,
    0x01000101, 0x01000081, 0x01000041, 0x01000021, 0x01000011, 0x01000011,
    0x01000041, 0x01000041, 0x01000101, 0x01000101, 0x01000101, 0xFFFFFFFF
};
u32 customize_cmd_code_2[17] = {
    0x01000011, 0x01000011, 0x01000011, 0x01000021, 0x01000021, 0x01000021,
    0x01000021, 0x01000041, 0x01000041, 0x01000081, 0x01000081, 0x01000101,
    0x01000101, 0x01000101, 0x01000041, 0x01000041, 0xFFFFFFFF
};
u32 customize_cmd_code_3[20] = {
    0x01000021, 0x01000021, 0x01000081, 0x01000101, 0x01000041, 0x01000011,
    0x01000011, 0x01000041, 0x01000081, 0x01000101, 0x01000021, 0x01000081,
    0x01000101, 0x01000011, 0x01000021, 0x01000101, 0x01000081, 0x01000041,
    0x01000041, 0xFFFFFFFF
};
u32 customize_cmd_code_4[9] = {
    0x0100002F, 0x0100001F, 0x0100004F, 0x0100001F, 0x0100002F, 0x0100001F,
    0x0100004F, 0x0100002F, 0xFFFFFFFF
};
u32 customize_cmd_code_5[9] = {
    0x0100002F, 0x0100010F, 0x0100002F, 0x0100001F, 0x0100004F, 0x0100008F,
    0x0100008F, 0x0100001F, 0xFFFFFFFF
};
u32 customize_cmd_code_6[9] = {
    0x0100008F, 0x0100010F, 0x0100001F, 0x0100010F, 0x0100008F, 0x0100002F,
    0x0100010F, 0x0100001F, 0xFFFFFFFF
};
u32 customize_cmd_code_7[9] = {
    0x0100004F, 0x0100004F, 0x0100001F, 0x0100010F, 0x0100008F, 0x0100001F,
    0x0100002F, 0x0100004F, 0xFFFFFFFF
};
u32 customize_cmd_code_8[9] = {
    0x0100010F, 0x0100001F, 0x0100002F, 0x0100008F, 0x0100008F, 0x0100010F,
    0x0100001F, 0x0100002F, 0xFFFFFFFF
};
u32 customize_cmd_code_9[18] = {
    0x01000011, 0x01000081, 0x01000101, 0x01000081, 0x01000011, 0x01000041,
    0x01000021, 0x01000011, 0x01000081, 0x01000101, 0x01000081, 0x01000101,
    0x01000011, 0x01000021, 0x01000011, 0x01000021, 0x01000011, 0xFFFFFFFF
};
u32 customize_cmd_code_10[17] = {
    0x01000021, 0x01000021, 0x01000021, 0x01000041, 0x01000021, 0x01000021,
    0x01000021, 0x01000041, 0x01000011, 0x01000011, 0x01000081, 0x01000101,
    0x01000081, 0x01000101, 0x01000081, 0x01000101, 0xFFFFFFFF
};
u32 *customize_cmd_code_table[10] = {
    customize_cmd_code_1, customize_cmd_code_2, customize_cmd_code_3, customize_cmd_code_4, customize_cmd_code_5,
    customize_cmd_code_6, customize_cmd_code_7, customize_cmd_code_8, customize_cmd_code_9, customize_cmd_code_10
};
CustomizeCmdCodeList customize_cmd_codes = {10, customize_cmd_code_table};

/* the course and vehicle archives the garage needs: inlined into _prolog */
static void preload_archives(void) {
    char tpl[0x20];
    char gma[0x20];
    s16 k;
    s32 id;

    load_queue_file("vehicle/vehicle_sel.arc.lz", LOAD_CMD_FILE_LOCKED);
    load_queue_file("vehicle_parts/parts_all.arc.lz", LOAD_CMD_FILE_LOCKED);
    for (k = 0; k < 0x2C; k++) {
        ShopItem info;
        game_progress_get_item(k, &info);
        if (info.kind == 1 && (id = info.content_id) >= 0) {
            sprintf(tpl, "%s/selst%02d.tpl.lz", "stage", id);
            sprintf(gma, "%s/selst%02d.gma.lz", "stage", id);
            load_queue_file(tpl, LOAD_CMD_FILE);
            load_queue_file(gma, LOAD_CMD_FILE);
        }
    }
}

s16 customize_car_load_lod_shift = 1;
s32 customize_vehicle_sel_archive = -1;
s32 customize_parts_archive = -1;

/* LOST CODE (docs/LOST_CODE.md): a helper shared with sel.c and profile.c is gone. Only its numbers are left.
   STRIPPED-FUNCTION STAND-IN, not original code: literal-pool primer. Retail .rodata 0x0..0x27 holds
   literals nothing in this TU loads in that order (profile.c's pool starts with the same run): the original
   most likely defined a shared static helper here that mwld stripped. Cost: .rodata is 24 bytes short without it
   and 22 functions address their literals elsewhere. */
static const u32 customize_rodata_0_pad[1] = { 0 };
static void customize_layout_rodata_screen(volatile f32 *o, volatile f64 *d, volatile u32 *w) { /* fzgx-allow: S2 layout stub sink */
    w[0] = customize_rodata_0_pad[0];
    o[0] = 320.0f;
    o[0] = 240.0f;
    o[0] = 0.001f;
    o[0] = 0.01f;
    o[0] = 0.5f;
    o[0] = 480.0f;
    o[0] = 2.0f;
    d[0] = 4503599627370496.0;
}

/* save_state: the garage data on the memory card */
#define GARAGE_CARD_BEGIN                0
#define GARAGE_CARD_SELECT_SLOT          1
#define GARAGE_CARD_READ_SPACE           2
#define GARAGE_CARD_CHECK_SPACE          3
#define GARAGE_CARD_CHECK_FILE           4
#define GARAGE_CARD_CHOOSE_FILE_ACTION   5
#define GARAGE_CARD_NO_CARD              6
#define GARAGE_CARD_NO_CARD_MESSAGE      7
#define GARAGE_CARD_LOAD                 8
#define GARAGE_CARD_WAIT_LOAD            9
#define GARAGE_CARD_LOADED               10
#define GARAGE_CARD_NO_FILE              11
#define GARAGE_CARD_CHOOSE_CREATE        12
#define GARAGE_CARD_ASK_CREATE           13
#define GARAGE_CARD_ASK_CREATE_MESSAGE   14
#define GARAGE_CARD_NO_SPACE             15
#define GARAGE_CARD_NO_SPACE_MESSAGE     16
#define GARAGE_CARD_WITHOUT_CARD_MESSAGE 17
#define GARAGE_CARD_CREATE               18
#define GARAGE_CARD_WAIT_CREATE          19
#define GARAGE_CARD_NOT_CREATED          20
#define GARAGE_CARD_NOT_CREATED_MESSAGE  21
#define GARAGE_CARD_RETRY                22
#define GARAGE_CARD_RETRY_MESSAGE        23
#define GARAGE_CARD_CANCELLED_MESSAGE    24
#define GARAGE_CARD_NOT_LOADED_MESSAGE   25
#define GARAGE_CARD_DAMAGED              26
#define GARAGE_CARD_DAMAGED_MESSAGE      27
#define GARAGE_CARD_UNSUPPORTED          28
#define GARAGE_CARD_UNSUPPORTED_MESSAGE  29

s32 customize_garage_save_requested = 0;
s32 customize_slot4_save_requested = 0;
s32 customize_game_save_requested = 0;
s32 customize_shop_purchase_done = 0;
void *customize_light_buffer = NULL;
s32 customize_bss_unused_14 = 0;
s16 customize_garage_anim_counter = 0;
u8 customize_return_dialog_open = 0;
u8 customize_save_parts_dialog_open = 0;
u8 customize_save_changes_dialog_open = 0;
u8 customize_clear_registration_dialog_open = 0;
CustomizePanel customize_panel;
CustomizeState customize_state;
s32 customize_next_submode;
MachineRecord customize_garage[4] __attribute__((aligned(32)));
s16 customize_shop_top_choice;
u32 customize_parts_lod_shift;
TaskManager *customize_calc_event_manager;
TaskManager *customize_disp_event_manager;
Car *customize_car_models;
Car customize_garage_car_models[4] __attribute__((aligned(32)));
MachineParts customize_garage_part_models[4];
RenderView customize_render_views[4];
s32 customize_shown_tickets;
CustomizeAfterSaveFn customize_after_save;
s16 *customize_after_save_slot;
u8 save_slot;
u8 save_state;
u8 save_previous_state;
s32 save_frame;
s32 save_attempts;
u8 save_error;
s32 save_free_blocks;
s32 save_free_files;
#if VERSION != VERSION_JPN
s32 save_result;
#endif
u8 save_choice;
s32 save_timer;
s32 card_request_made;
u8 card_request_is_game_save;
u32 customize_cleared_u32;
MachineRecord customize_record_before_edit __attribute__((aligned(32)));
s16 customize_menu_next_submode;
CarMapCell customize_car_map_cells[7][7];
s32 customize_car_bitmaps_loaded[45];
EmbProjection customize_garage_projections[4];
PartInfo customize_part_infos[75];
u32 customize_cleared_garage_slots;
u8 customize_dialog_choice;
FixCamera customize_camera;
CustomizeStockParts customize_part_models __attribute__((aligned(32)));
CarLoadEntry customize_car_loads[41];
s32 customize_cmd_code_applied;
ShopItem customize_shop_items[44];
s16 customize_shop_item_count;
PartInfo customize_parts_by_kind[3][25];
PartInfo customize_shop_parts[75];
s16 customize_shop_part_count;
Car *customize_emb_car_entry;
CarPart *customize_emb_car_parts;
s16 customize_owned_car_count;
s16 customize_owned_cars[41];
s16 customize_owned_car_list_count;
s32 customize_parts_cust_dialog_active;
s16 customize_prev_color_value;
u8 customize_bss_tail[0x14C];

/* ==== customize_set_parts_from_garage_slot ==== */

/* the first owned part of each category */
static void customize_default_parts(CustomizePanel *bss20) {
    s16 i;
    s16 j;

    for (i = 0; i < 3; i++) {
        bss20->variants[i] = 0;
        bss20->parts[i].id = parts_get_part_of_kind(i, bss20->variants[i]);
        while (game_progress_is_part_owned(bss20->parts[i].id) == 0) {
            bss20->variants[i] = WRAP(bss20->variants[i] + 1, 0, parts_get_count_of_kind(i) - 1);
            bss20->parts[i].id = parts_get_part_of_kind(i, bss20->variants[i]);
        }
        for (j = 0; j < 1; j++) {
            bss20->parts[i].colors[j] = parts_get_default_color(bss20->parts[i].id, PART_COLOR_FIRST + j);
        }
    }
    customize_panel.car = CAR_BFALCON;
}

/* 1 while a fade or another task keeps the scenes from reading the pads */
static s32 customize_input_blocked(void) {
    if ((customize_state.status & CUSTOMIZE_ANIM_ACTIVE) && !(customize_state.status & CUSTOMIZE_ANIM_TAKES_INPUT) && !(customize_state.flags & 2)) {
        return 1;
    }
    if (fade_is_active() != 0) {
        return 1;
    }
    return 0;
}

/* hands the requested scene to the mode switcher */
static void customize_change_submode(void) {
    s32 next = customize_next_submode;

    customize_next_submode = -1;
    mode_next_submode = next;
}

void customize_set_parts_from_garage_slot(s16 garage_slot, s32 check_owned) {
    if (customize_garage[garage_slot].flags & MACHINE_IN_USE) {
        if (customize_garage[garage_slot].flags & MACHINE_FROM_PARTS) {
            s16 i;
            s32 flag = 0;

            mem_util_copy(customize_panel.parts, customize_garage[garage_slot].parts, sizeof(customize_panel.parts));
            for (i = 0; i < 3; i++) {
                customize_panel.variants[i] = parts_get_index_in_kind(customize_panel.parts[i].id, i);
                if (customize_panel.variants[i] == -1) {
                    flag = 1;
                }
                if (check_owned != 0 && game_progress_is_part_owned(customize_panel.parts[i].id) == 0) {
                    flag = 1;
                }
                if (flag == 1) {
                    customize_default_parts(&customize_panel);
                    return;
                }
            }

            if (check_owned != 0 && car_is_owned(customize_garage[garage_slot].car) == 0) {
                customize_panel.car = CAR_BFALCON;
            } else {
                customize_panel.car = customize_garage[garage_slot].car;
            }
        } else {
            customize_default_parts(&customize_panel);
            customize_panel.car = customize_garage[garage_slot].car;
        }
    } else {
        customize_default_parts(&customize_panel);
    }
}

/* The emblem editor's source images, which _prolog hands to emblem.c. Nothing in the game sets it.
 * F-Zero AX (disc GFZJ8P Rev C, fzD.customize.rel, addresses 900007ec and 90000f5c) uses it in the prolog, and its
 * epilog frees twelve pointers through it and then the table itself; no function there sets it either, so it is a
 * leftover in both games. GX has no trace of the freeing code.
 * REVIEW NOTE: the place of the definition is inferred. Retail has the variable in .bss between the last one used
 * before _prolog and the first one _prolog uses, where a definition with an initializer here puts it. */
u8 **customize_emblem_canvases = NULL;

/* ==== _prolog ==== */

/* the garage camera's starting position and target */
static const Vec3 camera_start_pos = {0.0f, 10.0f, 10.0f};
static const Vec3 camera_start_target = {0.0f, 0.0f, 0.0f};

void _prolog(void) {
    u16 i;
    s16 j;
    u32 count;

    mem_util_set(&customize_shop_top_choice, 0, 2);
    customize_parts_lod_shift = 1;
    sound_scene_begin();
    customize_calc_event_manager = alloc_from_heap(__OSCurrHeap, TASK_MANAGER_SIZE(0x20), "customize.c", VERSION_SELECT(0x3BA, 0x3E1, 0x3A1));
    customize_disp_event_manager = alloc_from_heap(__OSCurrHeap, TASK_MANAGER_SIZE(0x20), "customize.c", VERSION_SELECT(0x3BB, 0x3E2, 0x3A2));
    event_init(customize_calc_event_manager, 0x20);
    event_init(customize_disp_event_manager, 0x20);
    system_cursor.countdown = 0;
    system_cursor.selected = 0;
    event_set_manager(customize_calc_event_manager);
    event_set_manager(customize_disp_event_manager);
    event_set("DrawOrdSys", (TaskCallback)DrawOrdSys, 0, 0xE);
    camera_manager_create(customize_calc_event_manager, customize_disp_event_manager);
    av_material_set_ambient_color(0.25f, 0.25f, 0.25f);
    OSReport("Start Customize : %d\n", game_total_frame_count);
    mode_next_submode = SMD_CUST_MENU;
    customize_state.flags |= CUSTOMIZE_STARTS;
    rel_loader_mode_main = customize_mode_main;
    rel_loader_mode_draw = customize_mode_draw;
    rel_loader_submode_init = customize_submode_init;
    customize_car_models = alloc_from_heap(__OSCurrHeap, 41 * sizeof(Car), "customize.c", VERSION_SELECT(0x3ED, 0x414, 0x3D4));
    for (i = 0; i < 0x29; i++) {
        memset(&customize_car_models[i], 0, sizeof(Car));
        customize_car_models[i].archive_id = -1;
    }
    mem_util_set(customize_garage_car_models, 0, sizeof(customize_garage_car_models));
    customize_garage_car_models[0].archive_id = -1;
    customize_garage_car_models[1].archive_id = -1;
    customize_garage_car_models[2].archive_id = -1;
    customize_garage_car_models[3].archive_id = -1;
    mem_util_set(customize_garage_part_models, 0, sizeof(customize_garage_part_models));
    emblem_maker_setup(customize_emblem_canvases, customize_calc_event_manager, customize_disp_event_manager);
    emb_paste_set_event_managers(customize_calc_event_manager, customize_disp_event_manager);
    for (j = 0; j < sizeof(customize_render_views) / sizeof(customize_render_views[0]); j++) {
        render_view_init(&customize_render_views[j], screen_get_fb_width(), screen_get_xfb_height());
        render_view_alloc_image(&customize_render_views[j]);
    }
    bitmap_load(IMAGE_GROUP_SEL);
    bitmap_load(IMAGE_GROUP_SELFA);
    bitmap_load(IMAGE_GROUP_GAR);
    scene_models_load(SCENE_MODELS_SEL);
    scene_models_load(SCENE_MODELS_CUSTOM);
    customize_light_buffer = alloc_from_heap(__OSCurrHeap, light_calc_buf_size(0x20, 0x20, 0x40), "customize.c", VERSION_SELECT(0x40F, 0x436, 0x3F6));
    light_init_buf(customize_light_buffer);
    event_set_manager(customize_disp_event_manager);
    event_set("LightMain", LightMain, customize_light_buffer, 2);
    {
        Vec3 pos;
        Vec3 target;
        target = camera_start_target;
        pos = camera_start_pos;
        customize_init_camera(&pos, &target);
    }
    customize_state.controller = 0;
    customize_state.garage_slot = 0;
    customize_state.language = main_language;
    count = game_progress.tickets;
    customize_shown_tickets = MIN(99999, count);
    preload_archives();
}

/* ==== customize_mode_main ==== */

void customize_mode_main(void) {
    customize_main_noop();
    customize_update_anim();

    if (mode_current_submode == SMD_CUST_MENU) {
        if (PAD_BIT(pad_buttons[0].pressed.buttons, PAD_B)) {
            fade_begin(SCREEN_FADE_OUT, 0xf, customize_disp_event_manager);
            system_cursor.countdown = 0x10;
            sound_se_play(SE_MENU_CANCEL);
            sound_fade_flags |= SOUND_FADE_BGM_OUT | SOUND_FADE_EFFECTS_OUT;
        }

        if (system_cursor.countdown > 0) {
            if (--system_cursor.countdown == 0) {
                mode_next = MD_SEL;
            }
        }
    }
}

/* ==== customize_mode_draw ==== */

void customize_mode_draw(void) {
    event_set_manager(customize_calc_event_manager);
    event_exec();
    timer_set_main_events_done();
    free_camera_update();
    event_set_manager(customize_disp_event_manager);
    event_exec();
}

/* ==== _epilog ==== */

void _epilog(void) {
    u16 i;

    screen_fade_set_alpha(0.0f);
    timer_clear_unread_flag();
    event_set_manager(customize_calc_event_manager);
    event_exit();
    event_set_manager(customize_disp_event_manager);
    event_exit();
    camera_manager_destroy();
    alloc_free_to_heap(__OSCurrHeap, customize_light_buffer, "customize.c", VERSION_SELECT(0x45E, 0x483, 0x442));
    customize_light_buffer = 0;
    alloc_free_to_heap(__OSCurrHeap, customize_calc_event_manager, "customize.c", VERSION_SELECT(0x461, 0x486, 0x445));
    alloc_free_to_heap(__OSCurrHeap, customize_disp_event_manager, "customize.c", VERSION_SELECT(0x462, 0x487, 0x446));
    OSReport("End   Customize : %d\n", game_total_frame_count);
    alloc_free_to_heap(__OSCurrHeap, customize_car_models, "customize.c", VERSION_SELECT(0x465, 0x48A, 0x449));
    customize_car_models = 0;
    for (i = 0; i < 4; i++) {
        render_view_free_image(&customize_render_views[i]);
    }
    bitmap_free(IMAGE_GROUP_SEL);
    bitmap_free(IMAGE_GROUP_GAR);
    scene_models_free(SCENE_MODELS_SEL);
    scene_models_free(SCENE_MODELS_CUSTOM);
    mem_util_set(&customize_garage, 0, sizeof(customize_garage));
    emb_paste_clear_event_managers();
    emblem_maker_clear_event_managers();
    system_cursor.selected = 0;
    objput_set_add_color(0.0f, 0.0f, 0.0f, 0.0f);
    sound_scene_end();
    load_unlock_file("vehicle/vehicle_sel.arc.lz");
    load_unlock_file("vehicle_parts/parts_all.arc.lz");
}

/* what the next confirm dialog calls, with the current garage slot */
static void customize_set_after_save(CustomizeAfterSaveFn callback) {
    customize_after_save = callback;
    customize_after_save_slot = &customize_state.garage_slot;
}

/* ==== customize_mark_garage_slot_stock ==== */
s32 customize_mark_garage_slot_stock(s16 *index) {
    u32 *flags = &customize_garage[*index].flags;

    *flags |= MACHINE_IN_USE;
    *flags &= ~MACHINE_FROM_PARTS;
    return 0;
}

s32 customize_mark_garage_slot_custom(s16 *index) {
    u32 *flags = &customize_garage[*index].flags;

    *flags |= MACHINE_IN_USE;
    *flags |= MACHINE_FROM_PARTS;
    return 0;
}

s32 customize_mark_garage_slot_empty(s16 *index) {
    u32 *flags = &customize_garage[*index].flags;

    *flags &= ~MACHINE_FROM_PARTS;
    *flags &= ~MACHINE_IN_USE;
    return 0;
}

NamedSubmodeEntry customize_submodes[21] = {
    {"SMD_CUST_TOP", mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit},
    {"SMD_CUST_MENU", customize_menu_init, customize_menu_main, customize_menu_exit},
    {"SMD_CUST_MEMCARD_SAVE", customize_memcard_save_init, customize_memcard_save_main, customize_memcard_save_exit},
    {"SMD_CUST_MEMCARD_LOAD", customize_memcard_load_init, customize_memcard_load_main, customize_memcard_load_exit},
    {"SMD_CUST_GARAGE", customize_garage_init, customize_garage_main, customize_garage_exit},
    {"SMD_CUST_FZCAR_SEL", customize_fzcar_sel_init, customize_fzcar_sel_main, customize_fzcar_sel_exit},
    {"SMD_CUST_GARAGE_MENU", customize_garage_menu_init, customize_garage_menu_main, customize_garage_menu_exit},
    {"SMD_CUST_EMB_TOPMENU", customize_emb_topmenu_init, customize_emb_topmenu_main, customize_emb_topmenu_exit},
    {"SMD_CUST_EMB_MENU", customize_emb_menu_init, customize_emb_menu_main, customize_emb_menu_exit},
    {"SMD_CUST_EMB_MAKER", emblem_maker_init, emblem_maker_main, emblem_maker_exit},
    {"SMD_CUST_EMB_PRO", customize_emb_pro_init, customize_emb_pro_main, customize_emb_pro_exit},
    {"SMD_CUST_EMB_MEM", customize_emb_mem_init, customize_emb_mem_main, customize_emb_mem_exit},
    {"SMD_CUST_SHOP_MENU", customize_shop_menu_init, customize_shop_menu_main, customize_shop_menu_exit},
    {"SMD_CUST_PASTE", emb_paste_init, emb_paste_main, emb_paste_exit},
    {"SMD_CUST_MACHINE_NAME", customize_machine_name_init, customize_machine_name_main, customize_machine_name_exit},
    {"SMD_CUST_PILOT_SEL", customize_pilot_sel_init, customize_pilot_sel_main, customize_remove_disp_event},
    {"SMD_CUST_PARTS_CUST", customize_parts_cust_init, customize_parts_cust_main, customize_parts_cust_exit},
    {"SMD_CUST_COLCH_MENU", customize_colch_menu_init, customize_colch_menu_main, customize_colch_menu_exit},
    {"SMD_CUST_CAR_SHOP_MENU", customize_car_shop_menu_init, customize_car_shop_menu_main, customize_car_shop_menu_exit},
    {"SMD_CUST_SHOP_TOP", customize_shop_top_init, customize_shop_top_main, customize_shop_top_exit},
    {"SMD_CUST_ITEM_SHOP", customize_item_shop_init, customize_item_shop_main, customize_item_shop_exit},
};

/* ==== customize_submode_init ==== */

void customize_submode_init(void) {
    NamedSubmodeEntry *scene;
    s16 index;

    scene = customize_submodes;
    index = mode_current_submode;
    scene += index - SMD_CUST_TOP;
    rel_loader_submode_main = scene->main;
    rel_loader_submode_exit = scene->exit;
    scene->init();
}

/* ==== customize_str_replace ==== */

void customize_str_replace(char *destination, const char *text, const char *search, const char *replacement) {
    char buffer[0x400];
    char *match;
    unsigned int search_length;
    unsigned int prefix_length;

    strcpy(buffer, text);
    match = strstr(buffer, search);
    if (match == 0) {
        strcpy(destination, buffer);
    } else {
        search_length = strlen(search);
        if (match != buffer) {
            prefix_length = (unsigned int)(match - buffer);
            strncpy(destination, buffer, prefix_length);
            destination[prefix_length] = 0;
        } else {
            destination[0] = 0;
        }
        strcat(destination, replacement);
        strcat(destination, match + search_length);
    }
}

/* the white dialog panel; small enough that -inline auto also emits it out of line (mwld strips that copy) */
static void customize_draw_white_window(void) {
    GXColor color = {255, 255, 255, 255};
    sprite_draw_window(&color, 320.0f, 240.0f, VERSION_SELECT(500.0f, 600.0f, 500.0f), VERSION_SELECT(300.0f, 350.0f, 300.0f), 0.1f);
}

/* ==== customize_draw_card_message ==== */

void customize_draw_card_message(const char *text) {
    GXColor color = {255, 255, 255, 255};
    char buffer[0x400];

    font_set_furigana_markup(1);
    font_set_furigana_offset_y(1.5f);
    font_reset();
    font_set_spacing(-1.0f, 8.0f);
#if VERSION != VERSION_JPN
    if (main_language != LANGUAGE_JAPANESE) {
        font_enable_flags(FONT_PROPORTIONAL);
        font_set_space_scale(0.5f);
        font_set_spacing(-1.0f, 4.0f);
    }
#endif
    customize_str_replace(buffer, text, "SLOT", customize_card_slot_names[save_slot][main_language]);
    customize_str_replace(buffer, buffer, "SLOT", customize_card_slot_names[save_slot][main_language]);
    customize_str_replace(buffer, buffer, "SLOT", customize_card_slot_names[save_slot][main_language]);
    if (text == customize_no_space_texts[main_language]) {
        sprite_draw_text_in_frame(&color, 320.0f, 150.0f, 0.09f, 30.0f, 0.55f, buffer);
    } else {
        sprite_draw_text_in_frame(&color, 320.0f, 150.0f, 0.09f, 30.0f, 0.75f, buffer);
    }
    font_set_furigana_markup(0);
    font_set_furigana_offset_y(0.0f);
}

/* centres the message text on line y */
static void message_position(s32 y) {
    font_set_pos(320.0f, y);
}

/* ==== customize_draw_yes_no ==== */

CUSTOMIZE_LOCAL void customize_draw_yes_no(u8 *choice) {
    GXColor from = {0xA0, 0x50, 0x50, 0x00};
    GXColor to = {0xA0, 0xA0, 0xA0, 0x00};
    GXColor color;

    color = color_pulse(from, to, 1.0f);
    font_reset();
    font_set_scale(0.75f, 0.75f);
#if VERSION == VERSION_JPN
    font_set_z(0.09f);
#endif
    font_set_align(TEXT_CENTER | TEXT_MIDDLE);
#if VERSION != VERSION_JPN
    if (main_language != LANGUAGE_JAPANESE) {
        font_enable_flags(FONT_PROPORTIONAL);
        font_set_space_scale(0.5f);
        font_set_spacing(-1.0f, 4.0f);
    }
#endif
    font_set_pos(288.0f, CUSTOMIZE_CONFIRM_Y);
    font_set_align(TEXT_RIGHT | TEXT_MIDDLE);
    if (*choice == 0) {
        font_begin_highlight_bounds();
        font_set_color((GXColor){0xFF, 0xFF, 0xFF, 0x00});
        CUSTOMIZE_CONFIRM_SCALE
        font_printf("%s", customize_yes_texts[main_language]);
        font_draw_highlight(color, 0.09f, 10.0f);
    } else {
        font_set_color((GXColor){0x70, 0x70, 0x70, 0x00});
        font_set_add_color((GXColor){0x00, 0x00, 0x00, 0x00});
        CUSTOMIZE_CONFIRM_SCALE
        font_printf("%s", customize_yes_texts[main_language]);
    }
    font_set_pos(352.0f, CUSTOMIZE_CONFIRM_Y);
    font_set_align(TEXT_LEFT | TEXT_MIDDLE);
    if (*choice == 0) {
        font_set_color((GXColor){0x70, 0x70, 0x70, 0x00});
        font_set_add_color((GXColor){0x00, 0x00, 0x00, 0x00});
        CUSTOMIZE_CONFIRM_SCALE
        font_printf("%s", customize_no_texts[main_language]);
    } else {
        font_begin_highlight_bounds();
        font_set_color((GXColor){0xFF, 0xFF, 0xFF, 0x00});
        CUSTOMIZE_CONFIRM_SCALE
        font_printf("%s", customize_no_texts[main_language]);
        font_draw_highlight(color, 0.09f, 10.0f);
    }
}

#if VERSION != VERSION_JPN
/* ==== customize_draw_card_slot_choice ==== */

CUSTOMIZE_LOCAL void customize_draw_card_slot_choice(u8 *choice) {
    GXColor from = {0xA0, 0x50, 0x50, 0x00};
    GXColor to = {0xA0, 0xA0, 0xA0, 0x00};
    GXColor color;

    color = color_pulse(from, to, 1.0f);
    font_reset();
    font_set_scale(0.75f, 0.75f);
    font_set_z(0.09f);
    font_set_align(TEXT_CENTER | TEXT_MIDDLE);
#if VERSION != VERSION_JPN
    if (main_language != LANGUAGE_JAPANESE) {
        font_enable_flags(FONT_PROPORTIONAL);
        font_set_space_scale(0.5f);
        font_set_spacing(-1.0f, 4.0f);
    }
#endif
    font_set_pos(288.0f, 300.0f);
    font_set_align(TEXT_RIGHT | TEXT_MIDDLE);
    if (*choice == 0) {
        font_begin_highlight_bounds();
        font_set_color((GXColor){0xFF, 0xFF, 0xFF, 0x00});
        font_printf("%s", customize_card_slot_names[0][main_language]);
        font_draw_highlight(color, 0.09f, 10.0f);
    } else {
        font_set_color((GXColor){0x70, 0x70, 0x70, 0x00});
        font_set_add_color((GXColor){0x00, 0x00, 0x00, 0x00});
        font_printf("%s", customize_card_slot_names[0][main_language]);
    }
    font_set_pos(352.0f, 300.0f);
    font_set_align(TEXT_LEFT | TEXT_MIDDLE);
    if (*choice == 0) {
        font_set_color((GXColor){0x70, 0x70, 0x70, 0x00});
        font_set_add_color((GXColor){0x00, 0x00, 0x00, 0x00});
        font_printf("%s", customize_card_slot_names[1][main_language]);
    } else {
        font_begin_highlight_bounds();
        font_set_color((GXColor){0xFF, 0xFF, 0xFF, 0x00});
        font_printf("%s", customize_card_slot_names[1][main_language]);
        font_draw_highlight(color, 0.09f, 10.0f);
    }
}

#endif
/* ==== customize_draw_dialog_panel ==== */

void customize_draw_dialog_panel(void) {
    customize_draw_white_window();
}

/* ==== customize_draw_dialog_text ==== */

void customize_draw_dialog_text(s32 y, const char *text) {
    char scratch[0x400];

    font_set_furigana_markup(1);
    font_set_furigana_offset_y(1.5f);
    font_reset();
    font_set_scale(0.75f, 0.75f);
    font_set_z(0.09f);
    font_set_align(TEXT_CENTER | TEXT_MIDDLE);
    message_position(y);
    font_set_spacing(-1.0f, 8.0f);

#if VERSION != VERSION_JPN
    if (main_language != LANGUAGE_JAPANESE) {
        font_enable_flags(FONT_PROPORTIONAL);
        font_set_space_scale(0.5f);
        font_set_spacing(-1.0f, 4.0f);
    }
#endif

    customize_str_replace(scratch, text, "SLOT",
             customize_card_slot_names[save_slot][main_language]);
    customize_str_replace(scratch, scratch, "SLOT",
             customize_card_slot_names[save_slot][main_language]);
    customize_str_replace(scratch, scratch, "SLOT",
             customize_card_slot_names[save_slot][main_language]);
    font_print(scratch);
    font_set_furigana_markup(0);
    font_set_furigana_offset_y(0.0f);
}

/* ==== customize_draw_dialog_yes_no ==== */

void customize_draw_dialog_yes_no(u8 *choice) {
    customize_draw_yes_no(choice);
}

#if VERSION == VERSION_JPN
/* The Japanese release compiles this helper after customize_draw_dialog_yes_no: its retail literal pool follows the one customize_draw_yes_no shares with its callers. */
/* ==== customize_draw_card_slot_choice ==== */

CUSTOMIZE_LOCAL void customize_draw_card_slot_choice(u8 *choice) {
    GXColor from = {0xA0, 0x50, 0x50, 0x00};
    GXColor to = {0xA0, 0xA0, 0xA0, 0x00};
    GXColor color;

    color = color_pulse(from, to, 1.0f);
    font_reset();
    font_set_scale(0.75f, 0.75f);
    font_set_z(0.09f);
    font_set_align(TEXT_CENTER | TEXT_MIDDLE);
#if VERSION != VERSION_JPN
    if (main_language != LANGUAGE_JAPANESE) {
        font_enable_flags(FONT_PROPORTIONAL);
        font_set_space_scale(0.5f);
        font_set_spacing(-1.0f, 4.0f);
    }
#endif
    font_set_pos(288.0f, 300.0f);
    font_set_align(TEXT_RIGHT | TEXT_MIDDLE);
    if (*choice == 0) {
        font_begin_highlight_bounds();
        font_set_color((GXColor){0xFF, 0xFF, 0xFF, 0x00});
        font_printf("%s", customize_card_slot_names[0][main_language]);
        font_draw_highlight(color, 0.09f, 10.0f);
    } else {
        font_set_color((GXColor){0x70, 0x70, 0x70, 0x00});
        font_set_add_color((GXColor){0x00, 0x00, 0x00, 0x00});
        font_printf("%s", customize_card_slot_names[0][main_language]);
    }
    font_set_pos(352.0f, 300.0f);
    font_set_align(TEXT_LEFT | TEXT_MIDDLE);
    if (*choice == 0) {
        font_set_color((GXColor){0x70, 0x70, 0x70, 0x00});
        font_set_add_color((GXColor){0x00, 0x00, 0x00, 0x00});
        font_printf("%s", customize_card_slot_names[1][main_language]);
    } else {
        font_begin_highlight_bounds();
        font_set_color((GXColor){0xFF, 0xFF, 0xFF, 0x00});
        font_printf("%s", customize_card_slot_names[1][main_language]);
        font_draw_highlight(color, 0.09f, 10.0f);
    }
}

#endif
/* ==== customize_memcard_load_init ==== */

void customize_memcard_load_init(void) {
    fade_begin(SCREEN_FADE_IN, 0xf, customize_disp_event_manager);
    custom_memcard_init(customize_calc_event_manager, customize_disp_event_manager);
    event_set_manager(customize_disp_event_manager);
    customize_memcard_disp_event[0] = event_set("CustomizeMemcardDisp", CustomizeMemcardDisp, 0, 8);
    bitmap_load(IMAGE_GROUP_CUS);
    bitmap_load(IMAGE_GROUP_SELGF);
    save_state = GARAGE_CARD_BEGIN;
    save_previous_state = 0xff;
    save_frame = 0;
    sound_bgm_play_new(sound_streams->bgm, 8);
    save_attempts = 0;
}

/* ==== customize_memcard_load_main ==== */

static inline void customize_draw_card_dialog_text(const char *text, f32 y) {
    char buffer[1024];
    font_set_furigana_markup(1);
    font_set_furigana_offset_y(1.5f);
    font_reset();
    font_set_scale(0.75f, 0.75f);
    font_set_z(0.09f);
    font_set_align(TEXT_CENTER | TEXT_MIDDLE);
    font_set_pos(320.0f, y);
    font_set_spacing(-1.0f, 8.0f);
#if VERSION != VERSION_JPN
    if (main_language != LANGUAGE_JAPANESE) {
        font_enable_flags(FONT_PROPORTIONAL);
        font_set_space_scale(0.5f);
        font_set_spacing(-1.0f, 4.0f);
    }
#endif
    customize_str_replace(buffer, text, "SLOT", customize_card_slot_names[save_slot][main_language]);
    customize_str_replace(buffer, buffer, "SLOT", customize_card_slot_names[save_slot][main_language]);
    customize_str_replace(buffer, buffer, "SLOT", customize_card_slot_names[save_slot][main_language]);
    font_print(buffer);
    font_set_furigana_markup(0);
    font_set_furigana_offset_y(0.0f);
}
static inline void customize_move_choice(s32 controller, u8 *choice) {
    if (PAD_BIT(pad_buttons[controller].repeat.buttons, PAD_LEFT) || PAD_BIT(pad_buttons[controller].repeat.analog, PAD_STICK_LEFT)) {
        *choice = 0;
        sound_se_play(SE_DIALOG_MOVE);
    }
    if (PAD_BIT(pad_buttons[controller].repeat.buttons, PAD_RIGHT) || PAD_BIT(pad_buttons[controller].repeat.analog, PAD_STICK_RIGHT)) {
        *choice = 1;
        sound_se_play(SE_DIALOG_MOVE);
    }
}
static inline void customize_choose_card_state(s32 save_result, int allow_missing) {
    if (save_result == CARD_RESULT_BROKEN || save_result == CARD_RESULT_ENCODING) {
        if (save_attempts > 1) save_state = GARAGE_CARD_DAMAGED;
        else save_state = GARAGE_CARD_LOAD;
    } else if (save_result == 0 || (allow_missing && save_result == CARD_RESULT_NOCARD)) {
        save_state = GARAGE_CARD_READ_SPACE;
    } else if (save_result == CARD_RESULT_WRONGDEVICE) {
        save_state = GARAGE_CARD_UNSUPPORTED;
    } else {
        save_state = GARAGE_CARD_DAMAGED;
    }
}
void customize_memcard_load_main(void) {
#if VERSION == VERSION_JPN
    s32 save_result;
#endif
    f32 progress, remaining, size;
    s32 controller = customize_state.controller;
    char message[1024];

    if (memcard_get_busy_slots()) return;
    {
        s32 frame = save_frame + 1;
        u8 state = save_state;
        save_frame = frame;
        if (state != save_previous_state) {
            save_previous_state = state;
            save_frame = 0;
        }
    }
    if (save_frame < 10) {
        progress = save_frame / 10.0f;
        remaining = 1.0f - progress;
        size = 320.0f * remaining;
        size *= remaining;
        sprite_set_offset((s32)size, 0);
        sprite_set_alpha_scale(progress * progress);
    } else {
        sprite_set_offset(0, 0);
        sprite_set_alpha_scale(1.0f);
    }
    switch (save_state) {
    case GARAGE_CARD_BEGIN:
        save_error = 0;
        save_free_blocks = 0;
        save_free_files = 0;
        save_slot = 0;
        save_state = GARAGE_CARD_SELECT_SLOT;
        mem_util_set(&customize_garage, 0, sizeof(customize_garage));
        save_attempts++;
        break;
    case GARAGE_CARD_SELECT_SLOT:
        if (memcard_is_card_available(0) && memcard_is_card_available(1)) {
            if (save_frame == 0) sound_se_play(SE_WINDOW_OPEN);
            customize_draw_white_window();
            customize_draw_card_dialog_text(customize_select_slot_texts[main_language], 220.0f);
            customize_draw_card_slot_choice(&save_slot);
            customize_move_choice(controller, &save_slot);
            if (PAD_BIT(pad_buttons[controller].pressed.buttons, PAD_A)) {
                sound_se_play(SE_DIALOG_DECIDE);
                save_result = memcard_mount_and_check(save_slot);
                memcard_unmount(save_slot);
                customize_choose_card_state(save_result, 1);
            }
#if VERSION != VERSION_JPN
            else if (PAD_BIT(pad_buttons[controller].pressed.buttons, PAD_B)) {
                mode_next_submode = SMD_CUST_MENU;
            }
#endif
        } else if (memcard_is_card_available(0)) {
            save_slot = 0;
            save_result = memcard_mount_and_check(0);
            memcard_unmount(save_slot);
            customize_choose_card_state(save_result, 0);
        } else if (memcard_is_card_available(1)) {
            save_slot = 1;
            save_result = memcard_mount_and_check(1);
            memcard_unmount(save_slot);
            customize_choose_card_state(save_result, 0);
        } else {
            save_state = GARAGE_CARD_NO_CARD;
        }
        break;
    case GARAGE_CARD_READ_SPACE:
        save_state = GARAGE_CARD_CHECK_SPACE;
        break;
    case GARAGE_CARD_CHECK_SPACE:
        if (!memcard_is_card_available(save_slot)) {
            save_state = GARAGE_CARD_NO_CARD;
        } else if (!memcard_get_probe_result(save_slot)) {
            memcard_read_space_info(save_slot);
            memcard_get_space_info(MEMCARD_FILE_GARAGE, &save_error, &save_free_blocks, &save_free_files);
            if (save_error) save_state = GARAGE_CARD_LOAD;
            else if (save_free_blocks >= 18 && save_free_files > 0) save_state = GARAGE_CARD_ASK_CREATE;
            else save_state = GARAGE_CARD_NO_SPACE;
        } else {
            save_state = GARAGE_CARD_NO_CARD;
        }
        break;
    case GARAGE_CARD_DAMAGED:
        if (!memcard_get_busy_slots()) {
            save_attempts = 0;
            save_choice = 1;
            save_state = GARAGE_CARD_DAMAGED_MESSAGE;
        }
        break;
    case GARAGE_CARD_DAMAGED_MESSAGE:
        if (!memcard_get_busy_slots()) {
            if (save_frame == 0) sound_se_play(SE_WINDOW_OPEN);
            customize_draw_white_window();
#if VERSION != VERSION_JPN
            if (save_result == CARD_RESULT_ENCODING || save_result == CARD_RESULT_BROKEN)
                customize_draw_card_message(customize_card_corrupted_texts[main_language]);
            else
#endif
                customize_draw_card_message(customize_card_damaged_texts[main_language]);
            customize_draw_card_dialog_text(customize_cannot_save_texts[main_language], 240.0f);
            customize_draw_yes_no(&save_choice);
            customize_move_choice(controller, &save_choice);
            if (PAD_BIT(pad_buttons[controller].pressed.buttons, PAD_A)) {
                if (save_choice == 0) {
                    sound_se_play(SE_DIALOG_DECIDE);
                    save_timer = 120;
                    save_state = GARAGE_CARD_WITHOUT_CARD_MESSAGE;
                } else {
                    sound_se_play(SE_DIALOG_CANCEL);
                    save_state = GARAGE_CARD_RETRY;
                }
            }
        }
        break;
    case GARAGE_CARD_UNSUPPORTED:
        if (!memcard_get_busy_slots()) {
            save_choice = 1;
            save_state = GARAGE_CARD_UNSUPPORTED_MESSAGE;
        }
        break;
    case GARAGE_CARD_UNSUPPORTED_MESSAGE:
        if (!memcard_get_busy_slots()) {
            if (save_frame == 0) sound_se_play(SE_WINDOW_OPEN);
            customize_draw_white_window();
            customize_draw_card_message(customize_device_unsupported_texts[main_language]);
#if VERSION == VERSION_JPN
            customize_draw_card_dialog_text(customize_cannot_save_texts[main_language], 240.0f);
            customize_draw_yes_no(&save_choice);
            customize_move_choice(controller, &save_choice);
            if (PAD_BIT(pad_buttons[controller].pressed.buttons, PAD_A)) {
                if (save_choice == 0) {
                    sound_se_play(SE_DIALOG_DECIDE);
                    save_timer = 120;
                    save_state = GARAGE_CARD_WITHOUT_CARD_MESSAGE;
                } else {
                    sound_se_play(SE_DIALOG_CANCEL);
                    save_state = GARAGE_CARD_RETRY;
                }
            }
#else
            customize_draw_card_dialog_text(customize_continue_or_retry_texts[main_language], 280.0f);
            if (PAD_BIT(pad_buttons[0].pressed.buttons, PAD_A)) {
                sound_se_play(SE_DIALOG_DECIDE);
                save_timer = 120;
                save_state = GARAGE_CARD_WITHOUT_CARD_MESSAGE;
            } else if (PAD_BIT(pad_buttons[0].pressed.buttons, PAD_Y)) {
                sound_se_play(SE_DIALOG_CANCEL);
                save_state = GARAGE_CARD_RETRY;
            }
#endif
        }
        break;
    case GARAGE_CARD_NO_CARD:
        if (!memcard_get_busy_slots()) {
            save_timer = 120;
            save_state = GARAGE_CARD_NO_CARD_MESSAGE;
        }
        break;
    case GARAGE_CARD_NO_CARD_MESSAGE:
        if (!memcard_get_busy_slots()) {
            if (save_frame == 0) sound_se_play(SE_WINDOW_OPEN);
            customize_draw_white_window();
            customize_draw_card_dialog_text(customize_no_card_texts[main_language], 240.0f);
            if (save_timer-- < 0) {
                save_slot = 2;
                mode_next_submode = SMD_CUST_GARAGE;
            }
        }
        break;
    case GARAGE_CARD_CHECK_FILE:
        if (!memcard_get_busy_slots()) save_state = GARAGE_CARD_CHOOSE_FILE_ACTION;
        break;
    case GARAGE_CARD_CHOOSE_FILE_ACTION:
        if (!memcard_get_busy_slots()) {
            if (save_error) save_state = GARAGE_CARD_LOAD;
            else save_state = GARAGE_CARD_NO_FILE;
        }
        break;
    case GARAGE_CARD_LOAD:
        if (!memcard_get_busy_slots()) {
            custom_memcard_request_load(&customize_garage, save_slot);
            save_state = GARAGE_CARD_WAIT_LOAD;
        }
        break;
    case GARAGE_CARD_WAIT_LOAD:
        if (!memcard_get_busy_slots()) {
            save_result = memcard_get_result();
            if (save_result != 0) {
                mem_util_set(&customize_garage, 0, sizeof(customize_garage));
                save_state = GARAGE_CARD_BEGIN;
            } else {
                save_state = GARAGE_CARD_LOADED;
            }
        }
        break;
    case GARAGE_CARD_LOADED:
        mode_next_submode = SMD_CUST_GARAGE;
        break;
    case GARAGE_CARD_NO_FILE:
        if (!memcard_get_busy_slots()) save_state = GARAGE_CARD_CHOOSE_CREATE;
        break;
    case GARAGE_CARD_CHOOSE_CREATE:
        if (!memcard_get_busy_slots()) {
            if (save_free_blocks >= 18 && save_free_files > 0) save_state = GARAGE_CARD_ASK_CREATE;
            else save_state = GARAGE_CARD_NO_SPACE;
        }
        break;
    case GARAGE_CARD_ASK_CREATE:
        if (!memcard_get_busy_slots()) {
            save_choice = 0;
            save_state = GARAGE_CARD_ASK_CREATE_MESSAGE;
        }
        break;
    case GARAGE_CARD_ASK_CREATE_MESSAGE:
        if (!memcard_get_busy_slots()) {
            if (!memcard_is_card_inserted(save_slot)) {
                save_state = GARAGE_CARD_RETRY;
                break;
            }
            if (save_frame == 0) sound_se_play(SE_WINDOW_OPEN);
            customize_draw_white_window();
            sprintf(message, customize_free_blocks_texts[main_language], save_free_blocks);
            customize_draw_card_message(message);
            customize_draw_card_dialog_text(customize_create_garage_data_texts[main_language], 240.0f);
            customize_draw_yes_no(&save_choice);
            customize_move_choice(controller, &save_choice);
            if (PAD_BIT(pad_buttons[controller].pressed.buttons, PAD_A)) {
                if (save_choice == 0) {
                    sound_se_play(SE_DIALOG_DECIDE);
                    save_timer = 120;
                    save_state = GARAGE_CARD_CREATE;
                } else {
                    sound_se_play(SE_DIALOG_CANCEL);
                    save_state = GARAGE_CARD_NOT_CREATED;
                }
            }
        }
        break;
    case GARAGE_CARD_CREATE:
        if (!memcard_get_busy_slots()) {
            custom_memcard_request_save(&customize_garage, save_slot);
            save_state = GARAGE_CARD_WAIT_CREATE;
        }
        break;
    case GARAGE_CARD_WAIT_CREATE:
        if (!memcard_get_busy_slots()) {
            if (memcard_get_result() == 0) mode_next_submode = SMD_CUST_GARAGE;
            else save_state = GARAGE_CARD_BEGIN;
        }
        break;
    case GARAGE_CARD_NOT_CREATED:
        if (!memcard_get_busy_slots()) {
            save_timer = 120;
            save_state = GARAGE_CARD_NOT_CREATED_MESSAGE;
        }
        break;
    case GARAGE_CARD_NOT_CREATED_MESSAGE:
        if (!memcard_get_busy_slots()) {
            if (save_frame == 0) sound_se_play(SE_WINDOW_OPEN);
            customize_draw_white_window();
            customize_draw_card_dialog_text(customize_not_created_texts[main_language], 240.0f);
            if (save_timer-- < 0) mode_next_submode = SMD_CUST_GARAGE;
        }
        break;
    case GARAGE_CARD_NO_SPACE:
        if (!memcard_get_busy_slots()) {
            save_choice = 1;
            save_state = GARAGE_CARD_NO_SPACE_MESSAGE;
        }
        break;
    case GARAGE_CARD_NO_SPACE_MESSAGE:
        if (!memcard_get_busy_slots()) {
            if (save_frame == 0) sound_se_play(SE_WINDOW_OPEN);
            customize_draw_white_window();
            customize_draw_card_message(customize_no_space_texts[main_language]);
            customize_draw_card_dialog_text(customize_cannot_save_texts[main_language], 240.0f);
            customize_draw_yes_no(&save_choice);
            customize_move_choice(controller, &save_choice);
            if (PAD_BIT(pad_buttons[controller].pressed.buttons, PAD_A)) {
                if (save_choice == 0) {
                    sound_se_play(SE_DIALOG_DECIDE);
                    save_timer = 120;
                    save_state = GARAGE_CARD_WITHOUT_CARD_MESSAGE;
                } else {
                    sound_se_play(SE_DIALOG_CANCEL);
                    save_state = GARAGE_CARD_RETRY;
                }
            }
        }
        break;
    case GARAGE_CARD_WITHOUT_CARD_MESSAGE:
        if (!memcard_get_busy_slots()) {
            if (save_frame == 0) sound_se_play(SE_WINDOW_OPEN);
            customize_draw_white_window();
            customize_draw_card_dialog_text(customize_not_created_texts[main_language], 240.0f);
            if (save_timer-- < 0) {
                save_slot = 2;
                mode_next_submode = SMD_CUST_GARAGE;
            }
        }
        break;
    case GARAGE_CARD_RETRY:
        if (!memcard_get_busy_slots()) save_state = GARAGE_CARD_RETRY_MESSAGE;
        break;
    case GARAGE_CARD_RETRY_MESSAGE:
        if (!memcard_get_busy_slots()) {
            if (save_frame == 0) sound_se_play(SE_WINDOW_OPEN);
            customize_draw_white_window();
            customize_draw_card_message(customize_insert_card_texts[main_language]);
            customize_draw_card_dialog_text(customize_press_a_when_ready_texts[main_language], 260.0f);
            if (PAD_BIT(pad_buttons[controller].pressed.buttons, PAD_A)) {
                sound_se_play(SE_DIALOG_DECIDE);
                save_state = GARAGE_CARD_BEGIN;
            } else if (PAD_BIT(pad_buttons[controller].pressed.buttons, PAD_B)) {
                save_timer = 120;
                sound_se_play(SE_DIALOG_CANCEL);
                save_state = GARAGE_CARD_CANCELLED_MESSAGE;
            }
        }
        break;
    case GARAGE_CARD_CANCELLED_MESSAGE:
        if (save_frame == 0) sound_se_play(SE_WINDOW_OPEN);
        customize_draw_white_window();
        customize_draw_card_dialog_text(customize_cancel_card_ops_texts[main_language], 240.0f);
        if (save_timer-- < 0) save_state = GARAGE_CARD_NOT_LOADED_MESSAGE;
        break;
    case GARAGE_CARD_NOT_LOADED_MESSAGE:
        if (!memcard_get_busy_slots()) {
            if (save_frame == 0) sound_se_play(SE_WINDOW_OPEN);
            customize_draw_white_window();
            customize_draw_card_dialog_text(customize_not_loaded_texts[main_language], 210.0f);
            customize_draw_card_dialog_text(customize_press_a_texts[main_language], 320.0f);
            if (PAD_BIT(pad_buttons[controller].pressed.buttons, PAD_A)) {
                sound_se_play(SE_DIALOG_DECIDE);
                save_slot = 2;
                mode_next_submode = SMD_CUST_GARAGE;
            }
        }
        break;
    }
    sprite_set_offset(0, 0);
    sprite_set_alpha_scale(1.0f);
}

/* ==== customize_memcard_load_exit ==== */

void customize_memcard_load_exit(void) {
    custom_memcard_exit();
    if ((s32)customize_memcard_disp_event[0] != -1) {
        event_set_manager(customize_disp_event_manager);
        event_remove(customize_memcard_disp_event[0]);
        customize_memcard_disp_event[0] = -1;
    }
    if (customize_state.flags & CUSTOMIZE_STARTS) {
        bitmap_load(IMAGE_GROUP_CUS);
        bitmap_load(IMAGE_GROUP_SELGF);
    }
    customize_state.flags &= ~(CUSTOMIZE_KEEPS_SHOP | CUSTOMIZE_KEEPS_GARAGE | CUSTOMIZE_KEEPS_PASTE | CUSTOMIZE_KEEPS_FZCAR_SEL | CUSTOMIZE_KEEPS_COLCH_MENU | CUSTOMIZE_KEEPS_PARTS_CUST | CUSTOMIZE_STARTS);
}

/* ==== customize_exit_kept_submode ==== */

void customize_exit_kept_submode(void) {
    if ((customize_state.flags & CUSTOMIZE_KEEPS_PARTS_CUST) && (mode_next_submode != SMD_CUST_PARTS_CUST)) {
        customize_free_parts_cust_data();
        if (customize_disp_event_id != -1) {
            event_set_manager(customize_disp_event_manager);
            event_remove(customize_disp_event_id);
            customize_disp_event_id = -1;
        }
    } else if ((customize_state.flags & CUSTOMIZE_KEEPS_COLCH_MENU) && (mode_next_submode != SMD_CUST_COLCH_MENU)) {
        customize_free_selected_machine();
        if (customize_disp_event_id != -1) {
            event_set_manager(customize_disp_event_manager);
            event_remove(customize_disp_event_id);
            customize_disp_event_id = -1;
        }
    } else if ((customize_state.flags & CUSTOMIZE_KEEPS_FZCAR_SEL) && (mode_next_submode != SMD_CUST_FZCAR_SEL)) {
        customize_free_fzcar_sel_data();
        if (customize_disp_event_id != -1) {
            event_set_manager(customize_disp_event_manager);
            event_remove(customize_disp_event_id);
            customize_disp_event_id = -1;
        }
    } else if ((customize_state.flags & CUSTOMIZE_KEEPS_PASTE) && (mode_next_submode != SMD_CUST_PASTE)) {
        if (customize_disp_event_id != -1) {
            event_set_manager(customize_disp_event_manager);
            event_remove(customize_disp_event_id);
            customize_disp_event_id = -1;
        }
    } else if ((customize_state.flags & CUSTOMIZE_KEEPS_GARAGE) && (mode_next_submode != SMD_CUST_GARAGE)) {
        customize_free_garage_machines();
        if (customize_disp_event_id != -1) {
            event_set_manager(customize_disp_event_manager);
            event_remove(customize_disp_event_id);
            customize_disp_event_id = -1;
        }
    } else if (customize_state.flags & CUSTOMIZE_KEEPS_SHOP) {
        bitmap_free(IMAGE_GROUP_SHOP);
        if (customize_disp_event_id != -1) {
            event_set_manager(customize_disp_event_manager);
            event_remove(customize_disp_event_id);
            customize_disp_event_id = -1;
        }
    }
    customize_state.flags &= ~(CUSTOMIZE_KEEPS_SHOP | CUSTOMIZE_KEEPS_GARAGE | CUSTOMIZE_KEEPS_PASTE | CUSTOMIZE_KEEPS_FZCAR_SEL | CUSTOMIZE_KEEPS_COLCH_MENU | CUSTOMIZE_KEEPS_PARTS_CUST | CUSTOMIZE_STARTS);
}

/* ==== customize_memcard_save_init ==== */

void customize_memcard_save_init(void) {
    u32 flags;

    card_request_made = card_request_is_game_save = 0;
    custom_memcard_init(customize_calc_event_manager, customize_disp_event_manager);
    flags = customize_state.flags;
    customize_next_submode = -1;
    if ((flags & CUSTOMIZE_KEEPS_PARTS_CUST) && customize_disp_event_id == -1) {
        customize_load_parts_cust_data();
        customize_disp_event_id = event_set("CD_PartsSelDisp", CD_PartsSelDisp, 0, 8);
    } else if ((flags & CUSTOMIZE_KEEPS_COLCH_MENU) && customize_disp_event_id == -1) {
        customize_load_selected_machine();
        customize_disp_event_id = event_set("CD_ColChgDisp", CD_ColChgDisp, 0, 8);
    } else if ((flags & CUSTOMIZE_KEEPS_FZCAR_SEL) && customize_disp_event_id == -1) {
        customize_load_fzcar_sel_data();
        customize_disp_event_id = event_set("CD_FZCarSelDisp", CD_FZCarSelDisp, 0, 8);
    } else if ((flags & CUSTOMIZE_KEEPS_PASTE) && customize_disp_event_id == -1) {
    } else if ((flags & CUSTOMIZE_KEEPS_GARAGE) && customize_disp_event_id == -1) {
        customize_load_garage_machines();
        customize_disp_event_id = event_set("CD_SaveNoSel", CD_SaveNoSel, 0, 8);
    } else if ((flags & CUSTOMIZE_KEEPS_SHOP) && customize_disp_event_id == -1) {
        bitmap_load(IMAGE_GROUP_SHOP);
        customize_disp_event_id = event_set("CD_ShopTopDisp", CD_ShopTopDisp, 0, 8);
    }
}

/* ==== customize_memcard_save_main ==== */

void customize_memcard_save_main(void) {
    if (custom_memcard_is_busy() != 0) {
        return;
    }
    if (customize_next_submode == -1) {
        fade_is_active();
    }
    if (customize_input_blocked()) {
        return;
    }
    if (customize_next_submode != -1) {
        mode_next_submode = customize_next_submode;
        customize_next_submode = -1;
        return;
    }
    if (customize_garage_save_requested != 0) {
        card_request_made = 1;
        customize_garage_save_requested = 0;
        custom_memcard_request_save(customize_garage, save_slot);
        return;
    }
    if (customize_slot4_save_requested != 0) {
        card_request_made = 1;
        customize_slot4_save_requested = 0;
        custom_memcard_request_save(customize_garage, 4);
        return;
    }
    if (customize_game_save_requested != 0) {
        card_request_is_game_save = 1;
        card_request_made = 1;
        customize_game_save_requested = 0;
        custom_memcard_request_game_save();
        return;
    }
    if (custom_memcard_is_busy() != 0) {
        return;
    }
    customize_next_submode = SMD_CUST_GARAGE;
    if (customize_exit_submode != -1) {
        customize_next_submode = customize_exit_submode;
        customize_exit_submode = -1;
    }
    if ((customize_next_submode == SMD_CUST_GARAGE && !(customize_state.flags & CUSTOMIZE_KEEPS_GARAGE)) || (customize_state.flags & CUSTOMIZE_KEEPS_SHOP)) {
        fade_begin(SCREEN_FADE_OUT, 0xf, customize_disp_event_manager);
        customize_cleared_u32 = 0;
    } else if (customize_next_submode == SMD_CUST_GARAGE && (customize_state.flags & CUSTOMIZE_KEEPS_GARAGE)) {
        customize_state.flags |= CUSTOMIZE_RELOAD_GARAGE;
    }
}

/* ==== customize_memcard_save_exit ==== */

void customize_memcard_save_exit(void) {
    if (memcard_has_error() == 1 && card_request_is_game_save == 0 || card_request_made == 0) {
        mem_util_copy(&customize_garage[customize_state.garage_slot], &customize_record_before_edit, sizeof(MachineRecord));
    } else if (memcard_has_error() != 0 && card_request_is_game_save != 0) {
        sync_game_progress_save();
    } else {
        if (customize_after_save != 0) {
            customize_after_save(customize_after_save_slot);
            customize_after_save = 0;
        }
        mem_util_copy(&customize_record_before_edit, &customize_garage[customize_state.garage_slot], sizeof(MachineRecord));
    }
    custom_memcard_exit();
    customize_exit_kept_submode();
}

MenuEntry customize_emb_type_menu[4] = {
    {2, 3, 95, "\203K\203\214\201[\203W"},
    {2, 4, 100, "\203G\203\223\203u\203\214\203\200"},
    {2, 5, 110, "\203V\203\207\203b\203v"},
    {0, 0, -1, ""},
};
MenuEntry customize_edit_car_menu[5] = {
    {2, 3, 97, "\203G\203f\203B\203b\203g\203J\201[\202P"},
    {2, 4, 97, "\203G\203f\203B\203b\203g\203J\201[\202Q"},
    {2, 5, 97, "\203G\203f\203B\203b\203g\203J\201[\202R"},
    {2, 6, 97, "\203G\203f\203B\203b\203g\203J\201[\202S"},
    {0, 0, -1, ""},
};

/* ==== customize_update_text_menu ==== */

void customize_update_text_menu(s16 last_item, MenuEntry *entries, s16 back_submode) {
    s16 idx;
    u16 i;
    f32 x;
    f32 y;

    idx = customize_state.controller;
    i = 0;
    if (fade_is_active() == 0 && PAD_BIT(pad_buttons[idx].held.analog, PAD_TRIGGER_R) == 0) {
        if (entries != NULL) {
            s16 player = customize_state.controller;
            s16 d = 0;
            if (PAD_BIT(pad_buttons[player].repeat.buttons, PAD_LEFT) || PAD_BIT(pad_buttons[player].repeat.analog, PAD_STICK_LEFT) ||
                PAD_BIT(pad_buttons[player].repeat.buttons, PAD_UP) || PAD_BIT(pad_buttons[player].repeat.analog, PAD_STICK_UP)) {
                d = -1;
            }
            if (PAD_BIT(pad_buttons[player].repeat.buttons, PAD_RIGHT) || PAD_BIT(pad_buttons[player].repeat.analog, PAD_STICK_RIGHT) ||
                PAD_BIT(pad_buttons[player].repeat.buttons, PAD_DOWN) || PAD_BIT(pad_buttons[player].repeat.analog, PAD_STICK_DOWN)) {
                d++;
            }
            system_cursor.selected = WRAP(system_cursor.selected + d, 0, last_item);
        }
        if (PAD_BIT(pad_buttons[idx].pressed.buttons, PAD_A)) {
            customize_menu_next_submode = entries[system_cursor.selected].submode;
            fade_begin(SCREEN_FADE_OUT, 15, customize_disp_event_manager);
            customize_menu_exit_delay[0] = 15;
            sound_fade_flags |= SOUND_FADE_BGM_OUT | SOUND_FADE_EFFECTS_OUT;
        }
    }
    if (PAD_BIT(pad_buttons[0].pressed.buttons, PAD_B)) {
        fade_begin(SCREEN_FADE_OUT, 15, customize_disp_event_manager);
        customize_menu_exit_delay[0] = 16;
        customize_menu_next_submode = back_submode;
        sound_fade_flags |= SOUND_FADE_BGM_OUT | SOUND_FADE_EFFECTS_OUT;
    }
    if (customize_menu_exit_delay[0] > 0) {
        if (--customize_menu_exit_delay[0] == 0) {
            mode_next_submode = customize_menu_next_submode;
            customize_set_parts_from_garage_slot(customize_state.garage_slot, 1);
            return;
        }
    }
    font_reset();
    font_set_shadow(2, 2, 1.0f);
    if (entries == customize_edit_car_menu) {
        return;
    }
    for (; entries[i].submode != -1; i++) {
        MenuEntry *e = &entries[i];
        x = e->column * 24 + 50;
        y = e->row * 24 + 50;
        font_set_pos(x, y);
        font_printf("%s", e->label);
        if (i == system_cursor.selected) {
            font_set_pos(x - 24.0f - 4.0f, y);
            font_set_color((GXColor){0xFF, 0x00, 0x00, 0x00});
            font_print("\x81\x84");
            font_set_color((GXColor){0xFF, 0xFF, 0xFF, 0x00});
        }
    }
}

/* ==== customize_menu_init ==== */

void customize_menu_init(void) {
    fade_begin(SCREEN_FADE_IN, 15, customize_disp_event_manager);
    customize_cleared_u32 = 0;
    customize_cursor_car = -1;
    event_set_manager(customize_disp_event_manager);
    if (customize_disp_event_id == -1) {
        customize_disp_event_id = event_set("CustomizeTopDisp", CustomizeTopDisp, 0, 8);
    }
    sound_bgm_play_new(sound_streams->bgm, 46);
    customize_next_submode = -1;
    bitmap_load(IMAGE_GROUP_CUS);
    bitmap_load(IMAGE_GROUP_SELGF);
}

/* ==== customize_menu_main ==== */

static inline s16 menu_step(s16 idx) {
    s16 d = 0;

    if (PAD_BIT(pad_buttons[idx].repeat.buttons, PAD_LEFT) || PAD_BIT(pad_buttons[idx].repeat.analog, PAD_STICK_LEFT)) {
        d--;
        sound_se_play(SE_MENU_MOVE);
        game_menu_frame_count = 0;
    }
    if (PAD_BIT(pad_buttons[idx].repeat.buttons, PAD_RIGHT) || PAD_BIT(pad_buttons[idx].repeat.analog, PAD_STICK_RIGHT)) {
        d++;
        sound_se_play(SE_MENU_MOVE);
        game_menu_frame_count = 0;
    }
    return d;
}

static inline void menu_select(void) {
    s16 result;
    s16 d;
    s16 idx;

    result = 0;
    idx = customize_state.controller;
    d = menu_step(idx);
    customize_state.top_menu_item = WRAP(customize_state.top_menu_item + d, 0, 2);
    if (PAD_BIT(pad_buttons[idx].pressed.buttons, PAD_A)) {
        result = 1;
        sound_se_play(SE_MENU_DECIDE);
    } else if (PAD_BIT(pad_buttons[idx].pressed.buttons, PAD_B)) {
        sound_se_play(SE_MENU_CANCEL);
        result = -1;
    }
    if (result) {
        fade_begin(SCREEN_FADE_OUT, 15, customize_disp_event_manager);
        customize_cleared_u32 = 0;
    }
    if (result == -1) {
        customize_next_submode = SMD_CUST_MEMCARD_LOAD;
    } else if (result == 1) {
        switch (customize_state.top_menu_item) {
        case 0:
            customize_next_submode = SMD_CUST_MEMCARD_LOAD;
            break;
        case 1:
            customize_next_submode = SMD_CUST_EMB_MAKER;
            break;
        case 2:
            customize_next_submode = SMD_CUST_SHOP_TOP;
            break;
        default:
            customize_next_submode = SMD_CUST_MEMCARD_LOAD;
            break;
        }
    }
}

void customize_menu_main(void) {
    if (customize_next_submode == -1) {
        fade_is_active();
    }
    if (!customize_input_blocked()) {
        if (customize_next_submode != -1) {
            customize_change_submode();
        } else {
            menu_select();
        }
    }
}

/* ==== customize_menu_exit ==== */

void customize_menu_exit(void) {
    if (customize_disp_event_id != -1) {
        event_set_manager(customize_disp_event_manager);
        event_remove(customize_disp_event_id);
        customize_disp_event_id = -1;
    }
    bitmap_free(IMAGE_GROUP_CUS);
    bitmap_free(IMAGE_GROUP_SELGF);
}

/* ==== customize_load_fzcar_sel_data ==== */

void customize_load_fzcar_sel_data(void) {
    customize_load_car_models();
    bitmap_load(IMAGE_GROUP_CARNAME_RGAZE);
    bitmap_load(IMAGE_GROUP_CARNAME_WCAT);
    bitmap_load(IMAGE_GROUP_CARNAME_GFOX);
    bitmap_load(IMAGE_GROUP_CARNAME_ITIGER);
    bitmap_load(IMAGE_GROUP_CARNAME_FSTING);
    bitmap_load(IMAGE_GROUP_CARNAME_WGOOSE);
    bitmap_load(IMAGE_GROUP_CARNAME_BFALCON);
    bitmap_load(IMAGE_GROUP_CARNAME_DCLAW);
    bitmap_load(IMAGE_GROUP_CARNAME_GSTAR);
    bitmap_load(IMAGE_GROUP_CARNAME_LWY);
    bitmap_load(IMAGE_GROUP_CARNAME_MWOLF);
    bitmap_load(IMAGE_GROUP_CARNAME_SPIRA);
    bitmap_load(IMAGE_GROUP_CARNAME_DANC);
    bitmap_load(IMAGE_GROUP_CARNAME_AROBIN);
    bitmap_load(IMAGE_GROUP_CARNAME_BFANG);
    bitmap_load(IMAGE_GROUP_CARNAME_SPHAN);
    bitmap_load(IMAGE_GROUP_CARNAME_GPAN);
    bitmap_load(IMAGE_GROUP_CARNAME_HSPEED);
    bitmap_load(IMAGE_GROUP_CARNAME_SANG);
    bitmap_load(IMAGE_GROUP_CARNAME_KMETE);
    bitmap_load(IMAGE_GROUP_CARNAME_QMETE);
    bitmap_load(IMAGE_GROUP_CARNAME_TNORI);
    bitmap_load(IMAGE_GROUP_CARNAME_NTHUN);
    bitmap_load(IMAGE_GROUP_CARNAME_WBOAR);
    bitmap_load(IMAGE_GROUP_CARNAME_HHAWK);
    bitmap_load(IMAGE_GROUP_CARNAME_WWASP);
    bitmap_load(IMAGE_GROUP_CARNAME_MTY);
    bitmap_load(IMAGE_GROUP_CARNAME_MHURR);
    bitmap_load(IMAGE_GROUP_CARNAME_CBEAR);
    bitmap_load(IMAGE_GROUP_CARNAME_BBULL);
    bitmap_load(IMAGE_GROUP_CARNAME_DARKS);
    bitmap_load(IMAGE_GROUP_CARNAME_FATS);
    bitmap_load(IMAGE_GROUP_CARNAME_SCARP);
    bitmap_load(IMAGE_GROUP_CARNAME_PINKS);
    bitmap_load(IMAGE_GROUP_CARNAME_MGULL);
    bitmap_load(IMAGE_GROUP_CARNAME_SRAT);
    bitmap_load(IMAGE_GROUP_CARNAME_SMOON);
    bitmap_load(IMAGE_GROUP_CARNAME_PRABBIT);
    bitmap_load(IMAGE_GROUP_CARNAME_GTAXI);
    bitmap_load(IMAGE_GROUP_CARNAME_RROCK);
    bitmap_load(IMAGE_GROUP_CARNAME_RAINP);
}

/* ==== customize_fzcar_sel_init ==== */

void customize_fzcar_sel_init(void) {
    s16 value, unused, lower, upper;
    s16 controller = customize_state.controller;

    if (mode_prev_submode != SMD_CUST_MEMCARD_SAVE) {
        fade_begin(SCREEN_FADE_IN, 15, customize_disp_event_manager);
        customize_cleared_u32 = 0;
        if (customize_disp_event_id == -1) {
            av_frame_wait_draw_done();
            customize_disp_event_id = event_set("CD_FZCarSelDisp", CD_FZCarSelDisp, 0, 8);
        }
        customize_load_fzcar_sel_data();
        customize_panel.scroll = 0;
    }
    customize_garage[customize_state.garage_slot].flags |= MACHINE_IN_USE;
    customize_garage[customize_state.garage_slot].flags &= ~MACHINE_FROM_PARTS;
    car_map_init_fzcar_sel(customize_fzcar_sel_map, 42, customize_car_map_cells[0], 7, 7);
    race_select.port = controller;
    if (customize_cursor_car == -1) {
        customize_cursor_car = 6;
    } else {
        do {
            car_map_find_car(&value, &unused, customize_cursor_car, 0, customize_car_map_cells[0], 7, 7);
            customize_get_visible_range(&lower, &upper, 3);
            if (value < lower || value > upper) {
                customize_panel.scroll--;
            }
        } while (value < lower || value > upper);
    }
    customize_next_submode = -1;
}

/* ==== customize_update_fzcar_sel ==== */

s32 customize_update_fzcar_sel(void) {
    s16 port;
    s32 result;
    s16 dy;
    s16 dx;
    s16 index;
    s16 prev;
    s32 found;
    s16 i;
    s16 lo, hi, row, col;

    port = customize_state.controller;
    index = customize_state.garage_slot;
    prev = customize_cursor_car;
    result = 0;
    dy = 0;
    dx = 0;
    found = 0;
    for (i = 0; i < 41; i++) {
        if ((car_get_kind_flags(i) & CAR_KIND_AX) && game_progress_is_car_owned(i)) {
            found = 1;
            break;
        }
    }
    if (PAD_BIT(pad_buttons[port].repeat.buttons, PAD_UP) || PAD_BIT(pad_buttons[port].repeat.analog, PAD_STICK_UP)) {
        dy = -1;
    }
    if (PAD_BIT(pad_buttons[port].repeat.buttons, PAD_DOWN) || PAD_BIT(pad_buttons[port].repeat.analog, PAD_STICK_DOWN)) {
        dy++;
    }
    if (PAD_BIT(pad_buttons[port].repeat.buttons, PAD_LEFT) || PAD_BIT(pad_buttons[port].repeat.analog, PAD_STICK_LEFT)) {
        dx = -1;
    }
    if (PAD_BIT(pad_buttons[port].repeat.buttons, PAD_RIGHT) || PAD_BIT(pad_buttons[port].repeat.analog, PAD_STICK_RIGHT)) {
        dx++;
    }
    if (dx != 0 || dy != 0) {
        customize_cursor_car = car_map_move_cursor_no_wrap(customize_cursor_car, dy, dx, customize_car_map_cells[0], 7, 7);
        if (!found) {
            if (((u16)(customize_cursor_car - 24) <= 2 || customize_cursor_car == 27) && dy > 0 && prev == customize_cursor_car) {
                customize_cursor_car = 30;
            }
        } else {
            if (customize_cursor_car == 34 && dy > 0 && prev == customize_cursor_car) {
                customize_cursor_car = 40;
            }
        }
    }
    if (prev != customize_cursor_car) {
        sound_se_play(SE_MENU_MOVE);
    }
    car_map_find_car(&row, &col, customize_cursor_car, 0, customize_car_map_cells[0], 7, 7);
    customize_get_visible_range(&lo, &hi, 3);
    if (row < lo || row > hi) {
        customize_start_anim(dy, 0, dy * 10, CUSTOMIZE_ANIM_ROWS);
        customize_panel.scroll -= dy;
    }
    if (game_progress_is_car_owned(customize_cursor_car)) {
        s16 selection = customize_cursor_car;
        customize_garage[index].car = selection;
        customize_garage[index].entrant.car = selection;
    } else {
        customize_garage[index].car = customize_record_before_edit.car;
        customize_garage[index].entrant.car = customize_record_before_edit.car;
    }
    if (game_progress_is_car_owned(customize_cursor_car) && customize_is_garage_slot_changed(customize_state.garage_slot) == 1) {
        if (PAD_BIT(pad_buttons[port].pressed.buttons, PAD_START) || PAD_BIT(pad_buttons[port].pressed.buttons, PAD_Y)) {
            result = 12;
            sound_se_play(SE_MENU_DECIDE);
        } else if (PAD_BIT(pad_buttons[port].pressed.buttons, PAD_A)) {
            result = 11;
            sound_se_play(SE_MENU_DECIDE);
        }
    }
    if (PAD_BIT(pad_buttons[port].pressed.buttons, PAD_B)) {
        result = -1;
        sound_se_play(SE_MENU_CANCEL);
    }
    return result;
}

/* ==== customize_fzcar_sel_main ==== */

void customize_fzcar_sel_main(void) {
    s16 res;

    if (customize_next_submode == -1) {
        fade_is_active();
    }
    if (customize_input_blocked()) {
        return;
    }
    if (customize_next_submode != -1) {
        customize_change_submode();
        return;
    }
    res = customize_update_fzcar_sel();
    if (res == -1) {
        mem_util_copy(&customize_garage[customize_state.garage_slot], &customize_record_before_edit, sizeof(MachineRecord));
        customize_next_submode = SMD_CUST_GARAGE;
        return;
    }
    switch (res) {
    case 12:
        customize_garage_save_requested = 1;
        customize_next_submode = SMD_CUST_MEMCARD_SAVE;
        mode_set_draw_before_exit(1);
        customize_exit_submode = SMD_CUST_FZCAR_SEL;
        customize_set_after_save(customize_mark_garage_slot_stock);
        customize_state.flags |= CUSTOMIZE_KEEPS_FZCAR_SEL;
        break;
    case 11:
        customize_garage_save_requested = 1;
        customize_next_submode = SMD_CUST_MEMCARD_SAVE;
        mode_set_draw_before_exit(1);
        customize_exit_submode = SMD_CUST_GARAGE;
        customize_set_after_save(customize_mark_garage_slot_stock);
        customize_state.flags |= CUSTOMIZE_KEEPS_FZCAR_SEL;
        break;
    }
}

/* ==== customize_free_fzcar_sel_data ==== */

void customize_free_fzcar_sel_data(void) {
    customize_free_car_models();
    bitmap_free(IMAGE_GROUP_CARNAME_RGAZE);
    bitmap_free(IMAGE_GROUP_CARNAME_WCAT);
    bitmap_free(IMAGE_GROUP_CARNAME_GFOX);
    bitmap_free(IMAGE_GROUP_CARNAME_ITIGER);
    bitmap_free(IMAGE_GROUP_CARNAME_FSTING);
    bitmap_free(IMAGE_GROUP_CARNAME_WGOOSE);
    bitmap_free(IMAGE_GROUP_CARNAME_BFALCON);
    bitmap_free(IMAGE_GROUP_CARNAME_DCLAW);
    bitmap_free(IMAGE_GROUP_CARNAME_GSTAR);
    bitmap_free(IMAGE_GROUP_CARNAME_LWY);
    bitmap_free(IMAGE_GROUP_CARNAME_MWOLF);
    bitmap_free(IMAGE_GROUP_CARNAME_SPIRA);
    bitmap_free(IMAGE_GROUP_CARNAME_DANC);
    bitmap_free(IMAGE_GROUP_CARNAME_AROBIN);
    bitmap_free(IMAGE_GROUP_CARNAME_BFANG);
    bitmap_free(IMAGE_GROUP_CARNAME_SPHAN);
    bitmap_free(IMAGE_GROUP_CARNAME_GPAN);
    bitmap_free(IMAGE_GROUP_CARNAME_HSPEED);
    bitmap_free(IMAGE_GROUP_CARNAME_SANG);
    bitmap_free(IMAGE_GROUP_CARNAME_KMETE);
    bitmap_free(IMAGE_GROUP_CARNAME_QMETE);
    bitmap_free(IMAGE_GROUP_CARNAME_TNORI);
    bitmap_free(IMAGE_GROUP_CARNAME_NTHUN);
    bitmap_free(IMAGE_GROUP_CARNAME_WBOAR);
    bitmap_free(IMAGE_GROUP_CARNAME_HHAWK);
    bitmap_free(IMAGE_GROUP_CARNAME_WWASP);
    bitmap_free(IMAGE_GROUP_CARNAME_MTY);
    bitmap_free(IMAGE_GROUP_CARNAME_MHURR);
    bitmap_free(IMAGE_GROUP_CARNAME_CBEAR);
    bitmap_free(IMAGE_GROUP_CARNAME_BBULL);
    bitmap_free(IMAGE_GROUP_CARNAME_DARKS);
    bitmap_free(IMAGE_GROUP_CARNAME_FATS);
    bitmap_free(IMAGE_GROUP_CARNAME_SCARP);
    bitmap_free(IMAGE_GROUP_CARNAME_PINKS);
    bitmap_free(IMAGE_GROUP_CARNAME_MGULL);
    bitmap_free(IMAGE_GROUP_CARNAME_SRAT);
    bitmap_free(IMAGE_GROUP_CARNAME_SMOON);
    bitmap_free(IMAGE_GROUP_CARNAME_PRABBIT);
    bitmap_free(IMAGE_GROUP_CARNAME_GTAXI);
    bitmap_free(IMAGE_GROUP_CARNAME_RROCK);
    bitmap_free(IMAGE_GROUP_CARNAME_RAINP);
}

/* ==== customize_fzcar_sel_exit ==== */

void customize_fzcar_sel_exit(void) {
    if ((customize_state.flags & CUSTOMIZE_KEEPS_FZCAR_SEL) == 0) {
        customize_free_fzcar_sel_data();
        if (customize_disp_event_id != -1) {
            event_set_manager(customize_disp_event_manager);
            event_remove(customize_disp_event_id);
            customize_disp_event_id = -1;
        }
    }
}

/* ==== customize_load_garage_machines ==== */

void customize_load_garage_machines(void) {
    s16 i;
    s16 j;
    for (i = 0; i < 4; i++) customize_load_garage_machine(i);
    mem_util_set(customize_car_bitmaps_loaded, 0, 0xa4);

    for (j = 0; j < 4; j++) {
        s32 car_bitmaps[41] = {
            IMAGE_GROUP_CARNAME_RGAZE, IMAGE_GROUP_CARNAME_WCAT, IMAGE_GROUP_CARNAME_GFOX, IMAGE_GROUP_CARNAME_ITIGER,
            IMAGE_GROUP_CARNAME_FSTING, IMAGE_GROUP_CARNAME_WGOOSE, IMAGE_GROUP_CARNAME_BFALCON, IMAGE_GROUP_CARNAME_DCLAW,
            IMAGE_GROUP_CARNAME_GSTAR, IMAGE_GROUP_CARNAME_LWY, IMAGE_GROUP_CARNAME_MWOLF, IMAGE_GROUP_CARNAME_SPIRA,
            IMAGE_GROUP_CARNAME_DANC, IMAGE_GROUP_CARNAME_AROBIN, IMAGE_GROUP_CARNAME_BFANG, IMAGE_GROUP_CARNAME_SPHAN,
            IMAGE_GROUP_CARNAME_GPAN, IMAGE_GROUP_CARNAME_HSPEED, IMAGE_GROUP_CARNAME_SANG, IMAGE_GROUP_CARNAME_KMETE,
            IMAGE_GROUP_CARNAME_QMETE, IMAGE_GROUP_CARNAME_TNORI, IMAGE_GROUP_CARNAME_NTHUN, IMAGE_GROUP_CARNAME_WBOAR,
            IMAGE_GROUP_CARNAME_HHAWK, IMAGE_GROUP_CARNAME_WWASP, IMAGE_GROUP_CARNAME_MTY, IMAGE_GROUP_CARNAME_MHURR,
            IMAGE_GROUP_CARNAME_CBEAR, IMAGE_GROUP_CARNAME_BBULL, IMAGE_GROUP_CARNAME_DARKS, IMAGE_GROUP_CARNAME_FATS,
            IMAGE_GROUP_CARNAME_SCARP, IMAGE_GROUP_CARNAME_PINKS, IMAGE_GROUP_CARNAME_MGULL, IMAGE_GROUP_CARNAME_SRAT,
            IMAGE_GROUP_CARNAME_SMOON, IMAGE_GROUP_CARNAME_PRABBIT, IMAGE_GROUP_CARNAME_GTAXI, IMAGE_GROUP_CARNAME_RROCK,
            IMAGE_GROUP_CARNAME_RAINP,
        };
        MachineRecord *m = &customize_garage[j];
        u32 flags = m->flags;
        if ((flags & MACHINE_IN_USE) != 0 && (flags & MACHINE_FROM_PARTS) == 0) {
            if (customize_car_bitmaps_loaded[m->car] == 0) {
                bitmap_load(car_bitmaps[m->car]);
                customize_car_bitmaps_loaded[m->car] = 1;
            }
        }
    }

    mem_util_set(customize_garage_projections, 0, sizeof(customize_garage_projections));
    for (i = 0; i < 4; i++) {
        MachineRecord *m = &customize_garage[i];
        EmbProjection *dst = &customize_garage_projections[i];
        Car *entry = &customize_garage_car_models[i];
        CarPart *src = customize_garage_part_models[i];
        u8 machine = m->entrant.car;
        dst->flags = PROJECTION_NOT_DRAWN;
        if (m->entrant.emblem_count == 0) continue;
        if ((m->flags & MACHINE_IN_USE) == 0) continue;
        if ((m->flags & MACHINE_FROM_PARTS) != 0) {
            m->entrant.part_count = 3;
            entry->flags = CAR_FLAG_CUSTOM;
            entry->parts = src;
        } else {
            m->entrant.car = m->car;
            if (m->entrant.car == CAR_RAINP) m->entrant.part_count = 3;
            else if (m->entrant.car == CAR_FSTING) m->entrant.part_count = 2;
            else m->entrant.part_count = 1;
        }
        if (m->entrant.emblem_count != 0 && m->entrant.emblem_count <= 4) {
            if (entry->emblem_models == 0) entry->emblem_models = car_load_emblem_models(m, 2);
            entry->lod = CARLOD_MHI;
            dst->count = 4;
            dst->car = entry;
            dst->render = emb_projection_draw_depth_part;
            dst->draw = emb_projection_draw_part_placed;
            dst->can_draw = emb_projection_can_draw_model;
            dst->should_skip = 0;
            dst->flags = PROJECTION_ALWAYS;
            emb_projection_setup_machine(m, dst);
            if ((m->flags & MACHINE_FROM_PARTS) != 0) {
                entry->flags &= ~CAR_FLAG_CUSTOM;
                entry->parts = 0;
            } else m->entrant.car = machine;
        }
    }
}

/* parts_get_info(i, entry) for each of the parts_get_count() 6D8C0 entries; a helper, so its counter gets its own
 * register, as in retail */
static inline void customize_init_part_infos(void) {
    s16 i;

    for (i = 0; i < parts_get_count(); i++) {
        parts_get_info(i, &customize_part_infos[i]);
    }
}

/* ==== customize_garage_init ==== */

void customize_garage_init(void) {
    s16 i;

    customize_garage_anim_counter = 10;
    customize_set_parts_from_garage_slot(customize_state.garage_slot, 1);
    for (i = 0; i < parts_get_count(); i++) {
        parts_get_info(i, &customize_part_infos[i]);
    }
    customize_group_parts_by_kind();
    if (mode_prev_submode == SMD_CUST_MEMCARD_SAVE && (customize_state.flags & CUSTOMIZE_RELOAD_GARAGE)) {
        customize_free_garage_machines();
        customize_load_garage_machines();
        customize_state.flags &= ~CUSTOMIZE_RELOAD_GARAGE;
    } else {
        customize_load_garage_machines();
        fade_begin(SCREEN_FADE_IN, 0xf, customize_disp_event_manager);
        customize_cleared_u32 = 0;
        if (customize_disp_event_id == -1) {
            av_frame_wait_draw_done();
            customize_disp_event_id = event_set("CD_SaveNoSel", CD_SaveNoSel, 0, 8);
        }
        sound_bgm_play_new(sound_streams->bgm, 8);
    }
    customize_next_submode = -1;
    customize_state.menu_level = 0;
    if (mode_prev_submode != SMD_CUST_MEMCARD_SAVE || !(customize_state.flags & CUSTOMIZE_RELOAD_GARAGE)) {
        emb_projection_enable_draw();
        customize_cleared_garage_slots = 0;
    }
}

/* ==== customize_update_garage ==== */

s16 customize_update_garage(void) {
    s16 player = customize_state.controller;
    s16 dir;
    s16 first_choice;
    s16 last_choice;
    s16 result = 0;
    s16 prev = -1;
    s16 old;
    customize_garage_anim_counter = MIN(customize_garage_anim_counter + 1, 10);

    switch (customize_state.menu_level) {
    case 0:
        dir = 0;
        if (PAD_BIT(pad_buttons[player].repeat.buttons, PAD_LEFT) || PAD_BIT(pad_buttons[player].repeat.analog, PAD_STICK_LEFT)) {
            dir = -1;
        }
        if (PAD_BIT(pad_buttons[player].repeat.buttons, PAD_RIGHT) || PAD_BIT(pad_buttons[player].repeat.analog, PAD_STICK_RIGHT)) {
            dir++;
        }
        if (dir != 0) {
            sound_se_play(SE_MENU_MOVE);
            prev = customize_state.garage_slot;
            customize_state.garage_slot = WRAP(customize_state.garage_slot + dir, 0, 3);
        }
        customize_set_parts_from_garage_slot(customize_state.garage_slot, 1);
        if (prev != -1) {
            s16 angles[4] = {0, 1, 2, 3};
            s16 from;
            s16 target_angle;

            from = angles[prev] * 90;
            target_angle = angles[customize_state.garage_slot] * 90;
            if (dir < 0 && from < target_angle) {
                from += 360;
            }
            if (dir > 0 && from > target_angle) {
                target_angle += 360;
            }
            customize_start_anim((dir * 5), from, target_angle, CUSTOMIZE_ANIM_TURN_GARAGE);
            return 0;
        }
        if (PAD_BIT(pad_buttons[player].pressed.buttons, PAD_A)) {
            customize_state.menu_level++;
            sound_se_play(SE_MENU_DECIDE);
            customize_start_anim(1, 0, 16, CUSTOMIZE_ANIM_MENU_OPEN);
        } else if (PAD_BIT(pad_buttons[player].pressed.buttons, PAD_B)) {
            sound_se_play(SE_MENU_CANCEL);
            result = -1;
        }
        break;
    case 1:
        if (!(customize_garage[customize_state.garage_slot].flags & MACHINE_IN_USE)) {
            first_choice = 0;
            last_choice = 1;
        } else {
            first_choice = 0;
            last_choice = 3;
            if (!(customize_garage[customize_state.garage_slot].flags & MACHINE_FROM_PARTS)) {
                first_choice = 2;
            }
        }
        customize_state.choice[customize_state.menu_level] = CLAMP_LOW_FIRST(customize_state.choice[customize_state.menu_level], first_choice, last_choice);
        old = customize_state.choice[customize_state.menu_level];
        dir = 0;
        if (PAD_BIT(pad_buttons[player].repeat.buttons, PAD_LEFT) || PAD_BIT(pad_buttons[player].repeat.analog, PAD_STICK_LEFT)) {
            dir = -1;
        }
        if (PAD_BIT(pad_buttons[player].repeat.buttons, PAD_RIGHT) || PAD_BIT(pad_buttons[player].repeat.analog, PAD_STICK_RIGHT)) {
            dir++;
        }
        customize_state.choice[customize_state.menu_level] = CLAMP_LOW_FIRST(customize_state.choice[customize_state.menu_level] + dir, first_choice, last_choice);
        if (old != customize_state.choice[customize_state.menu_level]) {
            sound_se_play(SE_MENU_MOVE);
        }
        if (PAD_BIT(pad_buttons[player].pressed.buttons, PAD_A)) {
            if (!(customize_garage[customize_state.garage_slot].flags & MACHINE_IN_USE)) {
                switch (customize_state.choice[customize_state.menu_level]) {
                case 0:
                    result = 1;
                    break;
                case 1:
                    result = 2;
                    break;
                }
            } else {
                switch (customize_state.choice[customize_state.menu_level]) {
                case 0:
                    result = 3;
                    break;
                case 1:
                    result = 4;
                    break;
                case 2:
                    result = 5;
                    break;
                case 3:
                    customize_dialog_choice = 1;
                    result = 6;
                    customize_clear_registration_dialog_open = 0;
                    break;
                }
                customize_state.menu_level = 0;
            }
            sound_se_play(SE_MENU_DECIDE);
        } else if (PAD_BIT(pad_buttons[player].pressed.buttons, PAD_B)) {
            customize_state.menu_level--;
            sound_se_play(SE_MENU_CANCEL);
            customize_start_anim(1, 0, 16, CUSTOMIZE_ANIM_MENU_CLOSE);
        }
        break;
    }
    return result;
}

/* ==== customize_garage_main ==== */

/* the confirm dialog's pad: left and right choose, B also chooses no */
static inline void dialog_input(s16 ctrl) {
    customize_move_choice(ctrl, &customize_dialog_choice);
    if (PAD_BIT(pad_buttons[ctrl].pressed.buttons, PAD_B)) {
        customize_dialog_choice = 1;
    }
}

/* draws the confirm dialog: the question with the current save slot name, and the yes and no under it */
static inline void customize_draw_dialog(char **texts) {
    CUSTOMIZE_CONFIRM_PANEL();
    customize_draw_card_dialog_text(texts[main_language], 220.0f);
    customize_draw_yes_no(&customize_dialog_choice);
}

/* the shared exit of results 1 to 5: next mode, then emb_projection_disable_draw and fade_begin */
static inline void result_exit(s32 next) {
    customize_next_submode = next;
    emb_projection_disable_draw();
    fade_begin(SCREEN_FADE_OUT, 15, customize_disp_event_manager);
    customize_cleared_u32 = 0;
}

void customize_garage_main(void) {
    s16 port;
    s16 result;

    port = customize_state.controller;
    if (customize_next_submode == -1) {
        fade_is_active();
    }
    if (customize_input_blocked()) {
        return;
    }

    if (customize_next_submode != -1) {
        if (!(customize_state.flags & CUSTOMIZE_KEEPS_GARAGE)) {
            if (customize_disp_event_id != -1) {
                event_set_manager(customize_disp_event_manager);
                event_remove(customize_disp_event_id);
                customize_disp_event_id = -1;
            }
            customize_free_garage_machines();
        }
        mode_next_submode = customize_next_submode;
        customize_next_submode = -1;
        return;
    }

    if (customize_clear_registration_dialog_open != 0) {
        customize_draw_dialog(customize_confirm_clear_registration_texts);
        dialog_input(port);
        if (PAD_BIT(pad_buttons[port].pressed.buttons, PAD_A) || PAD_BIT(pad_buttons[port].pressed.buttons, PAD_B)) {
            customize_clear_registration_dialog_open = 0;
            if (customize_dialog_choice == 0) {
                result = 6;
                sound_se_play(SE_MENU_DECIDE);
            } else {
                sound_se_play(SE_MENU_CANCEL);
                customize_next_submode = SMD_CUST_GARAGE;
                return;
            }
        } else {
            return;
        }
    } else {
        result = customize_update_garage();
        if (result == 6 && customize_clear_registration_dialog_open == 0) {
            customize_clear_registration_dialog_open = 1;
            return;
        }
    }

    if (result == -1) {
        customize_next_submode = SMD_CUST_MENU;
        return;
    }
    if (result != 0) {
        mem_util_copy(&customize_record_before_edit, &customize_garage[customize_state.garage_slot], sizeof(MachineRecord));
    }
    switch (result) {
    case 1:
        result_exit(SMD_CUST_PARTS_CUST);
        break;
    case 2:
        result_exit(SMD_CUST_FZCAR_SEL);
        break;
    case 3:
        result_exit(SMD_CUST_PARTS_CUST);
        break;
    case 4:
        result_exit(SMD_CUST_COLCH_MENU);
        break;
    case 5:
        result_exit(SMD_CUST_PASTE);
        break;
    case 6:
        customize_cleared_garage_slots |= 1 << customize_state.garage_slot;
        customize_garage_save_requested = 1;
        customize_next_submode = SMD_CUST_MEMCARD_SAVE;
        mode_set_draw_before_exit(1);
        emb_projection_disable_draw();
        customize_exit_submode = SMD_CUST_GARAGE;
        customize_state.flags |= CUSTOMIZE_KEEPS_GARAGE;
        customize_set_after_save(customize_mark_garage_slot_empty);
        break;
    }
}

/* ==== customize_free_garage_machines ==== */

void customize_free_garage_machines(void) {
    s16 i;
    for (i = 0; i < 4; i++) customize_free_garage_machine(i);
    {
        s32 car_bitmaps[41] = {
            IMAGE_GROUP_CARNAME_RGAZE, IMAGE_GROUP_CARNAME_WCAT, IMAGE_GROUP_CARNAME_GFOX, IMAGE_GROUP_CARNAME_ITIGER,
            IMAGE_GROUP_CARNAME_FSTING, IMAGE_GROUP_CARNAME_WGOOSE, IMAGE_GROUP_CARNAME_BFALCON, IMAGE_GROUP_CARNAME_DCLAW,
            IMAGE_GROUP_CARNAME_GSTAR, IMAGE_GROUP_CARNAME_LWY, IMAGE_GROUP_CARNAME_MWOLF, IMAGE_GROUP_CARNAME_SPIRA,
            IMAGE_GROUP_CARNAME_DANC, IMAGE_GROUP_CARNAME_AROBIN, IMAGE_GROUP_CARNAME_BFANG, IMAGE_GROUP_CARNAME_SPHAN,
            IMAGE_GROUP_CARNAME_GPAN, IMAGE_GROUP_CARNAME_HSPEED, IMAGE_GROUP_CARNAME_SANG, IMAGE_GROUP_CARNAME_KMETE,
            IMAGE_GROUP_CARNAME_QMETE, IMAGE_GROUP_CARNAME_TNORI, IMAGE_GROUP_CARNAME_NTHUN, IMAGE_GROUP_CARNAME_WBOAR,
            IMAGE_GROUP_CARNAME_HHAWK, IMAGE_GROUP_CARNAME_WWASP, IMAGE_GROUP_CARNAME_MTY, IMAGE_GROUP_CARNAME_MHURR,
            IMAGE_GROUP_CARNAME_CBEAR, IMAGE_GROUP_CARNAME_BBULL, IMAGE_GROUP_CARNAME_DARKS, IMAGE_GROUP_CARNAME_FATS,
            IMAGE_GROUP_CARNAME_SCARP, IMAGE_GROUP_CARNAME_PINKS, IMAGE_GROUP_CARNAME_MGULL, IMAGE_GROUP_CARNAME_SRAT,
            IMAGE_GROUP_CARNAME_SMOON, IMAGE_GROUP_CARNAME_PRABBIT, IMAGE_GROUP_CARNAME_GTAXI, IMAGE_GROUP_CARNAME_RROCK,
            IMAGE_GROUP_CARNAME_RAINP,
        };

        for (i = 0; i < 0x29U; i++) {
            if (customize_car_bitmaps_loaded[i] != 0) bitmap_free(car_bitmaps[i]);
        }
    }
    for (i = 0; i < 4; i++) {
        Car *entry = &customize_garage_car_models[i];
        if (entry->emblem_models != 0) {
            /* MWCC intrinsic __rlwnm: no C form emits retail's rlwnm (measured; owner 2026-12-04). */
            if (BIT_TEST_MSB(customize_garage[i].flags, 0)) {
                entry->flags |= CAR_FLAG_CUSTOM;
                car_free_emblem_models(entry);
                entry->flags &= ~CAR_FLAG_CUSTOM;
            } else car_free_emblem_models(entry);
            entry->emblem_models = 0;
        }
    }
}

/* ==== customize_garage_exit ==== */

void customize_garage_exit(void) {
    s16 i;

    for (i = 0; i < 4; i++) {
        if (customize_cleared_garage_slots & (1 << i)) {
            mem_util_set(&customize_garage[i], 0, sizeof(MachineRecord));
        }
    }

    emb_paste_set_garage_slot(save_slot, customize_state.garage_slot, customize_garage);
}

/* ==== customize_garage_menu_init ==== */
void customize_garage_menu_init(void) {
    system_cursor.selected = 0;
    fade_begin(SCREEN_FADE_IN, 15, customize_disp_event_manager);
}

MenuEntry customize_garage_menu_entries[4] = {
    {2, 3, 108, "\203J\203\211\201[\203`\203F\203\223\203W"},
    {2, 4, 107, "\203}\203V\203\223\203J\203X\203^\203}\203C\203Y"},
    {2, 5, 104, "\203G\203\223\203u\203\214\203\200\202\314\202\315\202\350\202\302\202\257"},
    {0, 0, -1, ""},
};

/* ==== customize_garage_menu_main ==== */

void customize_garage_menu_main(void) {
    customize_update_text_menu(2, customize_garage_menu_entries, SMD_CUST_MEMCARD_SAVE);
}

/* ==== customize_garage_menu_exit ==== */

void customize_garage_menu_exit(void) {
    screen_fade_set_alpha(0.0f);
}

/* ==== customize_init_camera ==== */

/* Places the camera. The positions are copied from the pointer parameters' own homes,
   as retail does (the bytes copied are the two pointers and the up vector). */
void customize_init_camera(Vec3 *pos, Vec3 *target) {
    Vec3 up = {0.0f, 1.0f, 0.0f};

    mem_util_copy(&customize_camera.pos, &pos, sizeof(Vec3));
    mem_util_copy(&customize_camera.target, &target, sizeof(Vec3));
    customize_camera.up = up;
    fix_camera_init(&customize_camera, get_aspect_ratio());
}

/* ==== customize_load_garage_machine ==== */

void customize_load_garage_machine(s16 index) {
    customize_garage_car_models[index].archive_id = -1;
    if (customize_garage[index].flags & MACHINE_IN_USE) {
        if (!(customize_garage[index].flags & MACHINE_FROM_PARTS)) {
            customize_garage_car_models[index].archive_id = (s16)car_load_from_archive(customize_garage[index].entrant.car, 1, 0, &customize_garage_car_models[index]);
        } else {
            if (car_common_textures == 0) {
                archive_change_dir("vehicle/");
                car_common_textures = mdlload_texture_list("carcmntex.tpl");
                archive_change_dir("..");
            }
            parts_load_custom_car(&customize_garage[index], customize_garage_part_models[index], 1U << customize_parts_lod_shift);
        }
    }
}

/* ==== customize_free_garage_machine ==== */

void customize_free_garage_machine(s16 index) {
    if (customize_garage_car_models[index].archive_id != -1) {
        car_free_with_archive((s16)customize_garage_car_models[index].archive_id, &customize_garage_car_models[index]);
        customize_garage_car_models[index].archive_id = -1;
    }

    parts_free_car(customize_garage_part_models[index]);

    if (car_common_textures != 0) {
        av_load_free_texture_list(car_common_textures);
        car_common_textures = 0;
    }
}

/* unpacks the textures of every vehicle part */
static void customize_load_parts(void) {
    archive_set_enabled(1);
    archive_set_disc_fallback(1);
    parts_load_all(customize_part_models.machines[0], 1 << customize_parts_lod_shift, 1);
    archive_set_enabled(0);
    archive_set_disc_fallback(0);
}

/* ==== customize_load_car_models ==== */
void customize_load_car_models(void) {
    s16 i;

    for (i = 0; i < 41; i++) {
        car_init_load_entry(i, &customize_car_loads[i]);
        customize_car_loads[i].index = i;
        customize_car_loads[i].color_mask = 0;
        customize_car_loads[i].color_mask |= CAR_COLOR_SV(0);
        customize_car_loads[i].lod_mask = 1 << customize_car_load_lod_shift;
    }
    customize_vehicle_sel_archive = archive_load("vehicle/vehicle_sel.arc.lz");
    archive_set_enabled(1);
    car_load_array(customize_car_models, customize_car_loads, 41);
    archive_set_enabled(0);
    for (i = 0; i < 41; i++) {
        customize_car_models[i].archive_id = customize_vehicle_sel_archive;
    }
}

/* ==== customize_free_car_models ==== */

void customize_free_car_models(void) {
    s16 i;

    if (customize_vehicle_sel_archive != -1) {
        archive_set_enabled(1);
        ArchiveSetCurrent(customize_vehicle_sel_archive);
    } else {
        archive_set_enabled(0);
    }
    for (i = 0; i < 41; i++) {
        car_free(&customize_car_models[i]);
    }
    if (car_common_textures != 0) {
        av_load_free_texture_list(car_common_textures);
        car_common_textures = 0;
    }
    if (customize_vehicle_sel_archive != -1) {
        ArchiveFreeARC(customize_vehicle_sel_archive);
    }
    customize_vehicle_sel_archive = -1;
    archive_set_enabled(0);
}

/* ==== customize_shop_top_init ==== */
void customize_shop_top_init(void) {
    if (customize_disp_event_id == -1) {
        av_frame_wait_draw_done();
        customize_disp_event_id = event_set("CD_ShopTopDisp", CD_ShopTopDisp, 0, 8);
    }
    fade_begin(SCREEN_FADE_IN, 15, customize_disp_event_manager);
    customize_cleared_u32 = 0;
    customize_next_submode = -1;
    bitmap_load(IMAGE_GROUP_SHOP);
    sound_bgm_play_new(sound_streams->bgm, 15);
    cmd_code_init(&customize_cmd_codes);
}

/* ==== customize_shop_top_main ==== */

/* the pad part as a helper: its locals take their own registers, as in retail */
static inline void customize_update_shop_top(void) {
    s16 result;
    s16 vert;
    s32 port;

    result = 0;
    vert = 0;
    port = customize_state.controller;
    if (PAD_BIT(pad_buttons[port].repeat.buttons, PAD_UP) || PAD_BIT(pad_buttons[port].repeat.analog, PAD_STICK_UP)) {
        vert--;
        sound_se_play(SE_MENU_MOVE);
        game_menu_frame_count = 0;
    }
    if (PAD_BIT(pad_buttons[port].repeat.buttons, PAD_DOWN) || PAD_BIT(pad_buttons[port].repeat.analog, PAD_STICK_DOWN)) {
        vert++;
        sound_se_play(SE_MENU_MOVE);
        game_menu_frame_count = 0;
    }
    customize_shop_top_choice = WRAP(customize_shop_top_choice + vert, 0, 2);

    if (PAD_BIT(pad_buttons[port].pressed.buttons, PAD_B)) {
        result = -1;
        sound_se_play(SE_MENU_CANCEL);
    }
    if (PAD_BIT(pad_buttons[port].pressed.buttons, PAD_A)) {
        result = 1;
        sound_se_play(SE_MENU_DECIDE);
    }

    if (result == -1) {
        if (customize_game_save_requested != 0) {
            customize_next_submode = SMD_CUST_MEMCARD_SAVE;
            mode_set_draw_before_exit(1);
            customize_exit_submode = SMD_CUST_MENU;
            customize_state.flags |= CUSTOMIZE_KEEPS_SHOP;
        } else {
            fade_begin(SCREEN_FADE_OUT, 15, customize_disp_event_manager);
            customize_cleared_u32 = 0;
            sound_fade_flags |= SOUND_FADE_BGM_OUT | SOUND_FADE_EFFECTS_OUT;
            customize_next_submode = SMD_CUST_MENU;
        }
    } else if (result != 0) {
        switch (customize_shop_top_choice) {
        case 0:
            fade_begin(SCREEN_FADE_OUT, 15, customize_disp_event_manager);
            customize_cleared_u32 = 0;
            customize_next_submode = SMD_CUST_CAR_SHOP_MENU;
            break;
        case 1:
            fade_begin(SCREEN_FADE_OUT, 15, customize_disp_event_manager);
            customize_cleared_u32 = 0;
            customize_next_submode = SMD_CUST_SHOP_MENU;
            break;
        case 2:
            fade_begin(SCREEN_FADE_OUT, 15, customize_disp_event_manager);
            customize_cleared_u32 = 0;
            customize_next_submode = SMD_CUST_ITEM_SHOP;
            break;
        }
    }
}

void customize_shop_top_main(void) {

    customize_update_cmd_code();
    if (customize_next_submode == -1) {
        fade_is_active();
    }
    if (customize_input_blocked()) {
        return;
    }
    if (customize_next_submode != -1) {
        customize_change_submode();
        return;
    }

    customize_update_shop_top();
}

/* ==== customize_shop_top_exit ==== */

void customize_shop_top_exit(void) {
    if (mode_next_submode != SMD_CUST_MEMCARD_SAVE) {
        if (customize_disp_event_id != -1) {
            event_set_manager(customize_disp_event_manager);
            event_remove(customize_disp_event_id);
            customize_disp_event_id = -1;
        }
        bitmap_free(IMAGE_GROUP_SHOP);
    }
}

/* LOST CODE (docs/LOST_CODE.md): a function that seems to load pilot faces is gone. Only its strings and numbers are
   left.
   STRIPPED-FUNCTION STAND-IN, not original code: literal primer. Retail keeps the strings
   (.data 0x18C4..0x18E3) and literals (.rodata 0x254..0x25F) of a function mwld stripped here,
   apparently a pilot-face loader; its body is unknown. Cost: .data is 32 and .rodata 16 bytes short without it. */
static void customize_layout_rodata_face(volatile f32 *o, const char *volatile *s, volatile GXColor *c) { /* fzgx-allow: S2 layout stub sink */
    GXColor white = {255, 255, 255, 255};
    s[0] = "chara";
    s[0] = "%s_face.tpl";
    s[0] = "%s_face.gma";
    *c = white;
    o[0] = 200.0f;
    o[0] = 0.6f;
}

/* ==== customize_apply_cmd_code ==== */

void customize_apply_cmd_code(u32 value) {
    switch ((u16)value) {
    case 0:
        game_progress_add_ax_cars_to_shop();
        game_progress_add_ax_parts_to_shop();
        break;
    case 1:
        game_progress_add_non_ax_cars_to_shop();
        game_progress_add_non_ax_parts_to_shop();
        break;
    case 2:
        if (game_progress_is_course_in_shop(0) == 0) {
            game_progress_set_course_new(0);
        }
        game_progress_add_course_to_shop(0);
        if (game_progress_is_course_in_shop(1) == 0) {
            game_progress_set_course_new(1);
        }
        game_progress_add_course_to_shop(1);
        if (game_progress_is_course_in_shop(2) == 0) {
            game_progress_set_course_new(2);
        }
        game_progress_add_course_to_shop(2);
        if (game_progress_is_course_in_shop(3) == 0) {
            game_progress_set_course_new(3);
        }
        game_progress_add_course_to_shop(3);
        if (game_progress_is_course_in_shop(4) == 0) {
            game_progress_set_course_new(4);
        }
        game_progress_add_course_to_shop(4);
        if (game_progress_is_course_in_shop(5) == 0) {
            game_progress_set_course_new(5);
        }
        game_progress_add_course_to_shop(5);
        break;
    case 3:
        game_progress_add_part_to_shop(0x11);
        game_progress_add_part_to_shop(0x26);
        game_progress_add_part_to_shop(0x34);
        break;
    case 4:
        game_progress_add_part_to_shop(0x16);
        game_progress_add_part_to_shop(0x30);
        game_progress_add_part_to_shop(0x3e);
        break;
    case 5:
        game_progress_add_part_to_shop(8);
        game_progress_add_part_to_shop(0x2c);
        game_progress_add_part_to_shop(0x49);
        break;
    case 6:
        game_progress_add_part_to_shop(0xb);
        game_progress_add_part_to_shop(0x2e);
        game_progress_add_part_to_shop(0x39);
        break;
    case 7:
        game_progress_add_part_to_shop(1);
        game_progress_add_part_to_shop(0x1a);
        game_progress_add_part_to_shop(0x46);
        break;
    case 8:
        if (game_progress_is_music_in_shop(1) == 0) {
            game_progress_set_music_new(1);
        }
        game_progress_add_music_to_shop(MUSIC_BIG_BLUE);
        break;
    case 9:
        if (game_progress_is_music_in_shop(0) == 0) {
            game_progress_set_music_new(0);
        }
        game_progress_add_music_to_shop(MUSIC_MUTE_CITY);
        break;
    }
}

/* ==== customize_update_cmd_code ==== */

void customize_update_cmd_code(void) {
    u32 code = cmd_code_update();

    if ((u16)code != 0xFFFF) {
        if (customize_cmd_code_applied == 0) {
            customize_cmd_code_applied = 1;
            customize_apply_cmd_code(code);
            sound_se_play(SE_COMMAND_CODE);
            customize_game_save_requested = 1;
        }
    } else {
        customize_cmd_code_applied = 0;
    }
}

/* ==== customize_item_shop_init ==== */

void customize_item_shop_init(void) {
    s16 i;
    s16 count;
    s16 lo;
    s16 hi;

    customize_load_car_models();

    if (customize_disp_event_id == -1) {
        av_frame_wait_draw_done();
        customize_disp_event_id = event_set("CD_ItemShopDisp", CD_ItemShopDisp, 0, 8);
    }
    fade_begin(SCREEN_FADE_IN, 15, customize_disp_event_manager);
    customize_cleared_u32 = 0;
    customize_next_submode = -1;

    i = 0;
    count = 0;
    for (; i < 44; i++) {
        if (game_progress_is_item_in_shop(i) != 0) {
            game_progress_get_item(i, &customize_shop_items[count++]);
        }
    }
    customize_shop_item_count = count;

    customize_panel.index = 0;
    customize_panel.scroll = 0;
    for (i = 0; i < customize_panel.index; i++) {
        customize_get_visible_range(&lo, &hi, 5);
        if (customize_panel.index > hi) {
            customize_panel.scroll--;
        }
    }
    if (customize_shop_item_count > 0 && customize_shop_items[customize_panel.index].kind == 1) {
        stage_load_select(customize_shop_items[customize_panel.index].content_id);
    }
    bitmap_load(IMAGE_GROUP_SHOP);
    customize_shop_purchase_done = 0;
}

/* ==== customize_update_item_shop ==== */

/* one frame of the item shop (the customize_shop_items list): up and down move the cursor, load the course under it and
 * scroll the rows customize_get_visible_range reports; A buys the entry if it is not owned and there is enough money. -1 when B is held */
s16 customize_update_item_shop(void) {
    s16 old;
    s16 lo;
    s16 id;
    s16 delta;
    s16 hi;
    s16 cost;
    s16 port;

    port = customize_state.controller;
    delta = 0;
    if (PAD_BIT(pad_buttons[port].repeat.buttons, PAD_UP) || PAD_BIT(pad_buttons[port].repeat.analog, PAD_STICK_UP)) {
        delta = -1;
    }
    if (PAD_BIT(pad_buttons[port].repeat.buttons, PAD_DOWN) || PAD_BIT(pad_buttons[port].repeat.analog, PAD_STICK_DOWN)) {
        delta++;
    }

    old = customize_panel.index;
    customize_panel.index = CLAMP_LOW_FIRST(customize_panel.index + delta, 0, customize_shop_item_count - 1);
    if (old != customize_panel.index && customize_shop_item_count > 0) {
        ShopItem *old_item = &customize_shop_items[old];

        if (old_item->kind == 1) {
            stage_unload_select();
        }
        if (customize_shop_items[customize_panel.index].kind == 1) {
            stage_load_select(customize_shop_items[customize_panel.index].content_id);
        }
        sound_se_play(SE_MENU_MOVE);
        game_menu_frame_count = 0;
        customize_get_visible_range(&lo, &hi, 5);
        if (customize_panel.index < lo || customize_panel.index > hi) {
            customize_start_anim(delta, 0, delta * 10, CUSTOMIZE_ANIM_TAKES_INPUT | CUSTOMIZE_ANIM_SHOP_ROW);
            customize_panel.scroll -= delta;
        }
    }
    if (PAD_BIT(pad_buttons[port].pressed.buttons, PAD_A) && customize_shop_item_count > 0) {
        ShopItem *entry = &customize_shop_items[customize_panel.index];

        cost = entry->cost;
        id = entry->id;
        if (game_progress_is_item_owned(id) == 0 && game_progress.tickets >= cost) {
            game_progress.tickets -= cost;
            game_progress_set_item_owned(id);
            game_progress_clear_item_new(id);
            customize_game_save_requested = 1;
            sound_se_play(SE_MENU_DECIDE);
            customize_shop_purchase_done = 1;
        } else {
            sound_se_play(SE_SHOP_REFUSED);
        }
    }

    if (PAD_BIT(pad_buttons[port].held.buttons, PAD_B)) {
        sound_se_play(SE_MENU_CANCEL);
        return -1;
    }
    return 0;
}

/* ==== customize_item_shop_main ==== */

void customize_item_shop_main(void) {
    if (customize_next_submode == -1) {
        fade_is_active();
    }

    if (!customize_input_blocked()) {
        if (customize_next_submode != -1) {
            customize_change_submode();
        } else if (customize_update_item_shop() == -1) {
            fade_begin(SCREEN_FADE_OUT, 15, customize_disp_event_manager);
            customize_cleared_u32 = 0;
            customize_next_submode = SMD_CUST_SHOP_TOP;
        }
    }
}

/* ==== customize_item_shop_exit ==== */

void customize_item_shop_exit(void) {
    if (customize_shop_items[customize_panel.index].kind == 1) {
        stage_unload_select();
    }

    customize_free_car_models();

    if (customize_game_save_requested != 0 && customize_shop_purchase_done != 0) {
        game_progress_clear_new_items();
    }

    if (customize_disp_event_id != -1) {
        event_set_manager(customize_disp_event_manager);
        event_remove(customize_disp_event_id);
        customize_disp_event_id = -1;
    }

    bitmap_free(IMAGE_GROUP_SHOP);
}

/* ==== customize_group_parts_by_kind ==== */

void customize_group_parts_by_kind(void) {
    s16 counts[3];
    s16 i;
    s32 row;

    mem_util_set(counts, 0, sizeof(counts));
    for (i = 0; i < parts_get_count(); i++) {
        row = customize_part_infos[i].kind;
        mem_util_copy(&customize_parts_by_kind[row][counts[row]], &customize_part_infos[i], sizeof(PartInfo));
        counts[row]++;
    }
}

static inline void customize_group_and_count_parts(s16 *counts) {
    s16 i;
    s32 row;

    mem_util_set(counts, 0, 3 * sizeof(s16));
    for (i = 0; i < parts_get_count(); i++) {
        row = customize_part_infos[i].kind;
        mem_util_copy(&customize_parts_by_kind[row][counts[row]], &customize_part_infos[i], sizeof(PartInfo));
        counts[row]++;
    }
}

/* ==== customize_shop_menu_init ==== */

void customize_shop_menu_init(void) {
    s16 i;
    s16 j;
    s16 total;
    s16 counts2[3];
    s16 counts1[3];
    s16 lo;
    s16 hi;

    fade_begin(SCREEN_FADE_IN, 15, customize_disp_event_manager);
    customize_cleared_u32 = 0;
    if (customize_disp_event_id == -1) {
        av_frame_wait_draw_done();
        customize_disp_event_id = event_set("CD_PartsShopDisp", CD_PartsShopDisp, 0, 8);
    }

    customize_init_part_infos();
    customize_group_and_count_parts(counts1);

    if (car_common_textures == 0) {
        archive_change_dir("vehicle/");
        car_common_textures = mdlload_texture_list("carcmntex.tpl");
        archive_change_dir("..");
    }
    customize_parts_archive = archive_load("vehicle_parts/parts_all.arc.lz");
    customize_load_parts();
    customize_group_and_count_parts(counts2);

    customize_next_submode = -1;
    parts_set_color_record(0);
    customize_build_part_choices(1);

    customize_panel.category = 0;
    customize_panel.parts[0].id = customize_panel.choices[0].items[0];
    customize_panel.parts[1].id = customize_panel.choices[1].items[0];
    customize_panel.parts[2].id = customize_panel.choices[2].items[0];
    total = 0;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < customize_panel.choices[i].count; j++) {
            parts_get_info(customize_panel.choices[i].items[j], &customize_shop_parts[total]);
            total++;
        }
    }
    customize_shop_part_count = total;

    customize_panel.index = 0;
    customize_panel.scroll = 0;
    for (i = 0; i < customize_panel.index; i++) {
        customize_get_visible_range(&lo, &hi, 6);
        if (customize_panel.index > hi) {
            customize_panel.scroll--;
        }
    }
    bitmap_load(IMAGE_GROUP_SHOP);
    customize_shop_purchase_done = 0;
}

/* ==== customize_update_shop_menu ==== */

/* one frame of the parts shop (the customize_shop_parts list), like customize_update_item_shop. -1 when B is held */
s16 customize_update_shop_menu(void) {
    s16 old;
    s16 lo;
    s16 id;
    s16 delta;
    s16 hi;
    s16 cost;
    s16 port;

    port = customize_state.controller;
    delta = 0;
    if (PAD_BIT(pad_buttons[port].repeat.buttons, PAD_UP) || PAD_BIT(pad_buttons[port].repeat.analog, PAD_STICK_UP)) {
        delta = -1;
    }
    if (PAD_BIT(pad_buttons[port].repeat.buttons, PAD_DOWN) || PAD_BIT(pad_buttons[port].repeat.analog, PAD_STICK_DOWN)) {
        delta++;
    }

    old = customize_panel.index;
    customize_panel.index = CLAMP_LOW_FIRST(customize_panel.index + delta, 0, customize_shop_part_count - 1);
    customize_garage_anim_counter = MIN(customize_garage_anim_counter + 1, 10);
    if (old != customize_panel.index) {
        customize_garage_anim_counter = 0;
        sound_se_play(SE_MENU_MOVE);
        game_menu_frame_count = 0;
        if (old != customize_panel.index) {
            customize_get_visible_range(&lo, &hi, 6);
            if (customize_panel.index < lo || customize_panel.index > hi) {
                customize_start_anim(delta, 0, delta * 10, CUSTOMIZE_ANIM_TAKES_INPUT | CUSTOMIZE_ANIM_SHOP_ROW);
                customize_panel.scroll -= delta;
            }
        }
    }
    if (PAD_BIT(pad_buttons[port].pressed.buttons, PAD_A)) {
        PartInfo *entry = &customize_shop_parts[customize_panel.index];

        id = entry->id;
        cost = entry->cost;
        if (game_progress_is_part_owned(id) == 0 && game_progress.tickets >= cost) {
            game_progress.tickets -= cost;
            game_progress_set_part_owned(id);
            customize_game_save_requested = 1;
            sound_se_play(SE_MENU_DECIDE);
            customize_shop_purchase_done = 1;
        } else {
            sound_se_play(SE_SHOP_REFUSED);
        }
    }

    if (PAD_BIT(pad_buttons[port].held.buttons, PAD_B)) {
        sound_se_play(SE_MENU_CANCEL);
        return -1;
    }
    return 0;
}

/* ==== customize_shop_menu_main ==== */

void customize_shop_menu_main(void) {
    if (customize_next_submode == -1) {
        fade_is_active();
    }

    if (!customize_input_blocked()) {
        if (customize_next_submode != -1) {
            customize_change_submode();
        } else {
            FixCameraExec(&customize_camera);
            if (customize_update_shop_menu() == -1) {
                fade_begin(SCREEN_FADE_OUT, 15, customize_disp_event_manager);
                customize_cleared_u32 = 0;
                customize_next_submode = SMD_CUST_SHOP_TOP;
            }
        }
    }
}

/* ==== customize_shop_menu_exit ==== */

void customize_shop_menu_exit(void) {
    if (customize_game_save_requested != 0 && customize_shop_purchase_done != 0) {
        game_progress_clear_new_parts();
    }

    if (customize_parts_archive != -1) {
        archive_set_enabled(1);
        ArchiveSetCurrent(customize_parts_archive);
    }

    parts_free_cars(customize_part_models.machines[0], 25);
    archive_set_enabled(0);

    if (customize_parts_archive != -1) {
        ArchiveFreeARC(customize_parts_archive);
    }

    customize_parts_archive = -1;

    if (customize_disp_event_id != -1) {
        event_set_manager(customize_disp_event_manager);
        event_remove(customize_disp_event_id);
        customize_disp_event_id = -1;
    }

    bitmap_free(IMAGE_GROUP_SHOP);
}

/* ==== customize_machine_name_init ==== */

void customize_machine_name_init(void) {
    fade_begin(SCREEN_FADE_IN, 0xf, customize_disp_event_manager);
    customize_menu_exit_delay[0] = -1;
}

/* ==== customize_machine_name_main ==== */

void customize_machine_name_main(void) {
    if (PAD_BIT(pad_buttons[0].pressed.buttons, PAD_B) != 0 && fade_is_active() == 0) {
        fade_begin(SCREEN_FADE_OUT, 15, customize_disp_event_manager);
        customize_menu_exit_delay[0] = 0x10;
    }
    if (customize_menu_exit_delay[0] > 0 && --customize_menu_exit_delay[0] == 0) {
        mode_next_submode = SMD_CUST_GARAGE_MENU;
    } else {
        font_set_pos(100.0f, 100.0f);
        font_printf("\202\310\202\334\202\246\202\360\202\253\202\337\202\304\202\255\202\276\202\263\202\242\n");
    }
}

/* ==== customize_machine_name_exit ==== */
void customize_machine_name_exit(void) {
}

/* ==== customize_pilot_sel_init ==== */
void customize_pilot_sel_init(void) {
}

/* ==== customize_pilot_sel_main ==== */
void customize_pilot_sel_main(void) {
}

/* ==== customize_remove_disp_event ==== */
void customize_remove_disp_event(void) {
    if (customize_disp_event_id != -1) {
        event_set_manager(customize_disp_event_manager);
        event_remove(customize_disp_event_id);
        customize_disp_event_id = -1;
    }
}

/* ==== customize_build_part_choices ==== */

void customize_build_part_choices(s32 for_shop) {
    s16 i;
    s32 j;

    mem_util_set(customize_panel.choices, 0, sizeof(customize_panel.choices));
    for (i = 0; i < 75; i++) {
        if (for_shop != 0) {
            if (game_progress_is_part_in_shop(i) != 0 && (parts_get_flags(i) & PART_OWNED_FROM_START) == 0) {
                s16 row = parts_get_kind(i);

                customize_panel.choices[row].items[customize_panel.choices[row].count++] = i;
            }
        } else if (game_progress_is_part_owned(i) != 0) {
            s16 row = parts_get_kind(i);

            customize_panel.choices[row].items[customize_panel.choices[row].count++] = i;
        }
    }
    for (j = 0; j < 3; j++) {
        customize_panel.choices[j].items[customize_panel.choices[j].count] = -1;
    }
}

/* ==== customize_get_visible_range ==== */
void customize_get_visible_range(s16 *first, s16 *last, int row_count) {
    *first = -customize_panel.scroll;
    *last = *first + row_count - 1;
}

/* ==== customize_load_pilot_bitmaps ==== */

void customize_load_pilot_bitmaps(void) {
    bitmap_load(IMAGE_GROUP_CHA_GAZELLE);
    bitmap_load(IMAGE_GROUP_CHA_JODY);
    bitmap_load(IMAGE_GROUP_CHA_STEWART);
    bitmap_load(IMAGE_GROUP_CHA_BABA);
    bitmap_load(IMAGE_GROUP_CHA_GOROH);
    bitmap_load(IMAGE_GROUP_CHA_PICO);
    bitmap_load(IMAGE_GROUP_CHA_FALCON);
    bitmap_load(IMAGE_GROUP_CHA_OCTMAN);
    bitmap_load(IMAGE_GROUP_CHA_EAD);
    bitmap_load(IMAGE_GROUP_CHA_JAMES);
    bitmap_load(IMAGE_GROUP_CHA_BILLY);
    bitmap_load(IMAGE_GROUP_CHA_KATE);
    bitmap_load(IMAGE_GROUP_CHA_ZODA);
    bitmap_load(IMAGE_GROUP_CHA_JACK);
    bitmap_load(IMAGE_GROUP_CHA_REX);
    bitmap_load(IMAGE_GROUP_CHA_GORDON);
    bitmap_load(IMAGE_GROUP_CHA_GUSTER);
    bitmap_load(IMAGE_GROUP_CHA_BEASTMAN);
    bitmap_load(IMAGE_GROUP_CHA_LEON);
    bitmap_load(IMAGE_GROUP_CHA_ARROW);
    bitmap_load(IMAGE_GROUP_CHA_MRS);
    bitmap_load(IMAGE_GROUP_CHA_SHIO);
    bitmap_load(IMAGE_GROUP_CHA_NEELSEN);
    bitmap_load(IMAGE_GROUP_CHA_MICHAEL);
    bitmap_load(IMAGE_GROUP_CHA_BLOOD);
    bitmap_load(IMAGE_GROUP_CHA_TANAKA);
    bitmap_load(IMAGE_GROUP_CHA_DRAQ);
    bitmap_load(IMAGE_GROUP_CHA_ROGER);
    bitmap_load(IMAGE_GROUP_CHA_CLASH);
    bitmap_load(IMAGE_GROUP_CHA_SHADOW);
    bitmap_load(IMAGE_GROUP_CHA_BOSS);
    bitmap_load(IMAGE_GROUP_CHA_DON);
    bitmap_load(IMAGE_GROUP_CHA_DIGIBOY);
    bitmap_load(IMAGE_GROUP_CHA_DAI);
    bitmap_load(IMAGE_GROUP_CHA_SPADE);
    bitmap_load(IMAGE_GROUP_CHA_DAIGOROH);
    bitmap_load(IMAGE_GROUP_CHA_PRISIA);
    bitmap_load(IMAGE_GROUP_CHA_LILY);
    bitmap_load(IMAGE_GROUP_CHA_PJ);
    bitmap_load(IMAGE_GROUP_CHA_QQQ);
    bitmap_load(IMAGE_GROUP_CHA_SHERLOCK);
}

/* ==== customize_free_pilot_bitmaps ==== */

void customize_free_pilot_bitmaps(void) {
    bitmap_free(IMAGE_GROUP_CHA_GAZELLE);
    bitmap_free(IMAGE_GROUP_CHA_JODY);
    bitmap_free(IMAGE_GROUP_CHA_STEWART);
    bitmap_free(IMAGE_GROUP_CHA_BABA);
    bitmap_free(IMAGE_GROUP_CHA_GOROH);
    bitmap_free(IMAGE_GROUP_CHA_PICO);
    bitmap_free(IMAGE_GROUP_CHA_FALCON);
    bitmap_free(IMAGE_GROUP_CHA_OCTMAN);
    bitmap_free(IMAGE_GROUP_CHA_EAD);
    bitmap_free(IMAGE_GROUP_CHA_JAMES);
    bitmap_free(IMAGE_GROUP_CHA_BILLY);
    bitmap_free(IMAGE_GROUP_CHA_KATE);
    bitmap_free(IMAGE_GROUP_CHA_ZODA);
    bitmap_free(IMAGE_GROUP_CHA_JACK);
    bitmap_free(IMAGE_GROUP_CHA_REX);
    bitmap_free(IMAGE_GROUP_CHA_GORDON);
    bitmap_free(IMAGE_GROUP_CHA_GUSTER);
    bitmap_free(IMAGE_GROUP_CHA_BEASTMAN);
    bitmap_free(IMAGE_GROUP_CHA_LEON);
    bitmap_free(IMAGE_GROUP_CHA_ARROW);
    bitmap_free(IMAGE_GROUP_CHA_MRS);
    bitmap_free(IMAGE_GROUP_CHA_SHIO);
    bitmap_free(IMAGE_GROUP_CHA_NEELSEN);
    bitmap_free(IMAGE_GROUP_CHA_MICHAEL);
    bitmap_free(IMAGE_GROUP_CHA_BLOOD);
    bitmap_free(IMAGE_GROUP_CHA_TANAKA);
    bitmap_free(IMAGE_GROUP_CHA_DRAQ);
    bitmap_free(IMAGE_GROUP_CHA_ROGER);
    bitmap_free(IMAGE_GROUP_CHA_CLASH);
    bitmap_free(IMAGE_GROUP_CHA_SHADOW);
    bitmap_free(IMAGE_GROUP_CHA_BOSS);
    bitmap_free(IMAGE_GROUP_CHA_DON);
    bitmap_free(IMAGE_GROUP_CHA_DIGIBOY);
    bitmap_free(IMAGE_GROUP_CHA_DAI);
    bitmap_free(IMAGE_GROUP_CHA_SPADE);
    bitmap_free(IMAGE_GROUP_CHA_DAIGOROH);
    bitmap_free(IMAGE_GROUP_CHA_PRISIA);
    bitmap_free(IMAGE_GROUP_CHA_LILY);
    bitmap_free(IMAGE_GROUP_CHA_PJ);
    bitmap_free(IMAGE_GROUP_CHA_QQQ);
    bitmap_free(IMAGE_GROUP_CHA_SHERLOCK);
}

/* ==== customize_load_parts_cust_data ==== */

void customize_load_parts_cust_data(void) {
    customize_init_part_infos();
    customize_group_parts_by_kind();
    if (car_common_textures == 0) {
        archive_change_dir("vehicle/");
        car_common_textures = mdlload_texture_list("carcmntex.tpl");
        archive_change_dir("..");
    }
    customize_parts_archive = archive_load("vehicle_parts/parts_all.arc.lz");
    customize_load_parts();
    customize_load_pilot_bitmaps();
}

/* clears the painted machine's entry and texture */
static void customize_clear_emb_car(void) {
    mem_util_set(customize_emb_car_entry, 0, sizeof(Car));
    mem_util_set(customize_emb_car_parts, 0, sizeof(MachineParts));
    customize_emb_car_entry->parts = customize_emb_car_parts;
}

/* ==== customize_parts_cust_init ==== */

/* puts the cursor on the selected part of the current category and scrolls it into view (AX 0x90005F70) */
static inline void customize_scroll_to_selected_part(s16 rows) {
    s16 i;
    s16 lo;
    s16 hi;

    for (i = 0; i < customize_panel.choices[customize_panel.category].count; i++) {
        if (customize_panel.choices[customize_panel.category].items[i] == customize_panel.parts[customize_panel.category].id) {
            break;
        }
    }
    customize_panel.index = i;
    customize_panel.scroll = 0;
    for (i = 0; i < customize_panel.index; i++) {
        customize_get_visible_range(&lo, &hi, rows);
        if (customize_panel.index > hi) {
            customize_panel.scroll--;
        }
    }
}

void customize_parts_cust_init(void) {
    s16 i;
    s16 j;
    s16 n;

    customize_return_dialog_open = 0;
    customize_save_parts_dialog_open = 0;
    customize_save_changes_dialog_open = 0;
    customize_owned_car_count = game_progress_count_owned_cars();
    mem_util_copy(&customize_record_before_edit, &customize_garage[customize_state.garage_slot], sizeof(MachineRecord));

    if (mode_prev_submode != SMD_CUST_MEMCARD_SAVE) {
        fade_begin(SCREEN_FADE_IN, 15, customize_disp_event_manager);
        customize_cleared_u32 = 0;
        if (customize_disp_event_id == -1) {
            av_frame_wait_draw_done();
            customize_disp_event_id = event_set("CD_PartsSelDisp", CD_PartsSelDisp, 0, 8);
        }
        customize_load_parts_cust_data();

        customize_panel.category = 0;
        customize_set_parts_from_garage_slot(customize_state.garage_slot, 1);
        parts_set_color_record(&customize_garage[customize_state.garage_slot]);
        customize_build_part_choices(0);
        if (!(customize_garage[customize_state.garage_slot].flags & MACHINE_FROM_PARTS)) {
            for (i = 0; i < 3; i++) {
                for (j = 0; j < 1; j++) {
                    u32 v = parts_get_default_color(customize_panel.parts[i].id, PART_COLOR_FIRST + j);

                    customize_panel.parts[i].colors[j] = v;
                    customize_garage[customize_state.garage_slot].parts[i].colors[j] = v;
                }
            }
        }
    }

    customize_next_submode = -1;
    customize_garage[customize_state.garage_slot].entrant.car = customize_state.garage_slot + 0x29;
    customize_garage[customize_state.garage_slot].entrant.part_count = 3;
    customize_scroll_to_selected_part(6);
    customize_garage[customize_state.garage_slot].flags |= MACHINE_IN_USE;
    customize_garage[customize_state.garage_slot].flags |= MACHINE_FROM_PARTS;
    n = 0;
    if (game_progress_is_car_owned(30) != 0) {
        customize_owned_cars[n++] = 30;
    }
    for (i = 0; i < 41; i++) {
        if (i != 30 && game_progress_is_car_owned(i) != 0) {
            customize_owned_cars[n++] = i;
        }
    }
    customize_owned_car_list_count = n;
    if (customize_garage[customize_state.garage_slot].entrant.emblem_count <= 4) {
        customize_setup_emb_projection();
        emb_projection_set_customize_selection(customize_panel.category, customize_part_models.machines, customize_panel.parts, 0);
        emb_projection_enable_draw();
        customize_parts_cust_dialog_active = 0;
    }
}

/* ==== customize_is_garage_slot_changed ==== */

s32 customize_is_garage_slot_changed(s16 index) {
    return memcmp(&customize_record_before_edit, &customize_garage[index], sizeof(MachineRecord)) != 0;
}

/* ==== customize_update_parts_cust ==== */

/* one frame of the parts page: the analog shoulders change the category, up and down the part of it, left and right
 * the machine. F-Zero AX (GFZJ8P Rev C, customize module, 0x90006624) has the same function: the counters and their
 * reuse, the wrap and clamp macros and the calls follow it. Its scrolling is a function of its own there (0x90005F70),
 * customize_scroll_to_selected_part here, and the machine list and the results 11 to 13 are GX's own. */
s16 customize_update_parts_cust(void) {
    s16 i;
    s16 controller;
    s16 step;
    s16 j;
    s16 tabStep;
    s16 result;
    s16 slot;
    s16 old;
    s16 lo;
    s16 hi;

    controller = customize_state.controller;
    slot = customize_state.garage_slot;
    result = 0;
    tabStep = 0;
    step = 0;

    if (PAD_BIT(pad_buttons[controller].repeat.analog, PAD_TRIGGER_L)) {
        tabStep = -1;
    }
    if (PAD_BIT(pad_buttons[controller].repeat.analog, PAD_TRIGGER_R)) {
        tabStep++;
    }
    if (tabStep != 0) {
        game_menu_frame_count = 0;
        sound_se_play(SE_MENU_MOVE);
        customize_panel.category = WRAP(customize_panel.category + tabStep, 0, 3);
    }

    if (customize_panel.category != 3) {
        if (PAD_BIT(pad_buttons[controller].repeat.buttons, PAD_UP) || PAD_BIT(pad_buttons[controller].repeat.analog, PAD_STICK_UP)) {
            step = -1;
        }
        if (PAD_BIT(pad_buttons[controller].repeat.buttons, PAD_DOWN) || PAD_BIT(pad_buttons[controller].repeat.analog, PAD_STICK_DOWN)) {
            step++;
        }

        for (i = 0; i < customize_panel.choices[customize_panel.category].count; i++) {
            if (customize_panel.choices[customize_panel.category].items[i] == customize_panel.parts[customize_panel.category].id) {
                break;
            }
        }
        old = i;
        i = CLAMP_LOW_FIRST(i + step, 0, customize_panel.choices[customize_panel.category].count - 1);
        customize_panel.parts[customize_panel.category].id = customize_panel.choices[customize_panel.category].items[i];
        customize_panel.variants[customize_panel.category] =
            parts_get_index_in_kind(customize_panel.parts[customize_panel.category].id, customize_panel.category);

        customize_garage_anim_counter = MIN(customize_garage_anim_counter + 1, 10);
        if (old != i || tabStep != 0) {
            customize_garage_anim_counter = 0;
            sound_se_play(SE_MENU_MOVE);
            game_menu_frame_count = 0;
            if (tabStep != 0) {
                customize_scroll_to_selected_part(6);
            }
            if (old != i) {
                for (j = 0; j < customize_panel.choices[customize_panel.category].count; j++) {
                    if (customize_panel.choices[customize_panel.category].items[j] == customize_panel.parts[customize_panel.category].id) {
                        break;
                    }
                }
                customize_panel.index = j;
                customize_get_visible_range(&lo, &hi, 6);
                if (customize_panel.index < lo || customize_panel.index > hi) {
                    customize_start_anim(step, 0, step * 10, CUSTOMIZE_ANIM_TAKES_INPUT | CUSTOMIZE_ANIM_SHOP_ROW);
                    customize_panel.scroll -= step;
                }
            }
        }

        for (i = 0; i < 3; i++) {
            for (j = 0; j < 1; j++) {
                customize_panel.parts[i].colors[j] = parts_get_default_color(customize_panel.parts[i].id, PART_COLOR_FIRST + j);
            }
        }
        if ((customize_record_before_edit.flags & MACHINE_IN_USE) && (customize_record_before_edit.flags & MACHINE_FROM_PARTS)) {
            for (i = 0; i < 3; i++) {
                if (customize_record_before_edit.parts[i].id == customize_panel.parts[i].id) {
                    mem_util_copy(customize_panel.parts[i].colors, customize_record_before_edit.parts[i].colors, sizeof(customize_panel.parts[i].colors));
                }
            }
        }
    } else {
        s16 selected;

        if (tabStep != 0) {
            customize_start_anim(1, 0, 10, CUSTOMIZE_ANIM_PARTS_OPEN);
            return 0;
        }
        if (PAD_BIT(pad_buttons[controller].repeat.buttons, PAD_LEFT) || PAD_BIT(pad_buttons[controller].repeat.analog, PAD_STICK_LEFT)) {
            step = -1;
        }
        if (PAD_BIT(pad_buttons[controller].repeat.buttons, PAD_RIGHT) || PAD_BIT(pad_buttons[controller].repeat.analog, PAD_STICK_RIGHT)) {
            step++;
        }
        if (step != 0) {
            sound_se_play(SE_MENU_MOVE);
            if (step < 0) {
                customize_start_anim(step, 0, step * 5, CUSTOMIZE_ANIM_TAKES_INPUT | CUSTOMIZE_ANIM_PARTS_ROW);
            } else {
                customize_start_anim(step, 0, step * 5, CUSTOMIZE_ANIM_TAKES_INPUT | CUSTOMIZE_ANIM_PARTS_COLUMN);
            }
        }
        for (i = 0; i < 41; i++) {
            if (customize_panel.car == customize_owned_cars[i]) {
                selected = i;
                break;
            }
        }
        do {
            selected = WRAP(selected + step, 0, customize_owned_car_list_count - 1);
        } while (!game_progress_is_car_owned(customize_owned_cars[selected]));
        customize_panel.car = customize_owned_cars[selected];
    }

    mem_util_copy(customize_garage[slot].parts, customize_panel.parts, sizeof(customize_panel.parts));
    customize_garage[slot].car = customize_panel.car;
    if (PAD_BIT(pad_buttons[controller].pressed.buttons, PAD_Y)) {
        result = 12;
        if (customize_is_garage_slot_changed(slot) == 1) {
            sound_se_play(SE_MENU_DECIDE);
        }
        customize_garage_anim_counter = 10;
    }
    if (PAD_BIT(pad_buttons[controller].pressed.buttons, PAD_START) || PAD_BIT(pad_buttons[controller].pressed.buttons, PAD_A)) {
        result = 11;
        if (customize_is_garage_slot_changed(slot) == 1) {
            sound_se_play(SE_MENU_DECIDE);
        } else {
            sound_se_play(SE_MENU_CANCEL);
        }
        customize_garage_anim_counter = 10;
    }
    if (PAD_BIT(pad_buttons[controller].pressed.buttons, PAD_B)) {
        result = 13;
        sound_se_play(SE_MENU_CANCEL);
        customize_garage_anim_counter = 10;
    }
    return result;
}

/* ==== customize_parts_cust_main ==== */

void customize_parts_cust_main(void) {
    s16 idx = customize_state.garage_slot;
    s16 ctrl = customize_state.controller;
    s16 result;

    customize_parts_cust_dialog_active = 1;
    if (customize_return_dialog_open != 0) {
        dialog_input(ctrl);
        if (PAD_BIT(pad_buttons[ctrl].pressed.buttons, PAD_A) || PAD_BIT(pad_buttons[ctrl].pressed.buttons, PAD_B)) {
            if (customize_dialog_choice == 0) {
                sound_se_play(SE_DIALOG_DECIDE);
                emb_projection_disable_draw();
                customize_next_submode = SMD_CUST_MEMCARD_SAVE;
                mode_set_draw_before_exit(1);
                customize_exit_submode = SMD_CUST_GARAGE;
                customize_set_after_save(customize_mark_garage_slot_custom);
                customize_state.flags |= CUSTOMIZE_KEEPS_PARTS_CUST;
            } else {
                sound_se_play(SE_DIALOG_CANCEL);
            }
            customize_return_dialog_open = 0;
        }
        customize_draw_dialog(customize_confirm_return_unsaved_texts);
    } else if (customize_save_parts_dialog_open != 0) {
        dialog_input(ctrl);
        if (PAD_BIT(pad_buttons[ctrl].pressed.buttons, PAD_A) || PAD_BIT(pad_buttons[ctrl].pressed.buttons, PAD_B)) {
            if (customize_dialog_choice == 0) {
                customize_garage_save_requested = 1;
                customize_next_submode = SMD_CUST_MEMCARD_SAVE;
                mode_set_draw_before_exit(1);
                customize_exit_submode = SMD_CUST_GARAGE;
                customize_set_after_save(customize_mark_garage_slot_custom);
                customize_state.flags |= CUSTOMIZE_KEEPS_PARTS_CUST;
                emb_projection_disable_draw();
                customize_remove_changed_part_emblems(&customize_garage[idx], &customize_record_before_edit);
                sound_se_play(SE_DIALOG_DECIDE);
            } else {
                sound_se_play(SE_DIALOG_CANCEL);
            }
            customize_save_parts_dialog_open = 0;
        }
        customize_draw_dialog(customize_confirm_save_parts_texts);
    } else if (customize_save_changes_dialog_open != 0) {
        dialog_input(ctrl);
        if (PAD_BIT(pad_buttons[ctrl].pressed.buttons, PAD_A) || PAD_BIT(pad_buttons[ctrl].pressed.buttons, PAD_B)) {
            if (customize_dialog_choice == 0) {
                customize_garage_save_requested = 1;
                customize_next_submode = SMD_CUST_MEMCARD_SAVE;
                mode_set_draw_before_exit(1);
                customize_exit_submode = SMD_CUST_PARTS_CUST;
                customize_set_after_save(customize_mark_garage_slot_custom);
                customize_state.flags |= CUSTOMIZE_KEEPS_PARTS_CUST;
                emb_projection_disable_draw();
                customize_remove_changed_part_emblems(&customize_garage[idx], &customize_record_before_edit);
                sound_se_play(SE_DIALOG_DECIDE);
            } else {
                sound_se_play(SE_DIALOG_CANCEL);
            }
            customize_save_changes_dialog_open = 0;
        }
        customize_draw_dialog(customize_confirm_save_changes_texts);
    } else {
        customize_parts_cust_dialog_active = 0;
        if (customize_next_submode == -1) {
            fade_is_active();
        }
        if (customize_input_blocked()) {
            return;
        }
        if (customize_next_submode != -1) {
            customize_change_submode();
            return;
        }
        FixCameraExec(&customize_camera);
        result = customize_update_parts_cust();
        if (result == 13) {
            if (customize_is_garage_slot_changed(idx) == 1) {
                customize_dialog_choice = 1;
                customize_return_dialog_open = 1;
            } else {
                customize_next_submode = SMD_CUST_GARAGE;
                mode_set_draw_before_exit(1);
            }
            return;
        }
        if (result == 12 && customize_is_garage_slot_changed(idx) == 1) {
            customize_dialog_choice = 1;
            customize_save_changes_dialog_open = 1;
            return;
        }
        if (result == 11) {
            if (customize_is_garage_slot_changed(idx) == 1) {
                customize_dialog_choice = 1;
                customize_save_parts_dialog_open = 1;
            } else {
                customize_next_submode = SMD_CUST_GARAGE;
                mode_set_draw_before_exit(1);
            }
            return;
        }
        if (customize_panel.category < 3) {
            if (PAD_BIT(pad_buttons[customize_state.controller].held.buttons, PAD_X)) {
                emb_projection_set_customize_selection(customize_panel.category, customize_part_models.machines, customize_panel.parts, 1);
            } else {
                emb_projection_set_customize_selection(customize_panel.category, customize_part_models.machines, customize_panel.parts, 0);
            }
        }
        if (result == -1) {
            if (customize_is_garage_slot_changed(idx) == 1) {
                customize_remove_changed_part_emblems(&customize_garage[idx], &customize_record_before_edit);
                customize_garage_save_requested = 1;
            }
            emb_projection_disable_draw();
            customize_next_submode = SMD_CUST_MEMCARD_SAVE;
            mode_set_draw_before_exit(1);
            customize_exit_submode = SMD_CUST_GARAGE;
            customize_set_after_save(customize_mark_garage_slot_custom);
            customize_state.flags |= CUSTOMIZE_KEEPS_PARTS_CUST;
        } else {
            switch (result) {
            case 7:
                if (customize_is_garage_slot_changed(idx) == 1) {
                    customize_garage_save_requested = 1;
                }
                customize_next_submode = SMD_CUST_MEMCARD_SAVE;
                mode_set_draw_before_exit(1);
                customize_exit_submode = SMD_CUST_PARTS_CUST;
                customize_set_after_save(customize_mark_garage_slot_custom);
                customize_state.flags |= CUSTOMIZE_KEEPS_PARTS_CUST;
                emb_projection_disable_draw();
                break;
            case 9:
                customize_next_submode = SMD_CUST_PARTS_CUST;
                emb_projection_disable_draw();
                fade_begin(SCREEN_FADE_OUT, 15, customize_disp_event_manager);
                customize_cleared_u32 = 0;
                break;
            case 8:
                customize_next_submode = SMD_CUST_COLCH_MENU;
                emb_projection_disable_draw();
                fade_begin(SCREEN_FADE_OUT, 15, customize_disp_event_manager);
                customize_cleared_u32 = 0;
                break;
            case 10:
                customize_next_submode = SMD_CUST_PILOT_SEL;
                emb_projection_disable_draw();
                fade_begin(SCREEN_FADE_OUT, 15, customize_disp_event_manager);
                customize_cleared_u32 = 0;
                break;
            }
        }
    }
}

/* ==== customize_free_parts_cust_data ==== */

void customize_free_parts_cust_data(void) {
    if (customize_parts_archive != -1) {
        archive_set_enabled(1);
        ArchiveSetCurrent(customize_parts_archive);
    }
    parts_free_cars(customize_part_models.machines[0], 25);
    archive_set_enabled(0);
    if (customize_parts_archive != -1) {
        ArchiveFreeARC(customize_parts_archive);
    }
    customize_parts_archive = -1;
    customize_free_pilot_bitmaps();
}

/* ==== customize_parts_cust_exit ==== */

void customize_parts_cust_exit(void) {
    if ((customize_state.flags & CUSTOMIZE_KEEPS_PARTS_CUST) == 0) {
        customize_free_parts_cust_data();
        customize_remove_disp_event();
        parts_set_color_record(0);
    }
    customize_free_emb_projection();
    emb_projection_set_customize_selection(0, 0, 0, 0);
}

/* ==== customize_load_selected_machine ==== */

void customize_load_selected_machine(void) {
    customize_load_garage_machine(customize_state.garage_slot);
}

/* ==== customize_colch_menu_init ==== */

void customize_colch_menu_init(void) {
    s16 idx;
    MachineRecord *record;
    u8 i;

    idx = customize_state.garage_slot;
    customize_return_dialog_open = 0;
    customize_save_parts_dialog_open = 0;
    customize_save_changes_dialog_open = 0;
    customize_garage[idx].flags |= MACHINE_IN_USE;
    customize_garage[idx].flags |= MACHINE_FROM_PARTS;
    customize_set_parts_from_garage_slot(idx, 0);
    mem_util_copy(customize_garage[customize_state.garage_slot].parts, customize_panel.parts, sizeof(customize_panel.parts));
    customize_garage[customize_state.garage_slot].car = customize_panel.car;
    if (mode_prev_submode != SMD_CUST_MEMCARD_SAVE) {
        customize_load_garage_machine(customize_state.garage_slot);
        if (customize_disp_event_id == -1) {
            av_frame_wait_draw_done();
            customize_disp_event_id = event_set("CD_ColChgDisp", CD_ColChgDisp, 0, 8);
        }
        fade_begin(SCREEN_FADE_IN, 15, customize_disp_event_manager);
        customize_cleared_u32 = 0;
    }
    customize_menu_exit_delay[0] = -1;
    customize_panel.category = 0;
    customize_panel.channel = 0;
    customize_panel.sel[0] = 0;
    customize_panel.sel[1] = 0;
    customize_panel.sel[2] = 0;
    parts_set_color_record(&customize_garage[customize_state.garage_slot]);
    customize_next_submode = -1;
    i = customize_state.garage_slot;
    customize_emb_car_entry = alloc_from_heap(__OSCurrHeap, sizeof(Car), "customize.c", VERSION_SELECT(0x108F, 0x10B4, 0x1045));
    customize_emb_car_parts = alloc_from_heap(__OSCurrHeap, sizeof(MachineParts), "customize.c", VERSION_SELECT(0x1090, 0x10B5, 0x1046));
    customize_clear_emb_car();
    mem_util_copy(customize_emb_car_entry->parts, customize_garage_part_models[i], sizeof(MachineParts));
    customize_emb_car_entry->flags = CAR_FLAG_CUSTOM;
    record = &customize_garage[i];
    customize_emb_car_entry->emblem_models = car_load_emblem_models(record, 2);
    customize_garage_projections[i].count = 4;
    customize_emb_car_entry->lod = CARLOD_MHI;
    customize_garage_projections[i].car = customize_emb_car_entry;
    customize_garage_projections[i].render = emb_projection_draw_depth_part;
    customize_garage_projections[i].draw = emb_projection_draw_part;
    customize_garage_projections[i].can_draw = emb_projection_can_draw_model;
    customize_garage_projections[i].should_skip = 0;
    customize_garage_projections[i].flags = PROJECTION_ALWAYS;
    emb_projection_setup_machine(record, &customize_garage_projections[i]);
    emb_projection_enable_draw();
}

/* ==== customize_update_colch_menu ==== */

/* one frame of the colour page: the analog shoulders change the part, up and down the channel, the stick and left and
 * right its value. F-Zero AX (GFZJ8P Rev C, customize module, 0x900074B4) has the same function; there too `part`, the
 * step among a part's colours, stays 0: every part has one. */
s32 customize_update_colch_menu(void) {
    MachineRecord *save;
    s16 new_color_value;
    s16 index;
    s16 value;
    s32 result;
    s16 slot;
    s16 lr;
    s16 color_step;
    s16 ud;
    s16 fine;
    s16 i;
    u32 *color;
    s16 got;

    result = 0;
    lr = 0;
    color_step = 0;
    ud = 0;
    fine = 0;
    slot = customize_state.garage_slot;
    index = customize_state.controller;
    customize_garage_anim_counter = MIN(customize_garage_anim_counter + 1, 10);

    if (PAD_BIT(pad_buttons[index].repeat.analog, PAD_TRIGGER_L)) {
        lr = -1;
    }
    if (PAD_BIT(pad_buttons[index].repeat.analog, PAD_TRIGGER_R)) {
        lr++;
    }
    if (PAD_BIT(pad_buttons[index].repeat.buttons, PAD_UP) || PAD_BIT(pad_buttons[index].repeat.analog, PAD_STICK_UP)) {
        ud--;
        sound_se_play(SE_MENU_MOVE);
        game_menu_frame_count = 0;
    }
    if (PAD_BIT(pad_buttons[index].repeat.buttons, PAD_DOWN) || PAD_BIT(pad_buttons[index].repeat.analog, PAD_STICK_DOWN)) {
        ud++;
        sound_se_play(SE_MENU_MOVE);
        game_menu_frame_count = 0;
    }
    value = 3.375 * pad_axis_values[index].stickX;
    if (PAD_BIT(pad_buttons[index].repeat.buttons, PAD_LEFT)) {
        fine = -1;
    }
    if (PAD_BIT(pad_buttons[index].repeat.buttons, PAD_RIGHT)) {
        fine++;
    }
    value += fine;

    if (lr != 0) {
        game_menu_frame_count = 0;
        sound_se_play(SE_MENU_MOVE);
        customize_panel.category = WRAP(customize_panel.category + lr, 0, 2);
    }

    do {
        customize_panel.sel[customize_panel.category] = WRAP(customize_panel.sel[customize_panel.category] + color_step, 0, 0);
    } while (parts_get_color_byte(customize_panel.parts[customize_panel.category].colors[customize_panel.sel[customize_panel.category]], 3) == 0xFF);

    customize_panel.channel = WRAP(customize_panel.channel + ud, 0, 2);
    color = &customize_panel.parts[customize_panel.category].colors[customize_panel.sel[customize_panel.category]];
    got = parts_get_color_byte(*color, customize_panel.channel);
    new_color_value = CLAMP_LOW_FIRST(got + value, 0, 0xFF);
    parts_set_color_byte(color, customize_panel.channel, new_color_value);

    if (customize_prev_color_value > new_color_value) {
        for (i = 0; i < customize_prev_color_value - new_color_value; i++) {
            if ((new_color_value - i) % 10 == 0) {
                sound_se_play(SE_MENU_TICK);
            }
        }
    } else if (customize_prev_color_value < new_color_value) {
        for (i = 0; i < new_color_value - customize_prev_color_value; i++) {
            if ((new_color_value - i) % 10 == 0) {
                sound_se_play(SE_MENU_TICK);
            }
        }
    }
    customize_prev_color_value = new_color_value;

    save = &customize_garage[slot];
    mem_util_copy(save->parts, customize_panel.parts, sizeof(customize_panel.parts));

    if (PAD_BIT(pad_buttons[index].pressed.buttons, PAD_B)) {
        result = 13;
        sound_se_play(SE_MENU_CANCEL);
    }
    if (PAD_BIT(pad_buttons[index].pressed.buttons, PAD_Y)) {
        result = 12;
        if (customize_is_garage_slot_changed(slot) == 1) {
            sound_se_play(SE_MENU_DECIDE);
        }
    }
    if (PAD_BIT(pad_buttons[index].pressed.buttons, PAD_START) || PAD_BIT(pad_buttons[index].pressed.buttons, PAD_A)) {
        result = 11;
        if (customize_is_garage_slot_changed(slot) == 1) {
            sound_se_play(SE_MENU_DECIDE);
        } else {
            sound_se_play(SE_MENU_CANCEL);
        }
    }
    return result;
}

/* ==== customize_colch_menu_main ==== */


/* Draws the dialog text MSG with the current save slot name. */
#define DIALOG_DRAW(MSGTBL)                             \
    do {                                                \
        CUSTOMIZE_CONFIRM_PANEL();                                    \
        customize_draw_card_dialog_text((MSGTBL)[main_language], 220.0f); \
        customize_draw_yes_no(&customize_dialog_choice);                     \
    } while (0)

void customize_colch_menu_main(void) {
    s16 idx;
    s16 ctrl;
    s32 result;
    idx = customize_state.garage_slot;
    ctrl = customize_state.controller;

    if (customize_return_dialog_open != 0) {
        dialog_input(ctrl);
        if (PAD_BIT(pad_buttons[ctrl].pressed.buttons, PAD_A) || PAD_BIT(pad_buttons[ctrl].pressed.buttons, PAD_B)) {
            if (customize_dialog_choice == 0) {
                customize_next_submode = SMD_CUST_MEMCARD_SAVE;
                mode_set_draw_before_exit(1);
                emb_projection_disable_draw();
                customize_exit_submode = SMD_CUST_GARAGE;
                customize_set_after_save(customize_mark_garage_slot_custom);
                customize_state.flags |= CUSTOMIZE_KEEPS_COLCH_MENU;
                emb_projection_disable_draw();
                sound_se_play(SE_DIALOG_DECIDE);
            } else {
                sound_se_play(SE_DIALOG_CANCEL);
            }
            customize_return_dialog_open = 0;
        }
        DIALOG_DRAW(customize_confirm_return_unsaved_texts);
    } else if (customize_save_parts_dialog_open != 0) {
        dialog_input(ctrl);
        if (PAD_BIT(pad_buttons[ctrl].pressed.buttons, PAD_A) || PAD_BIT(pad_buttons[ctrl].pressed.buttons, PAD_B)) {
            if (customize_dialog_choice == 0) {
                customize_garage_save_requested = 1;
                customize_next_submode = SMD_CUST_MEMCARD_SAVE;
                mode_set_draw_before_exit(1);
                emb_projection_disable_draw();
                customize_exit_submode = SMD_CUST_GARAGE;
                customize_set_after_save(customize_mark_garage_slot_custom);
                customize_state.flags |= CUSTOMIZE_KEEPS_COLCH_MENU;
                emb_projection_disable_draw();
                sound_se_play(SE_DIALOG_DECIDE);
            } else {
                sound_se_play(SE_DIALOG_CANCEL);
            }
            customize_save_parts_dialog_open = 0;
        }
        DIALOG_DRAW(customize_confirm_save_color_texts);
    } else if (customize_save_changes_dialog_open != 0) {
        dialog_input(ctrl);
        if (PAD_BIT(pad_buttons[ctrl].pressed.buttons, PAD_A) || PAD_BIT(pad_buttons[ctrl].pressed.buttons, PAD_B)) {
            if (customize_dialog_choice == 0) {
                customize_garage_save_requested = 1;
                customize_next_submode = SMD_CUST_MEMCARD_SAVE;
                mode_set_draw_before_exit(1);
                emb_projection_disable_draw();
                customize_exit_submode = SMD_CUST_COLCH_MENU;
                customize_set_after_save(customize_mark_garage_slot_custom);
                customize_state.flags |= CUSTOMIZE_KEEPS_COLCH_MENU;
                sound_se_play(SE_DIALOG_DECIDE);
            } else {
                sound_se_play(SE_DIALOG_CANCEL);
            }
            customize_save_changes_dialog_open = 0;
        }
        DIALOG_DRAW(customize_confirm_save_changes_texts);
    } else {
        if (customize_next_submode == -1) {
            fade_is_active();
        }
        if (!customize_input_blocked()) {
            if (customize_next_submode != -1) {
                customize_change_submode();
            } else {
                FixCameraExec(&customize_camera);
                result = customize_update_colch_menu();
                if ((s16)result == 13) {
                    if (customize_is_garage_slot_changed(idx) == 1) {
                        customize_dialog_choice = 1;
                        customize_return_dialog_open = 1;
                    } else {
                        customize_next_submode = SMD_CUST_GARAGE;
                        mode_set_draw_before_exit(1);
                    }
                } else if ((s16)result == 12 &&
                           customize_is_garage_slot_changed(idx) == 1) {
                    customize_dialog_choice = 1;
                    customize_save_changes_dialog_open = 1;
                } else if ((s16)result == 11) {
                    if (customize_is_garage_slot_changed(idx) == 1) {
                        customize_dialog_choice = 1;
                        customize_save_parts_dialog_open = 1;
                    } else {
                        customize_next_submode = SMD_CUST_GARAGE;
                        mode_set_draw_before_exit(1);
                    }
                } else if ((s16)result == -1) {
                    if (customize_is_garage_slot_changed(idx) == 1) {
                        customize_garage_save_requested = 1;
                    }
                    emb_projection_disable_draw();
                    customize_next_submode = SMD_CUST_MEMCARD_SAVE;
                    mode_set_draw_before_exit(1);
                    customize_exit_submode = SMD_CUST_GARAGE;
                    customize_set_after_save(customize_mark_garage_slot_custom);
                    customize_state.flags |= CUSTOMIZE_KEEPS_COLCH_MENU;
                } else {
                    switch ((s16)result) {
                    case 7:
                        if (customize_is_garage_slot_changed(idx) == 1) {
                            customize_garage_save_requested = 1;
                        }
                        customize_next_submode = SMD_CUST_MEMCARD_SAVE;
                        mode_set_draw_before_exit(1);
                        emb_projection_disable_draw();
                        customize_exit_submode = SMD_CUST_COLCH_MENU;
                        customize_set_after_save(customize_mark_garage_slot_custom);
                        customize_state.flags |= CUSTOMIZE_KEEPS_COLCH_MENU;
                        break;
                    case 9:
                        customize_next_submode = SMD_CUST_PARTS_CUST;
                        emb_projection_disable_draw();
                        fade_begin(SCREEN_FADE_OUT, 15, customize_disp_event_manager);
                        customize_cleared_u32 = 0;
                        break;
                    case 8:
                        customize_next_submode = SMD_CUST_COLCH_MENU;
                        emb_projection_disable_draw();
                        fade_begin(SCREEN_FADE_OUT, 15, customize_disp_event_manager);
                        customize_cleared_u32 = 0;
                        break;
                    }
                }
            }
        }
    }
}

/* ==== customize_free_selected_machine ==== */

void customize_free_selected_machine(void) {
    customize_free_garage_machine(customize_state.garage_slot);
}

/* ==== customize.c ==== */

void customize_colch_menu_exit(void) {
    if ((customize_state.flags & CUSTOMIZE_KEEPS_COLCH_MENU) == 0) {
        customize_free_garage_machine(customize_state.garage_slot);
        parts_set_color_record(0);
        customize_remove_disp_event();
    }
    if (customize_emb_car_entry->emblem_models != 0) {
        car_free_emblem_models(customize_emb_car_entry);
    }
    if (customize_emb_car_entry != 0) {
        alloc_free_to_heap(__OSCurrHeap, customize_emb_car_entry, "customize.c", VERSION_SELECT(0x11b3, 0x11D8, 0x1169));
    }
    if (customize_emb_car_parts != 0) {
        alloc_free_to_heap(__OSCurrHeap, customize_emb_car_parts, "customize.c", VERSION_SELECT(0x11b5, 0x11DA, 0x116B));
    }
    customize_emb_car_entry = 0;
    customize_emb_car_parts = 0;
}

void customize_car_shop_menu_init(void) {
    s16 port;
    s16 first_row;
    s16 last_row;
    s16 column;
    s16 row;

    port = customize_state.controller;
    customize_load_car_models();

    if (customize_disp_event_id == -1) {
        av_frame_wait_draw_done();
        customize_disp_event_id = event_set("CD_CarShopDisp", CD_CarShopDisp, 0, 8);
    }
    fade_begin(SCREEN_FADE_IN, 15, customize_disp_event_manager);
    customize_cleared_u32 = 0;
    car_map_init_car_shop(customize_car_shop_map, 42, customize_car_map_cells[0], 7, 7);
    race_select.port = port;
    customize_panel.scroll = 0;
    if (customize_cursor_car == -1) {
        customize_cursor_car = 1;
    } else {
        do {
            car_map_find_car(&column, &row, customize_cursor_car, 0, customize_car_map_cells[0], 7, 7);
            first_row = -customize_panel.scroll;
            last_row = first_row + 2;
            if (column < first_row || column > last_row) {
                customize_panel.scroll--;
            }
        } while (column < first_row || column > last_row);
    }

    customize_next_submode = -1;
    bitmap_load(IMAGE_GROUP_CARNAME_RGAZE);
    bitmap_load(IMAGE_GROUP_CARNAME_WCAT);
    bitmap_load(IMAGE_GROUP_CARNAME_GFOX);
    bitmap_load(IMAGE_GROUP_CARNAME_ITIGER);
    bitmap_load(IMAGE_GROUP_CARNAME_FSTING);
    bitmap_load(IMAGE_GROUP_CARNAME_WGOOSE);
    bitmap_load(IMAGE_GROUP_CARNAME_BFALCON);
    bitmap_load(IMAGE_GROUP_CARNAME_DCLAW);
    bitmap_load(IMAGE_GROUP_CARNAME_GSTAR);
    bitmap_load(IMAGE_GROUP_CARNAME_LWY);
    bitmap_load(IMAGE_GROUP_CARNAME_MWOLF);
    bitmap_load(IMAGE_GROUP_CARNAME_SPIRA);
    bitmap_load(IMAGE_GROUP_CARNAME_DANC);
    bitmap_load(IMAGE_GROUP_CARNAME_AROBIN);
    bitmap_load(IMAGE_GROUP_CARNAME_BFANG);
    bitmap_load(IMAGE_GROUP_CARNAME_SPHAN);
    bitmap_load(IMAGE_GROUP_CARNAME_GPAN);
    bitmap_load(IMAGE_GROUP_CARNAME_HSPEED);
    bitmap_load(IMAGE_GROUP_CARNAME_SANG);
    bitmap_load(IMAGE_GROUP_CARNAME_KMETE);
    bitmap_load(IMAGE_GROUP_CARNAME_QMETE);
    bitmap_load(IMAGE_GROUP_CARNAME_TNORI);
    bitmap_load(IMAGE_GROUP_CARNAME_NTHUN);
    bitmap_load(IMAGE_GROUP_CARNAME_WBOAR);
    bitmap_load(IMAGE_GROUP_CARNAME_HHAWK);
    bitmap_load(IMAGE_GROUP_CARNAME_WWASP);
    bitmap_load(IMAGE_GROUP_CARNAME_MTY);
    bitmap_load(IMAGE_GROUP_CARNAME_MHURR);
    bitmap_load(IMAGE_GROUP_CARNAME_CBEAR);
    bitmap_load(IMAGE_GROUP_CARNAME_BBULL);
    bitmap_load(IMAGE_GROUP_CARNAME_DARKS);
    bitmap_load(IMAGE_GROUP_CARNAME_FATS);
    bitmap_load(IMAGE_GROUP_CARNAME_SCARP);
    bitmap_load(IMAGE_GROUP_CARNAME_PINKS);
    bitmap_load(IMAGE_GROUP_CARNAME_MGULL);
    bitmap_load(IMAGE_GROUP_CARNAME_SRAT);
    bitmap_load(IMAGE_GROUP_CARNAME_SMOON);
    bitmap_load(IMAGE_GROUP_CARNAME_PRABBIT);
    bitmap_load(IMAGE_GROUP_CARNAME_GTAXI);
    bitmap_load(IMAGE_GROUP_CARNAME_RROCK);
    bitmap_load(IMAGE_GROUP_CARNAME_RAINP);
    bitmap_load(IMAGE_GROUP_SHOP);
    customize_shop_purchase_done = 0;
}

s16 customize_update_car_shop_menu(void) {
    s16 port;
    s16 dy;
    s16 dx;
    s16 prev;
    s32 found;
    s16 i;
    s16 row;
    s16 col;
    s16 first_row;
    s16 last_row;
    u32 money;
    s16 car;
    s16 cost;
    s16 row2;
    s16 col2;

    port = customize_state.controller;
    prev = customize_cursor_car;
    dy = 0;
    dx = 0;
    found = 0;
    for (i = 0; i < 41; i++) {
        if ((car_get_kind_flags(i) & CAR_KIND_AX) && game_progress_is_car_owned_or_in_shop(i)) {
            found = 1;
            break;
        }
    }

    if (PAD_BIT(pad_buttons[port].repeat.buttons, PAD_UP) || PAD_BIT(pad_buttons[port].repeat.analog, PAD_STICK_UP)) {
        dy = -1;
    }
    if (PAD_BIT(pad_buttons[port].repeat.buttons, PAD_DOWN) || PAD_BIT(pad_buttons[port].repeat.analog, PAD_STICK_DOWN)) {
        dy++;
    }
    if (PAD_BIT(pad_buttons[port].repeat.buttons, PAD_LEFT) || PAD_BIT(pad_buttons[port].repeat.analog, PAD_STICK_LEFT)) {
        dx = -1;
    }
    if (PAD_BIT(pad_buttons[port].repeat.buttons, PAD_RIGHT) || PAD_BIT(pad_buttons[port].repeat.analog, PAD_STICK_RIGHT)) {
        dx++;
    }

    if (dx != 0 || dy != 0) {
        customize_cursor_car = car_map_move_cursor_no_wrap(customize_cursor_car, dy, dx, customize_car_map_cells[0], 7, 7);
        if (!found) {
            if (customize_cursor_car == 24 && dy > 0 && prev == customize_cursor_car) {
                customize_cursor_car = 30;
            }
        } else {
            if (((u16)(customize_cursor_car - 34) <= 3 || customize_cursor_car == 38) && dy > 0 && prev == customize_cursor_car) {
                customize_cursor_car = 40;
            }
        }
    }

    if (prev != customize_cursor_car) {
        sound_se_play(SE_MENU_MOVE);
    }
    car_map_find_car(&row, &col, customize_cursor_car, 0, customize_car_map_cells[0], 7, 7);
    first_row = -customize_panel.scroll;
    last_row = first_row + 2;
    if (row < first_row || row > last_row) {
        customize_start_anim(dy, 0, dy * 10, CUSTOMIZE_ANIM_ROWS);
        customize_panel.scroll -= dy;
    }

    if (PAD_BIT(pad_buttons[port].pressed.buttons, PAD_A)) {
        car = customize_cursor_car;
        cost = car_get_cost(car);
        if (game_progress_is_car_owned_or_in_shop(car) != 0 && game_progress_is_car_owned(car) == 0 &&
            (money = game_progress.tickets) >= cost) {
            game_progress.tickets = money - cost;
            game_progress_set_car_owned(car);
            customize_game_save_requested = 1;
            car_map_find_car(&row2, &col2, car, 0, customize_car_map_cells[0], 7, 7);
            customize_car_map_cells[row2][col2].flags |= CELL_OWNED;
            sound_se_play(SE_MENU_DECIDE);
            customize_shop_purchase_done = 1;
        } else {
            sound_se_play(SE_SHOP_REFUSED);
        }
    }

    if (PAD_BIT(pad_buttons[port].pressed.buttons, PAD_B)) {
        sound_se_play(SE_MENU_CANCEL);
        return -1;
    }
    return 0;
}

void customize_car_shop_menu_main(void) {
    if (customize_next_submode == -1) {
        fade_is_active();
    }

    if (!customize_input_blocked()) {
        if (customize_next_submode != -1) {
            customize_change_submode();
        } else if (customize_update_car_shop_menu() == -1) {
            fade_begin(SCREEN_FADE_OUT, 15, customize_disp_event_manager);
            customize_cleared_u32 = 0;
            customize_next_submode = SMD_CUST_SHOP_TOP;
        }
    }
}

void customize_car_shop_menu_exit(void) {
    if (customize_game_save_requested != 0 && customize_shop_purchase_done != 0) {
        game_progress_clear_new_cars();
    }
    customize_free_car_models();
    customize_remove_disp_event();
    bitmap_free(IMAGE_GROUP_CARNAME_RGAZE);
    bitmap_free(IMAGE_GROUP_CARNAME_WCAT);
    bitmap_free(IMAGE_GROUP_CARNAME_GFOX);
    bitmap_free(IMAGE_GROUP_CARNAME_ITIGER);
    bitmap_free(IMAGE_GROUP_CARNAME_FSTING);
    bitmap_free(IMAGE_GROUP_CARNAME_WGOOSE);
    bitmap_free(IMAGE_GROUP_CARNAME_BFALCON);
    bitmap_free(IMAGE_GROUP_CARNAME_DCLAW);
    bitmap_free(IMAGE_GROUP_CARNAME_GSTAR);
    bitmap_free(IMAGE_GROUP_CARNAME_LWY);
    bitmap_free(IMAGE_GROUP_CARNAME_MWOLF);
    bitmap_free(IMAGE_GROUP_CARNAME_SPIRA);
    bitmap_free(IMAGE_GROUP_CARNAME_DANC);
    bitmap_free(IMAGE_GROUP_CARNAME_AROBIN);
    bitmap_free(IMAGE_GROUP_CARNAME_BFANG);
    bitmap_free(IMAGE_GROUP_CARNAME_SPHAN);
    bitmap_free(IMAGE_GROUP_CARNAME_GPAN);
    bitmap_free(IMAGE_GROUP_CARNAME_HSPEED);
    bitmap_free(IMAGE_GROUP_CARNAME_SANG);
    bitmap_free(IMAGE_GROUP_CARNAME_KMETE);
    bitmap_free(IMAGE_GROUP_CARNAME_QMETE);
    bitmap_free(IMAGE_GROUP_CARNAME_TNORI);
    bitmap_free(IMAGE_GROUP_CARNAME_NTHUN);
    bitmap_free(IMAGE_GROUP_CARNAME_WBOAR);
    bitmap_free(IMAGE_GROUP_CARNAME_HHAWK);
    bitmap_free(IMAGE_GROUP_CARNAME_WWASP);
    bitmap_free(IMAGE_GROUP_CARNAME_MTY);
    bitmap_free(IMAGE_GROUP_CARNAME_MHURR);
    bitmap_free(IMAGE_GROUP_CARNAME_CBEAR);
    bitmap_free(IMAGE_GROUP_CARNAME_BBULL);
    bitmap_free(IMAGE_GROUP_CARNAME_DARKS);
    bitmap_free(IMAGE_GROUP_CARNAME_FATS);
    bitmap_free(IMAGE_GROUP_CARNAME_SCARP);
    bitmap_free(IMAGE_GROUP_CARNAME_PINKS);
    bitmap_free(IMAGE_GROUP_CARNAME_MGULL);
    bitmap_free(IMAGE_GROUP_CARNAME_SRAT);
    bitmap_free(IMAGE_GROUP_CARNAME_SMOON);
    bitmap_free(IMAGE_GROUP_CARNAME_PRABBIT);
    bitmap_free(IMAGE_GROUP_CARNAME_GTAXI);
    bitmap_free(IMAGE_GROUP_CARNAME_RROCK);
    bitmap_free(IMAGE_GROUP_CARNAME_RAINP);
    bitmap_free(IMAGE_GROUP_SHOP);
}

void customize_remove_changed_part_emblems(MachineRecord *record, MachineRecord *saved) {
    u8 i;
    u8 j;

    for (i = 0; i < 3; i++) {
        if (saved->parts[i].id != customize_panel.parts[i].id) {
            for (j = 0; j < 4; j++) {
                if ((record->emblems[j].flags & EMBLEM_IN_USE) != 0 && record->emblems[j].part == i) {
                    mem_util_set(&record->emblems[j], 0, sizeof(MachineEmblem));
                }
            }
            emb_projection_disable_draw();
            emb_projection_clear_work(&customize_garage_projections[customize_state.garage_slot], 1);
        }
    }
}

void customize_setup_emb_projection(void) {
    MachineRecord *record;
    u8 idx;
    u8 i;

    idx = customize_state.garage_slot;
    customize_emb_car_entry = alloc_from_heap(__OSCurrHeap, sizeof(Car), "customize.c", VERSION_SELECT(0x1281, 0x12A6, 0x1237));
    customize_emb_car_parts = alloc_from_heap(__OSCurrHeap, sizeof(MachineParts), "customize.c", VERSION_SELECT(0x1282, 0x12A7, 0x1238));
    customize_clear_emb_car();
    record = &customize_garage[idx];
    for (i = 0; i < 3; i++) {
        mem_util_copy(&customize_emb_car_parts[i], &customize_part_models.machines[record->parts[i].id - i * 25][i], sizeof(CarPart));
    }
    customize_emb_car_entry->flags = CAR_FLAG_CUSTOM;
    customize_emb_car_entry->emblem_models = car_load_emblem_models(record, 2);
    customize_garage_projections[idx].count = 4;
    customize_emb_car_entry->lod = CARLOD_MHI;
    customize_garage_projections[idx].car = customize_emb_car_entry;
    customize_garage_projections[idx].render = emb_projection_draw_depth_part;
    customize_garage_projections[idx].draw = emb_projection_draw_customize_part;
    customize_garage_projections[idx].can_draw = emb_projection_can_draw_model;
    customize_garage_projections[idx].should_skip = 0;
    customize_garage_projections[idx].flags = PROJECTION_ALWAYS;
    emb_projection_setup_machine(record, &customize_garage_projections[idx]);
}

void customize_free_emb_projection(void) {
    if (customize_emb_car_entry != 0) {
        car_free_emblem_models(customize_emb_car_entry);
    }
    if (customize_emb_car_parts != 0) {
        alloc_free_to_heap(__OSCurrHeap, customize_emb_car_parts, "customize.c", VERSION_SELECT(0x12ad, 0x12D2, 0x1263));
    }
    if (customize_emb_car_entry != 0) {
        alloc_free_to_heap(__OSCurrHeap, customize_emb_car_entry, "customize.c", VERSION_SELECT(0x12af, 0x12D4, 0x1265));
    }
    customize_emb_car_entry = 0;
    customize_emb_car_parts = 0;
}

void customize_start_anim(s16 step, s16 start, s16 end, u32 flags) {
    customize_state.status = 0;
    customize_state.status |= CUSTOMIZE_ANIM_ACTIVE;
    customize_state.status |= flags;
    customize_state.anim_step = step;
    customize_state.anim_pos = start;
    customize_state.anim_end = end;
}

void customize_update_anim(void) {
    if (!(customize_state.status & CUSTOMIZE_ANIM_ACTIVE)) {
        return;
    }
    customize_state.anim_pos += customize_state.anim_step;
    if ((customize_state.anim_step > 0 && customize_state.anim_pos >= customize_state.anim_end) ||
        (customize_state.anim_step < 0 && customize_state.anim_pos <= customize_state.anim_end)) {
        customize_state.status = 0;
    }
}

