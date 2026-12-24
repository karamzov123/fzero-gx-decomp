#include "game/render_view.h"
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

/* The message tables hold English, German, French, Spanish, Italian and Japanese; the other releases leave the four European columns empty. */
#if VERSION == VERSION_PAL
#define CUSTOMIZE_EURO(de, fr, es, it) de, fr, es, it
#else
#define CUSTOMIZE_EURO(de, fr, es, it) "", "", "", ""
#endif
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

#define WRAP(v, lo, hi) ((v) > (hi) ? (lo) : ((v) < (lo) ? (hi) : (v)))
#define CLAMP(v, lo, hi) ((v) < (lo) ? (lo) : ((v) > (hi) ? (hi) : (v)))

/* ---- other TUs (prototypes from their definitions) ---- */
void emblem_maker_setup(u8 **, TaskManager *, TaskManager *); /* rel/customize/emblem.c */
void emb_paste_set_event_managers(void *, void *); /* rel/customize/emb_paste_editor.c */
void sound_scene_begin(void); /* rel/main_rel/sound.c */
void av_material_set_ambient_color(f32, f32, f32); /* dol/av/avmaterial.c */
u16 screen_get_xfb_height(void); /* rel/main_rel/prog.c */
u16 screen_get_fb_width(void); /* rel/main_rel/prog.c */
void scene_models_load(u32); /* rel/main_rel/game_b.c */
u32 light_calc_buf_size(u16, u16, u16); /* rel/main_rel/light.c */
void light_init_buf(void *); /* rel/main_rel/light.c */
s32 load_queue_file(char *, s32); /* rel/main_rel/load.c */
void DrawOrdSys(void); /* rel/main_rel/ord_tbl.c */
void LightMain(void *); /* rel/main_rel/light.c */
void emb_paste_clear_event_managers(void); /* rel/customize/emb_paste_editor.c */
void emblem_maker_clear_event_managers(void); /* rel/customize/emblem.c */
void timer_clear_unread_flag(void); /* rel/main_rel/_prolog_b.c */
void event_exit(void); /* rel/main_rel/_prolog_b.c */
void camera_manager_destroy(void); /* rel/main_rel/camera.c */
void scene_models_free(u32); /* rel/main_rel/game_b.c */
void objput_set_add_color(f32, f32, f32, f32); /* rel/main_rel/objput.c */
void sound_scene_end(void); /* rel/main_rel/sound.c */
s32 load_unlock_file(const char *path); /* rel/main_rel/load.c (defined with an s32 parameter) */
void sprite_draw_text_in_frame(GXColor *, const char *, f32, f32, f32, f32, f32); /* rel/main_rel/sprite.c */
u8 game_progress_is_music_in_shop(s32); /* rel/main_rel/spline_d.c */
void CustomizeMemcardDisp(void); /* rel/customize/toolkit_b.c */
u32 memcard_has_error(void); /* rel/main_rel/memcard.c */
s32 sync_game_progress_save(void); /* rel/main_rel/spline_c.c */
void CD_PartsShopDisp(void); /* rel/customize/toolkit_b.c */
s16 game_progress_count_owned_cars(void); /* rel/main_rel/spline_d.c */
void mem_util_copy(void *, void *, u32); /* dol/render/render_util.c */
s16 parts_get_index_in_kind(s16, s16); /* rel/main_rel/sel_static_disp_c.c */
#ifdef __MWERKS__
s32 game_progress_is_part_owned(s16); /* rel/main_rel/spline_d.c */
#else
s32 game_progress_is_part_owned(s32); /* rel/main_rel/spline_d.c */
#endif
s16 parts_get_part_of_kind(s16, s16); /* rel/main_rel/sel_static_disp_c.c */
s16 parts_get_count_of_kind(s16); /* rel/main_rel/sel_static_disp_c.c */
s32 car_is_owned(s16); /* rel/main_rel/car.c */
void mem_util_set(void *, int, u32); /* dol/render/render_util.c */
void bitmap_load(s32); /* rel/main_rel/bitmap.c */
void game_progress_get_item(s16, void *); /* rel/main_rel/spline_d.c */
int sprintf(char *, const char *, ...); /* dol/printf.c */
void customize_main_noop(void); /* rel/customize/toolkit_b.c */
void sound_se_play(u32); /* rel/main_rel/sound.c */
void event_exec(void); /* rel/main_rel/_prolog_b.c */
void timer_set_main_events_done(void); /* rel/main_rel/_prolog_b.c */
void free_camera_update(void); /* rel/main_rel/camera.c */
void screen_fade_set_alpha(f32); /* dol/lg/lg_view.c */
void bitmap_free(int); /* rel/main_rel/bitmap.c */
char * strcpy(char *, const char *); /* dol/runtime/string.c */
char *strstr(const char *, const char *); /* dol/runtime/string.c */
char * strncpy(char *, const char *, size_t); /* dol/runtime/string.c */
char * strcat(char *, const char *); /* dol/runtime/string.c */
u32 font_set_furigana_markup(u32); /* rel/main_rel/font.c */
void font_set_furigana_offset_y(f32); /* rel/main_rel/font.c */
void font_reset(void); /* rel/main_rel/font.c */
void font_set_spacing(f32, f32); /* rel/main_rel/font.c */
void font_enable_flags(u32); /* rel/main_rel/font.c */
void font_set_space_scale(f32); /* rel/main_rel/font.c */
void font_set_scale(f32, f32); /* rel/main_rel/font.c */
void font_set_z(f32); /* rel/main_rel/font.c */
void font_set_pos(f32, f32); /* rel/main_rel/font.c */
void font_print(const char *); /* rel/main_rel/font.c */
void custom_memcard_exit(void); /* rel/main_rel/custom_memcard.c */
void custom_memcard_init(void *, void *); /* rel/main_rel/custom_memcard.c */
void CD_PartsSelDisp(void); /* rel/customize/toolkit_b.c */
void CD_ColChgDisp(void); /* rel/customize/toolkit_b.c */
void CD_FZCarSelDisp(void); /* rel/customize/toolkit_b.c */
void CD_SaveNoSel(void); /* rel/customize/toolkit_b.c */
void CD_ShopTopDisp(void); /* rel/customize/toolkit_b.c */
void sound_bgm_play_new(void *, s32); /* rel/main_rel/sound.c */
void CustomizeTopDisp(void); /* rel/customize/toolkit_b.c */
#ifdef __MWERKS__
s16 car_map_move_cursor_no_wrap(s32, s16, s16, void *, s16, s16); /* rel/main_rel/bg_aur_b.c */
#else
s32 car_map_move_cursor_no_wrap(s32, s16, s16, void *, s16, s16); /* rel/main_rel/bg_aur_b.c */
#endif
u32 car_get_kind_flags(s16); /* rel/main_rel/car.c */
s32 game_progress_is_car_owned(s16); /* rel/main_rel/spline_d.c */
s32 car_map_find_car(s16 *, s16 *, s16, u32, void *, s16, s16); /* rel/main_rel/bg_aur_b.c */
int fade_is_active(void); /* rel/main_rel/alloc.c */
void mode_set_draw_before_exit(u32); /* rel/main_rel/mode.c */
int emb_projection_can_draw_model(void *); /* rel/main_rel/bg_cas_c.c */
u8 emb_projection_setup_machine(void *, void *); /* rel/main_rel/bg_cas_c.c */
void * car_load_emblem_models(void *, s16); /* rel/main_rel/car.c */
void emb_projection_draw_part_placed(void *, void *); /* rel/main_rel/bg_cas_c.c */
void emb_projection_draw_depth_part(void *, void *, f32); /* rel/main_rel/bg_cas_c.c */
void car_free_emblem_models(void *); /* rel/main_rel/car.c */
void emb_paste_set_garage_slot(u8, u8, void *); /* rel/customize/emb_paste_editor.c */
f32 get_aspect_ratio(void); /* rel/main_rel/prog_b.c */
void fix_camera_init(void *camera, f32 aspect);
void car_free_with_archive(s32, void *); /* rel/main_rel/car.c */
void av_load_free_texture_list(void *); /* dol/av/avload.c */
void car_init_load_entry(s8, void *); /* rel/main_rel/car.c */
s32 archive_load(const char *path); /* defined returning void */ /* rel/main_rel/archive.c */
void archive_set_enabled(u32); /* rel/main_rel/archive.c */
void car_load_array(void *, void *, s8); /* rel/main_rel/car.c */
void ArchiveFreeARC(s32); /* rel/main_rel/archive.c */
void ArchiveSetCurrent(intptr_t); /* rel/main_rel/archive.c */
void car_free(void *); /* rel/main_rel/car.c */
void cmd_code_init(void *); /* rel/main_rel/bg_win.c */
s32 av_frame_wait_draw_done(void); /* dol/av/avframe.c */
void game_progress_add_ax_cars_to_shop(void); /* rel/main_rel/spline_d.c */
void game_progress_add_ax_parts_to_shop(void); /* rel/main_rel/spline_d.c */
void game_progress_add_non_ax_cars_to_shop(void); /* rel/main_rel/spline_d.c */
void game_progress_add_non_ax_parts_to_shop(void); /* rel/main_rel/spline_d.c */
int game_progress_is_course_in_shop(u8); /* rel/main_rel/spline_d.c (defined returning u32) */
void game_progress_set_course_new(u32); /* rel/main_rel/spline_d.c */
void game_progress_add_course_to_shop(u32); /* rel/main_rel/spline_d.c */
void game_progress_add_part_to_shop(s16); /* rel/main_rel/spline_d.c */
void game_progress_set_music_new(s32); /* rel/main_rel/spline_d.c */
void game_progress_add_music_to_shop(s32); /* rel/main_rel/spline_d.c */
#ifdef __MWERKS__
u32 cmd_code_update(void); /* rel/main_rel/bg_win.c (defined returning u16) */
#else
u32 cmd_code_update(void); /* rel/main_rel/bg_win.c (defined returning u16) */
#endif
void emb_projection_disable_draw(void); /* rel/main_rel/bg_cas_c.c */
void emb_projection_clear_work(void *, int); /* rel/main_rel/bg_cas_c.c */
u8 memcard_get_busy_slots(void); /* rel/main_rel/memcard.c */
u32 memcard_get_result(void); /* rel/main_rel/memcard.c */
#ifdef __MWERKS__
s16 parts_get_count(void); /* rel/main_rel/sel_static_disp_c.c (defined returning int) */
#else
int parts_get_count(void); /* rel/main_rel/sel_static_disp_c.c (defined returning int) */
#endif
void FixCameraExec(void *); /* rel/main_rel/bg_for.c */
void game_progress_clear_new_parts(void); /* rel/main_rel/spline_d.c */
void font_printf(const char*, ...); /* rel/main_rel/font.c */
int game_progress_is_part_in_shop(s16); /* rel/main_rel/spline_d.c */
u32 parts_get_flags(s16); /* rel/main_rel/sel_static_disp_c.c */
s16 parts_get_kind(s16); /* rel/main_rel/sel_static_disp_c.c */
void parts_get_info(s16, void *); /* rel/main_rel/sel_static_disp_c.c (defined with an int index) */
void archive_change_dir(void *); /* rel/main_rel/archive.c */
void * mdlload_texture_list(void *); /* rel/main_rel/mdlload.c */
void archive_set_disc_fallback(u32); /* rel/main_rel/archive.c */
int memcmp(const void *, const void *, size_t); /* dol/runtime/mem.c */
void parts_set_color_record(void *); /* rel/main_rel/bg_aur_b.c */
#ifdef __MWERKS__
void emb_projection_set_customize_selection(s16, MachineParts *, void *, u8); /* rel/main_rel/bg_cas_c.c */
#else
void emb_projection_set_customize_selection(u8, MachineParts *, void *, u8); /* rel/main_rel/bg_cas_c.c */
#endif
void font_begin_highlight_bounds(void); /* rel/main_rel/font.c */
void font_set_color(GXColor); /* rel/main_rel/font.c */
void font_set_add_color(GXColor); /* rel/main_rel/font.c */
void font_draw_highlight(GXColor, f32, f32); /* rel/main_rel/font.c */
void sprite_draw_window(GXColor *, f32, f32, f32, f32, f32); /* rel/main_rel/sprite.c */
void sprite_set_offset(s32, s32); /* rel/main_rel/sprite.c */
void sprite_set_alpha_scale(f32); /* rel/main_rel/sprite.c */
int memcard_is_card_available(int); /* rel/main_rel/memcard.c */
int memcard_mount_and_check(s32); /* rel/main_rel/memcard.c */
void memcard_unmount(s32); /* rel/main_rel/memcard.c */
s32 memcard_get_probe_result(u32); /* rel/main_rel/memcard.c */
u8 memcard_read_space_info(s32); /* rel/main_rel/memcard.c */
void memcard_get_space_info(s32, u8 *, s32 *, s32 *); /* rel/main_rel/memcard.c */
void custom_memcard_request_load(void *, s32); /* rel/main_rel/custom_memcard.c */
int memcard_is_card_inserted(int); /* rel/main_rel/memcard.c */
void custom_memcard_request_save(void *, s32); /* rel/main_rel/custom_memcard.c */
void mode_submode_error_init(void); /* rel/main_rel/mode.c */
void mode_submode_noop_main(void); /* rel/main_rel/mode.c */
void mode_submode_noop_exit(void); /* rel/main_rel/mode.c */
void emb_paste_init(void); /* rel/customize/emb_paste_editor.c */
void emb_paste_main(void); /* rel/customize/emb_paste_editor.c */
void emb_paste_exit(void); /* rel/customize/emb_paste_editor.c */
void customize_emb_topmenu_init(void); /* rel/customize/emb_paste_editor.c */
void customize_emb_topmenu_main(void); /* rel/customize/emb_paste_editor.c */
void customize_emb_topmenu_exit(void); /* rel/customize/emb_paste_editor.c */
void customize_emb_menu_init(void); /* rel/customize/emb_paste_editor.c */
void customize_emb_menu_main(void); /* rel/customize/emb_paste_editor.c */
void customize_emb_menu_exit(void); /* rel/customize/emb_paste_editor.c */
void customize_emb_pro_init(void); /* rel/customize/emb_paste_editor.c */
void customize_emb_pro_main(void); /* rel/customize/emb_paste_editor.c */
void customize_emb_pro_exit(void); /* rel/customize/emb_paste_editor.c */
void customize_emb_mem_init(void); /* rel/customize/emb_paste_editor.c */
void customize_emb_mem_main(void); /* rel/customize/emb_paste_editor.c */
void customize_emb_mem_exit(void); /* rel/customize/emb_paste_editor.c */
void emblem_maker_init(void); /* rel/customize/emblem.c */
void emblem_maker_exit(void); /* rel/customize/emblem.c */
void emblem_maker_main(void); /* rel/customize/emblem.c */
s32 custom_memcard_is_busy(void); /* rel/main_rel/custom_memcard.c */
void custom_memcard_request_game_save(void); /* rel/main_rel/custom_memcard.c */
void font_set_shadow(u16, u16, f32); /* rel/main_rel/font.c */
void car_map_init_fzcar_sel(s16 *, s16, void *, s16, s16); /* rel/main_rel/bg_aur_b.c */
void emb_projection_enable_draw(void); /* rel/main_rel/bg_cas_c.c */
s32 car_load_from_archive(s32, s32, s32, void *); /* rel/main_rel/car.c */
void CD_ItemShopDisp(void); /* rel/customize/toolkit_b.c */
s32 game_progress_is_item_in_shop(s16); /* rel/main_rel/spline_d.c */
void stage_load_select(u32); /* rel/main_rel/screen_effect_b.c */
void stage_unload_select(void); /* rel/main_rel/screen_effect_b.c */
s32 game_progress_is_item_owned(s16); /* rel/main_rel/spline_d.c */
void game_progress_set_item_owned(s16); /* rel/main_rel/spline_d.c */
void game_progress_clear_item_new(s16); /* rel/main_rel/spline_d.c */
void game_progress_clear_new_items(void); /* rel/main_rel/spline_d.c */
void game_progress_set_part_owned(s16); /* rel/main_rel/spline_d.c */
void emb_projection_draw_part(void *, void *); /* rel/main_rel/bg_cas_c.c */
u32 parts_get_color_byte(u32, s16); /* rel/main_rel/bg_aur_b.c */
void parts_set_color_byte(u32 *, s16, int); /* rel/main_rel/bg_aur_b.c */
void CD_CarShopDisp(void); /* rel/customize/toolkit_b.c */
void car_map_init_car_shop(s16 *, s16, void *, s16, s16); /* rel/main_rel/bg_aur_b.c */
s32 game_progress_is_car_owned_or_in_shop(s16); /* rel/main_rel/spline_d.c */
s16 car_get_cost(s16); /* rel/main_rel/car.c */
void game_progress_set_car_owned(s16); /* rel/main_rel/spline_d.c */
void game_progress_clear_new_cars(void); /* rel/main_rel/spline_d.c */
void emb_projection_draw_customize_part(void *, void *); /* rel/main_rel/bg_cas_c.c */
extern GXColor color_pulse(GXColor from, GXColor to, f32 speed);

