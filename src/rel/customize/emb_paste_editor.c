/* Placing emblems on a machine, and the emblem menus. */
#include "game/sound_id.h"
#include "dolphin/gx/GXEnum.h"
#include "game/sprite_flags.h"
#include "game/main_rel/car_flags.h"
#include "game/image_id.h"
#include "game/flag_bit.h"
#include "dol/av.h"
#include "dol/gx_state_cache.h"
#include "rel/main_rel/sprite_api.h"
#include "dol/mathutil_angle.h"
#include "dolphin/gx/GXLightObj.h"
#include "rel/main_rel/memcard_api.h"
#include "rel/main_rel/sel_static_disp_d_api.h"
#include "rel/main_rel/bg_aur_b_api.h"
#include "rel/main_rel/bg_cas_c_api.h"
#include "rel/customize/toolkit_b_api.h"
#include "rel/main_rel/light_api.h"
#include "rel/main_rel/custom_memcard_api.h"
#include "rel/customize/customize_api.h"
#include "rel/main_rel/screen.h"
#include "font_color.h"
#include "rel/main_rel/perspective.h"
#include "rel/main_rel/sound_api.h"
#include "rel/main_rel/car_api.h"
#include "dolphin/os_address.h"
#include "game/emb_projection.h"
#include "types.h"
#include "game/load_handle.h"
#include "game/main_rel/car_types.h"
#include "game/card_file.h"
#include "game/machine_record.h"
#include "game/pad_state.h"
#include "rel/main_rel/load_api.h"
#include "rel/main_rel/bitmap_api.h"
#include "rel/main_rel/sound_se.h"
#include "dol/gxutil.h"
#include "dol/mathutil.h"
#include "dol/mem_util.h"
#include "rel/main_rel/heap.h"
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
#include "rel/main_rel/sel_static_disp_api.h"
#include "rel/main_rel/spline_api.h"
#include "game/language.h"
#include "game/car_id.h"
#include "minmax.h"
#include "rel/main_rel/camera_api.h"
#include "dolphin/gx/GXInternal.h"
#include "rel/main_rel/objput_api.h"
/* Emblem paste editor (retail file name "emb_paste_editor.c", __FILE__ of its allocations): pastes saved
 * emblems onto the selected machine's parts in the garage. */

/* emb_paste_state.state: the bit selects the handler in emb_paste_state_funcs[], the first bit the first one */
#define PASTE_LOAD               0x80000000
#define PASTE_SELECT_PLACE       0x40000000
#define PASTE_CONFIRM_REMOVE     0x20000000
#define PASTE_SELECT_PART        0x10000000
#define PASTE_SELECT_EMBLEM      0x8000000
#define PASTE_CONFIRM_OVERWRITE  0x4000000
#define PASTE_APPLY              0x2000000
#define PASTE_PREVIEW            0x1000000
#define PASTE_FINISH             0x800000
#define PASTE_SAVE               0x400000

/* emb_paste_state: the editor state (0x68 bytes). */
typedef struct {
    TaskManager *main_event_manager;
    TaskManager *draw_event_manager;
    u16 unused_half;
    s16 disp_event;
    u32 state;  /* state: one bit, cntlzw indexes emb_paste_state_funcs */
    u32 prev_state;  /* previous state */
    u8 port;  /* pad port */
    u8 emblem_index;  /* selected entry */
    u8 pad_16[0x2];
    u32 answer_yes;
    s16 part_index;
    u8 bank_scroll;
    u8 bank_column;
    u8 left_arrow_timer;
    u8 right_arrow_timer;
    s16 confirm_timer;
    s16 slide_timer;
    S16Vec3 machine_rot;
    s32 changed[4];
    u8 bank;
    u8 pad_3D[0x3];
    u32 cleared_word;
    s16 car_archive;
    u8 garage_slot;
    u8 card_slot;
    s16 pan_hold;
    s16 cleared_half;
    s16 yaw_hold;
    s16 pitch_hold;
    u8 size_hold;
    u8 zoom_hold;
    u8 pad_52[0x16];
} PasteState;

/* emb_paste_emblem_banks: the emblem banks of the library (two memory card rows and the disc). */
typedef struct {
    u16 count;
    u8 *present;
    void **images;
} PasteBank;

typedef struct {
    u32 flags;
    EmblemView view;
    f32 fov;
    s16 roll;
    u16 unused_half;
} PasteCam;

/* Placement limits of a part: scale and offset of the facing mask, then the box an emblem stays in. */
typedef struct {
    f32 facing_mask_scale;
    f32 facing_mask_offset;
    Vec3 lo;
    Vec3 hi;
} PasteBounds;

typedef struct {
    s32 id;
    char *name;
    void (*update)(void);
} PasteStateHandler;

#include "game/mode.h"

#include "game/game_main.h"

extern void car_draw(Car *car, s8 lod, Car *joint_source, s16 is_animated, u8 color, f32 alpha);
#include "dol/mtx.h"
#include "rel/main_rel/task_manager.h"

void emb_paste_draw_machine_emblems(void);
void emb_paste_draw_parts_list(s16 language);
void emb_paste_draw_emblem_bank(void);
void emb_paste_draw_machine(PasteCam *cam);
void emblem_paste_disp(void *context);
void emb_paste_draw_help(void);
void emb_paste_setup_light(void);
s16 emb_paste_count_emblems(MachineEmblem *entry);
void emb_paste_update_load(void);
void emb_paste_update_select_place(void);
void emb_paste_update_select_part(void);
void emb_paste_update_remove_confirm(void);
void emb_paste_update_select_emblem(void);
void emb_paste_update_overwrite_confirm(void);
void emb_paste_update_apply(void);
void emb_paste_update_save(void);
void emb_paste_update_finish(void);
void emb_paste_update_preview(void);
int emb_paste_has_changes(void);
void emb_paste_clear_changes(void);
void emb_paste_copy_part_emblems(s16 skip_index, s16 part, MachineEmblem *src, MachineEmblem *dst);
void emb_paste_update_camera(void);
char *emb_paste_get_state_text(s32 language, u32 state);
void emb_paste_get_part_bounds(Car *self, u8 index, Vec3 *lo, Vec3 *hi);
void emb_paste_get_facing_mask_params(u32 flags, u8 part, u8 id, f32 *scale, f32 *offset);

/* Retail .bss: the initialised scalars come first, in definition order; everything after them is in first-use order. */
static MachineRecord *emb_paste_garage = NULL;
static u32 emb_paste_unused_u32 = 0;  /* unused in the TU */
static CarPart *emb_paste_part_models = NULL;
static Car *emb_paste_car = NULL;
static CarEmblemModel (*emb_paste_emblem_models)[6] = NULL;
static u8 emb_paste_save_started = 0;
static u8 emb_paste_save_polled = 0;
/* emb_paste_confirm_step */
#define PASTE_CONFIRM_NONE 0
#define PASTE_CONFIRM_SAVE 1  /* save? */
#define PASTE_CONFIRM_SAVE_AND_LEAVE 2  /* save and return? */
#define PASTE_CONFIRM_DISCARD 3  /* discard the changes? */
#define PASTE_CONFIRM_LEAVE 4  /* nothing changed: no question */
static u8 emb_paste_confirm_step = PASTE_CONFIRM_NONE;
static PasteState emb_paste_state;
MachineRecord emb_paste_record __attribute__((aligned(32)));
static PasteBank emb_paste_emblem_banks[3] __attribute__((aligned(32)));
static MachineRecord emb_paste_work_record __attribute__((aligned(32)));
static EmbProjection emb_paste_projection_work __attribute__((aligned(32)));
static PasteCam emb_paste_camera;
static u8 emb_paste_load_lists_started;
static u8 emb_paste_load_lists_freed;
static f32 emb_paste_select_progress;
static PasteCam emb_paste_camera_target;
static PasteCam emb_paste_emblem_view;
static u8 emb_paste_dialog_no_selected;
static f32 emb_paste_blend;
static S16Vec3 emb_paste_rot_target;
static u32 emb_paste_state_after_save;
static Vec3 emb_paste_initial_eye;
static Vec3 emb_paste_initial_target;
/* nothing in the TU reads or writes it; retail keeps it at the end of the TU's .bss */
static u8 emb_paste_unused_8328_bytes[0x2088];

