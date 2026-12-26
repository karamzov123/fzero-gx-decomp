/* Options mode: controllers, sound, screen and memory card manager. */
#include "game/controller_kind.h"
#include "game/rumble.h"
#include "game/sound_id.h"
#include "dolphin/gx/GXEnum.h"
#include "game/sprite_flags.h"
#include "game/image_id.h"
#include "game/flag_bit.h"
#include "rel/main_rel/sprite_api.h"
#include "dol/av.h"
#include "rel/main_rel/memcard_api.h"
#include "dolphin/gx/GXInternal.h"
#include "sofdec/adx_lib.h"
#include "rel/option/option_step_selection_api.h"
#include "rel/main_rel/ranking_d_api.h"
#include "rel/main_rel/_prolog_b_api.h"
#include "rel/main_rel/_prolog_c_api.h"
#include "rel/main_rel/_prolog_d_api.h"
#include "rel/main_rel/game_b_api.h"
#include "rel/main_rel/load_api.h"
#include "rel/main_rel/bitmap_api.h"
#include "rel/main_rel/font_api.h"
#include "rel/main_rel/rumble_api.h"
#include "rel/main_rel/spline_c_api.h"
#include "dol/lg.h"
#include "rel/car_colchg/car_colchg_api.h"
#include "rel/main_rel/_prolog_api.h"
#include "rel/option/option_b_api.h"
#include "rel/main_rel/sound_api.h"
#include "minmax.h"
#include "types.h"
#include "game/scene_models.h"
#include "game/memcard_request.h"
#include "game/game_progress.h"
#include "game/save_data.h"
#include "game/rel_module.h"
#include "game/race_select.h"
#include "rel/main_rel/sound_se.h"
#include "dolphin/gx/GXFunc.h"
#include "dol/gxutil.h"
#include "dol/mathutil.h"
#include "dol/mem_util.h"
#include "msl/string.h"
#include "msl/stdio.h"
#include "rel/main_rel/heap.h"
#include "version.h"
#include "ppc_intrinsics.h"
#include "font.h"
#include "game/pad.h"
#include "dolphin/GXVert.h"
#include "mathutil.h"
#include "dol/gx_state_cache.h"
#include "font_color.h"
#include "rel/main_rel/screen.h"
#include "rel/main_rel/sel_static_disp_api.h"
#include "rel/main_rel/spline_api.h"
#include "rel/main_rel/ranking_api.h"
#include "rel/main_rel/mode_api.h"
#include "game/language.h"
#include "dolphin/si.h"

typedef unsigned char u8;

typedef unsigned short u16;

typedef float f32;

typedef signed short s16;

typedef double f64;

typedef struct OptionMenuItem {
    s16 id;
#if VERSION == VERSION_JPN
    char name[34];
#else
    char *name[6];
#endif
} OptionMenuItem;

/* The text of a table row in the current language; the Japanese version's rows have one text. */
#if VERSION == VERSION_JPN
#define OPTION_ROW_TEXT(row) (row)
#else
#define OPTION_ROW_TEXT(row) ((row)[main_language])
#endif

typedef struct OptionLabel {
    s16 x, y;
    char *text;
} OptionLabel;

#include "rel/main_rel/task_manager.h"
#ifdef __MWERKS__
/* render_util.c takes both colours by value. option_blink_color passes on its own parameters without the copies MWCC
 * makes for that, and its callers store the result as one word, so the prototype here has pointers and a word; by the EABI
 * the call is the same. */
extern u32 color_pulse_at_frame(GXColor *from, GXColor *to, f32 speed, s32 counter);
#else
extern GXColor color_pulse_at_frame(GXColor from, GXColor to, f32 speed, s32 counter);
#endif
extern GXColor color_pulse(GXColor from, GXColor to, f32 speed);
#include "game/sound_streams.h"
#include "game/mode.h"

#include "game/system_cursor.h"
#include "game/pad_state.h"

#ifdef __MWERKS__
extern f32 mathutil_sin(s16);
#else
extern f32 mathutil_sin(s32);
#endif
extern s32 mathutil_atan2(f32, f32);
#include "game/game_main.h"
void option_common_disp(void *context);
static void option_draw_confirm(u32 cursor, char *text);
void option_mode_main(void);
void option_mode_draw(void);
void option_submode_init(void);
void option_menu_disp(void *context);
void option_menu_init(void);
void option_menu_main(void);
void option_menu_exit(void);
void option_calib_update_stick(s32 port);
void option_calib_draw_panel(u16 depth, s32 left, GXColor border, GXColor fill, const char *text);
void option_calib_draw_stick(void);
void option_calib_draw_value(char *label, s32 above, u16 depth, GXColor outline, GXColor fill, s32 value);
void option_calib_draw_range(u16 depth, GXColor outline, GXColor fill, f32 left_len, f32 right_len);
void option_calib_draw_wheel(void);
void option_calib_disp(void *context);
void option_calib_init(void);
void option_calib_main(void);
void option_calib_exit(void);
void option_rumble_draw_list(u32 cursor, char *caption);
void option_rumble_disp(void *context);
void option_rumble_init(void);
void option_rumble_main(void);
void option_rumble_exit(void);
s32 option_pcust_get_binding(u32 kind, u32 item);
void option_pcust_set_binding(s32 kind, u32 item, u32 bit);
void option_pcust_draw_bindings(void);
void option_pcust_disp(void *context);
void option_pcust_init(void);
void option_pcust_main(void);
void option_pcust_exit(void);
void option_ctrl_menu_disp(void *context);
void option_ctrl_menu_init(void);
void option_ctrl_menu_main(void);
void option_ctrl_menu_exit(void);
void option_card_menu_disp(void *context);
void option_card_menu_init(void);
void option_card_menu_main(void);
void option_card_menu_exit(void);
void option_wide_disp(void *context);
void option_wide_init(void);
void option_wide_main(void);
void option_wide_exit(void);
void option_card_manage_init(void);
void option_card_manage_main(void);
void option_card_manage_exit(void);
void option_card_gdata_disp(void *context);
void option_card_gdata_init(void);
void option_card_gdata_main(void);
void option_card_gdata_exit(void);
void option_save_wait_disp(void *context);
void option_save_wait_init(void);
void option_save_wait_main(void);
void option_save_wait_exit(void);
void option_name_to_half_width(u8 *name);
u8 *option_find_half_width_char(u8 *wide);
#if VERSION == VERSION_PAL
void option_language_init(void);
void option_language_main(void);
void option_language_exit(void);
#endif

/* option_calib_step */
#define CALIB_STEP_WAIT_PORT 0  /* the first port that presses A is adjusted */
#define CALIB_STEP_LEAVE 1  /* asks for saving if something changed */
#define CALIB_STEP_ADJUST 2
#define CALIB_STEP_CONFIRM 3  /* is this OK? */
#define CALIB_STEP_DISCONNECTED 4
#define CALIB_STEP_DEFAULTS 5  /* return to the defaults? */

/* option_card_gdata_step */
#define GDATA_STEP_MENU 0
#define GDATA_STEP_START 1
#define GDATA_STEP_LOADING 2
#define GDATA_STEP_NAME_ENTRY 3
#define GDATA_STEP_SAVE 4
#define GDATA_STEP_SAVING 5
#define GDATA_STEP_START_NAME_ENTRY 0x5F
#define GDATA_STEP_CARD_ERROR 0x60  /* nothing sets it */
#define GDATA_STEP_NEW_FILE 0x61  /* asks before another game card is replaced */
#define GDATA_STEP_NO_CARD 0x62
#define GDATA_STEP_LEAVE 0x63

/* option_pcust_state: the pages of the controller settings */
#define PCUST_PRESS_A  0
#define PCUST_LEAVE    1
#define PCUST_LIST     2
#define PCUST_BUTTON   3
#define PCUST_WHEEL    4
#define PCUST_DEFAULTS 5
#define PCUST_ACCEPT   6
#define PCUST_NO_PAD   7

/* name_entry.c (the next translation unit of the module) */
extern void option_name_entry_init(TaskManager *main_manager, TaskManager *disp_manager, u8 port);
s32 option_name_entry_update(void);
extern void option_name_entry_exit(void);
extern void option_name_entry_get_name(u8 *dest);
extern void option_name_entry_resume(void);
/* .bss, in address order. Zero-initialized definitions keep their source order. */
u16 option_disp_event = 0;
u8 option_blink_timer = 0;
TaskManager *option_main_event_manager = 0;
TaskManager *option_event_manager = 0;
u8 option_ctrl_menu_cursor = 0;
u8 option_card_menu_cursor = 0;
u8 option_needs_save = 0;
u16 option_next_submode = 0;
u8 option_calib_is_wheel = 0;
u8 option_unused_u8 = 0;
StickRange option_calib_stick_dead;
StickRange option_calib_max_range;
StickRange option_calib_dead_range;
u8 option_calib_gate_se_cooldown;
StickPoint option_calib_gate_points[8];
StickPoint option_calib_extreme_points[8];
StickPoint option_calib_corrected_points[8];
f32 option_saved_screen_width;
f32 option_saved_screen_height;
s8 option_calib_stick_x;
s8 option_calib_stick_y;
u8 option_calib_step;
u8 option_calib_confirm_open;
u8 option_calib_confirm_cursor;
u8 option_calib_port;
StickPoint option_calib_saved_gates[4][8];
StickRange option_calib_saved_stick_dead_zones[4];
StickRange option_calib_saved_max_ranges[4];
StickRange option_calib_saved_wheel_dead_zones[4];
u16 option_after_save_submode;
u8 option_rumble_mask;
/* option_rumble_screen_state */
enum {
    RUMBLE_SCREEN_LIST = 0,
    RUMBLE_SCREEN_CHANGE = 1, /* turns the chosen controller on or off */
    RUMBLE_SCREEN_CONFIRM = 2, /* asks before leaving with changes */
};
u8 option_rumble_screen_state;
u8 option_rumble_confirm_cursor;
u8 option_rumble_list_cursor;
u8 option_rumble_saved_mask;
u16 option_rumble_event;
PadConfig option_pcust_configs[3];
u8 option_pcust_port;
u8 option_pcust_drawn_row;
u8 option_pcust_row;
u8 option_pcust_state;
u8 option_pcust_confirm_cursor;
u8 option_pcust_wheel_steering_choice;
u8 option_pcust_changed;
PadConfig option_pcust_saved_config[4][3];
u8 option_pcust_saved_wheel_settings[4];
u8 option_pcust_next_state;
s32 option_pcust_controller_kind;
u32 option_pcust_binding_bit;
u8 option_wide_confirms;
u8 option_wide_confirm_cursor;
u8 option_wide_mode_cursor;
u8 option_wide_applied_mode;
u8 option_card_blink_previous_index;
u8 option_card_gdata_step;
u8 option_card_gdata_cursor;
s32 option_card_gdata_message_timer;
s32 option_card_gdata_mount_result;
u8 option_card_gdata_new_file;
u8 option_yes_no_cursor;
u8 option_entered_name[0x21];
GameProgress option_saved_game_progress;
u8 option_save_wait_shows_message;
u8 option_save_wait_start_name_entry;
u8 option_save_wait_overwrite_prompt;
u8 option_save_wait_asks_name;
u32 option_save_wait_new_data_frames;
u8 option_save_wait_request_save;
u8 option_save_wait_check_result;
u8 option_save_wait_no_card_frames;
#if VERSION == VERSION_PAL
u8 *option_wide_upper;
u8 *option_wide_lower;
u8 *option_half_width_upper;
u8 *option_narrow_lower;
u8 option_language_before;
u8 option_language_confirm;
u8 option_language_confirm_index;
u8 option_language_index;
#else
u32 option_unused_u32;
#endif

/* option .data 0x0-0x2974: the message tables (English, four empty languages,
   Japanese), the scene table and the strings and statics of the functions
   before this one. The retail TU defines them above these functions. */

/* Where a binding row's prompt is printed, and its text. */

#if VERSION != VERSION_JPN
char *option_captions_controller[6] = {
#if VERSION == VERSION_PAL
    "Controller", "Controller", "Manette", "Mando", "Controller", "\203R\203\223\203g\203\215\201[\203\211",
#else
    "Controller", "", "", "", "", "\203R\203\223\203g\203\215\201[\203\211",
#endif
};
#endif

#if VERSION != VERSION_JPN
char *option_captions_controller_socket[6] = {
#if VERSION == VERSION_PAL
    "Controller Socket", "Anschlussbuchse f\374r Controller", "Port manette", "Puerto del", "Presa per controller",
    "\203R\203\223\203g\203\215\201[\203\211\203|\201[\203g",
#else
    "Controller Socket", "", "", "", "", "\203R\203\223\203g\203\215\201[\203\211\203|\201[\203g",
#endif
};
#endif

#if VERSION != VERSION_JPN
char *option_captions_on_off[2][6] = {
#if VERSION == VERSION_PAL
    {"ON", "EIN", "MARCHE", "S\315", "S\315", "ON"},
    {"OFF", "AUS", "ARRET", "desactivados", "NO", "OFF"},
#else
    {"ON", "", "", "", "", "ON"},
    {"OFF", "", "", "", "OFF"},
#endif
};
#endif

char *option_captions_choose_up_down[6] = {
#if VERSION == VERSION_PAL
    "Use \203\255 or \203\265 to choose.", "Bewege \203\255 oder \203\265, um auszuw\344hlen.",
    "Utilisez \203\255 ou \203\265 pour choisir.", "Elige una opci\363n con \203\255 o \203\265.",
    "Usa \203\255 o \203\265 per scegliere.",
    "\203\255\202\251\203\265\202\305\215\200\226\332\202\360\221I\202\361\202\305\202\255\202\276\202\263\202\242\201B",
#elif VERSION == VERSION_JPN
    "Please choice. ", "", "", "", "",
    "\203\255\202\251\203\265\202\305\215\200\226\332\202\360\221I\202\361\202\305\202\255\202\276\202\263\202\242\201B",
#else
    "Use \203\255 or \203\265 to choose.", "", "", "", "",
    "\203\255\202\251\203\265\202\305\215\200\226\332\202\360\221I\202\361\202\305\202\255\202\276\202\263\202\242\201B",
#endif
};

char *option_captions_change_controls[6] = {
#if VERSION == VERSION_PAL
    "Move \203\255 or \203\265 Left or Right to change controls.",
    "Bewege \203\255 oder \203\265 nach links oder rechts, um die Steuerung zu \344ndern.",
    "Utilisez \203\255 ou \203\265 pour changer les commandes.",
    "Mueve \203\255 o \203\265 a derecha o izquierda para configurar los controles.",
    "Muovi \203\255 o \203\265 a sinistra e a destra per cambiare i comandi.",
    "\203\255\202\251\203\265\202\314\215\266\211E\202\305\221\200\215\354\202\360\225\317\215X\202\265\202\304\202\255\202\276\202\263\202\242\201B",
#elif VERSION == VERSION_JPN
    "Please choice. ", "", "", "", "",
    "\203\255\202\251\203\265\202\314\215\266\211E\202\305\221\200\215\354\202\360\225\317\215X\202\265\202\304\202\255\202\276\202\263\202\242\201B",
#else
    "Move \203\255 or \203\265 Left or Right to change controls.", "", "", "", "",
    "\203\255\202\251\203\265\202\314\215\266\211E\202\305\221\200\215\354\202\360\225\317\215X\202\265\202\304\202\255\202\276\202\263\202\242\201B",
#endif
};

char *option_captions_please_wait[6] = {
#if VERSION == VERSION_PAL
    "Please wait a moment.", "Bitte warten!", "Veuillez patienter un instant.", "Espera un momento.",
    "Un momento per favore.", "\202\265\202\316\202\347\202\255\202\250\221\322\202\277\202\255\202\276\202\263\202\242\201B",
#elif VERSION == VERSION_JPN
    "Please wait a moment. ", "", "", "", "",
    "\202\265\202\316\202\347\202\255\202\250\221\322\202\277\202\255\202\276\202\263\202\242\201B",
#else
    "Please wait a moment...", "", "", "", "",
    "\202\265\202\316\202\347\202\255\202\250\221\322\202\277\202\255\202\276\202\263\202\242\201B",
#endif
};

char *option_captions_press_a_to_adjust[6] = {
#if VERSION == VERSION_PAL
    "Press the A Button on the Controller you want to adjust.",
    "Dr\374cke den A-Knopf auf dem Controller, der justiert werden soll.",
    "Appuyez sur le bouton A de la manette que vous voulez ajuster.",
    "Pulsa el Bot\363n A del mando que quieras ajustar.", "Premi il pulsante A del controller che vuoi regolare.",
    "\225\317\215X\202\267\202\351\203R\203\223\203g\203\215\201[\203\211\202\305\203\237\202\360\211\237\202\265\202\304\202\255\202\276\202\263\202\242\201B",
#elif VERSION == VERSION_JPN
    "Press \203\237. ", "", "", "", "",
    "\225\317\215X\202\267\202\351\203R\203\223\203g\203\215\201[\203\211\202\305\203\237\202\360\211\237\202\265\202\304\202\255\202\276\202\263\202\242\201B",
#else
    "Press the A Button on the Controller to be adjusted. Press the B Button to finish.", "", "", "", "",
    "\225\317\215X\202\267\202\351\203R\203\223\203g\203\215\201[\203\211\202\305\203\237\202\360\211\237\202\265\202\304\202\255\202\276\202\263\202\242\201B",
#endif
};

char *option_captions_rotate_stick[6] = {
#if VERSION == VERSION_PAL
    "Rotate the Control Stick one full revolution.", "Bewege den Control Stick einmal im Kreis.",
    "R\351alisez un cercle complet avec le Stick directionnel.", "Da un giro completo con el Stick de Control.",
    "Ruota completamente il Control Stick.",
    "\203R\203\223\203g\203\215\201[\203\213\203X\203e\203B\203b\203N\202\360\210\352\224t\202\311\211\361\202\265\202\304\202\255\202\276\202\263\202\242\201B",
#elif VERSION == VERSION_JPN
    "round stick", "", "", "", "",
    "\203R\203\223\203g\203\215\201[\203\213\203X\203e\203B\203b\203N\202\360\210\352\224t\202\311\211\361\202\265\202\304\202\255\202\276\202\263\202\242\201B",
#else
    "Rotate the Control Stick one full revolution.", "", "", "", "",
    "\203R\203\223\203g\203\215\201[\203\213\203X\203e\203B\203b\203N\202\360\210\352\224t\202\311\211\361\202\265\202\304\202\255\202\276\202\263\202\242\201B",
#endif
};

char *option_captions_adjust_wheel[6] = {
#if VERSION == VERSION_PAL
    "Please adjust the steering wheel.", "Bitte justiere dein Lenkrad.", "Ajustez le volant \340 retour de force.",
    "Configura el volante.", "Regola il volante.",
    "\203n\203\223\203h\203\213\202\314\222\262\220\256\202\360\215s\202\310\202\301\202\304\202\255\202\276\202\263\202\242\201B",
#elif VERSION == VERSION_JPN
    "handle check", "", "", "", "",
    "\203n\203\223\203h\203\213\202\314\222\262\220\256\202\360\215s\202\310\202\301\202\304\202\255\202\276\202\263\202\242\201B",
#else
    "Please adjust the steering wheel.", "", "", "", "",
    "\203n\203\223\203h\203\213\202\314\222\262\220\256\202\360\215s\202\310\202\301\202\304\202\255\202\276\202\263\202\242\201B",
#endif
};

char *option_captions_return_to_defaults[6] = {
#if VERSION == VERSION_PAL
    "Return to the default settings?", "Auf Voreinstellungen zur\374cksetzen?",
    "Utiliser les param\350tres par d\351faut?", "\277Quieres volver a la configuraci\363n\npredeterminada?",
    "Torna alle impostazioni originali?", "\217\211\212\372\220\335\222\350\202\311\226\337\202\265\202\334\202\267\202\251\201H",
#elif VERSION == VERSION_JPN
    "init ok? ", "", "", "", "", "\217\211\212\372\220\335\222\350\202\311\226\337\202\265\202\334\202\267\202\251\201H",
#else
    "Return to the default settings?", "", "", "", "",
    "\217\211\212\372\220\335\222\350\202\311\226\337\202\265\202\334\202\267\202\251\201H",
#endif
};

char *option_captions_select_controller[6] = {
#if VERSION == VERSION_PAL
    "Select the Controller to be changed using either \203\255 or \203\265.",
    "W\344hle den Controller, dessen Einstellungen ver\344ndert werden sollen, entweder mit \203\255 oder \203\265.",
    "S\351lectionnez la manette \340 modifier avec \203\255 ou \203\265.",
    "Selecciona el mando que quieres configurar utilizando \203\255 o \203\265.",
    "Seleziona il controller da cambiare utilizzando O o \203\265.",
    "\203\255\202\251\203\265\202\305\225\317\215X\202\267\202\351\203R\203\223\203g\203\215\201[\203\211\202\360\221I\202\361\202\305\202\255\202\276\202\263\202\242\201B",
#elif VERSION == VERSION_JPN
    "Please choice. ", "", "", "", "",
    "\203\255\202\251\203\265\202\305\225\317\215X\202\267\202\351\203R\203\223\203g\203\215\201[\203\211\202\360\221I\202\361\202\305\202\255\202\276\202\263\202\242\201B",
#else
    "Select the Controller to be changed using either \203\255 or \203\265.", "", "", "", "",
    "\203\255\202\251\203\265\202\305\225\317\215X\202\267\202\351\203R\203\223\203g\203\215\201[\203\211\202\360\221I\202\361\202\305\202\255\202\276\202\263\202\242\201B",
#endif
};

char *option_captions_change_rumble_help[6] = {
#if VERSION == VERSION_PAL
    "Move \203\255 or \203\265 Left or Right to change Rumble settings.",
    "Bewege \203\255 oder \203\265 nach links oder rechts, um die Rumble-Einstellungen zu \344ndern.",
    "Utilisez \203\255 ou \203\265 pour param\351trer la fonction vibration.",
    "Mueve \203\255 o \203\265 a derecha o izquierda para configurar la funci\363n de vibraci\363n.",
    "Muovi \203\255 o \203\265 a sinistra e a destra per modificare il Rumble.",
    "\203\255\202\251\203\265\202\314\215\266\211E\202\305\220U\223\256\202\314\220\335\222\350\202\360\225\317\215X\202\265\202\304\202\255\202\276\202\263\202\242\201B",
#elif VERSION == VERSION_JPN
    "Please choice. ", "", "", "", "",
    "\203\255\202\251\203\265\202\314\215\266\211E\202\305\220U\223\256\202\314\220\335\222\350\202\360\225\317\215X\202\265\202\304\202\255\202\276\202\263\202\242\201B",
#else
    "Move \203\255 or \203\265 Left or Right to change Rumble settings.", "", "", "", "",
    "\203\255\202\251\203\265\202\314\215\266\211E\202\305\220U\223\256\202\314\220\335\222\350\202\360\225\317\215X\202\265\202\304\202\255\202\276\202\263\202\242\201B",
#endif
};

char *option_captions_controller_disconnected[6] = {
#if VERSION == VERSION_PAL
    "The Controller has been disconnected.\n Reconnect the Controller in Socket %d or\n"
    " press the A Button on another.",
    "Der Controller ist nicht angeschlossen.\nSchlie\337e den Controller an eine der Anschlussbuchsen\n"
    "f\374r Controller 1-4 an oder dr\374cke den A-Knopf\neines anderen Controllers.",
    "La manette a \351t\351 d\351branch\351e.\nRebranchez-la dans un des ports ou appuyez sur le\n"
    "bouton A d'une autre manette.",
    "No se detecta ning\372n mando. Inserta el mando\nen el Puerto del Mando 1 - 4 o bien pulsa el\n"
    "Bot\363n A de otro mando.",
    "Il controller \350 scollegato. Collegalo nuovamente\nalla presa per controller 1 -4 o premi il\n"
    "pulsante A su un altro controller.",
    "\203R\203\223\203g\203\215\201[\203\211\202\252\212O\202\263\202\352\202\334\202\265\202\275\201B\n"
    "\203R\203\223\203g\203\215\201[\203\211\203|\201[\203g%d\202\311\202\263\202\265\202\310\202\250\202\267\202\251\201A\n"
    "\221\274\202\314\203R\203\223\203g\203\215\201[\203\211\202\305\203\237\203{\203^\203\223\202\360\211\237\202\265\202\304\202\255\202\276\202\263\202\242\201B",
#elif VERSION == VERSION_JPN
    "", "", "", "", "",
    "\203R\203\223\203g\203\215\201[\203\211\202\252\212O\202\263\202\352\202\334\202\265\202\275\201B\n"
    "\203R\203\223\203g\203\215\201[\203\211\203|\201[\203g%d\202\311\202\263\202\265\202\310\202\250\202\267\202\251\201A\n"
    "\221\274\202\314\203R\203\223\203g\203\215\201[\203\211\202\305\203\237\203{\203^\203\223\202\360\211\237\202\265\202\304\202\255\202\276\202\263\202\242\201B",
#else
    "The Controller has been disconnected.\n Reconnect the Controller in Socket %d or\n"
    " press the A Button on another.", "", "", "", "",
    "\203R\203\223\203g\203\215\201[\203\211\202\252\212O\202\263\202\352\202\334\202\265\202\275\201B\n"
    "\203R\203\223\203g\203\215\201[\203\211\203|\201[\203g%d\202\311\202\263\202\265\202\310\202\250\202\267\202\251\201A\n"
    "\221\274\202\314\203R\203\223\203g\203\215\201[\203\211\202\305\203\237\203{\203^\203\223\202\360\211\237\202\265\202\304\202\255\202\276\202\263\202\242\201B",
#endif
};

char *option_text_yes[6] = {
#if VERSION == VERSION_PAL
    "YES", "JA", "OUI", "S\315", "S\315", "\202\315\202\242",
#elif VERSION == VERSION_JPN
    "\202x\202d\202r", "", "", "", "", "\202\315\202\242",
#else
    "YES", "", "", "", "", "\202\315\202\242",
#endif
};

char *option_captions_no[6] = {
#if VERSION == VERSION_PAL
    "NO", "NEIN", "NON", "NO", "NO", "\202\242\202\242\202\246",
#elif VERSION == VERSION_JPN
    "\202m\202n", "", "", "", "", "\202\242\202\242\202\246",
#else
    "NO", "", "", "", "", "\202\242\202\242\202\246",
#endif
};

char *option_captions_change_option_settings[6] = {
#if VERSION == VERSION_PAL
    "Change Option Settings", "Optionen \344ndern", "Changer les options", "Cambia la configuraci\363n.",
    "Modifica opzioni", "\203I\203v\203V\203\207\203\223\220\335\222\350\202\360\215s\202\310\202\242\202\334\202\267\201B",
#elif VERSION == VERSION_JPN
    "", "", "", "", "", "\203I\203v\203V\203\207\203\223\220\335\222\350\202\360\215s\202\310\202\242\202\334\202\267\201B",
#else
    "Change Option Settings", "", "", "", "",
    "\203I\203v\203V\203\207\203\223\220\335\222\350\202\360\215s\202\310\202\242\202\334\202\267\201B",
#endif
};

char *option_captions_adjust_calibration[6] = {
#if VERSION == VERSION_PAL
    "Adjust the Calibration.\nPress the A Button on the Controller\nyou want adjusted.",
    "Kalibrierung einstellen.\nDr\374cke den A-Knopf des Controllers,\nden du justieren m\366chtest.",
    "Calibrage des manettes.\nAppuyez sur le bouton A de la manette\nque vous voulez calibrer. ",
    "Calibra el mando. S\363lo tienes que pulsar\nel Bot\363n A del mando que quieras ajustar.",
    "Regola Calibrazione Premi il\npulsante A del controller da regolare.",
    "\203R\203\223\203g\203\215\201[\203\211\202\314\203L\203\203\203\212\203u\203\214\201[\203V\203\207\203\223\202\360\215s\202\310\202\242\202\334\202\267\201B\n"
    "\225\317\215X\202\267\202\351\203R\203\223\203g\203\215\201[\203\211\202\305\203\237\202\360\211\237\202\265\202\304\202\255\202\276\202\263\202\242\201B",
#elif VERSION == VERSION_JPN
    "", "", "", "", "",
    "\203R\203\223\203g\203\215\201[\203\211\202\314\203L\203\203\203\212\203u\203\214\201[\203V\203\207\203\223\202\360\215s\202\310\202\242\202\334\202\267\201B\n"
    "\225\317\215X\202\267\202\351\203R\203\223\203g\203\215\201[\203\211\202\305\203\237\202\360\211\237\202\265\202\304\202\255\202\276\202\263\202\242\201B",
#else
    "Adjust the Calibration.\nPress the A Button on the Controller\nyou want adjusted.", "", "", "", "",
    "\203R\203\223\203g\203\215\201[\203\211\202\314\203L\203\203\203\212\203u\203\214\201[\203V\203\207\203\223\202\360\215s\202\310\202\242\202\334\202\267\201B\n"
    "\225\317\215X\202\267\202\351\203R\203\223\203g\203\215\201[\203\211\202\305\203\237\202\360\211\237\202\265\202\304\202\255\202\276\202\263\202\242\201B",
#endif
};

char *option_captions_customize_controller[6] = {
#if VERSION == VERSION_PAL
    "Customize the Controller.\nPress the A Button on the Controller to be adjusted.",
    "Stelle den Controller ein. Dr\374cke auf dem Controller,\nder eingestellt werden soll, den A-Knopf.",
    "Personnaliser la manette. Appuyez sur le bouton A\nde la manette qui doit \352tre modifi\351e.",
    "Personaliza el mando. Pulsa el Bot\363n A\ndel mando que quieres ajustar.",
    "Personalizza il controller.\nPremi il pulsante A del controller da regolare.",
    "\203R\203\223\203g\203\215\201[\203\211\202\314\203J\203X\203^\203}\203C\203Y\202\360\215s\202\310\202\242\202\334\202\267\201B\n"
    "\225\317\215X\202\267\202\351\203R\203\223\203g\203\215\201[\203\211\202\305\203\237\202\360\211\237\202\265\202\304\202\255\202\276\202\263\202\242\201B",
#elif VERSION == VERSION_JPN
    "", "", "", "", "",
    "\203R\203\223\203g\203\215\201[\203\211\202\314\203J\203X\203^\203}\203C\203Y\202\360\215s\202\310\202\242\202\334\202\267\201B\n"
    "\225\317\215X\202\267\202\351\203R\203\223\203g\203\215\201[\203\211\202\305\203\237\202\360\211\237\202\265\202\304\202\255\202\276\202\263\202\242\201B",
#else
    "Customize the Controller.\nPress the A Button on the Controller to be adjusted.", "", "", "", "",
    "\203R\203\223\203g\203\215\201[\203\211\202\314\203J\203X\203^\203}\203C\203Y\202\360\215s\202\310\202\242\202\334\202\267\201B\n"
    "\225\317\215X\202\267\202\351\203R\203\223\203g\203\215\201[\203\211\202\305\203\237\202\360\211\237\202\265\202\304\202\255\202\276\202\263\202\242\201B",
#endif
};

char *option_captions_rumble_settings[6] = {
#if VERSION == VERSION_PAL
    "Controller Rumble settings. Press the A\nButton to adjust the selected controller.",
    "Rumble-Einstellungen des Controllers.\nDr\374cke den A-Knopf, um den Controller auszuw\344hlen.",
    "Fonction vibration. Appuyez sur le\nbouton A pour param\351trer la manette s\351lectionn\351e.",
    "Configura la funci\363n de vibraci\363n. Pulsa el\nbot\363n A para ajustar el mando seleccionado.",
    "Attiva e disattiva il Rumble. Premi il\npulsante A per regolare il controller selezionato.",
    "\203R\203\223\203g\203\215\201[\203\211\202\314\220U\223\256\202\314\220\335\222\350\202\360\215s\202\310\202\242\202\334\202\267\201B\n"
    "\203R\203\223\203g\203\215\201[\203\211\202\360\221I\202\361\202\305\203\237\202\360\211\237\202\265\202\304\202\255\202\276\202\263\202\242\201B",
#elif VERSION == VERSION_JPN
    "", "", "", "", "",
    "\203R\203\223\203g\203\215\201[\203\211\202\314\220U\223\256\202\314\220\335\222\350\202\360\215s\202\310\202\242\202\334\202\267\201B\n"
    "\203R\203\223\203g\203\215\201[\203\211\202\360\221I\202\361\202\305\203\237\202\360\211\237\202\265\202\304\202\255\202\276\202\263\202\242\201B",
#else
    "Controller Rumble Settings.\n Press the A Button to select the Controller.", "", "", "", "",
    "\203R\203\223\203g\203\215\201[\203\211\202\314\220U\223\256\202\314\220\335\222\350\202\360\215s\202\310\202\242\202\334\202\267\201B\n"
    "\203R\203\223\203g\203\215\201[\203\211\202\360\221I\202\361\202\305\203\237\202\360\211\237\202\265\202\304\202\255\202\276\202\263\202\242\201B",
#endif
};

char *option_captions_change_rumble_title[6] = {
#if VERSION == VERSION_PAL
    "Move \203\255 or \203\265 Left or Right to change Rumble settings.",
    "Bewege \203\255 oder \203\265 nach links oder rechts, um die\nRumble-Einstellungen zu \344ndern.",
    "Utilisez \203\255 ou \203\265 pour param\351trer la fonction vibration.",
    "Mueve \203\255 o \203\265 a derecha o izquierda para configurar\nla funci\363n de vibraci\363n.",
    "Muovi \203\255 o \203\265 a sinistra e a destra per\nmodificare il Rumble.",
    "\203\255\202\251\203\265\202\314\215\266\211E\202\305\220U\223\256\202\314\220\335\222\350\202\360\225\317\215X\202\265\202\304\202\255\202\276\202\263\202\242\201B",
#elif VERSION == VERSION_JPN
    "", "", "", "", "",
    "\203\255\202\251\203\265\202\314\215\266\211E\202\305\220U\223\256\202\314\220\335\222\350\202\360\225\317\215X\202\265\202\304\202\255\202\276\202\263\202\242\201B",
#else
    "Move \203\255 or \203\265 Left or Right to change Rumble settings.", "", "", "", "",
    "\203\255\202\251\203\265\202\314\215\266\211E\202\305\220U\223\256\202\314\220\335\222\350\202\360\225\317\215X\202\265\202\304\202\255\202\276\202\263\202\242\201B",
#endif
};