/* ---- the TU's .bss ---- */
extern s32 customize_garage_save_requested;
extern s32 customize_slot4_save_requested;
extern s32 customize_game_save_requested;
extern s32 customize_shop_purchase_done;
extern void *customize_light_buffer;
extern s16 customize_garage_anim_counter;
extern u8 customize_return_dialog_open;
extern u8 customize_save_parts_dialog_open;
extern u8 customize_save_changes_dialog_open;
extern u8 customize_clear_registration_dialog_open;
typedef struct {
    s16 count;
    s16 items[26];
} CustomizeChoices;
/* the part selection panel */
typedef struct {
    MachinePart parts[3];
    s16 category;
    s16 variants[3];
    CustomizeChoices choices[3];
    s16 index;
    s16 scroll;
    s16 sel[3];
    s16 channel;
    s16 car;
} CustomizePanel;
extern CustomizePanel customize_panel;
extern s32 customize_next_submode;
extern MachineRecord customize_garage[4];
extern u8 **customize_emblem_canvases;
extern s16 customize_shop_top_choice;
extern u32 customize_parts_lod_shift;
extern TaskManager *customize_calc_event_manager;
extern TaskManager *customize_disp_event_manager;
extern MachineParts customize_garage_part_models[4];
extern s32 customize_shown_tickets;
/* the pending confirmation: a callback run with its argument once the save completes */
typedef s32 (*CustomizeAfterSaveFn)(s16 *);
extern CustomizeAfterSaveFn customize_after_save;
extern s16 *customize_after_save_slot;
/* the memory card dialog of customize_memcard_load_main (separate variables: retail addresses them off the .bss base) */
extern u8 save_slot;
extern u8 save_state;
extern u8 save_previous_state;
extern s32 save_frame;
extern s32 save_attempts;
extern u8 save_error;
extern s32 save_free_blocks;
extern s32 save_free_files;
#if VERSION != VERSION_JPN
extern s32 save_result;
#endif
extern u8 save_choice;
extern s32 save_timer;
extern s32 card_request_made;
extern u8 card_request_is_game_save;
extern u32 customize_cleared_u32;
extern MachineRecord customize_record_before_edit; /* the record as it was on entry, to detect changes */
extern s16 customize_menu_next_submode;
/* the 7x7 machine select grid (car_map_init_fzcar_sel) */
typedef struct {
    s16 id;
    u16 pad_2;
    u32 flags;
} CustomizeGridCell;
extern CustomizeGridCell customize_car_map_cells[7][7];
extern s16 customize_car_shop_map[42];
extern s16 customize_fzcar_sel_map[42];
extern s32 customize_car_bitmaps_loaded[45];
extern u32 customize_cleared_garage_slots;
extern u8 customize_dialog_choice;
/* the customize screen camera (0xA0 bytes, the layout of bg_for.c's camera) */
typedef struct {
    Vec3 pos;
    Vec3 prev_pos;
    Vec3 target;
    Vec3 up;
    f32 fovy;
    f32 aspect;
    f32 near;
    f32 far;
    f32 proj[3][4];
    f32 view[3][4];
} CustomizeCamera;
extern CustomizeCamera customize_camera;
extern CustomizeStockParts customize_part_models;
/* a vehicle part load request (0x20 bytes) */
typedef struct {
    s16 id;
    u8 pad_2[2];
    u32 lod_mask;
    u8 flags;
    u8 pad_9[0x17];
} CustomizeCarLoad;
extern CustomizeCarLoad customize_car_loads[41];
extern s32 customize_cmd_code_applied;
/* one item shop entry of any kind (10 bytes), filled by game_progress_get_item */
typedef struct {
    s16 id;
    s16 kind;
    s16 cost;
    s16 content_id;
    s16 ghost_course_id;
} CustomizeShopItem;
extern CustomizeShopItem customize_shop_items[44];
extern s16 customize_shop_item_count;
extern CustomizeItem customize_parts_by_kind[3][25];
extern s16 customize_shop_part_count;
extern CustomizeEntry *customize_emb_car_entry; /* the machine being painted, and its 0xA20-byte texture */
extern CarPart *customize_emb_car_parts;
extern s16 customize_owned_car_count;
extern s16 customize_owned_cars[41];
extern s16 customize_owned_car_list_count;
extern s32 customize_parts_cust_dialog_active;
extern s16 customize_prev_color_value;
/* Unknown retail objects, not code steering: the word at .bss 0x14 and the 0x14C bytes at 0x7EC0C..0x7ED58 (the end of
   the section) are not read or written by any function of this module, and no relocation in the module refers to them.
   Known: both exist in all three regions at the same offsets and sizes, and the section is 332 bytes shorter without the
   tail and every later object is 4 bytes lower without the word. MWCC keeps an unused `= 0` definition in place among its
   neighbours and puts unused uninitialised objects after every used one, so they read like variables the shipped code no
   longer touches. Not known: their real types, split and names (the names here are invented). */
extern s32 customize_bss_unused_14;
extern u8 customize_bss_tail[0x14C];

/* ---- the TU's .data ---- */
extern s16 customize_menu_exit_delay[6];
extern s32 customize_exit_submode;
extern s32 customize_disp_event_id;
extern u32 customize_memcard_disp_event[2];
extern s16 customize_cursor_car;
extern char *customize_confirm_return_unsaved_texts[6];
extern char *customize_confirm_save_parts_texts[6];
extern char *customize_confirm_save_color_texts[6];
extern char *customize_confirm_save_changes_texts[6];
extern char *customize_free_blocks_texts[6];
extern char *customize_no_space_texts[6];
#if VERSION != VERSION_JPN
extern char *customize_card_corrupted_texts[6];
#endif
extern char *customize_card_damaged_texts[6];
extern char *customize_insert_card_texts[6];
extern char *customize_device_unsupported_texts[6];
extern char *customize_select_slot_texts[6];
#if VERSION != VERSION_JPN
extern char *customize_continue_or_retry_texts[6];
#endif
extern char *customize_cannot_save_texts[6];
extern char *customize_no_card_texts[6];
extern char *customize_not_loaded_texts[6];
extern char *customize_not_created_texts[6];
extern char *customize_create_garage_data_texts[6];
extern char *customize_press_a_when_ready_texts[6];
extern char *customize_cancel_card_ops_texts[6];
extern char *customize_press_a_texts[6];
extern char *customize_yes_texts[6];
extern char *customize_no_texts[6];
extern const char *customize_card_slot_names[2][6];
extern char *customize_confirm_clear_registration_texts[6];
/* the shop's item table list (cmd_code_init) */
typedef struct {
    s32 count;
    u32 **tables;
} CustomizeCmdCodeList;
extern CustomizeCmdCodeList customize_cmd_codes;
extern s16 customize_car_load_lod_shift;
extern s32 customize_vehicle_sel_archive;
extern s32 customize_parts_archive;
/* a scene: its name and its init, main and exit functions */
typedef struct {
    char name[32];
    void (*func[3])(void);
} CustomizeSubmode;
extern CustomizeSubmode customize_submodes[21];
/* a text menu entry (0x24 bytes): column, row, the next mode and the label */
typedef struct {
    u8 column;
    u8 row;
    s16 submode;
    char label[0x20];
} MenuEntry;
extern MenuEntry customize_edit_car_menu[5];
extern MenuEntry customize_garage_menu_entries[4];

/* ---- this TU's functions ---- */
void customize_set_parts_from_garage_slot(s16 garage_slot, s32 check_owned);
void _prolog(void);
void customize_mode_main(void);
void customize_mode_draw(void);
void _epilog(void);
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
    CUSTOMIZE_EN("Return to previous screen\nwithout saving changes. OK?"), CUSTOMIZE_EURO("Ohne Speichern zur\374ck zum\n vorherigen Bildschirm. Einverstanden?", "Voulez-vous retourner \340 l'\351cran\n pr\351c\351dent sans sauvegarder les changements?", "\277Deseas volver a la pantalla\n anterior sin guardar los cambios?", "Vuoi tornare allo schermo\n precedente senza salvare?"), "\214\273[\202\260\202\361]\215\335[\202\264\202\242]\202\314\225\317[\202\326\202\361]\215X[\202\261\202\244]\202\360\203Z\201[\203u\202\271\202\270\202\311\n\221O\202\314\211\346\226\312\202\311\226\337[\202\340\202\307]\202\350\202\334\202\267\201B\202\346\202\353\202\265\202\242\202\305\202\267\202\251?\n",
};

char *customize_confirm_save_parts_texts[6] = {
    CUSTOMIZE_EN("Selected parts and pilot.\nSave and return to\nthe previous screen. OK?"), CUSTOMIZE_EURO("Zubeh\366r und Pilot wurden ausgew\344hlt.\n Speichern und zum vorherigen\n Bildschirm zur\374ckkehren?", "Le pilote et les \351l\351ments ont\n \351t\351 s\351lectionn\351s. Voulez-vous\n sauvegarder et retourner \340 l'\351cran pr\351c\351dent?", "Has seleccionado m\363dulos y un\n piloto. \277Deseas guardar los\n datos y volver a la pantalla anterior?", "Selezionati pezzi e pilota.\n Vuoi salvare e tornare\n allo schermo precedente?"), "\214\273[\202\260\202\361]\215\335[\202\264\202\242]\202\314\203p\201[\203c\201A\203p\203C\203\215\203b\203g\202\311\214\210\222\350\202\265\202\334\202\267\201B\n\203Z\201[\203u\202\265\202\304\221O\202\314\211\346\226\312\202\311\226\337[\202\340\202\307]\202\350\202\334\202\267\201B\202\346\202\353\202\265\202\242\202\305\202\267\202\251?\n",
};

char *customize_confirm_save_color_texts[6] = {
    CUSTOMIZE_EN("Select the current color.\nSave and return to\nthe previous screen. OK?"), CUSTOMIZE_EURO("Aktuelle Farbe ausw\344hlen.\n Speichern und zum vorherigen\n Bildschirm zur\374ckkehren?", "La couleur actuelle a \351t\351\n s\351lectionn\351e. Voulez-vous sauvegarder\n et retourner \340 l'\351cran pr\351c\351dent?", "Han combiado los colores. \277Deseas\n guardar los datos y volver\n a la pantalla anterior?", "Colore attuale selezionato.\n Vuoi salvare e tornare allo\n schermo precedente?"), "\214\273[\202\260\202\361]\215\335[\202\264\202\242]\202\314\203J\203\211\201[\202\311\214\210\222\350\202\265\202\334\202\267\201B\n\203Z\201[\203u\202\265\202\304\221O\202\314\211\346\226\312\202\311\226\337[\202\340\202\307]\202\350\202\334\202\267\201B\202\346\202\353\202\265\202\242\202\305\202\267\202\251?\n",
};

char *customize_confirm_save_changes_texts[6] = {
    CUSTOMIZE_EN("Save current changes. OK?"), CUSTOMIZE_EURO("Aktuelle \304nderungen speichern?", "Voulez-vous sauvegarder\n les derniers changements?", "\277Deseas guardar los cambios?", "Vuoi salvare i cambiamenti attuali?"), "\214\273[\202\260\202\361]\215\335[\202\264\202\242]\202\314\225\317[\202\326\202\361]\215X[\202\261\202\244]\202\360\203Z\201[\203u\202\265\202\334\202\267\201B\n\202\346\202\353\202\265\202\242\202\305\202\267\202\251?",
};

char *customize_free_blocks_texts[6] = {
    CUSTOMIZE_EN("There are %d free blocks of space\non the Memory Card in SLOT."), CUSTOMIZE_EURO("Auf der Memory Card (Speicherkarte)\n in SLOT stehen %d Bl\366cke zur Verf\374gung.", "Il y a %d blocs libres sur la Memory\n Card (carte m\351moire) dans le SLOT. ", "El n\372mero de bloques libres que hay en la\nMemory Card (tarjeta de memoria) de la SLOT es %d.", "Blocchi liberi nella Memory Card\n (Scheda Memoria) nello SLOT: %d."), "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\315\n%d\203u\203\215\203b\203N\202\314\213\363[\202\240]\202\253\202\252\202\240\202\350\202\334\202\267",
};

char *customize_garage_not_saved_texts[6] = {
    CUSTOMIZE_EN("Garage Data was not saved."), CUSTOMIZE_EURO("Fuhrpark-Daten wurden nicht\n gespeichert.", "Les donn\351es du garage n'ont\n pas \351t\351 sauvegard\351es.", "No se han guardado los\n datos del garaje.", "I dati garage non sono\n stati salvati."), "\203K\203\214\201[\203W\203f\201[\203^\202\315\203Z\201[\203u\202\263\202\352\202\334\202\271\202\361\202\305\202\265\202\275",
};

char *customize_no_space_texts[6] = {
    CUSTOMIZE_EN("There is not enough free space on the Memory Card in SLOT.\nTo save F-ZERO GX Garage Data, you need at least 1 free file and\n18 free blocks. (To manage files on the Memory Card, please go to\nthe Nintendo GameCube Memory Card management screen.)"), CUSTOMIZE_EURO("Es befindet sich nicht gen\374gend freier Platz auf der Memory Card\n(Speicherkarte) in Steckplatz A. F-ZERO GX Fuhrpark-Daten ben\366tigen\nzum Speichern 1 Datei und 18 Bl\366cke. (Bitte rufe den Memory Card\n(Speicherkarten)-Bildschirm auf, um die Inhalte deiner Memory Card\n(Speicherkarte) zu verwalten.)", "Il n'y a pas assez d'espace libre sur la Memory Card (carte\nm\351moire) dans le Slot A. F-ZERO GX n\351cessite au moins 1 fichier\net 18 blocs pour \352tre sauvegard\351. Pour g\351rer le contenu de\nvotre Memory Card (carte m\351moire), utilisez l'Ecran Memory\nCard (carte m\351moire).", "No hay espacio libre suficiente en la Memory Card (tarjeta de\nmemoria) de la Ranura A. Para guardar datos del garaje de F-ZERO GX,\nse requiere al menos 1 archivo y 18 bloques libres. Para reorganizar\nel contenido de la Memory Card (tarjeta de memoria), ve a la pantalla\nMemory Card (tarjeta de memoria) de la consola Nintendo GameCube. ", "Lo spazio libero nella Memory Card (Scheda Memoria) nello Slot A\n\350 insufficiente. Per salvare i dati garage di F-ZERO GX sono\nnecessari 1 file e 18 blocchi. Per organizzare i file nella Memory\nCard (Scheda Memoria) utilizza lo schermo Memory Card\n(Scheda Memoria) del Nintendo GameCube."), "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\311\202\315\213\363\202\253\227e\227\312\202\252\202\310\202\242\202\251\201A\203t\203@\203C\203\213\220\224\202\314\220\247\214\300\202\360\n\211z\202\246\202\304\202\265\202\334\202\242\202\334\202\267\201B\203Z\201[\203u\202\267\202\351\202\311\202\315\217\255\202\310\202\255\202\306\202\340\203t\203@\203C\203\2131\202\302\202\306\n18\203u\203\215\203b\203N\225K\227v\202\305\202\267\201B(\203\201\203\202\203\212\201[\203J\201[\203h\202\314\223\340\227e\202\360\220\256\227\235\202\267\202\351\202\311\202\315\201A\n\226{\221\314\202\314\203\201\203\202\203\212\201[\203J\201[\203h\211\346\226\312\202\305\215s\202\310\202\301\202\304\202\255\202\276\202\263\202\242)",
};

#if VERSION != VERSION_JPN
char *customize_card_corrupted_texts[6] = {
    CUSTOMIZE_EN("The Memory Card in SLOT\nis corrupted and cannot be used."), CUSTOMIZE_EURO("Die Memory Card (Speicherkarte) in SLOT\nist besch\344digt und kann\nnicht verwendet werden.", "La Memory Card (carte m\351moire) dans\nle SLOT est endommag\351e et ne\npeut pas \352tre utilis\351e.", "La Memory Card (tarjeta de memoria) de la\nSLOT est\341 da\361ada y no\npuede utilizarse.", "I dati nella Memory Card (Scheda\nMemoria) nello SLOT sono danneggiati\ne non possono essere utilizzati."), "\203G\203\223\203R\201[\203h\202\252\202\250\202\251\202\265\202\242\202\305\202\267\202\346",
};
#endif

char *customize_card_damaged_texts[6] = {
    CUSTOMIZE_EN("The Memory Card in SLOT\nis damaged and cannot be used."), CUSTOMIZE_EURO("Die Memory Card (Speicherkarte) in SLOT\nist besch\344digt und kann\nnicht verwendet werden.", "La Memory Card (carte m\351moire) dans\nle SLOT est endommag\351e et ne\npeut pas \352tre utilis\351e.", "La Memory Card (tarjeta de memoria) de la\nSLOT est\341 da\361ada y no\npuede utilizarse.", "I dati nella Memory Card (Scheda\nMemoria) nello SLOT sono danneggiati\ne non possono essere utilizzati."), "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\315\201A\203f\201[\203^\202\252\n\202\261\202\355\202\352\202\304\202\242\202\351\202\314\202\305\216g[\202\265]\227p[\202\346\202\244]\202\305\202\253\202\334\202\271\202\361\201B",
};