#if VERSION == VERSION_PAL
/* caption of the remove confirmation */
static char *emb_paste_remove_text[6] = {
    "Remove the Emblem.", "Abzeichen entfernen.", "Retirer l'embl\350me.", "Quitar el escudo.", "Rimuovi simbolo.",
    "\203G\203\223\203u\203\214\203\200\202\360\202\315\202\252\202\265\202\334\202\267"
};
#endif
static s16 emb_paste_pending_submode = -1;
static char *emb_paste_confirm_save_texts[6] = {
    VERSION_SELECT("Saving current changes.\n Is this OK? ", "Save current changes. OK?", "Saving current changes.\n Is this OK? "),
    EUROPEAN_TEXT("Aktuelle \304nderungen speichern?", "Voulez-vous sauvegarder les derniers changements?",
        "\277Deseas guardar los cambios?", "Vuoi salvare i cambiamenti attuali?"),
    "\214\273[\202\260\202\361]\215\335[\202\264\202\242]\202\314\225\317[\202\326\202\361]\215X[\202\261\202\244]\202\360\203Z\201[\203u\202\265\202\334\202\267\201B\n"
    "\202\346\202\353\202\265\202\242\202\305\202\267\202\251?"
};
static char *emb_paste_confirm_save_return_texts[6] = {
    VERSION_SELECT("Pasted objects have changed.\n Preparing to save and return to the Garage.\nIs this OK? ",
        "Pasted objects have changed.\nPreparing to save and return to the Garage.\nIs this OK?",
        "Pasted objects have changed.\n Preparing to save and return to the Garage.\nIs this OK? "),
    EUROPEAN_TEXT("Die angebrachten Objekte wurden\nver\344ndert. Soll gespeichert und zum Fuhrpark\nzur\374ckgekehrt werden?",
        "Les objets coll\351s ont \351t\351 modifi\351s.\nVoulez-vous sauvegarder et retourner au garage?\n",
        "Los objetos pegados han cambiado.\nSe guardar\341n los datos y volver\341s al garaje.\n\277Deseas continuar?",
        "I pezzi usati sono cambiati.\n Vuoi salvare e tornare al garage?"),
    "\223\\[\202\315]\202\350\225t[\202\302]\202\257\202\252\225\317[\202\326\202\361]\215X[\202\261\202\244]\202\263\202\352\202\304\202\242\202\334\202\267\201B\n"
    "\203Z\201[\203u\202\265\202\304\221O[\202\334\202\246]\202\314\211\346[\202\252]\226\312[\202\337\202\361]\202\311\226\337[\202\340\202\307]\202\350\202\334\202\267\201B\n"
    "\202\346\202\353\202\265\202\242\202\305\202\267\202\251?"
};
static char *emb_paste_confirm_discard_texts[6] = {
    VERSION_SELECT("Returning to the previous screen\n without saving current changes.\n Is this OK? ",
        "Return to previous screen\nwithout saving changes. OK?",
        "Returning to the previous screen\n without saving current changes.\n Is this OK? "),
    EUROPEAN_TEXT("Ohne Speichern zur\374ck zum\nvorherigen Bildschirm. Einverstanden?",
        "Voulez-vous retourner \340 l'\351cran\npr\351c\351dent sans sauvegarder les changements?",
        "\277Deseas volver a la \npantalla anterior sin guardar los cambios?", "Vuoi tornare allo schermo\nprecedente senza salvare?"),
    "\203Z\201[\203u\202\271\202\270\202\311\221O[\202\334\202\246]\202\314\211\346[\202\252]\226\312[\202\337\202\361]\202\311\226\337[\202\340\202\307]\202\350\202\334\202\267\201B\n"
    "\202\346\202\353\202\265\202\242\202\305\202\267\202\251?"
};
static char *emb_paste_body_parts_texts[6] = {
    "Body Parts", EUROPEAN_TEXT("Panzerung", "Carrosserie", "Carrocer\355a", "Scocca"), "\203{\203f\203B\203p\201[\203c"
};
static char *emb_paste_cockpit_parts_texts[6] = {
    "Cockpit Parts", EUROPEAN_TEXT("Cockpit", "Cockpit", "Cabina", "Abitacolo"), "\203R\203N\203r\203b\203g\203p\201[\203c"
};
static char *emb_paste_booster_parts_texts[6] = {
    VERSION_SELECT("Booster Parts", "Booster Parts", "Boost Parts"),
    EUROPEAN_TEXT("Turbo", "Booster", "Turbo", "Turbo"), "\203u\201[\203X\203^\201[\203p\201[\203c"
};
static char *emb_paste_stingray_body_texts[6] = {
    VERSION_SELECT("Fire Stingray Body", "Fire Stingray Body", "Fire Stingrey's Body"),
    EUROPEAN_TEXT("Panzerung Fire Stingray", "Carrosserie du Fire Stingray", "Carrocer\355a de la Fire Stingray", "Fire Stingray Scocca"),
    "\203t\203@\203C\203A\203X\203e\203B\203\223\203O\203\214\203C\202\314\203{\203f\203B"
};
static char *emb_paste_stingray_parts_texts[6] = {
    VERSION_SELECT("Fire Stingray Parts 1", "Fire Stingray Parts 1", "Fire Stingrey's Parts"),
    EUROPEAN_TEXT("Fire Stingray Teile 1", "El\351ments du Fire Stingray 1", "M\363dulos de la Fire Stingray 1", "Fire Stingray Pezzi 1"),
    VERSION_SELECT("\203t\203@\203C\203A\203X\203e\203B\203\223\203O\203\214\203C\202\314\203p\201[\203c",
        "\203t\203@\203C\203A\203X\203e\203B\203\223\203O\203\214\203C\202\314\203p\201[\203c\202P",
        "\203t\203@\203C\203A\203X\203e\203B\203\223\203O\203\214\203C\202\314\203p\201[\203c")
};
static char *emb_paste_phoenix_body_texts[6] = {
    VERSION_SELECT("Rainbow Phoenix Body", "Rainbow Phoenix Body", "Rainbow Phenix's Body"),
    EUROPEAN_TEXT("Panzerung Rainbow Phoenix", "Carrosserie du Rainbow Phoenix", "Carrocer\355a de la Rainbow Phoenix",
        "Rainbow Phoenix Scocca"), "\203\214\203C\203\223\203{\201[\203t\203F\203j\203b\203N\203X\202\314\203{\203f\203B"
};
static char *emb_paste_phoenix_parts_1_texts[6] = {
    VERSION_SELECT("Rainbow Phoenix Parts 1", "Rainbow Phoenix Parts 1", "Rainbow Phenix's Parts1"),
    EUROPEAN_TEXT("Rainbow Phoenix Teile 1", "El\351ments du Rainbow Phoenix 1", "M\363dulos de la Rainbow Phoenix 1",
        "Rainbow Phoenix Pezzi 1"), "\203\214\203C\203\223\203{\201[\203t\203F\203j\203b\203N\203X\202\314\203p\201[\203c\202P"
};
static char *emb_paste_phoenix_parts_2_texts[6] = {
    VERSION_SELECT("Rainbow Phoenix Parts 2", "Rainbow Phoenix Parts 2", "Rainbow Phenix's Parts2"),
    EUROPEAN_TEXT("Rainbow Phoenix Teile 2", "El\351ments du Rainbow Phoenix 2", "M\363dulos de la Rainbow Phoenix 2",
        "Rainbow Phoenix Pezzi 2"), "\203\214\203C\203\223\203{\201[\203t\203F\203j\203b\203N\203X\202\314\203p\201[\203c\202Q"
};
static char *emb_paste_no_yes_texts[2][6] = {
    {VERSION_SELECT("NO", "NO", "No"), EUROPEAN_TEXT("NEIN", "NON", "NO", "NO"), "\202\242\202\242\202\246"},
    {VERSION_SELECT("YES", "YES", "Yes"), EUROPEAN_TEXT("JA", "OUI", "S\315", "S\315"), "\202\315\202\242"}
};
static PasteBounds emb_paste_car_bounds[44] = {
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
static PasteBounds emb_paste_part_bounds[75] = {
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
static char *emb_paste_state_texts[10][6] = {
    {"Loading Emblem...",
        EUROPEAN_TEXT("Abzeichen wird geladen...", "Chargement de l'embl\350me...", "Cargando escudo...",
            "Caricamento Simbolo in corso\205"),
        "\203G\203\223\203u\203\214\203\200\202\360\203\215\201[\203h\222\206\202\305\202\267\201B"},
    {VERSION_SELECT("Select a Place to Register the Emblem. ", "Select a Place to Paste the Emblem.",
            "Choose a Place to Register the Emblem. "),
        EUROPEAN_TEXT("W\344hle die Stelle, an der das Abzeichen angebracht werden soll!",
            "S\351lectionnez le fichier o\371 enregistrer l'embl\350me.", "Elige un lugar para colocar el escudo.",
            "Seleziona dove applicare il simbolo."),
        "\203G\203\223\203u\203\214\203\200\202\360\223o\230^\202\267\202\351\217\352\217\212\202\360\221I\221\360\202\265\202\304\202\255\202\276\202\263\202\242\201B"},
    {VERSION_SELECT("Remove Emblem?", "Remove Emblem?", ""),
        EUROPEAN_TEXT("Abzeichen entfernen?", "Enlever l'embl\350me?", "\277Quieres quitar el escudo?", "Rimuovi simbolo?"),
        "\203G\203\223\203u\203\214\203\200\202\360\202\315\202\252\202\265\202\334\202\267\202\251\201H"},
    {VERSION_SELECT("Select Parts. ", "Select Parts", "Select parts. "),
        EUROPEAN_TEXT("W\344hle Teile!", "S\351lectionnez un \351l\351ment.", "Elige los m\363dulos.", "Seleziona pezzi."),
        "\203p\201[\203c\202\360\221I\221\360\202\265\202\304\202\255\202\276\202\263\202\242\201B"},
    {VERSION_SELECT("Select an Emblem. ", "Select an Emblem.", "Choose an Emblem. "),
        EUROPEAN_TEXT("W\344hle Abzeichen!", "S\351lectionnez un embl\350me.", "Elige un escudo.", "Seleziona simbolo."),
        "\203G\203\223\203u\203\214\203\200\202\360\221I\221\360\202\265\202\304\202\255\202\276\202\263\202\242\201B"},
    {"", "", "", "", "", "\217\343\217\221\202\253\212m\224F\222\206\202\305\202\267\201B"},
    {VERSION_SELECT("Apply Emblem. ", "Apply Emblem.", "Apply Emblem. "),
        EUROPEAN_TEXT("Abzeichen anbringen.", "Application de l'embl\350me.", "Colocar escudo.", "Applica simbolo."),
        "\203G\203\223\203u\203\214\203\200\202\360\223\\\202\350\225t\202\257\202\334\202\267\201B"},
    {"", "", "", "", "", ""},
    {"Completing processing...",
        EUROPEAN_TEXT("Vorgang wird abgeschlossen...", "Processus en cours...", "Completando procesamiento...",
            "Completamento processo..."), "\217I\227\271\217\210\227\235\222\206\202\305\202\267\201B"},
    {"Confirming save...",
        EUROPEAN_TEXT("Speichervorgang best\344tigt...", "Confirmation de la sauvegarde...", "Confirmando guardado...",
            "Conferma salvataggio..."), "\203Z\201[\203u\212m\224F\222\206\202\305\202\267\201B"}
};
static char *emb_paste_help_texts[7][6] = {
    {"\203\255 Rotate Machine",
        EUROPEAN_TEXT("\203\255 Gleiterteil drehen", "\203\255 Faire pivoter la machine", "\203\255 Rotar nave", "\203\255 Ruota vettura"),
        "\203\255 \216\324[\202\255\202\351\202\334]\202\314\211\361[\202\251\202\242]\223][\202\304\202\361]"},
    {VERSION_SELECT("\203\246 Move Camera", "\203\246 Move the Machine", "\203\246 Move Camera"),
        EUROPEAN_TEXT("\203\246 Gleiterteil bewegen", "\203\246 D\351placer la machine", "\203\246 Mover nave", "\203\246 Muovi vettura"),
        "\203\246 \203J\203\201\203\211\202\314\210\332[\202\242]\223\256[\202\307\202\244]"},
    {"\203\241\203\257 Zoom",
        EUROPEAN_TEXT("\203\241\203\257 Zoom ", "\203\241\203\257 Zoom ", "\203\241\203\257 Zoom ", "\203\241\203\257 Zoom "),
        "\203\241\203\257 \203Y\201[\203\200"},
    {"\203\244 Preview",
        EUROPEAN_TEXT("\203\244 Vorschau", "\203\244 Aper\347u", "\203\244 Vista previa", "\203\244 Anteprima"),
        "\203\244 \203v\203\214\203r\203\205\201["},
    {"\203\262\203\264 Increase/Reduce Emblem Size",
        EUROPEAN_TEXT("\203\262\203\264 Abzeichen vergr\366\337ern/verkleinern",
            "\203\262\203\264 Augmenter/R\351duire la taille de l'embl\350me",
            "\203\262\203\264 Aumentar / reducir tama\361o del escudo", "\203\262\203\264 Aumenta/Riduci dimensioni simbolo"),
        "\203\262\203\264 \203G\203\223\203u\203\214\203\200\202\314\212g[\202\251\202\255]\221\345[\202\276\202\242]\201E\217k[\202\265\202\343\202\255 ]\217\254[ \202\265\202\345\202\244]"},
    {"\203\237 Paste", EUROPEAN_TEXT("\203\237 Anbringen", "\203\237 Poser", "\203\237 Pegar", "\203\237 Applica"),
        "\203\237 \223\\[\202\315]\202\351"},
    {VERSION_SELECT("\203\237 Peel off", "\203\237 Peel Off", "\203\237 Peel off"),
        EUROPEAN_TEXT("\203\237 Abziehen", "\203\237 Enlever", "\203\237 Quitar", "\203\237 Rimuovi"), "\203\237 \202\315\202\252\202\267"}
};
static PasteStateHandler emb_paste_state_funcs[10] = {
    {0, "", emb_paste_update_load},
    {1, "", emb_paste_update_select_place},
    {2, "", emb_paste_update_remove_confirm},
    {3, "", emb_paste_update_select_part},
    {4, "", emb_paste_update_select_emblem},
    {5, "", emb_paste_update_overwrite_confirm},
    {6, "", emb_paste_update_apply},
    {7, "", emb_paste_update_preview},
    {8, "", emb_paste_update_finish},
    {9, "", emb_paste_update_save}
};

/* Statement order, locals and expressions follow the unoptimised build of the same function in F-Zero AX (disc GFZJ8P
 * Rev C, fzD.customize.rel 0x90015AB0), read as evidence; all values and the language branches are GX's. */
void emb_paste_draw_machine_emblems(void) {
    s16 x;
    u8 i;
    s16 fade;
    s16 left;
    s16 right;
    FontDrawPacket pkt;

    if (screen_is_wide()) {
        x = 50.0f * CLAMP_LOW_FIRST(emb_paste_state.slide_timer - 5, 0, 10) - 500.0f;
        fade = CLAMP_LOW_FIRST(emb_paste_state.slide_timer - 15, 0, 10);
    } else {
        x = 31.2f * CLAMP_LOW_FIRST(emb_paste_state.slide_timer - 5, 0, 10) - 312.0f;
        fade = CLAMP_LOW_FIRST(emb_paste_state.slide_timer - 15, 0, 10);
    }
    if (x + 169 >= 0) {
        pkt = sprite_default_packet;
        pkt.image = BMP_GAR_DATA_WAKU_E;
        pkt.x = x + 25;
        pkt.y = 68.0f;
        pkt.z = 20.0f;
        pkt.flags = SPRITE_TOP_LEFT;
        sprite_set_image_rect(&pkt, BMP_GAR_DATA_WAKU_E, 0, 0, 144, 28);
        SprToBuf(&pkt);
    }
    if (x + 313 >= 0) {
        pkt = sprite_default_packet;
        pkt.image = BMP_GAR_DATA_WAKU_E;
        pkt.x = x + 169;
        pkt.y = 68.0f;
        pkt.z = 20.0f;
        pkt.flags = SPRITE_TOP_LEFT;
        pkt.flags = SPRITE_FLIP_X | SPRITE_TOP_LEFT;
        sprite_set_image_rect(&pkt, BMP_GAR_DATA_WAKU_E, 0, 0, 144, 28);
        SprToBuf(&pkt);
    }
    if (x + 169 >= 0) {
        pkt = sprite_default_packet;
        pkt.image = BMP_GAR_DATA_WAKU_E;
        pkt.x = x + 25;
        pkt.y = 96.0f;
        pkt.z = 20.0f;
        pkt.flags = SPRITE_TOP_LEFT;
        sprite_set_image_rect(&pkt, BMP_GAR_DATA_WAKU_E, 0, 29, 144, 2);
        pkt.scale_y = 1.36f;
        SprToBuf(&pkt);
    }
    if (x + 313 >= 0) {
        pkt = sprite_default_packet;
        pkt.image = BMP_GAR_DATA_WAKU_E;
        pkt.x = x + 169;
        pkt.y = 96.0f;
        pkt.z = 20.0f;
        pkt.flags = SPRITE_FLIP_X | SPRITE_TOP_LEFT;
        sprite_set_image_rect(&pkt, BMP_GAR_DATA_WAKU_E, 0, 29, 144, 2);
        pkt.scale_y = 1.36f;
        SprToBuf(&pkt);
    }
    if (x + 169 >= 0) {
        pkt = sprite_default_packet;
        pkt.image = BMP_GAR_DATA_WAKU_E;
        pkt.x = x + 25;
        pkt.y = 161.0f;
        pkt.z = 20.0f;
        pkt.flags = SPRITE_TOP_LEFT;
        sprite_set_image_rect(&pkt, BMP_GAR_DATA_WAKU_E, 0, 32, 144, 12);
        SprToBuf(&pkt);
    }
    if (x + 313 >= 0) {
        pkt = sprite_default_packet;
        pkt.image = BMP_GAR_DATA_WAKU_E;
        pkt.x = x + 169;
        pkt.y = 161.0f;
        pkt.z = 20.0f;
        pkt.flags = SPRITE_FLIP_X | SPRITE_TOP_LEFT;
        sprite_set_image_rect(&pkt, BMP_GAR_DATA_WAKU_E, 0, 32, 144, 12);
        SprToBuf(&pkt);
    }
    for (i = 0; i < 4; i++) {
        pkt = sprite_default_packet;
        if (screen_is_wide() && i == 0) pkt.x = i * 69 + 65;
        else pkt.x = i * 69 + 66;
        pkt.y = 129.0f;
        pkt.z = 15.0f;
        pkt.flags = SPRITE_CENTER;
        if (screen_is_wide()) {
            if (i) pkt.scale_x = fade / 10.0f;
            else pkt.scale_x = fade / 10.0f;
        } else {
            pkt.scale_x = 1.015625f * fade / 10.0f;
        }
        pkt.scale_y = 1.015625f * fade / 10.0f;
        pkt.rotation_z = fade * 65535 / 10.0f;
        if (pkt.scale_x != 0.0f && pkt.scale_y != 0.0f) {
            if (emb_paste_record.emblems[i].flags & EMBLEM_IN_USE) {
                sprite_add_pixels(&pkt, 5, 64, 64, emb_paste_record.emblems[i].image);
            } else {
                pkt.image = BMP_GAR_NEW_DATA;
                pkt.scale_x = fade / 10.0f;
                pkt.scale_y = fade / 10.0f;
                SprToBuf(&pkt);
            }
        }
    }
    left = emb_paste_state.emblem_index * 69 + 21;
    right = emb_paste_state.emblem_index * 69 + 77;
    pkt = sprite_default_packet;
    pkt.image = BMP_GAR_SELECTOR;
    if (left + x + bitmap_get_image_width(BMP_GAR_SELECTOR) >= 0) {
        pkt.x = left + x;
        pkt.y = 86.0f;
        pkt.z = 10.0f;
        if (!(emb_paste_state.state & PASTE_SELECT_PLACE)) pkt.alpha = 0.5f;
        pkt.flags = SPRITE_TOP_LEFT;
        SprToBuf(&pkt);
    }
    if (right + x + bitmap_get_image_width(BMP_GAR_SELECTOR) >= 0) {
        pkt.x = right + x;
        pkt.y = 86.0f;
        pkt.z = 10.0f;
        if (!(emb_paste_state.state & PASTE_SELECT_PLACE)) pkt.alpha = 0.5f;
        pkt.flags = SPRITE_TOP_LEFT;
        pkt.flags |= SPRITE_FLIP_X;
        SprToBuf(&pkt);
    }
    if (left + x + bitmap_get_image_width(BMP_GAR_SELECTOR) >= 0) {
        pkt.x = left + x;
        pkt.y = 139.0f;
        pkt.z = 10.0f;
        if (!(emb_paste_state.state & PASTE_SELECT_PLACE)) pkt.alpha = 0.5f;
        pkt.flags = SPRITE_FLIP_Y | SPRITE_TOP_LEFT;
        SprToBuf(&pkt);
    }
    if (right + x + bitmap_get_image_width(BMP_GAR_SELECTOR) >= 0) {
        pkt.x = right + x;
        pkt.y = 139.0f;
        pkt.z = 10.0f;
        if (!(emb_paste_state.state & PASTE_SELECT_PLACE)) pkt.alpha = 0.5f;
        pkt.flags |= SPRITE_FLIP_X;
        SprToBuf(&pkt);
    }
    if (x + 38 + bitmap_get_image_width(BMP_GAR_EMB_DATA) >= 0) {
        pkt = sprite_default_packet;
        pkt.image = BMP_GAR_EMB_DATA;
        pkt.x = x + 38;
        pkt.y = 75.0f;
        pkt.z = 10.0f;
        pkt.flags = SPRITE_TOP_LEFT;
        SprToBuf(&pkt);
    }
}

/* Statement order, locals and expressions follow the unoptimised build of the same function in F-Zero AX (disc GFZJ8P
 * Rev C, fzD.customize.rel 0x90016760), read as evidence; all values, texts and the region branches are GX's. */
void emb_paste_draw_parts_list(s16 language) {
    s16 x;
#if VERSION != VERSION_JPN
    s16 dy;
#endif
    FontDrawPacket pkt;
    char name[256];

    if (screen_is_wide()) {
        x = 50.0f * CLAMP_LOW_FIRST(emb_paste_state.slide_timer - 5, 0, 10) - 500.0f;
    } else {
        x = 31.2f * CLAMP_LOW_FIRST(emb_paste_state.slide_timer - 5, 0, 10) - 312.0f;
    }
    pkt = sprite_default_packet;
    pkt.image = BMP_GAR_PARTS_SELECT;
    pkt.x = x + 38;
    pkt.y = 185.0f;
    pkt.z = 15.0f;
    pkt.flags = SPRITE_TOP_LEFT;
    SprToBuf(&pkt);
    pkt = sprite_default_packet;
    pkt.image = BMP_COM_WAKU;
    pkt.x = x + 30;
    pkt.y = 180.0f;
    pkt.z = 20.0f;
    pkt.flags = SPRITE_TOP_LEFT;
    sprite_draw_nine_slice_margins(&pkt, 276.0f, 116.0f, 7.0f, 7.0f, 7.0f, 7.0f);
    pkt = sprite_default_packet;
    pkt.image = BMP_GAR_DATA_WAKU_2;
    pkt.x = x + 32;
    pkt.y = 205.0f;
    pkt.z = 15.0f;
    sprite_set_image_rect(&pkt, BMP_COM_WAKU, 7, 22, 2, 2);
    pkt.scale_x = 11.4f;
    pkt.flags = SPRITE_TOP_LEFT;
    SprToBuf(&pkt);
    if (emb_paste_garage[emb_paste_state.garage_slot].entrant.part_count > 1) {
        if ((emb_paste_record.emblems[emb_paste_state.emblem_index].flags & EMBLEM_IN_USE) ||
            (emb_paste_state.state & (PASTE_SELECT_EMBLEM | PASTE_SELECT_PART))) {
            pkt = sprite_default_packet;
            pkt.image = BMP_GAR_W;
            pkt.x = x + 32;
            pkt.y = emb_paste_state.part_index * 25 + 214;
            pkt.z = 15.0f;
            pkt.alpha = 0.5f;
            if (BIT_TEST_MSB(emb_paste_state.state, 3 /* PASTE_SELECT_PART */)) {
                pkt.color.r = 40.0f + 40.0f * mathutil_sin((65536.0f * (game_frame_count % 60)) / 60.0f);
                pkt.color.g = 80.0f + 80.0f * mathutil_sin((65536.0f * (game_frame_count % 60)) / 60.0f);
                pkt.color.b = 80.0f + 80.0f * mathutil_sin((65536.0f * (game_frame_count % 60)) / 60.0f);
                pkt.flags = SPRITE_TOP_LEFT;
            } else {
                pkt.color.r = 80;
                pkt.color.g = 160;
                pkt.color.b = 160;
                pkt.flags = SPRITE_TOP_LEFT;
            }
            sprite_draw_nine_slice(&pkt, 274.0f, 20.0f, 0.0f, 0.0f);
        }
    }
#if VERSION != VERSION_JPN
    font_reset();
#endif
    font_set_color((GXColor){255, 255, 0, 0});
    font_set_align(TEXT_LEFT);
    font_set_z(10.0f);
    if (emb_paste_garage[emb_paste_state.garage_slot].entrant.car >= CAR_GARAGE) {
#if VERSION == VERSION_JPN
        font_set_pos(x + 40, 219.0f);
        font_set_scale(0.5f, 0.5f);
        font_printf("%s\n", emb_paste_body_parts_texts[main_language]);
        parts_get_name(emb_paste_record.parts[0].id, name, main_language);
        font_set_pos(x + 158, 220.0f);
        font_set_scale(11.0f / 24.0f, 11.0f / 24.0f);
        font_printf("%s\n", name);
        font_set_pos(x + 40, 244.0f);
        font_set_scale(0.5f, 0.5f);
        font_printf("%s\n", emb_paste_cockpit_parts_texts[main_language]);
        parts_get_name(emb_paste_record.parts[1].id, name, main_language);
        font_set_pos(x + 158, 245.0f);
        font_set_scale(11.0f / 24.0f, 11.0f / 24.0f);
        font_printf("%s\n", name);
        font_set_pos(x + 40, 269.0f);
        font_set_scale(0.5f, 0.5f);
        font_printf("%s\n", emb_paste_booster_parts_texts[main_language]);
        font_set_pos(x + 158, 270.0f);
        parts_get_name(emb_paste_record.parts[2].id, name, main_language);
        font_set_scale(11.0f / 24.0f, 11.0f / 24.0f);
        font_printf("%s\n", name);
    } else if (emb_paste_record.entrant.part_count >= 2) {
        font_set_color((GXColor){255, 255, 0, 0});
        font_set_scale(0.5f, 0.5f);
        if (emb_paste_record.car == CAR_FSTING) {
            font_set_pos(x + 40, 219.0f);
            font_printf("%s\n", emb_paste_stingray_body_texts[main_language]);
            font_set_pos(x + 40, 244.0f);
            font_printf("%s\n", emb_paste_stingray_parts_texts[main_language]);
        }
        if (emb_paste_record.car == CAR_RAINP) {
            font_set_pos(x + 40, 219.0f);
            font_printf("%s\n", emb_paste_phoenix_body_texts[main_language]);
            font_set_pos(x + 40, 244.0f);
            font_printf("%s\n", emb_paste_phoenix_parts_1_texts[main_language]);
            font_set_pos(x + 40, 269.0f);
            font_printf("%s\n", emb_paste_phoenix_parts_2_texts[main_language]);
        }
    }
#else
        if (main_language != LANGUAGE_JAPANESE) {
            dy = -2;
            font_set_space_scale(0.5f);
            font_enable_flags(FONT_PROPORTIONAL);
            font_set_scale(7.0f / 12.0f, 7.0f / 12.0f);
        } else {
            dy = 0;
            font_set_scale(0.5f, 0.5f);
        }
        font_set_pos(x + 40, dy + 219);
        font_printf("%s\n", emb_paste_body_parts_texts[main_language]);
        font_set_pos(x + 40, dy + 244);
        font_printf("%s\n", emb_paste_cockpit_parts_texts[main_language]);
        font_set_pos(x + 40, dy + 269);
        font_printf("%s\n", emb_paste_booster_parts_texts[main_language]);
        if (main_language != LANGUAGE_JAPANESE) font_set_scale(13.0f / 24.0f, 13.0f / 24.0f);
        else font_set_scale(11.0f / 24.0f, 11.0f / 24.0f);
        parts_get_name(emb_paste_record.parts[0].id, name, main_language);
        font_set_pos(x + 158, dy + 220);
        font_printf("%s\n", name);
        font_set_pos(x + 158, dy + 245);
        parts_get_name(emb_paste_record.parts[1].id, name, main_language);
        font_printf("%s\n", name);
        font_set_pos(x + 158, dy + 270);
        parts_get_name(emb_paste_record.parts[2].id, name, main_language);
        font_printf("%s\n", name);
    } else {
        if (main_language != LANGUAGE_JAPANESE) {
            dy = -2;
            font_set_space_scale(0.5f);
            font_enable_flags(FONT_PROPORTIONAL);
            font_set_scale(7.0f / 12.0f, 7.0f / 12.0f);
        } else {
            dy = 0;
            font_set_scale(0.5f, 0.5f);
        }
        if (emb_paste_record.entrant.part_count >= 2) {
            font_set_color((GXColor){255, 255, 0, 0});
            if (emb_paste_record.car == CAR_FSTING) {
                font_set_pos(x + 40, dy + 219);
                font_printf("%s\n", emb_paste_stingray_body_texts[main_language]);
                font_set_pos(x + 40, dy + 244);
                font_printf("%s\n", emb_paste_stingray_parts_texts[main_language]);
            }
            if (emb_paste_record.car == CAR_RAINP) {
                font_set_pos(x + 40, dy + 219);
                font_printf("%s\n", emb_paste_phoenix_body_texts[main_language]);
                font_set_pos(x + 40, dy + 244);
                font_printf("%s\n", emb_paste_phoenix_parts_1_texts[main_language]);
                font_set_pos(x + 40, dy + 269);
                font_printf("%s\n", emb_paste_phoenix_parts_2_texts[main_language]);
            }
        }
    }
#endif
    font_set_color((GXColor){255, 255, 255, 0});
}

#define clamp_fade(x) ((x) < 0 ? 0.0f : (f32)(x) > 10.0f ? 10.0f : (f32)(x))
static void emb_paste_draw_confirm(PasteState *state3_2) {
    s16 fade;
    s32 choice;
    const char *yes_color, *no_color;
    FontDrawPacket packet2;

    fade = state3_2->confirm_timer;
    if (fade > 0) {
        packet2 = sprite_default_packet;
        packet2.image = BMP_COM_WAKU;
        packet2.x = 320.0f;
        packet2.y = 240.0f;
        packet2.z = 5.0f;
        packet2.flags = SPRITE_CENTER;
        sprite_draw_nine_slice_tiled(&packet2, 7, 7, (31.2f * clamp_fade(fade)), (6.1f * clamp_fade(fade)));
        if (state3_2->confirm_timer == 10) {
            font_set_scale(0.8f, 0.8f);
            font_set_align(TEXT_CENTER | TEXT_MIDDLE);
            font_set_pos(320.0f, 228.0f);
            font_printf("%s\n", emb_paste_get_state_text(main_language, PASTE_CONFIRM_REMOVE));
            font_set_pos(320.0f, 252.0f);
            font_set_align(TEXT_CENTER | TEXT_MIDDLE);
            font_set_z(0.1f);
            choice = emb_paste_state.answer_yes;
            no_color = choice ? "/bcffffff/" : "/bcfff200/";
            yes_color = choice ? "/bcfff200/" : "/bcffffff/";
            font_printf("%s%s%s    %s%s%s\n", yes_color, emb_paste_no_yes_texts[1][main_language], "/bcffffff/", no_color,
                emb_paste_no_yes_texts[0][main_language], "/bcffffff/");
        }
    }
}
#undef clamp_fade

/* Statement order, locals and expressions follow the unoptimised build of the same function in F-Zero AX (disc GFZJ8P
 * Rev C, fzD.customize.rel 0x90017494), read as evidence; all values and the language branches are GX's. */
void emb_paste_draw_emblem_bank(void) {
    s16 x;
    s16 fade;
    s16 i;
    u8 column;
    FontDrawPacket pkt;

    if (screen_is_wide()) {
        x = -30.0f + (750.0f - 48.0f * CLAMP_LOW_FIRST(emb_paste_state.slide_timer, 0, 15));
        fade = CLAMP_LOW_FIRST(emb_paste_state.slide_timer - 15, 0, 15);
    } else {
        x = 660.0f - 44.0f * CLAMP_LOW_FIRST(emb_paste_state.slide_timer, 0, 15);
        fade = CLAMP_LOW_FIRST(emb_paste_state.slide_timer - 15, 0, 15);
    }
    pkt = sprite_default_packet;
    pkt.image = BMP_GAR_DATA_WAKU_E_2;
    pkt.x = x + 24.0f;
    pkt.y = 302.0f;
    pkt.z = 70.0f;
    pkt.flags = SPRITE_TOP_LEFT;
    sprite_set_image_rect(&pkt, BMP_GAR_DATA_WAKU_E_2, 0, 0, 296, 28);
    SprToBuf(&pkt);
    pkt.x = x + 320.0f;
    pkt.flags |= SPRITE_FLIP_X;
    SprToBuf(&pkt);
    pkt = sprite_default_packet;
    pkt.image = BMP_GAR_DATA_WAKU_E_2;
    pkt.x = x + 24.0f;
    pkt.y = 330.0f;
    pkt.z = 70.0f;
    pkt.flags = SPRITE_TOP_LEFT;
    sprite_set_image_rect(&pkt, BMP_GAR_DATA_WAKU_E_2, 0, 28, 296, 8);
    pkt.scale_y = 1.27f;
    SprToBuf(&pkt);
    pkt.x = x + 320.0f;
    pkt.flags |= SPRITE_FLIP_X;
    SprToBuf(&pkt);
    pkt = sprite_default_packet;
    pkt.image = BMP_GAR_DATA_WAKU_E_2;
    pkt.x = x + 24.0f;
    pkt.y = 390.0f;
    pkt.z = 70.0f;
    pkt.flags = SPRITE_TOP_LEFT;
    sprite_set_image_rect(&pkt, BMP_GAR_DATA_WAKU_E_2, 0, 36, 296, 12);
    SprToBuf(&pkt);
    pkt.x = x + 320.0f;
    pkt.flags |= SPRITE_FLIP_X;
    SprToBuf(&pkt);
    pkt = sprite_default_packet;
    pkt.image = BMP_GAR_EMB_SELECT;
    pkt.x = x + 38;
    pkt.y = 308.0f;
    pkt.z = 60.0f;
    pkt.flags = SPRITE_TOP_LEFT;
    SprToBuf(&pkt);
    pkt = sprite_default_packet;
    pkt.image = BMP_GAR_SLOT_A;
    pkt.x = x + 405;
    pkt.y = 308.0f;
    pkt.z = 60.0f;
    if (emb_paste_state.bank == 0) pkt.alpha = 1.0f;
    else pkt.alpha = 0.5f;
    pkt.flags = SPRITE_TOP_LEFT;
    SprToBuf(&pkt);
    pkt = sprite_default_packet;
    pkt.image = BMP_GAR_SLOT_B;
    pkt.x = x + 510;
    pkt.y = 308.0f;
    pkt.z = 60.0f;
    if (emb_paste_state.bank == 1) pkt.alpha = 1.0f;
    else pkt.alpha = 0.5f;
    pkt.flags = SPRITE_TOP_LEFT;
    SprToBuf(&pkt);
    pkt = sprite_default_packet;
    pkt.image = BMP_GAR_SAMPLE;
    pkt.x = x + 300;
    pkt.y = 308.0f;
    pkt.z = 60.0f;
    if (emb_paste_state.bank == 2) pkt.alpha = 1.0f;
    else pkt.alpha = 0.5f;
    pkt.flags = SPRITE_TOP_LEFT;
    SprToBuf(&pkt);
    if (emb_paste_state.state & PASTE_SELECT_EMBLEM) {
        pkt = sprite_default_packet;
        pkt.image = BMP_GAR_SELECTOR;
        pkt.x = emb_paste_state.bank_column * 62 + 31 + x;
        pkt.y = 320.0f;
        pkt.z = 60.0f;
        pkt.flags = SPRITE_TOP_LEFT;
        SprToBuf(&pkt);
        pkt.x = emb_paste_state.bank_column * 62 + 80 + x;
        pkt.flags |= SPRITE_FLIP_X;
        SprToBuf(&pkt);
        pkt.x = emb_paste_state.bank_column * 62 + 31 + x;
        pkt.y = 368.0f;
        pkt.z = 60.0f;
        pkt.flags = SPRITE_FLIP_Y | SPRITE_TOP_LEFT;
        SprToBuf(&pkt);
        pkt.x = emb_paste_state.bank_column * 62 + 80 + x;
        pkt.flags |= SPRITE_FLIP_X;
        SprToBuf(&pkt);
    }
    pkt = sprite_default_packet;
    pkt.image = BMP_GAR_ARROW_B;
    pkt.x = x + 30;
    pkt.y = 360.0f;
    pkt.z = 30.0f;
    pkt.flags = SPRITE_CENTER;
    if (emb_paste_state.bank_scroll) {
        f32 swell = 0.4f * mathutil_sin(32768.0f * (emb_paste_state.left_arrow_timer / 10.0f));

        pkt.scale_x = 1.0f + swell;
        pkt.scale_y = pkt.scale_x;
        pkt.alpha = 1.0f - swell;
        SprToBuf(&pkt);
        if (emb_paste_state.left_arrow_timer < 10) emb_paste_state.left_arrow_timer++;
    }
    if (emb_paste_state.bank_scroll + 9 < emb_paste_emblem_banks[emb_paste_state.bank].count) {
        f32 swell = 0.4f * mathutil_sin(32768.0f * (emb_paste_state.right_arrow_timer / 10.0f));

        pkt.scale_x = 1.0f + swell;
        pkt.scale_y = pkt.scale_x;
        pkt.alpha = 1.0f - swell;
        pkt.x = x + 610;
        pkt.flags |= SPRITE_FLIP_X;
        SprToBuf(&pkt);
        if (emb_paste_state.right_arrow_timer < 10) emb_paste_state.right_arrow_timer++;
    }
    for (i = emb_paste_state.bank_scroll; i < emb_paste_state.bank_scroll + 9; i++) {
        column = i - emb_paste_state.bank_scroll;
        pkt = sprite_default_packet;
        pkt.x = column * 62 + 72 + x;
        pkt.y = 360.0f;
        pkt.z = 30.0f;
        pkt.flags = SPRITE_CENTER;
        if (screen_is_wide()) {
            pkt.scale_x = 0.90625f * CLAMP_LOW_FIRST(fade - column, 0, 15) / CLAMP_LOW_FIRST(15 - column, 0, 15);
        } else {
            pkt.scale_x = 0.921875f * CLAMP_LOW_FIRST(fade - column, 0, 15) / CLAMP_LOW_FIRST(15 - column, 0, 15);
        }
        pkt.scale_y = 0.9375f * CLAMP_LOW_FIRST(fade - column, 0, 15) / CLAMP_LOW_FIRST(15 - column, 0, 15);
        pkt.rotation_z = (fade - column) * 65535 / (f32)(15 - column);
        if (!emb_paste_emblem_banks[emb_paste_state.bank].images || !emb_paste_emblem_banks[emb_paste_state.bank].images[i] ||
            !emb_paste_emblem_banks[emb_paste_state.bank].present[i]) {
            pkt.image = BMP_GAR_NO_DATA_2;
            SprToBuf(&pkt);
        } else {
            sprite_add_pixels(&pkt, 5, 64, 64, emb_paste_emblem_banks[emb_paste_state.bank].images[i]);
        }
    }
}

void emb_paste_draw_machine(PasteCam *cam) {
    Car work __attribute__((aligned(32)));

    if (emb_paste_garage[emb_paste_state.garage_slot].entrant.car < CAR_GARAGE) {
        car_draw(emb_paste_car, 0, emb_paste_car, 0, 1, 1.0f);
        if (emb_paste_count_emblems(emb_paste_record.emblems) && emb_paste_state.part_index == 0) {
            car_draw_main_model(emb_paste_car, 0, 1.0f);
        }
    } else {
        mem_util_set(&work, 0, sizeof(Car));
        work.flags |= CAR_FLAG_CUSTOM;
        work.parts = emb_paste_part_models;
        work.emblem_models = emb_paste_emblem_models;
        work.lod = CARLOD_HI;
        parts_set_color_record(&emb_paste_record);
        parts_draw_car(emb_paste_part_models, 0, 1.0f);
    }
}

/* Draws the selected part of the machine. Inferred helper: AX (disc GFZJ8P Rev C, fzD.customize.rel 0x90018560) keeps
 * this as a function of its own, and sets the level of detail and its local in one chained assignment. */
static inline void draw_part(void) {
    s8 lod;

    lod = emb_paste_car->lod = CARLOD_HI;
    if (emb_paste_car->flags & CAR_FLAG_CUSTOM) {
        void *first = NULL;
        void *second = NULL;
        Vec3 origin = {0.0f, 0.0f, 0.0f};
        switch (emb_paste_state.part_index) {
        case 0: parts_draw_body(emb_paste_car->parts, &first, &second, 0, 1.0f); break;
        case 1: parts_draw_cockpit(emb_paste_car->parts, &origin, 0, 1.0f); break;
        case 2: parts_draw_booster(emb_paste_car->parts, &origin, 0, 1.0f); break;
        }
    } else {
        if (emb_paste_state.part_index == 0) car_draw_main_model(emb_paste_car, 0, 1.0f);
        else if (emb_paste_car->kind == CAR_FSTING) objput_draw_model(emb_paste_car->lods[lod].models[emb_paste_state.part_index]);
        else if (emb_paste_car->kind == CAR_RAINP) objput_draw_model(emb_paste_car->lods[lod].models[emb_paste_state.part_index + 2]);
    }
}

/* REVIEW NOTE: F-Zero AX (disc GFZJ8P Rev C, fzD.customize.rel 0x900188CC) does not call the vector setter in its version of
 * this function, and its code here differs. The use of vec_set_xyz is inferred from GX's own code:
 * plain member stores leave 2 diff lines in the second camera. */
void emblem_paste_disp(void *context) {
    FontDrawPacket packet1;
    f32 projection[4][4];
    f32 matrix[3][4];
    PasteCam camera;
    u32 flags;
    S16Vec3 rot;

    C_MTXPerspective(projection, 55.0f, get_aspect_ratio(), 0.1f, 90000.0f);
    gx_cache_set_projection(projection, GX_PERSPECTIVE);
    emb_paste_setup_light();
    if ((BIT_TEST_MSB(emb_paste_state.state,
                6 /* PASTE_APPLY */) && emb_paste_state.slide_timer <= -15) || (BIT_TEST_MSB(emb_paste_state.prev_state,
                7 /* PASTE_PREVIEW */) && BIT_TEST_MSB(emb_paste_state.state, 6 /* PASTE_APPLY */))) {
        emb_projection_setup_machine(&emb_paste_work_record, &emb_paste_projection_work);
        emb_paste_projection_work.draw = emb_projection_draw_part_at_origin;
    } else {
        if (emb_paste_work_record.emblems[emb_paste_state.emblem_index].size_x != 0.0f &&
            emb_paste_work_record.emblems[emb_paste_state.emblem_index].size_y != 0.0f) {
            emb_paste_record.emblems[emb_paste_state.emblem_index].size_x =
                emb_paste_work_record.emblems[emb_paste_state.emblem_index].size_x;
            emb_paste_record.emblems[emb_paste_state.emblem_index].size_y =
                emb_paste_work_record.emblems[emb_paste_state.emblem_index].size_y;
        }
        emb_projection_setup_machine(&emb_paste_record, &emb_paste_projection_work);
        emb_paste_projection_work.draw = emb_projection_draw_part_placed;
    }
    SelS_DispPolygonBG(0);
    if (!(emb_paste_state.state & PASTE_PREVIEW)) {
        SelS_DispSpriteBG();
        if (emb_paste_state.state & PASTE_SELECT_PLACE) {
            flags = GUIDE_RETURN | GUIDE_ENTER;
            if (emb_paste_has_changes()) flags |= VERSION_SELECT(0x100000, 0x80000, 0x100000);
            if (BIT_TEST_MSB(emb_paste_record.emblems[emb_paste_state.emblem_index].flags, 0 /* EMBLEM_IN_USE */))
                flags |= VERSION_SELECT(0x20000, 0x10000, 0x20000);
            sels_disp_button_guide(flags);
        } else if (emb_paste_state.state & PASTE_APPLY) {
            sels_disp_button_guide(GUIDE_RETURN);
        } else if (emb_paste_state.state & PASTE_SELECT_EMBLEM) {
            sels_disp_button_guide(GUIDE_RETURN | GUIDE_ENTER | GUIDE_SELECT_SLOT);
        } else {
            sels_disp_button_guide(GUIDE_RETURN | GUIDE_ENTER);
        }
#if VERSION == VERSION_PAL
        if (emb_paste_state.state & PASTE_CONFIRM_REMOVE) {
            sels_disp_message_bar_full(emb_paste_remove_text[main_language]);
        } else {
            sels_disp_message_bar_full(emb_paste_get_state_text(main_language, emb_paste_state.state));
        }
#else
        sels_disp_message_bar_full(emb_paste_get_state_text(main_language, emb_paste_state.state));
#endif
        packet1 = sprite_default_packet;
        packet1.image = BMP_GAR_TOP;
        packet1.flags = SPRITE_TOP_LEFT;
        packet1.x = 95.0f;
        packet1.y = 17.0f;
        packet1.z = 10.0f;
        SprToBuf(&packet1);
    }
    if (emb_paste_state.slide_timer <= -15 || (emb_paste_state.state & PASTE_PREVIEW) || (emb_paste_state.state & PASTE_APPLY)) {
        rot = (S16Vec3){0, 0, 0};
        if (BIT_TEST_MSB(emb_paste_record.emblems[emb_paste_state.emblem_index].flags,
                0 /* EMBLEM_IN_USE */)) rot.y = emb_paste_record.emblems[emb_paste_state.emblem_index].rot.y;
        camera_setup_view_mtx((void *)&emb_paste_camera);
        mathutil_mtxA_from_mtxB();
        mathutil_mtxA_rotate_x(emb_paste_state.machine_rot.x);
        mathutil_mtxA_rotate_y(emb_paste_state.machine_rot.y);
        gxutil_load_pos_nrm_mtxA();
        mathutil_mtxA_to_mtx(matrix);
        if (BIT_TEST_MSB(emb_paste_state.state, 6 /* PASTE_APPLY */)) {
            if (emb_paste_state.slide_timer <= -15 || (emb_paste_state.prev_state & PASTE_PREVIEW)) {
                draw_part();
                mathutil_mtxA_from_mtx(matrix);
                gxutil_load_pos_nrm_mtxA();
                EmbProjectionDummyObjPutMain(&emb_paste_projection_work);
                if (!BIT_TEST_MSB(emb_paste_record.emblems[emb_paste_state.emblem_index].flags, 0 /* EMBLEM_IN_USE */)) {
                    vec_set_xyz(&camera.view.eye, 0.0f, 0.0f, 5.0f);
                    vec_set_xyz(&camera.view.target, 0.0f, 0.0f, 0.0f);
                    camera.roll = 0;
                    camera_setup_view_mtx((void *)&camera);
                    gxutil_load_pos_nrm_mtxA();
                    emb_projection_draw_preview(&emb_paste_work_record.emblems[emb_paste_state.emblem_index],
                        5.0f / emb_paste_camera.view.eye.z);
                }
            } else {
                customize_draw_emblem_paste_view(&emb_paste_record, &emb_paste_projection_work,
                    (Vec3){0.0f, 5.0f, -15.0f}, (Vec3){0.0f, 2.5f, -15.0f}, rot, emb_paste_state.slide_timer, 10.0f);
            }
        } else {
            s32 tick = emb_paste_state.slide_timer - 15;

            if (tick >= 0 && !(emb_paste_state.state & PASTE_APPLY)) {
                customize_draw_emblem_paste_view(&emb_paste_record, &emb_paste_projection_work,
                    (Vec3){0.0f, 5.0f, -15.0f}, (Vec3){0.0f, 2.5f, -15.0f}, rot, tick, 10.0f);
            } else {
                emb_paste_draw_machine(&emb_paste_camera);
                mathutil_mtxA_from_mtx(matrix);
                gxutil_load_pos_nrm_mtxA();
                EmbProjectionDummyObjPutMain(&emb_paste_projection_work);
            }
        }
    } else {
        rot = (S16Vec3){0, 0, 0};
        mathutil_mtxA_from_mtx(matrix);
        gxutil_load_pos_nrm_mtxA();
        if (BIT_TEST_MSB(emb_paste_record.emblems[emb_paste_state.emblem_index].flags, 0 /* EMBLEM_IN_USE */))
            rot.y = emb_paste_record.emblems[emb_paste_state.emblem_index].rot.y;
        customize_draw_emblem_paste_view(&emb_paste_record, &emb_paste_projection_work, (Vec3){0.0f, 5.0f, -15.0f},
            (Vec3){0.0f, 2.5f, -15.0f}, rot, emb_paste_state.slide_timer, 10.0f);
    }
    if (!(emb_paste_state.state & PASTE_LOAD)) {
        emb_paste_draw_machine_emblems();
        if (emb_paste_garage[emb_paste_state.garage_slot].flags & MACHINE_FROM_PARTS) emb_paste_draw_parts_list(main_language);
        else if (emb_paste_garage[emb_paste_state.garage_slot].car == CAR_FSTING ||
            emb_paste_garage[emb_paste_state.garage_slot].car == CAR_RAINP)
            emb_paste_draw_parts_list(main_language);
        emb_paste_draw_emblem_bank();
        emb_paste_draw_help();
        emb_paste_draw_confirm(&emb_paste_state);
    }
}

/* Draws the emblem list's page tab, the preview of the selected emblem and the button help in the language of the
 * game. */
void emb_paste_draw_help(void) {
    s16 x;
    FontDrawPacket packet;
#if VERSION == VERSION_PAL
    s16 rotate_x, camera_x, zoom_x, preview_x, size_x, paste_x;
#endif
    x = -(CLAMP_LOW_FIRST(emb_paste_state.slide_timer, -15, 0) * 62 + 930);
    packet = sprite_default_packet;
    packet.image = BMP_GAR_DATA_WAKU_E_4;
    packet.x = x + 82;
    packet.y = 354.0f;
    packet.z = 30.0f;
    packet.flags = SPRITE_CENTER;
    sprite_draw_nine_slice_tiled(&packet, 7, 0, 104, 104);
    if (emb_paste_state.bank < 3) {
        packet = sprite_default_packet;
        if (emb_paste_state.bank == 0) packet.image = BMP_GAR_SLOT_A;
        else if (emb_paste_state.bank == 1) packet.image = BMP_GAR_SLOT_B;
        else if (emb_paste_state.bank == 2) packet.image = BMP_GAR_SAMPLE;
        packet.x = x + 38;
        packet.y = 310.0f;
        packet.z = 20.0f;
        packet.flags = SPRITE_TOP_LEFT;
        SprToBuf(&packet);
    }
    if (emb_paste_state.state & (PASTE_PREVIEW | PASTE_APPLY)) {
        packet = sprite_default_packet;
        packet.x = x + 82;
        packet.y = 360.0f;
        packet.z = 20.0f;
        packet.flags = SPRITE_CENTER;
        packet.scale_x = 0.90625f;
        packet.scale_y = 0.9375f;
        sprite_add_pixels(&packet, 5, 64, 64, emb_paste_work_record.emblems[emb_paste_state.emblem_index].image);
    }
    packet = sprite_default_packet;
    packet.image = BMP_COM_WAKU;
    packet.x = x + 375;
    packet.y = 365.0f;
    packet.z = 30.0f;
    packet.flags = SPRITE_CENTER;
    sprite_draw_nine_slice_tiled(&packet, 7, 7, 468, 74);
    packet = sprite_default_packet;
    packet.image = BMP_COM_WAKU;
    packet.x = 143.0f + x;
    packet.y = 365.0f;
    packet.z = 20.0f;
    sprite_set_image_rect(&packet, BMP_COM_WAKU, 7, 22, 2, 2);
    packet.scale_x = 19.2999f;
    packet.flags = SPRITE_TOP_LEFT;
    SprToBuf(&packet);
    if (main_language == LANGUAGE_JAPANESE) {
        font_set_furigana_markup(1);
        font_set_z(0.01f);
        font_set_align(TEXT_LEFT | TEXT_MIDDLE);
        font_enable_flags(FONT_PROPORTIONAL);
        font_set_space_scale(0.5f);
        font_set_scale(0.75f, 0.75f);
        font_set_pos(x + 178, 351.0f);
        font_print(emb_paste_help_texts[0][main_language]);
        font_set_pos(x + 312, 351.0f);
        font_print(emb_paste_help_texts[1][main_language]);
        font_set_pos(x + 492, 387.0f);
        font_print(emb_paste_help_texts[2][main_language]);
        font_set_pos(x + 362, 387.0f);
        font_print(emb_paste_help_texts[3][main_language]);
        font_set_pos(x + 158, 387.0f);
        font_set_scale(0.6f, 0.7f);
        font_print(emb_paste_help_texts[4][main_language]);
        font_set_pos(x + 481, 351.0f);
        font_set_scale(0.75f, 0.75f);
        if (emb_paste_record.emblems[emb_paste_state.emblem_index].flags & EMBLEM_IN_USE)
            font_print(emb_paste_help_texts[6][main_language]);
        else
            font_print(emb_paste_help_texts[5][main_language]);
        font_set_furigana_markup(0);
    } else {
#if VERSION == VERSION_PAL
        switch (main_language) {
        case LANGUAGE_ENGLISH:
            rotate_x = 163;
            camera_x = 340;
            zoom_x = 521;
            preview_x = 432;
            size_x = 150;
            paste_x = 500;
            break;
        case LANGUAGE_FRENCH:
            rotate_x = 150;
            camera_x = 345;
            zoom_x = 537;
            preview_x = 467;
            size_x = 149;
            paste_x = 509;
            break;
        case LANGUAGE_GERMAN:
            rotate_x = 168;
            camera_x = 326;
            zoom_x = 521;
            preview_x = 432;
            size_x = 150;
            paste_x = 500;
            break;
        case LANGUAGE_SPANISH:
            rotate_x = 181;
            camera_x = 329;
            zoom_x = 538;
            preview_x = 440;
            size_x = 145;
            paste_x = 501;
            break;
        case LANGUAGE_ITALIAN:
            rotate_x = 182;
            camera_x = 342;
            zoom_x = 535;
            preview_x = 436;
            size_x = 148;
            paste_x = 498;
            break;
        }
#endif
        font_set_z(0.01f);
        font_set_align(TEXT_LEFT | TEXT_MIDDLE);
        font_enable_flags(FONT_PROPORTIONAL);
        font_set_space_scale(VERSION_SELECT(0.5f, 0.25f, 0.5f));
        font_set_scale(VERSION_SELECT(0.6f, 0.55f, 0.6f), VERSION_SELECT(0.6f, 0.55f, 0.6f));
        font_set_pos(VERSION_SELECT(x + 163, rotate_x + x, x + 163), 348.0f);
        font_print(emb_paste_help_texts[0][main_language]);
        font_set_pos(VERSION_SELECT(x + 340, camera_x + x, x + 340), 348.0f);
        font_print(emb_paste_help_texts[1][main_language]);
        font_set_pos(VERSION_SELECT(x + 521, zoom_x + x, x + 521), 384.0f);
        font_print(emb_paste_help_texts[2][main_language]);
        font_set_pos(VERSION_SELECT(x + 432, preview_x + x, x + 432), 384.0f);
        font_print(emb_paste_help_texts[3][main_language]);
        font_set_pos(VERSION_SELECT(x + 150, size_x + x, x + 150), 384.0f);
        font_print(emb_paste_help_texts[4][main_language]);
        font_set_pos(VERSION_SELECT(x + 500, paste_x + x, x + 500), 348.0f);
        if (emb_paste_record.emblems[emb_paste_state.emblem_index].flags & EMBLEM_IN_USE)
            font_print(emb_paste_help_texts[6][main_language]);
        else
            font_print(emb_paste_help_texts[5][main_language]);
    }
}

void emb_paste_setup_light(void) {
    GXLightObj light;
    Vec3 pos;
    GXColor color;
    f32 scale;

    mathutil_mtxA_from_mtxB();
    scale = 200.0f;
    mathutil_mtxA_tf_point_xyz(&pos, scale, scale, scale);
    light_load_spec(&pos);
    GXInitLightPos(&light, pos.x, pos.y, pos.z);
    GXInitLightDir(&light, pos.x, pos.y, pos.z);
    GXInitLightSpot(&light, 0.0f, GX_SP_OFF);
    color = (GXColor){255, 255, 255, 255};
    GXInitLightColor(&light, color);
    GXInitLightDistAttn(&light, 0.0f, 0.0f, GX_DA_OFF);
    light_load_obj(&light, 1);
    light_set_mask(1);
    scale = 0.6f;
    av_material_set_ambient_color(scale, scale, scale);
}

s16 emb_paste_count_emblems(MachineEmblem *emblem) {
    s16 i;
    s16 count = 0;
    i = 0;

    while (i < 4) {
        if (emblem->flags & EMBLEM_IN_USE) {
            count++;
        }
        emblem++;
        i++;
    }
    return count;
}

/* copies one card entry's 0x2000-byte block into a new allocation of its bank */
/* REVIEW NOTE: inferred helper. Retail .data has the file name literal ahead of the row states defined below, so a
 * function that names the file was compiled before them; only its copies inlined through copy_row are left. */
static void emb_paste_copy_entry(s32 row, u8 i) {
    emb_paste_emblem_banks[row].images[i] =
        alloc_from_heap(__OSCurrHeap, 0x2000, "emb_paste_editor.c", VERSION_SELECT(0x61B, 0x661, 0x601));
    mem_util_copy(emb_paste_emblem_banks[row].images[i], memcard_files[row][i].info, 0x2000);
    emb_paste_emblem_banks[row].present[i] = 1;
}

/* card row `row`: on its first pass memcard_request_file_list(row, MEMCARD_LIST_EMBLEMS); once memcard_has_succeeded reports done, copies each
 * memcard_files entry's 0x2000-byte block into a new allocation and stores the clamped count; returns the
 * row's next state */
static inline u8 copy_row(s32 row, u8 *state) {
    u8 i;
    u8 count;
    u8 next;

    if (memcard_is_card_inserted(row) != 0) {
        if (*state == 0) {
            memcard_request_file_list(row, MEMCARD_LIST_EMBLEMS);
            *state = 1;
            next = 1;
        } else if (memcard_has_succeeded() != 0 && *state == 1) {
            count = 0;
            for (i = 0; i < 128; i++) {
                if (memcard_files[row][i].size == 0 || memcard_files[row][i].info == NULL) {
                    emb_paste_emblem_banks[row].images[i] = NULL;
                } else {
                    emb_paste_copy_entry(row, i);
                    count++;
                }
            }
            emb_paste_emblem_banks[row].count = CLAMP_LOW_FIRST(count, 9, 128);
            *state = 2;
            next = 2;
        } else {
            emb_paste_emblem_banks[row].count = 9;
            return 2;
        }
        return next;
    } else {
        return 2;
    }
}

/* the two card rows' load states */
static u8 emb_paste_card_load_states[2] = {0, 0};

void emb_paste_update_load(void) {
    if (emb_paste_load_lists_started == 0) {
        memcard_init_file_lists();
        emb_paste_load_lists_started = 1;
    } else if (memcard_get_busy_slots() == 0) {
        if (emb_paste_card_load_states[0] < 2) {
            emb_paste_card_load_states[0] = copy_row(0, &emb_paste_card_load_states[0]);
        } else if (emb_paste_card_load_states[1] < 2) {
            emb_paste_card_load_states[1] = copy_row(1, &emb_paste_card_load_states[1]);
        } else if (emb_paste_load_lists_freed == 0) {
            memcard_free_file_lists();
            emb_paste_load_lists_freed = 1;
        } else {
            emb_paste_card_load_states[1] = 0;
            emb_paste_card_load_states[0] = 0;
            emb_paste_state.state = PASTE_SELECT_PLACE;
            emb_paste_load_lists_started = 0;
            emb_paste_load_lists_freed = 0;
            emb_projection_enable_draw();
        }
    }
}

/* Same count as emb_paste_count_emblems above, from a MachineRecord. */
static inline s16 count_used(MachineRecord *record) {
    s16 i;
    s16 count = 0;

    for (i = 0; i < 4; i++) {
        if (record->emblems[i].flags & EMBLEM_IN_USE) {
            count++;
        }
    }
    return count;
}

void emb_paste_update_select_place(void) {
    u8 sel;
    u32 idx;

    emb_paste_select_progress += 0.01f;

    if (PAD_BIT(pad_buttons[emb_paste_state.port].pressed.buttons, PAD_Z)) {
        emb_paste_state.prev_state = emb_paste_state.state;
        emb_paste_state.state = PASTE_PREVIEW;
        emb_paste_camera_target = emb_paste_camera;
    }

    if (PAD_BIT(pad_buttons[emb_paste_state.port].repeat.analog, PAD_STICK_LEFT) ||
        PAD_BIT(pad_buttons[emb_paste_state.port].repeat.buttons, PAD_LEFT)) {
        sel = emb_paste_state.emblem_index;
        emb_paste_state.emblem_index = CLAMP_LOW_FIRST(emb_paste_state.emblem_index - 1, 0, 3);
        if (sel != emb_paste_state.emblem_index) {
            emb_paste_select_progress = 0.01f;
            sound_se_play(SE_MENU_MOVE);
        }
    }

    if (PAD_BIT(pad_buttons[emb_paste_state.port].repeat.analog, PAD_STICK_RIGHT) ||
        PAD_BIT(pad_buttons[emb_paste_state.port].repeat.buttons, PAD_RIGHT)) {
        sel = emb_paste_state.emblem_index;
        emb_paste_state.emblem_index = CLAMP_LOW_FIRST(emb_paste_state.emblem_index + 1, 0, 3);
        if (sel != emb_paste_state.emblem_index) {
            emb_paste_select_progress = 0.05f;
            sound_se_play(SE_MENU_MOVE);
        }
    }

    emb_paste_select_progress = CLAMP_LOW_FIRST(emb_paste_select_progress, 0.0f, 1.0f);

    if (emb_paste_record.emblems[emb_paste_state.emblem_index].flags & EMBLEM_IN_USE) {
        emb_paste_state.part_index = emb_paste_record.emblems[emb_paste_state.emblem_index].part;
    }

    if (PAD_BIT(pad_buttons[emb_paste_state.port].pressed.buttons, PAD_A)) {
        sound_se_play(SE_MENU_DECIDE);
#if VERSION != VERSION_JPN
        mem_util_set(&emb_paste_work_record, 0, 0x8180);
#endif
        idx = emb_paste_state.emblem_index;
        if (emb_paste_record.emblems[idx].flags & EMBLEM_IN_USE) {
            mem_util_copy(&emb_paste_work_record.emblems[idx], &emb_paste_record.emblems[idx], sizeof(MachineEmblem));
            emb_paste_state.state = PASTE_APPLY;
            emb_paste_state.prev_state = 0;
            emb_paste_copy_part_emblems(emb_paste_state.emblem_index, emb_paste_state.part_index, emb_paste_record.emblems,
                emb_paste_work_record.emblems);
            idx = emb_paste_state.emblem_index;
            emb_paste_emblem_view.view = emb_paste_work_record.emblems[idx].view;
            emb_paste_state.machine_rot = emb_paste_work_record.emblems[idx].rot;
        } else if (emb_paste_garage[emb_paste_state.garage_slot].entrant.part_count > 1) {
            emb_paste_state.state = PASTE_SELECT_PART;
        } else {
            emb_paste_state.state = PASTE_SELECT_EMBLEM;
            emb_paste_get_facing_mask_params(0, emb_paste_state.part_index, emb_paste_car->kind,
                &emb_paste_work_record.emblems[emb_paste_state.emblem_index].facing_mask_scale,
                &emb_paste_work_record.emblems[emb_paste_state.emblem_index].facing_mask_offset);
        }
    }

    if (PAD_BIT(pad_buttons[emb_paste_state.port].pressed.buttons, PAD_Y) && emb_paste_has_changes() != 0) {
        sound_se_play(SE_MENU_CANCEL);
        emb_paste_state.state = PASTE_SAVE;
        emb_paste_dialog_no_selected = 1;
        emb_paste_confirm_step = PASTE_CONFIRM_SAVE;
    }

    if (PAD_BIT(pad_buttons[emb_paste_state.port].pressed.buttons, PAD_B)) {
        sound_se_play(SE_MENU_CANCEL);
        emb_paste_state.state = PASTE_SAVE;
        emb_paste_dialog_no_selected = 1;
        if (emb_paste_has_changes() != 0) {
            emb_paste_confirm_step = PASTE_CONFIRM_SAVE_AND_LEAVE;
        } else {
            emb_paste_confirm_step = PASTE_CONFIRM_LEAVE;
        }
    }

    if (PAD_BIT(pad_buttons[emb_paste_state.port].pressed.buttons, PAD_X)) {
        if (emb_paste_record.emblems[emb_paste_state.emblem_index].flags & EMBLEM_IN_USE) {
            if ((emb_paste_state.prev_state & PASTE_CONFIRM_REMOVE) && (s32)emb_paste_state.answer_yes != 0) {
                emb_paste_record.entrant.emblem_count = count_used(&emb_paste_record);
                sound_se_play(SE_MENU_MOVE);
                mem_util_set(&emb_paste_record.emblems[emb_paste_state.emblem_index], 0, sizeof(MachineEmblem));
                mem_util_set(&emb_paste_work_record.emblems[emb_paste_state.emblem_index], 0, sizeof(MachineEmblem));
                emb_projection_init(&emb_paste_projection_work, 1);
                emb_paste_state.changed[emb_paste_state.emblem_index] = 1;
            } else {
                emb_paste_state.prev_state = emb_paste_state.state;
                emb_paste_state.state = PASTE_CONFIRM_REMOVE;
            }
        }
        emb_paste_state.answer_yes = 0;
    }
}

void emb_paste_update_select_part(void) {
    if (PAD_BIT(pad_buttons[emb_paste_state.port].pressed.buttons, PAD_Z)) {
        emb_paste_state.prev_state = emb_paste_state.state;
        emb_paste_state.state = PASTE_PREVIEW;
    }
    /* step part_index down or up, wrapping at emb_paste_record.entrant.part_count */
    if (PAD_BIT(pad_buttons[emb_paste_state.port].repeat.buttons, PAD_UP) ||
        PAD_BIT(pad_buttons[emb_paste_state.port].repeat.analog, PAD_STICK_UP)) {
        emb_paste_state.part_index = (emb_paste_state.part_index - 1 + emb_paste_record.entrant.part_count) %
                                          emb_paste_record.entrant.part_count;
        sound_se_play(SE_MENU_MOVE);
    }
    if (PAD_BIT(pad_buttons[emb_paste_state.port].repeat.buttons, PAD_DOWN) ||
        PAD_BIT(pad_buttons[emb_paste_state.port].repeat.analog, PAD_STICK_DOWN)) {
        emb_paste_state.part_index = (emb_paste_state.part_index + 1) % emb_paste_record.entrant.part_count;
        sound_se_play(SE_MENU_MOVE);
    }
    emb_paste_state.part_index = emb_paste_state.part_index > emb_paste_record.entrant.part_count - 1 ? 0
                                      : emb_paste_state.part_index < 0 ? emb_paste_record.entrant.part_count - 1
                                                                             : emb_paste_state.part_index;
    if (PAD_BIT(pad_buttons[emb_paste_state.port].pressed.buttons, PAD_A)) {
        sound_se_play(SE_MENU_DECIDE);
        emb_paste_state.state = PASTE_SELECT_EMBLEM;
        if (BIT_TEST_MSB(emb_paste_car->flags, 5)) {
            emb_paste_get_facing_mask_params(5, emb_paste_state.part_index,
                       emb_paste_garage[emb_paste_state.garage_slot].parts[emb_paste_state.part_index].id,
                       &emb_paste_work_record.emblems[emb_paste_state.emblem_index].facing_mask_scale,
                       &emb_paste_work_record.emblems[emb_paste_state.emblem_index].facing_mask_offset);
        } else {
            emb_paste_get_facing_mask_params(0, emb_paste_state.part_index, emb_paste_car->kind,
                       &emb_paste_work_record.emblems[emb_paste_state.emblem_index].facing_mask_scale,
                       &emb_paste_work_record.emblems[emb_paste_state.emblem_index].facing_mask_offset);
        }
    }
    if (PAD_BIT(pad_buttons[emb_paste_state.port].pressed.buttons, PAD_B)) {
        sound_se_play(SE_MENU_CANCEL);
        emb_paste_state.state = PASTE_SELECT_PLACE;
    }
}

static inline void emb_paste_set_state(PasteState *q, u32 state) {
 q->prev_state = q->state;
 q->state = state;
 emb_paste_state.answer_yes = 0;
}
void emb_paste_update_remove_confirm(void) {
    if (PAD_BIT(pad_buttons[emb_paste_state.port].repeat.analog, PAD_STICK_LEFT) ||
        PAD_BIT(pad_buttons[emb_paste_state.port].repeat.buttons, PAD_LEFT)) {
        if ((s32)emb_paste_state.answer_yes == 0)
            sound_se_play(SE_MENU_MOVE);
        emb_paste_state.answer_yes = 1;
    }
    if (PAD_BIT(pad_buttons[emb_paste_state.port].repeat.analog, PAD_STICK_RIGHT) ||
        PAD_BIT(pad_buttons[emb_paste_state.port].repeat.buttons, PAD_RIGHT)) {
        if ((s32)emb_paste_state.answer_yes == 1)
            sound_se_play(SE_MENU_MOVE);
        emb_paste_state.answer_yes = 0;
    }
    if (PAD_BIT(pad_buttons[emb_paste_state.port].pressed.buttons, PAD_B) ||
        (PAD_BIT(pad_buttons[emb_paste_state.port].pressed.buttons, PAD_A) && (s32)emb_paste_state.answer_yes == 0)) {
        if (PAD_BIT(pad_buttons[emb_paste_state.port].pressed.buttons, PAD_A))
            sound_se_play(SE_MENU_DECIDE);
        else
            sound_se_play(SE_MENU_CANCEL);
        emb_paste_state.answer_yes = 0;
        emb_paste_state.state = PASTE_SELECT_PLACE;
    }
    if (PAD_BIT(pad_buttons[emb_paste_state.port].pressed.buttons, PAD_A) && (s32)emb_paste_state.answer_yes != 0) {
        sound_se_play(SE_MENU_DECIDE);
        if (emb_paste_record.emblems[emb_paste_state.emblem_index].flags & EMBLEM_IN_USE)
            emb_paste_state.changed[emb_paste_state.emblem_index] = 1;
        mem_util_set(&emb_paste_record.emblems[emb_paste_state.emblem_index], 0, sizeof(MachineEmblem));
        mem_util_set(&emb_paste_work_record.emblems[emb_paste_state.emblem_index], 0, sizeof(MachineEmblem));
        emb_paste_set_state(&emb_paste_state, PASTE_SELECT_PLACE);
    }
}

void emb_paste_update_select_emblem(void) {
    if (emb_paste_state.bank_column + emb_paste_state.bank_scroll + 1 > emb_paste_emblem_banks[emb_paste_state.bank].count) {
        emb_paste_state.bank_scroll =
            CLAMP_LOW_FIRST(emb_paste_state.bank_scroll - 1, 0, emb_paste_emblem_banks[emb_paste_state.bank].count - 1);
    }
    if (PAD_BIT(pad_buttons[emb_paste_state.port].pressed.buttons, PAD_Z)) {
        emb_paste_state.prev_state = emb_paste_state.state;
        emb_paste_state.state = PASTE_PREVIEW;
    }
    if (PAD_BIT(pad_buttons[emb_paste_state.port].repeat.buttons, PAD_LEFT) ||
        PAD_BIT(pad_buttons[emb_paste_state.port].repeat.analog, PAD_STICK_LEFT)) {
        if (emb_paste_state.bank_column == 0) {
            if (emb_paste_state.bank_scroll != 0) {
                emb_paste_state.right_arrow_timer = 10;
                emb_paste_state.left_arrow_timer = 0;
                emb_paste_state.bank_scroll--;
                sound_se_play(SE_MENU_MOVE);
            }
        } else {
            emb_paste_state.bank_column--;
            sound_se_play(SE_MENU_MOVE);
        }
    }
    if (PAD_BIT(pad_buttons[emb_paste_state.port].repeat.buttons, PAD_RIGHT) ||
        PAD_BIT(pad_buttons[emb_paste_state.port].repeat.analog, PAD_STICK_RIGHT)) {
        if (emb_paste_state.bank_column > 7) {
            if (emb_paste_state.bank_scroll + 9 < emb_paste_emblem_banks[emb_paste_state.bank].count) {
                emb_paste_state.left_arrow_timer = 10;
                emb_paste_state.right_arrow_timer = 0;
                emb_paste_state.bank_scroll++;
                sound_se_play(SE_MENU_MOVE);
            }
        } else {
            emb_paste_state.bank_column++;
            sound_se_play(SE_MENU_MOVE);
        }
    }
    if (PAD_BIT(pad_buttons[emb_paste_state.port].repeat.analog, PAD_TRIGGER_L)) {
        emb_paste_state.bank = (emb_paste_state.bank + 2) % 3;
        sound_se_play(SE_MENU_MOVE);
    }
    if (PAD_BIT(pad_buttons[emb_paste_state.port].repeat.analog, PAD_TRIGGER_R)) {
        emb_paste_state.bank = (emb_paste_state.bank + 1) % 3;
        sound_se_play(SE_MENU_MOVE);
    }
    if (PAD_BIT(pad_buttons[emb_paste_state.port].pressed.buttons, PAD_A)) {
        if (emb_paste_emblem_banks[emb_paste_state.bank].images != NULL) {
            if (emb_paste_emblem_banks[emb_paste_state.bank].images[emb_paste_state.bank_scroll + emb_paste_state.bank_column] !=
                    NULL &&
                emb_paste_emblem_banks[emb_paste_state.bank].present[emb_paste_state.bank_scroll + emb_paste_state.bank_column] !=
                    0) {
                sound_se_play(SE_MENU_DECIDE);
                emb_paste_state.prev_state = 0;
                emb_paste_state.state = PASTE_APPLY;
                emb_paste_work_record.emblems[emb_paste_state.emblem_index].flags |= EMBLEM_IN_USE;
                emb_paste_camera.view.eye.z = 5.0f;
                emb_paste_camera.view.eye.x = 0.0f;
                emb_paste_camera.view.eye.y = 0.0f;
                emb_paste_camera.view.target.x = 0.0f;
                emb_paste_camera.view.target.y = 0.0f;
                emb_paste_camera.view.target.z = 0.0f;
                emb_paste_emblem_view.view.eye.x = 0.0f;
                emb_paste_emblem_view.view.eye.y = 0.0f;
                emb_paste_emblem_view.view.eye.z = 5.0f;
                emb_paste_emblem_view.view.target.x = 0.0f;
                emb_paste_emblem_view.view.target.y = 0.0f;
                emb_paste_emblem_view.view.target.z = 0.0f;
                emb_paste_state.machine_rot.x = 0x3FFF;
                emb_paste_state.machine_rot.y = 0;
                emb_paste_work_record.emblems[emb_paste_state.emblem_index].rot = emb_paste_state.machine_rot;
                emb_paste_work_record.emblems[emb_paste_state.emblem_index].size_x =
                    emb_paste_work_record.emblems[emb_paste_state.emblem_index].size_y = 0.35f;
                emb_paste_work_record.emblems[emb_paste_state.emblem_index].view = emb_paste_camera.view;
                emb_paste_work_record.emblems[emb_paste_state.emblem_index].part = emb_paste_state.part_index;
                mem_util_copy(emb_paste_work_record.emblems[emb_paste_state.emblem_index].image,
                    emb_paste_emblem_banks[emb_paste_state.bank]
                        .images[emb_paste_state.bank_scroll + emb_paste_state.bank_column],
                    0x2000);
                emb_paste_copy_part_emblems(emb_paste_state.emblem_index, emb_paste_state.part_index, emb_paste_record.emblems,
                    emb_paste_work_record.emblems);
            }
        }
    }
    if (PAD_BIT(pad_buttons[emb_paste_state.port].pressed.buttons, PAD_B)) {
        sound_se_play(SE_MENU_CANCEL);
        if (!BIT_TEST_MSB(emb_paste_record.flags, 1 /* MACHINE_FROM_PARTS */)) {
            emb_paste_state.state = PASTE_SELECT_PLACE;
        } else {
            emb_paste_state.state = PASTE_SELECT_PART;
        }
    }
}

void emb_paste_update_overwrite_confirm(void) {
    if (PAD_BIT(pad_buttons[emb_paste_state.port].repeat.analog, PAD_STICK_LEFT)) {
        emb_paste_state.answer_yes = 1;
        sound_se_play(SE_MENU_MOVE);
    }
    if (PAD_BIT(pad_buttons[emb_paste_state.port].repeat.analog, PAD_STICK_RIGHT)) {
        emb_paste_state.answer_yes = 0;
        sound_se_play(SE_MENU_MOVE);
    }
    if (PAD_BIT(pad_buttons[emb_paste_state.port].pressed.buttons,
            PAD_B) || (PAD_BIT(pad_buttons[emb_paste_state.port].pressed.buttons, PAD_A) && (s32)emb_paste_state.answer_yes == 0)) {
        if (PAD_BIT(pad_buttons[emb_paste_state.port].pressed.buttons, PAD_A)) {
            sound_se_play(SE_MENU_DECIDE);
        } else {
            sound_se_play(SE_MENU_CANCEL);
        }
        emb_paste_state.changed[emb_paste_state.emblem_index] = 0;
    } else if (PAD_BIT(pad_buttons[emb_paste_state.port].pressed.buttons, PAD_A) && (s32)emb_paste_state.answer_yes != 0) {
        sound_se_play(SE_MENU_DECIDE);
    }
}

static inline void emb_paste_update_emblem_count(void) {
    s16 i;
    s16 n = 0;
    for (i = 0; i < 4; i++) {
        if (emb_paste_record.emblems[i].flags & EMBLEM_IN_USE) {
            n++;
        }
    }
    emb_paste_record.entrant.emblem_count = n;
}

/* REVIEW NOTE: F-Zero AX (disc GFZJ8P Rev C, fzD.customize.rel 0x9001B01C) does not call the vector setter in its version of
 * this function, and its code here differs. The use of vec_set_xyz is inferred from GX's own code: the
 * first call writes the eye z back unchanged, and plain member stores leave 24 diff lines. */
void emb_paste_update_apply(void) {
    MachineEmblem *cur;
    MachineEmblem *work;
    u8 active;
    s32 n;

    cur = &emb_paste_record.emblems[emb_paste_state.emblem_index];
    work = &emb_paste_work_record.emblems[emb_paste_state.emblem_index];
    active = BIT_TEST_MSB(cur->flags, 0);

    if (BIT_TEST_MSB(emb_paste_state.prev_state, 7 /* PASTE_PREVIEW */) && emb_paste_blend < 1.0f) {
        emb_paste_state.machine_rot.x =
            emb_paste_state.machine_rot.x + emb_paste_blend * (emb_paste_rot_target.x - emb_paste_state.machine_rot.x);
        emb_paste_state.machine_rot.y =
            emb_paste_state.machine_rot.y + emb_paste_blend * (emb_paste_rot_target.y - emb_paste_state.machine_rot.y);
        emb_paste_camera.view.eye.z =
            emb_paste_camera.view.eye.z + emb_paste_blend * (emb_paste_camera_target.view.eye.z - emb_paste_camera.view.eye.z);
        mathutil_vec_lerp(
            &emb_paste_emblem_view.view.eye, &emb_paste_camera_target.view.eye, &emb_paste_emblem_view.view.eye, emb_paste_blend);
        mathutil_vec_lerp(&emb_paste_emblem_view.view.target, &emb_paste_camera_target.view.target,
            &emb_paste_emblem_view.view.target, emb_paste_blend);
        vec_set_xyz(&emb_paste_camera.view.eye, emb_paste_emblem_view.view.eye.x, emb_paste_emblem_view.view.eye.y,
            emb_paste_camera.view.eye.z);
        vec_set_xyz(&emb_paste_camera.view.target, emb_paste_emblem_view.view.target.x, emb_paste_emblem_view.view.target.y,
            emb_paste_emblem_view.view.target.z);
        emb_paste_blend = CLAMP_LOW_FIRST(emb_paste_blend + 0.1f, 0.0f, 1.0f);
        return;
    }

    if ((pad_buttons[emb_paste_state.port].pressed.buttons >> PAD_Z) & 1) {
        emb_paste_blend = 0.0f;
        emb_paste_state.prev_state = emb_paste_state.state;
        emb_paste_state.state = PASTE_PREVIEW;
        emb_paste_camera_target = emb_paste_camera;
        emb_paste_rot_target = emb_paste_state.machine_rot;
        return;
    }

    emb_paste_update_camera();
    if ((pad_buttons[emb_paste_state.port].pressed.buttons >> PAD_A) & 1) {
        sound_se_play(SE_MENU_DECIDE);
        if (active) {
            mem_util_set(cur, 0, sizeof(MachineEmblem));
            emb_paste_update_emblem_count();
        } else {
            cur->flags = EMBLEM_IN_USE;
            mem_util_copy(cur, work, sizeof(MachineEmblem));
            emb_paste_update_emblem_count();
        }
    }

    if ((pad_buttons[emb_paste_state.port].pressed.buttons >> PAD_B) & 1) {
        MachineEmblem *saved = &emb_paste_garage[emb_paste_state.garage_slot].emblems[emb_paste_state.emblem_index];
        sound_se_play(SE_MENU_CANCEL);
        if (active) {
            mem_util_set(cur, 0, sizeof(MachineEmblem));
            emb_paste_state.changed[emb_paste_state.emblem_index] = 0;
            mem_util_copy(cur, work, sizeof(MachineEmblem));
            cur->flags |= EMBLEM_IN_USE;
            emb_paste_state.state = PASTE_SELECT_PLACE;
            emb_paste_state.changed[emb_paste_state.emblem_index] = 1;
            emb_paste_update_emblem_count();
        } else {
            mem_util_set(work, 0, sizeof(MachineEmblem));
            mem_util_set(cur, 0, sizeof(MachineEmblem));
            if (saved->flags & EMBLEM_IN_USE) {
                emb_paste_state.changed[emb_paste_state.emblem_index] = 1;
                emb_paste_state.state = PASTE_SELECT_PLACE;
            } else {
                emb_paste_state.changed[emb_paste_state.emblem_index] = 0;
                emb_paste_state.state = PASTE_SELECT_EMBLEM;
            }
            camera_setup_view_mtx((void *)&emb_paste_emblem_view);
        }
    } else {
        s16 dir;
        MachineEmblem *emblem = &emb_paste_work_record.emblems[emb_paste_state.emblem_index];
        f32 step;
        s16 held;
        step = 0.0f;
        held = emb_paste_state.size_hold;
        dir = 0;
        if (PAD_BIT(pad_buttons[emb_paste_state.port].held.buttons, PAD_X)) {
            dir = 1;
        }
        if (PAD_BIT(pad_buttons[emb_paste_state.port].held.buttons, PAD_Y)) {
            dir = -1;
        }
        if (dir) {
            n = held + 1;
            emb_paste_state.size_hold = CLAMP_LOW_FIRST(n, 0, 255);
        } else {
            emb_paste_state.size_hold = 0;
        }
        step += 0.0005f * dir;
        if (emb_paste_state.size_hold >= 15) {
            step += 0.002f * dir;
        }
        if (emb_paste_state.size_hold >= 30) {
            step += 0.005f * dir;
        }
        emblem->size_x = CLAMP_LOW_FIRST(emblem->size_x + step, 0.05f, 0.35f);
        emblem->size_y = CLAMP_LOW_FIRST(emblem->size_y + step, 0.05f, 0.35f);
        if (!active) {
            MachineEmblem *out = &emb_paste_work_record.emblems[emb_paste_state.emblem_index];
            out->rot = emb_paste_state.machine_rot;
            out->view = emb_paste_emblem_view.view;
            camera_setup_view_mtx((void *)&emb_paste_camera);
        }
    }
}

/* Handles the "leave" and "save" questions of the paste editor and runs the memory card save that follows. */
void emb_paste_update_save(void) {
    s32 idx;
    s16 count;
    u8 j;
    u16 v;
    u16 *btn;

    if (custom_memcard_is_busy() != 0) {
        return;
    }
    if (emb_paste_confirm_step != PASTE_CONFIRM_NONE) {
        idx = customize_state.controller;
        if (emb_paste_confirm_step == PASTE_CONFIRM_LEAVE) {
            emb_paste_confirm_step = PASTE_CONFIRM_NONE;
            emb_paste_state.state |= PASTE_FINISH;
            return;
        }
        if ((pad_buttons[idx].repeat.buttons & (1 << PAD_LEFT)) || (pad_buttons[idx].repeat.analog & (1 << PAD_STICK_LEFT))) {
            emb_paste_dialog_no_selected = 0;
            sound_se_play(SE_DIALOG_MOVE);
        }
        if (((pad_buttons[idx].repeat.buttons >> PAD_RIGHT) & 1) || ((pad_buttons[idx].repeat.analog >> PAD_STICK_RIGHT) & 1)) {
            emb_paste_dialog_no_selected = 1;
            sound_se_play(SE_DIALOG_MOVE);
        }
        btn = &pad_buttons[idx].pressed.buttons;
        if ((*btn >> PAD_B) & 1) {
            emb_paste_dialog_no_selected = 1;
        }
        v = *btn;
        if (((v >> 8) & 1) || ((v >> 9) & 1)) {
            if (emb_paste_confirm_step == PASTE_CONFIRM_SAVE) {
                if (emb_paste_dialog_no_selected == 0) {
                    sound_se_play(SE_MENU_DECIDE);
                    emb_paste_state_after_save = PASTE_SELECT_PLACE;
                } else {
                    sound_se_play(SE_MENU_CANCEL);
                    emb_paste_state.state = PASTE_SELECT_PLACE;
                }
                emb_paste_confirm_step = PASTE_CONFIRM_NONE;
            } else if (emb_paste_confirm_step == PASTE_CONFIRM_SAVE_AND_LEAVE) {
                if (emb_paste_dialog_no_selected == 0) {
                    sound_se_play(SE_MENU_DECIDE);
                    emb_paste_state_after_save = PASTE_FINISH;
                    emb_paste_confirm_step = PASTE_CONFIRM_NONE;
                } else {
                    sound_se_play(SE_MENU_CANCEL);
                    emb_paste_confirm_step = PASTE_CONFIRM_DISCARD;
                }
            } else if (emb_paste_confirm_step == PASTE_CONFIRM_DISCARD) {
                if (emb_paste_dialog_no_selected == 0) {
                    sound_se_play(SE_MENU_DECIDE);
                    emb_paste_state.state |= PASTE_FINISH;
                } else {
                    sound_se_play(SE_MENU_CANCEL);
                    emb_paste_state.state = PASTE_SELECT_PLACE;
                }
                emb_paste_confirm_step = PASTE_CONFIRM_NONE;
            }
        } else {
            customize_draw_dialog_panel();
            customize_draw_dialog_yes_no(&emb_paste_dialog_no_selected);
            if (emb_paste_confirm_step == PASTE_CONFIRM_SAVE) {
                customize_draw_dialog_text(0xDC, emb_paste_confirm_save_texts[main_language]);
            } else if (emb_paste_confirm_step == PASTE_CONFIRM_SAVE_AND_LEAVE) {
                customize_draw_dialog_text(0xDC, emb_paste_confirm_save_return_texts[main_language]);
            } else if (emb_paste_confirm_step == PASTE_CONFIRM_DISCARD) {
                customize_draw_dialog_text(0xDC, emb_paste_confirm_discard_texts[main_language]);
            }
        }
    } else if (emb_paste_save_started == 0) {
        mem_util_copy(&emb_paste_work_record, &emb_paste_garage[emb_paste_state.garage_slot], sizeof(MachineRecord));
        count = count_used(&emb_paste_record);
        emb_paste_garage[emb_paste_state.garage_slot].entrant.emblem_count = count;
        emb_paste_record.entrant.emblem_count = count;
        for (j = 0; j < 4; j++) {
            mem_util_copy(&emb_paste_garage[emb_paste_state.garage_slot].emblems[j], &emb_paste_record.emblems[j],
                        sizeof(MachineEmblem));
        }
        custom_memcard_init(emb_paste_state.main_event_manager, emb_paste_state.draw_event_manager);
        custom_memcard_request_save(emb_paste_garage, emb_paste_state.card_slot);
        emb_paste_save_started = 1;
    } else if (emb_paste_save_polled != 0) {
        if (memcard_has_error() != 0) {
            mem_util_copy(&emb_paste_garage[emb_paste_state.garage_slot], &emb_paste_work_record, sizeof(MachineRecord));
        } else {
            emb_paste_clear_changes();
        }
        custom_memcard_exit();
        emb_paste_save_started = 0;
        emb_paste_save_polled = 0;
        if (emb_paste_state_after_save == 0x800000) {
            emb_paste_state.state |= PASTE_FINISH;
        } else {
            emb_paste_state.state = emb_paste_state_after_save;
        }
    } else {
#ifdef __MWERKS__
        CustomMemcardMain(); /* the original passes no argument */
#else
        CustomMemcardMain(NULL);
#endif
        emb_paste_save_polled = 1;
    }
}

void emb_paste_update_finish(void) {
    if (emb_paste_state.slide_timer == 0xf) {
        fade_begin(SCREEN_FADE_OUT, 0xf, emb_paste_state.draw_event_manager);
    } else if (emb_paste_state.slide_timer == 0) {
        emb_projection_disable_draw();
        if (emb_paste_pending_submode != -1) {
            event_set_manager(emb_paste_state.draw_event_manager);
            event_remove(emb_paste_state.disp_event);
            emb_paste_state.disp_event = -1;
            mode_next_submode = emb_paste_pending_submode;
            emb_paste_pending_submode = -1;
        } else {
            emb_paste_pending_submode = SMD_CUST_GARAGE;
        }
    }
}

void emb_paste_update_preview(void) {
    u16 *p;

    emb_paste_update_camera();
    /* pad_buttons is four 0x14-byte pad records; step over the button words (10 u16 per record). */
    p = &pad_buttons[0].pressed.buttons;
    if (PAD_BIT(p[emb_paste_state.port * 10], PAD_Z) || PAD_BIT(p[emb_paste_state.port * 10], PAD_B)) {
        sound_se_play(SE_MENU_CANCEL);
        emb_paste_state.state = emb_paste_state.prev_state;
        emb_paste_state.prev_state = PASTE_PREVIEW;
    }
}

int emb_paste_has_changes(void) {
    u8 i;

    for (i = 0; i < 4; i++) {
        if (emb_paste_state.changed[i] != 0) {
            return 1;
        }
    }
    return 0;
}

void emb_paste_clear_changes(void) {
    emb_paste_state.changed[0] = 0;
    emb_paste_state.changed[1] = 0;
    emb_paste_state.changed[2] = 0;
    emb_paste_state.changed[3] = 0;
}

void emb_paste_copy_part_emblems(s16 skip_index, s16 part, MachineEmblem *src, MachineEmblem *dst) {
    u8 i;

    for (i = 0; i < 4; i++) {
        if (skip_index != i) {
            if (src[i].part == part) {
                if (src[i].flags & EMBLEM_IN_USE) {
                    mem_util_copy(&dst[i], &src[i], sizeof(MachineEmblem));
                }
            } else {
                mem_util_set(&dst[i], 0, sizeof(MachineEmblem));
            }
        }
    }
}

/* REVIEW NOTE: F-Zero AX (disc GFZJ8P Rev C, fzD.customize.rel 0x9001BFEC) does not call the vector setter in its version of
 * this function, and its code here differs. The use of vec_set_xyz is inferred from GX's own code: the
 * first camera call writes the eye z back unchanged, and plain member stores leave 16 diff lines. */
void emb_paste_update_camera(void) {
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

    stick_x = pad_axis_values[emb_paste_state.port].stickX;
    stick_y = pad_axis_values[emb_paste_state.port].stickY;
    yaw = 0.0f;
    pitch = 0.0f;

    if (PPC_FABS(stick_y) >= 0.75) {
        if (emb_paste_state.pitch_hold > 40) {
            pitch = 256.0f * stick_y;
        } else {
            pitch = 128.0f * stick_y;
        }
        emb_paste_state.pitch_hold++;
    } else {
        emb_paste_state.pitch_hold = 0;
    }

    if (PPC_FABS(stick_x) >= 0.75) {
        if (emb_paste_state.yaw_hold > 40) {
            yaw = 512.0f * stick_x;
        } else {
            yaw = 256.0f * stick_x;
        }
        emb_paste_state.yaw_hold++;
    } else {
        emb_paste_state.yaw_hold = 0;
    }

    emb_paste_state.machine_rot.x = CLAMP_LOW_FIRST(emb_paste_state.machine_rot.x + pitch, 2048.0f, 16383.0f);
    emb_paste_state.machine_rot.y += yaw;

    trigger = pad_axis_values[emb_paste_state.port].triggerLeft - pad_axis_values[emb_paste_state.port].triggerRight;
    rate = 0.0f;
    if (trigger != 0.0f) {
        s32 n = emb_paste_state.zoom_hold + 1;
        emb_paste_state.zoom_hold = CLAMP_LOW_FIRST(n, 0, 255);
    } else {
        emb_paste_state.zoom_hold = 0;
    }
    rate += 0.1f;

    if (BIT_TEST_MSB(emb_paste_state.state, 6 /* PASTE_APPLY */)) {
        emb_paste_camera.view.eye.z = CLAMP_LOW_FIRST(emb_paste_camera.view.eye.z + trigger * rate, 4.5f, 7.0f);
    } else if (BIT_TEST_MSB(emb_paste_state.state, 7 /* PASTE_PREVIEW */)) {
        emb_paste_camera.view.eye.z = CLAMP_LOW_FIRST(emb_paste_camera.view.eye.z + trigger * rate, 4.5f, 10.0f);
    }

    move.z = move.y = move.x = speed = 0.0f;
    if (PPC_FABS(pad_axis_values[emb_paste_state.port].substickX) <= 0.1f &&
        PPC_FABS(pad_axis_values[emb_paste_state.port].substickY) <= 0.1f) {
        emb_paste_state.pan_hold = 0;
    } else {
        emb_paste_state.pan_hold++;
    }
    if (emb_paste_state.pan_hold) {
        if (emb_paste_state.pan_hold > 40) {
            speed = 0.05f;
        } else if (emb_paste_state.pan_hold > 20) {
            speed = 0.025f;
        } else {
            speed = 0.01f;
        }
    }
    if (PPC_FABS(pad_axis_values[emb_paste_state.port].substickX) >= 0.5) {
        move.x = pad_axis_values[emb_paste_state.port].substickX;
    }
    if (PPC_FABS(pad_axis_values[emb_paste_state.port].substickY) >= 0.5) {
        move.y = pad_axis_values[emb_paste_state.port].substickY;
    }
    psvec_scale_add(&emb_paste_emblem_view.view.target, &move, speed, &pos);

    mathutil_mtxA_from_identity();
    mathutil_mtxA_rotate_y(emb_paste_state.machine_rot.y);
    mathutil_mtxA_rotate_x(emb_paste_state.machine_rot.x);
    gxutil_load_pos_nrm_mtxA();
    mathutil_mtxA_tf_point(&pos, &pos);
    emb_paste_get_part_bounds(emb_paste_car, emb_paste_state.part_index, &lo, &hi);
    vec_set_xyz(&pos, CLAMP_LOW_FIRST(pos.x, lo.x, hi.x), CLAMP_LOW_FIRST(pos.y, lo.y, hi.y), CLAMP_LOW_FIRST(pos.z, lo.z, hi.z));
    mathutil_mtxA_rigid_inv_tf_point(&pos, &pos);
    pos.z = 0.0f;
    mem_util_copy(&emb_paste_camera.view.target, &pos, sizeof(Vec3));
    mem_util_copy(&emb_paste_emblem_view.view.target, &pos, sizeof(Vec3));
    vec_set_xyz(&emb_paste_camera.view.eye, pos.x, pos.y, emb_paste_camera.view.eye.z);
    vec_set_xyz(&emb_paste_emblem_view.view.eye, pos.x, pos.y, 5.0f);
}

void emb_paste_set_event_managers(TaskManager *main_event_manager, TaskManager *draw_event_manager) {
    emb_paste_state.draw_event_manager = draw_event_manager;
    emb_paste_state.main_event_manager = main_event_manager;
    emb_projection_init(&emb_paste_projection_work, 1);
}

void emb_paste_clear_event_managers(void) {
    emb_paste_state.main_event_manager = 0;
    emb_paste_state.draw_event_manager = 0;
}

void emb_paste_set_garage_slot(u8 card_slot, u8 garage_slot, MachineRecord *records) {
    emb_paste_state.card_slot = card_slot;
    emb_paste_garage = records;
    emb_paste_state.garage_slot = garage_slot;
}

char *emb_paste_get_state_text(s32 language, u32 state) {
    return emb_paste_state_texts[PPC_CNTLZW(state)][language];
}

/* Enters the paste editor: sets up the view and its events and loads the machine to decorate, from the retail
 * archives or from its custom parts. */
void emb_paste_init(void) {
    u8 buffer1[0x2000] __attribute__((aligned(32)));
    u8 buffer2[0x2000] __attribute__((aligned(32)));
    LoadHandle file1;
    LoadHandle file2;
    static char *emb_paste_sample_paths[6] = {"./emblem/sample.bin", "./emblem/sample.bin", "./emblem/sample.bin",
        "./emblem/sample.bin", "./emblem/sample.bin", "./emblem/sample.bin"};
    static char *emb_paste_chara_paths[6] = {"./emblem/chara.bin", "./emblem/chara.bin", "./emblem/chara.bin",
        "./emblem/chara.bin", "./emblem/chara.bin", "./emblem/chara.bin"};
    Vec3 pos = {0.0f, 0.0f, 5.0f};
    Vec3 target = {0.0f, 0.0f, 0.0f};
    Vec3 up = {0.0f, 1.0f, 0.0f};
    PartSelection parts;

    s8 lod_mask;
    u8 i, j;
    s32 oldCount;
    s32 count;
    u32 size;

    fade_begin(SCREEN_FADE_IN, 15, emb_paste_state.draw_event_manager);
    sound_bgm_play_new(sound_streams->bgm, 8);
    mem_util_copy(&emb_paste_record, &emb_paste_garage[emb_paste_state.garage_slot], sizeof(MachineRecord));
    mem_util_copy(&emb_paste_work_record, &emb_paste_garage[emb_paste_state.garage_slot], sizeof(MachineRecord));
    emb_paste_camera.view.eye = pos;
    emb_paste_emblem_view.view.target = target;
    emb_paste_camera.view.target = target;
    {
        Vec3 eye = {0.0f, 0.0f, 5.0f};
        emb_paste_emblem_view.view.eye = eye;
    }
    emb_paste_emblem_view.roll = 0;
    camera_setup_view_mtx((void *)&emb_paste_emblem_view);
    emb_paste_state.state = 0;
    emb_paste_state.prev_state = 0;
    emb_paste_state.machine_rot = emb_paste_record.emblems[0].rot;
    emb_paste_state.port = 0;
    emb_paste_state.slide_timer = -1;
    emb_paste_state.confirm_timer = 0;
    emb_paste_state.emblem_index = 0;
    emb_paste_state.answer_yes = 0;
    emb_paste_state.part_index = 0;
    emb_paste_state.bank_column = 4;
    emb_paste_state.disp_event = -1;
    emb_paste_state.bank_scroll = 0;
    emb_paste_state.cleared_word = 0;
    emb_paste_state.state = PASTE_LOAD;
    emb_paste_state.right_arrow_timer = 10;
    emb_paste_state.left_arrow_timer = 10;
    emb_paste_state.bank = 2;
    emb_paste_state.pan_hold = 0;
    emb_paste_state.cleared_half = 0;
    emb_paste_state.yaw_hold = 0;
    emb_paste_state.pitch_hold = 0;
    emb_paste_state.size_hold = 0;
    emb_paste_state.zoom_hold = 0;
    emb_paste_state.changed[0] = 0;
    emb_paste_state.changed[1] = 0;
    emb_paste_state.changed[2] = 0;
    emb_paste_state.changed[3] = 0;
    event_set_manager(emb_paste_state.draw_event_manager);
    emb_paste_state.disp_event = event_set("emblem_paste_disp", emblem_paste_disp, 0, 6);
    emb_paste_car = alloc_from_heap(__OSCurrHeap, sizeof(Car), "emb_paste_editor.c", VERSION_SELECT(0xA3B, 0xA81, 0xA20));
    mem_util_set(emb_paste_car, 0, sizeof(Car));
    if (!(emb_paste_garage[emb_paste_state.garage_slot].flags & MACHINE_FROM_PARTS)) {
        emb_paste_state.car_archive = car_load_from_archive(emb_paste_garage[emb_paste_state.garage_slot].entrant.car, 0, 0, emb_paste_car);
        lod_mask = 1 << CARLOD_HI;
        if (emb_paste_garage[emb_paste_state.garage_slot].car == CAR_FSTING) {
            emb_paste_garage[emb_paste_state.garage_slot].entrant.part_count = 2;
            emb_paste_record.entrant.part_count = 2;
        } else if (emb_paste_garage[emb_paste_state.garage_slot].car == CAR_RAINP) {
            emb_paste_garage[emb_paste_state.garage_slot].entrant.part_count = 3;
            emb_paste_record.entrant.part_count = 3;
        } else {
            emb_paste_garage[emb_paste_state.garage_slot].entrant.part_count = 1;
            emb_paste_record.entrant.part_count = 1;
        }
        for (i = 0; i < 4; i++) {
            emb_paste_get_facing_mask_params(0, (u8)emb_paste_garage[emb_paste_state.garage_slot].emblems[i].part,
                emb_paste_garage[emb_paste_state.garage_slot].car,
                &emb_paste_garage[emb_paste_state.garage_slot].emblems[i].facing_mask_scale,
                &emb_paste_garage[emb_paste_state.garage_slot].emblems[i].facing_mask_offset);
            emb_paste_record.emblems[i].facing_mask_scale = emb_paste_garage[emb_paste_state.garage_slot].emblems[i].facing_mask_scale;
            emb_paste_record.emblems[i].facing_mask_offset = emb_paste_garage[emb_paste_state.garage_slot].emblems[i].facing_mask_offset;
            emb_paste_work_record.emblems[i].facing_mask_scale = emb_paste_garage[emb_paste_state.garage_slot].emblems[i].facing_mask_scale;
            emb_paste_work_record.emblems[i].facing_mask_offset =
                emb_paste_garage[emb_paste_state.garage_slot].emblems[i].facing_mask_offset;
        }
    } else {
        emb_paste_part_models =
            alloc_from_heap(__OSCurrHeap, sizeof(MachineParts), "emb_paste_editor.c", VERSION_SELECT(0xA5F, 0xAA5, 0xA44));
        mem_util_set(emb_paste_part_models, 0, sizeof(MachineParts));
        mem_util_set(&parts, 0, sizeof(parts));
        for (j = 0; j < 3; j++) {
            parts.indices[j] = emb_paste_garage[emb_paste_state.garage_slot].parts[j].id;
        }
        parts.lod_mask = 1 << CARLOD_HI;
        lod_mask = 1 << CARLOD_HI;
        parts_load_cars(&parts, emb_paste_part_models, 1);
        emb_paste_car->parts = emb_paste_part_models;
        emb_paste_car->flags |= CAR_FLAG_CUSTOM;
        for (i = 0; i < 4; i++) {
            emb_paste_get_facing_mask_params(5, (u8)emb_paste_garage[emb_paste_state.garage_slot].emblems[i].part,
                emb_paste_garage[emb_paste_state.garage_slot]
                    .parts[emb_paste_garage[emb_paste_state.garage_slot].emblems[i].part]
                    .id,
                &emb_paste_garage[emb_paste_state.garage_slot].emblems[i].facing_mask_scale,
                &emb_paste_garage[emb_paste_state.garage_slot].emblems[i].facing_mask_offset);
        }
    }
    emb_paste_emblem_models = car_load_emblem_models(&emb_paste_garage[emb_paste_state.garage_slot], lod_mask);
    emb_paste_car->emblem_models = emb_paste_emblem_models;
    emb_paste_projection_work.count = 4;
    emb_paste_projection_work.car = emb_paste_car;
    emb_paste_projection_work.can_draw = emb_projection_can_draw_model;
    emb_paste_projection_work.render = emb_projection_draw_depth_part;
    emb_paste_projection_work.draw = emb_projection_draw_part_placed;
    emb_paste_projection_work.should_skip = 0;
    emb_paste_projection_work.flags = PROJECTION_ALWAYS;
    for (i = 0; i < 2; i++) {
        emb_paste_emblem_banks[i].images =
            alloc_from_heap(__OSCurrHeap, 0x80 * sizeof(void *), "emb_paste_editor.c", VERSION_SELECT(0xA87, 0xACD, 0xA6C));
        emb_paste_emblem_banks[i].present = alloc_from_heap(__OSCurrHeap, 0x80, "emb_paste_editor.c", VERSION_SELECT(0xA88, 0xACE, 0xA6D));
        for (j = 0; j < 0x80; j++) {
            emb_paste_emblem_banks[i].images[j] = 0;
        }
        emb_paste_emblem_banks[i].count = 9;
    }
    if (load_open(emb_paste_sample_paths[main_language], &file1)) {
        size = load_get_size(&file1);
        emb_paste_emblem_banks[2].count = size >> 13;
        if (size != 0) {
            emb_paste_emblem_banks[2].present =
                alloc_from_heap(__OSCurrHeap, 0x100, "emb_paste_editor.c", VERSION_SELECT(0xAA3, 0xAE9, 0xA88));
            mem_util_set(emb_paste_emblem_banks[2].present, 0, 0xEE);
            emb_paste_emblem_banks[2].images =
                alloc_from_heap(__OSCurrHeap, 0xF0 * sizeof(void *), "emb_paste_editor.c", VERSION_SELECT(0xAA5, 0xAEB, 0xA8A));
            for (i = 0; i < emb_paste_emblem_banks[2].count; i++) {
                if (emb_paste_emblem_banks[2].count > i) {
                    emb_paste_emblem_banks[2].present[i] = 1;
                    emb_paste_emblem_banks[2].images[i] =
                        alloc_from_heap(__OSCurrHeap, 0x2000, "emb_paste_editor.c", VERSION_SELECT(0xAAB, 0xAF1, 0xA90));
                    mem_util_set(emb_paste_emblem_banks[2].images[i], 0, 0x2000);
                    load_read(&file1, buffer1, 0x2000, OSRoundUp32B(i << 13));
                    mem_util_copy(emb_paste_emblem_banks[2].images[i], buffer1, 0x2000);
                } else {
                    emb_paste_emblem_banks[2].present[i] = 0;
                    emb_paste_emblem_banks[2].images[i] = 0;
                }
            }
        }
        load_close(&file1);
    }
    if (load_open(emb_paste_chara_paths[main_language], &file2)) {
        oldCount = emb_paste_emblem_banks[2].count;
        count = oldCount;
        size = load_get_size(&file2);
        if (size != 0) {
            for (i = oldCount; i < oldCount + (size >> 13); i++) {
                if ((i == oldCount + (size >> 13) - 3 && game_progress_is_car_owned(0x15)) ||
                    (i == oldCount + (size >> 13) - 2 && game_progress_is_car_owned(0x21)) ||
                    (i == oldCount + (size >> 13) - 1 && game_progress_is_car_owned(0x21)) ||
                    game_progress_is_car_owned((i - oldCount))) {
                    emb_paste_emblem_banks[2].present[count] = 1;
                    emb_paste_emblem_banks[2].images[count] =
                        alloc_from_heap(__OSCurrHeap, 0x2000, "emb_paste_editor.c", VERSION_SELECT(0xAE3, 0xB29, 0xAC8));
                    mem_util_set(emb_paste_emblem_banks[2].images[count], 0, 0x2000);
                    load_read(&file2, buffer2, 0x2000, OSRoundUp32B((i - oldCount) << 13));
                    mem_util_copy(emb_paste_emblem_banks[2].images[count], buffer2, 0x2000);
                    count++;
                }
            }
            for (; i < 0xEE; i++) {
                emb_paste_emblem_banks[2].images[i] = 0;
                emb_paste_emblem_banks[2].present[i] = 0;
            }
            emb_paste_emblem_banks[2].count = count;
        }
        load_close(&file2);
    }
    emb_paste_confirm_step = PASTE_CONFIRM_NONE;
}

void emb_paste_main(void) {
    emb_paste_state_funcs[PPC_CNTLZW(emb_paste_state.state)].update();

    if (!(emb_paste_state.state & PASTE_LOAD)) {
        if (emb_paste_state.state & PASTE_APPLY) {
            s32 v = emb_paste_state.slide_timer - 1;

            emb_paste_state.slide_timer = CLAMP_LOW_FIRST(v, -15, 30);
        } else if (emb_paste_state.state & PASTE_PREVIEW) {
            if (emb_paste_state.prev_state & PASTE_APPLY) {
                s32 v = emb_paste_state.slide_timer + 1;

                emb_paste_state.slide_timer = CLAMP_LOW_FIRST(v, -15, 0);
            } else {
                s32 v = emb_paste_state.slide_timer - 1;

                emb_paste_state.slide_timer = CLAMP_LOW_FIRST(v, 0, 30);
            }
        } else if (emb_paste_state.state & PASTE_SAVE) {
            s32 v = emb_paste_state.slide_timer - 1;

            emb_paste_state.slide_timer = CLAMP_LOW_FIRST(v, 0, 30);
        } else if (!(emb_paste_state.state & PASTE_FINISH)) {
            s32 v = emb_paste_state.slide_timer + 1;

            emb_paste_state.slide_timer = CLAMP_LOW_FIRST(v, -15, 30);
        }

        if (emb_paste_state.state & PASTE_SELECT_PLACE) {
            s32 v = emb_paste_state.confirm_timer - 1;

            emb_paste_state.confirm_timer = CLAMP_LOW_FIRST(v, 0, 10);
        } else if (emb_paste_state.state & PASTE_CONFIRM_REMOVE) {
            s32 v = emb_paste_state.confirm_timer + 1;

            emb_paste_state.confirm_timer = CLAMP_LOW_FIRST(v, 0, 10);
        }
    }
}

void emb_paste_exit(void) {
    Vec3 eye;
    Vec3 at;
    u8 i;
    u8 j;

    emb_projection_init(&emb_paste_projection_work, 1);
    eye = emb_paste_initial_eye = (Vec3){0.0f, 0.0f, 5.0f};
    at = emb_paste_initial_target = (Vec3){0.0f, 0.0f, 0.0f};
    emb_paste_emblem_view.view.eye = eye;
    emb_paste_camera.view.eye = eye;
    emb_paste_emblem_view.view.target = at;
    emb_paste_camera.view.target = at;
    emb_paste_camera.roll = 0;
    camera_setup_view_mtx((void *)&emb_paste_camera);

    if (emb_paste_car->flags & CAR_FLAG_CUSTOM) {
        parts_free_cars(emb_paste_car->parts, 1);
        car_free_emblem_models(emb_paste_car);
        alloc_free_to_heap(__OSCurrHeap, emb_paste_car->parts, "emb_paste_editor.c", VERSION_SELECT(0xB46, 0xB8C, 0xB2B));
        alloc_free_to_heap(__OSCurrHeap, emb_paste_car, "emb_paste_editor.c", VERSION_SELECT(0xB47, 0xB8D, 0xB2C));
    } else {
        car_free_emblem_models(emb_paste_car);
        car_free_with_archive(emb_paste_state.car_archive, emb_paste_car);
        alloc_free_to_heap(__OSCurrHeap, emb_paste_car, "emb_paste_editor.c", VERSION_SELECT(0xB4D, 0xB93, 0xB32));
    }

    if (emb_paste_state.disp_event != -1) {
        event_set_manager(emb_paste_state.draw_event_manager);
        event_remove(emb_paste_state.disp_event);
        emb_paste_state.disp_event = -1;
    }

    for (i = 0; i < 2; i++) {
        alloc_free_to_heap(__OSCurrHeap, emb_paste_emblem_banks[i].present, "emb_paste_editor.c", VERSION_SELECT(0xB5A, 0xBA0, 0xB3F));
        for (j = 0; j < emb_paste_emblem_banks[i].count; j++) {
            if (emb_paste_emblem_banks[i].images[j] != NULL) {
                alloc_free_to_heap(
                    __OSCurrHeap, emb_paste_emblem_banks[i].images[j], "emb_paste_editor.c", VERSION_SELECT(0xB5F, 0xBA5, 0xB44));
                emb_paste_emblem_banks[i].images[j] = NULL;
            }
        }
        alloc_free_to_heap(__OSCurrHeap, emb_paste_emblem_banks[i].images, "emb_paste_editor.c", VERSION_SELECT(0xB63, 0xBA9, 0xB48));
        emb_paste_emblem_banks[i].present = NULL;
        emb_paste_emblem_banks[i].images = NULL;
    }

    for (i = 0; i < 0xEE; i++) {
        if (emb_paste_emblem_banks[2].images[i] != NULL && emb_paste_emblem_banks[2].present[i] != 0) {
            alloc_free_to_heap(
                __OSCurrHeap, emb_paste_emblem_banks[2].images[i], "emb_paste_editor.c", VERSION_SELECT(0xB6C, 0xBB2, 0xB51));
        }
        emb_paste_emblem_banks[2].images[i] = NULL;
    }
    alloc_free_to_heap(__OSCurrHeap, emb_paste_emblem_banks[2].images, "emb_paste_editor.c", VERSION_SELECT(0xB71, 0xBB7, 0xB56));
    alloc_free_to_heap(__OSCurrHeap, emb_paste_emblem_banks[2].present, "emb_paste_editor.c", VERSION_SELECT(0xB72, 0xBB8, 0xB57));
    emb_paste_emblem_banks[2].present = NULL;
    emb_paste_emblem_banks[2].images = NULL;
    emb_paste_car = NULL;
    emb_paste_part_models = NULL;
    emb_paste_emblem_models = NULL;
    emb_projection_disable_draw();
}

void emb_paste_get_part_bounds(Car *self, u8 index, Vec3 *lo, Vec3 *hi) {
    PasteBounds *bounds;
    u8 kind;

    if (self->flags & CAR_FLAG_CUSTOM) {
        bounds = emb_paste_part_bounds;
        bounds += (u8)self->parts[index].index;
        *lo = bounds->lo;
        *hi = bounds->hi;
        return;
    }

    kind = self->kind;
    if (kind == CAR_FSTING) {
        if (index != 0) {
            bounds = &emb_paste_car_bounds[43];
            *lo = bounds->lo;
            *hi = bounds->hi;
            return;
        }
        bounds = &emb_paste_car_bounds[kind];
        *lo = bounds->lo;
        *hi = bounds->hi;
        return;
    }

    if (kind == CAR_RAINP) {
        *lo = emb_paste_car_bounds[index + 40].lo;
        *hi = emb_paste_car_bounds[index + 40].hi;
        return;
    }

    bounds = &emb_paste_car_bounds[kind];
    *lo = bounds->lo;
    *hi = bounds->hi;
}

void emb_paste_get_facing_mask_params(u32 flags, u8 part, u8 id, f32 *scale, f32 *offset) {
    if (BIT_TEST_MSB(flags, 5)) {
        *scale = emb_paste_part_bounds[id].facing_mask_scale;
        *offset = emb_paste_part_bounds[id].facing_mask_offset;
        return;
    }
    if (id == 4) {
        id = 43;
    } else if (id == CAR_RAINP) {
        id = part + 40;
    }
    *scale = emb_paste_car_bounds[id].facing_mask_scale;
    *offset = emb_paste_car_bounds[id].facing_mask_offset;
}

void customize_emb_topmenu_init(void) {
}

void customize_emb_topmenu_main(void) {
}

void customize_emb_topmenu_exit(void) {
}

void customize_emb_menu_init(void) {
}

void customize_emb_menu_main(void) {
}

void customize_emb_menu_exit(void) {
}

void customize_emb_pro_init(void) {
}

void customize_emb_pro_main(void) {
}

void customize_emb_pro_exit(void) {
}

void customize_emb_mem_init(void) {
}

void customize_emb_mem_main(void) {
}

void customize_emb_mem_exit(void) {
}