char *option_captions_save_changes[6] = {
#if VERSION == VERSION_PAL
    "Save changes?", "\304nderungen speichern?", "Sauvegarder les changements?", "\277Quieres guardar los cambios?",
    "Salva i cambiamenti?", "\225\317\215X\202\360\225\333\221\266\202\265\202\334\202\267\202\251\201H",
#elif VERSION == VERSION_JPN
    "", "", "", "", "", "\225\317\215X\202\360\225\333\221\266\202\265\202\334\202\267\202\251\201H",
#else
    "Save changes?", "", "", "", "", "\225\317\215X\202\360\225\333\221\266\202\265\202\334\202\267\202\251\201H",
#endif
};

char *option_captions_is_this_ok[6] = {
#if VERSION == VERSION_PAL
    "Is this OK?", "Ist das so in Ordnung?", "OK?", "\277Continuar?", "Va bene cos\354?",
    "\202\261\202\352\202\305\202\346\202\353\202\265\202\242\202\305\202\267\202\251\201H",
#elif VERSION == VERSION_JPN
    "", "", "", "", "", "\202\261\202\352\202\305\202\346\202\353\202\265\202\242\202\305\202\267\202\251\201H",
#else
    "Is this OK?", "", "", "", "", "\202\261\202\352\202\305\202\346\202\353\202\265\202\242\202\305\202\267\202\251\201H",
#endif
};

char *option_captions_rumble_on[6] = {
#if VERSION == VERSION_PAL
    "\201c\202n\202m", "EIN", "MARCHE", "S\315", "S\354", "\201c\202n\202m",
#elif VERSION == VERSION_JPN
    "\201c\202n\202m", "", "", "", "", "\201c\202n\202m",
#else
    "\201c\202n\202m", "", "", "", "", "\201c\202n\202m",
#endif
};

char *option_captions_rumble_off[6] = {
#if VERSION == VERSION_PAL
    "\202n\202e\202e", "AUS", "ARRET", "NO", "No", "\202n\202e\202e",
#elif VERSION == VERSION_JPN
    "\202n\202e\202e", "", "", "", "", "\202n\202e\202e",
#else
    "\202n\202e\202e", "", "", "", "", "\202n\202e\202e",
#endif
};

char *option_captions_controller_settings[6] = {
#if VERSION == VERSION_PAL
    "Change Controller Settings", "Controller-Einstellungen \344ndern", "Changer les param\350tres de la manette",
    "Cambia la configuraci\363n del mando", "Cambia impostazioni controller",
    "\203R\203\223\203g\203\215\201[\203\211\202\314\220\335\222\350\202\360\215s\202\310\202\242\202\334\202\267\201B",
#elif VERSION == VERSION_JPN
    "", "", "", "", "", "\203R\203\223\203g\203\215\201[\203\211\202\314\220\335\222\350\202\360\215s\202\310\202\242\202\334\202\267\201B",
#else
    "Change Controller Settings", "", "", "", "",
    "\203R\203\223\203g\203\215\201[\203\211\202\314\220\335\222\350\202\360\215s\202\310\202\242\202\334\202\267\201B",
#endif
};

char *option_captions_manage_memory_card[6] = {
#if VERSION == VERSION_PAL
    "Manage Memory Card", "Memory Card (Speicherkarte) verwalten", "G\351rer la Memory Card (carte m\351moire)",
    "Reorganiza la Memory Card (tarjeta de memoria).", "Organizza Memory Card (Scheda Memoria)",
    "\203\201\203\202\203\212\201[\203J\201[\203h\202\314\212\307\227\235\202\360\215s\202\310\202\242\202\334\202\267\201B",
#elif VERSION == VERSION_JPN
    "", "", "", "", "",
    "\203\201\203\202\203\212\201[\203J\201[\203h\202\314\212\307\227\235\202\360\215s\202\310\202\242\202\334\202\267\201B",
#else
    "Manage Memory Card", "", "", "", "",
    "\203\201\203\202\203\212\201[\203J\201[\203h\202\314\212\307\227\235\202\360\215s\202\310\202\242\202\334\202\267\201B",
#endif
};

char *option_captions_screen_settings[6] = {
#if VERSION == VERSION_PAL
    "Select Screen Settings.", "W\344hle Bildschirmeinstellungen.", "Type d'\351cran",
    "Selecciona una configuraci\363n de pantalla.", "Seleziona impostazioni schermo.",
    "\211\346\226\312\203\202\201[\203h\202\314\220\335\222\350\202\360\215s\202\310\202\242\202\334\202\267\201B",
#elif VERSION == VERSION_JPN
    "", "", "", "", "", "\211\346\226\312\203\202\201[\203h\202\314\220\335\222\350\202\360\215s\202\310\202\242\202\334\202\267\201B",
#else
    "Select Screen Settings ", "", "", "", "",
    "\211\346\226\312\203\202\201[\203h\202\314\220\335\222\350\202\360\215s\202\310\202\242\202\334\202\267\201B",
#endif
};

char *option_captions_choose_mode[6] = {
#if VERSION == VERSION_PAL
    "Use \203\255 or \203\265 to choose a mode.", "Mit \203\255 oder \203\265 kannst du den Modus w\344hlen.",
    "Choisissez avec \203\255 ou \203\265.", "Utiliza \203\255 o \203\265 para seleccionar un modo.",
    "Usa \203\255 o \203\265 per scegliere una modalit\340.",
    "\203\255\202\251\203\265\202\314\215\266\211E\202\305\203\202\201[\203h\202\360\221I\202\361\202\305\202\255\202\276\202\263\202\242\201B",
#elif VERSION == VERSION_JPN
    "", "", "", "", "",
    "\203\255\202\251\203\265\202\314\215\266\211E\202\305\203\202\201[\203h\202\360\221I\202\361\202\305\202\255\202\276\202\263\202\242\201B",
#else
    "Use \203\255 or \203\265 to choose a mode ", "", "", "", "",
    "\203\255\202\251\203\265\202\314\215\266\211E\202\305\203\202\201[\203h\202\360\221I\202\361\202\305\202\255\202\276\202\263\202\242\201B",
#endif
};

char *option_captions_normal_tv[6] = {
#if VERSION == VERSION_PAL
    "Normal", "Normal", "Normal", "Pantalla normal", "Normale", "\203m\201[\203}\203\213\203e\203\214\203r",
#elif VERSION == VERSION_JPN
    "", "", "", "", "", "\203m\201[\203}\203\213\203e\203\214\203r",
#else
    "Normal", "", "", "", "", "\203m\201[\203}\203\213\203e\203\214\203r",
#endif
};

char *option_captions_wide_screen[6] = {
#if VERSION == VERSION_PAL
    "Wide Screen", "Breitbild", "Ecran large", "Pantalla panor\341mica", "Panoramica", "\203\217\203C\203h\203e\203\214\203r",
#elif VERSION == VERSION_JPN
    "", "", "", "", "", "\203\217\203C\203h\203e\203\214\203r",
#else
    "Wide Screen", "", "", "", "", "\203\217\203C\203h\203e\203\214\203r",
#endif
};

char *option_captions_calibrate_circle[6] = {
#if VERSION == VERSION_PAL
    "Move the Control Stick around in a circle until the figures on the left side\n"
    "do not change.Adjust play using the \203\265 Control Pad. Press the X Button\n"
    "to return to the default settings.",
    "Bewege den Control Stick im Kreis bis die Symbole auf der linken Seite sich\n"
    "nicht mehr ver\344ndern. Mit \203\265 kannst du weitere Justierungen vornehmen.\n"
    "Dr\374cke den X-Knopf, um die Einstellungen zur\374ckzusetzen.",
    "Avec \203\255, agrandissez au maximum le cercle se trouvant \340 gauche.\n"
    "Ajustez le jeu de la manette avec \203\265. Appuyez sur le bouton X\n" "pour retrouver les valeurs par d\351faut.",
    "Mueve el Stick de Control en circulo hasta que la figura a la izquierda de\n"
    "la pantalla no cambie. Ajusta la sensibilidad utilizando \203\265. Pulsa el\n"
    "Bot\363n X para restaurar la configuraci\363n predeterminada.",
    "Muovi in cerchio il Control Stick finch\351 la figura sulla sinistra non\n"
    "raggiunge la grandezza massima. Regola la sensibilit\340 con la pulsantiera\n"
    "di comando \203\265. Premi il pulsante X per tornare alle impostazioni originali.",
    "\215\266\221\244\202\314\220}\214`\202\252\225\317\211\273\202\265\202\310\202\255\202\310\202\351\202\334\202\305\203\255\202\360\210\352\224t\202\311\211\361\202\265\202\304\202\255\202\276\202\263\202\242\201B\n"
    "\203\265\202\305\227V\202\321\202\360\222\262\220\256\202\265\202\304\202\255\202\276\202\263\202\242\201B\n"
    "\203\264\202\305\217\211\212\372\220\335\222\350\202\311\226\337\202\271\202\334\202\267\201B",
#elif VERSION == VERSION_JPN
    "", "", "", "", "",
    "\215\266\221\244\202\314\220}\214`\202\252\225\317\211\273\202\265\202\310\202\255\202\310\202\351\202\334\202\305\203\255\202\360\210\352\224t\202\311\211\361\202\265\202\304\202\255\202\276\202\263\202\242\201B\n"
    "\203\265\202\305\227V\202\321\202\360\222\262\220\256\202\265\202\304\202\255\202\276\202\263\202\242\201B\n"
    "\203\264\202\305\217\211\212\372\220\335\222\350\202\311\226\337\202\271\202\334\202\267\201B",
#else
    "Move the Control Stick around in a circle until the figures on the\n"
    " left side do not change. Adjust play using the \203\265 Control Pad.\n"
    " Press the X Button to return to the default settings.", "", "", "", "",
    "\215\266\221\244\202\314\220}\214`\202\252\225\317\211\273\202\265\202\310\202\255\202\310\202\351\202\334\202\305\203\255\202\360\210\352\224t\202\311\211\361\202\265\202\304\202\255\202\276\202\263\202\242\201B\n"
    "\203\265\202\305\227V\202\321\202\360\222\262\220\256\202\265\202\304\202\255\202\276\202\263\202\242\201B\n"
    "\203\264\202\305\217\211\212\372\220\335\222\350\202\311\226\337\202\271\202\334\202\267\201B",
#endif
};

char *option_captions_calibrate_wheel[6] = {
#if VERSION == VERSION_PAL
    "Turn the steering wheel Left and Right and press\nthe A Button at the point you want to set as the\n"
    " limit. Use the L and R Buttons to adjust game play. ",
    " Bewege das Lenkrad nach rechts und links und dr\374cke \n"
    " den A-Knopf an dem Punkt,  den du als Limit festlegen \n"
    " m\366chtest. Mit der L- und der R-Taste kannst du weitere \n Justierungen im Spiel vornehmen. ",
    "Tournez le volant de gauche \340 droite et appuyez sur \n"
    "le bouton A pour choisir le point de limite. Utilisez\n"
    "les boutons L et R pour ajuster le jeu \340 la direction. ",
    "Gira el volante a derecha o izquierda, y pulsa el\nBot\363n A en el punto que quieras establecer como\n"
    "l\355mite. Usa los Botones L y R para ajustar la sensibilidad.",
    "Gira il volante a sinistra e a destra e premi il\npulsante A nel punto che vuoi impostare come limite.\n"
    "Usa i pulsanti L e R per regolare il metodo di gioco.",
    "\203n\203\223\203h\203\213\202\360\215\266\211E\202\311\211\361\202\265\201A\214\300\212E\202\306\202\265\202\275\202\242\210\312\222u\202\305\203\237\202\360\211\237\202\265\202\304\202\255\202\276\202\263\202\242\201B\n"
    "\202k\201\225\202q\203g\203\212\203K\201[\203{\203^\203\223\202\305\227V\202\321\202\360\222\262\220\256\202\265\202\304\202\255\202\276\202\263\202\242\201B\n"
    "\203\264\202\305\217\211\212\372\220\335\222\350\202\311\226\337\202\271\202\334\202\267\201B",
#elif VERSION == VERSION_JPN
    "", "", "", "", "",
    "\203n\203\223\203h\203\213\202\360\215\266\211E\202\311\211\361\202\265\201A\214\300\212E\202\306\202\265\202\275\202\242\210\312\222u\202\305\203\237\202\360\211\237\202\265\202\304\202\255\202\276\202\263\202\242\201B\n"
    "\202k\201\225\202q\203g\203\212\203K\201[\203{\203^\203\223\202\305\227V\202\321\202\360\222\262\220\256\202\265\202\304\202\255\202\276\202\263\202\242\201B\n"
    "\203\264\202\305\217\211\212\372\220\335\222\350\202\311\226\337\202\271\202\334\202\267\201B",
#else
    "Turn the steering wheel Left and Right and press\nthe A Button at the point you want to set as the\n"
    " limit. Use the L and R Buttons to adjust game play. ", "", "", "", "",
    "\203n\203\223\203h\203\213\202\360\215\266\211E\202\311\211\361\202\265\201A\214\300\212E\202\306\202\265\202\275\202\242\210\312\222u\202\305\203\237\202\360\211\237\202\265\202\304\202\255\202\276\202\263\202\242\201B\n"
    "\202k\201\225\202q\203g\203\212\203K\201[\203{\203^\203\223\202\305\227V\202\321\202\360\222\262\220\256\202\265\202\304\202\255\202\276\202\263\202\242\201B\n"
    "\203\264\202\305\217\211\212\372\220\335\222\350\202\311\226\337\202\271\202\334\202\267\201B",
#endif
};

char *option_captions_before_correction[6] = {
#if VERSION == VERSION_PAL
    "Before correction", "Vor der Korrektur", "Calibrage", "Antes del ajuste[9]", "Prima della correzione", "\225\342\220\263\221O",
#elif VERSION == VERSION_JPN
    "", "", "", "", "", "\225\342\220\263\221O",
#else
    "Before correction", "", "", "", "", "\225\342\220\263\221O",
#endif
};

char *option_captions_after_correction[6] = {
#if VERSION == VERSION_PAL
    "After correction", "Nach der Korrektur", "Effet du calibrage", "Despu\351s del ajuste", "Dopo la correzione",
    "\225\342\220\263\214\343",
#elif VERSION == VERSION_JPN
    "", "", "", "", "", "\225\342\220\263\214\343",
#else
    "After correction", "", "", "", "", "\225\342\220\263\214\343",
#endif
};

#if VERSION == VERSION_PAL
char *option_language_title[6] = {
    "Please select the language", "W\344hle eine Sprache aus!", "Veuillez s\351lectionner votre langue.",
    "Selecciona el idioma.", "Seleziona la lingua", "\214\276\214\352\202\360\225\317\215X\202\265\202\334\202\267\201B",
};
#endif

char *option_captions_game_data_controls[6] = {
#if VERSION == VERSION_PAL
    "Game Data Controls\n Insert a Memory Card into Slot A.",
    "Spielstand-Daten-Verwaltung. Bitte stecke eine\nMemory Card (Speicherkarte) in Steckplatz A.",
    "Contr\364le des donn\351es de jeu. Ins\351rez une\nMemory Card (carte m\351moire) dans le Slot A.",
    "Controles de datos del juego.\nInserta una Memory Card (tarjeta\nde memoria) en la Ranura A.",
    "Gestione dati di gioco della\nMemory Card (Scheda Memoria) nello Slot A.",
    "\203Q\201[\203\200\203f\201[\203^\202\314\221\200\215\354\n"
    "\203\201\203\202\203\212\201[\203J\201[\203h\202\360\203X\203\215\203b\203g\202`\202\311\223\374\202\352\202\304\202\255\202\276\202\263\202\242\201B",
#elif VERSION == VERSION_JPN
    "", "", "", "", "", "\203Q\201[\203\200\203f\201[\203^\202\314\212\307\227\235\n"
    "\203\201\203\202\203\212\201[\203J\201[\203h\202\360\203X\203\215\203b\203g\202`\202\311\223\374\202\352\202\304\202\255\202\276\202\263\202\242\201B",
#else
    "Game Data Controls\nInsert a Memory Card into Slot A.", "", "", "", "",
    "\203Q\201[\203\200\203f\201[\203^\202\314\221\200\215\354\n"
    "\203\201\203\202\203\212\201[\203J\201[\203h\202\360\203X\203\215\203b\203g\202`\202\311\223\374\202\352\202\304\202\255\202\276\202\263\202\242\201B",
#endif
};

char *option_captions_load_game_data[6] = {
#if VERSION == VERSION_PAL
    "Load Game Data", "Spiel laden", "Charger les donn\351es de jeu", "Cargar los datos del juego",
    "Carica dati di gioco", "\203Q\201[\203\200\203f\201[\203^\202\314\203\215\201[\203h",
#elif VERSION == VERSION_JPN
    "", "", "", "", "", "\203Q\201[\203\200\203f\201[\203^\202\314\203\215\201[\203h",
#else
    "Load Game Data", "", "", "", "", "\203Q\201[\203\200\203f\201[\203^\202\314\203\215\201[\203h",
#endif
};

char *option_captions_save_game_data[6] = {
#if VERSION == VERSION_PAL
    "Save Game Data", "Spiel speichern", "Sauvegarder les donn\351es de jeu", "Guardar los datos del juego",
    "Salva dati di gioco", "\203Q\201[\203\200\203f\201[\203^\202\314\203Z\201[\203u",
#elif VERSION == VERSION_JPN
    "", "", "", "", "", "\203Q\201[\203\200\203f\201[\203^\202\314\203Z\201[\203u",
#else
    "Save Game Data", "", "", "", "", "\203Q\201[\203\200\203f\201[\203^\202\314\203Z\201[\203u",
#endif
};

char *option_captions_saving_new_data[6] = {
#if VERSION == VERSION_PAL
    "There is no Game Data on the Memory Card\nin Slot A. Saving new data.",
    "Auf der Memory Card (Speicherkarte) in\nSteckplatz A wurden keine Spielstand-Daten\n"
    "gefunden. Es werden neue Spielstand-Daten\nangelegt.",
    "Il n'y a pas de donn\351es de jeu sur la\nMemory Card (carte m\351moire) dans le\n"
    "Slot A. Sauvegarde des nouvelles donn\351es\nen cours. ",
    "No hay datos del juego en la Memory Card\n(tarjeta de memoria) de la Ranura A.\nGuardando nuevos datos...",
    "Nella Memory Card (Scheda Memoria) nello\nSlot A non si trovano dati di gioco.",
    "\203\201\203\202\203\212\201[\203J\201[\203h\202\311\n"
    "\203Q\201[\203\200\203f\201[\203^\202\252\214\251\202\302\202\251\202\350\202\334\202\271\202\361\201B\n"
    "\220V\213K\203Z\201[\203u\202\265\202\334\202\267\201B",
#elif VERSION == VERSION_JPN
    "There is no game data\nin memory card.", "", "", "", "", "\203\201\203\202\203\212\201[\203J\201[\203h\202\311\n"
    "\203Q\201[\203\200\203f\201[\203^\202\252\202\240\202\350\202\334\202\271\202\361\201B\n"
    "\220V\213K\203Z\201[\203u\202\265\202\334\202\267\201B",
#else
    "There is no Game Data on this Memory Card.\n Saving new data.", "", "", "", "",
    "\203\201\203\202\203\212\201[\203J\201[\203h\202\311\n"
    "\203Q\201[\203\200\203f\201[\203^\202\252\214\251\202\302\202\251\202\350\202\334\202\271\202\361\201B\n"
    "\220V\213K\203Z\201[\203u\202\265\202\334\202\267\201B",
#endif
};

char *option_captions_game_data_overwrite[6] = {
#if VERSION == VERSION_PAL
    "There is no Game Data on the Memory Card.\nIf you save, the Game Data currently loaded\n"
    "will all be lost. Is that OK?",
    "Auf der Memory Card (Speicherkarte) in Steckplatz A\nwurden keine Spielstand-Daten gefunden. Werden neue\n"
    "Spielstand-Daten angelegt, gehen die vorhandenen\nDaten verloren. Einverstanden? ",
    "Il n'y a pas de donn\351es de jeu sur la\nMemory Card (carte m\351moire) dans le Slot A.\n"
    "si vous sauvegardez de nouvelles donn\351es,\ntoutes les donn\351es pr\351c\351dentes\n"
    "seront effac\351es. Voulez-vous continuer? ",
    "No existen datos del juego en la Memory Card\n(tarjeta de memoria) de la Ranura A. Si creas un\n"
    "nuevo archivo de datos del juego, se borrar\341n\nlos datos ya cargados. \277Deseas continuar?",
    "La Memory Card (Scheda Memoria) nello Slot A\nnon contiene dati di gioco. Se salvi nuovi dati\n"
    "di gioco, tutti i dati di gioco precedenti\nandranno persi. Vuoi procedere?",
    "\203\201\203\202\203\212\201[\203J\201[\203h\202\311\203Q\201[\203\200\203f\201[\203^\202\252\214\251\202\302\202\251\202\350\202\334\202\271\202\361\201B\n"
    "\220V\213K\203Z\201[\203u\202\267\202\351\202\306\214\273\215\335\203\215\201[\203h\202\263\202\352\202\304\202\242\202\351\203Q\201[\203\200\203f\201[\203^\202\252\n"
    "\221S\202\304\217\301\202\246\202\304\202\265\202\334\202\242\202\334\202\267\202\252\201A\202\346\202\353\202\265\202\242\202\305\202\267\202\251?",
#elif VERSION == VERSION_JPN
    "There is no game data\nin memory card.", "", "", "", "",
    "\203\201\203\202\203\212\201[\203J\201[\203h\202\311\203Q\201[\203\200\203f\201[\203^\202\252\202\240\202\350\202\334\202\271\202\361\201B\n"
    "\220V\213K\203Z\201[\203u\202\267\202\351\202\306\214\273\215\335\203\215\201[\203h\202\263\202\352\202\304\202\242\202\351\203Q\201[\203\200\203f\201[\203^\202\252\n"
    "\221S\202\304\217\301\202\246\202\304\202\265\202\334\202\242\202\334\202\267\202\252\201A\202\346\202\353\202\265\202\242\202\305\202\267\202\251?",
#else
    "There is no Game Data on the Memory Card.\nIf you save, the Game Data currently loaded\n"
    "will all be lost. Is that OK?", "", "", "", "",
    "\203\201\203\202\203\212\201[\203J\201[\203h\202\311\203Q\201[\203\200\203f\201[\203^\202\252\214\251\202\302\202\251\202\350\202\334\202\271\202\361\201B\n"
    "\220V\213K\203Z\201[\203u\202\267\202\351\202\306\214\273\215\335\203\215\201[\203h\202\263\202\352\202\304\202\242\202\351\203Q\201[\203\200\203f\201[\203^\202\252\n"
    "\221S\202\304\217\301\202\246\202\304\202\265\202\334\202\242\202\334\202\267\202\252\201A\202\346\202\353\202\265\202\242\202\305\202\267\202\251?",
#endif
};

char *option_captions_no_card_slot_a[6] = {
#if VERSION == VERSION_PAL
    "There is no Memory Card in Slot A.", "Es befindet sich keine Memory Card\n (Speicherkarte) in Steckplatz A.",
    "Il n'y a pas de Memory Card\n (carte m\351moire) dans le Slot A.",
    "No se ha detectado ninguna Memory Card\n (tarjeta de memoria) en la Ranura A.",
    "Nello Slot A non \350 inserita alcuna\n Memory Card (Scheda Memoria).", "\203X\203\215\203b\203g\202`\202\311\n"
    "\203\201\203\202\203\212\201[\203J\201[\203h\202\252\214\251\202\302\202\251\202\350\202\334\202\271\202\361\201B",
#elif VERSION == VERSION_JPN
    "There is no memory card\nin SLOT A.", "", "", "", "", "\203X\203\215\203b\203g\202`\202\311\n"
    "\203\201\203\202\203\212\201[\203J\201[\203h\202\252\214\251\202\302\202\251\202\350\202\334\202\271\202\361\201B",
#else
    "There is no Memory Card in Slot A.", "", "", "", "", "\203X\203\215\203b\203g\202`\202\311\n"
    "\203\201\203\202\203\212\201[\203J\201[\203h\202\252\214\251\202\302\202\251\202\350\202\334\202\271\202\361\201B",
#endif
};

char *option_captions_register_name[6] = {
#if VERSION == VERSION_PAL
    "Register this name on the Memory Card in Slot A.",
    "Registriere diesen Namen auf der\n Memory Card (Speicherkarte) in Steckplatz A.",
    "Enregistrez ce nom sur la Memory Card\n (carte m\351moire) dans le Slot A. ",
    "Registrar el nombre en la Memory Card\n (tarjeta de memoria) de la Ranura A.",
    "Vuoi registrare questo nome nella Memory Card\n (Scheda Memoria) nello Slot A?",
    "\202\261\202\314\226\274\221O\202\305\203\201\203\202\203\212\201[\203J\201[\203h\202\311\n"
    "\223o\230^\202\265\202\304\202\340\202\346\202\353\202\265\202\242\202\305\202\267\202\251?",
#elif VERSION == VERSION_JPN
    "", "", "", "", "", "\202\261\202\314\226\274\221O\202\305\203\201\203\202\203\212\201[\203J\201[\203h\202\311\n"
    "\223o\230^\202\265\202\304\202\340\202\346\202\353\202\265\202\242\202\305\202\267\202\251?",
#else
    "Register this name on the Memory Card in Slot A.", "", "", "", "",
    "\202\261\202\314\226\274\221O\202\305\203\201\203\202\203\212\201[\203J\201[\203h\202\311\n"
    "\223o\230^\202\265\202\304\202\340\202\346\202\353\202\265\202\242\202\305\202\267\202\251?",
#endif
};

char *option_captions_cannot_save_no_card[6] = {
#if VERSION == VERSION_PAL
    "No Memory Card can be found in Slot A.\nYou cannot save.",
    "Es befindet sich keine Memory Card\n(Speicherkarte) in Steckplatz A.\nEs kann nicht gespeichert werden.",
    "Aucune Memory Card (carte m\351moire)\n n'est d\351tect\351e dans le\n" " Slot A. Vous ne pouvez pas sauvegarder.",
    "No se ha detectado ninguna Memory Card\n (tarjeta de memoria) en la Ranura A.\n"
    " No se guardar\341 los datos del juego.",
    "Nello Slot A non \350 inserita alcuna\n Memory Card (Scheda Memoria).\n Impossibile salvare il gioco.",
    "\203X\203\215\203b\203g\202`\202\311\203\201\203\202\203\212\201[\203J\201[\203h\202\252\214\251\202\302\202\251\202\350\202\334\202\271\202\361\201B\n"
    "\203Z\201[\203u\202\305\202\253\202\334\202\271\202\361\202\305\202\265\202\275\201B",
#elif VERSION == VERSION_JPN
    "There is no memory card\nin SLOT A.", "", "", "", "",
    "\203X\203\215\203b\203g\202`\202\311\203\201\203\202\203\212\201[\203J\201[\203h\202\252\214\251\202\302\202\251\202\350\202\334\202\271\202\361\201B\n"
    "\203Z\201[\203u\202\305\202\253\202\334\202\271\202\361\202\305\202\265\202\275\201B",
#else
    "There is no Memory Card in Slot A.\n The game cannot be saved.", "", "", "", "",
    "\203X\203\215\203b\203g\202`\202\311\203\201\203\202\203\212\201[\203J\201[\203h\202\252\214\251\202\302\202\251\202\350\202\334\202\271\202\361\201B\n"
    "\203Z\201[\203u\202\305\202\253\202\334\202\271\202\361\202\305\202\265\202\275\201B",
#endif
};

u8 option_menu_drawn_cursor = 0xFFU;

s16 option_menu_drawn_submode = -1;

char option_str_format_s[3] = "%s";

#if VERSION == VERSION_PAL
u8 option_list_last = 0xFFU;

s16 option_list_last_scene = -1;
#endif

u8 option_confirm_drawn_cursor = 0xFFU;

s16 option_confirm_drawn_submode = -1;

/* Button guide flags of sels_disp_button_guide. */
#define OPTION_GUIDE_A (GUIDE_RETURN | GUIDE_ENTER)
#define OPTION_GUIDE_AB (GUIDE_CANCEL | GUIDE_ENTER)

/* Print with a half-scale drop shadow, except in Japanese. The Japanese version has no other language. */
#if VERSION == VERSION_JPN
#define OPTION_FONT_SHADOW()
#else
#define OPTION_FONT_SHADOW()           \
    if (main_language != LANGUAGE_JAPANESE) {           \
        font_enable_flags(FONT_PROPORTIONAL);        \
        font_set_space_scale(0.5f);              \
    }
#endif

void option_common_disp(void *context) {
    FontDrawPacket packet;
    packet = sprite_default_packet;
    packet.image = BMP_OPT_TOP_OPTION;
    packet.x = 167.0f;
    packet.y = 38.0f;
    packet.z = 0.5f;
    packet.flags = SPRITE_CENTER;
    SprToBuf(&packet);
}

static void option_draw_cursor(f32 x, f32 y, f32 z, f32 w, f32 h, f32 scale) {
    static const GXColor color = {0x00, 0xD0, 0xD0, 0x00};
    FontDrawPacket packet;

    packet = sprite_default_packet;
    packet.image = BMP_WHITE_MASK8X8;
    packet.x = x;
    packet.y = y;
    packet.z = z;
    packet.scale_x = (w + 78.0 * scale) / 8.0;
    packet.scale_y = (h + 28.0 * scale) / 8.0;
    packet.flags = SPRITE_CENTER;
    packet.alpha = 0.3 * (1.0 + mathutil_sin((option_blink_timer << 10) + 0x4000));
    packet.color = color;
    SprToBuf(&packet);
}

static void option_draw_cursor_dim(f32 x, f32 y, f32 z, f32 w, f32 h, f32 scale) {
    static const GXColor color = {0x00, 0xD0, 0xD0, 0x00};
    FontDrawPacket packet;

    packet = sprite_default_packet;
    packet.image = BMP_WHITE_MASK8X8;
    packet.x = x;
    packet.y = y;
    packet.z = z;
    packet.scale_x = (w + 78.0 * scale) / 8.0;
    packet.scale_y = (h + 28.0 * scale) / 8.0;
    packet.flags = SPRITE_CENTER;
    packet.alpha = 0.6f;
    packet.color = color;
    SprToBuf(&packet);
}

static void option_draw_mark(f32 x, f32 y, f32 z, f32 w) {
    static const GXColor color = {0xFF, 0x00, 0x00, 0x00};
    FontDrawPacket packet;

    packet = sprite_default_packet;
    packet.image = BMP_WHITE_MASK8X8;
    packet.x = x;
    packet.y = y;
    packet.z = z;
    packet.scale_x = w / 8.0;
    packet.scale_y = 3.5f;
    packet.flags = SPRITE_LEFT;
    packet.alpha = 0.3 * (1.0 + mathutil_sin((option_blink_timer << 10) + 0x4000));
    packet.color = color;
    SprToBuf(&packet);
}

static void option_draw_menu(OptionMenuItem *rows, u32 count, u8 *index, s32 y) {
    OptionMenuItem *entry;
    u32 row;
    u32 cursor;
    u32 i;
    f32 width;
    f32 w;
    f32 height;

    cursor = *index;
    font_reset();
    font_set_align(TEXT_CENTER | TEXT_MIDDLE);
    font_set_vertex_callback(sprite_outline_callback);
    font_set_vertex_callback_param(5.0f);
    width = 0.0f;
    for (i = 0, row = 0, entry = rows; i < count; i++, row += 2, entry++) {
        font_set_pos(320.0f, (row - (count - 1)) * 24 + y);
        OPTION_FONT_SHADOW();
        font_printf(option_str_format_s, OPTION_ROW_TEXT(entry->name));
        w = font_get_width(OPTION_ROW_TEXT(entry->name));
        if (w > width) {
            width = w;
        }
    }
    if (option_menu_drawn_cursor != cursor || option_menu_drawn_submode != mode_current_submode) {
        option_blink_timer = 0;
        option_menu_drawn_cursor = cursor;
        option_menu_drawn_submode = mode_current_submode;
    }
    option_draw_cursor(320.0f, (cursor * 2 - (count - 1)) * 24 + y, 0.15f, width, 0.0f, 1.0f);
    height = (count * 2 - 1) * 24;
#if VERSION == VERSION_PAL
    sprite_draw_window(0, 320.0f, y, 96.0 + width, 48.0 + height, 0.25f);
#else
    sprite_draw_window(0, 320.0f, 240.0f, 96.0 + width, 48.0 + height, 0.25f);
#endif
}

#if VERSION == VERSION_PAL
/* Draws a centred list of texts around y 240 + offset, with a blinking cursor while the list is active. */
void option_list_disp(u32 index, u32 count, s32 offset, char **texts, s32 dim) {
    u32 row;
    u32 i;
    f32 width;
    f32 w;
    f32 height;

    font_reset();
    font_set_align(TEXT_CENTER | TEXT_MIDDLE);
    font_set_vertex_callback(sprite_outline_callback);
    font_set_vertex_callback_param(5.0f);
    {
        char **entry = texts;
        s32 y = offset + 240;
        height = (count - 1) * 48 + 24;
        width = 0.0f;
        for (i = 0, row = 0; i < count; i++) {
            font_set_pos(320.0f, (row - (count - 1)) * 24 + y);
            OPTION_FONT_SHADOW();
            font_printf(option_str_format_s, *entry);
            w = font_get_width(*entry);
            if (w > width) {
                width = w;
            }
            row += 2;
            entry++;
        }
        if (option_list_last != index || option_list_last_scene != mode_current_submode) {
            option_blink_timer = 0;
            option_list_last = index;
            option_list_last_scene = mode_current_submode;
        }
        if (dim) {
            option_draw_cursor_dim(320.0f, (index * 2 - (count - 1)) * 24 + y, 0.15f, width, 0.0f, 1.0f);
        } else {
            option_draw_cursor(320.0f, (index * 2 - (count - 1)) * 24 + y, 0.15f, width, 0.0f, 1.0f);
        }
        sprite_draw_window(0, 320.0f, y, 96.0 + width, 48.0 + height, 0.25f);
    }
}
#endif