char *customize_insert_card_texts[6] = {
    CUSTOMIZE_EN("Please insert a functional Memory Card in SLOT."), CUSTOMIZE_EURO("Bitte stecke eine funktionierende\nMemory Card (Speicherkarte) in SLOT.", "Veuillez ins\351rer une Memory Card\n(carte m\351moire) valide dans le SLOT.", "Inserta una Memory Card (tarjeta de\nmemoria) v\341lida en la SLOT.", "Inserisci una Memory Card\n(Scheda Memoria) idonea nello SLOT."), "SLOT\202\311\216g[\202\265]\227p[\202\346\202\244]\202\267\202\351\203\201\203\202\203\212\201[\203J\201[\203h\202\360\202\263\202\265\202\304\202\255\202\276\202\263\202\242",
};

char *customize_device_unsupported_texts[6] = {
    CUSTOMIZE_EN("The device in SLOT is not supported.\nPlease insert a Memory Card."), CUSTOMIZE_EURO("Das Objekt in SLOT wird nicht als Memory Card\n(Speicherkarte) anerkannt. Bitte\nstecke eine Memory Card (Speicherkarte) ein.", "L'objet ins\351r\351 dans le SLOT\nn'est pas valide. Remplacez-le par\nune Memory Card (carte m\351moire).", "El objeto insertado en la SLOT no\nes v\341lido. Inserta una\nMemory Card (tarjeta de memoria).", "L'oggetto presente nello SLOT non \350 idoneo.\nInserisci una Memory Card (Scheda Memoria) idonea."), "SLOT\202\311\202\315\203\201\203\202\203\212\201[\203J\201[\203h\210\310[\202\242]\212O[\202\252\202\242]\202\314\202\340\202\314\202\252\n\202\263\202\263\202\301\202\304\202\242\202\334\202\267\201B",
};

char *customize_select_slot_texts[6] = {
    CUSTOMIZE_EN("Please select the Memory Card Slot to be used."), CUSTOMIZE_EURO("Bitte w\344hle einen Steckplatz f\374r\ndie Memory Card (Speicherkarte) aus.", "Veuillez s\351lectionner le\nSlot que vous voulez utiliser.", "Selecciona la ranura que\nvas a utilizar.", "Seleziona lo Slot per Memory Card\n(Scheda Memoria) da utilizzare."), "\216g[\202\265]\227p[\202\346\202\244]\202\267\202\351\203\201\203\202\203\212\201[\203J\201[\203h\203X\203\215\203b\203g\202\360\n\221I[\202\246\202\347]\202\361\202\305\202\255\202\276\202\263\202\242",
};

#if VERSION != VERSION_JPN
char *customize_continue_or_retry_texts[6] = {
    CUSTOMIZE_EN("\203\237\201cContinue without saving\n\203\262\201cTry again"), CUSTOMIZE_EURO("\203\237-Knopf: Ohne Speichern fortfahren\n \203\262-Knopf: Wiederholen", "Bouton \203\237: Continuer sans sauvegarder\n Bouton \203\262: R\351essayer", "Bot\363n \203\237: continuar sin guardar\n Bot\363n \203\262: volver a intentarlo", "Pulsante \203\237: Prosegui senza salvare Pulsante\n \203\262: Riprova"), "",
};
#endif

char *customize_cannot_save_texts[6] = {
    CUSTOMIZE_EN("Garage Data cannot be saved.\nContinue without saving?"), CUSTOMIZE_EURO("Fuhrpark-Daten k\366nnen nicht\ngespeichert werden.\nFortfahren ohne Speichern?", "Les donn\351es du garage n'ont\npas pu \352tre sauvegard\351es.\nVoulez-vous continuer sans sauvegarder?", "No se pueden guardar los datos del garaje.\n\277Deseas continuar sin guardar?", "Non \350 possibile salvare i dati garage.\nContinuare senza salvare?"), "\202\261\202\314\202\334\202\334\202\305\202\315\201A\203K\203\214\201[\203W\203f\201[\203^\202\360\n\203Z\201[\203u\202\305\202\253\202\334\202\271\202\361\202\252\202\346\202\353\202\265\202\242\202\305\202\267\202\251?",
};

char *customize_no_card_texts[6] = {
    CUSTOMIZE_EN("No Memory Card was detected.\nGarage Data could not be loaded."), CUSTOMIZE_EURO("Es wurde keine Memory Card (Speicherkarte)\ngefunden. Fuhrpark-Daten k\366nnen\nnicht geladen werden.", "Aucune Memory Card (carte m\351moire)\nn'est d\351tect\351e. Les donn\351es du\ngarage ne peuvent pas \352tre charg\351es.", "No se ha detectado ninguna Memory\nCard (tarjeta de memoria).\nNo se han cargado los datos del garaje.", "Non \350 stata trovata alcuna Memory\nCard (Scheda Memoria).\nImpossibile caricare i dati garage."), "\203\201\203\202\203\212\201[\203J\201[\203h\202\252\214\251[\202\335]\202\302\202\251\202\350\202\334\202\271\202\361\201B\n\203K\203\214\201[\203W\203f\201[\203^\202\360\203\215\201[\203h\202\305\202\253\202\334\202\271\202\361\202\305\202\265\202\275\201B",
};

char *customize_not_loaded_texts[6] = {
    CUSTOMIZE_EN("Garage Data was not loaded."), CUSTOMIZE_EURO("Fuhrpark-Daten wurden nicht geladen.", "Les donn\351es du garage\nn'ont pas \351t\351 charg\351es.", "No se han cargado los datos del garaje.", "I dati garage non sono stati caricati."), "\203K\203\214\201[\203W\203f\201[\203^\202\315\203\215\201[\203h\202\263\202\352\202\334\202\271\202\361\202\305\202\265\202\275\201B",
};

char *customize_not_created_texts[6] = {
    CUSTOMIZE_EN("Garage Data was not created."), CUSTOMIZE_EURO("Fuhrpark-Daten wurden nicht erstellt.", "Les donn\351es du garage\nn'ont pas \351t\351 cr\351\351es.", "No se han creado los datos del garaje.", "I dati garage non sono stati creati."), "\203K\203\214\201[\203W\203f\201[\203^\202\315\215\354[\202\263\202\255]\220\254[\202\271\202\242]\202\263\202\352\202\334\202\271\202\361\202\305\202\265\202\275\201B",
};

char *customize_create_garage_data_texts[6] = {
    CUSTOMIZE_EN("There is no Garage Data on the Memory\nCard in SLOT. Would you like to create\nGarage Data on the Memory Card in SLOT?\n(1 free file and 18 free blocks are required.)"), CUSTOMIZE_EURO("Es befinden sich keine Fuhrpark-Daten auf der\nMemory Card (Speicherkarte) in SLOT. Sollen jetzt\nFuhrpark-Daten auf der Memory Card (Speicherkarte)\nin SLOT erstellt werden? (Dazu werden 1 Datei und\n 18 Bl\366cke ben\366tigt.)", "Il n'y a pas de donn\351es de garage sur la Memory Card\n(carte m\351moire) dans le SLOT. Voulez-vous cr\351er\ndes donn\351es de garage sur la Memory Card (carte\nm\351moire) dans le SLOT? (1 fichier libre et\n18 blocs libres sont n\351cessaires)", "No hay ning\372n archivo de datos del garaje en la\nMemory Card (tarjeta de memoria) de la SLOT.\n\277Quieres crear uno? (Se requiere 1 archivo\ny 18 bloques libres).", "Nella Memory Card (Scheda Memoria) nello SLOT non\nsono presenti dati garage. Vuoi creare i dati garage\nnella Memory Card (Scheda Memoria) nello SLOT?\nSono necessari 1 file e 18 blocchi liberi."), "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\311\202\315\203K\203\214\201[\203W\203f\201[\203^\202\252\n\202\240\202\350\202\334\202\271\202\361\201BSLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\311\n\203K\203\214\201[\203W\203f\201[\203^\202\360\215\354[\202\263\202\255]\220\254[\202\271\202\242]\202\265\202\304\202\340\202\346\202\353\202\265\202\242\202\305\202\267\202\251?\n(18\203u\203\215\203b\203N\216g[\202\265]\227p[\202\346\202\244]\202\265\202\334\202\267)",
};

char *customize_press_a_when_ready_texts[6] = {
    CUSTOMIZE_EN("Once you're ready, press the \203\237 Button.\nPress the \203\240 Button to cancel."), CUSTOMIZE_EURO("Sobald du bereit bist, dr\374cke \203\237-Knopf.\nDr\374cke \203\240-Knopf, um den Vorgang abzubrechen.", "Appuyez sur \203\237 lorsque vous \352tes pr\352t.\nAppuyez sur \203\240 pour annuler.", "Pulsa \203\237 para empezar.\nPulsa \203\240 para cancelar.", "Una volta terminato premi \203\237.\n Premi \203\240 per annullare."), "\217\200[\202\266\202\343]\224\365[\202\361\202\321]\202\252\202\305\202\253\202\275\202\347\203\237\202\360\211\237[\202\250]\202\265\202\304\202\255\202\276\202\263\202\242\201B\n\203\240\202\305\203L\203\203\203\223\203Z\203\213\202\265\202\334\202\267\201B",
};

char *customize_cancel_card_ops_texts[6] = {
    CUSTOMIZE_EN("Cancel Memory Card operations."), CUSTOMIZE_EURO("Memory Card (Speicherkarten)-Vorg\344nge\n abgebrochen.", "Annuler les op\351rations sur\n la Memory Card (carte m\351moire).", "Cancelar las operaciones de la\n Memory Card (tarjeta de memoria)", "Annulla le operazioni nella\n Memory Card (Scheda Memoria)."), "\203\201\203\202\203\212\201[\203J\201[\203h\202\314\215\354[\202\263\202\254]\213\306[\202\345\202\244]\202\360\203L\203\203\203\223\203Z\203\213\202\265\202\334\202\265\202\275\201B",
};

char *customize_press_a_texts[6] = {
    CUSTOMIZE_EN("Please Press the \203\237 Button."), CUSTOMIZE_EURO("Bitte dr\374cke \203\237.", "Veuillez appuyer sur \203\237.", "Pulsa \203\237. ", "Premi \203\237."), "\203\237\202\360\211\237[\202\250]\202\265\202\304\202\255\202\276\202\263\202\242\201B",
};

char *customize_yes_texts[6] = {
    CUSTOMIZE_EN("YES"), CUSTOMIZE_EURO("JA", "OUI", "S\315", "S\315"), "\202\315\202\242",
};

char *customize_no_texts[6] = {
    CUSTOMIZE_EN(VERSION_SELECT("NO", "NO\n", "NO")), CUSTOMIZE_EURO("NEIN", "NON", "NO", "NO"), "\202\242\202\242\202\246",
};

const char *customize_card_slot_names[2][6] = {
    {CUSTOMIZE_EN("Slot A"), CUSTOMIZE_EURO("Steckplatz A", "Slot A", "Ranura A", "Slot A"), "\203X\203\215\203b\203gA"},
    {CUSTOMIZE_EN("Slot B"), CUSTOMIZE_EURO("Steckplatz B", "Slot B", "Ranura B", "Slot B"), "\203X\203\215\203b\203gB"},
};