static void option_draw_confirm(u32 cursor, char *text) {
    f32 width;
    f32 span;
    f32 yes_width;
    f32 choice_width;
    f32 height;

    font_reset();
    font_set_align(TEXT_CENTER | TEXT_MIDDLE);
    font_set_z(0.005f);
    font_set_vertex_callback(sprite_outline_callback);
    font_set_vertex_callback_param(5.0f);
    OPTION_FONT_SHADOW();
    font_set_pos(320.0f, 216.0f);
    font_printf(option_str_format_s, text);
    width = font_get_width(text);
    yes_width = font_get_width(option_text_yes[main_language]);
    choice_width = font_get_width(option_captions_no[main_language]);
    if (yes_width > choice_width) {
        choice_width = yes_width;
    }
    span = 90.0 + choice_width;
    font_set_pos(320.0 - 0.5 * span, 264.0f);
    font_printf(option_str_format_s, option_text_yes[main_language]);
    font_set_pos(320.0 + 0.5 * span, 264.0f);
    font_printf(option_str_format_s, option_captions_no[main_language]);
    if (span + choice_width > width) {
        width = span + choice_width;
    }
    if (option_confirm_drawn_cursor != cursor || option_confirm_drawn_submode != mode_current_submode) {
        option_blink_timer = 0;
        option_confirm_drawn_cursor = cursor;
        option_confirm_drawn_submode = mode_current_submode;
    }
    option_draw_cursor(320.0 + span * (cursor == 0 ? -0.5 : 0.5), 264.0f, 0.015f, choice_width, 0.0f, 1.0f);
    height = 72.0f;
    sprite_draw_window(0, 320.0f, 240.0f, 96.0 + width, 48.0 + height, 0.025f);
}

void _prolog(void) {
    option_main_event_manager = alloc_from_heap(__OSCurrHeap, TASK_MANAGER_SIZE(0x40), "option.c", VERSION_SELECT(0x320, 0x3B9, 0x2E4));
    option_event_manager = alloc_from_heap(__OSCurrHeap, TASK_MANAGER_SIZE(0x40), "option.c", VERSION_SELECT(0x321, 0x3BA, 0x2E5));
    event_init(option_main_event_manager, 0x40);
    event_init(option_event_manager, 0x40);
    event_set_manager(option_main_event_manager);
    event_set_manager(option_event_manager);
    event_set("SelS_DispPolygonBG", SelS_DispPolygonBG, 0, 0x11);
    event_set("SelS_DispSpriteBG", (TaskCallback)SelS_DispSpriteBG, 0, 0x11);
    event_set("option_common_disp", option_common_disp, 0, 0x11);
    system_cursor.countdown = 0;
    system_cursor.selected = 0;
    option_ctrl_menu_cursor = 0;
    option_card_menu_cursor = 0;
    mode_next_submode = SMD_OPTION_MENU;
    option_needs_save = 0;
    rel_loader_mode_main = option_mode_main;
    rel_loader_mode_draw = option_mode_draw;
    rel_loader_submode_init = option_submode_init;
    scene_models_load(SCENE_MODELS_SEL);
    load_mode_bitmaps(3);
    bitmap_create_heap(IMAGE_GROUP_ADVAC);
    bitmap_cache_open(IMAGE_GROUP_ADVAC, 0);
    if (sound_streams != 0) {
        if (sound_streams->bgm == 0) {
            sound_streams->bgm = ADXT_Create(2, sound_streams->bgm_work, 0x25124);
        }
        if (sound_streams->voice == 0) {
            sound_streams->voice = ADXT_Create(2, sound_streams->voice_work, 0x25124);
        }
        sound_bgm_play_new(sound_streams->bgm, 0x37);
    }
}

NamedSubmodeEntry option_scenes[VERSION_SELECT(10, 11, 10)] = {
    {"SMD_OPTION_MENU", option_menu_init, option_menu_main, option_menu_exit},
    {"SMD_OPTION_SAVE_WAIT", option_save_wait_init, option_save_wait_main, option_save_wait_exit},
    {"SMD_OPTION_CTRL_MENU", option_ctrl_menu_init, option_ctrl_menu_main, option_ctrl_menu_exit},
    {"SMD_OPTION_CARD_MENU", option_card_menu_init, option_card_menu_main, option_card_menu_exit},
    {"SMD_OPTION_WIDE", option_wide_init, option_wide_main, option_wide_exit},
#if VERSION == VERSION_PAL
    {"SMD_OPTION_LANGUAGE", option_language_init, option_language_main, option_language_exit},
#endif
    {"SMD_OPTION_CALIB", option_calib_init, option_calib_main, option_calib_exit},
    {"SMD_OPTION_RUMBLE", option_rumble_init, option_rumble_main, option_rumble_exit},
    {"SMD_OPTION_PCUST", option_pcust_init, option_pcust_main, option_pcust_exit},
    {"SMD_OPTION_CARD_MANAGE", option_card_manage_init, option_card_manage_main, option_card_manage_exit},
    {"SMD_OPTION_CARD_GDATA", option_card_gdata_init, option_card_gdata_main, option_card_gdata_exit},
};

void option_mode_main(void) {
    option_blink_timer++;

    switch (system_cursor.countdown) {
    case 0:
        break;
    case 1:
        fade_begin(SCREEN_FADE_OUT, 15, option_event_manager);
        system_cursor.countdown = 2;
        break;
    case 2:
        if (fade_is_active() == 0) {
            mode_next = MD_SEL;
        }
        break;
    default:
        break;
    }
}

// Runs the main and the draw event manager for one frame.

void option_mode_draw(void) {
    event_set_manager(option_main_event_manager);
    event_exec();
    timer_set_main_events_done();

    event_set_manager(option_event_manager);
    event_exec();
}

// Ends the option mode: closes the bitmap cache, frees the images, ends both event managers

// and stops the music and the voice.

void _epilog(void) {
    screen_fade_set_alpha(0.0f);
    bitmap_cache_close(IMAGE_GROUP_ADVAC);
    bitmap_destroy_heap(IMAGE_GROUP_ADVAC);
    load_free_mode_bitmaps(3);
    scene_models_free(SCENE_MODELS_SEL);
    timer_clear_unread_flag();
    event_set_manager(option_main_event_manager);
    event_exit();
    event_set_manager(option_event_manager);
    event_exit();
    if (sound_streams != 0) {
        ADXT_SetOutVol(sound_streams->bgm, -999);
        ADXT_SetOutVol(sound_streams->voice, -999);
        ADXT_Stop(sound_streams->bgm);
        ADXT_Stop(sound_streams->voice);
    }
}

void option_submode_init(void) {
    s32 scene = mode_current_submode - SMD_OPTION_MENU;

    rel_loader_submode_main = option_scenes[scene].main;
    rel_loader_submode_exit = option_scenes[scene].exit;
    option_scenes[scene].init();
}

OptionMenuItem option_menu_items[VERSION_SELECT(3, 4, 3)] = {
#if VERSION == VERSION_PAL
    {SMD_OPTION_CTRL_MENU, {"Controller", "Controller", "Manette", "Mando", "Controller", "\203R\203\223\203g\203\215\201[\203\211\201["}},
    {SMD_OPTION_CARD_MENU,
        {"Memory Card", "Memory Card (Speicherkarte)", "Memory Card (carte m\351moire)",
            "Memory Card (tarjeta de memoria)", "Memory Card (Scheda Memoria)", "\203\201\203\202\203\212\201[\203J\201[\203h"}},
    {SMD_OPTION_WIDE,
        {"Screen Mode", "Bildschirmeinstellung", "Affichage", "Pantalla", "Modalit\340 schermo", "\211\346\226\312\203\202\201[\203h"}},
    {SMD_OPTION_LANGUAGE, {"Language", "Sprache", "Langue", "Idioma", "Lingua", "\214\276\214\352"}},
#elif VERSION == VERSION_JPN
    {SMD_OPTION_CTRL_MENU, "\203R\203\223\203g\203\215\201[\203\211"},
    {SMD_OPTION_CARD_MENU, "\203\201\203\202\203\212\201[\203J\201[\203h"},
    {SMD_OPTION_WIDE, "\211\346\226\312\203\202\201[\203h"},
#else
    {SMD_OPTION_CTRL_MENU, {"Controller", "", "", "", "", "\203R\203\223\203g\203\215\201[\203\211"}},
    {SMD_OPTION_CARD_MENU, {"Memory Card", "", "", "", "", "\203\201\203\202\203\212\201[\203J\201[\203h"}},
    {SMD_OPTION_WIDE, {"Screen Mode", "", "", "", "", "\211\346\226\312\203\202\201[\203h"}},
#endif
};

/* The Japanese version always prints the title at full size. */
static void option_draw_title(f32 y, f32 scale, char *text) {
    sprite_draw_text_in_window(0, 320.0f, y, 0.05f, 48.0f, VERSION_SELECT(scale, scale, 1.0f), text);
}

static f32 option_draw_caption(char *text) {
    f32 width;

#if VERSION != VERSION_JPN
    font_set_scale(0.8f, 0.8f);
#endif
    width = font_get_width(text);
    font_set_pos(320.0f, 110.0f);
    font_printf(option_str_format_s, text);
    return width;
}

void option_menu_disp(void *context) {
    font_reset();
    font_set_vertex_callback(sprite_outline_callback);
    font_set_vertex_callback_param(5.0f);
    OPTION_FONT_SHADOW();
    option_draw_title(110.0f, 1.0f, option_captions_change_option_settings[main_language]);
    option_draw_menu(option_menu_items, VERSION_SELECT(3, 4, 3), &system_cursor.selected, VERSION_SELECT(240, 270, 240));
    sels_disp_message_bar(option_captions_choose_up_down[main_language]);
    sels_disp_button_guide(OPTION_GUIDE_A);
}

void option_menu_init(void) {
    event_set_manager(option_event_manager);
    option_disp_event = event_set("option_menu_disp", option_menu_disp, 0, 5);
    option_next_submode = 0;
    fade_begin(SCREEN_FADE_IN, 15, option_event_manager);
}

static inline void option_change_submode(void) {
    if (fade_is_active() == 0) {
        mode_set_draw_before_exit(1);
        mode_next_submode = option_next_submode;
        option_next_submode = 0;
    }
}

void option_menu_main(void) {
    if (system_cursor.countdown <= 0) {
        if (option_next_submode != 0) {
            option_change_submode();
        } else {
            system_cursor.selected = option_step_selection(system_cursor.selected, 0, VERSION_SELECT(2, 3, 2), -1, 0);
            if ((pad_buttons[0].pressed.buttons >> PAD_B) & 1) {
                sound_se_play(SE_MENU_CANCEL);
                sound_fade_flags |= SOUND_FADE_BGM_OUT | SOUND_FADE_VOICE_OUT | SOUND_FADE_EFFECTS_OUT;
                system_cursor.countdown = 1;
            } else if ((pad_buttons[0].pressed.buttons >> PAD_A) & 1) {
                sound_se_play(SE_MENU_DECIDE);
                option_next_submode = option_menu_items[system_cursor.selected].id;
                fade_begin(SCREEN_FADE_OUT, 15, option_event_manager);
            }
        }
    }
}

// Removes the drawing event.

void option_menu_exit(void) {
    if (option_disp_event != 0) {
        event_set_manager(option_event_manager);
        event_remove(option_disp_event);
        option_disp_event = 0;
    }
}

static void option_calib_set_kind(s32 port) {
    switch (pad_get_controller_kind(port)) {
    default:
    case CONTROLLER_PAD:
        option_calib_is_wheel = 0;
        break;
    case CONTROLLER_WHEEL:
    case CONTROLLER_WHEEL_TWO_AXES:
    case CONTROLLER_WHEEL_4:
        option_calib_is_wheel = 1;
        break;
    }
}

static void option_calib_set_default_ranges(s32 port) {
    option_calib_set_kind(port);
    switch (option_calib_is_wheel) {
    case 0:
        option_calib_stick_dead = (StickRange){8, 8};
        break;
    case 1:
        option_calib_max_range = (StickRange){0x78, 0x78};
        option_calib_dead_range = (StickRange){6, 6};
        break;
    }
}

/* The sound of a new gate point, at most once in 3 frames. */

static void option_calib_play_gate_se(void) {
    if (option_calib_gate_se_cooldown == 0) {
        sound_se_play(SE_MENU_TICK);
        option_calib_gate_se_cooldown = 3;
    }
}

static void option_calib_init_port(s32 port) {
    option_calib_set_kind(port);
    switch (option_calib_is_wheel) {
    case 0:
        option_calib_gate_points[0] = (StickPoint){0x25, 0};
        option_calib_gate_points[1] = (StickPoint){0x1A, 0x1A};
        option_calib_gate_points[2] = (StickPoint){0, 0x25};
        option_calib_gate_points[3] = (StickPoint){-0x1A, 0x1A};
        option_calib_gate_points[4] = (StickPoint){-0x25, 0};
        option_calib_gate_points[5] = (StickPoint){-0x1A, -0x1A};
        option_calib_gate_points[6] = (StickPoint){0, -0x25};
        option_calib_gate_points[7] = (StickPoint){0x1A, -0x1A};
        option_calib_stick_dead = pad_main_stick_dead_zones[port];
        mem_util_set(option_calib_extreme_points, 0, 0x10);
        mem_util_set(option_calib_corrected_points, 0, 0x10);
        break;
    case 1:
        option_calib_max_range = pad_axis_max_ranges[port];
        option_calib_dead_range = pad_axis_dead_zones[port];
        break;
    }
}

static inline void option_calib_set_gate_point(s32 k, s32 x, s32 y) {
    option_calib_play_gate_se();
    option_calib_gate_points[k].x = x;
    option_calib_gate_points[k].y = y;
}

/* pad_clamp_stick_gate maps the stick position at p through the measured gate (0x20) and dead zone (0x14) */

static inline void option_calib_correct_point(s8 *p) {
    pad_clamp_stick_gate(p, p + 1, option_calib_gate_points, &option_calib_stick_dead);
}

void option_calib_update_stick(s32 port) {
    StickRange prev;
    u16 *rep;
    s32 x;
    s32 y;
    u16 ang;
    s32 i;
    f32 gate_len;
    f32 far_len;
    f32 len;

    if (option_calib_gate_se_cooldown != 0) {
        option_calib_gate_se_cooldown--;
    }
    prev = option_calib_stick_dead;
    /* 0x14-byte pad records; the repeated buttons (+0x10) are read through the stepped pointer (retail lhzu) */
    rep = &pad_buttons[0].held.buttons;
    rep += port * 10;
    if (((*(rep += 8) >> 1) & 1) && option_calib_stick_dead.x < 50) {
        option_calib_stick_dead.x++;
    }
    if ((*rep & 1) && option_calib_stick_dead.x != 0) {
        option_calib_stick_dead.x--;
    }
    if (((*rep >> 3) & 1) && option_calib_stick_dead.y < 50) {
        option_calib_stick_dead.y++;
    }
    if (((*rep >> 2) & 1) && option_calib_stick_dead.y != 0) {
        option_calib_stick_dead.y--;
    }
    if (prev.x != option_calib_stick_dead.x || prev.y != option_calib_stick_dead.y) {
        sound_se_play(SE_MENU_TICK);
    }
    x = pad_status[port].stickX;
    y = pad_status[port].stickY;
    ang = mathutil_atan2(y, x);
    if ((ang & 0x3FFF) >= 0x1000 && (ang & 0x3FFF) <= 0x3000) {
        /* diagonals: 1, 3, 5, 7 */
        if (y > 0) {
            i = (x > 0) ? 1 : 3;
        } else {
            i = (x < 0) ? 5 : 7;
        }
        gate_len = mathutil_sum_of_sq_2(option_calib_gate_points[i].x, option_calib_gate_points[i].y);
        far_len = mathutil_sum_of_sq_2(option_calib_extreme_points[i].x, option_calib_extreme_points[i].y);
        len = mathutil_sum_of_sq_2(x, y);
        if (gate_len < len) {
            option_calib_set_gate_point(i, x, y);
        }
        if (far_len < len) {
            option_calib_extreme_points[i].x = x;
            option_calib_corrected_points[i].x = x;
            option_calib_corrected_points[i].y = y;
            option_calib_extreme_points[i].y = y;
            option_calib_correct_point(&option_calib_corrected_points[i].x);
        }
        return;
    }
    if (option_calib_gate_points[0].x < x && (ang > 0xF000 || ang < 0x1000)) {
        option_calib_set_gate_point(0, x, y);
    }
    if (option_calib_gate_points[2].y < y && ang > 0x3000 && ang < 0x5000) {
        option_calib_set_gate_point(2, x, y);
    }
    if (option_calib_gate_points[4].x > x && ang > 0x7000 && ang < 0x9000) {
        option_calib_set_gate_point(4, x, y);
    }
    if (option_calib_gate_points[6].y > y && ang > 0xB000 && ang < 0xD000) {
        option_calib_set_gate_point(6, x, y);
    }
    if (option_calib_extreme_points[0].x < x) {
        option_calib_corrected_points[0].x = x;
        option_calib_extreme_points[0].x = x;
        option_calib_corrected_points[0].y = y;
        option_calib_extreme_points[0].y = y;
        option_calib_correct_point(&option_calib_corrected_points[0].x);
    }
    if (option_calib_extreme_points[2].y < y) {
        option_calib_extreme_points[2].x = x;
        option_calib_corrected_points[2].x = x;
        option_calib_corrected_points[2].y = y;
        option_calib_extreme_points[2].y = y;
        option_calib_correct_point(&option_calib_corrected_points[2].x);
    }
    if (option_calib_extreme_points[4].x > x) {
        option_calib_extreme_points[4].x = x;
        option_calib_corrected_points[4].x = x;
        option_calib_corrected_points[4].y = y;
        option_calib_extreme_points[4].y = y;
        option_calib_correct_point(&option_calib_corrected_points[4].x);
    }
    if (option_calib_extreme_points[6].y > y) {
        option_calib_extreme_points[6].x = x;
        option_calib_corrected_points[6].x = x;
        option_calib_corrected_points[6].y = y;
        option_calib_extreme_points[6].y = y;
        option_calib_correct_point(&option_calib_corrected_points[6].x);
    }
}