char *customize_confirm_clear_registration_texts[6] = {
    CUSTOMIZE_EN("Clearing registration. OK?"), CUSTOMIZE_EURO("Anmeldung l\366schen?", "Voulez-vous annuler l'enregistrement?", "\277Deseas borrar el registro?", "Vuoi cancellare la registrazione?"), "\223o[\202\306\202\244]\230^[\202\353\202\255]\202\360\203N\203\212\203A\202\265\202\334\202\267\201B\n\202\346\202\353\202\265\202\242\202\305\202\267\202\251?",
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

    load_queue_file("vehicle/vehicle_sel.arc.lz", 2);
    load_queue_file("vehicle_parts/parts_all.arc.lz", 2);
    for (k = 0; k < 0x2C; k++) {
        CustomizeShopItem info;
        game_progress_get_item(k, &info);
        if (info.kind == 1 && (id = info.content_id) >= 0) {
            sprintf(tpl, "%s/selst%02d.tpl.lz", "stage", id);
            sprintf(gma, "%s/selst%02d.gma.lz", "stage", id);
            load_queue_file(tpl, 1);
            load_queue_file(gma, 1);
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
CustomizeEntry *customize_car_models;
CustomizeEntry customize_garage_car_models[4] __attribute__((aligned(32)));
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
CustomizeGridCell customize_car_map_cells[7][7];
s32 customize_car_bitmaps_loaded[45];
CustomizeModel customize_garage_projections[4];
CustomizeItem customize_part_infos[75];
u32 customize_cleared_garage_slots;
u8 customize_dialog_choice;
CustomizeCamera customize_camera;
CustomizeStockParts customize_part_models __attribute__((aligned(32)));
CustomizeCarLoad customize_car_loads[41];
s32 customize_cmd_code_applied;
CustomizeShopItem customize_shop_items[44];
s16 customize_shop_item_count;
CustomizeItem customize_parts_by_kind[3][25];
CustomizeItem customize_shop_parts[75];
s16 customize_shop_part_count;
CustomizeEntry *customize_emb_car_entry;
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
    customize_panel.car = 6;
}

/* 1 while a fade or another task keeps the scenes from reading the pads */
static s32 customize_input_blocked(void) {
    if ((customize_state.status & 0x80000000) && !(customize_state.status & 1) && !(customize_state.flags & 2)) {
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
    if (customize_garage[garage_slot].flags & 0x80000000) {
        if (customize_garage[garage_slot].flags & 0x40000000) {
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
                customize_panel.car = 6;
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
    mode_next_submode = 0x5C;
    customize_state.flags |= 0x80000000;
    rel_loader_mode_main = customize_mode_main;
    rel_loader_mode_draw = customize_mode_draw;
    rel_loader_submode_init = customize_submode_init;
    customize_car_models = alloc_from_heap(__OSCurrHeap, 41 * sizeof(CustomizeEntry), "customize.c", VERSION_SELECT(0x3ED, 0x414, 0x3D4));
    for (i = 0; i < 0x29; i++) {
        memset(&customize_car_models[i], 0, sizeof(CustomizeEntry));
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
    bitmap_load(0x9A);
    bitmap_load(0xA0);
    bitmap_load(0x89);
    scene_models_load(1);
    scene_models_load(3);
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
    customize_shown_tickets = (count > 99999) ? 99999 : count;
    preload_archives();
}

/* ==== customize_mode_main ==== */




void customize_mode_main(void) {
    customize_main_noop();
    customize_update_anim();

    if (mode_current_submode == 0x5c) {
        if (PAD_BIT(pad_buttons[0].pressed.buttons, 9)) {
            fade_begin(0, 0xf, customize_disp_event_manager);
            system_cursor.countdown = 0x10;
            sound_se_play(0xA9010200);
            sound_fade_flags |= 0x24;
        }

        if (system_cursor.countdown > 0) {
            if (--system_cursor.countdown == 0) {
                mode_next = 1;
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
    bitmap_free(0x9A);
    bitmap_free(0x89);
    scene_models_free(1);
    scene_models_free(3);
    mem_util_set(&customize_garage, 0, 0x20700);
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

    *flags |= 0x80000000;
    *flags &= 0xBFFFFFFF;
    return 0;
}

s32 customize_mark_garage_slot_custom(s16 *index) {
    u32 *flags = &customize_garage[*index].flags;

    *flags |= 0x80000000;
    *flags |= 0x40000000;
    return 0;
}

s32 customize_mark_garage_slot_empty(s16 *index) {
    u32 *flags = &customize_garage[*index].flags;

    *flags &= 0xbfffffffu;
    *flags &= 0x7fffffffu;
    return 0;
}

CustomizeSubmode customize_submodes[21] = {
    {"SMD_CUST_TOP", {mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit}},
    {"SMD_CUST_MENU", {customize_menu_init, customize_menu_main, customize_menu_exit}},
    {"SMD_CUST_MEMCARD_SAVE", {customize_memcard_save_init, customize_memcard_save_main, customize_memcard_save_exit}},
    {"SMD_CUST_MEMCARD_LOAD", {customize_memcard_load_init, customize_memcard_load_main, customize_memcard_load_exit}},
    {"SMD_CUST_GARAGE", {customize_garage_init, customize_garage_main, customize_garage_exit}},
    {"SMD_CUST_FZCAR_SEL", {customize_fzcar_sel_init, customize_fzcar_sel_main, customize_fzcar_sel_exit}},
    {"SMD_CUST_GARAGE_MENU", {customize_garage_menu_init, customize_garage_menu_main, customize_garage_menu_exit}},
    {"SMD_CUST_EMB_TOPMENU", {customize_emb_topmenu_init, customize_emb_topmenu_main, customize_emb_topmenu_exit}},
    {"SMD_CUST_EMB_MENU", {customize_emb_menu_init, customize_emb_menu_main, customize_emb_menu_exit}},
    {"SMD_CUST_EMB_MAKER", {emblem_maker_init, emblem_maker_main, emblem_maker_exit}},
    {"SMD_CUST_EMB_PRO", {customize_emb_pro_init, customize_emb_pro_main, customize_emb_pro_exit}},
    {"SMD_CUST_EMB_MEM", {customize_emb_mem_init, customize_emb_mem_main, customize_emb_mem_exit}},
    {"SMD_CUST_SHOP_MENU", {customize_shop_menu_init, customize_shop_menu_main, customize_shop_menu_exit}},
    {"SMD_CUST_PASTE", {emb_paste_init, emb_paste_main, emb_paste_exit}},
    {"SMD_CUST_MACHINE_NAME", {customize_machine_name_init, customize_machine_name_main, customize_machine_name_exit}},
    {"SMD_CUST_PILOT_SEL", {customize_pilot_sel_init, customize_pilot_sel_main, customize_remove_disp_event}},
    {"SMD_CUST_PARTS_CUST", {customize_parts_cust_init, customize_parts_cust_main, customize_parts_cust_exit}},
    {"SMD_CUST_COLCH_MENU", {customize_colch_menu_init, customize_colch_menu_main, customize_colch_menu_exit}},
    {"SMD_CUST_CAR_SHOP_MENU", {customize_car_shop_menu_init, customize_car_shop_menu_main, customize_car_shop_menu_exit}},
    {"SMD_CUST_SHOP_TOP", {customize_shop_top_init, customize_shop_top_main, customize_shop_top_exit}},
    {"SMD_CUST_ITEM_SHOP", {customize_item_shop_init, customize_item_shop_main, customize_item_shop_exit}},
};

/* ==== customize_submode_init ==== */


void customize_submode_init(void) {
    CustomizeSubmode *scene;
    s16 index;

    scene = customize_submodes;
    index = mode_current_submode;
    scene += index - 0x5b;
    rel_loader_submode_main = scene->func[1];
    rel_loader_submode_exit = scene->func[2];
    scene->func[0]();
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
    if (main_language != 5) {
        font_enable_flags(0x80000000);
        font_set_space_scale(0.5f);
        font_set_spacing(-1.0f, 4.0f);
    }
#endif
    customize_str_replace(buffer, text, "SLOT", customize_card_slot_names[save_slot][main_language]);
    customize_str_replace(buffer, buffer, "SLOT", customize_card_slot_names[save_slot][main_language]);
    customize_str_replace(buffer, buffer, "SLOT", customize_card_slot_names[save_slot][main_language]);
    if (text == customize_no_space_texts[main_language]) {
        sprite_draw_text_in_frame(&color, buffer, 320.0f, 150.0f, 0.09f, 30.0f, 0.55f);
    } else {
        sprite_draw_text_in_frame(&color, buffer, 320.0f, 150.0f, 0.09f, 30.0f, 0.75f);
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
    font_set_align(9);
#if VERSION != VERSION_JPN
    if (main_language != 5) {
        font_enable_flags(0x80000000);
        font_set_space_scale(0.5f);
        font_set_spacing(-1.0f, 4.0f);
    }
#endif
    font_set_pos(288.0f, CUSTOMIZE_CONFIRM_Y);
    font_set_align(10);
    if (*choice == 0) {
        font_begin_highlight_bounds();
        {
            GXColor white0 = {0xFF, 0xFF, 0xFF, 0x00};
            font_set_color(white0);
        }
        CUSTOMIZE_CONFIRM_SCALE
        font_printf("%s", customize_yes_texts[main_language]);
        font_draw_highlight(color, 0.09f, 10.0f);
    } else {
        {
            GXColor grey0 = {0x70, 0x70, 0x70, 0x00};
            font_set_color(grey0);
        }
        {
            GXColor black0 = {0x00, 0x00, 0x00, 0x00};
            font_set_add_color(black0);
        }
        CUSTOMIZE_CONFIRM_SCALE
        font_printf("%s", customize_yes_texts[main_language]);
    }
    font_set_pos(352.0f, CUSTOMIZE_CONFIRM_Y);
    font_set_align(8);
    if (*choice == 0) {
        {
            GXColor grey1 = {0x70, 0x70, 0x70, 0x00};
            font_set_color(grey1);
        }
        {
            GXColor black1 = {0x00, 0x00, 0x00, 0x00};
            font_set_add_color(black1);
        }
        CUSTOMIZE_CONFIRM_SCALE
        font_printf("%s", customize_no_texts[main_language]);
    } else {
        font_begin_highlight_bounds();
        {
            GXColor white1 = {0xFF, 0xFF, 0xFF, 0x00};
            font_set_color(white1);
        }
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
    font_set_align(9);
#if VERSION != VERSION_JPN
    if (main_language != 5) {
        font_enable_flags(0x80000000);
        font_set_space_scale(0.5f);
        font_set_spacing(-1.0f, 4.0f);
    }
#endif
    font_set_pos(288.0f, 300.0f);
    font_set_align(10);
    if (*choice == 0) {
        font_begin_highlight_bounds();
        {
            GXColor c = {0xFF, 0xFF, 0xFF, 0x00};
            font_set_color(c);
        }
        font_printf("%s", customize_card_slot_names[0][main_language]);
        font_draw_highlight(color, 0.09f, 10.0f);
    } else {
        {
            GXColor c = {0x70, 0x70, 0x70, 0x00};
            font_set_color(c);
        }
        {
            GXColor c = {0x00, 0x00, 0x00, 0x00};
            font_set_add_color(c);
        }
        font_printf("%s", customize_card_slot_names[0][main_language]);
    }
    font_set_pos(352.0f, 300.0f);
    font_set_align(8);
    if (*choice == 0) {
        {
            GXColor c = {0x70, 0x70, 0x70, 0x00};
            font_set_color(c);
        }
        {
            GXColor c = {0x00, 0x00, 0x00, 0x00};
            font_set_add_color(c);
        }
        font_printf("%s", customize_card_slot_names[1][main_language]);
    } else {
        font_begin_highlight_bounds();
        {
            GXColor c = {0xFF, 0xFF, 0xFF, 0x00};
            font_set_color(c);
        }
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
    font_set_align(9);
    message_position(y);
    font_set_spacing(-1.0f, 8.0f);

#if VERSION != VERSION_JPN
    if (main_language != 5) {
        font_enable_flags(0x80000000);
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
    font_set_align(9);
#if VERSION != VERSION_JPN
    if (main_language != 5) {
        font_enable_flags(0x80000000);
        font_set_space_scale(0.5f);
        font_set_spacing(-1.0f, 4.0f);
    }
#endif
    font_set_pos(288.0f, 300.0f);
    font_set_align(10);
    if (*choice == 0) {
        font_begin_highlight_bounds();
        {
            GXColor c = {0xFF, 0xFF, 0xFF, 0x00};
            font_set_color(c);
        }
        font_printf("%s", customize_card_slot_names[0][main_language]);
        font_draw_highlight(color, 0.09f, 10.0f);
    } else {
        {
            GXColor c = {0x70, 0x70, 0x70, 0x00};
            font_set_color(c);
        }
        {
            GXColor c = {0x00, 0x00, 0x00, 0x00};
            font_set_add_color(c);
        }
        font_printf("%s", customize_card_slot_names[0][main_language]);
    }
    font_set_pos(352.0f, 300.0f);
    font_set_align(8);
    if (*choice == 0) {
        {
            GXColor c = {0x70, 0x70, 0x70, 0x00};
            font_set_color(c);
        }
        {
            GXColor c = {0x00, 0x00, 0x00, 0x00};
            font_set_add_color(c);
        }
        font_printf("%s", customize_card_slot_names[1][main_language]);
    } else {
        font_begin_highlight_bounds();
        {
            GXColor c = {0xFF, 0xFF, 0xFF, 0x00};
            font_set_color(c);
        }
        font_printf("%s", customize_card_slot_names[1][main_language]);
        font_draw_highlight(color, 0.09f, 10.0f);
    }
}

#endif
/* ==== customize_memcard_load_init ==== */

void customize_memcard_load_init(void) {
    fade_begin(1, 0xf, customize_disp_event_manager);
    custom_memcard_init(customize_calc_event_manager, customize_disp_event_manager);
    event_set_manager(customize_disp_event_manager);
    customize_memcard_disp_event[0] = event_set("CustomizeMemcardDisp", (TaskCallback)CustomizeMemcardDisp, 0, 8);
    bitmap_load(0x85);
    bitmap_load(0xa1);
    save_state = 0;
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
    font_set_align(9);
    font_set_pos(320.0f, y);
    font_set_spacing(-1.0f, 8.0f);
#if VERSION != VERSION_JPN
    if (main_language != 5) {
        font_enable_flags(0x80000000);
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
    if (PAD_BIT(pad_buttons[controller].repeat.buttons, 0) || PAD_BIT(pad_buttons[controller].repeat.analog, 0)) {
        *choice = 0;
        sound_se_play(0xA9011300);
    }
    if (PAD_BIT(pad_buttons[controller].repeat.buttons, 1) || PAD_BIT(pad_buttons[controller].repeat.analog, 1)) {
        *choice = 1;
        sound_se_play(0xA9011300);
    }
}
static inline void customize_choose_card_state(s32 save_result, int allow_missing) {
    if (save_result == -6 || save_result == -13) {
        if (save_attempts > 1) save_state = 26;
        else save_state = 8;
    } else if (save_result == 0 || (allow_missing && save_result == -3)) {
        save_state = 2;
    } else if (save_result == -2) {
        save_state = 28;
    } else {
        save_state = 26;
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
    case 0:
        save_error = 0;
        save_free_blocks = 0;
        save_free_files = 0;
        save_slot = 0;
        save_state = 1;
        mem_util_set(&customize_garage, 0, 0x20700);
        save_attempts++;
        break;
    case 1:
        if (memcard_is_card_available(0) && memcard_is_card_available(1)) {
            if (save_frame == 0) sound_se_play(0xA9010600);
            customize_draw_white_window();
            customize_draw_card_dialog_text(customize_select_slot_texts[main_language], 220.0f);
            customize_draw_card_slot_choice(&save_slot);
            customize_move_choice(controller, &save_slot);
            if (PAD_BIT(pad_buttons[controller].pressed.buttons, 8)) {
                sound_se_play(0xA9011100);
                save_result = memcard_mount_and_check(save_slot);
                memcard_unmount(save_slot);
                customize_choose_card_state(save_result, 1);
            }
#if VERSION != VERSION_JPN
            else if (PAD_BIT(pad_buttons[controller].pressed.buttons, 9)) {
                mode_next_submode = 0x5C;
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
            save_state = 6;
        }
        break;
    case 2:
        save_state = 3;
        break;
    case 3:
        if (!memcard_is_card_available(save_slot)) {
            save_state = 6;
        } else if (!memcard_get_probe_result(save_slot)) {
            memcard_read_space_info(save_slot);
            memcard_get_space_info(3, &save_error, &save_free_blocks, &save_free_files);
            if (save_error) save_state = 8;
            else if (save_free_blocks >= 18 && save_free_files > 0) save_state = 13;
            else save_state = 15;
        } else {
            save_state = 6;
        }
        break;
    case 26:
        if (!memcard_get_busy_slots()) {
            save_attempts = 0;
            save_choice = 1;
            save_state = 27;
        }
        break;
    case 27:
        if (!memcard_get_busy_slots()) {
            if (save_frame == 0) sound_se_play(0xA9010600);
            customize_draw_white_window();
#if VERSION != VERSION_JPN
            if (save_result == -13 || save_result == -6)
                customize_draw_card_message(customize_card_corrupted_texts[main_language]);
            else
#endif
                customize_draw_card_message(customize_card_damaged_texts[main_language]);
            customize_draw_card_dialog_text(customize_cannot_save_texts[main_language], 240.0f);
            customize_draw_yes_no(&save_choice);
            customize_move_choice(controller, &save_choice);
            if (PAD_BIT(pad_buttons[controller].pressed.buttons, 8)) {
                if (save_choice == 0) {
                    sound_se_play(0xA9011100);
                    save_timer = 120;
                    save_state = 17;
                } else {
                    sound_se_play(0xA9011000);
                    save_state = 22;
                }
            }
        }
        break;
    case 28:
        if (!memcard_get_busy_slots()) {
            save_choice = 1;
            save_state = 29;
        }
        break;
    case 29:
        if (!memcard_get_busy_slots()) {
            if (save_frame == 0) sound_se_play(0xA9010600);
            customize_draw_white_window();
            customize_draw_card_message(customize_device_unsupported_texts[main_language]);
#if VERSION == VERSION_JPN
            customize_draw_card_dialog_text(customize_cannot_save_texts[main_language], 240.0f);
            customize_draw_yes_no(&save_choice);
            customize_move_choice(controller, &save_choice);
            if (PAD_BIT(pad_buttons[controller].pressed.buttons, 8)) {
                if (save_choice == 0) {
                    sound_se_play(0xA9011100);
                    save_timer = 120;
                    save_state = 17;
                } else {
                    sound_se_play(0xA9011000);
                    save_state = 22;
                }
            }
#else
            customize_draw_card_dialog_text(customize_continue_or_retry_texts[main_language], 280.0f);
            if (PAD_BIT(pad_buttons[0].pressed.buttons, 8)) {
                sound_se_play(0xA9011100);
                save_timer = 120;
                save_state = 17;
            } else if (PAD_BIT(pad_buttons[0].pressed.buttons, 11)) {
                sound_se_play(0xA9011000);
                save_state = 22;
            }
#endif
        }
        break;
    case 6:
        if (!memcard_get_busy_slots()) {
            save_timer = 120;
            save_state = 7;
        }
        break;
    case 7:
        if (!memcard_get_busy_slots()) {
            if (save_frame == 0) sound_se_play(0xA9010600);
            customize_draw_white_window();
            customize_draw_card_dialog_text(customize_no_card_texts[main_language], 240.0f);
            if (save_timer-- < 0) {
                save_slot = 2;
                mode_next_submode = 0x5F;
            }
        }
        break;
    case 4:
        if (!memcard_get_busy_slots()) save_state = 5;
        break;
    case 5:
        if (!memcard_get_busy_slots()) {
            if (save_error) save_state = 8;
            else save_state = 11;
        }
        break;
    case 8:
        if (!memcard_get_busy_slots()) {
            custom_memcard_request_load(&customize_garage, save_slot);
            save_state = 9;
        }
        break;
    case 9:
        if (!memcard_get_busy_slots()) {
            save_result = memcard_get_result();
            if (save_result != 0) {
                mem_util_set(&customize_garage, 0, 0x20700);
                save_state = 0;
            } else {
                save_state = 10;
            }
        }
        break;
    case 10:
        mode_next_submode = 0x5F;
        break;
    case 11:
        if (!memcard_get_busy_slots()) save_state = 12;
        break;
    case 12:
        if (!memcard_get_busy_slots()) {
            if (save_free_blocks >= 18 && save_free_files > 0) save_state = 13;
            else save_state = 15;
        }
        break;
    case 13:
        if (!memcard_get_busy_slots()) {
            save_choice = 0;
            save_state = 14;
        }
        break;
    case 14:
        if (!memcard_get_busy_slots()) {
            if (!memcard_is_card_inserted(save_slot)) {
                save_state = 22;
                break;
            }
            if (save_frame == 0) sound_se_play(0xA9010600);
            customize_draw_white_window();
            sprintf(message, customize_free_blocks_texts[main_language], save_free_blocks);
            customize_draw_card_message(message);
            customize_draw_card_dialog_text(customize_create_garage_data_texts[main_language], 240.0f);
            customize_draw_yes_no(&save_choice);
            customize_move_choice(controller, &save_choice);
            if (PAD_BIT(pad_buttons[controller].pressed.buttons, 8)) {
                if (save_choice == 0) {
                    sound_se_play(0xA9011100);
                    save_timer = 120;
                    save_state = 18;
                } else {
                    sound_se_play(0xA9011000);
                    save_state = 20;
                }
            }
        }
        break;
    case 18:
        if (!memcard_get_busy_slots()) {
            custom_memcard_request_save(&customize_garage, save_slot);
            save_state = 19;
        }
        break;
    case 19:
        if (!memcard_get_busy_slots()) {
            if ((s32)memcard_get_result() == 0) mode_next_submode = 0x5F;
            else save_state = 0;
        }
        break;
    case 20:
        if (!memcard_get_busy_slots()) {
            save_timer = 120;
            save_state = 21;
        }
        break;
    case 21:
        if (!memcard_get_busy_slots()) {
            if (save_frame == 0) sound_se_play(0xA9010600);
            customize_draw_white_window();
            customize_draw_card_dialog_text(customize_not_created_texts[main_language], 240.0f);
            if (save_timer-- < 0) mode_next_submode = 0x5F;
        }
        break;
    case 15:
        if (!memcard_get_busy_slots()) {
            save_choice = 1;
            save_state = 16;
        }
        break;
    case 16:
        if (!memcard_get_busy_slots()) {
            if (save_frame == 0) sound_se_play(0xA9010600);
            customize_draw_white_window();
            customize_draw_card_message(customize_no_space_texts[main_language]);
            customize_draw_card_dialog_text(customize_cannot_save_texts[main_language], 240.0f);
            customize_draw_yes_no(&save_choice);
            customize_move_choice(controller, &save_choice);
            if (PAD_BIT(pad_buttons[controller].pressed.buttons, 8)) {
                if (save_choice == 0) {
                    sound_se_play(0xA9011100);
                    save_timer = 120;
                    save_state = 17;
                } else {
                    sound_se_play(0xA9011000);
                    save_state = 22;
                }
            }
        }
        break;
    case 17:
        if (!memcard_get_busy_slots()) {
            if (save_frame == 0) sound_se_play(0xA9010600);
            customize_draw_white_window();
            customize_draw_card_dialog_text(customize_not_created_texts[main_language], 240.0f);
            if (save_timer-- < 0) {
                save_slot = 2;
                mode_next_submode = 0x5F;
            }
        }
        break;
    case 22:
        if (!memcard_get_busy_slots()) save_state = 23;
        break;
    case 23:
        if (!memcard_get_busy_slots()) {
            if (save_frame == 0) sound_se_play(0xA9010600);
            customize_draw_white_window();
            customize_draw_card_message(customize_insert_card_texts[main_language]);
            customize_draw_card_dialog_text(customize_press_a_when_ready_texts[main_language], 260.0f);
            if (PAD_BIT(pad_buttons[controller].pressed.buttons, 8)) {
                sound_se_play(0xA9011100);
                save_state = 0;
            } else if (PAD_BIT(pad_buttons[controller].pressed.buttons, 9)) {
                save_timer = 120;
                sound_se_play(0xA9011000);
                save_state = 24;
            }
        }
        break;
    case 24:
        if (save_frame == 0) sound_se_play(0xA9010600);
        customize_draw_white_window();
        customize_draw_card_dialog_text(customize_cancel_card_ops_texts[main_language], 240.0f);
        if (save_timer-- < 0) save_state = 25;
        break;
    case 25:
        if (!memcard_get_busy_slots()) {
            if (save_frame == 0) sound_se_play(0xA9010600);
            customize_draw_white_window();
            customize_draw_card_dialog_text(customize_not_loaded_texts[main_language], 210.0f);
            customize_draw_card_dialog_text(customize_press_a_texts[main_language], 320.0f);
            if (PAD_BIT(pad_buttons[controller].pressed.buttons, 8)) {
                sound_se_play(0xA9011100);
                save_slot = 2;
                mode_next_submode = 0x5F;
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
    if (customize_state.flags & 0x80000000) {
        bitmap_load(0x85);
        bitmap_load(0xa1);
    }
    customize_state.flags &= 0x02ffffff;
}

/* ==== customize_exit_kept_submode ==== */

void customize_exit_kept_submode(void) {
    if ((customize_state.flags & 0x40000000) && (mode_next_submode != 0x6B)) {
        customize_free_parts_cust_data();
        if (customize_disp_event_id != -1) {
            event_set_manager(customize_disp_event_manager);
            event_remove(customize_disp_event_id);
            customize_disp_event_id = -1;
        }
    } else if ((customize_state.flags & 0x20000000) && (mode_next_submode != 0x6C)) {
        customize_free_selected_machine();
        if (customize_disp_event_id != -1) {
            event_set_manager(customize_disp_event_manager);
            event_remove(customize_disp_event_id);
            customize_disp_event_id = -1;
        }
    } else if ((customize_state.flags & 0x10000000) && (mode_next_submode != 0x60)) {
        customize_free_fzcar_sel_data();
        if (customize_disp_event_id != -1) {
            event_set_manager(customize_disp_event_manager);
            event_remove(customize_disp_event_id);
            customize_disp_event_id = -1;
        }
    } else if ((customize_state.flags & 0x08000000) && (mode_next_submode != 0x68)) {
        if (customize_disp_event_id != -1) {
            event_set_manager(customize_disp_event_manager);
            event_remove(customize_disp_event_id);
            customize_disp_event_id = -1;
        }
    } else if ((customize_state.flags & 0x04000000) && (mode_next_submode != 0x5F)) {
        customize_free_garage_machines();
        if (customize_disp_event_id != -1) {
            event_set_manager(customize_disp_event_manager);
            event_remove(customize_disp_event_id);
            customize_disp_event_id = -1;
        }
    } else if (customize_state.flags & 0x01000000) {
        bitmap_free(0xA3);
        if (customize_disp_event_id != -1) {
            event_set_manager(customize_disp_event_manager);
            event_remove(customize_disp_event_id);
            customize_disp_event_id = -1;
        }
    }
    customize_state.flags &= 0x02FFFFFF;
}

/* ==== customize_memcard_save_init ==== */

void customize_memcard_save_init(void) {
    u32 flags;

    card_request_made = card_request_is_game_save = 0;
    custom_memcard_init(customize_calc_event_manager, customize_disp_event_manager);
    flags = customize_state.flags;
    customize_next_submode = -1;
    if ((flags & 0x40000000) && customize_disp_event_id == -1) {
        customize_load_parts_cust_data();
        customize_disp_event_id = event_set("CD_PartsSelDisp", (TaskCallback)CD_PartsSelDisp, 0, 8);
    } else if ((flags & 0x20000000) && customize_disp_event_id == -1) {
        customize_load_selected_machine();
        customize_disp_event_id = event_set("CD_ColChgDisp", (TaskCallback)CD_ColChgDisp, 0, 8);
    } else if ((flags & 0x10000000) && customize_disp_event_id == -1) {
        customize_load_fzcar_sel_data();
        customize_disp_event_id = event_set("CD_FZCarSelDisp", (TaskCallback)CD_FZCarSelDisp, 0, 8);
    } else if ((flags & 0x08000000) && customize_disp_event_id == -1) {
    } else if ((flags & 0x04000000) && customize_disp_event_id == -1) {
        customize_load_garage_machines();
        customize_disp_event_id = event_set("CD_SaveNoSel", (TaskCallback)CD_SaveNoSel, 0, 8);
    } else if ((flags & 0x01000000) && customize_disp_event_id == -1) {
        bitmap_load(163);
        customize_disp_event_id = event_set("CD_ShopTopDisp", (TaskCallback)CD_ShopTopDisp, 0, 8);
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
    customize_next_submode = 0x5f;
    if (customize_exit_submode != -1) {
        customize_next_submode = customize_exit_submode;
        customize_exit_submode = -1;
    }
    if ((customize_next_submode == 0x5f && !(customize_state.flags & 0x04000000)) || (customize_state.flags & 0x01000000)) {
        fade_begin(0, 0xf, customize_disp_event_manager);
        customize_cleared_u32 = 0;
    } else if (customize_next_submode == 0x5f && (customize_state.flags & 0x04000000)) {
        customize_state.flags |= 0x02000000;
    }
}

/* ==== customize_memcard_save_exit ==== */

void customize_memcard_save_exit(void) {
    if ((s32)memcard_has_error() == 1 && card_request_is_game_save == 0 || card_request_made == 0) {
        mem_util_copy(&customize_garage[customize_state.garage_slot], &customize_record_before_edit, sizeof(MachineRecord));
    } else if ((s32)memcard_has_error() != 0 && card_request_is_game_save != 0) {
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
    if (fade_is_active() == 0 && PAD_BIT(pad_buttons[idx].held.analog, 9) == 0) {
        if (entries != NULL) {
            s16 player = customize_state.controller;
            s16 d = 0;
            if (PAD_BIT(pad_buttons[player].repeat.buttons, 0) || PAD_BIT(pad_buttons[player].repeat.analog, 0) ||
                PAD_BIT(pad_buttons[player].repeat.buttons, 3) || PAD_BIT(pad_buttons[player].repeat.analog, 3)) {
                d = -1;
            }
            if (PAD_BIT(pad_buttons[player].repeat.buttons, 1) || PAD_BIT(pad_buttons[player].repeat.analog, 1) ||
                PAD_BIT(pad_buttons[player].repeat.buttons, 2) || PAD_BIT(pad_buttons[player].repeat.analog, 2)) {
                d++;
            }
            system_cursor.selected = WRAP(system_cursor.selected + d, 0, last_item);
        }
        if (PAD_BIT(pad_buttons[idx].pressed.buttons, 8)) {
            customize_menu_next_submode = entries[system_cursor.selected].submode;
            fade_begin(0, 15, customize_disp_event_manager);
            customize_menu_exit_delay[0] = 15;
            sound_fade_flags |= 0x24;
        }
    }
    if (PAD_BIT(pad_buttons[0].pressed.buttons, 9)) {
        fade_begin(0, 15, customize_disp_event_manager);
        customize_menu_exit_delay[0] = 16;
        customize_menu_next_submode = back_submode;
        sound_fade_flags |= 0x24;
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
        x = (e->column * 24 + 50);
        y = (e->row * 24 + 50);
        font_set_pos(x, y);
        font_printf("%s", e->label);
        if (i == system_cursor.selected) {
            font_set_pos(x - 24.0f - 4.0f, y);
            {
                GXColor c = {0xFF, 0x00, 0x00, 0x00};
                font_set_color(c);
            }
            font_print("\x81\x84");
            {
                GXColor c = {0xFF, 0xFF, 0xFF, 0x00};
                font_set_color(c);
            }
        }
    }
}

/* ==== customize_menu_init ==== */

void customize_menu_init(void) {
    fade_begin(1, 15, customize_disp_event_manager);
    customize_cleared_u32 = 0;
    customize_cursor_car = -1;
    event_set_manager(customize_disp_event_manager);
    if (customize_disp_event_id == -1) {
        customize_disp_event_id = event_set("CustomizeTopDisp", (TaskCallback)CustomizeTopDisp, 0, 8);
    }
    sound_bgm_play_new(sound_streams->bgm, 46);
    customize_next_submode = -1;
    bitmap_load(133);
    bitmap_load(161);
}

/* ==== customize_menu_main ==== */



static inline s16 menu_step(s16 idx) {
    s16 d = 0;

    if (PAD_BIT(pad_buttons[idx].repeat.buttons, 0) || PAD_BIT(pad_buttons[idx].repeat.analog, 0)) {
        d--;
        sound_se_play(0xA9010000);
        game_menu_frame_count = 0;
    }
    if (PAD_BIT(pad_buttons[idx].repeat.buttons, 1) || PAD_BIT(pad_buttons[idx].repeat.analog, 1)) {
        d++;
        sound_se_play(0xA9010000);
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
    if (PAD_BIT(pad_buttons[idx].pressed.buttons, 8)) {
        result = 1;
        sound_se_play(0xA9010100);
    } else if (PAD_BIT(pad_buttons[idx].pressed.buttons, 9)) {
        sound_se_play(0xA9010200);
        result = -1;
    }
    if (result) {
        fade_begin(0, 15, customize_disp_event_manager);
        customize_cleared_u32 = 0;
    }
    if (result == -1) {
        customize_next_submode = 0x5e;
    } else if (result == 1) {
        switch (customize_state.top_menu_item) {
        case 0:
            customize_next_submode = 0x5e;
            break;
        case 1:
            customize_next_submode = 0x64;
            break;
        case 2:
            customize_next_submode = 0x6e;
            break;
        default:
            customize_next_submode = 0x5e;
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
    bitmap_free(0x85);
    bitmap_free(0xa1);
}

/* ==== customize_load_fzcar_sel_data ==== */

void customize_load_fzcar_sel_data(void) {
    customize_load_car_models();
    bitmap_load(0x4a);
    bitmap_load(0x54);
    bitmap_load(0x38);
    bitmap_load(0x3e);
    bitmap_load(0x37);
    bitmap_load(0x55);
    bitmap_load(0x30);
    bitmap_load(0x35);
    bitmap_load(0x3a);
    bitmap_load(0x40);
    bitmap_load(0x44);
    bitmap_load(0x50);
    bitmap_load(0x33);
    bitmap_load(0x2e);
    bitmap_load(0x31);
    bitmap_load(0x4f);
    bitmap_load(0x39);
    bitmap_load(0x3d);
    bitmap_load(0x4c);
    bitmap_load(0x3f);
    bitmap_load(0x48);
    bitmap_load(0x52);
    bitmap_load(0x45);
    bitmap_load(0x53);
    bitmap_load(0x3c);
    bitmap_load(0x56);
    bitmap_load(0x43);
    bitmap_load(0x42);
    bitmap_load(0x32);
    bitmap_load(0x2f);
    bitmap_load(0x34);
    bitmap_load(0x36);
    bitmap_load(0x4d);
    bitmap_load(0x46);
    bitmap_load(0x41);
    bitmap_load(0x51);
    bitmap_load(0x4e);
    bitmap_load(0x47);
    bitmap_load(0x3b);
    bitmap_load(0x4b);
    bitmap_load(0x49);
}

/* ==== customize_fzcar_sel_init ==== */



void customize_fzcar_sel_init(void) {
    s16 value, unused, lower, upper;
    s16 controller = customize_state.controller;

    if (mode_prev_submode != 93) {
        fade_begin(1, 15, customize_disp_event_manager);
        customize_cleared_u32 = 0;
        if (customize_disp_event_id == -1) {
            av_frame_wait_draw_done();
            customize_disp_event_id = event_set("CD_FZCarSelDisp", (TaskCallback)CD_FZCarSelDisp, 0, 8);
        }
        customize_load_fzcar_sel_data();
        customize_panel.scroll = 0;
    }
    customize_garage[customize_state.garage_slot].flags |= 0x80000000;
    customize_garage[customize_state.garage_slot].flags &= ~0x40000000;
    car_map_init_fzcar_sel(customize_fzcar_sel_map, 42, customize_car_map_cells, 7, 7);
    race_select.port = controller;
    if (customize_cursor_car == -1) {
        customize_cursor_car = 6;
    } else {
        do {
            car_map_find_car(&value, &unused, customize_cursor_car, 0, customize_car_map_cells, 7, 7);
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
        if ((car_get_kind_flags(i) & 0x10000000) && game_progress_is_car_owned(i)) {
            found = 1;
            break;
        }
    }
    if (PAD_BIT(pad_buttons[port].repeat.buttons, 3) || PAD_BIT(pad_buttons[port].repeat.analog, 3)) {
        dy = -1;
    }
    if (PAD_BIT(pad_buttons[port].repeat.buttons, 2) || PAD_BIT(pad_buttons[port].repeat.analog, 2)) {
        dy++;
    }
    if (PAD_BIT(pad_buttons[port].repeat.buttons, 0) || PAD_BIT(pad_buttons[port].repeat.analog, 0)) {
        dx = -1;
    }
    if (PAD_BIT(pad_buttons[port].repeat.buttons, 1) || PAD_BIT(pad_buttons[port].repeat.analog, 1)) {
        dx++;
    }
    if (dx != 0 || dy != 0) {
        customize_cursor_car = car_map_move_cursor_no_wrap(customize_cursor_car, dy, dx, customize_car_map_cells, 7, 7);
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
        sound_se_play(0xA9010000);
    }
    car_map_find_car(&row, &col, customize_cursor_car, 0, customize_car_map_cells, 7, 7);
    customize_get_visible_range(&lo, &hi, 3);
    if (row < lo || row > hi) {
        customize_start_anim(dy, 0, dy * 10, 0x800000);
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
        if (PAD_BIT(pad_buttons[port].pressed.buttons, 12) || PAD_BIT(pad_buttons[port].pressed.buttons, 11)) {
            result = 12;
            sound_se_play(0xA9010100);
        } else if (PAD_BIT(pad_buttons[port].pressed.buttons, 8)) {
            result = 11;
            sound_se_play(0xA9010100);
        }
    }
    if (PAD_BIT(pad_buttons[port].pressed.buttons, 9)) {
        result = -1;
        sound_se_play(0xA9010200);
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
        customize_next_submode = 0x5f;
        return;
    }
    switch (res) {
    case 12:
        customize_garage_save_requested = 1;
        customize_next_submode = 0x5d;
        mode_set_draw_before_exit(1);
        customize_exit_submode = 0x60;
        customize_set_after_save(customize_mark_garage_slot_stock);
        customize_state.flags |= 0x10000000;
        break;
    case 11:
        customize_garage_save_requested = 1;
        customize_next_submode = 0x5d;
        mode_set_draw_before_exit(1);
        customize_exit_submode = 0x5f;
        customize_set_after_save(customize_mark_garage_slot_stock);
        customize_state.flags |= 0x10000000;
        break;
    }
}

/* ==== customize_free_fzcar_sel_data ==== */

void customize_free_fzcar_sel_data(void) {
    customize_free_car_models();
    bitmap_free(0x4a);
    bitmap_free(0x54);
    bitmap_free(0x38);
    bitmap_free(0x3e);
    bitmap_free(0x37);
    bitmap_free(0x55);
    bitmap_free(0x30);
    bitmap_free(0x35);
    bitmap_free(0x3a);
    bitmap_free(0x40);
    bitmap_free(0x44);
    bitmap_free(0x50);
    bitmap_free(0x33);
    bitmap_free(0x2e);
    bitmap_free(0x31);
    bitmap_free(0x4f);
    bitmap_free(0x39);
    bitmap_free(0x3d);
    bitmap_free(0x4c);
    bitmap_free(0x3f);
    bitmap_free(0x48);
    bitmap_free(0x52);
    bitmap_free(0x45);
    bitmap_free(0x53);
    bitmap_free(0x3c);
    bitmap_free(0x56);
    bitmap_free(0x43);
    bitmap_free(0x42);
    bitmap_free(0x32);
    bitmap_free(0x2f);
    bitmap_free(0x34);
    bitmap_free(0x36);
    bitmap_free(0x4d);
    bitmap_free(0x46);
    bitmap_free(0x41);
    bitmap_free(0x51);
    bitmap_free(0x4e);
    bitmap_free(0x47);
    bitmap_free(0x3b);
    bitmap_free(0x4b);
    bitmap_free(0x49);
}

/* ==== customize_fzcar_sel_exit ==== */

void customize_fzcar_sel_exit(void) {
    if ((customize_state.flags & 0x10000000) == 0) {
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
            0x4a, 0x54, 0x38, 0x3e, 0x37, 0x55, 0x30, 0x35, 0x3a, 0x40, 0x44, 0x50, 0x33, 0x2e,
            0x31, 0x4f, 0x39, 0x3d, 0x4c, 0x3f, 0x48, 0x52, 0x45, 0x53, 0x3c, 0x56, 0x43, 0x42,
            0x32, 0x2f, 0x34, 0x36, 0x4d, 0x46, 0x41, 0x51, 0x4e, 0x47, 0x3b, 0x4b, 0x49,
        };
        MachineRecord *m = &customize_garage[j];
        u32 flags = m->flags;
        if ((flags & 0x80000000) != 0 && (flags & 0x40000000) == 0) {
            if (customize_car_bitmaps_loaded[m->car] == 0) {
                bitmap_load(car_bitmaps[m->car]);
                customize_car_bitmaps_loaded[m->car] = 1;
            }
        }
    }

    mem_util_set(customize_garage_projections, 0, sizeof(customize_garage_projections));
    for (i = 0; i < 4; i++) {
        MachineRecord *m = &customize_garage[i];
        CustomizeModel *dst = &customize_garage_projections[i];
        CustomizeEntry *entry = &customize_garage_car_models[i];
        CarPart *src = customize_garage_part_models[i];
        u8 machine = m->entrant.car;
        dst->flags = 0x80000000;
        if (m->entrant.emblem_count == 0) continue;
        if ((m->flags & 0x80000000) == 0) continue;
        if ((m->flags & 0x40000000) != 0) {
            m->entrant.part_count = 3;
            entry->flags = 0x04000000;
            entry->parts = src;
        } else {
            m->entrant.car = m->car;
            if (m->entrant.car == 40) m->entrant.part_count = 3;
            else if (m->entrant.car == 4) m->entrant.part_count = 2;
            else m->entrant.part_count = 1;
        }
        if (m->entrant.emblem_count != 0 && m->entrant.emblem_count <= 4) {
            if (entry->emblem_models == 0) entry->emblem_models = car_load_emblem_models(m, 2);
            entry->lod = 1;
            dst->part_count = 4;
            dst->entry = entry;
            dst->render = emb_projection_draw_depth_part;
            dst->draw = emb_projection_draw_part_placed;
            dst->can_draw = emb_projection_can_draw_model;
            dst->should_skip = 0;
            dst->flags = 0x20000000;
            emb_projection_setup_machine(m, dst);
            if ((m->flags & 0x40000000) != 0) {
                entry->flags &= ~0x04000000;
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
    if (mode_prev_submode == 0x5d && (customize_state.flags & 0x2000000)) {
        customize_free_garage_machines();
        customize_load_garage_machines();
        customize_state.flags &= ~0x2000000;
    } else {
        customize_load_garage_machines();
        fade_begin(1, 0xf, customize_disp_event_manager);
        customize_cleared_u32 = 0;
        if (customize_disp_event_id == -1) {
            av_frame_wait_draw_done();
            customize_disp_event_id = event_set("CD_SaveNoSel", (TaskCallback)CD_SaveNoSel, 0, 8);
        }
        sound_bgm_play_new(sound_streams->bgm, 8);
    }
    customize_next_submode = -1;
    customize_state.menu_level = 0;
    if (mode_prev_submode != 0x5d || !(customize_state.flags & 0x2000000)) {
        emb_projection_enable_draw();
        customize_cleared_garage_slots = 0;
    }
}

/* ==== customize_update_garage ==== */

s16 customize_update_garage(void) {
    s16 player = customize_state.controller;
    s16 dir;
    s16 lo;
    s16 hi;
    s16 result = 0;
    s16 prev = -1;
    s16 old;
    customize_garage_anim_counter = customize_garage_anim_counter + 1 < 10 ? customize_garage_anim_counter + 1 : 10;

    switch (customize_state.menu_level) {
    case 0:
        dir = 0;
        if (PAD_BIT(pad_buttons[player].repeat.buttons, 0) || PAD_BIT(pad_buttons[player].repeat.analog, 0)) {
            dir = -1;
        }
        if (PAD_BIT(pad_buttons[player].repeat.buttons, 1) || PAD_BIT(pad_buttons[player].repeat.analog, 1)) {
            dir++;
        }
        if (dir != 0) {
            sound_se_play(0xA9010000);
            prev = customize_state.garage_slot;
            customize_state.garage_slot = WRAP(customize_state.garage_slot + dir, 0, 3);
        }
        customize_set_parts_from_garage_slot(customize_state.garage_slot, 1);
        if (prev != -1) {
            s16 angles[4] = {0, 1, 2, 3};
            s16 from;
            s16 to;

            from = angles[prev] * 90;
            to = angles[customize_state.garage_slot] * 90;
            if (dir < 0 && from < to) {
                from += 360;
            }
            if (dir > 0 && from > to) {
                to += 360;
            }
            customize_start_anim((s16)(dir * 5), from, to, 0x40000000);
            return 0;
        }
        if (PAD_BIT(pad_buttons[player].pressed.buttons, 8)) {
            customize_state.menu_level++;
            sound_se_play(0xA9010100);
            customize_start_anim(1, 0, 16, 0x20000000);
        } else if (PAD_BIT(pad_buttons[player].pressed.buttons, 9)) {
            sound_se_play(0xA9010200);
            result = -1;
        }
        break;
    case 1:
        if (!(customize_garage[customize_state.garage_slot].flags & 0x80000000)) {
            lo = 0;
            hi = 1;
        } else {
            lo = 0;
            hi = 3;
            if (!(customize_garage[customize_state.garage_slot].flags & 0x40000000)) {
                lo = 2;
            }
        }
        customize_state.choice[customize_state.menu_level] = CLAMP(customize_state.choice[customize_state.menu_level], lo, hi);
        old = customize_state.choice[customize_state.menu_level];
        dir = 0;
        if (PAD_BIT(pad_buttons[player].repeat.buttons, 0) || PAD_BIT(pad_buttons[player].repeat.analog, 0)) {
            dir = -1;
        }
        if (PAD_BIT(pad_buttons[player].repeat.buttons, 1) || PAD_BIT(pad_buttons[player].repeat.analog, 1)) {
            dir++;
        }
        customize_state.choice[customize_state.menu_level] = CLAMP(customize_state.choice[customize_state.menu_level] + dir, lo, hi);
        if (old != customize_state.choice[customize_state.menu_level]) {
            sound_se_play(0xA9010000);
        }
        if (PAD_BIT(pad_buttons[player].pressed.buttons, 8)) {
            if (!(customize_garage[customize_state.garage_slot].flags & 0x80000000)) {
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
            sound_se_play(0xA9010100);
        } else if (PAD_BIT(pad_buttons[player].pressed.buttons, 9)) {
            customize_state.menu_level--;
            sound_se_play(0xA9010200);
            customize_start_anim(1, 0, 16, 0x10000000);
        }
        break;
    }
    return result;
}

/* ==== customize_garage_main ==== */

/* the confirm dialog's pad: left and right choose, B also chooses no */
static inline void dialog_input(s16 ctrl) {
    customize_move_choice(ctrl, &customize_dialog_choice);
    if (PAD_BIT(pad_buttons[ctrl].pressed.buttons, 9)) {
        customize_dialog_choice = 1;
    }
}

/* draws the confirm dialog: the question with the current save slot name, and the yes and no under it */
#define DIALOG_DRAW(MSGTBL)                                  \
    do {                                                     \
        CUSTOMIZE_CONFIRM_PANEL();                           \
        customize_draw_card_dialog_text((MSGTBL)[main_language], 220.0f); \
        customize_draw_yes_no(&customize_dialog_choice);                          \
    } while (0)

/* the shared exit of results 1 to 5: next mode, then emb_projection_disable_draw and fade_begin */
static inline void result_exit(s32 next) {
    customize_next_submode = next;
    emb_projection_disable_draw();
    fade_begin(0, 15, customize_disp_event_manager);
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
        if (!(customize_state.flags & 0x04000000)) {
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
        DIALOG_DRAW(customize_confirm_clear_registration_texts);
        dialog_input(port);
        if (PAD_BIT(pad_buttons[port].pressed.buttons, 8) || PAD_BIT(pad_buttons[port].pressed.buttons, 9)) {
            customize_clear_registration_dialog_open = 0;
            if (customize_dialog_choice == 0) {
                result = 6;
                sound_se_play(0xA9010100);
            } else {
                sound_se_play(0xA9010200);
                customize_next_submode = 0x5F;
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
        customize_next_submode = 0x5C;
        return;
    }
    if (result != 0) {
        mem_util_copy(&customize_record_before_edit, &customize_garage[customize_state.garage_slot], sizeof(MachineRecord));
    }
    switch (result) {
    case 1:
        result_exit(0x6B);
        break;
    case 2:
        result_exit(0x60);
        break;
    case 3:
        result_exit(0x6B);
        break;
    case 4:
        result_exit(0x6C);
        break;
    case 5:
        result_exit(0x68);
        break;
    case 6:
        customize_cleared_garage_slots |= 1 << customize_state.garage_slot;
        customize_garage_save_requested = 1;
        customize_next_submode = 0x5D;
        mode_set_draw_before_exit(1);
        emb_projection_disable_draw();
        customize_exit_submode = 0x5F;
        customize_state.flags |= 0x04000000;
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
            0x4a, 0x54, 0x38, 0x3e, 0x37, 0x55, 0x30, 0x35, 0x3a, 0x40, 0x44, 0x50, 0x33, 0x2e,
            0x31, 0x4f, 0x39, 0x3d, 0x4c, 0x3f, 0x48, 0x52, 0x45, 0x53, 0x3c, 0x56, 0x43, 0x42,
            0x32, 0x2f, 0x34, 0x36, 0x4d, 0x46, 0x41, 0x51, 0x4e, 0x47, 0x3b, 0x4b, 0x49,
        };

        for (i = 0; i < 0x29U; i++) {
            if (customize_car_bitmaps_loaded[i] != 0) bitmap_free(car_bitmaps[i]);
        }
    }
    for (i = 0; i < 4; i++) {
        CustomizeEntry *entry = &customize_garage_car_models[i];
        if (entry->emblem_models != 0) {
            /* MWCC intrinsic __rlwnm: no C form emits retail's rlwnm (measured; owner 2026-12-04). */
            if (PPC_RLWNM(customize_garage[i].flags, 1, 31, 31)) {
                entry->flags |= 0x04000000;
                car_free_emblem_models(entry);
                entry->flags &= ~0x04000000;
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
    fade_begin(1, 15, customize_disp_event_manager);
}

MenuEntry customize_garage_menu_entries[4] = {
    {2, 3, 108, "\203J\203\211\201[\203`\203F\203\223\203W"},
    {2, 4, 107, "\203}\203V\203\223\203J\203X\203^\203}\203C\203Y"},
    {2, 5, 104, "\203G\203\223\203u\203\214\203\200\202\314\202\315\202\350\202\302\202\257"},
    {0, 0, -1, ""},
};

/* ==== customize_garage_menu_main ==== */

void customize_garage_menu_main(void) {
    customize_update_text_menu(2, customize_garage_menu_entries, 0x5d);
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
    if (customize_garage[index].flags & 0x80000000) {
        if (!(customize_garage[index].flags & 0x40000000)) {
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
        customize_car_loads[i].id = i;
        customize_car_loads[i].flags = 0;
        customize_car_loads[i].flags |= 0x10;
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
        customize_disp_event_id = event_set("CD_ShopTopDisp", (TaskCallback)CD_ShopTopDisp, 0, 8);
    }
    fade_begin(1, 15, customize_disp_event_manager);
    customize_cleared_u32 = 0;
    customize_next_submode = -1;
    bitmap_load(163);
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
    if (PAD_BIT(pad_buttons[port].repeat.buttons, 3) || PAD_BIT(pad_buttons[port].repeat.analog, 3)) {
        vert--;
        sound_se_play(0xA9010000);
        game_menu_frame_count = 0;
    }
    if (PAD_BIT(pad_buttons[port].repeat.buttons, 2) || PAD_BIT(pad_buttons[port].repeat.analog, 2)) {
        vert++;
        sound_se_play(0xA9010000);
        game_menu_frame_count = 0;
    }
    customize_shop_top_choice = WRAP(customize_shop_top_choice + vert, 0, 2);

    if (PAD_BIT(pad_buttons[port].pressed.buttons, 9)) {
        result = -1;
        sound_se_play(0xA9010200);
    }
    if (PAD_BIT(pad_buttons[port].pressed.buttons, 8)) {
        result = 1;
        sound_se_play(0xA9010100);
    }

    if (result == -1) {
        if (customize_game_save_requested != 0) {
            customize_next_submode = 0x5D;
            mode_set_draw_before_exit(1);
            customize_exit_submode = 0x5C;
            customize_state.flags |= 0x1000000;
        } else {
            fade_begin(0, 15, customize_disp_event_manager);
            customize_cleared_u32 = 0;
            sound_fade_flags |= 0x24;
            customize_next_submode = 0x5C;
        }
    } else if (result != 0) {
        switch (customize_shop_top_choice) {
        case 0:
            fade_begin(0, 15, customize_disp_event_manager);
            customize_cleared_u32 = 0;
            customize_next_submode = 0x6D;
            break;
        case 1:
            fade_begin(0, 15, customize_disp_event_manager);
            customize_cleared_u32 = 0;
            customize_next_submode = 0x67;
            break;
        case 2:
            fade_begin(0, 15, customize_disp_event_manager);
            customize_cleared_u32 = 0;
            customize_next_submode = 0x6F;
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
    if (mode_next_submode != 0x5d) {
        if (customize_disp_event_id != -1) {
            event_set_manager(customize_disp_event_manager);
            event_remove(customize_disp_event_id);
            customize_disp_event_id = -1;
        }
        bitmap_free(0xa3);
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
        game_progress_add_music_to_shop(1);
        break;
    case 9:
        if (game_progress_is_music_in_shop(0) == 0) {
            game_progress_set_music_new(0);
        }
        game_progress_add_music_to_shop(0);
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
            sound_se_play(0xA9000400);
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
        customize_disp_event_id = event_set("CD_ItemShopDisp", (TaskCallback)CD_ItemShopDisp, 0, 8);
    }
    fade_begin(1, 15, customize_disp_event_manager);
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
    bitmap_load(0xA3);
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
    if (PAD_BIT(pad_buttons[port].repeat.buttons, 3) || PAD_BIT(pad_buttons[port].repeat.analog, 3)) {
        delta = -1;
    }
    if (PAD_BIT(pad_buttons[port].repeat.buttons, 2) || PAD_BIT(pad_buttons[port].repeat.analog, 2)) {
        delta++;
    }

    old = customize_panel.index;
    customize_panel.index = CLAMP(customize_panel.index + delta, 0, customize_shop_item_count - 1);
    if (old != customize_panel.index && customize_shop_item_count > 0) {
        CustomizeShopItem *old_item = &customize_shop_items[old];

        if (old_item->kind == 1) {
            stage_unload_select();
        }
        if (customize_shop_items[customize_panel.index].kind == 1) {
            stage_load_select(customize_shop_items[customize_panel.index].content_id);
        }
        sound_se_play(0xA9010000);
        game_menu_frame_count = 0;
        customize_get_visible_range(&lo, &hi, 5);
        if (customize_panel.index < lo || customize_panel.index > hi) {
            customize_start_anim(delta, 0, delta * 10, 0x08000001);
            customize_panel.scroll -= delta;
        }
    }
    if (PAD_BIT(pad_buttons[port].pressed.buttons, 8) && customize_shop_item_count > 0) {
        CustomizeShopItem *entry = &customize_shop_items[customize_panel.index];

        cost = entry->cost;
        id = entry->id;
        if (game_progress_is_item_owned(id) == 0 && game_progress.tickets >= cost) {
            game_progress.tickets -= cost;
            game_progress_set_item_owned(id);
            game_progress_clear_item_new(id);
            customize_game_save_requested = 1;
            sound_se_play(0xA9010100);
            customize_shop_purchase_done = 1;
        } else {
            sound_se_play(0xA9011400);
        }
    }

    if (PAD_BIT(pad_buttons[port].held.buttons, 9)) {
        sound_se_play(0xA9010200);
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
            fade_begin(0, 15, customize_disp_event_manager);
            customize_cleared_u32 = 0;
            customize_next_submode = 110;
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

    bitmap_free(0xa3);
}

/* ==== customize_group_parts_by_kind ==== */

void customize_group_parts_by_kind(void) {
    s16 counts[3];
    s16 i;
    s32 row;

    mem_util_set(counts, 0, sizeof(counts));
    for (i = 0; i < parts_get_count(); i++) {
        row = customize_part_infos[i].kind;
        mem_util_copy(&customize_parts_by_kind[row][counts[row]], &customize_part_infos[i], sizeof(CustomizeItem));
        counts[row]++;
    }
}

static inline void customize_group_and_count_parts(s16 *counts) {
    s16 i;
    s32 row;

    mem_util_set(counts, 0, 3 * sizeof(s16));
    for (i = 0; i < parts_get_count(); i++) {
        row = customize_part_infos[i].kind;
        mem_util_copy(&customize_parts_by_kind[row][counts[row]], &customize_part_infos[i], sizeof(CustomizeItem));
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

    fade_begin(1, 15, customize_disp_event_manager);
    customize_cleared_u32 = 0;
    if (customize_disp_event_id == -1) {
        av_frame_wait_draw_done();
        customize_disp_event_id = event_set("CD_PartsShopDisp", (TaskCallback)CD_PartsShopDisp, 0, 8);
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
    bitmap_load(0xA3);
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
    if (PAD_BIT(pad_buttons[port].repeat.buttons, 3) || PAD_BIT(pad_buttons[port].repeat.analog, 3)) {
        delta = -1;
    }
    if (PAD_BIT(pad_buttons[port].repeat.buttons, 2) || PAD_BIT(pad_buttons[port].repeat.analog, 2)) {
        delta++;
    }

    old = customize_panel.index;
    customize_panel.index = CLAMP(customize_panel.index + delta, 0, customize_shop_part_count - 1);
    customize_garage_anim_counter = (customize_garage_anim_counter + 1 < 10) ? customize_garage_anim_counter + 1 : 10;
    if (old != customize_panel.index) {
        customize_garage_anim_counter = 0;
        sound_se_play(0xA9010000);
        game_menu_frame_count = 0;
        if (old != customize_panel.index) {
            customize_get_visible_range(&lo, &hi, 6);
            if (customize_panel.index < lo || customize_panel.index > hi) {
                customize_start_anim(delta, 0, delta * 10, 0x08000001);
                customize_panel.scroll -= delta;
            }
        }
    }
    if (PAD_BIT(pad_buttons[port].pressed.buttons, 8)) {
        CustomizeItem *entry = &customize_shop_parts[customize_panel.index];

        id = entry->id;
        cost = entry->cost;
        if (game_progress_is_part_owned(id) == 0 && game_progress.tickets >= cost) {
            game_progress.tickets -= cost;
            game_progress_set_part_owned(id);
            customize_game_save_requested = 1;
            sound_se_play(0xA9010100);
            customize_shop_purchase_done = 1;
        } else {
            sound_se_play(0xA9011400);
        }
    }

    if (PAD_BIT(pad_buttons[port].held.buttons, 9)) {
        sound_se_play(0xA9010200);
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
                fade_begin(0, 15, customize_disp_event_manager);
                customize_cleared_u32 = 0;
                customize_next_submode = 110;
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

    bitmap_free(163);
}

/* ==== customize_machine_name_init ==== */

void customize_machine_name_init(void) {
    fade_begin(1, 0xf, customize_disp_event_manager);
    customize_menu_exit_delay[0] = -1;
}

/* ==== customize_machine_name_main ==== */

void customize_machine_name_main(void) {
    if (PAD_BIT(pad_buttons[0].pressed.buttons, 9) != 0 && fade_is_active() == 0) {
        fade_begin(0, 15, customize_disp_event_manager);
        customize_menu_exit_delay[0] = 0x10;
    }
    if (customize_menu_exit_delay[0] > 0 && --customize_menu_exit_delay[0] == 0) {
        mode_next_submode = 0x61;
    } else {
        font_set_pos(100.0f, 100.0f);
        font_printf("\202\310\202\334\202\246\202\360\202\253\202\337\202\304\202\255\202\276\202\263\202\242\n");
    }
}

/* ==== customize_machine_name_exit ==== */
/* empty in retail too */
void customize_machine_name_exit(void) {
}

/* ==== customize_pilot_sel_init ==== */
/* empty in retail too */
void customize_pilot_sel_init(void) {
}

/* ==== customize_pilot_sel_main ==== */
/* empty in retail too */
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
            if (game_progress_is_part_in_shop(i) != 0 && (parts_get_flags(i) & 0x40000000) == 0) {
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
    bitmap_load(0x65);
    bitmap_load(0x6d);
    bitmap_load(0x80);
    bitmap_load(0x58);
    bitmap_load(0x69);
    bitmap_load(0x75);
    bitmap_load(0x64);
    bitmap_load(0x74);
    bitmap_load(0x63);
    bitmap_load(0x6c);
    bitmap_load(0x5a);
    bitmap_load(0x6e);
    bitmap_load(0x82);
    bitmap_load(0x6b);
    bitmap_load(0x79);
    bitmap_load(0x68);
    bitmap_load(0x6a);
    bitmap_load(0x59);
    bitmap_load(0x6f);
    bitmap_load(0x57);
    bitmap_load(0x72);
    bitmap_load(0x7e);
    bitmap_load(0x73);
    bitmap_load(0x71);
    bitmap_load(0x5b);
    bitmap_load(0x81);
    bitmap_load(0x62);
    bitmap_load(0x7a);
    bitmap_load(0x5d);
    bitmap_load(0x7c);
    bitmap_load(0x5c);
    bitmap_load(0x61);
    bitmap_load(0x60);
    bitmap_load(0x5e);
    bitmap_load(0x7f);
    bitmap_load(0x5f);
    bitmap_load(0x77);
    bitmap_load(0x70);
    bitmap_load(0x76);
    bitmap_load(0x78);
    bitmap_load(0x7d);
}

/* ==== customize_free_pilot_bitmaps ==== */

void customize_free_pilot_bitmaps(void) {
    bitmap_free(0x65);
    bitmap_free(0x6d);
    bitmap_free(0x80);
    bitmap_free(0x58);
    bitmap_free(0x69);
    bitmap_free(0x75);
    bitmap_free(0x64);
    bitmap_free(0x74);
    bitmap_free(0x63);
    bitmap_free(0x6c);
    bitmap_free(0x5a);
    bitmap_free(0x6e);
    bitmap_free(0x82);
    bitmap_free(0x6b);
    bitmap_free(0x79);
    bitmap_free(0x68);
    bitmap_free(0x6a);
    bitmap_free(0x59);
    bitmap_free(0x6f);
    bitmap_free(0x57);
    bitmap_free(0x72);
    bitmap_free(0x7e);
    bitmap_free(0x73);
    bitmap_free(0x71);
    bitmap_free(0x5b);
    bitmap_free(0x81);
    bitmap_free(0x62);
    bitmap_free(0x7a);
    bitmap_free(0x5d);
    bitmap_free(0x7c);
    bitmap_free(0x5c);
    bitmap_free(0x61);
    bitmap_free(0x60);
    bitmap_free(0x5e);
    bitmap_free(0x7f);
    bitmap_free(0x5f);
    bitmap_free(0x77);
    bitmap_free(0x70);
    bitmap_free(0x76);
    bitmap_free(0x78);
    bitmap_free(0x7d);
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
    mem_util_set(customize_emb_car_entry, 0, sizeof(CustomizeEntry));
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

    if (mode_prev_submode != 0x5D) {
        fade_begin(1, 15, customize_disp_event_manager);
        customize_cleared_u32 = 0;
        if (customize_disp_event_id == -1) {
            av_frame_wait_draw_done();
            customize_disp_event_id = event_set("CD_PartsSelDisp", (TaskCallback)CD_PartsSelDisp, 0, 8);
        }
        customize_load_parts_cust_data();

        customize_panel.category = 0;
        customize_set_parts_from_garage_slot(customize_state.garage_slot, 1);
        parts_set_color_record(&customize_garage[customize_state.garage_slot]);
        customize_build_part_choices(0);
        if (!(customize_garage[customize_state.garage_slot].flags & 0x40000000)) {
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
    customize_garage[customize_state.garage_slot].flags |= 0x80000000;
    customize_garage[customize_state.garage_slot].flags |= 0x40000000;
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
        emb_projection_set_customize_selection(customize_panel.category, customize_part_models.machines, &customize_panel, 0);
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

    if (PAD_BIT(pad_buttons[controller].repeat.analog, 8)) {
        tabStep = -1;
    }
    if (PAD_BIT(pad_buttons[controller].repeat.analog, 9)) {
        tabStep++;
    }
    if (tabStep != 0) {
        game_menu_frame_count = 0;
        sound_se_play(0xA9010000);
        customize_panel.category = WRAP(customize_panel.category + tabStep, 0, 3);
    }

    if (customize_panel.category != 3) {
        if (PAD_BIT(pad_buttons[controller].repeat.buttons, 3) || PAD_BIT(pad_buttons[controller].repeat.analog, 3)) {
            step = -1;
        }
        if (PAD_BIT(pad_buttons[controller].repeat.buttons, 2) || PAD_BIT(pad_buttons[controller].repeat.analog, 2)) {
            step++;
        }

        for (i = 0; i < customize_panel.choices[customize_panel.category].count; i++) {
            if (customize_panel.choices[customize_panel.category].items[i] == customize_panel.parts[customize_panel.category].id) {
                break;
            }
        }
        old = i;
        i = CLAMP(i + step, 0, customize_panel.choices[customize_panel.category].count - 1);
        customize_panel.parts[customize_panel.category].id = customize_panel.choices[customize_panel.category].items[i];
        customize_panel.variants[customize_panel.category] =
            parts_get_index_in_kind(customize_panel.parts[customize_panel.category].id, customize_panel.category);

        customize_garage_anim_counter = customize_garage_anim_counter + 1 < 10 ? customize_garage_anim_counter + 1 : 10;
        if (old != i || tabStep != 0) {
            customize_garage_anim_counter = 0;
            sound_se_play(0xA9010000);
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
                    customize_start_anim(step, 0, step * 10, 0x08000001);
                    customize_panel.scroll -= step;
                }
            }
        }

        for (i = 0; i < 3; i++) {
            for (j = 0; j < 1; j++) {
                customize_panel.parts[i].colors[j] = parts_get_default_color(customize_panel.parts[i].id, PART_COLOR_FIRST + j);
            }
        }
        if ((customize_record_before_edit.flags & 0x80000000) && (customize_record_before_edit.flags & 0x40000000)) {
            for (i = 0; i < 3; i++) {
                if (customize_record_before_edit.parts[i].id == customize_panel.parts[i].id) {
                    mem_util_copy(customize_panel.parts[i].colors, customize_record_before_edit.parts[i].colors, sizeof(customize_panel.parts[i].colors));
                }
            }
        }
    } else {
        s16 selected;

        if (tabStep != 0) {
            customize_start_anim(1, 0, 10, 0x01000000);
            return 0;
        }
        if (PAD_BIT(pad_buttons[controller].repeat.buttons, 0) || PAD_BIT(pad_buttons[controller].repeat.analog, 0)) {
            step = -1;
        }
        if (PAD_BIT(pad_buttons[controller].repeat.buttons, 1) || PAD_BIT(pad_buttons[controller].repeat.analog, 1)) {
            step++;
        }
        if (step != 0) {
            sound_se_play(0xA9010000);
            if (step < 0) {
                customize_start_anim(step, 0, step * 5, 0x02000001);
            } else {
                customize_start_anim(step, 0, step * 5, 0x04000001);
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
    if (PAD_BIT(pad_buttons[controller].pressed.buttons, 11)) {
        result = 12;
        if (customize_is_garage_slot_changed(slot) == 1) {
            sound_se_play(0xA9010100);
        }
        customize_garage_anim_counter = 10;
    }
    if (PAD_BIT(pad_buttons[controller].pressed.buttons, 12) || PAD_BIT(pad_buttons[controller].pressed.buttons, 8)) {
        result = 11;
        if (customize_is_garage_slot_changed(slot) == 1) {
            sound_se_play(0xA9010100);
        } else {
            sound_se_play(0xA9010200);
        }
        customize_garage_anim_counter = 10;
    }
    if (PAD_BIT(pad_buttons[controller].pressed.buttons, 9)) {
        result = 13;
        sound_se_play(0xA9010200);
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
        if (PAD_BIT(pad_buttons[ctrl].pressed.buttons, 8) || PAD_BIT(pad_buttons[ctrl].pressed.buttons, 9)) {
            if (customize_dialog_choice == 0) {
                sound_se_play(0xA9011100);
                emb_projection_disable_draw();
                customize_next_submode = 0x5D;
                mode_set_draw_before_exit(1);
                customize_exit_submode = 0x5F;
                customize_set_after_save(customize_mark_garage_slot_custom);
                customize_state.flags |= 0x40000000;
            } else {
                sound_se_play(0xA9011000);
            }
            customize_return_dialog_open = 0;
        }
        DIALOG_DRAW(customize_confirm_return_unsaved_texts);
    } else if (customize_save_parts_dialog_open != 0) {
        dialog_input(ctrl);
        if (PAD_BIT(pad_buttons[ctrl].pressed.buttons, 8) || PAD_BIT(pad_buttons[ctrl].pressed.buttons, 9)) {
            if (customize_dialog_choice == 0) {
                customize_garage_save_requested = 1;
                customize_next_submode = 0x5D;
                mode_set_draw_before_exit(1);
                customize_exit_submode = 0x5F;
                customize_set_after_save(customize_mark_garage_slot_custom);
                customize_state.flags |= 0x40000000;
                emb_projection_disable_draw();
                customize_remove_changed_part_emblems(&customize_garage[idx], &customize_record_before_edit);
                sound_se_play(0xA9011100);
            } else {
                sound_se_play(0xA9011000);
            }
            customize_save_parts_dialog_open = 0;
        }
        DIALOG_DRAW(customize_confirm_save_parts_texts);
    } else if (customize_save_changes_dialog_open != 0) {
        dialog_input(ctrl);
        if (PAD_BIT(pad_buttons[ctrl].pressed.buttons, 8) || PAD_BIT(pad_buttons[ctrl].pressed.buttons, 9)) {
            if (customize_dialog_choice == 0) {
                customize_garage_save_requested = 1;
                customize_next_submode = 0x5D;
                mode_set_draw_before_exit(1);
                customize_exit_submode = 0x6B;
                customize_set_after_save(customize_mark_garage_slot_custom);
                customize_state.flags |= 0x40000000;
                emb_projection_disable_draw();
                customize_remove_changed_part_emblems(&customize_garage[idx], &customize_record_before_edit);
                sound_se_play(0xA9011100);
            } else {
                sound_se_play(0xA9011000);
            }
            customize_save_changes_dialog_open = 0;
        }
        DIALOG_DRAW(customize_confirm_save_changes_texts);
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
                customize_next_submode = 0x5F;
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
                customize_next_submode = 0x5F;
                mode_set_draw_before_exit(1);
            }
            return;
        }
        if (customize_panel.category < 3) {
            if (PAD_BIT(pad_buttons[customize_state.controller].held.buttons, 10)) {
                emb_projection_set_customize_selection(customize_panel.category, customize_part_models.machines, &customize_panel, 1);
            } else {
                emb_projection_set_customize_selection(customize_panel.category, customize_part_models.machines, &customize_panel, 0);
            }
        }
        if (result == -1) {
            if (customize_is_garage_slot_changed(idx) == 1) {
                customize_remove_changed_part_emblems(&customize_garage[idx], &customize_record_before_edit);
                customize_garage_save_requested = 1;
            }
            emb_projection_disable_draw();
            customize_next_submode = 0x5D;
            mode_set_draw_before_exit(1);
            customize_exit_submode = 0x5F;
            customize_set_after_save(customize_mark_garage_slot_custom);
            customize_state.flags |= 0x40000000;
        } else {
            switch (result) {
            case 7:
                if (customize_is_garage_slot_changed(idx) == 1) {
                    customize_garage_save_requested = 1;
                }
                customize_next_submode = 0x5D;
                mode_set_draw_before_exit(1);
                customize_exit_submode = 0x6B;
                customize_set_after_save(customize_mark_garage_slot_custom);
                customize_state.flags |= 0x40000000;
                emb_projection_disable_draw();
                break;
            case 9:
                customize_next_submode = 0x6B;
                emb_projection_disable_draw();
                fade_begin(0, 15, customize_disp_event_manager);
                customize_cleared_u32 = 0;
                break;
            case 8:
                customize_next_submode = 0x6C;
                emb_projection_disable_draw();
                fade_begin(0, 15, customize_disp_event_manager);
                customize_cleared_u32 = 0;
                break;
            case 10:
                customize_next_submode = 0x6A;
                emb_projection_disable_draw();
                fade_begin(0, 15, customize_disp_event_manager);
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
    if ((customize_state.flags & 0x40000000) == 0) {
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
    customize_garage[idx].flags |= 0x80000000;
    customize_garage[idx].flags |= 0x40000000;
    customize_set_parts_from_garage_slot(idx, 0);
    mem_util_copy(customize_garage[customize_state.garage_slot].parts, customize_panel.parts, sizeof(customize_panel.parts));
    customize_garage[customize_state.garage_slot].car = customize_panel.car;
    if (mode_prev_submode != 0x5D) {
        customize_load_garage_machine(customize_state.garage_slot);
        if (customize_disp_event_id == -1) {
            av_frame_wait_draw_done();
            customize_disp_event_id = event_set("CD_ColChgDisp", (TaskCallback)CD_ColChgDisp, 0, 8);
        }
        fade_begin(1, 15, customize_disp_event_manager);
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
    customize_emb_car_entry = alloc_from_heap(__OSCurrHeap, sizeof(CustomizeEntry), "customize.c", VERSION_SELECT(0x108F, 0x10B4, 0x1045));
    customize_emb_car_parts = alloc_from_heap(__OSCurrHeap, sizeof(MachineParts), "customize.c", VERSION_SELECT(0x1090, 0x10B5, 0x1046));
    customize_clear_emb_car();
    mem_util_copy(customize_emb_car_entry->parts, customize_garage_part_models[i], sizeof(MachineParts));
    customize_emb_car_entry->flags = 0x04000000;
    record = &customize_garage[i];
    customize_emb_car_entry->emblem_models = car_load_emblem_models(record, 2);
    customize_garage_projections[i].part_count = 4;
    customize_emb_car_entry->lod = 1;
    customize_garage_projections[i].entry = customize_emb_car_entry;
    customize_garage_projections[i].render = emb_projection_draw_depth_part;
    customize_garage_projections[i].draw = emb_projection_draw_part;
    customize_garage_projections[i].can_draw = emb_projection_can_draw_model;
    customize_garage_projections[i].should_skip = 0;
    customize_garage_projections[i].flags = 0x20000000;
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
    customize_garage_anim_counter = customize_garage_anim_counter + 1 < 10 ? customize_garage_anim_counter + 1 : 10;

    if (PAD_BIT(pad_buttons[index].repeat.analog, 8)) {
        lr = -1;
    }
    if (PAD_BIT(pad_buttons[index].repeat.analog, 9)) {
        lr++;
    }
    if (PAD_BIT(pad_buttons[index].repeat.buttons, 3) || PAD_BIT(pad_buttons[index].repeat.analog, 3)) {
        ud--;
        sound_se_play(0xA9010000);
        game_menu_frame_count = 0;
    }
    if (PAD_BIT(pad_buttons[index].repeat.buttons, 2) || PAD_BIT(pad_buttons[index].repeat.analog, 2)) {
        ud++;
        sound_se_play(0xA9010000);
        game_menu_frame_count = 0;
    }
    value = 3.375 * pad_axis_values[index].stickX;
    if (PAD_BIT(pad_buttons[index].repeat.buttons, 0)) {
        fine = -1;
    }
    if (PAD_BIT(pad_buttons[index].repeat.buttons, 1)) {
        fine++;
    }
    value += fine;

    if (lr != 0) {
        game_menu_frame_count = 0;
        sound_se_play(0xA9010000);
        customize_panel.category = WRAP(customize_panel.category + lr, 0, 2);
    }

    do {
        customize_panel.sel[customize_panel.category] = WRAP(customize_panel.sel[customize_panel.category] + color_step, 0, 0);
    } while (parts_get_color_byte(customize_panel.parts[customize_panel.category].colors[customize_panel.sel[customize_panel.category]], 3) == 0xFF);

    customize_panel.channel = WRAP(customize_panel.channel + ud, 0, 2);
    color = &customize_panel.parts[customize_panel.category].colors[customize_panel.sel[customize_panel.category]];
    got = parts_get_color_byte(*color, customize_panel.channel);
    new_color_value = CLAMP(got + value, 0, 0xFF);
    parts_set_color_byte(color, customize_panel.channel, new_color_value);

    if (customize_prev_color_value > new_color_value) {
        for (i = 0; i < customize_prev_color_value - new_color_value; i++) {
            if ((new_color_value - i) % 10 == 0) {
                sound_se_play(0xA9010300);
            }
        }
    } else if (customize_prev_color_value < new_color_value) {
        for (i = 0; i < new_color_value - customize_prev_color_value; i++) {
            if ((new_color_value - i) % 10 == 0) {
                sound_se_play(0xA9010300);
            }
        }
    }
    customize_prev_color_value = new_color_value;

    save = &customize_garage[slot];
    mem_util_copy(save->parts, customize_panel.parts, sizeof(customize_panel.parts));

    if (PAD_BIT(pad_buttons[index].pressed.buttons, 9)) {
        result = 13;
        sound_se_play(0xA9010200);
    }
    if (PAD_BIT(pad_buttons[index].pressed.buttons, 11)) {
        result = 12;
        if (customize_is_garage_slot_changed(slot) == 1) {
            sound_se_play(0xA9010100);
        }
    }
    if (PAD_BIT(pad_buttons[index].pressed.buttons, 12) || PAD_BIT(pad_buttons[index].pressed.buttons, 8)) {
        result = 11;
        if (customize_is_garage_slot_changed(slot) == 1) {
            sound_se_play(0xA9010100);
        } else {
            sound_se_play(0xA9010200);
        }
    }
    return result;
}

/* ==== customize_colch_menu_main ==== */

#undef DIALOG_DRAW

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
        if (PAD_BIT(pad_buttons[ctrl].pressed.buttons, 8) || PAD_BIT(pad_buttons[ctrl].pressed.buttons, 9)) {
            if (customize_dialog_choice == 0) {
                customize_next_submode = 0x5D;
                mode_set_draw_before_exit(1);
                emb_projection_disable_draw();
                customize_exit_submode = 0x5F;
                customize_set_after_save(customize_mark_garage_slot_custom);
                customize_state.flags |= 0x20000000;
                emb_projection_disable_draw();
                sound_se_play(0xA9011100);
            } else {
                sound_se_play(0xA9011000);
            }
            customize_return_dialog_open = 0;
        }
        DIALOG_DRAW(customize_confirm_return_unsaved_texts);
    } else if (customize_save_parts_dialog_open != 0) {
        dialog_input(ctrl);
        if (PAD_BIT(pad_buttons[ctrl].pressed.buttons, 8) || PAD_BIT(pad_buttons[ctrl].pressed.buttons, 9)) {
            if (customize_dialog_choice == 0) {
                customize_garage_save_requested = 1;
                customize_next_submode = 0x5D;
                mode_set_draw_before_exit(1);
                emb_projection_disable_draw();
                customize_exit_submode = 0x5F;
                customize_set_after_save(customize_mark_garage_slot_custom);
                customize_state.flags |= 0x20000000;
                emb_projection_disable_draw();
                sound_se_play(0xA9011100);
            } else {
                sound_se_play(0xA9011000);
            }
            customize_save_parts_dialog_open = 0;
        }
        DIALOG_DRAW(customize_confirm_save_color_texts);
    } else if (customize_save_changes_dialog_open != 0) {
        dialog_input(ctrl);
        if (PAD_BIT(pad_buttons[ctrl].pressed.buttons, 8) || PAD_BIT(pad_buttons[ctrl].pressed.buttons, 9)) {
            if (customize_dialog_choice == 0) {
                customize_garage_save_requested = 1;
                customize_next_submode = 0x5D;
                mode_set_draw_before_exit(1);
                emb_projection_disable_draw();
                customize_exit_submode = 0x6C;
                customize_set_after_save(customize_mark_garage_slot_custom);
                customize_state.flags |= 0x20000000;
                sound_se_play(0xA9011100);
            } else {
                sound_se_play(0xA9011000);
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
                        customize_next_submode = 0x5F;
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
                        customize_next_submode = 0x5F;
                        mode_set_draw_before_exit(1);
                    }
                } else if ((s16)result == -1) {
                    if (customize_is_garage_slot_changed(idx) == 1) {
                        customize_garage_save_requested = 1;
                    }
                    emb_projection_disable_draw();
                    customize_next_submode = 0x5D;
                    mode_set_draw_before_exit(1);
                    customize_exit_submode = 0x5F;
                    customize_set_after_save(customize_mark_garage_slot_custom);
                    customize_state.flags |= 0x20000000;
                } else {
                    switch ((s16)result) {
                    case 7:
                        if (customize_is_garage_slot_changed(idx) == 1) {
                            customize_garage_save_requested = 1;
                        }
                        customize_next_submode = 0x5D;
                        mode_set_draw_before_exit(1);
                        emb_projection_disable_draw();
                        customize_exit_submode = 0x6C;
                        customize_set_after_save(customize_mark_garage_slot_custom);
                        customize_state.flags |= 0x20000000;
                        break;
                    case 9:
                        customize_next_submode = 0x6B;
                        emb_projection_disable_draw();
                        fade_begin(0, 15, customize_disp_event_manager);
                        customize_cleared_u32 = 0;
                        break;
                    case 8:
                        customize_next_submode = 0x6C;
                        emb_projection_disable_draw();
                        fade_begin(0, 15, customize_disp_event_manager);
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
    if ((customize_state.flags & 0x20000000) == 0) {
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
    s16 lo;
    s16 hi;
    s16 a;
    s16 b;

    port = customize_state.controller;
    customize_load_car_models();

    if (customize_disp_event_id == -1) {
        av_frame_wait_draw_done();
        customize_disp_event_id = event_set("CD_CarShopDisp", (TaskCallback)CD_CarShopDisp, 0, 8);
    }
    fade_begin(1, 15, customize_disp_event_manager);
    customize_cleared_u32 = 0;
    car_map_init_car_shop(customize_car_shop_map, 42, customize_car_map_cells, 7, 7);
    race_select.port = port;
    customize_panel.scroll = 0;
    if (customize_cursor_car == -1) {
        customize_cursor_car = 1;
    } else {
        do {
            car_map_find_car(&a, &b, customize_cursor_car, 0, customize_car_map_cells, 7, 7);
            lo = -customize_panel.scroll;
            hi = lo + 2;
            if (a < lo || a > hi) {
                customize_panel.scroll--;
            }
        } while (a < lo || a > hi);
    }

    customize_next_submode = -1;
    bitmap_load(0x4A);
    bitmap_load(0x54);
    bitmap_load(0x38);
    bitmap_load(0x3E);
    bitmap_load(0x37);
    bitmap_load(0x55);
    bitmap_load(0x30);
    bitmap_load(0x35);
    bitmap_load(0x3A);
    bitmap_load(0x40);
    bitmap_load(0x44);
    bitmap_load(0x50);
    bitmap_load(0x33);
    bitmap_load(0x2E);
    bitmap_load(0x31);
    bitmap_load(0x4F);
    bitmap_load(0x39);
    bitmap_load(0x3D);
    bitmap_load(0x4C);
    bitmap_load(0x3F);
    bitmap_load(0x48);
    bitmap_load(0x52);
    bitmap_load(0x45);
    bitmap_load(0x53);
    bitmap_load(0x3C);
    bitmap_load(0x56);
    bitmap_load(0x43);
    bitmap_load(0x42);
    bitmap_load(0x32);
    bitmap_load(0x2F);
    bitmap_load(0x34);
    bitmap_load(0x36);
    bitmap_load(0x4D);
    bitmap_load(0x46);
    bitmap_load(0x41);
    bitmap_load(0x51);
    bitmap_load(0x4E);
    bitmap_load(0x47);
    bitmap_load(0x3B);
    bitmap_load(0x4B);
    bitmap_load(0x49);
    bitmap_load(0xA3);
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
    s16 lo;
    s16 hi;
    u32 money;
    s16 id;
    s16 cost;
    s16 row2;
    s16 col2;

    port = customize_state.controller;
    prev = customize_cursor_car;
    dy = 0;
    dx = 0;
    found = 0;
    for (i = 0; i < 41; i++) {
        if ((car_get_kind_flags(i) & 0x10000000) && game_progress_is_car_owned_or_in_shop(i)) {
            found = 1;
            break;
        }
    }

    if (PAD_BIT(pad_buttons[port].repeat.buttons, 3) || PAD_BIT(pad_buttons[port].repeat.analog, 3)) {
        dy = -1;
    }
    if (PAD_BIT(pad_buttons[port].repeat.buttons, 2) || PAD_BIT(pad_buttons[port].repeat.analog, 2)) {
        dy++;
    }
    if (PAD_BIT(pad_buttons[port].repeat.buttons, 0) || PAD_BIT(pad_buttons[port].repeat.analog, 0)) {
        dx = -1;
    }
    if (PAD_BIT(pad_buttons[port].repeat.buttons, 1) || PAD_BIT(pad_buttons[port].repeat.analog, 1)) {
        dx++;
    }

    if (dx != 0 || dy != 0) {
        customize_cursor_car = car_map_move_cursor_no_wrap(customize_cursor_car, dy, dx, customize_car_map_cells, 7, 7);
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
        sound_se_play(0xA9010000);
    }
    car_map_find_car(&row, &col, customize_cursor_car, 0, customize_car_map_cells, 7, 7);
    lo = -customize_panel.scroll;
    hi = lo + 2;
    if (row < lo || row > hi) {
        customize_start_anim(dy, 0, dy * 10, 0x800000);
        customize_panel.scroll -= dy;
    }

    if (PAD_BIT(pad_buttons[port].pressed.buttons, 8)) {
        id = customize_cursor_car;
        cost = car_get_cost(id);
        if (game_progress_is_car_owned_or_in_shop(id) != 0 && game_progress_is_car_owned(id) == 0 &&
            (money = game_progress.tickets) >= cost) {
            game_progress.tickets = money - cost;
            game_progress_set_car_owned(id);
            customize_game_save_requested = 1;
            car_map_find_car(&row2, &col2, id, 0, customize_car_map_cells, 7, 7);
            customize_car_map_cells[row2][col2].flags |= 0x8000000;
            sound_se_play(0xA9010100);
            customize_shop_purchase_done = 1;
        } else {
            sound_se_play(0xA9011400);
        }
    }

    if (PAD_BIT(pad_buttons[port].pressed.buttons, 9)) {
        sound_se_play(0xA9010200);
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
            fade_begin(0, 15, customize_disp_event_manager);
            customize_cleared_u32 = 0;
            customize_next_submode = 110;
        }
    }
}

void customize_car_shop_menu_exit(void) {
    if (customize_game_save_requested != 0 && customize_shop_purchase_done != 0) {
        game_progress_clear_new_cars();
    }
    customize_free_car_models();
    customize_remove_disp_event();
    bitmap_free(74);
    bitmap_free(84);
    bitmap_free(56);
    bitmap_free(62);
    bitmap_free(55);
    bitmap_free(85);
    bitmap_free(48);
    bitmap_free(53);
    bitmap_free(58);
    bitmap_free(64);
    bitmap_free(68);
    bitmap_free(80);
    bitmap_free(51);
    bitmap_free(46);
    bitmap_free(49);
    bitmap_free(79);
    bitmap_free(57);
    bitmap_free(61);
    bitmap_free(76);
    bitmap_free(63);
    bitmap_free(72);
    bitmap_free(82);
    bitmap_free(69);
    bitmap_free(83);
    bitmap_free(60);
    bitmap_free(86);
    bitmap_free(67);
    bitmap_free(66);
    bitmap_free(50);
    bitmap_free(47);
    bitmap_free(52);
    bitmap_free(54);
    bitmap_free(77);
    bitmap_free(70);
    bitmap_free(65);
    bitmap_free(81);
    bitmap_free(78);
    bitmap_free(71);
    bitmap_free(59);
    bitmap_free(75);
    bitmap_free(73);
    bitmap_free(163);
}

void customize_remove_changed_part_emblems(MachineRecord *record, MachineRecord *saved) {
    u8 i;
    u8 j;

    for (i = 0; i < 3; i++) {
        if (saved->parts[i].id != customize_panel.parts[i].id) {
            for (j = 0; j < 4; j++) {
                if ((record->emblems[j].flags & 0x80000000) != 0 && record->emblems[j].part == i) {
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
    customize_emb_car_entry = alloc_from_heap(__OSCurrHeap, sizeof(CustomizeEntry), "customize.c", VERSION_SELECT(0x1281, 0x12A6, 0x1237));
    customize_emb_car_parts = alloc_from_heap(__OSCurrHeap, sizeof(MachineParts), "customize.c", VERSION_SELECT(0x1282, 0x12A7, 0x1238));
    customize_clear_emb_car();
    record = &customize_garage[idx];
    for (i = 0; i < 3; i++) {
        mem_util_copy(&customize_emb_car_parts[i], &customize_part_models.machines[record->parts[i].id - i * 25][i], sizeof(CarPart));
    }
    customize_emb_car_entry->flags = 0x4000000;
    customize_emb_car_entry->emblem_models = car_load_emblem_models(record, 2);
    customize_garage_projections[idx].part_count = 4;
    customize_emb_car_entry->lod = 1;
    customize_garage_projections[idx].entry = customize_emb_car_entry;
    customize_garage_projections[idx].render = emb_projection_draw_depth_part;
    customize_garage_projections[idx].draw = emb_projection_draw_customize_part;
    customize_garage_projections[idx].can_draw = emb_projection_can_draw_model;
    customize_garage_projections[idx].should_skip = 0;
    customize_garage_projections[idx].flags = 0x20000000;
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
    customize_state.status |= 0x80000000;
    customize_state.status |= flags;
    customize_state.anim_step = step;
    customize_state.anim_pos = start;
    customize_state.anim_end = end;
}

void customize_update_anim(void) {
    if (!(customize_state.status & 0x80000000)) {
        return;
    }
    customize_state.anim_pos += customize_state.anim_step;
    if ((customize_state.anim_step > 0 && customize_state.anim_pos >= customize_state.anim_end) ||
        (customize_state.anim_step < 0 && customize_state.anim_pos <= customize_state.anim_end)) {
        customize_state.status = 0;
    }
}