/* Sets up the 2D projection; widescreen stretches the width by 4/3. */
static void option_begin_2d(void) {
    f32 width;

    gxutil_save_projection();
    screen_2d_get_size(&option_saved_screen_width, &option_saved_screen_height);
    width = option_saved_screen_width;
    if (screen_is_wide()) {
        width *= 1.3333334f;
    }
    screen_2d_set_size(width, option_saved_screen_height);
    screen_2d_setup_projection();
    mathutil_mtxA_from_identity();
    mathutil_mtxA_translate_xyz(0.5f * (width - option_saved_screen_width), 0.0f, 0.0f);
    gxutil_load_pos_nrm_mtxA();
    gx_cache_set_num_chans(1);
    gx_cache_set_num_tex_gens(0);
    gx_cache_set_num_tev_stages(1);
    gx_cache_set_tev_direct(GX_TEVSTAGE0);
    gx_cache_set_chan_ctrl(GX_COLOR0A0, 0, GX_SRC_VTX, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_CLAMP, GX_AF_NONE);
    gx_cache_set_tev_swap_mode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP0);
    gx_cache_set_tev_order(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    gx_cache_set_tev_color_in(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_RASC, GX_CC_C0);
    gx_cache_set_tev_color_op(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
    gx_cache_set_tev_alpha_in(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_RASA, GX_CA_A0);
    gx_cache_set_tev_alpha_op(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
    gx_cache_set_blend_mode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    gx_cache_set_cull_mode(GX_CULL_NONE);
    gx_cache_set_z_mode(1, GX_LEQUAL, 1);
    gxutil_set_vtx_desc_direct(GX_VA_BIT(GX_VA_POS));
}

static void option_end_2d(void) {
    gx_cache_set_line_width(6, GX_TO_ZERO);
    screen_2d_set_size(option_saved_screen_width, option_saved_screen_height);
    gxutil_restore_projection();
}

/* Screen origin of the left or right pad panel, and the depth of layer `depth`. */
static void option_panel_origin(s32 left, u16 depth, f32 *x, f32 *y, f32 *z) {
    if (left) {
        *x = 160.0f;
        *y = 210.0f;
    } else {
        *x = 480.0f;
        *y = 210.0f;
    }
    *z = -0.01f * depth;
}

/* Stick units to panel pixels. */
static void option_panel_scale(f32 *sx, f32 *sy) {
    *sy = 1.1f;
    *sx = 1.4f;
}

// Draw a framed text box (filled quad plus outline) with an inner frame.

void option_calib_draw_panel(u16 depth, s32 left, GXColor border, GXColor fill, const char *text) {
    f32 x;
    f32 y;
    f32 z;
    f32 frame_z;
    f32 x1;
    f32 halfW;
    f32 x0;
    f32 height;
    f32 frameW;
    f32 frameH;

    option_panel_origin(left, depth, &x, &y, &z);

    font_reset();
    font_set_align(TEXT_CENTER);
    font_set_vertex_callback(sprite_outline_callback);
    font_set_vertex_callback_param(5.0f);
#if VERSION != VERSION_PAL
    font_set_scale(0.8f, 0.8f);
#endif
    OPTION_FONT_SHADOW();
    halfW = 0.5f * (20.0f + font_get_max_width(text));
    height = 10.0f + font_get_height(text);
    frameW = 140.0f;
    frameH = 110.0f;

    GXSetTevColor(GX_TEVREG0, fill);
    GXBegin(GX_QUADS, GX_VTXFMT7, 4);
    x0 = x - halfW;
    /* height becomes the top edge, halfW the right edge */
    height = (y - frameH) - height;
    frame_z = 0.01f + z;
    x1 = x + halfW;
    GXPosition3f32(x0, height, frame_z);
    GXPosition3f32(x1, height, frame_z);
    GXPosition3f32(x1, y - frameH, frame_z);
    GXPosition3f32(x0, y - frameH, frame_z);
    gx_cache_set_line_width(10, GX_TO_ZERO);

    GXSetTevColor(GX_TEVREG0, border);
    GXBegin(GX_LINES, GX_VTXFMT7, 2);
    GXPosition3f32(x0, height, frame_z);
    GXPosition3f32(x1, height, frame_z);
    GXBegin(GX_LINES, GX_VTXFMT7, 2);
    GXPosition3f32(x1, height, frame_z);
    GXPosition3f32(x1, y - frameH, frame_z);
    GXBegin(GX_LINES, GX_VTXFMT7, 2);
    GXPosition3f32(x1, y - frameH, frame_z);
    GXPosition3f32(x0, y - frameH, frame_z);
    GXBegin(GX_LINES, GX_VTXFMT7, 2);
    GXPosition3f32(x0, y - frameH, frame_z);
    GXPosition3f32(x0, height, frame_z);
    font_set_pos(x, 5.0f + height);
    font_print(text);

    GXSetTevColor(GX_TEVREG0, fill);
    GXBegin(GX_QUADS, GX_VTXFMT7, 4);
    GXPosition3f32(x - frameW, y - frameH, z - 0.001f);
    GXPosition3f32(x + frameW, y - frameH, z - 0.001f);
    GXPosition3f32(x + frameW, y + frameH, z - 0.001f);
    GXPosition3f32(x - frameW, y + frameH, z - 0.001f);

    GXSetTevColor(GX_TEVREG0, border);
    GXBegin(GX_LINES, GX_VTXFMT7, 2);
    GXPosition3f32(x - frameW, y - frameH, z);
    GXPosition3f32(x + frameW, y - frameH, z);
    GXBegin(GX_LINES, GX_VTXFMT7, 2);
    GXPosition3f32(x + frameW, y - frameH, z);
    GXPosition3f32(x + frameW, y + frameH, z);
    GXBegin(GX_LINES, GX_VTXFMT7, 2);
    GXPosition3f32(x + frameW, y + frameH, z);
    GXPosition3f32(x - frameW, y + frameH, z);
    GXBegin(GX_LINES, GX_VTXFMT7, 2);
    GXPosition3f32(x - frameW, y + frameH, z);
    GXPosition3f32(x - frameW, y - frameH, z);
}

static void option_print_stick(s32 left, s32 vx, s32 vy) {
    font_reset();
    font_set_scale(0.5625f, 0.75f);
    font_enable_flags(FONT_PROPORTIONAL);
    if (left) {
        font_set_pos(24.0f, 105.0f);
    } else {
        font_set_pos(345.0f, 105.0f);
    }
    font_printf("X:%4d\n", vx);
    font_printf("Y:%4d", vy);
}

static inline void set_color(GXColor c) {
    GXSetTevColor(GX_TEVREG0, c);
}

static inline void draw_fan(GXColor c, f32 *xs, f32 *ys, f32 z) {
    s32 j;
    f32 cx;
    f32 cy;
    set_color(c);
    GXBegin(GX_TRIANGLEFAN, GX_VTXFMT7, 10);
    cx = 160.0f;
    cy = 210.0f;
    GXPosition3f32(cx, cy, z);
    for (j = 0; j != 9; j++) {
        GXPosition3f32(cx + 1.4f * xs[j % 8], cy - 1.1f * ys[j % 8], z);
    }
}

static inline void draw_marker(f32 ox, f32 x, f32 y) {
    FontDrawPacket packet;
    f32 sx;
    f32 sy;
    option_panel_scale(&sx, &sy);
    x *= sx;
    y *= sy;
    x = ox + x;
    y = 210.0f - y;
    packet = sprite_default_packet;
    packet.x = x;
    packet.y = y;
    packet.z = 0.03f;
    packet.flags = SPRITE_CENTER;
    packet.image = BMP_COM_CURSOR;
    SprToBuf(&packet);
}

void option_calib_draw_stick(void) {
    GXColor gate_line_color = {0x00, 0xFF, 0x00, 0xFF};
    GXColor raw_fan_color = {0xFF, 0x00, 0x00, 0x80};
    GXColor dead_fan_color = {0x00, 0x00, 0xFF, 0x80};
    GXColor panel_border_color = {0x68, 0x7E, 0xA0, 0xFF};
    GXColor panel_fill_color = {0x20, 0x20, 0x20, 0xA0};
    GXColor unused_color = {0xFF, 0xFF, 0xFF, 0x80};
    f32 rawx[8];
    f32 rawy[8];
    f32 normx[8];
    f32 normy[8];
    f32 dead_x;
    f32 dead_y;
    f32 x0;
    f32 y0;
    f32 x1;
    f32 y1;
    u32 i;
    s8 tx;
    s8 ty;
    s8 sx;
    s8 sy;

    option_begin_2d();

    dead_x = option_calib_stick_dead.x;
    dead_y = option_calib_stick_dead.y;
    if (dead_x < 1.0f) {
        dead_x = 1.0f;
    }
    if (dead_y < 1.0f) {
        dead_y = 1.0f;
    }
    for (i = 0; i < 8; i++) {
        x0 = option_calib_gate_points[(s8)i].x;
        sx = x0;
        y0 = option_calib_gate_points[(s8)i].y;
        sy = y0;
        x1 = option_calib_gate_points[(i + 1) & 7].x;
        y1 = option_calib_gate_points[(i + 1) & 7].y;
        x0 = CLAMP_LOW_FIRST(x0, -125.0f, 125.0f);
        y0 = CLAMP_LOW_FIRST(y0, -125.0f, 125.0f);
        x1 = CLAMP_LOW_FIRST(x1, -125.0f, 125.0f);
        y1 = CLAMP_LOW_FIRST(y1, -125.0f, 125.0f);
        pad_clamp_stick_gate(&sx, &sy, option_calib_gate_points, &option_calib_stick_dead);
        x0 *= 0.8f;
        y0 *= 0.8f;
        x1 *= 0.8f;
        y1 *= 0.8f;
        set_color(gate_line_color);
        gx_cache_set_line_width(6, GX_TO_ZERO);
        GXBegin(GX_LINES, GX_VTXFMT7, 2);
        GXPosition3f32(160.0f + 1.4f * x0, 210.0f - 1.1f * y0, -0.04f);
        GXPosition3f32(160.0f + 1.4f * x1, 210.0f - 1.1f * y1, -0.04f);
        rawx[i] = x0;
        rawy[i] = y0;
        normx[i] = x0 / 100.0f * dead_x;
        normy[i] = y0 / 100.0f * dead_y;
    }
    draw_fan(dead_fan_color, normx, normy, -0.04f);
    draw_fan(raw_fan_color, rawx, rawy, -0.049999997f);
    option_calib_draw_panel(6, 0, panel_border_color, panel_fill_color, option_captions_after_correction[main_language]);
    option_calib_draw_panel(6, 1, panel_border_color, panel_fill_color, option_captions_before_correction[main_language]);

    tx = CLAMP_LOW_FIRST(option_calib_stick_x, -125, 125);
    ty = CLAMP_LOW_FIRST(option_calib_stick_y, -125, 125);
    draw_marker(160.0f, 0.8f * tx, 0.8f * ty);
    option_print_stick(1, tx, ty);

    pad_clamp_stick_gate(&tx, &ty, option_calib_gate_points, &option_calib_stick_dead);
    draw_marker(480.0f, tx, ty);
    option_print_stick(0, tx, ty);

    option_end_2d();
}

/* GX write-gather pipe: every store is a FIFO push, so it must stay volatile. */

void option_calib_draw_value(char *label, s32 above, u16 depth, GXColor outline, GXColor fill, s32 value) {
    char buf[64];
    f32 top;
    f32 half_width;
    f32 left;
    f32 bottom;
    f32 y;
    f32 half_height;
    f32 z;
    f32 right;

    font_reset();
    font_set_vertex_callback(sprite_outline_callback);
    font_set_vertex_callback_param(5.0f);
    font_set_scale(0.8f, 0.8f);
#if VERSION == VERSION_JPN
    sprintf(buf, "%s%4d", label, value);
    half_width = 90.0f;
#else
    if (main_language == LANGUAGE_JAPANESE) {
        sprintf(buf, "%s%4d", label, value);
        half_width = 90.0f;
    } else {
        sprintf(buf, option_str_format_s, label, value);
        half_width = 135.0f;
    }
#endif
    y = 300.0f;
    half_height = 0.5f * (10.0f + font_get_height(buf));
    z = -0.01f * depth;
    if (above) {
        y -= 50.0f + half_height;
    } else {
        y += 50.0f + half_height;
    }
    GXSetTevColor(GX_TEVREG0, fill);
    GXBegin(GX_QUADS, GX_VTXFMT7, 4);
    top = y - half_height;
    bottom = y + half_height;
    left = 320.0f - half_width;
    right = 320.0f + half_width;
    GXPosition3f32(left, top, z);
    GXPosition3f32(right, top, z);
    GXPosition3f32(right, bottom, z);
    GXPosition3f32(left, bottom, z);
    gx_cache_set_line_width(10, GX_TO_ZERO);
    GXSetTevColor(GX_TEVREG0, outline);
    GXBegin(GX_LINES, GX_VTXFMT7, 2);
    GXPosition3f32(left, top, z);
    GXPosition3f32(right, top, z);
    GXBegin(GX_LINES, GX_VTXFMT7, 2);
    GXPosition3f32(right, top, z);
    GXPosition3f32(right, bottom, z);
    GXBegin(GX_LINES, GX_VTXFMT7, 2);
    GXPosition3f32(right, bottom, z);
    GXPosition3f32(left, bottom, z);
    GXBegin(GX_LINES, GX_VTXFMT7, 2);
    GXPosition3f32(left, bottom, z);
    GXPosition3f32(left, top, z);
#if VERSION == VERSION_JPN
    font_set_align(TEXT_CENTER | TEXT_MIDDLE);
    font_set_pos(320.0f, y);
    font_print(buf);
#else
    if (main_language == LANGUAGE_JAPANESE) {
        font_set_align(TEXT_CENTER | TEXT_MIDDLE);
        font_set_pos(320.0f, y);
        OPTION_FONT_SHADOW();
        font_print(buf);
    } else {
        font_set_align(TEXT_LEFT | TEXT_MIDDLE);
        OPTION_FONT_SHADOW();
#if VERSION == VERSION_PAL
        if (main_language != LANGUAGE_ENGLISH) {
            font_set_scale(0.6f, 0.8f);
        } else {
            font_set_scale(0.8f, 0.8f);
        }
#endif
        font_set_pos(192.0f, y);
        font_print(buf);
        font_set_pos(380.0f, y);
        font_printf("%4d", value);
    }
#endif
}

/* Corners of the bar panel. */
static void option_bar_rect(f32 *x0, f32 *y0, f32 *x1, f32 *y1) {
    *x0 = 64.0f;
    *y0 = 280.0f;
    *x1 = 576.0f;
    *y1 = 320.0f;
}

// Draws a filled box centred on x=320 with an outline in a second colour.

void option_calib_draw_range(u16 depth, GXColor outline, GXColor fill, f32 left_len, f32 right_len) {
    f32 right;
    f32 left;
    f32 z;
    f32 top;
    f32 bottom;
    f32 zFill;
    f32 scale = 2.0f;

    left_len *= scale;
    right_len *= scale;
    GXSetTevColor(GX_TEVREG0, fill);
    GXBegin(GX_QUADS, GX_VTXFMT7, 4);
    top = 280.0f;
    bottom = 320.0f;
    left = bottom - left_len;
    right = bottom + right_len;
    GX_WRITE_F32(left);
    GX_WRITE_F32(top);
    z = -0.01f * depth;
    zFill = z - 0.001f;
    GX_WRITE_F32(zFill);
    GX_WRITE_F32(right);
    GX_WRITE_F32(top);
    GX_WRITE_F32(zFill);
    GX_WRITE_F32(right);
    GX_WRITE_F32(bottom);
    GX_WRITE_F32(zFill);
    GX_WRITE_F32(left);
    GX_WRITE_F32(bottom);
    GX_WRITE_F32(zFill);

    GXSetTevColor(GX_TEVREG0, outline);
    gx_cache_set_line_width(10, GX_TO_ZERO);
    GXBegin(GX_LINES, GX_VTXFMT7, 2);
    GXPosition3f32(left, top, z);
    GXPosition3f32(right, top, z);
    GXBegin(GX_LINES, GX_VTXFMT7, 2);
    GXPosition3f32(right, top, z);
    GXPosition3f32(right, bottom, z);
    GXBegin(GX_LINES, GX_VTXFMT7, 2);
    GXPosition3f32(right, bottom, z);
    GXPosition3f32(left, bottom, z);
    GXBegin(GX_LINES, GX_VTXFMT7, 2);
    GXPosition3f32(left, bottom, z);
    GXPosition3f32(left, top, z);
}

/* Tip of a bar marker: turns the bar position in *x into a screen x, and picks the side of the bar at 300. */
static void option_marker_pos(s32 below, f32 *x, f32 *y, f32 *d) {
    *x = 320.0f + 2.0f * *x;
    *y = 300.0f;
    if (below) {
        *y += 32.0f;
        *d = -10.0f;
    } else {
        *y -= 32.0f;
        *d = 10.0f;
    }
}

static inline void bar_marker(f32 x, s32 below, GXColor fill, GXColor line) {
    f32 y;
    f32 d;
    option_marker_pos(below, &x, &y, &d);
    GXSetTevColor(GX_TEVREG0, fill);
    GXBegin(GX_TRIANGLES, GX_VTXFMT7, 3);
    GXPosition3f32(x - d, y - d, -0.031f);
    GXPosition3f32(x + d, y - d, -0.031f);
    GXPosition3f32(x, y + d, -0.031f);

    GXSetTevColor(GX_TEVREG0, line);
    gx_cache_set_line_width(10, GX_TO_ZERO);
    GXBegin(GX_LINES, GX_VTXFMT7, 2);
    GXPosition3f32(x - d, y - d, -0.03f);
    GXPosition3f32(x + d, y - d, -0.03f);
    GXBegin(GX_LINES, GX_VTXFMT7, 2);
    GXPosition3f32(x + d, y - d, -0.03f);
    GXPosition3f32(x, y + d, -0.03f);
    GXBegin(GX_LINES, GX_VTXFMT7, 2);
    GXPosition3f32(x, y + d, -0.03f);
    GXPosition3f32(x - d, y - d, -0.03f);
}

static inline void bar_panel(f32 x0, f32 y0, f32 x1, f32 y1, GXColor fill, GXColor line) {
    GXSetTevColor(GX_TEVREG0, fill);
    GXBegin(GX_QUADS, GX_VTXFMT7, 4);
    GXPosition3f32(x0, y0, -0.06f);
    GXPosition3f32(x1, y0, -0.06f);
    GXPosition3f32(x1, y1, -0.06f);
    GXPosition3f32(x0, y1, -0.06f);

    GXSetTevColor(GX_TEVREG0, line);
    gx_cache_set_line_width(10, GX_TO_ZERO);
    GXBegin(GX_LINES, GX_VTXFMT7, 2);
    GXPosition3f32(x0, y0, -0.01f);
    GXPosition3f32(x1, y0, -0.01f);
    GXBegin(GX_LINES, GX_VTXFMT7, 2);
    GXPosition3f32(x1, y0, -0.01f);
    GXPosition3f32(x1, y1, -0.01f);
    GXBegin(GX_LINES, GX_VTXFMT7, 2);
    GXPosition3f32(x1, y1, -0.01f);
    GXPosition3f32(x0, y1, -0.01f);
    GXBegin(GX_LINES, GX_VTXFMT7, 2);
    GXPosition3f32(x0, y1, -0.01f);
    GXPosition3f32(x0, y0, -0.01f);

}

void option_calib_draw_wheel(void) {
    GXColor panel_border_color = {0x68, 0x7E, 0xA0, 0xFF};
    GXColor outline_color = {0x00, 0xFF, 0x00, 0xFF};
    GXColor panel_fill_color = {0x20, 0x20, 0x20, 0xA0};
    GXColor max_range_color = {0xFF, 0x00, 0x00, 0x80};
    GXColor dead_range_color = {0x00, 0x00, 0xFF, 0x80};
    GXColor marker_color = {0xFF, 0xFF, 0x00, 0xFF};
    f32 value;
    f32 x0;
    f32 y0;
    f32 x1;
    f32 y1;

    option_begin_2d();

    option_bar_rect(&x0, &y0, &x1, &y1);
    bar_panel(x0, y0, x1, y1, panel_fill_color, panel_border_color);

    option_calib_draw_range(4, outline_color, dead_range_color, option_calib_dead_range.y, option_calib_dead_range.x);
    option_calib_draw_range(5, outline_color, max_range_color, option_calib_max_range.y, option_calib_max_range.x);

    bar_marker(option_calib_stick_x, 0, marker_color, outline_color);
    option_calib_draw_value(
        option_captions_before_correction[main_language], 1, 4, panel_border_color, panel_fill_color, option_calib_stick_x);

    value = pad_clamp_axis(option_calib_stick_x, &option_calib_max_range.x, &option_calib_dead_range.x);
    bar_marker(1.28f * value, 1, marker_color, outline_color);
    option_calib_draw_value(option_captions_after_correction[main_language], 0, 4, panel_border_color, panel_fill_color, value);

    option_end_2d();
}

/* Draws the controller calibration screen. The .bss byte at 0x5A picks the step (retail English texts):
 * 0 "Adjust the Calibration. Press the A Button on the Controller you want adjusted.", 1 "Save changes?",
 * 2 the Control Stick (option_calib_draw_stick) or steering wheel (option_calib_draw_wheel) adjustment, 3 "Is this OK?",
 * 4 "The Controller has been disconnected. Reconnect the Controller in Socket %d ...", 5 "Return to the default
 * settings?". The guide text and flags go to sels_disp_message_bar and sels_disp_button_guide at the end. */

static inline void option_draw_disconnected(u8 count) {
    char buf[512];

    font_reset();
    font_set_vertex_callback(sprite_outline_callback);
    font_set_vertex_callback_param(5.0f);
    OPTION_FONT_SHADOW();
    sprintf(buf, option_captions_controller_disconnected[main_language], count + 1);
    option_draw_title(240.0f, 0.8f, buf);
}

/* Draws the controller calibration screen for the current step. */
void option_calib_disp(void *context) {
    char *guide;
    u32 flags;
    u8 count;
    char buf[512];
#if VERSION == VERSION_PAL
    f32 scale;
#endif

    guide = option_captions_please_wait[main_language];
    flags = GUIDE_RETURN;
    font_reset();
    font_set_align(TEXT_CENTER);
    font_set_vertex_callback(sprite_outline_callback);
    font_set_vertex_callback_param(5.0f);
    OPTION_FONT_SHADOW();
    switch (option_calib_step) {
    case CALIB_STEP_WAIT_PORT:
        flags = OPTION_GUIDE_A;
        guide = option_captions_press_a_to_adjust[main_language];
        option_draw_title(240.0f, 1.0f, option_captions_adjust_calibration[main_language]);
        break;
    case CALIB_STEP_LEAVE:
        if (option_calib_confirm_open == 0) {
            flags = 0;
            guide = option_captions_please_wait[main_language];
        } else {
            flags = OPTION_GUIDE_AB;
            guide = option_captions_choose_up_down[main_language];
            option_draw_confirm(option_calib_confirm_cursor & 1, option_captions_save_changes[main_language]);
        }
        break;
    case CALIB_STEP_ADJUST:
        switch (option_calib_is_wheel) {
        case 0:
#if VERSION == VERSION_PAL
            switch (main_language) {
            case LANGUAGE_GERMAN:
                scale = 0.55f;
                break;
            case LANGUAGE_FRENCH:
                scale = 0.65f;
                break;
            default:
                scale = 0.62f;
                break;
            }
            flags = OPTION_GUIDE_AB;
            guide = option_captions_rotate_stick[main_language];
            sprite_draw_text_in_window(0, 320.0f, 368.8f, 0.05f, 38.4f, scale, option_captions_calibrate_circle[main_language]);
#else
            flags = OPTION_GUIDE_AB;
            guide = option_captions_rotate_stick[main_language];
            sprite_draw_text_in_window(0, 320.0f, 368.8f, 0.05f, 38.4f, VERSION_SELECT(0.7f, 0.7f, 0.8f),
                option_captions_calibrate_circle[main_language]);
#endif
            option_calib_draw_stick();
            break;
        case 1:
            flags = OPTION_GUIDE_A;
            guide = option_captions_adjust_wheel[main_language];
#if VERSION == VERSION_PAL
            if (main_language == LANGUAGE_GERMAN) {
                sprite_draw_text_in_window(0, 320.0f, 136.7f, 0.05f, 38.4f, 0.7f, option_captions_calibrate_wheel[main_language]);
            } else {
                sprite_draw_text_in_window(0, 320.0f, 136.7f, 0.05f, 38.4f, 0.8f, option_captions_calibrate_wheel[main_language]);
            }
#else
            sprite_draw_text_in_window(0, 320.0f, 136.7f, 0.05f, 38.4f, 0.8f, option_captions_calibrate_wheel[main_language]);
#endif
            option_calib_draw_wheel();
            break;
        }
        break;
    case CALIB_STEP_CONFIRM:
        flags = OPTION_GUIDE_AB;
        guide = option_captions_choose_up_down[main_language];
        option_draw_confirm(option_calib_confirm_cursor, option_captions_is_this_ok[main_language]);
        switch (option_calib_is_wheel) {
        case 0:
            option_calib_draw_stick();
            break;
        case 1:
            option_calib_draw_wheel();
            break;
        }
        break;
    case CALIB_STEP_DISCONNECTED:
        count = option_calib_port;
        guide = "";
        flags = 0;
        option_draw_disconnected(count);
        break;
    case CALIB_STEP_DEFAULTS:
        flags = OPTION_GUIDE_AB;
        guide = option_captions_choose_up_down[main_language];
        option_draw_confirm(option_calib_confirm_cursor, option_captions_return_to_defaults[main_language]);
        switch (option_calib_is_wheel) {
        case 0:
            option_calib_draw_stick();
            break;
        case 1:
            option_calib_draw_wheel();
            break;
        }
        break;
    }
    sels_disp_message_bar(guide);
    sels_disp_button_guide(flags);
}

void option_calib_init(void) {
    event_set_manager(option_event_manager);
    option_disp_event = event_set("option_calib_disp", option_calib_disp, 0, 20);
    mem_util_copy(option_calib_saved_gates, pad_main_stick_gates, sizeof(option_calib_saved_gates));
    mem_util_copy(option_calib_saved_stick_dead_zones, pad_main_stick_dead_zones, sizeof(option_calib_saved_stick_dead_zones));
    mem_util_copy(option_calib_saved_max_ranges, pad_axis_max_ranges, sizeof(option_calib_saved_max_ranges));
    mem_util_copy(option_calib_saved_wheel_dead_zones, pad_axis_dead_zones, sizeof(option_calib_saved_wheel_dead_zones));
    option_calib_step = CALIB_STEP_WAIT_PORT;
    option_calib_confirm_cursor = 0;
    option_calib_confirm_open = 0;
    option_next_submode = 0;
    fade_begin(SCREEN_FADE_IN, 15, option_event_manager);
    option_calib_stick_x = pad_status[option_calib_port].stickX;
    option_calib_stick_y = pad_status[option_calib_port].stickY;
}

static inline void option_leave_to_ctrl_menu(void) {
    if (option_needs_save != 0) {
        option_after_save_submode = SMD_OPTION_CTRL_MENU;
        option_next_submode = SMD_OPTION_SAVE_WAIT;
    } else {
        option_next_submode = SMD_OPTION_CTRL_MENU;
        fade_begin(SCREEN_FADE_OUT, 15, option_event_manager);
    }
}

/* Runs the controller calibration: waits for a port, measures the ranges of stick or wheel, and keeps or resets
 * them. */
void option_calib_main(void) {
    u32 i;
    s32 v;
    s32 k;
    u32 type;
    s32 port;

    if (option_next_submode != 0) {
        option_change_submode();
        return;
    }
    if (option_calib_step != CALIB_STEP_WAIT_PORT && option_calib_step != CALIB_STEP_LEAVE &&
        option_calib_step != CALIB_STEP_DISCONNECTED) {
        if (pad_si_types[option_calib_port] & (SI_ERROR_UNKNOWN | SI_ERROR_NO_RESPONSE)) {
            option_calib_step = CALIB_STEP_DISCONNECTED;
        }
    }
    switch (option_calib_step) {
    case CALIB_STEP_WAIT_PORT:
        if ((pad_buttons[0].pressed.buttons >> PAD_B) & 1) {
            sound_se_play(SE_MENU_CANCEL);
            option_calib_confirm_cursor = 0;
            option_calib_step = CALIB_STEP_LEAVE;
            return;
        }
        for (i = 0; i < 4; i++) {
            if ((pad_buttons[i].pressed.buttons >> PAD_A) & 1) {
                sound_se_play(SE_MENU_DECIDE);
                option_calib_port = i;
                option_calib_step = CALIB_STEP_ADJUST;
                option_calib_init_port(option_calib_port);
                return;
            }
        }
        break;
    case CALIB_STEP_LEAVE:
        if (option_calib_confirm_open == 0) {
            option_next_submode = SMD_OPTION_CTRL_MENU;
            fade_begin(SCREEN_FADE_OUT, 15, option_event_manager);
            return;
        }
        option_calib_confirm_cursor = option_step_selection(option_calib_confirm_cursor, 0, 1, -1, 1);
        if ((pad_buttons[0].pressed.buttons >> PAD_B) & 1) {
            sound_se_play(SE_MENU_CANCEL);
            option_calib_step = CALIB_STEP_WAIT_PORT;
            return;
        }
        if (!((pad_buttons[0].pressed.buttons >> PAD_A) & 1)) {
            return;
        }
        sound_se_play(SE_MENU_DECIDE);
        switch (option_calib_confirm_cursor) {
        case 0:
            option_needs_save = 1;
            mem_util_copy(memcard_game_data.cal_gate, pad_main_stick_gates, sizeof(pad_main_stick_gates));
            mem_util_copy(memcard_game_data.cal_stick_dead, pad_main_stick_dead_zones, sizeof(pad_main_stick_dead_zones));
            mem_util_copy(memcard_game_data.cal_wheel_max, pad_axis_max_ranges, sizeof(pad_axis_max_ranges));
            mem_util_copy(memcard_game_data.cal_wheel_dead, pad_axis_dead_zones, sizeof(pad_axis_dead_zones));
            break;
        case 1:
            mem_util_copy(pad_main_stick_gates, option_calib_saved_gates, sizeof(option_calib_saved_gates));
            mem_util_copy(pad_main_stick_dead_zones, option_calib_saved_stick_dead_zones, sizeof(option_calib_saved_stick_dead_zones));
            mem_util_copy(pad_axis_max_ranges, option_calib_saved_max_ranges, sizeof(option_calib_saved_max_ranges));
            mem_util_copy(pad_axis_dead_zones, option_calib_saved_wheel_dead_zones, sizeof(option_calib_saved_wheel_dead_zones));
            break;
        }
        option_leave_to_ctrl_menu();
        break;
    case CALIB_STEP_ADJUST:
        port = option_calib_port;
        switch (option_calib_is_wheel) {
        case 0:
            option_calib_update_stick(port);
            break;
        case 1:
            v = pad_status[port].stickX;
            if ((pad_buttons[port].pressed.buttons >> PAD_A) & 1) {
                if (PPC_ABS(v) <= 20) {
                    sound_se_play(SE_MENU_CANCEL);
                } else {
                    sound_se_play(SE_MENU_DECIDE);
                    if (v < 0) {
                        option_calib_max_range.y = -v;
                    } else {
                        option_calib_max_range.x = v;
                    }
                }
            }
            k = option_calib_dead_range.x;
            if (PAD_BIT(pad_buttons[port].repeat.analog, PAD_TRIGGER_R) && k < 20) {
                k++;
                sound_se_play(SE_MENU_TICK);
            } else if (PAD_BIT(pad_buttons[port].repeat.analog, PAD_TRIGGER_L) && k > 0) {
                k--;
                sound_se_play(SE_MENU_TICK);
            }
            option_calib_dead_range.x = k;
            option_calib_dead_range.y = k;
            break;
        }
        if (PAD_BIT(pad_buttons[option_calib_port].pressed.buttons, PAD_X)) {
            sound_se_play(SE_MENU_DECIDE);
            option_calib_confirm_cursor = 1;
            option_calib_step = CALIB_STEP_DEFAULTS;
            return;
        }
        if (option_calib_is_wheel == 0 && PAD_BIT(pad_buttons[option_calib_port].pressed.buttons, PAD_A)) {
            sound_se_play(SE_MENU_DECIDE);
            option_calib_confirm_cursor = 0;
            option_calib_step = CALIB_STEP_CONFIRM;
        } else if (option_calib_is_wheel == 1 && PAD_BIT(pad_buttons[option_calib_port].pressed.buttons, PAD_B)) {
            sound_se_play(SE_MENU_DECIDE);
            if (option_calib_max_range.x == pad_axis_max_ranges[option_calib_port].x
             && option_calib_max_range.y == pad_axis_max_ranges[option_calib_port].y
             && option_calib_dead_range.x == pad_axis_dead_zones[option_calib_port].x
             && option_calib_dead_range.y == pad_axis_dead_zones[option_calib_port].y) {
                option_calib_step = CALIB_STEP_WAIT_PORT;
            } else {
                option_calib_confirm_cursor = 0;
                option_calib_step = CALIB_STEP_CONFIRM;
            }
        } else if (option_calib_is_wheel == 0 && PAD_BIT(pad_buttons[option_calib_port].pressed.buttons, PAD_B)) {
            sound_se_play(SE_MENU_CANCEL);
            option_calib_step = CALIB_STEP_WAIT_PORT;
        }
        option_calib_stick_x = pad_status[option_calib_port].stickX;
        option_calib_stick_y = pad_status[option_calib_port].stickY;
        break;
    case CALIB_STEP_CONFIRM:
        option_calib_confirm_cursor = option_step_selection(option_calib_confirm_cursor, 0, 1, option_calib_port, 1);
        if (PAD_BIT(pad_buttons[option_calib_port].pressed.buttons, PAD_B)) {
            sound_se_play(SE_MENU_CANCEL);
            option_calib_step = CALIB_STEP_ADJUST;
            return;
        }
        if (!((pad_buttons[option_calib_port].pressed.buttons >> PAD_A) & 1)) {
            return;
        }
        sound_se_play(SE_MENU_DECIDE);
        if (option_calib_confirm_cursor == 0) {
            port = option_calib_port;
            switch (option_calib_is_wheel) {
            case 0:
                mem_util_copy(pad_main_stick_gates[port], option_calib_gate_points, sizeof(option_calib_gate_points));
                pad_main_stick_dead_zones[port] = option_calib_stick_dead;
                break;
            case 1:
                pad_axis_max_ranges[port] = option_calib_max_range;
                pad_axis_dead_zones[port] = option_calib_dead_range;
                break;
            }
            option_calib_confirm_open = 1;
        }
        option_calib_step = CALIB_STEP_WAIT_PORT;
        break;
    case CALIB_STEP_DISCONNECTED:
        type = pad_si_types[option_calib_port];
        if (type & (SI_ERROR_UNKNOWN | SI_ERROR_NO_RESPONSE)) {
            if ((pad_any_buttons.pressed.buttons >> PAD_A) & 1) {
                sound_se_play(SE_MENU_DECIDE);
                option_calib_step = CALIB_STEP_WAIT_PORT;
            }
            return;
        }
        if (type == SI_GC_CONTROLLER || type == SI_GC_RECEIVER || type == SI_GC_WAVEBIRD || type == SI_GC_STEERING) {
            sound_se_play(SE_MENU_DECIDE);
            option_calib_step = CALIB_STEP_ADJUST;
            option_calib_init_port(option_calib_port);
        }
        break;
    case CALIB_STEP_DEFAULTS:
        option_calib_confirm_cursor = option_step_selection(option_calib_confirm_cursor, 0, 1, option_calib_port, 1);
        if (PAD_BIT(pad_buttons[option_calib_port].pressed.buttons, PAD_B)) {
            sound_se_play(SE_MENU_CANCEL);
            option_calib_step = CALIB_STEP_ADJUST;
            return;
        }
        if (!((pad_buttons[option_calib_port].pressed.buttons >> PAD_A) & 1)) {
            return;
        }
        sound_se_play(SE_MENU_DECIDE);
        if (option_calib_confirm_cursor == 0) {
            option_calib_init_port(option_calib_port);
            option_calib_set_default_ranges(option_calib_port);
        }
        option_calib_step = CALIB_STEP_ADJUST;
        break;
    }
}

// Removes the drawing event.

void option_calib_exit(void) {
    if (option_disp_event != 0) {
        event_set_manager(option_event_manager);
        event_remove(option_disp_event);
        option_disp_event = 0;
    }
}

u8 option_rumble_drawn_cursor = 0xFFU;

s16 option_rumble_drawn_screen_state = -1;

#if VERSION != VERSION_JPN

#endif

/* Draws the list of the four ports with rumble on or off. */
void option_rumble_draw_list(u32 cursor, char *caption) {
    f32 width;
    f32 max;
    f32 y;
    s32 i;
    f32 height;
    f32 scale;
    char buf[256];

    font_reset();
    font_set_vertex_callback(sprite_outline_callback);
    font_set_vertex_callback_param(5.0f);
    font_set_align(TEXT_CENTER | TEXT_MIDDLE);
    OPTION_FONT_SHADOW();
    width = option_draw_caption(caption);
    height = 24.0f;
#if VERSION == VERSION_JPN
    sprite_draw_window(0, 320.0f, 110.0f, 96.0 + width, 48.0 + height, 0.25f);
#else
    sprite_draw_window(0, 320.0f, 110.0f, 120.0 + (96.0 + width), 48.0 + height, 0.25f);
#endif
    max = 0.0f;
    font_reset();
    font_set_vertex_callback(sprite_outline_callback);
    font_set_vertex_callback_param(5.0f);
    font_set_align(TEXT_CENTER | TEXT_MIDDLE);
    OPTION_FONT_SHADOW();
    for (i = 0; i < 4; i++) {
        char *text;

        y = 280 + (i * 2 - 3) * 24;
        font_set_pos(320.0f, y);
#if VERSION == VERSION_PAL
        font_set_scale(0.8f, 0.8f);
#endif
        if (BIT_TEST(option_rumble_mask, i)) {
            text = option_captions_rumble_on[main_language];
        } else {
            text = option_captions_rumble_off[main_language];
        }
#if VERSION == VERSION_JPN
        sprintf(buf, "\203R\203\223\203g\203\215\201[\203\211%d\201c%s", i + 1, text);
        font_printf(option_str_format_s, buf);
#else
        if (main_language != LANGUAGE_JAPANESE) {
            font_set_z(0.205f);
            sprintf(buf, "%s%d\201c   ", option_captions_controller[main_language], i + 1, text);
            font_printf(option_str_format_s, buf);
            font_set_z(0.105000004f);
#if VERSION == VERSION_PAL
            switch (main_language) {
            case LANGUAGE_GERMAN:
                font_set_pos(408.0f, y);
                break;
            case LANGUAGE_ENGLISH:
                font_set_pos(397.0f, y);
                break;
            case LANGUAGE_FRENCH:
                font_set_pos(397.0f, y);
                font_set_scale(0.6f, 0.8f);
                break;
            case LANGUAGE_SPANISH:
                font_set_pos(375.0f, y);
                break;
            case LANGUAGE_ITALIAN:
                font_set_pos(390.0f, y);
                break;
            }
#else
            font_set_pos(416.0f, y);
#endif
            font_printf(option_str_format_s, text);
#if VERSION == VERSION_PAL
            font_set_scale(0.8f, 0.8f);
#endif
        } else {
            sprintf(buf, "%s%d\201c%s", option_captions_controller[main_language], i + 1, text);
            font_printf(option_str_format_s, buf);
        }
#endif
        width = font_get_width(buf);
        if (width > max) {
            max = width;
        }
    }
    if (option_rumble_drawn_cursor != cursor || option_rumble_drawn_screen_state != option_rumble_screen_state) {
        option_blink_timer = 0;
        option_rumble_drawn_cursor = cursor;
        option_rumble_drawn_screen_state = option_rumble_screen_state;
    }
    if (option_rumble_screen_state == RUMBLE_SCREEN_CHANGE) {
#if VERSION == VERSION_PAL
        s16 offset = 0;

        if (main_language == LANGUAGE_FRENCH) {
            option_draw_cursor_dim(335.0f, (cursor * 2 - 3) * 24 + 280, 0.15f, max, 0.0f, 1.0f);
        } else {
            option_draw_cursor_dim(320.0f, (cursor * 2 - 3) * 24 + 280, 0.15f, max, 0.0f, 1.0f);
        }
#else
        option_draw_cursor_dim(320.0f, (cursor * 2 - 3) * 24 + 280, 0.15f, max, 0.0f, 1.0f);
#endif
        if (BIT_TEST(option_rumble_mask, cursor)) {
            scale = 2.0f;
        } else {
            scale = 3.0f;
        }
#if VERSION == VERSION_PAL
        /* The mark covers the translated word, whose place and width differ per language. */
        switch (main_language) {
        case LANGUAGE_GERMAN:
            scale = 2.0f;
            offset = -21;
            break;
        case LANGUAGE_ITALIAN:
            scale = 2.0f;
            offset = -38;
            break;
        case LANGUAGE_ENGLISH:
            if (BIT_TEST(option_rumble_mask, cursor)) {
                scale = 2.0f;
            } else {
                scale = 3.0f;
            }
            offset = -23;
            break;
        case LANGUAGE_FRENCH:
            if (BIT_TEST(option_rumble_mask, cursor)) {
                scale = 3.5f;
            } else {
                scale = 3.0f;
            }
            offset = -19;
            break;
        case LANGUAGE_SPANISH:
            scale = 2.0f;
            offset = -55;
            break;
        }
        option_draw_mark(320.0 + 24.0 * (5.5 - scale) + offset, (cursor * 2 - 3) * 24 + 280, 0.1f, 24.0f * scale);
#else
        option_draw_mark(320.0 + 24.0 * (5.5 - scale), (cursor * 2 - 3) * 24 + 280, 0.1f, 24.0f * scale);
#endif
    } else if (option_rumble_screen_state == RUMBLE_SCREEN_LIST) {
#if VERSION == VERSION_PAL
        if (main_language == LANGUAGE_FRENCH) {
            option_draw_cursor(335.0f, (cursor * 2 - 3) * 24 + 280, 0.15f, max, 0.0f, 1.0f);
        } else {
            option_draw_cursor(320.0f, (cursor * 2 - 3) * 24 + 280, 0.15f, max, 0.0f, 1.0f);
        }
#else
        option_draw_cursor(320.0f, (cursor * 2 - 3) * 24 + 280, 0.15f, max, 0.0f, 1.0f);
#endif
    }
    height = 168.0f;
#if VERSION == VERSION_PAL
    if (main_language == LANGUAGE_FRENCH) {
        sprite_draw_window(0, 335.0f, 280.0f, 96.0 + max, 48.0 + height, 0.25f);
    } else {
        sprite_draw_window(0, 320.0f, 280.0f, 96.0 + max, 48.0 + height, 0.25f);
    }
#else
    sprite_draw_window(0, 320.0f, 280.0f, 96.0 + max, 48.0 + height, 0.25f);
#endif
}

void option_rumble_disp(void *context) {
    char *help_text;
    char *title_text;
    u32 guide_buttons;

    switch (option_rumble_screen_state) {
    case RUMBLE_SCREEN_LIST:
    default:
        help_text = option_captions_select_controller[main_language];
        title_text = option_captions_rumble_settings[main_language];
        guide_buttons = OPTION_GUIDE_A;
        break;
    case RUMBLE_SCREEN_CHANGE:
        help_text = option_captions_change_rumble_help[main_language];
        title_text = option_captions_change_rumble_title[main_language];
        guide_buttons = GUIDE_RETURN;
        break;
    case RUMBLE_SCREEN_CONFIRM:
        help_text = option_captions_choose_up_down[main_language];
        option_draw_confirm(option_rumble_confirm_cursor, option_captions_save_changes[main_language]);
        title_text = option_captions_rumble_settings[main_language];
        guide_buttons = OPTION_GUIDE_AB;
        break;
    }

    option_rumble_draw_list(option_rumble_list_cursor, title_text);
    sels_disp_message_bar(help_text);
    sels_disp_button_guide(guide_buttons);
}

void option_rumble_init(void) {
    u32 enable_mask, new_event, event;
    enable_mask = RumbleGetEnableMask();
    option_rumble_saved_mask = enable_mask;
    option_rumble_mask = enable_mask;
    option_rumble_list_cursor = 0;
    option_rumble_screen_state = RUMBLE_SCREEN_LIST;
    event_set_manager(option_main_event_manager);
    RumbleInit();
    new_event = event_set("RumbleMain", RumbleMain, 0, 10);
    option_rumble_event = new_event;
    event_set_manager(option_event_manager);
    event = event_set("option_rumble_disp", option_rumble_disp, 0, 5);
    option_disp_event = event;
    option_next_submode = 0;
    fade_begin(SCREEN_FADE_IN, 15, option_event_manager);
}

void option_rumble_main(void) {
    int flag = 0;
    u16 state;

    if (option_next_submode != 0) {
        if (fade_is_active() != 0) {
            return;
        }
        mode_set_draw_before_exit(1);
        mode_next_submode = option_next_submode;
        option_next_submode = 0;
        return;
    }

    switch (option_rumble_screen_state) {
    case RUMBLE_SCREEN_LIST:
        option_rumble_list_cursor = option_step_selection(option_rumble_list_cursor, 0, 3, -1, 0);
        state = pad_buttons[0].pressed.buttons;
        if (((state >> 8) & 1) != 0) {
            sound_se_play(SE_MENU_DECIDE);
            option_rumble_screen_state = RUMBLE_SCREEN_CHANGE;
        } else if (((state >> 9) & 1) != 0) {
            sound_se_play(SE_MENU_CANCEL);
            if (option_rumble_mask == memcard_game_data.rumble_mask) {
                RumbleSetEnableMask(option_rumble_saved_mask);
                option_next_submode = SMD_OPTION_CTRL_MENU;
                fade_begin(SCREEN_FADE_OUT, 15, option_event_manager);
            } else {
                option_rumble_screen_state = RUMBLE_SCREEN_CONFIRM;
                option_rumble_confirm_cursor = 0;
            }
        }
        break;
    case RUMBLE_SCREEN_CHANGE:
        state = pad_buttons[0].pressed.buttons;
        if (((state >> 9) & 1) != 0) {
            sound_se_play(SE_MENU_CANCEL);
            option_rumble_screen_state = RUMBLE_SCREEN_LIST;
            break;
        }
        if (PAD_BIT(pad_buttons[0].repeat.buttons, PAD_RIGHT) || PAD_BIT(pad_buttons[0].repeat.analog, PAD_STICK_RIGHT)) {
            option_rumble_mask = (option_rumble_mask &
                ~(0x80000000u >> (31 - option_rumble_list_cursor)));
            sound_se_play(SE_MENU_MOVE);
        } else if (PAD_BIT(pad_buttons[0].repeat.buttons, PAD_LEFT) || PAD_BIT(pad_buttons[0].repeat.analog, PAD_STICK_LEFT)) {
            sound_se_play(SE_MENU_MOVE);
            flag = !BIT_TEST(option_rumble_mask, option_rumble_list_cursor);
            option_rumble_mask = (option_rumble_mask |
                (0x80000000u >> (31 - option_rumble_list_cursor)));
        }
        RumbleSetEnableMask(option_rumble_mask);
        if (flag) {
            RumbleSet(option_rumble_list_cursor, RUMBLE_ON_BRAKE, 0x12);
            force_effect_play_test(option_rumble_list_cursor);
        }
        break;
    case RUMBLE_SCREEN_CONFIRM:
        option_rumble_confirm_cursor = option_step_selection(option_rumble_confirm_cursor, 0, 1, -1, 1);
        state = pad_buttons[0].pressed.buttons;
        if (((state >> 9) & 1) != 0) {
            sound_se_play(SE_MENU_CANCEL);
            option_rumble_screen_state = RUMBLE_SCREEN_LIST;
        } else if (((state >> 8) & 1) != 0) {
            sound_se_play(SE_MENU_DECIDE);
            if (option_rumble_confirm_cursor == 0) {
                memcard_game_data.rumble_mask = option_rumble_mask;
                option_needs_save = 1;
                option_after_save_submode = SMD_OPTION_CTRL_MENU;
                option_next_submode = SMD_OPTION_SAVE_WAIT;
            } else {
                RumbleSetEnableMask(option_rumble_saved_mask);
                option_next_submode = SMD_OPTION_CTRL_MENU;
                fade_begin(SCREEN_FADE_OUT, 15, option_event_manager);
            }
        }
        break;
    }
}

/* Ends the rumble and removes both events. */

void option_rumble_exit(void) {
    RumbleEnd();
    event_set_manager(option_main_event_manager);
    event_remove(option_rumble_event);
    if (option_disp_event != 0) {
        event_set_manager(option_event_manager);
        event_remove(option_disp_event);
        option_disp_event = 0;
    }
}

u16 option_pcust_axis_allowed_masks[4] = {
    0x81FFU, 0x811FU, 0x831FU, 0x0000U
};

u32 option_pcust_button_allowed_masks[3] = {
    0x803FFF1FU, 0x80303F1FU, 0x80F03F1FU
};

#if VERSION == VERSION_JPN
char *option_controller_kind_names[5] = {
    "\226\242\220\332\221\261",
    "\203R\203\223\203g\203\215\201[\203\211",
    "\203X\203s\201[\203h\203t\203H\201[\203X",
    "\203X\203s\201[\203h\203t\203H\201[\203X\201\225\203y\203_\203\213\203\206\203j\203b\203g",
    "\203A\201[\203P\201[\203h",
};
#else
char *option_controller_kind_names[5][6] = {
#if VERSION == VERSION_PAL
    {"Not Connected", "Nicht angeschlossen", "N'est pas connect\351", "Desconectado", "Non connesso", "\226\242\220\332\221\261"},
    {"Controller", "Steuerkreuz", "Manette", "Mando", "Controller", "\203R\203\223\203g\203\215\201[\203\211"},
    {"Speed Force", "Schubkraft", "Speed Force", "Speed Force", "Speed Force", "\203X\203s\201[\203h\203t\203H\201[\203X"},
    {"Speed Force and Pedal Unit", "Schubkraft und Pedale", "Speed Force et p\351dalier", "Speed Force y pedales",
        "Speed Force e Unit\340 Pedali", "\203X\203s\201[\203h\203t\203H\201[\203X\201\225\203y\203_\203\213\203\206\203j\203b\203g"},
    {"Arcade", "Spielhalle", "Arcade", "Arcade", "Arcade", "\203A\201[\203P\201[\203h"},
#else
    {"Not Connected", "\226\242\220\332\221\261", "\226\242\220\332\221\261", "\226\242\220\332\221\261",
        "\226\242\220\332\221\261", "\226\242\220\332\221\261"},
    {"Controller", "\203R\203\223\203g\203\215\201[\203\211", "\203R\203\223\203g\203\215\201[\203\211",
        "\203R\203\223\203g\203\215\201[\203\211", "\203R\203\223\203g\203\215\201[\203\211", "\203R\203\223\203g\203\215\201[\203\211"},
    {"Speed Force", "\203X\203s\201[\203h\203t\203H\201[\203X", "\203X\203s\201[\203h\203t\203H\201[\203X",
        "\203X\203s\201[\203h\203t\203H\201[\203X", "\203X\203s\201[\203h\203t\203H\201[\203X", "\203X\203s\201[\203h\203t\203H\201[\203X"},
    {"Speed Force and Pedal Unit",
        "\203X\203s\201[\203h\203t\203H\201[\203X\201\225\203y\203_\203\213\203\206\203j\203b\203g",
        "\203X\203s\201[\203h\203t\203H\201[\203X\201\225\203y\203_\203\213\203\206\203j\203b\203g",
        "\203X\203s\201[\203h\203t\203H\201[\203X\201\225\203y\203_\203\213\203\206\203j\203b\203g",
        "\203X\203s\201[\203h\203t\203H\201[\203X\201\225\203y\203_\203\213\203\206\203j\203b\203g",
        "\203X\203s\201[\203h\203t\203H\201[\203X\201\225\203y\203_\203\213\203\206\203j\203b\203g"},
    {"Arcade", "\203A\201[\203P\201[\203h" "\203A\201[\203P\201[\203h" "\203A\201[\203P\201[\203h"
        "\203A\201[\203P\201[\203h" "\203A\201[\203P\201[\203h"},
#endif
};
#endif

#if VERSION != VERSION_JPN
#if VERSION == VERSION_PAL
OptionLabel option_pcust_item_dots[9][5] = {
    {{164, 160, "\201\143\201\143\201\143\201\143\201\143\201\143\201\143\201\143\201\143\201\143\201\143"},
     {112, 160, "\201\143\201\143\201\143\201\143\201\143\201\143\201\143\201\143\201\143\201\143\201\143\201\143"},
     {124, 160, "\201\143\201\143\201\143\201\143\201\143\201\143\201\143\201\143\201\143\201\143\201\143\201\143\201\143"},
     {126, 160, "\201\143\201\143\201\143\201\143\201\143\201\143\201\143\201\143\201\143\201\143\201\143"},
     {126, 160, "\201\143\201\143\201\143\201\143\201\143\201\143\201\143\201\143\201\143\201\143"}},
    {{248, 180, "\201\143\201\143\201\143\201\143\201\143\201\143"},
     {196, 180, "\201\143\201\143\201\143\201\143\201\143\201\143"},
     {210, 180, "\201\143\201\143\201\143\201\143\201\143\201\143\201\143"},
     {266, 180, "\201\143"},
     {252, 180, "\201\143"}},
    {{332, 200, "\201\143"},
     {224, 200, "\201\143\201\143\201\143\201\143"},
     {294, 200, "\201\143"},
     {210, 200, "\201\143\201\143\201\143\201\143\201\143"},
     {224, 200, "\201\143\201\143\201\143"}},
    {{214, 220, "\201\143\201\143\201\143\201\143\201\143\201\143\201\143\201\143"},
     {210, 220, "\201\143\201\143\201\143\201\143\201\143"},
     {168, 220, "\201\143\201\143\201\143\201\143\201\143\201\143\201\143\201\143\201\143\201\143"},
     {154, 220, "\201\143\201\143\201\143\201\143\201\143\201\143\201\143\201\143\201\143"},
     {168, 220, "\201\143\201\143\201\143\201\143\201\143\201\143\201\143"}},
    {{214, 240, "\201\143\201\143\201\143\201\143\201\143\201\143\201\143\201\143"},
     {168, 240, "\201\143\201\143\201\143\201\143\201\143\201\143\201\143\201\143"},
     {126, 240, "\201\143\201\143\201\143\201\143\201\143\201\143\201\143\201\143\201\143\201\143\201\143\201\143\201\143"},
     {126, 240, "\201\143\201\143\201\143\201\143\201\143\201\143\201\143\201\143\201\143\201\143\201\143"},
     {126, 240, "\201\143\201\143\201\143\201\143\201\143\201\143\201\143\201\143\201\143\201\143"}},
    {{198, 260, "\201\143\201\143\201\143\201\143\201\143\201\143\201\143\201\143\201\143"},
     {140, 260, "\201\143\201\143\201\143\201\143\201\143\201\143\201\143\201\143\201\143\201\143"},
     {126, 260, "\201\143\201\143\201\143\201\143\201\143\201\143\201\143\201\143\201\143\201\143\201\143\201\143\201\143"},
     {112, 260, "\201\143\201\143\201\143\201\143\201\143\201\143\201\143\201\143\201\143\201\143\201\143\201\143"},
     {168, 260, "\201\143\201\143\201\143\201\143\201\143\201\143\201\143"}},
    {{214, 280, "\201\143\201\143\201\143\201\143\201\143\201\143\201\143\201\143"},
     {154, 280, "\201\143\201\143\201\143\201\143\201\143\201\143\201\143\201\143\201\143"},
     {168, 280, "\201\143\201\143\201\143\201\143\201\143\201\143\201\143\201\143\201\143\201\143"},
     {168, 280, "\201\143\201\143\201\143\201\143\201\143\201\143\201\143\201\143"},
     {168, 280, "\201\143\201\143\201\143\201\143\201\143\201\143\201\143"}},
    {{214, 300, "\201\143\201\143\201\143\201\143\201\143\201\143\201\143\201\143"},
     {168, 300, "\201\143\201\143\201\143\201\143\201\143\201\143\201\143\201\143"},
     {182, 300, "\201\143\201\143\201\143\201\143\201\143\201\143\201\143\201\143\201\143"},
     {168, 300, "\201\143\201\143\201\143\201\143\201\143\201\143\201\143\201\143"},
     {168, 300, "\201\143\201\143\201\143\201\143\201\143\201\143\201\143"}},
    {{164, 320, "\201\143\201\143\201\143\201\143\201\143\201\143\201\143\201\143\201\143\201\143\201\143"},
     {98, 320, "\201\143\201\143\201\143\201\143\201\143\201\143\201\143\201\143\201\143\201\143\201\143\201\143\201\143"},
     {98, 320, "\201\143\201\143\201\143\201\143\201\143\201\143\201\143\201\143\201\143\201\143\201\143\201\143\201\143\201\143\201\143"},
     {98, 320, "\201\143\201\143\201\143\201\143\201\143\201\143\201\143\201\143\201\143\201\143\201\143\201\143\201\143"},
     {98, 320, "\201\143\201\143\201\143\201\143\201\143\201\143\201\143\201\143\201\143\201\143\201\143\201\143"}},
};
#else
OptionLabel option_pcust_item_dots[9] = {
    {164, 160, "\201c\201c\201c\201c\201c\201c\201c\201c\201c\201c\201c"},
    {248, 180, "\201c\201c\201c\201c\201c\201c"},
    {332, 200, "\201c"},
    {214, 220, "\201c\201c\201c\201c\201c\201c\201c\201c"},
    {214, 240, "\201c\201c\201c\201c\201c\201c\201c\201c"},
    {198, 260, "\201c\201c\201c\201c\201c\201c\201c\201c\201c"},
    {214, 280, "\201c\201c\201c\201c\201c\201c\201c\201c"},
    {214, 300, "\201c\201c\201c\201c\201c\201c\201c\201c"},
    {164, 320, "\201c\201c\201c\201c\201c\201c\201c\201c\201c\201c\201c"},
};
#endif
#endif

#if VERSION == VERSION_JPN
char *option_pcust_item_names[9] = {
    "\203X\203e\203A\203\212\203\223\203O\215\266\211E\201c",
    "\203X\203\211\203C\203h\215\266\211E\201c\201c\201c",
    "\203W\203\203\203\223\203v\217d\220S\210\332\223\256\201c",
    "\216\213\223_\225\317\215X\201c\201c\201c\201c\201c",
    "\203A\203N\203Z\203\213\201c\201c\201c\201c\201c",
    "\203G\203A\203u\203\214\201[\203L\201c\201c\201c",
    "\203T\203C\203h\203A\203^\203b\203N\201c\201c",
    "\203X\203s\203\223\203A\203^\203b\203N\201c\201c",
    "\203u\201[\203X\203^\201[\201c\201c\201c\201c",
};
#else
char *option_pcust_item_names[9][6] = {
#if VERSION == VERSION_PAL
    {"Steer", "Steuern", "Direction", "Conducir", "Manovra", "\203X\203e\203A\203\212\203\223\203O\215\266\211E\201c"},
    {"Slide Left Right", "Slide Links/Rechts", "Glissade Gauche Droite", "Deslizar izquierda / derecha",
        "Scivola a sinistra e a destra", "\203X\203\211\203C\203h\215\266\211E\201c\201c\201c"},
    {"Machine's Center of Gravity ", "Gleitergravitationsmitte", "Centre de gravit\351 de la machine",
        "Centro de gravedad", "Equilibrio della vettura", "\203W\203\203\203\223\203v\217d\220S\210\332\223\256\201c"},
    {"Adjust View", "Perspektive einstellen", "Changer la vue", "Cambiar vista", "Regola visuale",
        "\216\213\223_\225\317\215X\201c\201c\201c\201c\201c"},
    {"Accelerate", "Beschleunigung", "Acc\351l\351rer", "Acelerar", "Accelera", "\203A\203N\203Z\203\213\201c\201c\201c\201c\201c"},
    {"Air Brake", "Luftbremse", "A\351rofrein", "Frenar", "Freno pneumatico", "\203G\203A\203u\203\214\201[\203L\201c\201c\201c"},
    {"Side Attack", "Kreis-Attacke", "Attaque lat\351rale", "Ataque lateral", "Attacco laterale", "\203T\203C\203h\203A\203^\203b\203N"},
    {"Spin Attack", "Wirbel-Attacke", "Attaque tournante", "Ataque giratorio", "Attacco rotante",
        "\203X\203s\203\223\203A\203^\203b\203N\201c\201c"},
    {"Boost", "Turbo", "Boost", "Turbo", "Turbo", "\203u\201[\203X\203^\201[\201c\201c\201c\201c"},
#else
    {"Steer", "", "", "", "", "\203X\203e\203A\203\212\203\223\203O\215\266\211E\201c"},
    {"Slide Left Right", "", "", "", "", "\203X\203\211\203C\203h\215\266\211E\201c\201c\201c"},
    {"Adjust Center of Gravity", "", "", "", "", "\203W\203\203\203\223\203v\217d\220S\210\332\223\256\201c"},
    {"Adjust View", "", "", "", "", "\216\213\223_\225\317\215X\201c\201c\201c\201c\201c"},
    {"Accelerate", "", "", "", "", "\203A\203N\203Z\203\213\201c\201c\201c\201c\201c"},
    {"Air Brake", "", "", "", "", "\203G\203A\203u\203\214\201[\203L\201c\201c\201c"},
    {"Side Attack", "", "", "", "", "\203T\203C\203h\203A\203^\203b\203N\201c\201c"},
    {"Spin Attack", "", "", "", "", "\203X\203s\203\223\203A\203^\203b\203N\201c\201c"},
    {"Boost", "", "", "", "", "\203u\201[\203X\203^\201[\201c\201c\201c\201c"},
#endif
};
#endif

#if VERSION == VERSION_JPN
char *option_pad_axis_action_names[16] = {
    "\217\\\216\232\203{\203^\203\223\215\266\211E",
    "\217\\\216\232\203{\203^\203\223\217\343\211\272",
    "\202`\201\225\202a\203{\203^\203\223",
    "\202w\201\225\202x\203{\203^\203\223",
    "\203R\203\223\203g\203\215\201[\203\213\203X\203e\203B\203b\203N\215\266\211E",
    "\203R\203\223\203g\203\215\201[\203\213\203X\203e\203B\203b\203N\217\343\211\272",
    "\202b\203X\203e\203B\203b\203N\215\266\211E",
    "\202b\203X\203e\203B\203b\203N\217\343\211\272",
    "\202k\201\225\202q\203g\203\212\203K\201[\203{\203^\203\223",
    "",
    "",
    "",
    "",
    "",
    "",
    "\212\204\202\350\223\226\202\304\202\310\202\265",
};
#else
char *option_pad_axis_action_names[16][6] = {
#if VERSION == VERSION_PAL
    {"\203\265 Control Pad Left and Right", "Steuerkreuz nach links und rechts", "Manette \203\265 gauche et droite",
        "\203\265 Panel de control izquierda y derecha", "Pulsantiera di comando \203\265 Sinistra e Destra",
        "\217\\\216\232\203{\203^\203\223\215\266\211E"},
    {"\203\265 Control Pad Up and Down", "Steuerkreuz nach oben und unten", "Manette \203\265 haut et bas",
        "\203\265 Panel de control arriba y abajo", "Pulsantiera di comando \203\265 Su e Gi\371",
        "\217\\\216\232\203{\203^\203\223\217\343\211\272"},
    {"A and B Button", "A-/ B-Knopf", "Boutons A et B", "Botones A y B", "Pulsante A B", "\202`\201\225\202a\203{\203^\203\223"},
    {"X and Y Button", "X-/Y-Knopf", "Boutons X et Y", "Botones X e Y", "Pulsante X Y", "\202w\201\225\202x\203{\203^\203\223"},
    {"\203\255 Control Stick Left and Right", "\203\255 Control Stick nach links und rechts",
        "\203\255 Stick directionnel gauche et droite", "\203\255 Stick de Control derecha e izquierda",
        "\203\255 Control Stick Sinistra e Destra", "\203R\203\223\203g\203\215\201[\203\213\203X\203e\203B\203b\203N\215\266\211E"},
    {"\203\255 Control Stick Up and Down", "\203\255 Control Stick nach oben und unten",
        "\203\255 Stick directionnel haut et bas", "\203\255 Stick de Control arriba y abajo",
        "\203\255 Control Stick Su e Gi\371", "\203R\203\223\203g\203\215\201[\203\213\203X\203e\203B\203b\203N\217\343\211\272"},
    {"\203\246 C Stick Left and Right", "\203\246 C-Stick nach links und rechts", "\203\246 Stick C gauche et droite",
        "\203\246 Stick C izquierda y derecha", "\203\246 Stick C Sinistra e Destra", "\202b\203X\203e\203B\203b\203N\215\266\211E"},
    {"\203\246 C Stick Up and Down", "\203\246 C-Stick nach oben und unten", "\203\246 Stick C haut et bas",
        "\203\246 Stick C arriba y abajo", "\203\246 Stick C Su e Gi\371", "\202b\203X\203e\203B\203b\203N\217\343\211\272"},
    {"L R Button", "L-/R-Taste", "Boutons L et R", "Botones L y R", "Pulsante L R",
        "\202k\201\225\202q\203g\203\212\203K\201[\203{\203^\203\223"},
    {"", "", "", "", "", ""},
    {"", "", "", "", "", ""},
    {"", "", "", "", "", ""},
    {"", "", "", "", "", ""},
    {"", "", "", "", "", ""},
    {"", "", "", "", "", ""},
    {"No Quotas", "Keine Kontingente", "Aucune commande", "No se usa", "Niente virgolette",
        "\212\204\202\350\223\226\202\304\202\310\202\265"},
#else
    {"\203\265 Control Pad Left and Right", "\203\265 \203\320", "\203\265 \203\320", "\203\265 \203\320",
        "\203\265 \203\320", "\217\\\216\232\203{\203^\203\223\215\266\211E"},
    {"\203\265 Control Pad Up and Down", "\203\265 \203\317", "\203\265 \203\317", "\203\265 \203\317",
        "\203\265 \203\317", "\217\\\216\232\203{\203^\203\223\217\343\211\272"},
    {"A and B Button", "\203\237 \203\240", "\203\237 \203\240", "\203\237 \203\240", "\203\237 \203\240",
        "\202`\201\225\202a\203{\203^\203\223"},
    {"X and Y Button", "\203\264 \203\262", "\203\264 \203\262", "\203\264 \203\262", "\203\264 \203\262",
        "\202w\201\225\202x\203{\203^\203\223"},
    {"\203\255 Control Stick Left and Right", "\203\255 \203\320", "\203\255 \203\320", "\203\255 \203\320",
        "\203\255 \203\320", "\203R\203\223\203g\203\215\201[\203\213\203X\203e\203B\203b\203N\215\266\211E"},
    {"\203\255 Control Stick Up and Down", "\203\255 \203\317", "\203\255 \203\317", "\203\255 \203\317",
        "\203\255 \203\317", "\203R\203\223\203g\203\215\201[\203\213\203X\203e\203B\203b\203N\217\343\211\272"},
    {"\203\246 C Stick Left and Right", "\203\246 \203\320", "\203\246 \203\320", "\203\246 \203\320",
        "\203\246 \203\320", "\202b\203X\203e\203B\203b\203N\215\266\211E"},
    {"\203\246 C Stick Up and Down", "\203\246 \203\317", "\203\246 \203\317", "\203\246 \203\317", "\203\246 \203\317",
        "\202b\203X\203e\203B\203b\203N\217\343\211\272"},
    {"L and R Button", "", "", "", "", "\202k\201\225\202q\203g\203\212\203K\201[\203{\203^\203\223"},
    {"", "", "", "", "", ""},
    {"", "", "", "", "", ""},
    {"", "", "", "", "", ""},
    {"", "", "", "", "", ""},
    {"", "", "", "", "", ""},
    {"", "", "", "", "", ""},
    {"No Quotas", "", "", "", "", "\212\204\202\350\223\226\202\304\202\310\202\265"},
#endif
};
#endif

#if VERSION == VERSION_JPN
char *option_wheel_axis_action_names[16] = {
    "\217\\\216\232\203{\203^\203\223\215\266\211E",
    "\217\\\216\232\203{\203^\203\223\217\343\211\272",
    "\202`\201\225\202a\203{\203^\203\223",
    "\202w\201\225\202x\203{\203^\203\223",
    "\203n\203\223\203h\203\213\215\266\211E",
    "",
    "",
    "",
    "\202k\201\225\202q\203g\203\212\203K\201[\203{\203^\203\223",
    "\203A\203N\203Z\203\213\201\225\203u\203\214\201[\203L\203y\203_\203\213",
    "",
    "",
    "",
    "",
    "",
    "\212\204\202\350\223\226\202\304\202\310\202\265",
};
#else
char *option_wheel_axis_action_names[16][6] = {
#if VERSION == VERSION_PAL
    {"\203\265 Control Pad Left and Right", "Steuerkreuz nach links und rechts", "Manette \203\265 gauche et droite",
        "\203\265 Panel de control izquierda y derecha", "Pulsantiera di comando \203\265 Sinistra e Destra",
        "\217\\\216\232\203{\203^\203\223\215\266\211E"},
    {"\203\265 Control Pad Up and Down", "Steuerkreuz nach oben und unten", "Manette \203\265 haut et bas",
        "\203\265 Panel de control arriba y abajo", "Pulsantiera di comando \203\265 Su e Gi\371",
        "\217\\\216\232\203{\203^\203\223\217\343\211\272"},
    {"Button A B", "A-/ B-Knopf", "Boutons A et B", "Botones A y B", "Pulsante A B", "\202`\201\225\202a\203{\203^\203\223"},
    {"Button X Y", "X-/Y-Knopf", "Boutons X et Y", "Botones X e Y", "Pulsante X Y", "\202w\201\225\202x\203{\203^\203\223"},
    {"Wheel Left Right", "Lenken Links / Rechts", "Volant Gauche Droite", "Volante izquierda / derecha",
        "Ruota a sinistra e destra", "\203n\203\223\203h\203\213\215\266\211E"},
    {"", "", "", "", "", ""},
    {"", "", "", "", "", ""},
    {"", "", "", "", "", ""},
    {"L R Button", "L-/R-Taste", "Boutons L et R", "Botones L y R", "Pulsante L R",
        "\202k\201\225\202q\203g\203\212\203K\201[\203{\203^\203\223"},
    {"Accelerator Pedal", "Gas- und Bremspedal", "P\351dale d'acc\351l\351rateur", "Pedal del acelerador",
        "Pedale Acceleratore", "\203A\203N\203Z\203\213\201\225\203u\203\214\201[\203L\203y\203_\203\213"},
    {"", "", "", "", "", ""},
    {"", "", "", "", "", ""},
    {"", "", "", "", "", ""},
    {"", "", "", "", "", ""},
    {"", "", "", "", "", ""},
    {"No Quotas", "Keine Kontingente", "Aucune commande", "No se usa", "Niente virgolette",
        "\212\204\202\350\223\226\202\304\202\310\202\265"},
#else
    {"\203\265 Control Pad Left and Right", "\203\265 \203\320", "\203\265 \203\320", "\203\265 \203\320",
        "\203\265 \203\320", "\217\\\216\232\203{\203^\203\223\215\266\211E"},
    {"\203\265 Control Pad Up and Down", "\203\265 \203\317", "\203\265 \203\317", "\203\265 \203\317",
        "\203\265 \203\317", "\217\\\216\232\203{\203^\203\223\217\343\211\272"},
    {"A and B Button", "\203\237 \203\240", "\203\237 \203\240", "\203\237 \203\240", "\203\237 \203\240",
        "\202`\201\225\202a\203{\203^\203\223"},
    {"X and Y Button", "\203\264 \203\262", "\203\264 \203\262", "\203\264 \203\262", "\203\264 \203\262",
        "\202w\201\225\202x\203{\203^\203\223"},
    {"Steering Wheel Left and Right", "", "", "", "", "\203n\203\223\203h\203\213\215\266\211E"},
    {"", "", "", "", "", ""},
    {"", "", "", "", "", ""},
    {"", "", "", "", "", ""},
    {"L and R Button", "", "", "", "", "\202k\201\225\202q\203g\203\212\203K\201[\203{\203^\203\223"},
    {"Accelerator and Break Pedal", "", "", "", "", "\203A\203N\203Z\203\213\201\225\203u\203\214\201[\203L\203y\203_\203\213"},
    {"", "", "", "", "", ""},
    {"", "", "", "", "", ""},
    {"", "", "", "", "", ""},
    {"", "", "", "", "", ""},
    {"", "", "", "", "", ""},
    {"No Quotas", "", "", "", "", "\212\204\202\350\223\226\202\304\202\310\202\265"},
#endif
};
#endif

#if VERSION == VERSION_JPN
char *option_pad_button_action_names[32] = {
    "\217\\\216\232\203{\203^\203\223\215\266",
    "\217\\\216\232\203{\203^\203\223\211E",
    "\217\\\216\232\203{\203^\203\223\211\272",
    "\217\\\216\232\203{\203^\203\223\217\343",
    "\202y\203{\203^\203\223",
    "",
    "",
    "",
    "\202`\203{\203^\203\223",
    "\202a\203{\203^\203\223",
    "\202w\203{\203^\203\223",
    "\202x\203{\203^\203\223",
    "\203R\203\223\203g\203\215\201[\203\213\203X\203e\203B\203b\203N\215\266",
    "\203R\203\223\203g\203\215\201[\203\213\203X\203e\203B\203b\203N\211E",
    "\203R\203\223\203g\203\215\201[\203\213\203X\203e\203B\203b\203N\211\272",
    "\203R\203\223\203g\203\215\201[\203\213\203X\203e\203B\203b\203N\217\343",
    "\202b\203X\203e\203B\203b\203N\215\266",
    "\202b\203X\203e\203B\203b\203N\211E",
    "\202b\203X\203e\203B\203b\203N\211\272",
    "\202b\203X\203e\203B\203b\203N\217\343",
    "\202k\203g\203\212\203K\201[\203{\203^\203\223",
    "\202q\203g\203\212\203K\201[\203{\203^\203\223",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "\212\204\202\350\223\226\202\304\202\310\202\265",
};
#else
char *option_pad_button_action_names[32][6] = {
#if VERSION == VERSION_PAL
    {"\203\265 Control Pad Left", "Steuerkreut nach links", "Manette \203\265 gauche",
        "\203\265 Panel de control izquierda", "Pulsantiera di comando \203\265 Sinistra", "\217\\\216\232\203{\203^\203\223\215\266"},
    {"\203\265 Control Pad Right", "Steuerkreuz nach rechts", "Manette \203\265 droite",
        "\203\265 Panel de control derecha", "Pulsantiera di comando \203\265 Destra", "\217\\\216\232\203{\203^\203\223\211E"},
    {"\203\265 Control Pad Down", "Steuerkreuz nach unten", "Manette \203\265 bas", "\203\265 Panel de control abajo",
        "Pulsantiera di comando \203\265 Gi\371", "\217\\\216\232\203{\203^\203\223\211\272"},
    {"\203\265 Control Pad Up", "Steuerkreuz nach oben", "Manette \203\265 haut", "\203\265 Panel de control arriba",
        "Pulsantiera di comando \203\265 Su", "\217\\\216\232\203{\203^\203\223\217\343"},
    {"Z Button", "Z-Knopf", "Bouton Z", "Bot\363n Z", "Pulsante Z", "\202y\203{\203^\203\223"},
    {"", "", "", "", "", ""},
    {"", "", "", "", "", ""},
    {"", "", "", "", "", ""},
    {"A Button", "A-Knopf", "Bouton A", "Bot\363n A", "Pulsante A", "\202`\203{\203^\203\223"},
    {"B Button", "B-Knopf", "Bouton B", "Bot\363n B", "Pulsante B", "\202a\203{\203^\203\223"},
    {"X Button", "X-Knopf", "Bouton X", "Bot\363n X", "Pulsante X", "\202w\203{\203^\203\223"},
    {"Y Button", "Y-Knopf", "Bouton Y", "Bot\363n Y", "Pulsante Y", "\202x\203{\203^\203\223"},
    {"Control Stick Left", "Control Stick nach links", "Stick directionnel gauche", "Stick de Control izquierda",
        "Control Stick Sinistra", "\203R\203\223\203g\203\215\201[\203\213\203X\203e\203B\203b\203N\215\266"},
    {"Control Stick Right", "Control Stick nach rechts", "Stick directionnel droite", "Stick de Control derecha",
        "Control Stick Destra", "\203R\203\223\203g\203\215\201[\203\213\203X\203e\203B\203b\203N\211E"},
    {"\203\255 Control Stick Down", "\203\255 Control Stick nach unten", "\203\255 Stick directionnel bas",
        "\203\255 Stick de Control abajo", "\203\255 Control Stick Gi\371",
        "\203R\203\223\203g\203\215\201[\203\213\203X\203e\203B\203b\203N\211\272"},
    {"\203\255 Control Stick Up", "\203\255 Control Stick nach oben", "\203\255 Stick directionnel haut",
        "\203\255 Stick de Control arriba", "\203\255 Control Stick Su",
        "\203R\203\223\203g\203\215\201[\203\213\203X\203e\203B\203b\203N\217\343"},
    {"\203\246 C Stick Left", "\203\246 C-Stick nach links", "\203\246 Stick C gauche", "\203\246 Stick C izquierda",
        "\203\246 Stick C Sinistra", "\202b\203X\203e\203B\203b\203N\215\266"},
    {"\203\246 C Stick Right", "\203\246 C-Stick nach rechts", "\203\246 Stick C droite", "\203\246 Stick C derecha",
        "\203\246 Stick C Destra", "\202b\203X\203e\203B\203b\203N\211E"},
    {"\203\246 C Stick Down", "\203\246 C-Stick nach unten", "\203\246 Stick C bas", "\203\246 Stick C abajo",
        "\203\246 Stick C Gi\371", "\202b\203X\203e\203B\203b\203N\211\272"},
    {"\203\246 C Stick Up", "\203\246 C-Stick nach oben", "\203\246 Stick C haut", "\203\246 Stick C arriba",
        "\203\246 Stick C Su", "\202b\203X\203e\203B\203b\203N\217\343"},
    {"L Button", "L-Taste", "Bouton L", "Bot\363n L", "Pulsante L", "\202k\203g\203\212\203K\201[\203{\203^\203\223"},
    {"R Button", "R-Taste", "Bouton R", "Bot\363n R", "Pulsante R", "\202q\203g\203\212\203K\201[\203{\203^\203\223"},
    {"", "", "", "", "", ""},
    {"", "", "", "", "", ""},
    {"", "", "", "", "", ""},
    {"", "", "", "", "", ""},
    {"", "", "", "", "", ""},
    {"", "", "", "", "", ""},
    {"", "", "", "", "", ""},
    {"", "", "", "", "", ""},
    {"", "", "", "", "", ""},
    {"No Quotas", "Keine Kontingente", "Aucune commande", "No se usa", "Niente virgolette",
        "\212\204\202\350\223\226\202\304\202\310\202\265"},
#else
    {"\203\265 Control Pad Left", "\203\265 Left", "\203\265 Left", "\203\265 Left", "\203\265 Left",
        "\217\\\216\232\203{\203^\203\223\215\266"},
    {"\203\265 Control Pad Right", "\203\265 Right", "\203\265 Right", "\203\265 Right", "\203\265 Right",
        "\217\\\216\232\203{\203^\203\223\211E"},
    {"\203\265 Control Pad Down", "\203\265 Down", "\203\265 Down", "\203\265 Down", "\203\265 Down",
        "\217\\\216\232\203{\203^\203\223\211\272"},
    {"\203\265 Control Pad Up", "\203\265 Up", "\203\265 Up", "\203\265 Up", "\203\265 Up", "\217\\\216\232\203{\203^\203\223\217\343"},
    {"Z Button", "\203\244 ", "\203\244 ", "\203\244 ", "\203\244 ", "\202y\203{\203^\203\223"},
    {"", "", "", "", "", ""},
    {"", "", "", "", "", ""},
    {"", "", "", "", "", ""},
    {"A Button", "\203\237", "\203\237", "\203\237", "\203\237", "\202`\203{\203^\203\223"},
    {"B Button", "\203\240 ", "\203\240 ", "\203\240 ", "\203\240 ", "\202a\203{\203^\203\223"},
    {"X Button", "\203\264 ", "\203\264 ", "\203\264 ", "\203\264 ", "\202w\203{\203^\203\223"},
    {"Y Button", "\203\262 ", "\203\262 ", "\203\262 ", "\203\262 ", "\202x\203{\203^\203\223"},
    {"\203\255 Control Stick Left", "", "", "", "", "\203R\203\223\203g\203\215\201[\203\213\203X\203e\203B\203b\203N\215\266"},
    {"\203\255 Control Stick Right", "\203\255 Right", "\203\255 Right", "\203\255 Right", "\203\255 Right",
        "\203R\203\223\203g\203\215\201[\203\213\203X\203e\203B\203b\203N\211E"},
    {"\203\255 Control Stick Down", "\203\255 Down", "\203\255 Down", "\203\255 Down", "\203\255 Down",
        "\203R\203\223\203g\203\215\201[\203\213\203X\203e\203B\203b\203N\211\272"},
    {"\203\255 Control Stick Up", "\203\255 Up", "\203\255 Up", "\203\255 Up", "\203\255 Up",
        "\203R\203\223\203g\203\215\201[\203\213\203X\203e\203B\203b\203N\217\343"},
    {"\203\246 C Stick Left", "\203\255 Left", "\203\255 Left", "\203\255 Left", "\203\255 Left", "\202b\203X\203e\203B\203b\203N\215\266"},
    {"\203\246 C Stick Right", "\203\246 Right", "\203\246 Right", "\203\246 Right", "\203\246 Right",
        "\202b\203X\203e\203B\203b\203N\211E"},
    {"\203\246 C Stick Down", "\203\246 Down", "\203\246 Down", "\203\246 Down", "\203\246 Down", "\202b\203X\203e\203B\203b\203N\211\272"},
    {"\203\246 C Stick Up", "\203\246 Up", "\203\246 Up", "\203\246 Up", "\203\246 Up", "\202b\203X\203e\203B\203b\203N\217\343"},
    {"L Button", "\203\241 ", "\203\241 ", "\203\241 ", "\203\241 ", "\202k\203g\203\212\203K\201[\203{\203^\203\223"},
    {"R Button", " \203\257 ", " \203\257 ", " \203\257 ", " \203\257 ", "\202q\203g\203\212\203K\201[\203{\203^\203\223"},
    {"", "", "", "", "", ""},
    {"", "", "", "", "", ""},
    {"", "", "", "", "", ""},
    {"", "", "", "", "", ""},
    {"", "", "", "", "", ""},
    {"", "", "", "", "", ""},
    {"", "", "", "", "", ""},
    {"", "", "", "", "", ""},
    {"", "", "", "", "", ""},
    {"No Quotas", "", "", "", "", "\212\204\202\350\223\226\202\304\202\310\202\265"},
#endif
};
#endif

#if VERSION == VERSION_JPN
char *option_wheel_button_action_names[32] = {
    "\217\\\216\232\203{\203^\203\223\215\266",
    "\217\\\216\232\203{\203^\203\223\211E",
    "\217\\\216\232\203{\203^\203\223\211\272",
    "\217\\\216\232\203{\203^\203\223\217\343",
    "\202y\203{\203^\203\223",
    "",
    "",
    "",
    "\202`\203{\203^\203\223",
    "\202a\203{\203^\203\223",
    "\202w\203{\203^\203\223",
    "\202x\203{\203^\203\223",
    "\203n\203\223\203h\203\213\215\266",
    "\203n\203\223\203h\203\213\211E",
    "",
    "",
    "",
    "",
    "",
    "",
    "\202k\203g\203\212\203K\201[\203{\203^\203\223",
    "\202q\203g\203\212\203K\201[\203{\203^\203\223",
    "\203A\203N\203Z\203\213\203y\203_\203\213",
    "\203u\203\214\201[\203L\203y\203_\203\213",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "\212\204\202\350\223\226\202\304\202\310\202\265",
};
#else
char *option_wheel_button_action_names[32][6] = {
#if VERSION == VERSION_PAL
    {"\203\265 Control Pad Left", "Steuerkreuz nach links", "Manette \203\265 gauche",
        "\203\265 Panel de control izquierda", "Pulsantiera di comando \203\265 Sinistra", "\217\\\216\232\203{\203^\203\223\215\266"},
    {"\203\265 Control Pad Right", "Steuerkreuz nach rechts", "Manette \203\265 droite",
        "\203\265 Panel de control derecha", "Pulsantiera di comando \203\265 Destra", "\217\\\216\232\203{\203^\203\223\211E"},
    {"\203\265 Control Pad Down", "Steuerkreuz nach unten", "Manette \203\265 bas", "\203\265 Panel de control abajo",
        "Pulsantiera di comando \203\265 Gi\371", "\217\\\216\232\203{\203^\203\223\211\272"},
    {"\203\265 Control Pad Up", "Steuerkreuz nach oben", "Manette \203\265 haut", "\203\265 Panel de control arriba",
        "Pulsantiera di comando \203\265 Su", "\217\\\216\232\203{\203^\203\223\217\343"},
    {"Z Button", "Z-Knopf", "Bouton Z", "Bot\363n Z", "Pulsante Z", "\202y\203{\203^\203\223"},
    {"", "", "", "", "", ""},
    {"", "", "", "", "", ""},
    {"", "", "", "", "", ""},
    {"A Button", "A-Knopf", "Bouton A", "Bot\363n A", "Pulsante A", "\202`\203{\203^\203\223"},
    {"B Button", "B-Knopf", "Bouton B", "Bot\363n B", "Pulsante B", "\202a\203{\203^\203\223"},
    {"X Button", "X-Knopf", "Bouton X", "Bot\363n X", "Pulsante X", "\202w\203{\203^\203\223"},
    {"Y Button", "Y-Knopf", "Bouton Y", "Bot\363n Y", "Pulsante Y", "\202x\203{\203^\203\223"},
    {"Steering Wheel Left", "Lenkrad nach links", "Volant gauche", "Volante izquierda", "Volante Sinistra", 0},
    {"Steering Wheel Right", "Lenkrad nach rechts", "Volant droite", "Volante derecha", "Volante Destra",
        "\203n\203\223\203h\203\213\211E"},
    {"", "", "", "", "", ""},
    {"", "", "", "", "", ""},
    {"", "", "", "", "", ""},
    {"", "", "", "", "", ""},
    {"", "", "", "", "", ""},
    {"", "", "", "", "", ""},
    {"L Button", "L-Taste", "Bouton L", "Bot\363n L", "Pulsante L", "\202k\203g\203\212\203K\201[\203{\203^\203\223"},
    {"R Button", "R-Taste", "Bouton R", "Bot\363n R", "Pulsante R", "\202q\203g\203\212\203K\201[\203{\203^\203\223"},
    {"Accelerator Pedal", "Gaspedal", "P\351dale d'acc\351l\351rateur", "Pedal del acelerador", "Pedale Acceleratore",
        "\203A\203N\203Z\203\213\203y\203_\203\213"},
    {"Brake Pedal", "Bremspedal", "P\351dale de frein", "Pedal de freno", "Pedale Freno", "\203u\203\214\201[\203L\203y\203_\203\213"},
    {"", "", "", "", "", ""},
    {"", "", "", "", "", ""},
    {"", "", "", "", "", ""},
    {"", "", "", "", "", ""},
    {"", "", "", "", "", ""},
    {"", "", "", "", "", ""},
    {"", "", "", "", "", ""},
    {"No Quotas", "Keine Kontingente", "Aucune commande", "No se usa", "Niente virgolette",
        "\212\204\202\350\223\226\202\304\202\310\202\265"},
#else
    {"\203\265 Control Pad Left", "\203\265 Left", "\203\265 Left", "\203\265 Left", "\203\265 Left",
        "\217\\\216\232\203{\203^\203\223\215\266"},
    {"\203\265 Control Pad Right", "\203\265 Right", "\203\265 Right", "\203\265 Right", "\203\265 Right",
        "\217\\\216\232\203{\203^\203\223\211E"},
    {"\203\265 Control Pad Down", "\203\265 Down", "\203\265 Down", "\203\265 Down", "\203\265 Down",
        "\217\\\216\232\203{\203^\203\223\211\272"},
    {"\203\265 Control Pad Up", "\203\265 Up", "\203\265 Up", "\203\265 Up", "\203\265 Up", "\217\\\216\232\203{\203^\203\223\217\343"},
    {"Z Button", "\203\244 ", "\203\244 ", "\203\244 ", "\203\244 ", "\202y\203{\203^\203\223"},
    {"", "", "", "", "", ""},
    {"", "", "", "", "", ""},
    {"", "", "", "", "", ""},
    {"A Button", "\203\237", "\203\237", "\203\237", "\203\237", "\202`\203{\203^\203\223"},
    {"B Button", "\203\240 ", "\203\240 ", "\203\240 ", "\203\240 ", "\202a\203{\203^\203\223"},
    {"X Button", "\203\264 ", "\203\264 ", "\203\264 ", "\203\264 ", "\202w\203{\203^\203\223"},
    {"Y Button", "\203\262 ", "\203\262 ", "\203\262 ", "\203\262 ", "\202x\203{\203^\203\223"},
    {"Steering Wheel Left", "", "", "", "", "\203n\203\223\203h\203\213\215\266"},
    {"Steering Wheel Right", "", "", "", "", "\203n\203\223\203h\203\213\211E"},
    {"", "", "", "", "", ""},
    {"", "", "", "", "", ""},
    {"", "", "", "", "", ""},
    {"", "", "", "", "", ""},
    {"", "", "", "", "", ""},
    {"", "", "", "", "", ""},
    {"L Button", "\203\241 ", "\203\241 ", "\203\241 ", "\203\241 ", "\202k\203g\203\212\203K\201[\203{\203^\203\223"},
    {"R Button", " \203\257 ", " \203\257 ", " \203\257 ", " \203\257 ", "\202q\203g\203\212\203K\201[\203{\203^\203\223"},
    {"Accelerator Pedal", "", "", "", "", "\203A\203N\203Z\203\213\203y\203_\203\213"},
    {"Brake Pedal", "", "", "", "", "\203u\203\214\201[\203L\203y\203_\203\213"},
    {"", "", "", "", "", ""},
    {"", "", "", "", "", ""},
    {"", "", "", "", "", ""},
    {"", "", "", "", "", ""},
    {"", "", "", "", "", ""},
    {"", "", "", "", "", ""},
    {"", "", "", "", "", ""},
    {"No Quotas", "", "", "", "", "\212\204\202\350\223\226\202\304\202\310\202\265"},
#endif
};
#endif

#if VERSION != VERSION_JPN
char *option_captions_ax_controls[6] = {
#if VERSION == VERSION_PAL
    "AX Controls", "AX-Steuerung", "Commandes AX", "Controles AX", "Comandi AX", "\202`\202w\202\314\221\200\215\354",
#else
    "AX Controls", "", "", "", "", "\202`\202w\202\314\221\200\215\354",
#endif
};
#endif

#if VERSION != VERSION_JPN
char *option_captions_default_settings[6] = {
#if VERSION == VERSION_PAL
    "Default Settings", "Voreinstellungen", "Param\350tres par d\351faut", "Configuraci\363n predeterminada",
    "Impostazioni originali", "\217\211\212\372\220\335\222\350\202\311\226\337\202\267",
#else
    "Default Settings", "", "", "", "", "\217\211\212\372\220\335\222\350\202\311\226\337\202\267",
#endif
};
#endif

#if VERSION != VERSION_JPN
char *option_captions_attack_help[6] = {
#if VERSION == VERSION_PAL
    "Side Attack: Quickly press the L or R Button\n               twice.\n"
    "Spin Attack: Press the L and R Buttons\n               simultaneously and turn the wheel. ",
    "Wirbel-Attacke: Dr\374cke die L- und die R-Taste\n              gleichzeitig und drehe das Lenkrad.\n"
    "Kreis-Attacke: Dr\374cke zweimal schnell\n          hintereinander die L- oder die R-Taste.",
    "Attaque tournante: appuyez simultan\351ment sur\n         les boutons L et R et tournez le volant.\n"
    "Attaque lat\351rale: appuyez rapidement deux fois\n                    suite sur les boutons L ou R.",
    "Ataque giratorio: pulsa los Botones L y R a la\n                     vez, y gira el volante.\n"
    "Ataque lateral: pulsa dos veces r\341pidamente el\n                  Bot\363n L o R.",
    "Attacco rotante: premi contemporaneamente i\n                   pulsanti L e R e gira il volante.\n"
    "Attacco laterale: premi velocemente il pulsante\n                   L o R due volte.",
    "\203T\203C\203h\203A\203^\203b\203N\201c\203g\203\212\203K\201[\202Q\211\361\210\370\202\253\n"
    "\203X\203s\203\223\203A\203^\203b\203N\201c\203g\203\212\203K\201[\202k\202q\227\274\210\370\202\253\201\225\203n\203\223\203h\203\213",
#else
    "Side Attack:Quickly press the L or R Button\n               twice.\nSpin Attack:Press the L and R Buttons\n"
    "               simultaneously and turn the wheel. ", "", "", "", "",
    "\203T\203C\203h\203A\203^\203b\203N\201c\203g\203\212\203K\201[\202Q\211\361\210\370\202\253\n"
    "\203X\203s\203\223\203A\203^\203b\203N\201c\203g\203\212\203K\201[\202k\202q\227\274\210\370\202\253\201\225\203n\203\223\203h\203\213",
#endif
};
#endif

/* Which of the three binding sets a controller kind uses. */

static inline s32 option_pad_slot(s32 kind) {
    s32 slot;
    switch (kind) {
    default:
    case 0:
    case 4:
        slot = 0;
        break;
    case 1:
        slot = 0;
        break;
    case 2:
        slot = 1;
        break;
    case 3:
        slot = 2;
        break;
    }
    return slot;
}

s32 option_pcust_get_binding(u32 kind, u32 item) {
    u32 idx;
    u32 v;

    idx = option_pad_slot(kind);

    switch (item) {
    case 0:
        v = option_pcust_configs[idx].axis_bindings[0];
        break;
    case 1:
        v = option_pcust_configs[idx].axis_bindings[1];
        break;
    case 2:
        v = option_pcust_configs[idx].axis_bindings[2];
        break;
    case 3:
        v = option_pcust_configs[idx].axis_bindings[3];
        break;
    case 4:
        v = option_pcust_configs[idx].button_bindings[0];
        break;
    case 5:
        v = option_pcust_configs[idx].button_bindings[1];
        break;
    case 6:
        v = option_pcust_configs[idx].button_bindings[2];
        break;
    case 7:
        v = option_pcust_configs[idx].button_bindings[3];
        break;
    case 8:
        v = option_pcust_configs[idx].button_bindings[4];
        break;
    }

    return 31 - PPC_CNTLZW(v);
}

void option_pcust_set_binding(s32 kind, u32 item, u32 bit) {
    u32 mask;
    s32 slot;

    mask = 1 << bit;
    slot = option_pad_slot(kind);

    switch (item) {
    case 0:
        option_pcust_configs[slot].axis_bindings[0] = mask;
        break;
    case 1:
        option_pcust_configs[slot].axis_bindings[1] = mask;
        break;
    case 2:
        option_pcust_configs[slot].axis_bindings[2] = mask;
        break;
    case 3:
        option_pcust_configs[slot].axis_bindings[3] = mask;
        break;
    case 4:
        option_pcust_configs[slot].button_bindings[0] = mask;
        break;
    case 5:
        option_pcust_configs[slot].button_bindings[1] = mask;
        break;
    case 6:
        option_pcust_configs[slot].button_bindings[2] = mask;
        break;
    case 7:
        option_pcust_configs[slot].button_bindings[3] = mask;
        break;
    case 8:
        option_pcust_configs[slot].button_bindings[4] = mask;
        break;
    }
}

static inline u32 option_pcust_get_binding_mask(s32 kind, s32 field) {
    s32 slot = option_pad_slot(kind);
    u32 value;
    switch (field) {
    case 0: value = option_pcust_configs[slot].axis_bindings[0]; break;
    case 1: value = option_pcust_configs[slot].axis_bindings[1]; break;
    case 2: value = option_pcust_configs[slot].axis_bindings[2]; break;
    case 3: value = option_pcust_configs[slot].axis_bindings[3]; break;
    case 4: value = option_pcust_configs[slot].button_bindings[0]; break;
    case 5: value = option_pcust_configs[slot].button_bindings[1]; break;
    case 6: value = option_pcust_configs[slot].button_bindings[2]; break;
    case 7: value = option_pcust_configs[slot].button_bindings[3]; break;
    case 8: value = option_pcust_configs[slot].button_bindings[4]; break;
    }
    return value;
}

/* Icon placement on the controller picture: the GameCube pad is drawn at 1.40625x from (140, 144). */

static inline void option_place_gc_pad_icon(FontDrawPacket *packet) {
    packet->x = 140.0 + 1.40625 * packet->x;
    packet->y = 144.0 + 1.40625 * packet->y;
    packet->scale_x = packet->scale_y = 1.40625 * packet->scale_x;
}

#define OPTION_PLACE_CONTROLLER_ICON(p, kind)                              \
    if (kind == CONTROLLER_WHEEL) {                                        \
        (p).x = 192.0 + (p).x;                                \
        (p).y = 142.0 + (p).y;                                \
        (p).scale_y = (p).scale_x;                            \
    } else {                                                  \
        (p).x = 87.125 + 0.85 * (p).x;                        \
        (p).y = 173.0 + 0.85 * (p).y;                         \
        (p).scale_x = (p).scale_y = 0.85 * (p).scale_x;       \
    }

/* Blends two colours with the cursor blink timer. */
#ifdef __MWERKS__
#define SET_BLINK_COLOR(dst, from, to, t) (*(u32 *)&(dst) = option_blink_color(from, to, t))
static u32 option_blink_color(GXColor from, GXColor to, f32 t) {
    return color_pulse_at_frame(&from, &to, t, option_blink_timer);
}
#else
#define SET_BLINK_COLOR(dst, from, to, t) ((dst) = option_blink_color(from, to, t))
static GXColor option_blink_color(GXColor from, GXColor to, f32 t) {
    return color_pulse_at_frame(from, to, t, option_blink_timer);
}
#endif

/* Draws the table of actions and the buttons assigned to them, for a pad or a wheel. */
void option_pcust_draw_bindings(void) {
    u32 i;
    u32 kind;
    u32 binding_mask;
    u32 bit;
    char *name;
    u8 sel;
    u32 n;
    s32 draw;
    f32 y;
    char buf[256];
    f32 width;
    FontDrawPacket packet;

    {
        GXColor bg = {0xFF, 0xFF, 0xFF, 0xA0};
        sprite_draw_window(&bg, 320.0f, 274.0f, VERSION_SELECT(573.0f, 610.0f, 489.0f), 271.0f, 0.15f);
    }
    kind = pad_get_controller_kind(option_pcust_port);
    font_reset();
    font_set_scale(0.8333333f, 0.8333333f);
    font_set_vertex_callback(sprite_outline_callback);
    font_set_vertex_callback_param(5.0f);
    OPTION_FONT_SHADOW();
#if VERSION == VERSION_JPN
    sprintf(buf, "\203R\203\223\203g\203\215\201[\203\211\203|\201[\203g%d\201c%s", option_pcust_port + 1,
            option_controller_kind_names[kind]);
#elif VERSION == VERSION_PAL
    if (main_language == LANGUAGE_SPANISH) {
        sprintf(buf, "%s %d", option_captions_controller_socket[main_language], option_pcust_port + 1);
    } else if (main_language == LANGUAGE_GERMAN) {
        sprintf(buf, "%s%d : ", option_captions_controller_socket[main_language], option_pcust_port + 1);
    } else {
        sprintf(buf, "%s%d\201F%s", option_captions_controller_socket[main_language], option_pcust_port + 1,
                OPTION_ROW_TEXT(option_controller_kind_names[kind]));
    }
#else
    sprintf(buf, "%s%d\201c%s", option_captions_controller_socket[main_language], option_pcust_port + 1,
            OPTION_ROW_TEXT(option_controller_kind_names[kind]));
#endif
    sprite_draw_text_in_window(NULL, 320.0f, 100.0f, 0.05f, 48.0f, 0.8333333f, buf);
    font_reset();
#if VERSION == VERSION_JPN
    font_set_scale(0.8333333f, 0.8333333f);
#else
    if (main_language != LANGUAGE_JAPANESE) {
        font_set_scale(0.7f, 0.8333333f);
    } else {
        font_set_scale(0.8333333f, 0.8333333f);
    }
#endif
    font_set_vertex_callback(sprite_outline_callback);
    font_set_vertex_callback_param(5.0f);
    if (option_pcust_drawn_row != option_pcust_row) {
        option_pcust_drawn_row = option_pcust_row;
        option_blink_timer = 0;
    }
    if ((u8)(option_pcust_state - 2) <= 2 || option_pcust_state == PCUST_DEFAULTS) {
        if (option_pcust_row < 9) {
            y = 160.0 + 20.0 * (0.5 + option_pcust_row);
        } else {
            y = 10.0 + (160.0 + 20.0 * (0.5 + option_pcust_row));
        }
        width = VERSION_SELECT(500.0f, 536.0f, 400.0f);
        if (option_pcust_state == PCUST_LIST) {
            option_draw_cursor(320.0f, y, 0.1f, width, 0.0f, 0.8333333f);
        } else {
            option_draw_cursor_dim(320.0f, y, 0.1f, width, 0.0f, 0.8333333f);
        }
    }
    font_set_pos(VERSION_SELECT(62.0f, 32.0f, 100.0f), 160.0f);
    OPTION_FONT_SHADOW();
    for (i = 0; i < 11; i++) {
        if (i < 9) {
            binding_mask = option_pcust_get_binding_mask(kind, i);
            bit = 31 - PPC_CNTLZW(binding_mask);
            if (i < 4) {
                if (kind == 1) {
                    name = OPTION_ROW_TEXT(option_pad_axis_action_names[bit]);
                } else {
                    name = OPTION_ROW_TEXT(option_wheel_axis_action_names[bit]);
                }
            } else if (kind == 1) {
                name = OPTION_ROW_TEXT(option_pad_button_action_names[bit]);
            } else {
                name = OPTION_ROW_TEXT(option_wheel_button_action_names[bit]);
            }
            if (option_pcust_state == PCUST_BUTTON && option_pcust_row == i) {
                font_set_vertex_callback_param(3.0f);
                font_set_color((GXColor){0xD0, 0x80, 0x80, 0x00});
            }
#if VERSION == VERSION_JPN
            font_printf("%s%s\n", option_pcust_item_names[i], name);
#elif VERSION == VERSION_PAL
            if (main_language == LANGUAGE_JAPANESE) {
                font_printf("%s%s\n", OPTION_ROW_TEXT(option_pcust_item_names[i]), name);
            } else {
                if (main_language != LANGUAGE_ENGLISH) {
                    font_set_scale(0.58f, 0.8333333f);
                } else {
                    font_set_scale(0.7f, 0.8333333f);
                }
                font_printf(option_str_format_s, OPTION_ROW_TEXT(option_pcust_item_names[i]));
                if (main_language != LANGUAGE_ENGLISH) {
                    font_set_pos(option_pcust_item_dots[i][main_language].x, option_pcust_item_dots[i][main_language].y);
                } else {
                    font_set_pos(option_pcust_item_dots[i][main_language].x - 43, option_pcust_item_dots[i][main_language].y);
                }
                font_printf(option_str_format_s, option_pcust_item_dots[i][main_language].text);
                font_printf("%s\n", name);
                font_set_scale(0.7f, 0.8333333f);
                font_set_pos(32.0f, (i + 1) * 20 + 160);
                font_set_z(0.05f);
            }
#else
            if (main_language == LANGUAGE_JAPANESE) {
                font_printf("%s%s\n", OPTION_ROW_TEXT(option_pcust_item_names[i]), name);
            } else {
                font_printf(option_str_format_s, OPTION_ROW_TEXT(option_pcust_item_names[i]), name);
                font_set_pos(option_pcust_item_dots[i].x - 43, option_pcust_item_dots[i].y);
                font_printf(option_str_format_s, option_pcust_item_dots[i].text);
                font_set_scale(0.7f, 0.8333333f);
                font_printf("%s\n", name);
                font_set_scale(0.7f, 0.8333333f);
                font_set_pos(62.0f, (i + 1) * 20 + 160);
                font_set_z(0.05f);
            }
#endif
            if (option_pcust_state == PCUST_BUTTON && option_pcust_row == i) {
                font_set_vertex_callback_param(5.0f);
                font_set_color((GXColor){0xFF, 0xFF, 0xFF, 0x00});
            }
        } else if (i == 9) {
            if (kind == 1) {
                sel = 1;
            } else if (option_pcust_state == PCUST_WHEEL) {
                sel = option_pcust_confirm_cursor;
            } else {
                sel = 1 - option_pcust_wheel_steering_choice;
            }
            font_set_pos(VERSION_SELECT(62.0f, 32.0f, 100.0f), 350.0f);
            OPTION_FONT_SHADOW();
            if (kind == 1) {
                static const GXColor c = {0x80, 0x80, 0x80, 0x00};
                font_set_color(c);
            } else if (option_pcust_state == PCUST_WHEEL && option_pcust_row == i) {
                font_set_vertex_callback_param(3.0f);
                font_set_color((GXColor){0xD0, 0x80, 0x80, 0x00});
            }
#if VERSION == VERSION_JPN
            font_printf("\202`\202w\221\200\215\354\201c\201c%s", sel == 0 ? "\202n\202m\201@" : "\202n\202e\202e");
#elif VERSION == VERSION_PAL
            font_set_scale(0.6f, 0.6f);
            if (main_language == LANGUAGE_SPANISH) {
                font_printf("%s: %s", option_captions_ax_controls[main_language], option_captions_on_off[sel][main_language]);
            } else {
                font_printf("%s\x81\x63%s", option_captions_ax_controls[main_language], option_captions_on_off[sel][main_language]);
            }
            font_set_scale(0.8f, 0.8f);
#else
            font_printf("%s\x81\x63%s", option_captions_ax_controls[main_language], option_captions_on_off[sel][main_language]);
#endif
            if (kind == 1 || (option_pcust_state == PCUST_WHEEL && option_pcust_row == i)) {
                font_set_vertex_callback_param(5.0f);
                font_set_color((GXColor){0xFF, 0xFF, 0xFF, 0x00});
            }
            if (sel == 0) {
                font_save_state();
                font_set_pos(VERSION_SELECT(248.0f, 248.0f, 275.7f), VERSION_SELECT(350.0f, 350.0f, 356.4f));
#if VERSION == VERSION_JPN
                font_set_scale(0.63666666f, 0.8333333f);
                font_set_z(0.005f);
                font_print(
                    "\203T\203C\203h\203A\203^\203b\203N\201c\203g\203\212\203K\201[\202Q\211\361\210\370\202\253\n"
                    "\203X\203s\203\223\203A\203^\203b\203N\201c\203g\203\212\203K\201[\202k\202q\227\274\210\370\202\253\201\225\203n\203\223\203h\203\213");
#else
                if (main_language != LANGUAGE_JAPANESE) {
                    font_set_scale(0.58f, 0.55f);
                } else {
                    font_set_scale(0.63666666f, 0.8333333f);
                }
                font_set_z(0.005f);
                font_print(option_captions_attack_help[main_language]);
#endif
                sprite_draw_window(NULL, VERSION_SELECT(434.0f, 434.0f, 444.0f), 377.0f, VERSION_SELECT(400.0f, 400.0f, 365.32f),
                           VERSION_SELECT(75.0f, 75.0f, 70.85f), 0.025f);
                font_restore_state();
            }
        } else if (i == 10) {
            font_set_pos(VERSION_SELECT(62.0f, 32.0f, 100.0f), 370.0f);
            if (option_pcust_state == PCUST_DEFAULTS && option_pcust_row == i) {
                font_set_vertex_callback_param(3.0f);
                font_set_color((GXColor){0xD0, 0x80, 0x80, 0x00});
            }
#if VERSION == VERSION_JPN
            font_print("\217\211\212\372\220\335\222\350\202\311\226\337\202\267");
#else
#if VERSION == VERSION_PAL
            font_set_scale(0.52f, 0.8333333f);
#endif
            font_print(option_captions_default_settings[main_language]);
#endif
            if (option_pcust_state == PCUST_DEFAULTS && option_pcust_row == i) {
                font_set_vertex_callback_param(5.0f);
                font_set_color((GXColor){0xFF, 0xFF, 0xFF, 0x00});
            }
#if VERSION == VERSION_PAL
            font_set_scale(0.8333333f, 0.8333333f);
#endif
        }
    }

    binding_mask = option_pcust_get_binding_mask(kind, option_pcust_row);
    bit = 31 - PPC_CNTLZW(binding_mask);
    n = 31 - bit;
    packet = sprite_default_packet;
    switch (kind) {
    case 1:
    default:
        packet.image = BMP_OPT_CONT;
        packet.x = 140.0f;
        packet.y = 144.0f;
        packet.z = 0.35f;
        packet.scale_x = packet.scale_y = 1.40625f;
        SprToBuf(&packet);
        draw = 1;
        packet.flags = SPRITE_CENTER;
        packet.scale_x = 1.0f;
        packet.z = 0.3f;
        {
            static const GXColor from = {0x00, 0xFF, 0xFF, 0x00};
            static const GXColor to = {0x00, 0x80, 0x80, 0x00};
            SET_BLINK_COLOR(packet.color, from, to, 1.0f);
        }
        if (option_pcust_row < 4) {
            switch (n) {
            case 31:
            case 30:
                packet.image = BMP_OPT_CONT_JUJI;
                packet.x = 89.0f;
                packet.y = 127.0f;
                break;
            case 29:
                packet.image = BMP_OPT_CONT_A;
                packet.x = 176.0f;
                packet.y = 88.0f;
                packet.scale_x = 0.6f;
                break;
            case 28:
                packet.image = BMP_OPT_CONT_X;
                packet.x = 231.0f;
                packet.y = 67.0f;
                break;
            case 27:
            case 26:
                packet.image = BMP_OPT_CONT_A;
                packet.x = 55.0f;
                packet.y = 76.0f;
                break;
            case 25:
            case 24:
                packet.image = BMP_OPT_CONT_A;
                packet.x = 168.0f;
                packet.y = 126.0f;
                break;
            case 23:
                packet.image = BMP_OPT_CONT_LR;
                packet.x = 47.0f;
                packet.y = 24.0f;
                break;
            default:
                draw = 0;
                break;
            }
            if (draw) {
                option_place_gc_pad_icon(&packet);
                SprToBuf(&packet);
            }
            packet.flags = SPRITE_CENTER;
            draw = 1;
            packet.scale_x = 1.0f;
            switch (n) {
            case 29:
                packet.image = BMP_OPT_CONT_A;
                packet.x = 204.0f;
                packet.y = 74.0f;
                break;
            case 28:
                packet.image = BMP_OPT_CONT_Y;
                packet.x = 197.0f;
                packet.y = 48.0f;
                break;
            case 23:
                packet.image = BMP_OPT_CONT_LR;
                packet.x = 211.0f;
                packet.y = 24.0f;
                packet.flags |= SPRITE_FLIP_X;
                break;
            default:
                draw = 0;
                break;
            }
            if (draw) {
                option_place_gc_pad_icon(&packet);
                SprToBuf(&packet);
            }
        } else {
            switch (n) {
            case 31:
            case 30:
            case 29:
            case 28:
                packet.image = BMP_OPT_CONT_JUJI;
                packet.x = 89.0f;
                packet.y = 127.0f;
                break;
            case 27:
                packet.image = BMP_OPT_CONT_Z;
                packet.x = 211.0f;
                packet.y = 26.0f;
                break;
            case 23:
                packet.image = BMP_OPT_CONT_A;
                packet.x = 204.0f;
                packet.y = 74.0f;
                break;
            case 22:
                packet.image = BMP_OPT_CONT_A;
                packet.x = 176.0f;
                packet.y = 88.0f;
                packet.scale_x = 0.6f;
                break;
            case 21:
                packet.image = BMP_OPT_CONT_X;
                packet.x = 231.0f;
                packet.y = 67.0f;
                break;
            case 20:
                packet.image = BMP_OPT_CONT_Y;
                packet.x = 197.0f;
                packet.y = 48.0f;
                break;
            case 19:
            case 18:
            case 17:
            case 16:
                packet.image = BMP_OPT_CONT_A;
                packet.x = 55.0f;
                packet.y = 76.0f;
                break;
            case 15:
            case 14:
            case 13:
            case 12:
                packet.image = BMP_OPT_CONT_A;
                packet.x = 168.0f;
                packet.y = 126.0f;
                break;
            case 11:
                packet.image = BMP_OPT_CONT_LR;
                packet.x = 47.0f;
                packet.y = 24.0f;
                break;
            case 10:
                packet.image = BMP_OPT_CONT_LR;
                packet.x = 211.0f;
                packet.y = 24.0f;
                packet.flags |= SPRITE_FLIP_X;
                break;
            default:
                draw = 0;
                break;
            }
            if (draw) {
                option_place_gc_pad_icon(&packet);
                SprToBuf(&packet);
            }
        }
        break;
    case 2:
    case 3:
        if (kind == CONTROLLER_WHEEL) {
            packet.image = BMP_OPT_HANDLE;
            packet.x = 192.0f;
            packet.y = 142.0f;
            packet.z = 0.35f;
            SprToBuf(&packet);
        } else {
            packet.image = BMP_OPT_HANDLE;
            packet.x = 87.125f;
            packet.y = 173.0f;
            packet.z = 0.35f;
            packet.scale_x = packet.scale_y = 0.85f;
            SprToBuf(&packet);
            packet.image = BMP_OPT_PEDAL;
            packet.x = 328.515f;
            packet.y = 173.0f;
            packet.z = 0.35f;
            packet.scale_x = packet.scale_y = 0.85f;
            SprToBuf(&packet);
        }
        draw = 1;
        packet.flags = SPRITE_CENTER;
        packet.scale_x = 1.0f;
        packet.z = 0.3f;
        {
            static const GXColor from = {0x00, 0xFF, 0xFF, 0x00};
            static const GXColor to = {0x00, 0x80, 0x80, 0x00};
            SET_BLINK_COLOR(packet.color, from, to, 1.0f);
        }
        if (option_pcust_row < 4) {
            switch (n) {
            case 31:
            case 30:
                packet.image = BMP_OPT_HANDLE_JUJI;
                packet.x = 59.0f;
                packet.y = 134.0f;
                break;
            case 27:
                packet.image = BMP_OPT_HANDLE_HANDLE;
                packet.x = 128.0f;
                packet.y = 128.0f;
                packet.flags = SPRITE_RIGHT;
                break;
            case 29:
                packet.image = BMP_OPT_HANDLE_A;
                packet.x = 194.0f;
                packet.y = 141.0f;
                packet.scale_x = 0.6f;
                break;
            case 28:
                packet.image = BMP_OPT_HANDLE_X;
                packet.x = 189.0f;
                packet.y = 108.0f;
                break;
            case 23:
                packet.image = BMP_OPT_HANDLE_LR;
                packet.x = 60.0f;
                packet.y = 135.0f;
                break;
            default:
                draw = 0;
                break;
            }
            if (draw) {
                OPTION_PLACE_CONTROLLER_ICON(packet, kind);
                SprToBuf(&packet);
            }
            packet.flags = SPRITE_CENTER;
            draw = 1;
            packet.scale_x = 1.0f;
            switch (n) {
            case 27:
                packet.image = BMP_OPT_HANDLE_HANDLE;
                packet.x = 128.0f;
                packet.y = 128.0f;
                packet.flags = SPRITE_FLIP_X | SPRITE_LEFT;
                break;
            case 29:
                packet.image = BMP_OPT_HANDLE_A;
                packet.x = 189.0f;
                packet.y = 123.0f;
                break;
            case 28:
                packet.image = BMP_OPT_HANDLE_X;
                packet.x = 174.0f;
                packet.y = 128.0f;
                packet.rotation_z = -0x4000;
                break;
            case 23:
                packet.image = BMP_OPT_HANDLE_LR;
                packet.x = 196.0f;
                packet.y = 135.0f;
                packet.flags |= SPRITE_FLIP_X;
                break;
            default:
                draw = 0;
                break;
            }
            if (draw) {
                OPTION_PLACE_CONTROLLER_ICON(packet, kind);
                SprToBuf(&packet);
            }
        } else {
            switch (n) {
            case 19:
                packet.image = BMP_OPT_HANDLE_HANDLE;
                packet.x = 128.0f;
                packet.y = 128.0f;
                packet.flags = SPRITE_RIGHT;
                break;
            case 18:
                packet.image = BMP_OPT_HANDLE_HANDLE;
                packet.x = 128.0f;
                packet.y = 128.0f;
                packet.flags = SPRITE_FLIP_X | SPRITE_LEFT;
                break;
            case 31:
            case 30:
            case 29:
            case 28:
                packet.image = BMP_OPT_HANDLE_JUJI;
                packet.x = 59.0f;
                packet.y = 134.0f;
                break;
            case 27:
                packet.image = BMP_OPT_HANDLE_A;
                packet.x = 63.0f;
                packet.y = 111.0f;
                packet.scale_x = 0.55f;
                break;
            case 23:
                packet.image = BMP_OPT_HANDLE_A;
                packet.x = 189.0f;
                packet.y = 123.0f;
                break;
            case 22:
                packet.image = BMP_OPT_HANDLE_A;
                packet.x = 194.0f;
                packet.y = 141.0f;
                packet.scale_x = 0.6f;
                break;
            case 21:
                packet.image = BMP_OPT_HANDLE_X;
                packet.x = 189.0f;
                packet.y = 108.0f;
                break;
            case 20:
                packet.image = BMP_OPT_HANDLE_X;
                packet.x = 174.0f;
                packet.y = 128.0f;
                packet.rotation_z = -0x4000;
                break;
            case 11:
                packet.image = BMP_OPT_HANDLE_LR;
                packet.x = 60.0f;
                packet.y = 135.0f;
                break;
            case 10:
                packet.image = BMP_OPT_HANDLE_LR;
                packet.x = 196.0f;
                packet.y = 135.0f;
                packet.flags |= SPRITE_FLIP_X;
                break;
            default:
                draw = 0;
                break;
            }
            if (draw) {
                OPTION_PLACE_CONTROLLER_ICON(packet, kind);
                SprToBuf(&packet);
            }
        }
        if (kind != CONTROLLER_WHEEL) {
            packet.flags = SPRITE_CENTER;
            packet.scale_x = packet.scale_y = 0.85f;
            if (option_pcust_row < 4) {
                if (n == 22) {
                    packet.image = BMP_OPT_PEDAL_B;
                    packet.x = 479.815f;
                    packet.y = 233.35f;
                    SprToBuf(&packet);
                    packet.image = BMP_OPT_PEDAL_A;
                    packet.x = 394.815f;
                    packet.y = 226.55f;
                    SprToBuf(&packet);
                }
            } else if (n == 9) {
                packet.image = BMP_OPT_PEDAL_B;
                packet.x = 479.815f;
                packet.y = 233.35f;
                SprToBuf(&packet);
            } else if (n == 8) {
                packet.image = BMP_OPT_PEDAL_A;
                packet.x = 394.815f;
                packet.y = 226.55f;
                SprToBuf(&packet);
            }
        }
        break;
    }
}

void option_pcust_disp(void *context) {
    char *str;
    u32 flags;
    u8 count;
    char buf[512];
    str = option_captions_please_wait[main_language];
    flags = GUIDE_RETURN;
    font_reset();
    font_set_align(TEXT_CENTER);
    OPTION_FONT_SHADOW();
    switch (option_pcust_state) {
    case PCUST_PRESS_A:
        flags = OPTION_GUIDE_A;
        str = option_captions_press_a_to_adjust[main_language];
        font_set_vertex_callback(sprite_outline_callback);
        font_set_vertex_callback_param(5.0f);
        option_draw_title(240.0f, 0.8f, option_captions_customize_controller[main_language]);
        break;
    case PCUST_LEAVE:
        if (option_pcust_changed == 0) {
            flags = 0;
            str = option_captions_please_wait[main_language];
        } else {
            flags = OPTION_GUIDE_AB;
            str = option_captions_choose_up_down[main_language];
            option_draw_confirm(option_pcust_confirm_cursor & 1, option_captions_save_changes[main_language]);
        }
        break;
    case PCUST_LIST:
        flags = OPTION_GUIDE_A;
        str = option_captions_choose_up_down[main_language];
        option_pcust_draw_bindings();
        break;
    case PCUST_BUTTON:
    case PCUST_WHEEL:
        flags = OPTION_GUIDE_AB;
        str = option_captions_change_controls[main_language];
        option_pcust_draw_bindings();
        break;
    case PCUST_DEFAULTS:
        flags = OPTION_GUIDE_AB;
        str = option_captions_choose_up_down[main_language];
        option_draw_confirm(option_pcust_confirm_cursor, option_captions_return_to_defaults[main_language]);
        option_pcust_draw_bindings();
        break;
    case PCUST_ACCEPT:
        flags = OPTION_GUIDE_AB;
        str = option_captions_choose_up_down[main_language];
        option_draw_confirm(option_pcust_confirm_cursor, option_captions_is_this_ok[main_language]);
        option_pcust_draw_bindings();
        break;
    case PCUST_NO_PAD:
        count = option_pcust_port;
        str = "";
        flags = 0;
        option_draw_disconnected(count);
        break;
    }
    sels_disp_message_bar(str);
    sels_disp_button_guide(flags);
}

void option_pcust_init(void) {
    event_set_manager(option_event_manager);
    option_disp_event = event_set("option_pcust_disp", option_pcust_disp, 0, 5);
    mem_util_copy(option_pcust_saved_config, pad_configs, sizeof(option_pcust_saved_config));
    memcpy(option_pcust_saved_wheel_settings, pad_wheel_steering_settings, sizeof(option_pcust_saved_wheel_settings));
    option_pcust_state = PCUST_PRESS_A;
    option_pcust_next_state = 0xFF;
    option_pcust_port = 0;
    option_pcust_changed = 0;
    option_next_submode = 0;
    fade_begin(SCREEN_FADE_IN, 15, option_event_manager);
}

static inline u32 option_pcust_get_config_index(s32 type) {
    u32 idx;
    switch (type) {
    case 0:
    case 4:
    default:
        idx = 0;
        break;
    case 1:
        idx = 0;
        break;
    case 2:
        idx = 1;
        break;
    case 3:
        idx = 2;
        break;
    }
    return idx;
}

static inline u32 option_pcust_config_get_bit(PadConfig *cfg, s32 type, u8 item) {
    u32 v;
    u32 idx = option_pcust_get_config_index(type);
    switch (item) {
    case 0: v = cfg[idx].axis_bindings[0]; break;
    case 1: v = cfg[idx].axis_bindings[1]; break;
    case 2: v = cfg[idx].axis_bindings[2]; break;
    case 3: v = cfg[idx].axis_bindings[3]; break;
    case 4: v = cfg[idx].button_bindings[0]; break;
    case 5: v = cfg[idx].button_bindings[1]; break;
    case 6: v = cfg[idx].button_bindings[2]; break;
    case 7: v = cfg[idx].button_bindings[3]; break;
    case 8: v = cfg[idx].button_bindings[4]; break;
    }
    return 31 - PPC_CNTLZW(v);
}

static inline void opt_cfg_set_bit(PadConfig *cfg, s32 type, u8 item, u32 bit) {
    u32 v = 1 << bit;
    u32 idx = option_pcust_get_config_index(type);
    switch (item) {
    case 0: cfg[idx].axis_bindings[0] = v; break;
    case 1: cfg[idx].axis_bindings[1] = v; break;
    case 2: cfg[idx].axis_bindings[2] = v; break;
    case 3: cfg[idx].axis_bindings[3] = v; break;
    case 4: cfg[idx].button_bindings[0] = v; break;
    case 5: cfg[idx].button_bindings[1] = v; break;
    case 6: cfg[idx].button_bindings[2] = v; break;
    case 7: cfg[idx].button_bindings[3] = v; break;
    case 8: cfg[idx].button_bindings[4] = v; break;
    }
}

static inline void option_pcust_move_confirm(void) {
    if ((PAD_BIT(pad_buttons[option_pcust_port].repeat.buttons, PAD_LEFT) ||
            PAD_BIT(pad_buttons[option_pcust_port].repeat.analog, PAD_STICK_LEFT)) &&
        option_pcust_confirm_cursor == 1) {
        option_pcust_confirm_cursor = 0;
        sound_se_play(SE_MENU_MOVE);
    } else if ((PAD_BIT(pad_buttons[option_pcust_port].repeat.buttons, PAD_RIGHT) ||
                   PAD_BIT(pad_buttons[option_pcust_port].repeat.analog, PAD_STICK_RIGHT)) &&
        option_pcust_confirm_cursor == 0) {
        option_pcust_confirm_cursor = 1;
        sound_se_play(SE_MENU_MOVE);
    }
}

/* Runs the button settings screen: chooses a port and an action, and records the buttons pressed for it. */
void option_pcust_main(void) {
    u32 i;
    u8 port;
    u8 old;
    s32 type;
    u32 v;
    u32 bit;
    u32 idx;

    if (option_next_submode != 0) {
        option_change_submode();
        return;
    }
    if (option_pcust_next_state != 0xFF) {
        option_pcust_state = option_pcust_next_state;
        option_pcust_next_state = 0xFF;
    }
    switch (option_pcust_state) {
    case PCUST_PRESS_A:
        if (PAD_BIT(pad_buttons[0].pressed.buttons, PAD_B)) {
            sound_se_play(SE_MENU_CANCEL);
            option_pcust_confirm_cursor = 0;
            option_pcust_state = PCUST_LEAVE;
            return;
        }
        for (i = 0; i < 4; i++) {
            if (PAD_BIT(pad_buttons[i].pressed.buttons, PAD_A)) {
                sound_se_play(SE_MENU_DECIDE);
                port = i;
                option_pcust_row = 0;
                option_pcust_port = i;
                option_pcust_next_state = PCUST_LIST;
                mem_util_copy(option_pcust_configs, pad_configs[port], sizeof(option_pcust_configs));
                option_pcust_wheel_steering_choice = pad_wheel_steering_settings[port];
                return;
            }
        }
        break;
    case PCUST_LEAVE:
        if (option_pcust_changed == 0) {
            option_next_submode = SMD_OPTION_CTRL_MENU;
            fade_begin(SCREEN_FADE_OUT, 15, option_event_manager);
            return;
        }
        option_pcust_confirm_cursor = option_step_selection(option_pcust_confirm_cursor, 0, 1, -1, 1);
        if (PAD_BIT(pad_buttons[0].pressed.buttons, PAD_B)) {
            sound_se_play(SE_MENU_CANCEL);
            option_pcust_next_state = PCUST_PRESS_A;
            return;
        }
        if (!PAD_BIT(pad_buttons[0].pressed.buttons, PAD_A)) {
            return;
        }
        sound_se_play(SE_MENU_DECIDE);
        switch (option_pcust_confirm_cursor) {
        case PCUST_PRESS_A:
            option_needs_save = 1;
            mem_util_copy(memcard_game_data.pad_cfg, pad_configs, sizeof(pad_configs));
            memcpy(memcard_game_data.wheel_steering_settings, pad_wheel_steering_settings, sizeof(pad_wheel_steering_settings));
            break;
        case PCUST_LEAVE:
            option_pcust_changed = 0;
            mem_util_copy(pad_configs, option_pcust_saved_config, sizeof(pad_configs));
            memcpy(pad_wheel_steering_settings, option_pcust_saved_wheel_settings, sizeof(pad_wheel_steering_settings));
            break;
        }
        option_leave_to_ctrl_menu();
        break;
    case PCUST_LIST:
        if (pad_si_types[option_pcust_port] & (SI_ERROR_NO_RESPONSE | SI_ERROR_UNKNOWN)) {
            option_pcust_next_state = PCUST_NO_PAD;
            return;
        }
        old = option_pcust_row;
        option_pcust_row = option_step_selection(old, 0, 10, option_pcust_port, 0);
        if (option_pcust_row == 9 && pad_get_controller_kind(option_pcust_port) == CONTROLLER_PAD) {
            if (old > option_pcust_row) {
                option_pcust_row--;
            } else {
                option_pcust_row++;
            }
        }
        if (PAD_BIT(pad_buttons[option_pcust_port].pressed.buttons, PAD_A)) {
            sound_se_play(SE_MENU_DECIDE);
            if (option_pcust_row == 10) {
                option_pcust_confirm_cursor = 1;
                option_pcust_next_state = PCUST_DEFAULTS;
                return;
            }
            if (option_pcust_row == 9) {
                option_pcust_confirm_cursor = 1 - option_pcust_wheel_steering_choice;
                option_pcust_next_state = PCUST_WHEEL;
                return;
            }
            option_pcust_controller_kind = pad_get_controller_kind(option_pcust_port);
            option_pcust_binding_bit = option_pcust_config_get_bit(option_pcust_configs, option_pcust_controller_kind, option_pcust_row);
            option_pcust_next_state = PCUST_BUTTON;
            return;
        }
        if (PAD_BIT(pad_buttons[option_pcust_port].pressed.buttons, PAD_B)) {
            sound_se_play(SE_MENU_CANCEL);
            if (memcmp(option_pcust_configs, pad_configs[option_pcust_port], sizeof(option_pcust_configs)) == 0 &&
                option_pcust_wheel_steering_choice == pad_wheel_steering_settings[option_pcust_port]) {
                option_pcust_next_state = PCUST_PRESS_A;
                return;
            }
            option_pcust_confirm_cursor = 0;
            option_pcust_next_state = PCUST_ACCEPT;
            return;
        }
        break;
    case PCUST_BUTTON:
        if (pad_si_types[option_pcust_port] & (SI_ERROR_NO_RESPONSE | SI_ERROR_UNKNOWN)) {
            if (option_pcust_row != 10 && option_pcust_row != 9) {
                opt_cfg_set_bit(option_pcust_configs, option_pcust_controller_kind, option_pcust_row, option_pcust_binding_bit);
            }
            option_pcust_next_state = PCUST_NO_PAD;
            return;
        }
        type = pad_get_controller_kind(option_pcust_port);
        bit = option_pcust_config_get_bit(option_pcust_configs, type, option_pcust_row);
        if (PAD_BIT(pad_buttons[option_pcust_port].repeat.buttons, PAD_LEFT) ||
            PAD_BIT(pad_buttons[option_pcust_port].repeat.analog, PAD_STICK_LEFT)) {
            idx = option_pcust_get_config_index(type);
            sound_se_play(SE_MENU_TICK);
            if (option_pcust_row < 4) {
                do {
                    bit = bit == 0 ? 15 : bit - 1;
                } while (!(BIT_TEST(option_pcust_axis_allowed_masks[idx], bit)));
            } else {
                do {
                    bit = bit == 0 ? 31 : bit - 1;
                } while (!(BIT_TEST(option_pcust_button_allowed_masks[idx], bit)));
            }
            opt_cfg_set_bit(option_pcust_configs, type, option_pcust_row, bit);
        } else if (PAD_BIT(pad_buttons[option_pcust_port].repeat.buttons, PAD_RIGHT) ||
            PAD_BIT(pad_buttons[option_pcust_port].repeat.analog, PAD_STICK_RIGHT)) {
            idx = option_pcust_get_config_index(type);
            sound_se_play(SE_MENU_TICK);
            if (option_pcust_row < 4) {
                do {
                    if (bit == 15) {
                        bit = 0;
                    } else {
                        bit++;
                    }
                } while (!(BIT_TEST(option_pcust_axis_allowed_masks[idx], bit)));
            } else {
                do {
                    if (bit == 31) {
                        bit = 0;
                    } else {
                        bit++;
                    }
                } while (!(BIT_TEST(option_pcust_button_allowed_masks[idx], bit)));
            }
            opt_cfg_set_bit(option_pcust_configs, type, option_pcust_row, bit);
        }
        if (PAD_BIT(pad_buttons[option_pcust_port].pressed.buttons, PAD_B)) {
            sound_se_play(SE_MENU_CANCEL);
            opt_cfg_set_bit(option_pcust_configs, type, option_pcust_row, option_pcust_binding_bit);
            option_pcust_next_state = PCUST_LIST;
            return;
        }
        if (PAD_BIT(pad_buttons[option_pcust_port].pressed.buttons, PAD_A)) {
            sound_se_play(SE_MENU_DECIDE);
            option_pcust_next_state = PCUST_LIST;
        }
        break;
    case PCUST_WHEEL:
        if (pad_si_types[option_pcust_port] & (SI_ERROR_NO_RESPONSE | SI_ERROR_UNKNOWN)) {
            option_pcust_next_state = PCUST_NO_PAD;
            return;
        }
        option_pcust_move_confirm();
        if (PAD_BIT(pad_buttons[option_pcust_port].pressed.buttons, PAD_B)) {
            sound_se_play(SE_MENU_CANCEL);
            option_pcust_next_state = PCUST_LIST;
            return;
        }
        if (PAD_BIT(pad_buttons[option_pcust_port].pressed.buttons, PAD_A)) {
            sound_se_play(SE_MENU_DECIDE);
            option_pcust_wheel_steering_choice = 1 - option_pcust_confirm_cursor;
            option_pcust_next_state = PCUST_LIST;
        }
        break;
    case PCUST_DEFAULTS:
        if (pad_si_types[option_pcust_port] & (SI_ERROR_NO_RESPONSE | SI_ERROR_UNKNOWN)) {
            option_pcust_next_state = PCUST_NO_PAD;
            return;
        }
        option_pcust_move_confirm();
        if (PAD_BIT(pad_buttons[option_pcust_port].pressed.buttons, PAD_B)) {
            sound_se_play(SE_MENU_CANCEL);
            option_pcust_next_state = PCUST_LIST;
            return;
        }
        if (PAD_BIT(pad_buttons[option_pcust_port].pressed.buttons, PAD_A)) {
            sound_se_play(SE_MENU_DECIDE);
            if (option_pcust_confirm_cursor == 0) {
                idx = option_pcust_get_config_index(pad_get_controller_kind(option_pcust_port));
                mem_util_copy(&option_pcust_configs[idx], &pad_default_config_block[idx], sizeof(PadConfig));
                if (idx == 1 || idx == 2) {
                    option_pcust_wheel_steering_choice = 1;
                }
            }
            option_pcust_next_state = PCUST_LIST;
        }
        break;
    case PCUST_ACCEPT:
        if (pad_si_types[option_pcust_port] & (SI_ERROR_NO_RESPONSE | SI_ERROR_UNKNOWN)) {
            option_pcust_next_state = PCUST_NO_PAD;
            return;
        }
        option_pcust_confirm_cursor = option_step_selection(option_pcust_confirm_cursor, 0, 1, option_pcust_port, 1);
        if (PAD_BIT(pad_buttons[option_pcust_port].pressed.buttons, PAD_B)) {
            sound_se_play(SE_MENU_CANCEL);
            option_pcust_next_state = PCUST_LIST;
            return;
        }
        if (PAD_BIT(pad_buttons[option_pcust_port].pressed.buttons, PAD_A)) {
            sound_se_play(SE_MENU_DECIDE);
            if (option_pcust_confirm_cursor == 0) {
                port = option_pcust_port;
                mem_util_copy(pad_configs[port], option_pcust_configs, sizeof(option_pcust_configs));
                pad_wheel_steering_settings[port] = option_pcust_wheel_steering_choice;
                option_pcust_changed = 1;
            }
            option_pcust_next_state = PCUST_PRESS_A;
        }
        break;
    case PCUST_NO_PAD:
        v = pad_si_types[option_pcust_port];
        if (v & (SI_ERROR_NO_RESPONSE | SI_ERROR_UNKNOWN)) {
            if (PAD_BIT(pad_any_buttons.pressed.buttons, PAD_A)) {
                sound_se_play(SE_MENU_DECIDE);
                option_pcust_state = PCUST_PRESS_A;
            }
            return;
        }
        if (v == SI_GC_CONTROLLER || v == SI_GC_RECEIVER || v == SI_GC_WAVEBIRD || v == SI_GC_STEERING) {
            sound_se_play(SE_MENU_DECIDE);
            option_pcust_state = PCUST_LIST;
        }
        break;
    }
}

/* Removes the drawing event. */

void option_pcust_exit(void) {
    if (option_disp_event != 0) {
        event_set_manager(option_event_manager);
        event_remove(option_disp_event);
        option_disp_event = 0;
    }
}

/* The controller settings menu: Calibration, Customize, Controller Rumble. */

OptionMenuItem option_ctrl_menu_items[3] = {
#if VERSION == VERSION_PAL
    {SMD_OPTION_CALIB,
        {"Calibration", "Kalibrierung", "Calibrage", "Calibraci\363n", "Calibrazione",
            "\203L\203\203\203\212\203u\203\214\201[\203V\203\207\203\223"}},
    {SMD_OPTION_PCUST, {"Customize", "Extras", "Personnalisation", "Personalizar", "Personalizza", "\203J\203X\203^\203}\203C\203Y"}},
    {SMD_OPTION_RUMBLE,
        {"Controller Rumble", "Controller Rumble", "Fonction Vibration", "Funci\363n de vibraci\363n", "Rumble",
            "\203R\203\223\203g\203\215\201[\203\211\220U\223\256"}},
#elif VERSION == VERSION_JPN
    {SMD_OPTION_CALIB, "\203L\203\203\203\212\203u\203\214\201[\203V\203\207\203\223"},
    {SMD_OPTION_PCUST, "\203J\203X\203^\203}\203C\203Y"},
    {SMD_OPTION_RUMBLE, "\203R\203\223\203g\203\215\201[\203\211\220U\223\256"},
#else
    {SMD_OPTION_CALIB, {"Calibration", "", "", "", "", "\203L\203\203\203\212\203u\203\214\201[\203V\203\207\203\223"}},
    {SMD_OPTION_PCUST, {"Customize", "", "", "", "", "\203J\203X\203^\203}\203C\203Y"}},
    {SMD_OPTION_RUMBLE, {"Controller Rumble", "", "", "", "", "\203R\203\223\203g\203\215\201[\203\211\220U\223\256"}},
#endif
};

void option_ctrl_menu_disp(void *context) {
    font_reset();
    font_set_vertex_callback(sprite_outline_callback);
    font_set_vertex_callback_param(5.0f);
    OPTION_FONT_SHADOW();
    option_draw_title(110.0f, 1.0f, option_captions_controller_settings[main_language]);
    option_draw_menu(option_ctrl_menu_items, 3, &option_ctrl_menu_cursor, 240);
    sels_disp_message_bar(option_captions_choose_up_down[main_language]);
    sels_disp_button_guide(OPTION_GUIDE_A);
}

void option_ctrl_menu_init(void) {
    event_set_manager(option_event_manager);
    option_disp_event = event_set("option_ctrl_menu_disp", option_ctrl_menu_disp, 0, 5);
    option_next_submode = 0;
    fade_begin(SCREEN_FADE_IN, 15, option_event_manager);
}

void option_ctrl_menu_main(void) {
    if (option_next_submode != 0) {
        option_change_submode();
        return;
    }
    option_ctrl_menu_cursor = option_step_selection(option_ctrl_menu_cursor, 0, 2, -1, 0);
    if ((pad_buttons[0].pressed.buttons >> PAD_B) & 1) {
        sound_se_play(SE_MENU_CANCEL);
        option_next_submode = SMD_OPTION_MENU;
    } else if ((pad_buttons[0].pressed.buttons >> PAD_A) & 1) {
        sound_se_play(SE_MENU_DECIDE);
        option_next_submode = option_ctrl_menu_items[option_ctrl_menu_cursor].id;
    } else {
        return;
    }
    fade_begin(SCREEN_FADE_OUT, 15, option_event_manager);
}

// Removes the drawing event.

void option_ctrl_menu_exit(void) {
    if (option_disp_event != 0) {
        event_set_manager(option_event_manager);
        event_remove(option_disp_event);
        option_disp_event = 0;
    }
}

/* The memory card menu: Manage All Forms of Game Data, Manage Game Data. */

OptionMenuItem option_card_menu_items[2] = {
#if VERSION == VERSION_PAL
    {SMD_OPTION_CARD_MANAGE,
        {"Manage All Forms of Game Data", "Alle Spiel-Daten verwalten", "G\351rer toutes les donn\351es de jeu",
            "Reorganizar todo tipo de datos", "Organizza tutti i tipi di dati di gioco",
            "\212e\216\355\203Z\201[\203u\203f\201[\203^\212\307\227\235"}},
    {SMD_OPTION_CARD_GDATA,
        {"Manage Game Data", "Spielstand-Daten verwalten", "Charger/Sauver les donn\351es de jeu",
            "Cargar/guardar datos del juego", "Salva/Carica dati di gioco", "\203Q\201[\203\200\203f\201[\203^\212\307\227\235"}},
#elif VERSION == VERSION_JPN
    {SMD_OPTION_CARD_MANAGE, "\212e\216\355\203Z\201[\203u\203f\201[\203^\212\307\227\235"},
    {SMD_OPTION_CARD_GDATA, "\203Q\201[\203\200\203f\201[\203^\212\307\227\235"},
#else
    {SMD_OPTION_CARD_MANAGE,
        {"Manage All Forms of Game Data", "", "", "", "", "\212e\216\355\203Z\201[\203u\203f\201[\203^\212\307\227\235"}},
    {SMD_OPTION_CARD_GDATA, {"Manage Game Data", "", "", "", "", "\203Q\201[\203\200\203f\201[\203^\212\307\227\235"}},
#endif
};

void option_card_menu_disp(void *context) {
    font_reset();
    font_set_vertex_callback(sprite_outline_callback);
    font_set_vertex_callback_param(5.0f);
    OPTION_FONT_SHADOW();
    option_draw_title(110.0f, VERSION_SELECT(1.0f, 0.9f, 1.0f), option_captions_manage_memory_card[main_language]);
    option_draw_menu(option_card_menu_items, 2, &option_card_menu_cursor, 240);
    sels_disp_message_bar(option_captions_choose_up_down[main_language]);
    sels_disp_button_guide(OPTION_GUIDE_A);
}

void option_card_menu_init(void) {
    event_set_manager(option_event_manager);
    option_disp_event = event_set("option_card_menu_disp", option_card_menu_disp, 0, 5);
    option_next_submode = 0;
    fade_begin(SCREEN_FADE_IN, 15, option_event_manager);
}

void option_card_menu_main(void) {

    if (option_next_submode != 0) {
        option_change_submode();
    } else {
        option_card_menu_cursor = option_step_selection(option_card_menu_cursor, 0, 1, -1, 0);
        if (PAD_BIT(pad_buttons[0].pressed.buttons, PAD_B)) {
            sound_se_play(SE_MENU_CANCEL);
            option_next_submode = SMD_OPTION_MENU;
        } else if (PAD_BIT(pad_buttons[0].pressed.buttons, PAD_A)) {
            sound_se_play(SE_MENU_DECIDE);
            option_next_submode = option_card_menu_items[option_card_menu_cursor].id;
        } else {
            return;
        }
        fade_begin(SCREEN_FADE_OUT, 15, option_event_manager);
    }
}

/* Removes the drawing event. */

void option_card_menu_exit(void) {
    if (option_disp_event != 0) {
        event_set_manager(option_event_manager);
        event_remove(option_disp_event);
        option_disp_event = 0;
    }
}

u8 option_wide_drawn_cursor = 0xFFU;

s16 option_wide_drawn_submode = -1;

void option_wide_disp(void *context) {
    char *guide;
    u32 flags;
    f32 width;
    f32 span;
    f32 normal_width;
    f32 choice_width;
    f32 height;

    font_reset();
    font_set_vertex_callback(sprite_outline_callback);
    font_set_vertex_callback_param(5.0f);
    OPTION_FONT_SHADOW();
    option_draw_title(110.0f, 1.0f, option_captions_screen_settings[main_language]);
    guide = option_captions_choose_up_down[main_language];
    if (option_wide_confirms != 0) {
        option_draw_confirm(option_wide_confirm_cursor, option_captions_save_changes[main_language]);
        flags = OPTION_GUIDE_AB;
    } else {
        font_reset();
        font_set_align(TEXT_CENTER | TEXT_MIDDLE);
        font_set_z(0.05f);
        font_set_vertex_callback(sprite_outline_callback);
        font_set_vertex_callback_param(5.0f);
#if VERSION == VERSION_PAL
        if (main_language == LANGUAGE_GERMAN) {
            font_set_scale(0.75f, 0.75f);
        }
#endif
        OPTION_FONT_SHADOW();
        font_set_pos(320.0f, 216.0f);
        font_printf(option_str_format_s, option_captions_choose_mode[main_language]);
#if VERSION == VERSION_PAL
        if (main_language == LANGUAGE_GERMAN) {
            font_set_scale(0.8f, 0.8f);
        } else if (main_language == LANGUAGE_SPANISH) {
            font_set_scale(0.8f, 0.8f);
        }
#endif
        width = font_get_width(option_captions_choose_mode[main_language]);
        normal_width = font_get_width(option_captions_normal_tv[main_language]);
        choice_width = font_get_width(option_captions_wide_screen[main_language]);
        if (normal_width > choice_width) {
            choice_width = normal_width;
        }
        span = 90.0 + choice_width;
        font_set_pos(320.0 - 0.5 * span, 264.0f);
        font_printf(option_str_format_s, option_captions_normal_tv[main_language]);
        font_set_pos(320.0 + 0.5 * span, 264.0f);
        font_printf(option_str_format_s, option_captions_wide_screen[main_language]);
        if (span + choice_width > width) {
            width = span + choice_width;
        }
        if (option_wide_drawn_cursor != option_wide_mode_cursor || option_wide_drawn_submode != mode_current_submode) {
            option_blink_timer = 0;
            option_wide_drawn_cursor = option_wide_mode_cursor;
            option_wide_drawn_submode = mode_current_submode;
        }
        option_draw_cursor(320.0 + span * (option_wide_mode_cursor == 0 ? -0.5 : 0.5), 264.0f, 0.060000002f, choice_width, 0.0f, 1.0f);
        height = 72.0f;
        sprite_draw_window(0, 320.0f, 240.0f, 96.0 + width, 48.0 + height, 0.07f);
        flags = OPTION_GUIDE_A;
    }
    sels_disp_message_bar(guide);
    sels_disp_button_guide(flags);
}

void option_wide_init(void) {
    option_wide_applied_mode = memcard_game_data.screen_mode;
    option_wide_mode_cursor = memcard_game_data.screen_mode;
    event_set_manager(option_event_manager);
    option_disp_event = event_set("option_wide_disp", option_wide_disp, 0, 5);
    option_wide_confirms = 0;
    option_next_submode = 0;
    fade_begin(SCREEN_FADE_IN, 15, option_event_manager);
}

void option_wide_main(void) {
    if (option_next_submode != 0) {
        option_change_submode();
    } else if (option_wide_confirms != 0) {
        option_wide_confirm_cursor = option_step_selection(option_wide_confirm_cursor, 0, 1, -1, 1);
        if (PAD_BIT(pad_buttons[0].pressed.buttons, PAD_B)) {
            sound_se_play(SE_MENU_CANCEL);
            option_wide_confirms = 0;
        } else if (PAD_BIT(pad_buttons[0].pressed.buttons, PAD_A)) {
            sound_se_play(SE_MENU_DECIDE);
            if (option_wide_confirm_cursor == 0) {
                memcard_game_data.screen_mode = option_wide_applied_mode;
                option_needs_save = 1;
            } else if (memcard_game_data.screen_mode != option_wide_applied_mode) {
                screen_set_mode(memcard_game_data.screen_mode);
            }
            if (option_needs_save != 0) {
                option_after_save_submode = SMD_OPTION_MENU;
                option_next_submode = SMD_OPTION_SAVE_WAIT;
            } else {
                option_next_submode = SMD_OPTION_MENU;
                fade_begin(SCREEN_FADE_OUT, 0xF, option_event_manager);
            }
        }
    } else {
        if ((PAD_BIT(pad_buttons[0].repeat.buttons, PAD_LEFT) || PAD_BIT(pad_buttons[0].repeat.analog, PAD_STICK_LEFT)) &&
            option_wide_mode_cursor == 1) {
            option_wide_mode_cursor = 0;
            sound_se_play(SE_MENU_MOVE);
        } else if ((PAD_BIT(pad_buttons[0].repeat.buttons, PAD_RIGHT) ||
                       PAD_BIT(pad_buttons[0].repeat.analog, PAD_STICK_RIGHT)) &&
            option_wide_mode_cursor == 0) {
            option_wide_mode_cursor = 1;
            sound_se_play(SE_MENU_MOVE);
        }
        if (PAD_BIT(pad_buttons[0].pressed.buttons, PAD_A) && option_wide_mode_cursor != option_wide_applied_mode) {
            sound_se_play(SE_MENU_DECIDE);
            screen_set_mode(option_wide_mode_cursor);
            option_wide_applied_mode = option_wide_mode_cursor;
        }
        if (PAD_BIT(pad_buttons[0].pressed.buttons, PAD_B)) {
            sound_se_play(SE_MENU_CANCEL);
            if (option_wide_applied_mode != memcard_game_data.screen_mode) {
                option_wide_confirms = 1;
                option_wide_confirm_cursor = 0;
            } else {
                option_next_submode = SMD_OPTION_MENU;
                fade_begin(SCREEN_FADE_OUT, 0xF, option_event_manager);
            }
        }
    }
}

/* Removes the drawing event. */

void option_wide_exit(void) {
    if (option_disp_event != 0) {
        event_set_manager(option_event_manager);
        event_remove(option_disp_event);
        option_disp_event = 0;
    }
}

void option_card_manage_init(void) {
    option_card_files_init();
    option_next_submode = 0;
    event_set_manager(option_event_manager);
    option_disp_event = event_set("OptionGhostDisp", OptionGhostDisp, 0, 5);
    fade_begin(SCREEN_FADE_IN, 15, option_event_manager);
}

/* Runs the file menu; a result other than 0 is the next submode. */

void option_card_manage_main(void) {
    u16 value;

    if (option_next_submode != 0) {
        if (fade_is_active() == 0) {
            mode_set_draw_before_exit(1);
            value = option_next_submode;
            mode_next_submode = value;
            option_next_submode = 0;
        }
    } else {
        value = option_card_files_update();
        option_next_submode = value;
        if (value != 0) {
            fade_begin(SCREEN_FADE_OUT, 15, option_event_manager);
        }
    }
}

// Runs option_card_files_exit, then removes the drawing event.

void option_card_manage_exit(void) {
    option_card_files_exit();

    if (option_disp_event != 0) {
        event_set_manager(option_event_manager);
        event_remove(option_disp_event);
        option_disp_event = 0;
    }
}

/* Draws the heading of a memory-card prompt. */
static void option_draw_card_heading(char *text, f32 y) {
    font_set_furigana_markup(1);
    font_set_furigana_offset_y(1.5f);
    font_reset();
    font_set_scale(0.75f, 0.75f);
    font_set_z(0.009999998f);
    font_set_align(TEXT_CENTER | TEXT_MIDDLE);
    font_set_pos(320.0f, y);
    font_set_spacing(-1.0f, 8.0f);
    OPTION_FONT_SHADOW();
    font_print(text);
    font_set_furigana_markup(0);
    font_set_furigana_offset_y(0.0f);
}

/* Draws the yes / no choice of a memory-card prompt. *no selects "no". */
static void option_draw_yes_no(u8 *no) {
    static const GXColor from = {0xA0, 0x50, 0x50, 0x00};
    static const GXColor to = {0xA0, 0xA0, 0xA0, 0x00};
    GXColor color;

    color = color_pulse(from, to, 1.0f);
    font_reset();
    font_set_scale(0.75f, 0.75f);
    font_set_z(0.009999998f);
    font_set_align(TEXT_CENTER | TEXT_MIDDLE);
    font_set_pos(288.0f, 320.0f);
    font_set_align(TEXT_RIGHT | TEXT_MIDDLE);
    if (*no == 0) {
        static const GXColor white = {0xFF, 0xFF, 0xFF, 0x00};
        font_begin_highlight_bounds();
        font_set_color(white);
        font_printf(option_str_format_s, option_text_yes[main_language]);
        font_draw_highlight(color, 0.009999998f, 10.0f);
    } else {
        static const GXColor grey = {0x70, 0x70, 0x70, 0x00};
        static const GXColor black = {0x00, 0x00, 0x00, 0x00};
        font_set_color(grey);
        font_set_add_color(black);
        font_printf(option_str_format_s, option_text_yes[main_language]);
    }
    font_set_pos(352.0f, 320.0f);
    font_set_align(TEXT_LEFT | TEXT_MIDDLE);
    if (*no == 0) {
        static const GXColor grey = {0x70, 0x70, 0x70, 0x00};
        static const GXColor black = {0x00, 0x00, 0x00, 0x00};
        font_set_color(grey);
        font_set_add_color(black);
        font_printf(option_str_format_s, option_captions_no[main_language]);
    } else {
        static const GXColor white = {0xFF, 0xFF, 0xFF, 0x00};
        font_begin_highlight_bounds();
        font_set_color(white);
        font_printf(option_str_format_s, option_captions_no[main_language]);
        font_draw_highlight(color, 0.009999998f, 10.0f);
    }
}

/* Restarts the cursor blink when the card-screen selection changes. */
static void option_card_restart_cursor_blink(u8 *index) {
    if (option_card_blink_previous_index != *index) {
        option_card_blink_previous_index = *index;
        option_blink_timer = 0;
    }
}

/* Draws the game data screen: title, instructions, the selection cursor. */

void option_card_gdata_disp(void *context) {
    GXColor color = {0xFF, 0xFF, 0xFF, 0xFF};
    char *message = option_captions_please_wait[main_language];
    u32 flags = 0;

    if (option_next_submode == 0 && memcard_get_busy_slots() == 0) {
        if (option_card_gdata_step == GDATA_STEP_NAME_ENTRY) {
            return;
        }
        if (option_card_gdata_step != GDATA_STEP_SAVE) {
            font_reset();
            font_set_align(TEXT_CENTER | TEXT_MIDDLE);
            font_set_vertex_callback(sprite_outline_callback);
            font_set_vertex_callback_param(5.0f);
            OPTION_FONT_SHADOW();
#if VERSION == VERSION_PAL
            font_set_scale(0.75f, 0.75f);
#endif
            font_begin_text_bounds();
            font_set_pos(320.0f, 110.0f);
            font_print(option_captions_game_data_controls[main_language]);
            {
                GXColor shadow = {0xFF, 0xFF, 0xFF, 0xFF};
                font_draw_window(shadow, 40.0f);
            }
            if (option_card_gdata_step == GDATA_STEP_MENU) {
#if VERSION == VERSION_PAL
                if (main_language == LANGUAGE_FRENCH || main_language == LANGUAGE_SPANISH) {
                    font_set_scale(0.75f, 0.75f);
                } else {
                    font_set_scale(0.8f, 0.8f);
                }
#endif
                font_set_pos(320.0f, 220.0f);
                font_print(option_captions_load_game_data[main_language]);
                font_set_pos(320.0f, 260.0f);
                font_print(option_captions_save_game_data[main_language]);
                sprite_draw_window(&color, 320.0f, 240.0f, 350.0f, 100.0f, 0.1f);
                option_card_restart_cursor_blink(&option_card_gdata_cursor);
                option_draw_cursor(320.0f, option_card_gdata_cursor * 40 + 220, 0.09f, 254.0f, 0.0f, 1.0f);
                message = option_captions_choose_up_down[main_language];
                flags = OPTION_GUIDE_A;
            }
        }
    }
    sels_disp_message_bar(message);
    sels_disp_button_guide(flags);
}

void option_card_gdata_init(void) {
    option_card_gdata_cursor = 0;
    option_card_gdata_step = GDATA_STEP_MENU;
    event_set_manager(option_event_manager);
    option_disp_event = event_set("option_card_gdata_disp", option_card_gdata_disp, 0, 5);
    option_next_submode = 0;
    fade_begin(SCREEN_FADE_IN, 15, option_event_manager);
}

/* Reads the yes / no choice of a memory-card prompt from the first pad. */
static void option_card_yes_no_input(u8 *no) {
    if ((pad_buttons[0].repeat.buttons & (1 << PAD_LEFT)) || (pad_buttons[0].repeat.analog & (1 << PAD_STICK_LEFT))) {
        *no = 0;
        sound_se_play(SE_DIALOG_MOVE);
    }
    if (((pad_buttons[0].repeat.buttons >> PAD_RIGHT) & 1) || ((pad_buttons[0].repeat.analog >> PAD_STICK_RIGHT) & 1)) {
        *no = 1;
        sound_se_play(SE_DIALOG_MOVE);
    }
    if ((pad_buttons[0].pressed.buttons >> PAD_B) & 1) {
        *no = 1;
        sound_se_play(SE_DIALOG_MOVE);
    }
}

/* Loads or saves the game data on the memory card. */
void option_card_gdata_main(void) {
    MemcardRequest request;
    char comment[0x20];
    s64 card;

    if (memcard_get_busy_slots() != 0) {
        return;
    }
    if (option_next_submode != 0) {
        option_change_submode();
        return;
    }
    switch (option_card_gdata_step) {
    case GDATA_STEP_MENU:
        option_card_gdata_cursor = option_step_selection(option_card_gdata_cursor, 0, 1, -1, 0);
        if ((pad_buttons[0].pressed.buttons >> PAD_A) & 1) {
            sound_se_play(SE_MENU_DECIDE);
            option_card_gdata_step = GDATA_STEP_START;
        } else {
            if ((pad_buttons[0].pressed.buttons >> PAD_B) & 1) {
                sound_se_play(SE_MENU_CANCEL);
                option_card_gdata_step = GDATA_STEP_LEAVE;
            }
            break;
        }
    case GDATA_STEP_START:
        if (memcard_is_card_inserted(0) == 0) {
            option_card_gdata_message_timer = 0x3C;
            option_card_gdata_step = GDATA_STEP_NO_CARD;
            break;
        }
        if (option_card_gdata_cursor == 0) {
            mem_util_set(&request, 0, sizeof(request));
            request.file_type = MEMCARD_FILE_GAME;
            request.flags = 0;
            request.buffer = &memcard_game_data;
            memcard_start_request(CARD_MODE_LOAD, CARD_SLOT_A, &request);
            option_card_gdata_step = GDATA_STEP_LOADING;
        } else if (option_card_gdata_cursor == 1) {
            if ((option_card_gdata_mount_result = memcard_mount_and_check(0)) != 0) {
                option_card_gdata_new_file = 1;
                option_card_gdata_message_timer = 0x3C;
                option_card_gdata_step = GDATA_STEP_NEW_FILE;
            } else if (memcard_find_existing_files(0) & 2) {
                option_card_gdata_new_file = 0;
                option_card_gdata_step = GDATA_STEP_SAVE;
            } else {
                option_card_gdata_new_file = 1;
                option_card_gdata_message_timer = 0x3C;
                option_card_gdata_step = GDATA_STEP_NEW_FILE;
            }
            memcard_unmount(0);
        }
        break;
    case GDATA_STEP_LOADING:
        if (memcard_get_result() == 0) {
            memcard_apply_game_data();
            option_card_gdata_step = GDATA_STEP_LEAVE;
        } else {
            option_card_gdata_step = GDATA_STEP_MENU;
        }
        break;
    case GDATA_STEP_NAME_ENTRY:
        if (memcard_is_card_inserted(0) == 0) {
            option_name_entry_exit();
            option_card_gdata_message_timer = 0x78;
            option_card_gdata_step = GDATA_STEP_NO_CARD;
            break;
        }
        if (option_name_entry_update() != 0) {
            option_card_yes_no_input(&option_yes_no_cursor);
            if (((pad_buttons[0].pressed.buttons >> PAD_A) & 1) || ((pad_buttons[0].pressed.buttons >> PAD_B) & 1)) {
                if (option_yes_no_cursor == 0) {
                    sound_se_play(SE_DIALOG_DECIDE);
                    option_name_entry_get_name(option_entered_name);
                    option_name_entry_exit();
                    option_card_gdata_step = GDATA_STEP_SAVE;
                } else {
                    option_name_entry_resume();
                }
            }
            sprite_draw_buffer();
            font_begin_text_bounds();
            option_draw_card_heading(option_captions_register_name[main_language], 220.0f);
            option_draw_yes_no(&option_yes_no_cursor);
            {
                GXColor white = {0xFF, 0xFF, 0xFF, 0xFF};
                font_draw_window_at_z(white, 0.020000003f, 40.0f);
            }
        }
        break;
    case GDATA_STEP_SAVE:
        option_saved_game_progress = game_progress;
        sync_game_progress_save();
        mem_util_set(&request, 0, sizeof(request));
        mem_util_set(comment, 0, 0x20);
        request.file_type = MEMCARD_FILE_GAME;
        request.comment = comment;
        request.buffer = &memcard_game_data;
        if (option_card_gdata_new_file != 0) {
            if (memcard_get_game_card_serial(&card) != 0) {
                game_progress_init();
                sync_game_progress_save();
            }
            option_name_to_half_width(option_entered_name);
            memcard_make_file_comment(1, comment);
            comment[8] = ' ';
            comment[9] = 0;
            strcat(comment, (char *)option_entered_name);
            strcpy(memcard_game_data.name, (char *)option_entered_name);
            memcard_set_game_comment(comment);
            memcard_race_settings->timestamp = memcard_make_timestamp();
            request.flags = CARD_BECOMES_GAME_CARD;
        } else {
            memcard_make_file_comment(1, comment);
            request.flags = 0;
        }
        memcard_start_request(CARD_MODE_SAVE, CARD_SLOT_A, &request);
        option_card_gdata_step = GDATA_STEP_SAVING;
        break;
    case GDATA_STEP_SAVING:
        if (memcard_get_result() == 0) {
            memcard_apply_game_data();
            option_card_gdata_step = GDATA_STEP_LEAVE;
        } else {
            option_card_gdata_step = GDATA_STEP_MENU;
            game_progress = option_saved_game_progress;
        }
        break;
    case GDATA_STEP_START_NAME_ENTRY:
        option_name_entry_init(option_main_event_manager, option_event_manager, race_select.port);
        option_card_gdata_step = GDATA_STEP_NAME_ENTRY;
        break;
    case GDATA_STEP_CARD_ERROR:
        memcard_draw_error(0, 0, 1, option_card_gdata_mount_result);
        if (option_card_gdata_message_timer-- < 0) {
            option_card_gdata_step = GDATA_STEP_MENU;
        }
        break;
    case GDATA_STEP_NEW_FILE:
        font_reset();
        if (option_card_gdata_new_file != 0 && memcard_get_game_card_serial(&card) != 0) {
            option_card_yes_no_input(&option_yes_no_cursor);
            if (((pad_buttons[0].pressed.buttons >> PAD_A) & 1) || ((pad_buttons[0].pressed.buttons >> PAD_B) & 1)) {
                if (option_yes_no_cursor == 0) {
                    sound_se_play(SE_DIALOG_DECIDE);
                    option_yes_no_cursor = 1;
                    option_card_gdata_step = GDATA_STEP_START_NAME_ENTRY;
                } else {
                    option_card_gdata_step = GDATA_STEP_MENU;
                }
            }
            font_begin_text_bounds();
            option_draw_card_heading(option_captions_game_data_overwrite[main_language], 220.0f);
            option_draw_yes_no(&option_yes_no_cursor);
            {
                GXColor white = {0xFF, 0xFF, 0xFF, 0xFF};
                font_draw_window_at_z(white, 0.020000003f, 40.0f);
            }
            break;
        }
        OPTION_FONT_SHADOW();
        sprite_draw_text_in_window(NULL, 320.0f, 240.0f, 0.1f, 40.0f, 0.9f, option_captions_saving_new_data[main_language]);
        if (option_card_gdata_message_timer-- < 0) {
            option_yes_no_cursor = 1;
            option_card_gdata_step = GDATA_STEP_START_NAME_ENTRY;
        }
        break;
    case GDATA_STEP_NO_CARD:
        font_reset();
        OPTION_FONT_SHADOW();
        sprite_draw_text_in_window(NULL, 320.0f, 240.0f, 0.1f, 40.0f, 0.9f, option_captions_no_card_slot_a[main_language]);
        if (option_card_gdata_message_timer-- < 0) {
            option_card_gdata_step = GDATA_STEP_MENU;
        }
        break;
    }
    if (option_card_gdata_step == GDATA_STEP_LEAVE) {
        option_next_submode = SMD_OPTION_CARD_MENU;
        fade_begin(SCREEN_FADE_OUT, 15, option_event_manager);
    }
}

// Removes the drawing event.

void option_card_gdata_exit(void) {
    if (option_disp_event != 0) {
        event_set_manager(option_event_manager);
        event_remove(option_disp_event);
        option_disp_event = 0;
    }
}

/* Shows the "saving" message while the option data is written to the memory card. */
void option_save_wait_disp(void *context) {
    if (option_save_wait_shows_message != 0) {
        sels_disp_message_bar(option_captions_please_wait[main_language]);
        sels_disp_button_guide(0);
    }
}

/* Opens the save screen and checks whether the memory card can take the option data. */
void option_save_wait_init(void) {
    event_set_manager(option_event_manager);
    option_disp_event = event_set("option_save_wait_disp", option_save_wait_disp, 0, 5);
    option_save_wait_shows_message = 1;
    option_save_wait_start_name_entry = 0;
    option_save_wait_overwrite_prompt = 0;
    option_save_wait_asks_name = 0;
    option_entered_name[0] = 0;
    option_save_wait_new_data_frames = 0;
    if (memcard_is_card_inserted(0) != 0) {
        if (memcard_mount_and_check(0) == 0 && (memcard_find_existing_files(0) & 2) == 0) {
            option_save_wait_asks_name = 1;
            option_save_wait_new_data_frames = 120;
            option_save_wait_start_name_entry = 1;
            option_yes_no_cursor = 1;
            option_save_wait_overwrite_prompt = 1;
        }
        memcard_unmount(0);
        option_save_wait_request_save = 1;
        option_save_wait_check_result = 1;
        option_save_wait_no_card_frames = 0;
    } else {
        option_save_wait_request_save = 0;
        option_save_wait_check_result = 0;
        option_save_wait_no_card_frames = 120;
    }
}

/* Runs the save-wait screen: asks to overwrite or create the save file, then writes the option data. */
void option_save_wait_main(void) {
    MemcardRequest request;
    char comment[0x20];
    s64 card;

    option_save_wait_shows_message = 1;
    if (option_save_wait_no_card_frames != 0) {
        font_begin_text_bounds();
        option_draw_card_heading(option_captions_cannot_save_no_card[main_language], 220.0f);
        {
            GXColor white = {0xFF, 0xFF, 0xFF, 0xFF};
            font_draw_window_at_z(white, 0.020000003f, 40.0f);
        }
        option_save_wait_no_card_frames--;
        return;
    }
    if (option_next_submode != 0) {
        option_change_submode();
        return;
    }
    if (option_save_wait_asks_name != 0) {
        if (memcard_get_game_card_serial(&card) != 0) {
            if (option_save_wait_overwrite_prompt != 0) {
                option_card_yes_no_input(&option_yes_no_cursor);
                if (((pad_buttons[0].pressed.buttons >> PAD_A) & 1) || ((pad_buttons[0].pressed.buttons >> PAD_B) & 1)) {
                    if (option_yes_no_cursor == 0) {
                        sound_se_play(SE_DIALOG_DECIDE);
                    } else {
                        option_save_wait_asks_name = 0;
                        option_save_wait_request_save = 0;
                        option_entered_name[0] = 0;
                        option_save_wait_start_name_entry = 0;
                    }
                    option_save_wait_overwrite_prompt = 0;
                }
                font_begin_text_bounds();
                option_draw_card_heading(option_captions_game_data_overwrite[main_language], 220.0f);
                option_draw_yes_no(&option_yes_no_cursor);
                {
                    GXColor white = {0xFF, 0xFF, 0xFF, 0xFF};
                    font_draw_window_at_z(white, 0.020000003f, 40.0f);
                }
                return;
            }
        } else if (option_save_wait_new_data_frames != 0) {
            font_begin_text_bounds();
            option_draw_card_heading(option_captions_saving_new_data[main_language], 220.0f);
            {
                GXColor white = {0xFF, 0xFF, 0xFF, 0xFF};
                font_draw_window_at_z(white, 0.020000003f, 40.0f);
            }
            option_save_wait_new_data_frames--;
            return;
        }
    }
    if (option_save_wait_start_name_entry != 0) {
        option_save_wait_start_name_entry = 0;
        option_name_entry_init(option_main_event_manager, option_event_manager, race_select.port);
    }
    if (option_save_wait_asks_name != 0) {
        if (memcard_is_card_inserted(0) == 0) {
            option_name_entry_exit();
            option_needs_save = 0;
            option_next_submode = option_after_save_submode;
            option_entered_name[0] = 0;
            option_save_wait_request_save = 0;
            fade_begin(SCREEN_FADE_OUT, 15, option_event_manager);
            return;
        }
        if (option_name_entry_update() != 0) {
            option_card_yes_no_input(&option_yes_no_cursor);
            if (((pad_buttons[0].pressed.buttons >> PAD_A) & 1) || ((pad_buttons[0].pressed.buttons >> PAD_B) & 1)) {
                if (option_yes_no_cursor == 0) {
                    sound_se_play(SE_DIALOG_DECIDE);
                    option_name_entry_get_name(option_entered_name);
                    option_name_entry_exit();
                    option_save_wait_asks_name = 0;
                } else {
                    option_name_entry_resume();
                }
            }
            sprite_draw_buffer();
            font_begin_text_bounds();
            option_draw_card_heading(option_captions_register_name[main_language], 220.0f);
            option_draw_yes_no(&option_yes_no_cursor);
            {
                GXColor white = {0xFF, 0xFF, 0xFF, 0xFF};
                font_draw_window_at_z(white, 0.020000003f, 40.0f);
            }
        }
        option_save_wait_shows_message = 0;
        return;
    }
    if (option_save_wait_request_save != 0) {
        option_saved_game_progress = game_progress;
        sync_game_progress_save();
        mem_util_set(&request, 0, sizeof(request));
        mem_util_set(comment, 0, 0x20);
        request.file_type = MEMCARD_FILE_GAME;
        request.comment = comment;
        request.buffer = &memcard_game_data;
        if (option_entered_name[0] != 0) {
            if (memcard_get_game_card_serial(&card) != 0) {
                game_progress_init();
                sync_game_progress_save();
            }
            option_name_to_half_width(option_entered_name);
            memcard_make_file_comment(1, comment);
            comment[8] = ' ';
            comment[9] = 0;
            strcat(comment, (char *)option_entered_name);
            strcpy(memcard_game_data.name, (char *)option_entered_name);
            memcard_set_game_comment(comment);
            memcard_race_settings->timestamp = memcard_make_timestamp();
            request.flags = CARD_BECOMES_GAME_CARD;
        } else {
            memcard_make_file_comment(1, comment);
            request.flags = CARD_OVERWRITE;
        }
        memcard_start_request(CARD_MODE_SAVE, CARD_SLOT_A, &request);
        option_save_wait_request_save = 0;
        option_next_submode = 0;
        return;
    }
    if (memcard_get_busy_slots() == 0) {
        if (option_save_wait_check_result != 0 && memcard_has_succeeded() == 0) {
            game_progress = option_saved_game_progress;
        }
        option_needs_save = 0;
        option_next_submode = option_after_save_submode;
        fade_begin(SCREEN_FADE_OUT, 15, option_event_manager);
    }
}

// Removes the drawing event.

void option_save_wait_exit(void) {
    if (option_disp_event != 0) {
        event_set_manager(option_event_manager);
        event_remove(option_disp_event);
        option_disp_event = 0;
    }
}

/* A one-byte character, not the first byte of a two-byte one. The PAL font has accented letters above 0xA0. */
#if VERSION == VERSION_PAL
#define OPTION_IS_ONE_BYTE(c) ((c) < 0x80 || (u8)(c) >= 0xA0)
#else
#define OPTION_IS_ONE_BYTE(c) ((c) < 0x80)
#endif

void option_name_to_half_width(u8 *name) {
    u8 name_copy[32];
    u8 *cursor;
    u8 *out;

    if (main_language != LANGUAGE_JAPANESE) {
        strcpy((char *)name_copy, (char *)name);
        cursor = name_copy;
        out = name;
        while (*cursor != 0) {
            u32 first_byte = *cursor;
            if (OPTION_IS_ONE_BYTE(first_byte)) {
                *out = *cursor;
                cursor++;
                out++;
            } else {
                u8 *half_width = option_find_half_width_char(cursor);
                if (half_width != 0) {
                    *out = *half_width;
                    out++;
                }
                cursor += 2;
            }
        }
        *out = 0;
    }
}

/* Maps a two-byte (SJIS) character to its one-byte equivalent. */
u8 *option_find_half_width_char(u8 *wide) {
#if VERSION == VERSION_PAL
    static u8 wide_upper_en[] =
        "\202\140\202\141\202\142\202\143\202\144\202\145\202\146\202\147\202\150\202\151\202\152\202\153\202\154\202\155\202\156\202\157\202\160\202\161\202\162\202\163\202\164\202\165\202\166\202\167\202\170\202\171\201\347\201\350";
    static u8 wide_lower_en[] =
        "\202\201\202\202\202\203\202\204\202\205\202\206\202\207\202\210\202\211\202\212\202\213\202\214\202\215\202\216\202\217\202\220\202\221\202\222\202\223\202\224\202\225\202\226\202\227\202\230\202\231\202\232\201\347\201\350";
    static u8 narrow_upper_en[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    static u8 narrow_lower_en[] = "abcdefghijklmnopqrstuvwxyz";
    static u8 wide_upper_de[] =
        "\202\140\202\141\202\142\202\143\202\144\202\145\202\146\202\147\202\150\202\151\202\152\202\153\202\154\202\155\202\156\202\157\202\160\202\161\202\162\202\163\202\164\202\165\202\166\202\167\202\170\202\171\206\304\206\326\206\334\201\347\201\350";
    static u8 wide_lower_de[] =
        "\202\201\202\202\202\203\202\204\202\205\202\206\202\207\202\210\202\211\202\212\202\213\202\214\202\215\202\216\202\217\202\220\202\221\202\222\202\223\202\224\202\225\202\226\202\227\202\230\202\231\202\232\206\337\206\344\206\366\206\374\201\347\201\350";
    static u8 narrow_upper_de[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ\304\326\334";
    static u8 narrow_lower_de[] = "abcdefghijklmnopqrstuvwxyz\337\344\366\374";
    static u8 wide_upper_fr[] =
        "\202\140\202\141\202\142\202\143\202\144\202\145\202\146\202\147\202\150\202\151\202\152\202\153\202\154\202\155\202\156\202\157\202\160\202\161\202\162\202\163\202\164\202\165\202\166\202\167\202\170\202\171\206\302\206\300\206\304\206\307\206\311\206\310\206\312\206\313\206\316\206\317\206\324\206\275\206\326\206\331\206\333\206\334\201\347\201\350";
    static u8 wide_lower_fr[] =
        "\202\201\202\202\202\203\202\204\202\205\202\206\202\207\202\210\202\211\202\212\202\213\202\214\202\215\202\216\202\217\202\220\202\221\202\222\202\223\202\224\202\225\202\226\202\227\202\230\202\231\202\232\206\342\206\340\206\344\206\347\206\351\206\350\206\352\206\353\206\356\206\357\206\364\206\276\206\366\206\371\206\373\206\374\201\347\201\350";
    static u8 narrow_upper_fr[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ\302\300\304\307\311\310\312\313\316\317\324\275\326\331\333\334";
    static u8 narrow_lower_fr[] = "abcdefghijklmnopqrstuvwxyz\342\340\344\347\351\350\352\353\356\357\364\276\366\371\373\374";
    static u8 wide_upper_es[] =
        "\202\140\202\141\202\142\202\143\202\144\202\145\202\146\202\147\202\150\202\151\202\152\202\153\202\154\202\155\202\156\202\157\202\160\202\161\202\162\202\163\202\164\202\165\202\166\202\167\202\170\202\171\206\301\206\311\206\315\206\321\206\323\206\332\206\334\201\347\201\350";
    static u8 wide_lower_es[] =
        "\202\201\202\202\202\203\202\204\202\205\202\206\202\207\202\210\202\211\202\212\202\213\202\214\202\215\202\216\202\217\202\220\202\221\202\222\202\223\202\224\202\225\202\226\202\227\202\230\202\231\202\232\206\341\206\351\206\355\206\361\206\363\206\372\206\374\201\347\201\350";
    static u8 narrow_upper_es[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ\301\311\315\321\323\332\334";
    static u8 narrow_lower_es[] = "abcdefghijklmnopqrstuvwxyz\341\351\355\361\363\372\374";
    static u8 wide_upper_it[] =
        "\202\140\202\141\202\142\202\143\202\144\202\145\202\146\202\147\202\150\202\151\202\152\202\153\202\154\202\155\202\156\202\157\202\160\202\161\202\162\202\163\202\164\202\165\202\166\202\167\202\170\202\171\206\300\206\310\206\311\206\314\206\322\206\331\201\347\201\350";
    static u8 wide_lower_it[] =
        "\202\201\202\202\202\203\202\204\202\205\202\206\202\207\202\210\202\211\202\212\202\213\202\214\202\215\202\216\202\217\202\220\202\221\202\222\202\223\202\224\202\225\202\226\202\227\202\230\202\231\202\232\206\340\206\350\206\351\206\354\206\362\206\371\201\347\201\350";
    static u8 narrow_upper_it[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ\300\310\311\314\322\331";
    static u8 narrow_lower_it[] = "abcdefghijklmnopqrstuvwxyz\340\350\351\354\362\371";
#else
    static u8 wide_upper[] =
        "\x82\x60\x82\x61\x82\x62\x82\x63\x82\x64\x82\x65\x82\x66\x82\x67\x82\x68\x82\x69\x82\x6A\x82\x6B\x82\x6C\x82\x6D\x82\x6E\x82\x6F\x82\x70\x82\x71\x82\x72\x82\x73\x82\x74\x82\x75\x82\x76\x82\x77\x82\x78\x82\x79";
    static u8 wide_lower[] =
        "\x82\x81\x82\x82\x82\x83\x82\x84\x82\x85\x82\x86\x82\x87\x82\x88\x82\x89\x82\x8A\x82\x8B\x82\x8C\x82\x8D\x82\x8E\x82\x8F\x82\x90\x82\x91\x82\x92\x82\x93\x82\x94\x82\x95\x82\x96\x82\x97\x82\x98\x82\x99\x82\x9A";
#endif
#if VERSION == VERSION_JPN
    static u8 wide_symbol[] =
        "\x81\x43\x81\x44\x81\x48\x81\x49\x81\x7B\x81\x7C\x81\x5E\x81\x5F\x81\x81\x81\x83\x81\x84\x81\x46\x81\x47\x81\x4C\x81\x4D\x81\x4F\x81\x51\x81\x62\x81\x69\x81\x6A\x81\x6D\x81\x6E\x81\x6F\x81\x70\x81\x90\x81\x93\x81\x94\x81\x95\x81\x96\x81\x97\x81\xE7\x81\xE8";
#else
    static u8 wide_symbol[] =
        "\x81\x43\x81\x44\x81\x48\x81\x49\x81\x7B\x81\x7C\x81\x5E\x81\x5F\x81\x81\x81\x83\x81\x84\x81\x46\x81\x47\x81\x4C\x81\x4D\x81\x4F\x81\x51\x81\x62\x81\x69\x81\x6A\x81\x6D\x81\x6E\x81\x6F\x81\x70\x81\x90\x81\x93\x81\x94\x81\x95\x81\x96\x81\x97\x81\x40";
#endif
    static u8 wide_digit[] = "\x82\x4F\x82\x50\x82\x51\x82\x52\x82\x53\x82\x54\x82\x55\x82\x56\x82\x57\x82\x58";
#if VERSION != VERSION_PAL
    static u8 narrow_upper[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    static u8 narrow_lower[] = "abcdefghijklmnopqrstuvwxyz";
#endif
#if VERSION == VERSION_JPN
    static u8 narrow_symbol[] = ",.?!+-/\\=<>:;'`^_|()[]{}$%#&*@";
#else
    static u8 narrow_symbol[] = ",.?!+-/\\=<>:;'`^_|()[]{}$%#&*@  ";
#endif
    static u8 narrow_digit[] = "0123456789";
    s32 i;
#if VERSION == VERSION_PAL
    s32 upper_size;
    s32 lower_size;

    switch (main_language) {
    default:
    case LANGUAGE_ENGLISH:
        option_wide_upper = wide_upper_en;
        option_wide_lower = wide_lower_en;
        option_half_width_upper = narrow_upper_en;
        option_narrow_lower = narrow_lower_en;
        upper_size = sizeof(wide_upper_en);
        lower_size = sizeof(wide_lower_en);
        break;
    case LANGUAGE_GERMAN:
        option_wide_upper = wide_upper_de;
        option_wide_lower = wide_lower_de;
        option_half_width_upper = narrow_upper_de;
        option_narrow_lower = narrow_lower_de;
        upper_size = sizeof(wide_upper_de);
        lower_size = sizeof(wide_lower_de);
        break;
    case LANGUAGE_FRENCH:
        option_wide_upper = wide_upper_fr;
        option_wide_lower = wide_lower_fr;
        option_half_width_upper = narrow_upper_fr;
        option_narrow_lower = narrow_lower_fr;
        upper_size = sizeof(wide_upper_fr);
        lower_size = sizeof(wide_lower_fr);
        break;
    case LANGUAGE_SPANISH:
        option_wide_upper = wide_upper_es;
        option_wide_lower = wide_lower_es;
        option_half_width_upper = narrow_upper_es;
        option_narrow_lower = narrow_lower_es;
        upper_size = sizeof(wide_upper_es);
        lower_size = sizeof(wide_lower_es);
        break;
    case LANGUAGE_ITALIAN:
        option_wide_upper = wide_upper_it;
        option_wide_lower = wide_lower_it;
        option_half_width_upper = narrow_upper_it;
        option_narrow_lower = narrow_lower_it;
        upper_size = sizeof(wide_upper_it);
        lower_size = sizeof(wide_lower_it);
        break;
    }
    for (i = 0; i < upper_size; i += 2) {
        if (wide[0] == option_wide_upper[i] && wide[1] == option_wide_upper[i + 1]) {
            return &option_half_width_upper[i / 2];
        }
    }
    for (i = 0; i < lower_size; i += 2) {
        if (wide[0] == option_wide_lower[i] && wide[1] == option_wide_lower[i + 1]) {
            return &option_narrow_lower[i / 2];
        }
    }
#else

    for (i = 0; i < 54; i += 2) {
        if (wide[0] == wide_upper[i] && wide[1] == wide_upper[i + 1]) {
            return &narrow_upper[i / 2];
        }
    }
    for (i = 0; i < 54; i += 2) {
        if (wide[0] == wide_lower[i] && wide[1] == wide_lower[i + 1]) {
            return &narrow_lower[i / 2];
        }
    }
#endif
    for (i = 0; i < VERSION_SELECT(64, 64, 66); i += 2) {
        if (wide[0] == wide_symbol[i] && wide[1] == wide_symbol[i + 1]) {
            return &narrow_symbol[i / 2];
        }
    }
    for (i = 0; i < 22; i += 2) {
        if (wide[0] == wide_digit[i] && wide[1] == wide_digit[i + 1]) {
            return &narrow_digit[i / 2];
        }
    }
    return 0;
}

#if VERSION == VERSION_PAL
void option_language_disp(void *context) {
    char *names[5] = {"English", "Deutsch", "Fran\347ais", "Espa\361ol", "Italiano"};
    char *guide;
    u32 flags;

    font_reset();
    font_set_vertex_callback(sprite_outline_callback);
    font_set_vertex_callback_param(5.0f);
    OPTION_FONT_SHADOW();
    option_draw_title(110.0f, 1.0f, option_language_title[main_language]);
    guide = option_captions_choose_up_down[main_language];
    flags = main_language != option_language_before ? GUIDE_SAVE_CHANGES | GUIDE_ENTER : OPTION_GUIDE_AB;
    if (option_language_confirm != 0) {
        option_draw_confirm(option_language_confirm_index, option_captions_save_changes[main_language]);
    }
    option_list_disp(option_language_index, 5, 40, names, option_language_confirm);
    sels_disp_message_bar(guide);
    sels_disp_button_guide(flags);
}

void option_language_init(void) {
    option_language_before = main_language;
    option_language_index = main_language;
    event_set_manager(option_event_manager);
    option_disp_event = event_set("option_language_disp", option_language_disp, 0, 5);
    option_language_confirm = 0;
    option_next_submode = 0;
    fade_begin(SCREEN_FADE_IN, 15, option_event_manager);
}

/* Picks one of the five PAL languages. Leaving with a changed language asks whether to save it. */
void option_language_main(void) {
    if (option_next_submode != 0) {
        option_change_submode();
    } else if (option_language_confirm != 0) {
        option_language_confirm_index = option_step_selection(option_language_confirm_index, 0, 1, -1, 1);
        if ((pad_buttons[0].pressed.buttons >> PAD_B) & 1) {
            sound_se_play(SE_MENU_CANCEL);
            option_language_confirm = 0;
        } else if ((pad_buttons[0].pressed.buttons >> PAD_A) & 1) {
            sound_se_play(SE_MENU_DECIDE);
            if (option_language_confirm_index == 0) {
                option_needs_save = 1;
                game_progress_extra->language = main_language;
            } else {
                main_set_language(option_language_index);
            }
            if (option_needs_save != 0) {
                option_after_save_submode = SMD_OPTION_MENU;
                option_next_submode = SMD_OPTION_SAVE_WAIT;
            } else {
                option_next_submode = SMD_OPTION_MENU;
                fade_begin(SCREEN_FADE_OUT, 15, option_event_manager);
            }
        }
    } else {
        if (PAD_BIT(pad_buttons[0].repeat.buttons, PAD_UP) || PAD_BIT(pad_buttons[0].repeat.analog, PAD_STICK_UP)) {
            sound_se_play(SE_MENU_MOVE);
            if (option_language_index != 0) {
                option_language_index--;
            } else {
                option_language_index = 4;
            }
        } else if (PAD_BIT(pad_buttons[0].repeat.buttons, PAD_DOWN) || PAD_BIT(pad_buttons[0].repeat.analog, PAD_STICK_DOWN)) {
            sound_se_play(SE_MENU_MOVE);
            if (option_language_index < 4) {
                option_language_index++;
            } else {
                option_language_index = 0;
            }
        }
        if (((pad_buttons[0].pressed.buttons >> PAD_A) & 1) && option_language_index != main_language) {
            sound_se_play(SE_MENU_DECIDE);
            main_set_language(option_language_index);
        }
        if ((pad_buttons[0].pressed.buttons >> PAD_B) & 1) {
            sound_se_play(SE_MENU_CANCEL);
            if (main_language != option_language_before) {
                option_language_confirm = 1;
                option_language_confirm_index = 0;
            } else {
                option_next_submode = SMD_OPTION_MENU;
                fade_begin(SCREEN_FADE_OUT, 15, option_event_manager);
            }
        }
    }
}

void option_language_exit(void) {
    if (option_disp_event != 0) {
        event_set_manager(option_event_manager);
        event_remove(option_disp_event);
        option_disp_event = 0;
    }
}
#endif
